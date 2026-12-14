/* Remake maps: Twilight Town (usu), remake_3d_rooms.inc's format. Fitted offline (the GameCube
 * room's drawn surfaces against the remake's, a voxel match); keep lists from the rooms' evt_mapobj_* and
 * hit_bind calls, the tables that name map objects, and the GameCube objects the remake's room lacks.
 * Guesses are marked. */
#if REMAKE_PASS == 1
static const char* const kKeepUsu00[] = {
    "S__ie2_door", "S_gochisou", "S_ie1_door", "S_ie3_door", "bero", "ie1_kai1", "ie1_kai2", "ie2_kai1", "ie2_kai2",
    "ie2_kai3", "ie2_kai4", "ie3_kai1", "ie3_kai2", "ki1", "ki2", "ki3", "ki4", "ki5", "S_ie1", "S_ie2", "S_ie3",
    "S_kusa_01", "S_kusa_02", "S_kusa_03", "S_kusa_04", "S_kusa_05", "S_kusa_06", "S_kusa_07", "S_kusa_08",
    "S_kusa_09", "S_kusa_010", "S_kusa_011", "S_kusa_012", "S_kusa_013", "S_kusa_014", "S_kusa_015", "S_kusa_016",
    "S_kusa_017", "S_kusa_018", "S_kusa_019", "S_kusa_020", "S_usu00_ki01", "S_usu00_ki02", "S_usu00_ki03", nullptr
};
static const char* const kClaimUsu00[] = {
    "#ha97b0d25609be221", "#ha97b0a25609bdd08", "#ha97b0b25609bdebb", "#ha97b1025609be73a", "#ha97b1125609be8ed", "#h0ccb6e0b4d65eeb7",
    "#h0e75e7a98ce5ade5", "#h0e75e4a98ce5a8cc", "#h0e75e5a98ce5aa7f", "#h0e75e2a98ce5a566", "#h880774635f9c8111", "#h8cab3952e7e257fa",
    "#h2adb843f6bdd1165", "#h472f4e843e047960", "#h2fcb889992fbf408", "#h2fcb8b9992fbf921", "#h2fcb8a9992fbf76e",
    "#h5b794d1b06c9b2ec", "#h5b79501b06c9b805", "#hb5d8ff825fffdcf1", "#hd5b4d7388da2541c", "#hd5b4da388da25935", "#h948c56eb7a6d26b6",
    "#h948c55eb7a6d2503", "#h948c54eb7a6d2350", "#h948c5beb7a6d2f35", "#h948c5aeb7a6d2d82", "#h948c59eb7a6d2bcf", "#h8d3d41eb76ab4107", "#h8d3d42eb76ab42ba",
    "#h1191d849538bf908", "#h7e89bf9f213db09c", "#h04c424c4d328af3d", "#h2f0d8615f1390a87", "#h71b6f9de5c131fa9",
    "#h71b6f6de5c131a90", "#hd5881cde03890d62", "#hcdeeeb540f5e2c38", "#h71b6f7de5c131c43",
    "#hcdeeee540f5e3151", "#h6701e0de556e0a2e", "#hd5881dde03890f15", "#h2c9aa7aa7c4bd8bc", "#h2c9aaaaa7c4bddd5",
    "#h2c9aa9aa7c4bdc22", "#h2c9aa4aa7c4bd3a3", "#h2c9aa3aa7c4bd1f0", "#h2c9aa6aa7c4bd709", "#h2c9aa5aa7c4bd556", "#h2c9ab0aa7c4be807",
    "#h2c9aafaa7c4be654", "#h16a372b134e0f5e4", "#h16a374b134e0f94a", "#h16a375b134e0fafd", "#h16a36eb134e0ef18", "#h16a370b134e0f27e",
    "#h16a371b134e0f431", "#h16a36ab134e0e84c", "#h16a36bb134e0e9ff", "#h16ade4b134ea0c1f", "#hd5881bde03890baf",
    "#h08acf00bd8074be9", nullptr
};
static const char* const kKeepUsu01[] = {
    "S_mon01", "S_mon02", "S_monato", "S_usu01_ie1_door", "S_usu01_ie1_kai1", "S_usu01_ie1_kai2",
    "S_usu01_ie2_door1", "S_usu01_ie2_door3", "S_usu01_ie2_kai1", "S_usu01_ie2_kai2", "S_usu01_ie2_mkabe",
    "S_usu01_ie2_naka2", "S_usu01_ie3", "S_usu01_ie3_door", "S_usu01_ie3_kai1", "S_usu01_ie3_kai2", "ki1", "ki2",
    "ki3", "ki4", "ki5", "mi02_S_items", "S_usu01_ie1", "S_usu01_ie2", "S_usu01_ki01", "S_usu01_ki02",
    "S_usu01_ki03", "S_usu01_ki05", "omisekabe", nullptr
};
static const char* const kClaimUsu01[] = {
    "#h5c6e8a4b88f3f8da", "#h6d999987a90b32c4", "#hf5722e9c06de70e8", "#h0d0f421299e4432b", "#h6701e0de556e0a2e",
    "#h6701dfde556e087b", "#hd5881bde03890baf", "#h450c4f05237b2165", "#h39d42633eed19904", "#hea5dd254cf33ab03",
    "#h71b6f9de5c131fa9", "#h2787ebab3911e788", "#h03c14ea9864171ea", "#h450c4c05237b1c4c", "#h472f51843e047e79",
    "#h71b6f6de5c131a90", "#h402640ac97328288", "#h03c14da986417037", "#hd5881cde03890d62", "#ha97b0d25609be221",
    "#ha97b0a25609bdd08", "#ha97b0b25609bdebb", "#ha97b1025609be73a", "#ha97b1125609be8ed", "#h2787edab3911eaee", "#h2787ecab3911e93b",
    "#h948c56eb7a6d26b6", "#h8d3d41eb76ab4107", "#h32921824cc1cbad7", nullptr
};
#else
    {"usu_00", "usu_00", 9.93f, -246.0f, 0.0f, 128.0f, 0.0f, kKeepUsu00, nullptr, nullptr, nullptr, kClaimUsu00},  // houses, trees and bushes: GameCube
    {"usu_01", "usu_01", 9.95f, -442.0f, 0.0f, 2.0f, 0.0f, kKeepUsu01, nullptr, nullptr, nullptr, kClaimUsu01},  // houses, trees and bushes: GameCube; guess: turned 0 over 180 (cover 0.58 vs 0.43)
#endif
