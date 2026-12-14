# Technical Porting Notes — Apple Silicon (macOS ARM64) & MoltenVK

This document records every architectural adjustment, shader/Vulkan fix, and runtime guest hook implemented to run *Psi-Ops: The Mindgate Conspiracy* natively on Apple Silicon (`arm64`).

---

## 1. Memory & Page Alignment (`XboxXBERecomp/runtime/memory/`)
- **16 KB System Pages:** Apple Silicon enforces a `16 KB` (`0x4000`) virtual memory page granule, unlike standard `4 KB` (`0x1000`) x86/Linux pages. Guest address space reservation (`0x7000000000`, 4 GB) and section `mmap` mappings were aligned to `16 KB` boundaries so guest reads/writes never trigger `SIGBUS` or `SIGSEGV`.

---

## 2. Vulkan 1.2 -> MoltenVK / Apple Metal Pipeline (`XboxXBERecomp/runtime/gpu/`)

### 2.1. Disable `VK_SHADER_STAGE_GEOMETRY_BIT` (`vulkan.cpp`)
- **Root Cause:** Apple Metal does not support Geometry Shaders (`geometryShader = VK_FALSE`). Point/particle draw calls (`Topology::Points`) attached a compiled `gs_5_0` stage, causing MoltenVK to reject pipeline creation with `VK_ERROR_INITIALIZATION_FAILED (-3)`.
- **Fix:** Guarded `VK_SHADER_STAGE_GEOMETRY_BIT` compilation and attachment with `#if !defined(__APPLE__)`.

### 2.2. Fix HLSL -> SPIR-V -> MSL `spvFSub<int>` Ambiguity (`shaders.cpp`)
- **Root Cause:** 2D UI, Main Menu, and Pause Menu draw calls (`regs=0x209`, `VK_PRIMITIVE_TOPOLOGY_TRIANGLE_STRIP`) used `precise float wz = dot(ip, wvp._m03_m13_m23_m33 - wvp._m02_m12_m22_m32);`. `SPIRV-Cross` lowered the column swizzle subtraction into `spvFSub(3, 2)` with `fma(T(-1), r, l)` over integer literals, causing Apple's Metal shader compiler to fail with `call to 'fma' is ambiguous`.
- **Fix:** Replaced with explicit `float4` component extraction without `precise` integer column indices:
  ```hlsl
  float wz = dot(ip, float4(wvp._m03, wvp._m13, wvp._m23, wvp._m33) - float4(wvp._m02, wvp._m12, wvp._m22, wvp._m32));
  ```
- **Outcome:** All **4,164 / 4,164** AOT and runtime PSOs compile cleanly on Apple M-series GPUs with zero errors.

### 2.3. Upscaler & Loader Configuration
- Default upscaler in `settings.toml` is set to `bilinear` (all 6 spatial Vulkan/Metal upscalers—FSR 1.0, NIS, CAS, Bicubic 5-Tap, Integer, Bilinear—are active; Windows/NVIDIA-only plugins DLSS 4, FSR 3.1, and XeSS 2 are reported as `[N/A]`).
- Standalone `.app` bundles explicitly route `SDL_VULKAN_LIBRARY` to `libvulkan.1.dylib` and `VK_ICD_FILENAMES` to a dynamically resolved `MoltenVK_icd.json` pointing to `Contents/Frameworks/libMoltenVK.dylib`.

---

## 3. CRI Sofdec / ADX Runtime Hooks (`src/game/hooks.cpp`)

1. **`sub_00406580` — CRI Sofdec Thread Priority Unlock Spin-Lock:**
   - After `Midway.sfd` finishes playback, CRI Sofdec loops endlessly logging `E02082301 : force unlocked.` while polling `GetThreadPriority(GetCurrentThread()) == 15` (`THREAD_PRIORITY_TIME_CRITICAL`).
   - **Fix:** Hook `sub_00406580` lowers `kernel::Current()->priority` from `>= 15` to `8` (`THREAD_PRIORITY_NORMAL`) before invoking `__imp__sub_00406580`.

2. **`sub_00428A90` — Null-Vtable Stream Query Guard:**
   - During cutscene/trailer teardown, `sub_00428A90` dereferences `[obj]->vtbl + 0x18` on a closed stream object (`vtbl == 0`), causing `SIGBUS` at guest offset `0x00000018`.
   - **Fix:** Hook validates `obj` and `vtbl` before calling `__imp__sub_00428A90`, returning `0xFFFFFFFF` (`-1`) safely when null.

3. **`sub_0040D3D0` — Zero-Sector Divide-by-Zero Guard:**
   - When transitioning from intro trailers into level loading, uninitialized stream sector sizes (`[handle + 0x20] == 0`) trigger an `idiv ecx` divide error at `0x0040D40A`.
   - **Fix:** Hook initializes zeroed sector fields (`+0x1C` and `+0x20`) to standard DVD/Xbox `2048` bytes (`0x800`) prior to execution.

---

## 4. Retina HiDPI UI Scaling (`src/common/settings_ui.cpp`)
- Scaled the F1/F2 ImGui live overlay theme, font (`FontGlobalScale = 2.0f`), and window bounds (`1840x1320`) under `#if defined(__APPLE__)` for crisp readability on 2x Retina displays.
