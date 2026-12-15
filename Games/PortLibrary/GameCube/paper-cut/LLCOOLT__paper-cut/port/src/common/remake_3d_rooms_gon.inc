/* Remake maps: Hooktail Castle (gon), remake_3d_rooms.inc's format (R1).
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
// gon_01, gon_09: the Plane Mode panels (hikou, hikou1: evt_map_entry_airport_harbor's groups, gon_01.c/gon_09.c) stay
// the GameCube's: the remake places its panel (Mobj_PlacePlane) from its own scripts, so its room has nothing there,
// and the panel glows from the GameCube group while Mario stands on it.
static const char* const kKeepGon01[] = {
    "door01", "door02", "hikou", "hikou1",
    nullptr};
#ifdef REMAKE_ROOM_CLAIMS
static const char* const kClaimGon01[] = {
    "#hdd70d9be7ae19cfd",
    nullptr};
#endif
// gon_02: the double doors (door01/door02) stay the GameCube's: the remake's DoorGonCastleA is both leaves in one
// model.
static const char* const kKeepGon02[] = {
    "door01", "door02",
    nullptr};
#ifdef REMAKE_ROOM_CLAIMS
static const Swap kSwapGon02[] = {
    {"door03", "mobj/gon/#h8e3bad80f6ad85fc", "", 0.1f, -90.0f, -0.166f}, // door03
    {}};
#endif
#ifdef REMAKE_ROOM_CLAIMS
static const char* const kClaimGon02[] = {
    "#h7a368c8f11df66a7", "#h8e3bb080f6ad8b15",
    nullptr};
#endif
// gon_03: s_heya (the floor the flip panel photographs from above) is not kept: the panel's picture of the floor is
// a gap while the remake room stands in.
#ifdef REMAKE_ROOM_CLAIMS
static const Swap kSwapGon03[] = {
    {"door01", "mobj/gon/#h8e3bad80f6ad85fc", "", 0.1f, -90.0f, 0.0f}, // door01
    {"door02", "mobj/gon/#h8e3bad80f6ad85fc", "", 0.1f, -90.0f, 0.0f}, // door02
    {}};
#endif
#ifdef REMAKE_ROOM_CLAIMS
static const char* const kClaimGon03[] = {
    "#h7a368c8f11df66a7", "#h7a368b8f11df64f4",
    nullptr};
#endif
// gon_04: the stairs (neta_01/neta_02) and the two paper bridges (tuuro_01/tuuro_02) are the remake's
// Evt1/Evt2/Evt3 bones, shown while the game draws the GameCube part; their paper flip/unfold captures draw nothing
// (gap).
static const char* const kKeepGon04[] = {
    "fuyu_box01", "fuyu_box02",
    nullptr};
#ifdef REMAKE_ROOM_CLAIMS
static const Swap kSwapGon04[] = {
    {"door01", "mobj/gon/#h8e3bad80f6ad85fc", "", 0.1f, -90.0f, -0.027f}, // door01
    {"door02", "mobj/gon/#h8e3bad80f6ad85fc", "", 0.1f, -90.0f, 0.0f}, // door02
    {"door03", "mobj/gon/#h8e3bad80f6ad85fc", "", 0.1f, -90.0f, -0.022f}, // door03
    {"door04", "mobj/gon/#h8e3bad80f6ad85fc", "", 0.1f, -90.0f, -0.0f}, // door04
    {}};
#endif
#ifdef REMAKE_ROOM_CLAIMS
static const char* const kClaimGon04[] = {
    "#h37b78b81bc60d9e0", "#h426c4481c3054c3b", "#h37b78e81bc60def9",
    "#h426c4581c3054dee",
    nullptr};
#endif
#ifdef REMAKE_ROOM_HIDE
static const HideLink kLinkGon04[] = {{"neta_01", "#h6b15dc2561f0d4dd"}, {"neta_02", "#h19e2a18c75fb6758"}, {"tuuro_02", "#hd6193e54ec8031d1"}, {"tuuro_01", "#h52fe3eb54a9ac2de"}, {}};
#endif
// gon_05: the stairwell tower; the double doors (door04_1/door04_2) stay the GameCube's.
static const char* const kKeepGon05[] = {
    "door04_1", "door04_2",
    nullptr};
#ifdef REMAKE_ROOM_CLAIMS
static const Swap kSwapGon05[] = {
    {"door01", "mobj/gon/#h8e3bad80f6ad85fc", "", 0.1f, -90.0f, 0.193f}, // door_01
    {"door02", "mobj/gon/#h8e3bad80f6ad85fc", "", 0.1f, -90.0f, 0.082f}, // door_02
    {"door03", "mobj/gon/#h8e3bad80f6ad85fc", "", 0.1f, -90.0f, -0.023f}, // door_03
    {"door05", "mobj/gon/#h8e3bad80f6ad85fc", "", 0.1f, -90.0f, 0.193f}, // door_05
    {}};
#endif
#ifdef REMAKE_ROOM_CLAIMS
static const char* const kClaimGon05[] = {
    "#h37b78b81bc60d9e0", "#h426c4481c3054c3b", "#h37b78d81bc60dd46",
    "#h37b78e81bc60def9", "#h8e3bb080f6ad8b15",
    nullptr};
#endif
static const char* const kKeepGon06[] = {
    "ori02",
    nullptr};
#ifdef REMAKE_ROOM_CLAIMS
static const Swap kSwapGon06[] = {
    {"door01", "mobj/gon/#h8e3bad80f6ad85fc", "", 0.1f, -90.0f, 0.0f}, // door01
    {"door02", "mobj/gon/#h8e3bae80f6ad87af", "", 0.1f, -90.0f, 0.0f}, // door02
    {}};
#endif
#ifdef REMAKE_ROOM_CLAIMS
static const char* const kClaimGon06[] = {
    "#h7a368b8f11df64f4", "#h8e3bae80f6ad87af",
    nullptr};
#endif
// gon_07: the Black Key trap's spikes (gon_07_S's group "to": to/toge, toge13, toge_02, raised and dropped by the
// map animations a_to_shita / a_to_ue, gon_07.c:150-200) are kept: skipped, the trap was invisible. The remake's
// placed spike records follow them (remake_3d.cpp's follow: their leaves).
static const char* const kKeepGon07[] = {"to", nullptr};
// gon_07: the bombable wall: the remake's Before/After states follow S_ana_before/S_ana_after; the remake's own
// paper piece is hidden.
#ifdef REMAKE_ROOM_CLAIMS
static const Swap kSwapGon07[] = {
    {"door01", "mobj/gon/#h8e3bae80f6ad87af", "", 0.1f, -90.0f, 0.0f}, // door01
    {}};
#endif
#ifdef REMAKE_ROOM_CLAIMS
static const char* const kClaimGon07[] = {
    "#h8e3bae80f6ad87af",
    nullptr};
#endif
#ifdef REMAKE_ROOM_HIDE
static const char* const kHideGon07[] = {
    "#h6c8345c165fe4851",
    nullptr};
static const HideLink kLinkGon07[] = {{"S_ana_before", "#h9f508e8720b2689b"}, {"S_ana_after", "#h198ead69744ac09a"}, {}};
#endif
static const char* const kKeepGon08[] = {
    "fuyu_boxS",
    nullptr};
#ifdef REMAKE_ROOM_CLAIMS
static const Swap kSwapGon08[] = {
    {"door01", "mobj/gon/#h8e3bad80f6ad85fc", "", 0.1f, -90.0f, 0.013f}, // door__01
    {"door02", "mobj/gon/#h8e3bad80f6ad85fc", "", 0.1f, -90.0f, -0.078f}, // door__02
    {"door05", "mobj/gon/#h8e3bad80f6ad85fc", "", 0.1f, 90.0f, -0.078f}, // door__03
    {}};
#endif
#ifdef REMAKE_ROOM_CLAIMS
static const char* const kClaimGon08[] = {
    "#h426c4481c3054c3b", "#h37b78b81bc60d9e0", "#h426c4581c3054dee",
    nullptr};
#endif
static const char* const kKeepGon09[] = {
    "fuyu_boxS", "hikou",
    nullptr};
#ifdef REMAKE_ROOM_CLAIMS
static const Swap kSwapGon09[] = {
    {"door01", "mobj/gon/#h8e3bad80f6ad85fc", "", 0.1f, -90.0f, -0.119f}, // door_01
    {"door02", "mobj/gon/#h8e3bad80f6ad85fc", "", 0.1f, -90.0f, -0.074f}, // door_02
    {}};
#endif
#ifdef REMAKE_ROOM_CLAIMS
static const char* const kClaimGon09[] = {
    "#h37b78b81bc60d9e0", "#h37b78e81bc60def9",
    nullptr};
#endif
static const char* const kKeepGon10[] = {
    "door01", "door02", "door03", "door04", "en",
    nullptr};
#ifdef REMAKE_ROOM_CLAIMS
static const char* const kClaimGon10[] = {
    "#h8e3bb080f6ad8b15", "#h8e3bab80f6ad8296",
    nullptr};
#endif
// gon_11: Hooktail's room. Guess: the remake's dark sky is another story state and is hidden; the
// big door (door10) and the doors the scripts turn stay the GameCube's.
static const char* const kKeepGon11[] = {
    "door10", "kesu",
    nullptr};
#ifdef REMAKE_ROOM_CLAIMS
static const char* const kClaimGon11[] = {
    "#h8e3bac80f6ad8449",
    nullptr};
#endif
#ifdef REMAKE_ROOM_HIDE
static const char* const kHideGon11[] = {
    "#h6f72e69ec7c5f453",
    nullptr};
#endif
#ifdef REMAKE_ROOM_CLAIMS
static const Swap kSwapGon12[] = {
    {"door03", "mobj/gon/#h8e3bad80f6ad85fc", "", 0.1f, -90.0f, 0.0f}, // door03
    {}};
#endif
#ifdef REMAKE_ROOM_CLAIMS
static const char* const kClaimGon12[] = {
    "#h7a368c8f11df66a7",
    nullptr};
#endif
#else
    {"gon_00", "gon_00", 10.076f, -163.34f, 0.0f, 1.09f, 0.0f, nullptr, nullptr},
    {"gon_01", "gon_01", 9.98f, -320.09f, 0.0f, -0.91f, 0.0f, kKeepGon01,
     nullptr REMAKE_R1_HIDE(nullptr, nullptr) REMAKE_R1_CLAIMS(kClaimGon01)},
    {"gon_02", "gon_02", 10.108f, -553.73f, -1.66f, -6.07f, 0.0f, kKeepGon02,
     REMAKE_R1_SWAPS(kSwapGon02, nullptr) REMAKE_R1_HIDE(nullptr, nullptr) REMAKE_R1_CLAIMS(kClaimGon02)},
    {"gon_03", "gon_03", 9.905f, -347.77f, 0.0f, 0.3f, 0.0f, nullptr,
     REMAKE_R1_SWAPS(kSwapGon03, nullptr) REMAKE_R1_HIDE(nullptr, nullptr) REMAKE_R1_CLAIMS(kClaimGon03)},
    {"gon_04", "gon_04", 10.003f, -550.77f, -0.27f, -7.81f, 0.0f, kKeepGon04,
     REMAKE_R1_SWAPS(kSwapGon04, nullptr) REMAKE_R1_HIDE(nullptr, kLinkGon04) REMAKE_R1_CLAIMS(kClaimGon04)},
    {"gon_05", "gon_05", 9.985f, -200.17f, 1.93f, 0.63f, 0.0f, kKeepGon05,
     REMAKE_R1_SWAPS(kSwapGon05, nullptr) REMAKE_R1_HIDE(nullptr, nullptr) REMAKE_R1_CLAIMS(kClaimGon05)},
    {"gon_06", "gon_06", 10.049f, -556.16f, -0.0f, -2.93f, 0.0f, kKeepGon06,
     REMAKE_R1_SWAPS(kSwapGon06, nullptr) REMAKE_R1_HIDE(nullptr, nullptr) REMAKE_R1_CLAIMS(kClaimGon06)},
    {"gon_07", "gon_07", 9.982f, -349.58f, 0.0f, -3.78f, 0.0f, kKeepGon07,
     REMAKE_R1_SWAPS(kSwapGon07, nullptr) REMAKE_R1_HIDE(kHideGon07, kLinkGon07) REMAKE_R1_CLAIMS(kClaimGon07)},
    {"gon_08", "gon_08", 9.987f, 197.94f, 0.13f, -9.88f, 0.0f, kKeepGon08,
     REMAKE_R1_SWAPS(kSwapGon08, nullptr) REMAKE_R1_HIDE(nullptr, nullptr) REMAKE_R1_CLAIMS(kClaimGon08)},
    {"gon_09", "gon_09", 10.079f, -556.2f, -0.98f, -3.64f, 0.0f, kKeepGon09,
     REMAKE_R1_SWAPS(kSwapGon09, nullptr) REMAKE_R1_HIDE(nullptr, nullptr) REMAKE_R1_CLAIMS(kClaimGon09)},
    {"gon_10", "gon_10", 10.0f, 1170.23f, 0.0f, -0.21f, 0.0f, kKeepGon10,
     nullptr REMAKE_R1_HIDE(nullptr, nullptr) REMAKE_R1_CLAIMS(kClaimGon10)},
    {"gon_11", "gon_11", 10.085f, -525.74f, 8.69f, 1.58f, 0.0f, kKeepGon11,
     nullptr REMAKE_R1_HIDE(kHideGon11, nullptr) REMAKE_R1_CLAIMS(kClaimGon11)},
    {"gon_12", "gon_12", 10.048f, 148.42f, -0.0f, -0.02f, 0.0f, nullptr,
     REMAKE_R1_SWAPS(kSwapGon12, nullptr) REMAKE_R1_HIDE(nullptr, nullptr) REMAKE_R1_CLAIMS(kClaimGon12)},
    {"gon_13", "gon_13", 9.916f, -150.25f, 0.0f, -9.87f, 0.0f, nullptr, nullptr},
#endif
