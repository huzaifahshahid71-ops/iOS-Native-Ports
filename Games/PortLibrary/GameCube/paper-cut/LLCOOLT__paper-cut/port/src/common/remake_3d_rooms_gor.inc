/* Remake maps: Rogueport (gor), remake_3d_rooms.inc's format (fields 10-12: hidden bones, links, claims).
 * Fits: the GameCube collision walls against the remake's drawn walls, top view, then the floors for the height
 * (R2's offline fitter). Keep lists: the parts the rooms' scripts hide, move, turn or recolour and the ones the
 * map's own animations move, when the remake doesn't draw them itself; then the GameCube parts neither the remake's
 * room mesh nor its own placed objects (item 10) draw. A part the scripts move whose remake bone is its own keeps
 * the GameCube's and hides that bone; a part the scripts only show and hide whose remake bone is its own is not
 * kept, and the bone follows it (links).
 * Not fitted: gor_11 (a sea view of the departure cutscene with no remake file). gor_10 and gor_12, the other sea
 * views (no collision to fit to), take the remake's own size: see their rows. gor_04's fit is a guess: the remake lengthened the platform; its floors match, its
 * exit stairs sit ~40 units east of the GameCube's.
 */
#if REMAKE_PASS == 1
static const char* const kKeepGor00[] = {
    // the scripts and map animations
    "S_mizu", "S_mizu_02",
    // drawn by neither the remake's room nor its placed objects
    "S_baket02", "S_baket03", "S_fune", "S_sanbashi", "gamen", "gor_hei", "ie_1_01", "ie_1_02", "pCone2_q00347",
    "pCylinder2_q00147", "pCylinder2_q00148", "sentakumono",
    // the Boat Mode rafts (gor_00.c's evt_map_entry_airport_harbor): the remake places its own from its scripts
    "S_Ship_Change01", "S_Ship_Change02",
    nullptr};
/* gor_00: the dock's cargo. tsumini (gor_00.c:5719-5727) hides S_ni_03 up to STORY_STG4_15_05 and S_ni_01 after;
 * the remake's first freight group stands where S_ni_01 is and its second (x -203..-19 z
 * -290..-133; S_ni_03 x -210..-20 z -300..-150) where S_ni_03 is: each follows its part (S_ni_03 no longer kept).
 * The harbour's two looks (sky, clouds, fence, flyers, ground, outer wall, soil; and the same
 * set in its second materials) lie on one another: our pick by story step is that the second is the ending's and
 * shows at STORY_STG8_END_AFTER_THE_BATTLE (402, the ED light state), the first at every other step. */
static const HideLink kLinksGor00[] = {
    {"S_ni_01", "#hc64015992b097030"}, {"S_ni_03", "#hb3fa608245c22c44"}, {"@story:402-402", "#hd173ed556d8cb08f"},
    {"@story!:402-402", "#hd173ee556d8cb242"}, {}};
// the remake's placed objects standing where the kept GameCube parts the scripts move or hide are
// (the ships: the GameCube's kept S_fune_a/b/c are Mario's arrival ship, Cortez's ship and the chapter-4 ship, each
// shown and moved by the scripts per story step; the remake's ShipCRTZ and ShipMRK, unscripted, drew docked in every
// step, both at once at the pier's end, over the GameCube's own (r60_gor gor_00 at 405). Now each follows its whole
// GameCube ship group (remake_3d.cpp's kGroupFollows: shown, hidden and moved with it, the group's parts not drawn);
// '^': claimed again only with $TTYD_REMAKE_GROUPFOLLOW=0.)
static const char* const kClaimGor00[] = {
    "#hb23323d55b538d32", "^#h23c053454985940c", "#h1d41dfcdd1a2f87f", "^#he9322e32d91c1e43", "#hffc0c1449470492c",
    "^#hd29bca925bf6508f", "^#h2386a4454954a568", "#hd4118e940bcf7297", nullptr};
static const char* const kKeepGor01[] = {
    // the scripts and map animations
    "S_dai", "S_goki_01", "S_goki_02", "S_ie_01_naka", "S_ie_01_soto", "S_roten",
    // drawn by neither the remake's room nor its placed objects
    "S_ie_02", "S_ie_03", "S_ie_04", "group23174", "pCube164_q00206", "pCube165_q00181", "pCube65_q00226",
    "pCube65_q00228", "pCube67_q00231", "pCylinder2_q00162", "pPlane357_q00163", "polySurface934_q00071",
    "polySurface935_q00072",
    nullptr};
// gor_01's two cockroaches (S_goki_01/02, scuttled around by the scripts' trans/rotate): the remake has the bug as
// a model of its own with no placed record; drawn on each GameCube part at the room's scale (0.1: the part's own
// matrix carries the map's 10x draw, as every other swap row's; at 0 they stood ten times too big, a giant red
// cut-out over the fence, Thor playtest 3). Facing GUESS for the judge
static const Swap kSwapGor01[] = {
    {"S_goki_01", "mobj/gor/#h9b3d1bd2dbc1845b", "", 0.1f, 0.0f, 0.0f},
    {"S_goki_02", "mobj/gor/#h9b3d1bd2dbc1845b", "", 0.1f, 0.0f, 0.0f},
    {}};
// gor_02's two (the same S_goki_01/02 under S_goki, ms01 audit #7: drawn GameCube): the same bug model
static const Swap kSwapGor02[] = {
    {"S_goki_01", "mobj/gor/#h9b3d1bd2dbc1845b", "", 0.1f, 0.0f, 0.0f},
    {"S_goki_02", "mobj/gor/#h9b3d1bd2dbc1845b", "", 0.1f, 0.0f, 0.0f},
    {}};
static const HideLink kLinksGor01[] = {
    {"S_gai_kabe_k", "#h1b8bf1dbc353aee1"}, {"S_gai_kabe_k_01", "#h61a2cfb369341140"}, {}};
// the remake's placed objects standing where the kept GameCube parts the scripts move or hide are
static const char* const kClaimGor01[] = {
    "#h34caff976047a854", "#ha659dfe2df7e912d", "#hd214011371e7a195", "#habd0166214d34688",
    "#hb8f5f36dc55c05e9", "#h53d3bb91994e59d5", nullptr};
static const char* const kKeepGor02[] = {
    // the scripts and map animations
    "S_gai_kabe_mae", "S_goki_01", "S_goki_02", "S_ie_01", "S_ie_06_naka", "S_ie_06_soto", "S_sanbashi_01",
    "S_sanbashi_02",
    // drawn by neither the remake's room nor its placed objects
    "S_fream", "S_ie_02", "S_ie_03", "S_ie_04", "S_ie_05", "S_para", "S_saku05", "pCylinder2_q00156",
    "pCylinder2_q00160", "pPlane373_q00216", "polySurface1127_q00567", "polySurface1234_q00595",
    nullptr};
// (the remake's back wall bone is no longer hidden: it is the back wall and tower behind the canal bridge, x 275..596 z -587..-272, where
// the GameCube's S_gai_kabe back wall (not kept) stands. Hidden, the starry sky showed through the gap in r60_gor's
// gor_02 east and back views at story 20 and 405; o21's reference renders show it whole with the bone drawn)
static const char* const kHideGor02[] = {
    "#h4569a5b84032afca", "#hd39e5f6cba45c3ef", nullptr};
static const HideLink kLinksGor02[] = {
    {"S_saku04", "#hf26c63d9a5af5e49"}, {}};
// the remake's placed objects standing where the kept GameCube parts the scripts move or hide are
static const char* const kClaimGor02[] = {
    "#h3070953d0271bbc6", "#h1606874635310673", "#h16068b4635310d3f", "#h3d2278798dc1867d",
    "#h84ea4f77e90f1562", "#hcf33b0ad41fbd8f3", "#h73cabfad9f35d6e5", "#h5ecbd4b55f526443", "#hdc3af9b844449ddb",
    "#hb39fb59501b19b1a", "#h22271edfab1f4884", "#hfd8f064445ea51f0", nullptr};
// gor_03: the alley's bombable wall, gon_07's way (mapping audit, 2026-11-16): the remake drew Before, After and its
// paper piece at once beside the kept GameCube wall. Its Before/After states now follow S_ana_before/S_ana_after_01
// (same place: x -600..-527), its piece is hidden, and the GameCube's wall and patch S_ana_before1 are no longer kept
// (the remake's Before wall is whole under the piece; the paper tear still draws the GameCube's part offscreen).
static const char* const kHideGor03[] = {"#h6c8345c165fe4851", nullptr};
static const HideLink kLinksGor03[] = {{"S_ana_before", "#h9f508e8720b2689b"}, {"S_ana_after_01", "#h198ead69744ac09a"}, {}};
static const char* const kKeepGor03[] = {
    // the scripts and map animations
    "S_bero_n", "S_kou_kusas01", "S_kou_kusas02", "S_kou_kusas03",
    "pPlane27_q00671",
    // drawn by neither the remake's room nor its placed objects
    "A_i02_F_teble_01", "A_i02_F_teble_02", "S_i02_F_teble_01", "S_i02_F_teble_02", "S_ie_01", "S_ie_02", "S_ie_03",
    "S_ie_04", "gasutou_04", "group23173", "pCube41_q00232", "pCube41_q00233", "pCube41_q00234", "pCube8_q00667",
    "pPlane3_q00235", "pPlane4_q00236",
    nullptr};
// the remake's placed objects standing where the kept GameCube parts the scripts move or hide are
static const char* const kClaimGor03[] = {
    "#hcd41da5968955997", "#h2e423b71f81386ce", "#h56ee7763ec22eafe", "#hf6b0cf6b4043af30",
    "#hf6b0d26b4043b449", "#hb329224156833a25", "#h14984ab24906c85d", "#hc5bb9a51c01ff46b", "#h7ff33efa9d044631",
    "#h73f9a1f803a318d2", "#hf860080eb2a95b1d", "#hf1828385ea6aaf6b", nullptr};
static const char* const kKeepGor04[] = {
    // the scripts and map animations
    "group595", "train",
    // (S_bnt dropped 11-20: the GameCube building front drew as a black block over the remake's own white building
    // at the station's left, gor_04 exit2-4; TTYD_REMAKE_KEEPDROP=S_bnt alone showed the remake's)
    // drawn by neither the remake's room nor its placed objects
    "A_gakugaku_atari", "S_gaitou", "S_ground_sok", "S_hai", "S_hom_02", "S_hyou_01", "S_hyou_02",
    "S_hyou_03", "S_hyou_04", "S_hyou_05", "S_hyou_06", "S_hyou_07", "pPlane501_q00156", "pPlane501_q00164",
    "pPlane501_q00165", "polySurface144_q00107", "polySurface144_q00108", "polySurface844_q00117",
    "polySurface867_q00024",
    nullptr};
// the remake's placed objects standing where the kept GameCube parts the scripts move or hide are. The train
// ("^": claimed only while it follows no group): the remake's train and its door follow the GameCube's
// "train" group (kGroupFollows). Their twins at the same place need no claim: neither draws at rest
// (mapping #7: the hand claims are gone). $TTYD_REMAKE_TRAINFOLLOW=0: the two claimed, the GameCube's train
static const char* const kClaimGor04[] = {"^#hfd1d3caa42ddfc37", "^#hb43e4586f3c74294", nullptr};
// gor_10 (the arrival sea view): the scripts only hide the town's train, ship and blimp (the waking-up scene). The
// remake's own stand in for them and hide with them: the train a bone of its room (shown while densha
// is), the ship and the blimp its records, which follow the kept GameCube groups
// (remake_3d.cpp's kGroupFollows: shown and hidden with them, the groups' parts not drawn)
static const char* const kKeepGor10[] = {"marukongou", "pukupuku", nullptr};
static const HideLink kLinksGor10[] = {{"densha", "#h9e4a2ae6e0eba03f"}, {}};
#else
    {"gor_00", "gor_00", 9.975f, 0.9f, 15.4f, 229.7f, 1.0f, kKeepGor00, nullptr, nullptr, kLinksGor00, kClaimGor00},
    // gor_01: ty 0 (was 2.9, the offline floor fit's median): the drawn plaza ground stood 2.9 over the
    // GameCube floor everywhere Mario walks (TTYD_REMAKE_FEETLOG, the spawn walk), so his feet sank into it
    {"gor_01", "gor_01", 10.118f, 8.7f, 0.0f, 558.8f, 0.0f, kKeepGor01, kSwapGor01, nullptr, kLinksGor01, kClaimGor01},
    {"gor_02", "gor_02", 9.835f, -515.1f, 0.0f, 2.9f, 0.0f, kKeepGor02, kSwapGor02, kHideGor02, kLinksGor02, kClaimGor02},
    {"gor_03", "gor_03", 10.0f, 526.4f, -10.0f, 43.7f, 0.7f, kKeepGor03, nullptr, kHideGor03, kLinksGor03, kClaimGor03},
    {"gor_04", "gor_04", 10.783f, 180.1f, 0.0f, 128.8f, 0.0f, kKeepGor04, nullptr, nullptr, nullptr, kClaimGor04},
    // gor_10 / gor_12, the sea views (review writer): scale 10 and no move, the remake's own size, as the other rooms.
    // Scale 1 (writer D, the town's coverage of the GameCube's miniature town) drew both wrong (a verifier):
    // the remake's camera curve shrank with the room, so gor_12's camera sat inside the GameCube's Mario
    // and Goombella, and gor_10's near sea never
    // loaded, a blue void behind the letter. The remake's town stands ten times farther than the GameCube's miniature
    // and fills the same view from its own camera
    // ON again (mapping #14 11-19): the dark seas and black sky were the fog (render #13b: the remake's
    // fog laid over in HDR with its curve); with it the harbour town shows lit in both
    {"gor_10", "gor_10", 10.0f, 0.0f, 0.0f, 0.0f, 0.0f, kKeepGor10, nullptr, nullptr, kLinksGor10, nullptr},
    {"gor_12", "gor_12", 10.0f, 0.0f, 0.0f, 0.0f, 0.0f, nullptr, nullptr, nullptr, nullptr, nullptr},
#endif
