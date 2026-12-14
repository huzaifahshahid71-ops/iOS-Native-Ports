/* Remake models: c_s_hand's GameCube animations to the remake's model, names only. Rows without a note are the
 * remake's own pairs (its model tables, read on the player's device); "@b": its battle
 * table where that differs from the field one. A note gives the reason for the others; "?" marks a
 * guess that needs watching. Checked by tools/port/anim_parity.py remake --char c_s_hand. */
/* Pruned 0.6.0: the remake's own pairs are read from the player's remake files at run time (remake_3d.cpp
 * rtAliasesFor, port/remake_models.h), never shipped. Left here: our own rows, and every row of a name that has
 * one (they answer for that name alone, in their order). A model other tables share (sub-parts) takes its part's
 * battle group, keyed by the GameCube file ("@part" names another's); a "=" row takes one of the remake's
 * aliases by rule ("=FILE", "/b", "/f": remake_3d.cpp rtAliasToken). */
{"KRT_A1_1", "#hdb08a70a987ca774"}, /* by length (8) */
{"KRT_A1_2", "#hdafe170a98735e3f"}, /* ? 56 frames */
{"KRT_A2_1", "#hdafe180a98735ff2"}, /* ? 8 frames */
{"KRT_A2_2", "#hdb019b0a98767462"}, /* ? 56 frames */
{"KRT_D_2", "#h9c6f07d4bebb5382"}, /* ? 8 frames against 6 */
{"@table", "c_s_hand"}, /* our marker: every table its own address, emptied or not (remake_3d.cpp tableHome) */
