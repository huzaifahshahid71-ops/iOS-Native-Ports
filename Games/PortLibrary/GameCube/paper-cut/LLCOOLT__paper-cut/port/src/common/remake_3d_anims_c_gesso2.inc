/* Remake models: Blooper's right tentacle's GameCube animations (c_gesso2) to the remake's model, names only. Rows without a comment are the
 * remake's own pairs for the same GameCube name (its battle and field model tables); "@b": battle only; "?": a guess
 * by the letter and length, to watch. Checked by tools/port/anim_parity.py remake --char c_gesso2. */
/* Pruned 0.6.0: the remake's own pairs are read from the player's remake files at run time (remake_3d.cpp
 * rtAliasesFor, port/remake_models.h), never shipped. Left here: our own rows, and every row of a name that has
 * one (they answer for that name alone, in their order). A model other tables share (sub-parts) takes its part's
 * battle group, keyed by the GameCube file ("@part" names another's); a "=" row takes one of the remake's
 * aliases by rule ("=FILE", "/b", "/f": remake_3d.cpp rtAliasToken). */
{"GSO_Z1_1", "#h49796a41a70c3c77"}, /* the right arm's (N_R_) */
{"GSO_D1_3", "#hf788878efb0e8963"}, /* the right arm's; still (0 against 1) */
{"GSO_Q1_1", "#hf78c108efb11a805"}, /* ? the right arm's, loop 8 */
{"GSO_Q1_3", "#hf78f948efb14be28"}, /* ? the right arm's, loop 8 */
{"GSO_N1_1", "#h0f533c50cf8db81e"}, /* the right arm's, loop 150 */
{"GSO_X1_1", "#h9ddfb75721485767"}, /* the right arm's, loop 90 */
{"GSO_K1_1", "#h57b0f999d7011a64"}, /* the right arm's, loop 56 */
{"@table", "c_gesso2"}, /* our marker: every table its own address, emptied or not (remake_3d.cpp tableHome) */
