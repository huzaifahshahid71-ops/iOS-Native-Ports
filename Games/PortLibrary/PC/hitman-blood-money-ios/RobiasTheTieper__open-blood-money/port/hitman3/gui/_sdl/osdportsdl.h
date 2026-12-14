#ifndef OPENBLOOD_PORT_HITMAN3_GUI__SDL_OSDPORTSDL_H
#define OPENBLOOD_PORT_HITMAN3_GUI__SDL_OSDPORTSDL_H

class ZOSD;

// The HUD overlay's state as drawn, for the port's HUD features and the Lua mods
// (osdoverridesdl.cpp): whether the crosshair shows, the health bar (0 to 1),
// the suspicion meter (0 to 100) and the highest tension level a watching actor
// holds (eInterestlevel_Neutral when none).
bool PortOsdCrosshairShown(ZOSD *pOsd);
float PortOsdHealth(ZOSD *pOsd);
float PortOsdTension(ZOSD *pOsd);
int PortOsdTensionLevel(ZOSD *pOsd);

#endif
