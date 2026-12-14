/* Remake maps: Petal Meadows (hei), remake_3d_rooms.inc's format (R1).
 * Fits: offline, from both rooms' floors and walls and the remake's own object places (data_Mobj); the heights from
 * the floors' offsets. Keep lists: the parts the rooms' scripts move, hide, recolour, shake (tree/bush tables) or
 * draw offscreen for a paper effect. Swaps: the remake's object on a scripted GameCube part (scale 1/the part's
 * world scale, as its world matrix holds the map's 10x; dy in the part's own units).
 * Shared fields this file uses when the pipeline defines them:
 *   REMAKE_ROOM_HIDE   the hidden bones and the bones that follow a GameCube part (story states);
 *   REMAKE_ROOM_CLAIMS a 12th Room field: the remake object records (data_Mobj names) item 10 leaves out because a
 *                      kept or swapped GameCube part stands there. Until it exists, the swaps of records item 10
 *                      draws are left out (REMAKE_R1_SWAPS picks the list), so nothing is drawn twice. */
#ifndef REMAKE_R1_MACROS
#define REMAKE_R1_MACROS
#ifdef REMAKE_ROOM_CLAIMS
#define REMAKE_R1_SWAPS(all, now) all
#define REMAKE_R1_CLAIMS(c) , c
#else
#define REMAKE_R1_SWAPS(all, now) now
#define REMAKE_R1_CLAIMS(c)
#endif
#ifdef REMAKE_ROOM_HIDE
#define REMAKE_R1_HIDE(h, l) , h, l
#else
#define REMAKE_R1_HIDE(h, l)
#endif
#endif
#if REMAKE_PASS == 1
// hei_00: the prototype's fit (the remake's own object places agree within 1%). The plinths (StoneMonumentA/B,
// which item 10 leaves out as scripted) follow the GameCube stones the script raises; the centre stone, the inset
// sun/moon stones and the lettering stay the GameCube's (paper effects); trees and the far pipe swap in once claims
// exist.
static const char* const kKeepHei00[] = {
    "isi_0", "s_moji", "taiyou_ana", "taiyounoisi", "tuki_ana", "tukinoisi",
    nullptr};
#ifdef REMAKE_ROOM_CLAIMS
static const Swap kSwapHei00[] = {
    {"h_dokan", "mobj/common/#h737b36a85ad12cbc", "", 0.1111f, 0.0f, 0.07f}, // h_dokan
    {"isi_3", "mobj/hei/#h16b01c137a86b128", "", 0.1f, 0.0f, -0.09f}, // isi_3
    {"isi_4", "mobj/hei/#h16b01f137a86b641", "", 0.1f, 0.0f, -0.09f}, // isi_4
    {"polySurface977_q00346", "mobj/hei/#h5302892438cdb7a1", "", 0.1f, 0.0f, -0.1f}, // miki_1
    {"polySurface977_q00355", "mobj/hei/#h5302892438cdb7a1", "", 0.1076f, -180.0f, -0.108f}, // miki_2
    {"polySurface977_q00362", "mobj/hei/#h5302892438cdb7a1", "", 0.1f, 0.0f, -0.025f}, // miki_3
    {}};
#endif
#ifndef REMAKE_ROOM_CLAIMS
static const Swap kSwapNowHei00[] = {
    {"isi_3", "mobj/hei/#h16b01c137a86b128", "", 0.1f, 0.0f, -0.09f}, // isi_3
    {"isi_4", "mobj/hei/#h16b01f137a86b641", "", 0.1f, 0.0f, -0.09f}, // isi_4
    {}};
#endif
#ifdef REMAKE_ROOM_CLAIMS
static const char* const kClaimHei00[] = {
    "#h737b36a85ad12cbc", "#h16b01c137a86b128", "#h16b01f137a86b641", "#hbc94cbc6f314ce91", "#hbc94c8c6f314c978",
    "#hbc94c9c6f314cb2b",
    nullptr};
#endif
// hei_01: the bridge (hasi) stays the GameCube's: its planks fold away as paper one by one; it claims the remake's bridge.
static const char* const kKeepHei01[] = {
    "hasi", "kusa_2",
    nullptr};
#ifdef REMAKE_ROOM_CLAIMS
static const Swap kSwapHei01[] = {
    {"kusa_4", "mobj/hei/#h08ff6be928f7d893", "", 0.1723f, 0.0f, 0.568f}, // kusa_4
    {"kusa_6", "mobj/hei/#h08ff6ae928f7d6e0", "", 0.2118f, 0.0f, 0.931f}, // kusa_6
    {"kusa_7", "mobj/hei/#h08ff6ae928f7d6e0", "", 0.2118f, 0.0f, 0.931f}, // kusa_7
    {"kusa_9", "mobj/hei/#h08ff6ae928f7d6e0", "", 0.2118f, 0.0f, 0.931f}, // kusa_9
    {}};
#endif
#ifdef REMAKE_ROOM_CLAIMS
static const char* const kClaimHei01[] = {
    "#h08ff6be928f7d893", "#h0654759b009b0aa8", "#h0654769b009b0c5b", "#h0654799b009b1174", "#hb6e5eb6bdac883ba", "#h06547b9b009b14da",
    nullptr};
#endif
// hei_02: the long field: trees and bushes swap for the remake's where one lands on the GameCube's; three bushes
// stay the GameCube's.
static const char* const kKeepHei02[] = {
    "kusa_10", "kusa_13", "kusa_5",
    nullptr};
#ifdef REMAKE_ROOM_CLAIMS
static const Swap kSwapHei02[] = {
    {"kusa_1", "mobj/hei/#h08ff6ce928f7da46", "", 0.1436f, 0.0f, 0.537f}, // kusa_1
    {"kusa_11", "mobj/hei/#h08ff6ae928f7d6e0", "", 0.2711f, 0.0f, 0.216f}, // kusa_11
    {"kusa_12", "mobj/hei/#h08ff6ce928f7da46", "", 0.2711f, 0.0f, 0.216f}, // kusa_12
    {"kusa_14", "mobj/hei/#h08ff6ae928f7d6e0", "", 0.2323f, 0.0f, 1.387f}, // kusa_14
    {"kusa_15", "mobj/hei/#h08ff6ae928f7d6e0", "", 0.2323f, 0.0f, 1.552f}, // kusa_15
    {"kusa_2", "mobj/hei/#h08ff6be928f7d893", "", 0.2711f, 0.0f, 0.796f}, // kusa_2
    {"kusa_3", "mobj/hei/#h08ff6ae928f7d6e0", "", 0.2711f, 0.0f, 0.796f}, // kusa_3
    {"kusa_4", "mobj/hei/#h08ff6ae928f7d6e0", "", 0.2711f, 0.0f, 0.891f}, // kusa_4
    {"kusa_6", "mobj/hei/#h08ff6be928f7d893", "", 0.3226f, 0.0f, 0.417f}, // kusa_6
    {"kusa_7", "mobj/hei/#h08ff6ae928f7d6e0", "", 0.2783f, 0.0f, 0.853f}, // kusa_7
    {"kusa_8", "mobj/hei/#h08ff6ce928f7da46", "", 0.2323f, 0.0f, 0.462f}, // kusa_8
    {"kusa_9", "mobj/hei/#h08ff6be928f7d893", "", 0.2711f, 0.0f, 0.79f}, // kusa_9
    {"polySurface984_q00280", "mobj/hei/#h5302892438cdb7a1", "", 0.1f, 0.0f, 0.02f}, // miki_1
    {"polySurface977_q00286", "mobj/hei/#h5302892438cdb7a1", "", 0.1035f, -180.0f, 0.021f}, // miki_2
    {"polySurface984_q00296", "mobj/hei/#h5302862438cdb288", "", 0.1f, 0.0f, 0.02f}, // miki_3
    {"polySurface984_q00304", "mobj/hei/#h5302892438cdb7a1", "", 0.1f, 0.0f, 0.127f}, // miki_4
    {"polySurface977_q00309", "mobj/hei/#h5302862438cdb288", "", 0.1f, 0.0f, -0.09f}, // miki_5
    {"polySurface984_q00320", "mobj/hei/#h5302892438cdb7a1", "", 0.1072f, 0.0f, 0.139f}, // miki_6
    {"polySurface977_q00326", "mobj/hei/#h5302892438cdb7a1", "", 0.1072f, 0.0f, 0.053f}, // miki_7
    {}};
#endif
#ifdef REMAKE_ROOM_CLAIMS
static const char* const kClaimHei02[] = {
    "#h177e479b0a47c5be", "#h0654769b009b0c5b", "#h177e459b0a47c258", "#h0654789b009b0fc1", "#h0654779b009b0e0e", "#h102f929b0686832f",
    "#h0654799b009b1174", "#h06547c9b009b168d", "#h102f939b068684e2", "#h06547b9b009b14da", "#h177e469b0a47c40b", "#h102f8d9b06867ab0",
    "#hbc94cbc6f314ce91", "#hbc94c8c6f314c978", "#ha268c4c6e43462ec", "#hbc94cec6f314d3aa", "#ha268c7c6e4346805", "#hbc94ccc6f314d044",
    "#hbc94cdc6f314d1f7", "#h102f8e9b06867c63", "#h102f949b06868695",
    nullptr};
#endif
static const char* const kKeepHei04[] = {
    "kusa_3", "kusa_4", "kusa_6", "kusa_7",
    nullptr};
#ifdef REMAKE_ROOM_CLAIMS
static const Swap kSwapHei04[] = {
    {"kusa_1", "mobj/hei/#h08ff6ae928f7d6e0", "", 0.1436f, -178.1f, 0.07f}, // kusa_1
    {"kusa_10", "mobj/hei/#h08ff6be928f7d893", "", 0.1436f, -178.1f, 0.295f}, // kusa_10
    {"kusa_11", "mobj/hei/#h08ff6ce928f7da46", "", 0.1436f, -178.1f, 0.133f}, // kusa_11
    {"kusa_12", "mobj/hei/#h08ff6be928f7d893", "", 0.1436f, -178.1f, -0.02f}, // kusa_12
    {"kusa_2", "mobj/hei/#h08ff6be928f7d893", "", 0.1436f, 0.0f, 0.813f}, // kusa_2
    {"kusa_5", "mobj/hei/#h08ff6be928f7d893", "", 0.1436f, 0.0f, 0.104f}, // kusa_5
    {"kusa_9", "mobj/hei/#h08ff6ce928f7da46", "", 0.1576f, 0.0f, 0.417f}, // kusa_9
    {"polySurface984_q00127", "mobj/hei/#h5302892438cdb7a1", "", 0.1f, 0.0f, 0.049f}, // miki_1
    {"polySurface984_q00135", "mobj/hei/#h5302892438cdb7a1", "", 0.1f, 0.0f, 0.049f}, // miki_2
    {"polySurface984_q00143", "mobj/hei/#h5302892438cdb7a1", "", 0.1f, 0.0f, 0.034f}, // miki_3
    {}};
#endif
#ifdef REMAKE_ROOM_CLAIMS
static const char* const kClaimHei04[] = {
    "#h0654799b009b1174", "#h102f8e9b06867c63", "#h177e469b0a47c40b", "#h102f8d9b06867ab0", "#h102f929b0686832f", "#h102f949b06868695",
    "#h177e479b0a47c5be", "#hbc94cbc6f314ce91", "#hbc94c8c6f314c978", "#hbc94c9c6f314cb2b", "#h177e459b0a47c258",
    nullptr};
#endif
static const char* const kKeepHei06[] = {
    "kusa_12", "kusa_13", "kusa_2", "kusa_6",
    nullptr};
#ifdef REMAKE_ROOM_CLAIMS
static const Swap kSwapHei06[] = {
    {"kusa_3", "mobj/hei/#h08ff6ce928f7da46", "", 0.1436f, -178.1f, 0.411f}, // kusa_3
    {"kusa_4", "mobj/hei/#h08ff6ce928f7da46", "", 0.1436f, 0.0f, 0.411f}, // kusa_4
    {"kusa_5", "mobj/hei/#h08ff6ce928f7da46", "", 0.1539f, 0.0f, 0.643f}, // kusa_5
    {"kusa_8", "mobj/hei/#h08ff6ce928f7da46", "", 0.1436f, -178.1f, -0.029f}, // kusa_8
    {"polySurface984_q00211", "mobj/hei/#h5302862438cdb288", "", 0.1f, 0.0f, 0.028f}, // miki__1
    {"polySurface977_q00217", "mobj/hei/#h5302892438cdb7a1", "", 0.1f, 0.0f, -0.047f}, // miki__2
    {"polySurface977_q00224", "mobj/hei/#h5302892438cdb7a1", "", 0.1078f, 0.0f, -0.019f}, // miki__3
    {"polySurface984_q00235", "mobj/hei/#h5302892438cdb7a1", "", 0.1f, 0.0f, -0.028f}, // miki__4
    {}};
#endif
#ifdef REMAKE_ROOM_CLAIMS
static const char* const kClaimHei06[] = {
    "#h177e479b0a47c5be", "#h177e469b0a47c40b", "#h177e499b0a47c924", "#h177e4b9b0a47cc8a", "#ha268c4c6e43462ec", "#hbc94cbc6f314ce91",
    "#hbc94c8c6f314c978", "#hbc94c9c6f314cb2b", "#h177e4a9b0a47cad7",
    nullptr};
#endif
// hei_07: the fortress quiz room: the lights (dennshoku, dennshoku_2) and the wrong-answer state (hei_07_2, 1000
// below) stay the GameCube's; the remake room shows only while the game draws its normal state (hei_07). Guess: the
// remake's DSNIllumination/DSNLight records are the GameCube lights (claimed). Gap: the paper flip captures hei_07
// offscreen, which draws nothing while the remake stands in for it.
static const char* const kKeepHei07[] = {
    "dennshoku", "dennshoku_2", "hei_07_2",
    nullptr};
#ifdef REMAKE_ROOM_CLAIMS
static const char* const kClaimHei07[] = {
    "#hd4dfd03eba38e024", "#hd4dfd33eba38e53d", "#hd4dfd23eba38e38a", "#hd4dfcd3eba38db0b",
    "#hd4dfcc3eba38d958", "#hd4dfcf3eba38de71", "#h5a38f41b935bb604", "#h5a38f71b935bbb1d",
    nullptr};
#endif
#ifdef REMAKE_ROOM_HIDE
static const HideLink kLinkHei07[] = {{"hei_07", "Export"}, {}};
#endif
// hei_08: the water is the remake's WaterWaterWayA (item 10); the GameCube's flowing mizu is left out.
#ifdef REMAKE_ROOM_CLAIMS
static const Swap kSwapHei13[] = {
    {"polySurface984_q00169", "mobj/hei/#h5302892438cdb7a1", "", 0.1f, 0.0f, 0.081f}, // miki_
    {}};
#endif
#ifdef REMAKE_ROOM_CLAIMS
static const char* const kClaimHei13[] = {
    "#hbc94cbc6f314ce91",
    nullptr};
#endif
#else
    {"hei_00", "hei_00", 9.9f, -306.0f, 74.0f, 0.0f, 0.0f, kKeepHei00,
     REMAKE_R1_SWAPS(kSwapHei00, kSwapNowHei00) REMAKE_R1_HIDE(nullptr, nullptr) REMAKE_R1_CLAIMS(kClaimHei00)},
    {"hei_01", "hei_01", 9.879f, -547.01f, 0.13f, -11.31f, 0.0f, kKeepHei01,
     REMAKE_R1_SWAPS(kSwapHei01, nullptr) REMAKE_R1_HIDE(nullptr, nullptr) REMAKE_R1_CLAIMS(kClaimHei01)},
    {"hei_02", "hei_02", 9.987f, -748.24f, 49.97f, 1.49f, 0.0f, kKeepHei02,
     REMAKE_R1_SWAPS(kSwapHei02, nullptr) REMAKE_R1_HIDE(nullptr, nullptr) REMAKE_R1_CLAIMS(kClaimHei02)},
    {"hei_03", "hei_03", 10.04f, -130.53f, 0.0f, -0.4f, 0.0f, nullptr, nullptr},
    {"hei_04", "hei_04", 9.902f, -424.97f, 0.49f, 0.3f, 0.0f, kKeepHei04,
     REMAKE_R1_SWAPS(kSwapHei04, nullptr) REMAKE_R1_HIDE(nullptr, nullptr) REMAKE_R1_CLAIMS(kClaimHei04)},
    {"hei_05", "hei_05", 10.104f, -131.66f, -0.0f, 2.41f, 0.0f, nullptr, nullptr},
    {"hei_06", "hei_06", 9.92f, -414.04f, 0.4f, -2.33f, 0.0f, kKeepHei06,
     REMAKE_R1_SWAPS(kSwapHei06, nullptr) REMAKE_R1_HIDE(nullptr, nullptr) REMAKE_R1_CLAIMS(kClaimHei06)},
    {"hei_07", "hei_07", 10.049f, -140.55f, 0.05f, -0.18f, 0.0f, kKeepHei07,
     nullptr REMAKE_R1_HIDE(nullptr, kLinkHei07) REMAKE_R1_CLAIMS(kClaimHei07)},
    {"hei_08", "hei_08", 10.055f, 200.42f, -15.0f, 1.58f, 0.0f, nullptr, nullptr},
    {"hei_09", "hei_09", 10.005f, 448.73f, -15.0f, 0.27f, 0.0f, nullptr, nullptr},
    {"hei_10", "hei_10", 9.876f, -1.12f, -15.0f, -0.05f, 0.0f, nullptr, nullptr},
    {"hei_11", "hei_11", 10.018f, -449.58f, -15.0f, -0.02f, 0.0f, nullptr, nullptr},
    {"hei_12", "hei_12", 9.992f, -200.06f, -15.0f, 0.85f, 0.0f, nullptr, nullptr},
    {"hei_13", "hei_13", 9.966f, -548.95f, 0.81f, -3.35f, 0.0f, nullptr,
     REMAKE_R1_SWAPS(kSwapHei13, nullptr) REMAKE_R1_HIDE(nullptr, nullptr) REMAKE_R1_CLAIMS(kClaimHei13)},
#endif
