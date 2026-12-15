#ifndef PORT_WORLD_PEOPLE_H
#define PORT_WORLD_PEOPLE_H

/* Paper Cut's people who talk in the game's rooms without a fixed spot of their own (port/src/aurora/
 * world_people_aurora.c): the Paper Cut guide in Rogueport's plaza (port/include/port/pc_guide.h) and the partners
 * at home after the story (port/include/port/partners_home.h). Each has a room and a place it would like to stand
 * (its anchor); on a visit the room is searched once around it, on a 25-unit grid, for the nearest spot with
 * floor at Mario's height, a wall within 45 behind (the person faces away from it), nobody within 70 and nothing
 * of the story's in reach (port/include/port/world_npc_clear.h's portWorldSpotBlocks: no way out, door, A spot,
 * person, block or item near). A room with no such spot within 400 of the anchor places nobody, logged. The
 * search is spread over a few frames. Never online, in a replay, or while Mario hasn't the controls.
 *
 * A talk is steps the person's feature writes: each step a line (English, translated with portPgTr and laid
 * out as the game's speech) and, if it asks, a choice (English rows split by '|'); the answer comes to the next
 * step. Logged "[people] ...". */

#ifdef __cplusplus
extern "C" {
#endif

typedef struct PortPerson {
    const char* name;  /* the NPC's (pc_..., 15 letters at most) */
    const char* map;   /* its room */
    const char* model; /* the game's model and its standing animation */
    const char* anim;
    const char* tribe; /* the game's Shift-JIS name for the talk's speaker kind, or NULL */
    float ax, az;      /* the anchor */
    /* 1: stands here now (its feature on, its story point...) */
    int (*wanted)(int id);
    /* a talk's step (0 first; answer: the row picked at the step before, -1 none). Writes the line (English, or
       already the menu language's with made 1) into line, and rows ("a|b|c", English) to ask, or "" for none;
       returns 1 when another step follows (it gets the answer), 0 when the talk is over. */
    int (*step)(int id, int step, int answer, char* line, int lineSize, char* rows, int rowsSize, int* made);
    int id; /* the feature's own number for it */
    /* 1: the anchor is the spot itself, picked by hand from the room's collision and a still from the player's way
       in (the placement rows, tests/port/testpass/place_*.json): it stands at (ax, ay, az) facing ry whenever the
       spot is clear (its floor, nobody within 60, nothing of the story's in reach), whatever height Mario came in
       at; else the search below. 0: the search from the anchor (the nearest free spot by a wall) */
    int spot;
    float ay;
    int ry;
} PortPerson;

/* at start (portPostgameExtraInit, before the mods): the people's features (the guide, the partners at home)
 * and the ones that share their frame (the album, the Tattle heads-up, the field studies) */
void portWorldPeopleInit(void);
/* the people (at most 16), once at start */
void portPeopleAdd(const PortPerson* p);
/* each game frame (the frame hook portWorldPeopleInit adds) */
void portPeopleFrame(void);
/* the person is placed in this room now */
int portPeopleHere(const char* name);
/* take the person away now (a partner who joined the party) */
void portPeopleRemove(const char* name);

#ifdef __cplusplus
}
#endif

#endif
