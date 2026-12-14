/* Remake models: c_korutesu1's GameCube animations to the remake's model, names only. Rows without a note are the
 * remake's own pairs (its model tables, read on the player's device); "@b": its battle
 * table where that differs from the field one. A note gives the reason for the others; "?" marks a
 * guess that needs watching. Checked by tools/port/anim_parity.py remake --char c_korutesu1. */
/* Pruned 0.6.0: the remake's own pairs are read from the player's remake files at run time (remake_3d.cpp
 * rtAliasesFor, port/remake_models.h), never shipped. Left here: our own rows, and every row of a name that has
 * one (they answer for that name alone, in their order). A model other tables share (sub-parts) takes its part's
 * battle group, keyed by the GameCube file ("@part" names another's); a "=" row takes one of the remake's
 * aliases by rule ("=FILE", "/b", "/f": remake_3d.cpp rtAliasToken). */
{"@field", "battle"}, /* our rule: its battle part first outside battle too */
{"KRT_T_1", "=#h16e2f1f0aa7a8d9b"}, /* by name and length */
{"KRT_T_2", "=#h16e2f1f0aa7a8d9b"}, /* by name and length */
{"KRT_S_2", "=KAG"}, /* by name and length (8) */
{"KRT_D3_1", "#h4be147d086024535"}, /* ? 10 frames against 9 */
{"KRT_D3_2", "N_DamageF1"}, /* ? 12 frames against 10 */
{"@table", "c_korutesu1"}, /* our marker: every table its own address, emptied or not (remake_3d.cpp tableHome) */
