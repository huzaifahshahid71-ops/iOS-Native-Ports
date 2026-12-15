/* Remake models: Peach's GameCube animations (c_peach, c_peach_r) to the remake's model, names only.
 * Her looks are the GameCube's numbered sets (peach.c: 1 plain, 2 after the shower, 3 invisible, 4 uneasy,
 * 5 happy, 6 angry, 7 ordinary, 8 carrying), each one of the remake's clip sets; frame counts match.
 * Back names (P_S_1R) use the front's row unless listed. "M_..." rows: Play as Peach (c_peach_pc, c_peach_r_pc,
 * which play Mario's names) where Mario's own remake animation isn't one of hers. A row marked "?" is a guess
 * that needs watching. Checked by tools/port/anim_parity.py remake --char c_peach. */
/* Pruned 0.6.0: the remake's own pairs are read from the player's remake files at run time (remake_3d.cpp
 * rtAliasesFor, port/remake_models.h), never shipped. Left here: our own rows, and every row of a name that has
 * one (they answer for that name alone, in their order). A model other tables share (sub-parts) takes its part's
 * battle group, keyed by the GameCube file ("@part" names another's); a "=" row takes one of the remake's
 * aliases by rule ("=FILE", "/b", "/f": remake_3d.cpp rtAliasToken). */
{"P_A_1R", "=#h62581ed94c979b4e"},
/* Play as: Mario's names (@b: battle) where Mario's remake animation isn't one of this model's: the pick's
 * own map (play_as_picks_pc.c) through the rows above, else this model's of the same verb (or the nearest verb, "?") */
{"M_S_3", "N_WaitA1"}, /* Mario's N_WaitB1 */
{"M_J_1A", "#hc8b71f4802f5007c"}, /* Play as: P_A_1 */
{"M_J_1B", "#hc8ad2f4802ecc727"}, /* Play as: P_A_2 */
{"M_J_1C", "#hc8ad2f4802ecc727"}, /* Play as: P_A_2 */
{"M_H_1", "#hc8b71f4802f5007c"}, /* Mario's clip ? */
{"M_H_2", "#hc8b71f4802f5007c"}, /* Mario's clip ? */
{"M_H_3", "#hc8b71f4802f5007c"}, /* Mario's clip ? */
{"M_H_3A", "#hc8b71f4802f5007c"}, /* Mario's clip ? */
{"M_H_3B", "#hc8b71f4802f5007c"}, /* Mario's clip ? */
{"M_H_4", "#hc8ad2f4802ecc727"}, /* Mario's clip ? */
{"M_H_5", "#hc8b71f4802f5007c"}, /* Mario's clip ? */
{"M_H_6", "#hc8b71f4802f5007c"}, /* Mario's clip ? */
{"M_H_6A", "#hc8b71f4802f5007c"}, /* Mario's clip ? */
{"M_H_6B", "#hc8b71f4802f5007c"}, /* Mario's clip ? */
{"M_H_7", "#hc8b71f4802f5007c"}, /* Mario's clip ? */
{"M_H_8", "#hc8b71f4802f5007c"}, /* Mario's clip ? */
{"M_H_9", "#hc8b71f4802f5007c"}, /* Mario's clip ? */
{"M_H_9A", "#hc8b71f4802f5007c"}, /* Mario's clip ? */
{"M_H_9B", "#hc8b71f4802f5007c"}, /* Mario's clip ? */
{"M_O_1", "#h83f8958fca94a795"}, /* Mario's clip ? */
{"M_O_2", "#h83f8958fca94a795"}, /* Mario's clip ? */
{"M_D_2", "#h4beebfd0860d9b79"}, /* Mario's clip */
{"M_U_3", "#h2b40f6c273cef444"}, /* Mario's clip ? */
{"M_D_6", "#h9d7e2c7754c0d380"}, /* Play as: P_S_4 */
{"M_P_1", "#hc30b2aece5e7be62"}, /* Mario's clip ? */
{"M_P_2", "#hc30b2aece5e7be62"}, /* Mario's clip ? */
{"M_I_2", "#hcb7eb337fbb35a1a"}, /* Play as: P_T_1 */
{"M_I_3", "#hcb7eb337fbb35a1a"}, /* Play as: P_T_1 */
{"M_I_S", "#h9d7e2c7754c0d380"}, /* Play as: P_S_4 */
{"M_X_1", "#h9d7ac87754bdf3bd"}, /* Play as: P_S_5 */
{"M_I_U", "N_WaitA1"}, /* Mario's clip ? */
{"M_U_2", "N_WaitA1"}, /* Mario's clip ? */
{"M_W_7", "#h83f8958fca94a795"}, /* Mario's clip */
{"M_C_1", "#h726b79f7b83cd576"}, /* Mario's clip ? */
{"M_C_2", "#h2cf56ac1bbbfdda6"}, /* Mario's clip ? */
{"M_A_2A", "#h256c8d1b225b6aa3"}, /* Mario's clip ? */
{"M_A_2B", "#h83f8958fca94a795"}, /* Mario's clip */
{"M_A_2C", "#hc8b71f4802f5007c"}, /* Mario's clip ? */
{"M_B_3", "#hfc33cc41ba2f6667"}, /* Mario's clip */
{"M_W_6", "#h83f8958fca94a795"}, /* Mario's clip */
{"M_V_2", "#h9d7ac87754bdf3bd"}, /* Play as: P_S_5 */
{"M_I_Y", "#hfc33cc41ba2f6667"}, /* Mario's clip */
{"M_J_1BR", "#h929413d4cdb841c6"}, /* Play as: P_A_1R */
{"M_J_1CR", "#h929413d4cdb841c6"}, /* Play as: P_A_1R */
{"M_H_1R", "#hc8b71f4802f5007c"}, /* Mario's clip ? */
{"M_H_2R", "#hc8b71f4802f5007c"}, /* Mario's clip ? */
{"M_H_4R", "#hc8b71f4802f5007c"}, /* Mario's clip ? */
{"M_H_5R", "#hc8b71f4802f5007c"}, /* Mario's clip ? */
{"M_H_7R", "#hc8b71f4802f5007c"}, /* Mario's clip ? */
{"M_H_8R", "#hc8b71f4802f5007c"}, /* Mario's clip ? */
{"M_O_2R", "#h83f8958fca94a795"}, /* Mario's clip ? */
{"M_I_2R", "#hcb7eb337fbb35a1a"}, /* Play as: P_T_1R (the US/JP talk pose from behind; Mario's row was an item pose) */
{"M_I_3R", "#hcb7eb337fbb35a1a"}, /* Play as: P_T_1R */
{"M_U_2R", "N_WaitA1"}, /* Mario's clip ? */
{"M_C_1R", "#h726b79f7b83cd576"}, /* Mario's clip ? */
{"M_N_11", "#hc30b2aece5e7be62"}, /* Mario's clip ? */
{"M_I_5", "#h256c8d1b225b6aa3"}, /* Mario's clip ? */
{"M_I_6", "#h6d2446296d90eb43"}, /* Mario's clip */
{"M_I_7", "#h6d2446296d90eb43"}, /* Mario's clip */
{"M_I_G", "#hc30b2aece5e7be62"}, /* Mario's clip ? */
{"M_I_M", "#hcb7eb337fbb35a1a"}, /* Mario's clip ? */
{"M_I_N", "#h2cf56ac1bbbfdda6"}, /* Mario's clip ? */
{"M_I_O", "#h726b79f7b83cd576"}, /* Mario's clip ? */
{"M_I_Z", "#h2cf56ac1bbbfdda6"}, /* Mario's clip ? */
{"M_D_7", "#h2ce89b90fad4c19b"}, /* Mario's clip ? */
{"M_D_7B", "#h4beebfd0860d9b79"}, /* Mario's clip ? */
{"M_D_8", "#h726b79f7b83cd576"}, /* Mario's clip ? */
{"M_N_1", "#hc30b2aece5e7be62"}, /* Mario's clip ? */
{"M_N_2", "#hc30b2aece5e7be62"}, /* Mario's clip ? */
{"M_N_3", "#hc30b2aece5e7be62"}, /* Mario's clip ? */
{"M_N_5B", "#ha00eb56951e80b19"}, /* Mario's clip ? */
{"M_L_1", "#h256c8d1b225b6aa3"}, /* Mario's clip ? */
{"M_L_2", "#h256c8e1b225b6c56"}, /* Mario's clip ? */
{"M_L_3", "#h256c8e1b225b6c56"}, /* Mario's clip ? */
{"M_L_4", "#h256c8d1b225b6aa3"}, /* Mario's clip ? */
{"M_N_9", "#h256c8d1b225b6aa3"}, /* Mario's clip ? */
{"M_N_10", "N_WaitA1"}, /* Mario's clip ? */
{"M_N_B", "#ha00eb56951e80b19"}, /* Mario's clip ? */
{"M_N_C", "#ha00eb56951e80b19"}, /* Mario's clip ? */
{"M_F_1", "N_WaitA1"}, /* Mario's clip ? */
{"M_F_2", "N_WaitA1"}, /* Mario's clip ? */
{"M_C_3", "#h256c8d1b225b6aa3"}, /* Mario's clip ? */
{"M_S_1@b", "=MAR/f"}, /* Play as: P_S_1 */
{"M_S_3@b", "N_WaitA1"}, /* Mario's N_WaitB1 */
{"M_J_1B@b", "#hc8ad2f4802ecc727"}, /* Play as: P_A_2 */
{"M_J_1C@b", "#hc8ad2f4802ecc727"}, /* Play as: P_A_2 */
{"M_H_1A@b", "#hc8b71f4802f5007c"}, /* Mario's clip ? */
{"M_H_1B@b", "#hc8b71f4802f5007c"}, /* Mario's clip ? */
{"M_H_1C@b", "#hc8b71f4802f5007c"}, /* Mario's clip ? */
{"M_H_2@b", "#hc8b71f4802f5007c"}, /* Mario's clip ? */
{"M_H_2A@b", "#hc8b71f4802f5007c"}, /* Mario's clip ? */
{"M_H_2B@b", "#hc8b71f4802f5007c"}, /* Mario's clip ? */
{"M_H_3@b", "#hc8ad2f4802ecc727"}, /* Mario's clip ? */
{"M_H_4@b", "#hc8b71f4802f5007c"}, /* Mario's clip ? */
{"M_H_5A@b", "#hc8b71f4802f5007c"}, /* Mario's clip ? */
{"M_H_5B@b", "#hc8b71f4802f5007c"}, /* Mario's clip ? */
{"M_H_5C@b", "#hc8b71f4802f5007c"}, /* Mario's clip ? */
{"M_H_6@b", "#hc8b71f4802f5007c"}, /* Mario's clip ? */
{"M_H_6A@b", "#hc8b71f4802f5007c"}, /* Mario's clip ? */
{"M_H_6B@b", "#hc8b71f4802f5007c"}, /* Mario's clip ? */
{"M_H_7@b", "#hc8ad2f4802ecc727"}, /* Mario's clip ? */
{"M_H_8@b", "#hc8b71f4802f5007c"}, /* Mario's clip ? */
{"M_H_9A@b", "#hc8b71f4802f5007c"}, /* Mario's clip ? */
{"M_H_9B@b", "#hc8b71f4802f5007c"}, /* Mario's clip ? */
{"M_H_9C@b", "#hc8b71f4802f5007c"}, /* Mario's clip ? */
{"M_H_10@b", "#hc8b71f4802f5007c"}, /* Mario's clip ? */
{"M_H_10A@b", "#hc8b71f4802f5007c"}, /* Mario's clip ? */
{"M_H_10B@b", "#hc8b71f4802f5007c"}, /* Mario's clip ? */
{"M_H_11@b", "#hc8b71f4802f5007c"}, /* Mario's clip ? */
{"M_H_12@b", "#hc8b71f4802f5007c"}, /* Mario's clip ? */
{"M_H_13@b", "#hc8b71f4802f5007c"}, /* Mario's clip ? */
{"M_H_14@b", "#hc8ad2f4802ecc727"}, /* Mario's clip ? */
{"M_H_15@b", "#hc8b71f4802f5007c"}, /* Mario's clip ? */
{"M_H_16@b", "#hc8b71f4802f5007c"}, /* Mario's clip ? */
{"M_H_17A@b", "#hc8b71f4802f5007c"}, /* Mario's clip ? */
{"M_H_17B@b", "#hc8b71f4802f5007c"}, /* Mario's clip ? */
{"M_H_17C@b", "#hc8b71f4802f5007c"}, /* Mario's clip ? */
{"M_H_18A@b", "#hc8ad2f4802ecc727"}, /* Mario's clip ? */
{"M_H_18B@b", "#hc8b71f4802f5007c"}, /* Mario's clip ? */
{"M_H_18C@b", "#hc8b71f4802f5007c"}, /* Mario's clip ? */
{"M_H_19A@b", "#hc8b71f4802f5007c"}, /* Mario's clip ? */
{"M_H_19B@b", "#hc8b71f4802f5007c"}, /* Mario's clip ? */
{"M_H_19C@b", "#hc8b71f4802f5007c"}, /* Mario's clip ? */
{"M_N_5@b", "#h4beebfd0860d9b79"}, /* Mario's clip ? */
{"M_N_8@b", "#h9d7ac87754bdf3bd"}, /* Play as: P_S_5 */
{"M_N_C@b", "#ha00eb56951e80b19"}, /* Mario's clip ? */
{"M_C_2@b", "#h2cf56ac1bbbfdda6"}, /* Mario's clip ? */
{"M_C_2A@b", "#hc8b71f4802f5007c"}, /* Mario's clip ? */
{"M_C_2B@b", "#hc8b71f4802f5007c"}, /* Mario's clip ? */
{"M_C_2C@b", "#hc8b71f4802f5007c"}, /* Mario's clip ? */
{"M_C_3@b", "#hc30b2aece5e7be62"}, /* Mario's clip ? */
{"M_I_2@b", "#hcb7eb337fbb35a1a"}, /* Play as: P_T_1 */
{"M_I_S@b", "#h9d7e2c7754c0d380"}, /* Play as: P_S_4 */
{"M_X_1@b", "#h9d7ac87754bdf3bd"}, /* Play as: P_S_5 */
{"M_I_O@b", "#h726b79f7b83cd576"}, /* Mario's clip ? */
{"M_I_Y@b", "#hfc33cc41ba2f6667"}, /* Mario's clip */
{"M_P_1@b", "#hc30b2aece5e7be62"}, /* Mario's clip ? */
{"M_U_2@b", "N_WaitA1"}, /* Mario's clip ? */
{"M_C_1@b", "#h726b79f7b83cd576"}, /* Mario's clip ? */
{"M_C_4@b", "#h2ce89b90fad4c19b"}, /* Mario's clip ? */
{"M_D_2@b", "#h4beebfd0860d9b79"}, /* Mario's clip */
{"M_U_3@b", "#h2b40f6c273cef444"}, /* Mario's clip ? */
{"M_D_6@b", "#h9d7e2c7754c0d380"}, /* Play as: P_S_4 */
{"M_D_7@b", "#h2ce89b90fad4c19b"}, /* Mario's clip ? */
{"M_V_1@b", "#h9d7ac87754bdf3bd"}, /* Play as: P_S_5 */
{"M_V_2@b", "#h9d7ac87754bdf3bd"}, /* Play as: P_S_5 */
{"M_B_3@b", "#hfc33cc41ba2f6667"}, /* Mario's clip */
{"M_A_3A@b", "#h4beebfd0860d9b79"}, /* Mario's clip */
{"M_A_3B@b", "#h4beebfd0860d9b79"}, /* Mario's clip */
{"M_A_4@b", "#h4beebfd0860d9b79"}, /* Mario's clip */
{"M_A_5@b", "#h4beebfd0860d9b79"}, /* Mario's clip ? */
{"M_A_6@b", "#h4beebfd0860d9b79"}, /* Mario's clip */
{"M_P_2@b", "#hc30b2aece5e7be62"}, /* Mario's clip ? */
{"M_N_2@b", "#hc30b2aece5e7be62"}, /* Mario's clip ? */
{"@table", "c_peach"}, /* our marker: every table its own address, emptied or not (remake_3d.cpp tableHome) */
