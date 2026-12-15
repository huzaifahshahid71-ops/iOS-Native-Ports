/* Remake maps: Fahr Outpost (bom), remake_3d_rooms.inc's format. Fits from the GameCube collision against the remake
 * mesh (scale 10, then the move), checked offline as overlays. The remake rooms leave out the houses, the trees, the
 * windmills (S_karakara), the cannons, the snowman and the underground with General White's giant cannon (its own
 * separate objects), so those stay the GameCube's here (the keep lists) with what the scripts move or hide. The
 * GameCube's flat backdrops (HAIKEI, ushiro) are left to the remake's own mountains. */
#if REMAKE_PASS == 1
static const char* const kKeepBom00[] = {"S_bom00_ki", "polySurface1130", nullptr};
// the town square: the house, the windmill, the trees, the moon, the ground that opens (jime_ugo, hiraku_*), the
// underground (chika, chika_off) and the giant cannon that rises from it (S_dekatai, dekatai, futa)
static const char* const kKeepBom01[] = {"S_ie",          "S_ie_naka",     "s_ie_door",     "s_ie_kai",
                                         "S_karakara",    "S_ki",          "S_moon",        "jime_ugo",
                                         "hiraku_l_1_a",  "hiraku_l_1_b",  "hiraku_ss_1_a", "hiraku_ss_1_b",
                                         "S_yuka1",       "S_yuka2",       "S_yuka3",       "chika",
                                         "chika_off",     "S_hikari",      "S_dekatai",     "dekatai",
                                         "futa",          "group3713091",  "group3713097",  "pCylinder54_q00120",
                                         "pCylinder54_q00122", nullptr};
// the remake's front wall (bricks and snow, z 215..499) stands between the GameCube camera and the
// square, filling the view; the GameCube has open ground there
static const char* const kHideBom01[] = {"#hb7cc0713cea80732", nullptr};
// the remake's ground that opens and the giant cannon under it, placed at the square's middle (44.5, 0, 0):
// here the GameCube's keep-listed jime_ugo/hiraku_*/chika/dekatai/futa play that, and the
// remake's copies stood around the camera as a dark wall at every story
static const char* const kClaimBom01[] = {"#h17db00356f85489a", "#h0a4837ac5bdae2ea", "#h0a4836ac5bdae137",
                                          "#h0a4835ac5bdadf84", "#h0a4834ac5bdaddd1", "#h63a71a556fa2ad5a", nullptr};
// the houses (doors and walls the scripts turn), the windmill, the cannon, the trees, the snowman, the outdoor units
static const char* const kKeepBom02[] = {"S_ie1",        "S_ie2",        "S_ie3",        "S_ie1_door", "S_ie2_door",
                                         "S_ie3_door",   "S_ie1_kai",    "S_ie2_kai",    "S_ie3_kai",  "S_karakara",
                                         "S_taiho",      "S_ki",         "S_yukidaruma", "S_shitugaiki", "group3713034",
                                         "group3713041", nullptr};
static const char* const kKeepBom03[] = {"S_ki",                  "polySurface982_q00047", "polySurface996_q00048",
                                         "polySurface996_q00049", "polySurface996_q00050", "polySurface996_q00051",
                                         "polySurface996_q00054", "polySurface996_q00055", "polySurface996_q00056",
                                         nullptr};
static const char* const kKeepBom04[] = {"S_ki", "polySurface995_q00126", nullptr};
#else
    {"bom_00", "bom_00", 10.0f, -170.0f, 5.0f, 2.5f, 0.0f, kKeepBom00, nullptr},
    {"bom_01", "bom_01", 10.0f, -445.0f, 0.0f, -2.5f, 0.0f, kKeepBom01, nullptr, kHideBom01, nullptr, kClaimBom01},
    {"bom_02", "bom_02", 10.0f, -440.0f, 0.0f, 2.5f, 0.0f, kKeepBom02, nullptr},
    {"bom_03", "bom_03", 10.0f, -540.0f, 5.0f, 2.5f, 0.0f, kKeepBom03, nullptr},
    {"bom_04", "bom_04", 10.0f, -542.5f, 5.0f, 7.5f, 0.0f, kKeepBom04, nullptr},
#endif
