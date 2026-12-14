/**
 *    Name:        program.h
 *    Description: the Sunset Riders program as a port runs it: its reset, its run on a stack of its own, the frames
 *                 it makes
 *    Version:     0.1.0
 *    Created:     30-11-2026
 *    Modified:    30-11-2026
 *    Author:      Sebastian Toyos
 *
 *    license:BSD-3-Clause
 *    The program runs with frame timing (ssriders/frame.h): it takes no time, and the board moves on to the start
 *    of its next VBLANK when the program has nothing to do. Each time, after the board's VBLANK events (IRQ4),
 *    program_frame_done runs: the port applies its controls, takes the frame's hashes, and calls program_stop when
 *    it has had enough.
 */
#ifndef SSRIDERS_PROGRAM_H
#define SSRIDERS_PROGRAM_H

#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

/* The CPU as the 68000's reset leaves it, and the tables the program reads by name, from the assets: NULL, or
   what failed */
const char *program_reset(void);

/* Runs the program, on a stack of its own, until program_stop */
void program_run(void);

/* Called by program_frame_done: program_run returns */
void program_stop(void);

/* The port's, on the way to the next frame: VBLANK ends (line 16), VBLANK starts (line 240, before the board's
   events; the two the video's, when the game has one), and the frame is done (after them) */
extern void (*program_vblank_end)(void);
extern void (*program_vblank_start)(void);
extern void (*program_frame_done)(void);

/* The frames so far, the interrupts the program took and the times it started itself again (TRAP #2 and #3) */
uint64_t program_frames(void);
uint32_t program_interrupts(void);
uint32_t program_restarts(void);

#ifdef __cplusplus
}
#endif

#endif
