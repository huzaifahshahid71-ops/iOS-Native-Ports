/* Remake models: Blooper's GameCube animations (c_gesso) to the remake's model, names only. Rows without a comment are the
 * remake's own pairs for the same GameCube name (its battle and field model tables); "@b": battle only; "?": a guess
 * by the letter and length, to watch. Checked by tools/port/anim_parity.py remake --char c_gesso. */
/* Pruned 0.6.0: the remake's own pairs are read from the player's remake files at run time (remake_3d.cpp
 * rtAliasesFor, port/remake_models.h), never shipped. Left here: our own rows, and every row of a name that has
 * one (they answer for that name alone, in their order). A model other tables share (sub-parts) takes its part's
 * battle group, keyed by the GameCube file ("@part" names another's); a "=" row takes one of the remake's
 * aliases by rule ("=FILE", "/b", "/f": remake_3d.cpp rtAliasToken). */
{"GSO_Z1_1", "#hc78d65b1dcddd3b3"}, /* upside down (set 1 = Reverse, as S1/N1/K1) */
{"GSO_A1_1", "#hc78d65b1dcddd3b3"}, /* ? a still upside-down pose; the remake has no upside-down attack */
{"GSO_D1_1", "#h4adc0121dbdf0122"}, /* set 1 = Reverse; D1_2 C1, its third B1 */
{"GSO_Q1_1", "#h4acb0521dbd094bb"}, /* ? set 1 = Reverse; Q1_2 is E1, both loop 8 */
{"GSO_Z2_1", "#hc08da950d1a4aa68"}, /* upright (set 2: S2 WaitA1) */
{"GSO_G_1", "#hc0831950d19b6133"}, /* ? a still pose (0 frames against 2) */
{"@table", "c_gesso"}, /* our marker: every table its own address, emptied or not (remake_3d.cpp tableHome) */
