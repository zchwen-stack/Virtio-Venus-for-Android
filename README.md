# Virtio Venus for Android

Vulkan driver for Android arm64 (adrenotools / Winlator / GameHub) built from
Mesa `virtio` (Venus) and a virglrenderer vtest server embedded into
`libvulkan_virtio.so`.

The vtest renderer process is started as a thread inside the driver library and
talks to the device's native Vulkan driver (e.g. Mali ICD) as the host side.

## Repository layout

- `mesa/` — full Mesa source tree (with the modifications applied)
- `virglrenderer/` — full virglrenderer source tree (with the modifications applied)
- `build-helpers/` — cross build helper files (`cross.ini`, X11/xcb headers,
  stub pkg-config `.pc` files)
- `patches/mesa.patch`, `patches/virglrenderer.patch` — unified diffs against
  the upstream trees
- `patches/patch_*.py` — development helper scripts kept for reference

## What is changed

Mesa (`virtio` Vulkan driver):

- `src/virtio/vulkan/vn_vtest_embedded.c` — embedded vtest server thread
  (unix socket, `--no-fork --venus --multi-clients`), crash handler chain
- `src/virtio/vulkan/vn_renderer_vtest.c` — vtest renderer I/O, dma-buf import
  (`VCMD_RESOURCE_IMPORT_FD`), AHB pointer hint
- `src/virtio/vulkan/vn_android.c` — Android HW buffer import, Android exact
  entrypoints
- `src/virtio/vulkan/vn_xcb_shim.c/.S` — optional X11/xcb symbol shim
- `src/virtio/vulkan/vn_instance.c`, `vn_physical_device.c`, `vn_device.c`,
  `vn_common.*`, `meson.build`
- `src/virtio/vtest/vtest_protocol.h` — `VCMD_RESOURCE_IMPORT_FD`
- `src/android_stub/nativewindow_stub.cpp` — AHardwareBuffer stubs

virglrenderer:

- `src/venus/vkr_library.c` — recursive DT_NEEDED staging of the host Vulkan
  driver, HAL (`HMI`) / ICD loading
- `src/venus/vkr_physical_device.c/.h` — host extension probing, dma-buf
  export support detection
- `src/venus/vkr_device_memory.c/.h` — AHB / dma-buf import & export paths
- `src/venus/vkr_context.c/.h` — AHB resource import, AHB pointer registration
- `src/venus/vkr_renderer.c`, `vkr_device.c`
- `vtest/vtest_renderer.c`, `vtest/vtest_server.c/.h`, `vtest.h`,
  `vtest_protocol.h` — vtest commands for dma-buf/AHB import, stats
- `src/android_ahb.c/.h` — AHardwareBuffer dlopen shim
- misc (`u_hash_table`, logging, etc.)

## Build

Mesa (aarch64 cross build, Android API 29):

```
meson setup build-aarch64 \
  -Dbuildtype=release -Db_ndebug=true -Dplatforms=android,x11 \
  -Dplatform-sdk-version=29 -Dandroid-stub=true -Dandroid-strict=false \
  -Dgallium-drivers= -Dvulkan-drivers=virtio -Dllvm=disabled \
  -Dzstd=disabled -Dglx=disabled -Degl=disabled -Dgbm=disabled \
  -Dopengl=false -Dgles1=disabled -Dgles2=disabled \
  -Dvulkan-layers= -Dtools= -Dperfetto=false -Dlibunwind=disabled \
  -Dallow-fallback-for=libdrm --force-fallback-for=libdrm \
  -Dlibdrm:default_library=static
ninja -C build-aarch64 src/virtio/vulkan/libvulkan_virtio.so
```

virglrenderer:

```
meson setup build-android \
  -Dvenus=true -Dvrend=false -Dvulkan-dload=true \
  -Drender-server-mode=thread -Drender-server-worker=thread \
  -Dbuildtype=release -Dplatforms= -Ddrm-renderers= -Dtests=false
ninja -C build-android src/libvirgl.a vtest/libvtest.a
```
