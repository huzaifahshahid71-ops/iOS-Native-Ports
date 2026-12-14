#ifndef OPENBLOOD_PORT_HITMAN3_CHARACTERS__SDL_LOOKPORTSDL_H
#define OPENBLOOD_PORT_HITMAN3_CHARACTERS__SDL_LOOKPORTSDL_H

#include "engine/zstdlib/zmath.h"

// The mouse's turn for this frame as 47's mouse controls work it out (third person,
// or first person when bStrafe), before ZHM3MovementControl's turn multiplier
// (mouseturnoverridesdl.cpp). The stick controls add it, so the mouse looks
// while the left stick moves 47 (movementoverridesdl.cpp).
void PortMouseLook(bool bStrafe, V2 &vTurn);
// The look speed of either device: the options' look speed, negated on an
// inverted axis, as 47's controls read it (CConfiguration::m_fMouseSpeed).
void PortLookSpeed(V2 &vSpeed);
// g_fZoomInputScale as the first-person controls clamp it before use.
float PortZoomInputScale();

#endif
