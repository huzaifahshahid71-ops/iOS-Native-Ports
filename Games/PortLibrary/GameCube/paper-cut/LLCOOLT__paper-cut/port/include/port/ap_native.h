/* Archipelago without the TTYD AP mod (docs/ARCHIPELAGO.md): the game's side
 * of the built-in client, in C so the game's own code can call it (headless
 * too). The client (port/archipelago/ap_native.cpp, Aurora) turns it on for a
 * session and gives the items the server sends through portApNativeGive; the
 * game's pouchGetItem asks portApGetItem first, for the item ids the TTYD
 * apworld gives a meaning of its own (partners, progressive boots and hammers,
 * another world's item) and to tell the client what was just picked up. */
#ifndef PORT_AP_NATIVE_H
#define PORT_AP_NATIVE_H

#ifdef __cplusplus
extern "C" {
#endif

/* the apworld's item ids that aren't the game's own items (its items.json "rom_id") */
enum {
    PORT_AP_ROM_TEN_COINS = 0x53,   /* 10 coins */
    PORT_AP_ROM_REMOTE = 0x71,      /* an item of another world (or a remote one): nothing in the pouch */
    PORT_AP_ROM_BRIEFCASE = 0x150,  /* the Briefcase, as the apworld numbers it */
    PORT_AP_BRIEFCASE_GAME = 0x51,  /* the game's own Briefcase (ITEM_BRIEFCASE) */
    PORT_AP_ROM_COURAGE_PACK = 0x5A, /* Troublesanity: the Courage Shells Plenn T. asks for, as one item */
    PORT_AP_ROM_TRUNK_PACK = 0x51,  /* Troublesanity: Jolene's Battle Trunks, as one item (the game's Briefcase's id) */
    /* the Battle Trunk Pack as the game holds it without the mod (ttyd_ap.cpp's romIdOf): an unused key item,
       since the apworld's 0x51 is the game's Briefcase, which its Briefcase (0x150) gives */
    PORT_AP_TRUNK_PACK_HELD = 0x54,
};

/* The AP item's icon: a port icon id (past the game's; icondrv.c draws it in a coin's frame, its
 * picture art/recipes/archipelago.recipe's through portIconTexOverride). While a session is on,
 * the remote item (0x71) takes it; the Start menu's Archipelago page shows it. */
#define PORT_ICON_AP 0x7C00

/* on for a session that gives items itself (no TTYD AP mod) */
void portApNativeSet(int on);
int portApNativeOn(void);
/* an Archipelago session in play: the game's side built in, the TTYD AP mod's, or a Paper Cut slot's. The server
 * keeps what was sent and received, so nothing may put the game back to before (save states, retries): items
 * would be given twice or lost */
int portApSessionOn(void);
/* called with every item the game gives while on (not the client's own gives), and the location
 * it came from when the game's own source for it is known (-1: not known): the field item it was
 * (by its saved flag, or the script word that made it), or the script word the event giving it
 * read (a shop's shelf, an NPC's gift). The client finds the location by that, never by the
 * item's kind alone (two of one item in an area are two places). */
void portApNativeSetPickup(void (*pickup)(int item, long long location));

/* --- where an item comes from (the pickup's location above) ---
 * The client hands over the area's places as the addresses of their words in the game's data (an
 * item's script word, a shop shelf's item), sorted, each with its location, and a lookup of a
 * place's saved flag (GSWF) in this area; NULL / 0 none. Kept until set again. */
void portApNativeWatch(const unsigned long long* addresses, const long long* locations, int count,
                       long long (*byFlag)(int gswf));
/* evtmgr.c: an event's commands run between Begin and End (the one whose commands give items) */
struct EventEntry;
void portApEvtBegin(struct EventEntry* entry);
void portApEvtEnd(void);
/* evtmgr_cmd.c, each command as it starts (its arguments): a place's word among them marks the
 * event (and its children) as giving that place's item */
void portApEvtCommand(struct EventEntry* entry, const void* args, int count);
/* evt_shop.c: the shelf Mario picked, by its item word (the event buying it gives that place's) */
void portApEvtTaint(struct EventEntry* entry, const void* word);
/* itemdrv.c: a field item made (its place: its saved flag, or the word of the command making it);
 * picked up (around its pouchGetItem: begin with the entry, end with NULL) */
struct ItemEntry;
void portApItemMade(struct ItemEntry* entry);
void portApItemPickup(struct ItemEntry* entry);
/* the place a field item or a shop shelf's word stands for (-1: none known) */
long long portApItemPlace(const struct ItemEntry* entry);
long long portApWordPlace(const void* word);

/* --- places the game gives anew (GitHub #106) ---
 * Some places give their item on every visit or every time asked: a bush's Turtley Leaf (a local
 * flag, cleared at each visit), the Horsetail, a tree's Golden Leaf, the coconuts, the Zigzag
 * Room's hidden coin, a stall's Hot Dog. The TTYD AP mod makes each one a single find by its own
 * flag (its location's GSWF in PORT_GSWF_AP_LOCATIONS: kusa_4[20] = GSWF(6101)); without the mod a
 * seed's item there came back every visit, and a Progressive Hammer there gave the next hammer.
 * The writers of an area's words (ttyd_ap.cpp's place, open_world.cpp's portOpenAreaLinked) list
 * each word they put another item in for such a place: its flag (a GSWF index) and the item the
 * word held before. Kept until an area of another name is linked. */
void portApOnceAdd(const char* area, const void* word, int gswf, int item, int before);
/* evt_item.c's evt_item_entry (word: its item argument; handed: made only to be handed over, as
 * an NPC's gift or a stall's sale), evt_mobj.c's evt_mobj_brick and evt_pouch.c's
 * evt_pouch_add_item (handed 1): the item to give for this word. Not yet found: the item, and
 * *collectFlag becomes the place's GSWF (so taking it marks the place); found: the word's own item
 * before the seed's when handed (nothing is sold for nothing), else 0 (the field item isn't made
 * again, as the mod's flag does). Any other word: the item as it is. */
int portApOnceItem(const void* word, int item, int handed, int* collectFlag);
/* evt_shop.c: a shop shelf's item word holding an Archipelago seed's one-off item (progression, another
 * world's, or as the slot's shop_purchase_limit says; listed by ttyd_ap.cpp's place) whose place is found:
 * 1, the shelf sold out, as the mod has it (a shop sells its stock again and again otherwise) */
int portApOnceSoldOut(const void* word, int item);

/* Another world's item (PORT_AP_ROM_REMOTE) as the game shows it: its name with whose it is
 * ("Luigi's Hammer") and a line for the help box, in the game's encoding, for a field item or a
 * shop shelf's word; NULL: not one the client knows (the game's own text) */
const char* portApItemRemoteName(const struct ItemEntry* entry);
const char* portApItemRemoteHelp(const struct ItemEntry* entry);
const char* portApWordRemoteName(const void* word);
const char* portApWordRemoteHelp(const void* word);
/* the same for a place by its location (Dazzle's reward) */
const char* portApPlaceRemoteName(long long place);
/* the client's text for a place (C++): name (help 0) or help line (1), game-encoded, or NULL */
void portApNativeSetRemoteText(const char* (*text)(long long location, int help));
/* luigi_faces_aurora.c: this icon is the AP item (PORT_ICON_AP) */
int portApNativeRemoteIcon(unsigned int iconId);

/* --- places whose item the game gives in a scene of its own (docs/ARCHIPELAGO.md, "Every place's own item") ---
 * The apworld keeps some places' items in tables of the TTYD AP mod's (Dazzle's rewards, the storage room's
 * Battle Trunks, Zess T.'s recipes) or at a word that isn't the game's item there (a trouble's coin count, the
 * Whacka's bumps, a partner's joining scene, a black chest). The game's side asks the client for those
 * places by what the game knows of them (kind, key): */
enum {
    PORT_AP_PLACE_DAZZLE = 1,  /* key: Dazzle's reward, 0..14 (in the apworld's order) */
    PORT_AP_PLACE_TRUNKS = 2,  /* key: the storage room's Battle Trunks, 0..19 */
    PORT_AP_PLACE_COOK = 3,    /* key: the dish Zess T. cooked (its item id): that recipe's first cooking */
    PORT_AP_PLACE_WHACKA = 4,  /* key: the Whacka's bump, 0..7 (GSW_MUJ00_WHACKA_BUMPS before it) */
    PORT_AP_PLACE_PARTNER = 5, /* key: a partner's joining scene (party id 1..7) */
    PORT_AP_PLACE_CHEST = 6,   /* key: a black chest's curse (its item, 2..5) */
    PORT_AP_PLACE_BOO = 7,     /* key 0: the Creepy Steeple Boo's gift out of the box (jin_07) */
};
typedef struct PortApPlaces {
    long long (*placeOf)(int kind, int key); /* the location, or -1 when the session has none there */
    int (*item)(long long place);            /* the seed's item there (the game's id; 0x71 another world's), 0: none */
    int (*give)(long long place);            /* given now (the pouch, a notice) and the place checked: 1; 0 no room */
    int (*flag)(long long place);            /* the place's saved flag (a GSWF index), or -1 */
    int (*coins)(long long place);           /* 1: the game pays coins there (the apworld's "10 Coins"), not an item */
    int (*found)(long long place);           /* its own scene gives its item (a partner's, a chest's): checked */
    int (*done)(long long place);            /* 1: checked already (given by the apworld's rule before its scene) */
} PortApPlaces;
void portApNativeSetPlaces(const PortApPlaces* places);
/* the session's place for (kind, key) (-1: none, the game's own then), its item (0: none), given now, its flag */
long long portApNativePlaceOf(int kind, int key);
int portApNativePlaceItem(long long place);
int portApNativePlaceGive(long long place);
int portApNativePlaceFlag(long long place);
int portApNativePlaceFound(long long place);
int portApNativePlaceDone(long long place);
/* the partner an apworld partner item (its rom id: 0x37 Goombella...) is; 0 none */
int portApPartnerOfRom(int rom);
/* the event gives that place's item next (by its location: a pick from a list) */
void portApEvtTaintPlace(struct EventEntry* entry, long long place);

/* Dazzle (evt_win.c, winmgr.c, evt_badgeshop.c): while the session places his rewards he offers them one after
 * another, each for the Star Pieces the apworld counts to it (1, 3, 6 ... 100 in all; GSW 1726: those given):
 * 1 with the next one's item, price and place; 0 when there's none (all given, or the game's own shop) */
int portApDazzleNext(int* item, int* price, long long* place);
/* the reward given (evt_badgeShop_starmaniac_dec): the next one is offered */
void portApDazzleTaken(void);
/* CALL(portEvtApDazzleBuy, item): tik_00's Dazzle, the buy confirmed (right before its hand-over): when item is
 * his next reward the event gives that place's item. Never on the pick itself, which may still be declined */
int portEvtApDazzleBuy(struct EventEntry* event, int isFirstCall);
/* Zess T. (gor_01's cooking_evt): the dish she hands over the first time this recipe is cooked: the place's item,
 * the place checked once it's got; any other time (or no such place) the dish itself */
int portApCookedItem(struct EventEntry* entry, int dish);
/* her cooking window (gor_01's make_item_tbl), Cooksanity: an ingredient Mario has ever had, offered whether he
 * holds it or not (the apworld counts it as there to cook with); 0 off */
int portApCookEverHad(int item);
/* evt_item.c's evt_item_entry: a place the game gives in its own way (the Whacka's bumps, the Creepy Steeple Boo's
 * Ultra Shroom): the item made instead and its place's flag (*collectFlag, a GSWF value); the item as it is
 * otherwise */
int portApSceneItem(const char* name, int item, int* collectFlag);
/* evt_sub.c's evt_sub_get_coin (word: its count's word): 1 when a place there gave its own item instead */
int portApCoinsGive(struct EventEntry* entry, const void* word);

/* mario_pouch.c's pouchGetItem, first: 1 when the item was handled here (nothing more to do) */
int portApGetItem(int item);

/* the item really given for an id: the progressive boots and hammer are the next tier (the id otherwise) */
int portApProgressiveItem(int item);
/* an item the client is about to give (the apworld's id, rom_id) as the game shows it: its own name (UTF-8,
 * the game's text; a progressive item's next tier) into name, and its icon; -1 (name empty) when it isn't one
 * of the game's items (the notices' name when the server has none, ap_native.cpp) */
int portApItemShown(int rom, char* name, int size);

/* the client's gives: an item by the apworld's id (rom_id); 1 when it's in the pouch, 0 when there
 * was no room (try again later) */
int portApNativeGive(int item);
/* a file is being played and an item can be given now (the field, not a battle or a map change) */
int portApNativeCanGive(void);
/* the Crystal Stars Mario has (0..7) */
int portApNativeStars(void);
/* the story's progress (GSW 0) */
int portApNativeStory(void);
/* the story as the file keeps it (GSW 0 itself: an open-world file's Rogueport's, never a chapter's own) */
int portApNativeStoryRaw(void);
/* a Game Over is up (the sequence's) */
int portApNativeGameOver(void);
/* a DeathLink in: the game's own Game Over (Mario's HP to 0, and the field's check starts it); 0
 * when it can't be now (a battle, a map change, Peach or Bowser in an intermission: try again) */
int portApNativeKill(void);

/* --- the seed's game rules, played without the mod (docs/ARCHIPELAGO.md, "Game options") --- */
/* the slot's options: Peach's and Bowser's intermissions skipped (qol_pc.c's interlude skip, every
 * time), the palace skip */
void portApNativeRules(int skipInterludes, int palaceSkip);
int portApNativeSkipInterludes(void);
/* the slot's other options the game's side plays (the apworld's Options.py; the client sets them for the session,
 * from the seed file's options or the slot data): */
enum {
    PORT_AP_OPT_COOKSANITY = 0,     /* Zess T.'s recipes are places (an ingredient ever had is there to cook with) */
    PORT_AP_OPT_BLOCKS_VISIBLE,     /* Block Visibility all_visible: hidden blocks shown */
    PORT_AP_OPT_PEEKABOO,           /* Permanent Peekaboo */
    PORT_AP_OPT_FULL_RUN_BAR,       /* Full Run Bar */
    PORT_AP_OPT_FIRST_ATTACK,       /* 0 BP First Attack */
    PORT_AP_OPT_MOON_SPEED,         /* Faster Moon Speed */
    PORT_AP_OPT_SUCCEED_CONDITIONS, /* Always Succeed Conditions (the Glitz Pit's) */
    PORT_AP_OPT_EXP_PERCENT,        /* Experience Multiplier, percent (100: as the game) */
    PORT_AP_OPT_BLUE_PIPES,         /* Blue Pipe Warp (1: the sewers' blue pipes, as the game has them) */
    PORT_AP_OPT_EPILOGUE_SKIP,      /* Skip Epilogue */
    PORT_AP_OPT_BRIBE_DIRECTION,    /* Grubba's bribe: 0 up only, 1 down only, 2 both (-1: no bribe, the game's own) */
    PORT_AP_OPT_BRIBE_COST,         /* its coins */
    PORT_AP_OPT_PANEL_HINTS,        /* Flip Panel Hints: the floor panels not flipped yet shown */
    PORT_AP_OPT_COUNT
};
void portApNativeSetOption(int option, int value);
int portApNativeOption(int option); /* the session's, or the game's own (0; 100 for the experience) when off */
/* the seed's badge BP, badge FP and partner FP costs (0 vanilla, 1 shuffled, 2 random 0 to 6) and First Attack at
   0 BP, dealt by seed; off: the game's own again. portApWeaponFp: a move's FP so (BtlUnit_GetWeaponCost) */
struct BattleWeapon;
void portApNativeCosts(unsigned seed, int badgeBp, int badgeFp, int partnerFp, int firstAttackZero);
void portApNativeCostsOff(void);
/* once a frame in a file (ttyd_ap.cpp's applyRules): Block Visibility's and Flip Panel Hints' marks */
void portApNativeBlocksFrame(void);
void portApNativePanelsFrame(void);
/* the seed's Yoshi: his colour (0 green to 6 white; -1 the game's) and name (NULL the game's), once he's in the party */
void portApNativeYoshi(int color, const char* name);
int portApWeaponFp(const struct BattleWeapon* weapon, int cost);
/* the slot's Troublesanity: its Courage Shell Pack and Battle Trunk Pack stand for those troubles' batches */
void portApNativeTroubles(int on);
/* evt_pouch.c's evt_pouch_check_item, first: Plenn T.'s trouble (gor_01, job 9) asking for Courage Shells
 * or Jolene's (tou_05, job 13) for her Battle Trunks while Mario holds that trouble's pack: the pack is
 * taken in the batch's stead (Plenn T. takes one last shell, the count at its fifth; Jolene's pile is
 * cleared, as if the trunks were carried off) */
void portApTroublePack(int item);
/* seqdrv.c seqSetSeq, a map change: the palace skip's (tik_05's door to las_28, Grodus's way in) */
void portApNativeMapChange(const char** map, const char** bero);
/* the recipes cooked (the Journal's recipe log, its "cooked" flags): the recipes goal */
int portApNativeRecipesCooked(void);
/* open Westside: Zess T. no longer blocks the west gate (set on the file in play) */
void portApNativeOpenWestside(void);
/* the starting stats, once a file (GSW AP_DIRTY's PORT_AP_DIRTY_STARTED), and only on a file still
 * at level 1; -1 (0 for hp and level) leaves one as it is. 1 when they were given now */
#define PORT_AP_DIRTY_STARTED 0x40
int portApNativeStartFile(int hp, int fp, int bp, int level, int coins);

/* --- chapters in any order (docs/ARCHIPELAGO.md; port/include/port/open_world.h, portOpenApFile) --- */
/* The client says whether a new file is to be its open world: arm(seed text, its size, the Thousand-Year
 * Door's stars) returns 1 and fills them while it plays a server's seed without the TTYD AP mod. */
void portApNativeSetOpenArm(int (*arm)(char* seed, int seedMax, int* doorStars));
/* open_world_pc.c's new file: 1 with the seed text and the door's stars when the client armed one */
int portApNativeOpenArm(char* seed, int seedMax, int* doorStars);

/* --- Paper Cut's own world (tools/archipelago/papercut; port/archipelago/papercut_ap.cpp) ---
 * A file played on a slot of the "Paper Cut" game keeps, in its own save words, that it is one, which of Paper
 * Cut's features the slot gates (its slot data: the modes, the Special places, the Paper Mario 64 partners, the
 * Pixls, Luigi's partners) and each of them the slot has found. A gated feature not found yet stays as if it weren't
 * there: its mode hidden, its trip not offered, its partner, Pixl or Luigi's partner not joining (his NPC says his
 * not-yet line). Any other file is never gated. (5 is the apworld's "10 Coins" filler kind: Luigi's partners are 6,
 * the same number on both sides: tools/port/gen_papercut_ap.py's KIND_LUIGI) */
enum { PORT_PCAP_MODE = 1, PORT_PCAP_SPECIAL = 2, PORT_PCAP_PM64 = 3, PORT_PCAP_PIXL = 4, PORT_PCAP_LUIGI = 6 };
/* the file in play is a Paper Cut slot's (on: set it, with the kinds the slot gates, bit 1 << PORT_PCAP_*) */
int portPcApFile(void);
void portPcApMarkFile(unsigned gatedKinds);
/* found: kind's row index (a mode's row in the Modes list, a place's, a partner's, a Pixl's, a Luigi's partner's:
   PORT_SL_FRIEND_*, 1-6) */
void portPcApUnlock(int kind, int index);
/* each frame on a Paper Cut slot's file (papercut_ap.cpp): a Luigi's partner the slot found joins at once once he can
   (his host has joined; Mario free in the field), with the game's join notice (portLuigiJoin(f, "ap")) */
void portPcApLuigiFrame(void);
/* 1: the file in play is a Paper Cut slot's, it gates kind, and index isn't found yet */
int portPcApLocked(int kind, int index);
/* the same for a mode, by its row in the Modes list (labs.h portModeAt; settings_layout.cpp's portModeSetLocked) */
int portPcApModeLocked(int modeRow);
/* A Paper Cut slot (key: its seed's and slot's hash) and the file in play: 1 when the file is that slot's, or now
 * becomes it (a file no slot played yet, or one of this world's from before 0.7.0, moved to its own words once);
 * 0 when it is another slot's (another Paper Cut slot's, a TTYD slot's): nothing of the slot's then */
int portPcApBind(unsigned key);
/* the slot's items given on the file in play (its own count, apart from a TTYD slot's) */
unsigned portPcApReceived(void);
void portPcApSetReceived(unsigned count);
/* 1: the file in play is a Paper Cut slot's (bound to one, or an older one moved over): a TTYD slot leaves it alone */
int portPcApOtherSlots(void);

#ifdef __cplusplus
}
#endif

#endif
