/* Remake maps: Riverside Station (eki), remake_3d_rooms.inc's format.
 * Fitted offline (R6) from the rooms' walls and floors.
 * eki_05's low catch floor (-600) has no remake piece (never seen). Moving parts (the lift, folds, gears) stay
 * the GameCube's; eki_00's halves the lift ride swaps (s_eki_00, s_eki_07) are drawn as the remake's, both.
 */
#if REMAKE_PASS == 1
static const char* const kKeepEki00[] = {"ERE_", "SOTO", "e_door", "s_door_a", "s_door_b", "n_kabe", "kaidann",
    "n_kaidan", "n_ori", "ori", "s_lever", "group47", "group48", "group49", "group50", "group51", "group52",
    "polySurface121_q00193", "polySurface122_q00194", "polySurface16_q00252", "polySurface19_q00258",
    "polySurface19_q00272", "polySurface19_q00297", "polySurface24_q00259", "polySurface24_q00276",
    "polySurface24_q00301", "polySurface35_q00260", "polySurface40_q00285", nullptr};
static const char* const kKeepEki01[] = {"door_1", "door_2", "door_3", "dann", "group21", "n_origami",
    "pPlane18_q00046", "kami_1", "kami_2", "kami_3", "kami_4", "kami_5", "kami_6", nullptr};
static const char* const kKeepEki02[] = {"door", "gia16", "gia18", "gia3", "gia4", "pCylinder15_q00035",
    "pCylinder8_q00037", "polySurface178", "polySurface180", "polySurface182", "polySurface183", "polySurface184",
    "gia7", "gia10", "gia8", "gia9", "gia6", "zanmai_1", "zanmai_3", "zenmai_2", "zenmai_4", "pCube31_q00097",
    "pCylinder27_q00098", "pCube31_q00099", "pCylinder27_q00100", "pCube31_q00101", "pCylinder27_q00102", "pPlane14",
    "pCylinder23_q00103", "polySurface4_q00105", "polySurface5_q00106", "polySurface6_q00107", "pCylinder24_q00109",
    "siake_3_", "gia11", "gia12", "gia13", "pCylinder25_q00112", "polySurface118_q00113", "polySurface150_q00121",
    "polySurface151_q00122", "polySurface48_q00125", "polySurface46_q00126", "polySurface56_q00127",
    "polySurface58_q00129", "sikake_6_5", "sikake_6_8", "sikake_6_9", "polySurface151_q00139",
    "polySurface20_q00130", nullptr};
// the remake's placed trap wall stands on the kept contraption wall (sikake_10) the scripts move: the GameCube's plays it
static const char* const kClaimEki02[] = {"#h73998dd94558cc8c", nullptr};
static const char* const kKeepEki03[] = {"sun", "kami_1", "kami_2", "kami_3", "door_1", "door_2", "kami_0",
    "kami_10", "kami_11", "kami_12", "kami_13", "kami_14", "kami_15", "kami_16", "kami_17", "kami_4", "kami_5",
    "kami_6", "kami_7", "kami_8", "kami_9", nullptr};
static const char* const kKeepEki04[] = {"e_door", "s_door", nullptr};
static const char* const kKeepEki05[] = {"door_1", "door_2", nullptr};
static const char* const kKeepEki06[] = {"HAKO", "door", "oku_1", "oku_2", "oku_3", "n_origami", "origami", nullptr};
/* eki_00: the station's kept glass entrance doors s_door_a/s_door_b (vertex alpha 76; the scripts slide them) and
 * the remake's placed door on the same spot both drew, the remake's shut and
 * opaque over the GameCube's. The kept doors stand for it, as las_10's. */
static const char* const kClaimEki00[] = {"#hdb11dd74d316ffc9", nullptr};
#else
    {"eki_00", "eki_00", 10.24f, -183.5f, 0.0f, 44.2f, 0.0f, kKeepEki00, nullptr, nullptr, nullptr, kClaimEki00},
    {"eki_01", "eki_01", 10.06f, -346.3f, -0.8f, 34.0f, 0.0f, kKeepEki01, nullptr},
    {"eki_02", "eki_02", 9.53f, -462.7f, -12.5f, 41.8f, 0.0f, kKeepEki02, nullptr, nullptr, nullptr, kClaimEki02},
    {"eki_03", "eki_03", 9.96f, -550.0f, 376.0f, -82.9f, 0.0f, kKeepEki03, nullptr},
    {"eki_04", "eki_04", 10.0f, 318.4f, 780.0f, -42.7f, 0.0f, kKeepEki04, nullptr},
    {"eki_05", "eki_05", 9.92f, 105.7f, 2.1f, -40.6f, 0.0f, kKeepEki05, nullptr},
    {"eki_06", "eki_06", 10.04f, 240.0f, 2.0f, 51.1f, 0.0f, kKeepEki06, nullptr},
#endif
