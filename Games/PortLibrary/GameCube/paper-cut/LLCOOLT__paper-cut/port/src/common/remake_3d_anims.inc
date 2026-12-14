/* Remake models: Mario's GameCube animations (a_mario, a_mario_r, e_mario, b_mario; anim_parity_set.py) to the
 * remake's Mario (its front and back models), names only. "@b": the battle model's (b_mario) where its animation differs from the
 * field's of the same name. A name not here: kRemakeKind's stand-in by the name's letter, then N_WaitA1.
 * Rows marked "the remake's own table" come from the remake's player and battle tables (Mario, b_mario);
 * the rest are ours. Checked by tools/port/anim_parity.py remake [--rmtab rmtab.json] (every one of Mario's 196
 * resolves; with --rmtab, every row agrees with the remake's own where it has the name). */
/* Pruned 0.6.0: the remake's own pairs are read from the player's remake files at run time (remake_3d.cpp
 * rtAliasesFor, port/remake_models.h), never shipped. Left here: our own rows, and every row of a name that has
 * one (they answer for that name alone, in their order). A model other tables share (sub-parts) takes its part's
 * battle group, keyed by the GameCube file ("@part" names another's); a "=" row takes one of the remake's
 * aliases by rule ("=FILE", "/b", "/f": remake_3d.cpp rtAliasToken). */
{"M_H_1", "#hb271b44f3d89e07a"}, /* the field swing: as the back file's M_H_1R (r68: a battle clip skipped the wind-up) */
{"M_H_3A", "#hfe9e1604c0ac6866"},
{"M_H_3B", "#hfe9e1604c0ac6866"},
{"M_H_4", "#h5bf437fa492bddba"}, /* the Super Hammer's field swing (r68: the battle table's clip drew a wooden hammer alone, no Mario) */
{"M_H_5", "#he6e917bc061e7397"}, /* its wall hit, as M_H_5R */
{"M_H_6", "#hfe942604c0a42f11"},
{"M_H_6A", "=#h67ebc5b7cd478f30"}, /* the remake's own table */
{"M_H_6B", "=#h67ebc5b7cd478f30"}, /* the remake's own table */
{"M_H_7", "#h418737e4d25d3bde"}, /* the Ultra Hammer's field swing (r68: another clip swung a grey hammer, then let go of it) */
{"M_H_8", "#hb89f8c19cb1263c3"}, /* its wall hit, as M_H_8R */
{"M_H_9", "#hfe97a604c0a73e68"},
{"M_I_2", "#h01e95b0a587b64ab"}, /* the US/JP talk pose (mario.c MARIO_TALK_POSE; PAL renamed it M_I_3, whose pick it takes): the remake's M_I_2 clip was its item get, held up through every talk (playtest 1, 11-23) */
{"M_N_1", "#h7bffb49cf9be6499"},
/* from behind (a_mario_r, the remake's back model) where the front's name has no back animation */
{"M_H_1R", "#hb271b44f3d89e07a"},
{"M_H_2R", "#h49bcd51e5ca438d7"},
{"M_H_4R", "#h5bf437fa492bddba"},
{"M_H_5R", "#he6e917bc061e7397"},
{"M_H_7R", "#h418737e4d25d3bde"},
{"M_H_8R", "#hb89f8c19cb1263c3"},
{"M_O_2R", "#h29906efb2e8c0bf0"},
{"M_I_2R", "#h4bf719ef87f7c049"}, /* the talk pose from behind, as M_I_3R */
{"M_I_3R", "#h4bf719ef87f7c049"},
{"M_U_2R", "#h4bf719ef87f7c049"},
/* battle (b_mario) */
{"M_H_2A@b", "#h49bcd31e5ca43571"},
{"M_H_2B@b", "=#h67ebc5b7cd478f30"}, /* the remake's own table */
{"M_H_4@b", "="}, /* the remake's own table */
{"M_H_6@b", "#he6e915bc061e7031"},
{"M_H_6A@b", "=#h67ebc5b7cd478f30"}, /* the remake's own table */
{"M_H_6B@b", "=#h67ebc5b7cd478f30"}, /* the remake's own table */
{"M_H_7@b", "="}, /* the remake's own table */
{"M_H_8@b", "="}, /* the remake's own table */
{"M_H_10@b", "#hb89f9219cb126df5"},
{"M_H_10A@b", "=#h67ebc5b7cd478f30"}, /* the remake's own table */
{"M_H_10B@b", "=#h67ebc5b7cd478f30"}, /* the remake's own table */
{"@table", "a_mario"}, /* our marker: every table its own address, emptied or not (remake_3d.cpp tableHome) */
