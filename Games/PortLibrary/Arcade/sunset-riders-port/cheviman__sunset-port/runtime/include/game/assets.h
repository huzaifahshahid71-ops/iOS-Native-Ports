/**
 *    Name:        assets.h
 *    Description: the game's assets (assets/, the tools write them from the player's ROM set): the 68000 program's
 *                 data by name and by address, and the board's other regions
 *    Version:     0.3.0
 *    Created:     30-11-2026
 *    Modified:    10-12-2026
 *    Author:      Sebastian Toyos
 *
 *    license:BSD-3-Clause
 *    What the game reads instead of the ROM set: the pieces of assets/data, each at the address its layout gives it
 *    (the places the data's own pointers hold), and the tiles, the sprites, the samples, the sound program's data
 *    and music and the EEPROM's first contents, into game/data.h's regions. The code is the C, so the regions of
 *    the two programs hold their data only.
 *    The same can come from one file, the pack (ssriders.assets, runtime/src/assets_pack.c over tools/core/runtime/
 *    assets/apack.h), for the devices: what a load gave, span by span. And from the player's ROM set straight,
 *    through the assets' layout (the places and lengths of what the assets give, runtime/src/assets_layout.c, no byte
 *    of the ROM in it): the bytes the assets would give, taken from the ROM set's at the same places. Either way the
 *    load leaves what the folder's leaves.
 */
#ifndef GAME_ASSETS_H
#define GAME_ASSETS_H

#include "apack.h"

#include <stddef.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

/* Reads the pieces of 'folder'/data (assets/) as the folder has them, for the load (game_assets_load_into) and the
   development tools: NULL, or what is wrong */
const char *assets_load(const char *folder);

/* Piece 'index' of the last assets_load, in the order of their addresses (its address and length): its bytes, or NULL
   past the last */
const uint8_t *assets_piece(size_t index, uint32_t *address, size_t *length);

/* How many pieces the last assets_load read; and those pieces forgotten, once the load has them */
size_t assets_folder_pieces(void);
void assets_forget(void);

/* The program's data at an address, from whatever the game loaded (NULL outside every piece: the program's code) */
const uint8_t *assets_data_at(uint32_t address);

/* The pieces compared with 'image', the ROM set's program ('size' bytes from address 0), for the development
   tools: how many of their bytes differ, the first one's address in 'first' and its piece's name in 'name' (if
   there is any), and how many bytes the pieces give in 'given' */
size_t assets_compare(const uint8_t *image, size_t size, uint32_t *first, const char **name, size_t *given);

/* How many pieces of the program's data the game has loaded */
size_t assets_count(void);

/* ---- the board's other regions (game/data.h's), from the rest of the assets ---- */

/* The tiles and the sprites (runtime/src/assets_graphics.c): 'folder'/tiles/tiles.txt and sprites/sprites.txt
   (a line a sheet: NAME CODE ..., the codes hex) and their sheets' PNGs (tools/graphics_assets.py) into 'tiles'
   (GAME_TILES_SIZE bytes) and 'sprites' (GAME_SPRITES_SIZE), cleared first; 'tiles_given' and 'sprites_given' (the
   same sizes, or NULL) 1 for each byte a sheet gives: NULL, or what is wrong */
const char *assets_graphics_load(const char *folder, uint8_t *tiles, uint8_t *sprites, uint8_t *tiles_given,
	uint8_t *sprites_given);

/* The EEPROM as it leaves the factory (runtime/src/assets_graphics.c): 'folder'/eeprom.txt (tools/eeprom_assets.py)
   into 'eeprom' (GAME_EEPROM_SIZE bytes): NULL, or what is wrong */
const char *assets_eeprom_load(const char *folder, uint8_t *eeprom);

/* The K053260's samples (runtime/src/assets_sound.c): 'folder'/sounds (samples.txt and its WAVs,
   tools/sound_assets.py) into 'samples' (GAME_SAMPLES_SIZE bytes), cleared first; 'given' (GAME_SAMPLES_SIZE, or
   NULL) 1 for each byte the assets give: NULL, or what is wrong */
const char *assets_samples_load(const char *folder, uint8_t *samples, uint8_t *given);

/* The sound program's data (runtime/src/assets_sound.c): 'folder'/sound_data (layout.txt, its families' text and
   music/, the songs' MIDI files: tools/sound_data_assets.py) into 'sound' (GAME_SOUND_SIZE bytes, by the Z80's
   address), cleared first; 'given' (GAME_SOUND_SIZE, or NULL) 1 for each byte the assets give: every byte of the
   program that is not code. NULL, or what is wrong */
const char *assets_sound_load(const char *folder, uint8_t *sound, uint8_t *given);

/* ---- the whole load, and the pack and the ROM set (runtime/src/assets_pack.c) ---- */

#define GAME_ASSETS_PACK_FILE "ssriders.assets"

/* The board's memories the assets fill (game/data.h's regions) */
typedef enum
{
	GAME_ASSETS_PROGRAM,        /* game_program: the 68000 program's data, kept as its pieces */
	GAME_ASSETS_SOUND,          /* game_sound: the Z80 program's data and music */
	GAME_ASSETS_TILES,          /* game_tiles: the K052109's tiles */
	GAME_ASSETS_SPRITES,        /* game_sprites: the K053245's sprites */
	GAME_ASSETS_SAMPLES,        /* game_samples: the K053260's samples */
	GAME_ASSETS_EEPROM,         /* game_eeprom: the ER5911's contents as the board leaves the factory */
	GAME_ASSETS_REGIONS
} game_assets_region;

/* Where a region's bytes go ('memory', and 'given' or NULL: a 1 at every byte an asset gives); the program's data may
   have no memory: the game keeps it as its pieces (assets_data_at), never in an image of the ROM's region */
typedef apack_memory game_assets_memory;

/* A stretch of a region: its first byte's place and its length */
typedef apack_span game_assets_span;

/* A region's size (GAME_*_SIZE) and its name */
size_t game_assets_size(game_assets_region region);
const char *game_assets_name(game_assets_region region);

/* The assets under 'folder' (assets/) into 'into' (each memory cleared first): NULL, or what is wrong */
const char *game_assets_load_into(const char *folder, const game_assets_memory into[GAME_ASSETS_REGIONS]);

/* What the last load gave, by region (none until one has loaded): the memories' given bytes as stretches, in order and
   apart; the program's data as its pieces, in order. 'spans' points to the list (until the next load) */
size_t game_assets_loaded_spans(game_assets_region region, const game_assets_span **spans);

/* This build's version of the assets: the layout's spans and the names and places of the tables both programs' C
   reads by name (a build that reads other places reads another pack) */
uint32_t game_assets_version(void);

/* The pack of what the last load gave, written to 'path' (the memories the load filled must still hold it): NULL, or
   what failed (a load of another layout than this build's is not written) */
const char *game_assets_pack_write(const char *path);

/* Whether 'path' is a file that starts as a pack does */
int game_assets_is_pack(const char *path);

/* A pack into 'into', as game_assets_load_into loads the folder: from a file, or already read whole (a device's own
   assets, which are no files). A pack of another version of the game is refused. NULL, or what failed */
const char *game_assets_pack_load_into(const char *path, const game_assets_memory into[GAME_ASSETS_REGIONS]);
const char *game_assets_pack_load_bytes_into(const uint8_t *bytes, size_t size,
	const game_assets_memory into[GAME_ASSETS_REGIONS]);

/* The player's ROM set at 'source' (a .zip or a folder of its files, game/extract.h) into 'into' through this build's
   layout: what the assets would give, nothing else (game/data.h's regions, which the set is read into first, are left
   with that alone). NULL, or what failed */
const char *game_assets_rom_set_load_into(const char *source, const game_assets_memory into[GAME_ASSETS_REGIONS]);

#ifdef __cplusplus
}
#endif

#endif
