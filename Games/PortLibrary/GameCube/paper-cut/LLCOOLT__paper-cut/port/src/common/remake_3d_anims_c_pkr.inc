/* Remake models: Goombella's GameCube animations (c_pkr, field and battle) to the remake's model, names only.
 * Read from the length and loop of each (the remake keeps GameCube's timing; some hurt poses at double length)
 * and from where the game plays it. "guess:" marks a pick nothing but its kind backs. Checked by
 * tools/port/anim_parity.py remake. */
/* Pruned 0.6.0: the remake's own pairs are read from the player's remake files at run time (remake_3d.cpp
 * rtAliasesFor, port/remake_models.h), never shipped. Left here: our own rows, and every row of a name that has
 * one (they answer for that name alone, in their order). A model other tables share (sub-parts) takes its part's
 * battle group, keyed by the GameCube file ("@part" names another's); a "=" row takes one of the remake's
 * aliases by rule ("=FILE", "/b", "/f": remake_3d.cpp rtAliasToken). */
{"@table", "c_pkr"}, /* our marker: every table its own address, emptied or not (remake_3d.cpp tableHome) */
