#include "vn_renderer.h"

#include "util/os_misc.h"
#include "util/u_process.h"

#include <pthread.h>
#include <signal.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include <ucontext.h>
#include <unistd.h>

#ifdef __ANDROID__
#include <android/log.h>
#include <unwind.h>
#define VLOG(...) __android_log_print(ANDROID_LOG_INFO, "venus-vtest", __VA_ARGS__)
#else
#define VLOG(...) fprintf(stderr, __VA_ARGS__)
#endif

/* The embedded server exposes these entry points from libvtest.a.  It is the
 * same code path used by the standalone virgl_test_server executable, which
 * serves the venus protocol over a Unix socket.
 */
extern int vtest_main(int argc, char **argv);
extern void vtest_server_set_embedded(bool embedded);

static pthread_once_t server_once = PTHREAD_ONCE_INIT;
static char socket_name[108];
static int server_ready;

#ifdef __ANDROID__
struct bt_state {
   uintptr_t frames[32];
   int count;
};

static _Unwind_Reason_Code
trace_frame(struct _Unwind_Context *ctx, void *arg)
{
   struct bt_state *bt = arg;
   const uintptr_t pc = _Unwind_GetIP(ctx);

   if (bt->count < (int)ARRAY_SIZE(bt->frames) && pc)
      bt->frames[bt->count++] = pc;

   return bt->count < (int)ARRAY_SIZE(bt->frames) ? _URC_NO_REASON
                                                   : _URC_END_OF_STACK;
}

/* A crash in the embedded server would otherwise take the game down with a
 * bare SIGSEGV in a thread nobody can attribute, so report where it happened.
 * Backtraces from a release build stop early, so each frame is also resolved
 * against /proc/self/maps to give module+offset that addr2line can use.
 */
static void
log_frame_module(uintptr_t pc)
{
   char line[512];
   FILE *maps = fopen("/proc/self/maps", "r");

   if (!maps) {
      VLOG("     <no maps>");
      return;
   }

   while (fgets(line, sizeof(line), maps)) {
      unsigned long start, end;
      char perms[8];
      char path[256] = "";

      if (sscanf(line, "%lx-%lx %7s %*s %*s %*s %255s", &start, &end, perms,
                 path) < 3)
         continue;
      if (pc < start || pc >= end)
         continue;

      const char *base = strrchr(path, '/');
      VLOG("     +0x%lx %s", (unsigned long)pc - start,
           path[0] ? (base ? base + 1 : path) : "<anon>");
      break;
   }

   fclose(maps);
}

/* Handlers that were installed before ours (FEX/box64 use SIGSEGV for JIT
 * bookkeeping) must keep running; otherwise a guest fault becomes a fatal
 * crash in the emulator.
 */
#define CRASH_MAX_SIGS 4
static const int crash_sigs[CRASH_MAX_SIGS] = { SIGSEGV, SIGABRT, SIGBUS,
                                                 SIGILL };
static struct sigaction crash_prev[CRASH_MAX_SIGS];

static struct sigaction *
crash_prev_for(int sig)
{
   for (int i = 0; i < CRASH_MAX_SIGS; i++) {
      if (crash_sigs[i] == sig)
         return &crash_prev[i];
   }
   return NULL;
}

static void
crash_handler(int sig, siginfo_t *info, void *uc)
{
   /* _Unwind_Backtrace cannot walk past the signal trampoline, so the
    * faulting instruction has to come from the saved context.  pc==0 means the
    * CPU branched to a NULL pointer, in which case LR names the caller.
    */
   uintptr_t fault_pc = 0;
   uintptr_t fault_lr = 0;
   uintptr_t fault_sp = 0;
#ifdef __aarch64__
   ucontext_t *ctx64 = (ucontext_t *)uc;
   fault_pc = (uintptr_t)ctx64->uc_mcontext.pc;
   fault_lr = (uintptr_t)ctx64->uc_mcontext.regs[30];
   fault_sp = (uintptr_t)ctx64->uc_mcontext.sp;
#elif defined(__arm__)
   fault_pc = (uintptr_t)((ucontext_t *)uc)->uc_mcontext.arm_pc;
   fault_lr = (uintptr_t)((ucontext_t *)uc)->uc_mcontext.arm_lr;
   fault_sp = (uintptr_t)((ucontext_t *)uc)->uc_mcontext.arm_sp;
#endif

   struct sigaction *prev = crash_prev_for(sig);

   if (prev) {
      /* Chained signal (FEX/box64): still record the fault address first. */
      VLOG("FAULT sig=%d addr=%p pc=%p lr=%p (chained)", sig, info->si_addr,
           (void *)fault_pc, (void *)fault_lr);
      log_frame_module(fault_pc);
      log_frame_module(fault_lr);
      if ((prev->sa_flags & SA_SIGINFO) && prev->sa_sigaction) {
         prev->sa_sigaction(sig, info, uc);
         return;
      }
      if (prev->sa_handler != SIG_DFL && prev->sa_handler != SIG_IGN &&
          prev->sa_handler) {
         prev->sa_handler(sig);
         return;
      }
   }

   struct bt_state bt = { .count = 0 };
   _Unwind_Backtrace(trace_frame, &bt);

   VLOG("CRASH sig=%d addr=%p pc=%p lr=%p sp=%p frames=%d", sig, info->si_addr,
        (void *)fault_pc, (void *)fault_lr, (void *)fault_sp, bt.count);
   VLOG("  FAULT_PC %p", (void *)fault_pc);
   log_frame_module(fault_pc);
   VLOG("  FAULT_LR %p", (void *)fault_lr);
   log_frame_module(fault_lr);
   for (int i = 0; i < bt.count; i++) {
      VLOG("  #%02d %p", i, (void *)bt.frames[i]);
      log_frame_module(bt.frames[i]);
   }

   signal(sig, SIG_DFL);
   raise(sig);
}

static void
install_crash_handler(void)
{
   static bool installed;
   struct sigaction sa = { 0 };

   if (installed)
      return;
   installed = true;

   sa.sa_sigaction = crash_handler;
   sa.sa_flags = SA_SIGINFO | SA_ONSTACK;
   sigemptyset(&sa.sa_mask);
   for (int i = 0; i < CRASH_MAX_SIGS; i++)
      sigaction(crash_sigs[i], &sa, &crash_prev[i]);
}
#else
static void
install_crash_handler(void)
{
}
#endif

static void *
server_thread(void *arg)
{
   (void)arg;
   /* getopt_long permutes argv in place, so these cannot be string literals
    * in the read-only segment.
    */
   char arg0[] = "virgl_test_server";
   char arg1[] = "--no-fork";
   char arg2[] = "--no-virgl";
   char arg3[] = "--venus";
   char arg4[] = "--socket-path";
   char arg5[] = "--multi-clients";
   char *argv[] = { arg0, arg1, arg2, arg3, arg4, socket_name, arg5, NULL };
   VLOG("vtest_main entered");
   vtest_main(7, argv);
   VLOG("vtest_main returned");
   return NULL;
}

/* AF_UNIX paths are limited to 107 bytes plus the terminator. */
static bool
socket_dir_usable(const char *dir)
{
   struct stat st;
   char probe[108];

   if (!dir || !dir[0])
      return false;

   if (snprintf(probe, sizeof(probe), "%s/vt.XXXXXX", dir) >= (int)sizeof(probe))
      return false;

   return stat(dir, &st) == 0 && S_ISDIR(st.st_mode) && access(dir, W_OK) == 0;
}

static const char *
pick_socket_dir(void)
{
   static char dir[96];
   const char *candidates[5] = {
      getenv("TMPDIR"),
      getenv("TMP"),
      NULL,
      NULL,
      NULL,
   };
   static char cache_dir[96];

   /* Inside an app sandbox the only writable place is the app's own data
    * directory; derive it from the process cmdline when TMPDIR is unset.
    */
   FILE *f = fopen("/proc/self/cmdline", "r");
   if (f) {
      char pkg[128] = { 0 };
      if (fread(pkg, 1, sizeof(pkg) - 1, f) > 0) {
         char *colon = strchr(pkg, ':');
         if (colon)
            *colon = '\0';
         snprintf(cache_dir, sizeof(cache_dir), "/data/user/0/%s/cache", pkg);
         if (!socket_dir_usable(cache_dir)) {
            snprintf(cache_dir, sizeof(cache_dir), "/data/data/%s/cache", pkg);
            if (!socket_dir_usable(cache_dir))
               cache_dir[0] = '\0';
         }
      }
      fclose(f);
   }
   if (cache_dir[0])
      candidates[2] = cache_dir;
   candidates[3] = "/data/local/tmp";
   candidates[4] = "/tmp";

   for (int i = 0; i < 5; i++) {
      VLOG("socket dir candidate %d: %s", i,
           candidates[i] ? candidates[i] : "(null)");
      if (socket_dir_usable(candidates[i])) {
         snprintf(dir, sizeof(dir), "%s", candidates[i]);
         VLOG("using socket dir %s", dir);
         return dir;
      }
   }

   VLOG("no writable directory found for the venus socket");
   return NULL;
}

static void
server_start_once(void)
{
   const char *path = os_get_option("VN_VTEST_SOCKET_NAME");

   if (!path) {
      const char *dir = pick_socket_dir();
      if (!dir)
         return;
      /* The driver gets loaded into more than one process at a time (probe
       * and the game), and each needs its own socket: a shared path means the
       * second server's unlink() hijacks the first one's listening socket.
       */
      snprintf(socket_name, sizeof(socket_name), "%s/.virgl_test.%d", dir,
               (int)getpid());
   } else {
      snprintf(socket_name, sizeof(socket_name), "%s", path);
   }

   VLOG("starting embedded vtest server on %s (pid=%d proc=%s)", socket_name,
        (int)getpid(), util_get_process_name());
   vtest_server_set_embedded(true);
   install_crash_handler();

   pthread_t thread;
   if (pthread_create(&thread, NULL, server_thread, NULL) != 0) {
      VLOG("failed to create vtest server thread");
      return;
   }

   pthread_detach(thread);

   for (int i = 0; i < 200; i++) {
      if (access(socket_name, F_OK) == 0) {
         server_ready = 1;
         return;
      }
      struct timespec ts = { .tv_sec = 0, .tv_nsec = 10 * 1000 * 1000 };
      nanosleep(&ts, NULL);
   }

   VLOG("vtest server did not come up on %s", socket_name);
}

const char *
vn_vtest_internal_server_start(void);

const char *
vn_vtest_internal_server_start(void)
{
   pthread_once(&server_once, server_start_once);
   return server_ready ? socket_name : NULL;
}
