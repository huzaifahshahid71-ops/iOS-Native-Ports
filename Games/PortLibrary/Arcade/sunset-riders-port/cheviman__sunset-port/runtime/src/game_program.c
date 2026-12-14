/**
 *    Name:        game_program.c
 *    Description: the decompiled 68000 program (src/, tools/decompile.py) as a port runs it: its reset, its run on
 *                 a stack of its own, the frames, the status register, the interrupts and the TRAPs, and the
 *                 tables it reads by name, loaded from the assets
 *    Version:     0.4.0
 *    Created:     30-11-2026
 *    Modified:    30-11-2026
 *    Author:      Sebastian Toyos
 *
 *    license:BSD-3-Clause
 *    The program runs with frame timing, as kref --timing frames does (ssriders/frame.h): instructions take no
 *    time, and the board moves on to the start of its next VBLANK where the main loop finds nothing to do
 *    (frame_wait), and while the boot waits for the test switch to be let go (frame_wait_at). The interrupts it
 *    raised are taken there and after a write of the status register (take_interrupts), as MAME's core takes them
 *    between two instructions: the handler of the level's autovector runs, in supervisor mode with the mask at its
 *    level. This board raises only IRQ4, at VBLANK when the
 *    K052109's register 1D00 (603A00) has its bit 2 set, and it stays up until the program clears that bit
 *    (runtime/src/machine.c). The VBLANK handler (001EF2) clears it, reads the coins, sets it again, and
 *      - when a frame's work is still under way (10473E), goes back with RTE, which puts back the status register
 *        the interrupt found (return_from_exception);
 *      - else moves its return frame to the user's stack (001F50-001F5E, out of the C), goes on in user mode with
 *        the mask at 0 and does the frame's work, so that the next VBLANK may interrupt it, and goes back to the
 *        code it interrupted with RTR, which leaves the status register as the handler left it.
 *
 *    The C calls the handlers of the four TRAPs as functions (tools/core/m68000/function.py lifts a TRAP as a call
 *    of its vector's handler), and has no exception's frame:
 *      - TRAP #0 and #1 (001E90, 001E9A) change the interrupt mask of the status register the exception pushed
 *        ("ori.w #$600, (A7)", "andi.w #$f8ff, (A7)") and put it back with RTE: each handler keeps it in a variable
 *        (read_status) and writes it back (write_status), changed (the profile's TRAP_STATUS).
 *      - TRAP #2 and #3 (001EA4, 001EBC) start the game again, at 001150 and 001156, and never come back: each
 *        one, called as a function, would leave the main loop's calls below it for good. Only the main loop's
 *        jobs 1F and 20 take them (05B024, 05B026: the test mode's two ways out, 018A0C and 019052), so frame_wait
 *        sees them in the queue and, in place of running the job, drops every call of the program (longjmp to
 *        run_program) and runs the TRAP's handler by its vector. The job's word stays in the queue, which the
 *        start clears (0013C6-0013E4), and the registers the original's handler would have left are 0, as
 *        src/table.c gives them (while CARRIED_REGISTERS is off): the one the start is seen to use is D0, which
 *        00117A writes to 5A000D, where the data does nothing.
 *
 *    The globals that hold what the registers carry (game_context: memory_sp, and more with CARRIED_REGISTERS) are
 *    put back when an interrupt's handler returns. What a function that returns past its caller hands it
 *    (left_caller) is not one of them and does not need to be: it is a local of the caller, whose address the
 *    functions take, so a handler, with its own, cannot reach the interrupted code's.
 *
 *    The tables the C reads by name (src/table.c's registry) are the assets' pieces: the loader copies each one
 *    from its address on, as far as the pieces run without a gap, with every element turned to the host's byte
 *    order. Nothing of the program's ROM is read: the data is the assets' (game/assets.h).
 */
#include "game.h"

#include "game/assets.h"
#include "host/tasks.h"
#include "ssriders/frame.h"
#include "ssriders/machine.h"
#include "ssriders/program.h"

#include <setjmp.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define SR_MASK             0xA700u     /* the system byte: trace, supervisor, the interrupt mask */
#define SR_S                0x2000u
#define RESET_STATUS        0x2700u     /* the 68000's reset */
#define BOOT_STATUS         0x2600u     /* the boot's, from 001000, 001EA4 or 001EBC up to 001536 */
#define VECTOR_AUTO         24u         /* the autovector of level 0 (level 4: 28) */
#define VECTOR_TRAP         32u
#define MAX_DEPTH           16
#define MAX_CONTEXT         64
#define MAX_TABLE           0x10000u    /* the bytes of a table's copy, at most */

#define JOB_TABLE           0x00158Eu   /* the main loop's jobs' code (00156C "lea $158e.l, A0"), a long each */
#define JOB_OFFSET(job)     (((uint32_t)(job) & 0x3F00u) >> 6)    /* (001586-00158A) */
#define JOB_TRAP_2          0x05B024u   /* trap #2 */
#define JOB_TRAP_3          0x05B026u   /* trap #3 */

/* The watchdog's resets between two frames, at most: the boot's tests and waits, all in one frame here, do a few
   thousands, and so does the MASK ROM CHECK; a wait that a frame never ends does them for ever */
#define MAX_WATCHDOG_RESETS 200000u

void (*program_vblank_end)(void);
void (*program_vblank_start)(void);
void (*program_frame_done)(void);

static uint32_t status = RESET_STATUS;      /* the status register's system byte */
static uint32_t found[MAX_DEPTH];           /* what each interrupt being handled found there */
static bool frame_moved[MAX_DEPTH];         /* whether its handler went on in user mode: its frame is not RTE's */
static size_t depth;
static uint32_t interrupts;
static uint32_t restarts;
static uint32_t watchdog_at_frame;          /* the watchdog's resets when the last frame started */
static bool tables_loaded;

static host_task *port_task;
static jmp_buf start_point;                 /* run_program's, below every call of the program */
static uint32_t restart_vector;             /* the TRAP's the program starts again with */

static bool main_loop_seen;                 /* where the stack the C keeps in RAM is in the main loop */
static bool main_loop_stack_said;
static uint32_t main_loop_stack;

/* ---- what stops the program ---- */

/* the last functions and blocks that ran (tools/decompile.py --trace), shown when the program stops */
#define TRACE_SIZE 48
static uint32_t traced[TRACE_SIZE];
static unsigned traced_count;

void game_trace(uint32_t address)
{
	traced[traced_count++ % TRACE_SIZE] = address;
}

void game_trace_block(uint32_t address)
{
	traced[traced_count++ % TRACE_SIZE] = address | 0x80000000u;
}

/* The last function that started, with tools/decompile.py --trace (else 0) */
static uint32_t last_function(void)
{
	for (unsigned index = traced_count; index-- > 0 && index + TRACE_SIZE >= traced_count;)
		if (!(traced[index % TRACE_SIZE] & 0x80000000u))
			return traced[index % TRACE_SIZE];
	return 0;
}

static void show_trace(void)
{
	if (!traced_count)
		return;
	fprintf(stderr, "the last functions (F) and blocks (B) that ran:");
	for (unsigned index = traced_count > TRACE_SIZE ? traced_count - TRACE_SIZE : 0; index < traced_count; index++)
		fprintf(stderr, " %c%06X", traced[index % TRACE_SIZE] & 0x80000000u ? 'B' : 'F',
			(unsigned)traced[index % TRACE_SIZE] & 0xFFFFFFu);
	fprintf(stderr, "\n");
}

/* "68000 stopped: BEFORE address AFTER (frame N, SR XXXX)", as tools/core/check_scenarios.py reads it, and the end
   of the run */
GAME_NORETURN static void stop_at(const char *before, uint32_t address, const char *after)
{
	fprintf(stderr, "68000 stopped: %s %06X%s (frame %llu, SR %04X, %u interrupts deep)\n", before,
		(unsigned)address & 0xFFFFFFu, after, (unsigned long long)ssriders_board.frame, (unsigned)status,
		(unsigned)depth);
	show_trace();
	exit(3);
}

void invalid_jump(uint32_t address)
{
	stop_at("a jump to", address, ", which no case of its switch has");
}

void lost_stack(uint32_t address)
{
	stop_at("the code at", address, " keeps a stack the C does not have");
}

/* The program read its own code as data, which the game does not have */
static void code_read(uint32_t address)
{
	stop_at("the program read its code at", address, " as data");
}

/* Too many of the watchdog's resets with no frame: a wait only a frame ends, or an error page, which waits for ever
   (the boot's, when a test fails: 001A36, 00174A) */
static void on_watchdog(void)
{
	if (ssriders_board.watchdog_resets - watchdog_at_frame > MAX_WATCHDOG_RESETS)
		stop_at("no frame comes (the program waits for one where ssriders/frame.h does not say, or is on an error"
			" page); the pointer to its next job is", (uint32_t)ssriders_read16(SSRIDERS_JOB_QUEUE, 0xFFFFu) << 16
				| ssriders_read16(SSRIDERS_JOB_QUEUE + 2u, 0xFFFFu), "");
}

/* With SSRIDERS_WATCH=ADDRESS (hexadecimal) in the environment, the first write the program makes there on the bus
   from frame SSRIDERS_WATCH_FRAME on stops the run and shows the trace, if the C was written with --trace (a
   development aid; with SSRIDERS_WATCH_ALL set, every write is shown and the run goes on). The variables the C
   names are written with no bus and are not seen */
static uint32_t watched = 0xFFFFFFFFu;
static uint64_t watched_from;

static void watch_write(uint32_t address, uint16_t data, uint16_t mem_mask)
{
	if (address != (watched & 0xFFFFFEu) || ssriders_board.frame < watched_from
		|| !(mem_mask & ((watched & 1u) ? 0x00FFu : 0xFF00u)))
		return;
	fprintf(stderr, "write %04X (mask %04X) at %06X (frame %llu)\n", data, mem_mask, (unsigned)address,
		(unsigned long long)ssriders_board.frame);
	show_trace();
	if (!getenv("SSRIDERS_WATCH_ALL"))
		exit(4);
	traced_count = 0;
}

/* ---- the boot's ROM test ---- */

/* The boot adds up its program's chips (001C30): every other byte of each area of checksum_areas, the first byte's
   address, how many 4096 bytes and the address of the sum a good chip has. A quarter of what it adds up is the program's
   code, which the game does not have: while the boot runs, and only then, a byte of the code reads as whatever
   makes its area's sum good, FF from the area's first byte of code on, one byte with what is left, and 0 after it.
   That way the test finds good chips and leaves what the original leaves. The two areas from 080000 on are all
   data: their sums are the assets' own, so one that was edited there fails the test (program_reset says so) until
   the board has its own in its place (runtime/replaced.txt, as TMNT's) */
#define CHECKSUM_AREAS      0x001C8Cu
#define CHECKSUM_AREA_COUNT 4u
#define CHECKSUM_AREA_SIZE  10u
#define CHECKSUM_BLOCK      0x1000u

typedef struct
{
	uint32_t first, stop;       /* its bytes: first, first + 2 ... below stop */
	uint32_t rest_at;           /* the byte of code that reads as 'rest': FF before it, 0 after it */
	uint8_t rest;
} checksum_area;

static checksum_area checksum_areas[CHECKSUM_AREA_COUNT];

/* A byte of the code as the boot's ROM test reads it; NULL outside the areas */
static const uint8_t *code_stand_in(uint32_t address)
{
	static const uint8_t before = 0xFFu, after = 0u;

	for (size_t index = 0; index < CHECKSUM_AREA_COUNT; index++)
	{
		const checksum_area *area = &checksum_areas[index];

		if (address >= area->first && address < area->stop && ((address ^ area->first) & 1u) == 0)
			return address < area->rest_at ? &before : address > area->rest_at ? &after : &area->rest;
	}
	return NULL;
}

/* The board's program_at: the program's data as the bus reads it */
static const uint8_t *bus_program_at(uint32_t address)
{
	const uint8_t *data = assets_data_at(address);

	return data || status != BOOT_STATUS ? data : code_stand_in(address);
}

/* Works out what the areas' code reads as, from the data and the good sums: false if an area's cannot be good */
static bool find_stand_ins(void)
{
	bool good = true;

	for (uint32_t index = 0; index < CHECKSUM_AREA_COUNT; index++)
	{
		const uint32_t entry = CHECKSUM_AREAS + CHECKSUM_AREA_SIZE * index;
		checksum_area *area = &checksum_areas[index];
		uint32_t missing = data16(data32(entry + 6u));    /* the good sum, and then what the data leaves of it */
		uint32_t address;

		area->first = data32(entry);
		area->stop = area->first + 2u * CHECKSUM_BLOCK * data16(entry + 4u);
		area->rest_at = 0;
		area->rest = 0;
		for (address = area->first; address < area->stop; address += 2u)
		{
			const uint8_t *data = assets_data_at(address);

			missing -= data ? *data : 0u;
		}
		missing &= 0xFFFFu;
		for (address = area->first; address < area->stop && missing >= 0xFFu; address += 2u)
			if (!assets_data_at(address))
				missing -= 0xFFu;
		while (address < area->stop && assets_data_at(address))
			address += 2u;
		if (address < area->stop)
		{
			area->rest_at = address;
			area->rest = (uint8_t)missing;
		}
		else if (missing)
			good = false;
	}
	return good;
}

/* ---- the program's data ---- */

/* A byte of the board's bus past the program's ROM, as the 68000 reads it there: the chips, and FF where none
   answers (runtime/src/machine.c). A pointer to the program's data that the game takes past its pieces reads
   that, as on the board */
static uint8_t bus_byte(uint32_t address)
{
	const uint16_t word = ssriders_read16(address & 0xFFFFFEu, (address & 1u) ? 0x00FFu : 0xFF00u);

	return (uint8_t)((address & 1u) ? word : word >> 8);
}

static bool in_work_ram(uint32_t address, uint32_t size)
{
	return address >= SSRIDERS_WORK_RAM && address + size <= SSRIDERS_WORK_RAM + SSRIDERS_WORK_RAM_SIZE;
}

const uint8_t *data_at(uint32_t address)
{
	static uint8_t bus_bytes[8];    /* (a few: data32 reads four in one expression) */
	static unsigned next_bus_byte;
	const uint8_t *data;
	uint8_t *byte;

	address &= 0xFFFFFFu;
	if ((data = assets_data_at(address)) != NULL)
		return data;
	if (in_work_ram(address, 1u))
		return ssriders_work_ram_byte(address);    /* (a pointer the program set to the work RAM) */
	if (address < SSRIDERS_PROGRAM_SIZE)
		stop_at("the program read data at", address, ", where its assets have none");
	byte = &bus_bytes[next_bus_byte++ % 8u];
	*byte = bus_byte(address);
	return byte;
}

/* A structure ram.h declares in the work RAM, read at an address outside it: the C would read other bytes than the
   program's, so the game stops (a structure of the sprite RAM's is the board's: board()) */
void outside_work_ram(uint32_t address, uint32_t size)
{
	static int survey = -1;    /* (SSRIDERS_RAM_SURVEY in the environment: say each place once and go on) */
	static uint32_t said[256];
	static unsigned said_count;

	if (survey < 0)
		survey = getenv("SSRIDERS_RAM_SURVEY") != NULL;
	if (!survey)
		stop_at("a structure of the work RAM's at", address, ", outside the work RAM");
	for (unsigned index = 0; index < said_count; index++)
		if (said[index] == (address << 8 | size))
			return;
	if (said_count < 256)
		said[said_count++] = address << 8 | size;
	fprintf(stderr, "outside the work RAM: %06X size %u frame %llu, in the function %06X\n", (unsigned)address, (unsigned)size,
		(unsigned long long)ssriders_board.frame, (unsigned)last_function());
}

/* An object (a structure of the sprite RAM's) at an address outside it: as outside_work_ram */
void outside_sprite_ram(uint32_t address, uint32_t size)
{
	static int survey = -1;    /* (SSRIDERS_RAM_SURVEY in the environment: say each place once and go on) */
	static uint32_t said_s[256];
	static unsigned said_s_count;

	if (survey < 0)
		survey = getenv("SSRIDERS_RAM_SURVEY") != NULL;
	if (!survey)
		stop_at("an object of the sprite RAM's at", address, ", outside the sprite RAM");
	for (unsigned index = 0; index < said_s_count; index++)
		if (said_s[index] == (address << 8 | size))
			return;
	if (said_s_count < 256)
		said_s[said_s_count++] = address << 8 | size;
	fprintf(stderr, "outside the sprite RAM: %06X size %u frame %llu, in the function %06X\n", (unsigned)address, (unsigned)size,
		(unsigned long long)ssriders_board.frame, (unsigned)last_function());
}

/* A record of the program's data, its bytes the other way round (game/support.h), into one of a few copies (a
   record is read where the C names it: no pointer to one outlives its expression); in the work RAM, which is kept
   the other way round, where it is. A record the code reads only in part may lie partly outside the pieces (the
   wave spawner reads the delay byte of a record that starts on code): those bytes are no data of the program's,
   and read 0 */
#define RECORD_COPIES 32
#define RECORD_MAX    256u

const void *data_record(uint32_t address, uint32_t size)
{
	static uint8_t copies[RECORD_COPIES][RECORD_MAX];
	static unsigned next;
	uint8_t *copy;

	address &= 0xFFFFFFu;
	if (in_work_ram(address, size))
		return ssriders_work_ram_at(address, size);
	if (size > RECORD_MAX)
		stop_at("the program read a record longer than the runtime copies at", address, "");
	copy = copies[next++ % RECORD_COPIES];
	bool any = false;

	for (uint32_t at = 0; at < size; at++)
	{
		const uint32_t place = (address + at) & 0xFFFFFFu;
		const uint8_t *data = place < SSRIDERS_PROGRAM_SIZE ? assets_data_at(place) : data_at(place);

		copy[size - 1u - at] = data ? *data : 0u;
		any |= data != NULL;
	}
	if (!any)
		data_at(address);    /* (a record with no byte of data is none: it stops there) */
	return copy;
}

/* Every table of the registry: a copy of the data from its address on, as long as the pieces run, each element
   in the host's byte order. NULL, or what failed */
static const char *load_tables(void)
{
	static char problem[160];

	for (size_t index = 0; index < game_table_count; index++)
	{
		const game_table *table = &game_tables[index];
		uint32_t length = 0;
		uint8_t *copy;

		while (length < MAX_TABLE && assets_data_at(table->address + length))
			length++;
		if (length < table->element)
		{
			snprintf(problem, sizeof(problem), "the program's table %.60s (%06X) is in no asset", table->name,
				(unsigned)table->address);
			return problem;
		}
		copy = calloc(length + 4u, 1);
		if (!copy)
		{
			snprintf(problem, sizeof(problem), "no memory for the program's table %.60s", table->name);
			return problem;
		}
		for (uint32_t offset = 0; offset < length; offset++)
			copy[offset] = *assets_data_at(table->address + offset);
		/* (big endian to the host's: each element's bytes the other way round) */
		if (table->element > 1)
			for (uint32_t first = 0; first + table->element <= length; first += table->element)
				for (uint32_t low = first, high = first + table->element - 1u; low < high; low++, high--)
				{
					const uint8_t byte = copy[low];

					copy[low] = copy[high];
					copy[high] = byte;
				}
		*table->data = copy;
	}
	return NULL;
}

/* ---- the code the board runs by address ---- */

static void (*code_at(uint32_t address))(void)
{
	size_t low = 0, high = game_code_count;

	address &= 0xFFFFFFu;
	while (low < high)
	{
		const size_t middle = (low + high) / 2;

		if (game_code[middle].address < address)
			low = middle + 1;
		else
			high = middle;
	}
	if (low == game_code_count || game_code[low].address != address)
		stop_at("no code the board runs starts at", address, "");
	return game_code[low].function;
}

/* ---- the status register and the interrupts ---- */

uint32_t read_status(void)
{
	return status;
}

void write_status(uint32_t value)
{
	status = value & SR_MASK;
	if (depth && !(status & SR_S))
		frame_moved[depth - 1] = true;
}

void return_from_exception(void)
{
	/* (a TRAP's handler that comes back writes the status register itself: the profile's TRAP_STATUS) */
	if (!depth || frame_moved[depth - 1])
		stop_at("an RTE finds no interrupt's frame; the stack in RAM is at", memory_sp, "");
	status = found[depth - 1];
}

/* An interrupt's handler, with what the code carries in its registers (game_context) put back when it returns: the
   VBLANK handler saves D0-D7/A0-A6 (001F42 "movem.l D0-D7/A0-A6, $104700.l") and puts them back before it goes
   back to the code it interrupted (001FA4 "movem.l $104700.l, D0-D7/A0-A6"), and the stack pointer comes back where
   it was with its return frame */
static void run_handler(void (*handler)(void))
{
	uint32_t kept[MAX_CONTEXT];

	if (game_context_count > MAX_CONTEXT)
		stop_at("the program carries more values in its registers than the runtime keeps:",
			(uint32_t)game_context_count, " of them");
	for (size_t index = 0; index < game_context_count; index++)
		kept[index] = *game_context[index];
	handler();
	for (size_t index = 0; index < game_context_count; index++)
		*game_context[index] = kept[index];
}

void take_interrupts(void)
{
	for (;;)
	{
		const uint32_t level = (uint32_t)ssriders_irq_level();
		void (*handler)(void);

		if (level == 0 || level <= (status >> 8 & 7u))
			return;
		handler = code_at(data32(4u * (VECTOR_AUTO + level)));
		if (depth == MAX_DEPTH)
			stop_at("more interrupts nest than the runtime keeps, at", data32(4u * (VECTOR_AUTO + level)), "");
		found[depth] = status;
		frame_moved[depth] = false;
		depth++;
		status = (status & ~0x8700u) | SR_S | level << 8;
		interrupts++;
		run_handler(handler);
		depth--;
	}
}

/* ---- the frame ---- */

/* The board moves on to the start of its next VBLANK, line 240, past the end of the last one, line 16; the frame's
   place in the board's time is its number's, as kref's, whatever the waits for the Z80 took (ssriders/machine.h) */
static void next_frame(void)
{
	const uint64_t start = ssriders_board.frame * SSRIDERS_FRAME_CYCLES;

	ssriders_board.cycles = start + (uint64_t)SSRIDERS_VBLANK_END * SSRIDERS_LINE_CYCLES;
	if (program_vblank_end)
		program_vblank_end();
	ssriders_board.cycles = start + (uint64_t)SSRIDERS_VBLANK_START * SSRIDERS_LINE_CYCLES;
	if (program_vblank_start)
		program_vblank_start();
	ssriders_vblank_start();
	watchdog_at_frame = ssriders_board.watchdog_resets;
	if (program_frame_done)
		program_frame_done();
}

/* The main loop's next job, when it is a TRAP that starts the game again: the program starts again from the bottom
   of its stack (the top of this file), and this does not come back */
static void start_again(uint32_t job)
{
	const uint32_t code = data32(JOB_TABLE + JOB_OFFSET(job));

	if (code != JOB_TRAP_2 && code != JOB_TRAP_3)
		return;
	if (depth)
		stop_at("the program starts again inside an interrupt, at", code, "");
	restart_vector = VECTOR_TRAP + (code == JOB_TRAP_2 ? 2u : 3u);
	restarts++;
	longjmp(start_point, 1);
}

/* The stack the C keeps in RAM (memory_sp) is at one place every time the main loop comes here, as the original's
   A7: anywhere else, a function left it out of its place. Said once; the run goes on */
static void check_stack(void)
{
	if (!main_loop_seen)
	{
		main_loop_seen = true;
		main_loop_stack = memory_sp;
	}
	else if (memory_sp != main_loop_stack && !main_loop_stack_said)
	{
		main_loop_stack_said = true;
		fprintf(stderr, "the stack in RAM is at %06X in the main loop, and was at %06X (frame %llu)\n",
			(unsigned)memory_sp, (unsigned)main_loop_stack, (unsigned long long)ssriders_board.frame);
	}
}

void frame_wait(void)
{
	const uint16_t job = ssriders_next_job();

	check_stack();
	if (job & 0x8000u)
		next_frame();
	else
		start_again(job);
}

void frame_wait_at(uint32_t wait)
{
	if (ssriders_frame_idle_at(wait))
		next_frame();
}

void stop(uint32_t value)
{
	write_status(value);
	while (ssriders_irq_level() == 0 || (uint32_t)ssriders_irq_level() <= (status >> 8 & 7u))
		next_frame();
	take_interrupts();
}

void reset_devices(void)
{
	/* (the board connects nothing to the 68000's RESET line) */
}

/* ---- the program as a port runs it (ssriders/program.h) ---- */

const char *program_reset(void)
{
	if (!tables_loaded)
	{
		const char *problem;

		if (!assets_count())
			return "no assets are loaded";
		if ((problem = load_tables()) != NULL)
			return problem;
		tables_loaded = true;
	}
	if (!find_stand_ins())
		fprintf(stderr, "The boot's ROM test will find the program's chips bad: the data of an area that has no code"
			" is not the ROM set's (runtime/src/game_program.c)\n");
	status = RESET_STATUS;
	depth = 0;
	interrupts = 0;
	restarts = 0;
	main_loop_seen = main_loop_stack_said = false;
	watchdog_at_frame = ssriders_board.watchdog_resets;
	ssriders_board.program_at = bus_program_at;
	ssriders_board.program_outside = code_read;
	ssriders_board.watchdog = on_watchdog;
	if (getenv("SSRIDERS_WATCH"))
	{
		watched = (uint32_t)strtoul(getenv("SSRIDERS_WATCH"), NULL, 16);
		watched_from = getenv("SSRIDERS_WATCH_FRAME") ? strtoull(getenv("SSRIDERS_WATCH_FRAME"), NULL, 10) : 0;
		ssriders_board.write_watch = watch_write;
	}
	return NULL;
}

/* The program's start, and where it comes back to start again: what is in statics outlives the longjmp. The stack
   in RAM starts where the reset vector, and the two handlers' "lea $104e00.l, A7", put it */
static void run_program(void)
{
	if (setjmp(start_point) == 0)
	{
		memory_sp = data32(0);
		game_entry();
	}
	else
	{
		memory_sp = data32(0);
		main_loop_seen = false;
		code_at(data32(4u * restart_vector))();
	}
	stop_at("the program came to its end; its stack in RAM is at", memory_sp, "");
}

void program_run(void)
{
	port_task = host_task_main();
	host_task_switch(host_task_create(run_program));
}

void program_stop(void)
{
	host_task_switch(port_task);
}

uint64_t program_frames(void)
{
	return ssriders_board.frame;
}

uint32_t program_interrupts(void)
{
	return interrupts;
}

uint32_t program_restarts(void)
{
	return restarts;
}
