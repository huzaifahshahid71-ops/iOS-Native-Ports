# Saving a replay as a video

A [replay](REPLAYS.md) can be saved as a video file to share: **Settings > Tools > Practice states > Replays**, pick one,
choose **720p** or **1080p** and press **Export video**. It works the same by controller, keyboard, mouse and
touch (the page's own navigation, its buttons).

## What happens

The game starts again and plays the replay, as **Play** does (its settings, card, start save, clock and
input), but as fast as the computer can encode it: vsync is off and the frames aren't paced to the clock, so
a quick computer exports faster than real time and a slow one at its own pace. No frame is ever dropped: when
the encoder falls behind, the game waits for it.

The window shows the export's progress instead of the game: the frame it is on, how many times real time it
runs, the encoder, and **Cancel**. **Esc**, **B** (the controller's back button) or **Cancel** stops it, and
the partial file is removed. Either way the game then starts again as it was before, and the Replays section
(and a notice over the game) says where the video went, with **Open the videos folder** on desktop.

- **Where:** the Videos folder's `Paper Cut` folder (`<user>/Videos` on phones and tablets, and when
  `TTYD_USER_DIR` is set), named `<replay name> <date>.mp4`.
- **The picture:** the game's picture as it is shown, with the picture filters and photo mode's look, never
  Paper Cut's menus or labels, scaled into 1280x720 or 1920x1080 with its shape kept (black bars on the
  sides of a 4:3 picture). It is read from the presented picture, so a larger window gives a sharper video
  at 1080p.
- **The frames:** exactly the replay's frames, at the game's field rate: 60 frames a second (50 for the
  European release in its 50 Hz mode). A frame the game didn't draw repeats the one before, as the screen
  would.
- **The sound:** the game's mix (music, effects, the player's own music, Paper Mario 64's sounds), before the
  speaker and headphone options, at the music, effect and ambience volumes set (the master volume is left
  out), resampled from MusyX's 32 kHz to 48 kHz stereo. The speakers are silent while exporting.

Not during online play (a replay can't start there either), and not while recording. Phones and tablets
can't start themselves again, so the button is greyed there, as **Play** is.

## Encoders

Paper Cut ships no video encoder: it uses the one the operating system has, so no codec's licence or patents
come with Paper Cut.

| System | Encoder | File |
|---|---|---|
| Windows | Media Foundation's H.264 and AAC encoders (the graphics card's own H.264 encoder when it offers one) | MP4 |
| macOS, iOS | AVFoundation (`AVAssetWriter`; H.264 through VideoToolbox, AAC) | MP4 |
| Android | MediaCodec (the device's H.264 and AAC encoders) and MediaMuxer, through the NDK | MP4 |
| Linux | a system `ffmpeg`, when one is found (`$TTYD_FFMPEG`, else `ffmpeg` on the `PATH`), run as a separate program with whatever encoders it was built with | MP4 |
| Anywhere none can be used | a lossless PNG sequence (`frame_000000.png` on) and `audio.wav`, in a folder named as the video | PNG + WAV |

Windows "N" editions have no Media Foundation encoders until the Media Feature Pack is installed; they get
the PNG sequence. A PNG sequence and its WAV can be made into a video with any editor, or with ffmpeg:
`ffmpeg -framerate 60 -i frame_%06d.png -i audio.wav -c:v libx264 -pix_fmt yuv420p -c:a aac out.mp4`.

Bit rates: 8 Mbit/s at 720p and 18 Mbit/s at 1080p for the picture, 192 kbit/s for the sound.

## Code

- `port/settings/features/video_export.cpp`: the export's run (its start from the restart's environment, the
  pictures and sound queued, the worker thread that scales, resamples and encodes, the progress, the cancel,
  the end), the PNG sequence, and `portVideoRgbaToNv12`.
- `port/settings/features/video_encoder_mf.cpp` (Windows), `port/apple/video_apple.m` (macOS, iOS),
  `port/settings/features/video_encoder_android.cpp` (Android), `port/settings/features/video_encoder_ffmpeg.cpp`
  (Linux's system ffmpeg): the encoders, behind `PortVideoEncoder` (`port/include/port/video_export.h`).
- `port/settings/features/replay.cpp`: the button, the restart (`TTYD_REPLAY_PLAY`, `TTYD_VIDEO_EXPORT`,
  `TTYD_VIDEO_HEIGHT`) and the result after it (`TTYD_VIDEO_DONE`).
- `port/src/aurora/shot_aurora.c` asks for each frame's picture (`aurora_capture_picture`) just before the
  game copies it out; `libs/musyx/src/musyx/runtime/hw_pc.c` hands each 5 ms quantum of the mix to the export
  (`portVideoAudioTap`); `port/src/aurora/speed_aurora.c` runs the playback unpaced.

## Tests

- `TTYD_VIDEO_EXPORT=<file.mp4>` with `TTYD_REPLAY_PLAY`: export that replay (`TTYD_VIDEO_HEIGHT=720` or
  `1080`). With `TTYD_REPLAY_EXIT` the program ends once the file is written (0), or cancelled or failed (6),
  `[video] done: N frames, WxH at F fps, ...` in the log.
- `TTYD_VIDEO_ENCODER=png` (or `ffmpeg`, or `system`): that encoder only (then the PNG sequence).
- `TTYD_VIDEO_CANCEL_AT=N`: cancelled at the replay's frame N, as Esc would.
- testpass group `video_export`: `video_export_record` records 360 frames; `video_export_mp4` exports them at
  720p and checks the MP4 (exactly 360 frames over 6 s at 1280x720, and a sound track as long);
  `video_export_png` the PNG sequence at 1080p (360 frames of 1920x1080, 6 s of 48 kHz stereo);
  `video_export_cancel` that a cancel leaves nothing behind (testpass's `video_check`).
