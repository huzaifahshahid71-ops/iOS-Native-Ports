#ifndef PORT_EXPLORE_AIDS_H
#define PORT_EXPLORE_AIDS_H

/* Exploring the world (idea ballot 2: #20, #21, #24, #25, #26, #27, #28). Seven small helpers for walking the world,
 * each with its own switch (port/settings/features/explore_aids.cpp, the rows; port/src/common/explore_aids_pc.c,
 * the game side; port/src/aurora/explore_aids_aurora.c, what is drawn in the world):
 *
 *  - Landing marker ("landing_marker", Accessibility > Finding your way; on by default): while Mario is in the air
 *    (a jump, a Spring Jump, the Paper Plane, a fall, Yoshi's flutter) a small paper dot lies on the floor right under
 *    him, where the game's own shadow is, so how far off a platform is reads at a glance. It is the floor the game
 *    itself found under Mario (MarioWork.groundY, the shadow's), so it costs nothing to work out; it fades in as he
 *    rises clear of his own shadow and goes as he lands.
 *  - Corner map ("corner_map", Off / Top right / Top left; off by default, in Things to try): a compact live map
 *    (160x120 at 720p) in the picture's very corner inside the safe area, from the Area map's own drawing
 *    (port/include/port/area_maps.h): the rooms visited around Mario's as cards, the rooms their ways lead to (not
 *    visited yet) as outlines, scaled to fill the panel (at most two cells either side of Mario's room), the ways
 *    between them, Mario's room the largest card with its ways out (walked or not) and his dot where he stands, the
 *    room's name small at the top. Only in the field, never over a menu, a battle or a scene's black bars.
 *  - Signposts ("signposts", Accessibility > Finding your way; on by default): once Mario has used a pipe or a door
 *    (the area maps' record of the ways he has taken), a tiny label stands over it while he is near: where it leads,
 *    by the area map's own names ("Petal Meadows"; within the area, the area map's room number: "Rogueport Sewers
 *    05"). In the game's window and font, opening and closing as its windows do.
 *  - Partner aids ("partner_aids", Accessibility > Finding your way; on by default): small guides drawn on the floor
 *    for the moves that are hard to judge, each read from its partner's own timers: Bobbery's fuse as a ring that runs
 *    out (red in its last second), Yoshi's flutter as a ring of the air left, Flurrie's gust as the fan of floor it
 *    reaches (growing as it does), Koops's shell as the line it travels and a ring where it spins while held.
 *  - Foes stay beaten ("stay_beaten", Adventure > Twists; off by default): the field enemies the game itself keeps a
 *    record of beating (database.c's defeat records: only the map's own roaming enemies, never a story fight or one a
 *    script places) stay away for the next three times Mario comes back to that room, wherever he went between,
 *    instead of coming back as soon as he has been two rooms away or left the area. A Game Over brings them all
 *    back, as before. Online with others the players' shared rule decides, as it always has.
 *  - Quicker moments ("quick_moments", Helpers > Speed, with a row each for its four moments inside its panel; on by
 *    default): Mario's item-get pose, a treasure chest opening, a Save Block's jump and a trip through a pipe play at
 *    three times the speed, as fast-forward plays them: every frame still runs (a script waiting for an animation's end
 *    still sees it end), only sooner. Never while a window waits for the player, never online.
 *  - Wheel abilities ("wheel_abilities", inside Controls' Partner wheel; on by default): on the partner wheel, the
 *    ability button ({X}) while pointing at a partner switches to them and uses their ability once they are out (a
 *    click or a tap on the wheel's "{X} Use" prompt does the same). Held, it stays held for the ability (Koops's shell
 *    held out, Flurrie's gust kept up). Refused as the wheel refuses; {X} pointing at nobody still shows the next
 *    game's partners.
 *
 * Tests: each logs what it does, "[explore] ..." (landing marker shown and its height, corner map drawn, a
 * signpost's label, an aid drawn, a defeat kept or let back, a moment sped, the wheel's ability used). Plain C. */

#ifdef __cplusplus
extern "C" {
#endif

struct PADStatus;
struct NpcDeadInfo;

/* --- the switches ------------------------------------------------------------------------------------------------- */
int portLandingMarkerOn(void);
int portCornerMapCorner(void); /* 0 off, 1 top right, 2 top left */
int portSignpostsOn(void);
int portPartnerAidsOn(void);
int portStayBeatenOn(void);
int portWheelAbilitiesOn(void);
/* a moment's own switch, with the feature's on: 0 the item-get pose, 1 a chest, 2 a Save Block, 3 a pipe */
int portQuickMomentOn(int moment);

/* --- each game frame (port/src/common/practice_pc.c): the state below worked out, the labels posted ------------ */
void portExploreAidsFrame(void);

/* --- what the world's drawing reads (explore_aids_aurora.c), worked out each game frame ---------------------- */
typedef struct PortLandingMark {
    int shown;
    float x, y, z; /* the floor under Mario */
    float alpha;   /* 0-1 */
    float height;  /* Mario's height over it */
} PortLandingMark;
const PortLandingMark* portLandingMark(void);

enum {
    PORT_AID_NONE,
    PORT_AID_RING,  /* a ring on the floor: x, y, z its middle, r its radius, fill the share left (0-1), warn: red */
    PORT_AID_FAN,   /* a fan on the floor: x, y, z its point, r its reach now, rMax its full reach, dir and spread
                       its middle and half-width (degrees, the game's move direction: movePos's) */
    PORT_AID_LINE   /* a path on the floor: path[0..count-1] (x, z) to (x2, z2), its far end ringed (r); y the
                       height of what follows it at its far end (ringed there too when that is over a drop) */
};
/* a point of a path on the floor: y the floor there; air 1 where what follows the path is over it (in the air:
   drawn as its shadow), 2 where there is no floor under it (nothing drawn) */
typedef struct PortAimPoint {
    float x, y, z;
    int air;
} PortAimPoint;
#define PORT_AIM_POINTS 48
typedef struct PortPartnerAid {
    int kind;
    float x, y, z, x2, z2;
    float r, rMax, fill, dir, spread;
    int warn;
    float alpha;
    const PortAimPoint* path; /* PORT_AID_LINE: the path (its last point the far end) */
    int count;
} PortPartnerAid;
#define PORT_PARTNER_AIDS_MAX 3
/* the aids to draw now (up to PORT_PARTNER_AIDS_MAX), their count */
int portPartnerAidsNow(const PortPartnerAid** out);

/* Koops's shell sent out from where it is now (party_nokonoko.c's outbound shell, its ccwall: up onto floors within
   11, down onto ones within 6, else on at its height over drops; back at a wall; slowing to a stop past 120 out):
   up to max points of its way on the floor (PortAimPoint), every few units, the last where it stops; stop: x, the
   shell's own height there, z. The count (0: no Koops shell going out or held) */
struct PartyEntry;
int portKoopsShellPath(const struct PartyEntry* pe, PortAimPoint* out, int max, float stop[3]);

/* --- Corner map: the room as the overlay draws it (explore_aids.cpp) --------------------------------------------- */
typedef struct PortCornerRoom {
    int valid;
    float minX, minZ, maxX, maxZ; /* the room's floor, the world's x and z */
    float marioX, marioZ;
    int exitCount;
    struct {
        float x, z;
        int kind;  /* 0 a road, 1 a door, 2 a pipe */
        int taken; /* Mario has used it */
        int open;  /* usable now */
    } exits[16];
} PortCornerRoom;
/* the room now, and whether the map may show (the field, no menu, battle or scene) */
int portCornerMapRoom(PortCornerRoom* out);

/* --- Foes stay beaten (src/database.c, src/driver/npcdrv.c) -------------------------------------------------------- */
/* setupDataBase, the map's record already first (deadInfo[0]) and the game's own clearing not done: the records
 * aged instead (a record's visits are kept in its name's last byte, never part of the name). 1 when it took over */
int portStayBeatenMapLoad(struct NpcDeadInfo* dead, const char* mapName);
/* _npcDead: a defeat recorded in this map's record (deadInfo[0]): its visits start again */
void portStayBeatenDefeat(struct NpcDeadInfo* dead);

/* --- Quicker moments ------------------------------------------------------------------------------------------- */
/* the speed for the moment under way now, percent (100: none): speed_aurora.c takes the fastest of it and the rest */
int portQuickMomentsSpeedPct(void);
/* src/event/evt_mario.c's evt_mario_paper_pose_dokan: Mario goes into (or out of) a pipe */
void portQuickPipeMark(void);
/* src/driver/itemdrv.c: the field item get under way: 0 none, 1 its animation (Mario's pose, the window opening),
 * 2 waiting for the player (the window up, a list, a lecture) */
int portItemGetPhase(void);

/* --- Wheel abilities (port/settings/features/partner_wheel.cpp, port/src/common/gameplus_pc.c) ----------------- */
/* the wheel's player asked for the partner pointed at and their ability (the ability button, or the prompt
 * clicked or tapped); held: the button is still held (kept held for the ability). 0 when it is refused (off) */
int portWheelAbilityAsk(int wheelId, int port, int held);
/* the wheel's pad read (gameplus_pc.c's portPartnerWheelPad, before online's exchange): once the partner asked for
 * is out and Mario can use them, the ability button pressed for the wheel's player */
void portWheelAbilityPad(struct PADStatus* pads, const unsigned short raw[4]);
/* a request is waiting for its partner to come out */
int portWheelAbilityPending(void);

#ifdef __cplusplus
}
#endif

#endif
