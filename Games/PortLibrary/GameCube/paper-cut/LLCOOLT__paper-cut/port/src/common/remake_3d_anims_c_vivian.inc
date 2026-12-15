/* Remake models: Vivian's GameCube animations (c_vivian, field and battle) to the remake's model, names
 * only. The remake keeps the GameCube's frame counts and numbering (PTR_S_2 = N_WaitB1, 54 frames; PTR_R_4 =
 * the remake's clip, 22), which most rows rest on. "@b": battle only. A row marked "?" is a guess by name and length that
 * needs watching. Checked by tools/port/anim_parity.py remake --char c_vivian. */
/* Pruned 0.6.0: the remake's own pairs are read from the player's remake files at run time (remake_3d.cpp
 * rtAliasesFor, port/remake_models.h), never shipped. Left here: our own rows, and every row of a name that has
 * one (they answer for that name alone, in their order). A model other tables share (sub-parts) takes its part's
 * battle group, keyed by the GameCube file ("@part" names another's); a "=" row takes one of the remake's
 * aliases by rule ("=FILE", "/b", "/f": remake_3d.cpp rtAliasToken). */
{"PTR_J_1A", "N_BoundA1"}, /* remake-only: her battle jump (animdrv.c kRemakeOnlyAnims; the remake's table) */
{"@table", "c_vivian"}, /* our marker: every table its own address, emptied or not (remake_3d.cpp tableHome) */
