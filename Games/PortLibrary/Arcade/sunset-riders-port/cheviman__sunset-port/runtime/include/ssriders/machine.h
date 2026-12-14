/**
 *    Name:        machine.h
 *    Description: the Sunset Riders board (Konami GX064) as the 68000 program sees it: memory map, inputs,
 *                 interrupts, the video chips' memories and registers
 *    Version:     0.4.0
 *    Created:     22-11-2026
 *    Modified:    08-12-2026
 *    Author:      Sebastian Toyos
 *
 *    license:BSD-3-Clause
 *    Behavior follows MAME: konami/tmnt2.cpp, konami/k052109.cpp, konami/k053245.cpp, konami/k053251.cpp and
 *    konami/k053260.cpp. MAME's terms are in tools/core/konami/reference/mame/LICENSE.
 *
 *    The 68000 side is reached through ssriders_read16 / ssriders_write16: a big-endian 16-bit bus with 24
 *    address lines, every access a word at an even address with MAME's mem_mask (0xFF00 for the even byte,
 *    0x00FF for the odd one, 0xFFFF for both). What no device answers reads 0xFFFF and counts in
 *    ssriders_board.unmapped, and a write there is ignored.
 *
 *    Time: the caller advances ssriders_board.cycles as the CPU runs and calls the frame's events itself
 *    (tools/core/konami/reference/kref, to follow the real CPU's pace). With frame timing (ssriders/frame.h: the
 *    game, and kref --timing frames) instructions take no time and cycles moves on only at a frame, but the
 *    program also waits for the EEPROM (1C0102's READY, and its start bit, which must come after CS goes up) and
 *    for the Z80's answers (5C0601, 5C0603). So when the time has not moved since the last of those accesses,
 *    which a CPU that takes time never does (each access of its bus costs it 4 cycles), the access costs some:
 *    a read of 1C0102 or a write of 1C0200 SSRIDERS_POLL_CYCLES of the EEPROM's time (waited, which never goes
 *    back: a frame sets cycles to its own place), a read of the answers SSRIDERS_SOUND_POLL_CYCLES of cycles,
 *    which the sound board runs on. Those go back at the next frame: the Z80, ahead, waits for the board there.
 *
 *    The work RAM is kept the other way round: the byte at its last address (107FFF) first. A big-endian value
 *    of any width at any address is then a little-endian value of the host's at ssriders_work_ram_at(), which
 *    the decompiled program reads and writes as plain C variables (game/support.h); the bus and the state hash
 *    see the bytes at their addresses.
 */
#ifndef SSRIDERS_MACHINE_H
#define SSRIDERS_MACHINE_H

#include <stdbool.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

#define SSRIDERS_CPU_CLOCK        16000000u    /* 32 MHz / 2: the 68000 */
#define SSRIDERS_VIDEO_CLOCK      24000000u    /* the K052109, the K053245 and the K053251 */
#define SSRIDERS_LINE_CYCLES      1024u        /* 384 pixels at 6 MHz: 64 us, 1024 cycles of the 68000 */
#define SSRIDERS_LINES            264
#define SSRIDERS_VBLANK_START     240           /* the visible lines are 16-239 */
#define SSRIDERS_VBLANK_END       16
#define SSRIDERS_FRAME_CYCLES     (SSRIDERS_LINE_CYCLES * SSRIDERS_LINES)

/* Frame timing: what a read of 1C0102 or a write of the EEPROM's lines costs, and a read of the Z80's answers */
#define SSRIDERS_POLL_CYCLES       16u
#define SSRIDERS_SOUND_POLL_CYCLES 1024u

#define SSRIDERS_PROGRAM_SIZE     0xC0000       /* 000000-0BFFFF */
#define SSRIDERS_WORK_RAM         0x104000u     /* 104000-107FFF */
#define SSRIDERS_WORK_RAM_SIZE    0x4000
/* What of the work RAM the game's C does not write, so the state hash leaves it out: the interrupted code's
   registers (001F42 "movem.l D0-D7/A0-A6, $104700.l": the C keeps them in its own variables) and the two stacks,
   the user's down from 104C00 (00153A) and the supervisor's down from 104E00 (001004). The boot clears all the
   work RAM but 104A00-104DFF (00139E-0013B6), and no variable of the program is there */
#define SSRIDERS_SAVED_REGISTERS      0x104700u
#define SSRIDERS_SAVED_REGISTERS_END  0x10473Cu
#define SSRIDERS_STACKS               0x104A00u
#define SSRIDERS_STACKS_END           0x104E00u
#define SSRIDERS_PALETTE_SIZE     0x1000        /* 140000-140FFF: 2048 colors, xBGR 555 */
#define SSRIDERS_TILE_RAM_SIZE    0x6000        /* the K052109's */
#define SSRIDERS_SPRITE_RAM        0x180000u
#define SSRIDERS_SPRITE_RAM_SIZE  0x4000        /* 180000-183FFF, in bytes */
#define SSRIDERS_K053245_RAM_SIZE 0x400         /* the words the K053245 sees of it: 1024 */
#define SSRIDERS_PROTECTION_RAM_SIZE 0x80       /* 1C0500-1C057F */

/* The sound board: a Z80 at 8 MHz, a YM2151 and a K053260 on 3.579545 MHz */
#define SSRIDERS_SOUND_CPU_CLOCK  8000000u
#define SSRIDERS_SOUND_CLOCK      3579545u
#define SSRIDERS_SOUND_RAM_SIZE   0x800         /* the Z80's RAM, F000-F7FF */

/* The sound board's chips as the Z80 reaches them (ssriders_z80_read / ssriders_z80_write) */
enum
{
	SSRIDERS_CHIP_FM,          /* YM2151, F800-F801 */
	SSRIDERS_CHIP_PCM          /* K053260, FA00-FA2F (its ports to the 68000 are the board's: sound_ports) */
};

/* The inputs, as MAME's ports have them (ssridr4p: four coin slots and service buttons, no start buttons; a
   player's bits 6 and 7 are not wired): every bit active low */
enum
{
	SSRIDERS_LEFT = 0x01, SSRIDERS_RIGHT = 0x02, SSRIDERS_UP = 0x04, SSRIDERS_DOWN = 0x08,
	SSRIDERS_BUTTON1 = 0x10, SSRIDERS_BUTTON2 = 0x20
};
enum
{
	SSRIDERS_COIN1 = 0x01, SSRIDERS_COIN2 = 0x02, SSRIDERS_COIN3 = 0x04, SSRIDERS_COIN4 = 0x08,
	SSRIDERS_SERVICE1 = 0x10, SSRIDERS_SERVICE2 = 0x20, SSRIDERS_SERVICE3 = 0x40, SSRIDERS_SERVICE4 = 0x80
};
/* 1C0102, the low byte: the EEPROM's lines, NVBLANK and the test switch */
enum
{
	SSRIDERS_EEPROM_DO = 0x01, SSRIDERS_EEPROM_READY = 0x02,
	SSRIDERS_NVBLANK = 0x08, SSRIDERS_TEST_SWITCH = 0x80
};

/* The ER5911's serial interface (MAME's eeprom_serial_er5911_device, as Simpsons' model has it) */
#define SSRIDERS_EEPROM_SIZE      0x80
#define SSRIDERS_EEPROM_WRITE_CYCLES 28000u    /* a cell's write, 1.75 ms (as Simpsons' model: 5250 cycles at 3 MHz) */
typedef struct
{
	uint8_t data[SSRIDERS_EEPROM_SIZE];
	uint8_t state;                 /* in reset, waiting for the start bit, the command, reading, writing, done */
	bool cs, clk, di;
	bool locked;
	uint8_t command;
	uint32_t bits;                 /* bits clocked in the present state */
	uint32_t command_address;      /* the start bit's 2 command bits and 9 address bits */
	uint32_t address;
	uint32_t shift;                /* the shift register: the data read (from bit 31) or written */
	uint64_t cs_rose_at;           /* the cycle CS last went up (a clock at the same cycle is ignored) */
	uint64_t busy_until;           /* the cycle a write completes */
} ssriders_eeprom;

typedef struct
{
	uint8_t work_ram[SSRIDERS_WORK_RAM_SIZE];    /* the other way round: ssriders_work_ram_at */
	uint8_t palette[SSRIDERS_PALETTE_SIZE];

	/* K052109: three tile layers (codes, colors), their scroll and its registers, all in one RAM */
	uint8_t tile_ram[SSRIDERS_TILE_RAM_SIZE];
	uint8_t char_rom_bank[4];      /* 1D80, 1F00 */
	uint8_t char_rom_bank_2[4];    /* 3D80 */
	uint8_t rom_subbank;           /* 1E00 */
	uint8_t rmrd;                  /* RMRD (1C0300 bit 3): the tile RAM's window reads the tile ROM */
	uint8_t k052109_irq_control;   /* the last byte written to the K052109's offset 1D00: its bit 2 raises IRQ4 */

	/* K053245 / K053244: the sprite RAM, the buffer the chip draws and its registers. The sprite RAM is kept the
	   other way round, as the work RAM (ssriders_sprite_ram_at): the game keeps its objects there, 0x80 bytes
	   each, and the chip sees 8 words of each, the even words of its first 0x20 bytes (MAME's tmnt2.cpp
	   k053245_scattered_word_r/w: ssriders_k053245_word). Reading or writing register 6 copies those words into
	   the buffer, register 7 clears the buffer's sprites (their first word); registers C-F read the sprite ROM at
	   the address of registers 8-B. MAME keeps the chip's words twice, in the 68000's sprite RAM and in the
	   chip's own: the 68000 reads the chip's, and only the 053990's priority (1C0802) is written to the chip's
	   alone, so one RAM holds what the 68000 and the chip see */
	uint8_t sprite_ram[SSRIDERS_SPRITE_RAM_SIZE];
	uint16_t k053245_buffer[SSRIDERS_K053245_RAM_SIZE];
	uint8_t k053244[16];           /* 5A0000-5A001F */
	uint8_t sprite_bank;           /* 1C0200 bit 5, as the sprite ROM's bank (0 or 4) */
	uint8_t dim_c;                 /* 1C0200 bits 3-4 */

	uint8_t k053251[16];           /* 5C0700-5C071F */
	uint8_t dim_v;                 /* 1C0300 bits 4-6 */

	ssriders_eeprom eeprom;        /* 1C0200 bits 0-2 (DI, CS, CLK), 1C0102 bits 0-1 (DO, READY) */

	uint8_t protection_ram[SSRIDERS_PROTECTION_RAM_SIZE];   /* 1C0500-1C057F */
	uint32_t protection_unknown;   /* the 053990 commands it does not know */

	/* the K053260's ports between the 68000 and the Z80: 0-1 the 68000 writes (5C0601, 5C0603) and the Z80
	   reads (FA00, FA01), 2-3 the Z80 writes (FA02, FA03) and the 68000 reads (5C0601, 5C0603) */
	uint8_t sound_ports[4];
	uint32_t sound_irqs;           /* the Z80's IRQs: a write of 5C0604 */

	/* the sound board */
	uint8_t sound_ram[SSRIDERS_SOUND_RAM_SIZE];
	/* What the sound board's model (the reference's) does: brings the sound board up to the 68000's present
	   before the 68000 changes what the Z80 sees; raises the Z80's IRQ (held until the Z80 takes it); reads
	   and writes the sound chips. Unset, the sound board stands still */
	void (*sound_sync)(void);
	void (*sound_irq)(void);
	uint8_t (*sound_chip_read)(int chip, int offset);
	void (*sound_chip_write)(int chip, int offset, uint8_t data);
	void (*sound_nmi_arm)(void);   /* FC00: the NMI's arming (MAME's sound_arm_nmi_w) */
	/* Where the program's data is: unset, the ROM set's image (game/data.h's game_program, for the reference,
	   which runs the original code); the game sets the assets' pieces (assets_data_at), and a read where
	   they have nothing (the program's code: the game has none to read) goes to program_outside */
	const uint8_t *(*program_at)(uint32_t address);
	void (*program_outside)(uint32_t address);
	/* A development aid: called with every write the 68000 makes on the bus (runtime/src/game_program.c's watch) */
	void (*write_watch)(uint32_t address, uint16_t data, uint16_t mem_mask);
	uint8_t coin_counters[2];      /* 1C0300 bits 0-1 */
	uint32_t watchdog_resets;      /* the reads and writes of 1C0400 */
	void (*watchdog)(void);        /* called after each (runtime/src/game_program.c: a wait no frame ends) */
	uint32_t unmapped;             /* the reads of what no device answers */

	/* the inputs, active low */
	uint8_t coins;                 /* 1C0100 */
	uint8_t players[4];            /* 1C0000, 1C0002, 1C0004, 1C0006 */
	uint8_t test_switch;           /* 1C0102 bit 7, active low (idle 1) */

	bool irq4;                     /* the 68000's IRQ4, from VBLANK, until the program acknowledges it */
	uint64_t cycles;               /* the 68000's, since reset */
	uint64_t now;                  /* the present within the CPU's run, set before each access by whoever runs
	                                  it (kref); behind cycles (unset) it is cycles. The EEPROM's timing needs it */
	uint64_t polled_at;            /* when the last access that a wait repeats came, and the time those accesses */
	uint64_t waited;               /* gave the EEPROM while the board's stood still (frame timing) */
	uint64_t frame;                /* VBLANKs since reset */
} ssriders_machine;

extern ssriders_machine ssriders_board;

/* The host's place of the 'size' bytes of work RAM from 'address' (a big-endian value there is a little-endian
   one at this place) */
static inline void *ssriders_work_ram_at(uint32_t address, uint32_t size)
{
	return &ssriders_board.work_ram[SSRIDERS_WORK_RAM_SIZE - size -
		((address - SSRIDERS_WORK_RAM) & (SSRIDERS_WORK_RAM_SIZE - 1u))];
}

/* The host's place of the 'size' bytes of sprite RAM from 'address', as ssriders_work_ram_at */
static inline void *ssriders_sprite_ram_at(uint32_t address, uint32_t size)
{
	return &ssriders_board.sprite_ram[SSRIDERS_SPRITE_RAM_SIZE - size -
		((address - SSRIDERS_SPRITE_RAM) & (SSRIDERS_SPRITE_RAM_SIZE - 1u))];
}

/* The K053245's word 'word' (0-3FF): word word & 7 of sprite word >> 3, the 68000's word at +4 (word & 7) of the
   sprite's 0x80 bytes */
static inline uint16_t *ssriders_k053245_word(uint32_t word)
{
	return (uint16_t *)ssriders_sprite_ram_at(SSRIDERS_SPRITE_RAM + 0x80u * (word >> 3) + 4u * (word & 7u), 2u);
}

/* The work RAM's byte at 'address' */
static inline uint8_t *ssriders_work_ram_byte(uint32_t address)
{
	return (uint8_t *)ssriders_work_ram_at(address, 1u);
}

/* The board after its reset, the inputs idle and the test switch off (its ROMs are game/data.h's regions) */
void ssriders_reset(void);

uint16_t ssriders_read16(uint32_t address, uint16_t mem_mask);
void ssriders_write16(uint32_t address, uint16_t data, uint16_t mem_mask);

/* The interrupt level the 68000 sees: 4 while the K052109's line is asserted, else 0 */
int ssriders_irq_level(void);

/* The screen's VBLANK begins (line 240): IRQ4 if the K052109's register 1D00 enables it */
void ssriders_vblank_start(void);

/* A hash of the state the program keeps: work RAM (leaving out SSRIDERS_SAVED_REGISTERS and SSRIDERS_STACKS),
   palette, the K052109's RAM, sprite_ram, the K053244's registers but 6 and 7 (what is written there
   does nothing: any access copies or clears the buffer, and the program writes whatever D0 has, 001F4A
   "move.b D0, $5a000c.l" the interrupted code's), the K053251's, protection_ram and the EEPROM's cells (not
   k053245_buffer, which only the picture shows: the frame's hash takes it) */
uint64_t ssriders_state_hash(void);

/* The Z80's memory map (runtime/src/sound.c): its program (0000-EFFF), its RAM (F000-F7FF), the YM2151
   (F800-F801), the K053260 (FA00-FA2F) and the NMI's arming (FC00). What no device answers reads 0.
   ssriders_sound_offset gives the sound ROM's offset of a Z80 address, or -1 where there is no ROM */
int32_t ssriders_sound_offset(uint16_t address);
uint8_t ssriders_z80_read(uint16_t address);
void ssriders_z80_write(uint16_t address, uint8_t data);

#ifdef __cplusplus
}
#endif

#endif
