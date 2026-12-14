/* Remake models: c_karon_p's GameCube animations to the remake's model, names only. Rows without a note are the
 * remake's own pairs (its model tables, read on the player's device); "@b": its battle
 * table where that differs from the field one. A note gives the reason for the others; "?" marks a
 * guess that needs watching. Checked by tools/port/anim_parity.py remake --char c_karon_p. */
/* Pruned 0.6.0: the remake's own pairs are read from the player's remake files at run time (remake_3d.cpp
 * rtAliasesFor, port/remake_models.h), never shipped. Left here: our own rows, and every row of a name that has
 * one (they answer for that name alone, in their order). A model other tables share (sub-parts) takes its part's
 * battle group, keyed by the GameCube file ("@part" names another's); a "=" row takes one of the remake's
 * aliases by rule ("=FILE", "/b", "/f": remake_3d.cpp rtAliasToken). */
{"KRN_Z_1", "#hc0831950d19b6133"}, /* its stand in every state but damage */
{"KRN_S_1", "#hc0831950d19b6133"}, /* its stand in every state but damage */
{"KRN_W_1", "#hc0831950d19b6133"}, /* its stand in every state but damage */
{"KRN_R_1", "#hc0831950d19b6133"}, /* its stand in every state but damage */
{"KRN_T_1", "#hc0831950d19b6133"}, /* its stand in every state but damage */
{"KRN_A_1", "#hc0831950d19b6133"}, /* its stand in every state but damage */
{"KRN_A_2", "#hc0831950d19b6133"}, /* its stand in every state but damage */
{"KRN_A_3", "#hc0831950d19b6133"}, /* its stand in every state but damage */
{"KRN_A_4", "#hc0831950d19b6133"}, /* its stand in every state but damage */
{"KRN_D_1", "#hc0831950d19b6133"}, /* its stand in every state but damage */
{"KRN_D_2", "N_DamageF1"}, /* ? its collapse (20 frames against 10) */
{"KRN_D_3", "#hc0831950d19b6133"}, /* its stand in every state but damage */
{"KRN_D_4", "#hc0831950d19b6133"}, /* its stand in every state but damage */
{"KRN_Y_1", "#hc0831950d19b6133"}, /* its stand in every state but damage */
{"KRN_Y_2", "#hc0831950d19b6133"}, /* its stand in every state but damage */
{"KRN_K_1", "#hc0831950d19b6133"}, /* its stand in every state but damage */
{"KRN_N_1", "#hc0831950d19b6133"}, /* its stand in every state but damage */
{"KRN_X_1", "#hc0831950d19b6133"}, /* its stand in every state but damage */
{"KRN_Q_1", "#hc0831950d19b6133"}, /* its stand in every state but damage */
{"KRN_H_1", "#hc0831950d19b6133"}, /* its stand in every state but damage */
{"KRN_U_1", "#hc0831950d19b6133"}, /* its stand in every state but damage */
{"KRN_U_2", "#hc0831950d19b6133"}, /* its stand in every state but damage */
{"KRN_K_2", "#hc0831950d19b6133"}, /* its stand in every state but damage */
{"KRN_N_2", "#hc0831950d19b6133"}, /* its stand in every state but damage */
{"KRN_C_1", "#hc0831950d19b6133"}, /* its stand in every state but damage */
{"KRN_C_2", "#hc0831950d19b6133"}, /* its stand in every state but damage */
{"KRN_C_3", "#hc0831950d19b6133"}, /* its stand in every state but damage */
{"KRN_C_4", "#hc0831950d19b6133"}, /* its stand in every state but damage */
{"KRN_C_5", "#hc0831950d19b6133"}, /* its stand in every state but damage */
{"@table", "c_karon_p"}, /* our marker: every table its own address, emptied or not (remake_3d.cpp tableHome) */
