/* Remake maps: the Great Tree (mri), remake_3d_rooms.inc's format. Fitted offline (R3): the remake's mesh and the
 * GameCube room's drawn geometry and floors, sampled to points and lined up (scale, move; no turn needed).
 * The Great Tree: moved, hidden and recoloured parts (doors, cages, bubbles, Punies' lights) stay GameCube's.
 * Keep lists: parts the room's scripts move, hide or recolour, parts its map animations move, and door groups. */
#if REMAKE_PASS == 1
/* mri_00 and mri_04: the GameCube's S_hika_* (sunlight spots under the leaves, moved only by the map's own looping
 * hikari_01, no script names them) are not kept: the remake's room draws its own, its leaf-shade decal lights
 * with their animated materials, and both sets drew (r73_rgate_ms02 mri_00 gcmix, 14 GameCube parts).
 * S_yuka_hika_02 (the floor light the scripts colour and hide) stays. mri_03 has no remake decal lights: kept. */
static const char* const kKeepMri00[] = {"S_doa", "S_ha_10_07", "S_kesu", "S_yuka_hika_02", "S_dakan", nullptr};
static const char* const kKeepMri01[] = {"S_doa_l_a", "S_doa_r_a", "S_ueki01", "S_ueki02", "S_ueki03", "S_ueki08",
    nullptr};
static const char* const kKeepMri02[] = {"S_ueki01", "S_ueki02", "s_ueki03", "S_ueki05", "S_sui_l", "S_dokan2",
    "S_isk_01_03_C", "S_isk_01_02", "S_isk_01_03", "S_sui_hikari", "S_sui_l_02", nullptr};
// (S_hika_02/03/05/06/07 dropped 11-19: no such joints in m/mri_03/d; its light is the one group S_hikari)
static const char* const kKeepMri03[] = {"S_hako_l_doa", "S_hako_r_doa", "S_ueki03", "S_ueki04", nullptr};
static const char* const kKeepMri04[] = {"S_ueki01", "S_ueki02", "S_ueki05", nullptr};
static const char* const kKeepMri05[] = {"S_doa", "S_ueki01", "S_ueki02", "S_ueki03", "S_ueki04", "S_ueki05",
    "S_sui_hikari_01", "S_sui_hikari_02", nullptr};
static const char* const kKeepMri06[] = {"S_doa", "S_ueki01", "S_ueki02", "S_ueki03", "S_ueki04", "S_ueki05",
    "S_nisekabe", nullptr};
static const char* const kKeepMri07[] = {"S_item_01", "S_item_02", "S_item_03", "S_item_04", "S_item_05", "S_item_06",
    nullptr};
static const char* const kKeepMri08[] = {"S_hati_b", "S_ueki03", "S_ueki04", "S_ueki05",
    "S_pato_guru", "pCylinder34_q00014", nullptr};
static const char* const kKeepMri09[] = {"S_isk_01A01", "S_isk_01A02", "S_isk_01A03", "S_isk_01A04", "S_ueki_01",
    "S_ueki_02", "S_ueki_03", "S_ueki_04", "S_ueki_05", "S_isk_01A01a", "S_isk_01A02a", "S_isk_01A03a", "S_isk_01A04a",
    "S_isk_01A", nullptr};
static const char* const kKeepMri11[] = {"S_ueki_03", "S_ueki_04", "S_ueki_05", "S_pato_guru",
    "pCylinder34_q00014", nullptr};
static const char* const kKeepMri12[] = {"S_sui_hikari", "S_f1_ueki01", "S_f1_ueki02", "S_f2_ueki01", "S_f2_ueki02",
    "S_f2_ueki03", "S_f2_ueki04", "S_f2_ueki05", nullptr};
// mri_13: the GameCube's pedestal S_dai and its bushes S_f1/f2_ueki* are no longer drawn (the remake has neither
// there: nothing stays GameCube with the remake on). Their hits and scripts are the map's, untouched.
// $TTYD_REMAKE_KEEPMORE=S_dai,S_f2_ueki02,... draws them again (tests).
static const char* const kKeepMri13[] = {"S_sui_hikari", "S_sui_l", "S_sui_kage", "S_isk_02_c", "S_isk_03_c",
    "S_isk_02", "S_isk_03", "S_isk_04", nullptr};
static const char* const kKeepMri14[] = {"S_dokan", "S_isk_02_c", "S_isk_03_c", "S_isk_02", "S_isk_03", "S_isk_04",
    "S_ueki01", "S_ueki03", "S_ueki06", "S_ueki07", "S_ueki08", "S_sui_hikari", "S_sui", nullptr};
static const char* const kKeepMri15[] = {"S_doa", "S_ueki01", "S_ueki02", "S_ueki03", "S_ueki04", "S_ueki05",
    "S_ueki06", nullptr};
// mri_16: S_mizu_before and S_mizu_after left the list; the remake's two water states (full, and drained,
// the pit at y -400) follow them (remake_3d.cpp kGroupFollows). S_mizu_now stays: the GameCube's draining
// whirlpool, shown only in the switch's drain event (mizu_guru), has no remake record to follow it
static const char* const kKeepMri16[] = {"S_mizu_now", "S_sikake", "S_m_nowf1",
    "S_m_nowf2A", "S_m_nowf3", "S_mkusa_f1_01", "pPlane37_q00074", "pPlane38_q00075", "pPlane39_q00076",
    "pPlane40_q00077", "pPlane41_q00078", "pPlane42_q00079", "pPlane43_q00080", "pPlane44_q00081", "pPlane45_q00082",
    nullptr};
static const char* const kKeepMri17[] = {"S_f1_ueki01", "S_f1_ueki02", "S_f1_ueki03", "S_hako",
    "S_sui_hikari", nullptr};
static const char* const kKeepMri18[] = {"S_ueki01", "S_ueki03", "S_ueki04", "S_ueki05", "S_ueki08", nullptr};
static const char* const kKeepMri19[] = {"S_ueki01", "S_ueki02", "S_ueki03", "S_ueki04", "S_ueki05", "S_ueki08",
    "hikou", "hikou1", // the Plane Mode panels (mri_19.c): the remake places its own from its scripts
    nullptr};
static const char* const kKeepMri20[] = {"S_ueki01", "S_ueki02", "S_ueki03", "S_ueki04", "S_ueki05", "S_ueki08",
    nullptr};
/* mri_08/mri_11: the X-Naut hive fort the Punies break after the Jabbi fight. mri_08.c:392-417 (mri_11.c:345-370)
 * captures S_hati + S_patolight(1) on paper, hides them and plays the paper breaking; 752-757 (717-722) keep them
 * hidden once GSWF_MRI08(11)_JABBI_FIGHT_WON is set. The remake draws the whole fort (with the entrance) as one
 * state group, the entrance's fog and shadows as another, and the ruin as a third. Both follow S_hati
 * (no longer kept, nor its lamp), the ruin the other way. The remake's fort is drawn while the GameCube's paper
 * capture breaks (as long as S_hati is still reported); S_pato_guru and pCylinder34_q00014 stay GameCube's. */
static const HideLink kLinkMriHive[] = {{"S_hati", "#h31233e3435eb1d60"}, {"S_hati", "#h358f3a037dad5760"}, {"!S_hati", "#h7effbe4f8b6c24cf"}, {}};
/* mri_19: the stone remains covered by a cloud, blown away by Flurrie's gust (mri_19.c:105-123); 161-170 hide
 * S_f2_isk once GSWF_MRI19_GUST_REVEALED_PANEL is set. The remake's cover state (x -277..-192
 * through the row's fit; the GameCube's part x -280..-200) follows S_f2_isk, no longer kept; its paper copy
 * is hidden, as gra_04's. */
static const char* const kHideMri19[] = {"#h31233e3435eb1d60", nullptr};
static const HideLink kLinkMri19[] = {{"S_f2_isk", "#h358f3a037dad5760"}, {}};
/* mri_04: the remake's two sky looks (one plane at the back) lie on one another. The
 * GameCube's mri_04 draws no sky and changes no lighting; its only story branches are the dark figure (90), Ms.
 * Mowz's scene (92, chuchurina_sogu, which sets 93 at mri_04.c:378) and >= 93. Our pick by story step: the second
 * look shows from the end of the scene (93) up to 99 and the first at every other step (a GUESS on the range). */
static const HideLink kLinkMri04[] = {{"@story:93-99", "#h9bdd103decda3b22"}, {"@story!:93-99", "#h9bdd0f3decda396f"}, {}};
/* mri_17: the trap's pipe. mri_17.c:315-370 unfolds S_dokan1 from a paper picture and shows it (362/370); 854 hides
 * it otherwise. The remake's pipe group (its pipe, decal, grass, fog) follows
 * S_dokan1, which is no longer kept; its own paper copy is hidden. */
/* mri_00: the Great Tree's secret entrance. mri_00.c:1109-1110 (open_bigtree) and 1885/1892 (init) show S_non
 * (the open hole) and hide S_tree_futa (its lid) from STORY_STG2_10 on, the reverse before. The remake's two
 * states (the lid and the hole) follow them; both are no longer kept. */
static const HideLink kLinkMri00[] = {{"S_tree_futa", "#h358f3a037dad5760"}, {"S_non", "#h7effbe4f8b6c24cf"}, {}};
static const char* const kHideMri17[] = {"#h31233e3435eb1d60", nullptr};
static const HideLink kLinkMri17[] = {{"S_dokan1", "#h7effbe4f8b6c24cf"}, {}};
/* mri_08/mri_11: the hive beacon. mri_08.c:399-416 (puni_win_offscreen) and 754-756 (init, Jabbi fight won) hide
 * S_hati and S_patolight (mri_11.c:352-369, 719-721: S_patolight1); before that they stand. The remake's ruin state
 * (the broken fort's holes and lamps) is the broken beacon, so it shows only once S_hati is hidden ('!': kLinkMriHive). */
#else
    // mri_00: fit weak (score 0.36: the remake reshaped the tree; floor lines up)
    {"mri_00", "mri_00", 9.969f, -644.1f, 0.5f, -0.1f, 0.0f, kKeepMri00, nullptr, nullptr, kLinkMri00, nullptr},
    {"mri_01", "mri_01", 10.198f, -339.6f, 0.0f, 28.1f, 0.0f, kKeepMri01, nullptr},
    {"mri_02", "mri_02", 10.618f, -267.6f, 0.0f, -33.5f, 0.0f, kKeepMri02, nullptr},
    {"mri_03", "mri_03", 10.421f, 253.5f, 0.0f, 13.1f, 0.0f, kKeepMri03, nullptr},
    {"mri_04", "mri_04", 10.141f, 154.4f, 1.2f, 1.6f, 0.0f, kKeepMri04, nullptr, nullptr, kLinkMri04, nullptr},
    {"mri_05", "mri_05", 10.0f, -205.0f, -140.0f, -150.3f, 0.0f, kKeepMri05, nullptr},
    {"mri_06", "mri_06", 10.0f, 304.7f, 0.0f, -119.9f, 0.0f, kKeepMri06, nullptr},
    {"mri_07", "mri_07", 10.0f, 244.5f, 0.0f, -8.4f, 0.0f, kKeepMri07, nullptr},
    // mri_08: S_hati_b kept: not in the remake's room by coverage (guess)
    {"mri_08", "mri_08", 10.282f, -352.7f, 0.0f, -48.2f, 0.0f, kKeepMri08, nullptr, nullptr, kLinkMriHive, nullptr},
    {"mri_09", "mri_09", 10.0f, -269.3f, 100.0f, 77.4f, 0.0f, kKeepMri09, nullptr},
    {"mri_10", "mri_10", 10.098f, -116.1f, 0.0f, 90.1f, 0.0f, nullptr, nullptr},
    {"mri_11", "mri_11", 10.264f, 350.8f, 0.0f, -59.6f, 0.0f, kKeepMri11, nullptr, nullptr, kLinkMriHive, nullptr},
    // mri_12: height a guess (two floor levels)
    {"mri_12", "mri_12", 10.0f, 138.3f, 0.0f, -12.4f, 0.0f, kKeepMri12, nullptr},
    {"mri_13", "mri_13", 10.0f, -333.1f, 0.0f, 6.5f, 0.0f, kKeepMri13, nullptr},
    {"mri_14", "mri_14", 10.237f, -356.9f, 0.0f, -9.5f, 0.0f, kKeepMri14, nullptr},
    {"mri_15", "mri_15", 10.694f, 43.7f, 0.0f, 14.7f, 0.0f, kKeepMri15, nullptr},
    {"mri_16", "mri_16", 10.0f, -249.3f, 80.0f, -142.1f, 0.0f, kKeepMri16, nullptr},
    // mri_17: scale held at 10.3 (free fit 10.965 scored the same)
    {"mri_17", "mri_17", 10.0f, -136.2f, 0.0f, -1.8f, 0.0f, kKeepMri17, nullptr, kHideMri17, kLinkMri17, nullptr},
    {"mri_18", "mri_18", 10.0f, -246.0f, -90.0f, -148.5f, 0.0f, kKeepMri18, nullptr},
    // mri_19: height a guess (two floor levels)
    {"mri_19", "mri_19", 10.0f, 335.8f, 110.0f, -130.2f, 0.0f, kKeepMri19, nullptr, kHideMri19, kLinkMri19, nullptr},
    {"mri_20", "mri_20", 10.0f, 226.6f, -320.0f, -149.7f, 0.0f, kKeepMri20, nullptr},
#endif
