/* Remake models: c_mb_robo_2b's GameCube animations to the remake's model, names only. Rows without a note are the
 * remake's own pairs (its model tables, read on the player's device); "@b": its battle
 * table where that differs from the field one. A note gives the reason for the others; "?" marks a
 * guess that needs watching. Checked by tools/port/anim_parity.py remake --char c_mb_robo_2b. */
/* Pruned 0.6.0: the remake's own pairs are read from the player's remake files at run time (remake_3d.cpp
 * rtAliasesFor, port/remake_models.h), never shipped. Left here: our own rows, and every row of a name that has
 * one (they answer for that name alone, in their order). A model other tables share (sub-parts) takes its part's
 * battle group, keyed by the GameCube file ("@part" names another's); a "=" row takes one of the remake's
 * aliases by rule ("=FILE", "/b", "/f": remake_3d.cpp rtAliasToken). */
{"MGN_Z_1", "#hc08da950d1a4aa68"}, /* ? (2a's P_1) */
{"MGN_Z_2", "#hc0831950d19b6133"}, /* ? (2a's Z_1) */
{"MGN_A1_5", "#hc8b71b4802f4f9b0"}, /* by name */
{"MGN_A1_10", "#h042a735d064f8124"}, /* by name and length (50) */
{"MGN_A4_1", "#hc8a6234802e69415"}, /* by name and length (100) */
{"MGN_L_1", "#h1f005c248463d74a"}, /* ? the remake's table names MGN_L_1 itself; a still frame */
{"@table", "c_mb_robo_2b"}, /* our marker: every table its own address, emptied or not (remake_3d.cpp tableHome) */
