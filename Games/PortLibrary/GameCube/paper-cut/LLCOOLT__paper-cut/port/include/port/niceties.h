#ifndef PORT_NICETIES_H
#define PORT_NICETIES_H

/* Small comforts, each its own setting, off by default (port/src/common/niceties_pc.c; the rows:
 * port/settings/features/niceties.cpp; Experimental):
 *
 * - See enemy HP ("see_enemy_hp", Display > HUD and pop-ups; changes play): an enemy's HP shows as a Tattled
 *   one's does (its gauge under it while a target is picked and after a hit, its HP read out with the target),
 *   before Goombella has Tattled it. Tattling still fills the Tattle Log; the badge Peekaboo's own way is kept.
 * - Longer timers ("countdown_more_time", Accessibility > Ways to play; changes play): the story's
 *   countdowns (the Great Tree's time bomb, the alarm after it) run twice as long, and a save loaded in one
 *   gets twice the time back. The game already stops them while a menu is open. Hooktail Castle's falling
 *   ceiling keeps its own time: its countdown is the ceiling's animation, which a longer clock wouldn't slow.
 * - Music carries on ("music_carry_on", Audio > Soundtrack): an area's field track that stopped for another
 *   room's music, or none, picks up where it left off when it plays again in another room within five minutes,
 *   rather than from the top (sound.c, the disc's streams: their stg_ tracks only; a room that starts the same
 *   track again itself, a scene's, keeps the game's way). The player's own music files and linked soundtracks
 *   start from the top as before.
 * - Music on the map ("music_map_preview", Audio > Soundtrack): on the Journal's map, the place under the glove
 *   plays its music softly once the glove rests there; leaving the map, the room's own music comes back where
 *   it was. Not while the Jukebox plays a pick, Music shuffle is on, online or in a replay.
 * - Warp home ("travel_home", Helpers > Travel and maps, shown with Fast travel on; changes play): on the
 *   Journal's map, {Z} (or a click or tap on its key at the map's foot) asks fast travel for Rogueport's plaza
 *   by its first way in; fast travel's refusals hold (a scene, a timer, the story keeping Mario somewhere), and
 *   a refusal says why on the key.
 * - Partner voices ("volume_partner_voices", Audio > Volume, 0 off .. 100%): the partner gives a short sound of
 *   its own from the disc when swapped in (the field or a battle), on a level-up, and when both halves of a duo
 *   move land well; at most one every ten seconds. Sound only: the game's random numbers are left as they were.
 *
 * Tests ($TTYD_RULE_TRACE=1): "[rule] see_enemy_hp on/off: ...", "[rule] countdown_more_time on/off: ...",
 * "[rule] travel_home on/off: ..."; always: "[music] carries on: <track> at <byte>", "[map music] <area>: <track>",
 * "[map music] back to <track>", "[voices] <partner> (<why>)", "[travel] home: asked|refused ...". */

#ifdef __cplusplus
extern "C" {
#endif

struct BattleUnit;

/* battle_seq_command.c (the HP gauges, the targets' words): 1 when unit's HP is shown untattled */
int portSeeEnemyHp(struct BattleUnit* unit);

/* countdown.c countDownStart: the limit or restart time (ms) the countdown takes */
unsigned portCountdownTime(unsigned ms);

/* sound.c: stream track name (its path, no ".stm") stopped at byte pos of its data on a music channel */
void portMusicCarryStopped(const char* name, unsigned pos);
/* sound.c, as stream name's header is read: 1 with *pos where its data should start (0 from the top) */
int portMusicCarryFrom(const char* name, unsigned* pos);

/* pmario_sound.c psndMain, each frame: the map's music back once the map is gone, the partner's sounds */
void portNicetiesFrame(void);
/* win_log.c, each frame of the Journal's map: the place under the glove (its area, "gor"), or NULL */
void portMapMusicPlace(const char* area);
/* win_log.c, as the map page is left (B to the books, or the menu closed): the room's own track back at once */
void portMapMusicLeave(void);

/* duo_pc.c: a duo move's partner half landed with both halves good (kind: the partner's BattleUnitType) */
void portPartnerVoiceDuo(int kind);

/* the setting Warp home is on (fast travel's own setting aside) */
int portTravelHomeOn(void);

#ifdef __cplusplus
}
#endif

#endif
