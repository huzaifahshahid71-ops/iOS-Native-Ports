/* Remake objects: the game's map objects (mobjdrv's MOBJ_* poses) drawn as the remake's mobj/common models, names and
 * numbers only. Read twice from remake_3d_chars.inc: with REMAKE_OBJ_PASS 1 the alias tables, with 2 the rows; and
 * once from remake_3d.cpp with 3: the rows' extras (colour variant, bones shown or hidden, a lift, a second model).
 *
 * Size: the GameCube MOBJ_* models and the remake's mobj models are in the same units (a ? block is 2.5 tall in both,
 * standing on its origin), and mobjdrv already draws the pose 10x (animPoseDraw's scale). So fit is the remake model
 * in GameCube model units: GameCube height / remake height at its resting state, 1.0 for nearly all of them.
 * Origin: every object here stands on its origin in both (bottom middle; GameCube bounds y 0..h, remake 0..h at its
 * resting state), so none needs a move. The one that differs is noted at its row (the timer switch rests sunk in C1).
 * States: the remake names states C1, C2 ... and moves between them <from>_<how>_<to> (H hammer, J jump or head,
 * K partner); the GameCube's S_n are resting states and A_n the moves (rels' evt_mobj.c sets them). Rows marked
 * "guess" are read from lengths and the remake's sheets, not seen in the remake running.
 * Bowser's side-view stages (kpa.c's kpa_read_mobj: evt_mobj_koopa_*) take mobj/kpa's models: the step pipes, the
 * bricks, the coral, the Fire Bar base, the goal pole and its flag (the remake's one model for both: the pole row
 * hides the flag, the flag row shows only it).
 * Not here (drawn as the GameCube's), each for a reason:
 * - no room places them in JP or US (evt_mobj.c builds the breaking rock, trap floor and arrow only in PAL and the
 *   demos, and no rel calls them; the others are only named in mot_hammer.c's / party_move.c's lists): MOBJ_BombRock,
 *   trap, Arrow, IceBlock, GreenPipeL/W, HardWoodBox, Singboard, MapJumpStand;
 * - no counterpart in the remake's files: eki_06_su1-3 (Riverside Station's counting switches: the remake's
 *   eki models there are a wall panel and the boxes they come out of, the room's own);
 * - not models: blk_0/1, 21blk1/2, kururin1, mobj9/14, jump, mobj_jump, mobj_fltbl01/02 (hit object and map object
 *   names the scripts compare, not MOBJ_ files);
 * - EFF_* (the effects' poses: remake_3d_fx.inc); and the remake's two common coil springs (no GameCube map object
 *   uses them; the jump stands are a model of their own). */
#if REMAKE_OBJ_PASS == 1

// save block: S_1 rests (its 119-frame loop only turns the rainbow; the remake's is the material scroll "SRT"),
// A_1 the hit (15; the remake's head-hit 50)
static const AnimAlias kObjSave[] = {{"S_1", "C1"}, {"A_1", "#hcebeca75f8e350f0"}};
// heart block: S_1 rests; a hit plays A_2 (89: the heart comes out, heals) then A_1 (80: it comes back), then S_1
// (mobj_recovery_blk: A_2 when hit, A_1 when the heal ends). The remake's hit (102) sends the heart out and
// leaves the box empty, C2 (80) brings it back.
static const AnimAlias kObjRecovery[] = {{"S_1", "C1"}, {"A_2", "#hcebeca75f8e350f0"}, {"A_1", "C2"}};
// power-up block: S_1 rests, A_1 the hit (30), A_2 used (1). The remake's C2 draws nothing, C3 (38) the block again:
// A_2 -> C3 is a guess.
static const AnimAlias kObjPowerUp[] = {{"S_1", "C1"}, {"A_1", "#hcebeca75f8e350f0"}, {"A_2", "C3"}};
// ? block, badge block and their brick-faced kinds (one table, each its own model): S_1 full, A_1 hit and emptied
// (30), S_2 empty, A_2 an empty one bumped (20). The remake: C1 full, its hit (34), C2 empty, its bump (16);
// C3 and the _C3/_Floor_ moves are other ways of emptying (not used: guess).
static const AnimAlias kObjQBlock[] = {{"S_1", "C1"}, {"A_1", "#h3c42afec386e64ec"}, {"S_2", "C2"}, {"A_2", "#h075c7dbaccbea865"}};
// the hidden kinds: S_1 hides the block (the GameCube's S_1 turns its part off), the remake's TOMEI ("clear") state
static const AnimAlias kObjQBlockHidden[] = {
    {"S_1", "TOMEI"}, {"A_1", "#h3c42afec386e64ec"}, {"S_2", "C2"}, {"A_2", "#h075c7dbaccbea865"}};
// the empty block on its own (MOBJ_Block, MOBJ_PinkBlock: evt_mobj_blk): S_1 rests (22/26), A_1 bumped (22/26)
static const AnimAlias kObjEmptyBlock[] = {{"S_1", "C2"}, {"A_1", "#h075c7dbaccbea865"}};
// brick that pays out coins (MOBJ_10CountBlock): S_1 full, A_1/A_2 a coin (8/2), A_3 the last (20), S_2 empty.
// Hidden kind: S_1 hidden, S_3 shown (guess: S_3 is only in the hidden file).
static const AnimAlias kObjCoinBrick[] = {
    {"S_1", "C1"}, {"A_1", "#hbd672a59cd62935c"}, {"A_2", "#hbd672a59cd62935c"}, {"A_3", "#h3c42afec386e64ec"}, {"S_2", "C2"}};
static const AnimAlias kObjCoinBrickHidden[] = {{"S_1", "TOMEI"}, {"S_3", "C1"}, {"A_1", "#hbd672a59cd62935c"},
                                                {"A_2", "#hbd672a59cd62935c"}, {"A_3", "#h3c42afec386e64ec"}, {"S_2", "C2"}};
// breakable brick (MOBJ_FlowBrickBlock): S_1 only; it breaks as the "P_box_y" paper pieces (the GameCube's)
static const AnimAlias kObjBrick[] = {{"S_1", "C1"}};
// treasure chests: S_1 shut, A_1 opening (95), S_2 open. The remake: C1 shut, its opening (58), C2 open.
static const AnimAlias kObjChest[] = {{"S_1", "C1"}, {"A_1", "#h77bd8d6953ade752"}, {"S_2", "C2"}};
// big chest: its open rest is C3 (its opening (76) lifts the lid, the next clip (44) settles it)
static const AnimAlias kObjChestBig[] = {{"S_1", "C1"}, {"A_1", "#h77bd8d6953ade752"}, {"S_2", "C3"}};
// black chest: S_1 shut, A_1 opening (95), A_2 (20) and A_3 (40) rattles, S_4 open (one frame). The remake: C1 shut,
// its opening (76), C2 (40) and C3 (24) rattles, an open clip (44: its frame 0 is the open chest). A_2 -> C3 and
// A_3 -> C2 by length; S_4 -> that open clip's frame 0 (the remake has no C4 rest): guesses.
static const AnimAlias kObjChestBlack[] = {
    {"S_1", "C1"}, {"A_1", "#h77bd876953addd20"}, {"A_2", "C3"}, {"A_3", "C2"}, {"S_4", "#he63ae317a9a81f0e"}};
// lock: Z_1 locked, S_1 unlocking (50, then the lock is deleted), Z_2 (one frame, no caller found in the game's
// code) -> the remake's failed try: guess. Keyhole patterns per area (sixteen of them) are material
// animations the remake picks per room: not chosen here (its first).
static const AnimAlias kObjLock[] = {{"Z_1", "C1"}, {"S_1", "#h77bd8d6953ade752"}, {"Z_2", "#ha537f98ed3a16f42"}};
// floor switches: S_1 up (120 loop), A_1 pressed (20). Blue, white and tornado ones are deleted after A_1: the
// remake's press that leaves; the red one comes back up (S_1): the remake's press that holds.
static const AnimAlias kObjSwitchGone[] = {{"S_1", "C1"}, {"A_1", "#hed8526c5161fedab"}};
static const AnimAlias kObjSwitchBack[] = {{"S_1", "C1"}, {"A_1", "#h56eff4519a81c57b"}};
// black switch (evt_mobj_switch_blue kind 1): the remake's grey disabled switch C3 and its hit: guess
static const AnimAlias kObjSwitchBlack[] = {{"S_1", "C3"}, {"A_1", "#h9e6823d671bff256"}};
// switch block that raises a floating block (MOBJ_Blue/RedSwitchBlock): S_1 rests (120 loop), A_1 hit (30/15)
static const AnimAlias kObjSwitchFloat[] = {{"S_1", "C1"}, {"A_1", "#hec03fb30fb41c023"}};
// timer switch: S_1 up, A_1 hit (19/46), A_2 ticking (60/90 loop). The remake rests SUNK in C1 (y -2.5..0) and rises
// in its rise: up is C2, the hit its hit clip (16); ticking -> C2 (guess: the remake's clock face turns by itself).
static const AnimAlias kObjSwitchTimer[] = {{"S_1", "C2"}, {"A_1", "#h789af75209da43e2"}, {"A_2", "C2"}};
// ride switches (A orange, B green, C light blue): S_1 up, A_1 down (60/20), A_2 back up (60/20)
static const AnimAlias kObjSwitchRide[] = {{"S_1", "C1"}, {"A_1", "#h504e11c8bc417c82"}, {"A_2", "#h3a10b5a4e4b0eb29"}};
// coloured switch block for the flow blocks (MOBJ_*_FlowBlockSwitch): S_1 off; A_1/A_2 to on (hit / hit from
// below, 23), A_3 on (119 loop), A_4/A_5 back off (23). The remake: C1 off, C2 on, each with _H_Hit, _J_Butting,
// _K_Hit. Which move ends in which state is a guess.
static const AnimAlias kObjFlowSwitch[] = {{"S_1", "C1"},           {"A_1", "#hee33bd85b85c8b74"}, {"A_2", "#hcebeca75f8e350f0"},
                                           {"A_3", "C2"},           {"A_4", "#h571f78e864f9a195"}, {"A_5", "#h075c7dbaccbea865"}};
// the flow blocks themselves: S_1 something rests on it, A_1 floating (59 loop); the remake's states are its sign
// off (C1) and on (C2): C1 for both (guess)
static const AnimAlias kObjFlowBlock[] = {{"S_1", "C1"}, {"A_1", "C1"}};
// jump stand: S_1 rests, A_1 the jump (150). The remake splits it: a crouch (12) then the jump (70); one alias
// plays only the first (guess).
static const AnimAlias kObjJumpStand[] = {{"S_1", "C1"}, {"A_1", "#h0857b0a26129ee5d"}};
// breaking floor: S_1 whole, A_1 breaking (80) -> the remake's break (50)
static const AnimAlias kObjBreakingFloor[] = {{"S_1", "C1"}, {"A_1", "#h5caabe4380a37859"}};
// spinning floor: S_1 rests (30), A_1 (14) a bounce, A_2 (32) the throw: the remake's bounce (14), its jump clip (60; guess)
static const AnimAlias kObjKururinFloor[] = {{"S_1", "C1"}, {"A_1", "#h11b1e17d7c397d9b"}, {"A_2", "#h0857b0a26129ee5d"}};
// level blocks (Lv1-3: the hammer's): one still state; the remake's are named "None"
static const AnimAlias kObjLvBlock[] = {{"S_1", "None"}};
// Bowser-stage bricks (evt_mobj_koopa_brick kinds 1-3): S_1 rests, A_1 bumped from below (20) -> the remake's bump (22); broken
// they burst into the GameCube's paper pieces (effMObjBrokenEntry)
static const AnimAlias kObjKpaBrick[] = {{"S_1", "C1"}, {"A_1", "#h4194d7318bd6212f"}};
// the goal pole (S_1, one frame): the remake's flag model at rest (its flag hidden by the extras below)
static const AnimAlias kObjKpaPole[] = {{"S_1", "C1"}};
// the goal flag (S_1, one frame; the scripts slide it down the pole): the remake's flag waving (Swing, 120 loop)
static const AnimAlias kObjKpaFlag[] = {{"S_1", "Swing"}};
// the battle item POW Block (battle_item_data.c: S_1 36 rests, A_1 26 the slam) -> mobj/battle's C1, the remake's hit (26)
static const AnimAlias kObjPowBlock[] = {{"S_1", "C1"}, {"A_1", "#hec03fb30fb41c023"}};

#elif REMAKE_OBJ_PASS == 2

#define REMAKE_OBJ_ROW(gc, model, aliases, fit)                                                                        \
    {gc, "mobj/common/" model, nullptr, nullptr, 0.0f, fit, kLit, REMAKE_ANIMS(aliases), nullptr}
#define REMAKE_OBJ_STILL(gc, model, fit)                                                                               \
    {gc, "mobj/common/" model, nullptr, nullptr, 0.0f, fit, kLit, REMAKE_NO_ANIMS, nullptr}
// a model from another mobj folder ("kpa/<model>", "battle/<model>")
#define REMAKE_OBJ_IN(gc, path, aliases, fit) {gc, "mobj/" path, nullptr, nullptr, 0.0f, fit, kLit, REMAKE_ANIMS(aliases), nullptr}
#define REMAKE_OBJ_STILL_IN(gc, path, fit) {gc, "mobj/" path, nullptr, nullptr, 0.0f, fit, kLit, REMAKE_NO_ANIMS, nullptr}
    // GameCube file, remake model, aliases, fit (sizes: GameCube bounds height / the remake's at rest)
    REMAKE_OBJ_ROW("MOBJ_SaveBlock", "#h4576ff9f3cc2ea2e", kObjSave, 1.0f),                     // 2.50 / 2.48
    REMAKE_OBJ_ROW("MOBJ_RecoveryBlock", "#he21f27c763dccbb8", kObjRecovery, 1.0f),         // 2.50 / 2.52
    REMAKE_OBJ_ROW("MOBJ_CoinTakenRecoveryBlock", "#he21f27c763dccbb8", kObjRecovery, 1.0f),
    REMAKE_OBJ_ROW("MOBJ_PowerUpBlock", "#h47a94ebade74c249", kObjPowerUp, 1.0f),            // 2.50 / 2.52
    // ? and badge blocks: the remake folds them from one skinned sheet (needs skinned shapes, shared item 3)
    REMAKE_OBJ_ROW("MOBJ_HatenaBlock", "#h0510d4d9e3110b4a", kObjQBlock, 1.0f),               // 2.50 / (skinned)
    REMAKE_OBJ_ROW("MOBJ_HiddenHatenaBlock", "#h0510d4d9e3110b4a", kObjQBlockHidden, 1.0f),
    REMAKE_OBJ_ROW("MOBJ_BrickHatenaBlock", "#hf9be71ec96dfe964", kObjQBlock, 1.0f),
    REMAKE_OBJ_ROW("MOBJ_BadgeBlock", "#h3ab8ba6f53b6c842", kObjQBlock, 1.0f),
    REMAKE_OBJ_ROW("MOBJ_HiddenBadgeBlock", "#h3ab8ba6f53b6c842", kObjQBlockHidden, 1.0f),
    REMAKE_OBJ_ROW("MOBJ_BrickBadgeBlock", "#hf9be71ec96dfe964", kObjQBlock, 1.0f),
    REMAKE_OBJ_ROW("MOBJ_Block", "#h0510d4d9e3110b4a", kObjEmptyBlock, 1.0f),
    REMAKE_OBJ_ROW("MOBJ_PinkBlock", "#h3ab8ba6f53b6c842", kObjEmptyBlock, 1.0f),
    REMAKE_OBJ_ROW("MOBJ_10CountBlock", "#hf9be71ec96dfe964", kObjCoinBrick, 1.0f),
    REMAKE_OBJ_ROW("MOBJ_Hidden10CountBlock", "#hf9be71ec96dfe964", kObjCoinBrickHidden, 1.0f),
    REMAKE_OBJ_ROW("MOBJ_FlowBrickBlock", "#hf9be71ec96dfe964", kObjBrick, 1.0f),
    // level blocks: the remake has one size per level 2 blocks wide (5.0) and a big one (9.9); Lv3 only the 5.0
    REMAKE_OBJ_ROW("MOBJ_Lv1Block", "#hf6bb46e4b5acead0", kObjLvBlock, 0.5f),                    // 2.50 / 5.02
    REMAKE_OBJ_ROW("MOBJ_Lv1BigBlock", "#hf6bb46e4b5acead0", kObjLvBlock, 1.0f),                 // 5.00 / 5.02
    REMAKE_OBJ_ROW("MOBJ_Lv1BigBigBlock", "#hab20c2b8de2a7bde", kObjLvBlock, 1.0f),           // 10.0 / 9.87
    REMAKE_OBJ_ROW("MOBJ_Lv2Block", "#hf6bb49e4b5acefe9", kObjLvBlock, 0.5f),
    REMAKE_OBJ_ROW("MOBJ_Lv2BigBlock", "#hf6bb49e4b5acefe9", kObjLvBlock, 1.0f),
    REMAKE_OBJ_ROW("MOBJ_Lv2BigBigBlock", "#h8b09c4d1e0c58f7d", kObjLvBlock, 1.0f),
    REMAKE_OBJ_ROW("MOBJ_Lv3Block", "#hf6bb48e4b5acee36", kObjLvBlock, 0.5f),                    // 2.50 / 5.03
    REMAKE_OBJ_ROW("MOBJ_Lv3BigBlock", "#hf6bb48e4b5acee36", kObjLvBlock, 1.0f),
    REMAKE_OBJ_ROW("MOBJ_Lv3BigBigBlock", "#hf6bb48e4b5acee36", kObjLvBlock, 2.0f),              // no Lv3 big: guess
    // chests
    REMAKE_OBJ_ROW("MOBJ_TreasureBox", "#h99f467ddbf2ea7fc", kObjChest, 1.0f),                // 2.89 / 2.82
    REMAKE_OBJ_ROW("MOBJ_BigTreasureBox", "#h9be58787529a338a", kObjChestBig, 1.0f),       // 5.81 / 5.71
    REMAKE_OBJ_ROW("MOBJ_BlackTreasureBox", "#h2acde93711690a3f", kObjChestBlack, 1.0f), // 4.64 / 4.53
    REMAKE_OBJ_ROW("MOBJ_GrayTreasureBox", "#h79c138d8d3fa8c13", kObjChest, 0.97f),       // 2.52 / 2.60
    // the remake's golden model is a pile of gold (no states); the golden chest is taken to be its elegant chest
    // (same states): guess
    REMAKE_OBJ_ROW("MOBJ_GoldenTreasureBox", "#hc12bd81e32734066", kObjChest, 1.78f),  // 5.69 / 3.20
    REMAKE_OBJ_ROW("MOBJ_Lock", "#h66311728a6ff9f41", kObjLock, 1.0f),                               // 3.00 / 3.03
    REMAKE_OBJ_STILL("MOBJ_Signboard", "#hf5722e9c06de70e8", 1.26f), // the GameCube's is a flat 5 x 5 card: by height
    // switches (red and black ones: the remake recolours one model by its colour pattern: the extras' variant)
    REMAKE_OBJ_ROW("MOBJ_BlueSwitch", "#h848961c964f6c8de", kObjSwitchGone, 1.0f),                 // 2.50 / 2.50
    // the blue switch without its shadow (evt_mobj_switch_blue kind 2: hei_01, dou_11; mobjdrv gives HOBJ_ poses a thin
    // fixed hit depth): the same one-shot switch, so the same remake model and moves (size GUESS: as MOBJ_BlueSwitch)
    REMAKE_OBJ_ROW("HOBJ_BlueSwitch", "#h848961c964f6c8de", kObjSwitchGone, 1.0f),
    REMAKE_OBJ_ROW("MOBJ_RedSwitch", "#h848961c964f6c8de", kObjSwitchBack, 1.0f),
    REMAKE_OBJ_ROW("MOBJ_BlackSwitch", "#h848961c964f6c8de", kObjSwitchBlack, 1.0f),
    REMAKE_OBJ_ROW("MOBJ_WhiteSwitch", "#h38133eed866cb96b", kObjSwitchGone, 1.0f),
    REMAKE_OBJ_ROW("MOBJ_BlueTornadoSwitch", "#h5139c1442d260927", kObjSwitchGone, 1.0f),   // 5.00 / 5.01
    REMAKE_OBJ_ROW("MOBJ_RedTornadoSwitch", "#h5139c1442d260927", kObjSwitchGone, 1.0f),
    REMAKE_OBJ_ROW("MOBJ_BlueSwitchBlock", "#hca46778eaa50efd4", kObjSwitchFloat, 1.0f),      // 2.50 / 2.5
    REMAKE_OBJ_ROW("MOBJ_RedSwitchBlock", "#hca46778eaa50efd4", kObjSwitchFloat, 1.0f),
    REMAKE_OBJ_ROW("MOBJ_BlueTimerSwitch", "#hcba6870eb421141f", kObjSwitchTimer, 1.0f),      // 2.50 / 2.48 (C2)
    REMAKE_OBJ_ROW("MOBJ_RedTimerSwitch", "#hcba6870eb421141f", kObjSwitchTimer, 1.0f),
    REMAKE_OBJ_ROW("MOBJ_RideSwitchA", "#haf08ea0c4e3bdfe4", kObjSwitchRide, 1.0f),            // 1.50 / 1.50
    REMAKE_OBJ_ROW("MOBJ_RideSwitchB", "#haf08ea0c4e3bdfe4", kObjSwitchRide, 1.0f),
    REMAKE_OBJ_ROW("MOBJ_RideSwitchC", "#haf08ea0c4e3bdfe4", kObjSwitchRide, 1.0f),
    // flow blocks and their switches (green, purple, orange, red: the colour pattern again, the extras' variant)
    REMAKE_OBJ_ROW("MOBJ_green_FlowBlockSwitch", "#he96561e90682a7d7", kObjFlowSwitch, 1.0f), // 2.50 / 2.53
    REMAKE_OBJ_ROW("MOBJ_purple_FlowBlockSwitch", "#he96561e90682a7d7", kObjFlowSwitch, 1.0f),
    REMAKE_OBJ_ROW("MOBJ_orange_FlowBlockSwitch", "#he96561e90682a7d7", kObjFlowSwitch, 1.0f),
    REMAKE_OBJ_ROW("MOBJ_red_FlowBlockSwitch", "#he96561e90682a7d7", kObjFlowSwitch, 1.0f),
    REMAKE_OBJ_ROW("MOBJ_green_FlowBlock", "#hca32974cd583b42f", kObjFlowBlock, 1.0f),          // 2.50 / 2.50
    REMAKE_OBJ_ROW("MOBJ_purple_FlowBlock", "#hca32974cd583b42f", kObjFlowBlock, 1.0f),
    REMAKE_OBJ_ROW("MOBJ_orange_FlowBlock", "#hca32974cd583b42f", kObjFlowBlock, 1.0f),
    REMAKE_OBJ_ROW("MOBJ_green_big_FlowBlock", "#hc7be10d4cec98187", kObjFlowBlock, 1.0f),   // 5.00 / 5.00
    REMAKE_OBJ_ROW("MOBJ_purple_big_FlowBlock", "#hc7be10d4cec98187", kObjFlowBlock, 1.0f),
    REMAKE_OBJ_ROW("MOBJ_orange_big_FlowBlock", "#hc7be10d4cec98187", kObjFlowBlock, 1.0f),
    REMAKE_OBJ_ROW("MOBJ_green_big02_FlowBlock", "#h289f152d3c60c8bf", kObjFlowBlock, 1.0f), // 10.0 / 10.0
    REMAKE_OBJ_ROW("MOBJ_purple_big02_FlowBlock", "#h289f152d3c60c8bf", kObjFlowBlock, 1.0f),
    REMAKE_OBJ_ROW("MOBJ_orange_big02_FlowBlock", "#h289f152d3c60c8bf", kObjFlowBlock, 1.0f),
    REMAKE_OBJ_ROW("MOBJ_red_big02_FlowBlock", "#h289f152d3c60c8bf", kObjFlowBlock, 1.0f),
    // jump stands (the springs are skinned: shared item 3); the "2" kind is 4.0 wide against 5.2: by width, guess
    REMAKE_OBJ_ROW("MOBJ_BlueJumpStand", "#h9411f11ad9deb4d2", kObjJumpStand, 1.0f),            // 2.50 / 2.50
    REMAKE_OBJ_ROW("MOBJ_RedJumpStand", "#h9411f11ad9deb4d2", kObjJumpStand, 1.0f),
    REMAKE_OBJ_ROW("MOBJ_BlueJumpStand2", "#h9411f11ad9deb4d2", kObjJumpStand, 0.8f),
    REMAKE_OBJ_ROW("MOBJ_RedJumpStand2", "#h9411f11ad9deb4d2", kObjJumpStand, 0.8f),
    // floors
    REMAKE_OBJ_ROW("MOBJ_BreakingFloor", "#h7ffa1d980d87e051", kObjBreakingFloor, 1.0f),    // 6.0 wide / 6.0
    REMAKE_OBJ_ROW("MOBJ_BlackBreakingFloor", "#h7ffa1d980d87e051", kObjBreakingFloor, 1.0f),
    REMAKE_OBJ_ROW("MOBJ_KururinFloor", "#hf3e1c5842bd860de", kObjKururinFloor, 1.0f),       // 6.0 wide / 6.0
    // Bowser's side-view stages (mobj/kpa; sizes GameCube bounds / remake at rest)
    REMAKE_OBJ_STILL_IN("MOBJ_GreenPipe_ks", "kpa/#hbd44e90bbf71ce2a", 1.0f),                // 5.0 tall / 5.01
    REMAKE_OBJ_STILL_IN("MOBJ_GreenPipe_kl", "kpa/#hbd44e80bbf71cc77", 1.0f),                // 7.5 / 7.5
    REMAKE_OBJ_STILL_IN("MOBJ_GreenPipe_ky", "kpa/#hbd44e70bbf71cac4", 1.0f),                // x -5..0, 4.16 / 4.14
    REMAKE_OBJ_STILL_IN("MOBJ_sango", "kpa/#h106d1dd362623991", 1.0f),                            // 10.21 / 10.28
    REMAKE_OBJ_STILL_IN("MOBJ_fire_dodai", "kpa/#h80f12c4b7b1f6a39", 1.0f),                // 2.5 / 2.5
    REMAKE_OBJ_IN("MOBJ_bigblock_01", "kpa/#h8c3bd0312fee26ca", kObjKpaBrick, 1.0f),         // 5.0 / 5.02
    REMAKE_OBJ_IN("MOBJ_bigblock_02", "kpa/#h8c3bd0312fee26ca", kObjKpaBrick, 1.0f),
    REMAKE_OBJ_IN("MOBJ_block_ky", "kpa/#h8c3bd0312fee26ca", kObjKpaBrick, 0.5f),            // 2.5: the big one halved
    REMAKE_OBJ_IN("MOBJ_goal_pole", "kpa/#h565a400d04772399", kObjKpaPole, 1.0f),              // 26.27 / ball top 26.18
    REMAKE_OBJ_IN("MOBJ_goal_hata", "kpa/#h565a400d04772399", kObjKpaFlag, 1.0f),              // 6.75 / flag 6.75
    // the battle item POW Block (2.5 wide on both; the remake's is 1.25 tall and centred on its origin: lifted)
    REMAKE_OBJ_IN("MOBJ_PowerBlock", "battle/#hf6f3be9dc1e75171", kObjPowBlock, 1.0f),
#undef REMAKE_OBJ_ROW
#undef REMAKE_OBJ_STILL
#undef REMAKE_OBJ_IN
#undef REMAKE_OBJ_STILL_IN

#elif REMAKE_OBJ_PASS == 3

// the rows' extras (remake_3d.cpp's ObjExtra): GameCube file; colour variant (a word of the model's part
// list, "Main_Albedo_<Word>", lower case; "own": the material's own albedo, not the list's), else the room's area's
// or the list's first; bones drawn only with what hangs from them (','-separated, nullptr: all); bones hidden with
// what hangs from them; a lift in the remake model's units; a second model drawn still at the same place (its C1).
    // switches, switch blocks, jump stands, floors: the remake recolours one model (its shaders read the variant)
    {"MOBJ_BlueSwitch", "blue", nullptr, nullptr, 0.0f, nullptr},
    {"HOBJ_BlueSwitch", "blue", nullptr, nullptr, 0.0f, nullptr},
    {"MOBJ_RedSwitch", "red", nullptr, nullptr, 0.0f, nullptr},
    {"MOBJ_BlackSwitch", "black", nullptr, nullptr, 0.0f, nullptr},
    {"MOBJ_BlueSwitchBlock", "blue", nullptr, nullptr, 0.0f, nullptr},
    {"MOBJ_RedSwitchBlock", "red", nullptr, nullptr, 0.0f, nullptr},
    {"MOBJ_BlueJumpStand", "blue", nullptr, nullptr, 0.0f, nullptr},
    {"MOBJ_RedJumpStand", "red", nullptr, nullptr, 0.0f, nullptr},
    {"MOBJ_BlueJumpStand2", "blue", nullptr, nullptr, 0.0f, nullptr},
    {"MOBJ_RedJumpStand2", "red", nullptr, nullptr, 0.0f, nullptr},
    // the breaking floor's list starts with Black: the plain one is Brown
    {"MOBJ_BreakingFloor", "brown", nullptr, nullptr, 0.0f, nullptr},
    {"MOBJ_BlackBreakingFloor", "black", nullptr, nullptr, 0.0f, nullptr},
    // flow block switches and the biggest flow blocks (the small and big blocks hold one colour each in the remake's
    // files, purple and orange: no variant to pick)
    {"MOBJ_green_FlowBlockSwitch", "green", nullptr, nullptr, 0.0f, nullptr},
    {"MOBJ_purple_FlowBlockSwitch", "purple", nullptr, nullptr, 0.0f, nullptr},
    {"MOBJ_orange_FlowBlockSwitch", "orange", nullptr, nullptr, 0.0f, nullptr},
    {"MOBJ_red_FlowBlockSwitch", "red", nullptr, nullptr, 0.0f, nullptr},
    {"MOBJ_green_big02_FlowBlock", "green", nullptr, nullptr, 0.0f, nullptr},
    {"MOBJ_purple_big02_FlowBlock", "purple", nullptr, nullptr, 0.0f, nullptr},
    {"MOBJ_orange_big02_FlowBlock", "orange", nullptr, nullptr, 0.0f, nullptr},
    {"MOBJ_red_big02_FlowBlock", "red", nullptr, nullptr, 0.0f, nullptr},
    // Bowser-stage bricks: bigblock_01's GameCube texture is brown (mean 105,63,23: the model's own albedo),
    // bigblock_02's and block_ky's grey-brown (85,73,45: its list's Gray)
    {"MOBJ_bigblock_01", "own", nullptr, nullptr, 0.0f, nullptr},
    {"MOBJ_bigblock_02", "gray", nullptr, nullptr, 0.0f, nullptr},
    {"MOBJ_block_ky", "gray", nullptr, nullptr, 0.0f, nullptr},
    // the goal: the pole without the remake's flag (the bone that carries it hidden), standing in the remake's brick foot (the
    // GameCube pole has its own: a 32x32 brick texture); the flag alone, lowered from the remake's pole top (17.53
    // up) to the GameCube flag's place (its own pose, 18 above the pole's foot: bounds -0.37..6.38)
    {"MOBJ_goal_pole", nullptr, nullptr, "#ha8a387c39520cbca", 0.0f, "mobj/kpa/#hc582bd24a4e7188b"},
    {"MOBJ_goal_hata", nullptr, "#ha8a387c39520cbca", nullptr, -17.9f, nullptr},
    // the POW Block: the remake's is centred on its origin (y -0.62..0.62), the GameCube's centre 1.25 up (guess)
    {"MOBJ_PowerBlock", nullptr, nullptr, nullptr, 1.25f, nullptr},

#endif
