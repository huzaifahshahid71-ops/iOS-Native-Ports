/* Remake maps: the Moon (moo), remake_3d_rooms.inc's format. Fits from the GameCube collision against the remake mesh
 * (scale 10, then the move), checked offline as overlays. The remake rooms leave out the moon rocks (their own separate
 * objects; only shadow stand-ins sit where they are), and Bobbery's bombs break some of them, so every rock group
 * (S_iwa) stays the GameCube's. moo_03 (the remake's file holds no mesh) keeps the GameCube's room; moo_04 (the
 * flight's sky backdrop) lines up with no move. */
#if REMAKE_PASS == 1
static const char* const kKeepMooRocks[] = {"S_iwa", nullptr};
// the hideout's pipe and lights besides
static const char* const kKeepMoo02[] = {"S_iwa", "S_dakan_1", "S_hai_light", nullptr};
#else
    {"moo_00", "moo_00", 10.0f, -537.5f, 0.0f, 0.0f, 0.0f, kKeepMooRocks, nullptr},
    {"moo_01", "moo_01", 10.0f, -542.5f, 0.0f, -2.5f, 0.0f, kKeepMooRocks, nullptr},
    {"moo_02", "moo_02", 10.0f, -542.5f, 0.0f, 0.0f, 0.0f, kKeepMoo02, nullptr},
    {"moo_05", "moo_05", 10.0f, -545.0f, 0.0f, 0.0f, 0.0f, kKeepMooRocks, nullptr},
    {"moo_06", "moo_06", 10.0f, -545.0f, 0.0f, -2.5f, 0.0f, kKeepMooRocks, nullptr},
    {"moo_07", "moo_07", 10.0f, -552.5f, 0.0f, 0.0f, 0.0f, kKeepMooRocks, nullptr},
    // moo_04 (the flight to the Moon, review writer): no move, scale 10; the remake's file is this backdrop (stars,
    // Milky Way, planets; its moon glow lies on the GameCube's pPlane7). Nothing kept: the scripts' one hide of the
    // whole map (S, the hideout blast, under the white fade before tik_00) leaves the remake's backdrop drawn there
    {"moo_04", "moo_04", 10.0f, 0.0f, 0.0f, 0.0f, 0.0f, nullptr, nullptr},
#endif
