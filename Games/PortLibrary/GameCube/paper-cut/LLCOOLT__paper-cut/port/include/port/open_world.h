#ifndef PORT_OPEN_WORLD_H
#define PORT_OPEN_WORLD_H
#include "port/save_words.h"

/* Paper Cut's own open world (docs/RANDOMIZER.md, "Paper Cut's open world";
 * port/src/common/open_world_pc.c). A file is an open-world file when its
 * GSW block from PORT_OPEN_GSW holds the stamp: the seed, what is shuffled
 * and each chapter's own story. Everything here does nothing for any other
 * file, so the game is the original one unless a file was started as one.
 *
 * The game code calls these from small TARGET_PC blocks:
 * - swdrv.c: GSW 0 (the story) read and written through the current
 *   chapter's own story (portOpenStoryGet/Set);
 * - mario_pouch.c: a partner's item joins the partner, the Super Boots twice
 *   are the Ultra Boots, the Castle Keys open any of the castle's doors
 *   (the Steeple Keys, the palace's likewise); the Star Power maximum
 *   follows the stars Mario has;
 * - evt_pouch.c: a scene that sends the party away brings back who was there;
 * - evtmgr_cmd.c: a partner's own joining scene gives what was placed there;
 * - seq_load.c: a new file started while the randomizer is on is stamped;
 * - gor_04.c: the station's attendants say whose way in the room is (the
 *   train's, chapter 6, or the blimp's, chapter 3: portEvtOpenRoomChapter);
 * - gor_01.c: the Ultra Hammer's chest stays whatever hammer Mario has
 *   (portEvtOpenWorld);
 * - gon_06.c, usu_01.c, dou_07.c: a black chest gives what was put there,
 *   shown as an item (portEvtOpenChest);
 * - evt_msg.c: a joining scene that gave something else leaves out the
 *   partner's lines (portOpenMuteLine);
 * - tik_05.c: the Thousand-Year Door's scene shows the stars Mario has
 *   (portOpenStarShown), the pedestal's the star of the chapter done
 *   (portEvtOpenStretchStar). */

#ifdef __cplusplus
extern "C" {
#endif

/* GSW 1920..2010 (port/include/port/save_words.h: every port feature's words) */
enum {
    PORT_OPEN_GSW = PORT_GSW_OPEN_FIRST,
    PORT_OPEN_MAGIC = PORT_OPEN_GSW,      /* "PCOW" */
    PORT_OPEN_VERSION = PORT_OPEN_GSW + 4, /* the stage the file was made with */
    PORT_OPEN_POOLS = PORT_OPEN_GSW + 5,   /* ttyd_rando::Pool bits */
    PORT_OPEN_STICKY = PORT_OPEN_GSW + 6,  /* the chapter last played (title cards, intermissions) */
    PORT_OPEN_GOAL = PORT_OPEN_GSW + 7,    /* the Crystal Stars that are the goal (0: all of the stage's); with
                                              PORT_OPEN_GOAL_SHINES, a Shine Sprite hunt: the low bits its count */
    PORT_OPEN_SEED = PORT_OPEN_GSW + 8,    /* the seed text, NUL-terminated */
    PORT_OPEN_SEED_MAX = 48,
    PORT_OPEN_TRACKS = PORT_OPEN_GSW + 56, /* u16 per chapter 0..9: its story (0: not begun) */
    PORT_OPEN_AWAY = PORT_OPEN_GSW + 76,   /* partners a scene sent away (bit per party id) */
    PORT_OPEN_FLAGS = PORT_OPEN_GSW + 77,  /* PORT_OPEN_FLAG_* */
    PORT_OPEN_ORDER = PORT_OPEN_GSW + 78,  /* the chapters in the order they were done (8 bytes, 0: none yet) */
    PORT_OPEN_LOGIC = PORT_OPEN_GSW + 86,  /* the logic's version the file's placements were made with */
    PORT_OPEN_RULES = PORT_OPEN_GSW + 87,  /* 4 bytes: PortOpenRules (level, tricks, extra, entrances) */
    PORT_OPEN_END = PORT_OPEN_GSW + 91,    /* past the open world's bytes (PORT_GSW_OPEN_LAST + 1); the GSWs after
                                              them are other features' (save_words.h) */
    PORT_OPEN_GOAL_SHINES = 0x80,          /* PORT_OPEN_GOAL: a Shine Sprite hunt */
    PORT_OPEN_FLAG_GOAL = 1,               /* the goal's notice was shown */
    PORT_OPEN_FLAG_AP = 2,                 /* an Archipelago file: the server's seed (portOpenApFile) */
    PORT_OPEN_STAGE = 3,                   /* this build's stage (PORT_OPEN_VERSION): chapters 1 to 8 */
    /* this build's logic (PORT_OPEN_LOGIC, ttyd_rando::Options::pcLogic): 0 before the
     * one-way trips (a file from then keeps its placements), 1 with them, 2 with the eaten
     * items' places and the places a disc can't write kept out (the same draws on every disc) */
    PORT_OPEN_LOGIC_VERSION = 2,
};

/* A file's rules beyond the seed, pools and goal (0.5.0), one byte each in
 * the stamp: the logic level (ttyd_rando::LogicLevel), the tricks counted on
 * (pcTricks' bits), more pools and options (PORT_OPEN_X_*) and the entrance
 * shuffle's kinds (PORT_OPEN_ENTRANCE_*). All 0: as before them. */
typedef struct PortOpenRules {
    unsigned level, tricks, extra, entrances;
} PortOpenRules;
enum {
    PORT_OPEN_X_SHOPS = 1,        /* shop stock shuffled among the shops */
    PORT_OPEN_X_TROUBLES = 2,     /* troubles' rewards in the shuffle */
    PORT_OPEN_X_MYSTERY = 4,      /* items lying about shown as a Mystery until picked up */
    PORT_OPEN_X_MOVES = 16,       /* the partners' rank-up moves found as items (rando_gen.h's kExtraMoves) */
    PORT_OPEN_ENTRANCE_GATES = 1,      /* the chapters' pipes lead to other chapters */
    PORT_OPEN_ENTRANCE_ROOMS = 2,      /* room doors swap within their area (pc_doors.h) */
    PORT_OPEN_ENTRANCE_MIX = 4,        /* the ways between areas mix across the world */
    PORT_OPEN_ENTRANCE_TRANSPORTS = 8, /* the blimp, the ship and the train lead to one another's destinations */
};

/* This file is an open-world file. */
int portOpenOn(void);
/* its seed's text ("" if it isn't one) */
const char* portOpenFileSeed(void);
/* its goal: the Crystal Stars it asks for (0: all of its stage's, a Shine Sprite hunt, or not one) */
int portOpenFileGoal(void);
/* its Shine Sprite hunt: the Shine Sprites that open the Thousand-Year Door (0: none, the Crystal Stars), and those
 * found so far (the places holding one on its seed whose flags are set: spent ones count) */
int portOpenFileShineGoal(void);
int portOpenShinesFound(void);
/* the C++ side's count behind portOpenShinesFound (open_world_trips.cpp, every backend) */
int portOpenShinesCount(void);
/* the hunt's goal reached now: its notice once (1 when it was just shown) */
int portOpenShineGoalCheck(void);
/* GSW 0 as the current chapter sees it (raw: the game's own value) */
int portOpenStoryGet(int raw);
/* GSW 0 as portOpenStoryGet reads it, changing nothing (no room noted, no
 * Rogueport catch-up, no chapter last played): swStoryPeek, for readers
 * outside the game's own logic (menus, Discord, achievements) */
int portOpenStoryPeek(int raw);
/* GSW 0 written: 1 if it went to the current chapter's own story */
int portOpenStorySet(int value);
/* the chapter whose story the current map reads (0: the game's own) */
int portOpenTrack(void);
/* An item the pouch is asked about or for, as this file has it: a Castle Key
 * for any Castle Key. */
unsigned portOpenItemAlias(unsigned item);
/* pouchGetItem: 1 if this item was given otherwise (a partner joined) */
int portOpenGetItem(int item);

/* the item really given for a placed one (a second Super Boots/Hammer: the Ultra), for the get-item display */
int portOpenProgressiveItem(int item);
/* evt_pouch.c: a script sends a partner away (left) or brings one back
 * (join); join returns 1 to leave it out (not found yet in this file) */
int portOpenPartyLeft(int partner);
int portOpenPartyJoin(int partner);
/* mario_pouch.c, pouchGetStarStone: the Star Power maximum by the stars
 * Mario has; the goal reached */
void portOpenStarStone(void);
/* evtmgr_cmd.c, CALL_CHILD: the script to run instead */
struct EventEntry;
void* portOpenChildScript(struct EventEntry* entry, void* script);
/* seq_load.c, a new file: stamped if the randomizer is armed for one */
void portOpenNewFile(void);
/* $TTYD_OPEN_SEED for a scripted run, or NULL (also online and in replays,
 * where the randomizer's settings are the session's) */
const char* portOpenTestSeed(void);
/* a test or a scripted run: stamp the file in play with this seed */
void portOpenStamp(const char* seed, unsigned pools, int goal);
/* Archipelago's open world (docs/ARCHIPELAGO.md, "Chapters in any order"): a file started while the
 * built-in client plays a server's seed (no TTYD AP mod) is an open-world file whose items and places
 * are the server's. Each chapter's story runs on its own as in Paper Cut's open world, and each
 * chapter's way in asks what the TTYD apworld's logic asks (tools/port/ap_open_check.py checks the two):
 * - none of Paper Cut's placements, partner items, gates or trip checks (the server's seed is the world);
 * - Rogueport's story stays where the prologue leaves it (its scenes after a chapter never play; the
 *   places they give are checked by the client when the apworld's rule for them holds);
 * - the Contact Lens in hand opens the west gate; the Sun and Moon Stones in hand show their sockets;
 * - chapter 5: Bobbery and the Skull Gem in hand take Keelhaul Key's story to Skull Rock; the pipe from
 *   the sewers lands Mario on the island as the ship does;
 * - chapter 6: Zip Toad's catch doesn't wait for a Briefcase Mario doesn't have;
 * - chapter 7: General White is awake when Mayor Dour sends Mario after him, and the Goldbob Guide in
 *   hand is Goldbob's go-ahead for the cannon;
 * - the Thousand-Year Door opens with the slot's palace stars (its goal stars with the palace skip). */
int portOpenApFile(void);
/* stamp the file in play as one (seed: the server's seed and slot, as text; doorStars: the Crystal
 * Stars the Thousand-Year Door asks for) */
void portOpenApStamp(const char* seed, int doorStars);
/* a chapter's own story (1..8; 0 when it isn't an open-world file) */
int portOpenChapterStory(int chapter);
/* $TTYD_OPEN_SELFTEST: the items and stories checked at once (PASS/FAIL lines) */
void portOpenSelfTest(void);
/* each field frame (gameplus_pc.c): in an open-world or Archipelago file, Professor Frankly sent home once the
 * story is past the prologue's walk back to his house (the scene that would have done it skipped) */
void portOpenFranklyFrame(void);
/* Script functions (USER_FUNC): the room reads this chapter's story for the
 * rest of the visit (args[0]: the chapter); 1 into args[0] if this file is an
 * open-world file */
int portEvtOpenRoomChapter(struct EventEntry* event, int isFirstCall);
int portEvtOpenWorld(struct EventEntry* event, int isFirstCall);
/* The one-way trips (Flavio's ship, the train's first ride, the cannon to
 * the moon) with no way back until their chapter's scene ends: args[0] the
 * trip (0 the ship, 1 the train, 2 the moon), 1 into args[1] if Mario may
 * take it. In an open-world file he may only once it can be finished from
 * what he holds and what lies on the way (the seed's logic counts on the
 * same: rando_gen.cpp's pcTripCanEnd); in any other file always. */
int portEvtOpenTripReady(struct EventEntry* event, int isFirstCall);
/* for the C++ side's portOpenTripCanEnd: what Mario holds (a key item's count
 * in the pouch, as this file counts it; a partner in the party; the Crystal
 * Stars) */
int portOpenHeldCount(int item);
int portOpenPartnerIn(int partner);
int portOpenStarsIn(void);
/* a place's flag (kTtydApLocations' gsw: type 0 a GSW at least value, 1 a GSWF) */
int portOpenPlaceFound(int type, int offset, int value);
/* the file's stamp: its seed, what is shuffled, its goal and its logic's version */
void portOpenStampRead(char* seed, int seedMax, unsigned* pools, int* goal, int* logic);
/* the file's rules beside it (PORT_OPEN_RULES; all 0 in a file from before them) */
void portOpenRulesRead(PortOpenRules* out);
/* written into the file in play (after portOpenStamp) */
void portOpenStampRules(const PortOpenRules* rules);
/* seqdrv.c's seqSetSeq, a map change: through a chapter gate's pipe (either
 * way), where the file's entrance shuffle sends it (map and bero changed) */
void portOpenGate(const char** map, const char** bero);
/* the C++ side (open_world.cpp): the gate gate's pipe leads to (0..3), itself if not shuffled */
int portOpenGateTarget(int gate);
/* the rides (0 the blimp, 1 Flavio's ship, 2 the train): where ride leads now, as the ride it stands in for */
int portOpenRideTarget(int ride);
/* the room doors and the ways between areas (pc_doors.h): Mario leaving room `room` by the door that leads to
 * map/bero in the game; 1 and where it leads now (toMap, toBero) if the file's shuffle moved it */
int portOpenDoorLead(const char* room, const char* map, const char* bero, const char** toMap, const char** toBero);
/* itemdrv.c: a place's item shows as a Mystery (this file's rules, or this
 * run's randomizer: portRandoRunMystery) */
int portOpenMystery(void);
/* the C++ side (ttyd_rando.cpp; 0 headless): this run's randomizer shows mystery items */
int portRandoRunMystery(void);

/* The C++ side (port/archipelago/open_world.cpp, Aurora; stubs in port/src/headless/platform/headless.c) */
/* the item a partner's own place holds: 0x1000 + party id for a partner, an
 * item id, or 0 to leave it */
int portOpenPartnerReward(int partner);
/* the area's linked: its script words written and its partner scene known */
void portOpenAreaLinked(const char* area);
/* the new file's stamp: 1 if the randomizer is armed for it (seed, pools and goal out), 0 if
 * it isn't on, -1 if it is but the seed can't be made (the file is the game's own) */
int portOpenArmNewFile(char* seed, int seedMax, unsigned* pools, int* goal);
/* and its rules (the settings' logic level, tricks, more pools, entrances), after a 1 */
void portOpenArmRules(PortOpenRules* out);
/* a notice's text in the player's language (portTr) */
const char* portOpenText(const char* english);
/* a speech bubble's text laid out as the game's: lines of 30 columns, <p> a new box after a
 * wait for A (a static buffer, the last two kept) */
const char* portOpenSpeech(const char* text);
/* msgSearch: the open world's own messages (the partners' items, the trips'
 * refusals), or NULL */
const char* portOpenMsg(const char* tag);
/* the one-way trip (portEvtOpenTripReady's) can be finished from what Mario
 * holds and the places found, on this file's seed (1 if it isn't one):
 * port/archipelago/open_world_trips.cpp, on every backend */
int portOpenTripCanEnd(int trip);
/* the area's partner scene (all_party_lecture), from portOpenAreaLinked */
void portOpenSetLecture(void* script);
/* the game's unused items named and drawn as this file's (or an Archipelago session's) things: the open
 * world's partners, or the TTYD apworld's own ids (10 Coins, the partners, the Briefcase); again whenever
 * the file or the session changes (open_world_pc.c, ap_native_game_pc.c) */
void portOpenPrepareItems(void);

/* the coins a coin picked up at the place with saved flag gswf (a GSWF index) gives: 10 where this
 * open-world file's seed put the apworld's "10 Coins" (its words hold the game's coin), 1 otherwise
 * (port/archipelago/open_world.cpp) */
int portOpenCoinsAt(int gswf);

/* 1 when word is a script word of the area linked now that this open-world file's seed wrote the apworld's
 * "10 Coins" into (as the game's coin): the coin a script gives there (evt_item_entry's, evt_pouch_add_item's,
 * often with no saved flag of its own) is worth ten (port/archipelago/open_world.cpp) */
int portOpenTenCoinsWord(const void* word);

/* 1, once, when a partner's place or a black chest just gave its scene the apworld's "10 Coins" (as the game's
 * coin, through the scene's variables, so no word to match): asked by the coin got next (itemdrv.c, evt_pouch.c) */
int portOpenTenCoinsNext(void);

/* the item ids a partner's item takes in this file (the game's unused key items) */
int portOpenPartnerToken(int partner);

/* tik_05, the Thousand-Year Door's scene: Crystal Star 1..7 is shown (1
 * unless this is an open-world file and Mario hasn't got it) */
int portOpenStarShown(int star);
/* tik_05, the pedestal's scene after the n-th chapter done (Rogueport's
 * stretch n): the Crystal Star of that chapter. Script function: args[0]
 * holds n - 1 and gets that star's number - 1 (unchanged in any other file,
 * and for a chapter with no star) */
int portEvtOpenStretchStar(struct EventEntry* event, int isFirstCall);

/* A black chest (gon_06, usu_01, dou_07): the item the seed put in the chest
 * whose own item is this curse, when it is anything else; 0 leaves the chest
 * as the game has it (its curse and the Paper Mage's lesson). The C++ side's
 * lookup and the script function (args[0] the curse, args[1] out). */
int portOpenChestReward(int curse);
int portEvtOpenChest(struct EventEntry* event, int isFirstCall);

/* evt_msg.c: 1 to skip a line the party speaks (speaker "party", or
 * evt_msg_print_party) in a joining scene that gave something other than
 * its partner: the partner out would say the joining partner's words */
int portOpenMuteLine(struct EventEntry* event, const char* speaker);

#ifdef __cplusplus
}
#endif

#endif
