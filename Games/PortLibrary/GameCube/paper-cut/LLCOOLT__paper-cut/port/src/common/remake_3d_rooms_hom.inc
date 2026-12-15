/* Remake maps: the Excess Express platform (hom), remake_3d_rooms.inc's format.
 * Fitted offline (R6) from the rooms' walls and floors.
 * Fitted on the platform and station walls (the backdrop left out). The train and its cars stay the GameCube's
 * (scripts move them), so do the crossing gate, clock hands and doors. hom_10/11/12 (the train between
 * stations) stay the GameCube's: the remake's hom_11/hom_12 hold only a few triangles, and it has no hom_10.
 */
#if REMAKE_PASS == 1
static const char* const kKeepHom00[] = {"shadanki", "group649", "eki_03_S", "group614", "s_bero", "long", "short",
    "sun", "hasi", "tobira_1", "tobira_2", "tobira", "train_4", "train_5", "train_6", nullptr};
/* hom_00's drawbridge: the kept GameCube hasi (hasi_L/hasi_R; the map animation "hasi" raises and lowers it, hom_00.c
 * 399-414 and 893) and the remake's bridge (two leaves) both drew. The remake's bridge
 * now stands for it: its leaves turn about their own hinges by the GameCube leaves' lift (remake_3d.cpp kHingeFollows;
 * the GameCube leaves' drawing parts are left out, their collision stays). The claim below holds only with
 * $TTYD_REMAKE_HINGEFOLLOW=0 (the GameCube's bridge alone, the fallback) */
static const char* const kClaimHom00[] = {"^#ha141c4099ebe5ddd", nullptr};
// hom_11/12 (the train between stations): the train and its couplings stay the GameCube's (the scripts move them)
static const char* const kKeepHom11[] = {"train", "renketu", "renketu_1", "renketu_2", "renketu_3", "renketu_4",
    "renketu_5", nullptr};
#else
    {"hom_00", "hom_00", 9.97f, -807.7f, 80.0f, 120.4f, 0.0f, kKeepHom00, nullptr, nullptr, nullptr, kClaimHom00},
    // hom_11/12: fitted from the GameCube train against the remake's train record (review writer D), hom_00's scale
    {"hom_11", "hom_11", 9.97f, -36.9f, -3.0f, 0.0f, 0.0f, kKeepHom11, nullptr},
    {"hom_12", "hom_12", 9.97f, -36.9f, -3.0f, 0.0f, 0.0f, kKeepHom11, nullptr},
#endif
