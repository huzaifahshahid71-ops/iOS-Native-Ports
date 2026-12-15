# inFAMOUS 2 on iOS: what run.sh sets up on a Mac, as the app's built-in
# arguments and environment (Info.plist PS3Args / PS3Env; ps3ios_shell.m
# expands $DOCS and $LIBRARY, and Documents/env.txt / args.txt override).
#
# Device layout (Documents, visible in the Files app):
#   infamous2/vfs/PS3_GAME/...          the disc's PS3_GAME folder, with the
#                                       decrypted USRDIR/EBOOT.elf beside EBOOT.BIN
#   infamous2/vfs/dev_hdd0/             the game's HDD install, saves' parent
#   infamous2/dev_flash/                firmware files the runtime reads (fonts)
#   infamous2/gamedata/                 saves and settings
#   logs/                               one log per run
#
# The SPU light and SSAO jobs run on the GPU (about 5x the frame rate in
# gameplay on an M1: 9 -> 52 fps). PS3RECOMP_ENG_GPU_LIGHT names where each
# frame's normals and depth copies land in main memory, which depends on the
# executable (PS3RECOMP_ENG_WB_LOG=8 prints them); the AO texture is at VRAM
# 0x0F800000 in both. The job image ids and SSAO plugin addresses come from the
# lift (CMakeLists.txt).
set(PS3IOS_ARGS_XML "<string>$DOCS/infamous2/vfs/PS3_GAME/USRDIR/EBOOT.elf</string>")

set(_env
    PS3_VFS_ROOT        "$DOCS/infamous2/vfs"
    PS3_HDD0_ROOT       "$DOCS/infamous2/vfs/dev_hdd0"
    PS3_DEV_FLASH       "$DOCS/infamous2/dev_flash"
    PS3_GAMEDATA_ROOT   "$DOCS/infamous2/gamedata"
    PS3_OVERLAY_INI     "$DOCS/infamous2/overlay.ini"
    PS3_MODS_DIR        "$DOCS/infamous2/mods"
    # translated shaders, kept across runs (a first sight costs up to ~370 ms);
    # not in Caches, which iOS empties when storage runs low
    PS3_SHADER_CACHE    "$LIBRARY/Application Support/shader-cache"
    PS3_TITLE           "inFAMOUS 2"
    # No PS3_LANG: the console language is the device's (Settings > General >
    # Language; cellSysutil.c reads the preferred languages), as a PS3 set to
    # that language. Every language's subtitles are pushed (0.1 MB each); a
    # dub that is not on the device plays in English (ppu_fs_lang.h), the
    # menus, subtitles and movies stay the device's language. PS3_LANG=<code>
    # in Documents/env.txt picks another one.
    # Quiet log: with stderr in a file the runtime is verbose by default,
    # ~500 [WAIT]/[evt] lines a second written from the game's threads
    # through one lock (the Mac launcher sets the same for normal play).
    PS3_VERBOSE         "0"
    # The guest's usleep(3) polls (its main thread waiting on SPU jobs) sleep
    # at least 100 us: iOS honours a 3 us nanosleep, and the poll then holds a
    # performance core the SPU threads need (sys_timer.c)
    PS3_USLEEP_MIN_US   "100"
    # [prof] lines in the log: each busy thread's hottest functions, every
    # 10 s (ps3ios_shell.m; 25 Hz: each sample stops the threads it reads)
    PS3_IOS_PROF        "25"
    # MetalFX frame interpolation (iOS 26+): a generated picture between every
    # two the game renders. The camera comes from the GPU light job
    # (gpu_light.c, EU addresses by IF2_CAM_DELTA), the HUD is kept out of it
    # (the composite program that starts the 2D overlay). PS3_FLIP_DIV=0 holds
    # the game to an even 30 while that runs and it keeps up, so the screen
    # gets 60; scenes without a camera (2D menus, the 30 fps movies) run as
    # the game does, up to its 60 cap.
    # Off by default since build 17: real frames only ("Up to 30" in the
    # settings panel's Frame rate). The generated pictures between frames
    # flickered on effects and edges at the phone's 15 a second (build 16,
    # A/B on the phone); the panel's "30 (gen.)" turns it back on, live.
    PS3_FRAMEGEN        "0"
    PS3_FRAMEGEN_HUD_AFTER "136d0d1989147bd8"
    PS3_FLIP_DIV        "0"
    # A steady 30 on screen: in play the game renders exactly 15 and frame
    # generation shows a picture between each two (the phone renders 14-21 in
    # play, so 30 rendered cannot hold); menus and movies render 30. Every
    # picture stays at least 33.3 ms (presentDrawable:afterMinimumDuration:).
    # [display] lines in the log measure what reached the screen.
    PS3_FPS_LOCK        "30"
    PS3_DISPLAY_FPS     "30"
    # Internal resolution 0.75 (960x540): the phone's GPU took 32-42 ms a
    # gameplay frame at 1280x720 (an M1 13-29); every target, copy and resolve
    # shrinks with it (~40% less GPU time on the M1). Core Animation scales the
    # picture to the screen. The settings panel (the slider button under
    # SELECT/START) and the in-game menu choose 50..100%; env.txt wins.
    PS3_RES_SCALE       "0.75"
    # ...upscaled to the screen's own pixels by MetalFX's spatial scaler (the
    # drawable takes the screen's size; ~1 ms of GPU). Both are defaults the
    # settings panel and the in-game menu override (PS3_ENV_DEFAULTS); a line
    # in env.txt overrides those.
    PS3_UPSCALE         "metalfx"
    # ...to at most twice the picture; Core Animation scales the rest of the
    # way for free. The full 2867x1320 output and the passes after it were
    # GPU time, i.e. heat, which the phone takes back as frame rate within a
    # minute of play (27-29 fps cool, 20-22 throttled, build 16).
    PS3_UPSCALE_MAX     "2"
    # The whole screen, no black bars: the game's cameras built for the
    # screen's shape (hor+: the same height of view, more at the sides;
    # game_patches.cpp, BCES01143 and NPUA80638 addresses) and every target
    # that much wider. "screen" is the device's own shape in landscape (the
    # shell resolves it: 2868:1320 on a 16 Pro Max); the settings panel's
    # "Fill the screen" switch and env.txt choose 16:9 instead. The HUD keeps
    # 16:9 in the middle: everything the game draws after its composite
    # program is the HUD (the same boundary frame generation uses).
    PS3_ASPECT          "screen"
    PS3_ASPECT_HUD_AFTER "136d0d1989147bd8"
    # Anisotropic filtering: the ground and walls seen at a slant keep their
    # detail instead of smearing into a blur that crawls as the camera moves.
    PS3_ANISO           "4"
    # SMAA before the upscale: the scaled-down picture's stair-stepped edges
    # (railings, wires, rooftops) are what crawled and sparkled as the camera
    # moved, and MetalFX's spatial scaler wants anti-aliased input. SMAA, not
    # FXAA: it leaves the HUD's text sharp.
    PS3_AA              "smaa"
    # The SPU threads one QoS class under the PPU main and RSX threads: with
    # all of them equal the two serial threads ran mostly on the efficiency
    # cores (build 8: ~2.4x an M1's CPU time per frame for the same work)
    PS3_SPU_QOS         "initiated"
    # Metal encoding on its own thread, overlapped with the RSX thread's next
    # frame (~1.5 s of every 10 s of the RSX thread in gameplay on an M1)
    PS3RECOMP_METAL_ENCODE_THREAD "1"
    # [rsx present] lines every 10 s: GPU ms per frame and the RSX thread's
    # waits for the GPU (write-backs, readbacks); [rsx framegen] lines too
    PS3RECOMP_ENG_FPSLOG "1"
    # the frame rate in the top-left corner (on screen, and rendered in
    # brackets when frame generation adds pictures); PS3_IOS_FPS=0 in env.txt hides it
    PS3_IOS_FPS         "1"
    GCM_SEMA_ACQUIRE    "1"
    GCM_SEMA_ACQUIRE_MS "200"
    GCM_PARK_GRACE_MS   "1000"
    # 2 performance + 4 efficiency cores: the frame loop (FIFO walk, draw
    # encode, present) and the hot guest threads ask for performance cores
    PS3_QOS             "1"
    PS3_HOT_QOS         "1"
    PS3RECOMP_ENG_GPU_SSAO "0F800000")
if(IF2_EXE STREQUAL "BCES01143-01.00")
    list(APPEND _env PS3RECOMP_ENG_GPU_LIGHT "06FF3B80:07377B80")
else()
    list(APPEND _env PS3RECOMP_ENG_GPU_LIGHT "07000B80:07384B80")
endif()
set(PS3IOS_ENV_XML "")
list(LENGTH _env _n)
math(EXPR _last "${_n} - 1")
foreach(_i RANGE 0 ${_last} 2)
    math(EXPR _j "${_i} + 1")
    list(GET _env ${_i} _k)
    list(GET _env ${_j} _v)
    string(APPEND PS3IOS_ENV_XML "<key>${_k}</key><string>${_v}</string>")
endforeach()

set(PS3IOS_BUNDLE_ID   "com.devz.infamous2" CACHE STRING "iOS bundle identifier")
set(PS3IOS_BUNDLE_NAME "inFAMOUS 2"         CACHE STRING "iOS app name")
