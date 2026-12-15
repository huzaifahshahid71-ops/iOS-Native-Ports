/* Remake models: the townsfolk and story NPCs (Rogueport, Petalburg, Boggly Woods, Glitzville, Twilight Town,
 * Keelhaul Key, the Excess Express, Poshley Heights, Fahr Outpost, the X-Naut Fortress, the story's cast), names
 * and numbers only. Each GameCube file's remake model and animation pairs are the remake's own (its NPC model table,
 * keyed by the GameCube tribe name, read on the device); the few the table lacks are marked "?" in the .inc files.
 * fit: Mario's rule (his 1.3 puts MAR's wait pose at 0.945 x the GameCube height): fit = 0.945 x rest height /
 * wait-pose height (N_WaitA1 frame 0) of the remake model.
 *
 * Included once before kRemakeChars: it declares the alias tables and REMAKE_ROWS_NPC, the rows, which
 * remake_3d_chars.inc places inside the table. Files the enemy packets (en1, en2) also draw (Professor Frankly,
 * Rawk Hawk, Gus, King Bandit, Doopliss, Embers, Kammy, Lord Crump, Beldam, Marilyn, Grodus, the X-Nauts) are
 * their rows, not these. Checked by tools/port/anim_parity.py remake --char all. */
static const AnimAlias kAnims_c_kinopio[] = {
#include "remake_3d_anims_c_kinopio.inc"
};
static const AnimAlias kAnims_c_kinopio_b[] = {
#include "remake_3d_anims_c_kinopio_b.inc"
};
static const AnimAlias kAnims_c_kinopio_g[] = {
#include "remake_3d_anims_c_kinopio_g.inc"
};
static const AnimAlias kAnims_c_kinopiko[] = {
#include "remake_3d_anims_c_kinopiko.inc"
};
static const AnimAlias kAnims_c_kinopiko_p[] = {
#include "remake_3d_anims_c_kinopiko_p.inc"
};
static const AnimAlias kAnims_c_kinopiko_v[] = {
#include "remake_3d_anims_c_kinopiko_v.inc"
};
static const AnimAlias kAnims_c_kinopiko_g[] = {
#include "remake_3d_anims_c_kinopiko_g.inc"
};
static const AnimAlias kAnims_c_kokinopio[] = {
#include "remake_3d_anims_c_kokinopio.inc"
};
static const AnimAlias kAnims_c_kokinopio_g[] = {
#include "remake_3d_anims_c_kokinopio_g.inc"
};
static const AnimAlias kAnims_c_kokinopio_b[] = {
#include "remake_3d_anims_c_kokinopio_b.inc"
};
static const AnimAlias kAnims_c_kokinopio_y[] = {
#include "remake_3d_anims_c_kokinopio_y.inc"
};
static const AnimAlias kAnims_c_jpiko_p[] = {
#include "remake_3d_anims_c_jpiko_p.inc"
};
static const AnimAlias kAnims_c_flower[] = {
#include "remake_3d_anims_c_flower.inc"
};
static const AnimAlias kAnims_c_flower_b[] = {
#include "remake_3d_anims_c_flower_b.inc"
};
static const AnimAlias kAnims_c_deale[] = {
#include "remake_3d_anims_c_deale.inc"
};
static const AnimAlias kAnims_c_levela[] = {
#include "remake_3d_anims_c_levela.inc"
};
static const AnimAlias kAnims_c_mania[] = {
#include "remake_3d_anims_c_mania.inc"
};
static const AnimAlias kAnims_c_uranai[] = {
#include "remake_3d_anims_c_uranai.inc"
};
static const AnimAlias kAnims_c_majinai[] = {
#include "remake_3d_anims_c_majinai.inc"
};
static const AnimAlias kAnims_c_joho_a[] = {
#include "remake_3d_anims_c_joho_a.inc"
};
static const AnimAlias kAnims_c_joho_b[] = {
#include "remake_3d_anims_c_joho_b.inc"
};
static const AnimAlias kAnims_c_botta[] = {
#include "remake_3d_anims_c_botta.inc"
};
static const AnimAlias kAnims_c_gshop_m[] = {
#include "remake_3d_anims_c_gshop_m.inc"
};
static const AnimAlias kAnims_c_gshop_w[] = {
#include "remake_3d_anims_c_gshop_w.inc"
};
static const AnimAlias kAnims_c_tyusan_t[] = {
#include "remake_3d_anims_c_tyusan_t.inc"
};
static const AnimAlias kAnims_c_bteresa[] = {
#include "remake_3d_anims_c_bteresa.inc"
};
// the US Boo clerk (c_bteresa2, gor_03's badge shop and the credits: the US version's own model, plain S_1/W_1 names
// where JP's c_bteresa has BTS_*): the remake has the JP clerk only, so it stands for both. Rows as
// remake_3d_anims_c_bteresa.inc's, by the US names
static const AnimAlias kAnims_c_bteresa2[] = {
    {"Z_1", "#hc08da950d1a4aa68"}, {"S_1", "N_WaitA1"}, {"W_1", "#h83f8958fca94a795"}, {"R_1", "#h7e2726eb49dfb9fd"}, {"T_1", "#hcb7eb337fbb35a1a"},
};
static const AnimAlias kAnims_c_kiza[] = {
#include "remake_3d_anims_c_kiza.inc"
};
static const AnimAlias kAnims_c_kino_ji[] = {
#include "remake_3d_anims_c_kino_ji.inc"
};
static const AnimAlias kAnims_c_borodo_n[] = {
#include "remake_3d_anims_c_borodo_n.inc"
};
static const AnimAlias kAnims_c_binbo[] = {
#include "remake_3d_anims_c_binbo.inc"
};
static const AnimAlias kAnims_c_m_buka[] = {
#include "remake_3d_anims_c_m_buka.inc"
};
static const AnimAlias kAnims_c_m_boss[] = {
#include "remake_3d_anims_c_m_boss.inc"
};
static const AnimAlias kAnims_c_m_waka[] = {
#include "remake_3d_anims_c_m_waka.inc"
};
static const AnimAlias kAnims_c_m_ojo[] = {
#include "remake_3d_anims_c_m_ojo.inc"
};
static const AnimAlias kAnims_c_pub_m[] = {
#include "remake_3d_anims_c_pub_m.inc"
};
static const AnimAlias kAnims_c_barten[] = {
#include "remake_3d_anims_c_barten.inc"
};
static const AnimAlias kAnims_c_cook[] = {
#include "remake_3d_anims_c_cook.inc"
};
static const AnimAlias kAnims_c_puku_s[] = {
#include "remake_3d_anims_c_puku_s.inc"
};
static const AnimAlias kAnims_c_suifu_b[] = {
#include "remake_3d_anims_c_suifu_b.inc"
};
static const AnimAlias kAnims_c_kuribo_n[] = {
#include "remake_3d_anims_c_kuribo_n.inc"
};
static const AnimAlias kAnims_c_bom_n[] = {
#include "remake_3d_anims_c_bom_n.inc"
};
static const AnimAlias kAnims_c_bom_deb[] = {
#include "remake_3d_anims_c_bom_deb.inc"
};
static const AnimAlias kAnims_c_tyusan[] = {
#include "remake_3d_anims_c_tyusan.inc"
};
static const AnimAlias kAnims_c_tyutyu_t[] = {
#include "remake_3d_anims_c_tyutyu_t.inc"
};
static const AnimAlias kAnims_c_roten[] = {
#include "remake_3d_anims_c_roten.inc"
};
static const AnimAlias kAnims_c_roten_o[] = {
#include "remake_3d_anims_c_roten_o.inc"
};
static const AnimAlias kAnims_c_roten_g[] = {
#include "remake_3d_anims_c_roten_g.inc"
};
static const AnimAlias kAnims_c_nazo[] = {
#include "remake_3d_anims_c_nazo.inc"
};
static const AnimAlias kAnims_c_paretta[] = {
#include "remake_3d_anims_c_paretta.inc"
};
static const AnimAlias kAnims_c_mokomoko[] = {
#include "remake_3d_anims_c_mokomoko.inc"
};
static const AnimAlias kAnims_c_p_majin[] = {
#include "remake_3d_anims_c_p_majin.inc"
};
static const AnimAlias kAnims_c_lp_gesso[] = {
#include "remake_3d_anims_c_lp_gesso.inc"
};
static const AnimAlias kAnims_c_lp_bom[] = {
#include "remake_3d_anims_c_lp_bom.inc"
};
static const AnimAlias kAnims_c_lp_met[] = {
#include "remake_3d_anims_c_lp_met.inc"
};
static const AnimAlias kAnims_c_lp_pansy[] = {
#include "remake_3d_anims_c_lp_pansy.inc"
};
static const AnimAlias kAnims_c_lp_moa[] = {
#include "remake_3d_anims_c_lp_moa.inc"
};
static const AnimAlias kAnims_c_nokonoko[] = {
#include "remake_3d_anims_c_nokonoko.inc"
};
static const AnimAlias kAnims_c_nokopapa[] = {
#include "remake_3d_anims_c_nokopapa.inc"
};
static const AnimAlias kAnims_c_nokoson[] = {
#include "remake_3d_anims_c_nokoson.inc"
};
static const AnimAlias kAnims_c_nokorin[] = {
#include "remake_3d_anims_c_nokorin.inc"
};
static const AnimAlias kAnims_c_puni[] = {
#include "remake_3d_anims_c_puni.inc"
};
static const AnimAlias kAnims_c_toge[] = {
#include "remake_3d_anims_c_toge.inc"
};
static const AnimAlias kAnims_c_pguide[] = {
#include "remake_3d_anims_c_pguide.inc"
};
static const AnimAlias kAnims_c_psister[] = {
#include "remake_3d_anims_c_psister.inc"
};
static const AnimAlias kAnims_c_prival[] = {
#include "remake_3d_anims_c_prival.inc"
};
static const AnimAlias kAnims_c_tchibi[] = {
#include "remake_3d_anims_c_tchibi.inc"
};
static const AnimAlias kAnims_c_psoncho[] = {
#include "remake_3d_anims_c_psoncho.inc"
};
static const AnimAlias kAnims_c_pshop[] = {
#include "remake_3d_anims_c_pshop.inc"
};
static const AnimAlias kAnims_c_pjoho[] = {
#include "remake_3d_anims_c_pjoho.inc"
};
static const AnimAlias kAnims_c_ksikowa[] = {
#include "remake_3d_anims_c_ksikowa.inc"
};
static const AnimAlias kAnims_c_bijo[] = {
#include "remake_3d_anims_c_bijo.inc"
};
static const AnimAlias kAnims_c_gans[] = {
#include "remake_3d_anims_c_gans.inc"
};
static const AnimAlias kAnims_c_guard[] = {
#include "remake_3d_anims_c_guard.inc"
};
static const AnimAlias kAnims_c_dance_r[] = {
#include "remake_3d_anims_c_dance_r.inc"
};
static const AnimAlias kAnims_c_dance_p[] = {
#include "remake_3d_anims_c_dance_p.inc"
};
static const AnimAlias kAnims_c_dance_k[] = {
#include "remake_3d_anims_c_dance_k.inc"
};
static const AnimAlias kAnims_c_hotdog[] = {
#include "remake_3d_anims_c_hotdog.inc"
};
static const AnimAlias kAnims_c_report[] = {
#include "remake_3d_anims_c_report.inc"
};
static const AnimAlias kAnims_c_k_chof[] = {
#include "remake_3d_anims_c_k_chof.inc"
};
static const AnimAlias kAnims_c_jugem_n[] = {
#include "remake_3d_anims_c_jugem_n.inc"
};
static const AnimAlias kAnims_c_jugem_c[] = {
#include "remake_3d_anims_c_jugem_c.inc"
};
static const AnimAlias kAnims_c_f_mura[] = {
#include "remake_3d_anims_c_f_mura.inc"
};
static const AnimAlias kAnims_c_f_mama[] = {
#include "remake_3d_anims_c_f_mama.inc"
};
static const AnimAlias kAnims_c_f_child_a[] = {
#include "remake_3d_anims_c_f_child_a.inc"
};
static const AnimAlias kAnims_c_f_child_b[] = {
#include "remake_3d_anims_c_f_child_b.inc"
};
static const AnimAlias kAnims_c_f_child_c[] = {
#include "remake_3d_anims_c_f_child_c.inc"
};
static const AnimAlias kAnims_c_f_son[] = {
#include "remake_3d_anims_c_f_son.inc"
};
static const AnimAlias kAnims_c_f_oji[] = {
#include "remake_3d_anims_c_f_oji.inc"
};
static const AnimAlias kAnims_c_f_oba[] = {
#include "remake_3d_anims_c_f_oba.inc"
};
static const AnimAlias kAnims_c_f_karas[] = {
#include "remake_3d_anims_c_f_karas.inc"
};
static const AnimAlias kAnims_c_f_owm[] = {
#include "remake_3d_anims_c_f_owm.inc"
};
static const AnimAlias kAnims_c_bubusan[] = {
#include "remake_3d_anims_c_bubusan.inc"
};
static const AnimAlias kAnims_c_gara[] = {
#include "remake_3d_anims_c_gara.inc"
};
static const AnimAlias kAnims_c_marco[] = {
#include "remake_3d_anims_c_marco.inc"
};
static const AnimAlias kAnims_c_megane[] = {
#include "remake_3d_anims_c_megane.inc"
};
static const AnimAlias kAnims_c_odo_k[] = {
#include "remake_3d_anims_c_odo_k.inc"
};
static const AnimAlias kAnims_c_suifu_k[] = {
#include "remake_3d_anims_c_suifu_k.inc"
};
static const AnimAlias kAnims_c_boro_k[] = {
#include "remake_3d_anims_c_boro_k.inc"
};
static const AnimAlias kAnims_c_koburon[] = {
#include "remake_3d_anims_c_koburon.inc"
};
static const AnimAlias kAnims_c_unten[] = {
#include "remake_3d_anims_c_unten.inc"
};
static const AnimAlias kAnims_c_rose[] = {
#include "remake_3d_anims_c_rose.inc"
};
static const AnimAlias kAnims_c_kinodebu[] = {
#include "remake_3d_anims_c_kinodebu.inc"
};
static const AnimAlias kAnims_c_powan[] = {
#include "remake_3d_anims_c_powan.inc"
};
static const AnimAlias kAnims_c_ghost_k[] = {
#include "remake_3d_anims_c_ghost_k.inc"
};
static const AnimAlias kAnims_c_haiyu[] = {
#include "remake_3d_anims_c_haiyu.inc"
};
static const AnimAlias kAnims_c_smoko[] = {
#include "remake_3d_anims_c_smoko.inc"
};
static const AnimAlias kAnims_c_hanbai[] = {
#include "remake_3d_anims_c_hanbai.inc"
};
static const AnimAlias kAnims_c_shasho_g[] = {
#include "remake_3d_anims_c_shasho_g.inc"
};
static const AnimAlias kAnims_c_puku_c[] = {
#include "remake_3d_anims_c_puku_c.inc"
};
static const AnimAlias kAnims_c_waitress[] = {
#include "remake_3d_anims_c_waitress.inc"
};
static const AnimAlias kAnims_c_papab[] = {
#include "remake_3d_anims_c_papab.inc"
};
static const AnimAlias kAnims_c_mamab[] = {
#include "remake_3d_anims_c_mamab.inc"
};
static const AnimAlias kAnims_c_konari[] = {
#include "remake_3d_anims_c_konari.inc"
};
static const AnimAlias kAnims_c_shasho_b[] = {
#include "remake_3d_anims_c_shasho_b.inc"
};
static const AnimAlias kAnims_c_yoshi[] = {
#include "remake_3d_anims_c_yoshi.inc"
};
static const AnimAlias kAnims_c_resaresa[] = {
#include "remake_3d_anims_c_resaresa.inc"
};
static const AnimAlias kAnims_c_sebaschan[] = {
#include "remake_3d_anims_c_sebaschan.inc"
};
static const AnimAlias kAnims_c_bomson[] = {
#include "remake_3d_anims_c_bomson.inc"
};
static const AnimAlias kAnims_c_hito_b[] = {
#include "remake_3d_anims_c_hito_b.inc"
};
static const AnimAlias kAnims_c_bwhite[] = {
#include "remake_3d_anims_c_bwhite.inc"
};
static const AnimAlias kAnims_c_bom_sen[] = {
#include "remake_3d_anims_c_bom_sen.inc"
};
static const AnimAlias kAnims_c_hkoopa[] = {
#include "remake_3d_anims_c_hkoopa.inc"
};

// the rows, placed inside kRemakeChars by remake_3d_chars.inc
#define REMAKE_ROWS_NPC \
    /* ---- Rogueport ---- */ \
    /* Toad */ \
    REMAKE_CHAR_BACK("c_kinopio", "KNP", "#h548425f9aa0fe97e", kAnims_c_kinopio, 0.92f), \
    /* Toad, blue */ \
    REMAKE_CHAR("c_kinopio_b", "#h8e5904dedc98a382", kAnims_c_kinopio_b, 0.92f), \
    /* Toad, green */ \
    REMAKE_CHAR("c_kinopio_g", "#h8e5901dedc989e69", kAnims_c_kinopio_g, 0.92f), \
    /* Toadette */ \
    REMAKE_CHAR_BACK("c_kinopiko", "#h8e590ddedc98b2cd", "#hb21636d07202dbe5", kAnims_c_kinopiko, 0.92f), \
    /* Toadette, pink */ \
    REMAKE_CHAR("c_kinopiko_p", "#h7a052eb0d77780c7", kAnims_c_kinopiko_p, 0.92f), \
    /* Toadette, purple */ \
    REMAKE_CHAR("c_kinopiko_v", "#h7a052cb0d7777d61", kAnims_c_kinopiko_v, 0.92f), \
    /* ---- Excess Express ---- */ \
    /* Toadette, green (souvenirs) */ \
    REMAKE_CHAR("c_kinopiko_g", "#h7a051bb0d777607e", kAnims_c_kinopiko_g, 0.92f), \
    /* ---- Rogueport ---- */ \
    /* Toad child */ \
    REMAKE_CHAR("c_kokinopio", "#h7a0226b0d7753d58", kAnims_c_kokinopio, 0.94f), \
    /* Toad child, green */ \
    REMAKE_CHAR("c_kokinopio_g", "#h7a023bb0d7756107", kAnims_c_kokinopio_g, 0.94f), \
    /* Toad child, blue */ \
    REMAKE_CHAR("c_kokinopio_b", "#h7a0236b0d7755888", kAnims_c_kokinopio_b, 0.94f), \
    /* Toad child, lime */ \
    REMAKE_CHAR("c_kokinopio_y", "#hc6d3dd7e1c28687a", kAnims_c_kokinopio_y, 0.94f), \
    /* Trouble Center Toadette */ \
    REMAKE_CHAR("c_jpiko_p", "#h7a0518b0d7775b65", kAnims_c_jpiko_p, 0.93f), \
    /* Flower lady */ \
    REMAKE_CHAR("c_flower", "#h12d8dc85a492532e", kAnims_c_flower, 0.95f), \
    /* Flower lady, blue */ \
    REMAKE_CHAR("c_flower_b", "#h12d8cc85a49237fe", kAnims_c_flower_b, 0.95f), \
    /* power-up seller */ \
    REMAKE_CHAR("c_deale", "DAL", kAnims_c_deale, 0.92f), \
    /* power-down seller */ \
    REMAKE_CHAR("c_levela", "LVL", kAnims_c_levela, 0.93f), \
    /* Dazzle (star pieces) */ \
    REMAKE_CHAR("c_mania", "KRR", kAnims_c_mania, 0.93f), \
    /* Merlee */ \
    REMAKE_CHAR("c_uranai", "URN", kAnims_c_uranai, 0.92f), \
    /* Merluvlee */ \
    REMAKE_CHAR("c_majinai", "MJN", kAnims_c_majinai, 0.91f), \
    /* Ishnail (informant) */ \
    REMAKE_CHAR("c_joho_a", "JHK", kAnims_c_joho_a, 0.92f), \
    /* informant */ \
    REMAKE_CHAR("c_joho_b", "JHP", kAnims_c_joho_b, 0.92f), \
    /* Charlieton */ \
    REMAKE_CHAR("c_botta", "BTT", kAnims_c_botta, 0.93f), \
    /* shopkeeper */ \
    REMAKE_CHAR("c_gshop_m", "#h79b416b0d73300d7", kAnims_c_gshop_m, 0.91f), \
    /* shop clerk */ \
    REMAKE_CHAR("c_gshop_w", "#hce523b7e20123af6", kAnims_c_gshop_w, 0.94f), \
    /* badge shop clerk */ \
    REMAKE_CHAR("c_tyusan_t", "#hbc7bc5fae005f099", kAnims_c_tyusan_t, 0.93f), \
    /* Boo clerk */ \
    REMAKE_CHAR_BACK("c_bteresa", "TRSC", "#he7fdbf9c7f22d861", kAnims_c_bteresa, 0.93f), \
    /* Boo clerk, US model (the remake's TRSC: no bunny ears, as JP) */ \
    REMAKE_CHAR_BACK("c_bteresa2", "TRSC", "#he7fdbf9c7f22d861", kAnims_c_bteresa2, 0.93f), \
    /* show-off (Kiza) */ \
    REMAKE_CHAR("c_kiza", "DOP", kAnims_c_kiza, 0.92f), \
    /* old Toad */ \
    REMAKE_CHAR("c_kino_ji", "#h79dc4db0d754b060", kAnims_c_kino_ji, 0.92f), \
    /* thief */ \
    REMAKE_CHAR("c_borodo_n", "#h5127e8a769339177", kAnims_c_borodo_n, 0.94f), \
    /* gang boss */ \
    REMAKE_CHAR("c_binbo", "SNL", kAnims_c_binbo, 0.92f), \
    /* Pianta mafia */ \
    REMAKE_CHAR("c_m_buka", "#h4e0b14af6374cafa", kAnims_c_m_buka, 0.93f), \
    /* Don Pianta */ \
    REMAKE_CHAR("c_m_boss", "#h119ede05ff7476a8", kAnims_c_m_boss, 0.92f), \
    /* Frankie */ \
    REMAKE_CHAR("c_m_waka", "#h4e0af9af63749d19", kAnims_c_m_waka, 0.93f), \
    /* Francesca */ \
    REMAKE_CHAR("c_m_ojo", "#h119eda05ff746fdc", kAnims_c_m_ojo, 0.93f), \
    /* pub master */ \
    REMAKE_CHAR("c_pub_m", "MST", kAnims_c_pub_m, 0.92f), \
    /* underground bartender */ \
    REMAKE_CHAR("c_barten", "#h7a0520b0d77768fd", kAnims_c_barten, 0.93f), \
    /* Zess T. */ \
    REMAKE_CHAR_BACK("c_cook", "#h8e5908dedc98aa4e", "#h64ab8752e6497ecc", kAnims_c_cook, 1.23f), \
    /* blimp attendant */ \
    REMAKE_CHAR("c_puku_s", "#h99bd6567836b0beb", kAnims_c_puku_s, 0.92f), \
    /* sailor Bob-omb */ \
    REMAKE_CHAR_BACK("c_suifu_b", "BOMS", "#h8cd60a36b246988c", kAnims_c_suifu_b, 0.92f), \
    /* NPC Goomba */ \
    REMAKE_CHAR("c_kuribo_n", "#h783f3ddf611557f9", kAnims_c_kuribo_n, 0.94f), \
    /* NPC Bob-omb */ \
    REMAKE_CHAR("c_bom_n", "#he227d3a72ac8ecc5", kAnims_c_bom_n, 0.93f), \
    /* fat Bob-omb */ \
    REMAKE_CHAR("c_bom_deb", "#h12ad8c0db37b358f", kAnims_c_bom_deb, 0.91f), \
    /* mouse */ \
    REMAKE_CHAR("c_tyusan", "#hbc7bd4fae0060a16", kAnims_c_tyusan, 0.93f), \
    /* town Ms. Mowz */ \
    REMAKE_CHAR("c_tyutyu_t", "#h80f2fa79bad16cea", kAnims_c_tyutyu_t, 0.93f), \
    /* stall keeper */ \
    REMAKE_CHAR_BACK("c_roten", "RTN", "#hae4a4b4bd3d88d53", kAnims_c_roten, 0.92f), \
    /* stall keeper, red */ \
    REMAKE_CHAR("c_roten_o", "#h07d9ff2c1248002f", kAnims_c_roten_o, 0.92f), \
    /* stall keeper, green */ \
    REMAKE_CHAR("c_roten_g", "RTNG", kAnims_c_roten_g, 0.92f), \
    /* mysterious man */ \
    REMAKE_CHAR("c_nazo", "NZO", kAnims_c_nazo, 0.93f), \
    /* Paretta */ \
    REMAKE_CHAR("c_paretta", "#h50f4b9c63574cf49", kAnims_c_paretta, 0.97f), \
    /* Mokomoko */ \
    REMAKE_CHAR("c_mokomoko", "MKM", kAnims_c_mokomoko, 0.91f), \
    /* paper genie */ \
    REMAKE_CHAR("c_p_majin", "PMJ", kAnims_c_p_majin, 0.70f), \
    /* ---- Luigi's party ---- */ \
    /* Blooey */ \
    REMAKE_CHAR("c_lp_gesso", "#h7b36007d52ff1b8f", kAnims_c_lp_gesso, 0.93f), \
    /* Cherry (Bob-omb) */ \
    REMAKE_CHAR("c_lp_bom", "BOMC", kAnims_c_lp_bom, 0.92f), \
    /* Torque (Clubba) */ \
    REMAKE_CHAR("c_lp_met", "#h80be3faf7fd07c67", kAnims_c_lp_met, 0.93f), \
    /* Hayzee */ \
    REMAKE_CHAR("c_lp_pansy", "RKG", kAnims_c_lp_pansy, 0.92f), \
    /* Screamy */ \
    REMAKE_CHAR("c_lp_moa", "SKR", kAnims_c_lp_moa, 0.86f), \
    /* ---- Petalburg ---- */ \
    /* Koopa */ \
    REMAKE_CHAR("c_nokonoko", "NOK", kAnims_c_nokonoko, 0.94f), \
    /* Koops' father */ \
    REMAKE_CHAR("c_nokopapa", "#h50f4abc63574b77f", kAnims_c_nokopapa, 0.89f), \
    /* Mayor Kroop */ \
    REMAKE_CHAR("c_nokoson", "#h50f4bbc63574d2af", kAnims_c_nokoson, 0.92f), \
    /* Koopie Koo */ \
    REMAKE_CHAR("c_nokorin", "#h50f4b7c63574cbe3", kAnims_c_nokorin, 1.10f), \
    /* ---- Boggly Woods ---- */ \
    /* Puni */ \
    REMAKE_CHAR("c_puni", "PNI", kAnims_c_puni, 0.88f), \
    /* Jabbi */ \
    REMAKE_CHAR("c_toge", "TGE", kAnims_c_toge, 1.13f), \
    /* Punio */ \
    REMAKE_CHAR_BACK("c_pguide", "#ha8c8c41910b5f44b", "#h46f5fc336a247d77", kAnims_c_pguide, 0.86f), \
    /* Petuni */ \
    REMAKE_CHAR("c_psister", "#ha8c8d81910b61647", kAnims_c_psister, 0.86f), \
    /* Puniper */ \
    REMAKE_CHAR("c_prival", "#ha8c8d71910b61494", kAnims_c_prival, 0.86f), \
    /* small Jabbi */ \
    REMAKE_CHAR("c_tchibi", "#hff6865fa755a67ed", kAnims_c_tchibi, 0.93f), \
    /* Puni Elder */ \
    REMAKE_CHAR("c_psoncho", "#ha8c8bd1910b5e866", kAnims_c_psoncho, 0.89f), \
    /* Puni shopkeeper */ \
    REMAKE_CHAR("c_pshop", "#h835d419765677b7d", kAnims_c_pshop, 0.92f), \
    /* Puni informant */ \
    REMAKE_CHAR("c_pjoho", "#ha8c8bf1910b5ebcc", kAnims_c_pjoho, 0.91f), \
    /* ---- Glitzville ---- */ \
    /* Jolene */ \
    REMAKE_CHAR_BACK("c_ksikowa", "#h7a052bb0d7777bae", "#h76eeba8bbf13e7ac", kAnims_c_ksikowa, 0.92f), \
    /* beauty */ \
    REMAKE_CHAR("c_bijo", "#h79e71cb0d75e64a2", kAnims_c_bijo, 0.92f), \
    /* Grubba */ \
    REMAKE_CHAR_BACK("c_gans", "#h85a3fd7d5967fed3", "#h00e3e1d585a23d2f", kAnims_c_gans, 0.93f), \
    /* guard */ \
    REMAKE_CHAR_BACK("c_guard", "GRD", "#h6747d045bc28b572", kAnims_c_guard, 0.93f), \
    /* dancer, red */ \
    REMAKE_CHAR("c_dance_r", "#h79d216b0d74bfe66", kAnims_c_dance_r, 0.92f), \
    /* dancer, pink */ \
    REMAKE_CHAR("c_dance_p", "#h79d214b0d74bfb00", kAnims_c_dance_p, 0.92f), \
    /* dancer, lime */ \
    REMAKE_CHAR("c_dance_k", "#h79d22bb0d74c2215", kAnims_c_dance_k, 0.92f), \
    /* hot dog seller */ \
    REMAKE_CHAR_BACK("c_hotdog", "HTD", "#h13c2c96593dc30f3", kAnims_c_hotdog, 0.93f), \
    /* reporter */ \
    REMAKE_CHAR("c_report", "RPT", kAnims_c_report, 0.92f), \
    /* Toad */ \
    REMAKE_CHAR("c_k_chof", "#h79ea76b0d7613367", kAnims_c_k_chof, 0.92f), \
    /* NPC Lakitu */ \
    REMAKE_CHAR("c_jugem_n", "#h9afe44e9b3c52060", kAnims_c_jugem_n, 0.93f), \
    /* cameraman Lakitu */ \
    REMAKE_CHAR("c_jugem_c", "#ha1c18260575330d0", kAnims_c_jugem_c, 0.92f), \
    /* ---- Twilight Town ---- */ \
    /* Twilighter */ \
    REMAKE_CHAR("c_f_mura", "#h918698ef668c5ab5", kAnims_c_f_mura, 0.93f), \
    /* Twilighter woman */ \
    REMAKE_CHAR("c_f_mama", "#hd410d6cb407e9368", kAnims_c_f_mama, 0.92f), \
    /* Twilighter child A */ \
    REMAKE_CHAR("c_f_child_a", "#hd729da5e970f253f", kAnims_c_f_child_a, 0.93f), \
    /* Twilighter child B */ \
    REMAKE_CHAR("c_f_child_b", "#hd729e25e970f32d7", kAnims_c_f_child_b, 0.93f), \
    /* Twilighter child C */ \
    REMAKE_CHAR("c_f_child_c", "#hd729e95e970f3ebc", kAnims_c_f_child_c, 0.93f), \
    /* Twilight mayor */ \
    REMAKE_CHAR("c_f_son", "#hd410c1cb407e6fb9", kAnims_c_f_son, 0.93f), \
    /* shopkeeper */ \
    REMAKE_CHAR("c_f_oji", "#hd736e55e9719c24c", kAnims_c_f_oji, 0.93f), \
    /* shopkeeper's wife */ \
    REMAKE_CHAR("c_f_oba", "#hd736ed5e9719cfe4", kAnims_c_f_oba, 0.93f), \
    /* crow */ \
    REMAKE_CHAR("c_f_karas", "KRS", kAnims_c_f_karas, 0.88f), \
    /* parrot */ \
    REMAKE_CHAR("c_f_owm", "OWM", kAnims_c_f_owm, 0.94f), \
    /* ---- Keelhaul Key ---- */ \
    /* pig */ \
    REMAKE_CHAR("c_bubusan", "PIG", kAnims_c_bubusan, 1.47f), \
    /* rough Bob-omb sailor */ \
    REMAKE_CHAR("c_gara", "#he227daa72ac8f8aa", kAnims_c_gara, 0.93f), \
    /* Flavio */ \
    REMAKE_CHAR_BACK("c_marco", "MRK", "#hc4a31235e9301a4b", kAnims_c_marco, 0.90f), \
    /* glasses sailor */ \
    REMAKE_CHAR("c_megane", "#ha5a97fee7a2fc518", kAnims_c_megane, 0.90f), \
    /* nervous sailor */ \
    REMAKE_CHAR_BACK("c_odo_k", "#h79f80ab0d76cb93f", "#h4cb3f88f7f47745b", kAnims_c_odo_k, 0.92f), \
    /* sailor Toad */ \
    REMAKE_CHAR_BACK("c_suifu_k", "#h79b40cb0d732efd9", "#h2114052af0c05231", kAnims_c_suifu_k, 0.89f), \
    /* ragged sailor */ \
    REMAKE_CHAR_BACK("c_boro_k", "#h9c53472b371ebdc6", "#hfbddff8c67ebc5d4", kAnims_c_boro_k, 0.92f), \
    /* ---- Excess Express ---- */ \
    /* Koburon */ \
    REMAKE_CHAR("c_koburon", "CBR", kAnims_c_koburon, 0.92f), \
    /* engineer */ \
    REMAKE_CHAR("c_unten", "KNPU", kAnims_c_unten, 0.92f), \
    /* Madame */ \
    REMAKE_CHAR("c_rose", "#h8e58f4dedc988852", kAnims_c_rose, 0.92f), \
    /* gourmet Toad */ \
    REMAKE_CHAR("c_kinodebu", "#h79dc51b0d754b72c", kAnims_c_kinodebu, 0.93f), \
    /* Pennington */ \
    REMAKE_CHAR_BACK("c_powan", "PWN", "#ha13ca3fbc6cd6aa0", kAnims_c_powan, 0.93f), \
    /* ghost */ \
    REMAKE_CHAR("c_ghost_k", "#h79dc67b0d754dc8e", kAnims_c_ghost_k, 0.93f), \
    /* actor */ \
    REMAKE_CHAR_BACK("c_haiyu", "#h799c56b0d71edbb6", "#hb7b42c70f87bec04", kAnims_c_haiyu, 0.93f), \
    /* salaryman */ \
    REMAKE_CHAR("c_smoko", "#h29e5a9af4e8f709a", kAnims_c_smoko, 0.91f), \
    /* train vendor */ \
    REMAKE_CHAR("c_hanbai", "#h79b41eb0d7330e6f", kAnims_c_hanbai, 0.92f), \
    /* conductor */ \
    REMAKE_CHAR("c_shasho_r", "#h79ea6ab0d7611f03", kAnims_c_shasho_g, 0.92f), \
    /* cook */ \
    REMAKE_CHAR_BACK("c_puku_c", "#h99b6356783649bad", "#h0a8f095b7df594c5", kAnims_c_puku_c, 0.85f), \
    /* waitress */ \
    REMAKE_CHAR("c_waitress", "#h8e58f1dedc988339", kAnims_c_waitress, 0.91f), \
    /* rich father */ \
    REMAKE_CHAR("c_papab", "#h12d6460db39dc3b1", kAnims_c_papab, 0.92f), \
    /* rich mother */ \
    REMAKE_CHAR("c_mamab", "#h128f6d0db3620353", kAnims_c_mamab, 0.92f), \
    /* rich child */ \
    REMAKE_CHAR("c_konari", "#h12882e0db35b7998", kAnims_c_konari, 0.92f), \
    /* station master */ \
    REMAKE_CHAR("c_shasho_b", "#h8a728b7dfa081b73", kAnims_c_shasho_b, 0.92f), \
    /* big Yoshi */ \
    REMAKE_CHAR("c_yoshi", "YOS", kAnims_c_yoshi, 0.89f), \
    /* ---- Poshley Heights ---- */ \
    /* Boo lady */ \
    REMAKE_CHAR("c_resaresa", "#h00f8e5021605028f", kAnims_c_resaresa, 1.02f), \
    /* Boo butler */ \
    REMAKE_CHAR("c_sebaschan", "#h00fcbe021608a921", kAnims_c_sebaschan, 0.93f), \
    /* ---- Fahr Outpost ---- */ \
    /* Fahr mayor */ \
    REMAKE_CHAR_BACK("c_bomson", "#h12da2e0db3a183c0", "#h98a53707a55dc2da", kAnims_c_bomson, 0.93f), \
    /* Fahr villagers */ \
    REMAKE_CHAR("c_hito_b", "#he227cda72ac8e293", kAnims_c_hito_b, 0.92f), \
    /* General White */ \
    REMAKE_CHAR("c_bwhite", "#h12e74c0db3ac4116", kAnims_c_bwhite, 0.94f), \
    /* parachuting Bob-omb (fit a guess: its rest pose holds the parachute, as the GameCube bounds likely do) */ \
    REMAKE_CHAR("c_bom_sen", "#h12d6440db39dc04b", kAnims_c_bom_sen, 0.93f), \
    /* ---- Story ---- */ \
    /* Bowser (blimp) */ \
    REMAKE_CHAR_BACK("c_hkoopa", "#heef34c9b989e6019", "#hff19d2971fcfe771", kAnims_c_hkoopa, 0.61f),
