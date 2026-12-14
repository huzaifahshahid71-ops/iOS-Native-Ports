#ifndef PORT_CLIP_H
#define PORT_CLIP_H

/* Clip that (Experimental: lab "clip_that"; the setting clip_that, Tools > Editors, off by default;
 * port/settings/features/clip_that.cpp, Aurora): while it is on, the last moments of play are kept in memory,
 * and one press saves them as a phone-ready video (H.264 and AAC in an MP4, the system's own encoder, as a
 * replay's video export: port/include/port/video_export.h) in the Videos folder's Paper Cut. It catches what a
 * replay can't after the fact: the Superguard nobody saw coming.
 *
 *  - The press: K, or Back + the left stick pressed in (Controls > Bindings: "Clip that"); the Start menu's
 *    Settings home has a Clip that key while it's on (a click or a tap: touch screens' way). The clip is of the
 *    moments before the press (or before the Start menu opened); the Start menu itself is never in it.
 *  - What is kept: the presented picture (as a screenshot has it, without Paper Cut's menus) about 30 times a
 *    second, made small (848x480, or 640x360 with less memory or on a phone) and packed, and the sound as it is
 *    heard; 30 seconds on a computer, 20 on a phone, fewer when the packed pictures fill the memory it may take.
 *    Off when the device is short of memory (port/include/port/mem_guard.h portMemGuardLow), online, in a
 *    replay's playback and while a replay is exported.
 *  - Saving: on a thread of its own, the game playing on (the keeping waits until it is done); a notice says
 *    where the file went, or why it couldn't be made (no system encoder: Linux without ffmpeg).
 *
 * Tests: $TTYD_CLIP_AT=<frame> presses it at that game frame; "[clip] ..." lines in the log. */

#ifdef __cplusplus
extern "C" {
#endif

/* the setting on and nothing in the way (not online, not in a replay, memory enough): the keeping runs */
int portClipActive(void);
/* the Start menu's key is shown (the setting on, its Lab on) */
int portClipShown(void);
/* saves the clip now: 1 begun, 0 not (a notice says why) */
int portClipNow(void);
/* shot_aurora.c, just before the game's frame is copied out: this frame's picture asked for, when it's time */
void portClipBeforeCopyDisp(void);
/* hw_pc.c (MusyX's PC layer, Aurora): each block of the device's sound as it is made (frames at rate, channels
 * interleaved: the first two are the front pair); NULL: nobody listening */
extern void (*portClipAudioTap)(const short* pcm, unsigned frames, int channels, int rate);

#ifdef __cplusplus
}
#endif

#endif
