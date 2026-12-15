/**
 *    Name:        script.h
 *    Description: scripted controls for test runs: coins, service buttons, the four players' joysticks and
 *                 buttons, and memory pokes, applied when VBLANK starts in the frames a text script names
 *    Version:     0.2.0
 *    Created:     22-11-2026
 *    Modified:    28-11-2026
 *    Author:      Sebastian Toyos
 *
 *    license:BSD-3-Clause
 *    A run that applies the same script at the same frame boundaries sees the same inputs, so the game and
 *    tools/core/konami/reference/kref stay comparable frame by frame. The format is OutRunners' (its
 *    runtime/include/s32/script.h), with this board's controls.
 *
 *    Script format, one event per line, '#' starts a comment:
 *      FRAME ACTION [ARGUMENTS]        FRAME is a frame number (the VBLANKs before it), or +N for N frames
 *                                      after the previous event
 *      press INPUT [FRAMES]            pressed for FRAMES frames (4 by default), then released
 *      hold INPUT / release INPUT      pressed / released until another event changes it
 *      poke ADDRESS VALUE              writes a byte through the bus (hexadecimal address and value)
 *      end                             the run ends with this frame
 *    INPUT: coin1-coin4 service1-service4 test, and for players 1-4 leftN rightN upN downN shootN jumpN (the
 *    board has no start buttons: a player's button starts the game)
 */
#ifndef SSRIDERS_SCRIPT_H
#define SSRIDERS_SCRIPT_H

#include <stddef.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

typedef struct ssriders_script ssriders_script;

/* NULL if the script cannot be read or parsed; 'error' then says what and where */
ssriders_script *ssriders_script_load(const char *path, char *error, size_t error_size);
void ssriders_script_free(ssriders_script *script);

/* Applies what is due in 'frame': call it when the frame's VBLANK starts, the moment MAME polls the
   controls, with the VBLANKs so far (frame 0 before the program starts) */
void ssriders_script_apply(ssriders_script *script, uint64_t frame);

/* Frames the script asks to run ('end'), or 0 if it does not say */
uint64_t ssriders_script_frames(const ssriders_script *script);

#ifdef __cplusplus
}
#endif

#endif