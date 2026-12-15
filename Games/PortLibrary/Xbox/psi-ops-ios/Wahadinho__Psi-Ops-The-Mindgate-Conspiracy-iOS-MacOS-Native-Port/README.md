# Psi-Ops: The Mindgate Conspiracy — macOS & iOS (`arm64`) Recompilation Port

> **Upstream Project & Credits:** This repository is a **macOS (Apple Silicon) & iOS / iPadOS (`arm64`) port fork** of the original [**Psi-Ops-The-Mindgate-Conspiracy-ReComp**](https://github.com/Anthonyp85/Psi-Ops-The-Mindgate-Conspiracy-ReComp) project created by [**Anthonyp85**](https://github.com/Anthonyp85). Huge thanks and full credit to **Anthonyp85** for the foundational Xbox static recompilation, `XboxXBERecomp` runtime, Vulkan/D3D12 graphics backend, 1:1 mouse/keyboard input pipeline, and read-only XISO loader that made these Apple platform ports possible.


Static Xbox (`default.xbe`) recompilation port of **Psi-Ops: The Mindgate Conspiracy** running natively on **macOS (Apple Silicon)** and **iOS / iPadOS (`arm64`)** via **SDL3**, **Vulkan 1.2**, and **MoltenVK**.

---

## Documentation (Root)

* **[`IOS_PORT_POSTMORTEM.md`](./IOS_PORT_POSTMORTEM.md)** — Complete, detailed technical post-mortem and troubleshooting log of all iOS/iPadOS fixes (MoltenVK static linking, main-thread UIKit surface creation, CPU BC1/BC2/BC3 -> BGRA8 texture decompression, Apple *Files* `~/Documents` sandbox integration, `LiquidGlassGamepad` touch overlay, Apple Game Mode, iPadOS screenshot/rotation fixes, and zero-stretch 4:3 / 16:9 aspect handling).
* **[`MACOS_PORT_GUIDE.md`](./MACOS_PORT_GUIDE.md)** — Build instructions, dependencies, and standalone `.app` packaging guide for macOS Apple Silicon (`arm64`).

---

## Key Platform Features

### macOS (`arm64`)
* Native Apple Silicon (`arm64`) binary with bundled `MoltenVK` and `SDL3`.
* Pre-warmed AOT shader/PSO cache (`vk_shaders.bin`) for stutter-free rendering.
* Full support for Xbox/PlayStation controllers and mouse/keyboard bindings.

### iOS & iPadOS (`arm64`)
* **Apple Game Mode** enabled (`GCSupportsGameMode = true`, `LSApplicationCategoryType = public.app-category.action-games`).
* **Apple *Files* App Integration (`~/Documents`):** Drop your retail `.xiso.iso` image directly into **Files -> On My iPad / On My iPhone -> Psi-Ops**; no jailbreak or custom file picker required.
* **Hardware-Compatible Texture Pipeline:** Automatic CPU DXT1/DXT3/DXT5 (`BC1`–`BC3`) to `BGRA8` decompression for Apple A-series GPUs.
* **`LiquidGlassGamepad` Virtual Controller:** Built-in translucent touch overlay with customizable button layout (`Touch` editor), `Hide` toggle, and pass-through support for the in-game `OPT` settings menu.
* **Adaptive Aspect Ratio:** Unstretched `4:3` presentation on iPad (`2360x1640`) and native `16:9` widescreen on iPhone (`19.5:9`).
