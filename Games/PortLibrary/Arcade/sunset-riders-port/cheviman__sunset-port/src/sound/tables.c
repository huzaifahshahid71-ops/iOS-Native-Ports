/**
 *    Name:        tables.c
 *    Description: the tables the sound program reads by name, which the board sets, and the registers it keeps
 *    Version:     0.1.0
 *    Created:     29-11-2026
 *    Modified:    09-12-2026
 *    Author:      Sebastian Toyos
 *
 *    Sunset Riders (arcade, Konami 1991): the Z80 sound program decompiled into C by
 *    tools/decompile_sound.py, with the names of sound_symbols.txt.
 */
#include "sound.h"

/* registers the whole program keeps */
uint16_t bc_alt;
uint16_t de_alt;
uint16_t hl_alt;
uint8_t a_alt;

const void *rom_161C_data;
const void *key_codes_data;
const void *volume_steps_data;
const void *octave_steps_data;
const void *carrier_masks_data;
const void *track_commands_2_data;
const void *track_commands_data;
const void *effect_carrier_masks_data;
const void *fm_voice_pointers_data;
const void *pcm_pitches_data;
const void *pcm_volume_steps_data;
const void *track_commands_3_data;
const void *pcm_sample_pointers_data;
const void *pcm_drum_kits_data;
const void *fm_shapes_data;
const void *pcm_shapes_60_data;
const void *pcm_shapes_5e_data;
const void *pcm_shapes_62_data;
const void *song_pointers_data;
const void *effect_pointers_data;
const void *effect_fm_voice_pointers_data;

/* the tables the game loads from its assets: their names, addresses and pointers */
const sound_table sound_tables[] =
{
	{ "rom_161C", 0x161Cu, &rom_161C_data },
	{ "key_codes", 0x161Eu, &key_codes_data },
	{ "volume_steps", 0x1697u, &volume_steps_data },
	{ "octave_steps", 0x195Du, &octave_steps_data },
	{ "carrier_masks", 0x1B5Fu, &carrier_masks_data },
	{ "track_commands_2", 0x1C05u, &track_commands_2_data },
	{ "track_commands", 0x2417u, &track_commands_data },
	{ "effect_carrier_masks", 0x251Bu, &effect_carrier_masks_data },
	{ "fm_voice_pointers", 0x25BBu, &fm_voice_pointers_data },
	{ "pcm_pitches", 0x460Fu, &pcm_pitches_data },
	{ "pcm_volume_steps", 0x482Cu, &pcm_volume_steps_data },
	{ "track_commands_3", 0x4C33u, &track_commands_3_data },
	{ "pcm_sample_pointers", 0x4FD3u, &pcm_sample_pointers_data },
	{ "pcm_drum_kits", 0x503Fu, &pcm_drum_kits_data },
	{ "fm_shapes", 0x55B9u, &fm_shapes_data },
	{ "pcm_shapes_60", 0x55D9u, &pcm_shapes_60_data },
	{ "pcm_shapes_5e", 0x55F9u, &pcm_shapes_5e_data },
	{ "pcm_shapes_62", 0x5603u, &pcm_shapes_62_data },
	{ "song_pointers", 0x5735u, &song_pointers_data },
	{ "effect_pointers", 0x594Au, &effect_pointers_data },
	{ "effect_fm_voice_pointers", 0x6531u, &effect_fm_voice_pointers_data },
};

const size_t sound_table_count = 21;
