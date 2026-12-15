/* Remake models: Moon Cleft's GameCube animations (c_sinemon_w) to the remake's model, names only. Rows without a comment are the
 * remake's own pairs for the same GameCube name (its battle and field model tables); "@b": battle only; "?": a guess
 * by the letter and length, to watch. Checked by tools/port/anim_parity.py remake --char c_sinemon_w. */
/* Pruned 0.6.0: the remake's own pairs are read from the player's remake files at run time (remake_3d.cpp
 * rtAliasesFor, port/remake_models.h), never shipped. Left here: our own rows, and every row of a name that has
 * one (they answer for that name alone, in their order). A model other tables share (sub-parts) takes its part's
 * battle group, keyed by the GameCube file ("@part" names another's); a "=" row takes one of the remake's
 * aliases by rule ("=FILE", "/b", "/f": remake_3d.cpp rtAliasToken). */
{"SIN_Z_1", "=SMN"}, /* as the Cleft's (SMN) table pairs it */
{"SIN_Z_2", "=SMN"}, /* as the Cleft's (SMN) table pairs it */
{"SIN_Z_3", "=SMN"}, /* as the Cleft's (SMN) table pairs it */
{"SIN_A_1b", "=SMN"}, /* as the Cleft's (SMN) table pairs it */
{"@table", "c_sinemon_w"}, /* our marker: every table its own address, emptied or not (remake_3d.cpp tableHome) */
