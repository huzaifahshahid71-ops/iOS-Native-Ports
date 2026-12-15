#ifndef PORT_SPEECH_H
#define PORT_SPEECH_H

/* Text to speech (Accessibility > Read text aloud;
 * port/settings/features/speech.cpp): the game's message windows read page by
 * page as they show, and the Start menu's help line and Settings rows as the
 * cursor moves, by the system's own voice (Windows' SAPI, Apple's
 * AVSpeechSynthesizer, Android's TextToSpeech, Linux's speech-dispatcher).
 * A new page, a closed window or a new menu line cuts off what was being said. */

#ifdef __cplusplus
extern "C" {
#endif

/* msgdrv.c: a message window opened with its text (the game's own, tags and
 * all), more text added to it, the page it shows now and who says it (the
 * speaking NPC's name in the message data, or NULL), and its closing. The
 * pages go to text to speech and the message log alike
 * (port/settings/features/message_text.cpp). */
void portSpeechMessage(const void* window, const char* text);
void portSpeechAppend(const void* window, const char* text);
void portSpeechPage(const void* window, int page, const char* speaker);
void portSpeechClosed(const void* window);
/* msgdrv.c, each frame a message window (a speech bubble, a sign) runs; and whether one ran in the last two
 * frames: the modes' lines at the top of the picture step aside while one is up (port/overlay_place.h) */
void portSpeechWindowSeen(void);
int portSpeechWindowUp(void);
/* msgdrv.c: nonzero while the message log is open (port/settings/features/message_log.cpp): the speech windows
 * and their choices aren't drawn (the log shows their text; they'd peek round it) */
extern int gPortMsgWindowsHidden;
/* win_root.c, pause_settings_aurora.c: a menu's help line (the game's text,
 * or the port's English), read when it changes */
void portSpeechMenu(const char* text);
/* the next portSpeechMenu line is said even when it is the one said last (battle_seq_command.c: a target select
 * opened again on the target it left, which a player coming back to it must hear again) */
void portSpeechMenuAgain(void);
/* text (the game's encoding) said now, cutting off what was being said, whether Read text aloud is on or not: a
 * reading the player asked for (Find your way by sound's "Where am I?", port/include/port/sound_guide.h). Aurora
 * builds only (port/settings/features/speech.cpp). */
void portSpeechSay(const char* text);
/* the voice is still saying what it was given (Pages that turn themselves wait for it; 0 on headless) */
int portSpeechBusy(void);

#ifdef __cplusplus
}
#endif

#endif
