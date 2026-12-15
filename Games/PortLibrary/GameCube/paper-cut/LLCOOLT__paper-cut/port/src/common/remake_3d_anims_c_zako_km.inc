/* Remake models: c_zako_km's GameCube animations to the remake's model, names only. Rows without a note are the
 * remake's own pairs (its model tables, read on the player's device); "@b": its battle
 * table where that differs from the field one. A note gives the reason for the others; "?" marks a
 * guess that needs watching. Checked by tools/port/anim_parity.py remake --char c_zako_km. */
/* Pruned 0.6.0: the remake's own pairs are read from the player's remake files at run time (remake_3d.cpp
 * rtAliasesFor, port/remake_models.h), never shipped. Left here: our own rows, and every row of a name that has
 * one (they answer for that name alone, in their order). A model other tables share (sub-parts) takes its part's
 * battle group, keyed by the GameCube file ("@part" names another's); a "=" row takes one of the remake's
 * aliases by rule ("=FILE", "/b", "/f": remake_3d.cpp rtAliasToken). */
{"A_1", "=BOMB"}, /* by length (64) */
{"A_2", "#hc8b7224802f50595"}, /* by length (36) */
{"B_1", "#he0cfca41848da5eb"}, /* ? the flask held */
{"@table", "c_zako_km"}, /* our marker: every table its own address, emptied or not (remake_3d.cpp tableHome) */
