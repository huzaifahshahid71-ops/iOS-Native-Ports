#ifndef OPENBLOOD_PORT_HITMAN3_CHARACTERS__SDL_FRONTENEMYSDL_H
#define OPENBLOOD_PORT_HITMAN3_CHARACTERS__SDL_FRONTENEMYSDL_H

// The scan of ZPlayer::GetNearestEnemy (reprisalhandlingsdl.cpp), which the
// fibre wire's Enhanced target (strangleoverridesdl.cpp) shares.

class ZActor;
class ZPlayer;

// Visits the people the game's front enemy is chosen from, in a box about the
// player (v0 the offset of its centre in the player's frame, s0 its half
// extents): actors with a state whose geom is named "ground", valid enemies of
// the player, whose centre lies in the box and whose head the player's head
// sees. pfnVisit gets each with the box's centre (p0) and the point tested in
// it (p1), in the scan's order.
typedef void (*PortFrontEnemyVisit)(ZActor *pEnemy, const float *p0, const float *p1, void *pContext);
void PortVisitFrontEnemies(ZPlayer *pPlayer, const float *v0, const float *s0, PortFrontEnemyVisit pfnVisit, void *pContext);

#endif
