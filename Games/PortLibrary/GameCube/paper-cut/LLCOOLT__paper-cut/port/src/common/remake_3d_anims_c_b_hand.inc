/* Remake models: c_b_hand's GameCube animations to the remake's model, names only. Rows without a note are the
 * remake's own pairs (its model tables, read on the player's device); "@b": its battle
 * table where that differs from the field one. A note gives the reason for the others; "?" marks a
 * guess that needs watching. Checked by tools/port/anim_parity.py remake --char c_b_hand. */
/* Pruned 0.6.0: the remake's own pairs are read from the player's remake files at run time (remake_3d.cpp
 * rtAliasesFor, port/remake_models.h), never shipped. Left here: our own rows, and every row of a name that has
 * one (they answer for that name alone, in their order). A model other tables share (sub-parts) takes its part's
 * battle group, keyed by the GameCube file ("@part" names another's); a "=" row takes one of the remake's
 * aliases by rule ("=FILE", "/b", "/f": remake_3d.cpp rtAliasToken). */
{"KRT_A1_2", "#h7ee5d9e0331771e6"}, /* by name and length (8) */
{"KRT_A2_2", "#h7ef06be03320be81"}, /* by name and length (8) */
{"KRT_D_2", "#h7fb4724062fbbd39"}, /* ? 8 frames against 6 */
{"@table", "c_b_hand"}, /* our marker: every table its own address, emptied or not (remake_3d.cpp tableHome) */
