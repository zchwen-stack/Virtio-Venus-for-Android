/* Generated: xcb entry point trampolines. See vn_xcb_shim.S. */
#include <dlfcn.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "vn_common.h"

bool vn_xcb_shim_init(void);

void *vn_xcb_slot_XGetXCBConnection;
void *vn_xcb_slot_xcb_change_property_checked;
void *vn_xcb_slot_xcb_connect;
void *vn_xcb_slot_xcb_connection_has_error;
void *vn_xcb_slot_xcb_create_gc;
void *vn_xcb_slot_xcb_delete_property_checked;
void *vn_xcb_slot_xcb_depth_next;
void *vn_xcb_slot_xcb_depth_visuals_iterator;
void *vn_xcb_slot_xcb_discard_reply;
void *vn_xcb_slot_xcb_disconnect;
void *vn_xcb_slot_xcb_dri3_fence_from_fd;
void *vn_xcb_slot_xcb_dri3_get_supported_modifiers;
void *vn_xcb_slot_xcb_dri3_get_supported_modifiers_reply;
void *vn_xcb_slot_xcb_dri3_get_supported_modifiers_screen_modifiers;
void *vn_xcb_slot_xcb_dri3_get_supported_modifiers_window_modifiers;
void *vn_xcb_slot_xcb_dri3_open;
void *vn_xcb_slot_xcb_dri3_open_reply;
void *vn_xcb_slot_xcb_dri3_open_reply_fds;
void *vn_xcb_slot_xcb_dri3_pixmap_from_buffer_checked;
void *vn_xcb_slot_xcb_dri3_pixmap_from_buffers_checked;
void *vn_xcb_slot_xcb_dri3_query_version;
void *vn_xcb_slot_xcb_dri3_query_version_reply;
void *vn_xcb_slot_xcb_flush;
void *vn_xcb_slot_xcb_free_pixmap;
void *vn_xcb_slot_xcb_generate_id;
void *vn_xcb_slot_xcb_get_file_descriptor;
void *vn_xcb_slot_xcb_get_geometry;
void *vn_xcb_slot_xcb_get_geometry_reply;
void *vn_xcb_slot_xcb_get_geometry_unchecked;
void *vn_xcb_slot_xcb_get_maximum_request_length;
void *vn_xcb_slot_xcb_get_setup;
void *vn_xcb_slot_xcb_get_window_attributes;
void *vn_xcb_slot_xcb_get_window_attributes_reply;
void *vn_xcb_slot_xcb_intern_atom;
void *vn_xcb_slot_xcb_intern_atom_reply;
void *vn_xcb_slot_xcb_key_symbols_alloc;
void *vn_xcb_slot_xcb_key_symbols_free;
void *vn_xcb_slot_xcb_key_symbols_get_keycode;
void *vn_xcb_slot_xcb_present_id;
void *vn_xcb_slot_xcb_present_pixmap;
void *vn_xcb_slot_xcb_present_query_capabilities;
void *vn_xcb_slot_xcb_present_query_capabilities_reply;
void *vn_xcb_slot_xcb_present_query_version;
void *vn_xcb_slot_xcb_present_query_version_reply;
void *vn_xcb_slot_xcb_present_select_input;
void *vn_xcb_slot_xcb_present_select_input_checked;
void *vn_xcb_slot_xcb_put_image;
void *vn_xcb_slot_xcb_query_extension;
void *vn_xcb_slot_xcb_query_extension_reply;
void *vn_xcb_slot_xcb_query_keymap;
void *vn_xcb_slot_xcb_query_keymap_reply;
void *vn_xcb_slot_xcb_query_tree;
void *vn_xcb_slot_xcb_query_tree_reply;
void *vn_xcb_slot_xcb_randr_get_crtc_info_reply;
void *vn_xcb_slot_xcb_randr_get_crtc_info_unchecked;
void *vn_xcb_slot_xcb_randr_get_output_info;
void *vn_xcb_slot_xcb_randr_get_output_info_name;
void *vn_xcb_slot_xcb_randr_get_output_info_reply;
void *vn_xcb_slot_xcb_randr_get_screen_resources_current_crtcs;
void *vn_xcb_slot_xcb_randr_get_screen_resources_current_modes;
void *vn_xcb_slot_xcb_randr_get_screen_resources_current_outputs;
void *vn_xcb_slot_xcb_randr_get_screen_resources_current_reply;
void *vn_xcb_slot_xcb_randr_get_screen_resources_current_unchecked;
void *vn_xcb_slot_xcb_randr_query_version_reply;
void *vn_xcb_slot_xcb_randr_query_version_unchecked;
void *vn_xcb_slot_xcb_register_for_special_xge;
void *vn_xcb_slot_xcb_request_check;
void *vn_xcb_slot_xcb_screen_allowed_depths_iterator;
void *vn_xcb_slot_xcb_screen_next;
void *vn_xcb_slot_xcb_setup_roots_iterator;
void *vn_xcb_slot_xcb_shm_attach;
void *vn_xcb_slot_xcb_shm_attach_checked;
void *vn_xcb_slot_xcb_shm_create_pixmap_checked;
void *vn_xcb_slot_xcb_shm_detach;
void *vn_xcb_slot_xcb_shm_detach_checked;
void *vn_xcb_slot_xcb_sync_destroy_fence;
void *vn_xcb_slot_xcb_translate_coordinates_reply;
void *vn_xcb_slot_xcb_translate_coordinates_unchecked;
void *vn_xcb_slot_xcb_unregister_for_special_event;
void *vn_xcb_slot_xcb_visualtype_next;
void *vn_xcb_slot_xcb_wait_for_special_event;
void *vn_xcb_slot_xcb_xfixes_create_region;
void *vn_xcb_slot_xcb_xfixes_destroy_region;
void *vn_xcb_slot_xcb_xfixes_query_version;
void *vn_xcb_slot_xcb_xfixes_query_version_reply;
void *vn_xcb_slot_xcb_xfixes_set_region;
void *vn_xcb_slot_xshmfence_alloc_shm;
void *vn_xcb_slot_xshmfence_await;
void *vn_xcb_slot_xshmfence_map_shm;
void *vn_xcb_slot_xshmfence_reset;
void *vn_xcb_slot_xshmfence_trigger;
void *vn_xcb_slot_xshmfence_unmap_shm;

static void *handles[16];
static int handle_count;

static void *
shim_open(const char *name)
{
   void *h = dlopen(name, RTLD_NOW | RTLD_GLOBAL);
   if (h && handle_count < (int)(sizeof(handles) / sizeof(handles[0])))
      handles[handle_count++] = h;
   return h;
}

/* Callers may live outside the driver's search path, so the Wine rootfs
 * directories from LD_LIBRARY_PATH are probed explicitly too.
 */
static void *
shim_open_with_path(const char *name)
{
   void *h = shim_open(name);
   if (h)
      return h;

   const char *paths = getenv("LD_LIBRARY_PATH");
   if (!paths)
      return NULL;

   char buf[512];
   const char *p = paths;
   while (*p) {
      const char *colon = strchr(p, ':');
      const size_t len = colon ? (size_t)(colon - p) : strlen(p);
      if (len > 0 && len + strlen(name) + 2 < sizeof(buf)) {
         snprintf(buf, sizeof(buf), "%.*s/%s", (int)len, p, name);
         h = shim_open(buf);
         if (h)
            return h;
      }
      if (!colon)
         break;
      p = colon + 1;
   }

   return NULL;
}

static void *
shim_sym(const char *name)
{
   for (int i = 0; i < handle_count; i++) {
      void *sym = dlsym(handles[i], name);
      if (sym)
         return sym;
   }
   return NULL;
}

bool
vn_xcb_shim_init(void)
{
   static int state = -1;
   if (state >= 0)
      return state == 0;

   state = 1;
   shim_open_with_path("libX11-xcb.so.1");
   shim_open_with_path("libX11-xcb.so");
   shim_open_with_path("libxcb.so.1");
   shim_open_with_path("libxcb-dri3.so.0");
   shim_open_with_path("libxcb-keysyms.so.1");
   shim_open_with_path("libxcb-present.so.0");
   shim_open_with_path("libxcb-randr.so.0");
   shim_open_with_path("libxcb-shm.so.0");
   shim_open_with_path("libxcb-sync.so.1");
   shim_open_with_path("libxcb-xfixes.so.0");
   shim_open_with_path("libxshmfence.so.1");

   int unresolved = 0;
   if (!(vn_xcb_slot_XGetXCBConnection = shim_sym("XGetXCBConnection")))
      unresolved++;
   if (!(vn_xcb_slot_xcb_change_property_checked = shim_sym("xcb_change_property_checked"))) {
      vn_log(NULL, "wsi: missing xcb_change_property_checked");
      unresolved++;
   }
   if (!(vn_xcb_slot_xcb_connect = shim_sym("xcb_connect"))) {
      vn_log(NULL, "wsi: missing xcb_connect");
      unresolved++;
   }
   if (!(vn_xcb_slot_xcb_connection_has_error = shim_sym("xcb_connection_has_error"))) {
      vn_log(NULL, "wsi: missing xcb_connection_has_error");
      unresolved++;
   }
   if (!(vn_xcb_slot_xcb_create_gc = shim_sym("xcb_create_gc"))) {
      vn_log(NULL, "wsi: missing xcb_create_gc");
      unresolved++;
   }
   if (!(vn_xcb_slot_xcb_delete_property_checked = shim_sym("xcb_delete_property_checked"))) {
      vn_log(NULL, "wsi: missing xcb_delete_property_checked");
      unresolved++;
   }
   if (!(vn_xcb_slot_xcb_depth_next = shim_sym("xcb_depth_next"))) {
      vn_log(NULL, "wsi: missing xcb_depth_next");
      unresolved++;
   }
   if (!(vn_xcb_slot_xcb_depth_visuals_iterator = shim_sym("xcb_depth_visuals_iterator"))) {
      vn_log(NULL, "wsi: missing xcb_depth_visuals_iterator");
      unresolved++;
   }
   if (!(vn_xcb_slot_xcb_discard_reply = shim_sym("xcb_discard_reply"))) {
      vn_log(NULL, "wsi: missing xcb_discard_reply");
      unresolved++;
   }
   if (!(vn_xcb_slot_xcb_disconnect = shim_sym("xcb_disconnect"))) {
      vn_log(NULL, "wsi: missing xcb_disconnect");
      unresolved++;
   }
   if (!(vn_xcb_slot_xcb_dri3_fence_from_fd = shim_sym("xcb_dri3_fence_from_fd"))) {
      vn_log(NULL, "wsi: missing xcb_dri3_fence_from_fd");
      unresolved++;
   }
   if (!(vn_xcb_slot_xcb_dri3_get_supported_modifiers = shim_sym("xcb_dri3_get_supported_modifiers"))) {
      vn_log(NULL, "wsi: missing xcb_dri3_get_supported_modifiers");
      unresolved++;
   }
   if (!(vn_xcb_slot_xcb_dri3_get_supported_modifiers_reply = shim_sym("xcb_dri3_get_supported_modifiers_reply"))) {
      vn_log(NULL, "wsi: missing xcb_dri3_get_supported_modifiers_reply");
      unresolved++;
   }
   if (!(vn_xcb_slot_xcb_dri3_get_supported_modifiers_screen_modifiers = shim_sym("xcb_dri3_get_supported_modifiers_screen_modifiers"))) {
      vn_log(NULL, "wsi: missing xcb_dri3_get_supported_modifiers_screen_modifiers");
      unresolved++;
   }
   if (!(vn_xcb_slot_xcb_dri3_get_supported_modifiers_window_modifiers = shim_sym("xcb_dri3_get_supported_modifiers_window_modifiers"))) {
      vn_log(NULL, "wsi: missing xcb_dri3_get_supported_modifiers_window_modifiers");
      unresolved++;
   }
   if (!(vn_xcb_slot_xcb_dri3_open = shim_sym("xcb_dri3_open"))) {
      vn_log(NULL, "wsi: missing xcb_dri3_open");
      unresolved++;
   }
   if (!(vn_xcb_slot_xcb_dri3_open_reply = shim_sym("xcb_dri3_open_reply"))) {
      vn_log(NULL, "wsi: missing xcb_dri3_open_reply");
      unresolved++;
   }
   if (!(vn_xcb_slot_xcb_dri3_open_reply_fds = shim_sym("xcb_dri3_open_reply_fds"))) {
      vn_log(NULL, "wsi: missing xcb_dri3_open_reply_fds");
      unresolved++;
   }
   if (!(vn_xcb_slot_xcb_dri3_pixmap_from_buffer_checked = shim_sym("xcb_dri3_pixmap_from_buffer_checked"))) {
      vn_log(NULL, "wsi: missing xcb_dri3_pixmap_from_buffer_checked");
      unresolved++;
   }
   if (!(vn_xcb_slot_xcb_dri3_pixmap_from_buffers_checked = shim_sym("xcb_dri3_pixmap_from_buffers_checked"))) {
      vn_log(NULL, "wsi: missing xcb_dri3_pixmap_from_buffers_checked");
      unresolved++;
   }
   if (!(vn_xcb_slot_xcb_dri3_query_version = shim_sym("xcb_dri3_query_version"))) {
      vn_log(NULL, "wsi: missing xcb_dri3_query_version");
      unresolved++;
   }
   if (!(vn_xcb_slot_xcb_dri3_query_version_reply = shim_sym("xcb_dri3_query_version_reply"))) {
      vn_log(NULL, "wsi: missing xcb_dri3_query_version_reply");
      unresolved++;
   }
   if (!(vn_xcb_slot_xcb_flush = shim_sym("xcb_flush"))) {
      vn_log(NULL, "wsi: missing xcb_flush");
      unresolved++;
   }
   if (!(vn_xcb_slot_xcb_free_pixmap = shim_sym("xcb_free_pixmap"))) {
      vn_log(NULL, "wsi: missing xcb_free_pixmap");
      unresolved++;
   }
   if (!(vn_xcb_slot_xcb_generate_id = shim_sym("xcb_generate_id"))) {
      vn_log(NULL, "wsi: missing xcb_generate_id");
      unresolved++;
   }
   if (!(vn_xcb_slot_xcb_get_file_descriptor = shim_sym("xcb_get_file_descriptor"))) {
      vn_log(NULL, "wsi: missing xcb_get_file_descriptor");
      unresolved++;
   }
   if (!(vn_xcb_slot_xcb_get_geometry = shim_sym("xcb_get_geometry"))) {
      vn_log(NULL, "wsi: missing xcb_get_geometry");
      unresolved++;
   }
   if (!(vn_xcb_slot_xcb_get_geometry_reply = shim_sym("xcb_get_geometry_reply"))) {
      vn_log(NULL, "wsi: missing xcb_get_geometry_reply");
      unresolved++;
   }
   if (!(vn_xcb_slot_xcb_get_geometry_unchecked = shim_sym("xcb_get_geometry_unchecked"))) {
      vn_log(NULL, "wsi: missing xcb_get_geometry_unchecked");
      unresolved++;
   }
   if (!(vn_xcb_slot_xcb_get_maximum_request_length = shim_sym("xcb_get_maximum_request_length"))) {
      vn_log(NULL, "wsi: missing xcb_get_maximum_request_length");
      unresolved++;
   }
   if (!(vn_xcb_slot_xcb_get_setup = shim_sym("xcb_get_setup"))) {
      vn_log(NULL, "wsi: missing xcb_get_setup");
      unresolved++;
   }
   if (!(vn_xcb_slot_xcb_get_window_attributes = shim_sym("xcb_get_window_attributes"))) {
      vn_log(NULL, "wsi: missing xcb_get_window_attributes");
      unresolved++;
   }
   if (!(vn_xcb_slot_xcb_get_window_attributes_reply = shim_sym("xcb_get_window_attributes_reply"))) {
      vn_log(NULL, "wsi: missing xcb_get_window_attributes_reply");
      unresolved++;
   }
   if (!(vn_xcb_slot_xcb_intern_atom = shim_sym("xcb_intern_atom"))) {
      vn_log(NULL, "wsi: missing xcb_intern_atom");
      unresolved++;
   }
   if (!(vn_xcb_slot_xcb_intern_atom_reply = shim_sym("xcb_intern_atom_reply"))) {
      vn_log(NULL, "wsi: missing xcb_intern_atom_reply");
      unresolved++;
   }
   /* keysyms is optional: Mesa only calls it when built with it. */
   vn_xcb_slot_xcb_key_symbols_alloc = shim_sym("xcb_key_symbols_alloc");
   /* keysyms is optional: Mesa only calls it when built with it. */
   vn_xcb_slot_xcb_key_symbols_free = shim_sym("xcb_key_symbols_free");
   /* keysyms is optional: Mesa only calls it when built with it. */
   vn_xcb_slot_xcb_key_symbols_get_keycode = shim_sym("xcb_key_symbols_get_keycode");
   if (!(vn_xcb_slot_xcb_present_id = shim_sym("xcb_present_id"))) {
      vn_log(NULL, "wsi: missing xcb_present_id");
      unresolved++;
   }
   if (!(vn_xcb_slot_xcb_present_pixmap = shim_sym("xcb_present_pixmap"))) {
      vn_log(NULL, "wsi: missing xcb_present_pixmap");
      unresolved++;
   }
   if (!(vn_xcb_slot_xcb_present_query_capabilities = shim_sym("xcb_present_query_capabilities"))) {
      vn_log(NULL, "wsi: missing xcb_present_query_capabilities");
      unresolved++;
   }
   if (!(vn_xcb_slot_xcb_present_query_capabilities_reply = shim_sym("xcb_present_query_capabilities_reply"))) {
      vn_log(NULL, "wsi: missing xcb_present_query_capabilities_reply");
      unresolved++;
   }
   if (!(vn_xcb_slot_xcb_present_query_version = shim_sym("xcb_present_query_version"))) {
      vn_log(NULL, "wsi: missing xcb_present_query_version");
      unresolved++;
   }
   if (!(vn_xcb_slot_xcb_present_query_version_reply = shim_sym("xcb_present_query_version_reply"))) {
      vn_log(NULL, "wsi: missing xcb_present_query_version_reply");
      unresolved++;
   }
   if (!(vn_xcb_slot_xcb_present_select_input = shim_sym("xcb_present_select_input"))) {
      vn_log(NULL, "wsi: missing xcb_present_select_input");
      unresolved++;
   }
   if (!(vn_xcb_slot_xcb_present_select_input_checked = shim_sym("xcb_present_select_input_checked"))) {
      vn_log(NULL, "wsi: missing xcb_present_select_input_checked");
      unresolved++;
   }
   if (!(vn_xcb_slot_xcb_put_image = shim_sym("xcb_put_image"))) {
      vn_log(NULL, "wsi: missing xcb_put_image");
      unresolved++;
   }
   if (!(vn_xcb_slot_xcb_query_extension = shim_sym("xcb_query_extension"))) {
      vn_log(NULL, "wsi: missing xcb_query_extension");
      unresolved++;
   }
   if (!(vn_xcb_slot_xcb_query_extension_reply = shim_sym("xcb_query_extension_reply"))) {
      vn_log(NULL, "wsi: missing xcb_query_extension_reply");
      unresolved++;
   }
   if (!(vn_xcb_slot_xcb_query_keymap = shim_sym("xcb_query_keymap"))) {
      vn_log(NULL, "wsi: missing xcb_query_keymap");
      unresolved++;
   }
   if (!(vn_xcb_slot_xcb_query_keymap_reply = shim_sym("xcb_query_keymap_reply"))) {
      vn_log(NULL, "wsi: missing xcb_query_keymap_reply");
      unresolved++;
   }
   if (!(vn_xcb_slot_xcb_query_tree = shim_sym("xcb_query_tree"))) {
      vn_log(NULL, "wsi: missing xcb_query_tree");
      unresolved++;
   }
   if (!(vn_xcb_slot_xcb_query_tree_reply = shim_sym("xcb_query_tree_reply"))) {
      vn_log(NULL, "wsi: missing xcb_query_tree_reply");
      unresolved++;
   }
   if (!(vn_xcb_slot_xcb_randr_get_crtc_info_reply = shim_sym("xcb_randr_get_crtc_info_reply"))) {
      vn_log(NULL, "wsi: missing xcb_randr_get_crtc_info_reply");
      unresolved++;
   }
   if (!(vn_xcb_slot_xcb_randr_get_crtc_info_unchecked = shim_sym("xcb_randr_get_crtc_info_unchecked"))) {
      vn_log(NULL, "wsi: missing xcb_randr_get_crtc_info_unchecked");
      unresolved++;
   }
   if (!(vn_xcb_slot_xcb_randr_get_output_info = shim_sym("xcb_randr_get_output_info"))) {
      vn_log(NULL, "wsi: missing xcb_randr_get_output_info");
      unresolved++;
   }
   if (!(vn_xcb_slot_xcb_randr_get_output_info_name = shim_sym("xcb_randr_get_output_info_name"))) {
      vn_log(NULL, "wsi: missing xcb_randr_get_output_info_name");
      unresolved++;
   }
   if (!(vn_xcb_slot_xcb_randr_get_output_info_reply = shim_sym("xcb_randr_get_output_info_reply"))) {
      vn_log(NULL, "wsi: missing xcb_randr_get_output_info_reply");
      unresolved++;
   }
   if (!(vn_xcb_slot_xcb_randr_get_screen_resources_current_crtcs = shim_sym("xcb_randr_get_screen_resources_current_crtcs"))) {
      vn_log(NULL, "wsi: missing xcb_randr_get_screen_resources_current_crtcs");
      unresolved++;
   }
   if (!(vn_xcb_slot_xcb_randr_get_screen_resources_current_modes = shim_sym("xcb_randr_get_screen_resources_current_modes"))) {
      vn_log(NULL, "wsi: missing xcb_randr_get_screen_resources_current_modes");
      unresolved++;
   }
   if (!(vn_xcb_slot_xcb_randr_get_screen_resources_current_outputs = shim_sym("xcb_randr_get_screen_resources_current_outputs"))) {
      vn_log(NULL, "wsi: missing xcb_randr_get_screen_resources_current_outputs");
      unresolved++;
   }
   if (!(vn_xcb_slot_xcb_randr_get_screen_resources_current_reply = shim_sym("xcb_randr_get_screen_resources_current_reply"))) {
      vn_log(NULL, "wsi: missing xcb_randr_get_screen_resources_current_reply");
      unresolved++;
   }
   if (!(vn_xcb_slot_xcb_randr_get_screen_resources_current_unchecked = shim_sym("xcb_randr_get_screen_resources_current_unchecked"))) {
      vn_log(NULL, "wsi: missing xcb_randr_get_screen_resources_current_unchecked");
      unresolved++;
   }
   if (!(vn_xcb_slot_xcb_randr_query_version_reply = shim_sym("xcb_randr_query_version_reply"))) {
      vn_log(NULL, "wsi: missing xcb_randr_query_version_reply");
      unresolved++;
   }
   if (!(vn_xcb_slot_xcb_randr_query_version_unchecked = shim_sym("xcb_randr_query_version_unchecked"))) {
      vn_log(NULL, "wsi: missing xcb_randr_query_version_unchecked");
      unresolved++;
   }
   if (!(vn_xcb_slot_xcb_register_for_special_xge = shim_sym("xcb_register_for_special_xge"))) {
      vn_log(NULL, "wsi: missing xcb_register_for_special_xge");
      unresolved++;
   }
   if (!(vn_xcb_slot_xcb_request_check = shim_sym("xcb_request_check"))) {
      vn_log(NULL, "wsi: missing xcb_request_check");
      unresolved++;
   }
   if (!(vn_xcb_slot_xcb_screen_allowed_depths_iterator = shim_sym("xcb_screen_allowed_depths_iterator"))) {
      vn_log(NULL, "wsi: missing xcb_screen_allowed_depths_iterator");
      unresolved++;
   }
   if (!(vn_xcb_slot_xcb_screen_next = shim_sym("xcb_screen_next"))) {
      vn_log(NULL, "wsi: missing xcb_screen_next");
      unresolved++;
   }
   if (!(vn_xcb_slot_xcb_setup_roots_iterator = shim_sym("xcb_setup_roots_iterator"))) {
      vn_log(NULL, "wsi: missing xcb_setup_roots_iterator");
      unresolved++;
   }
   if (!(vn_xcb_slot_xcb_shm_attach = shim_sym("xcb_shm_attach"))) {
      vn_log(NULL, "wsi: missing xcb_shm_attach");
      unresolved++;
   }
   if (!(vn_xcb_slot_xcb_shm_attach_checked = shim_sym("xcb_shm_attach_checked"))) {
      vn_log(NULL, "wsi: missing xcb_shm_attach_checked");
      unresolved++;
   }
   if (!(vn_xcb_slot_xcb_shm_create_pixmap_checked = shim_sym("xcb_shm_create_pixmap_checked"))) {
      vn_log(NULL, "wsi: missing xcb_shm_create_pixmap_checked");
      unresolved++;
   }
   if (!(vn_xcb_slot_xcb_shm_detach = shim_sym("xcb_shm_detach"))) {
      vn_log(NULL, "wsi: missing xcb_shm_detach");
      unresolved++;
   }
   if (!(vn_xcb_slot_xcb_shm_detach_checked = shim_sym("xcb_shm_detach_checked"))) {
      vn_log(NULL, "wsi: missing xcb_shm_detach_checked");
      unresolved++;
   }
   if (!(vn_xcb_slot_xcb_sync_destroy_fence = shim_sym("xcb_sync_destroy_fence"))) {
      vn_log(NULL, "wsi: missing xcb_sync_destroy_fence");
      unresolved++;
   }
   if (!(vn_xcb_slot_xcb_translate_coordinates_reply = shim_sym("xcb_translate_coordinates_reply"))) {
      vn_log(NULL, "wsi: missing xcb_translate_coordinates_reply");
      unresolved++;
   }
   if (!(vn_xcb_slot_xcb_translate_coordinates_unchecked = shim_sym("xcb_translate_coordinates_unchecked"))) {
      vn_log(NULL, "wsi: missing xcb_translate_coordinates_unchecked");
      unresolved++;
   }
   if (!(vn_xcb_slot_xcb_unregister_for_special_event = shim_sym("xcb_unregister_for_special_event"))) {
      vn_log(NULL, "wsi: missing xcb_unregister_for_special_event");
      unresolved++;
   }
   if (!(vn_xcb_slot_xcb_visualtype_next = shim_sym("xcb_visualtype_next"))) {
      vn_log(NULL, "wsi: missing xcb_visualtype_next");
      unresolved++;
   }
   if (!(vn_xcb_slot_xcb_wait_for_special_event = shim_sym("xcb_wait_for_special_event"))) {
      vn_log(NULL, "wsi: missing xcb_wait_for_special_event");
      unresolved++;
   }
   if (!(vn_xcb_slot_xcb_xfixes_create_region = shim_sym("xcb_xfixes_create_region"))) {
      vn_log(NULL, "wsi: missing xcb_xfixes_create_region");
      unresolved++;
   }
   if (!(vn_xcb_slot_xcb_xfixes_destroy_region = shim_sym("xcb_xfixes_destroy_region"))) {
      vn_log(NULL, "wsi: missing xcb_xfixes_destroy_region");
      unresolved++;
   }
   if (!(vn_xcb_slot_xcb_xfixes_query_version = shim_sym("xcb_xfixes_query_version"))) {
      vn_log(NULL, "wsi: missing xcb_xfixes_query_version");
      unresolved++;
   }
   if (!(vn_xcb_slot_xcb_xfixes_query_version_reply = shim_sym("xcb_xfixes_query_version_reply"))) {
      vn_log(NULL, "wsi: missing xcb_xfixes_query_version_reply");
      unresolved++;
   }
   if (!(vn_xcb_slot_xcb_xfixes_set_region = shim_sym("xcb_xfixes_set_region"))) {
      vn_log(NULL, "wsi: missing xcb_xfixes_set_region");
      unresolved++;
   }
   if (!(vn_xcb_slot_xshmfence_alloc_shm = shim_sym("xshmfence_alloc_shm"))) {
      vn_log(NULL, "wsi: missing xshmfence_alloc_shm");
      unresolved++;
   }
   if (!(vn_xcb_slot_xshmfence_await = shim_sym("xshmfence_await"))) {
      vn_log(NULL, "wsi: missing xshmfence_await");
      unresolved++;
   }
   if (!(vn_xcb_slot_xshmfence_map_shm = shim_sym("xshmfence_map_shm"))) {
      vn_log(NULL, "wsi: missing xshmfence_map_shm");
      unresolved++;
   }
   if (!(vn_xcb_slot_xshmfence_reset = shim_sym("xshmfence_reset"))) {
      vn_log(NULL, "wsi: missing xshmfence_reset");
      unresolved++;
   }
   if (!(vn_xcb_slot_xshmfence_trigger = shim_sym("xshmfence_trigger"))) {
      vn_log(NULL, "wsi: missing xshmfence_trigger");
      unresolved++;
   }
   if (!(vn_xcb_slot_xshmfence_unmap_shm = shim_sym("xshmfence_unmap_shm"))) {
      vn_log(NULL, "wsi: missing xshmfence_unmap_shm");
      unresolved++;
   }

   if (unresolved) {
      vn_log(NULL, "wsi: %d xcb entry points unresolved, x11 disabled",
             unresolved);
      state = 1;
      return false;
   }

   vn_log(NULL, "wsi: xcb ready (%d libraries), x11 surfaces enabled",
          handle_count);
   state = 0;
   return true;
}
