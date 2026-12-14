# Changelog

## 1.0.0 (build 3)

First release.

- SEGA Superstars Tennis (Xbox 360) on iPhone and iPad, recompiled with the iOS port of ReXGlue and drawn through Vulkan on Metal (MoltenVK). iOS 15 or later.
- Direct Xbox 360 ISO/XISO loading with **Choose ISO**, or extracted disc files in the app's `game` folder.
- Matches at up to 60 FPS, capped at 60. CPU readback of the shaders' memory exports is off by default: it made the GPU thread wait for the GPU 30-50 times a frame (12-14 FPS in a match on an iPhone 14 Pro Max).
- The game's busy waits (Direct3D's wait for the GPU, the audio threads' barrier) sleep briefly instead of spinning a core, which keeps the phone cooler during long sessions.
- The picture stays landscape and sharp after Notification Center, Control Center, screenshots and app switches. iOS lays the window out in portrait for its background snapshot, and the swap chain used to stay portrait afterwards.
- On-screen touch controls when no controller is connected; MFi, Xbox and PlayStation controllers.
- Pause and resume on app switches and locking; game language from the device; shader and pipeline caches kept across launches; Apple Game Mode.
