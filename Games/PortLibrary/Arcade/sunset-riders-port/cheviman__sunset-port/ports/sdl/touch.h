/**
 *    Name:        touch.h
 *    Description: the touch screen's controls (Android, iOS): a stick where the left thumb lands, SHOOT and JUMP at the
 *                 right, COIN (START in the console version) over them, drawn over the picture, and the controls the
 *                 fingers on them hold: player 1's
 *    Version:     0.1.0
 *    Created:     10-12-2026
 *    Modified:    10-12-2026
 *    Author:      Sebastian Toyos
 *
 *    license:BSD-3-Clause
 */
#ifndef SSRIDERS_PORT_TOUCH_H
#define SSRIDERS_PORT_TOUCH_H

#include "port_sdl.h"
#include <stdbool.h>
#include <stdint.h>

/* The controls' letters, from font.bmp in the folder 'base' (with its separator; Android's: "", the APK's assets);
   shown from the start where there is a touch screen */
void touch_open(SDL_Renderer *renderer, const char *base);

/* An event: a finger on the controls; a game controller's button or stick, or a key, hides them until a finger
   touches the screen again */
void touch_event(const SDL_Event *event);

/* The board's controls the fingers hold (SSRIDERS_LEFT ... SSRIDERS_BUTTON2), and whether one holds COIN (START in
   the console version) */
uint8_t touch_controls(void);
bool touch_start(void);

/* The controls' places on a screen of 'width' x 'height' with the picture at 'picture': over it, or, on a screen
   taller than the picture by a fifth or more (an open Fold's, a tablet's) while they are shown, in the room under it,
   the picture moved to the top (its y set to 0) */
void touch_layout(int width, int height, SDL_Rect *picture);

/* The controls over a screen of 'width' x 'height', before it is presented (nothing while they are hidden) */
void touch_draw(SDL_Renderer *renderer, int width, int height);

#endif
