/* Remake maps: Boggly Woods (win), remake_3d_rooms.inc's format. Fitted offline (R3): the remake's mesh and the
 * GameCube room's drawn geometry and floors, sampled to points and lined up (scale, move; no turn needed).
 * Boggly Woods: the remake's rooms have no trees (separate objects), so GameCube's trunks and canopies stay
 * (S_tree_mki, S_tree_ha; they also shake when hammered).
 * Keep lists: parts the room's scripts move, hide or recolour, parts its map animations move, and door groups. */
#if REMAKE_PASS == 1
static const char* const kKeepWin00[] = {"S_tree_ha", "S_tree_mki", "S_tree_mki_01", "S_tree_ha01", "S_tree_mki_02",
    "S_tree_ha02", "S_tree_mki_03", "S_tree_ha03", "S_tree_mki_04", "S_tree_ha04", "S_tree_mki_05", "S_tree_ha05",
    "S_tree_mki_06", "S_tree_ha06", "S_tree_mki_07", "S_tree_ha07", "S_tree_mki_08", "S_tree_ha08", "S_tree_mki_09",
    "S_tree_ha09", nullptr};
static const char* const kKeepWin01[] = {"S_tree_ha", "S_tree_mki", "S_hai_dokan_2", "S_tree_mki_01", "S_tree_ha01",
    "S_tree_mki_02", "S_tree_ha02", "S_tree_mki_03", "S_tree_ha03", "S_tree_mki_04", "S_tree_ha04", nullptr};
static const char* const kKeepWin02[] = {"S_tree_ha", "S_tree_mki", "hikou", "S_dokan_ha", "S_dokan2", "S_nob_tree",
    "S_tree_ha04", "S_tree_mki_01", "S_tree_ha01", "S_tree_mki_02", "S_tree_ha02", nullptr};
static const char* const kKeepWin03[] = {"S_tree_ha", "S_tree_mki", "S_tree_mki_01", "S_tree_ha01", "S_tree_mki_02",
    "S_tree_ha03", "S_tree_mki_03", "S_tree_ha02", "S_tree_mki_04", "S_tree_ha04", "S_ana", "S_siro_asu", nullptr};
static const char* const kKeepWin04[] = {"S_doa_w_l", "S_doa_w_r", "S_doa_e_l", "S_doa_e_r", "S_mirre", "S_syan",
    "hika_", nullptr};
// win_04: the hedge cards outside (z -280..-320 behind the back wall, down to y -380)
// show only below the stage's front edge (z 151, y 0) from the GameCube camera: the cream band with orange dots
// along the bottom of every frame. Behind the back wall nothing else sees them (offline render, win_04's camera)
static const char* const kHideWin04[] = {"#he78faedc67cea509", "#he78fabdc67ce9ff0", "#he78fb5dc67ceb0ee", "#he78facdc67cea1a3", "#he78fb1dc67ceaa22", "#he78fb0dc67cea86f",
    nullptr};
static const char* const kKeepWin05[] = {"S_doa_e_l", "S_doa_e_r", nullptr};
static const char* const kKeepWin06[] = {"S_tree_ha", "S_tree_mki", nullptr};
#else
    {"win_00", "win_00", 9.888f, -740.9f, 0.0f, -6.0f, 0.0f, kKeepWin00, nullptr},
    {"win_01", "win_01", 10.028f, -458.1f, -1.2f, -8.7f, 0.0f, kKeepWin01, nullptr},
    {"win_02", "win_02", 10.017f, -450.5f, 0.0f, -8.1f, 0.0f, kKeepWin02, nullptr},
    {"win_03", "win_03", 9.861f, -443.2f, 0.0f, -6.7f, 0.0f, kKeepWin03, nullptr},
    {"win_04", "win_04", 9.928f, -155.0f, 0.0f, 2.3f, 0.0f, kKeepWin04, nullptr, kHideWin04, nullptr, nullptr},
    {"win_05", "win_05", 9.812f, -89.8f, 0.0f, -0.0f, 0.0f, kKeepWin05, nullptr},
    {"win_06", "win_06", 9.870f, 55.7f, 0.0f, 2.1f, 0.0f, kKeepWin06, nullptr},
#endif
