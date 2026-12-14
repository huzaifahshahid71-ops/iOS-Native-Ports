/**
 *    Name:        sound.c
 *    Description: Sunset Riders' sound board as the Z80 program sees it: its memory map, the chips
 *    Version:     0.1.0
 *    Created:     23-11-2026
 *    Modified:    23-11-2026
 *    Author:      Sebastian Toyos
 *
 *    license:BSD-3-Clause
 *    Behavior follows MAME 0.289: konami/tmnt2.cpp (ssriders_audio_map, sound_arm_nmi_w) and
 *    sound/k053260.cpp (read and write of its ports). MAME's terms are in
 *    tools/core/konami/reference/mame/LICENSE.
 */
#include "ssriders/machine.h"

#include "game/data.h"

int32_t ssriders_sound_offset(uint16_t address)
{
	if (address < 0xF000u)
		return address;
	return -1;
}

uint8_t ssriders_z80_read(uint16_t address)
{
	if (address < 0xF000u)
		return game_sound[address];
	if (address >= 0xF000u && address < 0xF800u)
		return ssriders_board.sound_ram[address - 0xF000u];
	if (address == 0xF800u || address == 0xF801u)
		return ssriders_board.sound_chip_read ? ssriders_board.sound_chip_read(SSRIDERS_CHIP_FM, address & 1) : 0;
	if (address >= 0xFA00u && address < 0xFA30u)
	{
		/* the K053260's ports from the 68000 (its registers 0-1); the rest is the chip's */
		if (address < 0xFA02u)
			return ssriders_board.sound_ports[address - 0xFA00u];
		return ssriders_board.sound_chip_read ? ssriders_board.sound_chip_read(SSRIDERS_CHIP_PCM, address - 0xFA00u) : 0;
	}
	return 0;
}

void ssriders_z80_write(uint16_t address, uint8_t data)
{
	if (address >= 0xF000u && address < 0xF800u)
	{
		ssriders_board.sound_ram[address - 0xF000u] = data;
		return;
	}
	if (address == 0xF800u || address == 0xF801u)
	{
		if (ssriders_board.sound_chip_write)
			ssriders_board.sound_chip_write(SSRIDERS_CHIP_FM, address & 1, data);
		return;
	}
	if (address >= 0xFA00u && address < 0xFA30u)
	{
		/* the K053260's ports to the 68000 (its registers 2-3); the rest is the chip's */
		if (address == 0xFA02u || address == 0xFA03u)
			ssriders_board.sound_ports[address - 0xFA00u] = data;
		else if (ssriders_board.sound_chip_write)
			ssriders_board.sound_chip_write(SSRIDERS_CHIP_PCM, address - 0xFA00u, data);
		return;
	}
	if (address == 0xFC00u)
	{
		if (ssriders_board.sound_nmi_arm)
			ssriders_board.sound_nmi_arm();
		return;
	}
}
