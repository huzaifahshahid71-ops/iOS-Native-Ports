/* Remake maps: Poshley Heights (pik), remake_3d_rooms.inc's format. Fits from the GameCube collision against the remake
 * mesh (scale 10: the remake keeps the GameCube's map units; then the move), checked offline as overlays. The remake
 * rooms leave out the houses, the hotel, the fountain, street lamps, the train and the sanctum's doors and flags (its
 * own separate objects), so those stay the GameCube's here (the keep lists) with what the scripts move or hide. */
#if REMAKE_PASS == 1
// the station: the houses (H_pik, N_pik: walls, interiors, doors), the lamps, the train and its couplings, the stars and
// lamp the scripts turn, the gate, the offscreen picture parts
static const char* const kKeepPik00[] = {"H_pik",  "N_pik",       "ie_1",        "ie_2",          "naka",      "naka_1",
                                         "e",      "ie_1_sakai",  "door_1",      "door_2",        "ie_1_N",    "ie_1_H",
                                         "ie_2_N", "ie_2_H",      "ie_2_U",      "gaitou",        "train",     "renketu",
                                         "hosi_left", "hosi_left_c", "hosi_center", "hosi_center_c", "hosi_right",
                                         "hosi_right_c", "ranpu",  "ranpu_c",     "puro",          "tobira",    nullptr};
// the fountain square: the fountain and its jets (HEIPO_*), the sanctum's door, the lamps, the pipe the scripts hide
static const char* const kKeepPik01[] = {"Funsui", "HEIPO_",  "opuku",  "door_1", "door_1_a", "door_1_b",
                                         "kami",   "gaitou",  "S_dakan", "polySurface743_q00096", nullptr};
// the sanctum: its doors, the curtain the scripts draw back (ribonn, ka_ten), the flags, the pipe, the floor block
static const char* const kKeepPik02[] = {"door_1", "door_1_a", "door_1_b", "ribonn", "ka_ten", "ka_ten1",
                                         "s_jav",  "S_dakan_1", "pCube2_q00081",
                                         "hikou", // the Plane Mode panel (pik_02.c/pik_03.c): the remake places its own
                                         nullptr};
static const char* const kKeepPik03[] = {"door_1", "s_jav", "pCube2_q00077", "hikou", nullptr};
// the hotel and the house (inside and out), the fountain, the lamps, the box and doors the scripts move
static const char* const kKeepPik04[] = {"hotel_naka", "hotel_soto",  "ie_3",        "ie_3_kabe_1", "ie_3_kabe_2",
                                         "ie_3_kabe_3", "hotel_kabe_1", "Funsui",     "gaitou",      "f_obj",
                                         "ERE",        "hako",        "door_1",      "door_2_a",    "door_2_b",
                                         "door_3_a",   "door_3_b",    "door_h",      "door_h_a",    "door_h_b",
                                         nullptr};
/* pik_02/03: the sanctum's kept see-through door door_1 (vertex alpha 76..127; the scripts open it) and the remake's
 * placed door (two 50 x 88 leaves on the same spot) both drew, one door over
 * the other. The kept door stands for it, as las_10's. */
static const char* const kClaimPikShrine[] = {"#hdbe1f57c3187206c", nullptr};
#else
    {"pik_00", "pik_00", 10.0f, -220.0f, 60.0f, -320.0f, 0.0f, kKeepPik00, nullptr},
    {"pik_01", "pik_01", 10.0f, -310.0f, -6.0f, -307.5f, 0.0f, kKeepPik01, nullptr},
    {"pik_02", "pik_02", 10.0f, 0.0f, 0.0f, 567.5f, 0.0f, kKeepPik02, nullptr, nullptr, nullptr, kClaimPikShrine},
    {"pik_03", "pik_03", 10.0f, 0.0f, 0.0f, 575.0f, 0.0f, kKeepPik03, nullptr, nullptr, nullptr, kClaimPikShrine},
    {"pik_04", "pik_04", 10.0f, -312.5f, -1.0f, -315.0f, 0.0f, kKeepPik04, nullptr},
#endif
