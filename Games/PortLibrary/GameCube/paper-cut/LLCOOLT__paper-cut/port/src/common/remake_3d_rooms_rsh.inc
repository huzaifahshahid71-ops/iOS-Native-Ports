/* Remake maps: the Excess Express (rsh), remake_3d_rooms.inc's format.
 * Fitted offline (R6) from the rooms' walls and floors.
 * Each car's _a/_b/_c share one fit. rsh_05_b/_c, rsh_06_b/_c and rsh_08_a are other rooms the remake has no
 * file for: all three stay the GameCube's. rsh_06_a draws the remake's train over the GameCube's scrolled ground.
 * The cars' sway (yure) is lost: the remake car stands still. Cabins and the corridor the door scripts hide
 * (heya_N, rouka, ranpu; rsh_03's kagu_s, shokudou) are drawn as the remake's, always.
 */
#if REMAKE_PASS == 1
/* the remake's time-of-day groups to leave out (bone names, with what hangs from them), for a Room field the
 * pipeline owner adds as REMAKE_ROOM_HIDE; until then the rows leave it out */
#ifdef REMAKE_ROOM_HIDE
#define REMAKE_RSH_HIDE(h) , h, kFollowYure
/* the car follows the GameCube's sway: the group the "yure" animation moves (pipeline owner; group name from R6's
   notes, to check on the stills) */
static const HideLink kFollowYure[] = {{"a_yure", "@root"}, {}};
static const char* const kHideNoonRsh00[] = {"#h9eaf41e4057a4805", "#h602906f66099c94f", nullptr};
static const char* const kHideNoonRsh01[] = {"#h9eaf41e4057a4805", "#h09510ba35d37ace6", "#h64d80497d80e9ea1", "#h602906f66099c94f",
    "#h6137bf27a6df95b6", "#hbd5245dbc8982ab4", "#h6df3b87211c91bbe", nullptr};
static const char* const kHideNoonRsh02[] = {"#h9eaf41e4057a4805", "#h64d80497d80e9ea1", "#h602906f66099c94f",
    "#hbd5245dbc8982ab4", "#h6df3b87211c91bbe", nullptr};
static const char* const kHideNoonRsh03[] = {"#h9eaf41e4057a4805", "#h64d80497d80e9ea1", "#h602906f66099c94f", "#h40dd726c35e07c14", nullptr};
static const char* const kHideNoonRsh04[] = {"#h9eaf41e4057a4805", "#h64d80497d80e9ea1", "#h602906f66099c94f",
    "#hbd5245dbc8982ab4", "#h6df3b87211c91bbe", nullptr};
static const char* const kHideNoonRsh05[] = {"#h64d80497d80e9ea1", "#h602906f66099c94f", nullptr};
static const char* const kHideNoonRsh07[] = {"#h602906f66099c94f", nullptr};
/* _b is evening (story 289-294): the remake's evening group stays, noon/night/Smorg go ( the
   *_stop groups stay hidden as in the noon/night lists: a guess, to check on the stills) */
static const char* const kHideEveningRsh00[] = {"#had2220d7697503f5", "#h602906f66099c94f", nullptr};
static const char* const kHideEveningRsh01[] = {"#had2220d7697503f5", "#h6137bf27a6df95b6", "#h09510ba35d37ace6", "#h64d80497d80e9ea1",
    "#h602906f66099c94f", "#hbd5245dbc8982ab4", "#h6df3b87211c91bbe", nullptr};
static const char* const kHideEveningRsh02[] = {"#had2220d7697503f5", "#h64d80497d80e9ea1", "#h602906f66099c94f",
    "#hbd5245dbc8982ab4", "#h6df3b87211c91bbe", nullptr};
static const char* const kHideEveningRsh03[] = {"#had2220d7697503f5", "#h64d80497d80e9ea1", "#h602906f66099c94f", "#h40dd726c35e07c14", nullptr};
static const char* const kHideEveningRsh04[] = {"#had2220d7697503f5", "#h64d80497d80e9ea1", "#h602906f66099c94f",
    "#hbd5245dbc8982ab4", "#h6df3b87211c91bbe", nullptr};
static const char* const kHideEveningRsh07[] = {"#had2220d7697503f5", "#h602906f66099c94f", nullptr};
static const char* const kHideNightRsh00[] = {"#h9eaf41e4057a4805", "#had2220d7697503f5", nullptr};
static const char* const kHideNightRsh01[] = {"#h9eaf41e4057a4805", "#h09510ba35d37ace6", "#h64d80497d80e9ea1", "#had2220d7697503f5",
    "#h6137bf27a6df95b6", nullptr};
static const char* const kHideNightRsh02[] = {"#h9eaf41e4057a4805", "#h64d80497d80e9ea1", "#had2220d7697503f5", nullptr};
static const char* const kHideNightRsh03[] = {"#h9eaf41e4057a4805", "#h64d80497d80e9ea1", "#had2220d7697503f5", "#h40dd726c35e07c14", nullptr};
static const char* const kHideNightRsh04[] = {"#h9eaf41e4057a4805", "#h64d80497d80e9ea1", "#had2220d7697503f5", nullptr};
static const char* const kHideNightRsh07[] = {"#had2220d7697503f5", nullptr};
#else
#define REMAKE_RSH_HIDE(h)
#endif
static const char* const kKeepRsh00A[] = {"iwayama_4", "saboten_4", "sora_4", "yama_4", "s_zentai", "handoru_1",
    "handoru_2", "handoru_3", "w_tobira", nullptr};
static const char* const kKeepRsh00B[] = {"iwayama_4", "saboten_4", "sora_4", "yama_4", "s_zentai", "handoru_1",
    "handoru_2", "handoru_3", "w_tobira", nullptr};
static const char* const kKeepRsh00C[] = {"hosi_4", "s_yuka1", "mado_uturi_1", "mado_uturi_2", "handoru_1",
    "handoru_2", "handoru_3", "mado_uturi_3", "mado_uturi_4", "w_tobira", nullptr};
static const char* const kKeepRsh01A[] = {"haikei_3", "haikei_4", "yuka_3", "yuka_3_kami", "s_yuka", "e_tobira",
    "s_tobira", "tobira_3", "tobira_4", "w_tobira", nullptr};
static const char* const kKeepRsh01B[] = {"haikei_3", "haikei_4", "yuka_3", "s_yuka", "e_tobira", "s_tobira",
    "tobira_3", "tobira_4", "w_tobira", nullptr};
static const char* const kKeepRsh01C[] = {"haikei_3", "haikei_4", "mado_uturi_3", "mado_uturi_4", "s_yuka",
    "e_tobira", "s_tobira", "tobira_3", "tobira_4", "w_tobira", nullptr};
static const char* const kKeepRsh02A[] = {"haikei_3", "haikei_4", "haikei_5", "yuka_3", "yuka_5", "yuka_5_kami",
    "yuka_5_kami_2", "s_yuka", "s_yuka_simi", "e_tobira", "tobira_3", "tobira_4", "tobira_5", "w_tobira", nullptr};
static const char* const kKeepRsh02B[] = {"haikei_3", "haikei_4", "haikei_5", "yuka_3", "yuka_5", "s_yuka",
    "e_tobira", "tobira_3", "tobira_4", "tobira_5", "w_tobira", nullptr};
static const char* const kKeepRsh02C[] = {"haikei_3", "haikei_4", "haikei_5", "mado_3_uturu", "mado_4_uturu",
    "mado_5_uturu", "s_yuka", "shouten", "e_tobira", "tobira_3", "tobira_4", "tobira_5", "w_tobira", nullptr};
static const char* const kKeepRsh03A[] = {"iwayama_4", "saboten_4", "sora_4", "yama_4", "nabe", "sina_1", "sina_2",
    "sina_3", "sina_4", "sina_5", "sina_6", "omise_masuku", "omise_soto", "s_tobira_omise", "s_yuka", "s_yuka_simi",
    "tobira", nullptr};
static const char* const kKeepRsh03B[] = {"iwayama_4", "saboten_4", "sora_4", "yama_4", "nabe", "sina_1", "sina_2",
    "sina_3", "sina_4", "sina_5", "sina_6", "omise_masuku", "omise_soto", "s_tobira_omise", "s_yuka", "tobira",
    nullptr};
static const char* const kKeepRsh03C[] = {"hosi", "iwayama_4", "saboten_4", "yama_4", "nabe", "pCylinder21_q00204",
    "rousoku_2", "pCylinder21_q00231", "rousoku_1", "sina_1", "sina_2", "sina_3", "sina_4", "sina_5", "sina_6",
    "mado_uturi_1", "mado_uturi_2", "omise_masuku", "omise_soto", "s_tobira_omise", "mado_uturi_3", "mado_uturi_4",
    "shop_close_yuka1", "shop_open_yuka", "tobira", nullptr};
static const char* const kKeepRsh04A[] = {"haikei_3", "haikei_4", "haikei_5", "yuka_3", "yuka_5", "s_yuka",
    "e_tobira", "tobira_3", "tobira_4", "tobira_5", "w_tobira", nullptr};
static const char* const kKeepRsh04B[] = {"haikei_3", "haikei_4", "haikei_5", "yuka_3", "yuka_5", "s_yuka",
    "e_tobira", "tobira_3", "tobira_4", "tobira_5", "w_tobira", nullptr};
static const char* const kKeepRsh04C[] = {"haikei_3", "haikei_4", "haikei_5", "mado_uturi_2", "mado_uturi_1",
    "mado_uturi_3", "s_yuka", "e_tobira", "tobira_3", "tobira_4", "tobira_5", "w_tobira", nullptr};
static const char* const kKeepRsh05A[] = {"s_yuka", "e_tobira", nullptr};
static const char* const kKeepRsh07A[] = {"iwayama_4", "saboten_4", "sora_4", "yama_4", "w_tobira", nullptr};
static const char* const kKeepRsh07B[] = {"iwayama_4", "saboten_4", "sora_4", "yama_4", "w_tobira", nullptr};
static const char* const kKeepRsh07C[] = {"iwayama_4", "saboten_4", "yama_4", "mado_uturi_1", "mado_uturi_2",
    "mado_uturi_3", "mado_uturi_4", "w_tobira", nullptr};
/* rsh_06_a (the roof, the Smorg fight; writer): the remake's rsh_06 is the train alone (its bones: body, roof, frame,
 * supports, road, stars ...: no ground, rails or hills). The train stands still in this room: the slides of "train"
 * in rsh_06.c (hom_10_evt_resha_*, the -1500 of hom_10_init_evt) are hom_10's, a room of its own the remake has no
 * file for. Kept: the scrolled backdrop (haikei: iwayama, yama) and ground (jimen, with the rails senro and komono),
 * the wheels the scripts turn (sha_1..sha_6, evt_sharin) and their rods (bou_1..bou_4, evt_clank), the swaying lamp
 * (ranpu, evt_ramp) and the stars the scripts turn (hosi_*). The remake's records for those are left out: its wheels
 * and its background have no placed record, and its lamp
 * is ranpu's. GUESS: the giant Smorg's entrance hides the three rear cars and the rails for about three seconds
 * (evt_great_moamoa: group339-341, senro); the rails hide with the GameCube, but the remake's rear cars stay drawn
 * (their roof, frame and windows are shared pieces running the whole train, so no bone stands for one car). */
static const char* const kKeepRsh06A[] = {"haikei", "jimen", "sha_1", "sha_2", "sha_3", "sha_4", "sha_5", "sha_6",
    "bou_1", "bou_2", "bou_3", "bou_4", "ranpu", "hosi_center", "hosi_left", "hosi_right", nullptr};
static const char* const kClaimRsh06A[] = {"^#h16b0a5f78210e7b7", "^#h78b6a14153e6c025", "^#h7f684cf242b72138", nullptr};
#else
    {"rsh_00_a", "rsh_00", 9.77f, -194.5f, -0.4f, -95.8f, 0.0f, kKeepRsh00A, nullptr REMAKE_RSH_HIDE(kHideNoonRsh00)},
    {"rsh_00_b", "rsh_00", 9.77f, -194.5f, -0.4f, -95.8f, 0.0f, kKeepRsh00B, nullptr REMAKE_RSH_HIDE(kHideEveningRsh00)},
    {"rsh_00_c", "rsh_00", 9.77f, -194.5f, -0.4f, -95.8f, 0.0f, kKeepRsh00C, nullptr REMAKE_RSH_HIDE(kHideNightRsh00)},
    {"rsh_01_a", "rsh_01", 9.77f, -341.0f, 0.0f, -101.5f, 0.0f, kKeepRsh01A, nullptr REMAKE_RSH_HIDE(kHideNoonRsh01)},
    {"rsh_01_b", "rsh_01", 9.77f, -341.0f, 0.0f, -101.5f, 0.0f, kKeepRsh01B, nullptr REMAKE_RSH_HIDE(kHideEveningRsh01)},
    {"rsh_01_c", "rsh_01", 9.77f, -341.0f, 0.0f, -101.5f, 0.0f, kKeepRsh01C, nullptr REMAKE_RSH_HIDE(kHideNightRsh01)},
    {"rsh_02_a", "rsh_02", 9.82f, -344.0f, 0.0f, -102.5f, 0.0f, kKeepRsh02A, nullptr REMAKE_RSH_HIDE(kHideNoonRsh02)},
    {"rsh_02_b", "rsh_02", 9.82f, -344.0f, 0.0f, -102.5f, 0.0f, kKeepRsh02B, nullptr REMAKE_RSH_HIDE(kHideEveningRsh02)},
    {"rsh_02_c", "rsh_02", 9.82f, -344.0f, 0.0f, -102.5f, 0.0f, kKeepRsh02C, nullptr REMAKE_RSH_HIDE(kHideNightRsh02)},
    {"rsh_03_a", "rsh_03", 10.22f, 454.2f, 0.0f, -100.9f, 0.0f, kKeepRsh03A, nullptr REMAKE_RSH_HIDE(kHideNoonRsh03)},
    {"rsh_03_b", "rsh_03", 10.22f, 454.2f, 0.0f, -100.9f, 0.0f, kKeepRsh03B, nullptr REMAKE_RSH_HIDE(kHideEveningRsh03)},
    {"rsh_03_c", "rsh_03", 10.22f, 454.2f, 0.0f, -100.9f, 0.0f, kKeepRsh03C, nullptr REMAKE_RSH_HIDE(kHideNightRsh03)},
    {"rsh_04_a", "rsh_04", 9.87f, 345.7f, 0.0f, -98.8f, 0.0f, kKeepRsh04A, nullptr REMAKE_RSH_HIDE(kHideNoonRsh04)},
    {"rsh_04_b", "rsh_04", 9.87f, 345.7f, 0.0f, -98.8f, 0.0f, kKeepRsh04B, nullptr REMAKE_RSH_HIDE(kHideEveningRsh04)},
    {"rsh_04_c", "rsh_04", 9.87f, 345.7f, 0.0f, -98.8f, 0.0f, kKeepRsh04C, nullptr REMAKE_RSH_HIDE(kHideNightRsh04)},
    {"rsh_05_a", "rsh_05", 9.67f, 233.2f, 0.0f, -97.8f, 0.0f, kKeepRsh05A, nullptr REMAKE_RSH_HIDE(kHideNoonRsh05)},
    // rsh_06_a: the part matcher's vote (103 parts agree; the GameCube train -1940..770 over the remake's body
    // -1872..765, the rear car bodies group339-341 over the remake's car bodies to within 10)
    {"rsh_06_a", "rsh_06", 10.0f, -1900.0f, 140.0f, -20.0f, 0.0f, kKeepRsh06A, nullptr, nullptr, nullptr, kClaimRsh06A},
    {"rsh_07_a", "rsh_07", 9.77f, 194.5f, -0.4f, -95.8f, 0.0f, kKeepRsh07A, nullptr REMAKE_RSH_HIDE(kHideNoonRsh07)},
    {"rsh_07_b", "rsh_07", 9.77f, 194.5f, -0.4f, -95.8f, 0.0f, kKeepRsh07B, nullptr REMAKE_RSH_HIDE(kHideEveningRsh07)},
    {"rsh_07_c", "rsh_07", 9.77f, 194.5f, -0.4f, -95.8f, 0.0f, kKeepRsh07C, nullptr REMAKE_RSH_HIDE(kHideNightRsh07)},
#undef REMAKE_RSH_HIDE
#endif
