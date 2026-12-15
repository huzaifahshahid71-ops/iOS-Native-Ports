#ifndef OPENBLOOD_PORT_HITMAN3_GUI__SDL_HUDANCHORSDL_H
#define OPENBLOOD_PORT_HITMAN3_GUI__SDL_HUDANCHORSDL_H

// The launcher's widescreen HUD anchoring. While non-zero, sprite arrays move
// this far right per unit of camera depth (ZOSD sets it per element;
// engine/drawing/old/_sdl/drawbufferoverridesdl.cpp applies it).
extern float g_fPortSpriteShiftX;
// How far (logical pixels) the picture extends past the 4:3 edge on each side
// when HUD anchoring is on, or 0 (engine/drawing/old/_sdl/gpusdl.cpp).
float PortHudEdgeShift();
// The game drew its HUD this frame outside a cutscene, so the port's and the
// mods' HUD additions may show (hudstylesdl.cpp).
void PortGameHudDrawn();

#endif
