/* Remake models, enemies and bosses of the prologue to chapter 4 and the Pit's first (the en1 packet): GameCube model
 * files to the remake's characters, names and numbers only. Included once above kRemakeChars (its alias arrays);
 * REMAKE_ROWS_EN1 goes inside the table. Codes and most rows come from the remake's own model tables (the GameCube
 * file or its animations' prefix -> the remake model and its animation per GameCube name); each was checked against
 * the model's animations. fit: the remake model's standing pose (the GameCube stand's alias) at the GameCube
 * standing height, as Mario's 1.3 does (0.944 x rest height / standing height). The rest of a GameCube file
 * (names under no row's prefix, e.g. c_met_h's unused Buzzies) keeps the GameCube model.
 * Checked by tools/port/anim_parity.py remake --char all. */

// Goombas: one GameCube file each for the plain, Hyper and Gloomba kinds, three remake models each by prefix
static const AnimAlias kAnims_c_kuribo_kur[] = { // Goomba
#include "remake_3d_anims_c_kuribo_kur.inc"
};
static const AnimAlias kAnims_c_kuribo_tgk[] = { // Spiky Goomba
#include "remake_3d_anims_c_kuribo_tgk.inc"
};
static const AnimAlias kAnims_c_kuribo_ptk[] = { // Paragoomba
#include "remake_3d_anims_c_kuribo_ptk.inc"
};
static const AnimAlias kAnims_c_kuribo_h_kur[] = { // Hyper Goomba
#include "remake_3d_anims_c_kuribo_h_kur.inc"
};
static const AnimAlias kAnims_c_kuribo_h_tgk[] = { // Hyper Spiky Goomba
#include "remake_3d_anims_c_kuribo_h_tgk.inc"
};
static const AnimAlias kAnims_c_kuribo_h_ptk[] = { // Hyper Paragoomba
#include "remake_3d_anims_c_kuribo_h_ptk.inc"
};
static const AnimAlias kAnims_c_kuribo_y_kur[] = { // Gloomba
#include "remake_3d_anims_c_kuribo_y_kur.inc"
};
static const AnimAlias kAnims_c_kuribo_y_tgk[] = { // Spiky Gloomba
#include "remake_3d_anims_c_kuribo_y_tgk.inc"
};
static const AnimAlias kAnims_c_kuribo_y_ptk[] = { // Paragloomba
#include "remake_3d_anims_c_kuribo_y_ptk.inc"
};
static const AnimAlias kAnims_c_kuri_h[] = { // Professor Frankly
#include "remake_3d_anims_c_kuri_h.inc"
};

// Koopas: the Koopa (NKT_) and Paratroopa (PTP_) of the plain, KP, Shady and Dark kinds
static const AnimAlias kAnims_c_nokoteki_nkt[] = { // Koopa Troopa
#include "remake_3d_anims_c_nokoteki_nkt.inc"
};
static const AnimAlias kAnims_c_nokoteki_ptp[] = { // Paratroopa
#include "remake_3d_anims_c_nokoteki_ptp.inc"
};
static const AnimAlias kAnims_c_touginoko_nkt[] = { // KP Koopa
#include "remake_3d_anims_c_touginoko_nkt.inc"
};
static const AnimAlias kAnims_c_touginoko_ptp[] = { // KP Paratroopa
#include "remake_3d_anims_c_touginoko_ptp.inc"
};
static const AnimAlias kAnims_c_uranoko_nkt[] = { // Shady Koopa
#include "remake_3d_anims_c_uranoko_nkt.inc"
};
static const AnimAlias kAnims_c_uranoko_ptp[] = { // Shady Paratroopa
#include "remake_3d_anims_c_uranoko_ptp.inc"
};
static const AnimAlias kAnims_c_yaminoko_nkt[] = { // Dark Koopa
#include "remake_3d_anims_c_yaminoko_nkt.inc"
};
static const AnimAlias kAnims_c_yaminoko_ptp[] = { // Dark Paratroopa
#include "remake_3d_anims_c_yaminoko_ptp.inc"
};

// Fuzzies (and the Gold Fuzzy)
static const AnimAlias kAnims_c_chorobon[] = { // Fuzzy
#include "remake_3d_anims_c_chorobon.inc"
};
static const AnimAlias kAnims_c_chorobon_k[] = { // Gold Fuzzy
#include "remake_3d_anims_c_chorobon_k.inc"
};
static const AnimAlias kAnims_c_chorobon_g[] = { // Green Fuzzy
#include "remake_3d_anims_c_chorobon_g.inc"
};
static const AnimAlias kAnims_c_chorobon_f[] = { // Flower Fuzzy
#include "remake_3d_anims_c_chorobon_f.inc"
};

// Clefts
static const AnimAlias kAnims_c_sinnosuke[] = { // Bald Cleft
#include "remake_3d_anims_c_sinnosuke.inc"
};
static const AnimAlias kAnims_c_sinnosuke_h[] = { // Hyper Bald Cleft
#include "remake_3d_anims_c_sinnosuke_h.inc"
};
static const AnimAlias kAnims_c_sinemon[] = { // Cleft
#include "remake_3d_anims_c_sinemon.inc"
};
static const AnimAlias kAnims_c_sinemon_w[] = { // Moon Cleft
#include "remake_3d_anims_c_sinemon_w.inc"
};
static const AnimAlias kAnims_c_sinemon_h[] = { // Hyper Cleft
#include "remake_3d_anims_c_sinemon_h.inc"
};
static const AnimAlias kAnims_c_sinemon_a[] = { // Iron Cleft (1)
#include "remake_3d_anims_c_sinemon_a.inc"
};
static const AnimAlias kAnims_c_sinemon_m[] = { // Iron Cleft (2)
#include "remake_3d_anims_c_sinemon_m.inc"
};

// Buzzies: MET_/SMT_ Buzzy (on the ceiling: the remake's N_Reverse_), TMT_/STM_ Spike Top, PMT_ Parabuzzy, PTM_ Spiky Parabuzzy; c_met_h: the Red Spike Top
static const AnimAlias kAnims_c_met_met[] = { // Buzzy Beetle
#include "remake_3d_anims_c_met_met.inc"
};
static const AnimAlias kAnims_c_met_smt[] = { // Buzzy Beetle on the ceiling
#include "remake_3d_anims_c_met_smt.inc"
};
static const AnimAlias kAnims_c_met_tmt[] = { // Spike Top
#include "remake_3d_anims_c_met_tmt.inc"
};
static const AnimAlias kAnims_c_met_stm[] = { // Spike Top on the ceiling
#include "remake_3d_anims_c_met_stm.inc"
};
static const AnimAlias kAnims_c_met_pmt[] = { // Parabuzzy
#include "remake_3d_anims_c_met_pmt.inc"
};
static const AnimAlias kAnims_c_met_ptm[] = { // Spiky Parabuzzy
#include "remake_3d_anims_c_met_ptm.inc"
};
static const AnimAlias kAnims_c_met_h_tmt[] = { // Red Spike Top
#include "remake_3d_anims_c_met_h_tmt.inc"
};
static const AnimAlias kAnims_c_met_h_stm[] = { // Red Spike Top on the ceiling
#include "remake_3d_anims_c_met_h_stm.inc"
};

// The rest of the prologue to chapter 4, and the Pit's first
static const AnimAlias kAnims_c_togedaruma[] = { // Bristle
#include "remake_3d_anims_c_togedaruma.inc"
};
static const AnimAlias kAnims_c_monban[] = { // Gus
#include "remake_3d_anims_c_monban.inc"
};
static const AnimAlias kAnims_c_monban_t[] = { // Dark Craw
#include "remake_3d_anims_c_monban_t.inc"
};
static const AnimAlias kAnims_c_paid[] = { // Pider
#include "remake_3d_anims_c_paid.inc"
};
static const AnimAlias kAnims_c_pakflwr[] = { // Piranha Plant
#include "remake_3d_anims_c_pakflwr.inc"
};
static const AnimAlias kAnims_c_pakflwr_t[] = { // Pale Piranha
#include "remake_3d_anims_c_pakflwr_t.inc"
};
static const AnimAlias kAnims_c_teresa[] = { // Boo
#include "remake_3d_anims_c_teresa.inc"
};
static const AnimAlias kAnims_c_teresa_p[] = { // Dark Boo
#include "remake_3d_anims_c_teresa_p.inc"
};
static const AnimAlias kAnims_c_basabasa[] = { // Swooper
#include "remake_3d_anims_c_basabasa.inc"
};
static const AnimAlias kAnims_c_cyuru[] = { // Swoopula
#include "remake_3d_anims_c_cyuru.inc"
};
static const AnimAlias kAnims_c_pansy[] = { // Crazee Dayzee
#include "remake_3d_anims_c_pansy.inc"
};
static const AnimAlias kAnims_c_bomhey[] = { // Bob-omb
#include "remake_3d_anims_c_bomhey.inc"
};
static const AnimAlias kAnims_c_togezo[] = { // Spiny
#include "remake_3d_anims_c_togezo.inc"
};
static const AnimAlias kAnims_c_jugemu[] = { // Lakitu
#include "remake_3d_anims_c_jugemu.inc"
};
static const AnimAlias kAnims_c_burosu_h[] = { // Hammer Bro
#include "remake_3d_anims_c_burosu_h.inc"
};
static const AnimAlias kAnims_c_burosu_b[] = { // Boomerang Bro
#include "remake_3d_anims_c_burosu_b.inc"
};
static const AnimAlias kAnims_c_burosu_f[] = { // Fire Bro
#include "remake_3d_anims_c_burosu_f.inc"
};
static const AnimAlias kAnims_c_sanbo[] = { // Pokey
#include "remake_3d_anims_c_sanbo.inc"
};
static const AnimAlias kAnims_c_borodo[] = { // Bandit
#include "remake_3d_anims_c_borodo.inc"
};
static const AnimAlias kAnims_c_borodo_g[] = { // Big Bandit
#include "remake_3d_anims_c_borodo_g.inc"
};
static const AnimAlias kAnims_c_borodo_t[] = { // Badge Bandit
#include "remake_3d_anims_c_borodo_t.inc"
};

// Bosses: Hooktail, Magnus von Grapple, Rawk Hawk, Macho Grubba, Doopliss (and as Mario), Blooper and its arms
static const AnimAlias kAnims_c_gonbaba[] = { // Hooktail
#include "remake_3d_anims_c_gonbaba.inc"
};
static const AnimAlias kAnims_c_gonbaba4[] = { // Hooktail eating the audience
#include "remake_3d_anims_c_gonbaba4.inc"
};
static const AnimAlias kAnims_c_mb_robo_1b[] = { // Magnus von Grapple
#include "remake_3d_anims_c_mb_robo_1b.inc"
};
static const AnimAlias kAnims_c_bred_h[] = { // Rawk Hawk
#include "remake_3d_anims_c_bred_h.inc"
};
static const AnimAlias kAnims_c_m_gansu[] = { // Macho Grubba
#include "remake_3d_anims_c_m_gansu.inc"
};
static const AnimAlias kAnims_c_ranpel[] = { // Doopliss
#include "remake_3d_anims_c_ranpel.inc"
};
static const AnimAlias kAnims_c_mario[] = { // Doopliss as Mario
#include "remake_3d_anims_c_mario.inc"
};
static const AnimAlias kAnims_c_gesso[] = { // Blooper
#include "remake_3d_anims_c_gesso.inc"
};
static const AnimAlias kAnims_c_gesso2[] = { // Blooper's right tentacle
#include "remake_3d_anims_c_gesso2.inc"
};
static const AnimAlias kAnims_c_gesso3[] = { // Blooper's left tentacle
#include "remake_3d_anims_c_gesso3.inc"
};

#define REMAKE_ROWS_EN1 \
    /* Goombas */ \
    REMAKE_CHAR_PRE("c_kuribo", "KUR_", "KUR", kAnims_c_kuribo_kur, 0.91f), \
    REMAKE_CHAR_PRE("c_kuribo", "TGK_", "#h6918a091f7839694", kAnims_c_kuribo_tgk, 0.90f), \
    REMAKE_CHAR_PRE("c_kuribo", "PTK_", "#h6926c391f7900f69", kAnims_c_kuribo_ptk, 0.92f), \
    REMAKE_CHAR_PRE("c_kuribo_h", "KUR_", "#h783f3fdf61155b5f", kAnims_c_kuribo_h_kur, 0.90f), \
    REMAKE_CHAR_PRE("c_kuribo_h", "TGK_", "#h186fb407949957d4", kAnims_c_kuribo_h_tgk, 0.90f), \
    REMAKE_CHAR_PRE("c_kuribo_h", "PTK_", "#h3ced7207a9c9b513", kAnims_c_kuribo_h_ptk, 0.92f), \
    REMAKE_CHAR_PRE("c_kuribo_y", "KUR_", "#h783f4edf611574dc", kAnims_c_kuribo_y_kur, 0.90f), \
    REMAKE_CHAR_PRE("c_kuribo_y", "TGK_", "#h186fa50794993e57", kAnims_c_kuribo_y_tgk, 0.90f), \
    REMAKE_CHAR_PRE("c_kuribo_y", "PTK_", "#h3ced8107a9c9ce90", kAnims_c_kuribo_y_ptk, 0.92f), \
    REMAKE_CHAR("c_kuri_h", "#h783f45df61156591", kAnims_c_kuri_h, 0.91f), \
    /* Koopas */ \
    REMAKE_CHAR_PRE("c_nokoteki", "NKT_", "#h50f4c0c63574db2e", kAnims_c_nokoteki_nkt, 0.99f), \
    REMAKE_CHAR_PRE("c_nokoteki", "PTP_", "PATY", kAnims_c_nokoteki_ptp, 0.99f), \
    REMAKE_CHAR_PRE("c_touginoko", "NKT_", "#h04bf07ccd590eb35", kAnims_c_touginoko_nkt, 0.99f), \
    REMAKE_CHAR_PRE("c_touginoko", "PTP_", "#hbe747801917cb7e0", kAnims_c_touginoko_ptp, 0.99f), \
    REMAKE_CHAR_PRE("c_uranoko", "NKT_", "#h04b0f4ccd5848d90", kAnims_c_uranoko_nkt, 0.99f), \
    REMAKE_CHAR_PRE("c_uranoko", "PTP_", "#hbe9d4b01919f707d", kAnims_c_uranoko_ptp, 0.99f), \
    REMAKE_CHAR_PRE("c_yaminoko", "NKT_", "#h04bf0eccd590f71a", kAnims_c_yaminoko_nkt, 0.99f), \
    REMAKE_CHAR_PRE("c_yaminoko", "PTP_", "#hbe748101917cc72b", kAnims_c_yaminoko_ptp, 0.99f), \
    /* Fuzzies */ \
    REMAKE_CHAR("c_chorobon", "CBN", kAnims_c_chorobon, 1.01f), \
    REMAKE_CHAR("c_chorobon_k", "#h830b0b7e3becc0d9", kAnims_c_chorobon_k, 1.01f), \
    REMAKE_CHAR("c_chorobon_g", "#hb122c59c3e84f507", kAnims_c_chorobon_g, 1.01f), \
    REMAKE_CHAR("c_chorobon_f", "#hb122c49c3e84f354", kAnims_c_chorobon_f, 1.01f), \
    /* Clefts */ \
    REMAKE_CHAR("c_sinnosuke", "SNK", kAnims_c_sinnosuke, 0.89f), \
    REMAKE_CHAR("c_sinnosuke_h", "#h6d728d2450b7476f", kAnims_c_sinnosuke_h, 0.89f), \
    REMAKE_CHAR("c_sinemon", "SMN", kAnims_c_sinemon, 0.88f), \
    REMAKE_CHAR("c_sinemon_w", "#hd94d98cdc19f2406", kAnims_c_sinemon_w, 0.88f), \
    REMAKE_CHAR("c_sinemon_h", "#h872720245f31c793", kAnims_c_sinemon_h, 0.88f), \
    REMAKE_CHAR("c_sinemon_a", "#h872727245f31d378", kAnims_c_sinemon_a, 0.59f), \
    REMAKE_CHAR("c_sinemon_m", "#h872723245f31ccac", kAnims_c_sinemon_m, 0.59f), \
    /* Buzzies */ \
    REMAKE_CHAR_PRE("c_met", "MET_", "MET", kAnims_c_met_met, 0.95f), \
    REMAKE_CHAR_PRE("c_met", "SMT_", "MET", kAnims_c_met_smt, 0.95f), \
    REMAKE_CHAR_PRE("c_met", "TMT_", "#h93c257362f42ea60", kAnims_c_met_tmt, 0.96f), \
    REMAKE_CHAR_PRE("c_met", "STM_", "#h93c257362f42ea60", kAnims_c_met_stm, 0.96f), \
    REMAKE_CHAR_PRE("c_met", "PMT_", "#h93b53a362f382ebd", kAnims_c_met_pmt, 0.88f), \
    REMAKE_CHAR_PRE("c_met", "PTM_", "#h13c0b61bbbc06a0c", kAnims_c_met_ptm, 0.88f), \
    REMAKE_CHAR_PRE("c_met_h", "TMT_", "#h562459124eb3e1f8", kAnims_c_met_h_tmt, 0.95f), \
    REMAKE_CHAR_PRE("c_met_h", "STM_", "#h562459124eb3e1f8", kAnims_c_met_h_stm, 0.95f), \
    /* The rest of the prologue to chapter 4, and the Pit's first */ \
    REMAKE_CHAR("c_togedaruma", "TGD", kAnims_c_togedaruma, 0.93f), \
    REMAKE_CHAR("c_monban", "MBN", kAnims_c_monban, 0.90f), \
    REMAKE_CHAR("c_monban_t", "#h666977af70cd76bb", kAnims_c_monban_t, 0.90f), \
    REMAKE_CHAR("c_paid", "PAD", kAnims_c_paid, 0.93f), \
    REMAKE_CHAR("c_pakflwr", "PKF", kAnims_c_pakflwr, 0.91f), \
    REMAKE_CHAR("c_pakflwr_t", "#hc0f390191de245de", kAnims_c_pakflwr_t, 0.91f), \
    REMAKE_CHAR("c_teresa", "TRS", kAnims_c_teresa, 0.65f), \
    REMAKE_CHAR("c_teresa_p", "#h703960fab54f7280", kAnims_c_teresa_p, 0.65f), \
    REMAKE_CHAR_BACK("c_basabasa", "BSA", "#h3110b88bb78ae411", kAnims_c_basabasa, 1.24f), \
    REMAKE_CHAR("c_cyuru", "#hfc083e71fa490294", kAnims_c_cyuru, 1.24f), \
    REMAKE_CHAR("c_pansy", "PNS", kAnims_c_pansy, 0.94f), \
    REMAKE_CHAR("c_bomhey", "BOM", kAnims_c_bomhey, 1.07f), \
    REMAKE_CHAR("c_togezo", "TGZ", kAnims_c_togezo, 1.35f), \
    REMAKE_CHAR_BACK("c_jugemu", "JGM", "#h6baaed1587f95b51", kAnims_c_jugemu, 1.16f), \
    REMAKE_CHAR("c_burosu_h", "#h510304a76914a4ce", kAnims_c_burosu_h, 0.91f), \
    REMAKE_CHAR("c_burosu_b", "BRSB", kAnims_c_burosu_b, 1.17f), \
    REMAKE_CHAR("c_burosu_f", "#h5102fea769149a9c", kAnims_c_burosu_f, 0.98f), \
    REMAKE_CHAR("c_sanbo", "SNB", kAnims_c_sanbo, 0.88f), \
    REMAKE_CHAR("c_borodo", "BRD", kAnims_c_borodo, 0.94f), \
    REMAKE_CHAR_BACK("c_borodo_g", "#h5127e3a7693388f8", "#h888a824cfeccd6c2", kAnims_c_borodo_g, 0.94f), \
    REMAKE_CHAR("c_borodo_t", "BRDB", kAnims_c_borodo_t, 0.94f), \
    /* Bosses */ \
    REMAKE_CHAR("c_gonbaba", "GBB", kAnims_c_gonbaba, 0.90f), \
    REMAKE_CHAR("c_gonbaba4", "#hd5cb5c55dea79d23", kAnims_c_gonbaba4, 0.94f), \
    REMAKE_CHAR("c_mb_robo_1b", "BTD", kAnims_c_mb_robo_1b, 0.94f), \
    REMAKE_CHAR_BACK("c_bred_h", "GHK", "#hc9f7d864e69a154f", kAnims_c_bred_h, 0.93f), \
    REMAKE_CHAR("c_m_gansu", "#h7dea39feebef3ce6", kAnims_c_m_gansu, 1.00f), \
    REMAKE_CHAR("c_ranpel", "RPL", kAnims_c_ranpel, 0.93f), \
    REMAKE_CHAR("c_mario", "#h5f654faf6d4b5c3d", kAnims_c_mario, 1.13f), \
    REMAKE_CHAR("c_gesso", "GES", kAnims_c_gesso, 0.92f), \
    REMAKE_CHAR("c_gesso2", "#hdfdcee4c69a6816b", kAnims_c_gesso2, 0.94f), \
    REMAKE_CHAR("c_gesso3", "#hdfdcee4c69a6816b", kAnims_c_gesso3, 0.94f), \
    /* (end of en1) */
