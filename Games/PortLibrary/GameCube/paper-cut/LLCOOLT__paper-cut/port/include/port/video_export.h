#ifndef PORT_VIDEO_EXPORT_H
#define PORT_VIDEO_EXPORT_H

/* A replay saved as a video file (docs/VIDEO_EXPORT.md), for sharing.
 *
 * The Replays section's "Export video" (port/settings/features/replay.cpp) starts the game again playing the
 * replay, as Play does, with $TTYD_VIDEO_EXPORT (the file) and $TTYD_VIDEO_HEIGHT (720 or 1080). The playback
 * then runs as fast as the encoder takes it (vsync off, no frame pacing: speed_aurora.c), the window covered by
 * the export's progress (the game's picture under it is never what is captured: that is read back from the
 * presented picture, aurora_capture_picture, without Paper Cut's menus). Each frame's picture is scaled into
 * 1280x720 or 1920x1080 (the picture's shape kept, black bars round it) and the game's sound taken from the
 * mixer (MusyX's 32 kHz quantum, hw_pc.c, resampled to 48 kHz), both handed to an encoder on a thread of its
 * own: the system's (Media Foundation on Windows, AVFoundation on macOS and iOS, MediaCodec on Android; on Linux
 * a system ffmpeg when one is found), never one shipped with Paper Cut; where none can be had, a lossless PNG
 * sequence and a WAV file in a folder of the same name. The video has the replay's frames exactly, at the
 * game's field rate (60, or PAL's 50 Hz mode's 50). Esc, B or the Cancel button stops it (the partial file
 * removed); either way the game then starts again as it was before. Not online (a replay can't start there).
 *
 * port/settings/features/video_export.cpp (Aurora builds). */

#include <stddef.h>

#ifdef __cplusplus
extern "C" {
#endif

/* exporting a replay to a video this run */
int portVideoExporting(void);
/* speed_aurora.c: while exporting, the playback runs this many times faster (the encoder's pace holds it) */
int portVideoExportSpeed(void);
/* shot_aurora.c: just before the game's frame is copied out (GXCopyDisp): this frame's picture asked for */
void portVideoExportBeforeCopyDisp(void);
/* shot_aurora.c: once a retrace, the export's state moved on (its end, its finish) */
void portVideoExportFrame(void);

/* replay.cpp, at start-up once the playback has begun: $TTYD_VIDEO_EXPORT's export begun (name: the replay's,
 * shown with the progress); 0 when it isn't asked */
int portVideoExportStartup(const char* name);
/* replay.cpp: Esc, B (the replay's stop) or Cancel: the export stopped, its file removed */
void portVideoExportCancel(void);
/* where videos go: the Videos folder's Paper Cut (the user folder's Videos with $TTYD_USER_DIR set, and on
 * phones) */
const char* portVideoFolder(void);

/* hw_pc.c (MusyX's PC layer, Aurora): each 5 ms quantum of the mix as it is made (160 stereo frames at 32 kHz),
 * on the game's thread in a replay's lockstep; NULL: nobody listening */
extern void (*portVideoAudioTap)(const short* stereo, unsigned frames);

/* --- the encoders (video_export.cpp's side of them) ---
 * An encoder takes the frames in order (rgba: width x height, 4 bytes a pixel, rows top to bottom, alpha
 * ignored) and the sound (48 kHz, 16-bit stereo, interleaved) as it comes, both on the export's own thread;
 * every call returns 0 on failure (err set). close(keep 0) leaves no file behind. */
typedef struct PortVideoEncoder {
    void* self;
    int (*video)(void* self, const unsigned char* rgba, unsigned index);
    int (*audio)(void* self, const short* stereo, unsigned frames);
    int (*close)(void* self, int keep, char* err, size_t errSize);
    const char* name; /* said in the log and the result ("Media Foundation") */
} PortVideoEncoder;

#define PORT_VIDEO_AUDIO_RATE 48000

/* rgba (width x height, both even) as NV12 into nv12 (width * height * 3 / 2 bytes): BT.709, the video range
 * (16-235), the chroma of each 2x2 block averaged. The encoders that take YUV (Media Foundation, MediaCodec). */
void portVideoRgbaToNv12(const unsigned char* rgba, int width, int height, unsigned char* nv12);

/* the system's MP4 encoder (H.264 and AAC) into path: 1 with *out set, 0 when there is none (err says why).
 * Windows: video_encoder_mf.cpp; macOS and iOS: port/apple/video_apple.m; Android: video_encoder_android.cpp;
 * Linux: none (video_export.cpp tries a system ffmpeg next). */
int portVideoEncoderSystem(PortVideoEncoder* out, const char* path, int width, int height, int fps, char* err,
                           size_t errSize);
/* a system ffmpeg's (video_encoder_ffmpeg.cpp): $TTYD_FFMPEG or ffmpeg on the PATH, run as a separate program */
int portVideoEncoderFfmpeg(PortVideoEncoder* out, const char* path, int width, int height, int fps, char* err,
                           size_t errSize);

#ifdef __cplusplus
}
#endif

#endif
