/* Remake maps: Twilight Trail (gra), remake_3d_rooms.inc's format. Fitted offline (R10): the scale is 10 throughout;
 * each row says what it was lined up by. Keep lists: the parts the area's scripts name (moved, hidden, turned)
 * and the parts a named map animation moves, plus the few nothing of the remake's draws; a part the remake's own bone
 * stands for is linked to it instead (the bone shows while the game draws the part). */
#if REMAKE_PASS == 1
static const char* const kKeepGra00[] = {"S_gra00_ki", nullptr};
static const char* const kClaimGra00[] = {"#hdb10ac8c85976031", nullptr};
static const char* const kKeepGra01[] = {"S_gra01_ki01", "S_gra01_ki02", "S_gra01_ki03", nullptr};
static const char* const kClaimGra01[] = {"#ha97b0d25609be221", "#ha97b0a25609bdd08", "#ha97b0b25609bdebb", nullptr};
static const char* const kKeepGra02[] = {"S_wara", nullptr};
static const char* const kClaimGra02[] = {"#h41b6d8f619369ba4", nullptr};
static const char* const kKeepGra03[] = {nullptr};
static const char* const kKeepGra04[] = {nullptr};
static const char* const kHideGra04[] = {"#h31233e3435eb1d60", nullptr};
static const HideLink kLinkGra04[] = {{"S_futa", "#h358f3a037dad5760"}, {}};
static const char* const kKeepGra05[] = {"S_futa", "S_iwa", nullptr};
static const char* const kClaimGra05[] = {"#h31a37678de5611fa", "#h577b548bc4852efd", nullptr};
static const char* const kKeepGra06[] = {"kusari", "mon_L", "mon_R", "door_L", "door_R", nullptr};
static const char* const kClaimGra06[] = {"#hcab0ea0cc8cdffc6", "#h32921724cc1cb924", nullptr};
#else
    // gra_00: both exits' road strips match to 1 unit
    {"gra_00", "gra_00", 10.0f, -245.0f, 0.0f, 0.0f, 0.0f, kKeepGra00, nullptr, nullptr, nullptr, kClaimGra00},
    // gra_01: both exits' road strips (the wall fitter puts it 15 further west)
    {"gra_01", "gra_01", 10.0f, -545.5f, 0.0f, 0.0f, 0.0f, kKeepGra01, nullptr, nullptr, nullptr, kClaimGra01},
    // gra_02: the west exit's road strip (the only one; the wall fitter puts it 17 further west)
    {"gra_02", "gra_02", 10.0f, -345.5f, 0.0f, 0.0f, 0.0f, kKeepGra02, nullptr, nullptr, nullptr, kClaimGra02},
    // gra_03: both exits' road strips
    {"gra_03", "gra_03", 10.0f, 446.0f, 0.0f, 0.0f, 0.0f, kKeepGra03, nullptr},
    // gra_04: the east exit's road strip; the walls and trees line up; the lid door Flurrie blows open is the remake's, following S_futa (it lands on it)
    {"gra_04", "gra_04", 10.0f, 444.5f, 0.0f, 0.0f, 0.0f, kKeepGra04, nullptr, kHideGra04, kLinkGra04},
    // gra_05: both exits' road strips
    {"gra_05", "gra_05", 10.0f, -744.5f, 0.0f, 0.0f, 0.0f, kKeepGra05, nullptr, nullptr, nullptr, kClaimGra05},
    // gra_06: the wall fitter; the remake's own temple door lands on the north exit and its gate on the GameCube's gate
    {"gra_06", "gra_06", 9.95f, -307.0f, 0.0f, 320.0f, 0.0f, kKeepGra06, nullptr, nullptr, nullptr, kClaimGra06},
#endif
