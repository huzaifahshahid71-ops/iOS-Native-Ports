/* Remake models: Magnus von Grapple's GameCube animations (c_mb_robo_1b) to the remake's model, names only. Rows without a comment are the
 * remake's own pairs for the same GameCube name (its battle and field model tables); "@b": battle only; "?": a guess
 * by the letter and length, to watch. Checked by tools/port/anim_parity.py remake --char c_mb_robo_1b (c_mb_robo_1b). */
/* Pruned 0.6.0: the remake's own pairs are read from the player's remake files at run time (remake_3d.cpp
 * rtAliasesFor, port/remake_models.h), never shipped. Left here: our own rows, and every row of a name that has
 * one (they answer for that name alone, in their order). A model other tables share (sub-parts) takes its part's
 * battle group, keyed by the GameCube file ("@part" names another's); a "=" row takes one of the remake's
 * aliases by rule ("=FILE", "/b", "/f": remake_3d.cpp rtAliasToken). */
{"MGN_Z_1", "#hc08da950d1a4aa68"}, /* ? still (the remake has StopA1..D1) */
{"MGN_Z_2", "#hc0831950d19b6133"}, /* ? still */
{"MGN_A1_5", "#hc8b71b4802f4f9b0"}, /* numbering as A1_1..9 (the n-th attack clip), still */
{"MGN_A1_10", "#h042a735d064f8124"}, /* numbering as the n-th attack clip, loop 50 both */
{"MGN_A3_1", "=BTDS"}, /* numbering as the set's 3/4 = D1/D2: A3_1/2 = C1/C2, 54 and loop 20 both */
{"MGN_A3_2", "=BTDS"}, /* numbering as the set's 3/4 = D1/D2, loop 20 both */
{"MGN_L_1", "#hcf6cb29478e63ed5"}, /* ? the remake's own MGN_L_1 effect; this is its one still pose left */
{"@table", "c_mb_robo_1b"}, /* our marker: every table its own address, emptied or not (remake_3d.cpp tableHome) */
