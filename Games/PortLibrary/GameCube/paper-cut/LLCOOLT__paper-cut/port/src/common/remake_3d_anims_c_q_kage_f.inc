/* Remake models: c_q_kage_f's GameCube animations to the remake's model, names only. Rows without a note are the
 * remake's own pairs (its model tables, read on the player's device); "@b": its battle
 * table where that differs from the field one. A note gives the reason for the others; "?" marks a
 * guess that needs watching. Checked by tools/port/anim_parity.py remake --char c_q_kage_f. */
/* Pruned 0.6.0: the remake's own pairs are read from the player's remake files at run time (remake_3d.cpp
 * rtAliasesFor, port/remake_models.h), never shipped. Left here: our own rows, and every row of a name that has
 * one (they answer for that name alone, in their order). A model other tables share (sub-parts) takes its part's
 * battle group, keyed by the GameCube file ("@part" names another's); a "=" row takes one of the remake's
 * aliases by rule ("=FILE", "/b", "/f": remake_3d.cpp rtAliasToken). */
{"KRT_S_1", "=#h269f609bf01632d2"}, /* the remake's table names a clip not in the model; 200 frames */
{"KRT_D_1", "#h71887bea9d87de72"}, /* ? 8 frames against 6 */
{"KRT_D_2", "#h718c03ea9d8afb61"}, /* ? 8 frames against 6 */
{"KRT_H_1", "#h2623a200b95a5383"}, /* by length (100) */
{"KRT_T_2", "=#h269f609bf01632d2"}, /* by name and length */
{"KRT_L_1", "#h8ab25afdafbbcf70"}, /* by length (6) */
{"KRT_L_2", "#h8ab25dfdafbbd489"}, /* by length (200) */
{"KRT_C_1", "#h862e31eb6ff0e63e"}, /* ? 8 frames against 6 */
{"KRT_O_2", "#hd07da6c1d66e46b5"}, /* ? the remake's table names a clip not in the model; 60 frames */
{"@table", "c_q_kage_f"}, /* our marker: every table its own address, emptied or not (remake_3d.cpp tableHome) */
