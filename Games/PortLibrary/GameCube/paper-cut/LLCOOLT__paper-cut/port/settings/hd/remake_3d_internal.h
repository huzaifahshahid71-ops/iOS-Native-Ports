// Remake models and maps: the C++ half (remake_3d.cpp) as the game's C half (port/src/common/remake_3d_pc.c)
// calls it; no game types cross.
#pragma once

#ifdef __cplusplus
extern "C" {
#endif

/* Mario's place in the world (x, y, z; NULL none), before the room draws: which house he's inside */
void portRemake3dMarioAt(const float* pos);
/* where the player this draw's view follows is (split screen's second view: the players 2 to 4 it follows; NULL:
 * Mario's), before the room draws: the see-through walls between its eye and that player fade */
void portRemake3dViewAt(const float* pos);

/* the game's text language as the remake's model groups name it ("ja__", "en_US__", "en_GB__", "de__", "fr__",
   "es__", "it__"; remake_3d_pc.c): the save block's letter */
const char* portRemake3dLang(void);
/* the entrance Mario came in by (gp->beroEnterName; "" none) and a saved flag / word (swGet / swByteGet), for the
   remake's own load-time states (port/remake_states.h) */
const char* portRemake3dEntryBero(void);
int portRemake3dFlag(int gswf);
int portRemake3dWord(int gsw);
int portRemake3dItem(int item); /* 1 while the player carries the item (pouchCheckItem) */
int portRemake3dPlayerChar(void); /* the player now: 0 Mario, 1 Peach, 2 Bowser (MarioWork.characterId) */
/* the room's exits as the GameCube's entrance table has them (evt_bero.c's BeroINFOARR; remake_doorcheck.inc):
 * entry i (0..; 0 past the last): its hit name, kind (BeroEntry.type & 0xFFF: 0 road, 1 door, 2 pipe, 3 gate), walk
 * direction (0..7 the octants as bero_get_kind gives them, 8 up, 9 down, else none), the hit's middle (as
 * bero_get_position_normal starts from) and radius, whether its hit stands (not deleted or switched off), the next
 * map's name */
int portRemake3dExit(int i, const char** name, int* kind, int* dir, float pos[3], float* radius, int* live,
                     const char** next);

/* a character pose of model file `file` playing GameCube animation `anim` at `frame`, on matrix (model to world),
 * seen by view (NULL: a pass it isn't drawn in, only the answer); gcHeight the GameCube model's height; tint
 * RGBA or NULL. 1: drawn here (skip the GameCube draw) */
int portRemake3dCharDraw(const char* file, const char* anim, float frame, float (*matrix)[4], float (*view)[4],
                         float gcHeight, float rotY, float scale, const unsigned char* tint);
/* whether the remake model of GameCube file `file` plays the same clip in battle for the names a and b (a GameCube
 * animation, a remake clip "N_WaitA1" or alias "*<name>"), both found by its tables or aliases (not a stand-in by
 * kind); 0 without a remake row or model (remake_battle_pose_pc.c's agreement guard) */
int portRemake3dSameClip(const char* file, const char* a, const char* b);
/* field items (port/src/common/remake_items_pc.c): row `row`'s remake model file (NULL: no such row); its model's
 * height as seen (*lo..*hi in its own units: the drawn shapes at rest, a paper card's cut to its picture's opaque
 * rows) and the height portRemake3dCharDraw sizes it by (*full); 0: no model. And the picture the next draws put on
 * the common item model's card (a GXTexObj*; NULL clears it) */
const char* portRemake3dRowModel(const char* row);
int portRemake3dItemBox(const char* row, float* full, float* lo, float* hi);
void portRemake3dItemAlbedo(const void* texObj);
/* the same pose drawn into a paper form's offscreen capture (animdrv.c animPaperPoseDispSub): unturned, white, the
 * room's light left off, cut at the capture's alpha (as the GameCube draws it there). 1: drawn */
int portRemake3dCharCapture(const char* file, const char* anim, float frame, float (*matrix)[4], float (*view)[4],
                            float gcHeight, float scale);
/* the retarget (on unless $TTYD_REMAKE_RETARGET=0; port/settings/hd/remake_retarget.h): 1 when GameCube file
 * `file`'s pose should be handed over before its draws (the switch on and a map for it) */
int portRemake3dRetargetWants(const char* file);
/* after a portRemake3dCharDraw that answered 1 with a retargeted move: the GameCube group the game's side draws on
 * its own over the remake model, in the same pass (the hammer, Peach's parasol), or NULL */
const char* portRemake3dRetargetKeepPart(void);
/* with it: where the remake hand holding it is, in the world (1), or 0 (no hand found) */
int portRemake3dRetargetKeepAt(float out[3]);
/* the GameCube pose of `file` for the next portRemake3dCharDraw calls: n groups, each one's name, model matrix now
 * (all zero: hidden) and at rest, and its first texture's bind step (-1 none); n 0: none (clear it after the draw).
 * The arrays must stay valid until cleared. */
void portRemake3dRetargetPose(const char* file, int n, const char* const* names, const float (*now)[3][4],
                              const float (*rest)[3][4], const int* tex);
/* the per-character rule's query: 1 when the retarget plays GameCube animation `anim` (Mario's name) of `file` on
 * the remake model, in the field or a battle, so the move counts as covered; 0 with the switch off */
int portRemakeRetargetCovers(const char* file, const char* anim);
/* the next char draws' Wardrobe colours (remake_tint.cpp): rgb[slot] 0xRRGGBB or -1 (the game's own), n slots
 * (PORT_COSMETIC_*); NULL: none. Set by remake_3d_pc.c around a pose's draws, cleared after. */
void portRemake3dCharTint(const int* rgb, int n);
/* the next char draws' pose (animPose id; -1 none): keys a character's cross-fade apart from others of its file.
 * Set by remake_3d_pc.c around a pose's draws, cleared after. */
void portRemake3dCharInstance(int id);
/* the next char draws' role for the remake look's deferred character passes (remake_3d_deferred.inc): 1 the field
 * player, 2 his partner, 0 anyone else; stop: the field player is in an event (his silhouette hidden). Set by
 * remake_3d_pc.c around a pose's draws, cleared after. */
void portRemake3dCharRole(int role, int stop);
/* a field item's own model is drawn next (1) or not (0): its stencil-shadow records are the items' (2 long, end
 * faded). Set by remake_items_pc.c around the draw. */
void portRemake3dItemDrawing(int on);
/* the game is in a battle (a pick's "@b" aliases first, for every model) */
void portRemake3dSetBattle(int battle);
/* the next char draws are in a menu's camera (1: the Start menu's Mario, the journal's) or not (0). Set by
 * remake_3d_pc.c around a pose's draw, cleared after: a menu's character takes no room light and stays out of the
 * room's G-buffer (the GameCube's menu draws it at its own colour) */
void portRemake3dCharMenu(int menu);
/* a Bros. Attack or a duo move is under way (1) or not (0): while it is, each model file keeps the model (remake or
 * GameCube) it was first drawn with in it, so no one flips models mid-attack */
void portRemake3dHoldModels(int on);
/* the Luigi retarget (portRemakeRetargetCovers: 1 when it draws GameCube file `file`'s animation `anim` on the remake
 * model) registers itself here; unless $TTYD_REMAKE_RETARGET=0 a Play-as row's check (remake_3d.cpp rowCovered) and
 * its per-move draw count those moves as covered. Unset, or the switch off: nothing changes */
void portRemake3dSetRetargetCovers(int (*covers)(const char* file, const char* anim));
/* the room `map` (1: the remake's room stands in for it) */
int portRemake3dRoomSet(const char* map);
/* the GameCube object `name` isn't drawn */
int portRemake3dRoomSkip(const char* name);
/* the GameCube part `name` drew with the remake look on (`kept`: the joint that kept it): logged, once a room */
void portRemake3dGcDrawn(const char* name, const char* kept);
/* a kept GameCube part drawn blended at `alpha` (0..255) over the remake room: 1 when it takes the room's marks away
 * (no pass reads marks now: 0) */
int portRemake3dSeeUnmark(const char* name, int alpha);
/* the GameCube map object `name` (world: its model-to-world matrix; its joint's bounds) drawn as the remake's
 * object the room's table names for it (1: skip the GameCube draw) */
int portRemake3dRoomSwap(const char* name, float (*world)[4], const float* bbMin, const float* bbMax);
/* the GameCube map object `name`, which the remake's room stands for, drawn see-through this frame at `alpha`
 * (0..255, its lowest vertex alpha x its colour's): that region of the room fades (see-through regions) */
void portRemake3dRoomFade(const char* name, const char* path, float (*world)[4], const float* bbMin, const float* bbMax,
                          int alpha, int scripted);
/* remake_3d_pc.c, for the door follow: the room's drawn GameCube parts by index (NULL past the last), and one by
 * name now (world) and at rest (its joints' own matrices, no script transform), its world box at rest and whether
 * it is see-through; 1 shown, 0 hidden, -1 missing or not kept */
const char* portRemake3dMapPartName(int i);
/* the joint keeping part `name` drawn: itself or the first group above it the remake room doesn't stand for */
const char* portRemake3dMapPartKeptBy(const char* name);
/* the joint `up` levels above part `name` (0: its own), NULL past the top */
const char* portRemake3dMapPartUp(const char* name, int up);
/* the door links: the GameCube parts entrance `bero`'s enter/exit animations move (map animation joints, the map
 * objects its door scripts name); the count into out, -1 the room's entrance table not in yet, -2 no such door */
int portRemake3dBeroDoorParts(const char* bero, const char** out, int max);
/* the joints map animation `anim` moves, the count (up to max) into out (the reveal follow) */
int portRemake3dMapAnimJoints(const char* anim, const char** out, int max);
/* 1: portRemake3dMapPartRest answers for parts the remake room stands for too */
extern int portRemake3dRestAny;
int portRemake3dMapPartRest(const char* name, float (*world)[4], float (*rest)[4], float* lo, float* hi,
                            int* seeThrough);
/* the same for a GameCube group (now and at rest) and its i-th drawing part under it (*part, NULL past the last);
 * 1: a part under it shows, 0: all hidden, -1: missing */
int portRemake3dMapGroupRest(const char* group, int i, const char** part, float (*world)[4], float (*rest)[4]);
/* once a frame (statistics); 1: a remake room is in */
int portRemake3dFrame(void);
/* 1: a remake room (or battle stage) draws now: the remake maps on, not held, and the room's mesh loaded */
int portRemake3dRoomActive(void);
/* the field room drawn as the remake's now (not in a battle): its GameCube and remake names and the row's placement
 * {scale, tx, ty, tz, rotY degrees} (GameCube = T * Ry * S * remake); 0: none (the remake cameras) */
int portRemake3dRoomPlace(const char** map, const char** remake, float place[5]);
/* the house Mario is inside (the town blended black, his place in its probe box): its name as the remake's light
 * sets and camera curves have it ("Hotel"); NULL none */
const char* portRemake3dHouseInside(void);
/* the extracted remake folder the remake rooms are read from ("" none) */
const char* portRemake3dRootDir(void);
/* the room's placed remake record `record` (its data_Mobj name) plays its animation `anim` from now, looping or its
 * last frame held (NULL or "": back at rest); for the port's code that stands in for a remake room script (the
 * credits curtain: port/remake_end.h). Until the room changes. 1: the record is placed in this room */
int portRemake3dRecordPlay(const char* record, const char* anim, int loop);
/* the room's placed record `record`'s model-to-world matrix (world) as the room last drew it (this frame or the
 * last); the first call starts keeping it, so it answers from the next room draw on. 1: drawn, world set; 0 not
 * (not placed, left out, no remake room). For the port's code that draws on a record (the credits' back screen,
 * remake_credits.cpp) */
int portRemake3dRecordPlace(const char* record, float (*world)[4]);
void portRemake3dRoomDraw(float (*view)[4]);
/* bgdrv.c's backdrop is left out (1): the remake room has a sky of its own (the kept-GameCube sweep) */
int portRemake3dBgSkip(void);
/* bgdrv.c's backdrop colour scale where it draws in a remake room: 1/h (the light pass's headroom), else 1 */
float portRemake3dBgGain(void);
/* the room's late see-through pass (door leaves at their parts' alpha), after the characters */
void portRemake3dRoomLate(float (*view)[4]);
// the map's blend colours multiplied (white: none), applied to the next room draws
void portRemake3dRoomTint(const unsigned char* rgba);
/* 1: a remake room or battle stage is drawn and its render_params set was read (the set decides the fog) */
int portRemake3dHasSet(void);
/* debug ($TTYD_REMAKE_FEETLOG), in GameCube units on the remake room's drawn mesh: the surface straight above or
 * below (x, z) nearest height y within `range` (1: found; floorY, its material's name), and the first surface on the
 * segment from -> to (1: hit; t its fraction along it, its material) */
int portRemake3dFloorNear(float x, float y, float z, float range, float* floorY, const char** mat);
int portRemake3dSegmentHit(const float* from, const float* to, float* t, const char** mat);
/* Flip to 3D: a box of the room (GameCube units) faded to alpha (0..255) this frame, as a see-through region */
void portRemake3dFlipRegion(const float* lo, const float* hi, int alpha);

#ifdef __cplusplus
}
#endif
