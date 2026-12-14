/**
 *    Name:        support.h
 *    Description: what the decompiled 68000 program (src/) uses besides its own C: the work RAM, the program's data
 *                 from the assets, the board's devices on the bus, the frame and the interrupts, and the 68000's
 *                 arithmetic where the IR does not spell it out
 *    Version:     0.3.0
 *    Created:     29-11-2026
 *    Modified:    10-12-2026
 *    Author:      Sebastian Toyos
 *
 *    license:BSD-3-Clause
 *    The work RAM is the board's (ssriders/machine.h), which keeps it the other way round (the byte at the RAM's last
 *    address first), so that a value of the big-endian 68000 at any address is a plain lvalue of the host's, which is
 *    little endian: RAM16(address) is the 16-bit variable there, and ram.h (tools/decompile.py) names them. An array
 *    of the work RAM runs the other way in the host's memory: ram.h writes its elements as NAME(index), a macro of
 *    each element's place. A part of a variable is the host's part of it (AS8, AT8: the place from the host's end of
 *    the variable, cprint.part in the decompiler). The build turns strict aliasing off for this code.
 *
 *    The program's data is its assets' (game/assets.h): a table the C reads by name is NAME[i], a copy the loader makes of it with
 *    each element in the host's byte order (the registry in src/table.c gives the width); an address the program
 *    keeps in its variables (a pointer into its data) is the identity of a piece, and DATA16(address) reads the data
 *    there as the program has it, big endian. The board's devices (the palette, the inputs, the K052109, the
 *    K053244 and K053245, the K053251, the 053990) are reached through the bus, by name: io_read8(IO_1C0100).
 */
#ifndef GAME_SUPPORT_H
#define GAME_SUPPORT_H

#include "m68000/ops.h"
#include "ssriders/frame.h"
#include "ssriders/machine.h"

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

/* Functions that stop the game: the C compiler knows they do not come back */
#if defined(_MSC_VER)
#define GAME_NORETURN __declspec(noreturn)
#else
#define GAME_NORETURN _Noreturn
#endif

/* A game function the board puts its own in place of (runtime/replaced.txt): tools/decompile.py writes its
   definition as BOARD_ORIGINAL(name), which keeps the original as original_name */
#define BOARD_ORIGINAL(name) original_##name

/* A game function a port's console build puts its own in place of: its game's own name in every other build */
#ifdef SSRIDERS_CONSOLE
#define CONSOLE_ORIGINAL(name) original_##name
#else
#define CONSOLE_ORIGINAL(name) name
#endif

/* ---- the screen's edges, as an object's screen x reads them ----
   The board shows screen x 0070-018F (SCREEN_LEFT up to SCREEN_RIGHT: an object's x goes to its sprite, and the
   K053245's offsets put the first of the 288 columns at x 0070); an object is put in, taken away, stopped, kept in
   or turned back a little past one side or the other. The code's numbers for those places are written by the edge
   and how far past it they are (symbols.txt constant and window lines), so that a port with a wider screen moves
   them: SCREEN_MORE_LEFT and SCREEN_MORE_RIGHT are how much more it shows at each side (a port's console build,
   SSRIDERS_CONSOLE, sets screen_more_left and screen_more_right every frame), 0 on the board. */
#define SCREEN_LEFT  0x70
#define SCREEN_RIGHT 0x190
#ifdef SSRIDERS_CONSOLE
extern int screen_more_left, screen_more_right;
#define SCREEN_MORE_LEFT  screen_more_left
#define SCREEN_MORE_RIGHT screen_more_right
#else
#define SCREEN_MORE_LEFT  0
#define SCREEN_MORE_RIGHT 0
#endif
/* The x 'margin' past the left edge (to its left) and past the right edge (the first x right of it); a negative
   margin is inside the screen */
#define PAST_LEFT(margin)  (SCREEN_LEFT - SCREEN_MORE_LEFT - (margin))
#define PAST_RIGHT(margin) (SCREEN_RIGHT + SCREEN_MORE_RIGHT + (margin))
/* How many x there are from PAST_LEFT(left_margin) up to PAST_RIGHT(right_margin): what the code compares an x less
   PAST_LEFT(left_margin) with, unsigned, to tell whether it is in between */
#define SCREEN_SPAN(left_margin, right_margin) (PAST_RIGHT(right_margin) - PAST_LEFT(left_margin))
/* Whether x is 'from' or right of it and left of 'to', as the CPU tells it: x less 'from' below the range's length,
   unsigned in 16 bits (an x left of 0 is right of every other, as FFxx) */
#define X_BETWEEN(x, from, to) ((uint16_t)((x) - (from)) < (uint16_t)((to) - (from)))
/* A distance the code counts from a side, with what a wider screen shows more there: what it adds to an x before it
   asks whether the sum is negative, or how far ahead of the scroll something starts */
#define WIDER_LEFT(distance)  ((distance) + SCREEN_MORE_LEFT)
#define WIDER_RIGHT(distance) ((distance) + SCREEN_MORE_RIGHT)
/* x as the objects' x_fixed has it, 16.16 (signed: the code compares it both ways) */
#define FIXED_X(x) ((x) * 0x10000)

/* ---- the work RAM ---- */

#define WORK_RAM SSRIDERS_WORK_RAM

#define RAM8(address)   (*(uint8_t *)ssriders_work_ram_at((address), 1u))
#define RAM16(address)  (*(uint16_t *)ssriders_work_ram_at((address), 2u))
#define RAM32(address)  (*(uint32_t *)ssriders_work_ram_at((address), 4u))
#define RAM8S(address)  (*(int8_t *)ssriders_work_ram_at((address), 1u))
#define RAM16S(address) (*(int16_t *)ssriders_work_ram_at((address), 2u))
#define RAM32S(address) (*(int32_t *)ssriders_work_ram_at((address), 4u))

/* A part of a variable, or a variable read with another width: 'offset' bytes from the host's start of it */
#define AS8(variable)  (*(uint8_t *)&(variable))
#define AS16(variable) (*(uint16_t *)&(variable))
#define AS32(variable) (*(uint32_t *)&(variable))
#define AT8(variable, offset)  (*(uint8_t *)((uint8_t *)&(variable) + (offset)))
#define AT16(variable, offset) (*(uint16_t *)((uint8_t *)&(variable) + (offset)))
#define AT32(variable, offset) (*(uint32_t *)((uint8_t *)&(variable) + (offset)))

/* A structure of the game's in work RAM at 'address', 'size' bytes (ram.h: OBJECT(address)): the host's place of
   it, where it runs the other way round, so that ram.h declares its fields from its end */
void outside_work_ram(uint32_t address, uint32_t size);    /* (stops the game: game_program.c) */

static inline void *ram_at(uint32_t address, uint32_t size)
{
	address &= 0xFFFFFFu;
	if (address < SSRIDERS_WORK_RAM || address + size > SSRIDERS_WORK_RAM + SSRIDERS_WORK_RAM_SIZE)
		outside_work_ram(address, size);    /* (a structure ram.h declares in the work RAM, at an address the program keeps elsewhere) */
	return ssriders_work_ram_at(address, size);
}
#define ram(address, size) ram_at((address), (size))

/* ---- the program's data ---- */

/* The data at an address the program holds: the piece of the assets it falls in. Where none is (the program's
   code, which the game does not have), the program stops */
const uint8_t *data_at(uint32_t address);

static inline uint32_t data8(uint32_t address)
{
	return *data_at(address);
}

static inline uint32_t data16(uint32_t address)
{
	return (uint32_t)*data_at(address) << 8 | *data_at(address + 1u);
}

static inline uint32_t data32(uint32_t address)
{
	return data16(address) << 16 | data16(address + 2u);
}

/* A record of the program's data at an address the program holds (ram.h: RECORD(address)): its 'size' bytes the
   other way round, as the work RAM's structures, so that ram.h declares its fields from its end too */
const void *data_record(uint32_t address, uint32_t size);

#define DATA8(address)  data8(address)
#define DATA16(address) data16(address)
#define DATA32(address) data32(address)
#define DATA8S(address)  ((int8_t)data8(address))
#define DATA16S(address) ((int16_t)data16(address))
#define DATA32S(address) ((int32_t)data32(address))

/* A table the C reads by name (the decompiler's registry, src/table.c): its name, its address, the pointer the
   loader sets to its copy, and the bytes of its elements, which the copy has in the host's order */
typedef struct
{
	const char *name;
	uint32_t address;
	const void **data;
	uint32_t element;
} game_table;

extern const game_table game_tables[];
extern const size_t game_table_count;

/* A table read with another width than its elements': 'offset' bytes into it, as the program has it */
#define TABLE8(table, offset)  DATA8(table##_ADDRESS + (offset))
#define TABLE16(table, offset) DATA16(table##_ADDRESS + (offset))
#define TABLE32(table, offset) DATA32(table##_ADDRESS + (offset))

/* A place in the 64 KB page 'base' points into, 'link' bytes from its start; a place in the 256-byte page, 'low'
   bytes from its start (an address register whose low word or byte the code changes on its own) */
#define LINKED(base, link) (((base) & 0xFFFF0000u) | (link))
#define IN_PAGE(base, low) (((base) & ~0xFFu) | (low))

/* ---- the board's memories (addresses the code computes into them) ---- */

#define PALETTE_RAM 0x140000u
#define SPRITE_RAM  0x180000u
#define TILE_RAM    0x600000u

/* The board's sprite RAM, which the game uses as plain memory for its objects (the profile's PLAIN_HARDWARE):
   the host's place of the 'size' bytes from 'address', a big-endian value there a little-endian one here (the
   board keeps it the other way round, as the work RAM). OBJECT(address) is board(address, sizeof(struct object)) */
void outside_sprite_ram(uint32_t address, uint32_t size);    /* (stops the game: game_program.c) */

static inline void *board(uint32_t address, uint32_t size)
{
	address &= 0xFFFFFFu;
	if (address < SSRIDERS_SPRITE_RAM || address + size > SSRIDERS_SPRITE_RAM + SSRIDERS_SPRITE_RAM_SIZE)
		outside_sprite_ram(address, size);    /* (an object at an address the program keeps elsewhere: 0 reads the ROM) */
	return ssriders_sprite_ram_at(address, size);
}
#define BOARD8(address)   (*(uint8_t *)board((address), 1u))
#define BOARD16(address)  (*(uint16_t *)board((address), 2u))
#define BOARD32(address)  (*(uint32_t *)board((address), 4u))
#define BOARD8S(address)  (*(int8_t *)board((address), 1u))
#define BOARD16S(address) (*(int16_t *)board((address), 2u))
#define BOARD32S(address) (*(int32_t *)board((address), 4u))

/* A register of a device of the board, by its name: the bus hands it the read or the write */
#define io_read8(address)          mem_read8(address)
#define io_read16(address)         mem_read16(address)
#define io_read32(address)         mem_read32(address)
#define io_write8(address, data)   mem_write8((address), (uint8_t)(data))
#define io_write16(address, data)  mem_write16((address), (uint16_t)(data))
#define io_write32(address, data)  mem_write32((address), (uint32_t)(data))

/* ---- the frame, the status register and the interrupts ---- */

/* The main loop looks for its next job (the profile's FRAME_WAIT): when there is none, the board moves on to its
   next frame (frame timing, ssriders/frame.h: instructions take no time); when it is one that starts the game again
   (TRAP #2 or #3), the program starts again and frame_wait does not come back. At its other waits (the profile's
   OTHER_FRAME_WAITS: SSRIDERS_SWITCH_WAIT) the board moves on to its next frame while what the program waits for
   has not come. Then the program takes the interrupts the board raised */
void frame_wait(void);
void frame_wait_at(uint32_t wait);
void take_interrupts(void);

/* The status register's supervisor mode (0 in user mode) and its interrupt mask, 0 to 7 */
#define STATUS_SUPERVISOR   0x2000u
#define STATUS_MASK(level)  ((uint32_t)(level) << 8)

/* MOVE to SR, ANDI and ORI to SR: the status register's mode and interrupt mask (its flags are the C's own). An
   interrupt's handler goes back with return_from_exception (RTE), which puts back the status register the interrupt
   found. A TRAP's, which the C calls as a function, reads with read_status the one the TRAP found, changes it, and
   writes it back (the profile's TRAP_STATUS). STOP waits for an interrupt; RESET pulses the devices' reset line
   (the board connects none) */
uint32_t read_status(void);
void write_status(uint32_t value);
void return_from_exception(void);
void stop(uint32_t value);
void reset_devices(void);

/* The code the board runs by address: the handlers of the vectors (src/table.c) */
typedef struct
{
	uint32_t address;
	void (*function)(void);
} game_code_entry;

extern const game_code_entry game_code[];      /* sorted by address */
extern const size_t game_code_count;
void game_entry(void);                          /* the code at the reset vector */

/* What the code leaves in its registers for later code to read, global variables of the C (src/game.h): an
   interrupt's handler finds them as the code it interrupts left them, and the runtime puts them back when it
   returns (src/table.c) */
extern uint32_t *const game_context[];
extern const size_t game_context_count;

/* The default of a switch on a jump's target, with decompile.py --checks: the original would jump to 'address',
   which no case handles */
GAME_NORETURN void invalid_jump(uint32_t address);

/* Code no path reaches that sets its stack pointer to a value it reads, or keeps a frame of its own: the C, which
   has no stack, cannot go on there */
GAME_NORETURN void lost_stack(uint32_t address);

/* With tools/decompile.py --trace, every function calls game_trace when it starts and every block of code
   game_trace_block: the last ones are shown when the program stops */
void game_trace(uint32_t address);
void game_trace_block(uint32_t address);

#ifdef __cplusplus
}
#endif

/* where the C never goes: past a switch whose every case returns (C23's unreachable()) */
#ifndef unreachable
#if defined(_MSC_VER)
#define unreachable() __assume(0)
#else
#define unreachable() __builtin_unreachable()
#endif
#endif

#endif
