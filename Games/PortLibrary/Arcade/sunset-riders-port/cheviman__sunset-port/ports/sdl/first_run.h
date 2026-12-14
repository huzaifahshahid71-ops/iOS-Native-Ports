/**
 *    Name:        first_run.h
 *    Description: the first run: the game's assets pack out of the player's ROM set (first_run.c)
 *    Version:     0.1.0
 *    Created:     10-12-2026
 *    Modified:    10-12-2026
 *    Author:      Sebastian Toyos
 *
 *    license:BSD-3-Clause
 */
#ifndef SSRIDERS_PORT_FIRST_RUN_H
#define SSRIDERS_PORT_FIRST_RUN_H

#include <stddef.h>

/* On macOS the folder the .app is in (with its separator), where 'base' (SDL_GetBasePath) is its Resources: where a
   player puts the ROM set or the pack beside the game, as beside an executable elsewhere (outrunners-port's); the
   folder the player put it in when macOS runs it from a copy of its own (App Translocation). 0 elsewhere */
int app_folder(const char *base, char *folder, size_t size);

/* The pack 'pack' made from the player's ROM set, with no window: from 'given' (--game: its .zip, .7z or folder, or a
   folder with ssriders.zip or .7z in it; NULL for none), else from ssriders.zip, ssriders.7z or a folder rom/ in
   'base' (with its separator), 'beside' (the folder the .app is in on macOS; NULL elsewhere) or 'saves' (the folder of
   what the game keeps). 1 when the pack is written; 0, with what is wrong with a set found there in 'problem', which
   is empty when there is none */
int first_run_found(const char *given, const char *base, const char *beside, const char *saves, const char *pack,
	char *problem, size_t size);

/* As first_run_found, and where there is no set, a window with 'title' on it that asks for one to be dropped on it
   (a computer's). 'stale' is what is wrong with the pack found there before (NULL for none), shown too. 1 when the
   pack is written, 0 when the window is closed first */
int first_run(const char *title, const char *base, const char *beside, const char *saves, const char *pack,
	const char *stale, const char *given);

#endif
