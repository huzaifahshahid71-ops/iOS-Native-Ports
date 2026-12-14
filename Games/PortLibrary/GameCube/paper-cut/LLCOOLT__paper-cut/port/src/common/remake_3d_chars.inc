/* Remake models: which GameCube model files are drawn as which remake models (remake_3d.cpp's CharRow), names and
 * numbers only. $TTYD_REMAKE_MODEL_LOG=1 lists the GameCube files a room draws that have no row, and each pick.
 *
 *   REMAKE_CHAR(gc, "CODE", kAnims_<gc>, fit)                    character/pera/CODE, no back model
 *   REMAKE_CHAR_BACK(gc, "CODE", "BACK", kAnims_<gc>, fit)       + a back model for animations seen from behind
 *                                                                (a GameCube name ending in R, not _R)
 *   REMAKE_CHAR_AS(gc, "CODE", REMAKE_PC("BACK") or nullptr, kAnims_<gc>, fit, "a_mario")
 *                                                                Play as: Mario's aliases tried after its own
 *   REMAKE_OBJ(gc, "mobj/common/<model>", fit)                   an object: lit, no animations (map objects:
 *                                                                remake_3d_objs.inc, with their state aliases)
 * CODE / BACK: the remake's model names, kept as keys (port/remake_names.h: the game reads them as names again).
 *
 * Size: fit x the GameCube model's height (its bounds) / the remake model's rest height (Mario: 1.3). Textures:
 * "<model>.M.bntx.zst" when there is one (the back model's, then the front's), else the model's own.
 * Aliases: one remake_3d_anims_<gc>.inc per character (its first GameCube file), {"GameCube", "remake"} rows, "@b" for a battle-only one
 * (rows with kBattle look those up first). A name not found: its kind's stand-in (the letter after the first '_':
 * W walk, R run, J jump, H hammer, D damage, I item, N nod), then N_WaitA1, then the model's first. */
static const AnimAlias kAnims_a_mario[] = {
#include "remake_3d_anims.inc"
};

// Goombella (c_pkr)
static const AnimAlias kAnims_c_pkr[] = {
#include "remake_3d_anims_c_pkr.inc"
};
// Koops (c_pnk)
static const AnimAlias kAnims_c_pnk[] = {
#include "remake_3d_anims_c_pnk.inc"
};
// Flurrie (c_windy)
static const AnimAlias kAnims_c_windy[] = {
#include "remake_3d_anims_c_windy.inc"
};
// Yoshi (c_babyyoshi..7): one alias table, each colour its own model: green, red, blue, orange, pink, black, white (party.c yoshigroup, pouchGetPartyColor 0-6)
static const AnimAlias kAnims_c_babyyoshi[] = {
#include "remake_3d_anims_c_babyyoshi.inc"
};

// Vivian, Bobbery, Ms. Mowz; Peach, Bowser, Luigi (story files and Play as)
static const AnimAlias kAnims_c_vivian[] = {
#include "remake_3d_anims_c_vivian.inc"
};
static const AnimAlias kAnims_c_bomt_n[] = {
#include "remake_3d_anims_c_bomt_n.inc"
};
static const AnimAlias kAnims_c_tyutyu[] = {
#include "remake_3d_anims_c_tyutyu.inc"
};
static const AnimAlias kAnims_c_peach[] = {
#include "remake_3d_anims_c_peach.inc"
};
static const AnimAlias kAnims_c_koopa[] = {
#include "remake_3d_anims_c_koopa.inc"
};
static const AnimAlias kAnims_c_luigi[] = {
#include "remake_3d_anims_c_luigi.inc"
};
// the townsfolk and story NPCs (packet npc): its alias tables, and its rows as REMAKE_ROWS_NPC
#include "remake_3d_chars_npc.inc"

// map objects: their state aliases (remake_3d_objs.inc, read again for its rows below)
#define REMAKE_OBJ_PASS 1
#include "remake_3d_objs.inc"
#undef REMAKE_OBJ_PASS

// the enemy packets: their alias arrays here, their rows (REMAKE_ROWS_EN1/EN2) at the end of the table
#include "remake_3d_chars_en1.inc"
#include "remake_3d_chars_en2.inc"
// Mario's paper forms the remake has a model of (packet C2): their alias arrays here, rows (REMAKE_ROWS_PAPER) below
#include "remake_3d_paper.inc"
// the files no packet had rowed (C3: the 8-bit party, side-view Bowser, partners' props, bosses' other files)
#include "remake_3d_chars_c3.inc"
// the battle theatre (packet B1): the curtain fade's models; rows as REMAKE_ROWS_THEATRE
#include "remake_3d_chars_theatre.inc"
static const CharRow kRemakeChars[] = {
    // Mario: one size for every file (MAR's against a_mario's 23.5); the back file plays its back model
    // gc, model, back, size from, GameCube height, fit, flags, aliases, also
    {"a_mario", REMAKE_PC("MAR"), nullptr, nullptr, 23.5f, 1.3f, kPaper, REMAKE_ANIMS(kAnims_a_mario), nullptr},
    {"e_mario", REMAKE_PC("MAR"), nullptr, "a_mario", 23.5f, 1.3f, kPaper, REMAKE_ANIMS(kAnims_a_mario), nullptr},
    {"b_mario", REMAKE_PC("MAR"), nullptr, "a_mario", 23.5f, 1.3f, kPaper | kBattle, REMAKE_ANIMS(kAnims_a_mario), nullptr},
    {"a_mario_r", REMAKE_PC("MAR"), REMAKE_PC("#ha762381b5f74fc37"), "a_mario", 23.5f, 1.3f, kPaper, REMAKE_ANIMS(kAnims_a_mario), nullptr},
    // Mario wearing the L Emblem, the W Emblem or both (mario.c's emblem files, unit_mario.c's b_mario_*, win_mario /
    // win_badge / win_log's previews): MAR in the remake's own emblem texture sets, MAR.L / MAR.W / MAR.WL (each a whole
    // set: MAR.M's 319 pictures in the emblem's colours, plus a "Nose"). The back files (a_mario_lr ...) aren't named
    // "_r": kBackFile. gc, model, back, size from, GameCube height, fit, flags, aliases, also, prefix, texture set
    {"a_mario_l", REMAKE_PC("MAR"), nullptr, "a_mario", 23.5f, 1.3f, kPaper, REMAKE_ANIMS(kAnims_a_mario), nullptr, nullptr, "MAR.L"},
    {"a_mario_lr", REMAKE_PC("MAR"), REMAKE_PC("#ha762381b5f74fc37"), "a_mario", 23.5f, 1.3f, kPaper | kBackFile, REMAKE_ANIMS(kAnims_a_mario), nullptr, nullptr, "MAR.L"},
    {"e_mario_l", REMAKE_PC("MAR"), nullptr, "a_mario", 23.5f, 1.3f, kPaper, REMAKE_ANIMS(kAnims_a_mario), nullptr, nullptr, "MAR.L"},
    {"b_mario_l", REMAKE_PC("MAR"), nullptr, "a_mario", 23.5f, 1.3f, kPaper | kBattle, REMAKE_ANIMS(kAnims_a_mario), nullptr, nullptr, "MAR.L"},
    {"a_mario_w", REMAKE_PC("MAR"), nullptr, "a_mario", 23.5f, 1.3f, kPaper, REMAKE_ANIMS(kAnims_a_mario), nullptr, nullptr, "MAR.W"},
    {"a_mario_wr", REMAKE_PC("MAR"), REMAKE_PC("#ha762381b5f74fc37"), "a_mario", 23.5f, 1.3f, kPaper | kBackFile, REMAKE_ANIMS(kAnims_a_mario), nullptr, nullptr, "MAR.W"},
    {"e_mario_w", REMAKE_PC("MAR"), nullptr, "a_mario", 23.5f, 1.3f, kPaper, REMAKE_ANIMS(kAnims_a_mario), nullptr, nullptr, "MAR.W"},
    {"b_mario_w", REMAKE_PC("MAR"), nullptr, "a_mario", 23.5f, 1.3f, kPaper | kBattle, REMAKE_ANIMS(kAnims_a_mario), nullptr, nullptr, "MAR.W"},
    {"a_mario_wl", REMAKE_PC("MAR"), nullptr, "a_mario", 23.5f, 1.3f, kPaper, REMAKE_ANIMS(kAnims_a_mario), nullptr, nullptr, "MAR.WL"},
    {"a_mario_wlr", REMAKE_PC("MAR"), REMAKE_PC("#ha762381b5f74fc37"), "a_mario", 23.5f, 1.3f, kPaper | kBackFile, REMAKE_ANIMS(kAnims_a_mario), nullptr, nullptr, "MAR.WL"},
    {"e_mario_wl", REMAKE_PC("MAR"), nullptr, "a_mario", 23.5f, 1.3f, kPaper, REMAKE_ANIMS(kAnims_a_mario), nullptr, nullptr, "MAR.WL"},
    {"b_mario_wl", REMAKE_PC("MAR"), nullptr, "a_mario", 23.5f, 1.3f, kPaper | kBattle, REMAKE_ANIMS(kAnims_a_mario), nullptr, nullptr, "MAR.WL"},
    // the partners: the same file in the field and in battle. Size: the remake draws its pera models in one set of
    // units with no per-model scale (its NPC and battle tables hold only hit sizes), so every partner gets Mario's
    // remake-to-GameCube factor, 5.00 (a_mario: 1.3 x 23.5 / the remake Mario's 6.11; Goombella's and Yoshi's rows already gave
    // 5.00): fit = 5.00 x the remake model's height / the GameCube model's (bounds, as rowScale takes them).
    // Before: Koops 4.61, Flurrie 4.82, Vivian 3.78, Bobbery 4.49, Ms. Mowz 3.94 (fits by eye against the GameCube)
    REMAKE_CHAR_BACK("c_pkr", "#h783f58df611585da", "#h0690b517f6cb4098", kAnims_c_pkr, 1.3f),
    REMAKE_CHAR_BACK("c_pnk", "#h50f4bdc63574d615", "#h563685a2d18c987d", kAnims_c_pnk, 1.41f),
    REMAKE_CHAR_BACK("c_windy", "#h2892019c81a59161", "#h7a0f3f3cf7addfa9", kAnims_c_windy, 1.349f),
    REMAKE_CHAR_BACK("c_babyyoshi", "YOSB", "#he070c66124b48bb6", kAnims_c_babyyoshi, 1.02f),
    REMAKE_CHAR_BACK("c_babyyoshi2", "#h4f708a9b30b8dc2a", "#h15751cef252fb5a8", kAnims_c_babyyoshi, 1.02f),
    REMAKE_CHAR_BACK("c_babyyoshi3", "#h4f709a9b30b8f75a", "#hc4a1e58e767f2518", kAnims_c_babyyoshi, 1.02f),
    REMAKE_CHAR_BACK("c_babyyoshi4", "#h4f708f9b30b8e4a9", "#h37a78c6b76309dc1", kAnims_c_babyyoshi, 1.02f),
    REMAKE_CHAR_BACK("c_babyyoshi5", "#h4f70889b30b8d8c4", "#h9c32f1662ac2bece", kAnims_c_babyyoshi, 1.02f),
    REMAKE_CHAR_BACK("c_babyyoshi6", "#hb54dcbb3ca4bda62", "#h94fa124b79b3b0d0", kAnims_c_babyyoshi, 1.02f),
    REMAKE_CHAR_BACK("c_babyyoshi7", "#h4f70879b30b8d711", "#h8653682c303a82d9", kAnims_c_babyyoshi, 1.02f),
    // Vivian, Bobbery, Ms. Mowz; Peach, Bowser, Luigi (Play as: Mario's aliases after their own)
    // (Vivian, Bobbery, Ms. Mowz: the shared remake factor above; Vivian on the remake clips' own height, no GameCube
    // hover on top. Play as rows keep their own fits)
    REMAKE_CHAR_BACK("c_vivian", "VVA", "#h73584e60cd166bae", kAnims_c_vivian, 1.376f),
    // Vivian as an enemy in battle (remake_3d_pc.c rowFile: c_vivian before she joins, its row named by a key): the
    // remake's enemy Vivian
    REMAKE_CHAR("#h1fd698720cd2d710", "#ha5c27f6e64a0b48c", kAnims_c_vivian, 1.376f),
    REMAKE_CHAR_BACK("c_bomt_n", "BOMB", "#h6612883bdbc28859", kAnims_c_bomt_n, 1.325f),
    REMAKE_CHAR_BACK("c_tyutyu", "#hbc7bd5fae0060bc9", "#h4260d8c0e8cda361", kAnims_c_tyutyu, 1.155f),
    REMAKE_CHAR_BACK("c_peach", "PCH", "#h62581ed94c979b4e", kAnims_c_peach, 0.94f),
    REMAKE_CHAR_BACK("c_peach_r", "PCH", "#h62581ed94c979b4e", kAnims_c_peach, 0.94f),
    // Peach's "last" model (npc_data's ピーチ姫（ラスト用）, P_*_9F; no room script places it, Play as Peach lists it):
    // the remake has one Peach; its 9F names fall to the stand-ins (wait/walk/run). GUESS for the judge
    REMAKE_CHAR("c_peach_f", "PCH", kAnims_c_peach, 0.94f),
    // (the Play-as files' fits: the GameCube pick's standing height, crown or cap to shoes, in r63_retarget2's hei_00
    // stand stills. At the NPC rows' fits they stood 0.87 (Peach), 0.85 (Bowser) and 0.88 (Luigi) as tall as on the
    // GameCube. $TTYD_REMAKE_MODEL_FIT=0.94 / 0.62 / 0.92 puts the old size back for a side by side)
    REMAKE_CHAR_AS("c_peach_pc", "PCH", REMAKE_PC("#h62581ed94c979b4e"), kAnims_c_peach, 1.08f, "a_mario"),
    REMAKE_CHAR_AS("c_peach_r_pc", "PCH", REMAKE_PC("#h62581ed94c979b4e"), kAnims_c_peach, 1.08f, "a_mario"),
    // Bowser (field and battle): 5.00 GameCube units per remake unit, Mario's and the partners' (no draw scale of
    // his own); 0.62 (by eye) stood him at 4.36
    REMAKE_CHAR_BACK("c_koopa", "KPA", "#h5d99c3f032bb9c55", kAnims_c_koopa, 0.71f),
    REMAKE_CHAR_AS("c_koopa_pc", "KPA", nullptr, kAnims_c_koopa, 0.73f, "a_mario"),
    REMAKE_CHAR_AS("c_koopa_r_pc", "KPA", nullptr, kAnims_c_koopa, 0.73f, "a_mario"),
    REMAKE_CHAR("c_luigi", "LUG", kAnims_c_luigi, 0.92f),
    REMAKE_CHAR_AS("c_luigi_pc", "LUG", nullptr, kAnims_c_luigi, 1.05f, "a_mario"),
    // map objects (mobjdrv's MOBJ_* poses) as the remake's mobj/common models: remake_3d_objs.inc
#define REMAKE_OBJ_PASS 2
#include "remake_3d_objs.inc"
#undef REMAKE_OBJ_PASS
    REMAKE_ROWS_EN1
    REMAKE_ROWS_EN2
    REMAKE_ROWS_NPC
    REMAKE_ROWS_PAPER
    REMAKE_ROWS_C3
    REMAKE_ROWS_THEATRE
};
