/**
 *    Name:        machine.c
 *    Description: the Sunset Riders board (Konami GX064) as the 68000 program sees it: memory map, inputs,
 *                 interrupts, the video chips' memories and registers
 *    Version:     0.4.0
 *    Created:     22-11-2026
 *    Modified:    08-12-2026
 *    Author:      Sebastian Toyos
 *
 *    license:BSD-3-Clause
 *    Behavior follows MAME: konami/tmnt2.cpp (ssriders_main_map, ssriders_protection_r/w, k052109_word_r/w,
 *    priority_w, vblank_w, k053244_word_noA1_r/w), konami/k052109.cpp (read, write, device_reset),
 *    konami/k053244_k053245.cpp (k053244_r, k053244_w, update_buffer, clear_buffer) and konami/eeprom.cpp
 *    (eeprom_serial_er5911_device). MAME's terms are in tools/core/konami/reference/mame/LICENSE.
 */
#include "ssriders/machine.h"

#include "game/data.h"

#include <string.h>

ssriders_machine ssriders_board;

/* The odd byte of a 16-bit access: MAME's ACCESSING_BITS_0_7 */
#define LOW_BYTE(mask)     (((mask) & 0x00FFu) != 0)
#define HIGH_BYTE(mask)    (((mask) & 0xFF00u) != 0)

/* K052109: what the tile callback makes of a tile's code, color and bank */
static uint32_t tile_code(uint32_t code, uint8_t color, uint32_t bank)
{
	return code | ((color & 0x03u) << 8) | ((color & 0x10u) << 6) | ((color & 0x0Cu) << 9) | (bank << 13);
}

static uint8_t k052109_read(uint32_t offset)
{
	if (!ssriders_board.rmrd)
		return ssriders_board.tile_ram[offset];
	{
		/* the tile ROM through the RAM's window: 32 bytes a tile, the tile and its bank from the ROM
		   subbank register, as the layers take them */
		const uint8_t color = ssriders_board.rom_subbank;
		const uint32_t bank = (uint32_t)(ssriders_board.char_rom_bank[(color & 0x0C) >> 2] >> 2)
			| (uint32_t)(ssriders_board.char_rom_bank_2[(color & 0x0C) >> 2] >> 2);
		const uint32_t code = tile_code((offset & 0x1FFFu) >> 5, color, bank);

		return game_tiles[((code << 5) + (offset & 0x1Fu)) & (GAME_TILES_SIZE - 1u)];
	}
}

static void k052109_write(uint32_t offset, uint8_t data)
{
	ssriders_board.tile_ram[offset] = data;
	if ((offset & 0x1FFFu) < 0x1800u)
		return;
	/* the registers that latch (the scroll and the others stay in the RAM, where the video reads them) */
	if (offset == 0x1D80u)
	{
		ssriders_board.char_rom_bank[0] = data & 0x0F;
		ssriders_board.char_rom_bank[1] = (data >> 4) & 0x0F;
	}
	else if (offset == 0x1E00u || offset == 0x3E00u)
		ssriders_board.rom_subbank = data;
	else if (offset == 0x1F00u)
	{
		ssriders_board.char_rom_bank[2] = data & 0x0F;
		ssriders_board.char_rom_bank[3] = (data >> 4) & 0x0F;
	}
	else if (offset == 0x3D80u)
	{
		ssriders_board.char_rom_bank_2[0] = data & 0x0F;
		ssriders_board.char_rom_bank_2[1] = (data >> 4) & 0x0F;
	}
	else if (offset == 0x3F00u)
	{
		ssriders_board.char_rom_bank_2[2] = data & 0x0F;
		ssriders_board.char_rom_bank_2[3] = (data >> 4) & 0x0F;
	}
	else if (offset == 0x1D00u)
	{
		/* the program acknowledges the interrupt by clearing its enable bit (MAME's k052109_device::write) */
		if (~data & ssriders_board.k052109_irq_control & 0x04)
			ssriders_board.irq4 = false;
		ssriders_board.k052109_irq_control = data;
	}
}

/* The K052109 on a 16-bit bus (600000-603FFF, every address line connected: MAME's k052109_word_r, not the
   noA12 one): each word is a byte of the codes (high) and a byte of the colors (low, 0x2000 further). A word
   access takes the high byte alone, as MAME's handler does */
static uint32_t k052109_offset(uint32_t address)
{
	return (address - 0x600000u) >> 1;
}

/* K053244: register 6 copies the K053245's RAM into the buffer it draws, register 7 clears the buffer's sprites
   (MAME's update_buffer and clear_buffer), on a read or a write alike */
static void k053244_access(uint32_t offset)
{
	uint32_t word;

	if (offset == 6)
		for (word = 0; word < SSRIDERS_K053245_RAM_SIZE; word++)
			ssriders_board.k053245_buffer[word] = *ssriders_k053245_word(word);
	else if (offset == 7)
		for (word = 0; word < SSRIDERS_K053245_RAM_SIZE; word += 8)
			ssriders_board.k053245_buffer[word] = 0;
}

/* K053244's registers (k053244_r): 6 and 7 read 0 after their copy, C-F the sprite ROM's bytes at the address of
   registers 8-B and the ROM's bank (1C0200 bit 5), the rest 0 */
static uint8_t k053244_read(uint32_t offset)
{
	if (offset == 6 || offset == 7)
		k053244_access(offset);
	else if (offset >= 0x0C)
	{
		const uint32_t rom_address = ((uint32_t)ssriders_board.sprite_bank << 19)
			| ((uint32_t)(ssriders_board.k053244[11] & 0x07) << 18) | ((uint32_t)ssriders_board.k053244[8] << 10)
			| ((uint32_t)ssriders_board.k053244[9] << 2) | ((offset & 3u) ^ 1u);
		return game_sprites[rom_address & (GAME_SPRITES_SIZE - 1u)];
	}
	return 0;
}

static void k053244_write(uint32_t offset, uint8_t data)
{
	ssriders_board.k053244[offset] = data;
	k053244_access(offset);
}

/* The board's present: the CPU's within its run when its runner says it (now), else the board's clock */
static uint64_t board_present(void)
{
	return ssriders_board.now > ssriders_board.cycles ? ssriders_board.now : ssriders_board.cycles;
}

/* The EEPROM's: with the time its waits took while the board's stood still (machine.h: frame timing) */
static uint64_t present(void)
{
	return board_present() + ssriders_board.waited;
}

/* An access that a wait of the program repeats: true when the time stands still since the last one, which only
   frame timing's does (machine.h) */
static bool time_stands_still(void)
{
	const uint64_t at = board_present();
	const bool still = at == ssriders_board.polled_at;

	ssriders_board.polled_at = at;
	return still;
}

static void eeprom_poll(void)
{
	if (time_stands_still())
		ssriders_board.waited += SSRIDERS_POLL_CYCLES;
}

static void sound_poll(void)
{
	if (time_stands_still())
	{
		ssriders_board.cycles = board_present() + SSRIDERS_SOUND_POLL_CYCLES;
		ssriders_board.polled_at = ssriders_board.cycles;
	}
}

static void reset_watchdog(void)
{
	ssriders_board.watchdog_resets++;
	if (ssriders_board.watchdog)
		ssriders_board.watchdog();
}

/* The ER5911 EEPROM, as Simpsons' model has it, renamed for this board */
enum
{
	SSRIDERS_EEPROM_IN_RESET, SSRIDERS_EEPROM_WAIT_FOR_START_BIT, SSRIDERS_EEPROM_WAIT_FOR_COMMAND,
	SSRIDERS_EEPROM_READING_DATA, SSRIDERS_EEPROM_WAIT_FOR_DATA, SSRIDERS_EEPROM_WAIT_FOR_COMPLETION
};
enum
{
	SSRIDERS_EEPROM_INVALID, SSRIDERS_EEPROM_READ, SSRIDERS_EEPROM_WRITE, SSRIDERS_EEPROM_LOCK,
	SSRIDERS_EEPROM_UNLOCK, SSRIDERS_EEPROM_ERASE_ALL
};
enum { SSRIDERS_CS_RISING, SSRIDERS_CS_FALLING, SSRIDERS_CLK_RISING, SSRIDERS_CLK_FALLING };

#define SSRIDERS_EEPROM_COMMAND_ADDRESS_BITS  9
#define SSRIDERS_EEPROM_DATA_BITS             8
/* MAME's times, 1750 us for a write and 8000 us to erase it all, end at the first cycle at or past them: at
   the 68000's 16 MHz a cycle is 62.5 ns exactly, so they are 28000 and 128000 cycles (not verified against
   the reference yet) */
#define SSRIDERS_EEPROM_WRITE_BUSY            SSRIDERS_EEPROM_WRITE_CYCLES
#define SSRIDERS_EEPROM_ERASE_ALL_BUSY        128000u

static bool ssriders_eeprom_ready(void)
{
	return present() >= ssriders_board.eeprom.busy_until;
}

static void ssriders_eeprom_execute_command(ssriders_eeprom *eeprom)
{
	/* the ER5911's commands: 01 and 11 write (it has no erase), 10 reads, 00 takes two more bits */
	eeprom->command = SSRIDERS_EEPROM_INVALID;
	eeprom->address = eeprom->command_address & ((1u << SSRIDERS_EEPROM_COMMAND_ADDRESS_BITS) - 1u);
	switch (eeprom->command_address >> SSRIDERS_EEPROM_COMMAND_ADDRESS_BITS)
	{
	case 0:
		switch (eeprom->address >> (SSRIDERS_EEPROM_COMMAND_ADDRESS_BITS - 2))
		{
		case 0: eeprom->command = SSRIDERS_EEPROM_LOCK; break;
		case 2: eeprom->command = SSRIDERS_EEPROM_ERASE_ALL; break;
		case 3: eeprom->command = SSRIDERS_EEPROM_UNLOCK; break;
		default: break;
		}
		eeprom->address = 0;
		break;
	case 2:
		eeprom->command = SSRIDERS_EEPROM_READ;
		break;
	default:
		eeprom->command = SSRIDERS_EEPROM_WRITE;
		break;
	}
	eeprom->bits = 0;
	switch (eeprom->command)
	{
	case SSRIDERS_EEPROM_READ:
		/* the dummy 0 before the first clock */
		eeprom->shift = 0;
		eeprom->state = SSRIDERS_EEPROM_READING_DATA;
		break;
	case SSRIDERS_EEPROM_WRITE:
		eeprom->shift = 0;
		eeprom->state = SSRIDERS_EEPROM_WAIT_FOR_DATA;
		break;
	case SSRIDERS_EEPROM_LOCK:
		eeprom->locked = true;
		eeprom->state = SSRIDERS_EEPROM_IN_RESET;
		break;
	case SSRIDERS_EEPROM_UNLOCK:
		eeprom->locked = false;
		eeprom->state = SSRIDERS_EEPROM_IN_RESET;
		break;
	case SSRIDERS_EEPROM_ERASE_ALL:
		if (eeprom->locked)
		{
			eeprom->state = SSRIDERS_EEPROM_IN_RESET;
			break;
		}
		memset(eeprom->data, 0xFF, sizeof(eeprom->data));
		eeprom->busy_until = present() + SSRIDERS_EEPROM_ERASE_ALL_BUSY;
		eeprom->state = SSRIDERS_EEPROM_WAIT_FOR_COMPLETION;
		break;
	default:
		/* (MAME stops the machine here: the ER5911 has no such command) */
		eeprom->state = SSRIDERS_EEPROM_IN_RESET;
		break;
	}
}

static void ssriders_eeprom_event(int event)
{
	ssriders_eeprom *eeprom = &ssriders_board.eeprom;

	switch (eeprom->state)
	{
	case SSRIDERS_EEPROM_IN_RESET:
		if (event == SSRIDERS_CS_RISING)
			eeprom->state = SSRIDERS_EEPROM_WAIT_FOR_START_BIT;
		break;
	case SSRIDERS_EEPROM_WAIT_FOR_START_BIT:
		/* (a clock at the very moment CS goes up is not one) */
		if (event == SSRIDERS_CLK_RISING && eeprom->di && ssriders_eeprom_ready()
			&& present() > eeprom->cs_rose_at)
		{
			eeprom->command_address = eeprom->bits = 0;
			eeprom->state = SSRIDERS_EEPROM_WAIT_FOR_COMMAND;
		}
		else if (event == SSRIDERS_CS_FALLING)
			eeprom->state = SSRIDERS_EEPROM_IN_RESET;
		break;
	case SSRIDERS_EEPROM_WAIT_FOR_COMMAND:
		if (event == SSRIDERS_CLK_RISING)
		{
			eeprom->command_address = (eeprom->command_address << 1) | eeprom->di;
			if (++eeprom->bits == 2u + SSRIDERS_EEPROM_COMMAND_ADDRESS_BITS)
				ssriders_eeprom_execute_command(eeprom);
		}
		else if (event == SSRIDERS_CS_FALLING)
			eeprom->state = SSRIDERS_EEPROM_IN_RESET;
		break;
	case SSRIDERS_EEPROM_READING_DATA:
		if (event == SSRIDERS_CLK_RISING)
		{
			/* the cell's bits from bit 31, then ones (one cell a command: no streaming) */
			if (eeprom->bits++ == 0)
				eeprom->shift = (uint32_t)eeprom->data[eeprom->address & (SSRIDERS_EEPROM_SIZE - 1u)] << 24;
			else
				eeprom->shift = (eeprom->shift << 1) | 1u;
		}
		else if (event == SSRIDERS_CS_FALLING)
			eeprom->state = SSRIDERS_EEPROM_IN_RESET;
		break;
	case SSRIDERS_EEPROM_WAIT_FOR_DATA:
		if (event == SSRIDERS_CLK_RISING)
		{
			eeprom->shift = (eeprom->shift << 1) | eeprom->di;
			if (++eeprom->bits == SSRIDERS_EEPROM_DATA_BITS)
			{
				if (eeprom->locked)
					eeprom->state = SSRIDERS_EEPROM_IN_RESET;
				else
				{
					/* (an address past the 128 cells wraps: MAME writes past its array there) */
					eeprom->data[eeprom->address & (SSRIDERS_EEPROM_SIZE - 1u)] = (uint8_t)eeprom->shift;
					eeprom->busy_until = present() + SSRIDERS_EEPROM_WRITE_BUSY;
					eeprom->state = SSRIDERS_EEPROM_WAIT_FOR_COMPLETION;
				}
			}
		}
		else if (event == SSRIDERS_CS_FALLING)
			eeprom->state = SSRIDERS_EEPROM_IN_RESET;
		break;
	case SSRIDERS_EEPROM_WAIT_FOR_COMPLETION:
		if (event == SSRIDERS_CS_FALLING)
			eeprom->state = SSRIDERS_EEPROM_IN_RESET;
		break;
	default:
		break;
	}
}

/* 1C0200's EEPROM lines: CS (bit 1), then CLK (bit 2), then DI (bit 0); a line that does not change does
   nothing */
static void ssriders_eeprom_lines(uint8_t data)
{
	ssriders_eeprom *eeprom = &ssriders_board.eeprom;
	const bool cs = (data & 0x02) != 0, clk = (data & 0x04) != 0;

	if (cs != eeprom->cs)
	{
		eeprom->cs = cs;
		if (cs)
			eeprom->cs_rose_at = present();
		ssriders_eeprom_event(cs ? SSRIDERS_CS_RISING : SSRIDERS_CS_FALLING);
	}
	if (clk != eeprom->clk)
	{
		eeprom->clk = clk;
		ssriders_eeprom_event(clk ? SSRIDERS_CLK_RISING : SSRIDERS_CLK_FALLING);
	}
	eeprom->di = (data & 0x01) != 0;
}

/* 1C0102: the EEPROM's DO (high but while a read shifts a 0 out) and READY, the other bits as the spec
   says */
static uint8_t ssriders_eeprom_port(void)
{
	const ssriders_eeprom *eeprom = &ssriders_board.eeprom;
	const bool data_out = eeprom->state != SSRIDERS_EEPROM_READING_DATA || (eeprom->shift & 0x80000000u) != 0;
	/* NVBLK: the screen's VBLANK (lines 240-263 and 0-15 of the frame the cycles count from line 0), active low */
	const uint32_t line = (uint32_t)(board_present() % SSRIDERS_FRAME_CYCLES) / SSRIDERS_LINE_CYCLES;
	const bool vblank = line >= SSRIDERS_VBLANK_START || line < SSRIDERS_VBLANK_END;

	return (uint8_t)((data_out ? SSRIDERS_EEPROM_DO : 0) | (ssriders_eeprom_ready() ? SSRIDERS_EEPROM_READY : 0)
		| (vblank ? 0 : SSRIDERS_NVBLANK) | (ssriders_board.test_switch ? SSRIDERS_TEST_SWITCH : 0) | 0x70);
}

void ssriders_reset(void)
{
	int player;

	memset(&ssriders_board, 0, sizeof(ssriders_board));
	ssriders_board.coins = 0xFF;
	for (player = 0; player < 4; player++)
		ssriders_board.players[player] = 0xFF;
	ssriders_board.test_switch = 1;
	memcpy(ssriders_board.eeprom.data, game_eeprom, GAME_EEPROM_SIZE);
}

/* A byte of the program's data where program_at says it is; nowhere (its code), program_outside says so */
static uint8_t program_byte(uint32_t address)
{
	const uint8_t *data = ssriders_board.program_at(address);

	if (data)
		return *data;
	if (ssriders_board.program_outside)
		ssriders_board.program_outside(address);
	return 0;
}

/* The program's chips: the ROM set's image (game/data.h), or the bytes the mask asks for where program_at
   finds them */
static uint16_t program_word(uint32_t address, uint16_t mem_mask)
{
	uint16_t word = 0;

	if (!ssriders_board.program_at)
		return (uint16_t)(game_program[address] << 8 | game_program[address + 1]);
	if (mem_mask & 0xFF00u)
		word |= (uint16_t)(program_byte(address) << 8);
	if (mem_mask & 0x00FFu)
		word |= program_byte(address + 1u);
	return word;
}

uint16_t ssriders_read16(uint32_t address, uint16_t mem_mask)
{
	address &= 0xFFFFFEu;
	if (address < SSRIDERS_PROGRAM_SIZE)
		return program_word(address, mem_mask);
	if (address >= SSRIDERS_WORK_RAM && address < SSRIDERS_WORK_RAM + SSRIDERS_WORK_RAM_SIZE)
		return (uint16_t)(*ssriders_work_ram_byte(address) << 8 | *ssriders_work_ram_byte(address + 1u));
	if (address >= 0x140000u && address < 0x141000u)
		return (uint16_t)(ssriders_board.palette[address - 0x140000u] << 8
			| ssriders_board.palette[address - 0x140000u + 1u]);
	if (address >= 0x1C0500u && address < 0x1C0580u)
		return (uint16_t)(ssriders_board.protection_ram[address - 0x1C0500u] << 8
			| ssriders_board.protection_ram[address - 0x1C0500u + 1u]);
	switch (address)
	{
	case 0x1C0000u: return ssriders_board.players[0];
	case 0x1C0002u: return ssriders_board.players[1];
	case 0x1C0004u: return ssriders_board.players[2];
	case 0x1C0006u: return ssriders_board.players[3];
	case 0x1C0100u: return ssriders_board.coins;
	case 0x1C0102u:
		eeprom_poll();
		return ssriders_eeprom_port();
	case 0x1C0400u:
		reset_watchdog();
		return 0xFFFF;
	case 0x1C0800u:
		{
			const uint16_t data = (uint16_t)(*ssriders_work_ram_byte(0x105A0Au) << 8
				| *ssriders_work_ram_byte(0x105A0Au + 1u));
			const uint16_t cmd = (uint16_t)(*ssriders_work_ram_byte(0x1058FCu) << 8
				| *ssriders_work_ram_byte(0x1058FCu + 1u));

			switch (cmd)
			{
			case 0x100Bu: return 0x0064;
			case 0x6003u: return data & 0x000F;
			case 0x6004u: return data & 0x001F;
			case 0x6000u: return data & 0x0001;
			case 0x0000u:
			case 0x6007u: return data & 0x00FF;
			case 0x8ABCu:
				{
					int d = -(int)(uint16_t)(*ssriders_work_ram_byte(0x105818u) << 8
						| *ssriders_work_ram_byte(0x105818u + 1u));
					d = ((d / 8 - 4) & 0x1F) * 0x40;
					d += (((int)(uint16_t)(*ssriders_work_ram_byte(0x105CB0u) << 8
						| *ssriders_work_ram_byte(0x105CB0u + 1u))
						+ (int)(uint16_t)(*ssriders_work_ram_byte(0x1040C8u) << 8
						| *ssriders_work_ram_byte(0x1040C8u + 1u)) - 6) / 8 + 12) & 0x3F;
					return (uint16_t)(d & 0xFFFF);
				}
			default:
				ssriders_board.protection_unknown++;
				return 0xFFFF;
			}
		}
	default: break;
	}
	if (address >= 0x180000u && address < 0x184000u)
	{
		return *(uint16_t *)ssriders_sprite_ram_at(address & ~1u, 2u);
	}
	if (address >= 0x5A0000u && address < 0x5A0020u)
	{
		/* both bytes are read whatever the mask, the odd one first (tmnt2.cpp's k053244_word_noA1_r) */
		const uint32_t offset = ((address - 0x5A0000u) >> 1) & ~1u;
		const uint8_t low = k053244_read(offset + 1);
		return (uint16_t)(k053244_read(offset) << 8 | low);
	}
	if (address >= 0x5C0600u && address < 0x5C0604u)
	{
		/* With no sound board attached (no sound_sync: a tool that runs the board without the reference's
		   ksound_053260), the 68000's waits for the Z80's answers would never end: the boot's at 00194C
		   (5C0601 bit 7) and the test mode's MASK ROM CHECK's at 00C954 (5C0603 bit 7, the answer to command FC,
		   the Z80's sum of the K053260's ROM at its 00CC). The answers stand in for a sound board whose checks
		   passed (bit 7 done; at 5C0601, bits 0-1 its RAM and ROM good; at 5C0603, bit 2 clear: the ROM's sum
		   right). A stand-in, not MAME's behavior: kref runs the Z80 and gets its own answers */
		if (!ssriders_board.sound_sync)
			return 0x80;
		sound_poll();
		ssriders_board.sound_sync();
		return ssriders_board.sound_ports[2u + ((address - 0x5C0600u) >> 1)];
	}
	if (address >= 0x600000u && address < 0x604000u)
	{
		const uint32_t offset = k052109_offset(address);
		return HIGH_BYTE(mem_mask) ? (uint16_t)(k052109_read(offset) << 8) : k052109_read(offset + 0x2000u);
	}
	ssriders_board.unmapped++;
	return 0xFFFF;
}

void ssriders_write16(uint32_t address, uint16_t data, uint16_t mem_mask)
{
	address &= 0xFFFFFEu;
	if (ssriders_board.write_watch)
		ssriders_board.write_watch(address, data, mem_mask);
	if (address >= SSRIDERS_WORK_RAM && address < SSRIDERS_WORK_RAM + SSRIDERS_WORK_RAM_SIZE)
	{
		if (HIGH_BYTE(mem_mask))
			*ssriders_work_ram_byte(address) = (uint8_t)(data >> 8);
		if (LOW_BYTE(mem_mask))
			*ssriders_work_ram_byte(address + 1u) = (uint8_t)data;
		return;
	}
	if (address >= 0x140000u && address < 0x141000u)
	{
		const uint32_t offset = address - 0x140000u;
		if (HIGH_BYTE(mem_mask))
			ssriders_board.palette[offset] = (uint8_t)(data >> 8);
		if (LOW_BYTE(mem_mask))
			ssriders_board.palette[offset + 1u] = (uint8_t)data;
		return;
	}
	if (address >= 0x1C0500u && address < 0x1C0580u)
	{
		const uint32_t offset = address - 0x1C0500u;
		if (HIGH_BYTE(mem_mask))
			ssriders_board.protection_ram[offset] = (uint8_t)(data >> 8);
		if (LOW_BYTE(mem_mask))
			ssriders_board.protection_ram[offset + 1u] = (uint8_t)data;
		return;
	}
	switch (address)
	{
	case 0x1C0200u:
		if (LOW_BYTE(mem_mask))
		{
			eeprom_poll();
			ssriders_eeprom_lines((uint8_t)data);
			ssriders_board.dim_c = (uint8_t)(data & 0x18);
			ssriders_board.sprite_bank = (uint8_t)((data >> 5 & 1) << 2);
		}
		return;
	case 0x1C0300u:
		if (LOW_BYTE(mem_mask))
		{
			ssriders_board.coin_counters[0] = (uint8_t)(data & 0x01);
			ssriders_board.coin_counters[1] = (uint8_t)((data >> 1) & 0x01);
			ssriders_board.rmrd = (uint8_t)((data >> 3) & 0x01);
			ssriders_board.dim_v = (uint8_t)((data & 0x70) >> 4);
		}
		return;
	case 0x1C0400u:
		reset_watchdog();
		return;
	case 0x1C0802u:
		{
			uint32_t hardware_pri = 1;
			uint32_t logical_pri;
			uint32_t i;

			for (logical_pri = 1; logical_pri < 0x100; logical_pri <<= 1)
				for (i = 0; i < 128; i++)
					if ((ssriders_read16(0x180006u + 128u * i, 0xFFFF) >> 8) == logical_pri)
					{
						*(uint8_t *)ssriders_sprite_ram_at(0x180001u + 128u * i, 1u) = (uint8_t)hardware_pri;
						hardware_pri++;
					}
		}
		return;
	default:
		break;
	}
	if (address >= 0x180000u && address < 0x184000u)
	{
		if (HIGH_BYTE(mem_mask))
			*(uint8_t *)ssriders_sprite_ram_at(address & ~1u, 1u) = (uint8_t)(data >> 8);
		if (LOW_BYTE(mem_mask))
			*(uint8_t *)ssriders_sprite_ram_at(address | 1u, 1u) = (uint8_t)data;
		return;
	}
	if (address >= 0x5A0000u && address < 0x5A0020u)
	{
		const uint32_t offset = ((address - 0x5A0000u) >> 1) & ~1u;
		if (HIGH_BYTE(mem_mask))
			k053244_write(offset, (uint8_t)(data >> 8));
		if (LOW_BYTE(mem_mask))
			k053244_write(offset + 1, (uint8_t)data);
		return;
	}
	if (address >= 0x5C0600u && address < 0x5C0604u)
	{
		if (LOW_BYTE(mem_mask))
		{
			if (ssriders_board.sound_sync)
				ssriders_board.sound_sync();
			ssriders_board.sound_ports[(address - 0x5C0600u) >> 1] = (uint8_t)data;
		}
		return;
	}
	if (address == 0x5C0604u)
	{
		if (LOW_BYTE(mem_mask))
		{
			if (ssriders_board.sound_sync)
				ssriders_board.sound_sync();
			ssriders_board.sound_irqs++;
			if (ssriders_board.sound_irq)
				ssriders_board.sound_irq();
		}
		return;
	}
	if (address >= 0x5C0700u && address < 0x5C0720u)
	{
		if (LOW_BYTE(mem_mask))
			ssriders_board.k053251[((address - 0x5C0700u) >> 1) & 0x0Fu] = (uint8_t)(data & 0x3F);
		return;
	}
	if (address >= 0x600000u && address < 0x604000u)
	{
		const uint32_t offset = k052109_offset(address);
		if (HIGH_BYTE(mem_mask))
			k052109_write(offset, (uint8_t)(data >> 8));
		else
			k052109_write(offset + 0x2000u, (uint8_t)data);
		return;
	}
}

int ssriders_irq_level(void)
{
	return ssriders_board.irq4 ? 4 : 0;
}

void ssriders_vblank_start(void)
{
	ssriders_board.frame++;
	if (ssriders_board.k052109_irq_control & 0x04)
		ssriders_board.irq4 = true;
}

static uint64_t hash_bytes(const void *data, size_t size, uint64_t hash)
{
	const uint8_t *bytes = (const uint8_t *)data;
	size_t index;

	for (index = 0; index < size; index++)
		hash = (hash ^ bytes[index]) * 0x100000001b3ull;
	return hash;
}

uint64_t ssriders_state_hash(void)
{
	uint64_t hash = 0xcbf29ce484222325ull;

	/* (leaving out what the game's C does not write: machine.h) */
	for (uint32_t address = SSRIDERS_WORK_RAM; address < SSRIDERS_WORK_RAM + SSRIDERS_WORK_RAM_SIZE; address++)
	{
		if ((address >= SSRIDERS_SAVED_REGISTERS && address < SSRIDERS_SAVED_REGISTERS_END)
			|| (address >= SSRIDERS_STACKS && address < SSRIDERS_STACKS_END))
			continue;
		hash = (hash ^ *ssriders_work_ram_byte(address)) * 0x100000001b3ull;
	}
	hash = hash_bytes(ssriders_board.palette, sizeof(ssriders_board.palette), hash);
	hash = hash_bytes(ssriders_board.tile_ram, sizeof(ssriders_board.tile_ram), hash);
	hash = hash_bytes(ssriders_board.sprite_ram, sizeof(ssriders_board.sprite_ram), hash);
	hash = hash_bytes(ssriders_board.k053244, 6, hash);
	hash = hash_bytes(ssriders_board.k053244 + 8, sizeof(ssriders_board.k053244) - 8, hash);
	hash = hash_bytes(ssriders_board.k053251, sizeof(ssriders_board.k053251), hash);
	hash = hash_bytes(ssriders_board.protection_ram, sizeof(ssriders_board.protection_ram), hash);
	hash = hash_bytes(ssriders_board.eeprom.data, sizeof(ssriders_board.eeprom.data), hash);
	return hash;
}