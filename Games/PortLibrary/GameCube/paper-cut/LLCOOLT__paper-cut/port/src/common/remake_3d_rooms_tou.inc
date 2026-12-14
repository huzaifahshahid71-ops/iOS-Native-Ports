/* Remake maps: Glitzville and the Glitz Pit (tou), remake_3d_rooms.inc's format. Fitted offline (the GameCube
 * room's drawn surfaces against the remake's, a voxel match); keep lists from the rooms' evt_mapobj_* and
 * hit_bind calls, the tables that name map objects, and the GameCube objects the remake's room lacks.
 * Guesses are marked. */
#if REMAKE_PASS == 1
static const char* const kKeepTou01[] = {
    "D_F_moji", "D_gai_1", "D_gai_2", "D_hot", "D_kan_1", "D_maku", "D_saka", "D_wel", "E_hot", "E_kan_1", "E_maku",
    "E_saka", "E_wel", "F_gai_1", "F_gai_2", "F_hot", "F_kan_1", "F_maku", "F_saka", "F_wel", "I_gai_1", "I_gai_2",
    "I_hot", "I_kan_1", "I_moji", "I_saka", "I_wel", "J_E_gai_1", "J_E_gai_2", "J_E_moji", "J_hot", "J_kan_1",
    "J_maku", "J_maku5", "J_saka", "J_wel", "Sp_gai_1", "Sp_gai_2", "Sp_hot", "Sp_kan_1", "Sp_maku", "Sp_moji",
    "Sp_saka", "Sp_wel", "door_1_a", "door_1_b", "door_2", "door_3", "g_mon", "gondora", "kanban_e", "mise_H",
    "mise_N", "neon_1", "neon_2", "neon_3", "sak_soto_1", "sak_soto_2", "sak_soto_3", "sak_soto_4", "taore", "mise",
    "sakaba", "sina_1", "sina_2", "sina_3", "sina_4", "sina_5", "sina_6", "kanban", "sati_1", "sati_2", "D_moji_3",
    "I_moji_3", "J_E_moji_3", "Sp_moji_3",
    "hikou", // the Plane Mode panel (tou_01.c): the remake places its own from its scripts
    nullptr
};
static const char* const kClaimTou01[] = {
    "#ha7c981ef458165ff", "#hf9fdd2b1b10724f0", "#hdd7932662da8e1cd", "#hc4c9833009f8895a", "#h05138a7bf55a13d0",
    "#h674e960a42feb1b7", "#h05138d7bf55a18e9", "#h5ad276325578c724", "#hbb9504beb1634bf7",
    "#h8363188805c750d0", "#h72ccd9d4ba30139d", "#h737a309b55f0e3b6",
    "#h35b2f14f179fed8b", "#h39418b429fd8eeb9", "#h73f1489470a2ce82", "#h73f1479470a2cccf", "#h73f1469470a2cb1c", "#h73f1459470a2c969",
    "#h73f1449470a2c7b6", "#h73f1439470a2c603", "#h73f1429470a2c450", "#h7a5ff3eb6b8c1ebd", "#h7a5ff0eb6b8c19a4", "#h4f3b6744cd7c5ff3",
    "#h4f3b6844cd7c61a6", "#h4f3b6944cd7c6359", "#h4f3b6a44cd7c650c", "#h4f3b6b44cd7c66bf", "#h4f3b6c44cd7c6872",
    "#h568a9744d13e7383", "#h568a9644d13e71d0", "#h568aa544d13e8b4d", "#hd7261d623d56f852",
    "#hfe56c70bd1b2afc2", nullptr
};
static const char* const kKeepTou02[] = {
    "door_1", "door_1_a", "door_1_b", "door_2_a", "door_2_b", "door_3_a", "door_3_b", "door_4", "door_5", "p_m_1",
    "p_m_1_e", "p_m_2", "p_m_2_e", "p_m_3", "p_m_3_e", "p_m_4", "p_m_4_e", "p_m_5", "p_m_5_e", "p_m_6", "p_m_6_e",
    "p_m_7", "p_m_7_e", "p_m_8", "p_m_8_e", "p_m_9", "p_m_9_e", "p_p_1", "p_p_1_e", "p_p_2", "p_p_2_e", "p_p_3",
    "p_p_3_e", "s_kaidan_7", "ueki_1", "ueki_2", nullptr
};
/* tou_02's fighter posters ('^': held claimed, the sweep doesn't lift them; no group follows them): lifted, the
 * remake's poster records followed p_m_* but never drew, and the lobby showed bare walls in every state
 * (framed stills, 060-remakereveal2). The GameCube's posters draw in the remake's light instead, so the peeled ones
 * (evt_cloud_ent, GSWF_TOU02_POSTER_n_SEEN) and the rank sets p_p_1..3 show and go as the scripts say. */
static const char* const kClaimTou02[] = {
    "#h954887ec97448287", "#hab7a12a7f4911f12", "#h86683f48f3c8d60a", "#h86683e48f3c8d457",
    "^#h6a014db20962ef5c", "^#h6a0150b20962f475", "^#hec03c8b2530bfb5d", "^#hec03c5b2530bf644",
    "^#hec03c6b2530bf7f7", "^#hec03c3b2530bf2de", "^#hec03c4b2530bf491", "^#hec03c1b2530bef78",
    "#h56e39b1199a4b431", nullptr
};
static const char* const kKeepTou03[] = {
    "aka_door_a", "aka_door_b", "ao_ddor_b", "ao_door_a", "butai_1", "butai_2", "door_2_a", "door_2_b", "door_3_a",
    "door_3_b", "group34", "monittor", "ue", "block_1", "block_2", "block_3", "block_4", "block_5", "block_6",
    "block_7", "block_8", "block_9", "souti", "hakkou", "comp", "light_l", "light_r", nullptr
};
static const char* const kClaimTou03[] = {
    "#h0931be846adf7f4a", "#h1833d785a13972ff", "#h01acaea589af5651", "#h01acaba589af5138",
    "#h32c2da109daece93", "#h70da56b2e23cd7c5", "#hd7c49d3a7209b980", "#hd7c4a03a7209be99", "#ha48736c1358ab765",
    "#h4aa3a1cfa140bb6f", "#hd671de5be7bdb9de", "#hd69ad716e1dc0162", nullptr
};
static const char* const kKeepTou04[] = {
    "aka_a", "aka_b", "ao_a", "ao_b", "door_1", "door_2", "door_3", "door_4", "door_5", "door_6", "door_7", "door_e",
    "door_w", "den", nullptr
};
static const char* const kClaimTou04[] = {
    "#hd0bd7c07b0a98bc1", "#hff07ced9a8fa22e6", "#hff07cdd9a8fa2133", "#h0931be846adf7f4a",
    "#h1833d785a13972ff", "#h9dcab4ae5d1285da", "#h9dcab3ae5d128427",
    "#hf1fdacc9271f64d8", "#hf1fdafc9271f69f1", "#hf1fdaec9271f683e",
    "#hf1fdb1c9271f6d57", nullptr
};
static const char* const kKeepTou05[] = {
    "door_1", "haikikau_1", "haikikau_2", "hikidasi_H", "kami_1", "kami_2", "paifu",
    "hikidasi_N", nullptr
};
static const char* const kClaimTou05[] = {
    "#h86704c0286539e7e", "#hdeb0dcb0926dd5ac", "#h8ddd93bff1042d8d", "#h8ddd90bff1042874", "#hb1b6c26279e80aea",
    nullptr
};
static const char* const kKeepTou06[] = {
    "door_1", "door_2", "fuda_1", "fuda_2", "fuda_3", "gor_hae", "kontena", "kontena_2", nullptr
};
static const char* const kClaimTou06[] = {
    "#hd0bd7b07b0a98a0e", "#hd0bd7c07b0a98bc1", nullptr
};
static const char* const kKeepTou07[] = {
    "door_1", "e_1", "e_2", "gamenn", "kankikuti", nullptr
};
static const char* const kClaimTou07[] = {
    "#h6313ed96635c7ca5", "#h64aa3b21e1a0ab65", "#hb1b6c26279e80aea", nullptr
};
static const char* const kKeepTou08[] = {
    "cake_tukue", "door_1", "door_2", "fuku_M", "gamenn", "isu", "R_door", nullptr
};
static const char* const kClaimTou08[] = {
    "#h86030c86b9c00dfc", "#ha48736c1358ab765", nullptr
};
static const char* const kKeepTou09[] = {
    "R_door_9", "door_1", "door_2", "gamenn", "R_door", nullptr
};
static const char* const kClaimTou09[] = {
    "#h52b0eaddd64aa9c5", "#h86030c86b9c00dfc", "#h9fde6a7c28a1870a", nullptr
};
static const char* const kKeepTou10[] = {
    "door_1", "fuku_M", "gamen", "isu", "R_door", nullptr
};
static const char* const kClaimTou10[] = {
    "#h86030c86b9c00dfc", "#hdcafa636ff964506", "#hdcafa536ff964353", nullptr
};
static const char* const kKeepTou11[] = {
    "door_1", "door_2", "gamen", "kuro_1", "pos_1", "R_door", "hontai_o", "antena_o", "gamen_o", nullptr
};
static const char* const kClaimTou11[] = {
    "#h8af4c753aa380b05", "#h86030c86b9c00dfc", "#h52b0eaddd64aa9c5", nullptr
};
static const char* const kKeepTou12[] = {
    "door_1", "gor_hae", nullptr
};
static const char* const kClaimTou12[] = {
    "#hd0bd7b07b0a98a0e", "#he3b4756218e4f56c", "#h17f6206828da87ab", nullptr
};
static const char* const kKeepTou13[] = {
    "s_deguti", nullptr
};
static const char* const kClaimTou13[] = {
    "#h64aa3b21e1a0ab65", nullptr
};
/* tou_05: Grubba's office. The dark panels kuro_P (opened by a paper animation, tou_05.c:1109-1156, shown again at
 * 1306/1332) and kuro_Y (1455/1458) are the remake's two panel states (x -157..150 at z 146,
 * and x -846..150): each follows its panel, and the panels are no longer kept.
 * tou_06: the storage room. The containers kontena/kontena_2 are blown away by Flurrie's gust (evt_cloud_ent,
 * tou_06.c:560-571): they move, so they stay the GameCube's and the remake's copies (two crate groups
 * with covers and labels) are hidden. The hidden stairway kaidan appears from a paper
 * picture (tou_06.c:161-178, hidden at 622): the remake's stairs group (steps, landing, decals) follows
 * it, and kaidan is no longer kept. */
static const HideLink kLinkTou05[] = {{"kuro_P", "#h358f3a037dad5760"}, {"kuro_Y", "#h7effbe4f8b6c24cf"}, {}};
static const char* const kHideTou06[] = {"#h6b15dc2561f0d4dd", "#h39007fe4e8b22926", nullptr};
static const HideLink kLinkTou06[] = {{"kaidan", "#h52fe3eb54a9ac2de"}, {}};
// tou_00 / tou_20 (the airship and chapter-title scenes, review writer): the remake's files hold only sky and
// cloud planes; the airship and the town island are its records. The GameCube airship stays (the scripts fly it, swing
// its gondola, spin its propellers and show its ropes and crates) and stands for the remake's airship record; tou_20's
// island, which the scripts bring in, stands for the remake's island record. tou_00's island is the remake's record
static const char* const kKeepTou00[] = {"hikousen", "gondora_1", "gondora_2", "hane_1", "hane_2", "bou_2", "bou_4",
    "bou_7", "bou_8", "bou_9", "bou_10", "bou_12", "bou_14", "bou_17", "bou_18", "bou_19", "bou_20", "hako_1",
    "hako_2", nullptr};
// ("^Name" with no kGroupFollows row: a hard claim, the record left out; a plain claim would draw it where placed
// whenever it covers none of the kept parts)
static const char* const kClaimTou00[] = {"^#hf50a178f06afaf3b", nullptr};
static const char* const kKeepTou20[] = {"Hikousen", "naka", "puro_2", "puro_3", "tou_enkei1", nullptr};
static const char* const kClaimTou20[] = {"^#hf50a188f06afb0ee", "^#hf38777f498f21dff", nullptr};
#else
    {"tou_01", "tou_01", 10.03f, 0.0f, 0.0f, 404.0f, 0.0f, kKeepTou01, nullptr, nullptr, nullptr, kClaimTou01},  // the shop and the juice bar: GameCube (their insides swap in)
    {"tou_02", "tou_02", 10.01f, 0.0f, 0.0f, 136.0f, 0.0f, kKeepTou02, nullptr, nullptr, nullptr, kClaimTou02},
    {"tou_03", "tou_03", 10.0f, 0.0f, 0.0f, 440.0f, 0.0f, kKeepTou03, nullptr, nullptr, nullptr, kClaimTou03},
    {"tou_04", "tou_04", 9.98f, 550.0f, 0.0f, 492.0f, 0.0f, kKeepTou04, nullptr, nullptr, nullptr, kClaimTou04},
    {"tou_05", "tou_05", 9.86f, -2.0f, 0.0f, -87.0f, 0.0f, kKeepTou05, nullptr, nullptr, kLinkTou05, kClaimTou05},
    {"tou_06", "tou_06", 9.98f, -2.0f, 0.0f, -85.0f, 0.0f, kKeepTou06, nullptr, kHideTou06, kLinkTou06, kClaimTou06},
    {"tou_07", "tou_07", 9.75f, -2.0f, 0.0f, -85.0f, 0.0f, kKeepTou07, nullptr, nullptr, nullptr, kClaimTou07},
    {"tou_08", "tou_08", 9.66f, 0.0f, 0.0f, -84.0f, 0.0f, kKeepTou08, nullptr, nullptr, nullptr, kClaimTou08},
    {"tou_09", "tou_09", 9.92f, -4.0f, 0.0f, -80.0f, 0.0f, kKeepTou09, nullptr, nullptr, nullptr, kClaimTou09},
    {"tou_10", "tou_10", 9.79f, 0.0f, 0.0f, -86.0f, 0.0f, kKeepTou10, nullptr, nullptr, nullptr, kClaimTou10},
    {"tou_11", "tou_11", 9.77f, 0.0f, 0.0f, -83.0f, 0.0f, kKeepTou11, nullptr, nullptr, nullptr, kClaimTou11},
    {"tou_12", "tou_12", 10.06f, -136.0f, 0.0f, -8.0f, 0.0f, kKeepTou12, nullptr, nullptr, nullptr, kClaimTou12},
    {"tou_13", "tou_13", 10.0f, -146.4f, 1.1f, -4.0f, 0.0f, kKeepTou13, nullptr, nullptr, nullptr, kClaimTou13},  // guess: x within +-13 (a corridor)
    // tou_00 / tou_20: no move, scale 10 (tou_00: hikousen over the remake's airship, tou_enkei over its island, 50% of
    // each box shared; tou_20: Hikousen over the remake's airship in x and z)
    // OFF again (mapping #14, batch 4 stills): tou_00's sky showed its cloud planes as see-through
    // squares, tou_20 drew black with one cyan sliver where the GameCube shows sky and clouds. GameCube's until a fit
    // is photographed right. ON again (mapping #14 11-19): render #13b's sky depth fix took the squares
    // off; tou_20 refit at t 0 0 3500 (R3) clears the black band below its cloud floor:
    {"tou_00", "tou_00", 10.0f, 600.0f, 0.0f, 0.0f, 0.0f, kKeepTou00, nullptr, nullptr, nullptr, kClaimTou00},  // tx 600 (R3 11-19): keeps the sky card's unpainted right margin off the GameCube framing
    // (tou_20 turned 180 about y, mapping #14 11-19: the GameCube films the cloud set from +z, the remake from -z;
    // at 0 the camera saw its back, black. At 180 the clouds show; still off for render's cloud-card squares)
    // (R3 11-19, offline, a GUESS for a run: the GameCube's camera (eye -700 866 4657, at -700 38 -60, fov 25) stands
    // 4700 in front of the remake's cloud bowl (sky x +-5600, y -2250..2410, z -27..-5610 at tz 0), so its frame's
    // bottom rays (22.5 degrees down) left under the bowl's back wall (y -3380 there): black. Moved 3500 toward the
    // camera, the bottom ray meets the back wall at y -1930, 320 over the sky's floor edge, and enters through the
    // open front at y 170; the top ray (2.5 up) meets it at y 1170 under the sky's 2410; the sides (+-22 degrees) stay
    // within its x +-5600. The kept GameCube airship isn't moved; the clouds come 3500 nearer to it)
    {"tou_20", "tou_20", 10.0f, 0.0f, 0.0f, 3500.0f, 180.0f, kKeepTou20, nullptr, nullptr, nullptr, kClaimTou20},
#endif
