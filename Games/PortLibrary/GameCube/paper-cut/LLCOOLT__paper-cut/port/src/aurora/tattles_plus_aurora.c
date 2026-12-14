/* Goombella's Tattles of Paper Cut's own content: the Lab "tattles_plus" (port/include/port/tattles_plus.h).
 * Every text here is Paper Cut's own writing; its numbers come from the data the fight or room runs on. */
#include "port/tattles_plus.h"
#include "port/hook_list.h"
#include "port/labs.h"
#include "port/mod_host.h"
#include "port/mods.h"
#include "port/pit1000.h"
#include "port/postgame.h"
#include "port/postgame_extra.h"
#include "port/qol.h"
#include "port/raid.h"
#include "port/settings.h"
#include "port/tr.h"
#include "port/file_pc.h"
#include "port/file_write.h"
#include "battle/battle.h"
#include "battle/battle_monosiri.h"
#include "battle/battle_unit.h"
#include "mario/mariost.h"

#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "port/registry_full.h"

#define PORT_HOOK(index, name) static const int kSlot_##name = index;
PORT_HOOK_LIST
#undef PORT_HOOK

void portShotRequestIn(const char* name, int frames); /* shot_aurora.c */

int portTattlesPlusOn(void) {
    return portLabOn("tattles_plus");
}

static int shotsOn(void) {
    static int sOn = -1;
    if (sOn < 0) {
        const char* e = getenv("TTYD_TATTLE_SHOT");
        sOn = e != NULL && e[0] == '1';
    }
    return sOn;
}

/* --- the texts ------------------------------------------------------------------------------------------------ */

/* Paper Mario 64's bosses with no Tattle in the ROM (the boss table's -1 units) */
static const struct {
    const char* english;
    const char* tattle;
} kPm64[] = {
    {"Kammy Koopa",
     "That's Kammy Koopa, the Magikoopa who's been Bowser's right hand for, like, forever.<p>She's been scheming "
     "against you since your first adventure. Guess she wants to settle things herself!<p>Max HP is {HP}, "
     "Attack is {ATK}, and Defense is {DEF}.<p>She floats way up high and drops a huge block on whoever she's "
     "glaring at. Your hammer can't reach her up there, so jump!<k>"},
    {"Jr. Troopa",
     "That's Jr. Troopa, the way he was the very first time you two fought, way back at the start of your first "
     "adventure.<p>Max HP is {HP}, "
     "Attack is {ATK}, and Defense is {DEF}.<p>When he's almost out of HP he powers up, and his leap hits harder. "
     "He's just a kid, but a really, really stubborn one!<k>"},
    {"Light Bulb",
     "That's the big light bulb General Guy brought along. It just hangs there, glowing.<p>Max HP is {HP} and "
     "Defense is {DEF}. It never attacks at all.<p>But break it, and the General's lightning has nothing left to "
     "run on. Lights out, General!<k>"},
};
#define PM64_OWN ((int)(sizeof(kPm64) / sizeof(kPm64[0])))

/* the raid's bosses (raid_aurora.c's kBosses, by name): who they are, then the raid's rules */
static const struct {
    const char* english;
    const char* intro;
} kRaid[] = {
    {"Bonetail", "It's Bonetail, raid style! The bony old dragon from the very bottom of the Pit is back, and "
                 "tougher than ever."},
    {"Hooktail", "It's Hooktail, raid style! She's still got that huge appetite, and now she wants the whole "
                 "party for lunch."},
    {"Magnus von Grapple 2.0", "It's Magnus von Grapple 2.0, raid style! The X-Nauts must have bolted every spare "
                               "part they had onto it."},
    {"Gloomtail", "It's Gloomtail, raid style! His breath is as nasty as ever, and he isn't sharing this room with "
                  "anybody."},
    {"Macho Grubba", "It's Macho Grubba, raid style! He found yet another way to pump himself up. So much for fair "
                     "fights!"},
    {"Smorg", "It's Smorg, raid style! A whole swarm of it, squished together into one big, angry cloud."},
};
#define RAID_INTROS ((int)(sizeof(kRaid) / sizeof(kRaid[0])))
/* in the fight: this party's HP and this week's borrowed attacks (raid_aurora.c) */
static const char kRaidFight[] =
    "In a raid, {BOSS} has {HP} max HP for this party, and every phase makes its attacks stronger.<p>This "
    "week's raid borrows {MOVE1} and {MOVE2}.<p>Phase 2 brings a shell, and duo moves crack it fastest. In phase "
    "3, everybody Superguard the fury together!<k>";
/* in the Tattle Log: for two players, the borrowed attacks as they go week by week */
static const char kRaidLog[] =
    "In a raid, {BOSS} has {HP} max HP for two players, and a quarter more for each player past two.<p>Every week "
    "the raid borrows two other bosses' attacks. Phase 2 brings a shell, and phase 3 a fury only Superguards from "
    "everyone can stop.<k>";

/* Paper Cut's own rooms where Mario walks (by their maps: port/src/aurora/pit1000_aurora.c, rogue_aurora.c,
   rogue_chapters_aurora.c, paper_tower_aurora.c, trophy_room_aurora.c), and Mario's house (aaa_00, the Special
   place: special_places_pc.c; its yard, its inside, its inside with the Lab trophy_shelf's trophies out) */
enum {
    PLACE_PIT1000,
    PLACE_ROGUE,
    PLACE_ROGUE_CHAPTER,
    PLACE_TOWER,
    PLACE_TROPHY,
    PLACE_HOUSE_YARD,
    PLACE_HOUSE_INSIDE,
    PLACE_HOUSE_SHELF,
    PLACES
};
static const struct {
    const char* tag;
    const char* text;
} kPlace[PLACES] = {
    {"pc_tp_place_pit1000",
     "Floor {FLOOR} of the Pit of 1000! That's, like, ten Pits of 100 Trials stacked on top of each other.<p>"
     "There's a rest every 10 floors, a boss every 50, and a new rule every 100. Pace yourself, Mario!<k>"},
    {"pc_tp_place_rogue",
     "This floor's part of a roguelike run. Every fight we win, we get to pick one of three rewards.<p>And if we "
     "go down, the whole run's over. Your own pouch is safe, though. This run lent you everything!<k>"},
    {"pc_tp_place_rogue_chapter",
     "Hey, I know this place! But it's a roguelike stretch now: no story, no townsfolk, just enemies.<p>Make it "
     "across the rooms and there's a boss at the end. Then we get to pick a reward!<k>"},
    {"pc_tp_place_tower",
     "The Paper Tower! It's made of rooms from all over, stacked into one big climb.<p>Thirty floors to the top: "
     "paper-thin gaps, low walls to roll under, gusts of wind... and a fight every fifth floor.<k>"},
    {"pc_tp_place_trophy",
     "Whoa, a trophy room right under Rogueport! Everything you've done is on show down here.<p>The Crystal Stars "
     "you've found sit on their pedestals, and the bosses you've beaten stand around as cut-outs.<p>Stand on the "
     "middle and your achievements show up!<k>"},
    {"pc_tp_place_house_yard",
     "So this is your house, Mario? The Mario Bros.' very own home... Aww, it's adorable!<p>And there's a pipe "
     "right in the yard that goes straight to Rogueport. Talk about an easy trip home!<k>"},
    {"pc_tp_place_house_inside",
     "Ooh, so this is the inside of your house! It's way cozier than I pictured.<p>So this is where you rest up "
     "between adventures? I'm totally putting this in my notes!<k>"},
    {"pc_tp_place_house_shelf",
     "Ooh, so this is the inside of your house! It's way cozier than I pictured.<p>So this is where you rest up "
     "between adventures? I'm totally putting this in my notes!<p>And look at that shelf! Our trophies, all lined "
     "up in a row. Stand in front of it to read what each one's for.<k>"},
};

/* a text in the menu language: 0 the settings page (UTF-8), 1 the game's font, 2 a game message */
static const char* tr(const char* english, int game) {
    return game == 0 ? portTr(english) : game == 1 ? portTrGame(english) : portPgTr(english);
}

/* the {...} tokens filled in */
static void fillTokens(char* out, int size, const char* in, const char* boss, int hp, int atk, int def,
                       const char* move1, const char* move2, int floor) {
    int at = 0;
    if (size <= 0) {
        return;
    }
    while (*in != '\0' && at < size - 1) {
        char num[16];
        const char* put = NULL;
        int skip = 0;
        if (*in == '{') {
            static const char* const kTok[] = {"{HP}", "{ATK}", "{DEF}", "{BOSS}", "{MOVE1}", "{MOVE2}", "{FLOOR}"};
            int t;
            for (t = 0; t < 7; t++) {
                const size_t n = strlen(kTok[t]);
                if (strncmp(in, kTok[t], n) == 0) {
                    skip = (int)n;
                    switch (t) {
                    case 0: snprintf(num, sizeof(num), "%d", hp); put = num; break;
                    case 1: snprintf(num, sizeof(num), "%d", atk); put = num; break;
                    case 2: snprintf(num, sizeof(num), "%d", def); put = num; break;
                    case 3: put = boss; break;
                    case 4: put = move1; break;
                    case 5: put = move2; break;
                    default: snprintf(num, sizeof(num), "%d", floor); put = num; break;
                    }
                    break;
                }
            }
        }
        if (skip > 0) {
            at += snprintf(out + at, (size_t)(size - at), "%s", put != NULL ? put : "");
            at = at > size - 1 ? size - 1 : at;
            in += skip;
        } else {
            out[at++] = *in++;
        }
    }
    out[at] = '\0';
}

const char* portTattlesPlusPm64(const char* english) {
    int i;
    if (english == NULL || !portTattlesPlusOn()) {
        return NULL;
    }
    for (i = 0; i < PM64_OWN; i++) {
        if (strcmp(kPm64[i].english, english) == 0) {
            return kPm64[i].tattle;
        }
    }
    return NULL;
}

const char* portTattlesPlusFill(const char* english, int game, int hp, int atk, int def, char* out, int size) {
    char buf[1200];
    if (size <= 0) {
        return out;
    }
    fillTokens(buf, (int)sizeof(buf), tr(english, game), NULL, hp, atk, def, NULL, NULL, 0);
    snprintf(out, (size_t)size, "%s", buf);
    return out;
}

/* --- the Tattle Log's Paper Cut page ---------------------------------------------------------------------- */

#define ENTRIES 48
typedef struct {
    char key[48];
    const char* english;
    const char* tattle;
    const char* lab;
    int raid; /* the raid's boss i + 1 (its Tattle made from kRaidLog) */
} Entry;
static Entry sEntry[ENTRIES];
static int sEntries;

#define KEYS 64
static char sKey[KEYS][48];
static int sKeys = -1;

static void keysPath(char* out, size_t size) {
    snprintf(out, size, "%s/pc_tattles.txt", portSettingsUserPath());
}

static void keysRead(void) {
    char path[1024], line[64];
    FILE* f;
    if (sKeys >= 0) {
        return;
    }
    sKeys = 0;
    keysPath(path, sizeof(path));
    if ((f = portFopen(path, "r")) == NULL) {
        return;
    }
    while (sKeys < KEYS && fgets(line, sizeof(line), f) != NULL) {
        size_t n = strcspn(line, "\r\n");
        line[n] = '\0';
        if (n > 0 && line[0] != '#') {
            snprintf(sKey[sKeys++], sizeof(sKey[0]), "%s", line);
        }
    }
    fclose(f);
}

static int keyTattled(const char* key) {
    int i;
    keysRead();
    for (i = 0; key != NULL && i < sKeys; i++) {
        if (strcmp(sKey[i], key) == 0) {
            return 1;
        }
    }
    return 0;
}

/* 1 when it was new */
static int keyMark(const char* key) {
    char path[1024];
    FILE* f;
    int i;
    if (key == NULL || key[0] == '\0' || keyTattled(key) || sKeys >= KEYS) {
        return 0;
    }
    snprintf(sKey[sKeys++], sizeof(sKey[0]), "%s", key);
    keysPath(path, sizeof(path));
    if ((f = portFileWriteOpen(path, "w")) == NULL) {
        return 1;
    }
    fprintf(f, "# Paper Cut's own foes tattled (the Tattle Log's Paper Cut page)\n");
    for (i = 0; i < sKeys; i++) {
        fprintf(f, "%s\n", sKey[i]);
    }
    portFileWriteClose(f, path);
    return 1;
}

static int entryOf(const char* key) {
    int i;
    for (i = 0; key != NULL && i < sEntries; i++) {
        if (strcmp(sEntry[i].key, key) == 0) {
            return i;
        }
    }
    return -1;
}

void portTattlesPlusAddEntry(const char* key, const char* english, const char* tattle, const char* lab) {
    Entry* e;
    if (key == NULL || entryOf(key) >= 0) {
        return;
    }
    if (sEntries >= ENTRIES) {
        portRegistryFull("Tattle log entries", ENTRIES);
        return;
    }
    e = &sEntry[sEntries++];
    snprintf(e->key, sizeof(e->key), "%s", key);
    e->english = english;
    e->tattle = tattle;
    e->lab = lab;
    e->raid = 0;
}

int portTattlesPlusLogCount(void) {
    return sEntries;
}

int portTattlesPlusLogShown(int i) {
    return i >= 0 && i < sEntries && portTattlesPlusOn() && (sEntry[i].lab == NULL || portLabOn(sEntry[i].lab));
}

int portTattlesPlusLogTattled(int i) {
    return i >= 0 && i < sEntries && keyTattled(sEntry[i].key);
}

const char* portTattlesPlusLogName(int i) {
    return i >= 0 && i < sEntries ? sEntry[i].english : "";
}

int portTattlesPlusLogRaid(int i) {
    return i >= 0 && i < sEntries && sEntry[i].raid > 0;
}

static int raidIndex(const char* english) {
    int i;
    for (i = 0; i < portRaidBossCount(); i++) {
        if (strcmp(portRaidBossName(i), english) == 0) {
            return i;
        }
    }
    return -1;
}

const char* portTattlesPlusLogTattle(int i, int game, char* out, int size) {
    if (size <= 0) {
        return out;
    }
    out[0] = '\0';
    if (i < 0 || i >= sEntries) {
        return out;
    }
    if (sEntry[i].raid > 0) {
        const int r = sEntry[i].raid - 1;
        char rules[900], tmpl[900], boss[64];
        /* (each translation copied: a translation may come back in a buffer the next one reuses) */
        snprintf(tmpl, sizeof(tmpl), "%s", tr(kRaidLog, game));
        snprintf(boss, sizeof(boss), "%s", tr(kRaid[r].english, game));
        fillTokens(rules, (int)sizeof(rules), tmpl, boss, portRaidHp(raidIndex(kRaid[r].english), 2), 0, 0, NULL,
                   NULL, 0);
        snprintf(out, (size_t)size, "%s<p>%s", tr(kRaid[r].intro, game), rules);
    } else {
        snprintf(out, (size_t)size, "%s", tr(sEntry[i].tattle, game));
    }
    if (game != 2) { /* (a page, not the game's message: its page and end marks as breaks) */
        char* p;
        while ((p = strstr(out, "<p>")) != NULL) {
            p[0] = '\n';
            memmove(p + 1, p + 3, strlen(p + 3) + 1);
        }
        if ((p = strstr(out, "<k>")) != NULL) {
            *p = '\0';
        }
    }
    return out;
}

/* --- this fight's foes: each unit type's entry ------------------------------------------------------------ */

#define KINDS 512
static short sFoeOf[KINDS]; /* entry + 1 */
static int sRaidKind = -1;   /* the raid boss's unit type, its own Tattle set */

void portTattlesPlusFoe(int kind, const char* key) {
    const int e = entryOf(key);
    if (kind >= 0 && kind < KINDS && e >= 0) {
        sFoeOf[kind] = (short)(e + 1);
    }
}

void portTattlesPlusRaid(int kind, int boss, int hp, int borrowA, int borrowB) {
    TattleEntry* t;
    const char* english = portRaidBossName(boss);
    char rules[900], text[1600];
    int r;
    if (!portTattlesPlusOn() || kind <= 0 || kind >= KINDS || (t = battleGetUnitMonosiriPtr(kind)) == NULL ||
        t->tattleBtlTag == NULL) {
        return;
    }
    for (r = 0; r < RAID_INTROS && strcmp(kRaid[r].english, english) != 0; r++) {
    }
    if (r == RAID_INTROS) {
        return;
    }
    {
        /* (each translation copied: a translation may come back in a buffer the next one reuses) */
        char tmpl[900], boss[64], moveA[96], moveB[96];
        snprintf(tmpl, sizeof(tmpl), "%s", portPgTr(kRaidFight));
        snprintf(boss, sizeof(boss), "%s", portPgTr(english));
        snprintf(moveA, sizeof(moveA), "%s", portPgTr(portRaidBorrowName(borrowA)));
        snprintf(moveB, sizeof(moveB), "%s", portPgTr(portRaidBorrowName(borrowB)));
        fillTokens(rules, (int)sizeof(rules), tmpl, boss, hp, 0, 0, moveA, moveB, 0);
    }
    snprintf(text, sizeof(text), "%s<p>%s", portPgTr(kRaid[r].intro), rules);
    portModsSetMessage(t->tattleBtlTag, portGameLayout(text, 30, 3));
    sRaidKind = kind;
    {
        char key[48];
        snprintf(key, sizeof(key), "raid %s", english);
        portTattlesPlusFoe(kind, key);
    }
    printf("[tattles+] raid Tattle: %s, %d HP, %s and %s\n", english, hp, portRaidBorrowName(borrowA),
           portRaidBorrowName(borrowB));
    fflush(stdout);
}

/* battleCheckUnitMonosiriFlag(unit), after: the raid's boss shows as tattled once its raid version was (the story
   boss on the same unit type tattled or not), or this fight */
static void checkPost(BOOL* result, BattleUnit* unit) {
    const BattleWork* wp = _battleWorkPointer;
    int kind;
    if (unit == NULL || wp == NULL || sRaidKind < 0 || (int)unit->currentKind != sRaidKind ||
        (wp->badgeEquippedFlags & BADGE_FLAG_PEEKABOO)) {
        return;
    }
    kind = sRaidKind;
    *result = (wp->tattledUnitTypeFlags[kind / 32] & (1u << (kind % 32))) != 0 ||
              (sFoeOf[kind] > 0 && keyTattled(sEntry[sFoeOf[kind] - 1].key));
}

/* battleSetUnitMonosiriFlag(kind), after: Goombella tattled a foe of ours */
static void setPost(BattleUnitType kind) {
    int e;
    if ((int)kind < 0 || (int)kind >= KINDS || sFoeOf[kind] <= 0 || !portTattlesPlusOn()) {
        return;
    }
    e = sFoeOf[kind] - 1;
    printf("[tattles+] battle: %s tattled (%s)%s\n", sEntry[e].english, sEntry[e].key,
           keyMark(sEntry[e].key) ? ", a new Tattle Log entry" : "");
    fflush(stdout);
}

/* BattleEnd, after: the raid boss's Tattle back to the game's; the foes forgotten */
static void endPost(void) {
    if (sRaidKind >= 0) {
        TattleEntry* t = battleGetUnitMonosiriPtr(sRaidKind);
        if (t != NULL && t->tattleBtlTag != NULL) {
            portModsSetMessage(t->tattleBtlTag, NULL);
        }
        sRaidKind = -1;
    }
    memset(sFoeOf, 0, sizeof(sFoeOf));
}

/* the card's text box shots: one per page of Goombella's Tattle, each once that page is all typed (a fixed 255 frames
   caught a short Tattle's balloon closing, empty: J3, remake2d_battle_on tp_battle_3_1c) */
int portMsgWaiting(int* sel, int* numSel, const char** tag); /* msgdrv.c */
static int sTpKind = -1, sTpCard, sTpPage, sTpTyped;

static int tpTyped(void) {
    int sel = 0, num = 0;
    const char* tag = NULL;
    const int w = portMsgWaiting(&sel, &num, &tag);
    return w == 1 || w == 2;
}

static void tpShot(void) {
    static const char* const kSuffix[4] = {"", "b", "c", "d"};
    char name[48];
    snprintf(name, sizeof(name), "tp_battle_%d_%d%s", sTpKind, sTpCard, kSuffix[sTpPage]);
    portShotRequestIn(name, 2);
    printf("[tattles+] card %d: text box page %d captured as %s\n", sTpKind, sTpPage + 1, name);
    fflush(stdout);
    sTpPage++;
}

void portTattlesPlusCardShown(int kind) {
    static int sCount;
    sTpKind = -1;
    if (!shotsOn() || !portTattlesPlusOn()) {
        return;
    }
    sTpKind = kind;
    sTpCard = sCount++;
    sTpPage = 0;
    sTpTyped = 0;
    portTattlesPlusCardFrame();
}

void portTattlesPlusCardFrame(void) {
    int typed;
    if (sTpKind < 0 || sTpPage >= 4) {
        return;
    }
    typed = tpTyped();
    if (typed && !sTpTyped) {
        tpShot();
    }
    sTpTyped = typed;
}

/* --- the field: Paper Cut's own rooms (party_kuribo.c's map Tattle) ---------------------------------------- */

static int placeOf(const char* m) {
    const int house = portMarioHouseInside(); /* (the game's own map: no room Tattle of its own, GitHub #78) */
    if (house >= 0) {
        return house == 0 ? PLACE_HOUSE_YARD : portTrophyShelfShown() > 0 ? PLACE_HOUSE_SHELF : PLACE_HOUSE_INSIDE;
    }
    if (m == NULL || strlen(m) < 6 || m[3] != '_' || !portModsIsHostMap(m)) {
        return -1;
    }
    if (strcmp(m, "tik_t0") == 0) {
        return PLACE_TROPHY;
    }
    if (m[6] == '\0' && isdigit((unsigned char)m[5])) {
        switch (m[4]) {
        case 'p': return PLACE_PIT1000;
        case 'g': return PLACE_ROGUE;
        case 'c': return PLACE_ROGUE_CHAPTER;
        default: break;
        }
    }
    if (m[4] == 'w' && isdigit((unsigned char)m[5]) && isdigit((unsigned char)m[6]) && m[7] == '\0') {
        return PLACE_TOWER;
    }
    return -1;
}

static const char* mapTattle(const char* tag) {
    char text[1200];
    const char* map = gp != NULL ? gp->currentMapName : NULL;
    const int p = portTattlesPlusOn() ? placeOf(map) : -1;
    (void)tag;
    if (p < 0) {
        return NULL;
    }
    fillTokens(text, (int)sizeof(text), portPgTr(kPlace[p].text), NULL, 0, 0, 0, NULL, NULL,
               p == PLACE_PIT1000 ? portPit1000Floor() : 0);
    portModsSetMessage(kPlace[p].tag, portGameLayout(text, 30, 3));
    printf("[tattles+] field: %s %s\n", map, kPlace[p].tag);
    fflush(stdout);
    if (shotsOn()) {
        char name[48];
        snprintf(name, sizeof(name), "tp_field_%s", map);
        portShotRequestIn(name, 30);
    }
    return kPlace[p].tag;
}

/* --- start-up -------------------------------------------------------------------------------------------- */

void portTattlesPlusInit(void) {
    static int sDone;
    int i;
    if (sDone) {
        return;
    }
    sDone = 1;
    for (i = 0; i < RAID_INTROS; i++) {
        char key[48];
        snprintf(key, sizeof(key), "raid %s", kRaid[i].english);
        portTattlesPlusAddEntry(key, kRaid[i].english, NULL, NULL);
        if (sEntries > 0 && strcmp(sEntry[sEntries - 1].key, key) == 0) {
            sEntry[sEntries - 1].raid = i + 1;
        }
    }
    gPortTattleMapHook = mapTattle;
    portModHostAddHook(1, kSlot_battleCheckUnitMonosiriFlag, (void*)checkPost);
    portModHostAddHook(1, kSlot_battleSetUnitMonosiriFlag, (void*)setPost);
    portModHostAddHook(1, kSlot_BattleEnd, (void*)endPost);
}
