#ifndef OPENBLOOD_PORT_ENGINE_SYSTEM__SDL_FRAMEPACINGSDL_H
#define OPENBLOOD_PORT_ENGINE_SYSTEM__SDL_FRAMEPACINGSDL_H

#include "openblood/engine_types.h"
#include <SDL3/SDL.h>

// What the system needs to know to pace the frames evenly, told once a frame
// after Present. On Android (framepacingsdl.cpp):
// - the game's frame rate, so that a 90 or 120 Hz panel can run at a rate the
//   frames divide (ANativeWindow_setFrameRate, Android 11), asked again when
//   the window's surface is made anew;
// - lWorkNS, how long the frame's own work took, without the waits for the
//   frame limiter or the display (APerformanceHint, Android 13), so that the
//   CPU governor does not clock down in the idle time and then miss the next
//   heavier frame.
// Elsewhere it does nothing.
void FramePacingFrame(SDL_Window *pWindow, uint32 lFrameRate, uint64 lWorkNS);

#endif
