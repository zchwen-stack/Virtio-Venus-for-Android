p = "vtest/vtest_renderer.c"
s = open(p).read()

old = """void
vtest_ahb_flush(void)
{
   pthread_mutex_lock(&vtest_ahb_mutex);"""
new = """uint64_t vtest_ahb_flush_ns_total;
uint64_t vtest_ahb_flush_calls;

void
vtest_ahb_flush(void)
{
   struct timespec flush_t0, flush_t1;
   clock_gettime(CLOCK_MONOTONIC, &flush_t0);

   pthread_mutex_lock(&vtest_ahb_mutex);"""
assert old in s
s = s.replace(old, new, 1)

old2 = """      vtest_ahb_slots[i].ptr = ptr;
   }
   pthread_mutex_unlock(&vtest_ahb_mutex);
}"""
new2 = """      vtest_ahb_slots[i].ptr = ptr;
   }
   pthread_mutex_unlock(&vtest_ahb_mutex);

   clock_gettime(CLOCK_MONOTONIC, &flush_t1);
   vtest_ahb_flush_ns_total +=
      (uint64_t)(flush_t1.tv_sec - flush_t0.tv_sec) * 1000000000ull +
      (uint64_t)(flush_t1.tv_nsec - flush_t0.tv_nsec);
   vtest_ahb_flush_calls++;
}"""
assert old2 in s
s = s.replace(old2, new2, 1)
open(p, "w").write(s)
print("renderer timing patched")

p = "vtest/vtest_server.c"
s = open(p).read()

old = """static int vtest_client_dispatch_commands(struct vtest_client *client)
{"""
new = """#ifdef __ANDROID__
extern uint64_t vtest_ahb_flush_ns_total;
extern uint64_t vtest_ahb_flush_calls;
#endif

static uint64_t stats_start_ns;
static uint64_t stats_cmds;
static uint64_t stats_total_us;
static uint64_t stats_max_us;
static uint64_t stats_flush_ns_prev;
static uint64_t stats_flush_calls_prev;

static void
vtest_stats_account(uint64_t cmd_us)
{
   struct timespec now;
   clock_gettime(CLOCK_MONOTONIC, &now);
   const uint64_t now_ns =
      (uint64_t)now.tv_sec * 1000000000ull + (uint64_t)now.tv_nsec;

   if (!stats_start_ns)
      stats_start_ns = now_ns;

   stats_cmds++;
   stats_total_us += cmd_us;
   if (cmd_us > stats_max_us)
      stats_max_us = cmd_us;

   const uint64_t elapsed_ns = now_ns - stats_start_ns;
   if (elapsed_ns < 2000000000ull)
      return;

   uint64_t flush_ns = 0, flush_calls = 0;
#ifdef __ANDROID__
   flush_ns = vtest_ahb_flush_ns_total - stats_flush_ns_prev;
   flush_calls = vtest_ahb_flush_calls - stats_flush_calls_prev;
   stats_flush_ns_prev = vtest_ahb_flush_ns_total;
   stats_flush_calls_prev = vtest_ahb_flush_calls;
#endif

   VTEST_LOG("stats: %llu cmds in %llu ms (%.0f/s) avg=%llu us max=%llu us; "
             "ahb flush %llu calls %llu us total",
             (unsigned long long)stats_cmds,
             (unsigned long long)(elapsed_ns / 1000000ull),
             (double)stats_cmds * 1e9 / (double)elapsed_ns,
             (unsigned long long)(stats_total_us /
                                  (stats_cmds ? stats_cmds : 1)),
             (unsigned long long)stats_max_us,
             (unsigned long long)flush_calls,
             (unsigned long long)(flush_ns / 1000ull));

   stats_start_ns = now_ns;
   stats_cmds = 0;
   stats_total_us = 0;
   stats_max_us = 0;
}

static int vtest_client_dispatch_commands(struct vtest_client *client)
{"""
assert old in s
s = s.replace(old, new, 1)

old2 = """   if (cmd_us > 100000 || ret < 0)
      VTEST_LOG("%s len=%u took %ldus ret=%d", cmd->name, header[0], cmd_us,
                ret);"""
new2 = """   if (cmd_us > 100000 || ret < 0)
      VTEST_LOG("%s len=%u took %ldus ret=%d", cmd->name, header[0], cmd_us,
                ret);

   vtest_stats_account((uint64_t)cmd_us);"""
assert old2 in s
s = s.replace(old2, new2, 1)
open(p, "w").write(s)
print("server stats patched")
