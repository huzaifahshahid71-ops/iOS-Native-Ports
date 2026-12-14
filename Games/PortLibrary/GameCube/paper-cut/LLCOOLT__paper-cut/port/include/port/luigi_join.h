#ifndef PORT_LUIGI_JOIN_H
#define PORT_LUIGI_JOIN_H

/* How Luigi's partners join (port/src/common/luigi_join_pc.c): talk to the
 * friend in Rogueport, where the game itself puts him beside Luigi in his story window. The game's own line plays
 * unchanged, then his offer and the game's yes/no window; yes, and he joins (portLuigiJoin: the joined bit, the
 * partner fanfare and "<name> joined your party!", put out at the field's next free frame). Join regardless (owner
 * 12-08): his host needn't have joined (sec. 1.3a, portLuigiHostJobAllowed below keeps the story gates). After his
 * window, until he joins, a wait NPC of his stands at the same spot with the same NPC name and tribe (so Goombella's
 * Tattle of him is the game's own); Patty (the disc's unused sixth) waits in tik_07 from the start. Open world: every
 * friend waits from the start. "From the start" (luigi_met_all): all join at once, quietly. Luigi himself, in a
 * friend's window, points at him after his talk while that friend hasn't joined. */

#ifdef __cplusplus
extern "C" {
#endif

/* the frame hooks and the Tattle hook; called once at start (portLuigiPartnerRegister) */
void portLuigiJoinRegister(void);

/* The friend who can join now and where he waits (the Party tab's card and the Journal's Show me): his id (1..6),
 * the room (gor_01...) and the place in English words; 0 when none can join now. "Now": portLuigiCanJoin and he
 * stands somewhere (his story window has begun; in the open world, and for Patty, from the start). */
int portLuigiJoinNext(const char** map, const char** where);
/* the place he waits, in English words (the Party tab's card names it through portTrGame), NULL none */
const char* portLuigiJoinPlace(int friendId);
/* the Party tab card's Show me (win_party.c; the Journal map's mark of his room is still to come) */
void portLuigiShowMe(void);

/* Join regardless: a friend may join before his host. Until
 * the host has joined, the friend's field job (the host's job underneath) still plays his own animation and effect
 * but triggers no host-only story object (bomb walls, shell switches, gust spots, hide spots, ride gaps), so no gate
 * opens early. Blooey's Tattle opens nothing: always allowed. M1's field code asks portLuigiHostJobAllowed(f) before
 * the host-only part; when 0 it calls portLuigiHostJobHeld(f) (logs "[luigi] <name>'s field job held: his host
 * hasn't joined") and shows the line it returns (the game's encoding) in a speech bubble at him, never a bare text
 * box. Battle is never held. */
int portLuigiHostJobAllowed(int friendId);
const char* portLuigiHostJobHeld(int friendId);

#ifdef __cplusplus
}
#endif

#endif
