/* Remake models: Bowser's GameCube animations (c_koopa, field and battle) to the remake's model, names
 * only. The remake keeps the GameCube's numbering and frame counts (KPA_S_1..S_8 = N_WaitA1..H1: 360, 360, 120,
 * 360, 240, 120, 64, 360; KPA_U_1..3 = its three change clips: 16, 8, 10). "M_..." rows: Play as Bowser (c_koopa_pc,
 * c_koopa_r_pc, which play Mario's names) where Mario's own remake animation isn't one of his. A row marked "?" is
 * a guess that needs watching. Checked by tools/port/anim_parity.py remake --char c_koopa. */
/* Pruned 0.6.0: the remake's own pairs are read from the player's remake files at run time (remake_3d.cpp
 * rtAliasesFor, port/remake_models.h), never shipped. Left here: our own rows, and every row of a name that has
 * one (they answer for that name alone, in their order). A model other tables share (sub-parts) takes its part's
 * battle group, keyed by the GameCube file ("@part" names another's); a "=" row takes one of the remake's
 * aliases by rule ("=FILE", "/b", "/f": remake_3d.cpp rtAliasToken). */
/* Play as: Mario's names (@b: battle) where Mario's remake animation isn't one of this model's: the pick's
 * own map (play_as_picks_pc.c) through the rows above, else this model's of the same verb (or the nearest verb, "?") */
{"M_H_1", "#hc8b7224802f50595"}, /* Play as: KPA_A_1B */
{"M_H_2", "#hc8b7224802f50595"}, /* Mario's clip ? */
{"M_H_3", "#hc8b7214802f503e2"}, /* Mario's clip ? */
{"M_H_3A", "#hc8b7214802f503e2"}, /* Mario's clip ? */
{"M_H_3B", "#hc8b7214802f503e2"}, /* Mario's clip ? */
{"M_H_4", "#hc8b7224802f50595"}, /* Play as: KPA_A_1B */
{"M_H_5", "#hc8ad304802ecc8da"}, /* Mario's clip ? */
{"M_H_6", "#hc8ad314802ecca8d"}, /* Mario's clip ? */
{"M_H_6A", "#hc8ad314802ecca8d"}, /* Mario's clip ? */
{"M_H_6B", "#hc8ad314802ecca8d"}, /* Mario's clip ? */
{"M_H_7", "#hc8b7224802f50595"}, /* Play as: KPA_A_1B */
{"M_H_8", "#hc8b0324802ef0217"}, /* Mario's clip ? */
{"M_H_9", "#hc8b0314802ef0064"}, /* Mario's clip ? */
{"M_H_9A", "#hc8b0314802ef0064"}, /* Mario's clip ? */
{"M_H_9B", "#hc8b0314802ef0064"}, /* Mario's clip ? */
{"M_O_1", "#h83f8958fca94a795"}, /* Mario's clip ? */
{"M_O_2", "#h83f50d8fca918aa6"}, /* Mario's clip ? */
{"M_U_3", "#h37fb52a367d90094"}, /* Play as: KPA_U_1 */
{"M_D_6", "#h4beebfd0860d9b79"}, /* Play as: KPA_D_1 */
{"M_P_1", "#h921880e15ad2d47c"}, /* Mario's clip ? */
{"M_P_2", "#h921880e15ad2d47c"}, /* Mario's clip ? */
{"M_I_2", "#hcb7eb337fbb35a1a"}, /* Play as: KPA_T_1 */
{"M_I_3", "#hcb7eb337fbb35a1a"}, /* Play as: KPA_T_1 */
{"M_X_1", "#h8f8375eb07db803e"}, /* Play as: KPA_X_1 */
{"M_I_U", "N_WaitA1"}, /* Mario's clip ? */
{"M_A_1A", "#hdabaf5b2c1d8c991"}, /* Mario's clip ? */
{"M_A_1B", "N_JumpA1"}, /* Mario's clip ? */
{"M_U_2", "N_WaitA1"}, /* Mario's clip ? */
{"M_C_1", "#h4beebfd0860d9b79"}, /* Mario's clip ? */
{"M_C_2", "N_WaitB1"}, /* Mario's clip ? */
{"M_Y_1", "N_JumpA1"}, /* Mario's clip ? */
{"M_Y_2", "#hdabaf5b2c1d8c991"}, /* Mario's clip ? */
{"M_Y_3", "N_JumpA1"}, /* Mario's clip ? */
{"M_A_2A", "#h6d2446296d90eb43"}, /* Mario's clip ? */
{"M_A_2C", "#hc8b71f4802f5007c"}, /* Mario's clip ? */
{"M_V_2", "#h8f8375eb07db803e"}, /* Play as: KPA_X_1 */
{"M_H_1R", "#hc8b7224802f50595"}, /* Play as: KPA_A_1B */
{"M_H_2R", "#hc8b7224802f50595"}, /* Mario's clip ? */
{"M_H_4R", "#hc8b7224802f50595"}, /* Play as: KPA_A_1B */
{"M_H_5R", "#hc8b7224802f50595"}, /* Mario's clip ? */
{"M_H_7R", "#hc8b7224802f50595"}, /* Play as: KPA_A_1B */
{"M_H_8R", "#hc8b7224802f50595"}, /* Mario's clip ? */
{"M_O_2R", "#h83f8958fca94a795"}, /* Mario's clip ? */
{"M_I_2R", "#hcb7eb337fbb35a1a"}, /* Play as: KPA_T_1 (the US/JP talk pose from behind; Mario's row was an item pose) */
{"M_I_3R", "#hcb7eb337fbb35a1a"}, /* Play as: KPA_T_1 */
{"M_U_2R", "N_WaitA1"}, /* Mario's clip ? */
{"M_C_1R", "#h4beebfd0860d9b79"}, /* Mario's clip ? */
{"M_N_11", "#h921880e15ad2d47c"}, /* Mario's clip ? */
{"M_I_5", "#h6d2446296d90eb43"}, /* Mario's clip ? */
{"M_I_6", "#h95fa7f4fe6ae43a4"}, /* Play as: KPA_N_2 */
{"M_I_7", "#h6d2446296d90eb43"}, /* Mario's clip */
{"M_I_G", "#h921880e15ad2d47c"}, /* Mario's clip ? */
{"M_I_M", "#hfc22aa6f658cf882"}, /* Mario's clip ? */
{"M_I_N", "N_WaitA1"}, /* Mario's clip ? */
{"M_I_O", "#h4beebfd0860d9b79"}, /* Mario's clip ? */
{"M_I_Z", "#hfc33cc41ba2f6667"}, /* Mario's clip ? */
{"M_D_7", "#h4be44bd0860481d8"}, /* Play as: KPA_D_4 */
{"M_D_7B", "#h4beebfd0860d9b79"}, /* Mario's clip ? */
{"M_D_8", "#h4beb57d0860ab4ea"}, /* Play as: KPA_D_2 */
{"M_N_1", "#h921880e15ad2d47c"}, /* Mario's clip ? */
{"M_N_2", "#h920e90e15aca9b27"}, /* Mario's clip ? */
{"M_N_3", "#h921880e15ad2d47c"}, /* Mario's clip ? */
{"M_N_5B", "#h098a6fa0108a6f0b"}, /* Mario's clip ? */
{"M_L_1", "#h6d2446296d90eb43"}, /* Mario's clip ? */
{"M_L_2", "#h6d2447296d90ecf6"}, /* Mario's clip ? */
{"M_L_3", "#h6d2447296d90ecf6"}, /* Mario's clip ? */
{"M_L_4", "#h6d2446296d90eb43"}, /* Mario's clip ? */
{"M_N_9", "#h6d2446296d90eb43"}, /* Mario's clip ? */
{"M_N_10", "N_WaitA1"}, /* Mario's clip ? */
{"M_N_B", "#h0994dfa0109381e0"}, /* Mario's clip ? */
{"M_N_C", "#h098a6fa0108a6f0b"}, /* Mario's clip ? */
{"M_F_1", "#h0be0c0ec796747ca"}, /* Mario's clip ? */
{"M_F_2", "#h0be0bfec79674617"}, /* Mario's clip ? */
{"M_C_3", "#h6d2446296d90eb43"}, /* Mario's clip ? */
{"M_W_5", "#h83f8958fca94a795"}, /* Mario's clip */
{"M_S_1@b", "=MAR/f"}, /* Play as: KPA_S_1 */
{"M_J_1D@b", "N_JumpA1"}, /* Mario's clip ? */
{"M_H_1A@b", "#hc8b71f4802f5007c"}, /* Mario's clip ? */
{"M_H_1B@b", "#hc8b7224802f50595"}, /* Mario's clip ? */
{"M_H_1C@b", "#hc8b7214802f503e2"}, /* Mario's clip ? */
{"M_H_2@b", "#hc8b71c4802f4fb63"}, /* Mario's clip ? */
{"M_H_2A@b", "#hc8b71c4802f4fb63"}, /* Mario's clip ? */
{"M_H_2B@b", "#hc8b71c4802f4fb63"}, /* Mario's clip ? */
{"M_H_3@b", "#hc8ad2f4802ecc727"}, /* Mario's clip ? */
{"M_H_4@b", "#hc8b7224802f50595"}, /* Play as: KPA_A_1B */
{"M_H_5A@b", "#hc8b71f4802f5007c"}, /* Mario's clip ? */
{"M_H_5B@b", "#hc8b7224802f50595"}, /* Mario's clip ? */
{"M_H_5C@b", "#hc8b7214802f503e2"}, /* Mario's clip ? */
{"M_H_6@b", "#hc8b71c4802f4fb63"}, /* Mario's clip ? */
{"M_H_6A@b", "#hc8b71c4802f4fb63"}, /* Mario's clip ? */
{"M_H_6B@b", "#hc8b71c4802f4fb63"}, /* Mario's clip ? */
{"M_H_7@b", "#hc8b7224802f50595"}, /* Play as: KPA_A_1B */
{"M_H_8@b", "#hc8ad304802ecc8da"}, /* Mario's clip ? */
{"M_H_9A@b", "#hc8b71f4802f5007c"}, /* Mario's clip ? */
{"M_H_9B@b", "#hc8b7224802f50595"}, /* Mario's clip ? */
{"M_H_9C@b", "#hc8b7214802f503e2"}, /* Mario's clip ? */
{"M_H_10@b", "#hc8b71c4802f4fb63"}, /* Mario's clip ? */
{"M_H_10A@b", "#hc8b71c4802f4fb63"}, /* Mario's clip ? */
{"M_H_10B@b", "#hc8b71c4802f4fb63"}, /* Mario's clip ? */
{"M_H_11@b", "#hc8b0334802ef03ca"}, /* Mario's clip ? */
{"M_H_12@b", "#hc8b0324802ef0217"}, /* Mario's clip ? */
{"M_H_13@b", "#hc8b71f4802f5007c"}, /* Mario's clip ? */
{"M_H_14@b", "#hc8ad2f4802ecc727"}, /* Mario's clip ? */
{"M_H_15@b", "#hc8b0334802ef03ca"}, /* Mario's clip ? */
{"M_H_16@b", "#h37fb52a367d90094"}, /* Play as: KPA_U_1 */
{"M_H_17A@b", "#hc8b71f4802f5007c"}, /* Mario's clip ? */
{"M_H_17B@b", "#hc8b7224802f50595"}, /* Mario's clip ? */
{"M_H_17C@b", "#hc8b7214802f503e2"}, /* Mario's clip ? */
{"M_H_18A@b", "#hc8ad2f4802ecc727"}, /* Mario's clip ? */
{"M_H_18B@b", "#hc8ad304802ecc8da"}, /* Mario's clip ? */
{"M_H_18C@b", "#hc8ad314802ecca8d"}, /* Mario's clip ? */
{"M_H_19A@b", "#hc8b0334802ef03ca"}, /* Mario's clip ? */
{"M_H_19B@b", "#hc8b0324802ef0217"}, /* Mario's clip ? */
{"M_H_19C@b", "#hc8b0314802ef0064"}, /* Mario's clip ? */
{"M_N_5@b", "#h4beebfd0860d9b79"}, /* Mario's clip ? */
{"M_N_8@b", "#h921880e15ad2d47c"}, /* Mario's clip ? */
{"M_N_C@b", "#h098a6fa0108a6f0b"}, /* Mario's clip ? */
{"M_C_2@b", "N_WaitB1"}, /* Mario's clip ? */
{"M_C_2A@b", "#hc8b71f4802f5007c"}, /* Mario's clip ? */
{"M_C_2B@b", "#hc8b7224802f50595"}, /* Mario's clip ? */
{"M_C_2C@b", "#hc8b7214802f503e2"}, /* Mario's clip ? */
{"M_C_3@b", "#h921880e15ad2d47c"}, /* Mario's clip ? */
{"M_I_2@b", "#hcb7eb337fbb35a1a"}, /* Play as: KPA_T_1 */
{"M_X_1@b", "#h8f8375eb07db803e"}, /* Play as: KPA_X_1 */
{"M_I_O@b", "#h4beebfd0860d9b79"}, /* Mario's clip ? */
{"M_P_1@b", "#h921880e15ad2d47c"}, /* Mario's clip ? */
{"M_U_2@b", "N_WaitA1"}, /* Mario's clip ? */
{"M_C_1@b", "#h4beebfd0860d9b79"}, /* Mario's clip ? */
{"M_C_4@b", "#h6c68756f65996875"}, /* Mario's clip ? */
{"M_Z_10@b", "#h4be147d086024535"}, /* Play as: KPA_Q_1 ? */
{"M_Z_11@b", "#h95fa7f4fe6ae43a4"}, /* Play as: KPA_N_2 */
{"M_U_3@b", "#h37fb52a367d90094"}, /* Play as: KPA_U_1 */
{"M_D_6@b", "#h4beebfd0860d9b79"}, /* Play as: KPA_D_1 */
{"M_D_7@b", "#h4be44bd0860481d8"}, /* Play as: KPA_D_4 */
{"M_V_1@b", "#h6d2446296d90eb43"}, /* Play as: KPA_I_1 */
{"M_V_2@b", "#h8f8375eb07db803e"}, /* Play as: KPA_X_1 */
{"M_A_1A@b", "#hdabaf5b2c1d8c991"}, /* Mario's clip ? */
{"M_A_1B@b", "N_JumpA1"}, /* Mario's clip ? */
{"M_A_5@b", "#h4beebfd0860d9b79"}, /* Mario's clip ? */
{"M_P_2@b", "#h921880e15ad2d47c"}, /* Mario's clip ? */
{"M_N_2@b", "#h920e90e15aca9b27"}, /* Mario's clip ? */
{"@table", "c_koopa"}, /* our marker: every table its own address, emptied or not (remake_3d.cpp tableHome) */
