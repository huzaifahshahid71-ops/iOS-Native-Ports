/* Remake maps: Mario's house (the prologue's start) (aaa), remake_3d_rooms.inc's format. Fitted offline (R10): the scale is 10 throughout;
 * each row says what it was lined up by. Keep lists: the parts the area's scripts name (moved, hidden, turned)
 * and the parts a named map animation moves, plus the few nothing of the remake's draws; a part the remake's own bone
 * stands for is linked to it instead (the bone shows while the game draws the part). */
#if REMAKE_PASS == 1
static const char* const kKeepAaa00[] = {"S_ie_door", "S_ha_1", "S_ki_1", "S_kusa_01", "S_kusa_02", "S_kusa_03", "S_kusa_04", "S_kusa_05", "S_kusa_06", "S_kusa_07", "S_kusa_08", "S_kusa_09", "S_kusa_10", "S_posuto", "sai_ki1", "sai_ki2", nullptr};
static const char* const kHideAaa00[] = {"#hd03f56ed3ff77969", nullptr};
/* The kept bushes and trees draw as the remake's own (they drew GameCube art: the front trees fill the spawn shot).
 * Bushes S_kusa_01-10 (searched for items, so kept) are the remake's bushes at the same places (each within 0.1). The
 * tree that shakes (S_ki_1 trunk, S_ha_1 leaves) and the two curtain trees the prologue slides apart (sai_ki1/2,
 * moved whole) become the remake's tree on their trunks, moved to the remake's places (+0.7 z, -4.7 z, -0.3 z);
 * their other leaves are left out (model ""). S_ha_1's own shake no longer shows (the remake tree has one piece).
 * The remake's four front bushes stand where the GameCube's sai_kusa_01-04 (not kept) stand: no longer claimed. */
static const Swap kSwapAaa00[] = {
    {"S_kusa_01", "mobj/aaa/#he236ecfd8c3e9c66", "", 0.1f, 0.0f, 0.0f},
    {"S_kusa_02", "mobj/aaa/#he236ecfd8c3e9c66", "", 0.1f, 0.0f, 0.0f}, // _6
    {"S_kusa_03", "mobj/aaa/#he236ecfd8c3e9c66", "", 0.1f, 0.0f, 0.0f}, // _7
    {"S_kusa_04", "mobj/aaa/#he236ecfd8c3e9c66", "", 0.1f, 0.0f, 0.0f}, // _1
    {"S_kusa_05", "mobj/aaa/#he236ecfd8c3e9c66", "", 0.1f, 0.0f, 0.0f}, // _10
    {"S_kusa_06", "mobj/aaa/#he236ecfd8c3e9c66", "", 0.1f, 0.0f, 0.0f}, // _9
    {"S_kusa_07", "mobj/aaa/#he236ecfd8c3e9c66", "", 0.1f, 0.0f, 0.0f}, // _3
    {"S_kusa_08", "mobj/aaa/#he236ecfd8c3e9c66", "", 0.1f, 0.0f, 0.0f}, // _8
    {"S_kusa_09", "mobj/aaa/#he236ecfd8c3e9c66", "", 0.1f, 0.0f, 0.0f}, // _5
    {"S_kusa_10", "mobj/aaa/#he236ecfd8c3e9c66", "", 0.1f, 0.0f, 0.0f}, // _2
    {"pCylinder17_q00250", "mobj/aaa/#habdd50eaab427ae1", "", 0.1f, 0.0f, 0.0f, 0.0f, 0.7f}, // S_ki_1
    {"pCylinder17_q00251", "", "", 0.0f, 0.0f, 0.0f},
    {"polySurface977_q00252", "", "", 0.0f, 0.0f, 0.0f},
    {"polySurface977_q00253", "", "", 0.0f, 0.0f, 0.0f},
    {"pCube266_q00247", "", "", 0.0f, 0.0f, 0.0f}, // S_ha_1
    {"pCube276_q00248", "", "", 0.0f, 0.0f, 0.0f},
    {"pCube277_q00249", "", "", 0.0f, 0.0f, 0.0f},
    {"pCylinder17_q00274", "mobj/aaa/#habdd50eaab427ae1", "", 0.1f, 0.0f, 0.0f, -0.1f, -4.7f}, // sai_ki1
    {"pCylinder17_q00275", "", "", 0.0f, 0.0f, 0.0f},
    {"pCube266_q00271", "", "", 0.0f, 0.0f, 0.0f},
    {"pCube276_q00272", "", "", 0.0f, 0.0f, 0.0f},
    {"pCube277_q00273", "", "", 0.0f, 0.0f, 0.0f},
    {"polySurface977_q00276", "", "", 0.0f, 0.0f, 0.0f},
    {"polySurface977_q00277", "", "", 0.0f, 0.0f, 0.0f},
    {"sai_ki_kusa1", "", "", 0.0f, 0.0f, 0.0f},
    {"pCylinder17_q00281", "mobj/aaa/#habdd50eaab427ae1", "", 0.1f, 0.0f, 0.0f, 0.0f, -0.3f}, // sai_ki2
    {"pCylinder17_q00282", "", "", 0.0f, 0.0f, 0.0f},
    {"pCube266_q00278", "", "", 0.0f, 0.0f, 0.0f},
    {"pCube276_q00279", "", "", 0.0f, 0.0f, 0.0f},
    {"pCube277_q00280", "", "", 0.0f, 0.0f, 0.0f},
    {"polySurface977_q00283", "", "", 0.0f, 0.0f, 0.0f},
    {"polySurface977_q00284", "", "", 0.0f, 0.0f, 0.0f},
    {"sai_ki_kusa2", "", "", 0.0f, 0.0f, 0.0f},
    {}};
static const char* const kClaimAaa00[] = {"^#h0a5927ff77ba0e22", "#h2b9232d7973393fa", "#h542926f655f83f51", "#h542929f655f8446a", "#h54292af655f8461d", "#h8fd5a57432ffa99e", "#h8fd5a47432ffa7eb", "#h8fd5a37432ffa638", "#h8fd5aa7432ffb21d", "#h8fd5a97432ffb06a", "#h8fd5a87432ffaeb7", "#h8fd5a77432ffad04", "#h8fd59e7432ff9db9", "#h8fd59d7432ff9c06", "#h67b1d272a86d52aa", nullptr};
static const HideLink kLinkAaa00[] = {{"S_ie_soto", "Outside"}, {"S_naka", "Remain"}, {"waku", "Ground"}, {"waku", "#h918760f544408a65"}, {"waku", "Road"}, {"waku", "Sky"}, {"waku", "#h3d4854013b8c9099"}, {"waku", "#h261281fb76d32ace"}, {"waku", "#h9e57c20d24471b3e"}, {"waku", "Fence"}, {"waku", "@placed"}, {}};
#else
    // aaa_00: exactly 10x: the mailbox, bushes, tree and door land on the GameCube's; outdoors, the house's outside and its inside follow the GameCube parts the house door shows and hides
    {"aaa_00", "aaa_00", 10.0f, 0.0f, 0.0f, 0.0f, 0.0f, kKeepAaa00, kSwapAaa00, kHideAaa00, kLinkAaa00, kClaimAaa00},
#endif
