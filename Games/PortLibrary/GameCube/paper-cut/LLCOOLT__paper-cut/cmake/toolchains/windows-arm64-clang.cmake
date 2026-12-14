# Windows on ARM (ARM64: Snapdragon X laptops, Surface Pro 11, Windows Dev Kit 2023), built with
# LLVM clang from an x64 or an ARM64 Windows machine alike. The same as windows-clang.cmake
# otherwise: it needs Visual Studio's (or the Build Tools') "MSVC ARM64 build tools" component and
# the Windows SDK, whose ARM64 libraries it links against.
#   cmake -S . -B build-pc-us-arm64 -G Ninja --toolchain cmake/toolchains/windows-arm64-clang.cmake \
#         -DTTYD_VERSION=G8ME01 -DTTYD_BACKEND=aurora -DCMAKE_BUILD_TYPE=RelWithDebInfo
# Dawn (D3D12 and Vulkan), SDL3 and nod come as their prebuilt windows-arm64 packages.
set(CMAKE_SYSTEM_NAME Windows)
set(CMAKE_SYSTEM_PROCESSOR ARM64)
set(TTYD_WINDOWS_LIB_ARCH arm64)
set(CMAKE_C_COMPILER_TARGET aarch64-pc-windows-msvc)
set(CMAKE_CXX_COMPILER_TARGET aarch64-pc-windows-msvc)
set(CMAKE_ASM_COMPILER_TARGET aarch64-pc-windows-msvc)
# (Aurora's "auto" only knows nod's x64 Windows package and would build nod with Rust; its
# windows-arm64 package exists)
set(AURORA_NOD_PROVIDER package CACHE STRING "nod provider")
include(${CMAKE_CURRENT_LIST_DIR}/windows-clang.cmake)
