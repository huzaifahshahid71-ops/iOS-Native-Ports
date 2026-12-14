/* The remake's sound tables, read at run time from the player's own remake files (remake_sound_tables_pc.c): the
   room-effect presets' names (sound/data/data_sndSystem.elf), the preset each room plays (the room table), the
   music's tables and the voice names (sound/data/voice/data_sound_*.elf). Nothing of them ships. */
#ifndef PORT_REMAKE_REVERB_DATA_H
#define PORT_REMAKE_REVERB_DATA_H

/* Reads the tables once (from the cache in the user folder when the files haven't changed, else from the remake's
   files, then writes the cache). 1 when there are tables, 0 none (no remake files, or no Zstandard in this build).
   Game thread. */
int rvDataLoad(void);
/* 1 while they are being made (the names first, then the tables, on their own threads): tests wait for them
   (music_pc.c's tour), so a file's table volume and stems don't come in partway through a judged track */
int rvDataBusy(void);
/* 1 once they were tried and can't be made (the folder has no sound data: a stream folder alone) */
int rvDataFailed(void);

/* (after rvDataLoad) the preset playing in a room, by its map name, or the preset named name; -1 none */
int rvDataRoomPreset(const char* room);
int rvDataPresetNamed(const char* name);
/* a preset's name ("" none) */
const char* rvDataPresetName(int preset);

/* The music's (remake_music_pc.c), read with the rest: the stems a file plays with (i < rsStemCount(): the file,
   the member and its volume over the file's; by file), a file's own volume over the remake's usual one (1 none), and
   the ducking: a file's duck (0 none; its kind, volume, fade and the way back's fade), the kinds a sound fires, how
   many kinds there are */
int rsStemCount(void);
const char* rsStem(int i, const char** member, float* volume);
float rsFileVolume(const char* file);
int rsDuckMusic(const char* file, int* kind, float* volume, float* fadeMs, float* backMs);
unsigned rsDuckKindsFor(const char* sound);
int rsDuckKinds(void);

/* (after rvDataLoad) a named value of the remake's sound (data_sndSystem.elf's named values: the battle menu's two waits and its crossfade, the ones remake_sound_tables_pc.c reads), fallback when the
   tables lack it */
float rsDefine(const char* name, float fallback);

/* (after rvDataLoad) the sound a remake voice name plays when the archive files it under another name (the voice
   files' s_voiceData: name +0x08, sound +0x38; a list voice's, s_seqVoiceData, its first member's that isn't a
   rumble), NULL none. One step: the sound may be another voice's name, so callers follow it until the archive has
   the name. */
const char* rsVoiceSound(const char* name);

#endif
