/**
 *    Name:        rom_pack.c
 *    Description: the makers' assets pack (ssriders.assets) out of the player's ROM set, as the computer's
 *                 first run makes it
 *    Version:     0.1.0
 *    Created:     10-12-2026
 *    Modified:    10-12-2026
 *    Author:      Sebastian Toyos
 *
 *    license:BSD-3-Clause
 *    The first run's own step (ports/sdl/first_run.c), with the ROM set given: its .zip, its .7z or its
 *    folder of files, read into the program's data and written as the pack the devices' builds read.
 */
#include "rom_pack.h"

#include "first_run.h"

#include <stdio.h>

const char *rom_pack_make(const char *rom, const char *pack)
{
	static char problem[512];

	if (first_run_found(rom, NULL, NULL, NULL, pack, problem, sizeof(problem)))
		return NULL;
	return problem[0] ? problem : "the ROM set is not there";
}
