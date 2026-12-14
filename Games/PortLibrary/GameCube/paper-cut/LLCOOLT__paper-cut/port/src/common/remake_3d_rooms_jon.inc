/* Remake maps: the Pit of 100 Trials (jon), remake_3d_rooms.inc's format. Fitted offline (R10): the scale is 10 throughout;
 * each row says what it was lined up by. Keep lists: the parts the area's scripts name (moved, hidden, turned)
 * and the parts a named map animation moves, plus the few nothing of the remake's draws; a part the remake's own bone
 * stands for is linked to it instead (the bone shows while the game draws the part). */
#if REMAKE_PASS == 1
static const char* const kKeepJon00[] = {"dokan_1_s", "dokan_1_k", nullptr};
static const char* const kClaimJon00[] = {"#h49d9f3a8ed902e47", nullptr};
static const char* const kKeepJon01[] = {"dokan_1_s", "dokan_1_k", "dokan_s", nullptr};
static const char* const kKeepJon02[] = {"dokan_1_s", "dokan_1_k", "dokan_s", nullptr};
static const char* const kKeepJon03[] = {"dokan_1_s", "dokan_1_k", "dokan_s", nullptr};
static const char* const kKeepJon04[] = {"dokan_1_s", "dokan_1_k", "s_rakugaki", "dokan_s", nullptr};
static const char* const kHideJon04[] = {"#h6c8345c165fe4851", "#hc4120998322c2af0", nullptr};
static const HideLink kLinkJon04[] = {{"before", "#h9f508e8720b2689b"}, {"after", "#h198ead69744ac09a"}, {}};
static const char* const kKeepJon05[] = {"dokan_1_s", "dokan_1_k", "dokan_s", nullptr};
static const char* const kKeepJon06[] = {"dokan", nullptr};
static const char* const kHideJon06[] = {"#h9e57c20d24471b3e", "#h45ef640b4d3f11e1", nullptr};
static const char* const kClaimJon06[] = {"#hc6c641779f95bad3", nullptr};
static const HideLink kLinkJon06[] = {{"oFF_jon_06", "#h61f79750baa858a5"}, {}};
#else
    // jon_00: walls, roof and the exit pipe line up at exactly 10x
    {"jon_00", "jon_00", 10.0f, 0.0f, 0.0f, 0.0f, 0.0f, kKeepJon00, nullptr, nullptr, nullptr, kClaimJon00},
    // jon_01: as jon_00
    {"jon_01", "jon_01", 10.0f, 0.0f, 0.0f, 0.0f, 0.0f, kKeepJon01, nullptr},
    // jon_02: as jon_00
    {"jon_02", "jon_02", 10.0f, 0.0f, 0.0f, 0.0f, 0.0f, kKeepJon02, nullptr},
    // jon_03: as jon_00; WATCH: the remake has a 25-high block (x -60..60, z -150..-60) the GameCube floor lacks
    {"jon_03", "jon_03", 10.0f, 0.0f, 0.0f, 0.0f, 0.0f, kKeepJon03, nullptr},
    // jon_04: as jon_00; the bombable wall's before/after are the remake's, following the GameCube's; the graffiti stays the GameCube's (its offscreen capture)
    {"jon_04", "jon_04", 10.0f, 0.0f, 0.0f, 0.0f, 0.0f, kKeepJon04, nullptr, kHideJon04, kLinkJon04},
    // jon_05: as jon_00
    {"jon_05", "jon_05", 10.0f, 0.0f, 0.0f, 0.0f, 0.0f, kKeepJon05, nullptr},
    // jon_06: the four pillars (they have collision); the remake's round wall is ~70 wider and its ceiling pipe hung 150 further west (hidden: the GameCube's pipes are kept); the remake's west wall bit follows oFF_jon_06 (GUESS: both are the west wall bits the Bonetail fight hides)
    {"jon_06", "jon_06", 10.0f, -300.0f, 0.0f, 0.0f, 0.0f, kKeepJon06, nullptr, kHideJon06, kLinkJon06, kClaimJon06},
#endif
