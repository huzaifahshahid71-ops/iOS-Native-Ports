/* The Journal's world map from the remake's (port/include/port/remake_worldmap.h): the remake pictures Prepare
 * remake windows makes for it (port/settings/hd/remake_ui.cpp, into the remake menus' set as "wm_<id>") and that
 * port/src/aurora/remake_worldmap_aurora.c draws. Names and sizes only: no pixels.
 * WM_PIC(id, remake file, its texture, made width, made height): made at half the remake's size (multiples of 4), so
 * one made pixel is one screen pixel at 1080p; the places they are drawn at are in remake_worldmap_aurora.c. */

/* the map: its sepia picture, then each chapter's colours over it once its Crystal Star is Mario's */
WM_PIC(BASE, "ui/menu/#h990ccae37efe3bd6.bfres.zst", "#h454c09dfa401a2e3", 1920, 1080)
WM_PIC(STAGE_GON, "ui/menu/#h990ccae37efe3bd6.bfres.zst", "#he40497fd150f6334", 824, 656)
WM_PIC(STAGE_GOR, "ui/menu/#h990ccae37efe3bd6.bfres.zst", "#he4047bfd150f33a0", 456, 500)
WM_PIC(STAGE_MRI, "ui/menu/#h990ccae37efe3bd6.bfres.zst", "#h16f06cfd319a47c6", 424, 544)
WM_PIC(STAGE_TOU, "ui/menu/#h990ccae37efe3bd6.bfres.zst", "#h416083fcb97cd538", 684, 396)
WM_PIC(STAGE_JIN, "ui/menu/#h990ccae37efe3bd6.bfres.zst", "#h42653cfd4a420fc5", 936, 500)
WM_PIC(STAGE_DOU, "ui/menu/#h990ccae37efe3bd6.bfres.zst", "#hcb1e13fd0742e5c8", 1000, 432)
WM_PIC(STAGE_PIK2, "ui/menu/#h990ccae37efe3bd6.bfres.zst", "#hfee12a8da6b171ea", 1160, 696)
WM_PIC(STAGE_AJI, "ui/menu/#h990ccae37efe3bd6.bfres.zst", "#hf618f0fd1f8367a2", 940, 684)
WM_PIC(STAGE_LAS, "ui/menu/#h990ccae37efe3bd6.bfres.zst", "#h691e11529a55e88e", 300, 284)
/* the roads: dotted lines, each shown with the place it leads to */
WM_PIC(ROAD_GOR_TIK, "ui/menu/#h990ccae37efe3bd6.bfres.zst", "#h43cd70ff21b7196f", 52, 124)
WM_PIC(ROAD_HEI_GON, "ui/menu/#h990ccae37efe3bd6.bfres.zst", "#heea6aab87635b2fd", 64, 104)
WM_PIC(ROAD_HEI_NOK, "ui/menu/#h990ccae37efe3bd6.bfres.zst", "#hb44686b855c969f1", 136, 76)
WM_PIC(ROAD_NOK_STN1, "ui/menu/#h990ccae37efe3bd6.bfres.zst", "#hf668ba979f9dcc27", 284, 84)
WM_PIC(ROAD_NOK_STN2, "ui/menu/#h990ccae37efe3bd6.bfres.zst", "#hf668bb979f9dcdda", 100, 80)
WM_PIC(ROAD_WIN_MRI, "ui/menu/#h990ccae37efe3bd6.bfres.zst", "#hb784bd731c333777", 60, 72)
WM_PIC(ROAD_WIN_WIN2, "ui/menu/#h990ccae37efe3bd6.bfres.zst", "#h09c316cdea076f67", 100, 64)
WM_PIC(ROAD_GOR_TOU, "ui/menu/#h990ccae37efe3bd6.bfres.zst", "#h43d452ff21bd0523", 244, 400)
WM_PIC(ROAD_TOU_TOU2, "ui/menu/#h990ccae37efe3bd6.bfres.zst", "#hf4932251f482e94b", 104, 104)
WM_PIC(ROAD_USU_GRA, "ui/menu/#h990ccae37efe3bd6.bfres.zst", "#h0dee1d549c2250e4", 324, 84)
WM_PIC(ROAD_GRA_JIN, "ui/menu/#h990ccae37efe3bd6.bfres.zst", "#hf6713b2d84e93b86", 228, 120)
WM_PIC(ROAD_MUJ_DOU, "ui/menu/#h990ccae37efe3bd6.bfres.zst", "#hf8b184af698e9743", 168, 84)
WM_PIC(ROAD_GOR_MUJ, "ui/menu/#h990ccae37efe3bd6.bfres.zst", "#hf4c100fef4a1a247", 484, 356)
WM_PIC(ROAD_RSH_HOM, "ui/menu/#h990ccae37efe3bd6.bfres.zst", "#hd0198f37321b355a", 140, 180)
WM_PIC(ROAD_HOM_PIK, "ui/menu/#h990ccae37efe3bd6.bfres.zst", "#h6502542cb1b4f037", 64, 156)
WM_PIC(ROAD_PIK_PIK2, "ui/menu/#h990ccae37efe3bd6.bfres.zst", "#hfd03557140acf3e7", 168, 80)
WM_PIC(ROAD_GOR_RSH, "ui/menu/#h990ccae37efe3bd6.bfres.zst", "#h76a25fff3e2f4b4e", 276, 56)
WM_PIC(ROAD_MOO_AJI, "ui/menu/#h990ccae37efe3bd6.bfres.zst", "#h3c45fe4fb7b2cdc8", 124, 72)
WM_PIC(ROAD_BOM2_BOM, "ui/menu/#h990ccae37efe3bd6.bfres.zst", "#he7386071541b85b5", 228, 56)
WM_PIC(ROAD_BOM_MOO, "ui/menu/#h990ccae37efe3bd6.bfres.zst", "#hdc8bb50cd11fe8b8", 108, 268)
WM_PIC(ROAD_TIK_LAS, "ui/menu/#h990ccae37efe3bd6.bfres.zst", "#h87664db85d46f747", 24, 140)
/* the places' discs: each place, the one under the cursor, its glow */
WM_PIC(PLACE, "ui/menu/#h7d9a930b081194b5.bfres.zst", "#h5863c4ab66b87086", 100, 72)
WM_PIC(PLACE_SELECT, "ui/menu/#h7d9a930b081194b5.bfres.zst", "#hadfd62466303e365", 100, 72)
WM_PIC(PLACE_GLOW, "ui/menu/#h7d9a930b081194b5.bfres.zst", "#hbd50b2cffa62fceb", 100, 72)
/* the Crystal Stars Mario has, in chapter order */
WM_PIC(STAR1, "ui/menu/#ha9fa6df1ead6458f.bfres.zst", "#h7aa799a88112f913.1", 128, 128)
WM_PIC(STAR2, "ui/menu/#ha9fa6df1ead6458f.bfres.zst", "#h7aa799a88112f913.2", 128, 128)
WM_PIC(STAR3, "ui/menu/#ha9fa6df1ead6458f.bfres.zst", "#h7aa799a88112f913.3", 128, 128)
WM_PIC(STAR4, "ui/menu/#ha9fa6df1ead6458f.bfres.zst", "#h7aa799a88112f913.4", 128, 128)
WM_PIC(STAR5, "ui/menu/#ha9fa6df1ead6458f.bfres.zst", "#h7aa799a88112f913.5", 128, 128)
WM_PIC(STAR6, "ui/menu/#ha9fa6df1ead6458f.bfres.zst", "#h7aa799a88112f913.6", 128, 128)
WM_PIC(STAR7, "ui/menu/#ha9fa6df1ead6458f.bfres.zst", "#h7aa799a88112f913.7", 128, 128)
/* the Thousand-Year Door over the Palace, once it is open: two turning auras behind it, its glow */
WM_PIC(DOOR, "ui/menu/#hbdebcea999da9726.bfres.zst", "#h3bcbb88cfddc8403", 244, 256)
WM_PIC(DOOR_GLOW, "ui/menu/#hbdebcea999da9726.bfres.zst", "#he4a2b14aaaad7605", 244, 256)
WM_PIC(AURA_A, "ui/menu/#hbdebcea999da9726.bfres.zst", "#hc2c3f6fe8498b873", 244, 256)
WM_PIC(AURA_B, "ui/menu/#hbdebcea999da9726.bfres.zst", "#hc2c3f7fe8498ba26", 244, 256)
/* the map page's scroll arrows */
WM_PIC(ARROW_UP, "ui/menu/#haa3474d4b413b797.bfres.zst", "#h92a65ccb6dc792ce", 120, 120)
WM_PIC(ARROW_DOWN, "ui/menu/#haa3474d4b413b797.bfres.zst", "#h2cf42e0537e3d797", 120, 120)
WM_PIC(ARROW_LEFT, "ui/menu/#haa3474d4b413b797.bfres.zst", "#h8df2bbc3dfc2dc02", 120, 120)
WM_PIC(ARROW_RIGHT, "ui/menu/#haa3474d4b413b797.bfres.zst", "#h6107da8be83f1c0f", 120, 120)
/* WM_CUT(id, remake file, its texture, made width, made height, x0, y0, x1, y1): a part of the remake's picture (its
 * pixels x0..x1, y0..y1) made at that size.
 * The map page's frame: the remake's map sheet round its window (1700 x 700 at 90, 132), its rim (50 pixels) and the
 * window's soft inner shadow; drawn round the game's view in nine parts (remake_worldmap_aurora.c) */
WM_CUT(FRAME, "ui/menu/#haa3474d4b413b797.bfres.zst", "#h457a056b0fe3e9c4", 900, 400, 40, 82, 1840, 882)
