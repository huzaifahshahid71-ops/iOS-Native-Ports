/**
 *    Name:        frame.h
 *    Description: where the Sunset Riders program waits for its next frame, for the tools that run it with frame
 *                 timing
 *    Version:     0.2.0
 *    Created:     30-11-2026
 *    Modified:    30-11-2026
 *    Author:      Sebastian Toyos
 *
 *    license:BSD-3-Clause
 *    The program does a frame's work in its VBLANK handler (001EF2) and in the jobs the frames leave in a queue,
 *    which its main loop (001554-00158C) runs: the pointer at 104014 is the next one, and a negative word there
 *    means there is none. At 00157E the loop reads that word: when it is negative the program has nothing to do
 *    until the next VBLANK. With frame timing (kref --timing frames, and the game) instructions take no time, and
 *    the board moves on to its next frame only there: the frames come where the program has finished its work, as
 *    on a board fast enough never to lag. The whole boot, hundreds of frames at the board's pace, comes before the
 *    first one. What else the program waits for is the EEPROM's and the Z80's, whose time machine.h says.
 *
 *    One wait more needs a frame: with the test switch held at power on the boot resets the EEPROM, and then waits
 *    for the switch to be let go (00170A-001724), which the controls do only at a VBLANK. It reads the switch at
 *    00170E: while it is held there is nothing to do until the next VBLANK, which comes before that read, so that
 *    the read sees the frame's controls. No interrupt ends this wait: the mask is 6 from 001000 on, and the
 *    K052109's is off (00101A).
 *
 *    The loops that never end, which the original only leaves by a reset, are no waits: the boot's error pages
 *    (00174A, the EEPROM's; 001A36, which the boot goes through once, when a chip is bad) and 001ED4, the other
 *    exceptions' handler. kref stops there ("the program no longer reaches its frame loop"), and so does the game
 *    on an error page (runtime/src/game_program.c's watchdog, which 001ED4 does not reset).
 */
#ifndef SSRIDERS_FRAME_H
#define SSRIDERS_FRAME_H

#include "ssriders/machine.h"

#include <stdbool.h>
#include <stdint.h>

#define SSRIDERS_FRAME_WAIT    0x00157Eu    /* move.w (A0), D1: the main loop reads the next job */
#define SSRIDERS_JOB_QUEUE     0x104014u    /* the pointer to it (104540-1046FF) */
#define SSRIDERS_SWITCH_WAIT   0x00170Eu    /* btst #7, $1c0103.l: the boot waits for the test switch to be let go */

/* The word at the head of the queue: a job, or a negative word when there is none */
static inline uint16_t ssriders_next_job(void)
{
	const uint32_t queue = (uint32_t)ssriders_read16(SSRIDERS_JOB_QUEUE, 0xFFFFu) << 16
		| ssriders_read16(SSRIDERS_JOB_QUEUE + 2u, 0xFFFFu);

	return ssriders_read16(queue & 0xFFFFFEu, 0xFFFFu);
}

/* True when the main loop, at SSRIDERS_FRAME_WAIT, finds no job */
static inline bool ssriders_frame_idle(void)
{
	return (ssriders_next_job() & 0x8000u) != 0;
}

/* True when the instruction at 'address' is a wait for the next frame that finds nothing to do. The switch is the
   board's own: a read of 1C0102 on the bus takes some of the EEPROM's time (ssriders/machine.h) */
static inline bool ssriders_frame_idle_at(uint32_t address)
{
	switch (address)
	{
	case SSRIDERS_FRAME_WAIT:
		return ssriders_frame_idle();
	case SSRIDERS_SWITCH_WAIT:
		return ssriders_board.test_switch == 0;    /* (active low) */
	default:
		return false;
	}
}

#endif
