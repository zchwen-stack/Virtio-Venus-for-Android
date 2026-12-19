# Build helpers

Files used to cross-build Mesa (`-Dplatforms=android,x11`) for the virtio/vtest
Vulkan driver.

- `cross.ini` — meson cross file for `aarch64-linux-android29`. Update the NDK
  sysroot path and the `x11-headers` path for your machine.
- `x11-headers/` — X11 / xcb headers (build-time only; the xcb symbols are
  provided at runtime by `vn_xcb_shim`)
- `pkgconfig-x11/` — stub pkg-config files for the X11 / xcb libraries
  (headers only, no link libraries)

Usage: pass `--cross-file=cross.ini` to meson. `cross.ini` sets
`pkg_config_libdir` to include `pkgconfig-x11` (plus an empty directory) and
adds `-idirafter<...>/x11-headers` to the compiler arguments.
