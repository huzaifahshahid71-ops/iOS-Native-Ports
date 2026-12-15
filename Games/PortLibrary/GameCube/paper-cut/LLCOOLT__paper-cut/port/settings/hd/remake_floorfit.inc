/* Remake maps: the drawn floor moved to the GameCube's floor, one bone at a time (remake_3d.cpp's moveSetup, after
 * kBoneMove; same rows: {GameCube map, remake bone, dy in GameCube units}; the bone's subtree moves with it). What is
 * drawn only: the remake's collision is built from the rest pose before these moves, and the GameCube's collision is
 * never touched. Our own measured fit (no remake data): the room's drawn bfres floor per bone, placed by its row and
 * kBoneMove, against the GameCube's walkable hit floor at 6-unit samples; a row where one bone sits off by one
 * amount (|median| > 1, >= 60% of its samples within 1 of it, a floor-like bone or >= 2% of the room's floor).
 * A move of 9 or more is in only once checked from the remake's side too (that bone's own floor samples against the
 * nearest GameCube floor: none at its height, nearly all at the one offset). Left out by that check: a las_08 bone
 * (GameCube floors both 3-8 under and 8-20 over it), a dou_08 bone (a non-walkable GameCube floor at its height,
 * the walkable deck 16 over); and bones with fewer than 50 samples. Bones at several heights (stairs or steps where
 * the GameCube has a ramp: las_02/las_06, las_08, tou_04, las_19, las_09, las_20 and dou_08's carpets, floors,
 * stairs and bridges) are not moved. $TTYD_REMAKE_FLOORFIT=0: none of these. */
const BoneMove kFloorFit[] = {
    // las_19: 33% of the floor off by more than 2 -> 20%
    {"las_19", "#h3c849dcb1bbcfcdc", -4.3f},
    {"las_19", "#ha1e04edc1efa45b5", -4.2f},
    {"las_19", "#h822b93e5fb1ec8e5", 1.2f},
    // dou_08: 91% -> 19%
    {"dou_08", "#he8e7c7dd0fbee89d", -3.0f},
    {"dou_08", "#he8e7c4dd0fbee384", 7.0f},
    {"dou_08", "#h7db80dbab5fddb26", 4.9f},
    // las_09 (after kBoneMove's rows): 30% -> 25%
    {"las_09", "#h7fb148a1c07e2914", 1.8f},
    {"las_09", "#h7fb14ba1c07e2e2d", 1.8f},
    {"las_09", "#h7fb14aa1c07e2c7a", 1.8f},
    {"las_09", "#h7fa738a1c075b95f", -8.2f},
    {"las_09", "#h7faabba1c078cdcf", -2.2f},
    // las_20: 72% -> 41%
    {"las_20", "#h0c54905a3f12985e", 3.6f},
    {"las_20", "#h0c548e5a3f1294f8", 3.6f},
    // dou_02: 46% -> 15%
    {"dou_02", "#ha49b1f09adad8b92", 5.0f},
    {"dou_02", "#h01512693569caaff", 4.4f},
    {"dou_02", "#h400461a3ca59eb2f", 5.0f},
    // las_04: 44% -> 3% (the drawn floor and the .csb agree with each other, both off the GameCube's; checked from
    // the remake's side too: no GameCube floor at the moved bone's height, all of it 10 below). The stair bone (-10 on
    // two thirds, -3..-8 on the rest: its rise differs) is not moved
    {"las_04", "#he8e7c4dd0fbee384", -10.0f},
    {"las_04", "#hdda1d634cce20e4a", -9.2f},
    {"las_04", "#hdda1d534cce20c97", -9.2f},
    // jin_04: 32% -> 3% (Step: 91% of its samples 5 over the GameCube's floor, none at its height)
    {"jin_04", "Step", -5.0f},
    // las_22: 59% -> 23%; each checked from its side: the first floor bone 14.3 under the GameCube's floor on 3450 of
    // 3460 samples, the next 10 over on all, the third 10 over on 85%, the fourth 9.3 under on 75% (the rest by the steps)
    {"las_22", "#h0c54905a3f12985e", 14.2f},
    {"las_22", "#h0c54915a3f129a11", -10.0f},
    {"las_22", "#h0c548f5a3f1296ab", -10.0f},
    {"las_22", "Floor1", 9.2f},
    // muj_00 (after its row's ty 35.0): the bridge bone's planks 10 over the GameCube's bridge floor on every sample
    {"muj_00", "#h7db80cbab5fdd973", -10.0f},
    {"muj_00", "#h7db80dbab5fddb26", -9.4f},
    {"muj_00", "#h7db80ebab5fddcd9", -9.6f},
    {"muj_00", "#h7db80fbab5fdde8c", -9.9f},
    {"muj_00", "#h7db810bab5fde03f", -9.5f},
    {"muj_00", "#h7db811bab5fde1f2", -9.9f},
    {"muj_00", "#h7db812bab5fde3a5", -9.9f},
    {"muj_00", "#h7db813bab5fde558", -9.6f},
    {"muj_00", "#h7db814bab5fde70b", -9.9f},
    {"muj_00", "#h9d96e4433e582cd9", -9.9f},
    {"muj_00", "#h9d96e3433e582b26", -9.6f},
    {"muj_00", "#h9d96e2433e582973", -9.4f},
    {"muj_00", "#h9d96e1433e5827c0", -9.4f},
    {"muj_00", "#h9d96e8433e5833a5", -9.7f},
    {"muj_00", "#h9d96e7433e5831f2", -9.9f},
    {"muj_00", "#h9d96e6433e58303f", -10.0f},
    {"muj_00", "#h9d96e5433e582e8c", -9.9f},
    {"muj_00", "#h9d96ec433e583a71", -9.9f},
    // aji_19: the ground and its circle and dot decals 4 to 5 under the GameCube's floor (none at their height);
    // the floor's other half and its caution marks are at several heights and stay
    {"aji_19", "#h7fb148a1c07e2914", 4.0f},
    {"aji_19", "#h5a802160c0e7e438", 4.4f},
    {"aji_19", "#h0321c473603fe473", 4.9f},
    // hom_00: the floor bone 10 under on 90% (29% -> 19%)
    {"hom_00", "#h00f57378a5d690b6", 10.0f},
    // dou_00: Cover 3.8 under on 70% (48% -> 19%)
    {"dou_00", "Cover", 3.8f},
    // dou_07 (24% -> 18%)
    {"dou_07", "Floor", 1.3f},
    {"dou_07", "Bridge", 2.6f},
    {"dou_07", "#h9b0c180237f7fb88", 1.7f},
    // gor_04 (after its row's ty 3.5 -> 0: three ground bones, 61% of the floor, were 3.2-4.2 over): the stone by the
    // track and the last ground bone were right at 3.5 and keep it (58% -> 13%)
    {"gor_04", "#ha71a06f6a8911d4a", 3.3f},
    {"gor_04", "#he8e772dd0fbe582e", 3.9f},
    // moo_02 (after ty 1.2 -> 0): the ground bone 2.6 under (11% -> 9%)
    {"moo_02", "#h5a7fd460c0e76161", 2.6f},
    // moo_01: the ground bone 3.4 over on 92% (two others at several heights: not moved)
    {"moo_01", "#h8664deb684fd4e7c", -3.4f},
    // aji_13 (22% -> 16%)
    {"aji_13", "#hcaf14e9cf086e1ef", 1.6f},
    {"aji_13", "#h4eacedc3896cc847", 1.4f},
    {"aji_13", "#h4eaceec3896cc9fa", 1.7f},
    {"aji_13", "Dot", 3.5f},
    // nok_01: the ground bone 2.4 under on 96% (21% -> 11%)
    {"nok_01", "#hf2e91c26c96139e7", 2.4f},
    {nullptr, nullptr, 0.0f},
};
