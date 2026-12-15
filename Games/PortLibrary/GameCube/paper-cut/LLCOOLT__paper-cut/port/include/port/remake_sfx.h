#ifndef PORT_REMAKE_SFX_H
#define PORT_REMAKE_SFX_H

/* Remake sound effects (port/src/common/remake_sfx_pc.c; Experimental, with the remake's soundtrack): with a
 * Switch remake folder linked (the remake music's, port/include/port/remake_music.h) that has sound/sound.bfsar,
 * and "remake_sfx_on" on (the default), the game's sound effects the remake has its own of play as the remake's,
 * read from the player's own files on this device (port/include/port/nx_sound_archive.h; nothing is copied or
 * kept). The remake look held (port/include/port/remake_toggle.h: Console-accurate mode or the live GameCube
 * look) plays the game's.
 *
 * As Paper Mario 64's sounds do (port/include/port/pm64_sfx.h): pmario_sound.c arms each effect slot as it queues
 * a sound. Where the remake has that sound, the game's still runs on its slot (its timing, fades, 3D volume and
 * pan, stops) but silently, and the remake's wave follows that slot's volume and pan; a looping remake wave loops
 * until the slot ends. Where it has none, the game's plays as before, logged once per sound:
 *   [remake sfx] SFX_X -> #h...          (the remake's plays: its sound's key, port/remake_names.h)
 *   [remake sfx] SFX_X: the game's (...)  (no counterpart, or its wave can't be read)
 * $TTYD_REMAKE_SFX_LOG=1 logs every sound played. $TTYD_REMAKE_SFX=1 turns it on without the setting.
 *
 * The pairs: a table of the game's sound names and the remake's (its names kept as keys, port/remake_names.h), then
 * the remake's own name for the game's (SFX_X as SE_X). A Paper Mario 64 sound armed on the slot wins. Only the
 * sound changes: online and replays play the same. The remake's recorded cutscene streams (in sound/stream) play
 * through the remake music's stream reader, decoded whole like a wave. Ambience: the game's ENV sets are made of
 * SFX_AMB_* parts on effect slots, so each part plays as the remake's room loop for it. */

#ifdef __cplusplus
extern "C" {
#endif

/* The pairs (port/src/common/remake_sfx_pairs_pc.c): the game's sound and the remake's (a key: rtNameOf it); the
 * blips: a speaker's model name prefix and the remake's blip (a key) */
typedef struct PortRemakeSfxPairRow {
    const char* gc;
    const char* remake;
} PortRemakeSfxPairRow;
extern const PortRemakeSfxPairRow kPortRemakeSfxPairs[];
extern const int kPortRemakeSfxPairCount;
extern const PortRemakeSfxPairRow kPortRemakeSfxBlips[];
extern const int kPortRemakeSfxBlipCount;

/* Text blips (msgdrv.c, as it plays one): the speaking NPC's name (NULL: a sign or the game talking). The next
 * SFX_MESSAGE1_1 plays as that speaker's remake blip when the table has their model. */
void portRemakeSfxSpeaker(const char* npcName);

/* "remake_sfx_on" on (or $TTYD_REMAKE_SFX), the look not held, and the folder's sound archive read */
int portRemakeSfxActive(void);
/* the remake's sounds chosen and its folder linked (the archive not opened: sfx_levels_pc.c's start asks) */
int portRemakeSfxWanted(void);
/* the remake's sound name for the game's sound name, or NULL (the table, then the remake's own name) */
const char* portRemakeSfxPair(const char* gcName, char* buf, unsigned bufSize);

/* Game thread, pmario_sound.c (the same calls as pm64_sfx.h's): a sound named name (list index) queued on effect
 * slot (0..39) with serial */
void portRemakeSfxArm(int slot, unsigned serial, const char* name, int index);
/* As the slot's sound starts: cat is the category it starts in (PORT_MIX_SILENT: Paper Mario 64's took it); the
 * category to use (PORT_MIX_SILENT when armed) */
int portRemakeSfxCategory(int slot, unsigned serial, int cat);
/* Each frame, each live slot after the game set its volume (0-127) and pan (0-127) */
void portRemakeSfxSlot(int slot, unsigned serial, int volume, int pan);
/* The slot's sound was stopped (psndSFXOff) */
void portRemakeSfxOff(int slot);
/* Once a frame, after the slots */
void portRemakeSfxFrame(void);
/* Audio thread: adds the remake's sounds to frames stereo 32 kHz frames */
void portRemakeSfxMix(short* out, unsigned frames);

#ifdef __cplusplus
}
#endif

#endif
