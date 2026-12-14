/**
 *    Name:        game_data.c
 *    Description: the regions of the ROM set (game/data.h), filled when the program starts
 *    Version:     0.1.0
 *    Created:     22-11-2026
 *    Modified:    22-11-2026
 *    Author:      Sebastian Toyos
 */
#include "game/data.h"

uint8_t game_program[GAME_PROGRAM_SIZE];
uint8_t game_sound[GAME_SOUND_SIZE];
uint8_t game_tiles[GAME_TILES_SIZE];
uint8_t game_sprites[GAME_SPRITES_SIZE];
uint8_t game_samples[GAME_SAMPLES_SIZE];
uint8_t game_eeprom[GAME_EEPROM_SIZE];
