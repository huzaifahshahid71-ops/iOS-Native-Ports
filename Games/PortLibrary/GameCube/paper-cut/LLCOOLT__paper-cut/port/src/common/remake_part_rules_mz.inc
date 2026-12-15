/* Remake look: hand rules for GameCube map parts the matcher left UNSURE or KEEP, rooms M to Z (review writer E,
 * 2026-11-18). Our own GameCube-side keys and pairs: no remake data. Read by remake_3d_partmatch.inc (the keep
 * sweep's last step); a hand rule wins over the box rules for still-kept parts.
 *
 * RB_PART_RULE(gcRoom, part, value, extra, conf): value "rec:<data_Mobj record>" | "bone:<room piece>" (paired;
 * a part the scripts move stays kept and its record/leaf follows), "@room" (folded into the room mesh) or
 * "@hidden" (gone: hide the GameCube part), "@kept" (the game needs it and the remake has nothing like it: extra
 * says why). conf = PortRemakeBridgeConf: 3 box/place, 2 a guess or through a proposed fit, 1 kept. GameCube
 * collision always stays. RB_ROOM_FIT(gcRoom, remakeRoom, "s tx ty tz rotY") lists measured fits for the wholly
 * GameCube rooms (rows go to remake_3d_rooms_<area>.inc; not read at run time). */
#ifdef RB_PART_RULE
/* moo_00 */
RB_PART_RULE("moo_00", "S_iwa", "@kept", "the moon rocks Mario bumps into (GC collision) and Bobbery's bombs break; the remake's room keeps only their shadows and its Mobj_Rock records stand elsewhere (remake_3d_rooms_moo.inc keeps S_iwa too)", 1)
/* moo_01 */
RB_PART_RULE("moo_01", "S_iwa", "@kept", "the moon rocks Mario bumps into (GC collision) and Bobbery's bombs break; the remake's room keeps only their shadows and its Mobj_Rock records stand elsewhere (remake_3d_rooms_moo.inc keeps S_iwa too)", 1)
/* moo_02 */
RB_PART_RULE("moo_02", "S_iwa", "@kept", "the moon rocks Mario bumps into (GC collision) and Bobbery's bombs break; the remake's room keeps only their shadows and its Mobj_Rock records stand elsewhere (remake_3d_rooms_moo.inc keeps S_iwa too)", 1)
/* moo_04 */
RB_PART_RULE("moo_04", "S", "@room", "the flight's star backdrop; the remake's moo_04 is the same backdrop (stars; Milky Way; planets; its moon glow lines up with pPlane7 at the identity fit). The one hide (the hideout blast; under the white fade before tik_00) leaves it drawn", 2)
/* moo_05 */
RB_PART_RULE("moo_05", "S_iwa", "@kept", "the moon rocks Mario bumps into (GC collision) and Bobbery's bombs break; the remake's room keeps only their shadows and its Mobj_Rock records stand elsewhere (remake_3d_rooms_moo.inc keeps S_iwa too)", 1)
/* moo_06 */
RB_PART_RULE("moo_06", "S_iwa", "@kept", "the moon rocks Mario bumps into (GC collision) and Bobbery's bombs break; the remake's room keeps only their shadows and its Mobj_Rock records stand elsewhere (remake_3d_rooms_moo.inc keeps S_iwa too)", 1)
/* moo_07 */
RB_PART_RULE("moo_07", "S_iwa", "@kept", "the moon rocks Mario bumps into (GC collision) and Bobbery's bombs break; the remake's room keeps only their shadows and its Mobj_Rock records stand elsewhere (remake_3d_rooms_moo.inc keeps S_iwa too)", 1)
/* mri_00 */
RB_PART_RULE("mri_00", "S_hika_01_02", "@room", "room mesh covers 100%; GC collision stays", 3)
RB_PART_RULE("mri_00", "S_hika_01_03", "@room", "room mesh covers 100%; GC collision stays", 3)
/* mri_02 */
RB_PART_RULE("mri_02", "S_isk_01_03", "@kept", "scripts move it; the remake has no piece that moves there (room mesh 0%)", 1)
/* mri_06 */
RB_PART_RULE("mri_06", "S_oku_ha", "@room", "room mesh covers 62%; GC collision stays; scripts toggle it", 3)
/* mri_09 */
RB_PART_RULE("mri_09", "S_isk_01A01a", "rec:#ha5c99a81c1175807", "a leaf of #ha5c99a81c1175807 (box inside it); scripts move it: kept; the leaf follows", 2)
RB_PART_RULE("mri_09", "S_isk_01A03a", "rec:#ha5c99a81c1175807", "a leaf of #ha5c99a81c1175807 (box inside it); scripts move it: kept; the leaf follows", 2)
RB_PART_RULE("mri_09", "S_isk_01A04a", "rec:#ha5c99a81c1175807", "a leaf of #ha5c99a81c1175807 (box inside it); scripts move it: kept; the leaf follows", 2)
/* mri_13 */
RB_PART_RULE("mri_13", "S_sui_kage", "@kept", "scripts move it; the remake has no piece that moves there (room mesh 12%)", 1)
/* mri_16 */
RB_PART_RULE("mri_16", "S_m_nowf1", "@room", "room mesh covers 100%; GC collision stays", 3)
RB_PART_RULE("mri_16", "S_m_nowf3", "@room", "room mesh covers 100%; GC collision stays", 3)
/* muj_00 */
RB_PART_RULE("muj_00", "S_hai", "@hidden", "a background shell (1584 units) over collision A_ground_e; the remake's own backdrop draws; GC collision stays", 2)
/* muj_01 */
RB_PART_RULE("muj_01", "S", "@room", "the map root (the scripts toggle it whole); the remake room stands for it and its parts carry their own rules", 2)
/* muj_03 */
RB_PART_RULE("muj_03", "S_kuwa_move_01", "@room", "room mesh covers 100%; GC collision stays", 3)
/* muj_05 */
RB_PART_RULE("muj_05", "S_hige_iwa02_me", "@kept", "scripts move it; the remake has no piece that moves there (room mesh 0%)", 1)
RB_PART_RULE("muj_05", "S_kuwa_move_01", "@room", "room mesh covers 100%; GC collision stays", 3)
RB_PART_RULE("muj_05", "treeA_05_ha_02", "rec:#he8054cb0a82eddcf", "box share 95% model #hdae1188c856ef3f3; scripts move it: kept; the leaf follows", 3)
RB_PART_RULE("muj_05", "treeA_05_ha_03", "rec:#he8054cb0a82eddcf", "box share 92% model #hdae1188c856ef3f3; scripts move it: kept; the leaf follows", 3)
RB_PART_RULE("muj_05", "treeA_05_ha_06", "rec:#he8054cb0a82eddcf", "box share 100% model #hdae1188c856ef3f3; scripts move it: kept; the leaf follows", 3)
RB_PART_RULE("muj_05", "treeA_05_ha_07", "rec:#he8054cb0a82eddcf", "box share 94% model #hdae1188c856ef3f3; scripts move it: kept; the leaf follows", 3)
/* muj_10 */
RB_PART_RULE("muj_10", "S_b_doa", "rec:#he9322e32d91c1e43", "a leaf of #he9322e32d91c1e43 (box inside it); scripts move it: kept; the leaf follows", 2)
RB_PART_RULE("muj_10", "S_hasi_zan", "rec:#he9322e32d91c1e43", "box share 30% model #he9322e32d91c1e43; scripts toggle it", 3)
/* muj_11 */
RB_PART_RULE("muj_11", "S_doa_l", "@kept", "scripts move it; the remake has no piece that moves there (room mesh 100%)", 1)
RB_PART_RULE("muj_11", "S_doa_r", "@kept", "scripts move it; the remake has no piece that moves there (room mesh 100%)", 1)
/* muj_12 */
RB_PART_RULE("muj_12", "S", "@room", "the map root (the scripts toggle it whole); the remake room stands for it and its parts carry their own rules", 2)
RB_PART_RULE("muj_12", "S_doa", "@kept", "scripts move it; the remake has no piece that moves there (room mesh 100%)", 1)
/* muj_20 */
RB_PART_RULE("muj_20", "S_a1", "rec:#h2386a4454954a568", "box share 100% model #h2386a4454954a568; scripts move it: kept; the leaf follows", 2)
RB_PART_RULE("muj_20", "S_b", "rec:#h2386a4454954a568", "box share 91% model #h2386a4454954a568; scripts move it: kept; the leaf follows", 2)
RB_PART_RULE("muj_20", "S_b_02_hata", "rec:#h2386a4454954a568", "a piece of the ship; inside the #h2386a4454954a568 record (the scripts rock it: kept; the record stands for it)", 2)
RB_PART_RULE("muj_20", "S_f_drin", "rec:#h2386a4454954a568", "a piece of the ship; inside the #h2386a4454954a568 record (the scripts rock it: kept; the record stands for it)", 2)
RB_PART_RULE("muj_20", "S_f_en01", "rec:#h2386a4454954a568", "a piece of the ship; inside the #h2386a4454954a568 record (the scripts rock it: kept; the record stands for it)", 2)
RB_PART_RULE("muj_20", "S_f_wa_l", "rec:#h2386a4454954a568", "a piece of the ship; inside the #h2386a4454954a568 record (the scripts rock it: kept; the record stands for it)", 2)
RB_PART_RULE("muj_20", "S_f_wa_r", "rec:#h2386a4454954a568", "a piece of the ship; inside the #h2386a4454954a568 record (the scripts rock it: kept; the record stands for it)", 2)
RB_PART_RULE("muj_20", "S_fne_nami", "@kept", "the ship's bow wave the scripts show with the ship; the remake's #h2386a4454954a568 has none", 1)
RB_PART_RULE("muj_20", "S_fune_m", "rec:#h2386a4454954a568", "box share 92% model #h2386a4454954a568; scripts move it: kept; the leaf follows", 2)
RB_PART_RULE("muj_20", "S_hai02", "@hidden", "a backdrop layer (z -3640 to -3890) the scripts slide or swap for the voyage; the remake draws its own sky and horizon there (#h0d137deffc390c68; #hba24d680cf0c9f72/F; #h497412664897fbc4; #h43b41e52164addd0)", 2)
RB_PART_RULE("muj_20", "S_hai03_moon", "@hidden", "a backdrop layer (z -3640 to -3890) the scripts slide or swap for the voyage; the remake draws its own sky and horizon there (#h0d137deffc390c68; #hba24d680cf0c9f72/F; #h497412664897fbc4; #h43b41e52164addd0)", 2)
RB_PART_RULE("muj_20", "S_hai03_sun", "@hidden", "a backdrop layer (z -3640 to -3890) the scripts slide or swap for the voyage; the remake draws its own sky and horizon there (#h0d137deffc390c68; #hba24d680cf0c9f72/F; #h497412664897fbc4; #h43b41e52164addd0)", 2)
RB_PART_RULE("muj_20", "S_hai_l_01", "@hidden", "a backdrop layer (z -3640 to -3890) the scripts slide or swap for the voyage; the remake draws its own sky and horizon there (#h0d137deffc390c68; #hba24d680cf0c9f72/F; #h497412664897fbc4; #h43b41e52164addd0)", 2)
RB_PART_RULE("muj_20", "S_hai_l_02", "@hidden", "a backdrop layer (z -3640 to -3890) the scripts slide or swap for the voyage; the remake draws its own sky and horizon there (#h0d137deffc390c68; #hba24d680cf0c9f72/F; #h497412664897fbc4; #h43b41e52164addd0)", 2)
RB_PART_RULE("muj_20", "S_hai_l_03", "@hidden", "a backdrop layer (z -3640 to -3890) the scripts slide or swap for the voyage; the remake draws its own sky and horizon there (#h0d137deffc390c68; #hba24d680cf0c9f72/F; #h497412664897fbc4; #h43b41e52164addd0)", 2)
RB_PART_RULE("muj_20", "S_hai_l_04", "@hidden", "a backdrop layer (z -3640 to -3890) the scripts slide or swap for the voyage; the remake draws its own sky and horizon there (#h0d137deffc390c68; #hba24d680cf0c9f72/F; #h497412664897fbc4; #h43b41e52164addd0)", 2)
RB_PART_RULE("muj_20", "S_hai_l_05", "@hidden", "a backdrop layer (z -3640 to -3890) the scripts slide or swap for the voyage; the remake draws its own sky and horizon there (#h0d137deffc390c68; #hba24d680cf0c9f72/F; #h497412664897fbc4; #h43b41e52164addd0)", 2)
RB_PART_RULE("muj_20", "S_hai_r_01", "@hidden", "a backdrop layer (z -3640 to -3890) the scripts slide or swap for the voyage; the remake draws its own sky and horizon there (#h0d137deffc390c68; #hba24d680cf0c9f72/F; #h497412664897fbc4; #h43b41e52164addd0)", 2)
RB_PART_RULE("muj_20", "S_hai_r_02", "@hidden", "a backdrop layer (z -3640 to -3890) the scripts slide or swap for the voyage; the remake draws its own sky and horizon there (#h0d137deffc390c68; #hba24d680cf0c9f72/F; #h497412664897fbc4; #h43b41e52164addd0)", 2)
RB_PART_RULE("muj_20", "S_hai_r_03", "@hidden", "a backdrop layer (z -3640 to -3890) the scripts slide or swap for the voyage; the remake draws its own sky and horizon there (#h0d137deffc390c68; #hba24d680cf0c9f72/F; #h497412664897fbc4; #h43b41e52164addd0)", 2)
RB_PART_RULE("muj_20", "S_hai_r_04", "@hidden", "a backdrop layer (z -3640 to -3890) the scripts slide or swap for the voyage; the remake draws its own sky and horizon there (#h0d137deffc390c68; #hba24d680cf0c9f72/F; #h497412664897fbc4; #h43b41e52164addd0)", 2)
RB_PART_RULE("muj_20", "S_hai_r_05", "@hidden", "a backdrop layer (z -3640 to -3890) the scripts slide or swap for the voyage; the remake draws its own sky and horizon there (#h0d137deffc390c68; #hba24d680cf0c9f72/F; #h497412664897fbc4; #h43b41e52164addd0)", 2)
RB_PART_RULE("muj_20", "S_skr", "rec:#h2386a4454954a568", "a piece of the ship; inside the #h2386a4454954a568 record (the scripts rock it: kept; the record stands for it)", 2)
RB_PART_RULE("muj_20", "S_umi_l_siro_b", "@hidden", "a strip of sea foam the scripts slide; the remake's own sea (#hb42caf0e2ea4b78c) draws there", 2)
/* muj_21 */
RB_PART_RULE("muj_21", "S_f_wa", "@kept", "the ship's wake ring; shown with the GameCube ship that stays", 1)
RB_PART_RULE("muj_21", "S_fune_m", "@kept", "the ship; the remake's muj_21 places no ship record (sea and sunrise sky only); so the GameCube ship stays", 1)
RB_PART_RULE("muj_21", "S_nami_kira", "@hidden", "sea glitter the scripts fade; the remake's sea and sunrise sky (#hb42caf0e2ea4b78c; #hc3be0cc78bd38a8b) draw there", 2)
RB_PART_RULE("muj_21", "S_sun_hika", "@hidden", "the sun's glare the scripts fade; the remake's sunrise sky (#hc3be0cc78bd38a8b) draws there", 2)
/* nok_00 */
RB_PART_RULE("nok_00", "S_houses", "@room", "room mesh covers 78%; GC collision stays", 3)
RB_PART_RULE("nok_00", "S_ie_in", "@room", "the house's inside or front; the remake room mesh covers it (100%) and its door works through the remake's house record (#h4bac33fdb2ff5797)", 2)
RB_PART_RULE("nok_00", "S_ie_in_kabe", "@room", "the house's inside or front; the remake room mesh covers it (100%) and its door works through the remake's house record (#h4bac33fdb2ff5797)", 2)
RB_PART_RULE("nok_00", "S_ie_mae", "@room", "the house's inside or front; the remake room mesh covers it (100%) and its door works through the remake's house record (#h4bac33fdb2ff5797)", 2)
RB_PART_RULE("nok_00", "S_mise_mae", "@room", "room mesh covers 75%; GC collision stays", 3)
RB_PART_RULE("nok_00", "S_mise_sit04", "@kept", "carries GC collision A_mise_in_kabe Mario stands on; the remake has nothing there (room mesh 9%)", 1)
RB_PART_RULE("nok_00", "S_mise_ue", "@kept", "carries GC collision A_houses Mario stands on; the remake has nothing there (room mesh 0%)", 1)
RB_PART_RULE("nok_00", "S_yado_in", "@room", "room mesh covers 100%; GC collision stays", 3)
/* nok_01 */
RB_PART_RULE("nok_01", "S", "@room", "the map root (the scripts toggle it whole); the remake room stands for it and its parts carry their own rules", 2)
RB_PART_RULE("nok_01", "S_houses", "@room", "room mesh covers 78%; GC collision stays", 3)
/* pik_00 */
RB_PART_RULE("pik_00", "H_pik", "@room", "room mesh covers 58%; GC collision stays", 3)
RB_PART_RULE("pik_00", "N_pik", "@room", "room mesh covers 81%; GC collision stays", 3)
RB_PART_RULE("pik_00", "door_1", "rec:#h42e655049c9ad806", "a leaf of #h42e655049c9ad806 (box inside it); scripts move it: kept; the leaf follows", 2)
RB_PART_RULE("pik_00", "door_2", "rec:#h42e654049c9ad653", "a leaf of #h42e654049c9ad653 (box inside it); scripts move it: kept; the leaf follows", 2)
RB_PART_RULE("pik_00", "gaitou", "@room", "room mesh covers 100%; GC collision stays", 3)
RB_PART_RULE("pik_00", "group1878", "@room", "room mesh covers 100%; GC collision stays; scripts toggle it", 3)
RB_PART_RULE("pik_00", "hosi_center", "@kept", "scripts move it; the remake has no piece that moves there (room mesh 0%)", 1)
RB_PART_RULE("pik_00", "hosi_center_c", "@kept", "scripts move it; the remake has no piece that moves there (room mesh 0%)", 1)
RB_PART_RULE("pik_00", "hosi_left", "@kept", "scripts move it; the remake has no piece that moves there (room mesh 0%)", 1)
RB_PART_RULE("pik_00", "hosi_left_c", "@kept", "scripts move it; the remake has no piece that moves there (room mesh 0%)", 1)
RB_PART_RULE("pik_00", "hosi_right", "@kept", "scripts move it; the remake has no piece that moves there (room mesh 0%)", 1)
RB_PART_RULE("pik_00", "hosi_right_c", "@kept", "scripts move it; the remake has no piece that moves there (room mesh 0%)", 1)
RB_PART_RULE("pik_00", "ie_2_H", "rec:#h42e654049c9ad653", "box share 98% model #h42e654049c9ad653; scripts move it: kept; the leaf follows", 3)
RB_PART_RULE("pik_00", "ie_2_N", "rec:#h42e654049c9ad653", "box share 98% model #h42e654049c9ad653; scripts move it: kept; the leaf follows", 3)
RB_PART_RULE("pik_00", "puro", "rec:#h42e654049c9ad653", "a leaf of #h42e654049c9ad653 (box inside it); scripts move it: kept; the leaf follows", 2)
RB_PART_RULE("pik_00", "ranpu", "@kept", "scripts move it; the remake has no piece that moves there (room mesh 0%)", 1)
RB_PART_RULE("pik_00", "ranpu_c", "@kept", "scripts move it; the remake has no piece that moves there (room mesh 0%)", 1)
RB_PART_RULE("pik_00", "tobira", "@kept", "scripts move it; the remake has no piece that moves there (room mesh 0%)", 1)
RB_PART_RULE("pik_00", "train_1", "@kept", "carries GC collision A Mario stands on; the remake has nothing there (room mesh 0%)", 1)
/* pik_01 */
RB_PART_RULE("pik_01", "S", "@room", "the map root (the scripts toggle it whole); the remake room stands for it and its parts carry their own rules", 2)
RB_PART_RULE("pik_01", "opuku", "rec:#h7ff33bfa9d044118", "a leaf of #h7ff33bfa9d044118 (box inside it); scripts move it: kept; the leaf follows", 2)
/* pik_02 */
RB_PART_RULE("pik_02", "ribonn", "rec:#h24988659e96c24ba", "box share 100% model #h24988659e96c24ba", 3)
/* pik_04 */
RB_PART_RULE("pik_04", "door_1", "rec:#h55ddb60efcbb74f7", "a leaf of #h55ddb60efcbb74f7 (box inside it); scripts move it: kept; the leaf follows", 2)
RB_PART_RULE("pik_04", "door_h_a", "@kept", "scripts move it; the remake has no piece that moves there (room mesh 100%)", 1)
RB_PART_RULE("pik_04", "door_h_b", "@kept", "scripts move it; the remake has no piece that moves there (room mesh 100%)", 1)
RB_PART_RULE("pik_04", "hotel_kabe_1", "rec:#h483d7754cb7f7f22", "a leaf of #h483d7754cb7f7f22 (box inside it); scripts move it: kept; the leaf follows", 2)
RB_PART_RULE("pik_04", "ie_3_kabe_2", "rec:#h483d7754cb7f7f22", "a leaf of #h483d7754cb7f7f22 (box inside it); scripts move it: kept; the leaf follows", 2)
/* rsh_00_a */
RB_PART_RULE("rsh_00_a", "handoru_1", "@kept", "scripts move it; the remake has no piece that moves there (room mesh 0%)", 1)
RB_PART_RULE("rsh_00_a", "handoru_2", "@kept", "scripts move it; the remake has no piece that moves there (room mesh 0%)", 1)
RB_PART_RULE("rsh_00_a", "handoru_3", "@kept", "scripts move it; the remake has no piece that moves there (room mesh 38%)", 1)
/* rsh_00_b */
RB_PART_RULE("rsh_00_b", "handoru_1", "@kept", "scripts move it; the remake has no piece that moves there (room mesh 0%)", 1)
RB_PART_RULE("rsh_00_b", "handoru_2", "@kept", "scripts move it; the remake has no piece that moves there (room mesh 0%)", 1)
RB_PART_RULE("rsh_00_b", "handoru_3", "@kept", "scripts move it; the remake has no piece that moves there (room mesh 38%)", 1)
/* rsh_00_c */
RB_PART_RULE("rsh_00_c", "handoru_1", "@kept", "scripts move it; the remake has no piece that moves there (room mesh 0%)", 1)
RB_PART_RULE("rsh_00_c", "handoru_2", "@kept", "scripts move it; the remake has no piece that moves there (room mesh 0%)", 1)
RB_PART_RULE("rsh_00_c", "handoru_3", "@kept", "scripts move it; the remake has no piece that moves there (room mesh 38%)", 1)
/* rsh_02 */
RB_PART_RULE("rsh_02", "haikei_3", "@kept", "rsh_02 has no map of its own: the game loads rsh_02_a; _b or _c; whose rows decide; nothing to draw here", 1)
RB_PART_RULE("rsh_02", "haikei_4", "@kept", "rsh_02 has no map of its own: the game loads rsh_02_a; _b or _c; whose rows decide; nothing to draw here", 1)
RB_PART_RULE("rsh_02", "haikei_5", "@kept", "rsh_02 has no map of its own: the game loads rsh_02_a; _b or _c; whose rows decide; nothing to draw here", 1)
RB_PART_RULE("rsh_02", "heya_3", "@kept", "rsh_02 has no map of its own: the game loads rsh_02_a; _b or _c; whose rows decide; nothing to draw here", 1)
RB_PART_RULE("rsh_02", "heya_4", "@kept", "rsh_02 has no map of its own: the game loads rsh_02_a; _b or _c; whose rows decide; nothing to draw here", 1)
RB_PART_RULE("rsh_02", "heya_5", "@kept", "rsh_02 has no map of its own: the game loads rsh_02_a; _b or _c; whose rows decide; nothing to draw here", 1)
RB_PART_RULE("rsh_02", "rouka", "@kept", "rsh_02 has no map of its own: the game loads rsh_02_a; _b or _c; whose rows decide; nothing to draw here", 1)
RB_PART_RULE("rsh_02", "s_yuka", "@kept", "rsh_02 has no map of its own: the game loads rsh_02_a; _b or _c; whose rows decide; nothing to draw here", 1)
RB_PART_RULE("rsh_02", "s_yuka_simi", "@kept", "rsh_02 has no map of its own: the game loads rsh_02_a; _b or _c; whose rows decide; nothing to draw here", 1)
RB_PART_RULE("rsh_02", "shouten", "@kept", "rsh_02 has no map of its own: the game loads rsh_02_a; _b or _c; whose rows decide; nothing to draw here", 1)
RB_PART_RULE("rsh_02", "tobira_5", "@kept", "rsh_02 has no map of its own: the game loads rsh_02_a; _b or _c; whose rows decide; nothing to draw here", 1)
RB_PART_RULE("rsh_02", "yuka_5", "@kept", "rsh_02 has no map of its own: the game loads rsh_02_a; _b or _c; whose rows decide; nothing to draw here", 1)
RB_PART_RULE("rsh_02", "yuka_5_kami", "@kept", "rsh_02 has no map of its own: the game loads rsh_02_a; _b or _c; whose rows decide; nothing to draw here", 1)
RB_PART_RULE("rsh_02", "yuka_5_kami_2", "@kept", "rsh_02 has no map of its own: the game loads rsh_02_a; _b or _c; whose rows decide; nothing to draw here", 1)
/* rsh_02_a */
RB_PART_RULE("rsh_02_a", "heya_3", "@room", "room mesh covers 77%; GC collision stays; scripts toggle it", 3)
RB_PART_RULE("rsh_02_a", "heya_4", "@room", "room mesh covers 100%; scripts toggle it", 3)
/* rsh_02_b */
RB_PART_RULE("rsh_02_b", "heya_3", "@room", "room mesh covers 77%; GC collision stays; scripts toggle it", 3)
RB_PART_RULE("rsh_02_b", "heya_4", "@room", "room mesh covers 100%; scripts toggle it", 3)
/* rsh_02_c */
RB_PART_RULE("rsh_02_c", "heya_3", "@room", "room mesh covers 77%; GC collision stays; scripts toggle it", 3)
RB_PART_RULE("rsh_02_c", "heya_4", "@room", "room mesh covers 100%; scripts toggle it", 3)
/* rsh_03_a */
RB_PART_RULE("rsh_03_a", "kagu_s", "@room", "room mesh covers 100%; GC collision stays; scripts toggle it", 3)
RB_PART_RULE("rsh_03_a", "omise_masuku", "bone:Cover", "boxes 90% shared; scripts toggle it", 3)
RB_PART_RULE("rsh_03_a", "shokudou", "rec:#h20e6c331b981f30e", "box share 100% model #hb04189b767840896; scripts toggle it", 3)
RB_PART_RULE("rsh_03_a", "tobira", "bone:#hc94b841390197883", "boxes 74% shared; scripts toggle it", 3)
/* rsh_03_b */
RB_PART_RULE("rsh_03_b", "kagu_s", "@room", "room mesh covers 100%; GC collision stays; scripts toggle it", 3)
RB_PART_RULE("rsh_03_b", "omise_masuku", "bone:Cover", "boxes 90% shared; scripts toggle it", 3)
RB_PART_RULE("rsh_03_b", "shokudou", "rec:#h20e6c331b981f30e", "box share 100% model #hb04189b767840896; scripts toggle it", 3)
RB_PART_RULE("rsh_03_b", "tobira", "bone:#hc94b841390197883", "boxes 74% shared; scripts toggle it", 3)
/* rsh_03_c */
RB_PART_RULE("rsh_03_c", "kagu_s", "@room", "room mesh covers 100%; GC collision stays; scripts toggle it", 3)
RB_PART_RULE("rsh_03_c", "omise_masuku", "bone:Cover", "boxes 90% shared; scripts toggle it", 3)
RB_PART_RULE("rsh_03_c", "shokudou", "rec:#h20e6c331b981f30e", "box share 100% model #hb04189b767840896; scripts toggle it", 3)
RB_PART_RULE("rsh_03_c", "shop_close_sc", "@room", "room mesh covers 100%; GC collision stays; scripts toggle it", 3)
RB_PART_RULE("rsh_03_c", "shop_close_yuka1", "@room", "room mesh covers 100%; GC collision stays; scripts toggle it", 3)
RB_PART_RULE("rsh_03_c", "shop_open_yuka", "@room", "room mesh covers 100%; GC collision stays; scripts toggle it", 3)
RB_PART_RULE("rsh_03_c", "tobira", "bone:#hc94b841390197883", "boxes 74% shared; scripts toggle it", 3)
/* rsh_06_a */
RB_PART_RULE("rsh_06_a", "group166", "@room", "the remake's rsh_06 is this train, drawn by the room row (remake_3d_rooms_rsh.inc); in rsh_06_a the train stands still: the slides of train in rsh_06.c are hom_10's (hom_10_evt_resha_*)", 2)
RB_PART_RULE("rsh_06_a", "group339", "@room", "the remake's rsh_06 is this train, drawn by the room row (remake_3d_rooms_rsh.inc); in rsh_06_a the train stands still: the slides of train in rsh_06.c are hom_10's (hom_10_evt_resha_*)", 2)
RB_PART_RULE("rsh_06_a", "group340", "@room", "the remake's rsh_06 is this train, drawn by the room row (remake_3d_rooms_rsh.inc); in rsh_06_a the train stands still: the slides of train in rsh_06.c are hom_10's (hom_10_evt_resha_*)", 2)
RB_PART_RULE("rsh_06_a", "group341", "@room", "the remake's rsh_06 is this train, drawn by the room row (remake_3d_rooms_rsh.inc); in rsh_06_a the train stands still: the slides of train in rsh_06.c are hom_10's (hom_10_evt_resha_*)", 2)
RB_PART_RULE("rsh_06_a", "hosi_center", "@kept", "the scripts turn it (evt_mapobj_rotate hosi_*); the remake's Star pieces stand elsewhere on its train", 1)
RB_PART_RULE("rsh_06_a", "hosi_left", "@kept", "the scripts turn it (evt_mapobj_rotate hosi_*); the remake's Star pieces stand elsewhere on its train", 1)
RB_PART_RULE("rsh_06_a", "hosi_right", "@kept", "the scripts turn it (evt_mapobj_rotate hosi_*); the remake's Star pieces stand elsewhere on its train", 1)
RB_PART_RULE("rsh_06_a", "iwayama", "@kept", "the rock hills the scripts scroll every frame; the remake's rsh_06 holds only the train", 1)
RB_PART_RULE("rsh_06_a", "jimen", "@kept", "the desert ground the scripts scroll every frame; the remake's rsh_06 holds only the train; nothing scrolls there", 1)
RB_PART_RULE("rsh_06_a", "ranpu", "@kept", "the lamp the scripts sway (evt_ramp); the remake's lamp is the record #h7f684cf242b72138, claimed by the room row", 1)
RB_PART_RULE("rsh_06_a", "renketu", "@room", "the couplings between the cars; the scripts only toggle them in hom_10; the remake's train has its own", 2)
RB_PART_RULE("rsh_06_a", "senro", "@kept", "the rails under the train; shown and hidden with the rear cars; the remake's rsh_06 holds no track", 1)
RB_PART_RULE("rsh_06_a", "train", "@room", "the remake's rsh_06 is this train, drawn by the room row (remake_3d_rooms_rsh.inc); in rsh_06_a the train stands still: the slides of train in rsh_06.c are hom_10's (hom_10_evt_resha_*)", 2)
RB_PART_RULE("rsh_06_a", "yama", "@kept", "the far mountains the scripts scroll every frame; the remake's rsh_06 holds only the train", 1)
RB_PART_RULE("rsh_06_a", "sha_1", "@kept", "the wheels the scripts turn (evt_sharin, sharinDt); the remake's room has no wheels (its #ha2cde2e95144c2eb record has no place, claimed by the room row)", 1)
RB_PART_RULE("rsh_06_a", "sha_2", "@kept", "the wheels the scripts turn (evt_sharin, sharinDt); the remake's room has no wheels (its #ha2cde2e95144c2eb record has no place, claimed by the room row)", 1)
RB_PART_RULE("rsh_06_a", "sha_3", "@kept", "the wheels the scripts turn (evt_sharin, sharinDt); the remake's room has no wheels (its #ha2cde2e95144c2eb record has no place, claimed by the room row)", 1)
RB_PART_RULE("rsh_06_a", "sha_4", "@kept", "the wheels the scripts turn (evt_sharin, sharinDt); the remake's room has no wheels (its #ha2cde2e95144c2eb record has no place, claimed by the room row)", 1)
RB_PART_RULE("rsh_06_a", "sha_5", "@kept", "the wheels the scripts turn (evt_sharin, sharinDt); the remake's room has no wheels (its #ha2cde2e95144c2eb record has no place, claimed by the room row)", 1)
RB_PART_RULE("rsh_06_a", "sha_6", "@kept", "the wheels the scripts turn (evt_sharin, sharinDt); the remake's room has no wheels (its #ha2cde2e95144c2eb record has no place, claimed by the room row)", 1)
RB_PART_RULE("rsh_06_a", "bou_1", "@kept", "the rods the scripts move with the wheels (evt_clank, clankDt); the remake's room has no rods", 1)
RB_PART_RULE("rsh_06_a", "bou_2", "@kept", "the rods the scripts move with the wheels (evt_clank, clankDt); the remake's room has no rods", 1)
RB_PART_RULE("rsh_06_a", "bou_3", "@kept", "the rods the scripts move with the wheels (evt_clank, clankDt); the remake's room has no rods", 1)
RB_PART_RULE("rsh_06_a", "bou_4", "@kept", "the rods the scripts move with the wheels (evt_clank, clankDt); the remake's room has no rods", 1)
/* tik_00 */
RB_PART_RULE("tik_00", "card", "rec:#h65b2bc25c23225b7", "a leaf of #h65b2bc25c23225b7 (box inside it); scripts move it: kept; the leaf follows", 2)
RB_PART_RULE("tik_00", "card_1", "rec:#h65b2bc25c23225b7", "a leaf of #h65b2bc25c23225b7 (box inside it); scripts move it: kept; the leaf follows", 2)
RB_PART_RULE("tik_00", "card_5", "rec:#h65b2bc25c23225b7", "a leaf of #h65b2bc25c23225b7 (box inside it); scripts move it: kept; the leaf follows", 2)
RB_PART_RULE("tik_00", "ie", "@kept", "the group over the three houses; each house part carries its own rule (the remake's houses are records)", 1)
RB_PART_RULE("tik_00", "ie_1_door", "rec:#h65b2bc25c23225b7", "a leaf of #h65b2bc25c23225b7 (box inside it); scripts move it: kept; the leaf follows", 2)
RB_PART_RULE("tik_00", "ie_2_1", "rec:#h2680166e8ab0f58c", "box share 55% model #h2680166e8ab0f58c; scripts move it: kept; the leaf follows", 3)
RB_PART_RULE("tik_00", "ie_2_3", "rec:#h2680166e8ab0f58c", "box share 55% model #h2680166e8ab0f58c; scripts move it: kept; the leaf follows", 3)
RB_PART_RULE("tik_00", "ie_2_4", "rec:#h2680166e8ab0f58c", "box share 51% model #h2680166e8ab0f58c; scripts move it: kept; the leaf follows", 3)
RB_PART_RULE("tik_00", "ie_2_door", "rec:#h2680166e8ab0f58c", "a leaf of #h2680166e8ab0f58c (box inside it); scripts move it: kept; the leaf follows", 2)
RB_PART_RULE("tik_00", "ie_3_1", "rec:#hcabb1138b10a7552", "box share 65% model #hcabb1138b10a7552; scripts move it: kept; the leaf follows", 3)
RB_PART_RULE("tik_00", "ie_3_2", "rec:#hcabb1138b10a7552", "box share 65% model #hcabb1138b10a7552; scripts move it: kept; the leaf follows", 3)
RB_PART_RULE("tik_00", "ie_3_3", "rec:#hcabb1138b10a7552", "box share 65% model #hcabb1138b10a7552; scripts move it: kept; the leaf follows", 3)
RB_PART_RULE("tik_00", "ie_3_4", "rec:#hcabb1138b10a7552", "box share 61% model #hcabb1138b10a7552; scripts move it: kept; the leaf follows", 3)
RB_PART_RULE("tik_00", "ie_3_door", "rec:#hcabb1138b10a7552", "a leaf of #hcabb1138b10a7552 (box inside it); scripts move it: kept; the leaf follows", 2)
RB_PART_RULE("tik_00", "kuro_maku", "bone:Cover", "boxes 81% shared; scripts toggle it", 3)
RB_PART_RULE("tik_00", "mon", "bone:Pillar", "boxes 56% shared; scripts toggle it", 3)
/* tik_01 */
RB_PART_RULE("tik_01", "S", "@room", "the map root (the scripts toggle it whole); the remake room stands for it and its parts carry their own rules", 2)
RB_PART_RULE("tik_01", "dokan", "@kept", "carries GC collision A Mario stands on; the remake has nothing there (room mesh 23%)", 1)
RB_PART_RULE("tik_01", "group5", "@kept", "carries GC collision a_haikei Mario stands on; the remake has nothing there (room mesh 22%)", 1)
/* tik_02 */
RB_PART_RULE("tik_02", "nami_5", "@kept", "carries GC collision polySurface1055_q00002 Mario stands on; the remake has nothing there (room mesh 0%)", 1)
RB_PART_RULE("tik_02", "polySurface31_q00059", "@kept", "carries GC collision A Mario stands on; the remake has nothing there (room mesh 12%)", 1)
/* tik_03 */
RB_PART_RULE("tik_03", "kabe_1", "@room", "room mesh covers 100%; GC collision stays; scripts toggle it", 3)
RB_PART_RULE("tik_03", "kabe_2", "@room", "room mesh covers 100%; GC collision stays; scripts toggle it", 3)
RB_PART_RULE("tik_03", "para", "@room", "room mesh covers 75%; GC collision stays; scripts toggle it", 3)
/* tik_04 */
RB_PART_RULE("tik_04", "hikou", "@kept", "carries GC collision pCube8_q00009 Mario stands on; the remake has nothing there (room mesh 9%)", 1)
/* tik_05 */
RB_PART_RULE("tik_05", "hasira_04", "@room", "room mesh covers 100%; GC collision stays", 3)
RB_PART_RULE("tik_05", "hasira_04_", "@room", "room mesh covers 100%; GC collision stays", 3)
RB_PART_RULE("tik_05", "hosi", "rec:#h482cfc619244640a", "box share 100% model #h482cfc619244640a", 3)
/* tik_07 */
RB_PART_RULE("tik_07", "haikei", "@kept", "carries GC collision a_haikei Mario stands on; the remake has nothing there (room mesh 16%)", 1)
RB_PART_RULE("tik_07", "kur", "rec:#haa9b6adc24ed098e", "box share 93% model #h5eee8f635bc808a7", 3)
/* tik_11 */
RB_PART_RULE("tik_11", "ie_l", "rec:#h6adbbee1f4104101", "a leaf of #hdc777a51386c0d32 (box inside it); scripts move it: kept; the leaf follows", 2)
RB_PART_RULE("tik_11", "ie_naka", "@kept", "carries GC collision A_i01_yukaC Mario stands on; the remake has nothing there (room mesh 0%)", 1)
RB_PART_RULE("tik_11", "ie_o", "@kept", "scripts move it; the remake has no piece that moves there (room mesh 0%)", 1)
RB_PART_RULE("tik_11", "ie_r", "rec:#h6adba8e1f4101b9f", "a leaf of #hdc777a51386c0d32 (box inside it); scripts move it: kept; the leaf follows", 2)
/* tik_12 */
RB_PART_RULE("tik_12", "mad", "@kept", "carries GC collision A Mario stands on; the remake has nothing there (room mesh 38%)", 1)
RB_PART_RULE("tik_12", "okou_2", "@room", "room mesh covers 100%; GC collision stays", 3)
/* tik_13 */
RB_PART_RULE("tik_13", "Tshatu", "@hidden", "nothing of the remake's there (room mesh 14%)", 3)
/* tik_18 */
RB_PART_RULE("tik_18", "S_Ship_Change_01", "@kept", "carries GC collision Ship_01 Mario stands on; the remake has nothing there (room mesh 34%)", 1)
/* tik_19 */
RB_PART_RULE("tik_19", "S_rec", "@kept", "carries GC collision a_hikou Mario stands on; the remake has nothing there (room mesh 0%)", 1)
/* tik_20 */
RB_PART_RULE("tik_20", "S_Ship_Change_01", "@kept", "carries GC collision Ship_01 Mario stands on; the remake has nothing there (room mesh 23%)", 1)
RB_PART_RULE("tik_20", "mizu", "@kept", "carries GC collision Ship_01 Mario stands on; the remake has nothing there (room mesh 39%)", 1)
/* tik_21 */
RB_PART_RULE("tik_21", "s_toge", "@kept", "scripts move it; the remake has no piece that moves there (room mesh 100%)", 1)
/* tou_00 */
RB_PART_RULE("tou_00", "S", "@kept", "the map root (the scripts toggle it whole); its parts carry their own rules and the airship stays the GameCube's", 1)
RB_PART_RULE("tou_00", "bou_10", "@kept", "a rope or crate of the gondola under the GameCube airship (hikousen moves by script and stays the GameCube's); shown and hidden with it", 1)
RB_PART_RULE("tou_00", "bou_12", "@kept", "a rope or crate of the gondola under the GameCube airship (hikousen moves by script and stays the GameCube's); shown and hidden with it", 1)
RB_PART_RULE("tou_00", "bou_14", "@kept", "a rope or crate of the gondola under the GameCube airship (hikousen moves by script and stays the GameCube's); shown and hidden with it", 1)
RB_PART_RULE("tou_00", "bou_17", "@kept", "a rope or crate of the gondola under the GameCube airship (hikousen moves by script and stays the GameCube's); shown and hidden with it", 1)
RB_PART_RULE("tou_00", "bou_18", "@kept", "a rope or crate of the gondola under the GameCube airship (hikousen moves by script and stays the GameCube's); shown and hidden with it", 1)
RB_PART_RULE("tou_00", "bou_19", "@kept", "a rope or crate of the gondola under the GameCube airship (hikousen moves by script and stays the GameCube's); shown and hidden with it", 1)
RB_PART_RULE("tou_00", "bou_2", "@kept", "a rope or crate of the gondola under the GameCube airship (hikousen moves by script and stays the GameCube's); shown and hidden with it", 1)
RB_PART_RULE("tou_00", "bou_20", "@kept", "a rope or crate of the gondola under the GameCube airship (hikousen moves by script and stays the GameCube's); shown and hidden with it", 1)
RB_PART_RULE("tou_00", "bou_4", "@kept", "a rope or crate of the gondola under the GameCube airship (hikousen moves by script and stays the GameCube's); shown and hidden with it", 1)
RB_PART_RULE("tou_00", "bou_7", "@kept", "a rope or crate of the gondola under the GameCube airship (hikousen moves by script and stays the GameCube's); shown and hidden with it", 1)
RB_PART_RULE("tou_00", "bou_8", "@kept", "a rope or crate of the gondola under the GameCube airship (hikousen moves by script and stays the GameCube's); shown and hidden with it", 1)
RB_PART_RULE("tou_00", "bou_9", "@kept", "a rope or crate of the gondola under the GameCube airship (hikousen moves by script and stays the GameCube's); shown and hidden with it", 1)
RB_PART_RULE("tou_00", "gondora_1", "rec:#hf50a178f06afaf3b", "box share 77% model #hf50a178f06afaf3b; scripts move it: kept; the leaf follows", 2)
RB_PART_RULE("tou_00", "gondora_2", "rec:#hf50a178f06afaf3b", "box share 77% model #hf50a178f06afaf3b; scripts move it: kept; the leaf follows", 2)
RB_PART_RULE("tou_00", "hako_1", "@kept", "a rope or crate of the gondola under the GameCube airship (hikousen moves by script and stays the GameCube's); shown and hidden with it", 1)
RB_PART_RULE("tou_00", "hako_2", "@kept", "a rope or crate of the gondola under the GameCube airship (hikousen moves by script and stays the GameCube's); shown and hidden with it", 1)
RB_PART_RULE("tou_00", "hane_1", "rec:#hf50a178f06afaf3b", "a leaf of #hf50a178f06afaf3b (box inside it); scripts move it: kept; the leaf follows", 2)
RB_PART_RULE("tou_00", "hane_2", "rec:#hf50a178f06afaf3b", "a leaf of #hf50a178f06afaf3b (box inside it); scripts move it: kept; the leaf follows", 2)
RB_PART_RULE("tou_00", "hikousen", "rec:#hf50a178f06afaf3b", "box share 82% model #hf50a178f06afaf3b; scripts move it: kept; the leaf follows", 2)
RB_PART_RULE("tou_00", "tou_enkei", "rec:#hf38777f498f21dff", "box share 96% model #hf38777f498f21dff", 2)
/* tou_01 */
RB_PART_RULE("tou_01", "door_2", "rec:#hdd7932662da8e1cd", "a leaf of #hdd7932662da8e1cd (box inside it); scripts move it: kept; the leaf follows", 2)
RB_PART_RULE("tou_01", "door_3", "rec:#h674e960a42feb1b7", "a leaf of #h674e960a42feb1b7 (box inside it); scripts move it: kept; the leaf follows", 2)
RB_PART_RULE("tou_01", "g_mon", "rec:#ha7c981ef458165ff", "a leaf of #ha7c981ef458165ff (box inside it); scripts move it: kept; the leaf follows", 2)
RB_PART_RULE("tou_01", "mise_H", "rec:#hdd7932662da8e1cd", "box share 100% model #hdd7932662da8e1cd; scripts move it: kept; the leaf follows", 3)
RB_PART_RULE("tou_01", "mise_N", "rec:#hdd7932662da8e1cd", "a leaf of #hdd7932662da8e1cd (box inside it); scripts move it: kept; the leaf follows", 2)
RB_PART_RULE("tou_01", "sak_soto_1", "rec:#h674e960a42feb1b7", "a leaf of #h674e960a42feb1b7 (box inside it); scripts move it: kept; the leaf follows", 2)
RB_PART_RULE("tou_01", "sak_soto_2", "rec:#h674e960a42feb1b7", "a leaf of #h674e960a42feb1b7 (box inside it); scripts move it: kept; the leaf follows", 2)
RB_PART_RULE("tou_01", "sak_soto_3", "rec:#h674e960a42feb1b7", "a leaf of #h674e960a42feb1b7 (box inside it); scripts move it: kept; the leaf follows", 2)
RB_PART_RULE("tou_01", "tel_box", "@room", "room mesh covers 100%", 3)
/* tou_02 */
RB_PART_RULE("tou_02", "s_kaidan_7", "@room", "room mesh covers 78%; GC collision stays; scripts toggle it", 3)
/* tou_03 */
RB_PART_RULE("tou_03", "light_l", "@room", "room mesh covers 100%; GC collision stays", 3)
RB_PART_RULE("tou_03", "light_r", "@kept", "carries GC collision group249 Mario stands on; the remake has nothing there (room mesh 39%)", 1)
RB_PART_RULE("tou_03", "ue", "bone:#h2213a0751cf93dd5", "boxes 74% shared", 3)
/* tou_04 */
RB_PART_RULE("tou_04", "den", "bone:#hc32e0758c1d53fc6", "boxes 41% shared", 3)
/* tou_05 */
RB_PART_RULE("tou_05", "haikikau_2", "@room", "room mesh covers 100%; GC collision stays; scripts toggle it", 3)
/* tou_06 */
RB_PART_RULE("tou_06", "gor_hae", "@hidden", "nothing of the remake's there (room mesh 0%)", 3)
/* tou_08 */
RB_PART_RULE("tou_08", "R_door", "@room", "room mesh covers 100%; GC collision stays", 3)
/* tou_09 */
RB_PART_RULE("tou_09", "R_door", "bone:Room", "boxes 37% shared", 3)
/* tou_10 */
RB_PART_RULE("tou_10", "R_door", "@room", "the locker-room door frame; the remake room mesh covers it (100%)", 3)
/* tou_12 */
RB_PART_RULE("tou_12", "gor_hae", "@hidden", "nothing of the remake's there (room mesh 33%)", 3)
/* tou_20 */
RB_PART_RULE("tou_20", "Hikousen", "rec:#hf50a188f06afb0ee", "box share 52% model #hf50a188f06afb0ee; scripts move it: kept; the leaf follows", 2)
RB_PART_RULE("tou_20", "naka", "@kept", "a piece of the airship Hikousen; which the scripts move and which stays the GameCube's (the remake's #hf50a188f06afb0ee is one whole record)", 1)
RB_PART_RULE("tou_20", "puro_2", "rec:#hf50a188f06afb0ee", "a propeller of the airship (inside Hikousen; the remake's #hf50a188f06afb0ee carries its own); the scripts spin it: kept", 2)
RB_PART_RULE("tou_20", "puro_3", "rec:#hf50a188f06afb0ee", "a propeller of the airship (inside Hikousen; the remake's #hf50a188f06afb0ee carries its own); the scripts spin it: kept", 2)
RB_PART_RULE("tou_20", "tou_enkei1", "rec:#hf38777f498f21dff", "the town island the scripts bring in (tou_00's tou_enkei build: group1911; ki; gaitou); the remake's #hf38777f498f21dff; scripts show it: kept", 2)
/* usu_00 */
RB_PART_RULE("usu_00", "S_kusa_015", "@room", "room mesh covers 100%; GC collision stays", 3)
RB_PART_RULE("usu_00", "S_usu00", "@kept", "carries GC collision dokan_1 Mario stands on; the remake has nothing there (room mesh 33%)", 1)
RB_PART_RULE("usu_00", "ie1_kai2", "rec:#hcdeeeb540f5e2c38", "box share 100% model #hcdeeeb540f5e2c38; scripts move it: kept; the leaf follows", 3)
RB_PART_RULE("usu_00", "ie2_kai3", "rec:#hcdeeee540f5e3151", "a shutter of house 2; inside the #hcdeeee540f5e3151 record; the scripts swing it: kept", 2)
/* usu_01 */
RB_PART_RULE("usu_01", "S_usu01_ie2_naka2", "rec:#h5c6e8a4b88f3f8da", "box share 100% model #h5c6e8a4b88f3f8da; scripts toggle it", 3)
RB_PART_RULE("usu_01", "mi02_S_items", "@kept", "carries GC collision A_usu01_ie2 Mario stands on; the remake has nothing there (room mesh 27%)", 1)
/* win_00 */
RB_PART_RULE("win_00", "S_tree_ha", "@room", "room mesh covers 88%; GC collision stays", 3)
RB_PART_RULE("win_00", "S_tree_mki", "@room", "room mesh covers 75%; GC collision stays", 3)
/* win_01 */
RB_PART_RULE("win_01", "S_tree_ha", "@room", "room mesh covers 69%; GC collision stays", 3)
RB_PART_RULE("win_01", "S_tree_mki", "@room", "room mesh covers 75%; GC collision stays", 3)
/* win_02 */
RB_PART_RULE("win_02", "S_dokan2", "rec:#h97e112838eb3afe4", "box share 82% model #h97e112838eb3afe4", 3)
RB_PART_RULE("win_02", "S_tree_ha", "@room", "room mesh covers 75%; GC collision stays", 3)
RB_PART_RULE("win_02", "S_tree_ha04", "rec:#ha18dcffbbe90b84f", "box share 76% model #hdaffb18c8588f57d", 3)
RB_PART_RULE("win_02", "hikou", "@kept", "carries GC collision a_dai Mario stands on; the remake has nothing there (room mesh 0%)", 1)
/* win_03 */
RB_PART_RULE("win_03", "S_tree_ha", "@room", "room mesh covers 81%; GC collision stays", 3)
RB_PART_RULE("win_03", "S_tree_mki", "@room", "the row of tree trunks; the remake's bamboo and Mobj_TreeC records cover it (88%)", 2)
/* win_06 */
RB_PART_RULE("win_06", "S_tree_ha", "@room", "room mesh covers 86%; GC collision stays", 3)
RB_PART_RULE("win_06", "S_tree_mki", "@room", "the row of tree trunks; the remake's trees cover it (100%)", 2)
/* yuu_00 */
RB_PART_RULE("yuu_00", "S_dai_01", "@room", "room mesh covers 100%; GC collision stays", 3)
RB_PART_RULE("yuu_00", "S_dai_02", "@room", "room mesh covers 100%; GC collision stays", 3)
RB_PART_RULE("yuu_00", "S_dai_03", "@room", "room mesh covers 100%; GC collision stays", 3)
RB_PART_RULE("yuu_00", "S_dai_04", "@room", "room mesh covers 100%; GC collision stays", 3)
RB_PART_RULE("yuu_00", "S_dai_05", "@room", "room mesh covers 100%; GC collision stays", 3)
RB_PART_RULE("yuu_00", "S_hikou", "@kept", "carries GC collision A_hikou Mario stands on; the remake has nothing there (room mesh 3%)", 1)
RB_PART_RULE("yuu_00", "light_b", "@kept", "scripts move it; the remake has no piece that moves there (room mesh 0%)", 1)
RB_PART_RULE("yuu_00", "light_c", "@kept", "scripts move it; the remake has no piece that moves there (room mesh 0%)", 1)
#endif
#ifdef RB_ROOM_FIT
RB_ROOM_FIT("moo_04", "moo_04", "10 0 0 0 0") /* no move: the moon glow lies on pPlane7 at 77 45 and the star planes centre on 0; the vote (-360 150 -80, 3 parts) and the cover search (a hit on the 2000-unit star planes) are off */
RB_ROOM_FIT("muj_20", "muj_20", "10 0 0 0 0") /* no move: the ship S_a1 over the remake's ship record (boxes 65% shared), the sea at y 0 under the GameCube's at 11; the room file is sea decals only */
RB_ROOM_FIT("muj_21", "muj_21", "10 0 0 0 0") /* no move, as muj_20: the sea at y 0 under the GameCube's at 10, the sunrise sky centred on x 0; no ship record */
RB_ROOM_FIT("rsh_06_a", "rsh_06", "10 -1900 140 -20 0") /* the matcher's vote (103 parts): the train body 76% and each car 42% shared; the row is in remake_3d_rooms_rsh.inc (writer): the train stands still in rsh_06_a (its slides are hom_10's), so the remake's train is drawn and the scrolled ground, wheels, rods, lamp and stars stay the GameCube's */
RB_ROOM_FIT("tou_00", "tou_00", "10 0 0 0 0") /* no move: hikousen over the remake's airship record and tou_enkei over its island record (boxes 50% shared each); the vote (-10 -90 -40) is off; the room file is sky and cloud planes only */
RB_ROOM_FIT("tou_20", "tou_20", "10 0 0 0 0") /* no move: Hikousen over the remake's airship record in x and z (the record sits about 160 higher; the scripts move the airship), the cloud planes centred on 0; the vote (-340 -130 1750) only lined up the island the scripts bring in */
/* rsh_02: no map of its own (the game loads rsh_02_a, _b or _c, which have rows) */
/* sys_01 (remake sys_00): one 10-unit plane and no drawn remake mesh; nothing to fit, it stays the GameCube's */
/* every Plane Mode panel stays the GameCube's (playtest 11-26: Hooktail Castle's panel was gone in remake rooms) */
RB_PART_RULE("mri_19", "hikou", "@kept", "the Plane Mode panel (evt_map_entry_airport_harbor's group): the remake places its own panel from its scripts, so nothing of its room stands for it; Mario stands on its GameCube collision and it glows while he does", 1)
RB_PART_RULE("mri_19", "hikou1", "@kept", "the Plane Mode panel (evt_map_entry_airport_harbor's group): the remake places its own panel from its scripts, so nothing of its room stands for it; Mario stands on its GameCube collision and it glows while he does", 1)
RB_PART_RULE("pik_02", "hikou", "@kept", "the Plane Mode panel (evt_map_entry_airport_harbor's group): the remake places its own panel from its scripts, so nothing of its room stands for it; Mario stands on its GameCube collision and it glows while he does", 1)
RB_PART_RULE("pik_03", "hikou", "@kept", "the Plane Mode panel (evt_map_entry_airport_harbor's group): the remake places its own panel from its scripts, so nothing of its room stands for it; Mario stands on its GameCube collision and it glows while he does", 1)
RB_PART_RULE("tik_01", "hikou", "@kept", "the Plane Mode panel (evt_map_entry_airport_harbor's group): the remake places its own panel from its scripts, so nothing of its room stands for it; Mario stands on its GameCube collision and it glows while he does", 1)
RB_PART_RULE("tik_05", "hikou1", "@kept", "the Plane Mode panel (evt_map_entry_airport_harbor's group): the remake places its own panel from its scripts, so nothing of its room stands for it; Mario stands on its GameCube collision and it glows while he does", 1)
RB_PART_RULE("tik_05", "hikou2", "@kept", "the Plane Mode panel (evt_map_entry_airport_harbor's group): the remake places its own panel from its scripts, so nothing of its room stands for it; Mario stands on its GameCube collision and it glows while he does", 1)
RB_PART_RULE("tou_01", "hikou", "@kept", "the Plane Mode panel (evt_map_entry_airport_harbor's group): the remake places its own panel from its scripts, so nothing of its room stands for it; Mario stands on its GameCube collision and it glows while he does", 1)
RB_PART_RULE("win_02", "hikou", "@kept", "the Plane Mode panel (evt_map_entry_airport_harbor's group): the remake places its own panel from its scripts, so nothing of its room stands for it; Mario stands on its GameCube collision and it glows while he does", 1)
/* the sewers' Boat Mode rafts stay the GameCube's (the remake water covered them; sweep of playtest 11-26) */
RB_PART_RULE("tik_02", "S_Ship_Change_01", "@kept", "the Boat Mode panel (evt_map_entry_airport_harbor's group): the remake places its own panel from its scripts (Mobj_PlaceShipGap holds no model), so its water or dock only stood over the spot; Mario stands on its GameCube collision and it glows while he does", 1)
RB_PART_RULE("tik_02", "S_Ship_Change_02", "@kept", "the Boat Mode panel (evt_map_entry_airport_harbor's group): the remake places its own panel from its scripts (Mobj_PlaceShipGap holds no model), so its water or dock only stood over the spot; Mario stands on its GameCube collision and it glows while he does", 1)
#endif
