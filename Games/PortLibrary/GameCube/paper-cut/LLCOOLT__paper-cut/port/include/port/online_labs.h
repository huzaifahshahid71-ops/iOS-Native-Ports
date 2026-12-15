#ifndef PORT_ONLINE_LABS_H
#define PORT_ONLINE_LABS_H

/* What online play supports, and what is in Labs (0.6.0's online rework, docs/STATE_SYNC.md).
 *
 * Supported: co-op, 2 to 4 players, the host's adventure, in a relay room (or straight between the games inside
 * it) or by address. Everything else online is a Lab of the Labs framework (port/include/port/labs.h, kLabs in
 * port/settings/settings_layout.cpp), off by default, until it passes a test matrix of its own:
 *
 *   online_own     each player in their own game ($TTYD_SYNC_PICK=-1 in tests)
 *   online_watch   joining to watch (Watch..., $TTYD_SYNC_WATCH); spectate adds whom to watch
 *   online_party   the party games (Versus, Raid boss, Boss rush, Quiz party, Tattle-card duel, Bingo, Dungeon
 *                  master); lua_party the Lua mods' ones
 *   rogue          the roguelike, its runs together included
 *   ghost_races    ghost races and race rooms
 *   hub            hub lobbies
 *
 * The gate is portLabOn(id) alone; an engine way in (a start asked by $TTYD_SYNC_*, a join) asks this file's
 * portOnlineLabOr instead, which also logs the refusal. */

#ifdef __cplusplus
extern "C" {
#endif

/* portLabOn(id), and when off, logs "labs: <id> off: <what> refused" once per id and what (an engine way in) */
int portOnlineLabOr(const char* id, const char* what);
/* the Lab a co-op host's pick needs (PORT_PICK_* of port/together.h), NULL for the adventure (supported) */
const char* portOnlineLabOfPick(int pick);

#ifdef __cplusplus
}
#endif

#endif
