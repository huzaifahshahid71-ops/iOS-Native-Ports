/**
 *    Name:        data.h
 *    Description: the game's data as the board holds it: the regions of the ROM set, loaded when the program
 *                 starts (no byte of them is in an executable)
 *    Version:     0.1.0
 *    Created:     22-11-2026
 *    Modified:    22-11-2026
 *    Author:      Sebastian Toyos
 */
#ifndef GAME_DATA_H
#define GAME_DATA_H

#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

#define GAME_PROGRAM_SIZE   0xC0000      /* the 68000's program, big endian */
#define GAME_SOUND_SIZE     0x10000      /* the Z80's */
#define GAME_TILES_SIZE     0x100000     /* the K052109's tile ROM */
#define GAME_SPRITES_SIZE   0x200000     /* the K053245's sprite ROM */
#define GAME_SAMPLES_SIZE       0x100000     /* the K053260's samples */
#define GAME_EEPROM_SIZE    0x80         /* the ER5911 as it leaves the factory */

extern uint8_t game_program[GAME_PROGRAM_SIZE];
extern uint8_t game_sound[GAME_SOUND_SIZE];
extern uint8_t game_tiles[GAME_TILES_SIZE];
extern uint8_t game_sprites[GAME_SPRITES_SIZE];
extern uint8_t game_samples[GAME_SAMPLES_SIZE];
extern uint8_t game_eeprom[GAME_EEPROM_SIZE];

#ifdef __cplusplus
}
#endif

#endif
