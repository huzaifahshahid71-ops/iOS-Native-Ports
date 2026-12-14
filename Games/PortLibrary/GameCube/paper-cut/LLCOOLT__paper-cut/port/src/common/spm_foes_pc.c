/* Super Paper Mario's enemies in the modes (port/include/port/spm_foes.h, docs/YOUR_GAMES.md): the table of who stands
 * for whom, each one's variant (its name and Tippi's Tattle read from the player's own linked disc, at the moment the
 * fight is set up), and the drawing: the Thousand-Year Door unit's own pose keeps running exactly as before (every
 * wait a script makes on it is answered), and beside it a stand-in pose of the disc's model plays the animation the
 * unit plays, matched by its letter (the models of both games share them: S stand, W walk, R run, A attack, D hurt,
 * K knocked out, J jump, T talk ...). Unlike Sticker Star's looks, a Super Paper Mario enemy is never drawn as its
 * host: an animation the model has no match for plays the closest it has, standing last. Nothing of the disc is
 * copied or kept: the models are made in memory by portSpmModelInstall, the names and texts read at run time; the
 * table holds file and text names only. */
#include "port/bg_write.h" // (portLogFlushSoon: the log macros)
#include "port/spm_foes.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "battle/battle.h"
#include "battle/battle_monosiri.h"
#include "battle/battle_unit.h"
#include "driver/animdrv.h"
#include "driver/msgdrv.h"
#include "mario/mariost.h"
#include "port/anim_pc.h"
#include "port/costume.h"
#include "port/file_pc.h"
#include "port/enemy_variant.h"
#include "port/replay.h"
#include "port/settings.h"
#include "port/spm.h"
#include "port/statesync.h"

/* One Super Paper Mario enemy and the Thousand-Year Door enemy it fights as. */
typedef struct Foe {
    const char* english; /* its name (the log, tests, and the name when the disc's text has none) */
    int host;            /* BattleUnitType it fights as: its moves, HP and turns */
    const char* file;    /* the model under the disc's a/ */
    const char* prefix;  /* its animations' prefix there ("kuribo": kuribo_W_1; "" none: S_1) */
    int ename;           /* its name's and Tattle's number in the disc's text (ename_NNN, anna_ehelp_NNN) */
    int cousin;          /* 1: the same enemy in both games; 0: Super Paper Mario's own, on a host that suits it */
    int attack;          /* the host's attack, for the Tattle when its own text doesn't say (TTYD's numbers) */
    /* Paper Cut's twist for one of its own: added to each hit, taken off each hit on it, a status its hits give */
    int atkAdd, defAdd, move;
} Foe;

/* The cousins first, then Super Paper Mario's own. An enemy it has but whose body TTYD builds of parts no single
 * model can follow (the Pokey's segments) or that is a boss is not here. */
static const Foe kFoes[] = {
    /* cousins */
    {"Goomba", UNIT_GOOMBA, "e_kuribo", "kuribo", 0, 1, 1},
    {"Paragoomba", UNIT_PARAGOOMBA, "e_kuribo", "pata_kuribo", 3, 1, 1},
    {"Spiked Goomba", UNIT_SPIKY_GOOMBA, "e_kuribo", "toge_kuribo", 1, 1, 2},
    {"Headbonk Goomba", UNIT_HYPER_GOOMBA, "e_z_kuribo", "z_kuribo", 5, 1, 1},
    {"Gloomba", UNIT_GLOOMBA, "e_kuribo_y", "kuribo", 4, 1, 3},
    {"Koopa Troopa", UNIT_KOOPA_TROOPA, "e_nokoteki", "NKT", 8, 1, 2},
    {"Paratroopa", UNIT_PARATROOPA, "e_nokoteki", "PTP", 16, 1, 2},
    {"Koopatrol", UNIT_KOOPATROL, "e_togenoko", "", 12, 1, 4},
    {"Buzzy Beetle", UNIT_BUZZY_BEETLE, "e_met", "MET", 22, 1, 2},
    {"Spike Top", UNIT_SPIKE_TOP, "e_met", "TMT", 24, 1, 2},
    {"Parabuzzy", UNIT_PARABUZZY, "e_met", "PMT", 28, 1, 3},
    {"Spiky Parabuzzy", UNIT_SPIKY_PARABUZZY, "e_met", "PTM", 29, 1, 3},
    {"Spiny", UNIT_SPINY, "e_togezo", "TGZ", 31, 1, 3},
    {"Lakitu", UNIT_LAKITU, "e_jugemu", "JGM", 34, 1, 2},
    {"Dull Bones", UNIT_DULL_BONES, "e_karon_g", "KRN", 36, 1, 2},
    {"Dry Bones", UNIT_DRY_BONES, "e_karon", "KRN", 38, 1, 5},
    {"Hammer Bro", UNIT_HAMMER_BRO, "e_burosu_h", "BRO", 40, 1, 4},
    {"Boomerang Bro", UNIT_BOOMERANG_BRO, "e_burosu_b", "BRO", 42, 1, 4},
    {"Fire Bro", UNIT_FIRE_BRO, "e_burosu_f", "BRO", 44, 1, 3},
    {"Magikoopa", UNIT_MAGIKOOPA, "e_kamek", "KMK", 52, 1, 4},
    {"Magikoopa", UNIT_MAGIKOOPA_CLONE, "e_kamek", "KMK", 52, 1, 4},
    {"Piranha Plant", UNIT_PIRANHA_PLANT, "e_pakflwr", "PKF", 71, 1, 9},
    {"Frost Piranha", UNIT_FROST_PIRANHA, "e_pakflwr_i", "PKF", 76, 1, 5},
    {"Bullet Bill", UNIT_BULLET_BILL, "e_kilr", "KIL", 135, 1, 4},
    {"Bill Blaster", UNIT_BILL_BLASTER, "e_killtai", "KTA", 136, 1, 1},
    {"Boo", UNIT_BOO, "e_teresa", "", 115, 1, 3},
    {"Dark Boo", UNIT_DARK_BOO, "e_teresa_p", "", 116, 1, 5},
    {"Atomic Boo", UNIT_ATOMIC_BOO, "e_atmic_trs", "", 406, 1, 4},
    {"Fuzzy", UNIT_FUZZY, "e_chorobon", "CBN", 85, 1, 1},
    {"Pink Fuzzy", UNIT_FLOWER_FUZZY, "e_chorobon_f", "CBN", 86, 1, 3},
    {"Bald Cleft", UNIT_BALD_CLEFT, "e_sinnosuke", "SIS", 128, 1, 3},
    {"Moon Cleft", UNIT_MOON_CLEFT, "e_sinemon", "SIN", 129, 1, 5},
    {"Swooper", UNIT_SWOOPER, "e_basabasa", "", 95, 1, 3},
    {"Ruff Puff", UNIT_RUFF_PUFF, "e_kmoon", "", 103, 1, 4},
    {"Spania", UNIT_SPANIA, "e_hannya", "", 108, 1, 3},
    {"Crazee Dayzee", UNIT_CRAZEE_DAYZEE, "e_pansy", "pansy", 79, 1, 2},
    {"Amazy Dayzee", UNIT_AMAZY_DAYZEE, "e_pansy_k", "pansy_k", 81, 1, 20},
    {"Lava Bubble", UNIT_LAVA_BUBBLE, "e_bubble", "", 119, 1, 4},
    {"Chain Chomp", UNIT_CHAIN_CHOMP, "e_wanwan", "WAN", 120, 1, 6},
    {"Red Chomp", UNIT_RED_CHOMP, "e_wanwan_r", "WAN", 121, 1, 5},
    /* Super Paper Mario's own: on the host whose moves suit it, with a twist of its own */
    {"Squiglet", UNIT_GOOMBA, "e_octa2", "", 139, 0, 1},
    {"Squig", UNIT_HYPER_GOOMBA, "e_octar", "", 140, 0, 1, 0, 1, PORT_VARIANT_MOVE_NONE},
    {"Squog", UNIT_GLOOMBA, "e_octa3", "", 142, 0, 3, 0, 1, PORT_VARIANT_MOVE_NONE},
    {"Sproing-Oing", UNIT_PARAGOOMBA, "e_tekti", "", 146, 0, 1, 0, 0, PORT_VARIANT_MOVE_DIZZY},
    {"Boing-Oing", UNIT_HYPER_PARAGOOMBA, "e_tekt2", "", 148, 0, 1, 1, 0, PORT_VARIANT_MOVE_DIZZY},
    {"Cherbil", UNIT_DARK_PUFF, "e_cheririn", "", 409, 0, 2, 0, 0, PORT_VARIANT_MOVE_SLEEP},
    {"Poison Cherbil", UNIT_POISON_PUFF, "e_cheririn_g", "", 411, 0, 4},
    {"Ice Cherbil", UNIT_ICE_PUFF, "e_cheririn_b", "", 410, 0, 4},
    {"Growmeba", UNIT_GREEN_FUZZY, "e_gii", "", 169, 0, 3},
    {"Tileoid G", UNIT_BRISTLE, "e_ntile", "", 172, 0, 1},
    {"Tileoid R", UNIT_DARK_BRISTLE, "e_ntl_r", "", 174, 0, 8},
    {"Ninjoe", UNIT_X_NAUT, "e_ninja", "", 209, 0, 3, 0, 0, PORT_VARIANT_MOVE_DIZZY},
    {"Ninjohn", UNIT_ELITE_X_NAUT, "e_nin_g", "", 212, 0, 5, 0, 0, PORT_VARIANT_MOVE_DIZZY},
    {"Skellobit", UNIT_RED_BONES, "e_tesita_a1", "", 221, 0, 3, 1, 0, PORT_VARIANT_MOVE_NONE},
    {"Spiky Skellobit", UNIT_DARK_BONES, "e_tesita_a2", "", 222, 0, 5, 1, 0, PORT_VARIANT_MOVE_NONE},
    {"Koopa Striker", UNIT_KP_KOOPA, "e_k_shooter", "", 64, 0, 2, 1, 0, PORT_VARIANT_MOVE_NONE},
    {"Choppa", UNIT_PARATROOPA, "e_lepat", "", 195, 0, 2},
    {"Jellien", UNIT_SWOOPER, "e_u_kurage", "", 179, 0, 3, 0, 0, PORT_VARIANT_MOVE_ELECTRIC},
};
#define FOES ((int)(sizeof(kFoes) / sizeof(kFoes[0])))

#define LOG(...) (printf("[spm-foes] " __VA_ARGS__), putchar('\n'), portLogFlushSoon())

static int* sOn;

static int settingOn(void) {
    if (sOn == NULL) {
        sOn = portSettingsDeclare("spm_foes", 1, 0, 1); /* (spm_foes.cpp's row) */
    }
    return sOn != NULL && *sOn != 0;
}

int portSpmFoesOn(void) {
    return settingOn() && portSpmLinked() && !portReplayActive() && !portStateSyncOn();
}

int portSpmFoeCount(void) {
    return FOES;
}

const char* portSpmFoeEnglish(int i) {
    return i >= 0 && i < FOES ? kFoes[i].english : "";
}

int portSpmFoeHost(int i) {
    return i >= 0 && i < FOES ? kFoes[i].host : 0;
}

int portSpmFoeCousin(int i) {
    return i >= 0 && i < FOES ? kFoes[i].cousin : 0;
}

int portSpmFoesPick(unsigned r) {
    const char* all = getenv("TTYD_SPM_FOES_ALL"); /* (tests: every fight) */
    if (all != NULL && all[0] == '1') {
        return 1;
    }
    return ((r >> 7) & 1u) == 0;
}

int portSpmFoeFor(int kind, unsigned pick) {
    const char* own = getenv("TTYD_SPM_FOES_OWN"); /* (tests: 1 Super Paper Mario's own first, 0 the cousin) */
    int i, n = 0, cousin = -1, mine = -1;
    for (i = 0; i < FOES; i++) {
        if (kFoes[i].host == kind) {
            n++;
            if (kFoes[i].cousin && cousin < 0) {
                cousin = i;
            } else if (!kFoes[i].cousin && mine < 0) {
                mine = i;
            }
        }
    }
    if (n == 0) {
        return -1;
    }
    if (own != NULL && own[0] == '1' && mine >= 0) {
        return mine;
    }
    if (own != NULL && own[0] == '0' && cousin >= 0) {
        return cousin;
    }
    pick %= (unsigned)n;
    for (i = 0; i < FOES; i++) {
        if (kFoes[i].host == kind && pick-- == 0) {
            return i;
        }
    }
    return -1;
}

/* --- the texts --- */

/* the disc's text in the game's language (Japanese only from a Japanese disc: the game's font), NULL none */
static const char* discText(const char* key) {
    const int lang = gp != NULL ? gp->language : 1;
    const int jp = strcmp(portSpmRegion(), "Japan") == 0;
    if (lang == 0 && !jp) {
        return NULL; /* (the Japanese release's font has no room for another game's English: ours) */
    }
    return portSpmText(key, jp ? 0 : lang);
}

/* the first number after label in text (before its sentence ends), or -1 */
static int numberAfter(const char* text, const char* label) {
    const char* p = text != NULL ? strstr(text, label) : NULL;
    int n = 0;
    if (p == NULL) {
        return -1;
    }
    p += strlen(label);
    while (*p != '\0' && (*p < '0' || *p > '9') && n++ < 24) {
        if (*p == '.' || *p == '<') {
            return -1;
        }
        p++;
    }
    return *p >= '0' && *p <= '9' ? atoi(p) : -1;
}

/* Tippi's Tattle from the disc made a variant's (plain text: its pages as blank lines, its lines run together, laid
 * out again by the battle as the game's Tattles are), the %d's filled: hp, then atk. 0 when it can't be. */
static int tattleOf(const char* src, int hp, int atk, char* out, size_t size) {
    size_t o = 0;
    int nums = 0;
    const char* p = src;
    while (*p == ' ' || *p == '\n') {
        p++;
    }
    while (*p != '\0' && o + 12 < size) {
        if (*p == '<') {
            const char* e = strchr(p, '>');
            if (e == NULL) {
                break;
            }
            if (!strncmp(p, "<p>", 3) && o > 0) {
                while (o > 0 && (out[o - 1] == ' ' || out[o - 1] == '\n')) {
                    o--;
                }
                out[o++] = '\n';
                out[o++] = '\n';
            }
            p = e + 1;
            continue;
        }
        if (p[0] == '%' && p[1] == 'd') {
            const int v = nums == 0 ? hp : atk;
            if (v < 0) {
                return 0;
            }
            o += (size_t)snprintf(out + o, size - o, "%d", v);
            nums++;
            p += 2;
            continue;
        }
        if (*p == '\n' || *p == '\r') {
            if (o > 0 && out[o - 1] != ' ' && out[o - 1] != '\n') {
                out[o++] = ' ';
            }
            p++;
            continue;
        }
        if ((unsigned char)*p < 0x20) {
            p++;
            continue;
        }
        out[o++] = *p++;
    }
    if (*p != '\0') {
        /* (too long for a variant's Tattle: cut at the last whole page) */
        size_t k = o;
        while (k > 1 && !(out[k - 1] == '\n' && out[k - 2] == '\n')) {
            k--;
        }
        if (k <= 2) {
            return 0;
        }
        o = k - 2;
    }
    while (o > 0 && (out[o - 1] == ' ' || out[o - 1] == '\n')) {
        o--;
    }
    out[o] = '\0';
    return o > 8;
}

/* a name of plain letters the game's font shows (a Japanese disc's: as it is), else NULL */
static const char* plainName(const char* v, int jp) {
    size_t k;
    if (v == NULL || v[0] == '\0') {
        return NULL;
    }
    for (k = 0; v[k] != '\0'; k++) {
        if ((!jp && (unsigned char)v[k] >= 0x80) || (unsigned char)v[k] < 0x20 || v[k] == '<' || k + 1 >= PORT_VARIANT_NAME_MAX) {
            return NULL;
        }
    }
    return v;
}

const char* portSpmFoeName(int i, char* out, int size) {
    char key[32];
    const char* name;
    if (out == NULL || size <= 0) {
        return "";
    }
    if (i < 0 || i >= FOES) {
        out[0] = '\0';
        return out;
    }
    snprintf(key, sizeof(key), "ename_%03d", kFoes[i].ename);
    name = portSpmLinked() ? plainName(discText(key), strcmp(portSpmRegion(), "Japan") == 0) : NULL;
    snprintf(out, (size_t)size, "%s", name != NULL ? name : kFoes[i].english);
    return out;
}

const char* portSpmFoeTattle(int i, int hp, int atk, char* out, int size) {
    char key[32];
    const char* src;
    if (out == NULL || size <= 0) {
        return "";
    }
    out[0] = '\0';
    if (i < 0 || i >= FOES || !portSpmLinked()) {
        return out;
    }
    snprintf(key, sizeof(key), "anna_ehelp_%03d", kFoes[i].ename);
    src = discText(key);
    if (src == NULL || !tattleOf(src, hp, atk, out, (size_t)size)) {
        out[0] = '\0';
    }
    return out;
}

void portSpmFoeTwist(int i, int* atkAdd, int* defAdd) {
    *atkAdd = i >= 0 && i < FOES ? kFoes[i].atkAdd : 0;
    *defAdd = i >= 0 && i < FOES ? kFoes[i].defAdd : 0;
}

int portSpmFoeOfCard(int card) {
    const int i = card - PORT_CARDS_SPM;
    int k;
    if (i < 0 || i >= FOES) {
        return -1;
    }
    for (k = 0; k < i; k++) {
        if (!strcmp(kFoes[k].english, kFoes[i].english)) {
            return -1; /* (one card a name: the Magikoopa's clone is the Magikoopa's) */
        }
    }
    return i;
}

/* --- met in battle: <user>/spm_foes_seen.txt, an English name a line --- */

static unsigned char sSeen[FOES > 0 ? FOES : 1];
static int sSeenRead;

static void seenPath(char* out, size_t size) {
    snprintf(out, size, "%s/spm_foes_seen.txt", portSettingsUserPath());
}

static void seenRead(void) {
    char path[1100], line[96];
    FILE* f;
    int i;
    if (sSeenRead) {
        return;
    }
    sSeenRead = 1;
    seenPath(path, sizeof(path));
    if ((f = portFopen(path, "rb")) == NULL) {
        return;
    }
    while (fgets(line, sizeof(line), f) != NULL) {
        line[strcspn(line, "\r\n")] = '\0';
        for (i = 0; i < FOES; i++) {
            if (!strcmp(kFoes[i].english, line)) {
                sSeen[i] = 1;
            }
        }
    }
    fclose(f);
}

int portSpmFoeSeen(int i) {
    int k;
    seenRead();
    if (i < 0 || i >= FOES) {
        return 0;
    }
    for (k = 0; k < FOES; k++) {
        if (sSeen[k] && !strcmp(kFoes[k].english, kFoes[i].english)) {
            return 1;
        }
    }
    return 0;
}

static void seenMark(int i) {
    char path[1100];
    FILE* f;
    seenRead();
    if (i < 0 || i >= FOES || sSeen[i] || portReplayActive()) {
        return;
    }
    sSeen[i] = 1;
    seenPath(path, sizeof(path));
    if ((f = portFopen(path, "ab")) != NULL) {
        fprintf(f, "%s\n", kFoes[i].english);
        fclose(f);
    }
    LOG("%s met: its card is the player's now", kFoes[i].english);
}

int portSpmFoeVariant(int i, int kind, int hp, PortEnemyVariant* out) {
    const Foe* f;
    const TattleEntry* te;
    const char* own;
    int atk = -1;
    if (i < 0 || i >= FOES || out == NULL || !portSpmLinked()) {
        return 0;
    }
    f = &kFoes[i];
    portEnemyVariantInit(out, kind);
    out->spm = i + 1;
    out->attack = f->atkAdd;
    out->defense = f->defAdd;
    out->move = f->move;
    portSpmFoeName(i, out->name, (int)sizeof(out->name));
    /* its numbers: the host's, as its own Tattle in the game says them (English), else the table's */
    te = battleGetUnitMonosiriPtr(kind);
    own = te != NULL && te->tattleBtlTag != NULL ? msgSearch(te->tattleBtlTag) : NULL;
    if (own != NULL && strstr(own, "Max HP") != NULL) {
        const int h = numberAfter(own, "Max HP");
        atk = numberAfter(own, "Attack");
        hp = hp > 0 ? hp : h;
    }
    atk = (atk >= 0 ? atk : f->attack) + f->atkAdd;
    /* (none, or not one we can make honest: the host's own stays) */
    portSpmFoeTattle(i, hp, atk, out->tattle, (int)sizeof(out->tattle));
    return 1;
}

/* --- the models --- */

#define ANIMS_MAX 128
#define NAME_LEN 48

typedef struct Model {
    char file[32];
    char as[48];   /* the name the game loads it by (animPoseEntry's) */
    int state;     /* 0 not tried, 1 made, -1 failed (never tried again this run) */
    int animCount;
    char (*anims)[NAME_LEN];
    float tall, wide;
} Model;

#define MODELS 64
static Model sModels[MODELS];

static Model* modelOf(const char* file, int make) {
    int i;
    for (i = 0; i < MODELS && sModels[i].file[0] != '\0'; i++) {
        if (!strcmp(sModels[i].file, file)) {
            return &sModels[i];
        }
    }
    if (i == MODELS || !make) {
        return NULL;
    }
    snprintf(sModels[i].file, sizeof(sModels[i].file), "%s", file);
    return &sModels[i];
}

/* made on first use (main thread, never while drawing: install 0 only asks), once a run */
static const Model* modelMade(const Foe* f, int install) {
    Model* m = modelOf(f->file, install);
    if (m == NULL || m->state < 0) {
        return NULL;
    }
    if (m->state == 0) {
        float bbox[6];
        char why[128] = "";
        int n;
        if (!install) {
            return NULL;
        }
        m->state = -1;
        m->anims = (char (*)[NAME_LEN])calloc(ANIMS_MAX, NAME_LEN);
        n = m->anims != NULL ? portSpmModelAnims(f->file, &m->anims[0][0], ANIMS_MAX, NAME_LEN, bbox) : -1;
        if (n <= 0) {
            LOG("%s: no model or no animations on the linked disc", f->file);
            free(m->anims);
            m->anims = NULL;
            return NULL;
        }
        if (!portSpmModelInstall(f->file, m->as, sizeof(m->as), why, sizeof(why))) {
            LOG("%s: not made: %s", f->file, why);
            free(m->anims);
            m->anims = NULL;
            return NULL;
        }
        m->animCount = n;
        m->tall = bbox[4] - bbox[1];
        m->wide = bbox[3] - bbox[0];
        m->state = 1;
        LOG("%s made as %s (%d animations, %.1f tall)", f->file, m->as, n, m->tall);
    }
    return m->state > 0 ? m : NULL;
}

/* --- the animations --- */

/* "KUR_W_1" -> letter 'W', rest "1"; "S_1" -> 'S', "1"; 0 if the name isn't of that shape */
static int splitName(const char* name, char* letter, const char** rest) {
    const char* p;
    if (name == NULL) {
        return 0;
    }
    if (name[0] >= 'A' && name[0] <= 'Z' && name[1] == '_' && name[2] >= '0' && name[2] <= '9') {
        *letter = name[0];
        *rest = name + 2;
        return 1;
    }
    for (p = name; *p != '\0'; p++) {
        if (p[0] == '_' && p[1] >= 'A' && p[1] <= 'Z' && p[2] == '_' && p[3] >= '0' && p[3] <= '9') {
            *letter = p[1];
            *rest = p + 3;
            return 1;
        }
    }
    return 0;
}

/* the letters tried for a Thousand-Year Door one, in order; standing is always the last resort */
static const char* lettersFor(char l) {
    switch (l) {
        case 'S': return "SZ";
        case 'N': return "NS";
        case 'W': return "WRJ";
        case 'R': return "RWJ";
        case 'J': return "JRW";
        case 'A': return "AJRW";
        case 'T': return "TNS";
        case 'D': return "DQ";
        case 'K': return "KDQ";
        case 'I': return "IXD";
        case 'X': return "XDQ";
        case 'Y': return "YNQ";
        case 'Q': return "QY";
        case 'Z': return "ZS";
        case 'H': return "HWJ";
        case 'O': return "OAJ";
        default: return NULL;
    }
}

static int eqNoCase(const char* a, const char* b) {
    for (; *a != '\0' && *b != '\0'; a++, b++) {
        if ((*a | 0x20) != (*b | 0x20)) {
            return 0;
        }
    }
    return *a == *b;
}

static int startsNoCase(const char* a, const char* prefix) {
    for (; *prefix != '\0'; a++, prefix++) {
        if (*a == '\0' || (*a | 0x20) != (*prefix | 0x20)) {
            return 0;
        }
    }
    return 1;
}

/* the model's prefix + letter + rest: the same number, its digits alone, number 1, else the first of that letter */
static const char* findAnim(const Model* m, const char* prefix, char letter, const char* rest) {
    char want[72], digits[16];
    size_t n = 0;
    int i, t, first = -1;
    const char* tries[3];
    while (rest[n] >= '0' && rest[n] <= '9' && n < sizeof(digits) - 1) {
        digits[n] = rest[n];
        n++;
    }
    digits[n] = '\0';
    tries[0] = rest;
    tries[1] = digits;
    tries[2] = "1";
    for (t = 0; t < 3; t++) {
        snprintf(want, sizeof(want), "%s%s%c_%s", prefix, prefix[0] != '\0' ? "_" : "", letter, tries[t]);
        for (i = 0; i < m->animCount; i++) {
            if (eqNoCase(m->anims[i], want)) {
                return m->anims[i];
            }
        }
    }
    snprintf(want, sizeof(want), "%s%s%c_", prefix, prefix[0] != '\0' ? "_" : "", letter);
    for (i = 0; i < m->animCount; i++) {
        if (startsNoCase(m->anims[i], want) && (first < 0 || strcmp(m->anims[i], m->anims[first]) < 0)) {
            first = i;
        }
    }
    return first >= 0 ? m->anims[first] : NULL;
}

/* the disc's animation the host's ttydAnim is drawn as: never none (standing, else the first of its own) */
static const char* mapAnim(const Foe* f, const Model* m, const char* ttydAnim) {
    char letter = 'S';
    const char* rest = "1";
    const char* order;
    const char* a;
    int i;
    if (!splitName(ttydAnim, &letter, &rest)) {
        letter = 'S';
        rest = "1";
    }
    order = lettersFor(letter);
    if (order == NULL && (a = findAnim(m, f->prefix, letter, rest)) != NULL) {
        return a;
    }
    for (; order != NULL && *order != '\0'; order++) {
        if ((a = findAnim(m, f->prefix, *order, rest)) != NULL) {
            return a;
        }
    }
    if ((a = findAnim(m, f->prefix, 'S', "1")) != NULL) {
        return a;
    }
    for (i = 0; i < m->animCount; i++) {
        if (f->prefix[0] == '\0' || startsNoCase(m->anims[i], f->prefix)) {
            return m->anims[i];
        }
    }
    return m->animCount > 0 ? m->anims[0] : NULL;
}

/* --- which poses are whose --- */

/* the Super Paper Mario enemy a battle unit's body pose is (its table index), -1 none */
static int foeOfBattlePose(int poseId) {
    BattleWork* wp = _battleWorkPointer;
    int i;
    if (wp == NULL || gp == NULL || !gp->inBattle) {
        return -1;
    }
    for (i = 0; i < BATTLE_UNIT_MAX; i++) {
        const BattleUnit* unit = BattleGetUnitPtr(wp, i);
        const PortEnemyVariant* v;
        if (unit == NULL || unit->alliance != 1 || unit->parts == NULL || (v = portEnemyVariantOf(unit)) == NULL ||
            v->spm <= 0 || v->spm > FOES) {
            continue;
        }
        /* (its body: the first part; a part it holds, a hammer or a shell, is the game's own) */
        if (unit->parts->poseId >= 0 && unit->parts->poseId == poseId) {
            return v->spm - 1;
        }
    }
    return -1;
}

/* the card players' poses (portSpmFoesPoseAs), told each frame they stand */
#define POSE_AS 16
static struct {
    int pose1;
    int foe;
    unsigned told;
} sPoseAs[POSE_AS];

static unsigned frameNow(void) {
    return gp != NULL ? gp->retraceCount : 0;
}

static void poseAsSet(int poseId, int i) {
    int k, freeAt = -1;
    for (k = 0; k < POSE_AS; k++) {
        if (sPoseAs[k].pose1 == poseId + 1) {
            if (i < 0 || i >= FOES) {
                sPoseAs[k].pose1 = 0;
            } else {
                sPoseAs[k].foe = i;
                sPoseAs[k].told = frameNow();
            }
            return;
        }
        if (freeAt < 0 && (sPoseAs[k].pose1 == 0 || frameNow() - sPoseAs[k].told > 2)) {
            freeAt = k;
        }
    }
    if (poseId >= 0 && i >= 0 && i < FOES && freeAt >= 0) {
        sPoseAs[freeAt].pose1 = poseId + 1;
        sPoseAs[freeAt].foe = i;
        sPoseAs[freeAt].told = frameNow();
    }
}

static int foeOfPoseAs(int poseId) {
    int k;
    for (k = 0; k < POSE_AS; k++) {
        if (sPoseAs[k].pose1 == poseId + 1 && frameNow() - sPoseAs[k].told <= 2) {
            return sPoseAs[k].foe;
        }
    }
    return -1;
}

static int foeOfPose(int poseId) {
    const int f = foeOfPoseAs(poseId);
    return f >= 0 ? f : foeOfBattlePose(poseId);
}

/* --- the stand-ins --- */

#define SLOTS 24
typedef struct Slot {
    int source; /* the host's pose + 1 (0: free) */
    int twin;   /* its stand-in's pose + 1 (0: none) */
    int type;   /* the source's pose type when the stand-in was made */
    int foe;
    char anim[NAME_LEN]; /* the disc's animation it plays */
    int shown;
} Slot;
static Slot sSlots[SLOTS];
static unsigned sDrawn[FOES > 0 ? FOES : 1]; /* the frame each was last drawn + 1 (tests) */

static int poseUsed(int pose) {
    AnimationPose* p;
    if (pose < 0) {
        return 0;
    }
    p = animPoseGetAnimPosePtr(pose);
    return p != NULL && (p->flags & ANIM_POSE_FLAG_USED) != 0;
}

static int twinValid(const Slot* s, const Model* m) {
    AnimationPose* p;
    if (s->twin <= 0 || m == NULL || !poseUsed(s->twin - 1)) {
        return 0;
    }
    p = animPoseGetAnimPosePtr(s->twin - 1);
    return p->typeFlags == 0 && p->type == s->type && !strcmp(animPoseGetAnimBaseDataPtr(s->twin - 1)->fileName, m->as);
}

static void slotFree(Slot* s) {
    const Model* m = s->foe >= 0 && s->foe < FOES ? modelOf(kFoes[s->foe].file, 0) : NULL;
    if (twinValid(s, m)) {
        animPoseRelease(s->twin - 1);
    }
    memset(s, 0, sizeof(*s));
    s->foe = -1;
}

static Slot* slotOf(int poseId, int make) {
    int i, freeAt = -1;
    for (i = 0; i < SLOTS; i++) {
        if (sSlots[i].source == poseId + 1) {
            return &sSlots[i];
        }
        if (freeAt < 0 && (sSlots[i].source == 0 || !poseUsed(sSlots[i].source - 1))) {
            freeAt = i;
        }
    }
    if (!make || freeAt < 0) {
        return NULL;
    }
    if (sSlots[freeAt].source != 0) {
        slotFree(&sSlots[freeAt]);
    }
    memset(&sSlots[freeAt], 0, sizeof(sSlots[freeAt]));
    sSlots[freeAt].source = poseId + 1;
    sSlots[freeAt].foe = -1;
    return &sSlots[freeAt];
}

/* the material state of src as the game set it for this draw, onto dst */
static void copyMaterial(AnimationPose* dst, const AnimationPose* src) {
    dst->materialFlag = src->materialFlag;
    dst->materialLightFlag = src->materialLightFlag;
    dst->materialColor = src->materialColor;
    dst->materialColor2 = src->materialColor2;
    dst->gxCallback = src->gxCallback;
    dst->disableDraw = src->disableDraw;
}

/* the paper turn the stand-in's draw stepped, back onto the host's pose (the game waits on it: animPoseGetPeraEnd) */
static void turnBack(AnimationPose* own, const AnimationPose* in) {
    own->rotationY = in->rotationY;
    own->peraRotY = in->peraRotY;
    own->peraTargetRotY = in->peraTargetRotY;
    own->scaleZFlip = in->scaleZFlip;
}

void portSpmFoesStep(int poseId) {
    Slot* s;
    AnimationPose* src;
    AnimationPose* dst;
    const Model* m;
    const char* anim;
    const char* want;
    int foe;

    if (poseId < 0 || !portAnimGamePool()) {
        return;
    }
    s = slotOf(poseId, 0);
    foe = portSpmLinked() && poseUsed(poseId) ? foeOfPose(poseId) : -1;
    if (foe < 0) {
        if (s != NULL) {
            slotFree(s); /* (no longer one: the battle ended, the card left the stage, the disc was unlinked) */
        }
        return;
    }
    src = animPoseGetAnimPosePtr(poseId);
    if (src->paperId != -1 || (anim = animPoseGetCurrentAnim(poseId)->name) == NULL) {
        if (s != NULL) {
            s->shown = 0; /* (a paper form: its own) */
        }
        return;
    }
    if ((m = modelMade(&kFoes[foe], 1)) == NULL || (s == NULL && (s = slotOf(poseId, 1)) == NULL)) {
        return;
    }
    if (s->foe != foe || !twinValid(s, m)) {
        int pose;
        if (s->foe >= 0) {
            const int source = s->source;
            slotFree(s);
            s->source = source;
        }
        s->foe = foe;
        s->type = src->type;
        s->anim[0] = '\0';
        if (!portCosmeticPoolRoom() || (pose = animPoseEntry(m->as, src->type)) < 0) {
            s->shown = 0;
            return;
        }
        s->twin = pose + 1;
    }
    want = mapAnim(&kFoes[foe], m, anim);
    if (want == NULL) {
        s->shown = 0;
        return;
    }
    dst = animPoseGetAnimPosePtr(s->twin - 1);
    if (strcmp(s->anim, want) != 0) {
        animPoseSetAnim(s->twin - 1, want, TRUE);
        snprintf(s->anim, sizeof(s->anim), "%s", want);
        if (getenv("TTYD_LUIGI_TRACE") != NULL) {
            LOG("%s plays %s for %s", kFoes[foe].english, want, anim); /* (tests: $TTYD_LUIGI_TRACE as Play as's) */
        }
    }
    /* the host's clock: the stand-in plays from where the host's animation started, as fast */
    dst->localTime = src->localTime;
    dst->localTimeRate = src->localTimeRate;
    animPoseMain(s->twin - 1);
    dst->flags = (dst->flags & ~(ANIM_POSE_FLAG_PERA | ANIM_POSE_FLAG_INSTANT_TURN)) |
                 (src->flags & (ANIM_POSE_FLAG_PERA | ANIM_POSE_FLAG_INSTANT_TURN));
    dst->peraRotY = src->peraRotY;
    dst->rotationY = src->rotationY;
    dst->peraTargetRotY = src->peraTargetRotY;
    dst->scaleZFlip = src->scaleZFlip;
    s->shown = 1;
    if (foeOfPoseAs(poseId) < 0) {
        seenMark(foe); /* (met in battle: its card is the player's) */
    }
}

/* the disc's model fitted to the host's: its height (and its width, no wider than the host's) */
static float fitFor(int poseId, const Model* m) {
    const AnimationPoseData* d = animPoseGetAnimBaseDataPtr(poseId);
    const float tall = d != NULL ? d->bboxMax.y - d->bboxMin.y : 0.0f;
    const float wide = d != NULL ? d->bboxMax.x - d->bboxMin.x : 0.0f;
    float k;
    if (tall < 1.0f || m->tall < 0.01f) {
        return 1.0f;
    }
    k = tall / m->tall;
    if (wide >= 1.0f && m->wide > 0.01f && wide * 1.25f / m->wide < k) {
        k = wide * 1.25f / m->wide; /* (a little wider than the host at most: a Tileoid on a Bristle) */
    }
    return k < 0.2f ? 0.2f : k > 5.0f ? 5.0f : k;
}

int portSpmFoesDrawPose(int poseId, float (*mtx)[4], int xluMode, float rotY, float scale) {
    Slot* s;
    const Model* m;
    if (poseId < 0 || !portAnimGamePool() || !poseUsed(poseId) || (s = slotOf(poseId, 0)) == NULL || !s->shown ||
        s->foe < 0) {
        return 0;
    }
    if ((m = modelMade(&kFoes[s->foe], 0)) == NULL || !twinValid(s, m) || foeOfPose(poseId) != s->foe) {
        s->shown = 0;
        return 0;
    }
    copyMaterial(animPoseGetAnimPosePtr(s->twin - 1), animPoseGetAnimPosePtr(poseId));
    animPoseDrawMtx(s->twin - 1, mtx, xluMode, rotY, scale * fitFor(poseId, m));
    turnBack(animPoseGetAnimPosePtr(poseId), animPoseGetAnimPosePtr(s->twin - 1));
    sDrawn[s->foe] = frameNow() + 1;
    return 1;
}

void portSpmFoesPoseGone(int poseId) {
    int i;
    if (poseId < 0 || !portAnimGamePool()) {
        return;
    }
    for (i = 0; i < SLOTS; i++) {
        if (sSlots[i].source == poseId + 1) {
            if (sSlots[i].twin > 0 && sSlots[i].twin - 1 != poseId) {
                slotFree(&sSlots[i]);
            }
            memset(&sSlots[i], 0, sizeof(sSlots[i]));
            sSlots[i].foe = -1;
        } else if (sSlots[i].twin == poseId + 1) {
            sSlots[i].twin = 0; /* (the stand-in alone went: made again at the next step) */
            sSlots[i].anim[0] = '\0';
            sSlots[i].shown = 0;
        }
    }
    for (i = 0; i < POSE_AS; i++) {
        if (sPoseAs[i].pose1 == poseId + 1) {
            sPoseAs[i].pose1 = 0;
        }
    }
}

/* --- the Tattle card --- */

static int foeOfKindInBattle(int kind) {
    BattleWork* wp = _battleWorkPointer;
    int i;
    if (wp == NULL || gp == NULL || !gp->inBattle || !portSpmLinked()) {
        return -1;
    }
    for (i = 0; i < BATTLE_UNIT_MAX; i++) {
        const BattleUnit* unit = BattleGetUnitPtr(wp, i);
        const PortEnemyVariant* v;
        if (unit != NULL && (int)unit->currentKind == kind && (v = portEnemyVariantOf(unit)) != NULL && v->spm > 0 &&
            v->spm <= FOES) {
            return v->spm - 1;
        }
    }
    return -1;
}

int portSpmFoesTattleCardIs(int kind) {
    return foeOfKindInBattle(kind) >= 0;
}

int portSpmFoesTattleModel(int kind, const char** model, const char** anim) {
    const int foe = foeOfKindInBattle(kind);
    const Model* m = foe >= 0 ? modelMade(&kFoes[foe], 0) : NULL;
    if (m == NULL) {
        return 0;
    }
    *model = m->as;
    *anim = mapAnim(&kFoes[foe], m, "S_1");
    return *anim != NULL;
}

int portSpmFoesDrawnLately(const char* english) {
    int i;
    for (i = 0; i < FOES && english != NULL; i++) {
        if (!strcmp(kFoes[i].english, english) && sDrawn[i] != 0 && frameNow() + 1 - sDrawn[i] <= 2) {
            return 1;
        }
    }
    return 0;
}

void portSpmFoesPoseAs(int poseId, int i) {
    poseAsSet(poseId, i);
    portSpmFoesStep(poseId); /* (no battle unit's: its stand-in follows it from here, each frame it's told) */
}
