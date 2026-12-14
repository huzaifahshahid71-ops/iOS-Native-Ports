/* Remake models, packet en2: the enemies and bosses of chapters 5-8, the epilogue and the deeper Pit of 100
 * Trials. Included once above kRemakeChars (its alias arrays); REMAKE_ROWS_EN2 goes inside the table. Codes and
 * most rows come from the remake's own model tables (its battle and NPC tables, read on the player's device). fit =
 * 0.944 x the remake model's rest height / its height standing (the GameCube file's S_1 as the remake plays it,
 * frame 0), the rule the partners' rows follow. Checked by tools/port/anim_parity.py remake --char all. */

/* Chapter 5: Cortez (his three forms, his bone pile, his weapons and the falling bones) */
static const AnimAlias kAnims_c_korutesu1[] = {
#include "remake_3d_anims_c_korutesu1.inc"
};
static const AnimAlias kAnims_c_korutesu2[] = {
#include "remake_3d_anims_c_korutesu2.inc"
};
static const AnimAlias kAnims_c_korutesu3[] = {
#include "remake_3d_anims_c_korutesu3.inc"
};
static const AnimAlias kAnims_c_honezuka[] = {
#include "remake_3d_anims_c_honezuka.inc"
};
static const AnimAlias kAnims_c_hone[] = {
#include "remake_3d_anims_c_hone.inc"
};
static const AnimAlias kAnims_c_hone2[] = {
#include "remake_3d_anims_c_hone2.inc"
};
static const AnimAlias kAnims_c_buki1[] = {
#include "remake_3d_anims_c_buki1.inc"
};
static const AnimAlias kAnims_c_buki2[] = {
#include "remake_3d_anims_c_buki2.inc"
};
static const AnimAlias kAnims_c_buki3[] = {
#include "remake_3d_anims_c_buki3.inc"
};
static const AnimAlias kAnims_c_buki4[] = {
#include "remake_3d_anims_c_buki4.inc"
};
static const AnimAlias kAnims_c_otitabuki[] = {
#include "remake_3d_anims_c_otitabuki.inc"
};

/* Chapter 5: Lava Bubble, Ember, Putrid Piranha, Bulky Bob-omb, Bill Blasters and Bullet Bills (and the Bombshell ones) */
static const AnimAlias kAnims_c_bubble[] = {
#include "remake_3d_anims_c_bubble.inc"
};
static const AnimAlias kAnims_c_phantom[] = {
#include "remake_3d_anims_c_phantom.inc"
};
static const AnimAlias kAnims_c_pakflwr_p[] = {
#include "remake_3d_anims_c_pakflwr_p.inc"
};
static const AnimAlias kAnims_c_giant[] = {
#include "remake_3d_anims_c_giant.inc"
};
static const AnimAlias kAnims_c_killtai[] = {
#include "remake_3d_anims_c_killtai.inc"
};
static const AnimAlias kAnims_c_kilr[] = {
#include "remake_3d_anims_c_kilr.inc"
};
static const AnimAlias kAnims_c_killtai_g[] = {
#include "remake_3d_anims_c_killtai_g.inc"
};
static const AnimAlias kAnims_c_kilr_g[] = {
#include "remake_3d_anims_c_kilr_g.inc"
};

/* Lord Crump, the X-Nauts (and Bowser's side-scrolling ones), Sir Grodus and his X */
static const AnimAlias kAnims_c_kanbu[] = {
#include "remake_3d_anims_c_kanbu.inc"
};
static const AnimAlias kAnims_c_kanbu_ibt[] = {
#include "remake_3d_anims_c_kanbu_ibt.inc"
};
static const AnimAlias kAnims_c_zako_n[] = {
#include "remake_3d_anims_c_zako_n.inc"
};
static const AnimAlias kAnims_c_zako_m[] = {
#include "remake_3d_anims_c_zako_m.inc"
};
static const AnimAlias kAnims_c_zako_e[] = {
#include "remake_3d_anims_c_zako_e.inc"
};
static const AnimAlias kAnims_c_zako_km[] = {
#include "remake_3d_anims_c_zako_km.inc"
};
static const AnimAlias kAnims_c_zako_kn[] = {
#include "remake_3d_anims_c_zako_kn.inc"
};
static const AnimAlias kAnims_c_shuryo[] = {
#include "remake_3d_anims_c_shuryo.inc"
};
static const AnimAlias kAnims_c_shuryo_p[] = {
#include "remake_3d_anims_c_shuryo_p.inc"
};

/* Chapter 6: Smorg and the Moamoas, the Puffs, Poison Pokey, Elmos */
static const AnimAlias kAnims_c_g_moamoa[] = {
#include "remake_3d_anims_c_g_moamoa.inc"
};
static const AnimAlias kAnims_c_g_moamoa_b[] = {
#include "remake_3d_anims_c_g_moamoa_b.inc"
};
static const AnimAlias kAnims_c_n_moa_a[] = {
#include "remake_3d_anims_c_n_moa_a.inc"
};
static const AnimAlias kAnims_c_n_moa_b[] = {
#include "remake_3d_anims_c_n_moa_b.inc"
};
static const AnimAlias kAnims_c_moa_a[] = {
#include "remake_3d_anims_c_moa_a.inc"
};
static const AnimAlias kAnims_c_moa_b[] = {
#include "remake_3d_anims_c_moa_b.inc"
};
static const AnimAlias kAnims_c_kmoon[] = {
#include "remake_3d_anims_c_kmoon.inc"
};
static const AnimAlias kAnims_c_kmoon_b[] = {
#include "remake_3d_anims_c_kmoon_b.inc"
};
static const AnimAlias kAnims_c_kmoon_wb[] = {
#include "remake_3d_anims_c_kmoon_wb.inc"
};
static const AnimAlias kAnims_c_kmoon_g[] = {
#include "remake_3d_anims_c_kmoon_g.inc"
};
static const AnimAlias kAnims_c_sanbo_m[] = {
#include "remake_3d_anims_c_sanbo_m.inc"
};
static const AnimAlias kAnims_c_elmos[] = {
#include "remake_3d_anims_c_elmos.inc"
};

/* Chapter 7: Frost Piranha, Bob-ulk, Yuxes, Sky-Blue Spiny, Dark Lakitu, Magnus von Grapple 2.0 */
static const AnimAlias kAnims_c_pakflwr_a[] = {
#include "remake_3d_anims_c_pakflwr_a.inc"
};
static const AnimAlias kAnims_c_heavy[] = {
#include "remake_3d_anims_c_heavy.inc"
};
static const AnimAlias kAnims_c_baria[] = {
#include "remake_3d_anims_c_baria.inc"
};
static const AnimAlias kAnims_c_baria_z[] = {
#include "remake_3d_anims_c_baria_z.inc"
};
static const AnimAlias kAnims_c_baria_c[] = {
#include "remake_3d_anims_c_baria_c.inc"
};
static const AnimAlias kAnims_c_togezo_b[] = {
#include "remake_3d_anims_c_togezo_b.inc"
};
static const AnimAlias kAnims_c_jugemu_b[] = {
#include "remake_3d_anims_c_jugemu_b.inc"
};
static const AnimAlias kAnims_c_mb_robo_2a[] = {
#include "remake_3d_anims_c_mb_robo_2a.inc"
};
static const AnimAlias kAnims_c_mb_robo_2b[] = {
#include "remake_3d_anims_c_mb_robo_2b.inc"
};
static const AnimAlias kAnims_c_mb_robo_c[] = {
#include "remake_3d_anims_c_mb_robo_c.inc"
};

/* Chapter 8: the Dry Bones family and their thrown bones, Chain Chomps, Wizzerds, Koopatrols */
static const AnimAlias kAnims_c_karon[] = {
#include "remake_3d_anims_c_karon.inc"
};
static const AnimAlias kAnims_c_karon_b[] = {
#include "remake_3d_anims_c_karon_b.inc"
};
static const AnimAlias kAnims_c_karon_g[] = {
#include "remake_3d_anims_c_karon_g.inc"
};
static const AnimAlias kAnims_c_karon_p[] = {
#include "remake_3d_anims_c_karon_p.inc"
};
static const AnimAlias kAnims_c_karon_r[] = {
#include "remake_3d_anims_c_karon_r.inc"
};
static const AnimAlias kAnims_c_nagehone[] = {
#include "remake_3d_anims_c_nagehone.inc"
};
static const AnimAlias kAnims_c_nagehone_g[] = {
#include "remake_3d_anims_c_nagehone_g.inc"
};
static const AnimAlias kAnims_c_wanwan[] = {
#include "remake_3d_anims_c_wanwan.inc"
};
static const AnimAlias kAnims_c_wanwan_a[] = {
#include "remake_3d_anims_c_wanwan_a.inc"
};
static const AnimAlias kAnims_c_maho[] = {
#include "remake_3d_anims_c_maho.inc"
};
static const AnimAlias kAnims_c_maho_b[] = {
#include "remake_3d_anims_c_maho_b.inc"
};
static const AnimAlias kAnims_c_maho_w[] = {
#include "remake_3d_anims_c_maho_w.inc"
};
static const AnimAlias kAnims_c_togenoko[] = {
#include "remake_3d_anims_c_togenoko.inc"
};
static const AnimAlias kAnims_c_togenoko_b[] = {
#include "remake_3d_anims_c_togenoko_b.inc"
};

/* Magikoopas and Kammy Koopa */
static const AnimAlias kAnims_c_kamek[] = {
#include "remake_3d_anims_c_kamek.inc"
};
static const AnimAlias kAnims_c_kamek_r[] = {
#include "remake_3d_anims_c_kamek_r.inc"
};
static const AnimAlias kAnims_c_kamek_w[] = {
#include "remake_3d_anims_c_kamek_w.inc"
};
static const AnimAlias kAnims_c_kamek_g[] = {
#include "remake_3d_anims_c_kamek_g.inc"
};
static const AnimAlias kAnims_c_kamek_bb[] = {
#include "remake_3d_anims_c_kamek_bb.inc"
};
static const AnimAlias kAnims_c_kamek_be[] = {
#include "remake_3d_anims_c_kamek_be.inc"
};

/* The deeper Pit: Amazy Dayzee, Spinia, Spania, Spunia, Arantula, Dark Bristle, Swampire */
static const AnimAlias kAnims_c_kpansy[] = {
#include "remake_3d_anims_c_kpansy.inc"
};
static const AnimAlias kAnims_c_hannya[] = {
#include "remake_3d_anims_c_hannya.inc"
};
static const AnimAlias kAnims_c_hannya_n[] = {
#include "remake_3d_anims_c_hannya_n.inc"
};
static const AnimAlias kAnims_c_hannya_t[] = {
#include "remake_3d_anims_c_hannya_t.inc"
};
static const AnimAlias kAnims_c_paid_b[] = {
#include "remake_3d_anims_c_paid_b.inc"
};
static const AnimAlias kAnims_c_togedaruma_b[] = {
#include "remake_3d_anims_c_togedaruma_b.inc"
};
static const AnimAlias kAnims_c_basabasa_g[] = {
#include "remake_3d_anims_c_basabasa_g.inc"
};

/* Bosses: Gloomtail, Bonetail, Marilyn, Beldam, the Shadow Queen (Peach, her shadow, its head, hair and hands), Atomic Boo */
static const AnimAlias kAnims_c_gonbaba_b[] = {
#include "remake_3d_anims_c_gonbaba_b.inc"
};
static const AnimAlias kAnims_c_gonbaba_z[] = {
#include "remake_3d_anims_c_gonbaba_z.inc"
};
static const AnimAlias kAnims_c_maririn[] = {
#include "remake_3d_anims_c_maririn.inc"
};
static const AnimAlias kAnims_c_majyorin[] = {
#include "remake_3d_anims_c_majyorin.inc"
};
static const AnimAlias kAnims_c_b_peach_b[] = {
#include "remake_3d_anims_c_b_peach_b.inc"
};
static const AnimAlias kAnims_c_q_kage[] = {
#include "remake_3d_anims_c_q_kage.inc"
};
static const AnimAlias kAnims_c_q_kage_b[] = {
#include "remake_3d_anims_c_q_kage_b.inc"
};
static const AnimAlias kAnims_c_q_kage_f[] = {
#include "remake_3d_anims_c_q_kage_f.inc"
};
static const AnimAlias kAnims_c_q_kage_h[] = {
#include "remake_3d_anims_c_q_kage_h.inc"
};
static const AnimAlias kAnims_c_q_kage_m[] = {
#include "remake_3d_anims_c_q_kage_m.inc"
};
static const AnimAlias kAnims_c_b_hand[] = {
#include "remake_3d_anims_c_b_hand.inc"
};
static const AnimAlias kAnims_c_s_hand[] = {
#include "remake_3d_anims_c_s_hand.inc"
};
static const AnimAlias kAnims_c_atmic_trs[] = {
#include "remake_3d_anims_c_atmic_trs.inc"
};

#define REMAKE_ROWS_EN2 \
    /* Chapter 5: Cortez (his three forms, his bone pile, his weapons and the falling bones) */ \
    REMAKE_CHAR("c_korutesu1", "#h269f609bf01632d2", kAnims_c_korutesu1, 1.80f), \
    REMAKE_CHAR("c_korutesu2", "#h269f609bf01632d2", kAnims_c_korutesu2, 0.89f), \
    REMAKE_CHAR("c_korutesu3", "#h269f609bf01632d2", kAnims_c_korutesu3, 4.17f), \
    REMAKE_CHAR("c_honezuka", "#h269f609bf01632d2", kAnims_c_honezuka, 6.41f), \
    REMAKE_CHAR("c_hone", "#heaf8fb643db02e7d", kAnims_c_hone, 0.94f), \
    REMAKE_CHAR("c_hone2", "#heaf8fb643db02e7d", kAnims_c_hone2, 0.89f), \
    REMAKE_CHAR("c_buki1", "#h269f609bf01632d2", kAnims_c_buki1, 7.22f), \
    REMAKE_CHAR("c_buki2", "#h269f609bf01632d2", kAnims_c_buki2, 11.15f), \
    REMAKE_CHAR("c_buki3", "#h269f609bf01632d2", kAnims_c_buki3, 12.54f), \
    REMAKE_CHAR("c_buki4", "#h269f609bf01632d2", kAnims_c_buki4, 10.04f), \
    REMAKE_CHAR("c_otitabuki", "#h269f609bf01632d2", kAnims_c_otitabuki, 2.70f), \
    /* Chapter 5: Lava Bubble, Ember, Putrid Piranha, Bulky Bob-omb, Bill Blasters and Bullet Bills (and the Bombshell ones) */ \
    REMAKE_CHAR("c_bubble", "BBL", kAnims_c_bubble, 0.92f), \
    REMAKE_CHAR("c_phantom", "#hc85e5fa71c3c4544", kAnims_c_phantom, 0.92f), \
    REMAKE_CHAR("c_pakflwr_p", "#hc0f394191de24caa", kAnims_c_pakflwr_p, 0.91f), \
    REMAKE_CHAR("c_giant", "#h12b1880db37f179a", kAnims_c_giant, 0.89f), \
    REMAKE_CHAR("c_killtai", "#h9f9e54dee65cfc6a", kAnims_c_killtai, 0.88f), \
    REMAKE_CHAR("c_kilr", "KLL", kAnims_c_kilr, 0.93f), \
    REMAKE_CHAR("c_killtai_g", "#h970663c170008077", kAnims_c_killtai_g, 0.88f), \
    REMAKE_CHAR("c_kilr_g", "#h9f9e63dee65d15e7", kAnims_c_kilr_g, 0.93f), \
    /* Lord Crump, the X-Nauts (and Bowser's side-scrolling ones), Sir Grodus and his X */ \
    REMAKE_CHAR("c_kanbu", "PKD", kAnims_c_kanbu, 0.94f), \
    REMAKE_CHAR("c_kanbu_ibt", "PKD", kAnims_c_kanbu_ibt, 0.94f), \
    REMAKE_CHAR_BACK("c_zako_n", "#h7479d27d4fbaac82", "#he2a15bc3db6c82f0", kAnims_c_zako_n, 1.00f), \
    REMAKE_CHAR("c_zako_m", "#h7479d17d4fbaaacf", kAnims_c_zako_m, 1.01f), \
    REMAKE_CHAR("c_zako_e", "#h7479d97d4fbab867", kAnims_c_zako_e, 1.00f), \
    REMAKE_CHAR("c_zako_km", "#h7479d17d4fbaaacf", kAnims_c_zako_km, 1.01f), \
    REMAKE_CHAR_BACK("c_zako_kn", "#h7479d27d4fbaac82", "#he2a15bc3db6c82f0", kAnims_c_zako_kn, 1.00f), \
    REMAKE_CHAR_BACK("c_shuryo", "BTG", "#h8b425c35617286e6", kAnims_c_shuryo, 0.93f), \
    REMAKE_CHAR("c_shuryo_p", "#h1ee8b6a74d3ac4b3", kAnims_c_shuryo_p, 0.94f), \
    /* Chapter 6: Smorg and the Moamoas, the Puffs, Poison Pokey, Elmos */ \
    REMAKE_CHAR("c_g_moamoa", "#hfd34289554cbbe0b", kAnims_c_g_moamoa, 1.00f), \
    REMAKE_CHAR("c_g_moamoa_b", "#hfd34289554cbbe0b", kAnims_c_g_moamoa_b, 1.00f), \
    REMAKE_CHAR("c_n_moa_a", "MOA", kAnims_c_n_moa_a, 1.00f), \
    REMAKE_CHAR("c_n_moa_b", "MOAB", kAnims_c_n_moa_b, 0.94f), \
    REMAKE_CHAR("c_moa_a", "MOA", kAnims_c_moa_a, 1.00f), \
    REMAKE_CHAR("c_moa_b", "MOAB", kAnims_c_moa_b, 0.94f), \
    REMAKE_CHAR("c_kmoon", "KMN", kAnims_c_kmoon, 1.00f), \
    REMAKE_CHAR("c_kmoon_b", "#ha68079dee9c22b69", kAnims_c_kmoon_b, 1.00f), \
    REMAKE_CHAR("c_kmoon_wb", "#hae4e0ec734c9ca30", kAnims_c_kmoon_wb, 1.00f), \
    REMAKE_CHAR("c_kmoon_g", "#ha6807cdee9c23082", kAnims_c_kmoon_g, 1.00f), \
    REMAKE_CHAR("c_sanbo_m", "#h6d538c24509c952d", kAnims_c_sanbo_m, 0.88f), \
    REMAKE_CHAR("c_elmos", "ELM", kAnims_c_elmos, 0.92f), \
    /* Chapter 7: Frost Piranha, Bob-ulk, Yuxes, Sky-Blue Spiny, Dark Lakitu, Magnus von Grapple 2.0 */ \
    REMAKE_CHAR("c_pakflwr_a", "#hc0f3a5191de2698d", kAnims_c_pakflwr_a, 0.91f), \
    REMAKE_CHAR("c_heavy", "#h12853d0db3595d3e", kAnims_c_heavy, 0.89f), \
    REMAKE_CHAR("c_baria", "BRA", kAnims_c_baria, 0.94f), \
    REMAKE_CHAR("c_baria_z", "#h5131faa7693c0492", kAnims_c_baria_z, 0.94f), \
    REMAKE_CHAR("c_baria_c", "#h513213a7693c2f0d", kAnims_c_baria_c, 0.94f), \
    REMAKE_CHAR("c_togezo_b", "#hff947dfa757fcba0", kAnims_c_togezo_b, 1.35f), \
    REMAKE_CHAR("c_jugemu_b", "#h9afe56e9b3c53ef6", kAnims_c_jugemu_b, 1.16f), \
    REMAKE_CHAR("c_mb_robo_2a", "BTDS", kAnims_c_mb_robo_2a, 0.94f), \
    REMAKE_CHAR("c_mb_robo_2b", "BTDS", kAnims_c_mb_robo_2b, 0.94f), \
    REMAKE_CHAR("c_mb_robo_c", "BTD", kAnims_c_mb_robo_c, 4.49f), \
    /* Chapter 8: the Dry Bones family and their thrown bones, Chain Chomps, Wizzerds, Koopatrols */ \
    REMAKE_CHAR("c_karon", "KRN", kAnims_c_karon, 1.07f), \
    REMAKE_CHAR("c_karon_b", "#h5bd1465739c40781", kAnims_c_karon_b, 1.07f), \
    REMAKE_CHAR("c_karon_b_h", "#h5bd1465739c40781", kAnims_c_karon_b, 1.07f), \
    REMAKE_CHAR("c_karon_g", "#h3b58f5df3e83b82f", kAnims_c_karon_g, 1.07f), \
    REMAKE_CHAR("c_karon_g_h", "#h3b58f5df3e83b82f", kAnims_c_karon_g, 1.07f), \
    REMAKE_CHAR("c_karon_h", "KRN", kAnims_c_karon, 1.07f), \
    REMAKE_CHAR("c_karon_p", "#h3b58f4df3e83b67c", kAnims_c_karon_p, 1.07f), \
    REMAKE_CHAR("c_karon_r", "#h3b58e0df3e839480", kAnims_c_karon_r, 1.07f), \
    REMAKE_CHAR("c_karon_r_h", "#h3b58e0df3e839480", kAnims_c_karon_r, 1.07f), \
    REMAKE_CHAR("c_nagehone", "KRN", kAnims_c_nagehone, 1.64f), \
    REMAKE_CHAR("c_nagehone_b", "KRN", kAnims_c_nagehone, 1.64f), \
    REMAKE_CHAR("c_nagehone_g", "#h3b58f5df3e83b82f", kAnims_c_nagehone_g, 1.64f), \
    REMAKE_CHAR("c_nagehone_r", "KRN", kAnims_c_nagehone, 1.64f), \
    REMAKE_CHAR("c_wanwan", "WAN", kAnims_c_wanwan, 1.10f), \
    REMAKE_CHAR("c_wanwan_a", "WANB", kAnims_c_wanwan_a, 1.10f), \
    REMAKE_CHAR("c_maho", "MAH", kAnims_c_maho, 1.06f), \
    REMAKE_CHAR("c_maho_b", "#h5f8749af6d683871", kAnims_c_maho_b, 1.06f), \
    REMAKE_CHAR("c_maho_w", "#h5f875caf6d6858ba", kAnims_c_maho_w, 1.06f), \
    REMAKE_CHAR("c_togenoko", "#h04b4c9ccd5882d56", kAnims_c_togenoko, 0.91f), \
    REMAKE_CHAR("c_togenoko_b", "#h875ffe0ed6649e15", kAnims_c_togenoko_b, 0.91f), \
    /* Magikoopas and Kammy Koopa */ \
    REMAKE_CHAR("c_kamek", "KMK", kAnims_c_kamek, 1.10f), \
    REMAKE_CHAR("c_kamek_r", "KMKR", kAnims_c_kamek_r, 1.10f), \
    REMAKE_CHAR("c_kamek_w", "#ha68a3cdee9ca1847", kAnims_c_kamek_w, 1.10f), \
    REMAKE_CHAR("c_kamek_g", "#ha68a2cdee9c9fd17", kAnims_c_kamek_g, 1.10f), \
    REMAKE_CHAR("c_kamek_bb", "#hc6b699c7422b0e6e", kAnims_c_kamek_bb, 1.71f), \
    REMAKE_CHAR_BACK("c_kamek_be", "#hc6b699c7422b0e6e", "#hfb7feb901684486c", kAnims_c_kamek_be, 1.71f), \
    /* The deeper Pit: Amazy Dayzee, Spinia, Spania, Spunia, Arantula, Dark Bristle, Swampire */ \
    REMAKE_CHAR("c_kpansy", "#ha870f819106bd6d1", kAnims_c_kpansy, 0.94f), \
    REMAKE_CHAR("c_hannya", "HAN", kAnims_c_hannya, 0.89f), \
    REMAKE_CHAR("c_hannya_n", "#h6e56dfd912d8e99e", kAnims_c_hannya_n, 0.93f), \
    REMAKE_CHAR("c_hannya_t", "#h6e56e5d912d8f3d0", kAnims_c_hannya_t, 0.89f), \
    REMAKE_CHAR("c_paid_b", "#h17a6d4194f03aa18", kAnims_c_paid_b, 0.93f), \
    REMAKE_CHAR("c_togedaruma_b", "#hff6454fa75566233", kAnims_c_togedaruma_b, 0.93f), \
    REMAKE_CHAR("c_basabasa_g", "#h4a42e6a765cc681a", kAnims_c_basabasa_g, 1.24f), \
    /* Bosses: Gloomtail, Bonetail, Marilyn, Beldam, the Shadow Queen (Peach, her shadow, its head, hair and hands), Atomic Boo */ \
    REMAKE_CHAR("c_gonbaba_b", "#he5a23fff269e24c9", kAnims_c_gonbaba_b, 0.90f), \
    REMAKE_CHAR("c_gonbaba_z", "#h85ccd07d598ab770", kAnims_c_gonbaba_z, 0.90f), \
    REMAKE_CHAR("c_maririn", "MRR", kAnims_c_maririn, 0.92f), \
    REMAKE_CHAR("c_majyorin", "MJR", kAnims_c_majyorin, 0.95f), \
    REMAKE_CHAR("c_b_peach_b", "#h16e2f1f0aa7a8d9b", kAnims_c_b_peach_b, 0.92f), \
    REMAKE_CHAR("c_q_kage", "KAG", kAnims_c_q_kage, 0.94f), \
    REMAKE_CHAR("c_q_kage_b", "#hb092a152977b88ad", kAnims_c_q_kage_b, 0.94f), \
    REMAKE_CHAR("c_q_kage_f", "#hb092a152977b88ad", kAnims_c_q_kage_f, 0.94f), \
    REMAKE_CHAR("c_q_kage_h", "#hb092a152977b88ad", kAnims_c_q_kage_h, 0.94f), \
    REMAKE_CHAR("c_q_kage_m", "KAG", kAnims_c_q_kage_m, 0.94f), \
    REMAKE_CHAR("c_b_hand", "#hc7d1d7bd51edf73e", kAnims_c_b_hand, 0.94f), \
    REMAKE_CHAR("c_s_hand", "#hc7d1d7bd51edf73e", kAnims_c_s_hand, 1.78f), \
    REMAKE_CHAR("c_atmic_trs", "#h012be40216305a75", kAnims_c_atmic_trs, 0.47f), \
    REMAKE_CHAR("c_atmic_trs_p", "#h012be40216305a75", kAnims_c_atmic_trs, 0.47f), \
    /* (end of en2) */
