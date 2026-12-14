/* Remake cameras, cutscene shots, rooms N-Z (writer; same format as remake_camshots.inc, included after it).
 * Keys only: the GameCube literal eye/at in a room -> the remake call that films the same moment; the
 * remake's numbers are read from the player's own files at run time. Buckets: msg = the same message ids
 * bracket the shot in both scripts and the segment holds as many shots on each side (paired by index);
 * msg_geo = same bracket, the one remake shot there that agrees in place through the room row; msg_loose
 * = the remake segment after the same message, agreeing in place; *_chr = a remake shot relative to Mario or
 * the partner (worked out from their live positions); road / hold = no remake shot between the same two messages:
 * the camera road's shot / the shot it is on stays (SK_ROAD / SK_HOLD; module/func kept for the record); hand =
 * paired by hand; decided = the GameCube shot stays (module ""). */
{"nok_00", {-335, 133, 430, -335, 55, -13}, "#h8b996ccb97c96b57.bin", "nok_00::koopa_evt", 0, SK_HOLD}, /* hold */
{"nok_00", {-315, 146, 529, -315, 50, -13}, "#h8b996ccb97c96b57.bin", "nok_00::koopa_evt", 2}, /* msg */
{"nok_00", {-280, 133, 430, -280, 55, -13}, "#h8b996ccb97c96b57.bin", "nok_00::koopa_evt", 0, SK_HOLD}, /* hold */
{"nok_00", {190, 176, 363, 190, 90, -130}, "#h8b996ccb97c96b57.bin", "nok_00::koopa_evt", 0, SK_HOLD}, /* hold */
{"nok_00", {208, 177, 333, 208, 97, -134}, "#h8b996ccb97c96b57.bin", "nok_00::koopa_evt", 15}, /* hand */
{"nok_00", {290, 144, 479, 290, 57, -13}, "#h8b996ccb97c96b57.bin", "nok_00::koopa_evt", 4}, /* msg */
{"nok_00", {300, 192, 363, 300, 105, -130}, "#h8b996ccb97c96b57.bin", "nok_00::koopa_evt", 8}, /* msg */
{"nok_00", {306, 168, 344, 306, 85, -130}, "#h8b996ccb97c96b57.bin", "nok_00::koopa_evt", 15}, /* hand */
{"nok_00", {324, 189, 551, 324, 85, -44}, "#h8b996ccb97c96b57.bin", "nok_00::koopa_evt", 0, SK_HOLD}, /* hold */
{"nok_00", {403, 104, 331, 403, 43, -17}, "#h8b996ccb97c96b57.bin", "nok_00::koopa_evt", 0, SK_HOLD}, /* hold */
{"nok_01", {43, 120, 141, -117, 120, 20}, "#h8cafe6bf0eb8c73f.bin", "nok_01::#h877f6f25b6d6edf2", 4}, /* msg */
{"nok_01", {77, 100, 264, 77, 40, -86}, "#hc021eb59688ba071.bin", "nok_01::nokotarou_tabidachi", 0, SK_HOLD}, /* hold */
{"nok_01", {186, 114, 34, 46, 60, -98}, "#he153966723bba24b.bin", "nok_01::minnnanokoe_evt_SkipMain", 0, SK_HOLD}, /* hold */
{"nok_01", {562, 320, 474, 0, 100, -50}, "#he153966723bba24b.bin", "nok_01::minnnanokoe_evt_SkipMain", 2}, /* msg */
{"pik_00", {347, 236, 740, 3, 81, -72}, "pik_00.bin", "pik_00::#h2d4e7771a0e07f24", 1}, /* order */
{"pik_00", {507, 309, 1118, 3, 81, -72}, "pik_00.bin", "pik_00::evt_pik_00_arrival", 2}, /* order */
{"pik_01", {-273, 145, 196, -273, 69, -237}, "#hb412ff867d45b024.bin", "pik_01::pik_01_koopa_evt", 2}, /* msg */
{"pik_02", {-65, 60, -563, -65, 40, -762}, "#h55852ebd45aca77d.bin", "pik_02::pik_02_koopa_evt", 10}, /* msg */
{"pik_02", {10, 113, -367, 10, 55, -914}, "#h55852ebd45aca77d.bin", "pik_02::pik_02_koopa_evt", 12}, /* msg */
{"rsh_00", {-70, 113, 373, 126, 38, -13}, "#he07eabc14abd7b7e.bin", "rsh_00::evt_moamoa", 6}, /* msg */
{"rsh_00", {-2, 86, 230, 126, 38, -13}, "#he07eabc14abd7b7e.bin", "rsh_00::evt_moamoa", 4}, /* msg */
{"rsh_03", {-20, 76, 26, -20, 50, -122}, "#hb3b21afe0bc497cd.bin", "rsh_03::#h8ab2b202f659ef85", 4}, /* msg_loose */
{"rsh_03", {0, 88, 95, 0, 50, -122}, "#hb3b21afe0bc497cd.bin", "rsh_03::#h8ab2b202f659ef85", 0, SK_HOLD}, /* hold */
{"rsh_03", {0, 102, 174, 0, 50, -122}, "#hb3b21afe0bc497cd.bin", "rsh_03::#hfad2b5b4a413b699", 1}, /* hand */
{"rsh_03", {25, 102, 174, 25, 50, -122}, "#hb3b21afe0bc497cd.bin", "rsh_03::#h8ab2b202f659ef85", 0, SK_HOLD}, /* hold */
{"rsh_03", {45, 88, 124, 45, 45, -122}, "#hb3b21afe0bc497cd.bin", "rsh_03::#h8ab2af02f659ea6c", 0, SK_ROAD}, /* road */
{"rsh_03", {45, 75, 75, 45, 40, -122}, "#hb3b21afe0bc497cd.bin", "rsh_03::#hfad2b2b4a413b180", 1}, /* msg */
{"rsh_04", {220, 130, 250, 220, 55, -180}, "#hcfbbc5e33270e698.bin", "rsh_04::evt_shorui_funshitu", 0, SK_HOLD}, /* hold */
{"rsh_04", {225, 71, 17, 225, 35, -180}, "#hcfbbc5e33270e698.bin", "rsh_04::evt_shorui_funshitu", 3}, /* msg */
{"rsh_04", {265, 93, 137, 265, 36, -183}, "#h34d5ac420279c239.bin", "rsh_04::#h4cc34079541dae93", 2}, /* msg */
{"rsh_06", {-440, 230, 180, 5, 300, -36}, "#h4c6af8dc0b260d40.bin", "rsh_06::evt_great_moamoa_SkipMain", 9}, /* msg */
{"rsh_06", {-180, 308, 270, -180, 255, -25}, "#h4c6af8dc0b260d40.bin", "rsh_06::evt_great_moamoa_SkipMain", 3}, /* msg */
{"rsh_06", {-100, 488, 1370, -100, 245, -8}, "#h4c6af8dc0b260d40.bin", "rsh_06::evt_great_moamoa_SkipMain", 11}, /* msg */
{"rsh_06", {-150, 485, 1469, -150, 225, -8}, "#h4c6af8dc0b260d40.bin", "rsh_06::#hb48cd12f6aef1802", 3}, /* hand */
{"rsh_06", {-50, 355, 534, -50, 260, -8}, "#h4c6af8dc0b260d40.bin", "rsh_06::#hb48cd12f6aef1802", 1}, /* hand */
{"rsh_06", {10, 300, 450, 10, 300, -25}, "#h4c6af8dc0b260d40.bin", "#hd955b2a9a9276ebd", 1}, /* msg */
{"rsh_06", {10, 335, 369, 10, 265, -25}, "#h4c6af8dc0b260d40.bin", "rsh_06::evt_great_moamoa_SkipMain", 1}, /* msg */
{"rsh_06", {10, 349, 516, 10, 253, -25}, "#h4c6af8dc0b260d40.bin", "#he26c51a9ae6c7c74", 2}, /* msg */
{"rsh_06", {10, 498, 467, 10, 410, -25}, "#h4c6af8dc0b260d40.bin", "rsh_06::evt_great_moamoa_SkipMain", 5}, /* msg */
{"rsh_06", {1000, 20, 841, -50, 200, -66}, "#h4c6af8dc0b260d40.bin", "rsh_06::evt_great_moamoa_SkipMain", 7}, /* msg */
{"tik_03", {-445, -90, 257, -445, -141, -42}, "#h8deae1596c667a4d.bin", "tik_03::#h7542bc79268b6149", 0, SK_HOLD}, /* hold */
{"tik_03", {-435, -78, 289, -435, -130, -7}, "#h8deae1596c667a4d.bin", "tik_03::#h7542bc79268b6149", 0, SK_HOLD}, /* hold */
{"tik_03", {-400, -35, 432, -418, -105, 24}, "#h8deae1596c667a4d.bin", "tik_03::#h7542bc79268b6149", 2}, /* hand */
{"tik_03", {-400, -33, 432, -400, -105, 24}, "#h8deae1596c667a4d.bin", "tik_03::#h7542bc79268b6149", 0, SK_HOLD}, /* hold */
{"tik_03", {-400, -23, 432, -400, -95, 24}, "#h8deae1596c667a4d.bin", "tik_03::#h7542bc79268b6149", 4}, /* msg */
{"tik_03", {100, -23, 432, 100, -95, 24}, "#h8deae1596c667a4d.bin", "tik_03::#h7542bc79268b6149", 6}, /* msg */
{"tik_05", {-625, 550, 370, 0, 90, -545}, "#h2fd1907d1a5eb3c0.bin", "tik_05::#he0c5aaf130027e45", 7}, /* hand */
{"tik_05", {0, 125, 0, 0, 130, -400}, "#h2fd1907d1a5eb3c0.bin", "#he4dac003ae918685", 3}, /* hand */
{"tik_05", {465, -5, -150, 18, 135, -525}, "#h2fd1907d1a5eb3c0.bin", "tik_05::#he0c5aaf130027e45", 8}, /* msg_geo */
{"tik_19", {30, 91, 283, 30, 40, -13}, "#h6968efa40b81a872.bin", "tik_19::#h7dddcf1efde907dd", 0, SK_HOLD}, /* hold */
{"tou_00", {-2000, 186, 730, -2000, 55, -8}, "#ha8f185f801037617.bin", "#h8985e1ae3609e57d", 1}, /* hand */
{"tou_01", {0, 130, 134, 0, 75, -312}, "tou_01.bin", "tou_01::evt_koopa_after", 0, SK_HOLD}, /* hold */
{"tou_02", {-40, 100, 395, -40, 40, 0}, "tou_02.bin", "tou_02::evt_after_peach", 0, SK_HOLD}, /* hold */
{"tou_02", {0, 100, 395, 0, 40, 0}, "tou_02.bin", "tou_02::evt_after_peach", 0, SK_HOLD}, /* hold */
{"tou_03", {-1024, 547, 1050, 0, 287, -8}, "#hc6868e3398ad7007.bin", "tou_03::#h4d58566f31731419", 0}, /* msg */
{"tou_03", {-475, 134, 533, -475, 38, -8}, "#hc6868e3398ad7007.bin", "tou_03::#hb4aa652402ca904a", 0}, /* msg */
{"tou_03", {-150, 155, 288, -150, 105, -8}, "#h57553e1a2c670f27.bin", "tou_03::#ha3976a14e1e4e739", 16}, /* hand */
{"tou_03", {-130, 140, 385, -130, 105, -11}, "#h57553e1a2c670f27.bin", "tou_03::#ha3976a14e1e4e739", 0, SK_HOLD}, /* hold */
{"tou_03", {-80, 146, 273, -80, 96, -8}, "#hc6868e3398ad7007.bin", "tou_03::#h0698303a2b0c071c", 0}, /* hand */
{"tou_03", {-70, 138, 263, -70, 90, -8}, "#hc6868e3398ad7007.bin", "tou_03::#h0698303a2b0c071c", 0}, /* hand */
{"tou_03", {-65, 143, 263, -65, 95, -8}, "#hc6868e3398ad7007.bin", "tou_03::#h0698303a2b0c071c", 0}, /* hand */
{"tou_03", {-65, 163, 335, -65, 115, -8}, "#hc6868e3398ad7007.bin", "tou_03::#h0698303a2b0c071c", 0}, /* hand */
{"tou_03", {0, 95, 692, 0, 43, 397}, "#hc6868e3398ad7007.bin", "tou_03::cam_set_first_1f_talking", 0}, /* msg */
{"tou_03", {0, 127, 105, 0, 95, -145}, "#hc6868e3398ad7007.bin", "tou_03::cam_set_ring_announcer_up", 0}, /* hand */
{"tou_03", {0, 130, 62, 0, 115, -22}, "#hc6868e3398ad7007.bin", "tou_03::#he6c6aa677034fe74", 0}, /* msg */
{"tou_03", {0, 130, 840, 0, 50, 397}, "#hc6868e3398ad7007.bin", "tou_03::cam_set_first_1f_talking", 0}, /* hand */
{"tou_03", {0, 140, 385, 0, 105, -11}, "#h57553e1a2c670f27.bin", "tou_03::_evt_boss_02", 2}, /* msg */
{"tou_03", {0, 142, 215, 0, 105, -8}, "#h57553e1a2c670f27.bin", "tou_03::#ha3976a14e1e4e739", 24}, /* hand */
{"tou_03", {0, 150, 141, 0, 100, -154}, "#hc6868e3398ad7007.bin", "tou_03::#ha2caa07512b4463a", 0}, /* msg */
{"tou_03", {0, 155, 288, 0, 105, -8}, "#h57553e1a2c670f27.bin", "tou_03::#ha3976a14e1e4e739", 13}, /* msg */
{"tou_03", {0, 155, 327, 0, 96, -8}, "#hc6868e3398ad7007.bin", "tou_03::#hbef75922612fca4e", 0}, /* msg */
{"tou_03", {0, 170, 385, 0, 135, -11}, "#h57553e1a2c670f27.bin", "tou_03::#ha3976a14e1e4e739", 33}, /* msg */
{"tou_03", {0, 180, 517, 0, 95, -145}, "#hc6868e3398ad7007.bin", "tou_03::cam_set_rannyuu_inside_ring", 0}, /* msg */
{"tou_03", {0, 218, 1037, 0, 165, 742}, "#hc6868e3398ad7007.bin", "tou_03::cam_set_first_2f_talking", 0}, /* msg */
{"tou_03", {0, 220, 533, 0, 125, -8}, "#hc6868e3398ad7007.bin", "tou_03::#heee9abb5f87914ce", 0}, /* hand */
{"tou_03", {0, 240, 1187, 0, 170, 742}, "#hc6868e3398ad7007.bin", "tou_03::cam_set_first_2f_talking", 0}, /* msg_geo */
{"tou_03", {0, 356, 1016, 25, 180, 32}, "#h57553e1a2c670f27.bin", "tou_03::_evt_boss_02", 47}, /* msg */
{"tou_03", {0, 481, 1310, 0, 295, -145}, "#hc6868e3398ad7007.bin", "tou_03::cam_set_champion_view_ring", 0}, /* hand */
{"tou_03", {0, 563, 962, 0, 554, 412}, "#hc6868e3398ad7007.bin", "tou_03::cam_set_crane_down_00_start", 0}, /* hand */
{"tou_03", {0, 585, 1310, 0, 400, -145}, "#hc6868e3398ad7007.bin", "tou_03::cam_set_crane_down_01_start", 0}, /* hand */
{"tou_03", {0, 850, 2160, 0, 287, -8}, "#hc6868e3398ad7007.bin", "tou_03::cam_set_last_dolly_out_up", 0}, /* hand */
{"tou_03", {15, 189, 396, 15, 116, -8}, "#hc6868e3398ad7007.bin", "tou_03::cam_set_rannyuu_shows_both", 0}, /* msg */
{"tou_03", {20, 155, 273, 20, 106, -8}, "#hc6868e3398ad7007.bin", "tou_03::#h0ef949232f59626d", 0}, /* hand */
{"tou_03", {40, 142, 250, 40, 96, -8}, "#hc6868e3398ad7007.bin", "tou_03::#heee9abb5f87914ce", 0}, /* hand */
{"tou_03", {40, 155, 320, 40, 96, -8}, "#hc6868e3398ad7007.bin", "tou_03::cam_set_rannyuu_shows_both", 0}, /* msg */
{"tou_03", {50, 146, 273, 50, 96, -8}, "#hde60524e8999b8cf.bin", "tou_03::#h2eb55e93266898ac", 0, SK_HOLD}, /* hold */
{"tou_03", {50, 155, 273, 50, 106, -8}, "#hc6868e3398ad7007.bin", "tou_03::#h0ef949232f59626d", 0}, /* msg */
{"tou_03", {60, 143, 263, 60, 95, -8}, "#hc6868e3398ad7007.bin", "tou_03::#h6035bf358757f478", 3}, /* hand */
{"tou_03", {65, 183, 263, 65, 135, -8}, "#hc6868e3398ad7007.bin", "tou_03::#h6035bf358757f478", 3}, /* hand */
{"tou_03", {70, 137, 260, 70, 96, -70}, "#hc6868e3398ad7007.bin", "tou_03::#h6035bf358757f478", 3}, /* hand */
{"tou_03", {70, 138, 263, 70, 90, -8}, "#hc6868e3398ad7007.bin", "tou_03::#heee9abb5f87914ce", 0}, /* msg */
{"tou_03", {80, 146, 273, 80, 96, -8}, "#hde60524e8999b8cf.bin", "tou_03::#h2eb55e93266898ac", 0, SK_HOLD}, /* hold */
{"tou_03", {80, 155, 273, 80, 106, -8}, "#h2020bc01fbc093d9.bin", "tou_03::evt_champion2", 0, SK_HOLD}, /* hold */
{"tou_03", {90, 142, 250, 90, 96, -8}, "#hc6868e3398ad7007.bin", "tou_03::#heee9abb5f87914ce", 0}, /* hand */
{"tou_03", {300, 134, 732, 300, 38, 190}, "#hc6868e3398ad7007.bin", "tou_03::cam_set_rannyuu_outside_ring", 0}, /* msg */
{"tou_03", {475, 134, 533, 475, 38, -8}, "#hc6868e3398ad7007.bin", "tou_03::#hd87879cecd900af9", 0}, /* msg_loose */
{"tou_03", {1075, 547, 998, 0, 287, -8}, "#hc6868e3398ad7007.bin", "tou_03::cam_set_opening_arc_start", 0}, /* msg */
{"tou_05", {-51, 121, 485, -51, 45, -9}, "#ha01233531ff8d373.bin", "tou_05::talk_kinoshikowa", 0, SK_ROAD}, /* road */
{"tou_05", {0, 140, 534, 0, 45, -80}, "#h1119e42d34192c41.bin", "tou_05::evt_sensyu", 10}, /* msg */
{"tou_05", {100, 114, 386, 100, 45, -8}, "#h9cad593d6602371c.bin", "tou_05::evt_nozoki", 8}, /* msg */
{"tou_05", {111, 105, 310, 111, 55, -14}, "#h1119e42d34192c41.bin", "tou_05::evt_sensyu_reentry", 0, SK_HOLD}, /* hold */
{"tou_07", {-135, 193, 295, 120, 45, 82}, "tou.bin", "tou::#h9b0ec778080d3f07", 0, SK_ROAD}, /* road */
{"tou_07", {-75, 160, 266, 155, 65, -10}, "tou.bin", "tou::#h9b0ec778080d3f07", 0, SK_ROAD}, /* road */
{"tou_07", {-49, 117, 190, 152, 45, -10}, "tou.bin", "tou::#h9b0ec778080d3f07", 0, SK_ROAD}, /* road */
{"tou_10", {-183, 85, 386, -183, 25, -10}, "#h44676253d44d94c8.bin", "tou_10::evt_okorareru", 0, SK_ROAD}, /* road */
{"tou_10", {-150, 133, 533, -150, 37, -8}, "#h05c5ac203c58c03c.bin", "tou_10::#h00b8157b2eae524d", 2}, /* msg */
{"usu_00", {-428, 588, 1255, -15, -195, -327}, "#h5356cab3e116747e.bin", "usu_00::#he1675025c0a554c8", 10}, /* hand */
{"usu_00", {-350, 90, 737, -76, 70, 0}, "#h86f9c38d1e90cfff.bin", "usu_00::minnnanokoe_evt_SkipMain", 2}, /* msg */
{"usu_00", {-255, 166, 704, -255, 71, 162}, "#h5356cab3e116747e.bin", "usu_00::#he1675025c0a554c8", 6}, /* hand */
{"usu_00", {-255, 593, 704, -255, 497, 162}, "#h5356cab3e116747e.bin", "usu_00::#he1675025c0a554c8", 4}, /* hand */
{"usu_00", {-185, 70, 858, -91, 111, -36}, "#h86f9c38d1e90cfff.bin", "usu_00::minnnanokoe_evt_SkipMain", 6}, /* msg */
{"usu_00", {-75, 92, 313, -75, 52, -35}, "#h86f9c38d1e90cfff.bin", "usu_00::minnnanokoe_evt_SkipMain", 4}, /* msg */
{"usu_00", {-70, 100, -16, -70, 39, -361}, "#h5356cab3e116747e.bin", "usu_00::#he1675025c0a554c8", 0, SK_HOLD}, /* hold */
{"usu_00", {-68, 68, 382, -68, -7, -62}, "#heb98fd46b61042ea.bin", "usu_00::usu00_3witch_event", 0, SK_HOLD}, /* hold */
{"usu_00", {-45, 132, 111, -45, 49, -361}, "#h5356cab3e116747e.bin", "usu_00::#h897e5b616880f88a", 3}, /* hand */
{"usu_00", {-45, 132, 111, -45, 49, -200}, "#h5356cab3e116747e.bin", "usu_00::#h897e5b616880f88a", 3}, /* hand */
{"usu_00", {-40, 80, -90, -40, 33, -361}, "#h5356cab3e116747e.bin", "usu_00::#he1675025c0a554c8", 0, SK_HOLD}, /* hold */
{"usu_00", {-10, 60, 382, -10, -15, -62}, "#heb98fd46b61042ea.bin", "usu_00::usu00_3witch_event", 0, SK_HOLD}, /* hold */
{"usu_00", {0, 85, 455, 0, -5, -62}, "#heb98fd46b61042ea.bin", "usu_00::usu00_3witch_event", 0, SK_HOLD}, /* hold */
{"usu_00", {40, 90, 381, 85, 45, 113}, "#hfdffceda32a21e8f.bin", "usu_00::#hc62c294572ef358a", 8}, /* msg */
{"usu_00", {75, 116, 612, 75, 50, 268}, "#hfdffceda32a21e8f.bin", "usu_00::#hc62c294572ef358a", 2}, /* msg */
{"usu_01", {342, 124, 321, 342, 57, -61}, "#hc46205f6cbc3cafa.bin", "usu_01::gatekeeper_talk", 0, SK_HOLD}, /* hold */
{"usu_01", {372, 124, 321, 372, 57, -61}, "#h62fa1c12591de690.bin", "usu_01::#h74a9164bd2cef5c3", 2}, /* msg */
{"win_00", {-525, 90, 237, -525, 30, -108}, "#h55d17200a05a2f7f.bin", "win_00::witchtrio_picture", 0, SK_HOLD}, /* hold */
{"win_00", {-520, 85, 227, -520, 37, -68}, "#hf5fa753e32fb9078.bin", "win_00::witchtrio_momeru", 0, SK_HOLD}, /* hold */
{"win_00", {-495, 90, 237, -495, 30, -108}, "#h55d17200a05a2f7f.bin", "win_00::witchtrio_picture", 0, SK_HOLD}, /* hold */
{"win_00", {-465, 85, 227, -465, 37, -68}, "#hf5fa753e32fb9078.bin", "win_00::witchtrio_momeru", 0, SK_HOLD}, /* hold */
{"win_00", {-460, 90, 237, -460, 30, -108}, "#h55d17200a05a2f7f.bin", "win_00::witchtrio_picture", 0, SK_HOLD}, /* hold */
{"win_04", {60, 120, 352, 276, 120, 15}, "#hbf54b40fcb3d747d.bin", "win_04::#h6f0d8cc90585dc68", 6}, /* msg_geo */
{"win_04", {110, 199, 257, 393, 72, -135}, "#ha171729ad82cf1ca.bin", "win_04::clouda_irai", 5}, /* msg */
{"win_04", {200, 120, 194, 200, 85, -3}, "#ha171729ad82cf1ca.bin", "win_04::clouda_irai", 3}, /* msg */
{"win_04", {220, 130, 243, 220, 87, -3}, "#ha171729ad82cf1ca.bin", "win_04::clouda_irai", 7}, /* msg */
{"win_04", {225, 170, 391, 225, 100, -3}, "#h8f06dbb5004b50d8.bin", "win_04::clouda_nakama", 11}, /* msg_geo */
/* parts writer PA: hand rows (pairs read from both scripts by dialogue gap; decided = the GameCube shot stays) */
{"tik_04", {450, 255, 628, 450, 150, 37}, "", "", 0}, /* decided */
{"tik_05", {-300, 700, 1135, -300, 250, 23}, "#h3905116b40bfae37.bin", "tik_05::large_door_stg0", 2}, /* hand */
{"tik_05", {-55, 62, -375, -55, 56, -575}, "", "", 0}, /* decided */
{"tik_05", {-55, 115, -375, -55, 118, -575}, "", "", 0}, /* decided */
{"tik_05", {-43, 166, -375, -43, 169, -575}, "", "", 0}, /* decided */
{"tik_05", {0, 191, -375, 0, 194, -575}, "", "", 0}, /* decided */
{"tik_05", {43, 166, -375, 43, 169, -575}, "", "", 0}, /* decided */
{"tik_05", {55, 115, -375, 55, 118, -575}, "", "", 0}, /* decided */
{"tik_05", {55, 62, -375, 55, 65, -575}, "", "", 0}, /* decided */
{"tik_19", {0, 118, 304, 0, 62, -13}, "#h6968efa40b81a872.bin", "tik_19::evt_majin2", 3}, /* hand */
{"tou_20", {-1017, -239, -331, -21, -22, 53}, "", "", 0}, /* decided */
{"tou_20", {-3020, 129, -6, -212, 722, 807}, "", "", 0}, /* decided */
{"tou_20", {-700, 866, 4657, -700, 38, -60}, "", "", 0}, /* decided */
{"win_00", {-495, 165, 582, -495, 45, -108}, "#h55d17200a05a2f7f.bin", "win_00::witchtrio_picture", 1, SK_ROAD}, /* road */
{"win_00", {-495, 93, 252, -495, 45, -19}, "", "", 0}, /* decided */
{"win_00", {-400, 155, 572, -400, 50, -19}, "", "", 0}, /* decided */
{"win_00", {-495, 103, 276, -495, 50, -19}, "", "", 0}, /* decided */
{"win_00", {-375, 144, 533, -375, 40, -58}, "", "", 0}, /* decided */
{"win_01", {-50, 100, 378, -50, 45, 58}, "#h0a4b749b10de76d0.bin", "win_01::#hfbb6231ba0b3c6c6", 3}, /* hand */
{"win_01", {-184, 86, 262, -184, 38, -5}, "", "", 0}, /* decided */
{"win_01", {184, 86, 262, 184, 38, -5}, "", "", 0}, /* decided */
{"win_03", {-10, 150, 491, -10, 90, -6}, "#hf85399bebe9c6f2e.bin", "win_03::#h6f0d8cc90585dc68", 2}, /* hand */
{"win_04", {75, 205, 539, 75, 110, -3}, "#hbf54b40fcb3d747d.bin", "win_04::#h6f0d8cc90585dc68", 2}, /* hand */
{"win_04", {186, 201, 538, 186, 106, -3}, "#h8f06dbb5004b50d8.bin", "win_04::clouda_nakama", 1, SK_ROAD}, /* road */
{"win_04", {175, 150, 297, 175, 155, -3}, "#h8f06dbb5004b50d8.bin", "win_04::clouda_nakama", 4}, /* hand */
{"win_04", {272, 75, 175, 272, 75, -1}, "#h8f06dbb5004b50d8.bin", "win_04::clouda_nakama", 7}, /* hand */
