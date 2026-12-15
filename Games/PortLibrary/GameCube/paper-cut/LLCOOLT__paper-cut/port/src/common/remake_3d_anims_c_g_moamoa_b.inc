/* Remake models: c_g_moamoa_b's GameCube animations to the remake's model, names only. Rows without a note are the
 * remake's own pairs (its model tables, read on the player's device); "@b": its battle
 * table where that differs from the field one. A note gives the reason for the others; "?" marks a
 * guess that needs watching. Checked by tools/port/anim_parity.py remake --char c_g_moamoa_b. */
/* Pruned 0.6.0: the remake's own pairs are read from the player's remake files at run time (remake_3d.cpp
 * rtAliasesFor, port/remake_models.h), never shipped. Left here: our own rows, and every row of a name that has
 * one (they answer for that name alone, in their order). A model other tables share (sub-parts) takes its part's
 * battle group, keyed by the GameCube file ("@part" names another's); a "=" row takes one of the remake's
 * aliases by rule ("=FILE", "/b", "/f": remake_3d.cpp rtAliasToken). */
{"L_1_1", "#h78d333ad1cca0ce7"}, /* by the row's order (120) */
{"L_1_2", "#h78d334ad1cca0e9a"}, /* by the row's order (220) */
{"L_1_3", "#h78d335ad1cca104d"}, /* by the row's order (60) */
{"T_1", "=BOMB"}, /* by length (16) */
{"T_1C", "#hdb7a3b77710deecc"}, /* by name (24) */
{"T_1B", "#hdb773777710bb229"}, /* by name (24) */
{"T_1A", "#hdb73cf777108cb9a"}, /* by name (24) */
{"L_2_2", "#hc1d5f35749199b36"}, /* by the row's order (60) */
{"S_2", "=/b"},
{"T_2", "#hf970d16bde2c64ee"}, /* by length (20) */
{"@table", "c_g_moamoa_b"}, /* our marker: every table its own address, emptied or not (remake_3d.cpp tableHome) */
