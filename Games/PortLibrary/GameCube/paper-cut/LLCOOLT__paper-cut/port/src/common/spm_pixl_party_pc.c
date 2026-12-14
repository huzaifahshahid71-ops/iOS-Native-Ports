/* Super Paper Mario's Pixls in the partners' places (port/include/port/spm.h).
 *
 * Two switches, each a Lab (tagged Experimental):
 * - "spm_pixl_party" (0.6.0, "a Pixl in every partner's slot"): each TTYD partner's place is worn by one
 *   of its Pixls ("spm_pixl_on_<partner>", the Start menu's Link Super Paper Mario form: 0 the partner itself, k its
 *   k-th Pixl in kPixls' order), in the field AND in battle. The partner's own field code runs unchanged (its
 *   ability, its hit objects, its party id: every map script's gate checks those), only drawn as the Pixl: so every
 *   story gate stays passable by construction, as with the Paper Mario 64 partners. Its sounds stay the partner's
 *   (Super Paper Mario's are in a BRSAR, which nothing here reads yet).
 * - "spm_pixl_partners" (before it; on its own when the party's is off, exactly as it was): ONE Pixl picked
 *   ("spm_pixl_partner") fights in its partner's place, in battle only.
 *
 * Pixls have no battle or field animations of their own past Z_1 S_1 W_1 R_1 N_1 T_1 O_1 O_2 and their ability's
 * A_*, so the partner's units, moves, action commands and scripts run as they are; only the look is the Pixl's.
 *
 * The look: as a partner skin does (skin_pc.c), the partner's own pose runs underneath (the game's scripts wait on
 * it) and a stand-in pose of the Pixl's model (spm_models_pc.c portSpmModelInstall: the player's own linked disc,
 * read and checked, in memory only) follows it, playing for each of the partner's animations the Pixl's one the
 * alias table names by the animation's kind (its letter: PKR_W_1 and W_1 are both "W"), then S_1 (every Pixl has
 * it), then the model's first: so nothing the partner plays freezes or vanishes, story scenes' poses
 * (evt_party_set_pose) included. Drawn so (luigi_pc.c calls portSpmPixlPartyStandIn): the field partner out with
 * Mario (his party slot's pose, never an NPC on the same model: Koops before he joins is one), and the battle's
 * partner unit's parts. A Paper Mario 64 partner worn on the same partner wins. Off in replays (a stand-in is a pose
 * in the game's pool).
 *
 * In the field, per partner (draw only: where the partner is and what it does stay the game's):
 * - Koops' shell flight is the Pixl's ability (PNK_K_2 into the shell, PNK_A_1 the flight: A_*): Thoreau's grab
 *   flies out and comes back carrying what it hit, Barry's spin likewise. Koops' field shell
 *   is his own pose (party_nokonoko.c), not a part apart (that one, PKO_, is his battle unit's).
 * - Yoshi ridden: the Pixl under Mario's feet (Carrie and Dashell carry him, as in Super Paper Mario), not floating
 *   at the partner's middle.
 * - Vivian's hide: her dive (PTR_A2_1/2) is the Pixl's ability (Slim turning sideways); hidden, the game draws the
 *   shadow (a paper form of its own, p_bibi), not her, so not the Pixl either.
 * - Goombella's Tattle: Tippi (or Tiptron) floats over to the one tattled (party_kuribo.c calls portSpmPixlTattle)
 *   and back.
 * - Bobbery's red flash before the blast: the partner's material (copyMaterial in luigi_pc.c) is the Pixl's.
 * While a Pixl in the field is still being made (a room's first frame), nothing is drawn: never a frame of the
 * partner in its place.
 *
 * The moves: kPixls[].moves is per Pixl and per move slot (the partner's move list in order: the first move, then
 * the ones its ranks bring). Today every slot is the partner's own (NULL); a Pixl's own move later (the wish:
 * "over time I'd love for them to get custom moves that suit them") goes in its slot as a BattleWeapon and a name
 * (a msg key), and portSpmPixlMoves puts it in the battle menu's list in that slot's place. A custom move changes
 * play, so once any is set, portSpmPixlMovesCustom says so for the online room check and replays.
 *
 * Names: the Pixls' own from the linked disc's text (msg/<language>/global.txt, its in_fairy_* keys), else ours; in
 * the menus (the party menu, the partner wheel, the battle's Change Partner list, the game's partner lists) the
 * Pixl's name is the partner's while it wears the place, Yoshi's own given name included. Story dialogue keeps the
 * partner's. */
#include "port/ap_native.h"
#include "port/spm.h"
#include "port/superluigi.h"
#include "port/spm_bosses.h" /* the bosses that free the Pixls (portSpmPixlJoinByBoss) */
#include "port/save_words.h"
#include "driver/seqdrv.h"
#include "port/anim_pc.h"
#include "port/pixl.h"
#include "port/look_hp.h"
#include "port/log_repeat.h"
#include "port/members.h"
#include "evt/evt_story.h"
#include "port/spm_lines.h" /* the disc's own how-to lines (the Party tab's help) */
#include "port/font_ext.h" /* portTextCharLen */

#include <math.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "battle/battle.h"
#include "battle/battle_seq_command.h"
#include "battle/battle_unit.h"
#include "driver/animdrv.h"
#include "driver/camdrv.h"
#include "driver/msgdrv.h"
#include "driver/swdrv.h"
#include "mario/mario.h"
#include "mario/mario_party.h"
#include "mario/mario_pouch.h"
#include "mario/mariost.h"
#include "icon_ids.h"
#include "party.h"
#include "party/party_yoshi.h"
#include "port/costume.h"
#include "port/labs.h"
#include "port/pm64.h"
#include "port/players.h" /* PORT_PARTY_SLOTS */
#include "port/replay.h"
#include "port/settings.h"
#include "port/gameplus.h" /* portPartnerWheelFieldFree */
#include "port/statesync.h"
#include "port/ui_kit.h"
#include "port/tr.h"
#include "system.h"
#include "port/platform.h"
#ifdef PORT_MODS
#include "port/mod_host.h"
#include "port/postgame_extra.h"
#include "port/large_text.h" /* portHelpFirstSentence (the battle Change Partner help) */
#endif

/* the partner the Pixl stands in for: party ids (party.h) */
enum { HOST_GOOMBELLA = 1, HOST_KOOPS, HOST_BOBBERY, HOST_YOSHI, HOST_FLURRIE, HOST_VIVIAN, HOST_MOWZ };

typedef struct {
    const char* name;            /* a msg key for the move's name; NULL: the partner's move's own */
    struct BattleWeapon* weapon; /* the move; NULL: the partner's move in this slot */
} PixlMove;

typedef struct {
    const char* file;  /* its model on the disc (a/FRY_*) */
    const char* key;   /* its name in the disc's text (global.txt), NULL: ours only */
    int host;          /* the partner whose place and moves it takes */
    PixlMove moves[PORT_SPM_PIXL_MOVE_SLOTS];
} PixlParty;

/* Pixl i (1.., spm_pixls_pc.c's order) -> its partner. One rule: a Pixl's field role is its battle partner's (it
 * wears one party slot). Why each (what it does in Super Paper Mario):
 * Tippi tells about foes: Goombella's Tattle. Thoreau grabs and throws: Koops' shell, which flies out, hits and
 * brings things back (was Flurrie). Boomer blows up: Bobbery. Slim turns sideways to hide:
 * Vivian's hide and Veil. Thudley ground-pounds: Bobbery's place, a heavy body whose thud shakes his bomb walls down
 * (was Koops: four Pixls on one partner, two on Goombella; the spread). Carrie carries Mario: Yoshi's
 * ride. Fleep flips what's hidden into view: Flurrie's gust, which blows away what hides things (was Vivian).
 * Cudge hammers: Vivian's place, his smash in Shade Fist's slot, a heavy whack (was Koops, the same spread). Dottie
 * shrinks to slip through: Ms. Mowz, small and sly. Barry
 * guards and bounces back: Koops' Shell Shield. Dashell runs fast: Yoshi. Piccolo's song soothes: Flurrie's Lip Lock
 * and Dodgy Fog. Tiptron (Tippi's robot double): Tippi's other look in Goombella's place.
 * Each partner's FIRST Pixl here is its default in the party (portSpmPixlOnHost). */
static const PixlParty kPixls[PORT_SPM_PIXLS] = {
    {"FRY_infom", "in_fairy_main", HOST_GOOMBELLA, {{0}}},
    {"FRY_throw", "in_fairy_throw", HOST_KOOPS, {{0}}},
    {"FRY_bakudan", "in_fairy_bomb", HOST_BOBBERY, {{0}}},
    {"FRY_slit", "in_fairy_slit", HOST_VIVIAN, {{0}}},
    {"FRY_hipat", "in_fairy_hip", HOST_BOBBERY, {{0}}},
    {"FRY_move", "in_fairy_move", HOST_YOSHI, {{0}}},
    {"FRY_mekri", "in_fairy_turn", HOST_FLURRIE, {{0}}},
    {"FRY_hummr", "in_fairy_hammer", HOST_VIVIAN, {{0}}},
    {"FRY_mini", "in_fairy_mini", HOST_MOWZ, {{0}}},
    {"FRY_count", "in_fairy_counter", HOST_KOOPS, {{0}}},
    {"FRY_dash", "in_fairy_dush", HOST_YOSHI, {{0}}},
    {"FRY_pkyrn", "in_fairy_sound", HOST_FLURRIE, {{0}}},
    {"FRY_info2", NULL, HOST_GOOMBELLA, {{0}}},
};

/* the partners' models (party.h order) and the msg keys of their names (the battle's partner list) */
static const char* const kHostModel[8] = {NULL, "c_pkr", "c_pnk", "c_bomt_n", "c_babyyoshi", "c_windy", "c_vivian",
                                          "c_tyutyu"};
static const char* const kHostName[8] = {NULL,
                                         "btl_cmd_pt_christine",
                                         "btl_cmd_pt_nokotarou",
                                         "btl_cmd_pt_sanders",
                                         "btl_cmd_pt_yoshi",
                                         "btl_cmd_pt_clauda",
                                         "btl_cmd_pt_vivian",
                                         "btl_cmd_pt_chuchurina"};

/* The alias table: a partner's animation by its kind (the letter before its number) -> the Pixl's, the first it
 * has; "A_*" is any of its ability's (A_ names). Then S_1, then the model's first (the runtime fallback).
 * tools/port/anim_parity.py check reads this table: every animation the partners' battle units, field code
 * (party_data.c's pose tables, src/party) and story scenes (evt_party_set_pose, the Vivian pose calls) play has a
 * kind here, and each name here (but A_*) is one every Pixl has. Kinds marked "guess" are read off where the game
 * plays them, not from any list of the letters' meanings (SPM_LINK.md, PIXL_FIELD_ABILITIES.md). */
static const struct {
    char kind;
    const char* pixl[3];
} kAlias[] = {
    {'S', {"S_1"}},                 /* standing */
    {'Z', {"Z_1", "S_1"}},          /* idle, in menus */
    {'W', {"W_1"}},                 /* walking */
    {'R', {"R_1", "W_1"}},          /* running */
    {'T', {"T_1"}},                 /* talking */
    {'N', {"N_1", "S_1"}},          /* asleep */
    {'A', {"A_*", "O_1"}},          /* attacking, a field ability: its ability */
    {'E', {"A_*", "W_1"}},          /* Koops' shell spin */
    {'H', {"A_*", "W_1"}},          /* in the shell, hidden; Yoshi's hop on (PYS_H_1) */
    {'K', {"A_*", "W_1"}},          /* kicked, thrown; Koops into his shell (PNK_K_2) */
    {'L', {"A_*", "S_1"}},          /* guess: Bobbery lit, his fuse burning (party_bomhei.c L_1, L_2) */
    {'F', {"W_1"}},                 /* flying off, falling; Yoshi's flutter (PYS_F_1) */
    {'J', {"W_1"}},                 /* jumping (the unit's own arc) */
    {'D', {"S_1"}},                 /* guess: hurt, down: the game's own damage flash and fall over it */
    {'G', {"S_1"}},                 /* guarding */
    {'C', {"S_1"}},                 /* bracing, charging; in scenes, a startled step back */
    {'B', {"S_1"}},                 /* (Ms. Mowz, Bobbery) */
    {'I', {"T_1", "S_1"}},          /* using an item; in scenes, thinking */
    {'O', {"O_1", "S_1"}},          /* guess: surprised */
    {'U', {"O_2", "T_1", "S_1"}},   /* guess: holding something up (jin_04: Vivian shows the Ruby Star, PTR_U_1) */
    {'X', {"O_2", "T_1", "S_1"}},   /* guess: cheering */
    {'Y', {"O_2", "T_1", "S_1"}},   /* guess: pleased (the scenes' and battles' wins) */
    {'M', {"S_1"}},
};

/* A Pixl's own animation for one of its partner's, before the alias table: the steps of its field ability where its
 * model has more than one A_ (Thoreau's grab and throw, Boomer's fuse). "+held": Koops' shell coming back with what
 * it hit (party_nokonoko.c's heldItem). Guesses by the names alone (a letter run A, B, C read as start, loop, end;
 * Thoreau's A_2 reaching, A_3 carrying), recorded in PIXL_FIELD_ABILITIES.md for the capture judge. */
static const struct {
    const char* file;
    const char* want;
    const char* pixl;
} kOwn[] = {
    {"FRY_throw", "PNK_K_2", "A_2A"},      /* Thoreau's hand goes out (Koops into his shell) */
    {"FRY_throw", "PNK_A_1", "A_2B"},      /* flying out to grab */
    {"FRY_throw", "PNK_A_1+held", "A_3B"}, /* coming back carrying what it grabbed */
    {"FRY_bakudan", "L_1", "A_1B"},        /* Boomer lit, his fuse burning */
    {"FRY_bakudan", "L_2", "A_1C"},        /* the fuse short: about to blow */
};

static int hostOfModel(const char* file) {
    int p;
    if (!strncmp(file, "c_babyyoshi", 11) &&
        (file[11] == '\0' || (file[11] >= '2' && file[11] <= '7' && file[12] == '\0'))) {
        return HOST_YOSHI; /* (his colours) */
    }
    /* the partners' battle pieces, units of their own on Mario's side (a Pixl never shows its
       partner's model, parts, shell or bomb, not for one frame): Koops' shell (unit_koura.c: Shell Shield, his
       thrown shell), Bobbery's Bomb Squad bombs (unit_bomzou.c), Yoshi's eggs; each drawn as the Pixl itself */
    if (!strcmp(file, "c_koura")) {
        return HOST_KOOPS;
    }
    if (!strcmp(file, "c_bakudan")) {
        return HOST_BOBBERY;
    }
    if (!strcmp(file, "c_tamago")) {
        return HOST_YOSHI;
    }
    for (p = 1; p < 8; p++) {
        if (p != HOST_YOSHI && !strcmp(file, kHostModel[p])) {
            return p;
        }
    }
    return 0;
}

/* --- names */

/* Names follow the game's language: on the Japanese game, the Japanese names of a linked
 * Japanese SPM disc (Shift JIS, as the game's own text: its font has them); any other disc there, or any other game,
 * the disc's names in plain letters only, else ours (English). Read on the device only, never shipped. */
static int jpNames(void) {
    /* (this file's statics are the save states' and the second screen's menu puts them back after each of its
       frames: what is read from the disc and said once lives outside them, PORT_HOST_DATA, or it is read again
       and said again every frame: 0.7.0 playtest 3, the Thor's second screen) */
    static int said PORT_HOST_DATA = -1;
    static PortLogRepeat sRep PORT_HOST_DATA;
#if defined(VERSION_G8MP01) || defined(VERSION_G8ME01)
    const int jp = 0;
#else
    const int jp = strcmp(portSpmRegion(), "Japan") == 0;
#endif
    if (said != jp) {
        said = jp;
        portLogRepeat(&sRep, jp ? "[spm] Pixl names: the Japanese disc's own, in Japanese"
                                : "[spm] Pixl names: the disc's in plain letters, else English");
    }
    return jp;
}

const char* portSpmPixlDiscName(int i) {
    const int jp = jpNames();
    const char* v = i >= 1 && i <= PORT_SPM_PIXLS && kPixls[i - 1].key != NULL
                        ? portSpmText(kPixls[i - 1].key, jp ? 0 : gp != NULL ? gp->language : 1)
                        : NULL;
    size_t k;
    for (k = 0; v != NULL && v[k] != '\0'; k++) {
        if (((unsigned char)v[k] >= 0x80 && !jp) || (unsigned char)v[k] < 0x20 || k >= 24) {
            return NULL; /* (beyond the menu's letters, or not a name: ours) */
        }
    }
    return v != NULL && v[0] != '\0' ? v : NULL;
}

int portSpmPixlHost(int i) {
    return i >= 1 && i <= PORT_SPM_PIXLS ? kPixls[i - 1].host : 0;
}

const char* portSpmPixlHostName(int i) {
    const int h = portSpmPixlHost(i);
    return h > 0 ? msgSearch(kHostName[h]) : "";
}

const char* portSpmPartnerName(int host) {
    if (host == HOST_YOSHI) {
        return pouchGetYoshiName(); /* (the name the player gave him) */
    }
    return host >= 1 && host <= 7 ? msgSearch(kHostName[host]) : "";
}

int portSpmPixlCountOn(int host) {
    int i, n = 0;
    for (i = 0; i < PORT_SPM_PIXLS; i++) {
        n += kPixls[i].host == host;
    }
    return n;
}

int portSpmPixlNthOn(int host, int k) {
    int i;
    for (i = 0; i < PORT_SPM_PIXLS && k > 0; i++) {
        if (kPixls[i].host == host && --k == 0) {
            return i + 1;
        }
    }
    return 0;
}

void portSpmPixlDeclare(void) {
    static int declared;
    static char keys[7][24];
    int host;
    if (declared) {
        return;
    }
    declared = 1;
    portSettingsDeclare("spm_pixl", 0, 0, PORT_SPM_PIXLS);         /* (0 none, 1 Tippi ..: spm_pixls_pc.c) */
    portSettingsDeclare("spm_pixl_partner", 0, 0, PORT_SPM_PIXLS); /* (0 none, 1 Tippi ..) */
    /* the Pixl party: each partner's place (party.h ids 1..7), 0 the partner itself, k its k-th Pixl (its first by
       default). Koops' read up to 4: a file from before the spread had Thoreau 1, Thudley 2, Cudge 3, Barry 4 there,
       which portSpmPixlSpreadCarryOver moves; clamped to his 2 now, Cudge and Barry would read as Barry */
    for (host = 1; host <= 7; host++) {
        const int count = portSpmPixlCountOn(host);
        snprintf(keys[host - 1], sizeof(keys[host - 1]), "spm_pixl_on_%d", host);
        portSettingsDeclare(keys[host - 1], 1, 0, host == 2 && count < 4 ? 4 : count);
    }
}

/* --- the choice */

static int sAnnounced; /* the Pixl last said to be out in battle (+ its host * 100) */
static int sFieldSaid; /* the Pixl last said to be out in the field (+ its host * 100) */

int portSpmPixlPartner(void) {
    const int* pick;
    portSpmPixlDeclare();
    pick = portSettingsFind("spm_pixl_partner");
    if (pick == NULL || *pick < 1 || *pick > PORT_SPM_PIXLS || kPixls[*pick - 1].host == 0 ||
        !portLabOn("spm_pixl_partners") || !portSpmLinked() || portReplayActive()) {
        return 0;
    }
    return *pick;
}

int portSpmPixlPartyOn(void) {
    return portLabOn("spm_pixl_party") && portSpmLinked() && !portReplayActive();
}

/* the setting "spm_pixl_on_<host>": 0 the partner itself, k its k-th Pixl */
static const int* hostSetting(int host) {
    char key[24];
    portSpmPixlDeclare();
    snprintf(key, sizeof(key), "spm_pixl_on_%d", host);
    return portSettingsFind(key);
}

int portSpmPixlOnHost(int host) {
    int which;
    if (host < 1 || host > 7 || !portSpmPixlPartyOn() || portPm64PartnerOn(host) != 0 || portMemberOwnLooksOn()) {
        return 0; /* (a Paper Mario 64 partner worn there wins; the Party tab's Thousand-Year Door page: none) */
    }
    if (portStateSyncCoopHostWorn(host, &which)) {
        which = which > 8 && which - 8 <= PORT_SPM_PIXLS ? which - 8 : 0; /* (members.h's worn code 9..21) */
        return portSpmPixlAvailable(which) ? which : 0;
    }
    return portMemberPixl(portMemberWorn(host));
}

/* the Pixl in host's place now: in the party (field and battle), else in battle the one Pixl picked there */
static int pixlFor(int host, int battle) {
    const int which = portSpmPixlOnHost(host);
    if (which != 0 || portLabOn("spm_pixl_party")) {
        return which;
    }
    if (battle) {
        const int one = portSpmPixlPartner();
        return one > 0 && kPixls[one - 1].host == host && portPm64PartnerOn(host) == 0 ? one : 0;
    }
    return 0;
}

int portSpmPixlInBattle(int host) {
    return pixlFor(host, 1);
}

const char* portSpmPixlMenuNameByIndex(int which) {
    return which >= 1 && which <= PORT_SPM_PIXLS ? portSpmPixlName(which) : NULL;
}

int portSpmPixlMemberMoves(int which, int rank, struct BattleWeapon** out, const char** names, int max) {
    const PixlDef* d = pixlDef(which);
    int limit = rank >= 2 ? 4 : rank >= 1 ? 3 : 2;
    int k, count = 0;
    if (which < 1 || which > PORT_SPM_PIXLS || d == NULL || !pixlHasMoves(which)) {
        return 0; /* ("Pixl moves" TTYD: the host partner's list, as portSpmPixlMoves; the battle hooks agree) */
    }
    if (limit > PIXL_MOVES) {
        limit = PIXL_MOVES;
    }
    for (k = 0; k < limit && count < max; k++) {
        if (d->moves[k].weapon != NULL) {
            out[count] = d->moves[k].weapon;
            if (names != NULL) {
                /* (none of its own: the menus look the weapon's name tag up, msgSearch, as the Pixl's move is
                   registered; the tag itself here showed as "pixl_tippi_tattle" in the Party tab and battle) */
                names[count] = NULL;
            }
            count++;
        }
    }
    return count;
}

const char* portSpmPixlMenuName(int host) {
    const int which = pixlFor(host, gp != NULL && gp->inBattle);
    return which > 0 ? portSpmPixlName(which) : NULL;
}

/* the Party tab's (and its rank row's) move in slot k for host's place: a Pixls v2 Pixl's own (pixl.h), never its
 * host's (J1, must64t rr3: Thoreau, Barry and Thudley listed Koops' Shell Toss and Power Shell); else hostMove */
struct BattleWeapon* portSpmPixlMenuWeapon(int host, int k, struct BattleWeapon* hostMove) {
    const int which = pixlFor(host, gp != NULL && gp->inBattle);
    const PixlDef* d = pixlDef(which);
    if (which <= 0 || d == NULL || !pixlHasMoves(which) || k < 0 || k >= PIXL_MOVES || d->moves[k].weapon == NULL) {
        return hostMove;
    }
    return d->moves[k].weapon;
}

/* settings.txt read (settings_aurora.c portSettingsLoad, headless.c portHeadlessSettingsLoad): a file from before the
 * Pixls' spread (mark pixl_spread_060) had four Pixls in Koops' place (spm_pixl_on_2: Thoreau 1,
 * Thudley 2, Cudge 3, Barry 4). Thudley is Bobbery's now and Cudge Vivian's: a pick of either goes with him to his
 * new partner's place (that partner's choice) and Koops' goes back to Thoreau; Barry, Koops' second now, stays
 * picked. Once. (Read raw: headless declares the places only when it needs them; Aurora's reads Koops' up to 4.) */
void portSpmPixlSpreadCarryOver(void) {
    int was = 0, k;
    if (!portSettingsUpgradeOnce("pixl_spread_060", portSettingsFileFound()) ||
        !portSettingsExtraRaw("spm_pixl_on_2", &was)) {
        return;
    }
    if (was == 4) {
        portSettingsExtraSet("spm_pixl_on_2", "2");
        printf("[spm] Pixl party: Barry kept in Koops' place (a settings file from before the spread)\n");
    } else if (was == 2 || was == 3) {
        const int which = was == 2 ? PIXL_THUDLEY : PIXL_CUDGE;
        const int host = kPixls[which - 1].host;
        char key[24], value[8];
        for (k = 1; k <= portSpmPixlCountOn(host); k++) {
            if (portSpmPixlNthOn(host, k) == which) {
                snprintf(key, sizeof(key), "spm_pixl_on_%d", host);
                snprintf(value, sizeof(value), "%d", k);
                portSettingsExtraSet(key, value);
            }
        }
        portSettingsExtraSet("spm_pixl_on_2", "1");
        printf("[spm] Pixl party: %s moved to partner %d's place, Thoreau back in Koops' (a settings file from "
               "before the spread)\n",
               was == 2 ? "Thudley" : "Cudge", host);
    } else {
        return;
    }
    fflush(stdout);
}

/* --- the looks a partner's place cycles through (the Party tab's Y, the Partner wheel's Pixls, the battle's Change
   Partner): the partner itself, the Paper Mario 64 partners met on it, then its Pixls, as the PM64 partners cycle.
   A Pixl is there once its partner has joined, with the Pixls switch on and Super Paper Mario linked (no boss to
   beat, unlike the PM64 partners): portSpmPixlPartyOn and the partner's JOINED flag. */
typedef char PixlWheelBaseCheck[PORT_PIXL_WHEEL_BASE == PM64_WHEEL_BASE + PM64_PARTNER_COUNT ? 1 : -1];
typedef char PixlLookCheck[PORT_SPM_PIXLS < PORT_LOOK_PIXL ? 1 : -1];

/* A partner who just joined is itself, never its Pixl, through its join and its primer (playtest, vulpixfox 11-24:
 * Vivian came out as Slim and her lesson waited for her own hide forever). The lessons (all_party_lecture and the
 * field-move tutorials after it) wait on the partner's own field code, which a Pixl's ability replaces: so from
 * evt_pouch_party_join until Mario leaves that room, and while the story stands between a join and the end of its
 * primer (GSW(0), the story's own values), the place is the partner's. And after it too: the join sets the place's
 * pick to the partner itself (spm_pixl_on_<host> 0), so a new partner stays itself until the player picks one of its
 * Pixls (the Party tab's Y, the partner wheel, the Link form), never the default first Pixl. */
static int sJoinedHost;    /* the partner evt_pouch_party_join just took in (0 none) */
static char sJoinedRoom[16];

void portSpmPixlJustJoined(int host) {
    const char* map = gp != NULL ? gp->currentMapName : "";
    char key[24];
    if (host < 1 || host > 7) {
        return;
    }
    sJoinedHost = host;
    snprintf(sJoinedRoom, sizeof(sJoinedRoom), "%s", map);
    snprintf(key, sizeof(key), "spm_pixl_on_%d", host);
    portSettingsExtraSet(key, "0");
    printf("[spm] Pixl party: partner %d joined in %s: itself there (its primer), never its Pixl\n", host, map);
    fflush(stdout);
}

/* the story's spans from a partner's join to its primer's end (evt_story.h): Goombella's battle lessons with Frankly
   (gor_02), Koops' shell on the switch that opens the path (hei_00), Flurrie's gust on the Great Tree's secret
   entrance (mri_00), Yoshi's lesson (tou_10), Vivian's (usu_00), Bobbery's blast at Skull Rock (muj_05) */
static const struct {
    short from, to;
} kPrimer[8] = {{0, -1}, {7, 11}, {33, 34}, {239, 242}, {137, 137}, {87, 88}, {206, 206}, {0, -1}};

static int inPrimer(int host) {
    const char* map = gp != NULL ? gp->currentMapName : "";
    int story;
    if (sJoinedHost != 0 && strcmp(sJoinedRoom, map) != 0) {
        printf("[spm] Pixl party: partner %d's join room left: its Pixl may wear its place again\n", sJoinedHost);
        fflush(stdout);
        sJoinedHost = 0;
    }
    if (host == sJoinedHost) {
        return 1;
    }
    story = swByteGet(0);
    return story >= kPrimer[host].from && story <= kPrimer[host].to;
}

int portSpmPixlAvailable(int which) {
    const PouchData* pouch = pouchGetPtr();
    int host, engineOk;
    if (which < 1 || which > PORT_SPM_PIXLS || (host = kPixls[which - 1].host) == 0 || !portSpmPixlPartyOn() ||
        pouch == NULL || inPrimer(host) || portPcApLocked(PORT_PCAP_PIXL, which)) {
        return 0;
    }
    engineOk = (pouch->partyData[host].flags & POUCH_PARTY_FLAG_JOINED) != 0 &&
               (pouch->partyData[host].flags & POUCH_PARTY_FLAG_AWAY) == 0;
    if (which == PIXL_DOTTIE && swStoryPeek() >= STORY_STG4_31_FRANKLYS_HOUSE &&
        !(pouch->partyData[host].flags & POUCH_PARTY_FLAG_AWAY)) {
        engineOk = 1; /* Dottie is reachable in Ms. Mowz's slot after ch4 */
    }
    return engineOk &&
           (!portSpmPixlJoinByBoss() || portSpmPixlMet(which) || portSpmBossBeaten(portSpmPixlBoss(which)));
}

/* --- how they join (port/include/port/spm.h portSpmPixlJoinByBoss: won from their bosses, the
 * main way, as the Paper Mario 64 partners are).
 *
 * Each Pixl's boss is one of the eight Super Paper Mario bosses in Star Haven (spm_bosses_aurora.c), each of which
 * stands there after a TTYD chapter (Fracktail after 1, O'Chunks 2, Francis 3, Mimi 4, Mr. L 5, Dimentio 6,
 * Bonechill 7, Count Bleck after the last). Thirteen Pixls and eight bosses: each boss frees the Pixls whose partner
 * is with Mario by its chapter, in Super Paper Mario's own order, where its story pairs them:
 *   Fracktail (its chapter 1's boss): Tippi and Thoreau, the first two Pixls (Goombella's and Koops')
 *   O'Chunks: Fleep (Flurrie's, chapter 2)
 *   Francis (its chapter 3's boss): Carrie, chapter 3's Pixl (Yoshi's)
 *   Mimi (its chapter 2's boss): Slim, chapter 2's Pixl (Vivian's, chapter 4)
 *   Mr. L and his Brobot: Boomer and Thudley (Bobbery's, chapter 5)
 *   Dimentio: Cudge and Dottie (Vivian's second, and Ms. Mowz's: she can join late)
 *   Bonechill (its chapter 7's boss): Barry, chapter 7's Pixl, and Dashell (Koops' and Yoshi's seconds)
 *   Count Bleck: Piccolo and Tiptron, the hidden ones (after the story)
 * A boss's first win is GSW SPM_BOSSES's bit (it gives its badge too); each Pixl's joining is its own bit, GSWF
 * PIXL_JOINED, set when it joins in either mode, so one met stays met whatever the setting says later. A save from
 * before this (no PIXL_JOIN_SEEN mark) keeps the Pixls it had: those whose partner had joined, marked joined the
 * first time it is played. A file started otherwise (a new game, a test's story jump) is marked with none. */
static const signed char kBossOf[PORT_SPM_PIXLS] = {
    PORT_SPMB_FRACKTAIL, /* Tippi */
    PORT_SPMB_FRACKTAIL, /* Thoreau */
    PORT_SPMB_MRL,       /* Boomer */
    PORT_SPMB_MIMI,      /* Slim */
    PORT_SPMB_MRL,       /* Thudley */
    PORT_SPMB_FRANCIS,   /* Carrie */
    PORT_SPMB_OCHUNKS,   /* Fleep */
    PORT_SPMB_DIMENTIO,  /* Cudge */
    PORT_SPMB_DIMENTIO,  /* Dottie */
    PORT_SPMB_BONECHILL, /* Barry */
    PORT_SPMB_BONECHILL, /* Dashell */
    PORT_SPMB_BLECK,     /* Piccolo */
    PORT_SPMB_BLECK,     /* Tiptron */
};
_Static_assert(PORT_GSWF_PIXL_JOINED_LAST - PORT_GSWF_PIXL_JOINED_FIRST + 1 == PORT_SPM_PIXLS,
               "one PIXL_JOINED flag a Pixl: save_words.h");

static int joinSetting(const int** at, const char* key, int def) {
    if (*at == NULL) {
        *at = portSettingsDeclare(key, def, 0, 1); /* (spm_bosses.cpp's; declared here too for headless) */
    }
    return *at != NULL ? **at : def;
}

int portSpmBossBeaten(int boss) {
    if (gp == NULL || boss < 0 || boss >= PORT_SPMB_COUNT) {
        return 0;
    }
    return (swByteGet(PORT_GSW_SPM_BOSSES_FIRST) >> boss) & 1;
}

int portSpmPixlJoinByBoss(void) {
    /* (from the start over it; the bosses off: nothing to beat, so with their partners) */
    static const int *sJoin, *sAll, *sBosses;
    return joinSetting(&sJoin, "spm_pixl_join", 1) != 0 && joinSetting(&sAll, "spm_pixl_met_all", 0) == 0 &&
           joinSetting(&sBosses, "spm_bosses", 1) != 0;
}

int portSpmPixlBoss(int which) {
    return which >= 1 && which <= PORT_SPM_PIXLS ? kBossOf[which - 1] : -1;
}

int portSpmPixlMet(int which) {
    return gp != NULL && which >= 1 && which <= PORT_SPM_PIXLS && swGet(PORT_GSWF_PIXL_JOINED_FIRST + which - 1);
}

int portSpmBossPixls(int boss, int out[2]) {
    int i, n = 0;
    for (i = 1; i <= PORT_SPM_PIXLS && n < 2; i++) {
        if (kBossOf[i - 1] == boss) {
            out[n++] = i;
        }
    }
    return n;
}

int portSpmBossBrings(int boss, int out[2]) {
    int all[2], i, n = 0;
    const int count = portSpmBossPixls(boss, all);
    if (!portSpmPixlJoinByBoss() || !portSpmPixlPartyOn() || portSpmBossBeaten(boss)) {
        return 0;
    }
    for (i = 0; i < count; i++) {
        if (!portSpmPixlMet(all[i])) {
            out[n++] = all[i];
        }
    }
    return n;
}

static int sFileLoaded; /* a save just loaded: its first look may find Pixls it had before */

void portSpmPixlFileLoaded(void) {
    sFileLoaded = 1;
}

/* host's partner with Mario (joined, not away; Ms. Mowz's slot not Watt's alone) */
static int hostWith(int host) {
    const PouchData* pouch = pouchGetPtr();
    return pouch != NULL && host >= 1 && host <= 7 && (pouch->partyData[host].flags & POUCH_PARTY_FLAG_JOINED) &&
           !(pouch->partyData[host].flags & POUCH_PARTY_FLAG_AWAY) && !portPm64SlotStandIn(host);
}

#define JOIN_NOTICES PORT_SPM_PIXLS
static int sJoinQ[JOIN_NOTICES], sJoinN; /* "<Pixl> joined too!" to tell, in order */

/* each frame: a save's first look, then each Pixl's joining marked (and, won from its boss, queued to tell) */
static void joinFrame(void) {
    int i;
    const int seq = seqGetSeq();
    if (seq == SEQ_TITLE || seq == SEQ_LOAD || seq == SEQ_GAME_OVER || seq == SEQ_LOGO) {
        sJoinN = 0; /* (a file left: what it queued isn't for the next one) */
        sFileLoaded = seq == SEQ_LOAD; /* (the file select: a save comes from it, or a new game) */
        return;
    }
    if (gp == NULL || seq != SEQ_GAME || gp->inBattle || pouchGetPtr() == NULL || portReplayActive() ||
        (portStateSyncOn() && !portStateSyncCoopHost()) || portPm64JoinHeld()) {
        return; /* (an online guest's world is the host's; a lent loadout's partners aren't joined) */
    }
    if (!swGet(PORT_GSWF_PIXL_JOIN_SEEN_FIRST)) {
        swSet(PORT_GSWF_PIXL_JOIN_SEEN_FIRST);
        for (i = 1; i <= PORT_SPM_PIXLS && sFileLoaded; i++) {
            if (hostWith(kPixls[i - 1].host)) {
                swSet(PORT_GSWF_PIXL_JOINED_FIRST + i - 1);
            }
        }
        printf("[pixl] join: this file's first look%s\n",
               sFileLoaded ? ": a save from before, its partners' Pixls kept as joined" : " (no save loaded): none kept");
        fflush(stdout);
    }
    sFileLoaded = 0;
    if (!portSpmPixlPartyOn()) {
        return;
    }
    for (i = 1; i <= PORT_SPM_PIXLS; i++) {
        const int byBoss = portSpmPixlJoinByBoss();
        if (portSpmPixlMet(i) || !hostWith(kPixls[i - 1].host) || (byBoss && !portSpmBossBeaten(kBossOf[i - 1])) ||
            portPcApLocked(PORT_PCAP_PIXL, i)) {
            continue;
        }
        swSet(PORT_GSWF_PIXL_JOINED_FIRST + i - 1);
        printf("[pixl] join: %s joins with partner %d%s\n", portSpmPixlName(i), kPixls[i - 1].host,
               byBoss ? ", its boss beaten" : "");
        fflush(stdout);
        /* (with its partner or from the start: the partners' own notices as before; won from its boss: told) */
        if (byBoss && sJoinN < JOIN_NOTICES) {
            sJoinQ[sJoinN++] = i;
        }
    }
}

/* A Pixl standing in an unrecruited partner's slot (Dottie in Ms. Mowz's: members_pc.c's standInFrame) joins here:
 * joinFrame passes over that slot (hostWith: her partner hasn't joined), so its joining was never marked nor told.
 * Marked once, logged, and told ("Dottie joined too!") unless the Pixls are with you from the start: no partner's
 * own joining tells it, as Watt's in the same slot is told (portPm64JoinFrame). */
void portSpmPixlStandInJoin(int which) {
    static const int *sAll;
    int byBoss;
    if (gp == NULL || which < 1 || which > PORT_SPM_PIXLS || portSpmPixlMet(which) || portReplayActive() ||
        (portStateSyncOn() && !portStateSyncCoopHost())) {
        return;
    }
    byBoss = portSpmPixlJoinByBoss();
    swSet(PORT_GSWF_PIXL_JOINED_FIRST + which - 1);
    printf("[pixl] join: %s joins into partner %d's slot (not recruited)%s\n", portSpmPixlName(which),
           kPixls[which - 1].host, byBoss ? ", its boss beaten" : "");
    fflush(stdout);
    if ((byBoss || joinSetting(&sAll, "spm_pixl_met_all", 0) == 0) && sJoinN < JOIN_NOTICES) {
        sJoinQ[sJoinN++] = which;
    }
}

/* which's place among its partner's Pixls (1..): spm_pixl_on_<host>'s value for it */
static int rankOn(int which) {
    int i, k = 0;
    for (i = 0; i < which; i++) {
        k += kPixls[i].host == kPixls[which - 1].host;
    }
    return k;
}

void portSpmPixlWear(int host, int which) {
    char key[24];
    int* v;
    const int k = which >= 1 && which <= PORT_SPM_PIXLS && kPixls[which - 1].host == host ? rankOn(which) : 0;
    if (host < 1 || host > 7) {
        return;
    }
    portSpmPixlDeclare();
    snprintf(key, sizeof(key), "spm_pixl_on_%d", host);
    if ((v = portSettingsFind(key)) != NULL && *v != k) {
        *v = k; /* (written to settings.txt by the once-a-second save, as a preset's change is) */
        printf("[spm] Pixl party: %s %d (%s)\n", key, k, k > 0 ? portSpmPixlName(which) : "the partner itself");
        fflush(stdout);
    }
}

int portPartnerLookNow(int host) {
    int worn, m;
    if (portMemberOwnLooksOn()) {
        return 0; /* (the Party tab's Thousand-Year Door page: each partner as itself, members.h) */
    }
    if (host >= 1 && host <= 7 && portStateSyncCoopHostWorn(host, &worn)) {
        /* (the host's worn word, members.h's codes: 1..8 a PM64 partner, 9..21 a Pixl, 22..27 Luigi's partner) */
        return worn >= PORT_SL_WORN_CODE(1) && worn < PORT_SL_WORN_CODE(PORT_SL_FRIENDS)
                   ? PORT_LOOK_LUIGI + worn - PORT_SL_WORN_CODE(0)
               : worn > 8 && worn - 8 <= PORT_SPM_PIXLS ? PORT_LOOK_PIXL + worn - 8
               : worn > 0 && worn < PM64_PARTNER_COUNT && portPm64PartnerHost(worn) == host ? worn
                                                                                       : 0;
    }
    m = portMemberWorn(host);
    if (m >= PORT_MEMBER_PM64_FIRST && m < PORT_MEMBER_PIXL_FIRST) {
        return portMemberPm64(m);
    }
    if (m >= PORT_MEMBER_PIXL_FIRST && m < PORT_MEMBER_LUIGI_FIRST) {
        return PORT_LOOK_PIXL + portMemberPixl(m);
    }
    if (m >= PORT_MEMBER_LUIGI_FIRST && m < PORT_MEMBER_COUNT) {
        return PORT_LOOK_LUIGI + portMemberLuigi(m); /* (one of Luigi's partners, port/superluigi.h) */
    }
    return 0;
}

int portPartnerLooks(int host, int* looks, int max) {
    int n = 0, i;
    if (host < 1 || host > 7 || max < 1) {
        return 0;
    }
    if (!portPm64SlotStandIn(host)) {
        looks[n++] = 0; /* (Watt alone in Ms. Mowz's slot: no her to go back to, her wear of 0 is refused) */
    }
    for (i = 1; i < PM64_PARTNER_COUNT && n < max; i++) {
        if (portPm64PartnersActive() && portPm64PartnerHost(i) == host && portPm64PartnerAvailable(i)) {
            looks[n++] = i;
        }
    }
    for (i = 1; i <= PORT_SPM_PIXLS && n < max; i++) {
        if (kPixls[i - 1].host == host && portSpmPixlAvailable(i)) {
            looks[n++] = PORT_LOOK_PIXL + i;
        }
    }
    return n;
}

int portPartnerLookNext(int host) {
    int looks[PORT_LOOKS_MAX], n, i, now, at = 0;
    if (host < 1 || host > 7) {
        return -1;
    }
    n = portPartnerLooks(host, looks, PORT_LOOKS_MAX);
    if (n < 2) {
        return -1;
    }
    now = portPartnerLookNow(host);
    for (i = 0; i < n; i++) {
        if (looks[i] == now) {
            at = i;
        }
    }
    return looks[(at + 1) % n];
}

void portPartnerLookWear(int host, int look) {
    int m;
    if (host < 1 || host > 7 || look < 0) {
        return;
    }
    if (look != 0 && look <= PORT_LOOK_LUIGI) {
        portLuigiPartnerWear(host, 0); /* (another look in the place: Luigi's partner there steps out) */
    }
    if (look == 0) {
        m = host;
    } else if (look > PORT_LOOK_LUIGI) {
        /* one of Luigi's partners (port/superluigi.h): his own member, on his place only */
        m = look - PORT_LOOK_LUIGI < PORT_SL_FRIENDS ? portMemberOfLuigi(look - PORT_LOOK_LUIGI) : 0;
        if (m > 0 && !portMemberAvailable(m)) {
            m = 0;
        }
    } else if (look > PORT_LOOK_PIXL) {
        m = portMemberOfPixl(look - PORT_LOOK_PIXL);
    } else {
        m = portMemberOfPm64(look);
    }
    if (m > 0 && portMemberEngine(m) == host) {
        portMemberWear(m);
    }
}

const char* portPartnerLookName(int host, int look) {
    if (look > PORT_LOOK_LUIGI && look - PORT_LOOK_LUIGI < PORT_SL_FRIENDS) {
        return portMemberGameName(portMemberOfLuigi(look - PORT_LOOK_LUIGI)); /* (Luigi's partner's, translated) */
    }
    if (look > PORT_LOOK_PIXL && look - PORT_LOOK_PIXL <= PORT_SPM_PIXLS) {
        return portSpmPixlName(look - PORT_LOOK_PIXL);
    }
    if (look > 0 && look < PM64_PARTNER_COUNT) {
        return portPm64PartnerGameName(look);
    }
    return portSpmPartnerName(host); /* (the partner's own: Yoshi's given name) */
}

int portSpmPixlWheelChoice(int arg, int current) {
    const int which = arg - PORT_PIXL_WHEEL_BASE;
    const PouchData* pouch = pouchGetPtr();
    int host;
    if (!portSpmPixlAvailable(which) || pouch == NULL) {
        return -1;
    }
    host = kPixls[which - 1].host;
    if (!(pouch->partyData[host].flags & POUCH_PARTY_FLAG_JOINED) || (pouch->partyData[host].flags & POUCH_PARTY_FLAG_AWAY)) {
        return -1;
    }
    portLuigiPartnerWear(host, 0); /* (Luigi's partner in the place steps out for the Pixl) */
    portPartnerLookWear(host, PORT_LOOK_PIXL + which);
    printf("[pixl] wheel: %s in partner %d's place\n", portSpmPixlName(which), host);
    fflush(stdout);
    return host != current ? host : -1;
}

/* --- telling the player they have them ("How do I get Pixl partners? Why is it so hard to figure
   out?"). The Pixls are on once Super Paper Mario is linked (pixls.cpp) and each wears its partner's place by
   default, so once one is with the player (linked, and its partner joined) the field says so, once ever. */
int portSpmPixlsWithYou(void) {
    int i, n = 0;
    if (!portSpmPixlPartyOn() || pouchGetPtr() == NULL || gp == NULL || gp->currentMapName[0] == '\0') {
        return -1;
    }
    for (i = 1; i <= PORT_SPM_PIXLS; i++) {
        n += portSpmPixlAvailable(i) != 0;
    }
    return n;
}

/* TODO(discover): post through portDiscoverReady("pixls") (common/discover_pc.c, the discoverability lead's
   registry: one "ready" notice style, turned off in Tips) once it lands; until then, this one function. */
/* the partners some Pixl of which is ready to wear their place now (bit host): its partner joined, its lesson done */
static int hostsReady(void) {
    int i, bits = 0;
    for (i = 1; i <= PORT_SPM_PIXLS; i++) {
        if (portSpmPixlAvailable(i)) {
            bits |= 1 << kPixls[i - 1].host;
        }
    }
    return bits;
}

/* Once ever, "The Pixls are here!"; then once per partner, when its Pixls become ready (playtest2, vulpixfox 11-25:
 * "now pixls arent joining at all", then "suddenly I do have tippi and tiptron"): a joined partner stays itself
 * through its lesson and after it (portSpmPixlJustJoined), so its Pixls arrive later than the partner does and no
 * Pixl takes the place by itself: the field says when and how. "pixls_told_hosts": bit host told, bit 0 seeded (a
 * player told before this, with partners joined already: those count as told, never a run of notices on a load). */
void portSpmPixlsNoticeFrame(void) {
    enum { QUIET = 90, SHOWN = 420, SEEDED = 1 };
    static int *sTold, *sHosts;
    static int sQuiet, sLeft, sHost;
    const int ok = gp != NULL && !gp->inBattle && portPartnerWheelFieldFree() && !portReplayActive() &&
                     !(portStateSyncOn() && !portStateSyncCoopHost()); /* (an online guest: the host's Pixls) */
    int ready, h;
    if (sTold == NULL) {
        sTold = portSettingsDeclare("pixls_told", 0, 0, 1);
        sHosts = portSettingsDeclare("pixls_told_hosts", 0, 0, 255);
    }
    joinFrame();
    /* a Pixl won from its boss: "<Pixl> joined too!" with the windows' sound, as a Paper Mario 64 partner's, one at
       a time at a calm moment and before its partner's "A Pixl can take ..." (which follows it, saying how) */
    {
        enum { JOIN_SHOWN = 210 }; /* (3.5 s, as the PM64 partners') */
        static int sJoinLeft, sJoinWho, sJoinQuiet;
        if (sJoinLeft > 0 || (sJoinN > 0 && sLeft == 0)) {
            if (sJoinLeft == 0) {
                if (!ok || ++sJoinQuiet < QUIET) {
                    sJoinQuiet = ok ? sJoinQuiet : 0;
                    return;
                }
                sJoinQuiet = 0;
                sJoinWho = sJoinQ[0];
                memmove(sJoinQ, sJoinQ + 1, sizeof(sJoinQ[0]) * (size_t)(--sJoinN));
                sJoinLeft = JOIN_SHOWN;
                printf("[pixl] notice: %s joined too\n", portSpmPixlName(sJoinWho));
                fflush(stdout);
            }
            if (ok) {
                char id[24], line[160];
                sJoinLeft--;
                snprintf(id, sizeof(id), "pixljoin%d", sJoinWho); /* (each its own window: it opens with the sound) */
                snprintf(line, sizeof(line), portTrGame("%s joined too!"), portSpmPixlName(sJoinWho));
                portUiPostNotice(id, PORT_UI_AT_TOP, PORT_UI_SOUND, line);
            }
            return;
        }
    }
    if (sLeft > 0) {
        if (ok) {
            const int touch = portUiTouchOn();
            sLeft--;
            /* the touch controls on (a phone, a tablet): a tap on the Party tab's Pixls row, else the button */
            if (sHost == 0) {
                portUiPostNotice("pixls_here", PORT_UI_AT_TOP, 0,
                                 portTrGame(touch ? "The Pixls are here! To have one take a partner's place, tap "
                                                    "the Pixls row on the Party tab."
                                                  : "The Pixls are here! To have one take a partner's place, press "
                                                    "{Y} on the Party tab."));
            } else {
                char line[256];
                snprintf(line, sizeof(line),
                         portTrGame(touch ? "A Pixl can take %s's place now. To switch, tap the Pixls row on the "
                                            "Party tab."
                                          : "A Pixl can take %s's place now. To switch, press {Y} on the Party tab."),
                         portSpmPartnerName(sHost));
                portUiPostNotice("pixls_here", PORT_UI_AT_TOP, 0, line);
            }
        }
        return;
    }
    if (sTold == NULL || sHosts == NULL || !ok || portSpmPixlsWithYou() < 0) {
        sQuiet = 0;
        return;
    }
    ready = hostsReady();
    if (!(*sHosts & SEEDED)) {
        *sHosts |= SEEDED | (*sTold != 0 ? ready : 0);
    }
    for (h = 1; h <= 7 && *sTold != 0; h++) {
        if ((ready & (1 << h)) && !(*sHosts & (1 << h)) && portSpmPixlOnHost(h) != 0) {
            *sHosts |= 1 << h; /* (a Pixl worn there already: nothing to tell) */
        }
    }
    ready &= ~*sHosts;
    if (ready == 0) {
        sQuiet = 0;
        return;
    }
    if (++sQuiet < QUIET) {
        return; /* (a moment of the field first: not over a room's first frames) */
    }
    sQuiet = 0;
    sLeft = SHOWN;
    if (*sTold == 0) {
        sHost = 0;
        *sTold = 1; /* (saved with the next once-a-second save: never again for this player) */
        *sHosts |= ready;
        printf("[pixl] notice: the Pixls are here (%d with you, %s)\n", portSpmPixlsWithYou(),
               portUiTouchOn() ? "touch" : "buttons");
    } else {
        for (sHost = 1; sHost <= 7 && !(ready & (1 << sHost)); sHost++) {
        }
        *sHosts |= 1 << sHost;
        printf("[pixl] notice: a Pixl can take partner %d's place now (%s)\n", sHost,
               portUiTouchOn() ? "touch" : "buttons");
    }
    fflush(stdout);
}

static int letter(unsigned char c) {
    return (c >= 'A' && c <= 'Z') || (c >= 'a' && c <= 'z');
}

const char* portSpmPixlMenuText(int host, const char* text) {
    static char out[1024];
    const char* pixl = text != NULL && host >= 1 && host <= 7 ? portSpmPixlMenuName(host) : NULL;
    const char* name = pixl != NULL ? portSpmPartnerName(host) : NULL;
    const size_t nl = name != NULL ? strlen(name) : 0, pl = pixl != NULL ? strlen(pixl) : 0;
    const char* p = text;
    size_t o = 0;
    int swapped = 0;
    if (nl == 0 || strstr(text, name) == NULL) {
        return text;
    }
    while (*p != '\0' && o + 1 < sizeof(out)) {
        if (!strncmp(p, name, nl) && (p == text || !letter((unsigned char)p[-1])) &&
            !letter((unsigned char)p[nl]) && o + pl + 1 < sizeof(out)) {
            memcpy(out + o, pixl, pl);
            o += pl;
            p += nl;
            swapped = 1;
            continue;
        }
        if (portTextCharLen(p) == 2 && o + 2 < sizeof(out)) {
            out[o++] = *p++; /* (a name never starts on a second byte: the JP release's Shift-JIS, and Paper Cut's
                                own letters on every release, whose second bytes are letters, font_ext.h) */
        }
        out[o++] = *p++;
    }
    out[o] = '\0';
    if (swapped && *p == '\0') {
        static const char* said PORT_HOST_DATA;
        if (said != text) { /* (once a line: the menus ask each frame) */
            said = text;
            printf("[spm] Pixl %s: named in a menu line about partner %d's place\n", pixl, host);
        }
        return out;
    }
    return text; /* (too long for out: the line as it is) */
}

int portSpmPixlMovesCustom(void) {
    int h, m;
    for (h = 1; h <= 7; h++) {
        const int which = pixlFor(h, 1);
        if (which > 0 && pixlHasMoves(which)) {
            return 1;
        }
        for (m = 0; which > 0 && m < PORT_SPM_PIXL_MOVE_SLOTS; m++) {
            if (kPixls[which - 1].moves[m].weapon != NULL) {
                return 1;
            }
        }
    }
    return 0;
}

/* --- the moves: the battle menu's partner list (battle_seq_command.c, after the partner's own list is made) */

void portSpmPixlMoves(struct BattleCommand* cmd, int from, int* num, int unitKind) {
    const PixlParty* px;
    int i, which;
    if (cmd == NULL || num == NULL || unitKind < UNIT_GOOMBELLA || unitKind > UNIT_MS_MOWZ) {
        return;
    }
    which = pixlFor(BattleTransPartyId((BattleUnitType)unitKind), 1);
    if (which == 0) {
        return;
    }
    if (pixlMovesV2(which, cmd, from, num)) {
        return; /* (Pixls v2: its own four, pixl_battle_pc.c) */
    }
    px = &kPixls[which - 1];
    for (i = from; i < *num && i - from < PORT_SPM_PIXL_MOVE_SLOTS; i++) {
        const PixlMove* m = &px->moves[i - from];
        if (m->weapon != NULL) {
            cmd->weapon[i].weapon = m->weapon;
            cmd->weapon[i].enabled = 0;
            cmd->weapon[i].disableReason = 0;
        }
        if (m->name != NULL) {
            cmd->weapon[i].name = msgSearch(m->name);
        }
    }
}

/* --- the models: each Pixl's given to the game once (spm_models_pc.c), from the frame only */

static struct {
    int done;   /* given to the game */
    int failed; /* couldn't be (not tried again) */
    char as[80];
} sModels[PORT_SPM_PIXLS];

static int install(int which) {
    char why[200];
    if (which < 1 || which > PORT_SPM_PIXLS || sModels[which - 1].failed) {
        return 0;
    }
    if (sModels[which - 1].done) {
        return 1;
    }
    if (!portSpmModelInstall(kPixls[which - 1].file, sModels[which - 1].as, sizeof(sModels[which - 1].as), why,
                             sizeof(why))) {
        printf("[spm] Pixl %s: not given to the game: %s\n", portSpmPixlName(which), why);
        fflush(stdout);
        sModels[which - 1].failed = 1;
        return 0;
    }
    sModels[which - 1].done = 1;
    return 1;
}

/* --- the Pixls' animation speed
 *
 * Super Paper Mario's Pixls beat and flutter fast: Tippi's wings beat 4 times a second standing (S_2: 60 frames, 4
 * beats), 5 walking and nearly 7 running; Piccolo's, Carrie's, Cudge's and Slim's wings 6 to 7.5 standing and walking
 * and 15 running. The game's animation driver plays them at exactly that speed (SPM's files are TTYD's format and
 * clock: its Goomba's loops are frame for frame TTYD's; nothing ticks twice), and on a model the size of Mario's head
 * under TTYD's camera that reads as a blur, Tippi's beat not seen at all (a playtest: "too fast or don't
 * have enough frames"; as the PM64 partners, 4f9396f53). So their stand and move loops (S_, W_, R_, N_, T_: idle,
 * walk, run, the tattle and talk) play at PORT_SPM_PIXL_LOOP_RATE, and a loop whose beat would still be over in fewer
 * than PORT_SPM_PIXL_BEAT drawn frames (3.3 a second) slower again, to that (portSpmPixlLoopRate; never under a
 * quarter). The driver's Hermite in-betweens fill the frames between keys, every beat still at its full reach. A
 * move's own animation (a script's override, an A_/M_/O_ row, anything played once) keeps SPM's timing: the battle
 * scripts time their hits to it. And a loop never begins again when another takes over: the stand, walk and run
 * loops each hold whole beats (Tippi's 4 in 60, 48 and 36 frames), so the next goes on from the same point of its own
 * (portSpmPixlSetAnim). */
int portSpmPixlLoopSlowed(const char* name, int loops) {
    return loops && name != NULL && name[0] != '\0' && strchr("SWRNT", name[0]) != NULL && name[1] == '_';
}

/* its beats a loop: the turns (two a beat) of the rotation that swings furthest, read at the keys (a key's deltas:
   an index step and a value in 1/16, as animPoseMain applies them) */
#define BEAT_NODES 2048
static int loopBeats(const AnimationPoseData* d, const AnimData* a) {
    static float v[BEAT_NODES], was[BEAT_NODES], lo[BEAT_NODES], hi[BEAT_NODES];
    static signed char dir[BEAT_NODES];
    static short turns[BEAT_NODES];
    const unsigned n = d->bufferNodeNum;
    unsigned i;
    int k, j, g, c, best = -1;
    if (n == 0 || n > BEAT_NODES || a->keyframes == NULL || a->nodeDeltas == NULL || d->groups == NULL) {
        return 1;
    }
    memset(v, 0, sizeof(float) * n);
    memset(lo, 0, sizeof(float) * n);
    memset(hi, 0, sizeof(float) * n);
    memset(dir, 0, n);
    memset(turns, 0, sizeof(short) * n);
    for (k = 0; k < a->keyframeCount; k++) {
        const AnimKeyframe* kf = &a->keyframes[k];
        const u8* e = a->nodeDeltas + kf->nodeStart * 4;
        memcpy(was, v, sizeof(float) * n);
        for (j = 0, i = 0; j < kf->nodeCount && i < n; j++, e += 4) {
            i += e[0];
            if (i < n) {
                v[i] += (float)(s8)e[1] * 0.0625f;
            }
        }
        for (i = 0; i < n; i++) {
            const float dv = v[i] - was[i];
            if (fabsf(dv) > 0.05f) {
                const signed char sg = dv > 0.0f ? 1 : -1;
                turns[i] += dir[i] != 0 && sg != dir[i];
                dir[i] = sg;
            }
            lo[i] = fminf(lo[i], v[i]);
            hi[i] = fmaxf(hi[i], v[i]);
        }
    }
    for (g = 0; g < d->groupCount; g++) {
        for (c = 6; c < 9; c++) {
            const int at = d->groups[g].nodeId + c;
            if (at >= 0 && (unsigned)at < n && (best < 0 || hi[at] - lo[at] > hi[best] - lo[best])) {
                best = at;
            }
        }
    }
    return best < 0 || turns[best] < 2 ? 1 : (turns[best] + 1) / 2;
}

float portSpmPixlLoopRate(const struct AnimationPoseData* d, int anim) {
    /* (a few remembered: each read through once; by its place and shape, a pool's freed file's place reused) */
    static struct {
        const AnimData* a;
        s32 keys, nodes;
        float end, rate;
    } sKnown[64];
    static int sNext;
    const AnimData* a;
    float len, rate;
    int i;
    if (d == NULL || anim < 0 || anim >= d->animCount || (a = d->anims[anim].data) == NULL || a->loopInfo == NULL ||
        !portSpmPixlLoopSlowed(d->anims[anim].name, *(const s32*)a->loopInfo != 0)) {
        return 1.0f;
    }
    for (i = 0; i < 64; i++) {
        if (sKnown[i].a == a && sKnown[i].keys == a->keyframeCount && sKnown[i].nodes == a->nodeDeltaCount &&
            sKnown[i].end == a->loopInfo[2]) {
            return sKnown[i].rate;
        }
    }
    len = a->loopInfo[2] - a->loopInfo[1];
    rate = PORT_SPM_PIXL_LOOP_RATE;
    if (len > 0.0f) {
        const float beat = len / (float)loopBeats(d, a); /* (frames a beat at SPM's speed) */
        rate = fminf(rate, beat / PORT_SPM_PIXL_BEAT);
        rate = rate < 0.25f ? 0.25f : rate;
    }
    sKnown[sNext].a = a;
    sKnown[sNext].keys = a->keyframeCount;
    sKnown[sNext].nodes = a->nodeDeltaCount;
    sKnown[sNext].end = a->loopInfo[2];
    sKnown[sNext].rate = rate;
    sNext = (sNext + 1) % 64;
    return rate;
}

/* the animation pose plays now (NULL none); *loops whether it loops */
static const AnimTableEntry* animNow(int pose, int* loops) {
    const AnimationPose* p = animPoseGetAnimPosePtr(pose);
    AnimationPoseData* d = animPoseGetAnimBaseDataPtr(pose);
    const AnimTableEntry* e;
    if (p == NULL || d == NULL || p->animId < 0 || p->animId >= d->animCount) {
        return NULL;
    }
    e = &d->anims[p->animId];
    if (e->data == NULL || e->data->loopInfo == NULL) {
        return NULL;
    }
    *loops = *(const s32*)e->data->loopInfo != 0;
    return e;
}

/* the frames pose's clock reads now, as animPoseMain reads it */
static float clockNow(const AnimationPose* p) {
    return 60.0f * (float)(u64)(animTimeGetTime(p->type) - p->localTime) / 1000.0f * p->localTimeRate;
}

/* where pose's loop is now, 0..1 of it; -1 not a loop */
static float loopPhase(int pose) {
    int loops = 0;
    const AnimTableEntry* e = animNow(pose, &loops);
    float len, at;
    if (e == NULL || !loops) {
        return -1.0f;
    }
    len = e->data->loopInfo[2] - e->data->loopInfo[1];
    at = clockNow(animPoseGetAnimPosePtr(pose)) - e->data->loopInfo[1];
    return len <= 0.0f || at < 0.0f ? 0.0f : fmodf(at, len) / len;
}

/* the rate pose's animation plays at for its partner's hostRate: slowed if it's a stand or move loop and plain (not a
   script's override) */
static float pixlRateFor(int pose, float hostRate, int plain) {
    const AnimationPose* p = animPoseGetAnimPosePtr(pose);
    return plain && p != NULL ? hostRate * portSpmPixlLoopRate(animPoseGetAnimBaseDataPtr(pose), p->animId) : hostRate;
}

void portSpmPixlRate(int pose, float hostRate, int plain) {
    AnimationPose* p = animPoseGetAnimPosePtr(pose);
    float r;
    if (p == NULL) {
        return;
    }
    r = pixlRateFor(pose, hostRate, plain);
    if (p->localTimeRate == r) {
        return;
    }
    if (p->localTimeRate > 0.0f && r > 0.0f) {
        /* (the driver's clock is the time since the start times the rate: kept at the frame it's at, not jumped) */
        animPoseSetLocalTime(pose, clockNow(p) / r);
    }
    p->localTimeRate = r;
}

void portSpmPixlSetAnim(int pose, const char* anim, float hostRate, int plain) {
    AnimationPose* p = animPoseGetAnimPosePtr(pose);
    int wasLoop = 0, loops = 0;
    const AnimTableEntry* was;
    const AnimTableEntry* now;
    float at;
    if (p == NULL) {
        return;
    }
    was = animNow(pose, &wasLoop);
    at = plain && was != NULL && portSpmPixlLoopSlowed(was->name, wasLoop) ? loopPhase(pose) : -1.0f;
    animPoseSetAnim(pose, anim, TRUE);
    p->localTimeRate = pixlRateFor(pose, hostRate, plain);
    now = animNow(pose, &loops);
    if (at > 0.0f && now != NULL && portSpmPixlLoopSlowed(now->name, loops) && p->localTimeRate > 0.0f) {
        /* (one loop to another: on from the same point of the new one, never from its start mid-beat) */
        const float len = now->data->loopInfo[2] - now->data->loopInfo[1];
        animPoseSetLocalTime(pose, (now->data->loopInfo[1] + at * len) / p->localTimeRate);
    }
}

/* --- the look */

#define STANDS 6
static struct {
    int source1; /* the partner's pose + 1 (0: none) */
    int pose1;   /* the Pixl's + 1 */
    int which;
    int field;   /* the field partner's (else a battle unit's) */
    char anim[32];
    char want[40]; /* the partner's animation it was for (+held: Koops' shell carrying) */
    unsigned stepped;
    int fx;        /* Pixls v2: the PixlAnimMap's motion on top (pixl.h) */
    int once;      /* Pixls v2: a script's once-played override (held at its end) */
    int ovr;       /* Pixls v2: a script's override playing (SPM's own timing: never slowed, never carried) */
} sStand[STANDS];

/* The rate rows (pixlrate_*, tools/port/gen_pixlrate_rows.py): each stand-in's stand and move loop, once a Pixl and
 * place (field, battle) each, watched over its first whole loop as drawn (from wherever it began): how many
 * retraces the loop took against its length at its rate ("on time"), and its beat: the rotation that swings
 * furthest, how often it turns back (two turns a beat), its reach and its biggest step a drawn frame. A beat over in
 * fewer than RATE_BEAT drawn frames reads as a blur at a Pixl's size: "seen" else "BLUR" (Tippi's wings at SPM's own
 * speed: 15, 12 and 9; Piccolo's 10 and 8). */
#define RATE_CH 96
#define RATE_BEAT 16.0f /* (the loops are made 18: PORT_SPM_PIXL_BEAT, a margin for the count) */
static struct {
    int pose1, animId, n; /* n: rotation channels watched */
    unsigned from, last;  /* the retraces the watch began at and was last stepped at */
    float loop;           /* loopTime as the watch began */
    float prev[RATE_CH], lo[RATE_CH], hi[RATE_CH], step[RATE_CH];
    signed char dir[RATE_CH];
    short turns[RATE_CH];
} sRate[STANDS + 1]; /* (the last: the Following Pixl's, spm_pixls_pc.c) */
static uint32_t sRateTold[PORT_SPM_PIXLS][3];

/* kind: 0 a battle stand-in, 1 the field partner's, 2 the Following Pixl beside Mario */
static void rateWatch(int s, int which, int kind, int pose, int plain) {
    static const char* const kKind[3] = {"battle", "field", "follow"};
    AnimationPose* p = animPoseGetAnimPosePtr(pose);
    AnimationPoseData* d = animPoseGetAnimBaseDataPtr(pose);
    int loops = 0, g, c;
    const AnimTableEntry* e = animNow(pose, &loops);
    const float* nodes;
    if (s < 0 || s > STANDS || kind < 0 || kind > 2 || p == NULL || e == NULL || which < 1 || which > PORT_SPM_PIXLS || p->animId >= 32 ||
        !plain || !portSpmPixlLoopSlowed(e->name, loops) || p->nodes == NULL || d->groups == NULL ||
        (sRateTold[which - 1][kind] >> p->animId & 1u)) {
        sRate[s].pose1 = 0;
        return;
    }
    nodes = (const float*)p->nodes;
    if (sRate[s].pose1 != pose + 1 || sRate[s].animId != p->animId || sRate[s].last + 1 != gp->retraceCount) {
        /* (watched from here, wherever in the loop it is, for one whole loop: from a carried point too) */
        sRate[s].pose1 = pose + 1;
        sRate[s].animId = p->animId;
        sRate[s].n = 0;
        sRate[s].loop = p->loopTime;
        sRate[s].last = sRate[s].from = gp->retraceCount;
        for (g = 0; g < d->groupCount && sRate[s].n + 3 <= RATE_CH; g++) {
            for (c = 0; c < 3; c++) {
                const int k = sRate[s].n++;
                sRate[s].prev[k] = sRate[s].lo[k] = sRate[s].hi[k] = nodes[d->groups[g].nodeId + 6 + c];
                sRate[s].step[k] = 0.0f;
                sRate[s].dir[k] = 0;
                sRate[s].turns[k] = 0;
            }
        }
        return;
    }
    sRate[s].last = gp->retraceCount;
    for (g = 0, c = 0; g < d->groupCount && c + 3 <= sRate[s].n; g++) {
        int a;
        for (a = 0; a < 3; a++, c++) {
            const float v = nodes[d->groups[g].nodeId + 6 + a], dv = v - sRate[s].prev[c];
            if (fabsf(dv) > 0.05f) {
                const signed char sg = dv > 0.0f ? 1 : -1;
                if (sRate[s].dir[c] != 0 && sg != sRate[s].dir[c]) {
                    sRate[s].turns[c]++;
                }
                sRate[s].dir[c] = sg;
            }
            sRate[s].step[c] = fmaxf(sRate[s].step[c], fabsf(dv));
            sRate[s].lo[c] = fminf(sRate[s].lo[c], v);
            sRate[s].hi[c] = fmaxf(sRate[s].hi[c], v);
            sRate[s].prev[c] = v;
        }
    }
    if (p->loopTime >= sRate[s].loop + 1.0f) {
        /* (a whole loop played: told) */
        const unsigned took = gp->retraceCount - sRate[s].from;
        const float len = e->data->loopInfo[2] - e->data->loopInfo[1];
        const float want = len / (p->localTimeRate > 0.0f ? p->localTimeRate : 1.0f);
        int best = 0, beats;
        float perBeat;
        for (c = 1; c < sRate[s].n; c++) {
            if (sRate[s].hi[c] - sRate[s].lo[c] > sRate[s].hi[best] - sRate[s].lo[best]) {
                best = c;
            }
        }
        beats = sRate[s].turns[best] < 2 ? 1 : (sRate[s].turns[best] + 1) / 2;
        perBeat = (float)took / (float)beats;
        printf("[spm] Pixl %s: rate: %s %s loop %.0f frames in %u retraces (%.2fx, %s), %d beat%s, a beat %.1f drawn "
               "frames (%s), reach %.0f, biggest step %.1f\n",
               portSpmPixlName(which), kKind[kind], e->name, len, took,
               len / (took > 0 ? (float)took : 1.0f), fabsf((float)took - want) <= 2.0f ? "on time" : "OFF", beats,
               beats == 1 ? "" : "s", perBeat, perBeat >= RATE_BEAT ? "seen" : "BLUR",
               sRate[s].hi[best] - sRate[s].lo[best], sRate[s].step[best]);
        fflush(stdout);
        sRateTold[which - 1][kind] |= 1u << p->animId;
        sRate[s].pose1 = 0;
    }
}

void portSpmPixlFollowRateWatch(int pose, int which) {
    rateWatch(STANDS, which, 2, pose, 1);
}

static int sPoolFull; /* a stand-in couldn't be made for want of room: the partner is drawn as itself meanwhile */

static int standValid(int s) {
    AnimationPose* p;
    const int w = sStand[s].which;
    if (sStand[s].pose1 == 0 || sStand[s].source1 == 0 || w < 1 || w > PORT_SPM_PIXLS || !sModels[w - 1].done) {
        return 0;
    }
    p = animPoseGetAnimPosePtr(sStand[s].pose1 - 1);
    return (p->flags & ANIM_POSE_FLAG_USED) &&
           !strcmp(animPoseGetAnimBaseDataPtr(sStand[s].pose1 - 1)->fileName, sModels[w - 1].as);
}

static void standFree(int s) {
    if (standValid(s)) {
        animPoseRelease(sStand[s].pose1 - 1);
    }
    memset(&sStand[s], 0, sizeof(sStand[s]));
}

/* the battle's partner unit (Mario's side, not Mario) one of whose parts is poseId */
static int partyPose(int poseId) {
    BattleWork* wp = _battleWorkPointer;
    int i;
    if (wp == NULL || gp == NULL || !gp->inBattle) {
        return 0;
    }
    for (i = 0; i < BATTLE_UNIT_MAX; i++) {
        const BattleUnit* unit = BattleGetUnitPtr(wp, i);
        const BattleUnitPart* part;
        if (unit == NULL || unit->alliance != 0 || unit->currentKind == UNIT_MARIO) {
            continue;
        }
        for (part = unit->parts; part != NULL; part = part->nextPart) {
            if (part->poseId == poseId) {
                return 1;
            }
        }
    }
    return 0;
}

/* --- a co-op player's companion as a Pixl (portSpmPixlSlotLook, by party slot): > 0 that Pixl, -1 none, 0 as before
   (the partner out with Mario its place's, any other entry none) */
static signed char sSlotPixl[PORT_PARTY_SLOTS];

void portSpmPixlSlotLook(int slot, int which) {
    const int v = which < 0 ? -1 : which <= PORT_SPM_PIXLS ? which : 0;
    if (slot < 0 || slot >= PORT_PARTY_SLOTS || sSlotPixl[slot] == v) {
        return;
    }
    sSlotPixl[slot] = (signed char)v;
    if (v > 0) {
        printf("[spm] Pixl %s: on party slot %d, a co-op player's own (a copy: nobody's place)\n", portSpmPixlName(v),
               slot);
        fflush(stdout);
    }
}

/* the partner (1..7) a party entry is, its follower form too (a co-op player's companion); 0 another */
static int entryPartner(const PartyEntry* party) {
    int id = party->currentMemberId;
    if (id >= PARTY_MEMBER_GOOMBELLA_FOLLOWER && id <= PARTY_MEMBER_MS_MOWZ_FOLLOWER) {
        id = id - PARTY_MEMBER_GOOMBELLA_FOLLOWER + PARTY_MEMBER_GOOMBELLA;
    }
    return id >= PARTY_MEMBER_GOOMBELLA && id <= PARTY_MEMBER_MS_MOWZ ? id : 0;
}

/* the field party entry whose pose poseId is (a party slot's: never an NPC on a partner's model): the partner out
   with Mario (*own 1) or another (a co-op player's companion, the story's follower); NULL none */
static PartyEntry* fieldParty(int poseId, int* own) {
    int slot;
    *own = 0;
    if (poseId < 0 || gp == NULL || gp->inBattle || marioGetPtr() == NULL) {
        return NULL;
    }
    for (slot = 0; slot < PORT_PARTY_SLOTS; slot++) {
        PartyEntry* party = partyGetPtr(slot);
        if (party != NULL && party->paperAnimGroup == poseId) {
            *own = slot == marioGetPartyId();
            return party;
        }
    }
    return NULL;
}

/* the Pixl a field entry of partner host is drawn as: its slot's own (a co-op player's pick, or a co-op guest's word
   from the host's game), else for the partner out with Mario its place's; 0 none */
static int entryPixl(const PartyEntry* party, int own, int host) {
    const int slot = party->currentSlotId;
    const int look = slot >= 0 && slot < PORT_PARTY_SLOTS ? sSlotPixl[slot] : 0;
    if (entryPartner(party) != host || look < 0) {
        return 0;
    }
    if (look > 0) {
        return kPixls[look - 1].host == host && portSpmPixlAvailable(look) ? look : 0;
    }
    return own ? pixlFor(host, 0) : 0;
}

/* --- an online co-op guest's ghosts of the host's companions (statesync_ghost_pc.c): a ghost pose drawn as the Pixl
   the host's word names (portSpmPixlGhostStandIn), asked each frame it is drawn; a ghost's ask lapses two frames on */
#define GHOSTS 4
static struct {
    int pose1, which;
    unsigned frame;
} sGhostPixl[GHOSTS];

/* the Pixl a ghost pose was asked as (lately), 0 none */
static int ghostPixl(int poseId) {
    int i;
    for (i = 0; i < GHOSTS && gp != NULL; i++) {
        if (sGhostPixl[i].pose1 == poseId + 1 && gp->retraceCount - sGhostPixl[i].frame <= 2u) {
            return sGhostPixl[i].which;
        }
    }
    return 0;
}

/* the Pixl standing in for pose poseId, 0 none; its place: host, the partner (0: not a place: neither a field party
   entry of that partner, a battle partner unit's part nor a ghost asked as a Pixl), field (a field entry's or a
   ghost's) and own (the partner out with Mario's, or a battle unit's; 0 a co-op player's companion, a ghost, another
   entry) */
static int placePixl(int poseId, int* host, int* field, int* own) {
    const AnimationPose* src;
    const PartyEntry* party;
    int model, ghost;
    *field = 0;
    *own = 1;
    *host = 0;
    if (poseId < 0) {
        return 0;
    }
    src = animPoseGetAnimPosePtr(poseId);
    if (!(src->flags & ANIM_POSE_FLAG_USED) || src->typeFlags != 0) {
        return 0;
    }
    model = hostOfModel(animPoseGetAnimBaseDataPtr(poseId)->fileName);
    if (model == 0) {
        return 0;
    }
    if ((ghost = ghostPixl(poseId)) != 0) {
        *field = 1;
        *own = 0;
        if (kPixls[ghost - 1].host != model || !portSpmPixlPartyOn()) {
            return 0;
        }
        *host = model;
        return ghost;
    }
    if ((party = fieldParty(poseId, own)) != NULL) {
        *field = 1;
        if (entryPartner(party) != model) {
            return 0;
        }
        *host = model;
        return entryPixl(party, *own, model);
    }
    *own = 1;
    if (!partyPose(poseId)) {
        return 0;
    }
    *host = model;
    return pixlFor(model, 1);
}

/* the kind of a partner's animation: the letter before its number, with or without "_" between, and after a
   digit for a second set (PKR_W_1, W_1, A_4A, PWD_A1_1, PKR_2A_1 Goombella's Tattle: W, W, A, A, A), 0 none */
static char kindOf(const char* name) {
    const char* p;
    for (p = name; *p != '\0'; p++) {
        if (p[0] >= 'A' && p[0] <= 'Z' &&
            (p == name || p[-1] == '_' ||
             (p[-1] >= '0' && p[-1] <= '9' && (p - 1 == name || p[-2] == '_') && p[1] == '_')) &&
            ((p[1] == '_' && p[2] >= '0' && p[2] <= '9') || (p[1] >= '0' && p[1] <= '9'))) {
            return p[0];
        }
    }
    return 0;
}

static const char* pixlAnim(AnimationPoseData* d, const char* file, const char* want, int* fallback) {
    const char kind = kindOf(want);
    size_t a;
    int i, k;
    *fallback = 0;
    for (a = 0; a < sizeof(kOwn) / sizeof(kOwn[0]); a++) {
        const char* found;
        if (!strcmp(kOwn[a].file, file) && !strcmp(kOwn[a].want, want) &&
            (found = portCosmeticFindAnim(d, kOwn[a].pixl)) != NULL) {
            return found;
        }
    }
    for (a = 0; a < sizeof(kAlias) / sizeof(kAlias[0]); a++) {
        if (kAlias[a].kind != kind) {
            continue;
        }
        for (k = 0; k < 3 && kAlias[a].pixl[k] != NULL; k++) {
            const char* found;
            if (!strcmp(kAlias[a].pixl[k], "A_*")) {
                for (i = 0; i < d->animCount; i++) {
                    if (!strncmp(d->anims[i].name, "A_", 2)) {
                        return d->anims[i].name;
                    }
                }
            } else if ((found = portCosmeticFindAnim(d, kAlias[a].pixl[k])) != NULL) {
                return found;
            }
        }
    }
    *fallback = 1;
    {
        const char* s = portCosmeticFindAnim(d, "S_1");
        return s != NULL ? s : d->animCount > 0 ? d->anims[0].name : NULL;
    }
}

#define WANTS 4
static int sWant1[WANTS]; /* battle partners' poses + 1 whose stand-ins are to be loaded */
static int sWants;
static int sSized; /* the Pixl whose size was last said */
static int sRideSaid; /* Mario's ride on the Pixl in Yoshi's place said (till he gets off) */

/* Goombella's Tattle in the field: Tippi (or Tiptron) over to the one tattled and back (draw only) */
#define TATTLE_FRAMES 300
#define TATTLE_ABOVE 62.0f
static struct {
    int frames;       /* left by the one tattled */
    const float* of;  /* its position (its NPC entry's: the NPC table is the game's, never freed) */
    float k;          /* 0 at Goombella's place .. 1 by the one tattled */
} sTattle;

int portSpmPixlPartyTattle(const float* xyz) {
    const PartyEntry* party;
    int which;
    if (xyz == NULL || gp == NULL || gp->inBattle || (party = partyGetPtr(marioGetPartyId())) == NULL ||
        party->currentMemberId != HOST_GOOMBELLA || (which = pixlFor(HOST_GOOMBELLA, 0)) == 0) {
        return 0;
    }
    sTattle.frames = TATTLE_FRAMES;
    sTattle.of = xyz;
    printf("[spm] Pixl %s: in Goombella's place, over to the one tattled (%.0f, %.0f, %.0f)\n",
           portSpmPixlName(which), xyz[0], xyz[1], xyz[2]);
    fflush(stdout);
    return 1;
}

/* the Tattle's move (world units, added to the partner's place; up is how high the Pixl floats over it): eased
   out and back */
static void tattleMove(const PartyEntry* party, float up, float move[3]) {
    const MarioWork* mario = marioGetPtr();
    float tx, ty, tz, k;
    if (sTattle.k <= 0.0f || sTattle.of == NULL || mario == NULL) {
        return;
    }
    k = sTattle.k * sTattle.k * (3.0f - 2.0f * sTattle.k);
    /* by its head, on Mario's side of it */
    tx = sTattle.of[0] + (mario->position.x < sTattle.of[0] ? -14.0f : 14.0f);
    ty = sTattle.of[1] + TATTLE_ABOVE;
    tz = sTattle.of[2] + 10.0f;
    move[0] = (tx - party->position.x) * k;
    move[1] = (ty - (party->position.y + party->dispOfs.y + up)) * k;
    move[2] = (tz - party->position.z) * k;
}

/* the Pixls that fly (their idle a hover): their middle at least this high over the place (model units; the
   draw's scale 2 makes it the world's 34, by Mario's head) */
#define FLY_MID 17.0f
static int flies(int which) {
    return which == PIXL_TIPPI || which == PIXL_TIPTRON || which == PIXL_FLEEP || which == PIXL_PICCOLO ||
           which == PIXL_DASHELL;
}

static int standIn(int poseId, float* scale, float* lift, float move[3], int* field) {
    AnimationPose* src;
    AnimationPose* dst;
    AnimationPoseData* sd;
    AnimationPoseData* dd;
    PartyEntry* party = NULL;
    unsigned t;
    int s, pose, host, which, own = 1;
    float hs, hd;

    move[0] = move[1] = move[2] = 0.0f;
    *field = 0;
    if (poseId < 0 || gp == NULL) {
        return -1;
    }
    src = animPoseGetAnimPosePtr(poseId);
    if (src->paperId != -1 || src->typeFlags != 0) {
        /* a paper form (a picture of the pose, or Vivian's shadow, a model of its own): never the partner's
           (portSpmPixlPartyStandIn draws nothing for it in a Pixl's place) */
        return -1;
    }
    sd = animPoseGetAnimBaseDataPtr(poseId);
    host = hostOfModel(sd->fileName);
    if (host == 0) {
        return -1;
    }
    if ((which = ghostPixl(poseId)) != 0) {
        /* (an online co-op guest's ghost of the host's companion, as the host's word names it: drawn only) */
        if (kPixls[which - 1].host != host || !portSpmPixlPartyOn()) {
            return -1;
        }
        own = 0;
        *field = 1;
    } else if ((party = fieldParty(poseId, &own)) != NULL) {
        /* (a co-op player's companion, own 0: its slot's Pixl; the rides and Tattle are the partner out with
           Mario's alone, its own field ability players 3's and 4's X: pixlCompanionPress) */
        if ((which = entryPixl(party, own, host)) == 0) {
            return -1;
        }
        *field = 1;
    } else if (gp->inBattle && partyPose(poseId)) {
        /* (its host's own: the move scripts' looks, pixlBtlAnim. fieldParty above cleared own on its way out, so
           a battle never played a move's animation and every pixlBtlAnimWait ran out its cap: a Pixl's command
           came seconds after the target, playtest1) */
        own = 1;
        if ((which = pixlFor(host, 1)) == 0) {
            return -1;
        }
    } else {
        return -1;
    }
    if (sModels[which - 1].failed) {
        return -1; /* (couldn't be given to the game: the partner as itself) */
    }
    for (s = 0; s < STANDS && sStand[s].source1 != poseId + 1; s++) {
    }
    if (s == STANDS || !standValid(s) || sStand[s].which != which) {
        /* made at the next frame's start (portSpmPixlPartyFrame): never while drawing; the field partner's is
           made ahead, so this is a room's or a battle's first frame: nothing drawn rather than the partner, unless
           the pool had no room (then the partner, rather than nothing for good) */
        if (!*field) {
            int w;
            for (w = 0; w < sWants && sWant1[w] != poseId + 1; w++) {
            }
            if (w == sWants && sWants < WANTS) {
                sWant1[sWants++] = poseId + 1;
            }
        }
        return sPoolFull ? -1 : PORT_SPM_PIXL_HIDDEN;
    }
    pose = sStand[s].pose1 - 1;
    dst = animPoseGetAnimPosePtr(pose);
    dd = animPoseGetAnimBaseDataPtr(pose);
    /* following the partner's animation, once a frame */
    t = gp->retraceCount + 1;
    /* (an in-between frame at a high refresh rate: posed at that moment and put back after, never latched; the
       next real frame, same retrace, steps it: latched there, a 120 Hz screen froze it, Tippi) */
    if (portInterpInBetween()) {
        animPoseMain(pose);
    } else if (sStand[s].stepped != t) {
        char want[40];
        snprintf(want, sizeof(want), "%s%s", animPoseGetCurrentAnim(poseId)->name,
                 *field && own && host == HOST_KOOPS && party->work.nokonoko.heldItem != NULL ? "+held" : "");
        const char* v2 = NULL;
        int v2fx = 0, v2ovr = 0;
        sStand[s].stepped = t;
        if ((own ? pixlAnimFor(host, !*field, want, &v2, &v2fx, &v2ovr)
                 : party != NULL ? pixlCompanionAnimFor(party, which, want, &v2, &v2fx, &v2ovr)
                                 : pixlAnimOf(which, want, &v2, &v2fx)) &&
            v2 != NULL && portCosmeticFindAnim(dd, v2) != NULL) {
            /* (Pixls v2: a script's override or the Pixl's own map: its key the override, so it restarts) */
            if (v2ovr) {
                snprintf(want, sizeof(want), "=%s%s", v2, v2ovr == 2 ? "!" : "");
            }
        } else {
            if (v2ovr == 2 && v2 != NULL) {
                /* (a once-played look the model lacks: nothing to wait for, so the script that waits on it goes
                   on at once rather than at pixlBtlAnimWait's cap) */
                static char sMissing[40];
                char key[40];
                snprintf(key, sizeof(key), "%d %s", which, v2);
                if (strcmp(sMissing, key) != 0) {
                    snprintf(sMissing, sizeof(sMissing), "%s", key);
                    printf("[spm] Pixl %s: its model has no %s: the move goes on without it\n",
                           portSpmPixlName(which), v2);
                    fflush(stdout);
                }
                if (own) {
                    pixlAnimEnded(host, !*field);
                } else if (party != NULL) {
                    pixlCompanionAnimEnded(party);
                }
            }
            v2 = NULL;
            v2fx = 0;
            v2ovr = 0;
        }
        if (strcmp(sStand[s].want, want) != 0) {
            int fallback = 0;
            const char* anim = v2 != NULL ? portCosmeticFindAnim(dd, v2) : pixlAnim(dd, kPixls[which - 1].file, want, &fallback);
            sStand[s].fx = v2fx;
            sStand[s].once = v2ovr == 2;
            sStand[s].ovr = v2ovr != 0;
            if (v2ovr && anim != NULL) {
                strcpy(sStand[s].anim, ""); /* (an override always plays from its start) */
            }
            snprintf(sStand[s].want, sizeof(sStand[s].want), "%s", want);
            if (fallback) {
                printf("[spm] Pixl %s: %s played as %s (no alias: the fallback)\n", portSpmPixlName(which), want,
                       anim != NULL ? anim : "nothing");
                fflush(stdout);
            } else if (*field && anim != NULL && !strncmp(anim, "A_", 2)) {
                /* (its ability, as the partner's field ability or a scene plays it: the rows' check) */
                printf("[spm] Pixl %s: %s in the field as %s\n", portSpmPixlName(which), want, anim);
                fflush(stdout);
            }
            if (anim != NULL && strcmp(sStand[s].anim, anim) != 0) {
                portSpmPixlSetAnim(pose, anim, src->localTimeRate, !sStand[s].ovr);
                snprintf(sStand[s].anim, sizeof(sStand[s].anim), "%s", anim);
                /* (what it plays, for the animation rows: pixlanim_*, tools/port/gen_pixlanim_rows.py) */
                printf("[spm] Pixl %s: %s %s plays %s\n", portSpmPixlName(which), *field ? "field" : "battle", want,
                       anim);
                fflush(stdout);
            }
        }
        portSpmPixlRate(pose, src->localTimeRate, !sStand[s].ovr); /* (its stand and move loops slowed) */
        if (sStand[s].once && animPoseGetLoopTimes(pose) >= 1.0f) {
            dst->localTimeRate = 0.0f; /* (held on its last frame; the script waits on it: pixlBtlAnimWait) */
            if (own) {
                pixlAnimEnded(host, !*field);
            } else {
                pixlCompanionAnimEnded(party); /* (a co-op companion's ability's) */
            }
        }
        animPoseMain(pose);
        rateWatch(s, which, *field ? 1 : 0, pose, !sStand[s].ovr);
    }
    /* the paper turn as the partner's */
    dst->flags = (dst->flags & ~(ANIM_POSE_FLAG_PERA | ANIM_POSE_FLAG_INSTANT_TURN)) |
                 (src->flags & (ANIM_POSE_FLAG_PERA | ANIM_POSE_FLAG_INSTANT_TURN));
    dst->peraRotY = src->peraRotY;
    dst->rotationY = src->rotationY;
    dst->peraTargetRotY = src->peraTargetRotY;
    dst->scaleZFlip = src->scaleZFlip;
    /* its own size (Super Paper Mario's proportions, a Pixl about Mario's head; the game
       draws battle and field models alike), floating with its middle at the partner's */
    *scale = 1.0f;
    hs = sd->bboxMax.y - sd->bboxMin.y;
    hd = dd->bboxMax.y - dd->bboxMin.y;
    *lift = hs > hd && hd > 0.0f ? (sd->bboxMin.y + hs * 0.5f) - (dd->bboxMin.y + hd * 0.5f) : 0.0f;
    if (*lift < 0.0f || *lift > 100.0f) {
        *lift = 0.0f;
    }
    if (flies(which) && !(*field && own && pixlFieldRunning() == which) &&
        !(*field && !own && pixlCompanionPlaced(party))) {
        /* a flying Pixl at its flight height, its middle by Mario's head as in Super Paper Mario (Flurrie's in
           TTYD), never at a ground partner's middle (Tippi in Goombella's place sat in the grass: playtest1); its
           field ability places it itself (Tippi's Pointer: TP_HIGH) */
        const float mid = dd->bboxMin.y + hd * 0.5f;
        if (*lift + mid < FLY_MID) {
            *lift = FLY_MID - mid;
        }
    }
    if (*field && own && host == HOST_YOSHI && yoshiGetStatus() != 0 && marioGetPtr() != NULL) {
        /* ridden, in Yoshi's place. The model's units are the party's draw scale (party.c: 2 times its scale)
           below the world's. Mario's position on the ride is the floor he stands on (party_yoshi.c only lifts his
           drawing: dispOfs2). Carrie carries him (Super Paper Mario's board): her bottom on that floor, her field
           code's hover over it, his feet on her board's top (pixl_carrie_pc.c seat: his dispOfs2). (Her top at his
           position put the whole board under the floor: a tester's "Carrie goes through the floor".)
           Dashell flies over his head: his top at Mario's position, his field code's lift (overHead) on top. */
        const float k = 2.0f * (party->scale.y > 0.0f ? party->scale.y : 1.0f);
        const float originY = party->position.y + party->dispOfs.y;
        const float pivot = which == PIXL_CARRIE ? dd->bboxMin.y : dd->bboxMax.y;
        float up = (marioGetPtr()->position.y - originY) / k - pivot;
        *lift = up < -50.0f ? -50.0f : up > 100.0f ? 100.0f : up;
        if (!sRideSaid) {
            sRideSaid = 1;
            printf("[spm] Pixl %s: Mario rides it (%s), drawn %.0f up\n", portSpmPixlName(which),
                   animPoseGetCurrentAnim(poseId)->name, *lift);
            fflush(stdout);
        }
    }
    if (*field && own && host == HOST_GOOMBELLA) {
        tattleMove(party, *lift * 2.0f * (party->scale.y > 0.0f ? party->scale.y : 1.0f), move);
    }
    if (sSized != which) {
        sSized = which;
        printf("[spm] Pixl %s: its own size (%.0f high, the partner %.0f), floating %.0f up\n", portSpmPixlName(which),
               hd, hs, *lift);
        fflush(stdout);
    }
    return pose;
}

/* The drawn-model check ("the Pixl changes into a different Pixl mid-move"): for each partner
   pose a Pixl stands in for, what was drawn for it this frame (the Pixl's model, nothing, or the partner's own), and
   a log line whenever that changes from a Pixl's model to anything else on the next frame: another model, the
   partner itself, or a frame of nothing. The battle and field rows fail on it ("drawn-model change"). */
#define DRAWN 8
static struct {
    int source1;
    unsigned frame;
    char source[32]; /* the partner model the pose was (a swap reuses the pose for the next partner: a new start) */
    char model[64];
    char anim[32];
} sDrawn[DRAWN];

static void drawnCheck(int poseId, int ret) {
    char model[64];
    const char* anim;
    unsigned now;
    int d, free1 = -1, field, host, own;
    if (gp == NULL || poseId < 0) {
        return;
    }
    if (ret >= 0) {
        snprintf(model, sizeof(model), "%s", animPoseGetAnimBaseDataPtr(ret)->fileName);
    } else if (ret == PORT_SPM_PIXL_HIDDEN) {
        snprintf(model, sizeof(model), "(nothing)");
    } else if (placePixl(poseId, &host, &field, &own) != 0) {
        snprintf(model, sizeof(model), "%s (the partner itself)", animPoseGetAnimBaseDataPtr(poseId)->fileName);
    } else {
        return; /* (no Pixl's place) */
    }
    now = gp->retraceCount;
    anim = animPoseGetCurrentAnim(poseId) != NULL ? animPoseGetCurrentAnim(poseId)->name : "?";
    for (d = 0; d < DRAWN; d++) {
        if (sDrawn[d].source1 == poseId + 1) {
            break;
        }
        if (free1 < 0 && (sDrawn[d].source1 == 0 || now - sDrawn[d].frame > 60)) {
            free1 = d;
        }
    }
    if (d == DRAWN) {
        if (free1 < 0) {
            return;
        }
        d = free1;
        sDrawn[d].source1 = poseId + 1;
        sDrawn[d].model[0] = '\0';
    } else if (strcmp(sDrawn[d].source, animPoseGetAnimBaseDataPtr(poseId)->fileName) != 0) {
        /* (another partner on the same pose now: a swap, not a change mid-move) */
    } else if (now - sDrawn[d].frame <= 2 && !strncmp(sDrawn[d].model, "spm_", 4) &&
               strcmp(sDrawn[d].model, model) != 0 && strcmp(model, "(nothing)") != 0) {
        /* (a frame of nothing is the hard rule's answer, portSpmPixlPartyStandIn: not a change of who is drawn) */
        printf("[spm] Pixl drawn-model change: partner pose %d (%s) drawn as %s in %s, then as %s in %s\n", poseId,
               animPoseGetAnimBaseDataPtr(poseId)->fileName, sDrawn[d].model, sDrawn[d].anim, model, anim);
        fflush(stdout);
    }
    sDrawn[d].frame = now;
    snprintf(sDrawn[d].source, sizeof(sDrawn[d].source), "%s", animPoseGetAnimBaseDataPtr(poseId)->fileName);
    snprintf(sDrawn[d].model, sizeof(sDrawn[d].model), "%s", model);
    snprintf(sDrawn[d].anim, sizeof(sDrawn[d].anim), "%s", anim);
}

/* the Pixl wearing the place pose poseId is drawn in (a field party entry: the partner out with Mario, a co-op
   player's companion as its own; a battle partner unit's part or piece), 0 none: whatever its pose is doing (a
   paper form too) */
static int pixlPlace(int poseId) {
    const PartyEntry* party;
    int host, own;
    if (poseId < 0 || gp == NULL || !(animPoseGetAnimPosePtr(poseId)->flags & ANIM_POSE_FLAG_USED) ||
        (host = hostOfModel(animPoseGetAnimBaseDataPtr(poseId)->fileName)) == 0) {
        return 0;
    }
    if ((own = ghostPixl(poseId)) != 0) {
        return kPixls[own - 1].host == host && portSpmPixlPartyOn() ? own : 0;
    }
    if ((party = fieldParty(poseId, &own)) != NULL) {
        return entryPixl(party, own, host);
    }
    return gp->inBattle && partyPose(poseId) ? pixlFor(host, 1) : 0;
}

int portSpmPixlPartyFx(int poseId, float mtx[3][4]) {
    int field, host, own, s;
    if (!portAnimGamePool()) {
        return 0;
    }
    placePixl(poseId, &host, &field, &own);
    if (host == 0) {
        return 0;
    }
    for (s = 0; s < STANDS && sStand[s].source1 != poseId + 1; s++) {
    }
    if (!own) {
        /* a co-op player's companion: its own field ability's motion only (pixlCompanionPress), no script's */
        int mine;
        const PartyEntry* party = field ? fieldParty(poseId, &mine) : NULL;
        return party != NULL && !mine ? pixlCompanionLookMtx(party, s < STANDS ? sStand[s].fx : 0, mtx) : 0;
    }
    return pixlLookMtx(host, !field, s < STANDS ? sStand[s].fx : 0, mtx);
}

/* Tippi and Tiptron: Super Paper Mario's models, their wings spread across the model's x, their fronts +z, made to
   be seen from the front and turned as they fly (the other Pixls are drawn at the partner's turn, as paper is). A
   quarter turn less the paper turn (the old fix, for a rest pose whose closed wings were a hairline from the front)
   was undone by the draw, which turns a paper pose by its camera-facing turn, not by peraRotY: in battle (peraRotY
   90) she flew edge-on, a sliver facing away ("Tippi is backwards", playtest1). Now the whole turn is worked out from
   what the camera sees: her front toward the camera, turned SIDE_TURN degrees the way the partner's own model faces
   on screen (a TTYD model unturned faces -x), so her wings show and she faces the foes; any mirror in the place's
   matrix undone (a mirrored model shows its back) */
#define SIDE_TURN 40.0f
int portSpmPixlPartyTurn(int poseId, float (*mtx)[4], float rotY, float out[3][4]) {
    const CameraEntry* cam;
    const AnimationPose* own;
    int field, host, which, mine, a, b;
    float ang, flip, ca, sa, hm[3], hw[3], B[3][3], det, face, dx, dz, s, c, n, vx, vz;
    if (poseId < 0 || !portAnimGamePool() ||
        ((which = placePixl(poseId, &host, &field, &mine)) != PIXL_TIPPI && which != PIXL_TIPTRON) ||
        (cam = camGetCurPtr()) == NULL) {
        return 0;
    }
    own = animPoseGetAnimPosePtr(poseId);
    /* the partner's own facing on screen: its model's front (-x) through its draw's turn and mirror */
    if (own->flags & ANIM_POSE_FLAG_PERA) {
        ang = own->rotationY;
        flip = own->scaleZFlip == -1.0f ? -1.0f : 1.0f;
    } else {
        ang = rotY;
        flip = 1.0f;
    }
    ca = cosf(ang * 0.017453292f);
    sa = sinf(ang * 0.017453292f);
    hm[0] = -ca;
    hm[1] = 0.0f;
    hm[2] = sa * flip;
    for (a = 0; a < 3; a++) {
        hw[a] = mtx[a][0] * hm[0] + mtx[a][1] * hm[1] + mtx[a][2] * hm[2];
    }
    face = cam->view[0][0] * hw[0] + cam->view[0][1] * hw[1] + cam->view[0][2] * hw[2] >= 0.0f ? 1.0f : -1.0f;
    /* B: the view's turn of the place's matrix */
    for (a = 0; a < 3; a++) {
        for (b = 0; b < 3; b++) {
            B[a][b] = cam->view[a][0] * mtx[0][b] + cam->view[a][1] * mtx[1][b] + cam->view[a][2] * mtx[2][b];
        }
    }
    det = B[0][0] * (B[1][1] * B[2][2] - B[1][2] * B[2][1]) - B[0][1] * (B[1][0] * B[2][2] - B[1][2] * B[2][0]) +
          B[0][2] * (B[1][0] * B[2][1] - B[1][1] * B[2][0]);
    /* where her front is to point, in the view (x right, +z toward the camera) */
    dx = face * sinf(SIDE_TURN * 0.017453292f);
    dz = cosf(SIDE_TURN * 0.017453292f);
    /* her front turned by t about y is (sin t, 0, cos t), seen as v = s * B's x + c * B's z: v made along (dx, dz) */
    s = -(B[0][2] * dz - B[2][2] * dx);
    c = B[0][0] * dz - B[2][0] * dx;
    n = sqrtf(s * s + c * c);
    if (n < 1e-4f) {
        s = 0.0f; /* (looking straight down: unturned) */
        c = 1.0f;
    } else {
        s /= n;
        c /= n;
    }
    vx = s * B[0][0] + c * B[0][2];
    vz = s * B[2][0] + c * B[2][2];
    if ((vx * dx + vz * dz) * (det < 0.0f ? -1.0f : 1.0f) < 0.0f) {
        s = -s; /* (the mirror undone below turns her front round) */
        c = -c;
    }
    /* out = Ry(t), then the mirror undone in her own space (z) */
    memset(out, 0, sizeof(float) * 12);
    out[0][0] = c;
    out[0][2] = s;
    out[1][1] = 1.0f;
    out[2][0] = -s;
    out[2][2] = c;
    if (det < 0.0f) {
        out[0][2] = -out[0][2];
        out[2][2] = -out[2][2];
    }
    {
        static unsigned sSaid PORT_HOST_DATA; /* (a log's: not put back with the game) */
        const unsigned key = (unsigned)(which * 4 + field * 2 + (face > 0.0f) + 1);
        if (sSaid != key) {
            sSaid = key;
            printf("[spm] Pixl %s: %s, wings shown, facing %s%s\n", portSpmPixlName(which),
                   field ? "field" : "battle", face > 0.0f ? "right" : "left", det < 0.0f ? " (mirror undone)" : "");
            fflush(stdout);
        }
    }
    return 1;
}

int portSpmPixlGhostStandIn(int poseId, int which, float* scale, float* lift, float move[3]) {
    int i, slot = -1, field = 0;
    if (poseId < 0 || gp == NULL || which < 1 || which > PORT_SPM_PIXLS || !portSpmPixlPartyOn() ||
        !portAnimGamePool()) {
        return -1;
    }
    for (i = 0; i < GHOSTS; i++) {
        if (sGhostPixl[i].pose1 == poseId + 1) {
            slot = i;
            break;
        }
        if (slot < 0 && (sGhostPixl[i].pose1 == 0 || gp->retraceCount - sGhostPixl[i].frame > 2u)) {
            slot = i;
        }
    }
    if (slot < 0) {
        return -1;
    }
    if (sGhostPixl[slot].pose1 != poseId + 1 || sGhostPixl[slot].which != which) {
        printf("[spm] Pixl %s: a co-op guest's ghost of the host's companion drawn as it (pose %d)\n",
               portSpmPixlName(which), poseId);
        fflush(stdout);
    }
    sGhostPixl[slot].pose1 = poseId + 1;
    sGhostPixl[slot].which = which;
    sGhostPixl[slot].frame = gp->retraceCount;
    return portSpmPixlPartyStandIn(poseId, scale, lift, move, &field);
}

int portSpmPixlPartyStandIn(int poseId, float* scale, float* lift, float move[3], int* field) {
    int ret;
    if (!portAnimGamePool()) {
        return -1; /* (the places and stand-ins are the game's pool's poses; the Party tab's are sMenu's) */
    }
    ret = standIn(poseId, scale, lift, move, field);
    if (ret == -1 && pixlPlace(poseId) != 0) {
        /* the hard rule: in a Pixl's place the partner is never drawn, not for one frame (a
           paper form, a full pool, a model that couldn't be made): nothing rather than the partner */
        static int sSaid PORT_HOST_DATA; /* (a log's: not put back with the game) */
        if (!sSaid) {
            sSaid = 1;
            printf("[spm] Pixl %s: nothing drawn for partner pose %d (%s, %s) rather than the partner\n",
                   portSpmPixlName(pixlPlace(poseId)), poseId, animPoseGetAnimBaseDataPtr(poseId)->fileName,
                   animPoseGetAnimPosePtr(poseId)->paperId != -1 ? "a paper form" : "no stand-in");
            fflush(stdout);
        }
        ret = PORT_SPM_PIXL_HIDDEN;
    } else if (ret == -1 && poseId >= 0 && gp != NULL && gp->inBattle) {
        /* the check's other half: a partner's model drawn in battle, outside any place this file knows, while a
           Pixl wears that partner's place (a piece of a move drawn some other way): the rows fail on it */
        const char* file = animPoseGetAnimBaseDataPtr(poseId)->fileName;
        const int host = hostOfModel(file);
        static char sSaidFile[32] PORT_HOST_DATA; /* (a log's: not put back with the game) */
        if (host != 0 && pixlFor(host, 1) != 0 && strcmp(sSaidFile, file) != 0) {
            snprintf(sSaidFile, sizeof(sSaidFile), "%s", file);
            printf("[spm] Pixl drawn-model change: partner %d's model %s drawn in battle (pose %d, %s) while %s wears "
                   "the place\n",
                   host, file, poseId,
                   animPoseGetCurrentAnim(poseId) != NULL ? animPoseGetCurrentAnim(poseId)->name : "?",
                   portSpmPixlName(pixlFor(host, 1)));
            fflush(stdout);
        }
    }
    drawnCheck(poseId, ret);
    return ret;
}

/* The partner wheel's preview (port/include/port/wheel_preview.h): Pixl which's own model file, made from the linked
   disc as the field's and the Party tab's are (install); NULL when it can't be */
const char* portSpmPixlModelFile(int which) {
    return which >= 1 && which <= PORT_SPM_PIXLS && install(which) ? sModels[which - 1].as : NULL;
}

/* --- the Pixls' own icons (the HUD showed the partner's face by a Pixl's HP). Super Paper Mario's
   own Pixl icons, read from the player's linked disc (wicon.tpl, its icon sheet: 40x40 RGB5A3 pictures, one a Pixl)
   in memory only, made the partner's faces as the PM64 partners' are (pm64_partner_pc.c portPartnerFaceFromIcon):
   the HUD's partner face with its HP heart (ICON_1A4 ..), and the partner lists' picture (ICON_155 ..: the Party
   page, the battle's partner menus, the item menu's list, the partner wheel). Tiptron has none of its own there:
   Tippi's, made grey (its metal). */
static const short kIcon[PORT_SPM_PIXLS] = {151, 152, 153, 154, 159, 162, 155, 158, 156, 160, 161, 157, 151};

/* (made once a run from the disc and kept outside the save states' sections, PORT_HOST_DATA: the second screen's menu
   puts this file's statics back after each of its frames, and a cache in them was made again every frame there, the
   disc's wicon.tpl read anew each time and the last one never freed: 0.7.0 playtest 3, Android killed the game) */
static unsigned char (*sIconFace)[2][64 * 64 * 4] PORT_HOST_DATA; /* [which][hud], malloc'd once */
static signed char sIconMade[PORT_SPM_PIXLS][2] PORT_HOST_DATA;   /* 1 made, -1 couldn't be */
static int sIconForce; /* portSpmPixlIconForce: k Pixl k's; 0 a list picture's own, the HUD's the one worn; -1 own */

void portSpmPixlIconForce(int which) {
    sIconForce = which < 0 ? -1 : which >= 1 && which <= PORT_SPM_PIXLS ? which : 0;
}

int portSpmPixlIconForced(void) {
    return sIconForce;
}

static uint32_t rd32(const unsigned char* p) {
    return ((uint32_t)p[0] << 24) | ((uint32_t)p[1] << 16) | ((uint32_t)p[2] << 8) | p[3];
}

/* image n of the disc's wicon.tpl as straight RGBA (w x h at most 64 x 64); 1 read */
static int discIcon(int n, unsigned char* rgba, int* w, int* h) {
    static unsigned char* tpl PORT_HOST_DATA;
    static size_t size PORT_HOST_DATA;
    static int tried PORT_HOST_DATA;
    uint32_t count, table, img, fmt, data;
    if (!tried) {
        tried = 1;
        free(tpl); /* (none: read once a run; a read again never keeps the last) */
        tpl = (unsigned char*)portSpmLoad("wicon.tpl", 4u << 20, &size);
    }
    if (tpl == NULL || size < 12 || rd32(tpl) != 0x0020AF30u) {
        return 0;
    }
    count = rd32(tpl + 4);
    table = rd32(tpl + 8);
    if ((uint32_t)n >= count || table + (uint32_t)n * 8 + 8 > size) {
        return 0;
    }
    img = rd32(tpl + table + (uint32_t)n * 8);
    if (img + 12 > size) {
        return 0;
    }
    *h = (int)(((uint32_t)tpl[img] << 8) | tpl[img + 1]);
    *w = (int)(((uint32_t)tpl[img + 2] << 8) | tpl[img + 3]);
    fmt = rd32(tpl + img + 4);
    data = rd32(tpl + img + 8);
    if (*w <= 0 || *h <= 0 || *w > 64 || *h > 64 || data >= size || fmt != GX_TF_RGB5A3 ||
        size - data < (size_t)((*w + 3) / 4 * 4) * (size_t)((*h + 3) / 4 * 4) * 2) {
        return 0;
    }
    return portPm64DecodeTexture(tpl + data, (int)fmt, *w, *h, rgba);
}

/* Tiptron has no icon of its own: Tippi's in grey (its metal) */
static void tiptronGrey(unsigned char* rgba, int count) {
    int i;
    for (i = 0; i < count; i++) {
        unsigned char* p = rgba + (size_t)i * 4;
        const int l = (p[0] * 3 + p[1] * 6 + p[2]) / 10;
        p[0] = p[1] = (unsigned char)(l * 9 / 10);
        p[2] = (unsigned char)(l < 235 ? l + 20 : 255);
    }
}

static unsigned char sIconRgba[64 * 64 * 4] PORT_HOST_DATA; /* (scratch: filled before each use; host, not put back with the game) */
static const void* iconFace(int which, int hud, int* w, int* h);

const void* portSpmPixlIcon(unsigned iconId, int* w, int* h) {
    int host = 0, hud = 0, which;
    if (iconId >= ICON_1A4 && iconId <= ICON_1B0) {
        static const unsigned char kFace[] = {1, 2, 3, 4, 4, 4, 4, 4, 4, 4, 5, 6, 7}; /* (Yoshi's: one a colour) */
        host = kFace[iconId - ICON_1A4];
        hud = 1;
    } else if (iconId >= ICON_155 && iconId <= ICON_161) {
        static const unsigned char kPicture[] = {1, 2, 3, 4, 4, 4, 4, 4, 4, 4, 5, 6, 7};
        host = kPicture[iconId - ICON_155];
    }
    if (host == 0 || gp == NULL || sIconForce < 0) {
        return NULL; /* (sIconForce -1: the partner's own, whatever is worn: a list's TTYD row, a named face) */
    }
    if (sIconForce > 0 && !hud) {
        which = sIconForce; /* (a list's row of that Pixl: the wheel's Pixls, the battle's Change Partner) */
    } else if (!hud) {
        /* a list picture with no Pixl asked for names its partner: hers (run_rules' notices, the open world's items,
           a partner list; the Tactics list's Change Partner row asks for the Pixl out, battle_menu_disp.c) */
        return NULL;
    } else if ((which = pixlFor(host, gp->inBattle)) == 0) {
        return NULL;
    }
    return iconFace(which, hud, w, h);
}

const void* portSpmPixlFace(int which, int* size) {
    int w = 0;
    const void* face = which >= 1 && which <= PORT_SPM_PIXLS ? iconFace(which, 0, &w, &w) : NULL;
    *size = w;
    return face;
}

/* Pixl which's face made from the disc's icon (hud: the HUD's, else the lists' picture), 64 x 64; NULL none */
static const void* iconFace(int which, int hud, int* w, int* h) {
    static PortLogRepeat sRep PORT_HOST_DATA;
    unsigned char* rgba = sIconRgba;
    int iw, ih;
    if (sIconFace == NULL) {
        sIconFace = (unsigned char(*)[2][64 * 64 * 4])calloc(PORT_SPM_PIXLS, sizeof(*sIconFace));
        if (sIconFace == NULL) {
            return NULL;
        }
    }
    if (sIconMade[which - 1][hud] == 0) {
        char line[160];
        sIconMade[which - 1][hud] = -1;
        if (discIcon(kIcon[which - 1], rgba, &iw, &ih)) {
            if (which == PORT_SPM_PIXLS) {
                tiptronGrey(rgba, iw * ih);
            }
            if (portPartnerFaceFromIcon(rgba, iw, ih, hud, sIconFace[which - 1][hud])) {
                sIconMade[which - 1][hud] = 1;
            }
        }
        snprintf(line, sizeof(line), "[spm] Pixl %s: its icon (%s) %s", portSpmPixlName(which),
                 hud ? "the HUD's face" : "the lists' picture",
                 sIconMade[which - 1][hud] > 0 ? "from the disc's wicon.tpl" : "not made: the partner's");
        portLogRepeat(&sRep, line);
    }
    if (sIconMade[which - 1][hud] < 0) {
        return NULL;
    }
    *w = *h = 64;
    return sIconFace[which - 1][hud];
}

int portSpmPixlSticker(int which, int size, unsigned char* rgba) {
    unsigned char icon[64 * 64 * 4];
    int iw = 0, ih = 0;
    if (which < 1 || which > PORT_SPM_PIXLS || !discIcon(kIcon[which - 1], icon, &iw, &ih)) {
        return 0;
    }
    if (which == PORT_SPM_PIXLS) {
        tiptronGrey(icon, iw * ih);
    }
    return portStickerFromPicture(icon, iw, ih, size, rgba);
}

/* --- the Start menu's Party tab's help: what the Pixl does in its partner's place (the partner's field ability, in
   the Pixl's words). The Pixl's own name is the window's title, so the line doesn't name it (nor the partner: Yoshi's
   is the one given). In kPixls' order. */
static const char* const kHelp[PORT_SPM_PIXLS] = {
    "A rainbow butterfly Pixl who knows a lot. Press {X} and she flies over to tell you about who's nearby.",
    "A Pixl with a grabbing hand. Press {X} to send him out to hit switches and bring back things out of reach.",
    "A Pixl who is a bomb. Press {X} to set him down and blow up cracked walls.",
    "A thin Pixl who slips out of sight. Press {X} to turn sideways: stand still and foes pass you by, or slip through thin gaps.",
    "A heavy Pixl who lands hard. Press {X} to pound posts in and shake cracked walls down.",
    "A Pixl Mario can ride. Press {X} to climb on and hover over spikes, water and gaps.",
    "A Pixl who flips what's in front of you. Press {X} to flip over paper covers, hidden panels and foes.",
    "A Pixl shaped like a hammer. Press {X} to smash big blocks your hammer can't break.",
    "A tiny Pixl who makes Mario small. Press {X} to fit through tiny doors.",
    "A spiky Pixl who guards Mario. Press {X} for a ring of spikes that hits switches and fetches things out of reach.",
    "A Pixl who makes Mario fast. Press {X} to ride: faster, and over gaps.",
    "A Pixl who plays music. Press {X} to play: foes nearby fall asleep and paper covers blow away.",
    "Tippi's other look, with a metal wing. Press {X} and it flies over to tell you about who's nearby.",
};

#ifdef PORT_MODS
/* The linked disc's own how-to for the Pixl (its Pixl menu's msg_fairy_<kind>, port/include/port/spm_lines.h), where
 * what it says holds here (curated, as Tippi's tattles are: Thoreau, Boomer, Slim, Thudley, Cudge, Dottie, Piccolo;
 * the others' SPM lines tell of moves that work otherwise here, Tippi's of the Wii pointer), in the menu language
 * when the disc has it (a US disc: English; a European one: English, German, French, Spanish, Italian; a Japanese
 * one: Japanese, on the JP release only: the game's encoding must be the disc's). Its button icon (Wii's 1) becomes
 * the partner button's ({X}), its other tags go. UTF-8 into out: 1, or 0 (then ours). */
static int discHelp(int which, char* out, size_t size) {
    static const int kMenuToDisc[5] = {1, 2, 3, 4, 5}; /* menu English..Italiano -> the disc's US..IT folders */
    const int menu = portTrLanguage();
    const int jpGame = PORT_GAME_ID[3] == 'J';
    const char* region = portSpmRegion();
    char raw[600], game[600];
    const char* p;
    size_t o = 0;
    int language;
    if (which != PIXL_THOREAU && which != PIXL_BOOMER && which != PIXL_SLIM && which != PIXL_THUDLEY &&
        which != PIXL_CUDGE && which != PIXL_DOTTIE && which != PIXL_PICCOLO) {
        return 0;
    }
    if (menu == 5) { /* Japanese: a Japanese disc on the JP release */
        if (!jpGame || strcmp(region, "Japan") != 0) {
            return 0;
        }
        language = 0;
    } else if (menu >= 0 && menu <= 4 && !jpGame && strcmp(region, "Japan") != 0 &&
               (menu == 0 || strcmp(region, "Europe") == 0)) {
        language = kMenuToDisc[menu];
    } else {
        return 0;
    }
    if (!portSpmPixlLine(which, PORT_SPM_LINE_HELP, 0, language, PORT_SPM_TEXT_RAW, raw, sizeof(raw), NULL)) {
        return 0;
    }
    for (p = raw; *p != '\0' && o + 4 < sizeof(game);) {
        if (*p == '<') {
            const char* e = strchr(p, '>');
            if (e == NULL) {
                break;
            }
            if (!strncmp(p, "<icon PAD_1 ", 12)) {
                memcpy(game + o, "{X}", 3);
                o += 3;
            }
            p = e + 1;
            continue;
        }
        game[o++] = *p == '\n' && !jpGame ? ' ' : *p; /* (laid out again below; the JP release keeps the disc's) */
        p++;
    }
    game[o] = '\0';
    if (o < 8 || strstr(game, "{X}") == NULL) {
        return 0; /* (not the how-to it should be) */
    }
    portTextFromGame(game, out, size);
    return out[0] != '\0';
}
#endif

const char* portSpmPixlPartyHelp(int host) {
    return portSpmPixlPartyHelpFor(pixlFor(host, 0));
}

/* (the Pixl's own: the Party tab's page of a Pixl browsed, worn or not) */
const char* portSpmPixlPartyHelpFor(int which) {
#ifdef PORT_MODS
    /* (one tag each: the help window takes a new text by its tag, and a place can hold more than one Pixl) */
    static const char* const kTag[PORT_SPM_PIXLS] = {
        "pc_spm_pixl_help1", "pc_spm_pixl_help2", "pc_spm_pixl_help3", "pc_spm_pixl_help4", "pc_spm_pixl_help5",
        "pc_spm_pixl_help6", "pc_spm_pixl_help7", "pc_spm_pixl_help8", "pc_spm_pixl_help9", "pc_spm_pixl_help10",
        "pc_spm_pixl_help11", "pc_spm_pixl_help12", "pc_spm_pixl_help13"};
    static char sDisc[600];
    const char* text;
    if (which < 1 || which > PORT_SPM_PIXLS) {
        return NULL;
    }
    /* (set each time it's shown: the menu language may have changed. The JP release's Japanese keeps its own
       lines: the layout is for the Latin font's columns) */
    text = discHelp(which, sDisc, sizeof(sDisc)) ? sDisc : portTrMessage(kHelp[which - 1]);
    {
        /* with the partner it came with (which Pixl comes with which partner, where the player
           sees it); Tippi and Tiptron share Goombella's place, so each names the other */
        static char sWith[900];
        char partner[64], twin[64], line[200];
        const int other = which == PIXL_TIPPI ? PIXL_TIPTRON : which == PIXL_TIPTRON ? PIXL_TIPPI : 0;
        portTextFromGame(portSpmPartnerName(kPixls[which - 1].host), partner, sizeof(partner));
        if (other != 0) {
            portTextFromGame(portSpmPixlName(other), twin, sizeof(twin));
            snprintf(line, sizeof(line), portTrMessage("Joins with %s, as %s does."), partner, twin);
        } else {
            snprintf(line, sizeof(line), portTrMessage("Joins with %s."), partner);
        }
        /* (first: the help box shows two lines at a time, and this is what the player looks for) */
        snprintf(sWith, sizeof(sWith), "%s%s%s", line, PORT_GAME_ID[3] == 'J' ? "\n" : " ", text);
        text = sWith;
    }
    portModsSetMessage(kTag[which - 1], PORT_GAME_ID[3] == 'J' ? text : portGameLayout(text, 30, 0));
    return kTag[which - 1];
#else
    (void)which;
    (void)kHelp;
    return NULL;
#endif
}

/* the battle Change Partner list's help for a Pixl (its two-line box): the first sentence of what it is (the Party
 * tab's whole help, its partner and its field use, ran a third line under the box), a message tag; NULL: none */
const char* portSpmPixlBattleHelpFor(int which) {
#ifdef PORT_MODS
    static const char* const kTag[PORT_SPM_PIXLS] = {
        "pc_spm_pixl_bhelp1", "pc_spm_pixl_bhelp2", "pc_spm_pixl_bhelp3", "pc_spm_pixl_bhelp4", "pc_spm_pixl_bhelp5",
        "pc_spm_pixl_bhelp6", "pc_spm_pixl_bhelp7", "pc_spm_pixl_bhelp8", "pc_spm_pixl_bhelp9", "pc_spm_pixl_bhelp10",
        "pc_spm_pixl_bhelp11", "pc_spm_pixl_bhelp12", "pc_spm_pixl_bhelp13"};
    static char sDisc[600];
    char one[400];
    if (which < 1 || which > PORT_SPM_PIXLS) {
        return NULL;
    }
    portHelpFirstSentence(discHelp(which, sDisc, sizeof(sDisc)) ? sDisc : portTrMessage(kHelp[which - 1]), one,
                          sizeof(one));
    portModsSetMessage(kTag[which - 1], PORT_GAME_ID[3] == 'J' ? one : portGameLayout(one, 30, 0));
    return kTag[which - 1];
#else
    (void)which;
    return NULL;
#endif
}

/* --- the Start menu's Party tab (win_party.c): the Pixl in a partner's place drawn there, as the PM64 partners are.
   Its pose is made when the menu makes the partner's (winPartyInit: game logic, never while drawing) and freed with
   it (winPartyExit); the draw only steps it. */

#define MENU_POSES 8
#define MENU_SCALE 1.0f /* (the field's size: a Pixl about Mario's head beside the partners' menu models) */
#define MENU_WIDTH 1.1f /* (at most this many times the partner model's width) */
static struct {
    int source1; /* the menu's partner pose + 1 */
    int pose1;   /* the Pixl's + 1 */
    int which;
    char anim[32];
    unsigned stepped;
    char as[80]; /* its model's name, kept when made: the second screen's menu puts this file's state back after
                    each of its frames, sModels with it, so a Pixl given to the game only there read as never given
                    and its pose was neither drawn nor freed (its Pixl pages leaked theirs at every reopen) */
} sMenu[MENU_POSES];

static int menuValid(int s) {
    const int w = sMenu[s].which;
    if (sMenu[s].pose1 == 0 || w < 1 || w > PORT_SPM_PIXLS || sMenu[s].as[0] == '\0') {
        return 0;
    }
    return (animPoseGetAnimPosePtr(sMenu[s].pose1 - 1)->flags & ANIM_POSE_FLAG_USED) &&
           !strcmp(animPoseGetAnimBaseDataPtr(sMenu[s].pose1 - 1)->fileName, sMenu[s].as);
}

void portSpmPixlMenuClose(int poseId) {
    int s;
    for (s = 0; s < MENU_POSES; s++) {
        if (sMenu[s].source1 != 0 && sMenu[s].source1 == poseId + 1) {
            if (menuValid(s)) {
                animPoseRelease(sMenu[s].pose1 - 1);
            }
            memset(&sMenu[s], 0, sizeof(sMenu[s]));
        }
    }
}

void portSpmPixlMenuOpenFor(int poseId, int which) {
    int s, pose;
    if (poseId < 0) {
        return;
    }
    portSpmPixlMenuClose(poseId); /* (a pose id the menu had before, never freed: its old Pixl goes) */
    if (which <= 0 || which > PORT_SPM_PIXLS || !install(which)) {
        return; /* (the partner as itself) */
    }
    for (s = 0; s < MENU_POSES && sMenu[s].source1 != 0; s++) {
    }
    if (s == MENU_POSES) {
        /* (all taken: a slot whose partner pose is gone, never closed, is free again) */
        for (s = 0; s < MENU_POSES; s++) {
            AnimationPose* src = animPoseGetAnimPosePtr(sMenu[s].source1 - 1);
            if (src == NULL || !(src->flags & ANIM_POSE_FLAG_USED)) {
                if (menuValid(s)) {
                    animPoseRelease(sMenu[s].pose1 - 1);
                }
                memset(&sMenu[s], 0, sizeof(sMenu[s]));
                break;
            }
        }
    }
    /* (the menu's room, not the field's: the world is stopped under it, and a busy room's crowded pool left the
       Pixls' page with their TTYD partners in their places, playtest 1) */
    if (s == MENU_POSES || !portCosmeticMenuRoom() || (pose = animPoseEntry(sModels[which - 1].as, 0)) < 0) {
        printf("[pixl] Party tab: no model for %s (%s): nothing in its place\n", portSpmPixlName(which),
               s == MENU_POSES ? "no slot" : "no room");
        fflush(stdout);
        return;
    }
    animPoseSetMaterialFlagOn(pose, ANIM_MATERIAL_FLAG_NO_BLEND | ANIM_MATERIAL_FLAG_NO_BLEND2);
    sMenu[s].source1 = poseId + 1;
    sMenu[s].pose1 = pose + 1;
    sMenu[s].which = which;
    sMenu[s].anim[0] = '\0';
    sMenu[s].stepped = 0;
    snprintf(sMenu[s].as, sizeof(sMenu[s].as), "%s", sModels[which - 1].as);
    printf("[spm] Pixl %s: in the Party menu in partner %d's place (a/%s)\n", portSpmPixlName(which),
           kPixls[which - 1].host, kPixls[which - 1].file);
    fflush(stdout);
}

void portSpmPixlMenuOpen(int poseId, int host) {
    portSpmPixlMenuOpenFor(poseId, pixlFor(host, 0));
}

int portSpmPixlMenuDraw(int poseId, float (*mtx)[4], int selected) {
    AnimationPoseData* sd;
    AnimationPoseData* dd;
    const char* anim;
    Mtx m, t;
    float hs, hd, lift, scale, ws, wd;
    int s, pose;
    for (s = 0; s < MENU_POSES && (sMenu[s].source1 == 0 || sMenu[s].source1 != poseId + 1); s++) {
    }
    if (poseId < 0 || gp == NULL) {
        return 0;
    }
    if (s == MENU_POSES || !menuValid(s)) {
        /* (no Pixl pose there, no room or a model that couldn't be made: nothing rather than the partner in a
           Pixl's place, the hard rule. Asked only for a Pixl on its own page: never its TTYD partner, whoever has
           the Pixl moves; the partner it rides on drawn there was playtest 1's "wrong partners") */
        return 1;
    }
    pose = sMenu[s].pose1 - 1;
    sd = animPoseGetAnimBaseDataPtr(poseId);
    dd = animPoseGetAnimBaseDataPtr(pose);
    /* walking while it's the one picked, standing (its float) otherwise, as the PM64 partners do there */
    anim = portCosmeticFindAnim(dd, selected ? "W_1" : "S_1");
    if (anim == NULL) {
        anim = portCosmeticFindAnim(dd, "S_1");
    }
    if (anim != NULL && strcmp(sMenu[s].anim, anim) != 0) {
        portSpmPixlSetAnim(pose, anim, 1.0f, 1); /* (walking or standing: slowed, the one going on from the other) */
        snprintf(sMenu[s].anim, sizeof(sMenu[s].anim), "%s", anim);
    }
    /* (an in-between frame at a high refresh rate: posed at that moment and put back after, never latched; the
       next real frame, same retrace, steps it: latched there, a 120 Hz screen froze it, Tippi) */
    if (portInterpInBetween()) {
        animPoseMain(pose);
    } else if (sMenu[s].stepped != gp->retraceCount + 1) {
        sMenu[s].stepped = gp->retraceCount + 1;
        animPoseMain(pose);
    }
    /* the menu's grey on the ones not picked */
    if (selected) {
        animPoseSetMaterialFlagOff(pose, ANIM_MATERIAL_FLAG_EVT_COLOR);
    } else {
        animPoseSetMaterialFlagOn(pose, ANIM_MATERIAL_FLAG_EVT_COLOR);
        animPoseSetMaterialEvtColor(pose, (GXColor){0x80, 0x80, 0x80, 0xFF});
    }
    /* no wider than the partner's model (the carousel's places are spaced for those): Tippi's wings and Carrie's
       length otherwise lie across their neighbours (review, r62_pixlrank1) */
    ws = sd->bboxMax.x - sd->bboxMin.x;
    wd = dd->bboxMax.x - dd->bboxMin.x;
    scale = MENU_SCALE;
    if (ws > 0.0f && wd * scale > ws * MENU_WIDTH) {
        scale = ws * MENU_WIDTH / wd;
    }
    /* floating with its middle at the partner model's, as in the field */
    hs = sd->bboxMax.y - sd->bboxMin.y;
    hd = (dd->bboxMax.y - dd->bboxMin.y) * scale;
    lift = hs > hd && hd > 0.0f ? (sd->bboxMin.y + hs * 0.5f) - (dd->bboxMin.y * scale + hd * 0.5f) : 0.0f;
    if (lift < 0.0f || lift > 100.0f) {
        lift = 0.0f;
    }
    /* (the menu draws its models at scale 5 over the matrix: the lift, in model units, likewise) */
    PSMTXTrans(t, 0.0f, lift * 5.0f, 0.0f);
    PSMTXConcat(mtx, t, m);
    animPoseDrawMtx(pose, m, 2, 0.0f, 5.0f * scale);
    return 1;
}

/* The second screen's menu's own Party tab slots (port/include/port/spm.h): this file's state is in the save states'
 * section, which that menu puts back after each of its frames, so without slots of its own the Pixls its Party tab
 * made in its 64-pose pool were forgotten at once (never drawn, never freed: the pool filled a little at each
 * opening) and its ids were looked up among the game's menu's. Swapped in around its frames, as luigi_pc.c's. */
unsigned long portSpmPixlMenuSlotsSize(void) {
    return (unsigned long)sizeof(sMenu);
}

void portSpmPixlMenuSlots(void* own, int in) {
    if (own == NULL) {
        return;
    }
    if (in > 0) {
        memcpy(sMenu, own, sizeof(sMenu));
    } else if (in == 0) {
        memcpy(own, sMenu, sizeof(sMenu));
    } else {
        memset(own, 0, sizeof(sMenu));
    }
}

void portSpmPixlMenuSlotsFree(void) {
    int s;
    for (s = 0; s < MENU_POSES; s++) {
        if (sMenu[s].source1 != 0 && menuValid(s)) {
            animPoseRelease(sMenu[s].pose1 - 1);
        }
        memset(&sMenu[s], 0, sizeof(sMenu[s]));
    }
}

/* a stand-in of Pixl which for the partner's pose poseId (made now, at the frame's start); 1 there */
static int standMake(int poseId, int which, int field) {
    AnimationPose* src = animPoseGetAnimPosePtr(poseId);
    int s, pose;
    for (s = 0; s < STANDS && sStand[s].source1 != poseId + 1; s++) {
    }
    if (s < STANDS) {
        if (standValid(s) && sStand[s].which == which) {
            return 1;
        }
        standFree(s);
    }
    if (!install(which)) {
        return 0;
    }
    /* a free slot */
    for (s = 0; s < STANDS && sStand[s].source1 != 0; s++) {
    }
    if (s == STANDS || !portCosmeticPoolRoom() || (pose = animPoseEntry(sModels[which - 1].as, src->type)) < 0) {
        if (!sPoolFull) {
            printf("[spm] Pixl %s: no room in the animation pool: the partner as itself meanwhile\n",
                   portSpmPixlName(which));
            fflush(stdout);
        }
        sPoolFull = 1;
        return 0;
    }
    sStand[s].source1 = poseId + 1;
    sStand[s].pose1 = pose + 1;
    sStand[s].which = which;
    sStand[s].field = field;
    if (field && sFieldSaid != which + 100 * kPixls[which - 1].host) {
        sFieldSaid = which + 100 * kPixls[which - 1].host;
        printf("[spm] Pixl %s: in the field in partner %d's place (a/%s, %s)\n", portSpmPixlName(which),
               kPixls[which - 1].host, kPixls[which - 1].file, animPoseGetAnimBaseDataPtr(poseId)->fileName);
        fflush(stdout);
    } else if (!field && sAnnounced != which + 100 * kPixls[which - 1].host) {
        sAnnounced = which + 100 * kPixls[which - 1].host;
        printf("[spm] Pixl %s: in battle in partner %d's place (a/%s, %s)\n", portSpmPixlName(which),
               kPixls[which - 1].host, kPixls[which - 1].file, animPoseGetAnimBaseDataPtr(poseId)->fileName);
        fflush(stdout);
    }
    return 1;
}

/* 7.3 Pixl ranks (story moments): Super at end of chapter after join, Ultra 3 chapters after (capped at ch7) */
static void pixlRankMomentsFrame(void) {
    static const struct {
        short superStory;
        short ultraStory;
    } kRankStory[PORT_SPM_PIXLS + 1] = {
        {0, 0},
        {STORY_STG1_END_TO_STAGE_2, STORY_STG4_END_OFF_TO_THE_KEYS},         /* 1 Tippi */
        {STORY_STG2_END_TO_GLITZVILLE, STORY_STG5_END_THE_TRAIN_LEAVES},      /* 2 Thoreau */
        {STORY_STG6_END_ULTRA_HAMMER, STORY_STG7_END_TO_THE_LAST_DUNGEON},    /* 3 Boomer */
        {STORY_STG5_END_THE_TRAIN_LEAVES, STORY_STG7_END_TO_THE_LAST_DUNGEON},/* 4 Slim */
        {STORY_STG6_END_ULTRA_HAMMER, STORY_STG7_END_TO_THE_LAST_DUNGEON},    /* 5 Thudley */
        {STORY_STG4_END_OFF_TO_THE_KEYS, STORY_STG7_END_TO_THE_LAST_DUNGEON}, /* 6 Carrie */
        {STORY_STG3_END_TO_STAGE_4, STORY_STG6_END_ULTRA_HAMMER},             /* 7 Fleep */
        {STORY_STG5_END_THE_TRAIN_LEAVES, STORY_STG7_END_TO_THE_LAST_DUNGEON},/* 8 Cudge */
        {STORY_STG5_END_THE_TRAIN_LEAVES, STORY_STG7_END_TO_THE_LAST_DUNGEON},/* 9 Dottie */
        {STORY_STG2_END_TO_GLITZVILLE, STORY_STG5_END_THE_TRAIN_LEAVES},      /* 10 Barry */
        {STORY_STG4_END_OFF_TO_THE_KEYS, STORY_STG7_END_TO_THE_LAST_DUNGEON}, /* 11 Dashell */
        {STORY_STG3_END_TO_STAGE_4, STORY_STG6_END_ULTRA_HAMMER},             /* 12 Piccolo */
        {STORY_STG1_END_TO_STAGE_2, STORY_STG4_END_OFF_TO_THE_KEYS},          /* 13 Tiptron */
    };
    static int sCalm;
    int i, story;
    if (gp == NULL || gp->inBattle || seqGetSeq() != SEQ_GAME || !portSpmPixlPartyOn()) {
        sCalm = 0;
        return;
    }
    if (portReplayActive() || (portStateSyncOn() && !portStateSyncCoopHost()) || portPm64JoinHeld()) {
        sCalm = 0; /* (as joinFrame: an online guest's ranks are the host's; a replay or a lent loadout writes none) */
        return;
    }
    if (!marioChkCtrl()) {
        sCalm = 0;
        return;
    }
    if (++sCalm < 45) {
        return;
    }
    story = swStoryPeek();
    for (i = 1; i <= PORT_SPM_PIXLS; i++) {
        const int m = portMemberOfPixl(i);
        int targetRank = 0;
        if (!portMemberJoined(m)) {
            continue;
        }
        if (story >= kRankStory[i].ultraStory) {
            targetRank = 2;
        } else if (story >= kRankStory[i].superStory) {
            targetRank = 1;
        }
        if (targetRank > portMemberRank(m)) {
            portMemberSetRank(m, targetRank);
            printf("[member] %s is now %s rank\n", portMemberName(m), targetRank == 2 ? "Ultra" : "Super");
            fflush(stdout);
            sCalm = 0; /* one at a time */
            return;
        }
    }
}

void portSpmPixlPartyFrame(void) {
    int w, s, field, host, own, slot;
    static int sPreHost; /* the partner whose Pixl is given to the game next, ahead of need (one a frame) */
    pixlRankMomentsFrame();
    sPoolFull = 0;
    if (gp == NULL || gp->inBattle || yoshiGetStatus() == 0) {
        sRideSaid = 0;
    }
    /* stand-ins no longer wanted: their partner's pose gone, or another Pixl (or none) in its place now */
    for (s = 0; s < STANDS; s++) {
        int which;
        if (sStand[s].source1 == 0) {
            continue;
        }
        which = placePixl(sStand[s].source1 - 1, &host, &field, &own);
        if (!standValid(s) || which == 0 || field != sStand[s].field || which != sStand[s].which) {
            standFree(s);
        }
    }
    if (gp == NULL) {
        sWants = 0;
        return;
    }
    if (!gp->inBattle) {
        sAnnounced = 0;
        sWants = 0;
    } else {
        sFieldSaid = 0;
    }
    if (sTattle.frames > 0 && !gp->inBattle) {
        sTattle.frames--;
        sTattle.k = sTattle.k + 0.06f < 1.0f ? sTattle.k + 0.06f : 1.0f;
    } else if (sTattle.k > 0.0f) {
        sTattle.k = sTattle.k - 0.06f > 0.0f ? sTattle.k - 0.06f : 0.0f;
    }
    /* each partner's Pixl given to the game ahead of need, one a frame: in the field for the battles (no reload
       while one is fought); the old battle-only pick likewise */
    {
        const int one = portSpmPixlPartner();
        if (one > 0) {
            install(one);
        }
        if (portSpmPixlPartyOn() && gp->currentMapName[0] != '\0') {
            sPreHost = sPreHost % 7 + 1;
            install(pixlFor(sPreHost, 0));
        }
    }
    portSpmPixlsNoticeFrame(); /* (the Pixls are here; then each partner's, when ready) */
    /* the field partner's (and a co-op player's companion drawn as a Pixl of its own), made before it is first drawn */
    for (slot = 0; !gp->inBattle && gp->currentMapName[0] != '\0' && marioGetPtr() != NULL && slot < PORT_PARTY_SLOTS;
         slot++) {
        const PartyEntry* party = partyGetPtr(slot);
        int which;
        if (party != NULL && party->paperAnimGroup >= 0 &&
            (which = placePixl(party->paperAnimGroup, &host, &field, &own)) > 0 && field) {
            standMake(party->paperAnimGroup, which, 1);
        }
    }
    /* (an online guest's ghosts asked as Pixls: theirs, made at the frame's start, never while drawing) */
    for (slot = 0; !gp->inBattle && slot < GHOSTS; slot++) {
        int which;
        if (sGhostPixl[slot].pose1 != 0 &&
            (which = placePixl(sGhostPixl[slot].pose1 - 1, &host, &field, &own)) > 0 && field) {
            standMake(sGhostPixl[slot].pose1 - 1, which, 1);
        }
    }
    /* the battle's partner units' (asked by the draw) */
    for (w = 0; w < sWants; w++) {
        const int poseId = sWant1[w] - 1;
        int which;
        if (poseId < 0 || (which = placePixl(poseId, &host, &field, &own)) == 0 || field) {
            continue;
        }
        standMake(poseId, which, 0);
    }
    sWants = 0;
}
