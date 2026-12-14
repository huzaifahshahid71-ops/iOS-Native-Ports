/* Remake maps: what the remake draws where a GameCube room has grass, flowers, bushes or rocks (names only; mapping
 * audit, 2026-11-16). Keyed by the GameCube leaf's texture (its material's first sampler), which names the kind more
 * reliably than the group (many are "groupNNN"). One row:
 *
 *   REMAKE_DECO(gc_texture, models, confidence)
 *
 * models: the remake's models (paths under the dump's root, without ".bfres.zst", the names as keys:
 * port/remake_names.h), space-separated; a GameCube part takes one by its index in its group. "" = place nothing:
 * the room already has its own there, so a model at the GameCube position would double it. confidence: high,
 * medium or low (how sure the pick is).
 */
#ifndef REMAKE_DECO
#define REMAKE_DECO(tex, models, conf)
#endif
// Petal Meadows / Petalburg / Bowser's (kpa reuses hei's textures)
REMAKE_DECO("hei_ine_hana", "gobj/Common/#h6f9efe783e722bfb gobj/Common/#h6f9efd783e722a48 gobj/Common/#h6f9f00783e722f61 gobj/Common/#h6f9eff783e722dae", "medium")
REMAKE_DECO("hei_chonchon", "gobj/hei/#h0d12120f30171818 gobj/hei/#h0d12150f30171d31", "medium")
REMAKE_DECO("hei_fuwafuwa5", "gobj/hei/#h0d12120f30171818 gobj/hei/#h0d12150f30171d31", "medium")
REMAKE_DECO("hei_kusa", "", "high")
REMAKE_DECO("hei_hapa", "", "high")
REMAKE_DECO("hei_usirokusa", "", "medium")
REMAKE_DECO("hei_sakusaku3", "", "high")
REMAKE_DECO("hei_hitomi_kusa", "", "low")
REMAKE_DECO("taiyou_tuki_isi", "", "high")
REMAKE_DECO("nok_ine_03", "gobj/Common/#h6f9f01783e723114 gobj/Common/#h6f9f04783e72362d gobj/Common/#h6f9efe783e722bfb gobj/Common/#h6f9efd783e722a48", "medium")
REMAKE_DECO("nok_hana_01", "gobj/Common/#h6f9efe783e722bfb gobj/Common/#h6f9efd783e722a48 gobj/Common/#h6f9f00783e722f61 gobj/Common/#h6f9eff783e722dae", "medium")
REMAKE_DECO("nok_kusa_02b", "gobj/Common/#h6f9f01783e723114 gobj/Common/#h6f9f04783e72362d", "medium")
REMAKE_DECO("nok_kusa_02c", "gobj/Common/#h6f9f01783e723114 gobj/Common/#h6f9f04783e72362d", "medium")
// Hooktail Castle, Twilight Trail, Twilight Town, Creepy Steeple, the Prologue's field
REMAKE_DECO("gon_sou_03", "gobj/Common/#h6f9169783e66a470 gobj/Common/#h6f916c783e66a989 gobj/Common/#h6f916b783e66a7d6", "medium")
REMAKE_DECO("gon_sou_02", "", "low")
REMAKE_DECO("gra_tema_kusa", "gobj/Common/#h6f9169783e66a470 gobj/Common/#h6f916c783e66a989 gobj/gra/#h6f916e783e66acef", "medium")
REMAKE_DECO("gra_tema_kusa_hashi", "gobj/Common/#h6f9169783e66a470 gobj/Common/#h6f916c783e66a989", "medium")
REMAKE_DECO("gra_kusa02.tga", "gobj/Common/#h6f8779783e5e6b1b gobj/Common/#h6f877a783e5e6cce gobj/Common/#h6f877b783e5e6e81", "medium")
REMAKE_DECO("usu_kuka_", "gobj/Common/#h6f8779783e5e6b1b gobj/Common/#h6f877a783e5e6cce gobj/Common/#h6f877b783e5e6e81", "medium")
REMAKE_DECO("usu_kusakusa5", "gobj/Common/#h6f9169783e66a470 gobj/Common/#h6f916c783e66a989", "medium")
REMAKE_DECO("usu_k_kusa", "gobj/Common/#h6f9169783e66a470", "low")
REMAKE_DECO("gra_isi01", "", "high")
REMAKE_DECO("aaa_kusa2", "gobj/Common/#h6f9f01783e723114 gobj/Common/#h6f9f04783e72362d gobj/Common/#h6f9f03783e72347a", "medium")
// Rogueport
REMAKE_DECO("gor_hana_01", "gobj/gor/#h6f806d783e583809 gobj/gor/#h6f806a783e5832f0 gobj/gor/#h6f806b783e5834a3", "medium")
REMAKE_DECO("gor_hana_02", "gobj/gor/#h6f83f1783e5b4e2c gobj/gor/#h6f83f4783e5b5345", "medium")
REMAKE_DECO("gor_hana_03", "gobj/gor/#h6f7981783e523b57 gobj/gor/#h6f7982783e523d0a gobj/gor/#h6f7983783e523ebd", "low")
REMAKE_DECO("gor_hana_04", "gobj/gor/#h6f7981783e523b57 gobj/gor/#h6f7982783e523d0a gobj/gor/#h6f7983783e523ebd", "low")
REMAKE_DECO("gor_hana_06", "gobj/gor/#h6f7981783e523b57 gobj/gor/#h6f7982783e523d0a gobj/gor/#h6f7983783e523ebd", "low")
REMAKE_DECO("gor_kusa_01", "gobj/Common/#h6f8779783e5e6b1b gobj/Common/#h6f877a783e5e6cce gobj/Common/#h6f877b783e5e6e81", "medium")
REMAKE_DECO("gor_kusa_02", "gobj/Common/#h6f8779783e5e6b1b gobj/Common/#h6f877a783e5e6cce", "medium")
REMAKE_DECO("gor_kusa_04", "gobj/Common/#h6f8779783e5e6b1b gobj/Common/#h6f877a783e5e6cce", "medium")
REMAKE_DECO("gor_kusa_05", "gobj/Common/#h6f8779783e5e6b1b gobj/Common/#h6f877a783e5e6cce", "medium")
REMAKE_DECO("gor_iwa_02", "", "high")
REMAKE_DECO("gor_iwa_03", "", "high")
// Boggly Woods, the Great Tree
REMAKE_DECO("win_hana_01", "", "high")
REMAKE_DECO("win_hana_02", "", "high")
REMAKE_DECO("win_kusa_01b", "", "medium")
REMAKE_DECO("win_kusa_02_b", "", "medium")
REMAKE_DECO("mri_ha_03", "", "high")
REMAKE_DECO("mri_ha_03b", "", "high")
REMAKE_DECO("mri_ha_04", "", "high")
REMAKE_DECO("mri_tree_04", "", "high")
REMAKE_DECO("mri_tree_04b", "", "high")
REMAKE_DECO("mri_tree_04c", "", "high")
REMAKE_DECO("mri_mizu_kusa_01", "", "low")
REMAKE_DECO("tik_mri_kusa", "gobj/Common/#h6f94f1783e69c15f gobj/Common/#h6f94ec783e69b8e0", "low")
// Keelhaul Key
REMAKE_DECO("muj_h_kusa_06", "gobj/muj/#h6f8a7d783e60a7be gobj/muj/#h6f8a7c783e60a60b", "medium")
REMAKE_DECO("muj_h_kusa_etc_01b", "gobj/muj/#h6f8a7d783e60a7be gobj/muj/#h6f8a7c783e60a60b", "medium")
REMAKE_DECO("muj_h_kusa_etc_02", "gobj/muj/#h6f8a7d783e60a7be", "medium")
REMAKE_DECO("muj_h_ha_02", "", "high")
REMAKE_DECO("muj_ha_03", "", "high")
REMAKE_DECO("muj_h_leaf_01d", "", "high")
REMAKE_DECO("muj_h_leaf_03", "", "high")
REMAKE_DECO("muj_iwa_02", "", "high")
REMAKE_DECO("dou_iwa_02", "", "high")
REMAKE_DECO("dou_iwa_02_2", "", "high")
REMAKE_DECO("dou_ueiwa_01", "", "high")
// Poshley Heights, the Excess Express, Riverside
REMAKE_DECO("pik_tibikusa", "gobj/pik/#h6f7d05783e55517a gobj/pik/#h6f7d04783e554fc7", "medium")
REMAKE_DECO("pik_hana", "", "high")
REMAKE_DECO("pik_hana_02", "", "high")
REMAKE_DECO("pik_sigemi_64", "", "high")
REMAKE_DECO("pik_sigemi_65", "", "high")
REMAKE_DECO("pik_isi", "", "medium")
REMAKE_DECO("rsh_kusa_2", "gobj/hom/#h6f72f5783e4ce1c5 gobj/hom/#h6f72f2783e4cdcac", "low")
REMAKE_DECO("rsh_tibikusa_2", "gobj/hom/#h6f72f5783e4ce1c5 gobj/hom/#h6f72f2783e4cdcac", "low")
REMAKE_DECO("rsh_hutikusa_3", "gobj/hom/#h6f72f5783e4ce1c5", "low")
REMAKE_DECO("rsh_saboten_2", "", "medium")
REMAKE_DECO("rsh_hanabira", "", "medium")
REMAKE_DECO("rsh_turuha", "", "medium")
// Fahr Outpost
REMAKE_DECO("bom_kusa_1", "", "medium")
#undef REMAKE_DECO
