/* Remake models: Bobbery's GameCube animations (c_bomt_n, field and battle) to the remake's model,
 * names only. The GameCube's second set (Z_2, S_2, W_2 ...) is the remake's B letter; the low-HP walk is the
 * remake's clip (the back model has it beside the remake's clip). "@b": battle only. A row marked "?" is a guess by
 * name and length that needs watching. Checked by tools/port/anim_parity.py remake --char c_bomt_n. */
/* Pruned 0.6.0: the remake's own pairs are read from the player's remake files at run time (remake_3d.cpp
 * rtAliasesFor, port/remake_models.h), never shipped. Left here: our own rows, and every row of a name that has
 * one (they answer for that name alone, in their order). A model other tables share (sub-parts) takes its part's
 * battle group, keyed by the GameCube file ("@part" names another's); a "=" row takes one of the remake's
 * aliases by rule ("=FILE", "/b", "/f": remake_3d.cpp rtAliasToken). */
{"@table", "c_bomt_n"}, /* our marker: every table its own address, emptied or not (remake_3d.cpp tableHome) */
