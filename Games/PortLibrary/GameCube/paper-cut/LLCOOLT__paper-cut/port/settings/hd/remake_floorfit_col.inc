/* Remake maps: more drawn-floor fits, one bone at a time, read after remake_floorfit.inc (kFloorFit) and taken the same
 * way by moveSetup (same rows: {GameCube map, remake bone, dy in GameCube units}; the bone's subtree moves with it).
 * Drawn only: the GameCube's collision is never touched (players keep it; the remake look sits on it). From the
 * a drawn-floor pass of the collision, by kFloorFit's rule: the room's drawn bfres floor per bone, placed by
 * its row, kBoneMove and kFloorFit, against the GameCube's walkable hit floor at 6-unit samples (floorbones.py); a
 * bone that sits off by one amount (|median| > 1, >= 60% of its samples within 1 of it, >= 50 samples). Left out:
 * moves of 9 or more (not checked from the remake's side), bones kFloorBend already bends or fits by plates (in
 * aji_19, las_01, las_02/las_06, moo_00, gra_06 and dou_08), bones kFloorFit's header leaves out as at several
 * heights (in moo_01), doors (in mri_15) and grass scatter. The room's share of its floor off by more than 2,
 * before -> after these rows, in the comments.
 * $TTYD_REMAKE_FLOORFIT=0: none of these either. */
const BoneMove kFloorFitCol[] = {
    // dou_04: the whole floor 3.6 over (95% -> 14%)
    {"dou_04", "Floor1", -3.6f},
    {"dou_04", "#h973ec59eaf405aa7", -3.6f},
    {"dou_04", "#h7f3ed47da9b64344", -3.6f},
    {"dou_04", "#h7f45c07da9bc3ff6", -3.6f},
    {"dou_04", "#hde1b249a4384c889", -3.1f},
    // dou_11, 99% of the floor, 4.0 over (100% -> 8%)
    {"dou_11", "#he8e7c7dd0fbee89d", -4.0f},
    // eki_05 (51% -> 5%)
    {"eki_05", "#h06fdb4592d31d254", -2.1f},
    {"eki_05", "#hb8a58dc50dbb77eb", -2.1f},
    {"eki_05", "#h7f0f3f7da98dd553", 5.3f},
    // gon_00's upper ground (4% -> 1%)
    {"gon_00", "#hb6521a164cdc14b9", -2.0f},
    {"gon_00", "#hb65217164cdc0fa0", -2.4f},
    // gon_02: Floor1, 86% of the floor, 1.7 under (within 2 already; now within 1)
    {"gon_02", "Floor1", 1.7f},
    {"gor_01", "#h3546409b4a009dd7", -1.9f},
    // gor_03: the road 5.0 under (24% -> 8%)
    {"gor_03", "Road", 5.0f},
    {"gor_04", "#h148a9a680f737c0f", -1.4f},
    // jon_03/04/05: the floor's top 5.0 over (9% -> 1%)
    {"jon_03", "Top", -5.0f},
    {"jon_04", "Top", -5.0f},
    {"jon_05", "Top", -5.0f},
    // las_01: the decorations beside the carpet (the carpet is fitted by plates)
    {"las_01", "#h5b4a528d7e99ffba", 2.5f},
    {"las_01", "#h08477cfbe54a1e84", 2.1f},
    // las_09: the floor bone 3.2 over on 95% of it (kFloorBend then bends what is left)
    {"las_09", "#h7faabca1c078cf82", -3.2f},
    // las_04: the stair bone 10.0 over on 70% of it (3% -> 1%). A move of 9 or more, checked from the remake's side
    // (11-19, Mario on the stairs at 159,20,-2): his feet sank into the step and now stand on it, and the top step
    // reads as a step below the landing. The other big ones were checked the same way and left out: las_08's
    // +9.3 (the balcony it carries opens gaps at its carpet's edge), las_20's -10.6 and dou_04's
    // +16.9 (no better at the spot; dou_04's drum top rises over its rim)
    {"las_04", "#h1db3814284c21721", -10.0f},
    {"las_21", "#h3c849bcb1bbcf976", -4.3f},
    {"moo_00", "#he8e7c3dd0fbee1d1", -3.4f},
    {"moo_00", "#he8e7c0dd0fbedcb8", -3.4f},
    {"moo_00", "#he8e7bfdd0fbedb05", -1.4f},
    {"moo_05", "#h8664ddb684fd4cc9", -1.4f},
    {"moo_05", "#h8664dbb684fd4963", -1.4f},
    // moo_07 (10% -> 7%)
    {"moo_07", "#h8664deb684fd4e7c", -2.8f},
    {"moo_07", "#h8664dfb684fd502f", -3.4f},
    {"moo_07", "#h8664dcb684fd4b16", -4.0f},
    {"moo_07", "#h8664e8b684fd5f7a", -4.0f},
    // mri_03: the blue and red boxes' tops (26% -> 2%)
    {"mri_03", "#h2d283aa38b4f7682", -2.5f},
    {"mri_03", "#hf1390835a0393681", -2.8f},
    // muj_05 (12% -> 1%)
    {"muj_05", "#h06f39f592d295a20", 3.0f},
    {"muj_05", "#h06f3a0592d295bd3", 3.0f},
    // tik_13: the crates' tops (13% -> 3%)
    {"tik_13", "#hc64019992b0976fc", -5.4f},
    {"tik_13", "#hc6401b992b097a62", -4.9f},
    // tou_05, 69% of the floor, 2.1 under (72% -> 3%)
    {"tou_05", "#he8e774dd0fbe5b94", 2.1f},
    // tou_06 (12% -> 5%)
    {"tou_06", "#hf717f9592fbccab3", -3.6f},
    {"tou_06", "Step", 5.2f},
    {"tou_07", "#h906fa863bf104796", 2.0f},
    {"tou_11", "#h0c548f5a3f1296ab", 5.4f},
    {"tou_11", "#hd13306039f3817b6", 1.2f},
    {"tou_13", "#h906fa663bf104430", -1.1f},
    /* cameras+bridge #4, 11-19 (census floors pass, same rule as above; floorbones; skipped:
     * bones kFloorBend bends or whose parent it bends (in aji_19, dou_08, dou_09, gra_06, las_01 and moo_00),
     * moves of 9 or more, under 50 samples, grass scatter and effect masks) */
    {"dou_09", "Ground", -1.8f},
    {"dou_09", "#h61a2d0b3693412f3", -1.2f},
    {"eki_03", "#h0c54905a3f12985e", -2.1f},
    {"eki_03", "#h0c54945a3f129f2a", -1.3f},
    {"eki_03", "#h0c548f5a3f1296ab", -1.6f},
    {"eki_03", "#h0c548e5a3f1294f8", -1.7f},
    {"eki_03", "#h0c548b5a3f128fdf", -1.9f},
    {"eki_03", "#h0c54915a3f129a11", -2.1f},
    {"eki_03", "#h0c54955a3f12a0dd", -1.4f},
    {"eki_03", "#h400461a3ca59eb2f", -2.5f},
    {"eki_06", "Floor", -2.0f},
    {"eki_06", "#hc4175feaf761a635", -2.5f},
    {"eki_06", "#hb8a58dc50dbb77eb", -2.0f},
    {"eki_06", "#hb8a593c50dbb821d", -3.3f},
    {"moo_01", "#h8664dab684fd47b0", 2.0f},
    {"moo_01", "#h8664e8b684fd5f7a", -4.0f},
    {"tik_01", "Ground", -2.0f},
    {"tik_01", "#h61a2d3b36934180c", -2.5f},
    {"tik_02", "Ground", -2.9f},
    {"tik_02", "Grass", -3.0f},
    {"tik_02", "#h89f8404f11811ee5", -1.9f},
    {"tik_02", "#hb1496aa2c278a9ce", -2.3f},
    {nullptr, nullptr, 0.0f},
};
