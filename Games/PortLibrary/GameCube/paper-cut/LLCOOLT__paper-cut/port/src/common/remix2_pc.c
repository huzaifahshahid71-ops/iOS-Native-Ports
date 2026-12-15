/* Remix v2's settings, presets, notes, code and Tattle sentences (port/include/port/remix2.h). Its set is put
 * together in master_quest_pc.c (portRemix2Set), its area card drawn in port/src/aurora/remix2_aurora.c. */
#include "port/remix2.h"
#include "port/settings.h"
#include "port/labs.h"
#include "port/tr.h"
#include "battle/battle_status_effect.h"
#include "mario/mario_pouch.h"

#include <ctype.h>
#include <stdio.h>
#include <string.h>

static int* sFights;
static int* sTraits;
static int* sBosses;
static int* sNotes;
/* (declared by their own features: remix_aurora.c's, master_quest_pc.c's) */
static int* sDraft;
static int* sSeed;
static int* sOldMq;
static int* sOldMqSet;
static int* sOldEnemies;

void portRemix2Declare(void) {
    if (sFights != NULL) {
        return;
    }
    sFights = portSettingsDeclare("remix2_fights", 0, 0, 3);
    sTraits = portSettingsDeclare("remix2_traits", 0, 0, 1);
    sBosses = portSettingsDeclare("remix2_bosses", 0, 0, 2);
    sNotes = portSettingsDeclare("remix2_notes", 1, 0, 1);
    /* the parts the old modes already had (the same keys: codes, challenges and files keep them) */
    sDraft = portSettingsDeclare("remix_badge_draft", 0, 0, 1);
    sSeed = portSettingsDeclare("remix_seed", 1, 0, 99999);
    sOldEnemies = portSettingsDeclare("remix_enemies", 0, 0, 1);
    sOldMq = portSettingsDeclare("master_quest", 0, 0, 1);
    sOldMqSet = portSettingsDeclare("master_quest_set", 0, 0, 0xFFFFFF);
}

/* Remix off (its switch, lab_remix_v2: TTYD_LABS=none too): nothing of it plays or shows; the old switches it took
   over (Master Quest, the remixed enemies, the badge draft) work as before it (cov_remix_v2_lab_off_keys) */
static int remixOn(void) {
    return portLabOn("remix_v2") != 0;
}

int portRemix2Fights(void) {
    portRemix2Declare();
    if (*sFights != PORT_RX_FIGHTS_GAME && remixOn()) {
        return *sFights;
    }
    if (*sOldMq) {
        return *sOldMqSet != 0 ? PORT_RX_FIGHTS_CUSTOM : PORT_RX_FIGHTS_MASTER;
    }
    return *sOldEnemies ? PORT_RX_FIGHTS_REMIXED : PORT_RX_FIGHTS_GAME;
}

int portRemix2Traits(void) {
    portRemix2Declare();
    /* (the old Master Quest switch: the curated set's enemy lines came with its fights) */
    if (!remixOn()) {
        return 0;
    }
    return *sTraits != 0 || (*sFights == PORT_RX_FIGHTS_GAME && *sOldMq && *sOldMqSet == 0);
}

int portRemix2Bosses(void) {
    portRemix2Declare();
    return remixOn() ? *sBosses : 0;
}

int portRemix2Draft(void) {
    portRemix2Declare();
    return *sDraft;
}

int portRemix2Notes(void) {
    portRemix2Declare();
    return remixOn() ? *sNotes : 0; /* (the card and the Tattles' lines are Remix's) */
}

unsigned portRemix2Seed(void) {
    portRemix2Declare();
    return (unsigned)*sSeed;
}

int portRemix2On(void) {
    return portRemix2Fights() != PORT_RX_FIGHTS_GAME || portRemix2Traits() || portRemix2Bosses() != 0 ||
           portRemix2Draft();
}

/* --- presets ---------------------------------------------------------------------------------------- */

static const struct {
    const char* name;
    signed char fights, traits, bosses, draft;
} kPresets[PORT_RX_PRESETS] = {
    {"Off", PORT_RX_FIGHTS_GAME, 0, 0, 0},
    {"Remix", PORT_RX_FIGHTS_REMIXED, 0, 1, 1},
    {"Master Quest", PORT_RX_FIGHTS_MASTER, 1, 2, 1},
    {"Custom", -1, -1, -1, -1},
};

const char* portRemix2PresetName(int preset) {
    return preset >= 0 && preset < PORT_RX_PRESETS ? kPresets[preset].name : "";
}

/* the player's own mix, remembered (remix2_custom: fights | traits << 2 | bosses << 3 | draft << 5), so Custom
 * picked from a preset brings it back; its default, Remixed fights with the traits */
static int* sCustom;

int portRemix2Preset(void) {
    int p;
    const int f = portRemix2Fights(), t = portRemix2Traits(), b = portRemix2Bosses(), d = portRemix2Draft();
    for (p = 0; p < PORT_RX_CUSTOM; p++) {
        if (kPresets[p].fights == f && kPresets[p].traits == t && kPresets[p].bosses == b && kPresets[p].draft == d) {
            return p;
        }
    }
    if (sCustom == NULL) {
        sCustom = portSettingsDeclare("remix2_custom", PORT_RX_FIGHTS_REMIXED | 1 << 2, 0, 63);
    }
    *sCustom = f | t << 2 | b << 3 | d << 5;
    return PORT_RX_CUSTOM;
}

void portRemix2SetPreset(int preset) {
    portRemix2Declare();
    if (sCustom == NULL) {
        sCustom = portSettingsDeclare("remix2_custom", PORT_RX_FIGHTS_REMIXED | 1 << 2, 0, 63);
    }
    if (preset == PORT_RX_CUSTOM) {
        if (portRemix2Preset() != PORT_RX_CUSTOM) {
            *sFights = *sCustom & 3;
            *sTraits = *sCustom >> 2 & 1;
            *sBosses = (*sCustom >> 3 & 3) > 2 ? 2 : *sCustom >> 3 & 3;
            *sDraft = *sCustom >> 5 & 1;
            *sOldMq = 0;
            *sOldEnemies = 0;
        }
        return;
    }
    if (preset < 0 || preset > PORT_RX_CUSTOM) {
        return;
    }
    *sFights = kPresets[preset].fights;
    *sTraits = kPresets[preset].traits;
    *sBosses = kPresets[preset].bosses;
    *sDraft = kPresets[preset].draft;
    /* the old switches would count on top: off, so the preset is what plays */
    *sOldMq = 0;
    *sOldEnemies = 0;
}

/* --- the areas' notes ---------------------------------------------------------------------------------- */

/* Each area's theme for the Remixed fights: no names in it (the card puts the game's own names of its foes
 * after it, in the release's language), and the chapter it is in for the page. */
static const struct {
    const char* area;
    int chapter; /* 0 the prologue */
    const char* note;
} kAreas[] = {
    {"tik", 0, "Patrols of mixed foes, with a lookout overhead."},
    {"hei", 1, "Scouts led by the bigger foes, and rock walls that keep together."},
    {"gon", 1, "Bone squads on watch, covered from the air."},
    {"win", 2, "Puffs drifting over the plants in the mist."},
    {"mri", 2, "Invaders bring a helper along, and spiders drop in pairs."},
    {"tou", 3, "The teams fight as they were booked."},
    {"gra", 4, "A flower's song leads the Hyper foes."},
    {"jin", 4, "Ghosts haunt with beetles, and bats hang in the rafters."},
    {"muj", 5, "Swarms in the trees, and flames burning beside the plants."},
    {"dou", 5, "Cannon nests with big bombs, and fliers overhead."},
    {"eki", 6, "Poison cacti with spiked fliers, and storm clouds in threes."},
    {"bom", 7, "Ice and frost keep together in the cold."},
    {"moo", 7, "Moon rocks keep their Yux close."},
    {"aji", 7, "Squads with a scientist behind them."},
    {"las", 8, "Bones with phantom flames, and wizards with chomps."},
};
#define AREAS ((int)(sizeof(kAreas) / sizeof(kAreas[0])))

static int areaIndex(const char* area) {
    int i;
    for (i = 0; area != NULL && i < AREAS; i++) {
        if (strncmp(kAreas[i].area, area, 3) == 0) {
            return i;
        }
    }
    return -1;
}

const char* portRemix2AreaNote(const char* area) {
    const int i = areaIndex(area);
    return i >= 0 ? kAreas[i].note : NULL;
}

int portRemix2AreaChapter(const char* area) {
    const int i = areaIndex(area);
    return i >= 0 ? kAreas[i].chapter : -1;
}

int portRemix2AreaCount(void) {
    return AREAS;
}

const char* portRemix2AreaAt(int i) {
    return i >= 0 && i < AREAS ? kAreas[i].area : NULL;
}

int portRemix2AreaUnits(const char* area, short* units, int max) {
    const char* p = portRemix2RemixedText();
    int n = 0, k;
    if (area == NULL || strlen(area) < 3) {
        return 0;
    }
    while (*p != '\0') {
        const char* end = strchr(p, '\n');
        const size_t len = end != NULL ? (size_t)(end - p) : strlen(p);
        /* "fight <area> <lead> = <unit> <unit>..." */
        if (len > 10 && strncmp(p, "fight ", 6) == 0 && strncmp(p + 6, area, 3) == 0) {
            const char* u = memchr(p, '=', len);
            while (u != NULL && u < p + len) {
                char name[40];
                size_t w = 0;
                int type;
                while (u < p + len && (*u == '=' || *u == ' ')) {
                    u++;
                }
                while (u < p + len && *u != ' ' && w + 1 < sizeof(name)) {
                    name[w++] = *u++;
                }
                name[w] = '\0';
                if (w == 0) {
                    break;
                }
                type = portMasterQuestUnitByName(name);
                for (k = 0; k < n && units[k] != type; k++) {
                }
                if (type != 0 && k == n && n < max) {
                    units[n++] = (short)type;
                }
            }
        }
        p += len + (end != NULL ? 1 : 0);
    }
    return n;
}

/* --- the code and the seed check ------------------------------------------------------------------------ */

static const char kDigits[] = "0123456789ABCDEFGHIJKLMNOPQRSTUVWXYZ";

static unsigned packed(void) {
    return (unsigned)portRemix2Fights() | (unsigned)portRemix2Traits() << 2 | (unsigned)portRemix2Bosses() << 3 |
           (unsigned)portRemix2Draft() << 5 | (unsigned)portRemix2Notes() << 6 | (portRemix2Seed() & 0x1FFFF) << 7;
}

void portRemix2Code(char* out, int size) {
    char digits[8];
    unsigned v = packed(), sum = 0;
    int n = 0, i, at;
    do {
        digits[n++] = kDigits[v % 36];
        sum += v % 36;
        v /= 36;
    } while (v != 0 && n < 7);
    at = snprintf(out, (size_t)size, "RX1-");
    for (i = n - 1; i >= 0 && at < size - 2; i--) {
        out[at++] = digits[i];
    }
    out[at++] = kDigits[sum % 36]; /* a check digit: a mistyped code isn't someone else's */
    out[at] = '\0';
}

int portRemix2ApplyCode(const char* code) {
    unsigned v = 0, sum = 0;
    const char* p;
    const char* end;
    char check;
    int n = 0;
    while (code != NULL && isspace((unsigned char)*code)) {
        code++;
    }
    if (code == NULL || (strncmp(code, "RX1-", 4) != 0 && strncmp(code, "rx1-", 4) != 0)) {
        return 0;
    }
    p = code + 4;
    end = p;
    while (isalnum((unsigned char)*end)) {
        end++;
    }
    if (end - p < 2 || end - p > 7) {
        return 0;
    }
    check = (char)toupper((unsigned char)end[-1]);
    for (; p < end - 1; p++) {
        const char* d = strchr(kDigits, toupper((unsigned char)*p));
        v = v * 36 + (unsigned)(d - kDigits);
        n++;
    }
    {
        unsigned w = v;
        do {
            sum += w % 36;
            w /= 36;
        } while (w != 0);
    }
    if (kDigits[sum % 36] != check || (v & 3) > 3 || ((v >> 3) & 3) > 2 || (v >> 7) > 99999) {
        return 0;
    }
    portRemix2Declare();
    *sFights = (int)(v & 3);
    *sTraits = (int)(v >> 2 & 1);
    *sBosses = (int)(v >> 3 & 3);
    *sDraft = (int)(v >> 5 & 1);
    *sNotes = (int)(v >> 6 & 1);
    *sSeed = (int)(v >> 7);
    *sOldMq = 0;
    *sOldEnemies = 0;
    (void)n;
    return 1;
}

void portRemix2Check(int items[4]) {
    static const int kItems[16] = {
        ITEM_MUSHROOM,    ITEM_SUPER_SHROOM, ITEM_ULTRA_SHROOM, ITEM_HONEY_SYRUP, ITEM_MAPLE_SYRUP, ITEM_FIRE_FLOWER,
        ITEM_ICE_STORM,   ITEM_THUNDER_RAGE, ITEM_BOOS_SHEET,   ITEM_VOLT_SHROOM, ITEM_POW_BLOCK,   ITEM_DIZZY_DIAL,
        ITEM_SLOW_SHROOM, ITEM_STAR_PIECE,   ITEM_SHINE_SPRITE, ITEM_COIN,
    };
    unsigned h = 2166136261u, v = packed();
    int i;
    for (i = 0; i < 4; i++) {
        h = (h ^ ((v >> (8 * i)) & 0xFF)) * 16777619u;
    }
    h ^= h >> 13;
    for (i = 0; i < 4; i++) {
        items[i] = kItems[(h >> (4 * i)) & 15];
    }
}

/* --- the Tattle's sentences --------------------------------------------------------------------------------- */

static int add(char* out, int at, int size, const char* text) {
    const int n = snprintf(out + at, (size_t)(size - at), "%s%s", at > 0 ? " " : "", text);
    return n < 0 || at + n >= size ? at : at + n;
}

/* a sentence with a number, its translation's form (the game's font: port/include/port/tr.h) */
static const char* num(const char* english, int value) {
    static char sNum[200];
    snprintf(sNum, sizeof(sNum), portTrMessage(english), value);
    return sNum;
}

static const char* hitSentence(int type) {
    switch (type) {
        case STATUS_SLEEP: return "Remix: its attacks can put you to sleep.";
        case STATUS_STOP: return "Remix: its attacks can stop you in place.";
        case STATUS_DIZZY: return "Remix: its attacks can make you dizzy.";
        case STATUS_POISON: return "Remix: its attacks can poison you.";
        case STATUS_CONFUSE: return "Remix: its attacks can confuse you.";
        case STATUS_BURN: return "Remix: its attacks can burn you.";
        case STATUS_FREEZE: return "Remix: its attacks can freeze you.";
        case STATUS_TINY: return "Remix: its attacks can shrink you.";
        case STATUS_ATTACK_DOWN: return "Remix: its attacks can lower your Attack.";
        case STATUS_DEFENSE_DOWN: return "Remix: its attacks can lower your Defense.";
        case STATUS_SLOW: return "Remix: its attacks can slow you down.";
        default: return NULL;
    }
}

static const char* startSentence(int type) {
    switch (type) {
        case STATUS_DEFENSE_UP: return "Remix: it starts the fight with its Defense up.";
        case STATUS_ATTACK_UP: return "Remix: it starts the fight with its Attack up.";
        case STATUS_CHARGE: return "Remix: it starts the fight charged up.";
        case STATUS_INVISIBLE: return "Remix: it starts the fight invisible.";
        case STATUS_DODGY: return "Remix: it starts the fight dodgy, so it may dodge your attacks.";
        case STATUS_FAST: return "Remix: it starts the fight fast, with two moves a turn.";
        default: return "Remix: it starts the fight with a boost.";
    }
}

const char* portRemix2TattleText(const PortMqEnemy* e) {
    static char sOut[640];
    int at = 0, k;
    sOut[0] = '\0';
    if (e == NULL || !remixOn()) {
        return sOut;
    }
    if (e->hpAdd > 0 && e->hpPercent == 100) {
        at = add(sOut, at, (int)sizeof(sOut), num("Remix: it has %d more HP.", e->hpAdd));
    } else if (e->hpAdd > 0 || e->hpPercent > 100) {
        at = add(sOut, at, (int)sizeof(sOut), portTrMessage("Remix: it has more HP."));
    }
    if (e->atkAdd > 0) {
        at = add(sOut, at, (int)sizeof(sOut), num("Remix: its attacks do %d more damage.", e->atkAdd));
    }
    for (k = 0; k < 2; k++) {
        const char* s = e->hit[k].type >= 0 ? hitSentence(e->hit[k].type) : NULL;
        if (s != NULL) {
            at = add(sOut, at, (int)sizeof(sOut), portTrMessage(s));
        }
    }
    for (k = 0; k < 2; k++) {
        if (e->start[k].type >= 0) {
            at = add(sOut, at, (int)sizeof(sOut), portTrMessage(startSentence(e->start[k].type)));
        }
    }
    if (e->pierce) {
        at = add(sOut, at, (int)sizeof(sOut), portTrMessage("Remix: its attacks pierce Defense."));
    }
    if (e->element >= 0) {
        at = add(sOut, at, (int)sizeof(sOut), portTrMessage("Remix: its attacks carry an element."));
    }
    return sOut;
}
