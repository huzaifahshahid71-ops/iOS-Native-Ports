/* Play as's picks as a table (port/include/port/play_as_picks.h): the four built in, as they were in
 * luigi_pc.c (kChars and its maps, the names), luigi_faces_aurora.c (the faces), mod_game_aurora.c (the
 * lettering's texture sets) and wardrobe_aurora.c (the stage), then the character packs that loaded
 * (char_pack_pc.c). tools/port/anim_parity.py reads the map tables here by their names. */
#include <stddef.h>
#include <string.h>
#include "port/play_as_picks.h"
#include "port/labs.h"
#include "port/brothers.h"
#include "port/char_pack.h"
#include "port/luigi.h"
#include "port/versus.h"

#define COUNT(a) ((int)(sizeof(a) / sizeof((a)[0])))

/* Mario's animations a character has a disc version of; back: from the character's back-facing model
 * (Peach's c_peach_r) */
static const PortPickAnim kLuigiMap[] = {
    {"M_S_1", "S_1", 0},     {"M_Z_1", "Z_1", 0},     {"M_W_1", "W_1", 0},     {"M_R_1", "R_1", 0},
    {"M_J_1A", "J_1A", 0},   {"M_J_1B", "J_1B", 0},   {"M_J_1C", "J_1B", 0},   {"M_I_2", "T_1", 0},
    {"M_I_3", "T_1", 0},     {"M_S_1R", "S_1R", 0},   {"M_Z_1R", "Z_1R", 0},   {"M_W_1R", "W_1R", 0},
    {"M_R_1R", "R_1R", 0},   {"M_J_1BR", "J_1BR", 0}, {"M_J_1CR", "J_1BR", 0}, {"M_I_2R", "T_1R", 0},
    {"M_I_3R", "T_1R", 0},
};

/* Peach (c_peach, c_peach_r): her interlude set. She never jumps there: a hop
 * is her arms-out flourish until her own jump (the pack) is there. */
static const PortPickAnim kPeachMap[] = {
    {"M_S_1", "P_S_1", 0},    {"M_Z_1", "P_Z_1", 0},    {"M_W_1", "P_W_1", 0},    {"M_R_1", "P_R_1", 0},
    {"M_I_2", "P_T_1", 0},    {"M_I_3", "P_T_1", 0},    {"M_J_1A", "P_A_1", 0},   {"M_J_1B", "P_A_2", 0},
    {"M_J_1C", "P_A_2", 0},   {"M_I_1", "P_I_1", 0},    {"M_I_S", "P_S_4", 0},    {"M_D_6", "P_S_4", 0},
    {"M_V_1", "P_S_5", 0},    {"M_V_2", "P_S_5", 0},    {"M_N_8", "P_S_5", 0},    {"M_X_1", "P_S_5", 0},
    {"M_S_1R", "P_S_1R", 1},  {"M_Z_1R", "P_Z_1R", 1},  {"M_W_1R", "P_W_1R", 1},  {"M_R_1R", "P_R_1R", 1},
    {"M_I_2R", "P_T_1R", 1},  {"M_I_3R", "P_T_1R", 1},  {"M_J_1BR", "P_A_1R", 1}, {"M_J_1CR", "P_A_1R", 1},
};

/* Bowser (c_koopa, his 3D interlude set). Where our pack (c_koopa_pc) has
 * one of these names it wins; the rest are his disc poses that fit (getting
 * up, keeling over, lying dazed, asleep). The disc has no back view of him:
 * ours, c_koopa_r_pc, is his own parts as seen from behind, made over
 * c_koopa (tools/port/bowser_back.py), so his disc moves play on it too. */
static const PortPickAnim kBowserMap[] = {
    {"M_S_1", "KPA_S_1", 0},   {"M_Z_1", "KPA_Z_1", 0},   {"M_W_1", "KPA_W_1", 0},   {"M_R_1", "KPA_R_1", 0},
    {"M_J_1A", "KPA_J_1A", 0}, {"M_J_1B", "KPA_J_1B", 0}, {"M_J_1C", "KPA_J_1B", 0}, {"M_I_2", "KPA_T_1", 0},
    {"M_I_3", "KPA_T_1", 0},   {"M_D_1", "KPA_D_1", 0},   {"M_D_2", "KPA_D_2", 0},   {"M_D_6", "KPA_D_1", 0},
    {"M_H_1", "KPA_A_1B", 0},  {"M_H_4", "KPA_A_1B", 0},  {"M_H_7", "KPA_A_1B", 0},  {"M_V_1", "KPA_I_1", 0},
    {"M_V_2", "KPA_X_1", 0},   {"M_X_1", "KPA_X_1", 0},   {"M_U_3", "KPA_U_1", 0},   {"M_D_8", "KPA_D_2", 0},
    {"M_D_7", "KPA_D_4", 0},   {"M_Z_10", "KPA_Q_1", 0},  {"M_Z_11", "KPA_N_2", 0},  {"M_I_6", "KPA_N_2", 0},
    {"M_H_16", "KPA_U_1", 0},  {"M_S_1R", "KPA_S_1", 1}, {"M_Z_1R", "KPA_Z_1", 1},  {"M_W_1R", "KPA_W_1", 1},
    {"M_R_1R", "KPA_R_1", 1},  {"M_J_1BR", "KPA_J_1B", 1}, {"M_J_1CR", "KPA_J_1B", 1}, {"M_I_2R", "KPA_T_1", 1},
    {"M_I_3R", "KPA_T_1", 1},
};

/* the disc's models of each: an NPC drawn with one is drawn as Mario (luigi_pc.c npcSwap) */
static const char* const kLuigiModels[] = {"c_luigi", NULL};
static const char* const kPeachModels[] = {"c_peach", "c_peach_r", "c_peach_f", NULL};
static const char* const kBowserModels[] = {"c_koopa", "c_koopa2", NULL};

#define JP_MARIO_SJIS "\x83\x7D\x83\x8A\x83\x49" /* マリオ */
#define JP_MARIO_UTF8 "\xE3\x83\x9E\xE3\x83\xAA\xE3\x82\xAA"

static PortPick sPicks[PORT_PICKS_MAX] = {
    {"mario", PORT_PLAY_AS_MARIO, -1, NULL, NULL, NULL, NULL, NULL, 0, 1.0f, 1.0f, 0, 0,
     {NULL}, {NULL}, NULL,
     "Mario", "MARIO", 'o', 'O', JP_MARIO_SJIS, JP_MARIO_UTF8, 0,
     {NULL, NULL, NULL}, "",
     {NULL, NULL, NULL, NULL, NULL, NULL},
     2.2f, PORT_PLAY_AS_MARIO},
    /* (menus 0.86: Mario's own height there, ~100 px; taller, his cap covered the Start menu's rank line,
     * "Rising St...", on the TV and on the second screen; 0.9 still touched it, GitHub #87) */
    {"luigi", PORT_PLAY_AS_LUIGI, -1, "c_luigi", "c_luigi_pc", NULL, NULL, kLuigiMap, COUNT(kLuigiMap), 1.0f, 0.86f,
     0, 0,
     {"Z_1", "S_1", "W_1", "R_1", "T_1", "J_1A", "J_1B", "S_1", "S_1"},
     {"Z_1R", "S_1R", "W_1R", "R_1R", "T_1R", "J_1AR", "J_1BR", "S_1R", "S_1R"}, kLuigiModels,
     "Luigi", "LUIGI", 'i', 'I', "\x83\x8B\x83\x43\x81\x5B\x83\x57",
     "\xE3\x83\xAB\xE3\x82\xA4\xE3\x83\xBC\xE3\x82\xB8", /* ルイージ */
     0,
     {"art/icons/luigi/luigi_hud.png", "art/icons/luigi/luigi_head.png", "art/icons/luigi/luigi_emblem.png"},
     "#luigi",
     {"SFX_FLD_NPC_LUIGI_MOVE1L", "SFX_FLD_NPC_LUIGI_MOVE1R", "SFX_FLD_NPC_LUIGI_JUMP1",
      "SFX_FLD_NPC_LUIGI_LANDING1", NULL, NULL},
     2.2f, PORT_PLAY_AS_LUIGI},
    {"peach", PORT_PLAY_AS_PEACH, -1, "c_peach", "c_peach_pc", "c_peach_r", "c_peach_r_pc", kPeachMap,
     COUNT(kPeachMap), 1.0f, 0.76f, 1, 0, /* (menus: Mario's height, crown to toe; at 0.88 her crown still covered the rank line
                                      and reached the name bar, GitHub #87) */
     {"P_Z_1", "P_S_1", "P_W_1", "P_R_1", "P_T_1", "P_A_1", "P_A_2", "P_S_4", "P_A_1"},
     {"P_Z_1R", "P_S_1R", "P_W_1R", "P_R_1R", "P_T_1R", "P_A_1R", "P_A_1R", "P_S_1R", "P_A_1R"}, kPeachModels,
     "Peach", "PEACH", 'h', 'H', "\x83\x73\x81\x5B\x83\x60", "\xE3\x83\x94\xE3\x83\xBC\xE3\x83\x81", /* ピーチ */
     1,
     {"art/icons/peach/peach_hud.png", "art/icons/peach/peach_head.png", "art/icons/peach/peach_emblem.png"},
     "#peach",
     {"SFX_PEACH_MOVE1L", "SFX_PEACH_MOVE1R", NULL, "SFX_PEACH_LANDING1", NULL, NULL},
     1.8f, PORT_PLAY_AS_PEACH},
    /* (Bowser is never shown from behind: his back view walking away looked wrong, so Mario's back-facing
     * animations play as his front ones, in the field, co-op and online ghosts alike; c_koopa_r_pc is still
     * made: the character export has it) */
    {"bowser", PORT_PLAY_AS_BOWSER, -1, "c_koopa", "c_koopa_pc", NULL, "c_koopa_r_pc", kBowserMap,
     COUNT(kBowserMap), 0.7f, 0.5f, 1, 1,
     {"KPA_Z_1", "KPA_S_1", "KPA_W_1", "KPA_R_1", "KPA_T_1", "KPA_J_1A", "KPA_J_1B", "KPA_D_1", "KPA_A_1B"},
     {"KPA_Z_1", "KPA_S_1", "KPA_W_1", "KPA_R_1", "KPA_T_1", "KPA_J_1A", "KPA_J_1B", "KPA_D_1", "KPA_A_1B"},
     kBowserModels,
     "Bowser", "BOWSER", 'r', 'R', "\x83\x4E\x83\x62\x83\x70", "\xE3\x82\xAF\xE3\x83\x83\xE3\x83\x91", /* クッパ */
     0,
     {"art/icons/bowser/bowser_hud.png", "art/icons/bowser/bowser_head.png",
      "art/icons/bowser/bowser_emblem.png"},
     "#bowser",
     {"SFX_KUPPA_MOVE1", "SFX_KUPPA_MOVE2", "SFX_KUPPA_JUMP1", "SFX_KUPPA_LANDING1", "SFX_KUPPA_HIP_DROP1",
      "SFX_KUPPA_HIP_DROP2"},
     1.6f, PORT_PLAY_AS_BOWSER},
};
static int sCount = PORT_PICK_PACK_FIRST;

int portPickCount(void) {
    return sCount;
}

const PortPick* portPick(int i) {
    return i >= 0 && i < sCount ? &sPicks[i] : NULL;
}

int portPickBase(int i) {
    return i >= 0 && i < sCount ? sPicks[i].base : PORT_PLAY_AS_MARIO;
}

int portPickAdd(const PortPick* pick) {
    if (pick == NULL || sCount >= PORT_PICKS_MAX || pick->base < PORT_PLAY_AS_MARIO ||
        pick->base >= PORT_PICK_PACK_FIRST) {
        return -1;
    }
    sPicks[sCount] = *pick;
    return sCount++;
}

int portPlayAsPack(void) {
    const int base = portPlayAs();
    const int pack = portCharPackChosen();
    /* (a pack shows on its own base only: with another pick, or Brothers mode (the brothers as themselves), it
     * doesn't; a versus battle's text and Luigi side are the brothers' already) */
    if (pack < 0 || !portLabOn("char_packs") || portBrothersSetting() || portVersusOn() || portCharPackPick(pack) < 0 || portPickBase(portCharPackPick(pack)) != base) {
        return -1;
    }
    return pack;
}

int portPlayAsLook(void) {
    const int pack = portPlayAsPack();
    return pack >= 0 ? portCharPackPick(pack) : portPlayAs();
}

const char* portPickName(int i, int lang, int upper, int utf8) {
    const PortPick* p = portPick(i);
    if (p == NULL) {
        return NULL;
    }
    if (p->pack >= 0) {
        return portCharPackName(p->pack, lang, upper, utf8);
    }
    if (lang == 5) {
        return utf8 ? p->nameJpUtf8 : p->nameSjis;
    }
    return upper ? p->nameUpper : p->name;
}
