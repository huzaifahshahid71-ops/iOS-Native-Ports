/* Remake maps: Bowser's stages (kpa), remake_3d_rooms.inc's format.
 * kpa_01 and kpa_07 (the castle halls) are fitted like las (scale 10 against the GameCube collision; moves within 2 of a round ten rounded, heights within 0.5). The side-scrolling
 * stages kpa_02, 03, 04, 06 have almost no collision to fit against: their ground's pits line up exactly at scale
 * 10 (kpa_02's three gaps of 75, 100 and 300; kpa_03's 150 and 100; kpa_04/06's 300), giving the moves; the ground
 * top is y 0 and the back strip z -150 in both. The remake draws their backdrop hills, the goal fort, the sea and
 * its bubbles as separate objects, so the
 * GameCube's HAIKEI/haikei, umi and awa stay drawn (a style mix until those are swaps). The goal fort (toride,
 * toride_) is no longer kept (11-19): no script moves or hides it, and with it kept the remake's fort
 * and the GameCube's fort both drew.
 * kpa_00 (the castle cutscene) is fitted on its camera, not its parts: the remake built it as a deep diorama (the
 * castle ~340 behind the GameCube's flat cut-outs), but its own shots (eye
 * 0 36.5 52.3 -> at 0 20.5 -9.0, then eye 0 20.5 52.3 -> at 0 4.5 -9.0) are the GameCube's (kpa_00.c: eye 0 292
 * 534 -> at 0 203 -8, then 0 134 534 -> 0 45 -8) at scale 10 with no move: the same 160 pan, the same target
 * height 45, the eye 11 nearer. Through the GameCube's camera (fov 25) the remake castle then stands
 * within 1 degree of the GameCube castle's (kpajou) line of sight and 8% smaller on screen. Nothing there is
 * scripted (the airship and Kammy are NPCs). Unverified: the top edge of the opening shot looks over the remake's
 * sky plane (y 316 at z -1888 against the ray's ~427; its clouds reach 425) unless the clouds cover it.
 * kpa_05 (the lava stage) is the remake's at scale 10, x -1500, y 150: the stage is 3125 wide in both (x -1600..1525),
 * all five lava pits line up exactly (the remake's lava records stand at the middles of magu_1, magu_2 and
 * magu_3's three pits; its roads' gaps are the pits' edges), every floor height matches the GameCube collision
 * (150, 125, 100 on the left; 75 at x 100..199; 0 from 200 on) and the ceiling (a_ten y 250..400), and
 * Mario's start (-1500, 150) lands on the remake's road at its x 0, y 0. (Earlier notes called it reshaped: that
 * was against the matcher's wrong proposed move.) The remake's lava is effects and
 * model-less hit records, neither drawn here, so the GameCube's lava (magu_1..3, the anm_magu animation), its bubbles
 * (boko) and its heat haze (moya) stay drawn. To judge: those lava blocks' front faces (z 150) against the remake's
 * glow planes in the same pits (z 150). */
#if REMAKE_PASS == 1
static const char* const kKeepKpa01[] = {
    "door_1", "door_2", nullptr
};
/* kpa_01: the remake's room holds the throne hall's back wall twice, east of the doors (x 433..612 z
 * -136..-113 through the row's fit): whole, and broken (with a spot lamp). The GameCube's hall never breaks
 * (kabe_5 and hasira_4/5 stand there whole, no script hides them; kpa_01.c:1147 only hides the torch models), so
 * the broken wall is hidden. */
static const char* const kHideKpa01[] = {"#h7effbe4f8b6c24cf", nullptr};
static const char* const kKeepKpa02[] = {
    "HAIKEI", nullptr
};
static const char* const kKeepKpa03[] = {
    "awa", "haikei", "umi", "kpa_fune", nullptr
};
static const char* const kKeepKpa04[] = {
    "HAIKEI", nullptr
};
static const char* const kKeepKpa06[] = {
    "HAIKEI", nullptr
};
static const char* const kKeepKpa05[] = {
    "magu_1", "magu_2", "magu_3", "boko", "moya", nullptr
};
#else
    // the castle hall; doors door_1/door_2 swing (kept); the remake's door frames stand round them
    {"kpa_01", "kpa_01", 10.0f, -652.1f, 0.9f, 24.0f, 0.0f, kKeepKpa01, nullptr, kHideKpa01, nullptr, nullptr},
    {"kpa_02", "kpa_02", 10.0f, -1450.0f, 0.0f, 0.0f, 0.0f, kKeepKpa02, nullptr},
    {"kpa_03", "kpa_03", 10.0f, -1400.0f, 0.0f, 0.0f, 0.0f, kKeepKpa03, nullptr},
    {"kpa_04", "kpa_04", 10.0f, -400.0f, 0.0f, 0.0f, 0.0f, kKeepKpa04, nullptr},
    // kpa_00: fitted on the remake's own camera shots (above); kpa_05: on the pits, floors and Mario's start (above)
    {"kpa_00", "kpa_00", 10.0f, 0.0f, 0.0f, 0.0f, 0.0f, nullptr, nullptr},
    {"kpa_05", "kpa_05", 10.0f, -1500.0f, 150.0f, 0.0f, 0.0f, kKeepKpa05, nullptr},
    {"kpa_06", "kpa_06", 10.0f, -400.0f, 0.0f, 0.0f, 0.0f, kKeepKpa06, nullptr},
    {"kpa_07", "kpa_07", 10.0f, 0.0f, 0.0f, 0.0f, 0.0f, nullptr, nullptr},
#endif
