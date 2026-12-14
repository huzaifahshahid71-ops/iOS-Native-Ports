/* Remake maps: the Palace of Shadow (las), remake_3d_rooms.inc's format.
 * Fits: the remake's room is 1/10 of the GameCube's and never turned, so every row is scale 10 and a move, fitted
 * to the GameCube collision (a distance-field fit, then per-axis wall and floor offsets taken out until they read
 * 0); moves within 2 of a round ten are rounded to it, heights only within 0.5.
 * Keeps: the parts the room's scripts move, turn, hide or list (rels/las/src/<room>.c): the doors they swing, the
 * spikes, lights, stairs and floors they move or hide. Parts of over 2500 triangles are left to the remake's room
 * (las_09 S_den, las_10 S_kesu/S11_kabe/S112_kabe/S113_kabe/S_kagi, las_26 S_kesu, las_29 S_hikari/S_rou/
 * S_kabe/S_kabekesu): a guess, so their on/off by script shows only on the remake's own copy.
 * las_06 draws las_02's mesh, as the remake's own map list does. Not here: the remake's
 * after-state copies of las_19/21/23/25 (probes only).
 * The remake draws some states as separate shapes that are all visible at rest; they need hiding to match the
 * GameCube part kept beside them (a per-room hide list, asked of the pipeline owner):
 *   las_09 its chain chomp statues (GameCube wan1/wan3 kept); las_16 its bomb wall states (S_ana_before/
 *   S_ana_after kept); las_21/23/25 its floor states (now linked to S_yuka/S_under); las_26 its wall states and ceiling;
 *   las_29 its Dark/Gloomy/Normal animations (skeletal, visibility and material). */
#if REMAKE_PASS == 1
static const char* const kKeepLas00[] = {
    "S_doa_l_01", "S_doa_l_02", "S_doa_r_01", "S_doa_r_02", nullptr
};
static const char* const kKeepLas01[] = {
    "S_doa_l_01", "S_doa_l_02", "S_doa_r_01", "S_doa_r_02", nullptr
};
static const char* const kKeepLas02[] = {
    "S_door1_1", "S_door1_2", "S_door2_1", "S_door2_2", nullptr
};
static const char* const kKeepLas03[] = {
    "S_doa_l_01", "S_doa_l_02", "S_doa_r_01", "S_doa_r_02", "S_toge_01", "S_toge_02", "S_toge_03", "S_toge_04",
    "S_toge_05", "S_toge_06", "S_toge_07", "S_toge_08", "S_toge_09", nullptr
};
static const char* const kKeepLas04[] = {
    "S_doa_l_01", "S_doa_l_02", "S_doa_r_01", "S_doa_r_02", nullptr
};
static const char* const kKeepLas05[] = {
    "S_doa_l_01", "S_doa_l_02", "S_doa_r_01", "S_doa_r_02", nullptr
};
static const char* const kKeepLas07[] = {
    "S_doa_l1_01", "S_doa_l1_02", "S_doa_l2_01", "S_doa_l2_02", "S_doa_r1_01", "S_doa_r_02", "S_doa_r2_01",
    "S_doa_r2_02", nullptr
};
static const char* const kKeepLas08[] = {
    "S_doa_l1_01", "S_doa_l1_02", "S_doa_l2_01", "S_doa_l2_02", "S_doa_r1_01", "S_doa_r1_02", "S_doa_r2_01",
    "S_doa_r2_02", "S_hikari_01", "S_hikari_02", "S_hikari_03", "S_hikari_04", "S_hikari_05", "S_hikari_06",
    "S_hikari_07", "S_hikari_08", nullptr
};
static const char* const kKeepLas09[] = {
    "S_door1_1", "S_door1_2", "S_door2_1", "S_door2_2", "S_door3_1", "S_door3_2", "wan3", "wan1", "S_daizadai1_3",
    "S_daizadai1_2", "S_daizadai1_1", "S_Ship_Change", "S_daizadai2_3", "S_daizadai2_2", "S_daizadai2_1",
    "S_Ship_Change1", nullptr
};
static const char* const kKeepLas10[] = {
    "S_door1_1", "S_door1_2", "S_door2", "S_door3", "S_door4", "S_door5", "S_door6", "S_door7", "S_door8", "S_door9",
    "S11_kabe4", "S11_kabe5", "S14_kabe4", "S14_kabe3", "S14_kabe2", "S11_kabe1", "S11_kabe2", "S11_kabe3",
    "S112_kabe4", "S112_kabe5", "S115_kabe4", "S115_kabe3", "S115_kabe2", "S12_kabe1", "S112_kabe2", "S112_kabe3",
    "S113_kabe4", "S113_kabe5", "S116_kabe4", "S116_kabe3", "S116_kabe2", "S113_kabe1", "S113_kabe2", "S113_kabe3",
    "S_hoshihoshi", "S_kagi1", "S_kagi2", "S_kagi3", "S_kagi4", "S_kagi5", "S_kagi6", "S_kagi7", "S_kagi8",
    "S113_daiza1", "S113_daiza2", "S113_daiza3", "S113_daiza4", "S113_daiza5", "S113_daiza6", "S113_daiza7",
    "S113_daiza8", "S_daizadai", "hosi_off", "hosi_on", "group19", "group18", "group10", "group11", "group12",
    "group13", "group14", "S11_kabe5_ushi", "S11_kabe1_ushi", "S11_dan", "S112_hashira9", "S112_hashira10",
    "S112_hashira1", "S112_hashira2", "S112_hashira3", "S112_hashira4", "S112_kabe5_ushi", "S_112_dan",
    "S113_hashira6", "S113_hashira5", "S14_hashira", "S115_hashira", "S116_hashira", nullptr
};
static const char* const kKeepLas11[] = {
    "S_door1", nullptr
};
static const char* const kKeepLas12[] = {
    "S_door1", nullptr
};
static const char* const kKeepLas13[] = {
    "S_door1", nullptr
};
static const char* const kKeepLas14[] = {
    "S_door1", "S_kabe1", "S_ten", nullptr
};
static const char* const kKeepLas15[] = {
    "S_door1", nullptr
};
static const char* const kKeepLas16[] = {
    "S_door1", nullptr
};
static const char* const kKeepLas17[] = {
    "S_door1", nullptr
};
static const char* const kKeepLas18[] = {
    "S_door1", nullptr
};
static const char* const kKeepLas19[] = {
    "S_doa_l_01", "S_doa_l_02", "S_doa_r_01", "S_doa_r_02", "S_doa_r2_01", "S_doa_r2_02", "S_kai_02", "S_kai_03",
    "S_kai_04", "S_kai_05", "S_kai_06", "S_kai_07", "S_kai_08", "S_kai_09", "S_kai_10", "S_kai_11", "S_kai_12",
    "S_kai_13", "S_kai_14", "S_kai_15", "S_kai_16", "S_kai_17", "S_kai_18", "S_kai_25", "S_kai_20", "S_kai_21",
    "S_kai_22", "S_kai_23", "S_kai_24", "S_yuka", "S_under", "S_kai_26", "S_kai_19", "S_futa", nullptr
};
static const char* const kKeepLas20[] = {
    "S_doa_01", "S_doa_02", "S_hgm_01a", "S_hgm_02a", "S_hgm_03a", "S_hgm_04a", "S_hgm_07a", "S_hgm_08a", "S_hgm_10a",
    "S_hgm_11a", "S_hgm_14a", "S_hgm_16a", "S_hgm_19a", "S_hgm_20a", "S_hgm_05a", "S_hgm_09a", "S_hgm_12a",
    "S_hgm_13a", "S_hgm_17a", "S_hgm_18a", "S_hgm_01b", "S_hgm_02b", "S_hgm_03b", "S_hgm_04b", "S_hgm_07b",
    "S_hgm_08b", "S_hgm_10b", "S_hgm_11b", "S_hgm_14b", "S_hgm_16b", "S_hgm_05b", "S_hgm_09b", "S_hgm_12b",
    "S_hgm_13b", "S_hgm_17b", "S_hgm_21a", "S_hgm_21b", "S_hgm_22a", "S_hgm_22b", "S_hgm_23a", "S_hgm_23b",
    "S_move_dai", "S_hosi_02a", "S_hosi_02b", "S_hosi_03a", "S_hosi_03b", "S_hosi_04a", "S_hosi_04b", "S_hosi_05a",
    "S_hosi_05b", "S_hosi_06a", "S_hosi_06b", "S_hosi_07a", "S_hosi_07b", "S_hosi_08a", "S_hosi_08b", nullptr
};
static const char* const kKeepLas21[] = {
    "S_doa_l_01", "S_doa_l_02", "S_doa_r_01", "S_doa_r_02", "S_doa_r2_01", "S_doa_r2_02", nullptr
};
static const char* const kKeepLas22[] = {
    "S_doa_l_01", "S_doa_l_02", "S_doa_r_01", "S_doa_r_02", "S_hgm_01a", "S_hgm_02a", "S_hgm_03a", "S_hgm_04a",
    "S_hgm_06a", "S_hgm_07a", "S_hgm_08a", "S_hgm_10a", "S_hgm_12a", "S_hgm_14a", "S_hgm_16a", "S_hgm_19a",
    "S_hgm_20a", "S_hgm_05a", "S_hgm_09a", "S_hgm_11a", "S_hgm_13a", "S_hgm_15a", "S_hgm_17a", "S_hgm_18a",
    "S_hgm_01b", "S_hgm_02b", "S_hgm_03b", "S_hgm_04b", "S_hgm_06b", "S_hgm_07b", "S_hgm_08b", "S_hgm_10b",
    "S_hgm_12b", "S_hgm_16b", "S_hgm_05b", "S_hgm_09b", "S_hgm_11b", "S_hgm_13b", "S_hgm_15b", "S_hgm_17b",
    "S_hgm_21a", "S_hgm_21b", "S_hgm_22a", "S_hgm_22b", "S_hgm_23a", "S_hgm_23b", "S_hgm_dai", "S_hgm_dai_02",
    "S_hgm_dai_03", "S_hgm_dai_04", "S_hgm_dai_05", "S_move_dai", nullptr
};
static const char* const kKeepLas23[] = {
    "S_doa_l_01", "S_doa_l_02", "S_doa_r_01", "S_doa_r_02", "S_doa_r2_01", "S_doa_r2_02", nullptr
};
static const char* const kKeepLas24[] = {
    "S_doa_01", "S_doa_02", "S_hgm_01a", "S_hgm_02a", "S_hgm_03a", "S_hgm_04a", "S_hgm_07a", "S_hgm_08a", "S_hgm_10a",
    "S_hgm_11a", "S_hgm_14a", "S_hgm_15a", "S_hgm_16a", "S_hgm_19a", "S_hgm_20a", "S_hgm_24a", "S_hgm_05a",
    "S_hgm_09a", "S_hgm_12a", "S_hgm_13a", "S_hgm_17a", "S_hgm_18a", "S_hgm_01b", "S_hgm_02b", "S_hgm_03b",
    "S_hgm_04b", "S_hgm_07b", "S_hgm_08b", "S_hgm_10b", "S_hgm_11b", "S_hgm_14b", "S_hgm_15b", "S_hgm_16b",
    "S_hgm_05b", "S_hgm_09b", "S_hgm_12b", "S_hgm_13b", "S_hgm_17b", "S_hgm_21a", "S_hgm_21b", "S_hgm_22a",
    "S_hgm_22b", "S_hgm_23a", "S_hgm_23b", "S_move_dai", nullptr
};
/* las_24: the cloud-covered block. Until GSWF_LAS24_BLOCK_UNCOVERED the GameCube draws S_hako under a cloud that
 * Flurrie blows away (las_24.c:338-346, 244); then S_hako is hidden. The remake's only state group (the block's
 * cover, x -546..-444 y 100..200; S_hako x -540..-440 y 100..200), is that
 * cover: it follows S_hako, no longer kept. */
static const HideLink kLinkLas24[] = {{"S_hako", "#h31233e3435eb1d60"}, {}};
static const char* const kKeepLas25[] = {
    "S_doa_l_01", "S_doa_l_02", "S_doa_r_01", "S_doa_r_02", "S_doa_r2_01", "S_doa_r2_02", "hikou", nullptr
};
static const char* const kKeepLas26[] = {
    "S_door1_1", "S_door1_2", "S_archi1", "S_yukaato", "S_yukamae", nullptr
};
static const char* const kKeepLas27[] = {
    "S_door1_1", "S_door1_2", "S_door2_1", "S_door2_2", nullptr
};
static const char* const kKeepLas28[] = {
    "S_door2_1", "S_door2_2", "S_gareki1", "S_gareki8", "S_gareki4", "S_gareki9", "S_gareki5", "S_gareki7",
    "S_gareki10", "S_gareki6", "S_gareki3", "S_gareki2", "S_gare", "S_gyoku", "S_isu", "S_isu_tao", nullptr
};
static const char* const kKeepLas29[] = {
    "door_1_1", "door_1_2", "S_hakahuta", "S_kuro", "S_ten", "S11_archi1", "S_yukahikari02", "hikari", "S_o_hikari1",
    "S_haka", "S_o_hika", "S_o_hikari", "S_yukahikari01", nullptr
};
static const char* const kKeepLas30[] = {
    "door_1_1", "door_1_2", nullptr
};
/* Story states the remake draws all at once at rest (mapping audit, 2026-11-16), done as gon_07 does them: a bombable
 * wall's Before/After states follow the GameCube's S_ana_before/S_ana_after (no longer kept: the remake's state
 * stands for each), and the remake's own paper piece is hidden. The GameCube's torn-off piece
 * (las_16 S_ana_ana, las_26 S_ana_before1) isn't kept either: it is a separate patch over the wall, and the remake's
 * Before wall is whole under its paper copy (its triangles cover the piece's place), so the kept
 * piece drew GameCube art over the remake's wall. The paper tear still uses it: a part drawn for an offscreen picture
 * stays the GameCube's (mapdrv.c). las_09: the chain chomps are the kept GameCube wan1/wan3 (they move), so the
 * remake's statues are hidden. */
static const char* const kHideLas09[] = {"#h186260a5e49dc60c", "#h68dc5f6ae7c36da8", "#h68dc626ae7c372c1", "#h205b37e3d8a09d02", "#h3b91d8de8a31ed99",
    "#hf86cfaa65705fb45", "#hf86cf7a65705f62c", "#he07e946dc11e2871", nullptr};
static const char* const kHideLasBomb[] = {"#h6c8345c165fe4851", nullptr};
/* las_00: two of the remake's offscreen groups (x -807..-400 = west of the hall) are an annex the remake's cover frame (z 300, window
 * x -400..400) hides from the front. The port draws covers far behind the room (they fill only where nothing draws), so the
 * annex showed beside Mario at the hall's west end: a brown wall, a pale floating slab. Hidden: the cover fills it black. */
static const char* const kHideLas00[] = {"#hd5a383d9c60d0220", "#hb0f7bc48365ba80b", nullptr};
static const HideLink kLinkLasBomb[] = {{"S_ana_before", "#h9f508e8720b2689b"}, {"S_ana_after", "#h198ead69744ac09a"}, {}};
/* las_26: as kLinkLasBomb, and the west wall and ceiling S_kesu that Gloomtail's entrance hides for its camera
 * (las_26.c 177 hide, 188 show) is the remake's own event wall (its ceiling, the entrance, the
 * pillars and the wall trim the camera looks through; the ceiling alone left the wall in the shot: framed stills,
 * 060-remakereveal2). S_archi1, the arches the scene hides for its camera from above (199 hide, 219 show), is the
 * remake's arch group (all 18 of its arch pieces lie in the part's box). The toggle audit found both STATIC. */
static const HideLink kLinkLas26[] = {{"S_ana_before", "#h9f508e8720b2689b"},
                                      {"S_ana_after", "#h198ead69744ac09a"},
                                      {"S_kesu", "#ha77d021f27da3e03"},
                                      {"S_archi1", "#he0431a60f327d37f"},
                                      {}};
/* las_29: the wall S_kabekesu that the Grodus/Peach scene hides for its camera (las_29.c 961, 1017, 1022) is the
 * remake's event wall (its five pieces fill the part's box; one piece alone left the
 * arches and pillars standing: framed stills, 060-remakereveal2). Unlinked, the remake's wall stood in the shot. */
static const HideLink kLinkLas29[] = {{"S_kabekesu", "#ha77d021f27da3e03"}, {}};
/* las_21/23/25, before and after the Moving Planets (STORY_STG8_06_MOVING_PLANETS): the init scripts hide S_under
 * (the lower floors, stairs, walls; las_23 also S_paipu) before it and S_yuka (the top floor) from it on
 * (las_21.c:475-480, las_23.c:248-258, las_25.c:269-275). The remake's first floor state is that top floor (full
 * width at y 0) and its second the lower layout (floors, stairs, walls, hole, carpet, las_23's
 * pipe), so each follows its GameCube group, and the groups are no longer kept: the remake's state stands for each.
 * las_19 is not done this way and needs no row: its remake model has no before/after groups and
 * draws one layout, the after one (the stairwell open, y
 * down to -79). The states stay with the GameCube's kept parts:
 * S_yuka (one flat floor at y 0, x -700..690) closes the hole before 390 (las_19.c:386-392), S_under (S_kai_01..26,
 * the staircase pieces change_map_evt raises, 228-318) shows from 390 on; the remake's after-state probes light the
 * after state (lightState). To check on stills: S_yuka against the remake's carpet at y 0 before 390 (coplanar). */
static const HideLink kLinkLasPlanets[] = {{"S_yuka", "#h358f3a037dad5760"}, {"S_under", "#h7effbe4f8b6c24cf"}, {}};
/* las_10: the tower's entrance door is the kept GameCube S_door1_1/1_2 (the scripts swing it; see-through, vertex
 * alpha 153), and the remake's placed door stands on the same spot,
 * (2, 0, 402) in the door's 70 x 127 box: drawn as well, its opaque gold frame and red board
 * covered the GameCube door and Mario behind it. The kept door stood for it, but drew the GameCube's
 * art (r60_matregion2: an orange and pink see-through box). Now unclaimed: door follow pairs its two leaves
 * with the see-through S_door1_1/1_2 and draws them blended at the parts' alpha (remake_3d.cpp DoorLeaf::see);
 * $TTYD_REMAKE_SEEDOOR=0 claims it again (the old look; "~": see the claims loop). */
static const char* const kClaimLas10[] = {"~#h4e3c9e9cb61e80ae", nullptr};
#else
    {"las_00", "las_00", 10.0f, -340.0f, 0.0f, 0.0f, 0.0f, kKeepLas00, nullptr, kHideLas00, nullptr, nullptr},
    {"las_01", "las_01", 10.0f, -700.0f, 513.5f, 0.0f, 0.0f, kKeepLas01, nullptr},
    // y 415.5 from the floors (the room sits up high in both)
    {"las_02", "las_02", 10.0f, -540.0f, 415.5f, -100.0f, 0.0f, kKeepLas02, nullptr},
    // las_06 is las_02's twin in both games (the GameCube's map has the same parts and scripts; the remake's own MapId
    // draws it with las_02's mesh): las_02's fit, its placed objects from data/map/las_06 (mapping audit, 2026-11-16)
    {"las_06", "las_02", 10.0f, -540.0f, 415.5f, -100.0f, 0.0f, kKeepLas02, nullptr},
    {"las_03", "las_03", 10.0f, -540.0f, 0.0f, 10.0f, 0.0f, kKeepLas03, nullptr},
    {"las_04", "las_04", 10.0f, -937.9f, 80.0f, 0.0f, 0.0f, kKeepLas04, nullptr},
    {"las_05", "las_05", 10.0f, -540.0f, 0.0f, 10.0f, 0.0f, kKeepLas05, nullptr},
    {"las_07", "las_07", 10.0f, -340.0f, 0.0f, 10.0f, 0.0f, kKeepLas07, nullptr},
    {"las_08", "las_08", 10.0f, -340.0f, 0.0f, 0.0f, 0.0f, kKeepLas08, nullptr},
    // the remake's chain chomps also draw beside the kept wan1/wan3 until hidden
    {"las_09", "las_09", 10.0f, -940.0f, 8.2f, 0.0f, 0.0f, kKeepLas09, nullptr, kHideLas09, nullptr, nullptr},
    {"las_10", "las_10", 10.0f, 2.1f, 0.0f, 352.4f, 0.0f, kKeepLas10, nullptr, nullptr, nullptr, kClaimLas10},
    {"las_11", "las_11", 10.0f, 240.0f, 0.0f, 0.0f, 0.0f, kKeepLas11, nullptr},
    {"las_12", "las_12", 10.0f, -240.0f, 0.0f, 3.5f, 0.0f, kKeepLas12, nullptr},
    {"las_13", "las_13", 10.0f, 240.0f, 0.0f, 0.0f, 0.0f, kKeepLas13, nullptr},
    {"las_14", "las_14", 10.0f, -240.0f, 0.0f, 0.0f, 0.0f, kKeepLas14, nullptr},
    {"las_15", "las_15", 10.0f, 236.4f, 0.0f, 3.8f, 0.0f, kKeepLas15, nullptr},
    // the remake's bomb wall states follow the GameCube's wall
    {"las_16", "las_16", 10.0f, -237.5f, 0.0f, -4.8f, 0.0f, kKeepLas16, nullptr, kHideLasBomb, kLinkLasBomb, nullptr},
    {"las_17", "las_17", 10.0f, 246.2f, 0.0f, 0.0f, 0.0f, kKeepLas17, nullptr},
    {"las_18", "las_18", 10.0f, -236.2f, 0.0f, 5.3f, 0.0f, kKeepLas18, nullptr},
    {"las_19", "las_19", 10.0f, -640.0f, 0.0f, 0.0f, 0.0f, kKeepLas19, nullptr},
    {"las_20", "las_20", 10.0f, -435.0f, -283.6f, 75.8f, 0.0f, kKeepLas20, nullptr},
    {"las_21", "las_21", 10.0f, -640.0f, 0.0f, 0.0f, 0.0f, kKeepLas21, nullptr, nullptr, kLinkLasPlanets, nullptr},
    {"las_22", "las_22", 10.0f, 535.0f, -500.0f, 75.0f, 0.0f, kKeepLas22, nullptr},
    {"las_23", "las_23", 10.0f, -640.0f, 0.0f, 0.0f, 0.0f, kKeepLas23, nullptr, nullptr, kLinkLasPlanets, nullptr},
    {"las_24", "las_24", 10.0f, -640.0f, 100.0f, 0.0f, 0.0f, kKeepLas24, nullptr, nullptr, kLinkLas24, nullptr},
    {"las_25", "las_25", 10.0f, -640.0f, 0.0f, 0.0f, 0.0f, kKeepLas25, nullptr, nullptr, kLinkLasPlanets, nullptr},
    // the bombed wall's states follow the GameCube's wall, the remake's ceiling its ceiling S_kesu; the floor states: still open
    {"las_26", "las_26", 10.0f, -500.0f, -0.6f, 0.0f, 0.0f, kKeepLas26, nullptr, kHideLasBomb, kLinkLas26, nullptr},
    {"las_27", "las_27", 10.0f, -540.0f, 0.0f, 3.3f, 0.0f, kKeepLas27, nullptr},
    {"las_28", "las_28", 10.0f, -540.0f, -125.3f, 0.0f, 0.0f, kKeepLas28, nullptr},
    // the Shadow Queen's hall: the remake's own Dark/Gloomy/Normal animations are not played yet
    {"las_29", "las_29", 10.0f, -340.0f, 0.0f, 0.0f, 0.0f, kKeepLas29, nullptr, nullptr, kLinkLas29, nullptr},
    {"las_30", "las_30", 10.0f, -1140.0f, 800.0f, 3.8f, 0.0f, kKeepLas30, nullptr},
#endif
