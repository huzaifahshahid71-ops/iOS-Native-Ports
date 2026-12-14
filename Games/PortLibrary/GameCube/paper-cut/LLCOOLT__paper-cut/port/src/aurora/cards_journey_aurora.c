/* Tattle cards: the card players across the journey (port/include/port/cards_journey.h). Each opponent's deck
 * and place follow the story: who they are and where they stand.
 *
 * - The players are NPCs the game already stands in its rooms. While one is offered (the Tattle cards switch on,
 *   the story far enough, not online), its talk script is swapped for ours (npc->talkEvt, put back when not
 *   offered): Mario is asked "Play cards" / "Just talk"; Just talk runs the NPC's own talk unchanged (its Trouble,
 *   shop or story line). The X-Naut Fortress has no one Mario can talk to, so an off-duty X-Naut (the game's own
 *   model) stands in aji_01 while Mario is inside.
 * - A duel against one is cards_aurora.c's (the 2.0 stage's when that Lab is on), with this player's deck
 *   (portCardsJourneyDeal) and name; its end comes back here (portCardsJourneyResult): the record, the
 *   signature card the first time, the Playbill, the achievements, and the player's line in the game's window.
 * - The record is the device's (<user>/cards_journey.txt), as the deck and the Westside's wins are.
 * - The Journal's "Card players" book: the record, every player (beaten, met, not met with a hint, not reached),
 *   and the collection. Draw-only, the game's random numbers kept (the font takes two a letter). */
#define PORT_SECTION_MENU
#include "port/companion_section.h"
#include "port/cards_journey.h"
#include "port/achievements.h"
#include "port/button_markup.h"
#include "port/companion.h"
#include "port/file_pc.h"
#include "port/file_write.h"
#include "port/menu_tap.h"
#include "port/mod_host.h"
#include "port/party.h"
#include "port/pause_forms.h"
#include "port/pause_settings.h"
#include "port/platform.h"
#include "port/playbill.h"
#include "port/postgame_extra.h"
#include "port/replay.h"
#include "port/settings.h"
#include "port/statesync.h"
#include "port/text_fit.h"
#include "port/tr.h"
#include "port/ui_kit.h"
#include "battle/battle_unit.h"
#include "driver/hitdrv.h"
#include "driver/npcdrv.h"
#include "driver/seqdrv.h"
#include "driver/swdrv.h"
#include "evt/evt_cmd.h"
#include "evt/evt_mario.h"
#include "evt/evt_msg.h"
#include "evt/evt_npc.h"
#include "manager/evtmgr.h"
#include "manager/evtmgr_cmd.h"
#include "manager/fontmgr.h"
#include "mario/mario.h"
#include "mario/mariost.h"
#include "mario/mario_pouch.h"
#include "pmario_sound.h"
#include "win/win_main.h"
#include "icon_ids.h"
#include "version.h"
#include <demo/DEMOPad.h>
#include <dolphin/gx.h>
#include <dolphin/pad.h>
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void portCoopNotice(const char* english); /* second_player_pc.c */

/* --- the roster ------------------------------------------------------------------------------------------- */

enum { T_NONE = 0 };
#define POOL_MAX 10

typedef struct Player {
    const char* key;   /* the record's (never renamed) */
    const char* area;  /* English */
    const char* map;   /* the room (a prefix: rsh_04 is rsh_04_a, _b...) */
    const char* npc;   /* the NPC's name in the room's setup (Shift-JIS, as the game has it), NULL: spawned */
    const char* name;  /* English */
    const char* hint;  /* where to find them (English) */
    int story, storyMax; /* offered from this story point (to storyMax, 0: on) */
    int tier;            /* 1-5 */
    short pool[POOL_MAX];
    const char* card;  /* the signature card's name (English) */
    short host, hp, atk, def;
    unsigned traits;   /* its own ability (PORT_CARD_TRAIT_*), 0: the host's */
    const char* challenge;
    const char* beaten; /* the player won: what they say */
    const char* won;    /* they won */
} Player;

#define AREA_RP "Rogueport"
#define AREA_PB "Petalburg"
#define AREA_BW "Boggly Woods"
#define AREA_GV "Glitzville"
#define AREA_TT "Twilight Town"
#define AREA_KK "Keelhaul Key"
#define AREA_EX "Excess Express"
#define AREA_PH "Poshley Heights"
#define AREA_FO "Fahr Outpost"
#define AREA_XF "X-Naut Fortress"
#define AREA_PG "After the story"

#define P(...) {__VA_ARGS__}
static const Player kPlayers[] = {
    {"deckhand", AREA_RP, "gor_00", "\x90\x85\x95\x76\x82\x61" /* sailor B */, "Harbour deckhand", "On Rogueport's harbour, by the ships.", 23, 0, 1,
     P(UNIT_GOOMBA, UNIT_PARAGOOMBA, UNIT_SPIKY_GOOMBA, UNIT_KOOPA_TROOPA, UNIT_PARATROOPA, UNIT_BLOOPER),
     "Bilge Goomba", UNIT_GOOMBA, 2, 0, 0, 0, "Cards? Sure, the tide won't turn for an hour.",
     "Sunk! Take my lucky card, matey.", "Ha! Back to swabbing the deck for you."},
    {"old_toad", AREA_RP, "gor_01", "\x83\x4C\x83\x6D\x82\xB6\x82\xA2" /* old Toad */, "Old plaza Toad", "In Rogueport's plaza, an old Toad.", 23, 0, 1,
     P(UNIT_GOOMBA, UNIT_KOOPA_TROOPA, UNIT_PARATROOPA, UNIT_FUZZY, UNIT_BALD_CLEFT, UNIT_BRISTLE),
     "Old-timer Koopa", UNIT_KOOPA_TROOPA, 0, 0, 1, 0, "In my day we played cards by candlelight. Sit down!",
     "Well I never! You've earned my old card.", "Still got it! Come back when you're older."},
    {"sewer_bandit", AREA_RP, "tik_00", "\x83\x7B\x83\x8D\x83\x68\x81\x5B\x82\x52" /* bandit 3 */, "Underground bandit", "Down in Rogueport's underground town.",
     23, 0, 1, P(UNIT_SPINIA, UNIT_SPANIA, UNIT_GOOMBA, UNIT_SPIKY_GOOMBA, UNIT_DULL_BONES, UNIT_BANDIT),
     "Sewer Spania", UNIT_SPANIA, 0, 1, 0, 0, "Down here we bet on cards. Want to lose some?",
     "Bah! Take the card and scram.", "Easy pickings!"},
    {"charlieton", AREA_RP, "gor_01", "\x83\x7B\x83\x62\x83\x5E\x83\x4E\x81\x5B\x83\x8B" /* Charlieton */, "Charlieton", "The pricey peddler in Rogueport's plaza.", 71, 0,
     2, P(UNIT_BANDIT, UNIT_BIG_BANDIT, UNIT_SPINIA, UNIT_SPANIA, UNIT_PARATROOPA, UNIT_LAKITU, UNIT_POKEY),
     "Markup Bandit", UNIT_BANDIT, 2, 0, 0, PORT_CARD_TRAIT_FADE, "A duel? My prices are high, my cards higher!",
     "Robbed! Fine, the card's yours. No charge.", "That'll cost you... your pride!"},
    {"henchman", AREA_RP, "gor_03", "\x83\x7D\x83\x74\x83\x42\x83\x41\x82\x50" /* henchman 1 */, "Pianta henchman", "Westside, outside the Pianta Parlor.", 127, 0, 2,
     P(UNIT_BOB_OMB, UNIT_BANDIT, UNIT_BIG_BANDIT, UNIT_HAMMER_BRO, UNIT_KP_KOOPA, UNIT_BULKY_BOB_OMB),
     "Parlor Bob-omb", UNIT_BOB_OMB, 1, 0, 0, 0, "The Don lets us play on our break. You in?",
     "Don't tell the Don about this.", "Heh. The house always wins."},
    {"don_pianta", AREA_RP, "gor_03", "\x83\x7D\x83\x74\x83\x42\x83\x41\x83\x7B\x83\x58" /* Don Pianta */, "Don Pianta", "Westside: the Pianta boss himself.", 230, 0, 4,
     P(UNIT_HAMMER_BRO, UNIT_BOOMERANG_BRO, UNIT_FIRE_BRO, UNIT_RED_CHOMP, UNIT_BOB_OMB, UNIT_BULKY_BOB_OMB,
       UNIT_SHADY_KOOPA, UNIT_KOOPATROL),
     "Parlor Chomp", UNIT_RED_CHOMP, 2, 0, 0, PORT_CARD_TRAIT_PIERCE,
     "You play cards with Don Pianta? Respect. Sit.", "Bravo! A card from the Don himself.",
     "Family rules: the Don wins."},
    {"petal_koopa", AREA_PB, "nok_00", "\x83\x6D\x83\x52\x83\x6D\x83\x52\x41" /* Koopa A */, "Petalburg Koopa", "In Petalburg's square.", 23, 0, 1,
     P(UNIT_GOOMBA, UNIT_PARAGOOMBA, UNIT_SPIKY_GOOMBA, UNIT_KOOPA_TROOPA, UNIT_FUZZY, UNIT_BALD_CLEFT,
       UNIT_BRISTLE),
     "Petal Shell", UNIT_KOOPA_TROOPA, 2, 0, 0, 0, "Nothing to do in Petalburg but cards. Play?",
     "Shell-shocked! Here, take my card.", "Petalburg's champ, that's me!"},
    {"koops_dad", AREA_PB, "nok_01", "\x83\x6D\x83\x52\x83\x5E\x83\x8D\x83\x45\x95\x83" /* Koops's father */, "Koops's father", "Petalburg: Koops's old man, at home.", 56, 0, 2,
     P(UNIT_KOOPA_TROOPA, UNIT_PARATROOPA, UNIT_DULL_BONES, UNIT_RED_BONES, UNIT_BRISTLE, UNIT_CLEFT,
       UNIT_GOLD_FUZZY),
     "Hooktail Hunter", UNIT_RED_BONES, 0, 1, 0, 0, "Koops taught me this game. Let's see what you've got!",
     "You're as brave as my boy. Take this.", "Ha! Not bad for an old Koopa."},
    {"puni", AREA_BW, "mri_01", "\x83\x76\x83\x6A\x91\xB0\x82\x50" /* Puni 1 */, "Puni villager", "In the Great Tree, among the Punies.", 126, 0, 2,
     P(UNIT_PIDER, UNIT_PALE_PIRANHA, UNIT_DARK_PUFF, UNIT_CLEFT, UNIT_X_NAUT, UNIT_YUX),
     "Tree Pider", UNIT_PIDER, 2, 0, 0, 0, "Punies love Tattle cards! Play with me!", "Wow! You can keep my card!",
     "Puni power!"},
    {"jabbi", AREA_BW, "mri_08", "\x83\x67\x83\x51\x91\xB0\x82\x50" /* Jabbi 1 */, "Jabbi villager", "In the Great Tree, with the Jabbis.", 126, 0, 3,
     P(UNIT_DARK_PUFF, UNIT_PIDER, UNIT_PALE_PIRANHA, UNIT_X_NAUT, UNIT_YUX, UNIT_X_FIST),
     "Hive Puff", UNIT_DARK_PUFF, 0, 1, 0, PORT_CARD_TRAIT_SHOCK, "Bzz... the hive plays cards. You play?",
     "Bzz! The hive's card is yours.", "Bzz-ha! The hive wins!"},
    {"puni_elder", AREA_BW, "mri_01", "\x83\x76\x83\x6A\x91\xB0\x92\xB7\x98\x56" /* Puni elder */, "Puni elder", "In the Great Tree: the oldest Puni.", 126, 0, 3,
     P(UNIT_PIDER, UNIT_X_NAUT, UNIT_YUX, UNIT_X_FIST, UNIT_DARK_PUFF, UNIT_PALE_PIRANHA, UNIT_MAGNUS),
     "Elder's Yux", UNIT_YUX, 4, 0, 0, 0, "I have watched a thousand duels. Show me yours.",
     "Wise as you are brave. Take this card.", "Patience, young one."},
    {"hot_dog", AREA_GV, "tou_01", "\x83\x7A\x83\x62\x83\x67\x83\x68\x83\x62\x83\x4F" /* hot dog */, "Hot dog vendor", "Glitzville, at the hot dog stand.", 131, 0, 2,
     P(UNIT_GOOMBA_GLITZVILLE, UNIT_KP_KOOPA, UNIT_KP_PARATROOPA, UNIT_POKEY, UNIT_LAKITU, UNIT_SPINY, UNIT_BOB_OMB,
       UNIT_BANDIT),
     "Hot Dog Lakitu", UNIT_LAKITU, 0, 1, 0, PORT_CARD_TRAIT_FIERY, "Slow day. Cards while the dogs grill?",
     "Burnt! Here, a card on the house.", "Hot dog! I win!"},
    {"iron_cleft", AREA_GV, "tou_10", "\x83\x41\x83\x43\x83\x41\x83\x93" /* Iron Cleft */, "Iron Cleft", "The Glitz Pit's minor-league locker room.", 177, 0, 3,
     P(UNIT_HYPER_BALD_CLEFT, UNIT_SPINY, UNIT_RED_SPIKY_BUZZY, UNIT_IRON_CLEFT_GREEN, UNIT_BOB_OMB,
       UNIT_SHADY_KOOPA, UNIT_BIG_BANDIT, UNIT_FIRE_BRO),
     "Iron Brother", UNIT_IRON_CLEFT_RED, 0, 0, 2, 0, "We hit hard. Our cards hit harder.",
     "Iron bends?! Take our card.", "Clang! Iron wins."},
    {"rawk_hawk", AREA_GV, "tou_02", "\x83\x60\x83\x83\x83\x93\x83\x73\x83\x87\x83\x93" /* champion */, "Rawk Hawk", "The Glitz Pit lobby: the champion.", 177, 0, 5,
     P(UNIT_SHADY_KOOPA, UNIT_SHADY_PARATROOPA, UNIT_RED_CHOMP, UNIT_DARK_KOOPATROL, UNIT_HAMMER_BRO,
       UNIT_BOOMERANG_BRO, UNIT_FIRE_BRO, UNIT_RED_MAGIKOOPA, UNIT_DARK_CRAW),
     "Rawk Hawk's Talon", UNIT_RAWK_HAWK, 0, 1, 0, 0, "The Rawk Hawk at cards? You're gonna get RAWKED!",
     "No way! ...Fine. Take it, champ.", "RAWK HAWK! Number one, in the ring and at cards!"},
    {"novelist", AREA_TT, "usu_01", "\x91\xBA\x90\x6C\x82\x65" /* villager F */, "Twilight novelist", "Twilight Town, the writer.", 229, 0, 3,
     P(UNIT_HYPER_GOOMBA, UNIT_HYPER_PARAGOOMBA, UNIT_CRAZEE_DAYZEE, UNIT_HYPER_CLEFT, UNIT_BUZZY_BEETLE,
       UNIT_SPIKE_TOP, UNIT_SWOOPER, UNIT_BOO),
     "Ghost Story Boo", UNIT_BOO, 2, 0, 0, PORT_CARD_TRAIT_FADE, "Every good story has a duel. Shall we?",
     "A twist ending! The card is yours.", "Just as I wrote it."},
    {"twilight_mayor", AREA_TT, "usu_00", "\x91\xBA\x92\xB7" /* mayor */, "Mayor of Twilight", "Twilight Town's mayor.", 229, 0, 4,
     P(UNIT_HYPER_SPIKY_GOOMBA, UNIT_CRAZEE_DAYZEE, UNIT_BOO, UNIT_SPIKE_TOP, UNIT_HYPER_CLEFT, UNIT_SWOOPER,
       UNIT_BUZZY_BEETLE),
     "Mayor's Dayzee", UNIT_AMAZY_DAYZEE, 0, 0, 0, 0, "Even in the dark, we play. Join me?",
     "A bright day for Twilight! Take it.", "Gloomy, isn't it?"},
    {"whacka", AREA_KK, "muj_00", "\x83\x52\x83\x75\x83\x8D\x83\x93" /* Whacka */, "Whacka", "Keelhaul Key, the friendly Whacka.", 274, 0, 2,
     P(UNIT_EMBER, UNIT_LAVA_BUBBLE, UNIT_PUTRID_PIRANHA, UNIT_GREEN_FUZZY, UNIT_FLOWER_FUZZY, UNIT_PARABUZZY),
     "Bump Ember", UNIT_EMBER, 2, 0, 0, 0, "Whacka whacka! Cards? Whacka like cards!", "Whacka lost! Whacka gives card!",
     "Whacka win! Whacka happy!"},
    {"castaway", AREA_KK, "muj_01", "\x83\x7B\x83\x8D\x90\x85\x95\x76\x41" /* shabby sailor A */, "Castaway sailor", "Keelhaul Key, at the crew's camp.", 274, 0, 3,
     P(UNIT_EMBER, UNIT_PUTRID_PIRANHA, UNIT_BULKY_BOB_OMB, UNIT_BULLET_BILL, UNIT_BILL_BLASTER, UNIT_PARABUZZY,
       UNIT_LAVA_BUBBLE),
     "Castaway Bulky", UNIT_BULKY_BOB_OMB, 0, 1, 0, 0, "Stranded with a deck. Let's pass the time.",
     "Fair winds! Take my card.", "Ahoy, I win!"},
    {"cortez", AREA_KK, "muj_00", "\x83\x52\x83\x8B\x83\x65\x83\x58" /* Cortez */, "Cortez", "Keelhaul Key: the pirate captain.", 274, 0, 4,
     P(UNIT_EMBER, UNIT_LAVA_BUBBLE, UNIT_PARABUZZY, UNIT_BULKY_BOB_OMB, UNIT_BULLET_BILL, UNIT_PUTRID_PIRANHA,
       UNIT_X_NAUT_PHD),
     "Cortez's Saber", UNIT_CORTEZ, 0, 0, 0, PORT_CARD_TRAIT_PIERCE, "Treasure, my friend, is a winning hand. Duel!",
     "Magnificent! A treasure for you.", "Ho ho! The sea is mine, and the cards too!"},
    {"commuter", AREA_EX, "rsh_04", "\x83\x54\x83\x89\x83\x8A\x81\x5B\x83\x7D\x83\x93" /* salaryman */, "Express businessman", "On the Excess Express.", 283, 0, 3,
     P(UNIT_RUFF_PUFF, UNIT_POISON_POKEY, UNIT_SPIKY_PARABUZZY, UNIT_DARK_BOO, UNIT_GREEN_FUZZY),
     "Commuter Pokey", UNIT_POISON_POKEY, 0, 0, 1, 0, "Long ride. I play cards to unwind.",
     "Unwound! Here's my card.", "Deal closed."},
    {"engineer", AREA_EX, "rsh_00", "\x89\x5E\x93\x5D\x8E\xE8" /* driver */, "Train engineer", "Excess Express, up front.", 283, 0, 4,
     P(UNIT_RUFF_PUFF, UNIT_POISON_POKEY, UNIT_SPIKY_PARABUZZY, UNIT_DARK_BOO, UNIT_BULLET_BILL, UNIT_BILL_BLASTER),
     "Express Parabuzzy", UNIT_SPIKY_PARABUZZY, 2, 0, 0, 0, "The Express runs itself for a bit. A game?",
     "Off the rails! Take it.", "Right on schedule!"},
    {"goldbob", AREA_PH, "pik_00", "\x83\x69\x83\x8A\x83\x4C\x83\x93\x83\x70\x83\x70" /* Goldbob */, "Goldbob", "Poshley Heights: Goldbob.", 339, 0, 5,
     P(UNIT_DARK_BOO, UNIT_RUFF_PUFF, UNIT_POISON_POKEY, UNIT_FLOWER_FUZZY, UNIT_SPIKY_PARABUZZY, UNIT_BIG_BANDIT,
       UNIT_BADGE_BANDIT),
     "Golden Fuzzy", UNIT_GOLD_FUZZY, 0, 3, 0, 0, "I play for gold, son! Are you rich enough?",
     "My gold card?! Well, a deal's a deal.", "Money talks, my boy!"},
    {"mayor_bob", AREA_FO, "bom_02", "\x91\xBA\x92\xB7" /* mayor */, "Mayor Bob", "Fahr Outpost's mayor.", 354, 0, 4,
     P(UNIT_ICE_PUFF, UNIT_FROST_PIRANHA, UNIT_BOB_OMB, UNIT_BULKY_BOB_OMB, UNIT_MOON_CLEFT, UNIT_Z_YUX),
     "Outpost Puff", UNIT_ICE_PUFF, 2, 0, 0, 0, "Cold out. Warm up with a duel?", "Brr... the card's yours.",
     "That's Fahr Outpost for you!"},
    {"nitoro", AREA_FO, "bom_01", "\x83\x6A\x83\x67\x83\x8D" /* Nitoro */, "Fahr Bob-omb", "Fahr Outpost, by the cannon.", 353, 0, 4,
     P(UNIT_ICE_PUFF, UNIT_FROST_PIRANHA, UNIT_BOB_OMB, UNIT_BULKY_BOB_OMB, UNIT_BOB_ULK, UNIT_MOON_CLEFT),
     "Frostbite Piranha", UNIT_FROST_PIRANHA, 0, 1, 0, PORT_CARD_TRAIT_ICY, "Cards keep the fuse lit. Play?",
     "Fizzled! Take it.", "Kaboom! I win!"},
    {"xnaut", AREA_XF, "aji_01", NULL, "Off-duty X-Naut", "In the X-Naut Fortress: someone on a break.", 361, 373, 5,
     P(UNIT_X_NAUT, UNIT_ELITE_X_NAUT, UNIT_X_YUX, UNIT_Z_YUX, UNIT_MOON_CLEFT, UNIT_X_NAUT_PHD, UNIT_X_PUNCH),
     "Off-duty X-Punch", UNIT_X_PUNCH, 2, 0, 0, 0, "Shh! I'm on my break. One quick game?",
     "Don't tell Grodus! Take this!", "Ha! Back to work for both of us."},
    {"frankly", AREA_PG, "gor_02", "\x83\x4E\x83\x8A\x83\x6E\x83\x4A\x83\x5A" /* Frankly */, "Professor Frankly", "After the story: Frankly's house.", 402, 0, 5,
     P(UNIT_SWOOPULA, UNIT_PHANTOM_EMBER, UNIT_BOMBSHELL_BILL, UNIT_CHAIN_CHOMP, UNIT_DARK_WIZZERD, UNIT_DRY_BONES,
       UNIT_DARK_BONES, UNIT_HOOKTAIL),
     "Frankly's Gloomtail", UNIT_GLOOMTAIL, 0, 0, 0, 0, "I've studied every Tattle there is. Now, a duel!",
     "Fascinating! Take this rare card.", "Elementary, my boy!"},
    {"merluvlee", AREA_PG, "tik_00", "\x82\xA4\x82\xE7\x82\xC8\x82\xA2\x8E\x74" /* Merluvlee */, "Merluvlee, grand master",
     "After the story: the fortune-teller reads cards.", 402, 0, 5,
     P(UNIT_HOOKTAIL, UNIT_GLOOMTAIL, UNIT_MAGNUS2_0, UNIT_PIRANHA_PLANT, UNIT_ELITE_WIZZERD, UNIT_POISON_PUFF,
       UNIT_AMAZY_DAYZEE, UNIT_CHAIN_CHOMP, UNIT_DARK_KOOPATROL),
     "Fortune's Bonetail", UNIT_BONETAIL, 0, 0, 0, PORT_CARD_TRAIT_CHARGE, "The cards foretold you would come. Play me.",
     "The cards... have chosen you. Grand master.", "It was written."},
};
#define PLAYERS ((int)(sizeof(kPlayers) / sizeof(kPlayers[0])))
#define GRAND_MASTER (PLAYERS - 1)
#define XNAUT 24
#define GM_NEEDS 12 /* card players beaten (and the Westside champion) before the grand master plays */

/* --- the gate ---------------------------------------------------------------------------------------------- */

/* the per-mode Tattle cards switch: mode_on_cards, declared in mode_switches.cpp and read
   through its portModeOn (port/labs.h there; this branch's labs.h predates it, hence the prototype) */
int portModeOn(const char* id);
static int cardsSwitchOn(void) {
    return portModeOn("cards") != 0;
}

int portCardsJourneyOn(void) {
    return cardsSwitchOn() && !portStateSyncOn() && !portReplayActive();
}

/* --- the record (<user>/cards_journey.txt: "<key> <met> <wins> <losses>" a line) ---------------------------- */

typedef struct Record {
    int met, wins, losses;
} Record;

static Record sRec[PLAYERS];
static int sRead;

static void recPath(char* out, size_t size) {
    snprintf(out, size, "%s/cards_journey.txt", portSettingsUserPath());
}

static void recRead(void) {
    char p[1024], line[160], key[64];
    FILE* f;
    int i, met, w, l;
    if (sRead) {
        return;
    }
    sRead = 1;
    recPath(p, sizeof(p));
    if ((f = portFopen(p, "r")) == NULL) {
        return;
    }
    while (fgets(line, sizeof(line), f) != NULL) {
        if (sscanf(line, "%63s %d %d %d", key, &met, &w, &l) != 4) {
            continue;
        }
        for (i = 0; i < PLAYERS; i++) {
            if (strcmp(kPlayers[i].key, key) == 0) {
                sRec[i].met = met != 0;
                sRec[i].wins = w < 0 ? 0 : w;
                sRec[i].losses = l < 0 ? 0 : l;
            }
        }
    }
    fclose(f);
}

static void recWrite(void) {
    char p[1024];
    FILE* f;
    int i;
    recPath(p, sizeof(p));
    if ((f = portFileWriteOpen(p, "w")) == NULL) {
        return;
    }
    for (i = 0; i < PLAYERS; i++) {
        if (sRec[i].met || sRec[i].wins || sRec[i].losses) {
            fprintf(f, "%s %d %d %d\n", kPlayers[i].key, sRec[i].met, sRec[i].wins, sRec[i].losses);
        }
    }
    portFileWriteClose(f, p);
}

static int beatenCount(void) {
    int i, n = 0;
    recRead();
    for (i = 0; i < PLAYERS; i++) {
        n += sRec[i].wins > 0;
    }
    return n;
}

/* the grand master plays you: the Westside champion and GM_NEEDS card players beaten */
static int gmReady(void) {
    return portCardsWins(PORT_DUEL_CHAMPION) > 0 && beatenCount() - (sRec[GRAND_MASTER].wins > 0) >= GM_NEEDS;
}

/* --- the signature cards ------------------------------------------------------------------------------------ */

int portCardsJourneyCards(void) {
    return PLAYERS;
}

int portCardsJourneyIndex(int card) {
    const int i = card - PORT_CARDS_JOURNEY;
    return i >= 0 && i < PLAYERS ? i : -1;
}

int portCardsHost(int card) {
    const int i = portCardsJourneyIndex(card);
    return i >= 0 ? kPlayers[i].host : card;
}

void portCardsJourneyBonus(int card, short* hp, short* atk, short* def) {
    const int i = portCardsJourneyIndex(card);
    *hp = i >= 0 ? kPlayers[i].hp : 0;
    *atk = i >= 0 ? kPlayers[i].atk : 0;
    *def = i >= 0 ? kPlayers[i].def : 0;
}

/* its own ability first, then the host's: two at most (as every card's) */
unsigned portCardsJourneyTraits(int card) {
    const int i = portCardsJourneyIndex(card);
    unsigned all, out = 0;
    int b, n = 0;
    if (i < 0) {
        return 0;
    }
    all = kPlayers[i].traits;
    out = all;
    n = all != 0;
    all = portCardTraits(kPlayers[i].host) & ~out;
    for (b = 0; b < 16 && n < 2; b++) {
        if (all & (1u << b)) {
            out |= 1u << b;
            n++;
        }
    }
    return out;
}

const char* portCardsJourneyCardName(int card) {
    const int i = portCardsJourneyIndex(card);
    return i >= 0 ? kPlayers[i].card : "";
}

int portCardsJourneyOwned(int card) {
    const int i = portCardsJourneyIndex(card);
    recRead();
    return i >= 0 && sRec[i].wins > 0;
}

/* --- the duel ----------------------------------------------------------------------------------------------- */

static int sCur = -1;    /* the player whose duel is asked for or on */
static int sAfter = -1;  /* a finished duel's player: their line to say once Mario is free */
static int sAfterWon, sAfterFirst;
static int sAsking;      /* (our own portCardsDuel call: not a cancel) */

int portCardsJourneyCurrent(void) {
    return sCur;
}

/* cards_aurora.c's portCardsDuel: another duel asked for (the Westside's, the menu's) is not this one */
void portCardsJourneyCancel(void) {
    if (!sAsking && sCur >= 0) {
        printf("[cards3] %s's duel set aside for another\n", kPlayers[sCur].name);
        sCur = -1;
    }
}

const char* portCardsJourneyName(void) {
    return sCur >= 0 ? kPlayers[sCur].name : "";
}

/* the AI's level for a tier (cards_aurora.c's three: rookie, regular, champion) */
static int aiLevel(int tier) {
    return tier <= 2 ? PORT_DUEL_ROOKIE : tier == 3 ? PORT_DUEL_REGULAR : PORT_DUEL_CHAMPION;
}

/* 8 cards on the tier's cost curve from the pool (a random one of each cost, dearer as it can), then the
   signature card in the dearest slot */
int portCardsJourneyDeal(int* out, unsigned long long seed) {
    static const int kCurves[5][PORT_CARDS_DECK] = {{1, 1, 1, 1, 2, 2, 2, 2},
                                                    {1, 1, 2, 2, 2, 3, 3, 3},
                                                    {1, 1, 2, 2, 3, 3, 4, 4},
                                                    {1, 2, 2, 3, 3, 4, 4, 5},
                                                    {1, 2, 3, 3, 4, 4, 5, 5}};
    const Player* p;
    unsigned long long r;
    int n = 0, k, i, top = 0;
    if (sCur < 0) {
        return 0;
    }
    p = &kPlayers[sCur];
    r = seed ^ 0x5EEDCA4Dull * (unsigned long long)(sCur + 1);
    for (k = 0; k < PORT_CARDS_DECK; k++) {
        int want, best = -1;
        for (want = kCurves[p->tier - 1][k]; want >= 1 && best < 0; want--) {
            int seen = 0;
            for (i = 0; i < POOL_MAX && p->pool[i] > 0; i++) {
                int j, dup = 0;
                const int u = p->pool[i];
                if (portCardStars(u) != want) {
                    continue;
                }
                for (j = 0; j < n; j++) {
                    dup |= out[j] == u;
                }
                if (dup) {
                    continue;
                }
                seen++;
                r = r * 6364136223846793005ull + 1442695040888963407ull;
                if ((unsigned)(r >> 33) % (unsigned)seen == 0) {
                    best = u;
                }
            }
        }
        if (best > 0) {
            out[n++] = best;
        }
    }
    /* the pool may hold fewer kinds than the curve: the cheapest again is not allowed (no two of a name), so
       the deck is shorter, never empty while the pool has a card */
    if (portCardStars(PORT_CARDS_JOURNEY + sCur) > 0) {
        for (k = 1; k < n; k++) {
            top = portCardStars(out[k]) >= portCardStars(out[top]) ? k : top;
        }
        if (n < PORT_CARDS_DECK) {
            out[n++] = PORT_CARDS_JOURNEY + sCur;
        } else {
            out[top] = PORT_CARDS_JOURNEY + sCur;
        }
    }
    printf("[cards3] %s's deck: %d cards\n", p->name, n);
    return n;
}

static void sayAfter(void);

void portCardsJourneyResult(int won) {
    const int i = sCur;
    int first;
    if (i < 0) {
        return;
    }
    recRead();
    if (!won && getenv("TTYD_CARDS3_FORCE_WIN") != NULL) {
        won = 1; /* (tests: the reward's way checked whoever the computer let win) */
        printf("[cards3] test: counted as won\n");
    }
    first = won && sRec[i].wins == 0;
    sRec[i].met = 1;
    if (won) {
        sRec[i].wins++;
    } else {
        sRec[i].losses++;
    }
    recWrite();
    printf("[cards3] %s %s (%d-%d)%s%s\n", kPlayers[i].name, won ? "beaten" : "won", sRec[i].wins, sRec[i].losses,
           first ? ", first: " : "", first ? kPlayers[i].card : "");
    fflush(stdout);
    if (won) {
        const int beaten = beatenCount();
        int k, owned = 0;
        portModeGoal(PB_CARDS, "road_first");
        if (beaten >= 10) {
            portModeGoal(PB_CARDS, "road_ten");
        }
        if (beaten >= PLAYERS) {
            portModeGoal(PB_CARDS, "road_all");
        }
        if (i == GRAND_MASTER) {
            portModeGoal(PB_CARDS, "grand_master");
            portModeRank(PB_CARDS, 5);
            portAchievementCounterMax("card_grandmaster", 1);
        }
        if (beaten >= 15) {
            portModeRank(PB_CARDS, 4);
        }
        for (k = 0; k < PLAYERS; k++) {
            owned += sRec[k].wins > 0;
        }
        if (owned >= PLAYERS) {
            portModeGoal(PB_CARDS, "signatures");
        }
        portAchievementCounterMax("card_players", beaten);
    }
    sAfter = i;
    sAfterWon = won;
    sAfterFirst = first;
}

/* --- texts: UTF-8 for portModsSetMessage; the JP release's own Japanese (world_entrances_aurora.c's) ---------- */

static int jp(void) {
    return PORT_GAME_ID[3] == 'J';
}

static const char* tx(const char* english) {
    return jp() ? portTrGameNoPlayAs(english) : portTrNoPlayAs(english);
}

static void setLaidOut(const char* tag, const char* text, const char* end) {
    char out[1024];
    if (jp()) {
        snprintf(out, sizeof(out), "%s%s", text, end);
    } else {
        snprintf(out, sizeof(out), "%s%s", portGameLayout(text, 30, 3), end);
    }
    portModsSetMessage(tag, out);
}

static void setRows(const char* tag, const char* const* rows, int n) {
    char text[512], row[96];
    int i, widest = 0, at;
    for (i = 0; i < n; i++) {
        const int w = (int)portModsMessageWidth(tx(rows[i]));
        widest = w > widest ? w : widest;
    }
    at = snprintf(text, sizeof(text), "<select 0 %d %d 999>", n - 1, widest + 110 > 620 ? 620 : widest + 110);
    for (i = 0; i < n && at < (int)sizeof(text); i++) {
        snprintf(row, sizeof(row), "%s", tx(rows[i]));
        at += snprintf(text + at, sizeof(text) - (size_t)at, "\n%s", row);
    }
    portModsSetMessage(tag, text);
}

void portCardsJourneyAskTexts(void) {
    static const char* const kRows[] = {"Yes", "No"};
    setLaidOut("pc_cards_ask", tx("Want a card duel?"), "<o>");
    setRows("pc_cards_rows", kRows, 2);
}

/* --- the talk ----------------------------------------------------------------------------------------------- */

static NpcEntry* sNpc[PLAYERS];  /* the player's NPC in this room (this visit's) */
static EvtWord* sOwn[PLAYERS];   /* its own talk script, put back when not offered */
static char sMap[32];

static int whoIs(const NpcEntry* npc) {
    int i;
    for (i = 0; npc != NULL && i < PLAYERS; i++) {
        if (sNpc[i] == npc) {
            return i;
        }
    }
    return -1;
}

/* out: LW 1 offered here (0: the NPC's own talk only), LW 2 its own talk script */
USER_FUNC(evt_cj_begin) {
    EvtWord* args = event->args;
    const int i = whoIs(event->ownerNPC);
    static const char* const kRows[] = {"Play cards", "Just talk"};
    (void)isFirstCall;
    evtSetValue(event, args[1], i >= 0 ? (EvtWord)sOwn[i] : 0);
    if (i < 0 || !portCardsJourneyOn()) {
        evtSetValue(event, args[0], 0);
        return EVT_RETURN_DONE;
    }
    recRead();
    if (!sRec[i].met) {
        sRec[i].met = 1;
        recWrite();
    }
    setLaidOut("pc_cj_ask", tx(kPlayers[i].challenge), "<o>");
    setRows("pc_cj_rows", kRows, 2);
    evtSetValue(event, args[0], 1);
    printf("[cards3] %s offered (%s)\n", kPlayers[i].name, kPlayers[i].map);
    fflush(stdout);
    return EVT_RETURN_DONE;
}

/* in: the row chosen; out: 0 just talk, 1 the duel asked for, 2 refused (its reason set in pc_cj_why) */
USER_FUNC(evt_cj_pick) {
    EvtWord* args = event->args;
    const int row = evtGetValue(event, args[0]);
    const int i = whoIs(event->ownerNPC);
    const char* why = NULL;
    int ok;
    (void)isFirstCall;
    if (row != 0 || i < 0) {
        evtSetValue(event, args[1], 0);
        return EVT_RETURN_DONE;
    }
    if (i == GRAND_MASTER && !gmReady()) {
        char text[256];
        snprintf(text, sizeof(text), tx("The cards say: beat the Westside champion and %d card players first."),
                 GM_NEEDS);
        setLaidOut("pc_cj_why", text, "<k>");
        evtSetValue(event, args[1], 2);
        printf("[cards3] the grand master waits (%d beaten)\n", beatenCount());
        return EVT_RETURN_DONE;
    }
    sCur = i;
    sAsking = 1;
    ok = portCardsDuel(aiLevel(kPlayers[i].tier), &why);
    sAsking = 0;
    if (!ok) {
        sCur = -1;
        setLaidOut("pc_cj_why", tx(why != NULL ? why : "Not now."), "<k>");
        evtSetValue(event, args[1], 2);
        printf("[cards3] %s: no duel: %s\n", kPlayers[i].name, why != NULL ? why : "?");
        return EVT_RETURN_DONE;
    }
    printf("[cards3] duel against %s (tier %d)\n", kPlayers[i].name, kPlayers[i].tier);
    fflush(stdout);
    evtSetValue(event, args[1], 1);
    return EVT_RETURN_DONE;
}

static EVT_BEGIN(cj_talk)
    CALL(evt_cj_begin, LW(1), LW(2))
    IF_INT_EQUAL(LW(1), 0)
        IF_INT_NOT_EQUAL(LW(2), 0)
            EVT_CMD(1, OPCODE_RUN_CHILD_EVENT), LW(2),
        END_IF
        RETURN
    END_IF
    CALL(evt_msg_print, 0, STRING("pc_cj_ask"), 0, STRING("me"))
    CALL(evt_msg_select, 0, STRING("pc_cj_rows"))
    CALL(evt_msg_continue)
    CALL(evt_cj_pick, LW(0), LW(3))
    IF_INT_EQUAL(LW(3), 0)
        IF_INT_NOT_EQUAL(LW(2), 0)
            EVT_CMD(1, OPCODE_RUN_CHILD_EVENT), LW(2),
        END_IF
    END_IF
    IF_INT_EQUAL(LW(3), 2)
        CALL(evt_msg_print, 0, STRING("pc_cj_why"), 0, STRING("me"))
    END_IF
    RETURN
EVT_END()

void* portCardsJourneyOwnTalk(const void* npc) {
    const int i = whoIs((const NpcEntry*)npc);
    return i >= 0 && ((const NpcEntry*)npc)->talkEvt == (EvtWord*)cj_talk ? (void*)sOwn[i] : NULL;
}

/* tests ($TTYD_CARDS3_TALK): the talk as A in front of the NPC starts it */
static EVT_BEGIN(cj_test_talk)
    CALL(evt_mario_key_onoff, 0)
    CALL_CHILD(cj_talk)
    CALL(evt_mario_key_onoff, 1)
    RETURN
EVT_END()

/* the after-duel line: LW 0 the speaker ("me", or 0 when they're gone), LW 1 a card won */
static EVT_BEGIN(cj_after)
    CALL(evt_mario_key_onoff, 0)
    CALL(evt_msg_print, 0, STRING("pc_cj_after"), 0, LW(0))
    IF_INT_EQUAL(LW(1), 1)
        CALL(evt_msg_print, 0, STRING("pc_cj_prize"), 0, 0)
    END_IF
    CALL(evt_mario_key_onoff, 1)
    RETURN
EVT_END()

static void sayAfter(void) {
    const int i = sAfter;
    NpcEntry* npc = i >= 0 ? sNpc[i] : NULL;
    EventEntry* ev;
    char text[256];
    if (i < 0) {
        return;
    }
    setLaidOut("pc_cj_after", tx(sAfterWon ? kPlayers[i].beaten : kPlayers[i].won), "<k>");
    if (sAfterFirst) {
        snprintf(text, sizeof(text), tx("You won %s's card: %s! It's in your deck builder now."), tx(kPlayers[i].name),
                 tx(kPlayers[i].card));
        setLaidOut("pc_cj_prize", text, "<k>");
    }
    ev = evtEntry(cj_after, 10, 0);
    if (ev != NULL) {
        ev->ownerNPC = npc;
        ev->lwData[0] = npc != NULL ? (EvtWord) "me" : 0;
        ev->lwData[1] = sAfterFirst;
    }
    sAfter = -1;
    sCur = -1;
}

/* --- the off-duty X-Naut (aji_01, the game's own model and tribe) -------------------------------------------- */

#define XN_NAME "pc_cj_xnaut"
#define XN_TRIBE "\x91\xE6\x8E\x4F\x90\xA8\x97\xCD\x95\x94\x89\xBA" /* the X-Naut minions' tribe (aji_01's guard) */
/* the corridor's floor (y 0) runs from x 0 east, z -60..60; at the back wall between the barrels, clear of the
   elevator and the doors, Mario passing in front (the guards' own z, -50) */
static const int kXnAt[3] = {300, 0, -50};
static NpcSetupInfo sXnSetup[2];
static int sXnTried;

static EVT_BEGIN(xn_spawn)
    CALL(evt_npc_entry, STRING(XN_NAME), STRING("c_zako_n"))
    CALL(evt_npc_set_tribe, STRING(XN_NAME), STRING(XN_TRIBE))
    CALL(evt_npc_set_position, STRING(XN_NAME), LW(0), LW(1), LW(2))
    CALL(evt_npc_set_ry, STRING(XN_NAME), 0)
    CALL(evt_npc_setup, LW(3))
    CALL(evt_npc_set_stay_anim, STRING(XN_NAME))
    RETURN
EVT_END()

static float floorGap(float x, float y, float z) {
    HitCheckQuery q;
    memset(&q, 0, sizeof(q));
    q.targetPos = (Vec){x, y + 30.0f, z};
    q.targetDir = (Vec){0.0f, -1.0f, 0.0f};
    q.targetDistance = 300.0f;
    return hitCheckVecFilter(&q, NULL) != NULL ? q.hitPos.y - y : 9999.0f;
}

static void xnautFrame(int wanted) {
    NpcEntry* n = npcNameToPtr_NoAssert(XN_NAME);
    EventEntry* ev;
    if (!wanted) {
        if (n != NULL) {
            npcDeleteGroup(n);
            printf("[cards3] the off-duty X-Naut taken away\n");
        }
        return;
    }
    if (n != NULL || sXnTried) {
        return;
    }
    sXnTried = 1;
    if (fabsf(floorGap((float)kXnAt[0], (float)kXnAt[1], (float)kXnAt[2])) > 12.0f) {
        printf("[cards3] the off-duty X-Naut: no floor at (%d, %d, %d), not placed\n", kXnAt[0], kXnAt[1], kXnAt[2]);
        return;
    }
    sXnSetup[0].name = XN_NAME;
    sXnSetup[0].flags = NPC_FLAG_SHADOW_NO_COLLISION | NPC_FLAG_TALK_ANIM;
    sXnSetup[0].talkEvent = cj_talk;
    if ((ev = evtEntry(xn_spawn, 10, 0)) != NULL) {
        ev->lwData[0] = (EvtWord)kXnAt[0];
        ev->lwData[1] = (EvtWord)kXnAt[1];
        ev->lwData[2] = (EvtWord)kXnAt[2];
        ev->lwData[3] = (EvtWord)sXnSetup;
        printf("[cards3] the off-duty X-Naut placed at (%d, %d, %d)\n", kXnAt[0], kXnAt[1], kXnAt[2]);
    }
}

/* --- each frame --------------------------------------------------------------------------------------------- */

static int inMap(const Player* p) {
    const size_t n = strlen(p->map);
    return strncmp(sMap, p->map, n) == 0 && (sMap[n] == '\0' || sMap[n] == '_');
}

static int reached(const Player* p) {
    const int story = swStoryPeek();
    return story >= p->story && (p->storyMax == 0 || story <= p->storyMax);
}

/* the room's NPC named so (its setup's Shift-JIS name) */
static NpcEntry* findNpc(const char* sjis) {
    NpcWork* w = npcGetWorkPtr();
    int i;
    for (i = 0; w != NULL && i < w->total; i++) {
        NpcEntry* n = &w->entries[i];
        if ((n->flags & NPC_FLAG_USED) && strcmp(n->description, sjis) == 0) {
            return n;
        }
    }
    return NULL;
}

static int sFreeFrames; /* frames on end Mario has been free (the test talk's wait) */

void portCardsJourneyFrame(void) {
    int i, on, xn = 0;
    if (gp == NULL || seqGetSeq() != SEQ_GAME || gp->inBattle) {
        sFreeFrames = 0;
        return;
    }
    if (strncmp(sMap, gp->currentMapName, sizeof(sMap)) != 0) {
        snprintf(sMap, sizeof(sMap), "%s", gp->currentMapName);
        memset(sNpc, 0, sizeof(sNpc));
        memset(sOwn, 0, sizeof(sOwn));
        sXnTried = 0;
    }
    if (seqCheckSeq() || marioStGetSystemLevel() != 0 || !marioChkCtrl() || portCardsActive()) {
        sFreeFrames = 0;
        return; /* (the room's scenes, a duel: nothing changes under them) */
    }
    {
        /* a duel asked for that never began (left with Z before its first frame, refused later): set aside once
           Mario has been free a while with none under way */
        static int sIdle;
        sIdle = sCur >= 0 && sAfter < 0 ? sIdle + 1 : 0;
        if (sIdle > 180) {
            printf("[cards3] %s's duel never began: set aside\n", kPlayers[sCur].name);
            sCur = -1;
            sIdle = 0;
        }
    }
    on = portCardsJourneyOn();
    for (i = 0; i < PLAYERS; i++) {
        const Player* p = &kPlayers[i];
        NpcEntry* n;
        int want;
        if (!inMap(p)) {
            continue;
        }
        /* (Mario's own turns only: Peach's and Bowser's are the story's interludes, their A the story's) */
        want = on && reached(p) && marioGetPtr() != NULL && marioGetPtr()->characterId == 0;
        if (p->npc == NULL) {
            xn = want;
            sNpc[i] = npcNameToPtr_NoAssert(XN_NAME);
            continue;
        }
        n = sNpc[i] != NULL && (sNpc[i]->flags & NPC_FLAG_USED) ? sNpc[i] : findNpc(p->npc);
        sNpc[i] = n;
        if (n == NULL) {
            continue;
        }
        /* (never one whose talk the story has switched off, as mri_01's Punies for Bowser's visit (story 168..170):
           a talk given him then took the A meant for the planter, pm64run_49b) */
        if (want && n->talkEvt != (EvtWord*)cj_talk && n->talkEvt != NULL) {
            sOwn[i] = n->talkEvt; /* (the room may have given it another since: that one is its own now) */
            n->talkEvt = (EvtWord*)cj_talk;
            printf("[cards3] %s's talk offers cards in %s (story %d)\n", p->name, sMap, swStoryPeek());
            fflush(stdout);
        } else if (!want && n->talkEvt == (EvtWord*)cj_talk) {
            n->talkEvt = sOwn[i];
            printf("[cards3] %s's talk is its own again\n", p->name);
            fflush(stdout);
        }
    }
    if (strncmp(sMap, kPlayers[XNAUT].map, 6) == 0) {
        xnautFrame(xn);
    }
    {
        /* tests: $TTYD_CARDS3_TALK=<key> talks to that player once they stand here (as A in front of them does),
           or says after a while that they are not offered */
        static int sTold, sWaited;
        const char* talk = getenv("TTYD_CARDS3_TALK");
        /* (once Mario has been free 1.5 s: a script's press_until_control, which wants a second of it, is done
           by then; talked to at his first free frame, its B pressed through the question, cards3_deckhand_pad) */
        sFreeFrames = marioChkKey() ? sFreeFrames + 1 : 0; /* (and his keys on, as that step counts them) */
        for (i = 0; talk != NULL && !sTold && sFreeFrames > 90 && i < PLAYERS; i++) {
            EventEntry* ev;
            if (strcmp(kPlayers[i].key, talk) != 0 || !inMap(&kPlayers[i])) {
                continue;
            }
            if (sNpc[i] == NULL || sNpc[i]->talkEvt != (EvtWord*)cj_talk) {
                if (++sWaited == 300) {
                    sTold = 1;
                    printf("[cards3] test: %s not offered here\n", kPlayers[i].name);
                }
                continue;
            }
            sTold = 1;
            if ((ev = evtEntry(cj_test_talk, 10, 0)) != NULL) {
                ev->ownerNPC = sNpc[i];
                printf("[cards3] test: talking to %s\n", kPlayers[i].name);
            }
        }
    }
    if (sAfter >= 0) {
        if (!inMap(&kPlayers[sAfter])) {
            sNpc[sAfter] = NULL; /* (said elsewhere: from the window alone) */
        }
        sayAfter();
    }
}

/* --- the Journal's "Card players" book (as the Quests book: journal_quests_aurora.c) ------------------------- */

#define BOOK_DX (-170.0f)
#define BOOK_DY 130.0f
static const float kPageX[2] = {20.0f, 250.0f};
#define PAGE_W 186.0f
#define ROW_TOP 22.0f
#define ROW_H 19.0f
#define ROWS 11
#define BOOK_LINE 96
#define MAX_PAGES 40
#define PAGE_BOTTOM 240.0f

typedef struct Row {
    char text[BOOK_LINE];
    int heading, dim;
} Row;

typedef struct Page {
    Row rows[ROWS];
    int count;
} Page;

static Page sPages[MAX_PAGES];
static int sPageCount, sSpread, sOpen, sBookSeen;
static float sBookX, sBookY;

static Page* newPage(const char* heading) {
    Page* p;
    if (sPageCount >= MAX_PAGES) {
        return NULL;
    }
    p = &sPages[sPageCount++];
    memset(p, 0, sizeof(*p));
    snprintf(p->rows[0].text, BOOK_LINE, "%s", heading);
    p->rows[0].heading = 1;
    p->count = 1;
    return p;
}

static Page* row(Page* p, const char* heading, const char* t, int dim) {
    Row* r;
    if (p == NULL || p->count >= ROWS) {
        p = newPage(heading);
    }
    if (p == NULL) {
        return NULL;
    }
    r = &p->rows[p->count++];
    snprintf(r->text, BOOK_LINE, "%s", t);
    r->dim = dim;
    return p;
}

static Page* rowsOf(Page* p, const char* heading, const char* t, int dim) {
    char wrapped[1024];
    const char* at;
    portPauseWrapCols(t, wrapped, sizeof(wrapped), 26);
    at = wrapped;
    while (*at != '\0') {
        const char* end = strchr(at, '\n');
        const size_t n = end != NULL ? (size_t)(end - at) : strlen(at);
        char line[BOOK_LINE];
        snprintf(line, sizeof(line), "%.*s", (int)(n < BOOK_LINE - 1 ? n : BOOK_LINE - 1), at);
        if (line[0] != '\0') {
            p = row(p, heading, line, dim);
        }
        at += n + (end != NULL ? 1 : 0);
    }
    return p;
}

/* a player's two rows: the name and how it stands, then where (or the record) */
static Page* playerRows(Page* p, const char* head, int i) {
    const Player* pl = &kPlayers[i];
    const Record* r = &sRec[i];
    char line[BOOK_LINE];
    if (!reached(pl) && !r->met && r->wins == 0 && r->losses == 0) {
        snprintf(line, sizeof(line), "??? %s", portTrGame("(later in the journey)"));
        return row(p, head, line, 1);
    }
    if (r->wins > 0) {
        snprintf(line, sizeof(line), portTrGame("%s: beaten %d-%d"), portTrGame(pl->name), r->wins, r->losses);
    } else if (r->met || r->losses > 0) {
        snprintf(line, sizeof(line), portTrGame("%s: met, 0-%d"), portTrGame(pl->name), r->losses);
    } else {
        snprintf(line, sizeof(line), portTrGame("%s: not met"), portTrGame(pl->name));
    }
    p = row(p, head, line, 0);
    if (r->wins == 0) {
        p = rowsOf(p, head, portTrGame(pl->hint), 1);
    }
    return p;
}

static void build(void) {
    char line[BOOK_LINE];
    const char* head;
    const char* area = NULL;
    Page* p = NULL;
    int i, duels = 0, wins = 0, listed = 0, owned = 0, sigs = 0;
    recRead();
    sPageCount = 0;
    for (i = 0; i < PLAYERS; i++) {
        duels += sRec[i].wins + sRec[i].losses;
        wins += sRec[i].wins;
        sigs += sRec[i].wins > 0;
    }
    for (i = 1; i < PORT_PARTY_UNITS; i++) {
        if (portCardStars(i) > 0) {
            listed++;
            owned += portCardsOwned(i) != 0;
        }
    }
    for (i = 0; i < PORT_DUEL_NPCS; i++) {
        wins += portCardsWins(i);
    }

    head = portTrGame("Card players");
    p = newPage(head);
    snprintf(line, sizeof(line), portTrGame("Players beaten: %d of %d"), beatenCount() + (portCardsWins(0) > 0) +
             (portCardsWins(1) > 0) + (portCardsWins(2) > 0), PLAYERS + PORT_DUEL_NPCS);
    p = row(p, head, line, 0);
    snprintf(line, sizeof(line), portTrGame("Journey duels: %d won, %d lost"), wins - portCardsWins(0) -
             portCardsWins(1) - portCardsWins(2), duels - (wins - portCardsWins(0) - portCardsWins(1) -
             portCardsWins(2)));
    p = row(p, head, line, 0);
    snprintf(line, sizeof(line), portTrGame("Signature cards: %d of %d"), sigs, PLAYERS);
    p = row(p, head, line, 0);
    snprintf(line, sizeof(line), portTrGame("Tattle Log cards: %d of %d"), owned, listed);
    p = row(p, head, line, 0);
    p = row(p, head, "", 0);
    p = row(p, head, portTrGame("Champion series"), 0);
    if (p != NULL) {
        p->rows[p->count - 1].heading = 1;
    }
    for (i = 0; i < PORT_DUEL_NPCS; i++) {
        snprintf(line, sizeof(line), portTrGame("%s: %d wins"), portTrGame(portCardsOpponent(i)), portCardsWins(i));
        p = row(p, head, line, portCardsWins(i) == 0);
    }
    snprintf(line, sizeof(line), portTrGame("%s: %s"), portTrGame(kPlayers[13].name),
             portTrGame(sRec[13].wins > 0 ? "beaten" : "not yet"));
    p = row(p, head, line, sRec[13].wins == 0);
    snprintf(line, sizeof(line), portTrGame("%s: %s"), portTrGame("The grand master"),
             portTrGame(sRec[GRAND_MASTER].wins > 0 ? "beaten" : gmReady() ? "waiting for you" : "not yet"));
    p = row(p, head, line, sRec[GRAND_MASTER].wins == 0);

    /* the players by area, a page each (the Westside's three on Rogueport's) */
    for (i = 0; i < PLAYERS; i++) {
        if (area == NULL || strcmp(area, kPlayers[i].area) != 0) {
            area = kPlayers[i].area;
            head = portTrGame(area);
            p = newPage(head);
            if (strcmp(area, AREA_RP) == 0) {
                int k;
                for (k = 0; k < PORT_DUEL_NPCS; k++) {
                    snprintf(line, sizeof(line), portTrGame("%s: %d wins"), portTrGame(portCardsOpponent(k)),
                             portCardsWins(k));
                    p = row(p, head, line, 0);
                }
            }
        }
        p = playerRows(p, head, i);
    }

    /* the cards still to win and who has them */
    head = portTrGame("Cards to win");
    p = newPage(head);
    for (i = 0; i < PLAYERS; i++) {
        if (sRec[i].wins > 0) {
            continue;
        }
        p = row(p, head, portTrGame(kPlayers[i].card), 0);
        snprintf(line, sizeof(line), portTrGame("from %s (%s)"),
                 reached(&kPlayers[i]) || sRec[i].met ? portTrGame(kPlayers[i].name) : "???",
                 portTrGame(kPlayers[i].area));
        p = row(p, head, line, 1);
    }
    if (sigs >= PLAYERS) {
        p = row(p, head, portTrGame("Every signature card is yours."), 1);
    }
    if (owned < listed) {
        snprintf(line, sizeof(line), portTrGame("%d Tattle Log cards to go: Tattle them in battle."), listed - owned);
        p = rowsOf(p, head, line, 1);
    }
    if (sPageCount % 2 != 0) {
        Page* blank = newPage("");
        if (blank != NULL) {
            blank->count = 0;
        }
    }
}

static int spreads(void) {
    return (sPageCount + 1) / 2;
}

int portCardsJournalEntry(void) {
    return gp != NULL && portCardsJourneyOn() && (seqGetSeq() == SEQ_GAME || seqGetSeq() == SEQ_MAP_CHANGE);
}

void portCardsJournalOpen(struct WindowWork* wp) {
    (void)wp;
    sOpen = 1;
    build();
    printf("[cards3] Card players book: %d pages, %d of %d beaten\n", sPageCount, beatenCount(), PLAYERS);
    fflush(stdout);
    if (sSpread >= spreads()) {
        sSpread = 0;
    }
}

int portCardsJournalMain(struct WindowWork* wp) {
    const int n = spreads();
    if (!sOpen) {
        portCardsJournalOpen(wp);
    }
    if (wp->buttonTrg & PAD_BUTTON_START) {
        sOpen = 0;
        return -2;
    }
    if (wp->buttonTrg & PAD_BUTTON_B) {
        psndSFXOn(SFX_NAME_WORD(0x20013));
        sOpen = 0;
        return -1;
    }
    {
        /* a click or tap on one of the book's pages: that way */
        f32 gx, gy;
        if (sBookSeen && portMenuPoint(&gx, &gy) == 1 && gy <= sBookY + 10.0f && gy >= sBookY - PAGE_BOTTOM) {
            if (gx >= sBookX + kPageX[0] - 10.0f && gx <= sBookX + kPageX[0] + PAGE_W + 10.0f) {
                wp->dirRep |= DEMO_STICK_LEFT;
            } else if (gx >= sBookX + kPageX[1] - 10.0f && gx <= sBookX + kPageX[1] + PAGE_W + 10.0f) {
                wp->dirRep |= DEMO_STICK_RIGHT;
            }
        }
    }
    if ((wp->buttonRep & PAD_TRIGGER_R) || (wp->dirRep & (DEMO_STICK_RIGHT | DEMO_STICK_DOWN))) {
        if (sSpread + 1 < n) {
            sSpread++;
            psndSFXOn(SFX_NAME_WORD(0x20035));
        }
    } else if ((wp->buttonRep & PAD_TRIGGER_L) || (wp->dirRep & (DEMO_STICK_LEFT | DEMO_STICK_UP))) {
        if (sSpread > 0) {
            sSpread--;
            psndSFXOn(SFX_NAME_WORD(0x20035));
        }
    }
    wp->helpTgtX = BOOK_DX - 114.0f;
    wp->helpTgtY = BOOK_DY - 172.0f;
    winMsgEntry(wp, 0, "pc_menu_cardplayers_page", NULL);
    return 0;
}

int portCardsJournalPageAt(int side, float* gx, float* gy) {
    if (!sOpen || !sBookSeen || side < 0 || side > 1) {
        return 0;
    }
    *gx = sBookX + kPageX[side] + PAGE_W / 2.0f;
    *gy = sBookY - PAGE_BOTTOM / 2.0f;
    return 1;
}

static void text(f32 x, f32 y, f32 w, f32 s, GXColor c, const char* t) {
    const f32 textWas = portButtonsGameTextScale(s), iconWas = portButtonsGameIconScale(PORT_UI_KEY_ICON);
    const f32 full = (f32)FontGetMessageWidth(t);
    const f32 k = full > 0.0f && full * s > w ? w / full : s;
    portTextFit("journal-cardplayers", t, full * s, w, 1);
    winFontInit();
    winFontSet((Vec){x, y, 0.0f}, (Vec){k, portTextFitHeight(k, s), portTextFitHeight(k, s)}, c, "%s", t);
    portButtonsGameIconScale(iconWas);
    portButtonsGameTextScale(textWas);
}

static void centred(f32 cx, f32 y, f32 s, f32 room, GXColor c, const char* t) {
    const f32 full = (f32)FontGetMessageWidth(t);
    const f32 k = full * s > room ? room / full : s;
    text(cx - full * k / 2.0f, y, room, s, c, t);
}

void portCardsJournalDisp(struct WindowWork* wp, float x, float y) {
    const GXColor black = {0x00, 0x00, 0x00, 0xFF}, white = {0xFF, 0xFF, 0xFF, 0xFF};
    const GXColor head = {0x90, 0x28, 0x20, 0xFF}, ink = {0x20, 0x18, 0x10, 0xFF}, dim = {0x70, 0x68, 0x60, 0xFF};
    const f32 bx = x + BOOK_DX, by = y + BOOK_DY;
    const int n = spreads();
    const u32 seed = portRandState();
    char buf[32];
    int side, i;
    sBookX = bx;
    sBookY = by;
    sBookSeen = 1;
    winBookGX(wp, 1, bx, by);
    winKirinukiGX(wp, 0, bx - 110.0f, by - 160.0f, 106.0f, 50.0f);
    centred(bx - 49.0f, by - 166.0f, 0.75f, 80.0f, black, portTrGame("Card players"));
    snprintf(buf, sizeof(buf), "%d/%d", sSpread + 1, n);
    centred(bx - 49.0f, by - 186.0f, 0.65f, 80.0f, black, buf);
    for (side = 0; side < 2; side++) {
        const int at = sSpread * 2 + side;
        const Page* p = at < sPageCount ? &sPages[at] : NULL;
        for (i = 0; p != NULL && i < p->count; i++) {
            const Row* r = &p->rows[i];
            const f32 ry = by - ROW_TOP - ROW_H * (f32)i;
            if (r->heading) {
                centred(bx + kPageX[side] + PAGE_W / 2.0f, ry + 6.0f, 0.8f, PAGE_W, head, r->text);
            } else {
                text(bx + kPageX[side], ry, PAGE_W, 0.58f, r->dim ? dim : ink, r->text);
            }
        }
    }
    if (sSpread > 0) {
        winTexInit(*wp->res->data);
        winTexSet(0x17, (Vec){portUiBookArrowsX(bx, by), 18.0f + by, 0.0f}, (Vec){-1.0f, -1.0f, -1.0f}, white);
        winIconInit();
        winIconSet(ICON_07E, (Vec){portUiBookArrowsX(bx, by), by, 0.0f}, (Vec){0.6f, 0.6f, 0.6f}, white);
    }
    if (sSpread < n - 1) {
        winTexInit(*wp->res->data);
        winTexSet(0x17, (Vec){portUiBookArrowsX(bx, by), (by - 15.0f) - 240.0f, 0.0f}, (Vec){1.0f, 1.0f, 1.0f}, white);
        winIconInit();
        winIconSet(ICON_080, (Vec){portUiBookArrowsX(bx, by), by - 240.0f, 0.0f}, (Vec){0.6f, 0.6f, 0.6f}, white);
    }
    portRandSetState(seed);
}

const char* portCardsJournalMsg(const char* tag) {
    static char sHelp[320];
    if (strncmp(tag, "pc_menu_cardplayers", 19) != 0) {
        return NULL;
    }
    if (strcmp(tag, "pc_menu_cardplayers") == 0) {
        portPauseWrap(portTrGame("Tattle card players across your journey: who you've beaten, who's still out "
                                 "there, and the cards left to win."),
                      sHelp, sizeof(sHelp));
        return sHelp;
    }
    portPauseWrap(portTrGame("{L}{R}: turn the page."), sHelp, sizeof(sHelp));
    return sHelp;
}
