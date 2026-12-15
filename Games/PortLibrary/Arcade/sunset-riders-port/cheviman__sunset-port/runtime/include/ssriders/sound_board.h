/**
 *    Name:        sound_board.h
 *    Description: the game's own sound board: the decompiled sound program (src/sound/) on its Z80's timing
 *                 model, the YM2151 and the K053260
 *    Version:     0.2.0
 *    Created:     23-11-2026
 *    Modified:    29-11-2026
 *    Author:      Sebastian Toyos
 *
 *    license:BSD-3-Clause
 *    Behavior follows MAME's konami/tmnt2.cpp (ssriders_audio_map, sound_arm_nmi_w, z80_nmi_w, the routes'
 *    gains) and sound/k053260.cpp (its ports), as tools/core/konami/reference/sound/ksound_053260.cpp runs it
 *    with MAME's own chips. No MAME code: the chips are runtime/src/ym2151.c and k053260.c. The Simpsons'
 *    simpsons/sound_board.h is the model; this board has no bank (the program's 60 KB are 0000-EFFF), its Z80
 *    runs at 8 MHz beside the chips' 3.579545 MHz, and its NMI's arming is FC00.
 *
 *    The game drives it from the board's time (the 68000's cycles, SSRIDERS_CPU_CLOCK): the ports between the
 *    two CPUs are the board model's (ssriders_board.sound_ports: 0-1 the 68000 writes, 5C0601 and 5C0603, which
 *    the Z80 reads at FA00-FA01; 2-3 the Z80's answers, FA02-FA03); before the 68000 reads or writes them or
 *    raises the Z80's IRQ (its write of 5C0604), the sound board catches up with the present
 *    (ssriders_sound_run); the IRQ stays up until the Z80 takes it, as MAME's HOLD_LINE (ssriders_sound_irq);
 *    at the end of a frame the frame's samples close (ssriders_sound_end_frame).
 *
 *    The samples: the YM2151 and the K053260 each make one every 64 of their clocks (two outputs each); sample
 *    n of a chip is the one it makes from its clock 64 n on, and the Z80's time (8 MHz) counts the ones that
 *    start before it.
 */
#ifndef SSRIDERS_SOUND_BOARD_H
#define SSRIDERS_SOUND_BOARD_H

#include "ssriders/k053260.h"
#include "ssriders/machine.h"
#include "ssriders/ym2151.h"

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

/* The Z80's stack: SP starts at F800 (LD SP,F800 at 026D). Its depth is not measured yet: 128 bytes, as The
   Simpsons' program needs, until the sound program's coverage says. The decompiled program keeps what the
   original pushes in its own variables, so the RAM's hash leaves these bytes out, the reference's too
   (tools/core/konami/reference/sound/ksound_053260.cpp: ks_state_hash) */
#define SSRIDERS_SOUND_STACK_START   0xF780u
#define SSRIDERS_SOUND_STACK_END     0xF800u

#ifdef __cplusplus
extern "C" {
#endif

/* What the decompiled sound program (src/sound/, sound/support.h) runs on: runtime/src/sound_cpu.c and
   sound_board.c */
typedef struct
{
	uint8_t ram[SSRIDERS_SOUND_RAM_SIZE];    /* the Z80's, F000-F7FF */
	uint8_t answers[2];                      /* FA02-FA03 as the Z80 last wrote them (the board's ports 2-3) */
	bool answers_to_board;                   /* the answers go to ssriders_board.sound_ports too (the game) */
	ssriders_ym2151 fm;
	ssriders_k053260 pcm;
} ssriders_sound_board;

extern ssriders_sound_board ssriders_sound;

/* Where the sound program's data byte at a place (its address, 0000-EFFF) is: the game's assets' pieces, once
   the game has them; unset, game/data.h's game_sound, the ROM set's (the development tools). NULL where there
   is none (the program's code) */
extern const uint8_t *(*ssriders_sound_data)(uint32_t place);

/* The sound board at power on, at the board's present (ssriders_board.cycles): its chips on the samples' memory
   (game/data.h's game_samples), the program's tables where ssriders_sound_data says. NULL, or what failed */
const char *ssriders_sound_init(void);

/* Hooks it to the board model, for the game: before the 68000 reads or writes the ports or raises the Z80's IRQ
   (ssriders_board.sound_sync and sound_irq), the sound board catches up with the board's present
   (ssriders_board.cycles), and the Z80's answers go to the board's ports */
void ssriders_sound_attach(void);

/* The board's time moves on to 'time': the program runs up to its main loop's top past it */
void ssriders_sound_run(uint64_t time);

/* The 68000 raises the Z80's IRQ (its write of 5C0604): up until the Z80 takes it */
void ssriders_sound_irq(void);

/* Runs the board up to 'time' and closes the frame's samples: the ones each chip starts before it */
void ssriders_sound_end_frame(uint64_t time);

/* FNV-1a hashes of the frame just closed, as kref's --sound-hashes writes them: the samples of the two chips
   (the YM2151's, then the K053260's, each as MAME's floats), and the Z80's RAM without its stack, with the
   two answers */
uint64_t ssriders_sound_samples_hash(void);
uint64_t ssriders_sound_state_hash(void);

/* The frame's samples of each chip alone (0 the YM2151, 1 the K053260): which one differs */
void ssriders_sound_source_hashes(uint64_t hashes[2]);

/* The frame's samples mixed as MAME's routes do (the YM2151's first output to the left and its second to the
   right at 1.0, the K053260's two to theirs at 0.7), stereo, at the chips' rate: '*count' values, left and right
   in turn (twice the frame's samples) */
const int16_t *ssriders_sound_mix(size_t *count);
uint32_t ssriders_sound_mix_rate(void);

/* The Z80's time: the cycles of the timing model so far */
uint64_t ssriders_sound_z80_cycles(void);

/* The program's data at an address it holds (0000-EFFF): the program stops where no data is */
const uint8_t *ssriders_sound_data_at(uint32_t address);
/* The bytes at an address of the program's data as one record (a voice, a sample's, a track): on the ROM set's
   image, the bytes where they are; on the assets' pieces, a copy that holds until a few more are made (the
   assets keep each piece apart, and a record the program reads can run from one piece into the next) */
const void *ssriders_sound_record(uint32_t address);

#ifdef __cplusplus
}
#endif

#endif
