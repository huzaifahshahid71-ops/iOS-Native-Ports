#ifndef PORT_REMAKE_LOOK_H
#define PORT_REMAKE_LOOK_H

/* Remake look (Graphics > Remake look and HD, port/settings/features/remake_look.cpp): the remake's look in three
 * rows, each greyed until a remake is linked (Your games):
 *
 *  - Remake characters ("remake_look": Off / Auto / On / On, lighter / Custom; Auto by default): the remake's
 *    characters (Mario, partners, NPCs), enemies, items and effects. On, lighter is the old Remake look quality's
 *    Light (smaller textures, less bloom). Its switch for each of the four and Detail (Full, Lighter) are always shown: the level sets them all, and one changed by hand makes it Custom.
 *  - Remake menus ("remake_menus": Off / On / Custom; On by default): its menus and windows, icons, HUD, battle
 *    icons, Tattle pictures, the title screen and place names. Its switch for each is always shown, set by the level (one changed by hand: Custom).
 *  - Remake rooms ("remake_rooms": Off / Auto / On / On, lighter / Custom; Experimental, off by default; labs.h PORT_REMAKE_ROOMS 0 stashes them): its maps
 *    and battle stages, placed objects (blocks, switches, pipes, chests: the mobj rows), lighting and cameras. On,
 *    lighter takes Light's costs for older PCs. Custom shows Maps, Objects, Lighting (Full, Lighter, Off: the room's
 *    base light), Shadows (no sun shadow pass is drawn now) and Cameras. Rooms on with the characters Off turns the characters on (Auto); the
 *    characters turned Off turns the rooms off.
 *
 * Auto (characters and rooms) picks On or On, lighter for this machine: first from the hardware (the GPU's type,
 * its video memory where known, threads, memory, the platform; remake_look.cpp pickFromHardware), then by measuring
 * the first remake room: frames clearly slower than 60 a second step it down (rooms: On -> lighter -> lighting off,
 * then the characters On -> lighter), never back up, with a notice once. The result is kept per machine in
 * settings.txt (remake_auto_gpu, _chars, _rooms) and shown on the row ("Auto (lighter)"). $TTYD_REMAKE_AUTO_STEP=0/1
 * turns the measuring off/on (off by default under $TTYD_FAST).
 *
 * The old parts keep their keys and readers (remake_models_on, remake_maps_on, remake_quality, texture_remake_icons,
 * _ui, _hud, _battle, _tattle, remake_place_names), held at what the rows make of them for the run
 * (portSettingsExtraHoldRun); a part's key a test sets itself is left as set. The new seams read portRemakeLookPart.
 *
 * Saves: a settings.txt from before 0.6.0's one switch (mark remake_look_060) and from before the two-row split
 * (remake_rooms_060) are carried over as before; one from before this split (remake_levels_060) has its numbers
 * moved to the new lists (On stays On, On, lighter stays On, lighter, Off stays Off), and Remake menus follows the
 * old row (Off with it off, else On). $TTYD_SET_remake_look and _remake_rooms take the old numbers (0 off, 1 on,
 * 2 on, lighter), as the test rows were written, unless $TTYD_REMAKE_LEVELS=new. */

#ifdef __cplusplus
extern "C" {
#endif

/* settings_aurora.c's portSettingsLoad, after portLabsCarryOver: the one-time upgrades, the aliases and the parts'
 * holds */
void portRemakeLookCarryOver(void);
/* gameplus.cpp's portSettingWhyLocked: the switch greyed until a remake is linked, NULL otherwise */
const char* portRemakeLookWhyLocked(const int* value);
/* any of the remake look on, for this run (the player's, or a test's) */
int portRemakeLookOn(void);

/* the parts the readers ask per draw (port/src/common/remake_parts_pc.c, both backends) */
enum {
    PORT_RM_PEOPLE,  /* Mario, partners, NPCs (remake_3d.cpp portRemake3dCharDraw, a row not an object's) */
    PORT_RM_ENEMIES, /* the same for an enemy's draw (portRemakeDrawingEnemy) */
    PORT_RM_ITEMS,   /* items as the remake's models (remake_items_pc.c) */
    PORT_RM_EFFECTS, /* the remake's effects (remake_fx_pc.c) */
    PORT_RM_TITLE,   /* the remake's title scene (remake_title.cpp) */
    PORT_RM_OBJECTS, /* placed objects, the mobj rows (remake_3d.cpp charRow) */
    PORT_RM_SHADOWS, /* the sun's shadows (the room light's shadow map, port/include/port/room_light.h) */
    PORT_RM_CAMERAS, /* the remake's road and cutscene cameras (remake_cam_follow_pc.c, remake_camshots_pc.c) */
    PORT_RM_PART_COUNT
};
int portRemakeLookPart(int part);
/* the rooms' lighting: 0 full, 1 lighter (Light's costs), 2 off (the room's base light). Read by the rooms once per room (remake_perf.cpp) */
int portRemakeRoomLight(void);
/* remake_look.cpp: the parts (PORT_RM_PART_COUNT values) and the rooms' lighting */
void portRemakeLookPartsSet(const int* parts, int roomLight);
/* npcdrv.c and battle_disp.c around a draw: an enemy's (a field NPC with a battle, a battle unit on the enemies'
 * side), 0 after */
void portRemakeDrawAsEnemy(int enemy);
int portRemakeDrawingEnemy(void);
/* battle_disp.c around a part's draw: a part thrown apart from its unit (no main part, untargetable, placed in the
 * world: a projectile), 0 after. Remake characters swaps characters only: such a draw stays the GameCube's
 * (remake_3d.cpp portRemake3dCharDraw) */
void portRemakeDrawAsThrown(int thrown);
int portRemakeDrawingThrown(void);

#ifdef __cplusplus
}
#endif

#endif
