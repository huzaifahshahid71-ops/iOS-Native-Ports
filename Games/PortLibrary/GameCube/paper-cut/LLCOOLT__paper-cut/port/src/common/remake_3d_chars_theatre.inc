/* Remake models, theatre packet B1: GameCube pose files of the battle theatre that the remake has a model for and
 * that the game draws through animPoseDrawMtx (so the row hook takes them), names only. Alias arrays here (read
 * above kRemakeChars), rows as REMAKE_ROWS_THEATRE at the end of the table. The falling props (EFF_Baketu, Tarai,
 * light, inseki, koopa) and the stage's bugs and fork are drawn by eff_fall.c through remake_3d_theatre.inc
 * instead (their outline and shadow passes must go too), the audience by battle_audience.c.
 *
 * The front curtain: the GameCube's curtain fade (fadedrv: the battle's opening curtain OFF_d_maku_up_down, the
 * stage curtain OFF_d_maku_center of the title, file and memory card screens and the level-up) is a pose drawn on
 * a fade camera. The remake keeps both as models of its own, ui/cmn/OFF_d_maku_up_down (A_1, Z_1, A_2) and
 * ui/cmn/OFF_d_maku_center (Z_1, A_1, Z_2, A_2, A_3, A_4, A_5, the remake's clips): the GameCube's names, so each
 * alias is the name itself. Drawn unlit and opaque (flags 0, an object of the screen), at the GameCube's size by
 * height (fit 1: guess; they are the same curtain; the stage curtain's 1.05 takes its valance up to the frame's
 * top). OFF_d_maku_left_right (the side curtains that close over the
 * stage for the level-up and on the title) has no ui/cmn twin; its counterpart is the theatre's own drape,
 * a battle mobj of the remake's (In, Wait, Open, Close, Center_*): A_1 closing -> Close, A_2 opening -> Open,
 * Z_1 held shut -> Wait (guess: Wait read as the drawn-shut rest), sized to the GameCube curtain's height.
 * (The battle POW Block, MOBJ_PowerBlock, is the map-objects writer's row, not here.) */
#if !defined(REMAKE_ROWS_THEATRE)
static const AnimAlias kAnimsMakuUpDown[] = {{"A_1", "A_1"}, {"Z_1", "Z_1"}, {"A_2", "A_2"}};
static const AnimAlias kAnimsMakuCenter[] = {{"Z_1", "Z_1"}, {"A_1", "A_1"}, {"Z_2", "Z_2"},
                                             {"A_2", "A_2"}, {"A_3", "A_3"}, {"A_4", "A_4"},
                                             {"A_5", "A_5"}, {"#h0bb2cbb2ba982c88", "#h0bb2cbb2ba982c88"}, {"#h063ee842cea61382", "#h063ee842cea61382"}};
static const AnimAlias kAnimsMakuSides[] = {{"A_1", "Close"}, {"A_2", "Open"}, {"Z_1", "Wait"}};

// gc, model, back, size from, GameCube height, fit, flags, aliases, also
#define REMAKE_ROWS_THEATRE                                                                                          \
    {"OFF_d_maku_up_down", "ui/cmn/OFF_d_maku_up_down", nullptr, nullptr, 0.0f, 1.0f, 0u,                            \
     REMAKE_ANIMS(kAnimsMakuUpDown), nullptr},                                                                       \
    {"OFF_d_maku_center", "ui/cmn/OFF_d_maku_center", nullptr, nullptr, 0.0f, 1.05f, 0u,                             \
     REMAKE_ANIMS(kAnimsMakuCenter), nullptr},                                                                       \
    {"OFF_d_maku_left_right", "mobj/battle/#h178a344d52d36d26", nullptr, nullptr, 0.0f, 1.0f, 0u,                  \
     REMAKE_ANIMS(kAnimsMakuSides), nullptr},
#endif
