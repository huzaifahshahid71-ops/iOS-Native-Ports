/* Remake models: Luigi's GameCube animations (c_luigi; its back names "S_1R" use the front's: the remake has no
 * back model of his) to the remake's model, names only. L_* is the letter scene (aaa_00), the remake's letter clips.
 * "M_..." rows: Play as Luigi (c_luigi_pc, which plays Mario's names) where Mario's own remake animation isn't one
 * of his. A row marked "?" is a guess that needs watching. Checked by tools/port/anim_parity.py remake --char c_luigi. */
/* Pruned 0.6.0: the remake's own pairs are read from the player's remake files at run time (remake_3d.cpp
 * rtAliasesFor, port/remake_models.h), never shipped. Left here: our own rows, and every row of a name that has
 * one (they answer for that name alone, in their order). A model other tables share (sub-parts) takes its part's
 * battle group, keyed by the GameCube file ("@part" names another's); a "=" row takes one of the remake's
 * aliases by rule ("=FILE", "/b", "/f": remake_3d.cpp rtAliasToken). */
/* Play as: Mario's names (@b: battle) where Mario's remake animation isn't one of this model's: the pick's
 * own map (play_as_picks_pc.c) through the rows above, else this model's of the same verb (or the nearest verb, "?") */
{"M_S_3", "N_WaitA1"}, /* Mario's N_WaitB1 */
{"M_O_1", "#h83f8958fca94a795"}, /* Mario's clip ? */
{"M_O_2", "#h83f8958fca94a795"}, /* Mario's clip ? */
{"M_D_2", "#h4beebfd0860d9b79"}, /* Mario's clip */
{"M_U_3", "N_JumpA1"}, /* Mario's clip ? */
{"M_D_6", "#hfe6e6da7964cdf90"}, /* Mario's clip ? */
{"M_P_1", "#h7bffb49cf9be6499"}, /* Mario's clip ? */
{"M_P_2", "#h7bffb49cf9be6499"}, /* Mario's clip ? */
{"M_I_1", "#h256c8d1b225b6aa3"}, /* Mario's clip ? */
{"M_I_2", "#hcb7eb337fbb35a1a"}, /* Play as: T_1 */
{"M_I_3", "#hcb7eb337fbb35a1a"}, /* Play as: T_1 */
{"M_I_S", "#hfe6e6da7964cdf90"}, /* Mario's clip ? */
{"M_X_1", "#hfe6e6da7964cdf90"}, /* Mario's clip ? */
{"M_I_U", "N_WaitA1"}, /* Mario's clip ? */
{"M_A_1A", "#hdabaf5b2c1d8c991"}, /* Mario's clip ? */
{"M_A_1B", "N_JumpA1"}, /* Mario's clip ? */
{"M_U_2", "N_WaitA1"}, /* Mario's clip ? */
{"M_W_7", "#h83f8958fca94a795"}, /* Mario's clip */
{"M_C_1", "#h4beebfd0860d9b79"}, /* Mario's clip ? */
{"M_C_2", "N_WaitA1"}, /* Mario's clip ? */
{"M_Y_1", "N_JumpA1"}, /* Mario's clip ? */
{"M_Y_2", "#hdabaf5b2c1d8c991"}, /* Mario's clip ? */
{"M_Y_3", "N_JumpA1"}, /* Mario's clip ? */
{"M_A_2A", "#h256c8d1b225b6aa3"}, /* Mario's clip ? */
{"M_A_2B", "#h83f8958fca94a795"}, /* Mario's clip */
{"M_J_5B", "N_JumpA1"}, /* Mario's clip */
{"M_W_6", "#h83f8958fca94a795"}, /* Mario's clip */
{"M_V_2", "#h7bffb49cf9be6499"}, /* Mario's clip ? */
{"M_O_2R", "#h83f8958fca94a795"}, /* Mario's clip ? */
{"M_I_2R", "#hcb7eb337fbb35a1a"}, /* Play as: T_1R */
{"M_I_3R", "#hcb7eb337fbb35a1a"}, /* Play as: T_1R */
{"M_U_2R", "N_WaitA1"}, /* Mario's clip ? */
{"M_C_1R", "#h4beebfd0860d9b79"}, /* Mario's clip ? */
{"M_W_4A", "#h83f8958fca94a795"}, /* Mario's clip */
{"M_W_4B", "#h83f8958fca94a795"}, /* Mario's clip */
{"M_W_4C", "#h83f8958fca94a795"}, /* Mario's clip */
{"M_I_5", "#h256c8d1b225b6aa3"}, /* Mario's clip ? */
{"M_I_6", "#h256c8d1b225b6aa3"}, /* Mario's clip ? */
{"M_I_7", "#h256c8d1b225b6aa3"}, /* Mario's clip ? */
{"M_I_G", "#h7bffb49cf9be6499"}, /* Mario's clip ? */
{"M_I_M", "#hcb7eb337fbb35a1a"}, /* Mario's clip ? */
{"M_I_N", "N_WaitA1"}, /* Mario's clip ? */
{"M_I_O", "#h4beebcd0860d9660"}, /* Mario's clip ? */
{"M_I_Z", "#hfc33cc41ba2f6667"}, /* Mario's clip ? */
{"M_D_7", "#hfe6e6da7964cdf90"}, /* Mario's clip ? */
{"M_D_7B", "#h4beebfd0860d9b79"}, /* Mario's clip ? */
{"M_D_8", "#h4beebfd0860d9b79"}, /* Mario's clip ? */
{"M_N_3", "#h7bffb49cf9be6499"}, /* Mario's clip */
{"M_N_H", "#hfc33cc41ba2f6667"}, /* Mario's clip */
{"M_L_1", "#h671bd23cdfceaf51"}, /* Mario's clip ? */
{"M_L_2", "#h671bcf3cdfceaa38"}, /* Mario's clip ? */
{"M_L_3", "#h671bcf3cdfceaa38"}, /* Mario's clip ? */
{"M_L_4", "#h671bd23cdfceaf51"}, /* Mario's clip ? */
{"M_N_9", "#h671bd23cdfceaf51"}, /* Mario's clip ? */
{"M_N_10", "N_WaitA1"}, /* Mario's clip ? */
{"M_F_1", "N_WaitA1"}, /* Mario's clip ? */
{"M_F_2", "#h9d88bd7754ca1e68"}, /* Mario's clip ? */
{"M_C_3", "#h256c8d1b225b6aa3"}, /* Mario's clip ? */
{"M_W_5", "#h83f8958fca94a795"}, /* Mario's clip */
{"M_S_1@b", "=MAR/f"}, /* Play as: S_1 */
{"M_S_3@b", "N_WaitA1"}, /* Mario's N_WaitB1 */
{"M_J_1D@b", "N_JumpA1"}, /* Mario's clip ? */
{"M_N_5@b", "#h4beebfd0860d9b79"}, /* Mario's clip ? */
{"M_N_8@b", "#h7bffb49cf9be6499"}, /* Mario's clip ? */
{"M_C_2@b", "N_WaitA1"}, /* Mario's clip ? */
{"M_C_3@b", "N_WaitA1"}, /* Mario's clip ? */
{"M_I_1@b", "#h256c8d1b225b6aa3"}, /* Mario's clip ? */
{"M_I_2@b", "#hcb7eb337fbb35a1a"}, /* Play as: T_1 */
{"M_I_S@b", "#hfe6e6da7964cdf90"}, /* Mario's clip ? */
{"M_X_1@b", "#hfe6e6da7964cdf90"}, /* Mario's clip ? */
{"M_I_O@b", "#h4beebcd0860d9660"}, /* Mario's clip ? */
{"M_P_1@b", "#h7bffb49cf9be6499"}, /* Mario's clip ? */
{"M_U_2@b", "N_WaitA1"}, /* Mario's clip ? */
{"M_C_1@b", "#h4beebfd0860d9b79"}, /* Mario's clip ? */
{"M_C_4@b", "#hfe6e6da7964cdf90"}, /* Mario's clip ? */
{"M_Z_10@b", "#h4beebfd0860d9b79"}, /* Mario's clip ? */
{"M_D_2@b", "#h4beebfd0860d9b79"}, /* Mario's clip */
{"M_Z_11@b", "#h4beebfd0860d9b79"}, /* Mario's clip ? */
{"M_U_3@b", "N_JumpA1"}, /* Mario's clip ? */
{"M_D_6@b", "#hfe6e6da7964cdf90"}, /* Mario's clip ? */
{"M_D_7@b", "#hfe6e6da7964cdf90"}, /* Mario's clip ? */
{"M_V_1@b", "#h7bffb49cf9be6499"}, /* Mario's clip ? */
{"M_V_2@b", "#h7bffb49cf9be6499"}, /* Mario's clip ? */
{"M_A_1A@b", "#hdabaf5b2c1d8c991"}, /* Mario's clip ? */
{"M_A_1B@b", "N_JumpA1"}, /* Mario's clip ? */
{"M_A_3A@b", "#h4beebfd0860d9b79"}, /* Mario's clip */
{"M_A_3B@b", "#h4beebfd0860d9b79"}, /* Mario's clip */
{"M_A_4@b", "#h4beebfd0860d9b79"}, /* Mario's clip */
{"M_A_5@b", "#h4beebfd0860d9b79"}, /* Mario's clip ? */
{"M_A_6@b", "#h4beebfd0860d9b79"}, /* Mario's clip */
{"M_P_2@b", "#h7bffb49cf9be6499"}, /* Mario's clip ? */
{"@table", "c_luigi"}, /* our marker: every table its own address, emptied or not (remake_3d.cpp tableHome) */
