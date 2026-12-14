/* Remake maps: Rogueport Sewers (tik), remake_3d_rooms.inc's format (fields 10-12: hidden bones, links, claims).
 * Fits: the GameCube collision walls against the remake's drawn walls, top view, then the floors for the height
 * (R2's offline fitter). Keep lists: the parts the rooms' scripts hide, move, turn or recolour and the ones the
 * map's own animations move, when the remake doesn't draw them itself; then the GameCube parts neither the remake's
 * room mesh nor its own placed objects (item 10) draw. A part the scripts move whose remake bone is its own keeps
 * the GameCube's and hides that bone; a part the scripts only show and hide whose remake bone is its own is not
 * kept, and the bone follows it (links).
 * Not fitted: tik_09, tik_10, tik_14, tik_16, tik_17 (no remake file of their own; tik_20/21/22 tried, none lines up)
 * tik_11's remake file is empty: the whole room is the remake's house record, placed by its tables (fitted on that).
 */
#if REMAKE_PASS == 1
static const char* const kKeepTik00[] = {
    // the scripts and map animations
    "kuro_maku", "mon", "ugo_yuka",
    // drawn by neither the remake's room nor its placed objects
    "ie", "pCube194_q00055",
    nullptr};
// the bombable pillar (mapping audit, 2026-11-16; flag 1330): the remake's Before/After states follow
// bom_mae/bom_go (no longer kept; same place, GameCube x 235..313), its paper piece is hidden (its broken pillar
// holds the whole pillar; the piece is a copy inside it)
static const char* const kHideTik00[] = {"#h6c8345c165fe4851", nullptr};
static const HideLink kLinksTik00[] = {{"bom_mae", "#h9f508e8720b2689b"}, {"bom_go", "#h198ead69744ac09a"}, {}};
// the remake's placed objects standing where the kept GameCube parts the scripts move or hide are
static const char* const kClaimTik00[] = {
    "#hcabb1138b10a7552", "#h2680166e8ab0f58c", "#hcabb1038b10a739f", "#h65b2bc25c23225b7", "#h5eee8a635bc80028",
    "#h5d19510b2b604b2f", "#h5fdb8677f92e8f29", nullptr};
static const char* const kKeepTik01[] = {
    // the scripts and map animations
    "dokan", "hikou", "ugo_yuka_1",
    // drawn by neither the remake's room nor its placed objects
    "group5",
    nullptr};
// the two bombable walls (mapping audit, 2026-11-16; gon_07's way): the remake draws both states of each at rest, so
// they follow the GameCube's walls (bom_kabe_1/2 the first, 3/4 the second: checked by place, Evt1's at GameCube
// x -601..-490 as bom_kabe_1/2, Evt2's at x 655 as bom_kabe_3), and its own paper piece is hidden (the GameCube's
// piece tears offscreen; the remake's Before wall is whole under it)
static const char* const kHideTik01[] = {"#hfbdb4d4de1a7ad3c", nullptr};
static const HideLink kLinksTik01[] = {{"bom_kabe_1", "#h26e09b72c95a9694"}, {"bom_kabe_2", "#h2dd130695b211b43"},
    {"bom_kabe_3", "#hda3a932b49a3e6fd"}, {"bom_kabe_4", "#h2d803990626e35f8"}, {}};
// the remake's placed objects standing where the kept GameCube parts the scripts move or hide are
static const char* const kClaimTik01[] = {
    "#h5eee8d635bc80541", nullptr};
static const char* const kKeepTik02[] = {
    // the scripts and map animations
    "nami_1", "nami_4", "nami_5", "s_dokan_1", "ugo_yuka_1", "ugo_yuka_2",
    // drawn by neither the remake's room nor its placed objects
    "ie_1", "pPlane12_q00059", "polySurface1060_q00044", "polySurface31_q00059", "polySurface31_q00060",
    "polySurface982_q00057", "s_dokan_3",
    // the Boat Mode rafts (tik_02.c's evt_map_entry_airport_harbor): the remake places its own from its scripts
    "S_Ship_Change_01", "S_Ship_Change_02",
    nullptr};
// the bombable wall to tik_01 (mapping audit, 2026-11-16; tik_01's second wall, flag 1332): the remake's
// Before/After states follow bom_kabe_3/4 (no longer kept; same place, GameCube x -600), its paper piece is hidden
// (its Before wall is whole under it)
static const char* const kHideTik02[] = {"#h6c8345c165fe4851", nullptr};
static const HideLink kLinksTik02[] = {{"bom_kabe_3", "#h9f508e8720b2689b"}, {"bom_kabe_4", "#h198ead69744ac09a"}, {}};
// the remake's placed objects standing where the kept GameCube parts the scripts move or hide are
static const char* const kClaimTik02[] = {
    "#h175c4bd4f4de5d8d", "#h175c48d4f4de5874", "#heaff83a89e044203", "#ha6bd418be73ca80a", "#ha6bd438be73cab70",
    nullptr};
/* tik_03: kabe_1 is the GameCube's whole flat back wall (x -500..500, z -100), shown until the Puni's switch
 * (tik_03.c:504, 606-611) and never after; kept, it stood 10 units in front of the remake's own back wall (z -110)
 * and hid its recessed vents (behind the wall's openings) and brick patch (r60_r3dmap2 P02). The
 * remake's wall is the same wall in every story step, so kabe_1 is no longer kept; kabe_2's paper flaps (para_*,
 * anm_para: the passage opening) stay the GameCube's, in front of it. */
static const char* const kKeepTik03[] = {
    // the scripts and map animations
    "kabe_2", "stg_2",
    // drawn by neither the remake's room nor its placed objects
    "polySurface1037_q00006",
    nullptr};
// tik_03: the remake's own paper flaps (four placed records) stand where kabe_2's para_* are;
// claimed, they follow the flaps through anm_para / anm_rapa and the GameCube's flaps are left out
static const char* const kClaimTik03[] = {
    "#h888c98a8f7a35eb3", "#h888c99a8f7a36066", "#h43f828c155260eb0", "#h43f82bc1552613c9", nullptr};
static const char* const kKeepTik04[] = {
    // the scripts and map animations
    "dai_6", "dai_toreru", "hikou", "win_1",
    // drawn by neither the remake's room nor its placed objects
    "polySurface992_q00026",
    nullptr};
// the remake's placed objects standing where the kept GameCube parts the scripts move or hide are
static const char* const kClaimTik04[] = {
    "#h577b4f8bc485267e", nullptr};
/* tik_04: the paper stairs. Until the blue switch (GSWF_TIK04_SWITCH_PRESSED) the GameCube draws the fake solid
 * block s_dai_nise; the switch (tik_04.c:318-345) captures it on paper, hides it and shows the stairs dai_6
 * (423-434 at load). The remake's first state (the solid block with its top, x
 * 195..595 through the row's fit; s_dai_nise x 200..600) follows s_dai_nise, no longer kept; its second (the wall
 * left beside the stairs, to x 550 and 325) follows dai_6, which stays GameCube's (the steps). */
static const HideLink kLinkTik04[] = {{"s_dai_nise", "#h358f3a037dad5760"}, {"dai_6", "#h7effbe4f8b6c24cf"}, {}};
static const char* const kKeepTik05[] = {
    // the scripts and map animations
    "door", "hikou1", "hikou2", "n_yuka1",
    // drawn by neither the remake's room nor its placed objects
    "daiza", "hasira_04", "hasira_04_", "hik", "hosi", "k_temae",
    nullptr};
// the remake's placed objects standing where the kept GameCube parts the scripts move or hide are
static const char* const kClaimTik05[] = {
    "#hdbb876269b50ce04", "#h482cfc619244640a", nullptr};
static const char* const kKeepTik06[] = {
    nullptr};
static const char* const kKeepTik07[] = {
    // the scripts and map animations
    "door_1",
    // drawn by neither the remake's room nor its placed objects
    "haikei", "kur",
    nullptr};
// the remake's placed objects standing where the kept GameCube parts the scripts move or hide are
static const char* const kClaimTik07[] = {
    "#hc7715ee9d42e2e1a", nullptr};
static const char* const kKeepTik08[] = {
    // the scripts and map animations
    "door",
    nullptr};
static const char* const kKeepTik12[] = {
    // the scripts and map animations
    "majinai_BOX",
    // drawn by neither the remake's room nor its placed objects
    "mise_ana_1", "mise_okou_asi_1", "okou_2",
    nullptr};
// the remake's placed objects standing where the kept GameCube parts the scripts move or hide are ("^": claimed only
// while it follows no group: the charm cube's record follows the cube's group majinai_BOX, hidden but in the spell)
static const char* const kClaimTik12[] = {
    "^#h73f7e3fdb5481915", nullptr};
static const char* const kKeepTik13[] = {
    // drawn by neither the remake's room nor its placed objects
    "S_baket02", "Tshatu", "pCylinder6_q00008",
    nullptr};
static const char* const kKeepTik15[] = {
    nullptr};
static const HideLink kLinksTik15[] = {
    {"dokan", "#h6ca02f976b0a7818"}, {}};
static const char* const kKeepTik18[] = {
    // the scripts and map animations
    "S_Ship_Change_01", "s_win_1",
    nullptr};
static const char* const kKeepTik19[] = {
    // drawn by neither the remake's room nor its placed objects
    "S_rec", "polySurface19_q00007",
    nullptr};
static const char* const kKeepTik20[] = {
    // the scripts and map animations
    "S_Ship_Change_01", "dai_3",
    // drawn by neither the remake's room nor its placed objects
    "mizu",
    nullptr};
// the remake's placed objects standing where the kept GameCube parts the scripts move or hide are
// (the remake's water hard-claimed: the kept GameCube mizu, which anm_mizu animates (tik_20.c 65), stands for it.
// Swept, the remake's water drew over the GameCube's (twice) and followed the ship panel pCube84_q00012, leaving that
// panel out; its second water record took pCube84_q00014 the same way. Claimed hard, both panels draw again)
static const char* const kClaimTik20[] = {
    "#h5eee91635bc80c0d", "^#h383a51cf8e0ce61f", nullptr};
static const char* const kKeepTik21[] = {
    // the scripts and map animations
    "s_toge",
    nullptr};
// the remake's placed spike set stands on the kept s_toge the scripts pop up: the GameCube's plays it
static const char* const kClaimTik21[] = {
    "#h9b84e58597563653", "#hec75936a7c63180c", "#hec75966a7c631d25",
    "#h08549a6a8cb51831", "#h0854976a8cb51318", "#h0854986a8cb514cb", nullptr};
// tik_11 (Chet Rippo's house): the remake's room file is empty, the room is its placed house record (at the
// origin, no turn) with the crystal, incense burners, mobiles and stars. Fit: fit2.py's walls against the house
// model (10.104, -45.5 1.4 98.7, no turn; every wall within 10). The crystal (down_pira) the scripts lower and hide
// stays the GameCube's, its remake record claimed (GameCube -10,23,2: the record's place); the incense smoke
// cards (z_kem_1/2) the map's anm_kem moves stay the GameCube's. His stat swap swings the walls open (the groups
// ie_l / ie_o / ie_r turned by the scripts, no geometry of their own): their wall parts are kept so the door
// follow's named rows (remake_3d.cpp kNamedFollows) can pair the remake's three walls with them; paired,
// the GameCube walls aren't drawn and the remake's swing as they do.
static const char* const kKeepTik11[] = {
    // the scripts and map animations
    "down_pira", "z_kem_1", "z_kem_2",
    // the walls the scripts swing (ie_l, ie_o, ie_r's parts), followed by the remake's
    "S_i01_honC_kabe_l", "S_i01_honC_kabe_s", "S_i01_honC_kabe_r",
    nullptr};
static const char* const kClaimTik11[] = {"#hdc3afab844449f8e", nullptr};
#else
    {"tik_00", "tik_00", 9.885f, 537.9f, 0.2f, 50.0f, 0.0f, kKeepTik00, nullptr, kHideTik00, kLinksTik00, kClaimTik00},
    {"tik_01", "tik_01", 10.080f, -399.5f, 77.0f, -121.0f, 0.0f, kKeepTik01, nullptr, kHideTik01, kLinksTik01, kClaimTik01},
    {"tik_02", "tik_02", 10.066f, -551.9f, 2.9f, 53.9f, 0.8f, kKeepTik02, nullptr, kHideTik02, kLinksTik02, kClaimTik02},
    {"tik_03", "tik_03", 9.947f, 20.6f, -149.5f, 34.4f, 0.0f, kKeepTik03, nullptr, nullptr, nullptr, kClaimTik03},  // ty from the drawn-floor median (cameras+bridge #4, 11-19: uniform, agree >= 90%)
    {"tik_04", "tik_04", 10.008f, -350.6f, 26.2f, -132.2f, 0.0f, kKeepTik04, nullptr, nullptr, kLinkTik04, kClaimTik04},
    {"tik_05", "tik_05", 9.957f, 541.3f, 79.7f, 25.9f, 0.0f, kKeepTik05, nullptr, nullptr, nullptr, kClaimTik05},  // ty from the drawn-floor median (cameras+bridge #4, 11-19: uniform, agree >= 90%)
    {"tik_06", "tik_06", 9.870f, 240.2f, 0.0f, 3.4f, 0.0f, kKeepTik06, nullptr, nullptr, nullptr, nullptr},
    {"tik_07", "tik_07", 9.903f, 96.1f, 99.0f, 8.0f, 0.0f, kKeepTik07, nullptr, nullptr, nullptr, kClaimTik07},  // ty from the drawn-floor median (cameras+bridge #4, 11-19: uniform, agree >= 90%)
    {"tik_08", "tik_08", 9.908f, -18.1f, 0.0f, 87.9f, 2.3f, kKeepTik08, nullptr, nullptr, nullptr, nullptr},
    {"tik_11", "tik_11", 10.104f, -45.5f, 1.4f, 98.7f, 0.0f, kKeepTik11, nullptr, nullptr, nullptr, kClaimTik11},
    {"tik_12", "tik_12", 10.037f, 74.5f, 0.0f, -2.1f, 0.0f, kKeepTik12, nullptr, nullptr, nullptr, kClaimTik12},
    {"tik_13", "tik_13", 9.995f, 72.6f, 0.0f, 10.9f, 0.0f, kKeepTik13, nullptr, nullptr, nullptr, nullptr},
    {"tik_15", "tik_15", 9.918f, -402.8f, 125.0f, -125.9f, 0.0f, kKeepTik15, nullptr, nullptr, kLinksTik15, nullptr},  // ty from the drawn-floor median (cameras+bridge #4, 11-19: uniform, agree >= 90%)
    {"tik_18", "tik_18", 9.964f, 402.4f, 126.0f, -124.8f, 0.0f, kKeepTik18, nullptr, nullptr, nullptr, nullptr},
    {"tik_19", "tik_19", 10.023f, 89.5f, 1.1f, 46.1f, 0.0f, kKeepTik19, nullptr, nullptr, nullptr, nullptr},
    {"tik_20", "tik_20", 9.976f, 144.1f, 1.9f, 5.6f, 0.0f, kKeepTik20, nullptr, nullptr, nullptr, kClaimTik20},
    {"tik_21", "tik_21", 10.000f, -140.2f, 0.1f, 100.9f, 0.0f, kKeepTik21, nullptr, nullptr, nullptr, kClaimTik21},
#endif
