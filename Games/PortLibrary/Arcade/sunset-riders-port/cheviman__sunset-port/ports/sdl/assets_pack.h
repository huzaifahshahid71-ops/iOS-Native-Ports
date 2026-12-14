/**
 *    Name:        assets_pack.h
 *    Description: the assets pack and the ROM set's load, as the window port calls them (simpsons-port's names, its
 *                 runtime/include/game/assets.h)
 *    Version:     0.1.0
 *    Created:     10-12-2026
 *    Modified:    10-12-2026
 *    Author:      Sebastian Toyos
 *
 *    license:BSD-3-Clause
 *    The runtime gets them with the pack (runtime/src/assets_pack.c, assets_layout.c), declared in game/assets.h.
 *    Where it declares them it names the pack (GAME_ASSETS_PACK_FILE), and these are left out; the window does not
 *    link without the runtime's.
 */
#ifndef SSRIDERS_PORT_ASSETS_PACK_H
#define SSRIDERS_PORT_ASSETS_PACK_H

#include "game/assets.h"

#ifndef GAME_ASSETS_PACK_FILE

#include <stddef.h>
#include <stdint.h>

#define GAME_ASSETS_PACK_FILE "ssriders.assets"

/* The board's memories the assets fill (game/data.h's regions) */
typedef enum
{
	GAME_ASSETS_PROGRAM,        /* game_program: the 68000 program's data */
	GAME_ASSETS_SOUND,          /* game_sound: the Z80 program's data and music */
	GAME_ASSETS_TILES,          /* game_tiles: the K052109's tiles */
	GAME_ASSETS_SPRITES,        /* game_sprites: the K053245's sprites */
	GAME_ASSETS_SAMPLES,        /* game_samples: the K053260's samples */
	GAME_ASSETS_EEPROM,         /* game_eeprom: the ER5911's contents as the board leaves the factory */
	GAME_ASSETS_REGIONS
} game_assets_region;

/* Where a region's bytes go ('memory', and 'given' or NULL: a 1 at every byte an asset gives); the programs' data may
   have no memory: the runtime keeps it as its pieces */
typedef struct
{
	uint8_t *memory;
	uint8_t *given;
} game_assets_memory;

/* This build's version of the assets (a pack of another version is refused) */
uint32_t game_assets_version(void);

/* The pack of what the last load gave, written to 'path' (the memories the load filled must still hold it): NULL, or
   what failed */
const char *game_assets_pack_write(const char *path);

/* Whether 'path' is a file that starts as a pack does */
int game_assets_is_pack(const char *path);

/* A pack into 'into': from a file, or already read whole (a device's own assets, which are no files). NULL, or what
   failed */
const char *game_assets_pack_load_into(const char *path, const game_assets_memory into[GAME_ASSETS_REGIONS]);
const char *game_assets_pack_load_bytes_into(const uint8_t *bytes, size_t size,
	const game_assets_memory into[GAME_ASSETS_REGIONS]);

/* The player's ROM set at 'source' (a .zip or a folder of its files) into 'into', what the assets give and nothing
   else: NULL, or what failed */
const char *game_assets_rom_set_load_into(const char *source, const game_assets_memory into[GAME_ASSETS_REGIONS]);

#endif

#endif
