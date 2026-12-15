/* Remake maps: Creepy Steeple (jin), remake_3d_rooms.inc's format. Fitted offline (the GameCube
 * room's drawn surfaces against the remake's, a voxel match); keep lists from the rooms' evt_mapobj_* and
 * hit_bind calls, the tables that name map objects, and the GameCube objects the remake's room lacks.
 * Guesses are marked. */
#if REMAKE_PASS == 1
static const char* const kKeepJin00[] = {
    "door01L", "door01R", "door02", "door03", "door04", "door05", "door06", "door07", "hahen", "oki01", nullptr
};
static const char* const kClaimJin00[] = {
    "#h5467167b08766302", "#h5c8f4c7b0cf07184", "#h5467147b08765f9c", "#h5467157b0876614f",
    "#h5c8f4d7b0cf07337", "#hcab0e80cc8cdfc60", "#hcab0ef0cc8ce0845", "#h02af7ff4cfe3f963", nullptr
};
static const char* const kKeepJin01[] = {
    "door00", "door03", "S_golden_tree", nullptr
};
static const char* const kClaimJin01[] = {
    "#hdae8248c85752705", "#h354b73b6ce1304af", "#h354b74b6ce130662", nullptr
};
static const char* const kKeepJin02[] = {
    "door00", "door03", nullptr
};
static const char* const kClaimJin02[] = {
    "#h354b73b6ce1304af", "#h354b74b6ce130662", nullptr
};
static const char* const kKeepJin03[] = {
    "door00A", "door00B", "door00C", "door01", "door02", "kaidan01", "kaidan02", "kaidan03", nullptr
};
static const char* const kClaimJin03[] = {
    "#hf15479314d451859", "#h389a22b93606d3c6", "#h389a21b93606d213", "#h389a20b93606d060", "#h389a27b93606dc45",
    "#h389a26b93606da92", nullptr
};
static const char* const kKeepJin04[] = {
    "door00", nullptr
};
// door00 is see-through on the GameCube (r60_matregion2: the kept door showed the GameCube's art): the remake's
// door (one leaf) follows it blended at its alpha, as las_10's; "~" claims it again with
// $TTYD_REMAKE_SEEDOOR=0
static const char* const kClaimJin04[] = {
    "~#hcab0e90cc8cdfe13", nullptr
};
// the GameCube camera looks below the floor's front edge, where the GameCube has a black void; the remake's sky dome
// (BG, down to y -511) showed there as a lilac band (hiding it turns the band black)
static const char* const kHideJin04[] = {
    "BG", "#h0331a99b5af909b7", nullptr
};
static const char* const kKeepJin06[] = {
    "door07", "mekure", nullptr
};
static const char* const kClaimJin06[] = {
    "#h577b518bc48529e4", "#hcab0e90cc8cdfe13", nullptr
};
static const char* const kKeepJin07[] = {
    "door06", "door08", "hako", "hako_futa", "honou01", "honou02", "honou03", "honou04", nullptr
};
static const char* const kClaimJin07[] = {
    "#h389a22b93606d3c6", "#h389a20b93606d060", nullptr
};
static const char* const kKeepJin08[] = {
    "door07", "hako_futa", "hako_futa2", nullptr
};
static const char* const kClaimJin08[] = {
    "#hcab0e90cc8cdfe13", nullptr
};
static const char* const kKeepJin10[] = {
    "door11", "saku", nullptr
};
static const char* const kClaimJin10[] = {
    "#ha3512ca02b3e0d75", nullptr
};
static const char* const kKeepJin11[] = {
    "door10", nullptr
};
static const char* const kClaimJin11[] = {
    "#hcab0e90cc8cdfe13", nullptr
};
#else
    {"jin_00", "jin_00", 10.0f, -532.0f, 0.0f, 1.0f, 0.0f, kKeepJin00, nullptr, nullptr, nullptr, kClaimJin00},
    {"jin_01", "jin_01", 10.0f, -464.0f, 0.0f, -14.0f, 0.0f, kKeepJin01, nullptr, nullptr, nullptr, kClaimJin01},
    {"jin_02", "jin_02", 10.04f, -468.0f, 0.0f, 11.0f, 0.0f, kKeepJin02, nullptr, nullptr, nullptr, kClaimJin02},
    {"jin_03", "jin_03", 10.07f, 127.0f, 0.0f, -262.0f, 0.0f, kKeepJin03, nullptr, nullptr, nullptr, kClaimJin03},
    {"jin_04", "jin_04", 10.0f, 6.0f, 0.0f, 117.3f, 0.0f, kKeepJin04, nullptr, kHideJin04, nullptr, kClaimJin04},
    {"jin_05", "jin_05", 10.02f, 10.0f, 0.0f, 130.0f, 0.0f, nullptr, nullptr},
    {"jin_06", "jin_06", 9.95f, 0.0f, 0.0f, -4.0f, 0.0f, kKeepJin06, nullptr, nullptr, nullptr, kClaimJin06},
    {"jin_07", "jin_07", 10.02f, 240.0f, 0.0f, 52.0f, 0.0f, kKeepJin07, nullptr, nullptr, nullptr, kClaimJin07},
    {"jin_08", "jin_08", 9.78f, 140.0f, 0.0f, -39.0f, 0.0f, kKeepJin08, nullptr, nullptr, nullptr, kClaimJin08},
    {"jin_09", "jin_09", 9.42f, -4.0f, 0.0f, -4.0f, 0.0f, nullptr, nullptr},  // guess: scale (9.4-9.9 score alike)
    {"jin_10", "jin_10", 10.07f, -74.0f, 0.0f, 0.0f, 0.0f, kKeepJin10, nullptr, nullptr, nullptr, kClaimJin10},
    {"jin_11", "jin_11", 9.94f, 4.0f, 0.0f, 80.0f, 0.0f, kKeepJin11, nullptr, nullptr, nullptr, kClaimJin11},
#endif
