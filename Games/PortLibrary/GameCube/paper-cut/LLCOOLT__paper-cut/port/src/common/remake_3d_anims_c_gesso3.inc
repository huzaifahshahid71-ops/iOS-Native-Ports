/* Remake models: Blooper's left tentacle's GameCube animations (c_gesso3) to the remake's model, names only. Rows without a comment are the
 * remake's own pairs for the same GameCube name (its battle and field model tables); "@b": battle only; "?": a guess
 * by the letter and length, to watch. Checked by tools/port/anim_parity.py remake --char c_gesso3. */
/* Pruned 0.6.0: the remake's own pairs are read from the player's remake files at run time (remake_3d.cpp
 * rtAliasesFor, port/remake_models.h), never shipped. Left here: our own rows, and every row of a name that has
 * one (they answer for that name alone, in their order). A model other tables share (sub-parts) takes its part's
 * battle group, keyed by the GameCube file ("@part" names another's); a "=" row takes one of the remake's
 * aliases by rule ("=FILE", "/b", "/f": remake_3d.cpp rtAliasToken). */
{"GSO_Z1_1", "#h4586d2ad634dc0c1"}, /* the left arm's (N_L_) */
{"GSO_A1_3", "#hee6e4789cc606bd1"}, /* ? the left arm has one attack (its A1_3 is a still pose) */
{"GSO_D1_3", "#hae8b5d438d57c1a5"}, /* the left arm's; still (0 against 1) */
{"GSO_Q1_1", "#hae816a438d4f8337"}, /* ? the left arm's, loop 8 */
{"GSO_Q1_3", "#hae84ee438d52995a"}, /* ? the left arm's, loop 8 */
{"GSO_N1_1", "#h9746829189a05d70"}, /* the left arm's, loop 150 */
{"GSO_X1_1", "#h6f7d74e3ef482f79"}, /* the left arm's, loop 90 */
{"GSO_K1_1", "#hf47d49718d734e36"}, /* the left arm's, loop 56 */
{"@table", "c_gesso3"}, /* our marker: every table its own address, emptied or not (remake_3d.cpp tableHome) */
