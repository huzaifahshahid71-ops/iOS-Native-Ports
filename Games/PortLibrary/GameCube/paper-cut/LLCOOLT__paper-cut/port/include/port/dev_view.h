#ifndef PORT_DEV_VIEW_H
#define PORT_DEV_VIEW_H

/* The Practice tab's developer view (port/settings/features/dev_view.cpp; the game's side
 * port/src/aurora/dev_view_aurora.c): the room's collision, its triggers (the case events' hit objects), its
 * loading zones (the exits' hit objects) and the hitboxes (Mario's, the NPCs' and enemies') drawn over the
 * field, and a noclip room explorer (Mario flies through everything). A rule change ("dev_view" is
 * PORT_SETTING_CHANGES_PLAY, under Console-accurate's lock-out); off online, and noclip not in a replay either. */

#ifdef __cplusplus
extern "C" {
#endif

/* "dev_view_parts" bits: what the view draws */
enum {
    PORT_DEV_VIEW_COLLISION = 1,
    PORT_DEV_VIEW_TRIGGERS = 2,
    PORT_DEV_VIEW_EXITS = 4,
    PORT_DEV_VIEW_HITBOXES = 8,
};

/* Each game frame in the field (src/system.c): the view's drawing asked for. */
void portDevViewFrame(void);
/* Why the developer view or noclip can't be on now (English), else NULL: online, (noclip) a replay. */
const char* portDevViewRefusal(int noclip);

/* Noclip: on or off (refused while portDevViewRefusal(1) says why: 0 back); its state. */
int portNoclipSet(int on);
int portNoclipOn(void);
struct MarioWork;
/* marioMain's start (src/mario/mario.c): nonzero when noclip moved Mario this frame (the stick across the
 * ground from the camera's view, A up, B down, R faster), and marioMain skips his motion and collision.
 * Headless: 0. */
int portNoclipStep(struct MarioWork* wp);

/* The room's exits and triggers as the page lists them, a line each ("exit HIT -> MAP ENTRANCE", "trigger HIT
 * CONDITION"), from the last frame the view drew; the page's thread reads it (copied under a lock). */
int portDevViewList(char* out, int size);

#ifdef __cplusplus
}
#endif

#endif
