/* Remake maps: Pirate's Grotto (dou), remake_3d_rooms.inc's format. Fitted offline (R5): the remake's walkable
 * floors laid on the GameCube's collision floors (top-down cells, every level), scale 10 throughout, checked
 * against the exits. Keep lists: what rels/dou/src's scripts move, turn, hide, recolour or animate, and
 * the trees, grass and parts their tables name. hide: the remake's copy of a kept part; links: the remake's
 * story-state parts shown while the GameCube's would be; claims: the remake's placed objects (data_Mobj) a kept
 * part stands for (trees, bushes, bridges, doors, barrels, the shop and inn). No row: stays the GameCube's. */
#if REMAKE_PASS == 1
static const char* const kKeepDou00[] = {"s00_suimen", nullptr};
static const char* const kKeepDou02[] = {"S_Ship_Change", "s02_fune02", "s02_fune_01", "s02_sui00", "s02_sui04",
    "s02_sui05", "s02_sui06", "s02_sui07", "s02_yari", nullptr};
static const char* const kHideDou02[] = {"#h01512693569caaff", nullptr};
static const char* const kClaimDou02[] = {"#h38e3c6938bf5430a", "#h31979b657bd58fbd", "#h319798657bd58aa4",
    "#h4ba2882644aa2cb4", nullptr};
static const char* const kKeepDou03[] = {"S_Ship_Change", "S_bin", "S_hasi_m", "S_reba", "S_taru", "S_zenmai1",
    "S_zenmai2", "hashi03", "hashi04", "hashi05", "hashi06", "hashi07", "pCube89_q00168", "pCube90_q00169",
    "pCube92_q00170", "pCube93_q00171", "pCube94_q00172", "pCube95_q00173", "pCube96_q00174", "polySurface443_q00142",
    "polySurface443_q00145", "polySurface443_q00148", "polySurface444_q00064", "polySurface444_q00065",
    "polySurface444_q00143", "polySurface444_q00146", "polySurface444_q00149", "polySurface445_q00144",
    "polySurface445_q00150", "polySurface448_q00147", "polySurface448_q00153", "s03_fune", "s03_mon", "tetu", nullptr};
static const char* const kClaimDou03[] = {"#h60a2efc1c5794fa7", "#hb6e5e86bdac87ea1", "#h07515555030e5e3b", "#ha9ccb6bdafa14397",
    "#h74952ba6d8522ff2", "#h9f570e583dc27eb4", "#h9f570f583dc28067", nullptr};
static const char* const kKeepDou04[] = {"mizuhashi", "s04_m_hako_a", "s04_m_hako_b", "s04_m_ita_b", nullptr};
static const char* const kClaimDou04[] = {"#h5aef2a5003837163", "#he046b652940bab62", "#h394421844636f569", nullptr};
static const char* const kKeepDou05[] = {"S_Ship_Change", "S_mizu_ata", "hashi023", "hashi024", "tetu", nullptr};
static const char* const kClaimDou05[] = {"#h74952ba6d8522ff2", "#h4ba2882644aa2cb4", nullptr};
static const char* const kKeepDou06[] = {"door_01", "door_02", nullptr};
static const char* const kClaimDou06[] = {"#h74952aa6d8522e3f", nullptr};
static const char* const kKeepDou07[] = {"S_Ship_Change_01", "s02_moku", nullptr};
static const char* const kKeepDou08[] = {"S_Ship_Change_01", "S_Ship_Change_02", "S_ana_before", "S_ana_hibi",
    "hikaritaki1", "hikaritaki2", "hikaritaki3", "polySurface444_q00062", "polySurface444_q00063",
    "polySurface444_q00064", "polySurface444_q00065", "polySurface444_q00067", "polySurface444_q00068", "s08_bin",
    "s08_sui01", "s08_sui02", "s08_sui03", "s08_taru", nullptr};
// (the Basket* pieces no longer hidden, mapping #6: they are the ship deck's stand s08_fune_dai/_dai1, x -480..-348
// y -13..71 z 23..115 against the Basket's x -481..-349 y -18..69 z 36..129; not kept, not scripted, so nothing
// drew there; not s08_taru, the barrel beside it)
static const char* const kHideDou08[] = {nullptr};
static const char* const kClaimDou08[] = {"#h9f570e583dc27eb4", "#h9f570f583dc28067",
    "#h9f5710583dc2821a", nullptr};
static const char* const kKeepDou09[] = {"S_hasi_m", "S_taru01", "S_taru02", "S_taru03", "s09_fune01",
    "s09_sui01", "s09_sui03", "s09_sui05", nullptr};
// (the remake's bridge pieces no longer hidden: the room's bridge follows the kept S_hasi_m, remake_3d.cpp kNamedPieces)
static const char* const kHideDou09[] = {"#h6d8884c51a60bb5b", nullptr};
// the bombable blockage to w_bero (mapping audit, 2026-11-16; flag GSWF_DOU09_BOMB_WALL_BLOWN): the remake's is a rock
// pile, its blockage group's rubble (its only state, at the GameCube's S_ki boards, x -634..-587), so it follows
// S_ki, no longer kept (the paper tear draws S_ki offscreen all the same)
static const HideLink kLinkDou09[] = {
    {"S_ki", "#hfbdb4d4de1a7ad3c"},
    {"mon_a", "#h67616b52d784cfac"},
    {"mon_b", "#h67616e52d784d4c5"},
    {}};
static const char* const kClaimDou09[] = {"#h7d959174316ce7ed", "#h7d958e74316ce2d4", "#h7d958f74316ce487",
    "^#h319799657bd58c57", nullptr};
static const char* const kKeepDou10[] = {"S_nami1", "S_nami10", "S_nami11", "S_nami12", "S_nami13", "S_nami14",
    "S_nami15", "S_nami2", "S_nami3", "S_nami4", "S_nami5", "S_nami6", "S_nami7", "S_nami8", "S_nami9", "S_yari",
    "s10_fune_01", "s10_sui01", "s10_sui04", nullptr};
static const char* const kClaimDou10[] = {"#h60a2f0c1c579515a", "#h38e3c5938bf54157", "#hcd158757f36c626d",
    "#hed9beea1a5195405", "#h7efd91709203b950", nullptr};
static const char* const kKeepDou11[] = {"S_Ship_Change_01", "S_bin01", "S_bin02",
    "S_bin03", "S_bin04", "S_h_fune", "S_hai_mizu", "S_hikou", "S_taru01", "S_taru02", "S_taru03", "S_taru_n01",
    "S_taru_n02", "S_taru_n03", "S_taru_n04", "polySurface965_q00090", "polySurface965_q00091",
    "polySurface965_q00092", "s11fune1", nullptr};
// the bomb wall (mapping audit, 2026-11-16; gon_07's way): the GameCube's wall is no longer kept (the paper tear draws
// it offscreen all the same). bombwall_init's three states: to story 33 S_ana_before + S_hibimae (the uncracked wall:
// the remake's crack-off piece), 34-35 S_ana_before + S_ana_before1 + S_hibiato (cracked), from 36 S_ana_after. That
// piece follows S_hibimae, shown only in the first state. The remake's paper piece is hidden (its Before wall is whole under it)
static const char* const kHideDou11[] = {"#h6c8345c165fe4851", nullptr};
static const HideLink kLinkDou11[] = {
    {"S_ana_before", "#h9f508e8720b2689b"},
    {"S_hibimae", "#h47f3b11567d11524"},
    {"S_ana_before1", "#h2e72a24f7f5b0e92"},
    {"S_ana_after", "#h198ead69744ac09a"},
    {"S_hibimae", "#h49bf9d2a62016ac5"},
    {"S_hibiato", "#hca6f6fb42e0a9fb7"},
    {}};
// (R3 11-19: the fit holds at the east end. The remake's front frame (z 150, drawn black) opens x -841..861,
// and below y 53 only to x 673, against the GameCube's walls at -850 and 805..950 (S_yokokabe); its camera road clamps
// the pivot to x -680..700 (its clamp area and floor curves), so its view stops at about
// x 852. The black right of Mario at x 820 (story 251 save, render's sheet; eye at x 820) is that frame,
// seen because the port's road did not hold the clamp: no piece missing (inferred; the camera owner to confirm).)
static const char* const kClaimDou11[] = {"^#h319796657bd5873e", "^#h319797657bd588f1", "#hdc26a970022e0891",
    "#hdc26a670022e0378", "#hdc26a770022e052b", "#hdc26ac70022e0daa", "#hb5d8a460accc8486", "#hb5d8a360accc82d3",
    "#hb5d8a260accc8120", "#h88beae6fec1af72f", "#h88beaf6fec1af8e2", "#h88beb06fec1afa95", "#h88bea96fec1aeeb0", nullptr};
static const char* const kKeepDou12[] = {"s02_sui00", "s02_sui01", "s02_sui02", "s02_sui03", nullptr};
#else
    {"dou_00", "dou_00", 10.0f, -182.8f, 0.0f, -1.5f, 0.0f, kKeepDou00, nullptr, nullptr, nullptr, nullptr},
    {"dou_01", "dou_01", 10.0f, -103.1f, 799.3f, 0.8f, 0.0f, nullptr, nullptr, nullptr, nullptr, nullptr},
    // dou_02: spikes kept (they move); the remake's spikes hidden
    {"dou_02", "dou_02", 10.0f, -544.1f, 25.0f, 5.8f, 0.0f, kKeepDou02, nullptr, kHideDou02, nullptr, kClaimDou02},
    // dou_03: Star-piece flip floor s03_iwadan2 not kept
    {"dou_03", "dou_03", 10.0f, -451.8f, 50.0f, -98.6f, 0.0f, kKeepDou03, nullptr, nullptr, nullptr, kClaimDou03},
    {"dou_04", "dou_04", 10.0f, 147.0f, 13.6f, -2.0f, 0.0f, kKeepDou04, nullptr, nullptr, nullptr, kClaimDou04},
    {"dou_05", "dou_05", 10.0f, -45.4f, 0.0f, -0.1f, 0.0f, kKeepDou05, nullptr, nullptr, nullptr, kClaimDou05},
    // dou_06: Star-piece flip floor s06_jimen not kept
    {"dou_06", "dou_06", 10.0f, -35.9f, 0.0f, -0.3f, 0.0f, kKeepDou06, nullptr, nullptr, nullptr, kClaimDou06},
    {"dou_07", "dou_07", 10.0f, 102.7f, -7.0f, 100.9f, 0.0f, kKeepDou07, nullptr, nullptr, nullptr, nullptr},
    // dou_08: the remake's Basket is the ship deck's stand (drawn; kHideDou08)
    {"dou_08", "dou_08", 10.0f, 544.0f, 58.0f, 1.0f, 0.0f, kKeepDou08, nullptr, kHideDou08, nullptr, kClaimDou08},
    // dou_09: the bobbing bridge S_hasi_m kept, the room's bridge follows it (kNamedPieces); S_ki boards kept (the remake's boards: guess)
    {"dou_09", "dou_09", 10.0f, 544.0f, 51.8f, -97.9f, 0.0f, kKeepDou09, nullptr, kHideDou09, kLinkDou09, kClaimDou09},
    {"dou_10", "dou_10", 10.0f, -46.5f, 50.0f, -105.6f, 0.0f, kKeepDou10, nullptr, nullptr, nullptr, kClaimDou10},
    // dou_11: wall hole: before, its crack states, after and the cracks linked
    {"dou_11", "dou_11", 10.0f, 410.0f, 19.0f, 0.0f, 0.0f, kKeepDou11, nullptr, kHideDou11, kLinkDou11, kClaimDou11},
    {"dou_12", "dou_12", 10.0f, -449.5f, 49.2f, -100.0f, 0.0f, kKeepDou12, nullptr, nullptr, nullptr, nullptr},
    {"dou_13", "dou_13", 10.0f, 542.5f, 50.0f, 2.2f, 0.0f, nullptr, nullptr, nullptr, nullptr, nullptr},  // ty from the drawn-floor median (cameras+bridge #4, 11-19: uniform, agree >= 90%)
#endif
