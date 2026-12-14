/* Remake maps: the X-Naut Fortress (aji), remake_3d_rooms.inc's format. Fits from the R7 packet's offline fitter
 * (top-down match of the whole drawn geometry, then a fine grid on scale and move; turn 0 everywhere; heights from
 * the floors), keep lists from rels/aji/src/<room>.c:
 * every part a script moves, turns, scales, recolours or hides (by name, through a variable or a C table) and the
 * joints of the map animations the scripts play. Whole-room groups the scripts hide (S_aji_04 for the quiz, aji_08's
 * S_heya/S_tenura swap by camera height, S_aji_17 at the end) are left to the remake's one mesh; aji_13's
 * hidden stairs S_kaidan are the remake's stairs group, linked below. */
#if REMAKE_PASS == 1
static const char* const kKeepAji00[] = {
    "S_door1_1", "S_door1_2", "S_door2_1", "S_door2_2", "pCylinder6_q00080", "pCylinder7_q00081", "pCylinder8_q00082",
    "pCylinder9_q00083", nullptr
};
static const char* const kKeepAji01[] = {
    "S_door10_1", "S_door10_2", "S_door11_1", "S_door11_2", "S_door12_1", "S_door12_2", "S_door13_1", "S_door13_2",
    "S_door14_1", "S_door14_2", "S_door1_1", "S_door1_2", "S_door2_1", "S_door2_2", "S_door3_1", "S_door3_2",
    "S_door4_1", "S_door4_2", "S_door5_1", "S_door5_2", "S_door6_1", "S_door6_2", "S_door7_1", "S_door7_2",
    "S_door8_1", "S_door8_2", "S_door9_1", "S_door9_2", "S_ekagi1_aka", "S_ekagi1_mid", "S_ekagi2_aka",
    "S_ekagi2_mid", "S_ekagi3_aka", "S_ekagi3_mid", "S_ekagi4_aka", "S_ekagi4_mid", "S_ekagi5_aka", "S_ekagi5_mid",
    "S_ekagi6_aka", "S_ekagi6_mid", "S_kagi1_aka", "S_kagi1_mid", "S_lights1_m", "S_lights1_r", "S_lights2_m",
    "S_lights2_r", "S_lights3_m", "S_lights3_r", "S_lights4_m", "S_lights4_r", "S_lights5_m", "S_lights5_r",
    "e1_1_door1", "e1_1_door2", "e1_2_door1", "e1_2_door2", "e1_3_door1", "e1_3_door2", "e2_4_door1", "e2_4_door2",
    "e2_5_door1", "e2_5_door2", "e2_6_door1", "e2_6_door2", "ee1_door1", "ee1_door2", "ee2_door1", "ee2_door2",
    "ere1_m", "ere2_m", "pCylinder6_q00080", "pCylinder7_q00081", "pCylinder8_q00082", "pCylinder9_q00083", nullptr
};
static const char* const kKeepAji02[] = {
    "S_door1_1", "S_door1_2", "ato", "hikaru_01", "hikaru_02", "hikaru_03", "hikaru_04", "hikaru_05", "hikaru_06",
    "hikaru_07", "hikaru_08", "hikaru_09", "hikaru_10", "hikaru_11", "hikaru_12", "hikaru_13", "hikaru_14",
    "hikaru_15", "hikaru_16", "hikaru_17", "hikaru_18", "hikaru_19", "hikaru_20", "hikaru_21", "hikaru_22",
    "hikaru_23", "hikaru_24", "hikaru_25", "hikaru_26", "hikaru_27", "hikaru_28", "hikaru_29", "hikaru_30",
    "nashi_01", "nashi_02", "nashi_03", "nashi_04", "nashi_05", "nashi_06", "nashi_07", "nashi_08", "nashi_09",
    "nashi_10", "nashi_11", "nashi_12", "nashi_13", "nashi_14", "nashi_15", "nashi_16", "nashi_17", "nashi_18",
    "nashi_19", "nashi_20", "nashi_21", "nashi_22", "nashi_23", "nashi_24", "nashi_25", "nashi_26", "nashi_27",
    "nashi_28", "nashi_29", "nashi_30", "no1", "yukayu1", "yukayu2", nullptr
};
static const char* const kKeepAji04[] = {
    "DOSN", "DOSN2", "S_door1_1", "S_door1_2", "S_kuizu", "dennshoku", "dennshoku_2", "kuti", "kuti2", "me_aka",
    "me_ao", "me_ato", "me_ato2", "me_mae", nullptr
};
static const char* const kKeepAji05[] = {
    "S_door1_1", "S_door1_2", "ato", "hikaru_01", "hikaru_02", "hikaru_03", "hikaru_04", "hikaru_05", "hikaru_06",
    "hikaru_07", "hikaru_08", "hikaru_09", "hikaru_10", "hikaru_11", "hikaru_12", "hikaru_13", "hikaru_14",
    "hikaru_15", "hikaru_16", "hikaru_17", "hikaru_18", "hikaru_19", "hikaru_20", "hikaru_21", "hikaru_22",
    "hikaru_23", "hikaru_24", "nashi_01", "nashi_02", "nashi_03", "nashi_04", "nashi_05", "nashi_06", "nashi_07",
    "nashi_08", "nashi_09", "nashi_10", "nashi_11", "nashi_12", "nashi_13", "nashi_14", "nashi_15", "nashi_16",
    "nashi_17", "nashi_18", "nashi_19", "nashi_20", "nashi_21", "nashi_22", "nashi_23", "nashi_24", "no1", "yukayu1",
    "yukayu2", nullptr
};
static const char* const kKeepAji06[] = {
    "S_bika", "S_dami", "S_door1_1", "S_door1_2", "S_kaihei1", "S_kaihei2", "S_kaihei3", "S_kaihei4", "S_kururi",
    "S_mizu1", "S_mizu2", "S_mizu3", "S_mizu4", "S_naka", "S_pato1", "S_pato2", "S_pato3", "S_ren", "S_syata1",
    "S_syata2", "hari", "hika1", "hika2", "hika3", "hika4", "kesu1", "kesu2", "kesu3", "kesu4", "sui_1_2", "sui_2_2",
    "sui_3_2", "sui_4_2", "sui_5_2", "sui_6_2", nullptr
};
static const char* const kKeepAji07[] = {
    "S_door1_1", "S_door1_2", "hikari", "sui__1", "sui__2", "wa_pu", "wakka", nullptr
};
static const char* const kKeepAji08[] = {
    "S_door1_1", "S_door1_2", "S_ita", "polySurface1037", "polySurface1044", "polySurface1045", "polySurface1046",
    "polySurface1047", "polySurface1048", "polySurface1049", "polySurface1050", nullptr
};
static const char* const kKeepAji09[] = {
    "R_door_1", "R_door_2", "R_door_3", "R_door_4", "R_fuku_g", "S_door1_1", "S_door1_2", "S_fuku1", "S_fuku1_g",
    "S_fuku1_p", "S_fuku2", "S_fuku2_g", "S_fuku2_p", "S_kou1_ka", "S_kou2_ka", "S_memo", nullptr
};
static const char* const kKeepAji10[] = {
    "door_e_A", "door_e_B", "door_w_A", "door_w_B", "monitor", "monitor_1", nullptr
};
// (monitor_1/2/3 and pPlane21_q00390 dropped 11-19: no such joints in m/aji_11/d (an animation's and a material's
// names); the scripts' monitor_02/03 joints stay)
static const char* const kKeepAji11[] = {
    "door_w_A", "door_w_B", "mario", "mizu_1", "mizu_2", "mizu_3", "mizutama_1", "mizutama_2", "monitor_02",
    "monitor_03", "ruiji", nullptr
};
static const char* const kKeepAji12[] = {
    "S_door1_1", "S_door1_2", "ato", "hikaru_01", "hikaru_02", "hikaru_03", "hikaru_04", "hikaru_05", "hikaru_06",
    "hikaru_07", "hikaru_08", "hikaru_09", "hikaru_10", "hikaru_11", "hikaru_12", "hikaru_13", "hikaru_14",
    "hikaru_15", "hikaru_16", "hikaru_17", "hikaru_18", "hikaru_19", "hikaru_20", "hikaru_21", "hikaru_22",
    "hikaru_23", "hikaru_24", "hikaru_25", "hikaru_26", "hikaru_27", "hikaru_28", "hikaru_29", "hikaru_30",
    "hikaru_31", "hikaru_32", "hikaru_33", "hikaru_34", "hikaru_35", "hikaru_36", "hikaru_37", "hikaru_38",
    "hikaru_39", "hikaru_40", "hikaru_41", "hikaru_42", "hikaru_43", "hikaru_44", "nashi_01", "nashi_02", "nashi_03",
    "nashi_04", "nashi_05", "nashi_06", "nashi_07", "nashi_08", "nashi_09", "nashi_10", "nashi_11", "nashi_12",
    "nashi_13", "nashi_14", "nashi_15", "nashi_16", "nashi_17", "nashi_18", "nashi_19", "nashi_20", "nashi_21",
    "nashi_22", "nashi_23", "nashi_24", "nashi_25", "nashi_26", "nashi_27", "nashi_28", "nashi_29", "nashi_30",
    "nashi_31", "nashi_32", "nashi_33", "nashi_34", "nashi_35", "nashi_36", "nashi_37", "nashi_38", "nashi_39",
    "nashi_40", "nashi_41", "nashi_42", "nashi_43", "nashi_44", "no1", "yukayu1", "yukayu2", nullptr
};
static const char* const kKeepAji13[] = {
    "S_door1_1", "S_door1_2", "S_door2_1", "S_door2_2", "S_hari01", "S_hari02", "S_hari03", "S_hari04", "S_kagi1_aka",
    "S_kagi1_mid", "S_lights1_m", "S_lights1_r", "S_pato1", "S_ugoku_1", "S_ugoku_2", "S_ugoku_3",
    "S_ugoku_4", "S_ugoku_h_1", "S_ugoku_h_2", "S_ugoku_h_3", "S_ugoku_h_4", "S_ugoku_h_5", "S_ugoku_h_6",
    "S_ugoku_h_7", "S_ugoku_h_8", "S_ugoku_h_9", "S_zen1", "S_zen2", "S_zen3", "S_zen4", "S_zen5", "S_zen6", "S_zen7",
    "S_zen8", "S_zen9", "S_zenmai1", "S_zenmai2", "S_zenmai3", "S_zenmai4", "S_zenmai5", "S_zenmai6", "meta_1_1",
    "meta_1_2", "meta_2_1", "meta_2_2", "meta_3_1", "meta_3_2", "meta_4_1", "meta_4_2",
    "hikou1", // the Plane Mode panel (aji_13.c's evt_map_entry_airport_harbor): the remake places its own from its scripts
    nullptr
};
static const char* const kKeepAji14[] = {
    "S_door1_1", "S_door1_2", nullptr
};
// (polySurface1230_q00060 and polySurface1231_q00067 dropped 11-19: no such joints in m/aji_15/d)
static const char* const kKeepAji15[] = {
    "S_door1_1", "S_door1_2", "S_syawa", "omo_p", "omo_t", "p_fuku", "polySurface1230_q00055",
    "polySurface1230_q00056", "polySurface1230_q00058", "polySurface1230_q00059",
    "polySurface1231_q00062", "polySurface1231_q00063", "polySurface1231_q00065", "polySurface1231_q00066",
    "taoru", "ura_p", "ura_t",
    // the tub (A_furo's drawn part): Mario stands on its hit, 29 up, at the room's middle; the remake has no tub
    // (alignment check: "feet 29 low" over bare floor), so the GameCube's stays
    "pCylinder49_q00028", "polySurface33_q00029", nullptr
};
/* aji_15: the remake lays the bathroom out 30-60 units left of the GameCube's (its shower at x -63, its partition
 * at -35) while Peach's shower scene plays at the GameCube's tub (A_furo, x -20..20). Its shower
 * stands on the GameCube's shower pole (pCylinder50_q00031) and its screen on the GameCube's (S_15_tsuitate, bottom
 * 1.33 up: dy drops it to the floor); the towel and dress records give way to the kept GameCube ones hanging there.
 * The shower's turn (-30, as the remake places it) is a guess. */
static const Swap kSwapAji15[] = {
    {"pCylinder50_q00031", "mobj/aji/#hf9d917b90c45e7ee", "", 0.1f, -30.0f, 0.0f},
    {"polySurface28_q00027", "mobj/aji/#h56964458a8d6436a", "", 0.1f, 0.0f, -1.33f},
    {}};
static const char* const kClaimAji15[] = {"#hf9d917b90c45e7ee", "#h56964458a8d6436a", "#h9fb0d01f1a175dd4", "#hed3696fefc514cf8", nullptr};
/* aji_01: the remake's lift is placed at its top stop (-50, 1990, 3) and drew there
 * always; the GameCube's lifts ere1_m/ere2_m (kept) ride the shaft, so the record gives way.
 * The row's fit (10, -940.4, 3000, 2.6) holds on every floor (checked per floor, R3 11-19): the remake stacks the
 * five floors 100 apart from its origin down (its camera floor shapes at y 0/-100/-200/-300/-400), which the row
 * puts on the GameCube's floors y 3000/2000/1000/0/-1000 (S_*_tjimen), over x -1100..0 (f1, b1), -1200..1200 (b2)
 * and 0..1100 (b3, b4) with the door alcoves. The placed records land on the GameCube's parts: the doors at
 * x -1002/-98 (f1, b1), -1102/1102 (b2), 98/1002 (b3, b4), within 2; the lift doors at x -550
 * (f1..b2) and 550 (b2..b4). The remake's camera road keeps the view inside the corridors: its clamp areas clamp
 * the pivot to x -815..-285 (f1, b1), -915..913 (b2) and 285..814 (b3, b4) through this row (read offline from
 * aji_01.cam). The story 164 run's eye stood at x 0 on b3, so a view centred on a door alcove with
 * black beyond it is the port's road not holding that clamp, not the fit (inferred; why the clamp didn't hold is
 * the camera owner's to confirm). */
static const char* const kClaimAji01[] = {"#ha10279bda3745cdf", nullptr};
static const char* const kKeepAji16[] = {
    "S_door1_1", "S_door1_2", "S_door2_1", "S_door2_2", nullptr
};
// (polySurface1160_q00068 dropped 11-19: no such joint in m/aji_17/d)
static const char* const kKeepAji17[] = {
    "S_camera_1", "S_camera_2", "S_door1_1", "S_door1_2", "S_kikai", "S_kikai_0", "S_kurai", "S_meil", "meil_1",
    "meil_2", "meil_3", "meil_4", "meil_5", "monihiraku", "polySurface1160_q00070", "ren1",
    "ren2", nullptr
};
static const char* const kKeepAji18[] = {
    "S_door1_1", "S_door1_2", "S_door2_1", "S_door2_2", "S_kagi1_aka", "S_kagi1_mid", "S_kagi2_aka", "S_kagi2_mid",
    "S_kagi3_aka", "S_kagi3_mid", "S_lights1_m", "S_lights1_r", nullptr
};
static const char* const kKeepAji19[] = {
    "S_door1_1", "S_door1_2", "S_door2_1", "S_door2_2", "pCylinder6_q00080", "pCylinder7_q00081", "pCylinder8_q00082",
    "pCylinder9_q00083", nullptr
};
/* The alarm (mapping audit §2): every aji room spawns evt_emergency (aji_17.c:379), which turns the whole map red
 * with evt_map_set_blend(0, 255, 96, 96, 255) while GSW_STORY_PROGRESS == STORY_STG7_25_THE_LAST_MAIL (376), and
 * only then. The remake's room holds two lighting sets (normal: light decals, reflection planes; alarm: red decals
 * and reflection planes), both visible at rest. No
 * GameCube part shows only in the alarm (aji_01's *_aka/S_lights*_r are the elevator-key lamps, aji_01.c:805-855,
 * 1555-1591), so the sets follow the story itself: the alarm set drawn only at 376, the normal set at every other
 * step (both drawn even where the rest pose hides them: aji_00 has both off at rest). The GameCube's own red blend
 * still tints the room at 376 (TTYD_REMAKE_STATEBLEND=0 leaves it out for an A/B). aji_17 (dark probes) is left as
 * it is. */
static const HideLink kLinkAjiAlarm[] = {{"@story:376-376", "#hedb7ea60afb6d9fa"}, {"@story!:376-376", "#hedb7e960afb6d847"}, {}};
/* aji_13: the hidden stairs. aji_13.c:917-945 unfolds S_kaidan from a paper picture and shows it (939); 1147 hides it
 * again. The remake's stairs group (x 300..598 y 199..448 through the row's fit) stands
 * where S_kaidan (T 30,20,0) is: it follows S_kaidan, which is no longer kept. (The paper picture is still made from
 * the GameCube's part: offscreen draws stay the GameCube's.) */
static const HideLink kLinkAji13[] = {{"S_kaidan", "#h7effbe4f8b6c24cf"}, {}};
/* aji_06..09: the kept see-through sliding doors S_door1_1/1_2 (vertex alpha 127; the scripts slide them) and the
 * remake's placed door (two 33 x 70 leaves on the same spot, opaque) both drew: the
 * remake's stayed shut and opaque over the GameCube's. The kept doors stand for it, as las_10's. */
static const char* const kClaimAjiDoorC[] = {"#h6e110b5f85d62b4c", nullptr};
/* aji_03 (the crane game): scale 10, x 235. The remake's crane shot is the GameCube's (aji_03.c:505, eye 50 145 529
 * -> at 50 50 -13) moved 235 in x exactly (its eye -18.5 14.5 52.9 -> at -18.5 5 -1.3), and its placed records agree:
 * the three buttons, gauges and lamps at x 50, 100, 150 (S_suitti1..3, meta1..3,
 * S_pato1..3), the door at 299.6 (S_door1), the crane at 0 (S_kure). Earlier notes left the room GameCube's
 * because the remake "drops the walkable strip west of the bars"; through this fit it does not: Mario walks only
 * x 0..300 (floor 0; the prize pen x -175..0 at floor 50 is closed by walls at x 0 and -175), and the remake's room
 * runs x -207..400 with its pen at floor 50 too. What it drops is GameCube x -300..-207, behind the pen's back wall,
 * where nothing walks: no GameCube strip is needed. A widescreen shot from x -65 (aji_03.c:689) sees the remake's
 * left wall (x -207, full height) there instead of the GameCube's room. Kept: everything the scripts move,
 * turn or switch (the crane S_kure with its arms, light and ball; the doors; the gauges, buttons and lamps; the gears
 * behind and in the shelf; the shelf doors) and the memo (S_memo, read at its GameCube place; the remake's
 * memo stands 45 further right). The records standing for kept parts are claimed, but not the crane's console:
 * claimed it followed S_pato4, the siren lamp on it that the room hides until the crane is
 * powered (aji_03.c:1158), and went with it (v2: the console gone). Unclaimed it stands where placed and the kept lamp
 * shows on it. The ceiling spotlights are kept the GameCube's: the remake's room has no lamps or beams (its spot
 * pools are decals), and the region rule dropped the GameCube's see-through cones (v2: the lamps and beams gone): the
 * two lamp bars (polySurface1143_q00083 front, polySurface1144_q00096 back) and the twelve cones. */
static const char* const kKeepAji03[] = {
    "S_kure", "S_door1", "S_meta", "S_suitti", "S_pato", "S_zenmai", "S_zenmais", "S_tanadoor", "S_memo",
    "polySurface1143_q00083", "polySurface1144_q00096", "polySurface1143_q00084", "polySurface1143_q00085",
    "polySurface1143_q00086", "polySurface1143_q00087", "polySurface1143_q00088", "polySurface1143_q00089",
    "polySurface1143_q00090", "polySurface1143_q00091", "polySurface1143_q00092", "polySurface1143_q00093",
    "polySurface1143_q00094", "polySurface1143_q00095", nullptr
};
static const char* const kClaimAji03[] = {"#he1ee5e0d1a721a26", "#h6e110c5f85d62cff", "#h4fec201fc110dec0",
    "#h4fec231fc110e3d9", "#h4fec221fc110e226", "#heb1573a5115152f6", "#heb1572a511515143", "#heb1571a511514f90",
    "#ha907bb8d9b09f6e8", "#ha907be8d9b09fc01", "#ha907bd8d9b09fa4e", "#ha907c08d9b09ff67", "#h93f6a9128bc57b77",
    "#h93f6aa128bc57d2a", "#heb23a1eaeb58be15", nullptr};
#else
    {"aji_00", "aji_00", 9.900f, -234.2f, 0.0f, 3.5f, 0.0f, kKeepAji00, nullptr, nullptr, kLinkAjiAlarm, nullptr},
    {"aji_01", "aji_01", 10.000f, -940.4f, 3000.0f, 2.6f, 0.0f, kKeepAji01, nullptr, nullptr, kLinkAjiAlarm, kClaimAji01},  // fit holds per floor: kClaimAji01's note
    {"aji_02", "aji_02", 10.000f, -144.9f, 10.0f, -3.6f, 0.0f, kKeepAji02, nullptr, nullptr, kLinkAjiAlarm, nullptr},
    {"aji_03", "aji_03", 10.000f, 235.0f, 0.0f, 0.0f, 0.0f, kKeepAji03, nullptr, nullptr, kLinkAjiAlarm, kClaimAji03},
    {"aji_04", "aji_04", 9.949f, -143.8f, 0.0f, 0.0f, 0.0f, kKeepAji04, nullptr, nullptr, nullptr, nullptr},
    {"aji_05", "aji_05", 9.851f, 226.8f, 9.0f, -2.6f, 0.0f, kKeepAji05, nullptr, nullptr, kLinkAjiAlarm, nullptr},
    {"aji_06", "aji_06", 9.851f, 0.0f, 0.0f, 94.4f, 0.0f, kKeepAji06, nullptr, nullptr, nullptr, kClaimAjiDoorC},
    {"aji_07", "aji_07", 9.898f, -0.1f, 0.0f, 91.2f, 0.0f, kKeepAji07, nullptr, nullptr, nullptr, kClaimAjiDoorC},
    {"aji_08", "aji_08", 9.999f, 0.1f, 0.0f, 92.8f, 0.0f, kKeepAji08, nullptr, nullptr, nullptr, kClaimAjiDoorC},
    {"aji_09", "aji_09", 9.800f, 0.0f, 0.0f, 88.1f, 0.0f, kKeepAji09, nullptr, nullptr, nullptr, kClaimAjiDoorC},
    {"aji_10", "aji_10", 9.949f, -336.9f, 0.0f, 1.3f, 0.0f, kKeepAji10, nullptr, nullptr, kLinkAjiAlarm, nullptr},
    {"aji_11", "aji_11", 9.800f, -136.4f, 0.0f, 4.6f, 0.0f, kKeepAji11, nullptr, nullptr, kLinkAjiAlarm, nullptr},
    {"aji_12", "aji_12", 9.851f, 333.0f, 9.3f, 0.0f, 0.0f, kKeepAji12, nullptr, nullptr, kLinkAjiAlarm, nullptr},
    {"aji_13", "aji_13", 9.950f, -635.5f, 0.0f, 98.8f, 0.0f, kKeepAji13, nullptr, nullptr, kLinkAji13, nullptr},
    {"aji_14", "aji_14", 9.947f, -437.0f, 0.0f, -1.2f, 0.0f, kKeepAji14, nullptr, nullptr, kLinkAjiAlarm, nullptr},
    {"aji_15", "aji_15", 9.801f, 57.4f, 0.0f, 1.0f, 0.0f, kKeepAji15, kSwapAji15, nullptr, kLinkAjiAlarm, kClaimAji15},
    {"aji_16", "aji_16", 9.751f, 137.5f, 0.0f, -0.3f, 0.0f, kKeepAji16, nullptr, nullptr, kLinkAjiAlarm, nullptr},
    {"aji_17", "aji_17", 9.800f, -136.2f, 0.0f, 3.6f, 0.0f, kKeepAji17, nullptr},
    {"aji_18", "aji_18", 10.000f, -85.1f, 0.0f, 5.7f, 0.0f, kKeepAji18, nullptr, nullptr, kLinkAjiAlarm, nullptr},
    {"aji_19", "aji_19", 9.949f, -438.0f, 11.0f, 1.9f, 0.0f, kKeepAji19, nullptr},  // ty a guess (11-15)
#endif
