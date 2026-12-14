/* Remake maps: Keelhaul Key (muj), remake_3d_rooms.inc's format. Fitted offline (R5): the remake's walkable
 * floors laid on the GameCube's collision floors (top-down cells, every level), scale 10 throughout, checked
 * against the exits. Keep lists: what rels/muj/src's scripts move, turn, hide, recolour or animate, and
 * the trees, grass and parts their tables name. hide: the remake's copy of a kept part; links: the remake's
 * story-state parts shown while the GameCube's would be; claims: the remake's placed objects (data_Mobj) a kept
 * part stands for (trees, bushes, bridges, doors, barrels, the shop and inn). No row: stays the GameCube's. */
#if REMAKE_PASS == 1
/* muj_00: S_iwa_after (the paper flaps round the blown-open cave mouth, pera01..11 at z -143, each with an
 * untextured lambert1 back "u") is no longer kept: the remake's rocks have the opening at every state, and the kept
 * flaps drew as white zig-zag notches down both sides of it (r60_matbake muj_00_spawn_ref3). S_iwa_before, the wall
 * before it opens, stays kept. A/B: TTYD_REMAKE_KEEPMORE=S_iwa_after. */
static const char* const kKeepMuj00[] = {"S_ana_after", "S_ana_before", "S_b", "S_bero_n", "S_bero_n1", "S_c",
    "S_hai", "S_iwa_before", "S_mizu_00", "S_mizu_01", "S_mizu_02", "S_mizu_04", "S_mizu_06", nullptr};
static const HideLink kLinkMuj00[] = {
    {"S_hasi", "Board"},
    {"S_iwa_s011", "#hcd1b5fa7e39c0600"},
    {}};
static const char* const kClaimMuj00[] = {"#h5fe95ac710ef4859", nullptr};
static const char* const kKeepMuj01[] = {"S_hata01", "S_hata02", "S_item_01", "S_item_02", "S_item_03", "S_item_04",
    "S_item_05", "S_item_06", "S_mise", "S_mise_hasi04", "S_mise_hasi05", "S_mise_kan", "S_mizu01", "S_mizu02",
    "S_takibi_ykn02", "S_yado", "S_yado_in", "pPlane1_q00027", nullptr};
static const char* const kClaimMuj01[] = {"#hb5d8fe825fffdb3e", "#hf572309c06de744e", "#had0e90ab8a8ff2bb", "#he55bd30e4d8d9a69",
    "#hddcd1e21f0287b15", "#hcbad02ddfd9d99f4", "#hcbad05ddfd9d9f0d", "#hcbad04ddfd9d9d5a", nullptr};
static const char* const kKeepMuj02[] = {"S_dakan", "S_kuwa_move_02", "S_kuwa_move_03", "S_kuwa_move_04",
    "S_kuwa_move_05", "S_kuwa_move_06", "treeA_01_ha", "treeA_01_m", "treeA_02_ha", "treeA_02_m", "treeB_01_ha",
    "treeB_01_m", "treeB_02_ha", "treeB_02_m", "treeB_03_ha", "treeB_03_m", "treeB_04_ha", "treeB_04_m", nullptr};
static const char* const kClaimMuj02[] = {"#h10a6e3cb871ee0f1", "#h09582acb835d9796", "#h095829cb835d95e3", "#h095828cb835d9430",
    "#hf92f1ab0b1db9219", "#hf92f17b0b1db8d00", "#h63109f30af8a9743", "#h6310a030af8a98f6", "#h6310a130af8a9aa9", "#h6310a230af8a9c5c", "#h6310a330af8a9e0f",
    nullptr};
static const char* const kKeepMuj03[] = {"S_kuwa_move_01", "S_kuwa_move_03", "S_kuwa_move_04", "S_kuwa_move_05",
    "S_kuwa_move_06", "S_kuwa_move_07", "S_kuwa_move_08", "treeA_01_ha", "treeA_01_m", "treeA_02_ha", "treeA_02_m",
    "treeA_03_ha", "treeA_03_m", "treeA_04_ha", "treeA_04_m", nullptr};
static const char* const kClaimMuj03[] = {"#h095829cb835d95e3", "#hdae1198c856ef5a6", "#hf92f1ab0b1db9219", "#hf92f17b0b1db8d00",
    "#h63109f30af8a9743", "#h6310a030af8a98f6", "#h6310a130af8a9aa9", "#h6310a230af8a9c5c", "#h6310a330af8a9e0f", nullptr};
static const char* const kKeepMuj04[] = {"S_hai_mizu", "S_hasi01", "S_hasi02", "S_hasi03", "S_hasi04", "S_hasi05",
    "S_hasi06", "S_hasi07", "S_hasi08", "S_hasi09", "S_hasi10", "S_hasi12", "S_hasi13", "S_hasi14", "S_hasi15",
    "S_hasi16", "S_hasi17", "S_kuwa_move_02", "S_kuwa_move_03", "S_kuwa_move_04", "S_miz_01", "S_miz_02", "S_yasi_ki",
    "S_yasi_mi01", "S_yasi_mi02", "treeA_02_ha", "treeA_02_m", "treeA_04_ha", "treeA_04_m", nullptr};
static const char* const kClaimMuj04[] = {"#h894454b072a95cb1", "#hfadf80e96b38a448", "#hfadf83e96b38a961",
    "#h7ca089146b700902", "#h7ca088146b70074f", "#h7ca087146b70059c", "#h7ca086146b7003e9", "#h7ca085146b700236", "#h7ca084146b700083",
    "#h7ca083146b6ffed0", "#h7ca092146b70184d", "#h7ca091146b70169a", "#h34d21fb28f5f9ff6", "#h34d220b28f5fa1a9",
    "#h34d21db28f5f9c90", "#h34d21eb28f5f9e43", "#h34d223b28f5fa6c2", "#h34d224b28f5fa875", "#h34d221b28f5fa35c",
    "#h34d222b28f5fa50f", "#h912f8a44c2b5400f", "#h912f8944c2b53e5c", "#hdae1198c856ef5a6", "#hf92f1ab0b1db9219", "#h63109f30af8a9743",
    "#h6310a030af8a98f6", "#h6310a130af8a9aa9", nullptr};
static const char* const kKeepMuj05[] = {"S_dkr_iwa", "S_dkr_iwa02", "S_dkr_iwa_futa02", "S_dokuro_iwa",
    "S_hige_iwa02_me", "S_hige_iwa03_me", "S_jel", "S_kuwa_move_01", "S_kuwa_move_02", "S_kuwa_move_03",
    "S_kuwa_move_04", "S_kuwa_move_05", "S_kuwa_move_06", "S_kuwa_move_07", "S_treeA_05", "treeA_01_ha", "treeA_01_m",
    "treeA_02_ha", "treeA_02_m", "treeA_03_ha", "treeA_03_m", "treeA_04_ha", "treeA_04_m", "treeA_05_ha_01",
    "treeA_05_ha_02", "treeA_05_ha_03", "treeA_05_ha_04", "treeA_05_ha_05", "treeA_05_ha_06", "treeA_05_ha_07",
    "treeB_03_ha", "treeB_03_m", nullptr};
static const char* const kClaimMuj05[] = {"#h63109f30af8a9743", "#h6310a030af8a98f6", "#h6310a130af8a9aa9", "#h6310a230af8a9c5c",
    "#h6310a330af8a9e0f", "#h6310a430af8a9fc2", "#h6310a530af8aa175", "#he8054cb0a82eddcf", "#hf2ba01b0aed3495e", "#hf2ba00b0aed347ab", "#hdae11b8c856ef90c",
    nullptr};
static const char* const kKeepMuj10[] = {"S_10_sui02_01", "S_10_sui02_02", "S_b", "S_b_doa", "S_hasi_m",
    "S_hasi_rope01", "S_hasi_rope02", "S_hasi_zan", "s10_sui01", "s10_sui02", nullptr};
static const char* const kClaimMuj10[] = {"#h912c0744c2b22b9f", "#h912c0844c2b22d52", "#hd29bca925bf6508f", nullptr};
static const char* const kKeepMuj11[] = {"S_doa_l", "S_doa_r", nullptr};
static const char* const kHideMuj11[] = {"#h859a761e0f4d275f", "#hf153706623884c25", nullptr};
static const char* const kClaimMuj11[] = {"#hd509f4b2438b32da", "#hd509f3b2438b3127", nullptr};
static const char* const kKeepMuj12[] = {"S_doa", "S_kabe_r", "S_t_doa02", "S_t_doa03", nullptr};
static const char* const kClaimMuj12[] = {"#h4a556872255ece0f", "#hd29bca925bf6508f", nullptr};
/* muj_05: the skull rock. muj_05.c:1164-1198 breaks S_dokuro_iwa (kept) with the bomb-wall paper effect and hides it;
 * the GameCube draws no rubble after (no part is shown then). The remake's rubble group drew at rest beside the
 * kept rock: hidden, which matches the GameCube in both states. A GUESS that the
 * GameCube's room mesh has no rubble of its own there. */
static const char* const kHideMuj05[] = {"#h7effbe4f8b6c24cf", nullptr};
// muj_20 / muj_21 (the voyage and the sunrise, review writer): the remake's rooms are sea decals; its sea, sky,
// clouds, horizon, sun and moon are placed records. The GameCube ship stays (the scripts rock and sail it): in muj_20
// it stands for the remake's ship record, left out (the scripts rock it, hide it and sail it); muj_21 places no ship of the remake's. The GameCube's backdrop layers,
// sea foam and glare give way to the remake's sky and sea (remake_part_rules_mz.inc)
static const char* const kKeepMuj20[] = {"S_fune_m", "S_a1", "S_b", "S_b_02_hata", "S_f_drin", "S_f_en01", "S_f_wa_l",
    "S_f_wa_r", "S_fne_nami", "S_skr", nullptr};
// ("^Name" with no kGroupFollows row: a hard claim, the record left out; a plain claim would draw it where placed
// whenever it covers none of the kept parts)
static const char* const kClaimMuj20[] = {"^#h2386a4454954a568", nullptr};
static const char* const kKeepMuj21[] = {"S_fune_m", "S_f_wa", nullptr};
#else
    // muj_00: bridge and the hole's rock linked; Star-piece flip floor S_ground not kept
    {"muj_00", "muj_00", 10.0f, 1408.9f, 35.0f, -2.8f, 0.0f, kKeepMuj00, nullptr, nullptr, kLinkMuj00, kClaimMuj00},
    {"muj_01", "muj_01", 10.0f, -439.6f, -0.5f, -17.0f, 0.0f, kKeepMuj01, nullptr, nullptr, nullptr, kClaimMuj01},
    {"muj_02", "muj_02", 10.0f, -550.0f, 0.0f, -2.6f, 0.0f, kKeepMuj02, nullptr, nullptr, nullptr, kClaimMuj02},
    {"muj_03", "muj_03", 10.0f, -547.9f, 0.0f, -2.9f, 0.0f, kKeepMuj03, nullptr, nullptr, nullptr, kClaimMuj03},
    {"muj_04", "muj_04", 10.0f, -463.8f, 150.0f, -0.7f, 0.0f, kKeepMuj04, nullptr, nullptr, nullptr, kClaimMuj04},
    {"muj_05", "muj_05", 10.0f, -549.9f, 25.0f, -4.3f, 0.0f, kKeepMuj05, nullptr, kHideMuj05, nullptr, kClaimMuj05},
    // muj_10: ty from the main dock (25); the east platform sits 25 higher in the remake
    {"muj_10", "muj_10", 10.0f, -450.0f, 25.0f, -1.0f, 0.0f, kKeepMuj10, nullptr, nullptr, nullptr, kClaimMuj10},
    // muj_11: doors kept; the east door's ornaments hidden (they'd float when it opens)
    {"muj_11", "muj_11", 10.0f, -44.6f, 0.0f, -8.4f, 0.0f, kKeepMuj11, nullptr, kHideMuj11, nullptr, kClaimMuj11},
    {"muj_12", "muj_12", 10.0f, -144.4f, 0.0f, 6.2f, 0.0f, kKeepMuj12, nullptr, nullptr, nullptr, kClaimMuj12},
    // muj_20 / muj_21: no move, scale 10: the GameCube ship over the remake's ship record (65% of its box shared),
    // the sea at y 0 under the GameCube's at 10
    {"muj_20", "muj_20", 10.0f, 0.0f, 0.0f, 0.0f, 0.0f, kKeepMuj20, nullptr, nullptr, nullptr, kClaimMuj20},
    {"muj_21", "muj_21", 10.0f, 0.0f, 0.0f, 0.0f, 0.0f, kKeepMuj21, nullptr, nullptr, nullptr, nullptr},
#endif
