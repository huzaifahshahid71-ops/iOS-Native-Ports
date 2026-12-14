/* Remake maps: Petalburg (nok), remake_3d_rooms.inc's format. Fitted offline (R3): the remake's mesh and the
 * GameCube room's drawn geometry and floors, sampled to points and lined up (scale, move; no turn needed).
 * Petalburg: the remake's room holds the ground, cliffs, bridge, hedges and fences only (its houses are separate
 * objects), so the GameCube houses stay whole (S_houses: doors, walls that swing open, insides).
 * Keep lists: parts the room's scripts move, hide or recolour, parts its map animations move, and door groups. */
#if REMAKE_PASS == 1
static const char* const kKeepNok00[] = {"S_houses", "S_yad_mae", "S_yad_doa01", "S_yado_in", "S_mise_mae",
    "S_mise_doa", "S_mise_in", "S_ie_mae", "S_ie_doa", "S_ie_in", "S_item_01", "S_item_02", "S_item_03", "S_item_04",
    "S_item_05", "S_item_06", "S_ie_in_kabe", "S_yad_sit", "S_yad_ue", "S_mise_sit01", "S_mise_sit02", "S_mise_sit03",
    "S_mise_sit04", "S_mise_ue", "S_ie_sit", "S_ie_ue", nullptr};
static const char* const kKeepNok01[] = {"S_houses", "S_son_mae", "S_son_doa1", "S_son_in", "S_taro_in", "S_taro_mae",
    "S_taro_doa", "S_ie_sit", "S_ie_mae", "S_ie_doa", "S_ie_in", "S_dakan", "S_kamehapa_04", "S_kamehapa_05",
    "S_kamehapa_06", "S_kawa", "S_son_move01", "S_son_move02", "S_taro_sit", "S_taro_ue", "S_ie_ue", "S_mon01",
    "S_mon02", nullptr};
/* nok_01: the Turtley Leaf bushes the scripts shake (S_kamehapa_04-06, kept) draw as the remake's back-row
 * bushes at the remake's places (dx/dz/dy: each record minus the GameCube bush's bottom middle, in the
 * part's units); 01-03 (not kept) are the remake's front-row records, drawn as placed. */
static const Swap kSwapNok01[] = {
    {"S_kamehapa_04", "mobj/nok/#h02791a1945d13fee", "", 0.1f, 0.0f, 0.0f, -0.82f, 0.75f},
    {"S_kamehapa_05", "mobj/nok/#h02791a1945d13fee", "", 0.1f, 0.0f, 0.43f, -0.73f, 0.75f}, // _1
    {"S_kamehapa_06", "mobj/nok/#h02791a1945d13fee", "", 0.1f, 0.0f, 0.43f, -0.9f, 0.75f},  // _3
    {}};
/* nok_01's east gate: the GameCube's S_mon01/S_mon02 halves are kept (map animation S_mon, nok_01.c 190/1770) and
 * stand for the remake's gate. Unclaimed, the remake's gate record drew where placed: its
 * leaves stood 28-30 units from the GameCube halves (door follow refused them), so the gate showed twice.
 * Hard claim: the GameCube's gate alone. (Guess, unverified in a run: a named follow of the record's leaves on the
 * S_mon01/S_mon02 groups would give the remake's gate, but which leaf holds which half and the hinge offset need
 * a run.) */
static const char* const kClaimNok01[] = {"#h4bf50cdddc9aa216", "#h4bf50bdddc9aa063", "#h4bf50adddc9a9eb0",
    "^#h32921324cc1cb258", nullptr};
#else
    {"nok_00", "nok_00", 10.0f, -446.9f, 0.0f, 3.0f, 0.0f, kKeepNok00, nullptr},
    {"nok_01", "nok_01", 9.660f, -435.4f, 0.0f, 1.3f, 0.0f, kKeepNok01, kSwapNok01, nullptr, nullptr, kClaimNok01},
#endif
