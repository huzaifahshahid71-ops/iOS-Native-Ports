#ifndef OPENBLOOD_PORT_HITMAN3_LEVELCONTROL__SDL_LEVELCONTROLPORTSDL_H
#define OPENBLOOD_PORT_HITMAN3_LEVELCONTROL__SDL_LEVELCONTROLPORTSDL_H

class ZHM3LevelControl;
struct sStatStruct;

bool PortPlayerUsedDisguise(ZHM3LevelControl *level);
bool PortPlayerCaughtOnTape();

// The end-of-mission counters as they stand now, for the debug overlay and
// obm.rating.live (levelcontroloverridesdl.cpp).
void PortLiveRatingStats(ZHM3LevelControl *pLevelControl, sStatStruct &stats);

#endif
