/* Remake models: Don Pianta (c_m_boss)'s GameCube animations (c_m_boss) to the remake's model, names only. Every row is the
 * remake's own pairing from its NPC model table (read on the device), except
 * rows marked "?" (a guess by name and length that needs watching). Checked by
 * tools/port/anim_parity.py remake --char c_m_boss. */
/* Pruned 0.6.0: the remake's own pairs are read from the player's remake files at run time (remake_3d.cpp
 * rtAliasesFor, port/remake_models.h), never shipped. Left here: our own rows, and every row of a name that has
 * one (they answer for that name alone, in their order). A model other tables share (sub-parts) takes its part's
 * battle group, keyed by the GameCube file ("@part" names another's); a "=" row takes one of the remake's
 * aliases by rule ("=FILE", "/b", "/f": remake_3d.cpp rtAliasToken). */
{"S_2", "=#h535f51481b7e5bee"},
{"T_2", "=#h535f51481b7e5bee"},
{"A_1", "#he75b13871abb5e6f"}, /* ? */
{"@table", "c_m_boss"}, /* our marker: every table its own address, emptied or not (remake_3d.cpp tableHome) */
