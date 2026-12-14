/**
 *    Name:        music.h
 *    Description: the songs' Standard MIDI Files back into the sound program's music (runtime/src/music.c)
 *    Version:     0.1.0
 *    Created:     08-12-2026
 *    Modified:    08-12-2026
 *    Author:      Sebastian Toyos
 *
 *    license:BSD-3-Clause
 *    The way back of tools/sound_music.py (its rebuild and read, and tools/core/midi.py's parse, driver_tracks and
 *    Rebuilt): the song table's entries, the songs' headers and tracks, and the tracks' bytes no song plays, by
 *    their places in the Z80's program (game/data.h's game_sound, 0000-EFFF).
 */
#ifndef SSRIDERS_MUSIC_H
#define SSRIDERS_MUSIC_H

#include <stddef.h>
#include <stdint.h>

/* the sound program's places */
#define MUSIC_SPACE 0x10000u

/* What the way back needs of the other assets: the places by name (the sound data's layout: NAME or NAME+0xN) and
   octave_steps' 8 bytes (the sound program's 195D) */
typedef struct
{
	int (*place_of)(void *host, const char *name, uint32_t *place);         /* NAME or NAME+0xN; 0: none */
	void (*name_of)(void *host, uint32_t place, char *text, size_t size);   /* a place's name, for what fails */
	void *host;
	const uint8_t *octave_steps;
} music_places;

/* The songs' MIDI files that 'folder'/music.txt lists, back into the music's bytes: 'image' and 'given'
   (MUSIC_SPACE each, by place; 'given' 1 for each byte a file gives) take them; NULL, or what failed (a byte two
   places give differently fails) */
const char *music_read(const char *folder, const music_places *places, uint8_t *image, uint8_t *given);

#endif
