/* Remake models, the files no packet had rowed (the C3 packet of REMAKE_EVERYTHING.md): GameCube model files to the
 * remake's models, names and numbers only. Included once above kRemakeChars (its alias arrays); REMAKE_ROWS_C3 goes
 * inside the table. Sources: the remake's own model tables (battle, NPC and player: the GameCube file or name -> the
 * remake model and animation), else the animation's letter and length against the remake clip's (a "?" marks those
 * guesses). fit 1.0 rows are guesses to judge on stills.
 *
 * c_fireber (las_04's fire bar, one pose per ball) and c_p_peach (nok_00's Peach poster) are rowed to the remake's
 * mobjs (the fire ball: 4 x 3.9 x 4, clip C1; the poster: rolled C1, unrolling, open C2), sized as characters are
 * (kFitHeight). The poster, once hung, is drawn by nok_00's draw_poster through the GameCube shape
 * on Koopa A's locator7: that part stays GameCube.
 *
 * Kept GameCube here, with the reason:
 *   c_bomhey_h / c_bomhey_m (the Tattle Log's unused Hyper / Ultra Bob-ombs): no remake model of them
 *   c_kabe / c_ten / c_o (aji battles): not model files (battle stage parts; remake_3d_stages.inc pairs c_o)
 *   hoshi (npcdrv's stand-in star), hoshi_2 (msgdrv's key-wait star): no 3D counterpart; the balloon's next mark
 *     is 2D, packet U3
 *   d_mario's 16 (no code plays its Z_16 / W_16 / R_16) */

// the 8-bit Mario and partners (d_mario: the Famicom pipe's party, the Start menu's party page, aji_09): one
// GameCube file holds them all, numbered (party_data.c partyDotPoseTbl / yoshiDotPoseTbl, mario.c dotMarioPose):
// 1 Mario, 2 Goombella, 3 Koops, 4 Flurrie, 5-11 Yoshi's seven colours, 12 Vivian, 13 Bobbery, 14 Ms. Mowz; each is
// a remake 8-bit model, rowed by the whole animation name (charRow's exact rows).
// Mario's Emblem colours (mario.c dotMarioPose rows 1-3 by marioGetColor 1 L, 2 W, 3 both; win_badge.c's 8-bit
// preview the same): Z_15 / S_2 / W_15 / R_15 / U_2 / J_2, then 17 / 3 and 18 / 4, the same six poses as Z_1 / S_1 /
// W_1 / R_1 / U_1 / J_1, so the same clips (stop, stay, walk, run, turn, jump). Their colour: the Emblem's texture set
// (MAR.L / MAR.W / MAR.WL) first, then the 8-bit model's own, as Emblem Mario's rows do
static const AnimAlias kAnimsDot[] = {
    {"Z_1", "#hc08da950d1a4aa68"}, {"S_1", "N_WaitA1"}, {"W_1", "#h83f8958fca94a795"}, {"R_1", "#h7e2726eb49dfb9fd"},
    {"U_1", "#hf112355d6176bcab"}, /* ? (0 frames; TurnA1 1) */
    {"J_1", "N_JumpA1"},
#define REMAKE_DOT_MARIO_ALIASES(n, k) {"Z_" #n, "#hc08da950d1a4aa68"}, {"S_" #k, "N_WaitA1"}, {"W_" #n, "#h83f8958fca94a795"}, \
    {"R_" #n, "#h7e2726eb49dfb9fd"}, {"U_" #k, "#hf112355d6176bcab"}, {"J_" #k, "N_JumpA1"},
    REMAKE_DOT_MARIO_ALIASES(15, 2) REMAKE_DOT_MARIO_ALIASES(17, 3) REMAKE_DOT_MARIO_ALIASES(18, 4)
#undef REMAKE_DOT_MARIO_ALIASES
#define REMAKE_DOT_ALIASES(n) {"Z_" #n, "#hc08da950d1a4aa68"}, {"W_" #n, "#h83f8958fca94a795"}, {"R_" #n, "#h7e2726eb49dfb9fd"},
    REMAKE_DOT_ALIASES(2) REMAKE_DOT_ALIASES(3) REMAKE_DOT_ALIASES(4) REMAKE_DOT_ALIASES(5) REMAKE_DOT_ALIASES(6)
    REMAKE_DOT_ALIASES(7) REMAKE_DOT_ALIASES(8) REMAKE_DOT_ALIASES(9) REMAKE_DOT_ALIASES(10) REMAKE_DOT_ALIASES(11)
    REMAKE_DOT_ALIASES(12) REMAKE_DOT_ALIASES(13) REMAKE_DOT_ALIASES(14)
#undef REMAKE_DOT_ALIASES
};

// Bowser in the side-view stages (c_koopa2, mario.c: kpa's view type 2): the remake's side-view Bowser. Where its
// table names a clip this model hasn't, the clip of the same length here
static const AnimAlias kAnims_c_koopa2[] = {
    {"KPA2_Z_1", "#hc08da950d1a4aa68"},   /* ? (its table's clip is not in this model) */
    {"KPA2_S_1", "#h9d6d307754b26719"},
    {"KPA2_W_1", "#h83f2098fca8f4e03"},
    {"KPA2_R_1", "#h7e241eeb49dd768e"},
    {"KPA2_J_1A", "#hdab0e2b2c1d054c3"},
    {"KPA2_J_1B", "#hdab0e3b2c1d05676"},
    {"KPA2_J_1C", "#hdabaf5b2c1d8c991"},  /* ? (its table's clip is not in this model) */
    {"KPA2_A_1A", "#hc8b71f4802f5007c"}, /* ? (its table's clips are not in this model; A1..A4 are 6, 8, 12, 6 frames as the GameCube's) */
    {"KPA2_A_1B", "#hc8b7224802f50595"},
    {"KPA2_A_1C", "#hc8b7214802f503e2"},
    {"KPA2_A_1D", "#hc8b71c4802f4fb63"},
    {"KPA2_D_1", "#h4beebfd0860d9b79"}, /* ? (its table's clip is not in this model; 10 frames both) */
    {"KPA2_D_2", "#h4beebfd0860d9b79"}, /* ? (its table's clip is not in this model) */
    {"KPA2_T_1", "#h921883e15ad2d995"},  /* ? (its table's clip is not in this model; 12 frames) */
    {"KPA2_Y_1", "#h920e90e15aca9b27"},
    {"KPA2_I_1", "#h921883e15ad2d995"},  /* ? (its table's clip is not in this model) */
    {"KPA2_D_3", "#h4c0647d086216172"}, /* ? (its table's clip is not in this model) */
    {"KPA2_D_4", "#h4c0647d086216172"},
    {"KPA2_Z_2", "#hdabaf5b2c1d8c991"},   /* ? (its table's clip is not in this model; 8 frames) */
    {"KPA2_W_2", "#h8409918fcaa313fc"},
    {"KPA2_G_1", "#hc0943550d1aa03fa"},
};

// Ta-kun (c_ta-kun) and the 2D Goomba (c_kuri_kn): their npc_data slots to the remake's NPC states
static const AnimAlias kAnims_c_ta_kun[] = {
    {"Z_1", "#hc08da950d1a4aa68"}, {"S_1", "N_WaitA1"}, {"W_1", "#h83f8958fca94a795"}, {"R_1", "#h7e2726eb49dfb9fd"}, {"T_1", "#hcb7eb337fbb35a1a"},
};
// the 2D Goomba's file has plain names (Z_1 S_1 W_1 R_1 D_1) that no Goomba table names (they fell to the stand-in
// by letter): npc_data's slots (stop Z_1, stay S_1, walk W_1, run R_1, damage D_1) to the remake's states of the
// same words
static const AnimAlias kAnims_c_kuri_kn[] = {
    {"Z_1", "#hc08da950d1a4aa68"}, {"S_1", "N_WaitA1"}, {"W_1", "#h83f8958fca94a795"}, {"R_1", "#h7e2726eb49dfb9fd"}, {"D_1", "#h4beebfd0860d9b79"},
};

// las_04's fire bar balls (c_fireber: FRB_Z_1 2 frames, FRB_S_1 40 looping): the remake's one-clip fire ball
static const AnimAlias kAnims_c_fireber[] = {
    {"FRB_Z_1", "C1"}, {"FRB_S_1", "C1"},
};
// nok_00's Peach poster (c_p_peach: Z_1 rolled, A_1 45 frames unrolling as Koopa A hangs it, Z_2 hung): the
// remake's roll states
static const AnimAlias kAnims_c_p_peach[] = {
    {"Z_1", "C1"},         /* ? (rolled) */
    {"A_1", "#h4126fdbb6b9daef7"}, /* ? */
    {"Z_2", "C2"},         /* ? (open) */
};

// Koops in his shell in battle (c_koura: unit_koura, Shell Shield's and the shell moves' unit): the remake Koops' shell clips
static const AnimAlias kAnims_c_koura[] = {
    {"PKO_H_1", "#had99b3085d100f9c"}, {"PKO_H_2", "#had5b23f6d2d0d84f"},  {"PKO_S_1", "#h3273b0747361d0df"},
    {"PKO_S_2", "#h3273b1747361d292"},  {"PKO_S_3", "#h3273b2747361d445"},  {"PKO_Z_1", "#ha461ef6d5f78ec1a"},
    {"PKO_Z_2", "#ha461ee6d5f78ea67"},  {"PKO_Z_3", "#ha461ed6d5f78e8b4"},  {"PKO_D_1", "#hb5acafd9de69459f"},
    {"PKO_D_2", "#hb5acb0d9de694752"}, {"PKO_D_3", "#hb5acb1d9de694905"}, {"PKO_F_1", "#ha96fb3fce77ebe6b"},
    {"#h459587ba71ede9b0", "#h3273ab747361c860"},  {"#h806328ba92b7d903", "#ha461ec6d5f78e701"},  {"#hfa3d6abad7e6d169", "#hb5acaad9de693d20"},
};

// Yoshi's eggs (c_tamago, unit_party_yoshi's Egg Barrage)
static const AnimAlias kAnims_c_tamago[] = {
    {"CHU_C_1", "#hc08da950d1a4aa68"}, {"CHU_C_2", "#hc0869d50d19e7756"}, {"CHU_C_3", "#hc0831950d19b6133"},
};

// Bobbery's bombs (c_bakudan: unit_bomzou): the remake Bobbery's bomb clips
static const AnimAlias kAnims_c_bakudan[] = {
    {"Z_1", "#h83dde8408e171752"}, /* (the table's "stand") */
    {"B_1", "#h83dde7408e17159f"}, {"B_2", "#h83dde8408e171752"}, {"B_3", "#h83dde9408e171905"}, {"B_4", "#h83dde2408e170d20"},
    {"B_5", "#h83dde2408e170d20"}, /* ? (12 frames as B_4) */
};

// the 2D Blooper (c_geso_kn): the remake's 2D Blooper
static const AnimAlias kAnims_c_geso_kn[] = {
    {"Z_1", "#hc08da950d1a4aa68"}, {"S_1", "N_WaitA1"}, {"A_1", "#hc8b71f4802f5007c"}, {"D_1", "#h4beebfd0860d9b79"},
};

// Gazigazi (c_gazigazi: the Dark Puff's / Ruff Puff's helper in battle, aji_11, end_00's credits)
static const AnimAlias kAnims_c_gazigazi[] = {
    {"GAZ_Z_1", "#hc08da950d1a4aa68"}, {"GAZ_S_1", "N_WaitA1"}, {"GAZ_A_1", "#hc8b71f4802f5007c"},
};

// Hooktail flying (c_gonbaba2) and her shadow (c_gonbaba3)
static const AnimAlias kAnims_c_gonbaba2[] = {
    {"GNB_F_1", "#h97c30f4ae10cb7c5"},
};
static const AnimAlias kAnims_c_gonbaba3[] = {
    {"GNB_k_1", "#h97c30f4ae10cb7c5"},
};

// the field Blooper (c_gesso4, npc_data's Blooper and its tentacle): the remake Blooper's, by length
static const AnimAlias kAnims_c_gesso4[] = {
    {"GSO_Z_1", "#hc08da950d1a4aa68"},
    {"GSO_S_1", "N_WaitB1"},  /* ? (240 frames both) */
    {"GSO_D_1", "#h4be147d086024535"}, /* ? (6) */
    {"GSO_H_1", "#h43ab679772e23ed8"},  /* ? (51) */
    {"GSO_K_1", "#h109de9138c1828ff"},  /* ? */
    {"GSO_O_1", "#hbeaa317873206a24"},  /* ? (20) */
    {"GSO_O_2", "#hbeaa347873206f3d"},  /* ? (100) */
    {"GSO_E_1", "#h1cab5b69a3772fbc"}, /* ? (12) */
    {"GSO_E_2", "#h1cab5e69a37734d5"}, /* ? (8) */
};

// Magnus von Grapple in the field (c_mb_robo_1a: mri_01, end_00's credits): the remake Magnus's, by length and his
// battle file
static const AnimAlias kAnims_c_mb_robo_1a[] = {
    {"Z_1", "#hc08da950d1a4aa68"},
    {"R_1", "#h7e2726eb49dfb9fd"},
    {"S_1", "N_WaitA1"},
    {"T_1", "#hcb7eb337fbb35a1a"},
    {"S_2", "#hc0869d50d19e7756"}, /* ? (0 frames) */
    {"T_2", "#hcb821b37fbb640a9"},
    {"C_1", "#h1f005c248463d74a"}, /* (294 frames both) */
    {"Z_2", "#hc0831950d19b6133"},
    {"S_3", "#h9d81b47754c3f06f"}, /* (46) */
    {"W_1", "#h83f8958fca94a795"}, /* (60) */
    {"T_3", "#hcb851f37fbb87d4c"},
    {"L_1", "#hcf6cb29478e63ed5"}, /* (MGN_L_1's) */
};

// (packet F4) the field items with remake models of their own besides the coin, heart and flower, by the remake's
// item model table: the Skull Gem and the Superbombomb, each at rest in its default state (the bomb's Broken card
// hidden). remake_items_pc.c draws them as "C1"
static const AnimAlias kAnims_item_skulljewel[] = {
    {"C1", "#h0e4d7bbeddbbae8d"},
};
static const AnimAlias kAnims_item_ichikoro[] = {
    {"C1", "#h646c38d6461496d4"},
};

// one d_mario row per animation name (charRow's exact rows): the 8-bit character n as the remake's 8-bit model of code
#define REMAKE_DOT_ROWS(n, code) \
    REMAKE_CHAR_PRE("d_mario", "Z_" #n, code "_Dot", kAnimsDot, 1.0f), \
    REMAKE_CHAR_PRE("d_mario", "W_" #n, code "_Dot", kAnimsDot, 1.0f), \
    REMAKE_CHAR_PRE("d_mario", "R_" #n, code "_Dot", kAnimsDot, 1.0f),
// Mario's Emblem colours (kAnimsDot's note): the 8-bit Mario in the Emblem's texture set, a row per animation name
#define REMAKE_DOT_MARIO_ROW(name, set) \
    {"d_mario", REMAKE_PC("#h0aa79a3aca39e063"), nullptr, nullptr, 0.0f, 1.0f, kPaper, REMAKE_ANIMS(kAnimsDot), nullptr, name, set}
#define REMAKE_DOT_MARIO_ROWS(n, k, set) \
    REMAKE_DOT_MARIO_ROW("Z_" #n, set), REMAKE_DOT_MARIO_ROW("S_" #k, set), REMAKE_DOT_MARIO_ROW("W_" #n, set), \
    REMAKE_DOT_MARIO_ROW("R_" #n, set), REMAKE_DOT_MARIO_ROW("U_" #k, set), REMAKE_DOT_MARIO_ROW("J_" #k, set),

#define REMAKE_ROWS_C3 \
    REMAKE_CHAR("c_ta-kun", "PGN", kAnims_c_ta_kun, 1.0f), \
    REMAKE_CHAR("c_kuri_kn", "KUR", kAnims_c_kuri_kn, 0.91f), \
    /* the 8-bit party (d_mario) */ \
    REMAKE_DOT_ROWS(1, "MAR") \
    REMAKE_CHAR_PRE("d_mario", "S_1", "#h0aa79a3aca39e063", kAnimsDot, 1.0f), \
    REMAKE_CHAR_PRE("d_mario", "U_1", "#h0aa79a3aca39e063", kAnimsDot, 1.0f), \
    REMAKE_CHAR_PRE("d_mario", "J_1", "#h0aa79a3aca39e063", kAnimsDot, 1.0f), \
    REMAKE_DOT_MARIO_ROWS(15, 2, "MAR.L") \
    REMAKE_DOT_MARIO_ROWS(17, 3, "MAR.W") \
    REMAKE_DOT_MARIO_ROWS(18, 4, "MAR.WL") \
    REMAKE_DOT_ROWS(2, "#h783f58df611585da") \
    REMAKE_DOT_ROWS(3, "#h50f4bdc63574d615") \
    REMAKE_DOT_ROWS(4, "#h2892019c81a59161") \
    REMAKE_DOT_ROWS(5, "YOSB") \
    REMAKE_DOT_ROWS(6, "#h4f708a9b30b8dc2a") \
    REMAKE_DOT_ROWS(7, "#h4f709a9b30b8f75a") \
    REMAKE_DOT_ROWS(8, "#h4f708f9b30b8e4a9") \
    REMAKE_DOT_ROWS(9, "#h4f70889b30b8d8c4") \
    REMAKE_DOT_ROWS(10, "#hb54dcbb3ca4bda62") \
    REMAKE_DOT_ROWS(11, "#h4f70879b30b8d711") \
    REMAKE_DOT_ROWS(12, "VVA") \
    REMAKE_DOT_ROWS(13, "BOMB") \
    REMAKE_DOT_ROWS(14, "#hbc7bd5fae0060bc9") \
    /* Bowser in the side-view stages; Bowser's fit */ \
    REMAKE_CHAR("c_koopa2", "#hae95e14314a0aee1", kAnims_c_koopa2, 0.71f), \
    /* the partners' battle props: their partner's fit */ \
    REMAKE_CHAR("c_koura", "#h50f4bdc63574d615", kAnims_c_koura, 1.3f), \
    REMAKE_CHAR("c_tamago", "TMG", kAnims_c_tamago, 1.3f), \
    REMAKE_CHAR("c_bakudan", "BOMB", kAnims_c_bakudan, 1.19f), \
    /* Showstopper's star bomb (sac_bakugame): the remake's battle object, at rest in C1 (its C2-C5 grow states: */ \
    /* the GameCube grows it by scale); fit 10: mobj units are a tenth of the world's (mobjdrv draws them at 10x), */ \
    /* a guess to judge on stills */ \
    REMAKE_OBJ("c_star_bom", "mobj/battle/#hf06cbd557ee211df", 10.0f), \
    REMAKE_CHAR("c_geso_kn", "#h5bde95f4077c28f3", kAnims_c_geso_kn, 1.0f), \
    /* las_04's fire bar balls and nok_00's Peach poster: the remake's mobjs, sized as the GameCube's (fit 1.0) */ \
    {"c_fireber", "mobj/common/#h3cdbb98380ba969e", nullptr, nullptr, 0.0f, 1.0f, kLit | kFitHeight, REMAKE_ANIMS(kAnims_c_fireber), nullptr}, \
    {"c_p_peach", "mobj/nok/#h0825e3a859403a06", nullptr, nullptr, 0.0f, 1.0f, kLit | kFitHeight, REMAKE_ANIMS(kAnims_c_p_peach), nullptr}, \
    REMAKE_CHAR("c_gazigazi", "GAZ", kAnims_c_gazigazi, 1.0f), \
    /* bosses' other files: the boss's own fit */ \
    REMAKE_CHAR("c_gonbaba2", "GBB", kAnims_c_gonbaba2, 1.11f), \
    REMAKE_CHAR("c_gonbaba3", "#he242ab8eb3d76f37", kAnims_c_gonbaba3, 1.11f), \
    REMAKE_CHAR("c_gesso4", "GES", kAnims_c_gesso4, 0.92f), \
    REMAKE_CHAR("c_mb_robo_1a", "BTD", kAnims_c_mb_robo_1a, 0.94f), \
    /* end_00's credits conductor: the conductor's model and names (c_shasho_r's) */ \
    REMAKE_CHAR("c_shasho_g", "#h79ea6ab0d7611f03", kAnims_c_shasho_g, 0.92f), \
    /* (packet F4) the field's items: icondrv.c's 3D icons as the remake's item models (remake_items_pc.c), lit, */ \
    /* the size of what shows of the GameCube picture; the coin spins by its C1, the heart and flower cards play */ \
    /* their picture frames (C1); every other item is the remake's paper card with that item's icon on it */ \
    {"#item_coin", "item/Item_Coin", nullptr, nullptr, 0.0f, 1.0f, kLit | kFitHeight, REMAKE_NO_ANIMS, nullptr}, \
    {"#item_heart", "item/#hd65e89500526b65c", nullptr, nullptr, 0.0f, 1.0f, kLit | kFitHeight, REMAKE_NO_ANIMS, nullptr}, \
    {"#item_flower", "item/#hef96b324d0896d7f", nullptr, nullptr, 0.0f, 1.0f, kLit | kFitHeight, REMAKE_NO_ANIMS, nullptr}, \
    {"#item_common", "item/#hf2e26c14b0c8f5ca", nullptr, nullptr, 0.0f, 1.0f, kLit | kFitHeight, REMAKE_NO_ANIMS, nullptr}, \
    {"#item_skulljewel", "item/#h3c4c00a03ac3540f", nullptr, nullptr, 0.0f, 1.0f, kLit | kFitHeight, REMAKE_ANIMS(kAnims_item_skulljewel), nullptr}, \
    {"#item_ichikoro", "item/#h68a7668aee44f505", nullptr, nullptr, 0.0f, 1.0f, kLit | kFitHeight, REMAKE_ANIMS(kAnims_item_ichikoro), nullptr},
