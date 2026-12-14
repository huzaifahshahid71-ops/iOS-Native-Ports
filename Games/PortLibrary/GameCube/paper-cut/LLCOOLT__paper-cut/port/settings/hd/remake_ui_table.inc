// Remake menus and windows' table (remake_ui.h): each of the game's frame pieces (by texture-pack name) and the
// remake's picture rebuilt into it, by recipe. Names only: no pixels, no colours. Chosen by eye on side-by-side
// pictures made on local copies (never committed); the pieces left the game's own, and why, are in
// docs/REMAKE_ICONS.md.
// recipe, {keys}, disc file, remake file, remake texture, fill, flat, what

// Speech balloons (msgWindow.tpl 9-40: a face layer over a darker outline layer, each four pieces)
{kUiBalloon, {"tex1_72x176_335b80d12784aea3_14", "tex1_72x176_b0586ed5ac054ef1_14", "tex1_416x40_46aeda2538afc024_14", "tex1_416x40_daab4fd17831e55e_14"},
 "f/msgWindow.tpl", "ui/cmn/#h47ea7d1be02bbab0.bfres.zst", "#hec9eeca7c12128a9", nullptr, 1, "speech balloon"},
{kUiBalloon, {"tex1_72x176_b19ee458299ebe4d_14", "tex1_72x176_b546c6cc5ba27952_14", "tex1_416x40_d2d3a8cd53432e44_14", "tex1_416x40_bb863bc429cf872b_14"},
 "f/msgWindow.tpl", "ui/cmn/#h47ea7d1be02bbab0.bfres.zst", "#h69b13773767d19bf", nullptr, 1, "speech balloon's outline"},
{kUiBalloon, {"tex1_72x176_6cac7be56e5d71cb_14", "tex1_72x176_9ef82a16ffd0060a_14", "tex1_416x40_85c11e5661744642_14", "tex1_416x40_95ebf00897bca4b5_14"},
 "f/msgWindow.tpl", "ui/cmn/#h8ea2e4b95b0ad8d4.bfres.zst", "#he1509373b9c7103b", nullptr, 1, "boss balloon"},
{kUiBalloon, {"tex1_72x176_fe2ce29c071d8993_14", "tex1_72x176_b84b371e219514da_14", "tex1_416x40_d217f26844335cd6_14", "tex1_416x40_e95b9e860a797c21_14"},
 "f/msgWindow.tpl", "ui/cmn/#h8ea2e4b95b0ad8d4.bfres.zst", "#hb176687fe743c099", nullptr, 1, "boss balloon's outline"},
{kUiBalloon, {"tex1_72x176_477ed5e5b71b6a3f_14", "tex1_72x176_455a6f7153ee710a_14", "tex1_416x40_f98a09fa676daf41_14", "tex1_416x40_0aa6904a6abecebf_14"},
 "f/msgWindow.tpl", "ui/cmn/#haef2404a1687ff7c.bfres.zst", "#h80bda4737f75df21", nullptr, 1, "announcement window"},
{kUiBalloon, {"tex1_72x176_a887e095b24998fc_14", "tex1_72x176_652a3edd25cb03f7_14", "tex1_416x40_cf636fc981e37f76_14", "tex1_416x40_fa0ee9fcc2acc7d2_14"},
 "f/msgWindow.tpl", "ui/cmn/#h96c5aa3c88aa312c.bfres.zst", "#he11c59f1b2b47d0f", nullptr, 1, "Shadow Sirens' balloon"},
{kUiBalloon, {"tex1_72x176_798f4b4f3abc2816_14", "tex1_72x176_bee89c8067deaff6_14", "tex1_416x40_da4bf56a98a2869a_14", "tex1_416x40_ada5e8295ad213fa_14"},
 "f/msgWindow.tpl", "ui/cmn/#h96c5aa3c88aa312c.bfres.zst", "#he11c59f1b2b47d0f", "=game", 1, "Shadow Sirens' balloon's outline"},
// Tails (msgWindow.tpl 1, 2, 7, 8)
{kUiStretch, {"tex1_48x64_111b67243aba40c9_14"}, "f/msgWindow.tpl", "ui/cmn/#h47ea7d1be02bbab0.bfres.zst", "#h520a032c17c6bcb4", "^#hec9eeca7c12128a9", 0, "balloon tail"},
{kUiStretch, {"tex1_48x64_860fbd48e09a869d_14"}, "f/msgWindow.tpl", "ui/cmn/#h47ea7d1be02bbab0.bfres.zst", "#h520a032c17c6bcb4", "#h69b13773767d19bf", 0, "balloon tail's outline"},
{kUiStretch, {"tex1_48x64_ed4e67507b82dc97_14"}, "f/msgWindow.tpl", "ui/cmn/#h47ea7d1be02bbab0.bfres.zst", "#h520a032c17c6bcb4", "=game", 0, "Shadow Sirens' tail"},
{kUiStretch, {"tex1_48x64_e2d376c7ae6561f6_14"}, "f/msgWindow.tpl", "ui/cmn/#h47ea7d1be02bbab0.bfres.zst", "#h520a032c17c6bcb4", "=game", 0, "Shadow Sirens' tail's outline"},
// Small balloon (msgWindow.tpl 3, 4: stretched to any width)
{kUiPill, {"tex1_232x64_f1e818caa81b4f8a_14"}, "f/msgWindow.tpl", "ui/cmn/#h47ea7c1be02bb8fd.bfres.zst", "#ha8ae3133a49ba5ed", nullptr, 1, "small balloon"},
{kUiPill, {"tex1_232x64_bfd3bf0cfec9ce7c_14"}, "f/msgWindow.tpl", "ui/cmn/#h47ea7c1be02bb8fd.bfres.zst", "#h5566ad7a28753f45", nullptr, 1, "small balloon's outline"},
// Menu and list frame (msgWindow.tpl 0: drawn by thirds, tinted by the game; choices, shops, item lists)
{kUiNine, {"tex1_72x72_c0ae4aed7dafb1c3_14"}, "f/msgWindow.tpl", "ui/cmn/#hbfad772696dce93b.bfres.zst", "#he9c9c71bab2ed531", nullptr, 1, "menu and list frame"},
// Signs and plates (msgWindow.tpl 29-32: the balloon's cut; the wood kept, the paper made even where the game
// stretches it)
{kUiBalloon, {"tex1_72x176_7a2834b205fdb09b_14", "tex1_72x176_a7e0b91e3a6bf2a5_14", "tex1_416x40_21de991ab631690a_14", "tex1_416x40_a722fc84149b80a7_14"},
 "f/msgWindow.tpl", "ui/cmn/#hc9d7dd7739902236.bfres.zst", "#h7f9856658b353a81", nullptr, 2, "sign"},
// TEC's window (msgWindow.tpl 41: a strip drawn out to the window's width and mirrored)
{kUiTec, {"tex1_24x176_50762a40e70babf2_14"}, "f/msgWindow.tpl", "ui/cmn/#h13930fbcec845ecb.bfres.zst", "#haded2ef5f605817a", nullptr, 0, "TEC's window"},
// The diary page (msgWindow.tpl 6: drawn whole; its rules where the game writes)
{kUiDiary, {"tex1_560x176_9e778926f66798e6_14"}, "f/msgWindow.tpl", "ui/cmn/#h09e07f337e6b6b14.bfres.zst", "#h8052d65b15dd63bd", nullptr, 0, "diary page"},
// The system window (msgWindow.tpl 5: the scrolling pattern; 42-45 the corners' shapes; 46-49 the corners' frame)
{kUiSysTile, {"tex1_128x64_53eb91d089db63c1_14"}, "f/msgWindow.tpl", "ui/cmn/#h000d395e83c490d4.bfres.zst", "#h0758aa80474fdf4b", nullptr, 0, "system window's pattern"},
{kUiSysShape, {"tex1_32x32_88d84265810d6f3e_14", "tex1_32x32_e97e781f0c917acf_14", "tex1_32x32_189575afe733cc82_14", "tex1_32x32_d4c5812b525d450c_14"},
 "f/msgWindow.tpl", "ui/cmn/#h000d395e83c490d4.bfres.zst", "#h0758aa80474fdf4b", nullptr, 0, "system window's corners' shapes"},
{kUiSysFrame, {"tex1_32x32_8bc03846683257a5_14", "tex1_32x32_e80237e4a9cf042c_14", "tex1_32x32_ba42f8121d3b3bc5_14", "tex1_32x32_d055a8ad0093f050_14"},
 "f/msgWindow.tpl", "ui/cmn/#h000d395e83c490d4.bfres.zst", "#h0758aa80474fdf4b", nullptr, 0, "system window's frame"},

// Status bar plates (icon.tpl 492-495): the remake's bars, cut below their icon bump, the icon painted out where
// it is baked in, and the HP/FP slash painted out (the game draws its own icons, digits and slash over them)
{kUiPlate, {"tex1_168x32_0a1117ab8cfcf0e1_14"}, "icon.tpl", "ui/cmn/#ha9d90ea2ac294baa.bfres.zst", "#he6383babe1321a96", nullptr, 0, "HP plate", {24, 33, 350, 97}, {{226, 33, 262, 97}}},
{kUiPlate, {"tex1_168x32_74d66d42680fcdc4_14"}, "icon.tpl", "ui/cmn/#ha9d90ea2ac294baa.bfres.zst", "#he63f47abe1384da8", nullptr, 0, "FP plate", {24, 33, 350, 97}, {{24, 33, 112, 97}, {226, 33, 262, 97}}},
{kUiPlate, {"tex1_296x32_6186d63ef6bc07a2_14"}, "icon.tpl", "ui/cmn/#hb681c1ce2195a450.bfres.zst", "#h64bee974929f1836", nullptr, 0, "Star Power plate", {24, 33, 494, 97}, {{24, 33, 112, 97}}},
{kUiPlate, {"tex1_204x32_fdc338744c0375c2_14"}, "icon.tpl", "ui/cmn/#hb681c1ce2195a450.bfres.zst", "#h80895cd5fe7b3317", nullptr, 0, "coin and Star Points plate", {23, 33, 278, 97}, {{23, 33, 112, 97}}},
// Start menu labels (w/us/win.tpl: tabs 1-5, Items 24-25, Badges 26-27, the Journal's 31-35, the sort buttons
// 169-174): the remake's blank tabs; their words drawn in the game's font (portRemakeUiLabel). Their cut-out shapes
// (178-182, also their shadows) from the same tabs
{kUiPlate, {"tex1_96x40_b3df1434fe52ff08_14"}, "w/us/win.tpl", "ui/menu/Tab.bfres.zst", "Tab.1", nullptr, 0, "Mario tab", {}, {}},
{kUiPlate, {"tex1_96x40_011acce4477a53fa_14"}, "w/us/win.tpl", "ui/menu/Tab.bfres.zst", "Tab.2", nullptr, 0, "Party tab", {}, {}},
{kUiPlate, {"tex1_96x40_13791284567d3e4f_14"}, "w/us/win.tpl", "ui/menu/Tab.bfres.zst", "Tab.3", nullptr, 0, "Gear tab", {}, {}},
{kUiPlate, {"tex1_96x40_96c63e3626b229c8_14"}, "w/us/win.tpl", "ui/menu/Tab.bfres.zst", "Tab.4", nullptr, 0, "Badges tab", {}, {}},
{kUiPlate, {"tex1_96x40_c06dd935791ee4c1_14"}, "w/us/win.tpl", "ui/menu/Tab.bfres.zst", "Tab.5", nullptr, 0, "Journal tab", {}, {}},
{kUiPlate, {"tex1_88x44_18c13d6d39990751_14"}, "w/us/win.tpl", "ui/menu/Tab.bfres.zst", "Tab.3", nullptr, 0, "Items button", {}, {}},
{kUiPlate, {"tex1_88x44_fc94a0563c883aba_14"}, "w/us/win.tpl", "ui/menu/Tab.bfres.zst", "Tab.3", nullptr, 0, "Important Things button", {}, {}},
{kUiPlate, {"tex1_128x40_ca0e2f343db091a5_14"}, "w/us/win.tpl", "ui/menu/Tab.bfres.zst", "Tab.4", nullptr, 0, "All Badges button", {}, {}},
{kUiPlate, {"tex1_128x40_e2ee943c36d0c3bb_14"}, "w/us/win.tpl", "ui/menu/Tab.bfres.zst", "Tab.4", nullptr, 0, "Equipped Badges button", {}, {}},
{kUiPlate, {"tex1_224x32_d6bf422d28ab84d6_14"}, "w/us/win.tpl", "ui/menu/Tab.bfres.zst", "Tab.5", nullptr, 0, "Journal Map button", {}, {}},
{kUiPlate, {"tex1_224x32_275e7ecd05ab6f7b_14"}, "w/us/win.tpl", "ui/menu/Tab.bfres.zst", "Tab.5", nullptr, 0, "Journal Crystal Stars button", {}, {}},
{kUiPlate, {"tex1_224x32_01cd1a90e6bc7d8b_14"}, "w/us/win.tpl", "ui/menu/Tab.bfres.zst", "Tab.5", nullptr, 0, "Journal Badges button", {}, {}},
{kUiPlate, {"tex1_224x32_2b5c7b8c8d0058b6_14"}, "w/us/win.tpl", "ui/menu/Tab.bfres.zst", "Tab.5", nullptr, 0, "Journal Recipes button", {}, {}},
{kUiPlate, {"tex1_224x32_c0722c9cf0149177_14"}, "w/us/win.tpl", "ui/menu/Tab.bfres.zst", "Tab.5", nullptr, 0, "Journal Tattle Log button", {}, {}},
{kUiPlate, {"tex1_104x40_be124cc2ddea0e56_14"}, "w/us/win.tpl", "ui/menu/Tab.bfres.zst", "Tab.5", "~game", 0, "sort by ABC", {}, {}},
{kUiPlate, {"tex1_104x40_874c0d7268f55ff3_14"}, "w/us/win.tpl", "ui/menu/Tab.bfres.zst", "Tab.5", "~game", 0, "sort by BP Needed", {}, {}},
{kUiPlate, {"tex1_104x40_b27f73715e362b97_14"}, "w/us/win.tpl", "ui/menu/Tab.bfres.zst", "Tab.5", "~game", 0, "sort by Types", {}, {}},
{kUiPlate, {"tex1_104x40_9c311961974c172c_14"}, "w/us/win.tpl", "ui/menu/Tab.bfres.zst", "Tab.5", "~game", 0, "sort by Number", {}, {}},
{kUiPlate, {"tex1_104x40_85c3ed71363d89aa_14"}, "w/us/win.tpl", "ui/menu/Tab.bfres.zst", "Tab.5", "~game", 0, "sort by Place", {}, {}},
{kUiMask, {"tex1_96x40_cde05264fb42ab53_0"}, "w/us/win.tpl", "ui/menu/Tab.bfres.zst", "Tab.1", nullptr, 0, "tab shape", {}, {}},
{kUiMask, {"tex1_88x44_a203990f11f69e84_0"}, "w/us/win.tpl", "ui/menu/Tab.bfres.zst", "Tab.3", nullptr, 0, "Items buttons' shape", {}, {}},
{kUiMask, {"tex1_128x40_07f2b08d9bc46058_0"}, "w/us/win.tpl", "ui/menu/Tab.bfres.zst", "Tab.4", nullptr, 0, "Badges buttons' shape", {}, {}},
{kUiMask, {"tex1_224x32_9e3a1be6bce0e3c8_0"}, "w/us/win.tpl", "ui/menu/Tab.bfres.zst", "Tab.5", nullptr, 0, "Journal buttons' shape", {}, {}},
{kUiMask, {"tex1_104x40_88e34ae7a4046d74_0"}, "w/us/win.tpl", "ui/menu/Tab.bfres.zst", "Tab.5", nullptr, 0, "sort buttons' shape", {}, {}},
// The Start menu's page (win.tpl 7 and 6: the panel and its pattern, tinted per tab): the remake's plain Journal
// sheet, drawn by Paper Cut in each tab's shades (the key is the panel's, for the disc check; written as "page")
{kUiPage, {"tex1_16x16_02e21c0e4c203586_0"}, "w/us/win.tpl", "ui/menu/MainMenu_Log.bfres.zst", "#ha2a64aec08d16da1", nullptr, 0, "Start menu page", {}, {}},
// The boxes on the pages (win.tpl 8-15, winKirinukiGX; the key is the fill piece's, for the disc check): the remake's
// inset panel's inner shadow and dots, written as "box" and "boxdots", drawn by Paper Cut in the game's pieces'
// shapes, in a pale shade of the page they are on
{kUiBox, {"tex1_8x8_315eb3d4befb201f_14"}, "w/us/win.tpl", "ui/menu/MainMenu_Item.bfres.zst", "#hd81e4a8d3a44089a", nullptr, 0, "page boxes", {}, {}},
// The panel behind a moves list (win.tpl 152-162, winWazaGX: Mario's special moves, a partner's moves; the key is
// its header's left piece, for the disc check): the remake's moves window, written as "waza", drawn by Paper Cut as
// nine parts at the game's size in the page's own colour, its selection mark taken out
{kUiWaza, {"tex1_16x32_1c673c51caf9b07a_14"}, "w/us/win.tpl", "ui/menu/MainMenu_MAR.bfres.zst", "Wdw_SpSkill", nullptr, 0, "moves panel", {}, {}},
// The sort window (win.tpl 163-168, winSortGX; the key is its top's, for the disc check): the remake's three-choice
// window in its own colours, written as "sort", drawn by Paper Cut as nine parts at the game's size
{kUiSort, {"tex1_32x24_993e7357d80e8da7_14"}, "w/us/win.tpl", "ui/cmn/#hd4b75caab0e6eba0.bfres.zst", "#h98ca338f43252704", nullptr, 0, "sort window", {}, {}},
// The Crystal Stars' sky (win.tpl 36: an 8 x 264 gradient the Journal's Crystal Stars page draws 60 times as wide):
// the remake's, its curtains at the sides too, made at the width it is drawn
{kUiWide, {"tex1_8x264_467158ac5058d3db_14"}, "w/us/win.tpl", "ui/menu/#hf029445b350fd7b8.bfres.zst", "#hd616dd198987e0b3", nullptr, 60, "Crystal Stars' sky", {}, {}},
// The help box's name plate (win.tpl 21-22, winNameGX type 1: the Journal's names of places, Crystal Stars, badges
// and recipes): the remake's name pill from its Journal list page, and the name in the colour its own name text is
// (the material Mt_Txt_Name's diffuse), instead of the game's white
{kUiNamePlate, {"tex1_16x32_2902785389590ab0_14"}, "w/us/win.tpl", "ui/menu/#h746f3078e5e8021f.bfres.zst", "#hd26d6ce51469a316", "Mt_Txt_Name", 0, "name plate", {48, 610, 542, 706}, {}},
// Mario's rank ribbon (win.tpl 176, beside his rank on the Mario page): the remake's, its shape kept
{kUiContain, {"tex1_20x28_fdc807f813e909e5_14"}, "w/us/win.tpl", "ui/menu/MainMenu_MAR.bfres.zst", "Icon_Rank", nullptr, 0, "rank ribbon", {}, {}},
// The Party page's swap arrows (win.tpl 192, drawn mirrored for the left one): the remake's, its painted shadow taken
// out and turned to face the game's way, its shape kept
{kUiContain, {"tex1_48x40_f5a76e0ecb68c47b_14"}, "w/us/win.tpl", "ui/menu/MainMenu_Party.bfres.zst", "#h06cce4e186daf2dd", nullptr, 1, "swap arrows", {}, {}},
// The title's logo (mariost.tpl 21-25: English, German, French, Spanish, Italian): the remake's, its shape kept
{kUiContain, {"tex1_400x216_419f1baaac81cd70_5"}, "mariost.tpl", "ui/demo/#hdbf7db944c2ea8c5.bfres.zst", "TitleLogo_Global", nullptr, 0, "title logo", {}, {}},
{kUiContain, {"tex1_400x216_3e987e26d4c8814c_5"}, "mariost.tpl", "ui/demo/#hdbf7db944c2ea8c5.bfres.zst", "TitleLogo_EUde", nullptr, 0, "title logo (German)", {}, {}},
{kUiContain, {"tex1_400x216_8fc86c5746fc0b05_5"}, "mariost.tpl", "ui/demo/#hdbf7db944c2ea8c5.bfres.zst", "TitleLogo_fr", nullptr, 0, "title logo (French)", {}, {}},
{kUiContain, {"tex1_400x216_dcb319e8da9e57e8_5"}, "mariost.tpl", "ui/demo/#hdbf7db944c2ea8c5.bfres.zst", "TitleLogo_es", nullptr, 0, "title logo (Spanish)", {}, {}},
{kUiContain, {"tex1_400x216_c0d19a10410154bf_5"}, "mariost.tpl", "ui/demo/#hdbf7db944c2ea8c5.bfres.zst", "TitleLogo_EUit", nullptr, 0, "title logo (Italian)", {}, {}},
// The file select's and name entry's backgrounds (w/us/name.tpl 33, 52: the same pattern as the system window's,
// in their own colours): one repeat of the remake's, its colour moved to the game's
{kUiSysTile, {"tex1_128x64_fea94dcd31ef97f3_14"}, "w/us/name.tpl", "ui/cmn/#h000d395e83c490d4.bfres.zst", "#h0758aa80474fdf4b", "~game", 0, "file select's background", {}, {}},
{kUiSysTile, {"tex1_128x64_1333a2db644c22e0_14"}, "w/us/name.tpl", "ui/cmn/#h000d395e83c490d4.bfres.zst", "#h0758aa80474fdf4b", "~game", 0, "name entry's background", {}, {}},
// The file select's buttons and the name entry's Back and Done (w/us/name.tpl 16-25, 39, 40: their words painted
// in): the remake's blank Journal tab in each button's own colour, its word drawn over in the game's font
// (remake_ui.cpp kLabels), and the shapes they are drawn through (30-32, 51, 55) the remake tab's
{kUiPlate, {"tex1_160x32_3d6de6c1ddf18254_14"}, "w/us/name.tpl", "ui/menu/Tab.bfres.zst", "Tab.5", "~game", 0, "file select's Erase Data", {}, {}},
{kUiPlate, {"tex1_160x32_e80fef6630613c7c_14"}, "w/us/name.tpl", "ui/menu/Tab.bfres.zst", "Tab.5", "~game", 0, "file select's Copy Data", {}, {}},
{kUiPlate, {"tex1_160x32_6ab65cffc418c014_14"}, "w/us/name.tpl", "ui/menu/Tab.bfres.zst", "Tab.5", "~game", 0, "file select's Back", {}, {}},
{kUiPlate, {"tex1_240x32_ba5da0027325a80e_14"}, "w/us/name.tpl", "ui/menu/Tab.bfres.zst", "Tab.5", "~game", 0, "file select's Sound Settings", {}, {}},
{kUiPlate, {"tex1_240x32_a3306b41b956e08e_14"}, "w/us/name.tpl", "ui/menu/Tab.bfres.zst", "Tab.5", "~game", 0, "file select's Rumble Settings", {}, {}},
{kUiPlate, {"tex1_144x32_36f3c08b2558e417_14"}, "w/us/name.tpl", "ui/menu/Tab.bfres.zst", "Tab.5", "~game", 0, "sound Mono", {}, {}},
{kUiPlate, {"tex1_144x32_deb234447c037103_14"}, "w/us/name.tpl", "ui/menu/Tab.bfres.zst", "Tab.5", "~game", 0, "sound Stereo", {}, {}},
{kUiPlate, {"tex1_144x32_7d91fd843238a41a_14"}, "w/us/name.tpl", "ui/menu/Tab.bfres.zst", "Tab.5", "~game", 0, "sound Surround", {}, {}},
{kUiPlate, {"tex1_104x32_dc8b6aece84eb37c_14"}, "w/us/name.tpl", "ui/menu/Tab.bfres.zst", "Tab.5", "~game", 0, "rumble On", {}, {}},
{kUiPlate, {"tex1_104x32_9b7361ab5f56c7a3_14"}, "w/us/name.tpl", "ui/menu/Tab.bfres.zst", "Tab.5", "~game", 0, "rumble Off", {}, {}},
{kUiPlate, {"tex1_88x32_54cc054821d01aa6_14"}, "w/us/name.tpl", "ui/menu/Tab.bfres.zst", "Tab.5", "~game", 0, "name entry's Back", {}, {}},
{kUiPlate, {"tex1_88x32_0a64b4063e287e17_14"}, "w/us/name.tpl", "ui/menu/Tab.bfres.zst", "Tab.5", "~game", 0, "name entry's Done", {}, {}},
{kUiMask, {"tex1_160x32_dfbfd77e2898b471_0"}, "w/us/name.tpl", "ui/menu/Tab.bfres.zst", "Tab.5", nullptr, 0, "file select buttons' shape", {}, {}},
{kUiMask, {"tex1_240x32_ed89c7daac72be7c_0"}, "w/us/name.tpl", "ui/menu/Tab.bfres.zst", "Tab.5", nullptr, 0, "file select settings' shape", {}, {}},
{kUiMask, {"tex1_104x32_27bdff397e34a282_0"}, "w/us/name.tpl", "ui/menu/Tab.bfres.zst", "Tab.5", nullptr, 0, "rumble choices' shape", {}, {}},
{kUiMask, {"tex1_144x32_61f3046a50b2df73_0"}, "w/us/name.tpl", "ui/menu/Tab.bfres.zst", "Tab.5", nullptr, 0, "sound choices' shape", {}, {}},
{kUiMask, {"tex1_88x32_0b1a2721a307b8a2_0"}, "w/us/name.tpl", "ui/menu/Tab.bfres.zst", "Tab.5", nullptr, 0, "name entry buttons' shape", {}, {}},

// Battle (battle/common/battle_common.tpl). The command ring: each command's disc is the quarter 0 drawn four times
// turned (DrawMainIconCircle), the chosen command's balloon is 1 (DrawMainIconHukidasi): the remake's ring of
// round buttons and its command balloon, its balloon turned so the tail falls on the game's side. With
// the remake set the ring's draw takes their light too (battle_menu_disp.c), not only their shape
{kUiPlate, {"tex1_40x40_87246b5094992969_0"}, "battle/common/battle_common.tpl", "ui/battle/#ha9315615eaa5caf5.bfres.zst", "#h9342c4722f11088d", nullptr, 0, "command ring's disc (a quarter)", {0, 0, 100, 98}, {}},
{kUiStretch, {"tex1_128x80_7e70067cd7acfb0a_0"}, "battle/common/battle_common.tpl", "ui/battle/#ha9315615eaa5caf5.bfres.zst", "#h6d488a41e16ee121", nullptr, -1, "chosen command's balloon", {}, {}},
// The enemy's HP bar (17 its frame, 18 its fill, BattleDrawEnemyHPBar): the remake's gauge back and meter
{kUiStretch, {"tex1_40x16_c508c4edc68cde73_14"}, "battle/common/battle_common.tpl", "ui/battle/#h608d2f435a246853.bfres.zst", "#hcc580123a25461d3", nullptr, 0, "enemy HP bar's frame", {}, {}},
{kUiStretch, {"tex1_40x16_c0e85dd1f5d76fc1_14"}, "battle/common/battle_common.tpl", "ui/battle/#h608d2f435a246853.bfres.zst", "#hb590bee54be48085", nullptr, 0, "enemy HP bar's fill", {}, {}},
// The action command's marks (84 the ring for a press in time, 85 the cross for a miss): the remake's check marks
{kUiContain, {"tex1_48x48_f4d69c24fc3d25a4_14"}, "battle/common/battle_common.tpl", "ui/battle/#h028b93d0f0c0e203.bfres.zst", "#h38691a428be17606.1", nullptr, 0, "action command's OK mark", {}, {}},
{kUiContain, {"tex1_48x48_5901c396fc0d5f8d_14"}, "battle/common/battle_common.tpl", "ui/battle/#h028b93d0f0c0e203.bfres.zst", "#h38691a428be17606.2", nullptr, 0, "action command's miss mark", {}, {}},

// Screen wipes (fade.tpl 0 Mario's head, 1 the circle: dark inside, white outside, I4): the remake's wipe shapes,
// whose shape is in their green
{kUiChannel, {"tex1_128x128_a732a2ea534e9c63_0"}, "fade.tpl", "ui/cmn/#hc81e24b2525edf3a.bfres.zst", "#hc81e24b2525edf3a", nullptr, 1, "Mario's-head wipe", {}, {}},
{kUiChannel, {"tex1_64x64_51b2c7e398b09565_0"}, "fade.tpl", "ui/cmn/#h01cb891a197b3362.bfres.zst", "#h01cb891a197b3362", nullptr, 1, "circle wipe", {}, {}},

// Boot logos (mariost.tpl 0 Nintendo, 1 Intelligent Systems, seq_logo.c): the remake's. The Nintendo one is drawn
// in the game's red through its intensity; with the remake set it is drawn as it is (seq_logo.c)
{kUiContain, {"tex1_376x104_949370410f4dcd6f_3"}, "mariost.tpl", "ui/demo/#h27eb37b8b25b36a8.bfres.zst", "#h27eb37b8b25b36a8", nullptr, 0, "Nintendo logo", {}, {}},
{kUiContain, {"tex1_384x168_d06f7facaea3b54c_5"}, "mariost.tpl", "ui/demo/#h59b218067618e281.bfres.zst", "Is_Logo", nullptr, 0, "Intelligent Systems logo", {}, {}},

// The area name banner (e/us/effect.tpl 101, evt_telop.c: "Petal Meadows" as a chapter's area is first entered,
// dissolved in and out through the noise mask 100): the remake's place scroll, the same rolled paper
{kUiStretch, {"tex1_288x80_c3d86c91de5ed108_14"}, "e/us/effect.tpl", "ui/cmn/#ha2253476d9702b51.bfres.zst", "#h4bc0ee13ed4862ff", nullptr, 0, "area name banner", {}, {}},
// END OF CHAPTER's rainbow (e/us/effect_us.tpl 36, eff_stageclear.c niji_tbl: laid over the letters' white face):
// the remake's chapter card rainbow (the letters themselves are lettering rows, remake_ui_words.inc)
{kUiStretch, {"tex1_64x4_d59575991fd65400_4"}, "e/us/effect_us.tpl", "ui/cmn/#h469f20e79f006e8a.bfres.zst", "#h08d73c92329ba81f", nullptr, 0, "END OF CHAPTER's rainbow", {}, {}},

// Mail pictures (w/us/mail.tpl 0-9: the photo a letter shows, win_item.c): the remake's (its ten
// renders of the same scenes)
{kUiStretch, {"tex1_256x172_fac8e3a59d3e196e_14"}, "w/us/mail.tpl", "ui/menu/#h2a1742fd448210dc.bfres.zst", "#hcbee63995e803475.01", nullptr, 0, "mail picture 0", {}, {}},
{kUiStretch, {"tex1_256x172_e11f564c1330dc2c_14"}, "w/us/mail.tpl", "ui/menu/#h2a1742fd448210dc.bfres.zst", "#hcbee63995e803475.02", nullptr, 0, "mail picture 1", {}, {}},
{kUiStretch, {"tex1_256x172_81685fdb6016b13e_14"}, "w/us/mail.tpl", "ui/menu/#h2a1742fd448210dc.bfres.zst", "#hcbee63995e803475.03", nullptr, 0, "mail picture 2", {}, {}},
{kUiStretch, {"tex1_256x172_929b713898af49ff_14"}, "w/us/mail.tpl", "ui/menu/#h2a1742fd448210dc.bfres.zst", "#hcbee63995e803475.04", nullptr, 0, "mail picture 3", {}, {}},
{kUiStretch, {"tex1_256x172_00161ca2b8cb1ec7_14"}, "w/us/mail.tpl", "ui/menu/#h2a1742fd448210dc.bfres.zst", "#hcbee63995e803475.05", nullptr, 0, "mail picture 4", {}, {}},
{kUiStretch, {"tex1_256x172_b6751842f5362568_14"}, "w/us/mail.tpl", "ui/menu/#h2a1742fd448210dc.bfres.zst", "#hcbee63995e803475.06", nullptr, 0, "mail picture 5", {}, {}},
{kUiStretch, {"tex1_256x172_637498ba702112d4_14"}, "w/us/mail.tpl", "ui/menu/#h2a1742fd448210dc.bfres.zst", "#hcbee63995e803475.07", nullptr, 0, "mail picture 6", {}, {}},
{kUiStretch, {"tex1_256x172_2377a24b9189730e_14"}, "w/us/mail.tpl", "ui/menu/#h2a1742fd448210dc.bfres.zst", "#hcbee63995e803475.08", nullptr, 0, "mail picture 7", {}, {}},
{kUiStretch, {"tex1_256x172_a20e13ebbf2e4db4_14"}, "w/us/mail.tpl", "ui/menu/#h2a1742fd448210dc.bfres.zst", "#hcbee63995e803475.09", nullptr, 0, "mail picture 8", {}, {}},
{kUiStretch, {"tex1_256x172_a3bbfda932056455_14"}, "w/us/mail.tpl", "ui/menu/#h2a1742fd448210dc.bfres.zst", "#hcbee63995e803475.10", nullptr, 0, "mail picture 9", {}, {}},
// Peach's letter (mariost.tpl 4: the prologue's letter with the map): the remake's
{kUiStretch, {"tex1_352x232_9d53047785110212_14"}, "mariost.tpl", "ui/event/#ha52fdd18a4d56e61.bfres.zst", "#ha52fdd18a4d56e61", nullptr, 0, "Peach's letter", {}, {}},

// The Great Tree's Puni counter (icon.tpl 560, ICON_203: the white bar behind the Puni and the two numbers,
// mri_puni.c puniCountDisp): the remake's counter scroll, its own Puni and slash painted out (the
// game draws its Puni, 561, and its slash, 500, over it in their places). The game draws its white bar at 60%; the
// remake's scroll is solid, so with the set it is drawn solid (mri_puni.c)
{kUiPlate, {"tex1_192x64_0095241455f177cf_0"}, "icon.tpl", "ui/event/#h7d98c0959e7a03a0.bfres.zst", "#h256cd5e4d18d38a0", nullptr, 0, "Puni counter's bar", {0, 32, 447, 188}, {{12, 38, 104, 154}, {258, 84, 306, 144}}},

// The Pianta Parlor's counter (evt_yuucounter.c: the games' time, distance and place; icon.tpl 547 behind, 548-557
// the green digits, 558 the colon, also the file select's play time's, 559 the point). Behind: the remake's timer
// screen (a dark screen in a grey bezel), drawn solid with the set (the game's dark blur is
// drawn at 60%); its screen holds the digits where the game puts them (the remake's
// score plate has its screen high under a tab: the game's centred digits would run off its foot). The digits:
// the remake's own seven-segment ones (unlit segments dim), each onto the cell of the game's 8
{kUiStretch, {"tex1_56x56_6627a7f55da61f57_14"}, "icon.tpl", "ui/event/#h5078fe865dffa32f.bfres.zst", "#h907b719ce67404ca", nullptr, 0, "Pianta Parlor counter's screen", {}, {}},
{kUiCell, {"tex1_28x40_bf143fd78f2bf9d3_14"}, "icon.tpl", "ui/cmn/#h3a3427719f38088c.bfres.zst", "#h4e349dd14172e8bf.0", nullptr, 0, "counter digit 0", {2, 1, 26, 39}, {}},
{kUiCell, {"tex1_28x40_bbe99f4dd5f61ce1_14"}, "icon.tpl", "ui/cmn/#h3a3427719f38088c.bfres.zst", "#h4e349dd14172e8bf.1", nullptr, 0, "counter digit 1", {2, 1, 26, 39}, {}},
{kUiCell, {"tex1_28x40_4a83c8ed23b4b6a4_14"}, "icon.tpl", "ui/cmn/#h3a3427719f38088c.bfres.zst", "#h4e349dd14172e8bf.2", nullptr, 0, "counter digit 2", {2, 1, 26, 39}, {}},
{kUiCell, {"tex1_28x40_b20af8d6254b60d8_14"}, "icon.tpl", "ui/cmn/#h3a3427719f38088c.bfres.zst", "#h4e349dd14172e8bf.3", nullptr, 0, "counter digit 3", {2, 1, 26, 39}, {}},
{kUiCell, {"tex1_28x40_cff8619f3e04fc75_14"}, "icon.tpl", "ui/cmn/#h3a3427719f38088c.bfres.zst", "#h4e349dd14172e8bf.4", nullptr, 0, "counter digit 4", {2, 1, 26, 39}, {}},
{kUiCell, {"tex1_28x40_5c471a4f4a4c468f_14"}, "icon.tpl", "ui/cmn/#h3a3427719f38088c.bfres.zst", "#h4e349dd14172e8bf.5", nullptr, 0, "counter digit 5", {2, 1, 26, 39}, {}},
{kUiCell, {"tex1_28x40_e5394e580a330ef4_14"}, "icon.tpl", "ui/cmn/#h3a3427719f38088c.bfres.zst", "#h4e349dd14172e8bf.6", nullptr, 0, "counter digit 6", {2, 1, 26, 39}, {}},
{kUiCell, {"tex1_28x40_241d37471c466090_14"}, "icon.tpl", "ui/cmn/#h3a3427719f38088c.bfres.zst", "#h4e349dd14172e8bf.7", nullptr, 0, "counter digit 7", {2, 1, 26, 39}, {}},
{kUiCell, {"tex1_28x40_5a9059373417eae5_14"}, "icon.tpl", "ui/cmn/#h3a3427719f38088c.bfres.zst", "#h4e349dd14172e8bf.8", nullptr, 0, "counter digit 8", {2, 1, 26, 39}, {}},
{kUiCell, {"tex1_28x40_c6570f8ed5a1bbb0_14"}, "icon.tpl", "ui/cmn/#h3a3427719f38088c.bfres.zst", "#h4e349dd14172e8bf.9", nullptr, 0, "counter digit 9", {2, 1, 26, 39}, {}},
{kUiContain, {"tex1_8x16_6f90cd8318b0ebd8_14"}, "icon.tpl", "ui/shop/#h5c98a18c7c10169a.bfres.zst", "#h3e03fe279cc6606d", nullptr, 0, "counter colon", {}, {}},
{kUiContain, {"tex1_8x16_a7d4f1712a129de6_14"}, "icon.tpl", "ui/shop/#h5c98a18c7c10169a.bfres.zst", "#h8b37f51b052fa4cb", nullptr, 0, "counter point", {}, {}},
// The Pianta Parlor's windows (evt_yuuranking.c, yuu and gor: a game's result and its top five, drawn as the game's
// white menu frame with a blue title pill): the remake's result sheet and ranking sheet,
// whole, their own title tabs on top; the game's words go on them (remake_labels_aurora.c)
{kUiOwn, {"tex1_72x72_c0ae4aed7dafb1c3_14"}, "f/msgWindow.tpl", "ui/shop/#h8dedc403f5af25d1.bfres.zst", "#h8dedc403f5af25d1", nullptr, 0, "Pianta Parlor result window", {90, 82, 1410, 817}, {}, "parlor_result"},
{kUiOwn, {"tex1_72x72_c0ae4aed7dafb1c3_14"}, "f/msgWindow.tpl", "ui/shop/#hd088bc5d7c0e810a.bfres.zst", "#hd088bc5d7c0e810a", nullptr, 0, "Pianta Parlor ranking window", {50, 58, 1550, 950}, {}, "parlor_rank"},

// The Glitz Pit's ranking board (tou.c disp_proc: the fighters' list in the system window): the remake's arena
// window, its team-members panel taken out (the board is one list; its top rim joined to its
// foot), its list panel filled with the remake's list backdrop
{kUiOwn, {"tex1_72x72_c0ae4aed7dafb1c3_14"}, "f/msgWindow.tpl", "ui/event/#h2b4a3d1b4b951824.bfres.zst", "#h2b4a3d1b4b951824", "#hed86cde7f465fc38", 0, "Glitz Pit ranking board", {40, 25, 1060, 975}, {{0, 655, 0, 880}}, "arena_rank"},
// The Glitz Pit's bonus condition (battle_seq.c _rule_disp: the rule in a white menu frame at the top of the
// screen): the remake's arena banner (its navy rim) round its blue panel (the condition
// still to meet), drawn as nine parts at the game's size (remake_labels_aurora.c), the rule in white
{kUiOwn, {"tex1_72x72_c0ae4aed7dafb1c3_14"}, "f/msgWindow.tpl", "ui/battle/#hc418ee65acfdb10b.bfres.zst", "#hc418ee65acfdb10b", "#h02be3a3e96953207.1", 0, "Glitz Pit condition banner", {25, 15, 655, 285}, {}, "arena_rule"},

// The action command gauge (battle_ac.c BattleAcDrawGauge: the game's frame, icon.tpl 148, and flat coloured
// quads for its bands and fill): the remake's meter, drawn by Paper Cut (remake_labels_aurora.c): its bar frame
// (its first, without its button disc) round its navy back, the fill in the remake's stripes
// by band (its three, and another for the game's red), the bands' edges as the remake's marks
{kUiOwn, {"tex1_192x32_9226d56594e42e18_14"}, "icon.tpl", "ui/battle/#h9659ed60eb6f0f5f.bfres.zst", "#h62d0399e2207fcc4.1", "#h7a023a2cf45e6950", 0, "action command gauge's frame", {181, 28, 782, 180}, {}, "ac_gauge"},
{kUiOwn, {"tex1_192x32_9226d56594e42e18_14"}, "icon.tpl", "ui/battle/#h9659ed60eb6f0f5f.bfres.zst", "#h9573f98891ca1915", nullptr, 0, "action command gauge's fill, first band", {0, 0, 550, 80}, {}, "ac_meter0"},
{kUiOwn, {"tex1_192x32_9226d56594e42e18_14"}, "icon.tpl", "ui/battle/#h9659ed60eb6f0f5f.bfres.zst", "#h9573f88891ca1762", nullptr, 0, "action command gauge's fill, second band", {0, 0, 550, 80}, {}, "ac_meter1"},
{kUiOwn, {"tex1_192x32_9226d56594e42e18_14"}, "icon.tpl", "ui/battle/#h9659ed60eb6f0f5f.bfres.zst", "#h9573f78891ca15af", nullptr, 0, "action command gauge's fill, third band", {0, 0, 550, 80}, {}, "ac_meter2"},
{kUiOwn, {"tex1_192x32_9226d56594e42e18_14"}, "icon.tpl", "ui/battle/#h9659ed60eb6f0f5f.bfres.zst", "#h9573f68891ca13fc", nullptr, 0, "action command gauge's fill, last band", {0, 0, 550, 80}, {}, "ac_meter3"},
{kUiOwn, {"tex1_192x32_9226d56594e42e18_14"}, "icon.tpl", "ui/battle/#h9659ed60eb6f0f5f.bfres.zst", "#h3e9f8102130e55c0", nullptr, 0, "action command gauge's red fill", {0, 0, 550, 80}, {}, "ac_meter_red"},
{kUiOwn, {"tex1_192x32_9226d56594e42e18_14"}, "icon.tpl", "ui/battle/#h9659ed60eb6f0f5f.bfres.zst", "#h3d9001bf5eced9c6", nullptr, 0, "action command gauge's band mark", {8, 7, 12, 93}, {}, "ac_meterbar"},
// The target's name in battle (battle_seq_command.c, the game's white window under it): the remake's torn strips,
// blue for an enemy, pink for Mario's side (remake_labels_aurora.c draws them in three parts)
{kUiOwn, {"tex1_72x72_c0ae4aed7dafb1c3_14"}, "f/msgWindow.tpl", "ui/battle/#hfddf7663a233954b.bfres.zst", "#hfddf7663a233954b", nullptr, 0, "target name plate", {10, 9, 570, 69}, {}, "target_name"},
{kUiOwn, {"tex1_72x72_c0ae4aed7dafb1c3_14"}, "f/msgWindow.tpl", "ui/battle/#hfddf7663a233954b.bfres.zst", "#h62a903d34eac61a0", nullptr, 0, "target name plate (Mario's side)", {10, 9, 570, 69}, {}, "target_name_party"},
// The strip behind the Star Points won after a battle (battle_seq_end.c _GetExpIcon_Disp, the game's half
// see-through white window): the remake's results strip (Result_Layout)
{kUiOwn, {"tex1_72x72_c0ae4aed7dafb1c3_14"}, "f/msgWindow.tpl", "ui/battle/Result_Layout.bfres.zst", "#hb0bd508e396216d6", nullptr, 0, "Star Points won's strip", {30, 18, 690, 83}, {}, "sp_strip"},
// The Star Power moves' own pieces (src/battle/sac, drawn by Paper Cut, remake_labels_aurora.c): Earth Tremor's
// timing bar (sac_deka.c: the remake's gauge frame, its navy back and its white stripes, which take the
// game's red), Power Lift's two gauges (sac_muki.c: the remake's AC_SpSkill4 meters in the same frame) and the
// arrows beside them, Art Attack's star (sac_scissor.c: the remake's AC_SpSkill5 cursor), Supernova's cursor and
// lines (sac_zubastar.c: the remake's SpSkill8 star stone and line)
{kUiOwn, {"tex1_192x32_9226d56594e42e18_14"}, "icon.tpl", "ui/battle/#hee6c67eba64dbd34.bfres.zst", "#hf2f8c73f3c1575f5", nullptr, 0, "Earth Tremor's bar frame", {11, 9, 1409, 109}, {}, "sp2_frame"},
{kUiOwn, {"tex1_192x32_9226d56594e42e18_14"}, "icon.tpl", "ui/battle/#hee6c67eba64dbd34.bfres.zst", "#hb0323d633c6d1339", nullptr, 0, "Earth Tremor's bar back", {}, {}, "sp2_back"},
{kUiOwn, {"tex1_192x32_9226d56594e42e18_14"}, "icon.tpl", "ui/battle/#hee6c67eba64dbd34.bfres.zst", "#h1fb3dbc45fde0729", nullptr, 0, "Earth Tremor's bar fill", {0, 0, 1340, 80}, {}, "sp2_fill"},
{kUiOwn, {"tex1_192x32_9226d56594e42e18_14"}, "icon.tpl", "ui/battle/#heef5a6c88950a829.bfres.zst", "#ha55914d809840cc7", nullptr, 0, "Power Lift's gauge back", {}, {}, "sp4_back"},
{kUiOwn, {"tex1_192x32_9226d56594e42e18_14"}, "icon.tpl", "ui/battle/#heef5a6c88950a829.bfres.zst", "#h442910a5738540a8", nullptr, 0, "Power Lift's attack fill", {0, 0, 240, 120}, {}, "sp4_atk"},
{kUiOwn, {"tex1_192x32_9226d56594e42e18_14"}, "icon.tpl", "ui/battle/#heef5a6c88950a829.bfres.zst", "#h0e125a83be6a7dd0", nullptr, 0, "Power Lift's defense fill", {0, 0, 240, 120}, {}, "sp4_def"},
{kUiOwn, {"tex1_192x32_9226d56594e42e18_14"}, "icon.tpl", "ui/battle/#heef5a6c88950a829.bfres.zst", "#h74719d7a37bbd729", nullptr, 0, "Power Lift's attack arrow", {20, 8, 180, 138}, {}, "sp4_arrow_atk"},
{kUiOwn, {"tex1_192x32_9226d56594e42e18_14"}, "icon.tpl", "ui/battle/#heef5a6c88950a829.bfres.zst", "#hf2eeb3b31a214d07", nullptr, 0, "Power Lift's defense arrow", {20, 8, 180, 138}, {}, "sp4_arrow_def"},
{kUiOwn, {"tex1_192x32_9226d56594e42e18_14"}, "icon.tpl", "ui/battle/#hffd885d570a03608.bfres.zst", "#h90d700450825d4c1", nullptr, 0, "Art Attack's star", {35, 35, 117, 117}, {}, "sp5_star"},
{kUiOwn, {"tex1_192x32_9226d56594e42e18_14"}, "icon.tpl", "ui/battle/#h21c2e5dcbabd9d34.bfres.zst", "#he2ee647e2181deee", nullptr, 0, "Supernova's cursor", {6, 4, 110, 108}, {}, "sp8_star"},
{kUiOwn, {"tex1_192x32_9226d56594e42e18_14"}, "icon.tpl", "ui/battle/#h21c2e5dcbabd9d34.bfres.zst", "#ha1e61a34ae780c57", nullptr, 0, "Supernova's line", {}, {}, "sp8_line"},
// Sweet Treat and Sweet Feast's targets (sac_genki.c: the HUD's HP faces and FP flower on the GameCube): the
// remake's own stickers for those moves, 1 Mario, 2-4 and 12-14 the partners, 5-11 Yoshi by colour, 15 the flower
{kUiOwn, {"tex1_192x32_9226d56594e42e18_14"}, "icon.tpl", "ui/battle/#hfe81117bcf199cb1.bfres.zst", "#h73970af2e06d70ad.01", nullptr, 0, "Sweet Treat target: Mario", {}, {}, "sp1_01"},
{kUiOwn, {"tex1_192x32_9226d56594e42e18_14"}, "icon.tpl", "ui/battle/#hfe81117bcf199cb1.bfres.zst", "#h73970af2e06d70ad.02", nullptr, 0, "Sweet Treat target: Goombella", {}, {}, "sp1_02"},
{kUiOwn, {"tex1_192x32_9226d56594e42e18_14"}, "icon.tpl", "ui/battle/#hfe81117bcf199cb1.bfres.zst", "#h73970af2e06d70ad.03", nullptr, 0, "Sweet Treat target: Koops", {}, {}, "sp1_03"},
{kUiOwn, {"tex1_192x32_9226d56594e42e18_14"}, "icon.tpl", "ui/battle/#hfe81117bcf199cb1.bfres.zst", "#h73970af2e06d70ad.04", nullptr, 0, "Sweet Treat target: Flurrie", {}, {}, "sp1_04"},
{kUiOwn, {"tex1_192x32_9226d56594e42e18_14"}, "icon.tpl", "ui/battle/#hfe81117bcf199cb1.bfres.zst", "#h73970af2e06d70ad.05", nullptr, 0, "Sweet Treat target: Yoshi (green)", {}, {}, "sp1_05"},
{kUiOwn, {"tex1_192x32_9226d56594e42e18_14"}, "icon.tpl", "ui/battle/#hfe81117bcf199cb1.bfres.zst", "#h73970af2e06d70ad.06", nullptr, 0, "Sweet Treat target: Yoshi (pink)", {}, {}, "sp1_06"},
{kUiOwn, {"tex1_192x32_9226d56594e42e18_14"}, "icon.tpl", "ui/battle/#hfe81117bcf199cb1.bfres.zst", "#h73970af2e06d70ad.07", nullptr, 0, "Sweet Treat target: Yoshi (orange)", {}, {}, "sp1_07"},
{kUiOwn, {"tex1_192x32_9226d56594e42e18_14"}, "icon.tpl", "ui/battle/#hfe81117bcf199cb1.bfres.zst", "#h73970af2e06d70ad.08", nullptr, 0, "Sweet Treat target: Yoshi (black)", {}, {}, "sp1_08"},
{kUiOwn, {"tex1_192x32_9226d56594e42e18_14"}, "icon.tpl", "ui/battle/#hfe81117bcf199cb1.bfres.zst", "#h73970af2e06d70ad.09", nullptr, 0, "Sweet Treat target: Yoshi (white)", {}, {}, "sp1_09"},
{kUiOwn, {"tex1_192x32_9226d56594e42e18_14"}, "icon.tpl", "ui/battle/#hfe81117bcf199cb1.bfres.zst", "#h73970af2e06d70ad.10", nullptr, 0, "Sweet Treat target: Yoshi (red)", {}, {}, "sp1_10"},
{kUiOwn, {"tex1_192x32_9226d56594e42e18_14"}, "icon.tpl", "ui/battle/#hfe81117bcf199cb1.bfres.zst", "#h73970af2e06d70ad.11", nullptr, 0, "Sweet Treat target: Yoshi (blue)", {}, {}, "sp1_11"},
{kUiOwn, {"tex1_192x32_9226d56594e42e18_14"}, "icon.tpl", "ui/battle/#hfe81117bcf199cb1.bfres.zst", "#h73970af2e06d70ad.12", nullptr, 0, "Sweet Treat target: Vivian", {}, {}, "sp1_12"},
{kUiOwn, {"tex1_192x32_9226d56594e42e18_14"}, "icon.tpl", "ui/battle/#hfe81117bcf199cb1.bfres.zst", "#h73970af2e06d70ad.13", nullptr, 0, "Sweet Treat target: Bobbery", {}, {}, "sp1_13"},
{kUiOwn, {"tex1_192x32_9226d56594e42e18_14"}, "icon.tpl", "ui/battle/#hfe81117bcf199cb1.bfres.zst", "#h73970af2e06d70ad.14", nullptr, 0, "Sweet Treat target: Ms. Mowz", {}, {}, "sp1_14"},
{kUiOwn, {"tex1_192x32_9226d56594e42e18_14"}, "icon.tpl", "ui/battle/#hfe81117bcf199cb1.bfres.zst", "#h73970af2e06d70ad.15", nullptr, 0, "Sweet Treat target: the FP flower", {}, {}, "sp1_15"},
// The bingo reels' panel (battle_break_slot.c: the game draws its big reels bare): the remake's reel panel behind
// each reel
{kUiOwn, {"tex1_192x32_9226d56594e42e18_14"}, "icon.tpl", "ui/battle/#h99119d78058154f4.bfres.zst", "#h5d660cf87b1a2467", nullptr, 0, "bingo reel panel", {1, 408, 360, 808}, {}, "slot_base"},
// The BINGO's glow (battle_break_slot.c: on a BINGO the game's big reels only grow and fade): the remake's reel glow
// round each reel; and the small cards' glow (the remake's card glow) on a card as it stops and on a matched pair.
// Both are added on (the remake draws them additive: their middles are a dark yellow)
{kUiOwn, {"tex1_192x32_9226d56594e42e18_14"}, "icon.tpl", "ui/battle/#h99119d78058154f4.bfres.zst", "#h97b42822393a72a7", nullptr, 0, "BINGO reel glow", {18, 21, 416, 461}, {}, "slot_glow"},
{kUiOwn, {"tex1_192x32_9226d56594e42e18_14"}, "icon.tpl", "ui/battle/#h268eb0a2d76491de.bfres.zst", "#h7106b0dc73adbfae", nullptr, 0, "bingo card glow", {2, 2, 138, 138}, {}, "minislot_glow"},
// The battle results' two frames the GameCube has no picture for (battle_seq_end.c, Result_Layout): the green balloon
// by the Star Points strip with the points still to count, and the boss bonus's frame with its coins
// (Coin_Num_Frame: the remake's boss bounty, rules_boss_coins, which the game pays without a word)
{kUiOwn, {"tex1_72x72_c0ae4aed7dafb1c3_14"}, "f/msgWindow.tpl", "ui/battle/Result_Layout.bfres.zst", "#h7082642500831553", nullptr, 0, "Star Points count balloon", {30, 34, 291, 186}, {}, "sp_balloon"},
{kUiOwn, {"tex1_72x72_c0ae4aed7dafb1c3_14"}, "f/msgWindow.tpl", "ui/battle/Result_Layout.bfres.zst", "Coin_Num_Frame", nullptr, 0, "boss bonus coins frame", {22, 5, 478, 240}, {}, "coin_frame"},
// Showstopper's and Clock Out's button bases (sac_suki.c, sac_bakugame.c). The buttons themselves stay the game's
// pictures (they are controller prompts: Controls > Button prompts draws them); what is behind them is the
// remake's: Showstopper's row of 3-7 holes (its hole plates, 109 pixels apart) in place of the
// game's long panel, and a blue disc under each of Clock Out's buttons over its targets
{kUiOwn, {"tex1_192x32_9226d56594e42e18_14"}, "icon.tpl", "ui/battle/#h59763cb971763c86.bfres.zst", "#h2ab662e6ea8fff19.1", nullptr, 0, "Showstopper's 3-button row", {232, 10, 588, 148}, {}, "sp7_row3"},
{kUiOwn, {"tex1_192x32_9226d56594e42e18_14"}, "icon.tpl", "ui/battle/#h59763cb971763c86.bfres.zst", "#h2ab662e6ea8fff19.2", nullptr, 0, "Showstopper's 4-button row", {177, 10, 642, 148}, {}, "sp7_row4"},
{kUiOwn, {"tex1_192x32_9226d56594e42e18_14"}, "icon.tpl", "ui/battle/#h59763cb971763c86.bfres.zst", "#h2ab662e6ea8fff19.3", nullptr, 0, "Showstopper's 5-button row", {123, 10, 697, 148}, {}, "sp7_row5"},
{kUiOwn, {"tex1_192x32_9226d56594e42e18_14"}, "icon.tpl", "ui/battle/#h59763cb971763c86.bfres.zst", "#h2ab662e6ea8fff19.4", nullptr, 0, "Showstopper's 6-button row", {68, 10, 751, 148}, {}, "sp7_row6"},
{kUiOwn, {"tex1_192x32_9226d56594e42e18_14"}, "icon.tpl", "ui/battle/#h59763cb971763c86.bfres.zst", "#h2ab662e6ea8fff19.5", nullptr, 0, "Showstopper's 7-button row", {14, 10, 806, 148}, {}, "sp7_row7"},
{kUiOwn, {"tex1_192x32_9226d56594e42e18_14"}, "icon.tpl", "ui/battle/#h8e40ff9e143816fe.bfres.zst", "#h81734f7a1ea509fb", nullptr, 0, "Clock Out's button base", {5, 5, 125, 125}, {}, "sp3_key"},
// The heart block's price balloon (eff_batfukidashi.c, effect.tpl 0x25: the GameCube's bubble with the price in the
// game font): the remake's own, Info_HealBlock's balloon (the coin on its left, the price in its price pane), whole
{kUiOwn, {"tex1_72x72_c0ae4aed7dafb1c3_14"}, "f/msgWindow.tpl", "ui/cmn/Info_HealBlock.bfres.zst", "#h0aa07873835146b4", nullptr, 0, "heart block's price balloon", {}, {}, "heal_block"},
// The shops (evt_shop.c; every shop, the badge shop and Charlieton share it), from the remake's own layouts: the price
// over each shelf item (the GameCube's bare digits) on Unit_Price's plate with its coin (cut out of its
// 160 x 50 plate), the item name's blue window (window_desc 0) as Shop_Normal's name banner, the points window
// (window_desc 2, list_desc 2) as Info_Shop's red points plate
{kUiOwn, {"tex1_72x72_c0ae4aed7dafb1c3_14"}, "f/msgWindow.tpl", "ui/shop/Unit_Price.bfres.zst", "#h851a3bcb062bce0a", nullptr, 0, "shop shelf price plate", {}, {}, "shop_price"},
{kUiOwn, {"tex1_72x72_c0ae4aed7dafb1c3_14"}, "f/msgWindow.tpl", "ui/shop/Unit_Price.bfres.zst", "#hd96e000f2ab0c10b", nullptr, 0, "shop shelf price coin", {3, 3, 45, 49}, {}, "shop_coin"},
{kUiOwn, {"tex1_72x72_c0ae4aed7dafb1c3_14"}, "f/msgWindow.tpl", "ui/shop/Shop_Normal.bfres.zst", "#h450f1d26a2ad0a26", nullptr, 0, "shop item name banner", {}, {}, "shop_name"},
{kUiOwn, {"tex1_72x72_c0ae4aed7dafb1c3_14"}, "f/msgWindow.tpl", "ui/shop/Info_Shop.bfres.zst", "#hcd675fdbc1482ed1", nullptr, 0, "shop points plate", {}, {}, "shop_point"},
// The Pianta token counter (evt_yuugijou.c monteCountDisp: the white window, token icon and digits): Info_Token's
// plate and its token (the digits are the shops' shop_digits)
{kUiOwn, {"tex1_72x72_c0ae4aed7dafb1c3_14"}, "f/msgWindow.tpl", "ui/shop/Info_Token.bfres.zst", "#h821a5dcd94973d72", nullptr, 0, "Pianta token counter plate", {}, {}, "token_base"},
{kUiOwn, {"tex1_72x72_c0ae4aed7dafb1c3_14"}, "f/msgWindow.tpl", "ui/shop/Info_Token.bfres.zst", "#hce0c3948f06bc5b8", nullptr, 0, "Pianta token counter token", {}, {}, "token_icon"},
// The HP and FP swap's arrow (a/EFF_Irekae- 2, eff_irekaeru.c): the remake's swap arrow (Irekaeru)
{kUiContain, {"tex1_32x32_155666c3f015c141_14"}, "a/EFF_Irekae-", "ui/battle/Irekaeru.bfres.zst", "#h3164956d9a7b8762", nullptr, 0, "HP and FP swap's arrow", {}, {}},
// The status bar (statuswindow.c) in the remake's own layout (its two status plates: one row along the top; drawn by
// portRemakeHudDisp, remake_labels_aurora.c): its plates (the slash, the flower, the star, the Star Points and coin
// icons painted in), their shadows, the shadow band behind the row, the Star Power orbs (one per crystal star, Sp.9
// an empty one) and the filling orb's ring and disc. Cut to whole 4 x 4 blocks
{kUiOwn, {"tex1_72x72_c0ae4aed7dafb1c3_14"}, "f/msgWindow.tpl", "ui/cmn/#ha9d90ea2ac294baa.bfres.zst", "#he6383babe1321a96", nullptr, 0, "status bar HP plate", {1, 1, 373, 129}, {}, "hud_hp"},
{kUiOwn, {"tex1_72x72_c0ae4aed7dafb1c3_14"}, "f/msgWindow.tpl", "ui/cmn/#ha9d90ea2ac294baa.bfres.zst", "#h1910a263e592d9e9", nullptr, 0, "status bar HP plate shadow", {1, 1, 373, 129}, {}, "hud_hp_sdw"},
{kUiOwn, {"tex1_72x72_c0ae4aed7dafb1c3_14"}, "f/msgWindow.tpl", "ui/cmn/#ha9d90ea2ac294baa.bfres.zst", "#he63f47abe1384da8", nullptr, 0, "status bar FP plate", {1, 1, 373, 129}, {}, "hud_fp"},
{kUiOwn, {"tex1_72x72_c0ae4aed7dafb1c3_14"}, "f/msgWindow.tpl", "ui/cmn/#ha9d90ea2ac294baa.bfres.zst", "#h89241651f85f5d0f", nullptr, 0, "status bar FP plate shadow", {1, 1, 373, 129}, {}, "hud_fp_sdw"},
{kUiOwn, {"tex1_72x72_c0ae4aed7dafb1c3_14"}, "f/msgWindow.tpl", "ui/cmn/#hb681c1ce2195a450.bfres.zst", "#h64bee974929f1836", nullptr, 0, "status bar Star Power plate", {1, 1, 517, 129}, {}, "hud_spskill"},
{kUiOwn, {"tex1_72x72_c0ae4aed7dafb1c3_14"}, "f/msgWindow.tpl", "ui/cmn/#hb681c1ce2195a450.bfres.zst", "#h8f97f91e3bf77509", nullptr, 0, "status bar Star Power plate shadow", {1, 1, 517, 129}, {}, "hud_spskill_sdw"},
{kUiOwn, {"tex1_72x72_c0ae4aed7dafb1c3_14"}, "f/msgWindow.tpl", "ui/cmn/#hb681c1ce2195a450.bfres.zst", "#he61a45abe1192e05", nullptr, 0, "status bar Star Points plate", {0, 1, 220, 129}, {}, "hud_sp"},
{kUiOwn, {"tex1_72x72_c0ae4aed7dafb1c3_14"}, "f/msgWindow.tpl", "ui/cmn/#hb681c1ce2195a450.bfres.zst", "#h40001c40e1d829aa", nullptr, 0, "status bar Star Points plate shadow", {0, 1, 220, 129}, {}, "hud_sp_sdw"},
{kUiOwn, {"tex1_72x72_c0ae4aed7dafb1c3_14"}, "f/msgWindow.tpl", "ui/cmn/#hb681c1ce2195a450.bfres.zst", "#h80895cd5fe7b3317", nullptr, 0, "status bar coin plate", {1, 1, 301, 129}, {}, "hud_coin"},
{kUiOwn, {"tex1_72x72_c0ae4aed7dafb1c3_14"}, "f/msgWindow.tpl", "ui/cmn/#hb681c1ce2195a450.bfres.zst", "#hb5e3cb11f1f8b048", nullptr, 0, "status bar coin plate shadow", {1, 1, 301, 129}, {}, "hud_coin_sdw"},
{kUiOwn, {"tex1_72x72_c0ae4aed7dafb1c3_14"}, "f/msgWindow.tpl", "ui/cmn/#hb681c1ce2195a450.bfres.zst", "#ha96b554a60403c10", nullptr, 0, "status bar shadow band", {0, 2, 8, 138}, {}, "hud_band"},
{kUiOwn, {"tex1_72x72_c0ae4aed7dafb1c3_14"}, "f/msgWindow.tpl", "ui/cmn/#hb681c1ce2195a450.bfres.zst", "#h867400fa493209cb.1", nullptr, 0, "status bar Star Power orb 1", {}, {}, "hud_orb1"},
{kUiOwn, {"tex1_72x72_c0ae4aed7dafb1c3_14"}, "f/msgWindow.tpl", "ui/cmn/#hb681c1ce2195a450.bfres.zst", "#h867400fa493209cb.2", nullptr, 0, "status bar Star Power orb 2", {}, {}, "hud_orb2"},
{kUiOwn, {"tex1_72x72_c0ae4aed7dafb1c3_14"}, "f/msgWindow.tpl", "ui/cmn/#hb681c1ce2195a450.bfres.zst", "#h867400fa493209cb.3", nullptr, 0, "status bar Star Power orb 3", {}, {}, "hud_orb3"},
{kUiOwn, {"tex1_72x72_c0ae4aed7dafb1c3_14"}, "f/msgWindow.tpl", "ui/cmn/#hb681c1ce2195a450.bfres.zst", "#h867400fa493209cb.4", nullptr, 0, "status bar Star Power orb 4", {}, {}, "hud_orb4"},
{kUiOwn, {"tex1_72x72_c0ae4aed7dafb1c3_14"}, "f/msgWindow.tpl", "ui/cmn/#hb681c1ce2195a450.bfres.zst", "#h867400fa493209cb.5", nullptr, 0, "status bar Star Power orb 5", {}, {}, "hud_orb5"},
{kUiOwn, {"tex1_72x72_c0ae4aed7dafb1c3_14"}, "f/msgWindow.tpl", "ui/cmn/#hb681c1ce2195a450.bfres.zst", "#h867400fa493209cb.6", nullptr, 0, "status bar Star Power orb 6", {}, {}, "hud_orb6"},
{kUiOwn, {"tex1_72x72_c0ae4aed7dafb1c3_14"}, "f/msgWindow.tpl", "ui/cmn/#hb681c1ce2195a450.bfres.zst", "#h867400fa493209cb.7", nullptr, 0, "status bar Star Power orb 7", {}, {}, "hud_orb7"},
{kUiOwn, {"tex1_72x72_c0ae4aed7dafb1c3_14"}, "f/msgWindow.tpl", "ui/cmn/#hb681c1ce2195a450.bfres.zst", "#h867400fa493209cb.8", nullptr, 0, "status bar Star Power orb 8", {}, {}, "hud_orb8"},
{kUiOwn, {"tex1_72x72_c0ae4aed7dafb1c3_14"}, "f/msgWindow.tpl", "ui/cmn/#hb681c1ce2195a450.bfres.zst", "#h867400fa493209cb.9", nullptr, 0, "status bar empty Star Power orb", {}, {}, "hud_orb9"},
{kUiOwn, {"tex1_72x72_c0ae4aed7dafb1c3_14"}, "f/msgWindow.tpl", "ui/cmn/#h500aa32fc3c6402f.bfres.zst", "#h68d332058fc5f674", nullptr, 0, "status bar Star Power filling ring", {}, {}, "hud_ring"},
{kUiOwn, {"tex1_72x72_c0ae4aed7dafb1c3_14"}, "f/msgWindow.tpl", "ui/cmn/#h500aa32fc3c6402f.bfres.zst", "#hc2821bd7410654ea", nullptr, 0, "status bar Star Power filling disc", {}, {}, "hud_ringbg"},
// The choice (msgdrv.c selectWindow_Disp) in the remake's own layout (portRemakeChoiceDisp, remake_labels_aurora.c):
// the remake's choice windows (S/M/L 472/642/802 wide, 2-6 rows: 262 tall and 100 a row more; cut to whole 4 x 4
// blocks), its choice button (Default.0) and its chosen face (Select.0), the remake's finger
{kUiOwn, {"tex1_72x72_c0ae4aed7dafb1c3_14"}, "f/msgWindow.tpl", "ui/cmn/#h9807ddc348ec5053.bfres.zst", "#h456c0a48979723a5", nullptr, 0, "choice window S 2 rows", {0, 1, 472, 261}, {}, "sel_wS2"},
{kUiOwn, {"tex1_72x72_c0ae4aed7dafb1c3_14"}, "f/msgWindow.tpl", "ui/cmn/#h9807ddc348ec5053.bfres.zst", "#h456c0948979721f2", nullptr, 0, "choice window S 3 rows", {0, 1, 472, 361}, {}, "sel_wS3"},
{kUiOwn, {"tex1_72x72_c0ae4aed7dafb1c3_14"}, "f/msgWindow.tpl", "ui/cmn/#h9807ddc348ec5053.bfres.zst", "#h456c044897971973", nullptr, 0, "choice window S 4 rows", {0, 1, 472, 461}, {}, "sel_wS4"},
{kUiOwn, {"tex1_72x72_c0ae4aed7dafb1c3_14"}, "f/msgWindow.tpl", "ui/cmn/#h9807ddc348ec5053.bfres.zst", "#h456c0348979717c0", nullptr, 0, "choice window S 5 rows", {0, 1, 472, 561}, {}, "sel_wS5"},
{kUiOwn, {"tex1_72x72_c0ae4aed7dafb1c3_14"}, "f/msgWindow.tpl", "ui/cmn/#h9807ddc348ec5053.bfres.zst", "#h456c064897971cd9", nullptr, 0, "choice window S 6 rows", {0, 1, 472, 661}, {}, "sel_wS6"},
{kUiOwn, {"tex1_72x72_c0ae4aed7dafb1c3_14"}, "f/msgWindow.tpl", "ui/cmn/#h9807ddc348ec5053.bfres.zst", "#h453c9248976ee6fb", nullptr, 0, "choice window M 2 rows", {1, 1, 641, 261}, {}, "sel_wM2"},
{kUiOwn, {"tex1_72x72_c0ae4aed7dafb1c3_14"}, "f/msgWindow.tpl", "ui/cmn/#h9807ddc348ec5053.bfres.zst", "#h453c9148976ee548", nullptr, 0, "choice window M 3 rows", {1, 1, 641, 361}, {}, "sel_wM3"},
{kUiOwn, {"tex1_72x72_c0ae4aed7dafb1c3_14"}, "f/msgWindow.tpl", "ui/cmn/#h9807ddc348ec5053.bfres.zst", "#h453c9848976ef12d", nullptr, 0, "choice window M 4 rows", {1, 1, 641, 461}, {}, "sel_wM4"},
{kUiOwn, {"tex1_72x72_c0ae4aed7dafb1c3_14"}, "f/msgWindow.tpl", "ui/cmn/#h9807ddc348ec5053.bfres.zst", "#h453c9748976eef7a", nullptr, 0, "choice window M 5 rows", {1, 1, 641, 561}, {}, "sel_wM5"},
{kUiOwn, {"tex1_72x72_c0ae4aed7dafb1c3_14"}, "f/msgWindow.tpl", "ui/cmn/#h9807ddc348ec5053.bfres.zst", "#h453c9648976eedc7", nullptr, 0, "choice window M 6 rows", {1, 1, 641, 661}, {}, "sel_wM6"},
{kUiOwn, {"tex1_72x72_c0ae4aed7dafb1c3_14"}, "f/msgWindow.tpl", "ui/cmn/#h9807ddc348ec5053.bfres.zst", "#h45391048976bd43e", nullptr, 0, "choice window L 2 rows", {1, 1, 801, 261}, {}, "sel_wL2"},
{kUiOwn, {"tex1_72x72_c0ae4aed7dafb1c3_14"}, "f/msgWindow.tpl", "ui/cmn/#h9807ddc348ec5053.bfres.zst", "#h45391148976bd5f1", nullptr, 0, "choice window L 3 rows", {1, 1, 801, 361}, {}, "sel_wL3"},
{kUiOwn, {"tex1_72x72_c0ae4aed7dafb1c3_14"}, "f/msgWindow.tpl", "ui/cmn/#h9807ddc348ec5053.bfres.zst", "#h45391248976bd7a4", nullptr, 0, "choice window L 4 rows", {1, 1, 801, 461}, {}, "sel_wL4"},
{kUiOwn, {"tex1_72x72_c0ae4aed7dafb1c3_14"}, "f/msgWindow.tpl", "ui/cmn/#h9807ddc348ec5053.bfres.zst", "#h45391348976bd957", nullptr, 0, "choice window L 5 rows", {1, 1, 801, 561}, {}, "sel_wL5"},
{kUiOwn, {"tex1_72x72_c0ae4aed7dafb1c3_14"}, "f/msgWindow.tpl", "ui/cmn/#h9807ddc348ec5053.bfres.zst", "#h45391448976bdb0a", nullptr, 0, "choice window L 6 rows", {1, 1, 801, 661}, {}, "sel_wL6"},
{kUiOwn, {"tex1_72x72_c0ae4aed7dafb1c3_14"}, "f/msgWindow.tpl", "ui/cmn/#hfeddc3120515f467.bfres.zst", "#h4f37e10dc95e6649.0", nullptr, 0, "choice button", {1, 1, 449, 109}, {}, "sel_btn"},
{kUiOwn, {"tex1_72x72_c0ae4aed7dafb1c3_14"}, "f/msgWindow.tpl", "ui/cmn/#hfeddc3120515f467.bfres.zst", "#hc940b96c1b2c61ec.0", nullptr, 0, "choice button chosen", {1, 1, 449, 109}, {}, "sel_btn_on"},
{kUiOwn, {"tex1_72x72_c0ae4aed7dafb1c3_14"}, "f/msgWindow.tpl", "ui/cmn/#hdef4d70a4b72ea08.bfres.zst", "#hdef4d70a4b72ea08", nullptr, 0, "choice finger", {1, 0, 109, 100}, {}, "sel_finger"},
// The Start menu's tabs in the remake's layout (portRemakeTabsDisp; ui/menu/Tab: Tab.1-5 the five cards, Tab.6 the
// gear card Paper Cut's Settings takes; the remake's L / R key)
{kUiOwn, {"tex1_72x72_c0ae4aed7dafb1c3_14"}, "f/msgWindow.tpl", "ui/menu/Tab.bfres.zst", "Tab.1", nullptr, 0, "Start menu tab Mario", {}, {}, "tab_1"},
{kUiOwn, {"tex1_72x72_c0ae4aed7dafb1c3_14"}, "f/msgWindow.tpl", "ui/menu/Tab.bfres.zst", "Tab.2", nullptr, 0, "Start menu tab Party", {}, {}, "tab_2"},
{kUiOwn, {"tex1_72x72_c0ae4aed7dafb1c3_14"}, "f/msgWindow.tpl", "ui/menu/Tab.bfres.zst", "Tab.3", nullptr, 0, "Start menu tab Gear", {}, {}, "tab_3"},
{kUiOwn, {"tex1_72x72_c0ae4aed7dafb1c3_14"}, "f/msgWindow.tpl", "ui/menu/Tab.bfres.zst", "Tab.4", nullptr, 0, "Start menu tab Badges", {}, {}, "tab_4"},
{kUiOwn, {"tex1_72x72_c0ae4aed7dafb1c3_14"}, "f/msgWindow.tpl", "ui/menu/Tab.bfres.zst", "Tab.5", nullptr, 0, "Start menu tab Journal", {}, {}, "tab_5"},
{kUiOwn, {"tex1_72x72_c0ae4aed7dafb1c3_14"}, "f/msgWindow.tpl", "ui/menu/Tab.bfres.zst", "Tab.6", nullptr, 0, "Start menu tab settings gear", {}, {}, "tab_6"},
{kUiOwn, {"tex1_72x72_c0ae4aed7dafb1c3_14"}, "f/msgWindow.tpl", "ui/menu/#ha170f356dee125c9.bfres.zst", "#hb07db273a0816f77", nullptr, 0, "Start menu L / R key", {}, {}, "tab_key"},

// The Start menu's Mario page in the remake's layout (portRemakeMenuPicture 0-19; ui/menu/MainMenu_MAR)
{kUiOwn, {"tex1_72x72_c0ae4aed7dafb1c3_14"}, "f/msgWindow.tpl", "ui/menu/MainMenu_MAR.bfres.zst", "Sheet_MAR", nullptr, 0, "Mario page sheet", {}, {}, "mar_sheet"},
{kUiOwn, {"tex1_72x72_c0ae4aed7dafb1c3_14"}, "f/msgWindow.tpl", "ui/menu/MainMenu_MAR.bfres.zst", "Wdw_SpSkill", nullptr, 0, "Mario page special moves window", {}, {}, "mar_spwin"},
{kUiOwn, {"tex1_72x72_c0ae4aed7dafb1c3_14"}, "f/msgWindow.tpl", "ui/menu/MainMenu_MAR.bfres.zst", "#h40ad620c66f677f1", nullptr, 0, "Mario page HP icon", {}, {}, "mar_hp"},
{kUiOwn, {"tex1_72x72_c0ae4aed7dafb1c3_14"}, "f/msgWindow.tpl", "ui/menu/MainMenu_MAR.bfres.zst", "#h40a6560c66f044df", nullptr, 0, "Mario page FP icon", {}, {}, "mar_fp"},
{kUiOwn, {"tex1_72x72_c0ae4aed7dafb1c3_14"}, "f/msgWindow.tpl", "ui/menu/MainMenu_MAR.bfres.zst", "#h40995e0c66e5c81b", nullptr, 0, "Mario page BP icon", {}, {}, "mar_bp"},
{kUiOwn, {"tex1_72x72_c0ae4aed7dafb1c3_14"}, "f/msgWindow.tpl", "ui/menu/MainMenu_MAR.bfres.zst", "#ha5ad31d06d6afefb", nullptr, 0, "Mario page Star Points icon", {}, {}, "mar_sp_pt"},
{kUiOwn, {"tex1_72x72_c0ae4aed7dafb1c3_14"}, "f/msgWindow.tpl", "ui/menu/MainMenu_MAR.bfres.zst", "#hfd1fb548f7a9eef2", nullptr, 0, "Mario page coin icon", {}, {}, "mar_coin"},
{kUiOwn, {"tex1_72x72_c0ae4aed7dafb1c3_14"}, "f/msgWindow.tpl", "ui/menu/MainMenu_MAR.bfres.zst", "#h305bb4af38172107", nullptr, 0, "Mario page Star Piece icon", {}, {}, "mar_piece"},
{kUiOwn, {"tex1_72x72_c0ae4aed7dafb1c3_14"}, "f/msgWindow.tpl", "ui/menu/MainMenu_MAR.bfres.zst", "#he6baa3afd7ff4410", nullptr, 0, "Mario page Shine Sprite icon", {}, {}, "mar_shine"},
{kUiOwn, {"tex1_72x72_c0ae4aed7dafb1c3_14"}, "f/msgWindow.tpl", "ui/menu/MainMenu_MAR.bfres.zst", "Icon_Rank", nullptr, 0, "Mario page rank ribbon", {}, {}, "mar_rank"},
{kUiOwn, {"tex1_72x72_c0ae4aed7dafb1c3_14"}, "f/msgWindow.tpl", "ui/menu/MainMenu_MAR.bfres.zst", "#h03b5829925719f37", nullptr, 0, "Mario page Star Power icon", {}, {}, "mar_spicon"},
{kUiOwn, {"tex1_72x72_c0ae4aed7dafb1c3_14"}, "f/msgWindow.tpl", "ui/menu/MainMenu_MAR.bfres.zst", "#h03b5829925719f37.1", nullptr, 0, "Mario page Star Power orb 1", {}, {}, "mar_orb1"},
{kUiOwn, {"tex1_72x72_c0ae4aed7dafb1c3_14"}, "f/msgWindow.tpl", "ui/menu/MainMenu_MAR.bfres.zst", "#h03b5829925719f37.2", nullptr, 0, "Mario page Star Power orb 2", {}, {}, "mar_orb2"},
{kUiOwn, {"tex1_72x72_c0ae4aed7dafb1c3_14"}, "f/msgWindow.tpl", "ui/menu/MainMenu_MAR.bfres.zst", "#h03b5829925719f37.3", nullptr, 0, "Mario page Star Power orb 3", {}, {}, "mar_orb3"},
{kUiOwn, {"tex1_72x72_c0ae4aed7dafb1c3_14"}, "f/msgWindow.tpl", "ui/menu/MainMenu_MAR.bfres.zst", "#h03b5829925719f37.4", nullptr, 0, "Mario page Star Power orb 4", {}, {}, "mar_orb4"},
{kUiOwn, {"tex1_72x72_c0ae4aed7dafb1c3_14"}, "f/msgWindow.tpl", "ui/menu/MainMenu_MAR.bfres.zst", "#h03b5829925719f37.5", nullptr, 0, "Mario page Star Power orb 5", {}, {}, "mar_orb5"},
{kUiOwn, {"tex1_72x72_c0ae4aed7dafb1c3_14"}, "f/msgWindow.tpl", "ui/menu/MainMenu_MAR.bfres.zst", "#h03b5829925719f37.6", nullptr, 0, "Mario page Star Power orb 6", {}, {}, "mar_orb6"},
{kUiOwn, {"tex1_72x72_c0ae4aed7dafb1c3_14"}, "f/msgWindow.tpl", "ui/menu/MainMenu_MAR.bfres.zst", "#h03b5829925719f37.7", nullptr, 0, "Mario page Star Power orb 7", {}, {}, "mar_orb7"},
{kUiOwn, {"tex1_72x72_c0ae4aed7dafb1c3_14"}, "f/msgWindow.tpl", "ui/menu/MainMenu_MAR.bfres.zst", "#h03b5829925719f37.8", nullptr, 0, "Mario page Star Power orb 8", {}, {}, "mar_orb8"},
{kUiOwn, {"tex1_72x72_c0ae4aed7dafb1c3_14"}, "f/msgWindow.tpl", "ui/menu/MainMenu_MAR.bfres.zst", "#h03b5829925719f37.9", nullptr, 0, "Mario page empty Star Power orb", {}, {}, "mar_orb0"},
// The Start menu's Party page in the remake's layout (portRemakeMenuPicture 20-26; ui/menu/MainMenu_Party)
{kUiOwn, {"tex1_72x72_c0ae4aed7dafb1c3_14"}, "f/msgWindow.tpl", "ui/menu/MainMenu_Party.bfres.zst", "Sheet_Party", nullptr, 0, "Party page sheet", {}, {}, "party_sheet"},
{kUiOwn, {"tex1_72x72_c0ae4aed7dafb1c3_14"}, "f/msgWindow.tpl", "ui/menu/MainMenu_Party.bfres.zst", "#h3dd70d677866f7ab.1", nullptr, 0, "Party page stage backdrop", {}, {}, "party_bg"},
{kUiOwn, {"tex1_72x72_c0ae4aed7dafb1c3_14"}, "f/msgWindow.tpl", "ui/menu/MainMenu_Party.bfres.zst", "#hd4f53abb38cc6054", nullptr, 0, "Party page spotlight", {}, {}, "party_spot"},
{kUiOwn, {"tex1_72x72_c0ae4aed7dafb1c3_14"}, "f/msgWindow.tpl", "ui/menu/MainMenu_Party.bfres.zst", "#h40ad620c66f677f1", nullptr, 0, "Party page HP icon", {}, {}, "party_hp"},
{kUiOwn, {"tex1_72x72_c0ae4aed7dafb1c3_14"}, "f/msgWindow.tpl", "ui/menu/MainMenu_Party.bfres.zst", "#hdcc4d75cfeec93e4", nullptr, 0, "Party page rank mark", {}, {}, "party_rank"},
{kUiOwn, {"tex1_72x72_c0ae4aed7dafb1c3_14"}, "f/msgWindow.tpl", "ui/menu/MainMenu_Party.bfres.zst", "#h16aa0208f832401e", nullptr, 0, "Party page swap plate", {}, {}, "party_change"},
{kUiOwn, {"tex1_72x72_c0ae4aed7dafb1c3_14"}, "f/msgWindow.tpl", "ui/menu/MainMenu_Party.bfres.zst", "#h06cce4e186daf2dd", nullptr, 0, "Party page arrow", {}, {}, "party_arrow"},
// ---- shops / Journal (the shops and Journal writer's rows; remake_shop_aurora.c draws them where the layouts say) ----
// The shops' prize list (evt_shop.c list_disp): Wdw_ShopPoint's parchment, whole
{kUiOwn, {"tex1_72x72_c0ae4aed7dafb1c3_14"}, "f/msgWindow.tpl", "ui/shop/Wdw_ShopPoint.bfres.zst", "Wdw_ShopPoint", nullptr, 0, "shop prize list parchment", {}, {}, "shop_list"},
// The item lists (winmgr.c select_disp: selling, storage, the badge and Star Piece shops, giving): Wdw_Select_Item's
// frame and inside, the list's row button (plain and chosen), its currency icons and the new item's line
{kUiOwn, {"tex1_72x72_c0ae4aed7dafb1c3_14"}, "f/msgWindow.tpl", "ui/cmn/Wdw_Select_Item.bfres.zst", "Wdw_Select_Item", nullptr, 0, "item list window", {}, {}, "list_wdw"},
{kUiOwn, {"tex1_72x72_c0ae4aed7dafb1c3_14"}, "f/msgWindow.tpl", "ui/cmn/Wdw_Select_Item.bfres.zst", "#hc9bde19fe371ce98", nullptr, 0, "item list window's inside", {}, {}, "list_bg"},
{kUiOwn, {"tex1_72x72_c0ae4aed7dafb1c3_14"}, "f/msgWindow.tpl", "ui/cmn/Wdw_Select_Item.bfres.zst", "Line", nullptr, 0, "item list new item line", {}, {}, "list_line"},
{kUiOwn, {"tex1_72x72_c0ae4aed7dafb1c3_14"}, "f/msgWindow.tpl", "ui/cmn/#hb352ee268dac4719.bfres.zst", "#h933bce0e6d9d8df8.0", nullptr, 0, "item list row", {}, {}, "list_btn"},
{kUiOwn, {"tex1_72x72_c0ae4aed7dafb1c3_14"}, "f/msgWindow.tpl", "ui/cmn/#hb352ee268dac4719.bfres.zst", "#h8da55f0170e5757f.0", nullptr, 0, "item list chosen row", {}, {}, "list_btn_on"},
{kUiOwn, {"tex1_72x72_c0ae4aed7dafb1c3_14"}, "f/msgWindow.tpl", "ui/cmn/#hb352ee268dac4719.bfres.zst", "#hfd1fb548f7a9eef2", nullptr, 0, "item list coin", {}, {}, "list_coin"},
{kUiOwn, {"tex1_72x72_c0ae4aed7dafb1c3_14"}, "f/msgWindow.tpl", "ui/cmn/#hb352ee268dac4719.bfres.zst", "#h305bb4af38172107", nullptr, 0, "item list Star Piece", {}, {}, "list_starpiece"},
{kUiOwn, {"tex1_72x72_c0ae4aed7dafb1c3_14"}, "f/msgWindow.tpl", "ui/cmn/#hb352ee268dac4719.bfres.zst", "#h292d8860c32c24f4", nullptr, 0, "item list Pianta token", {}, {}, "list_monte"},
// The coin counter (evt_window.c coin_disp) on the token counter's plate: its Shine Sprite and Star Piece icons
{kUiOwn, {"tex1_72x72_c0ae4aed7dafb1c3_14"}, "f/msgWindow.tpl", "ui/shop/Info_Token.bfres.zst", "#h3b946c93295a0a6e", nullptr, 0, "counter Shine Sprite", {}, {}, "token_shine"},
{kUiOwn, {"tex1_72x72_c0ae4aed7dafb1c3_14"}, "f/msgWindow.tpl", "ui/shop/Info_Token.bfres.zst", "#h9af20c473d5a0ddf", nullptr, 0, "counter Star Piece", {}, {}, "token_starpiece"},
// ---- battle 2D (writer: battle menu / item get; port/src/aurora/remake_battle2d_aurora.c). Whole pictures by
// their own names; the layouts (places, sizes, motions) are read at run time, not here.
{kUiOwn, {"tex1_72x72_c0ae4aed7dafb1c3_14"}, "f/msgWindow.tpl", "ui/battle/#ha9315615eaa5caf5.bfres.zst", "#h9342c4722f11088d", nullptr, 0, "command button's disc", {}, {}, "cmd_disc"},
{kUiOwn, {"tex1_72x72_c0ae4aed7dafb1c3_14"}, "f/msgWindow.tpl", "ui/battle/#ha9315615eaa5caf5.bfres.zst", "#h6d488a41e16ee121", nullptr, 0, "chosen command's balloon", {}, {}, "cmd_balloon"},
{kUiOwn, {"tex1_72x72_c0ae4aed7dafb1c3_14"}, "f/msgWindow.tpl", "ui/battle/#hfed0eb6b8e04938a.bfres.zst", "#h4f2a2c59a91fbfdc.1", nullptr, 0, "list row", {}, {}, "cmd_row1"},
{kUiOwn, {"tex1_72x72_c0ae4aed7dafb1c3_14"}, "f/msgWindow.tpl", "ui/battle/#hfed0eb6b8e04938a.bfres.zst", "#h4f2a2c59a91fbfdc.2", nullptr, 0, "list row with an FP cost", {}, {}, "cmd_row2"},
{kUiOwn, {"tex1_72x72_c0ae4aed7dafb1c3_14"}, "f/msgWindow.tpl", "ui/battle/#hfed0eb6b8e04938a.bfres.zst", "#h4f2a2c59a91fbfdc.3", nullptr, 0, "list row with a Star Power cost", {}, {}, "cmd_row3"},
{kUiOwn, {"tex1_72x72_c0ae4aed7dafb1c3_14"}, "f/msgWindow.tpl", "ui/battle/#hfed0eb6b8e04938a.bfres.zst", "#hdaed0dcd9f65d0a7.1", nullptr, 0, "list row, can't be used", {}, {}, "cmd_rowoff1"},
{kUiOwn, {"tex1_72x72_c0ae4aed7dafb1c3_14"}, "f/msgWindow.tpl", "ui/battle/#hfed0eb6b8e04938a.bfres.zst", "#hdaed0dcd9f65d0a7.2", nullptr, 0, "list row with a cost, can't be used", {}, {}, "cmd_rowoff2"},
{kUiOwn, {"tex1_72x72_c0ae4aed7dafb1c3_14"}, "f/msgWindow.tpl", "ui/battle/#hfed0eb6b8e04938a.bfres.zst", "#hb6dc55cedd1e1ba1.1", nullptr, 0, "chosen list row", {}, {}, "cmd_rowsel1"},
{kUiOwn, {"tex1_72x72_c0ae4aed7dafb1c3_14"}, "f/msgWindow.tpl", "ui/battle/#hfed0eb6b8e04938a.bfres.zst", "#hb6dc55cedd1e1ba1.2", nullptr, 0, "chosen list row with an FP cost", {}, {}, "cmd_rowsel2"},
{kUiOwn, {"tex1_72x72_c0ae4aed7dafb1c3_14"}, "f/msgWindow.tpl", "ui/battle/#hfed0eb6b8e04938a.bfres.zst", "#hb6dc55cedd1e1ba1.3", nullptr, 0, "chosen list row with a Star Power cost", {}, {}, "cmd_rowsel3"},
{kUiOwn, {"tex1_72x72_c0ae4aed7dafb1c3_14"}, "f/msgWindow.tpl", "ui/battle/#hfed0eb6b8e04938a.bfres.zst", "#h7b55c573db90ea27.1", nullptr, 0, "chosen list row, can't be used", {}, {}, "cmd_rowseloff1"},
{kUiOwn, {"tex1_72x72_c0ae4aed7dafb1c3_14"}, "f/msgWindow.tpl", "ui/battle/#hfed0eb6b8e04938a.bfres.zst", "#h7b55c573db90ea27.2", nullptr, 0, "chosen list row with a cost, can't be used", {}, {}, "cmd_rowseloff2"},
{kUiOwn, {"tex1_72x72_c0ae4aed7dafb1c3_14"}, "f/msgWindow.tpl", "ui/battle/#hfed0eb6b8e04938a.bfres.zst", "#h987feb601e16ab77.1", nullptr, 0, "chosen list row's glow", {}, {}, "cmd_rowglow"},
{kUiOwn, {"tex1_72x72_c0ae4aed7dafb1c3_14"}, "f/msgWindow.tpl", "ui/battle/#hfed0eb6b8e04938a.bfres.zst", "#h10093ceb6b0cb192", nullptr, 0, "chosen list row's shadow", {}, {}, "cmd_rowshadow"},
{kUiOwn, {"tex1_72x72_c0ae4aed7dafb1c3_14"}, "f/msgWindow.tpl", "ui/battle/#h0233db853f7fc89e.bfres.zst", "#h0b207f2cdd0853d3", nullptr, 0, "command help balloon", {}, {}, "cmd_explain"},
{kUiOwn, {"tex1_72x72_c0ae4aed7dafb1c3_14"}, "f/msgWindow.tpl", "ui/battle/#ha9cb2f0c974a6632.bfres.zst", "#h5357dd0858f26e0c", nullptr, 0, "list scroll arrow up", {}, {}, "cmd_scroll_up"},
{kUiOwn, {"tex1_72x72_c0ae4aed7dafb1c3_14"}, "f/msgWindow.tpl", "ui/battle/#ha9cb2f0c974a6632.bfres.zst", "#h13439d9d5a197179", nullptr, 0, "list scroll arrow down", {}, {}, "cmd_scroll_down"},
{kUiOwn, {"tex1_72x72_c0ae4aed7dafb1c3_14"}, "f/msgWindow.tpl", "ui/cmn/Info_GetItem.bfres.zst", "#h5a269c73659e34fc", nullptr, 0, "item get name plate", {}, {}, "get_name_item"},
{kUiOwn, {"tex1_72x72_c0ae4aed7dafb1c3_14"}, "f/msgWindow.tpl", "ui/cmn/Info_GetItem.bfres.zst", "#hd1d638f1cd83cc7a", nullptr, 0, "badge get name plate", {}, {}, "get_name_badge"},
{kUiOwn, {"tex1_72x72_c0ae4aed7dafb1c3_14"}, "f/msgWindow.tpl", "ui/cmn/Info_GetItem_Icon.bfres.zst", "#hf74829d982bb4c1c", nullptr, 0, "item get burst, item", {}, {}, "get_burst_item"},
{kUiOwn, {"tex1_72x72_c0ae4aed7dafb1c3_14"}, "f/msgWindow.tpl", "ui/cmn/Info_GetItem_Icon.bfres.zst", "#h986c5d7a2df2091a", nullptr, 0, "item get burst, badge", {}, {}, "get_burst_badge"},
{kUiOwn, {"tex1_72x72_c0ae4aed7dafb1c3_14"}, "f/msgWindow.tpl", "ui/cmn/Info_GetItem_Icon.bfres.zst", "#h981d94d0c4e95a19", nullptr, 0, "item get burst, key item", {}, {}, "get_burst_key"},
{kUiOwn, {"tex1_72x72_c0ae4aed7dafb1c3_14"}, "f/msgWindow.tpl", "ui/cmn/Info_GetItem_Icon.bfres.zst", "#hf107b81f2ec72e4b", nullptr, 0, "item get burst, map", {}, {}, "get_burst_map"},
{kUiOwn, {"tex1_72x72_c0ae4aed7dafb1c3_14"}, "f/msgWindow.tpl", "ui/cmn/Info_GetItem_Icon.bfres.zst", "#ha7a86256f7cfeefe", nullptr, 0, "item get burst, Shine Sprite", {}, {}, "get_burst_shine"},
{kUiOwn, {"tex1_72x72_c0ae4aed7dafb1c3_14"}, "f/msgWindow.tpl", "ui/cmn/Info_GetItem_Icon.bfres.zst", "#h93d85f0bb8f436ef", nullptr, 0, "item get burst, Star Piece", {}, {}, "get_burst_star"},
// ---- end of battle 2D
// The Journal's front page (win_log.c) as MainMenu_Log's grid: its button (the picture's top half) and
// its chosen light
{kUiOwn, {"tex1_72x72_c0ae4aed7dafb1c3_14"}, "f/msgWindow.tpl", "ui/cmn/#hfa254d291487ea90.bfres.zst", "#hfa254d291487ea90", nullptr, 0, "Journal button", {0, 0, 670, 130}, {}, "log_btn"},
{kUiOwn, {"tex1_72x72_c0ae4aed7dafb1c3_14"}, "f/msgWindow.tpl", "ui/cmn/#hfa254d291487ea90.bfres.zst", "#hd203adc844f3f847", nullptr, 0, "Journal button light", {}, {}, "log_light"},
// The Journal's Crystal Stars page: its sheet and its sky
{kUiOwn, {"tex1_72x72_c0ae4aed7dafb1c3_14"}, "f/msgWindow.tpl", "ui/menu/#hf029445b350fd7b8.bfres.zst", "#h90a56a3fb5e88dff", nullptr, 0, "Crystal Stars page sheet", {}, {}, "log_stars_sheet"},
{kUiOwn, {"tex1_72x72_c0ae4aed7dafb1c3_14"}, "f/msgWindow.tpl", "ui/menu/#hf029445b350fd7b8.bfres.zst", "#hd616dd198987e0b3", nullptr, 0, "Crystal Stars page sky", {}, {}, "log_stars_bg"},
// The Journal's badge and recipe logs (the log list, Unit_List): the panel, the cells (badges' two greens,
// recipes' two browns), the chosen cell's glow, the not-found marks, the preview's backdrops
{kUiOwn, {"tex1_72x72_c0ae4aed7dafb1c3_14"}, "f/msgWindow.tpl", "ui/menu/#h746f3078e5e8021f.bfres.zst", "#hd26d6ce51469a316", nullptr, 0, "Journal list sheet", {}, {}, "log_list_sheet"},
{kUiOwn, {"tex1_72x72_c0ae4aed7dafb1c3_14"}, "f/msgWindow.tpl", "ui/menu/#h746f3078e5e8021f.bfres.zst", "#hcda22124ee24f224", nullptr, 0, "Journal list panel", {}, {}, "log_list_bg"},
{kUiOwn, {"tex1_72x72_c0ae4aed7dafb1c3_14"}, "f/msgWindow.tpl", "ui/menu/Unit_List.bfres.zst", "#hed70d70f365f8d1e.1", nullptr, 0, "Journal badge cell", {}, {}, "log_cell1"},
{kUiOwn, {"tex1_72x72_c0ae4aed7dafb1c3_14"}, "f/msgWindow.tpl", "ui/menu/Unit_List.bfres.zst", "#hed70d70f365f8d1e.2", nullptr, 0, "Journal badge cell (other shade)", {}, {}, "log_cell2"},
{kUiOwn, {"tex1_72x72_c0ae4aed7dafb1c3_14"}, "f/msgWindow.tpl", "ui/menu/Unit_List.bfres.zst", "#hed70d70f365f8d1e.3", nullptr, 0, "Journal recipe cell", {}, {}, "log_cell3"},
{kUiOwn, {"tex1_72x72_c0ae4aed7dafb1c3_14"}, "f/msgWindow.tpl", "ui/menu/Unit_List.bfres.zst", "#hed70d70f365f8d1e.4", nullptr, 0, "Journal recipe cell (other shade)", {}, {}, "log_cell4"},
{kUiOwn, {"tex1_72x72_c0ae4aed7dafb1c3_14"}, "f/msgWindow.tpl", "ui/menu/Unit_List.bfres.zst", "#hbd9f7ff8454acec3", nullptr, 0, "Journal chosen cell glow", {}, {}, "log_cell_sel"},
{kUiOwn, {"tex1_72x72_c0ae4aed7dafb1c3_14"}, "f/msgWindow.tpl", "ui/menu/Unit_List.bfres.zst", "#h97d4f7748901fe45.1", nullptr, 0, "Journal badge not found", {}, {}, "log_unknown1"},
{kUiOwn, {"tex1_72x72_c0ae4aed7dafb1c3_14"}, "f/msgWindow.tpl", "ui/menu/Unit_List.bfres.zst", "#h97d4f7748901fe45.2", nullptr, 0, "Journal recipe not found", {}, {}, "log_unknown2"},
{kUiOwn, {"tex1_72x72_c0ae4aed7dafb1c3_14"}, "f/msgWindow.tpl", "ui/menu/#h746f3078e5e8021f.bfres.zst", "#hee57f7722692a30c.1", nullptr, 0, "Journal badge preview", {}, {}, "log_preview1"},
{kUiOwn, {"tex1_72x72_c0ae4aed7dafb1c3_14"}, "f/msgWindow.tpl", "ui/menu/#h746f3078e5e8021f.bfres.zst", "#hee57f7722692a30c.2", nullptr, 0, "Journal recipe preview", {}, {}, "log_preview2"},
// The Journal's Tattle log: its sheet, the chosen name's glow, the page marks
{kUiOwn, {"tex1_72x72_c0ae4aed7dafb1c3_14"}, "f/msgWindow.tpl", "ui/menu/#h859b965a4c7b47fc.bfres.zst", "#hf332d1b5c1143a51", nullptr, 0, "Tattle log sheet", {}, {}, "log_enemy_sheet"},
{kUiOwn, {"tex1_72x72_c0ae4aed7dafb1c3_14"}, "f/msgWindow.tpl", "ui/menu/#h277bd2fc3aa01263.bfres.zst", "#h5fdb5696df41a61d", nullptr, 0, "Tattle log chosen glow", {}, {}, "log_enemy_glow"},
{kUiOwn, {"tex1_72x72_c0ae4aed7dafb1c3_14"}, "f/msgWindow.tpl", "ui/menu/#h859b965a4c7b47fc.bfres.zst", "#h22d2153ac75e90e3.1", nullptr, 0, "Tattle log page mark", {}, {}, "log_page1"},
{kUiOwn, {"tex1_72x72_c0ae4aed7dafb1c3_14"}, "f/msgWindow.tpl", "ui/menu/#h859b965a4c7b47fc.bfres.zst", "#h22d2153ac75e90e3.2", nullptr, 0, "Tattle log page mark (this page)", {}, {}, "log_page2"},
// The Start menu's Gear and Badges pages (win_item.c, win_badge.c; remake_labels_aurora.c sParlor 227-251)
{kUiOwn, {"tex1_72x72_c0ae4aed7dafb1c3_14"}, "f/msgWindow.tpl", "ui/menu/MainMenu_Item.bfres.zst", "Sheet_Item", nullptr, 0, "Gear page sheet", {}, {}, "gear_sheet"},
{kUiOwn, {"tex1_72x72_c0ae4aed7dafb1c3_14"}, "f/msgWindow.tpl", "ui/menu/MainMenu_Item.bfres.zst", "#hd81e4a8d3a44089a", nullptr, 0, "Gear page Items panel", {}, {}, "gear_bg"},
{kUiOwn, {"tex1_72x72_c0ae4aed7dafb1c3_14"}, "f/msgWindow.tpl", "ui/menu/MainMenu_Item.bfres.zst", "#h118fa59338f3f337", nullptr, 0, "Gear page Important Things panel", {}, {}, "gear_bg_key"},
{kUiOwn, {"tex1_72x72_c0ae4aed7dafb1c3_14"}, "f/msgWindow.tpl", "ui/menu/MainMenu_Item.bfres.zst", "#h7cd41ed3d6caa838", nullptr, 0, "Gear page categories column", {}, {}, "gear_common"},
{kUiOwn, {"tex1_72x72_c0ae4aed7dafb1c3_14"}, "f/msgWindow.tpl", "ui/menu/MainMenu_Item.bfres.zst", "#hf16d9b934633759f", nullptr, 0, "Gear page chosen category card", {}, {}, "gear_select"},
{kUiOwn, {"tex1_72x72_c0ae4aed7dafb1c3_14"}, "f/msgWindow.tpl", "ui/menu/MainMenu_Item.bfres.zst", "#h2c03ec2b4d87d4e6", nullptr, 0, "Gear page chosen category nob", {}, {}, "gear_nob"},
{kUiOwn, {"tex1_72x72_c0ae4aed7dafb1c3_14"}, "f/msgWindow.tpl", "ui/menu/MainMenu_Item.bfres.zst", "#h42df199b07c48354", nullptr, 0, "Gear page lock", {}, {}, "gear_lock"},
{kUiOwn, {"tex1_72x72_c0ae4aed7dafb1c3_14"}, "f/msgWindow.tpl", "ui/menu/MainMenu_Item.bfres.zst", "#h9c7fed91a880d105", nullptr, 0, "Gear page Items foot bar", {}, {}, "gear_key"},
{kUiOwn, {"tex1_72x72_c0ae4aed7dafb1c3_14"}, "f/msgWindow.tpl", "ui/menu/MainMenu_Item.bfres.zst", "#hb6cc0de1bb5ba73e", nullptr, 0, "Gear page Important Things foot bar", {}, {}, "gear_key_key"},
{kUiOwn, {"tex1_72x72_c0ae4aed7dafb1c3_14"}, "f/msgWindow.tpl", "ui/cmn/Btn_Select_Item.bfres.zst", "#h933bce0e6d9d8df8.0", nullptr, 0, "Gear page row", {}, {}, "gear_btn"},
{kUiOwn, {"tex1_72x72_c0ae4aed7dafb1c3_14"}, "f/msgWindow.tpl", "ui/cmn/Btn_Select_Item.bfres.zst", "#h8da55f0170e5757f.0", nullptr, 0, "Gear page chosen row", {}, {}, "gear_btn_on"},
{kUiOwn, {"tex1_72x72_c0ae4aed7dafb1c3_14"}, "f/msgWindow.tpl", "ui/cmn/Btn_Select_Item.bfres.zst", "#h933bce0e6d9d8df8.2", nullptr, 0, "Gear page greyed row", {}, {}, "gear_btn_off"},
{kUiOwn, {"tex1_72x72_c0ae4aed7dafb1c3_14"}, "f/msgWindow.tpl", "ui/cmn/Btn_Select_Item.bfres.zst", "#h8da55f0170e5757f.2", nullptr, 0, "Gear page chosen greyed row", {}, {}, "gear_btn_on_off"},
{kUiOwn, {"tex1_72x72_c0ae4aed7dafb1c3_14"}, "f/msgWindow.tpl", "ui/menu/MainMenu_Item.bfres.zst", "Sheet_Sdw", nullptr, 0, "Start menu panel top shadow", {}, {}, "menu_sdw"},
{kUiOwn, {"tex1_72x72_c0ae4aed7dafb1c3_14"}, "f/msgWindow.tpl", "ui/menu/MainMenu_Badge.bfres.zst", "Sheet_Badge", nullptr, 0, "Badges page sheet", {}, {}, "badge_sheet"},
{kUiOwn, {"tex1_72x72_c0ae4aed7dafb1c3_14"}, "f/msgWindow.tpl", "ui/menu/MainMenu_Badge.bfres.zst", "#h2206e91f5d96e756", nullptr, 0, "Badges page panel", {}, {}, "badge_bg"},
{kUiOwn, {"tex1_72x72_c0ae4aed7dafb1c3_14"}, "f/msgWindow.tpl", "ui/menu/MainMenu_Badge.bfres.zst", "#h3b42b5c627feedc7", nullptr, 0, "Badges page foot bar", {}, {}, "badge_key"},
{kUiOwn, {"tex1_72x72_c0ae4aed7dafb1c3_14"}, "f/msgWindow.tpl", "ui/cmn/Btn_Select_Badge.bfres.zst", "#h42d5c4fb750d5a26.0", nullptr, 0, "Badges page row", {}, {}, "badge_btn"},
{kUiOwn, {"tex1_72x72_c0ae4aed7dafb1c3_14"}, "f/msgWindow.tpl", "ui/cmn/Btn_Select_Badge.bfres.zst", "#h42d5c4fb750d5a26.1", nullptr, 0, "Badges page worn row", {}, {}, "badge_btn_eq"},
{kUiOwn, {"tex1_72x72_c0ae4aed7dafb1c3_14"}, "f/msgWindow.tpl", "ui/cmn/Btn_Select_Badge.bfres.zst", "#h42d5c4fb750d5a26.2", nullptr, 0, "Badges page greyed row", {}, {}, "badge_btn_off"},
{kUiOwn, {"tex1_72x72_c0ae4aed7dafb1c3_14"}, "f/msgWindow.tpl", "ui/cmn/Btn_Select_Badge.bfres.zst", "#h126857bca6a86f85.0", nullptr, 0, "Badges page chosen row", {}, {}, "badge_btn_on"},
{kUiOwn, {"tex1_72x72_c0ae4aed7dafb1c3_14"}, "f/msgWindow.tpl", "ui/cmn/Btn_Select_Badge.bfres.zst", "#h126857bca6a86f85.1", nullptr, 0, "Badges page chosen worn row", {}, {}, "badge_btn_on_eq"},
{kUiOwn, {"tex1_72x72_c0ae4aed7dafb1c3_14"}, "f/msgWindow.tpl", "ui/cmn/Btn_Select_Badge.bfres.zst", "#h126857bca6a86f85.2", nullptr, 0, "Badges page chosen greyed row", {}, {}, "badge_btn_on_off"},
{kUiOwn, {"tex1_72x72_c0ae4aed7dafb1c3_14"}, "f/msgWindow.tpl", "ui/menu/Badge_BP_On.bfres.zst", "#h077f6e67303bfd99", nullptr, 0, "Badges page BP pip lit", {}, {}, "badge_bp_on"},
{kUiOwn, {"tex1_72x72_c0ae4aed7dafb1c3_14"}, "f/msgWindow.tpl", "ui/menu/#h94c8344ab0341df5.bfres.zst", "#hf9a18856f60744d5", nullptr, 0, "Badges page BP pip spent", {}, {}, "badge_bp_off"},
// ---- explain / Paper Cut pages (writer: the Start menu's explain window and Paper Cut's own pages;
// port/src/aurora/remake_explain_aurora.c draws them where the remake's explain window says) ----
// The Start menu's help box as the remake's explain window: its window, its scroll bar's rail, knob and shadow
{kUiOwn, {"tex1_72x72_c0ae4aed7dafb1c3_14"}, "f/msgWindow.tpl", "ui/cmn/#hbfad772696dce93b.bfres.zst", "#he9c9c71bab2ed531", nullptr, 0, "Start menu explain window", {}, {}, "exp_wdw"},
{kUiOwn, {"tex1_72x72_c0ae4aed7dafb1c3_14"}, "f/msgWindow.tpl", "ui/cmn/#hbfad772696dce93b.bfres.zst", "#ha18e007f12bd3d2d", nullptr, 0, "Start menu explain scroll rail", {}, {}, "exp_scroll"},
{kUiOwn, {"tex1_72x72_c0ae4aed7dafb1c3_14"}, "f/msgWindow.tpl", "ui/cmn/#hbfad772696dce93b.bfres.zst", "Nob", nullptr, 0, "Start menu explain scroll knob", {}, {}, "exp_nob"},
{kUiOwn, {"tex1_72x72_c0ae4aed7dafb1c3_14"}, "f/msgWindow.tpl", "ui/cmn/#hbfad772696dce93b.bfres.zst", "#hb743431f828bb082", nullptr, 0, "Start menu explain scroll shadow", {}, {}, "exp_scroll_sdw"},
// The Journal's page (MainMenu_Log's sheet) in the game's page's place, under the front page and the pages the
// remake draws (remake_shop_aurora.c portRemakeLogSheetDisp)
{kUiOwn, {"tex1_72x72_c0ae4aed7dafb1c3_14"}, "f/msgWindow.tpl", "ui/menu/MainMenu_Log.bfres.zst", "#ha2a64aec08d16da1", nullptr, 0, "Journal page sheet", {}, {}, "log_sheet"},
// ---- end of explain / Paper Cut pages
// ---- name entry (2D writer: the name entry in the remake's keyboard; port/src/aurora/remake_nameent_aurora.c
// draws them where the remake's keyboard window, its keys and its buttons say) ----
// The sheet, the keyboard's ground, the End question's screen (its dark half over its clear half), the name's field
// and its glow, the title plate, the letter's arrow
{kUiOwn, {"tex1_72x72_c0ae4aed7dafb1c3_14"}, "f/msgWindow.tpl", "ui/cmn/#h204a79e8a1363e99.bfres.zst", "#h129c3966a84ed9e4", nullptr, 0, "name entry sheet", {}, {}, "kb_sheet"},
{kUiOwn, {"tex1_72x72_c0ae4aed7dafb1c3_14"}, "f/msgWindow.tpl", "ui/cmn/#h204a79e8a1363e99.bfres.zst", "#h4bceb71e0bbd6b3a", nullptr, 0, "name entry keyboard ground", {}, {}, "kb_bg"},
{kUiOwn, {"tex1_72x72_c0ae4aed7dafb1c3_14"}, "f/msgWindow.tpl", "ui/cmn/#h204a79e8a1363e99.bfres.zst", "#hff8968679049daf5", nullptr, 0, "name entry question screen", {}, {}, "kb_screen"},
{kUiOwn, {"tex1_72x72_c0ae4aed7dafb1c3_14"}, "f/msgWindow.tpl", "ui/cmn/#h204a79e8a1363e99.bfres.zst", "#h2ab662e6ea8fff19", nullptr, 0, "name entry name field", {}, {}, "kb_input"},
{kUiOwn, {"tex1_72x72_c0ae4aed7dafb1c3_14"}, "f/msgWindow.tpl", "ui/cmn/#h204a79e8a1363e99.bfres.zst", "#hfd19a1025ba267ef", nullptr, 0, "name entry name field glow", {}, {}, "kb_input_glow"},
{kUiOwn, {"tex1_72x72_c0ae4aed7dafb1c3_14"}, "f/msgWindow.tpl", "ui/cmn/#h204a79e8a1363e99.bfres.zst", "#h3586d5bc4ffedc49", nullptr, 0, "name entry title plate", {}, {}, "kb_title"},
{kUiOwn, {"tex1_72x72_c0ae4aed7dafb1c3_14"}, "f/msgWindow.tpl", "ui/cmn/#h204a79e8a1363e99.bfres.zst", "#h2ea6999629b58c94", nullptr, 0, "name entry letter arrow", {}, {}, "kb_cursor"},
// A key (its face, its chosen light, its press flash) and a button (plain and
// chosen faces one over the other, its light, its press)
{kUiOwn, {"tex1_72x72_c0ae4aed7dafb1c3_14"}, "f/msgWindow.tpl", "ui/cmn/#hbeec19afe89cb715.bfres.zst", "#he74b1be62833d5b8.1", nullptr, 0, "name entry key", {}, {}, "kb_key"},
{kUiOwn, {"tex1_72x72_c0ae4aed7dafb1c3_14"}, "f/msgWindow.tpl", "ui/cmn/#hbeec19afe89cb715.bfres.zst", "#h1bb555ba47a21927", nullptr, 0, "name entry chosen key light", {}, {}, "kb_key_light"},
{kUiOwn, {"tex1_72x72_c0ae4aed7dafb1c3_14"}, "f/msgWindow.tpl", "ui/cmn/#hbeec19afe89cb715.bfres.zst", "#he74b1be62833d5b8.3", nullptr, 0, "name entry pressed key", {}, {}, "kb_key_push"},
{kUiOwn, {"tex1_72x72_c0ae4aed7dafb1c3_14"}, "f/msgWindow.tpl", "ui/cmn/#hf499c1ed06ed243f.bfres.zst", "#hf499c1ed06ed243f", nullptr, 0, "name entry button", {}, {}, "kb_btn"},
{kUiOwn, {"tex1_72x72_c0ae4aed7dafb1c3_14"}, "f/msgWindow.tpl", "ui/cmn/#hf499c1ed06ed243f.bfres.zst", "#h67ab12d71c96fa74", nullptr, 0, "name entry button light", {}, {}, "kb_btn_light"},
{kUiOwn, {"tex1_72x72_c0ae4aed7dafb1c3_14"}, "f/msgWindow.tpl", "ui/cmn/#hf499c1ed06ed243f.bfres.zst", "#h02e2d8d315a48dc4", nullptr, 0, "name entry button press", {}, {}, "kb_btn_push"},
// ---- end of name entry
// ---- title / file select (writer: the file select's prompt window, the save files' faces and medal, the copy's
// arrows; port/src/aurora/remake_fileselect_aurora.c draws them where the file select's layouts say) ----
{kUiOwn, {"tex1_72x72_c0ae4aed7dafb1c3_14"}, "f/msgWindow.tpl", "ui/demo/#h639b4b4f4e2e7b4b.bfres.zst", "SlotSelect_Wdw", nullptr, 0, "file select prompt window", {}, {}, "fs_wdw"},
{kUiOwn, {"tex1_72x72_c0ae4aed7dafb1c3_14"}, "f/msgWindow.tpl", "ui/demo/#h639b4b4f4e2e7b4b.bfres.zst", "SlotSelect_Wdw_Cord", nullptr, 0, "file select prompt window cord", {}, {}, "fs_cord"},
{kUiOwn, {"tex1_72x72_c0ae4aed7dafb1c3_14"}, "f/msgWindow.tpl", "ui/demo/SaveSlot.bfres.zst", "Icon_Clear", nullptr, 0, "file select cleared medal", {}, {}, "fs_clear"},
{kUiOwn, {"tex1_72x72_c0ae4aed7dafb1c3_14"}, "f/msgWindow.tpl", "ui/demo/SaveSlot.bfres.zst", "Icon_MAR.01", nullptr, 0, "file select face: Mario", {}, {}, "fs_mar1"},
{kUiOwn, {"tex1_72x72_c0ae4aed7dafb1c3_14"}, "f/msgWindow.tpl", "ui/demo/SaveSlot.bfres.zst", "Icon_MAR.02", nullptr, 0, "file select face: Mario with the L Emblem", {}, {}, "fs_mar2"},
{kUiOwn, {"tex1_72x72_c0ae4aed7dafb1c3_14"}, "f/msgWindow.tpl", "ui/demo/SaveSlot.bfres.zst", "Icon_MAR.03", nullptr, 0, "file select face: Mario with the W Emblem", {}, {}, "fs_mar3"},
{kUiOwn, {"tex1_72x72_c0ae4aed7dafb1c3_14"}, "f/msgWindow.tpl", "ui/demo/SaveSlot.bfres.zst", "Icon_MAR.04", nullptr, 0, "file select face: Mario with both emblems", {}, {}, "fs_mar4"},
{kUiOwn, {"tex1_72x72_c0ae4aed7dafb1c3_14"}, "f/msgWindow.tpl", "ui/demo/SaveSlot.bfres.zst", "#h58e87822ffe14dec.01", nullptr, 0, "file select face: Goombella", {}, {}, "fs_chara1"},
{kUiOwn, {"tex1_72x72_c0ae4aed7dafb1c3_14"}, "f/msgWindow.tpl", "ui/demo/SaveSlot.bfres.zst", "#h58e87822ffe14dec.02", nullptr, 0, "file select face: Koops", {}, {}, "fs_chara2"},
{kUiOwn, {"tex1_72x72_c0ae4aed7dafb1c3_14"}, "f/msgWindow.tpl", "ui/demo/SaveSlot.bfres.zst", "#h58e87822ffe14dec.03", nullptr, 0, "file select face: Bobbery", {}, {}, "fs_chara3"},
{kUiOwn, {"tex1_72x72_c0ae4aed7dafb1c3_14"}, "f/msgWindow.tpl", "ui/demo/SaveSlot.bfres.zst", "#h58e87822ffe14dec.04", nullptr, 0, "file select face: Yoshi (green)", {}, {}, "fs_chara4"},
{kUiOwn, {"tex1_72x72_c0ae4aed7dafb1c3_14"}, "f/msgWindow.tpl", "ui/demo/SaveSlot.bfres.zst", "#h58e87822ffe14dec.05", nullptr, 0, "file select face: Flurrie", {}, {}, "fs_chara5"},
{kUiOwn, {"tex1_72x72_c0ae4aed7dafb1c3_14"}, "f/msgWindow.tpl", "ui/demo/SaveSlot.bfres.zst", "#h58e87822ffe14dec.06", nullptr, 0, "file select face: Vivian", {}, {}, "fs_chara6"},
{kUiOwn, {"tex1_72x72_c0ae4aed7dafb1c3_14"}, "f/msgWindow.tpl", "ui/demo/SaveSlot.bfres.zst", "#h58e87822ffe14dec.07", nullptr, 0, "file select face: Ms. Mowz", {}, {}, "fs_chara7"},
{kUiOwn, {"tex1_72x72_c0ae4aed7dafb1c3_14"}, "f/msgWindow.tpl", "ui/demo/SaveSlot.bfres.zst", "#h58e87822ffe14dec.08", nullptr, 0, "file select face: Yoshi (red)", {}, {}, "fs_chara8"},
{kUiOwn, {"tex1_72x72_c0ae4aed7dafb1c3_14"}, "f/msgWindow.tpl", "ui/demo/SaveSlot.bfres.zst", "#h58e87822ffe14dec.09", nullptr, 0, "file select face: Yoshi (blue)", {}, {}, "fs_chara9"},
{kUiOwn, {"tex1_72x72_c0ae4aed7dafb1c3_14"}, "f/msgWindow.tpl", "ui/demo/SaveSlot.bfres.zst", "#h58e87822ffe14dec.10", nullptr, 0, "file select face: Yoshi (orange)", {}, {}, "fs_chara10"},
{kUiOwn, {"tex1_72x72_c0ae4aed7dafb1c3_14"}, "f/msgWindow.tpl", "ui/demo/SaveSlot.bfres.zst", "#h58e87822ffe14dec.11", nullptr, 0, "file select face: Yoshi (pink)", {}, {}, "fs_chara11"},
{kUiOwn, {"tex1_72x72_c0ae4aed7dafb1c3_14"}, "f/msgWindow.tpl", "ui/demo/SaveSlot.bfres.zst", "#h58e87822ffe14dec.12", nullptr, 0, "file select face: Yoshi (black)", {}, {}, "fs_chara12"},
{kUiOwn, {"tex1_72x72_c0ae4aed7dafb1c3_14"}, "f/msgWindow.tpl", "ui/demo/SaveSlot.bfres.zst", "#h58e87822ffe14dec.13", nullptr, 0, "file select face: Yoshi (white)", {}, {}, "fs_chara13"},
{kUiOwn, {"tex1_72x72_c0ae4aed7dafb1c3_14"}, "f/msgWindow.tpl", "ui/demo/SaveSlot.bfres.zst", "Slot1_Arrow_Side", nullptr, 0, "file select copy arrow from file 1, beside", {}, {}, "fs_arrow1_side"},
{kUiOwn, {"tex1_72x72_c0ae4aed7dafb1c3_14"}, "f/msgWindow.tpl", "ui/demo/SaveSlot.bfres.zst", "Slot1_Arrow_UnderTop", nullptr, 0, "file select copy arrow from file 1, above or below", {}, {}, "fs_arrow1_under"},
{kUiOwn, {"tex1_72x72_c0ae4aed7dafb1c3_14"}, "f/msgWindow.tpl", "ui/demo/SaveSlot.bfres.zst", "Slot1_Arrow_Diagonal", nullptr, 0, "file select copy arrow from file 1, across", {}, {}, "fs_arrow1_diag"},
{kUiOwn, {"tex1_72x72_c0ae4aed7dafb1c3_14"}, "f/msgWindow.tpl", "ui/demo/SaveSlot.bfres.zst", "Slot2_Arrow_Side", nullptr, 0, "file select copy arrow from file 2, beside", {}, {}, "fs_arrow2_side"},
{kUiOwn, {"tex1_72x72_c0ae4aed7dafb1c3_14"}, "f/msgWindow.tpl", "ui/demo/SaveSlot.bfres.zst", "Slot2_Arrow_UnderTop", nullptr, 0, "file select copy arrow from file 2, above or below", {}, {}, "fs_arrow2_under"},
{kUiOwn, {"tex1_72x72_c0ae4aed7dafb1c3_14"}, "f/msgWindow.tpl", "ui/demo/SaveSlot.bfres.zst", "Slot2_Arrow_Diagonal", nullptr, 0, "file select copy arrow from file 2, across", {}, {}, "fs_arrow2_diag"},
{kUiOwn, {"tex1_72x72_c0ae4aed7dafb1c3_14"}, "f/msgWindow.tpl", "ui/demo/SaveSlot.bfres.zst", "Slot3_Arrow_Side", nullptr, 0, "file select copy arrow from file 3, beside", {}, {}, "fs_arrow3_side"},
{kUiOwn, {"tex1_72x72_c0ae4aed7dafb1c3_14"}, "f/msgWindow.tpl", "ui/demo/SaveSlot.bfres.zst", "Slot3_Arrow_UnderTop", nullptr, 0, "file select copy arrow from file 3, above or below", {}, {}, "fs_arrow3_under"},
{kUiOwn, {"tex1_72x72_c0ae4aed7dafb1c3_14"}, "f/msgWindow.tpl", "ui/demo/SaveSlot.bfres.zst", "Slot3_Arrow_Diagonal", nullptr, 0, "file select copy arrow from file 3, across", {}, {}, "fs_arrow3_diag"},
{kUiOwn, {"tex1_72x72_c0ae4aed7dafb1c3_14"}, "f/msgWindow.tpl", "ui/demo/SaveSlot.bfres.zst", "Slot4_Arrow_Side", nullptr, 0, "file select copy arrow from file 4, beside", {}, {}, "fs_arrow4_side"},
{kUiOwn, {"tex1_72x72_c0ae4aed7dafb1c3_14"}, "f/msgWindow.tpl", "ui/demo/SaveSlot.bfres.zst", "Slot4_Arrow_UnderTop", nullptr, 0, "file select copy arrow from file 4, above or below", {}, {}, "fs_arrow4_under"},
{kUiOwn, {"tex1_72x72_c0ae4aed7dafb1c3_14"}, "f/msgWindow.tpl", "ui/demo/SaveSlot.bfres.zst", "Slot4_Arrow_Diagonal", nullptr, 0, "file select copy arrow from file 4, across", {}, {}, "fs_arrow4_diag"},
// The title's logo whole, in each of the game's languages (seq_title.c draws it where the remake's logo layout puts it, at its
// motion: remake_fileselect_aurora.c)
{kUiOwn, {"tex1_72x72_c0ae4aed7dafb1c3_14"}, "f/msgWindow.tpl", "ui/demo/#hdbf7db944c2ea8c5.bfres.zst", "TitleLogo_Global", nullptr, 0, "title logo, whole", {}, {}, "title_logo"},
{kUiOwn, {"tex1_72x72_c0ae4aed7dafb1c3_14"}, "f/msgWindow.tpl", "ui/demo/#hdbf7db944c2ea8c5.bfres.zst", "TitleLogo_fr", nullptr, 0, "title logo, whole (French)", {}, {}, "title_logo_fr"},
{kUiOwn, {"tex1_72x72_c0ae4aed7dafb1c3_14"}, "f/msgWindow.tpl", "ui/demo/#hdbf7db944c2ea8c5.bfres.zst", "TitleLogo_EUde", nullptr, 0, "title logo, whole (German)", {}, {}, "title_logo_de"},
{kUiOwn, {"tex1_72x72_c0ae4aed7dafb1c3_14"}, "f/msgWindow.tpl", "ui/demo/#hdbf7db944c2ea8c5.bfres.zst", "TitleLogo_EUit", nullptr, 0, "title logo, whole (Italian)", {}, {}, "title_logo_it"},
{kUiOwn, {"tex1_72x72_c0ae4aed7dafb1c3_14"}, "f/msgWindow.tpl", "ui/demo/#hdbf7db944c2ea8c5.bfres.zst", "TitleLogo_es", nullptr, 0, "title logo, whole (Spanish)", {}, {}, "title_logo_es"},
{kUiOwn, {"tex1_72x72_c0ae4aed7dafb1c3_14"}, "f/msgWindow.tpl", "ui/demo/#hdbf7db944c2ea8c5.bfres.zst", "TitleLogo", nullptr, 0, "title logo, whole (Japanese)", {}, {}, "title_logo_ja"},
// The hand cursors as the remake's finger: the hand of the Start menu, the file select, the name
// entry and the help boxes (w/us/win.tpl 0, name.tpl 0: the same picture), fitted whole; and the lists' cursor (icon.tpl
// 533-542, ICON_1F0's frames: the game turns its hand and pokes it up), every frame the finger on the resting
// hand's place (the game draws it mirrored, so the finger is turned): the remake's finger does not turn
{kUiContain, {"tex1_32x32_aeae698ba56187f6_14"}, "w/us/win.tpl", "ui/cmn/#hdef4d70a4b72ea08.bfres.zst", "#hdef4d70a4b72ea08", nullptr, 0, "hand cursor", {}, {}},
{kUiCell, {"tex1_40x40_7eb411d82ce837b3_14"}, "icon.tpl", "ui/cmn/#hdef4d70a4b72ea08.bfres.zst", "#hdef4d70a4b72ea08", nullptr, -1, "lists' hand cursor", {2, 9, 38, 39}, {}},
{kUiCell, {"tex1_40x40_69a6fd8030424028_14"}, "icon.tpl", "ui/cmn/#hdef4d70a4b72ea08.bfres.zst", "#hdef4d70a4b72ea08", nullptr, -1, "lists' hand cursor", {2, 9, 38, 39}, {}},
{kUiCell, {"tex1_40x40_d7ab34c66952b854_14"}, "icon.tpl", "ui/cmn/#hdef4d70a4b72ea08.bfres.zst", "#hdef4d70a4b72ea08", nullptr, -1, "lists' hand cursor", {2, 9, 38, 39}, {}},
{kUiCell, {"tex1_40x40_3d99c9d0c9d4af37_14"}, "icon.tpl", "ui/cmn/#hdef4d70a4b72ea08.bfres.zst", "#hdef4d70a4b72ea08", nullptr, -1, "lists' hand cursor", {2, 9, 38, 39}, {}},
{kUiCell, {"tex1_40x40_fca8817b96b06e45_14"}, "icon.tpl", "ui/cmn/#hdef4d70a4b72ea08.bfres.zst", "#hdef4d70a4b72ea08", nullptr, -1, "lists' hand cursor", {2, 9, 38, 39}, {}},
{kUiCell, {"tex1_40x40_4a6aca8fc43301e5_14"}, "icon.tpl", "ui/cmn/#hdef4d70a4b72ea08.bfres.zst", "#hdef4d70a4b72ea08", nullptr, -1, "lists' hand cursor", {2, 9, 38, 39}, {}},
// The spinning Star Point (icon.tpl 418-421, ICON_18C's four frames: battle's stocked Star Points at the lower right,
// the Star Points window at a battle's end): the remake's own four turns of it (ui/battle/Sp: StarPoint.1-4),
// each on the game's frame of the same turn: front, turning, edge on, back
{kUiContain, {"tex1_40x40_d76c1fa07df59577_14"}, "icon.tpl", "ui/battle/Sp.bfres.zst", "StarPoint.1", nullptr, 0, "spinning Star Point, front", {}, {}},
{kUiContain, {"tex1_40x40_2305b4465aa506bb_14"}, "icon.tpl", "ui/battle/Sp.bfres.zst", "StarPoint.2", nullptr, 0, "spinning Star Point, turning", {}, {}},
{kUiContain, {"tex1_40x40_6633fea76b1b86e5_14"}, "icon.tpl", "ui/battle/Sp.bfres.zst", "StarPoint.3", nullptr, 0, "spinning Star Point, edge on", {}, {}},
{kUiContain, {"tex1_40x40_dab663964ed0d4ef_14"}, "icon.tpl", "ui/battle/Sp.bfres.zst", "StarPoint.4", nullptr, 0, "spinning Star Point, back", {}, {}},
// The battle's target hand (icon.tpl 523-532, ICON_1EF's frames: it points down at the chosen target, pokes sideways
// and back): the remake's down-pointing finger, every frame on the resting hand's
// place; the remake's finger does not turn (the game flips it upside down itself for a target on the ceiling)
{kUiCell, {"tex1_40x40_728a9b7c342b21c6_14"}, "icon.tpl", "ui/cmn/#hdef4d70a4b72ea08.bfres.zst", "#hdef4da0a4b72ef21", nullptr, 0, "battle target hand", {12, 3, 39, 39}, {}},
{kUiCell, {"tex1_40x40_f4ed8a8de9bd42db_14"}, "icon.tpl", "ui/cmn/#hdef4d70a4b72ea08.bfres.zst", "#hdef4da0a4b72ef21", nullptr, 0, "battle target hand", {12, 3, 39, 39}, {}},
{kUiCell, {"tex1_40x40_45294a646782a6ba_14"}, "icon.tpl", "ui/cmn/#hdef4d70a4b72ea08.bfres.zst", "#hdef4da0a4b72ef21", nullptr, 0, "battle target hand", {12, 3, 39, 39}, {}},
{kUiCell, {"tex1_40x40_2d331ff46b6d6066_14"}, "icon.tpl", "ui/cmn/#hdef4d70a4b72ea08.bfres.zst", "#hdef4da0a4b72ef21", nullptr, 0, "battle target hand", {12, 3, 39, 39}, {}},
{kUiCell, {"tex1_40x40_2b12c593e0c121c5_14"}, "icon.tpl", "ui/cmn/#hdef4d70a4b72ea08.bfres.zst", "#hdef4da0a4b72ef21", nullptr, 0, "battle target hand", {12, 3, 39, 39}, {}},
{kUiCell, {"tex1_40x40_8784a56650090a33_14"}, "icon.tpl", "ui/cmn/#hdef4d70a4b72ea08.bfres.zst", "#hdef4da0a4b72ef21", nullptr, 0, "battle target hand", {12, 3, 39, 39}, {}},
{kUiCell, {"tex1_40x40_8e2eb23f895a3d87_14"}, "icon.tpl", "ui/cmn/#hdef4d70a4b72ea08.bfres.zst", "#hdef4da0a4b72ef21", nullptr, 0, "battle target hand", {12, 3, 39, 39}, {}},
// The spinning coin (icon.tpl 414-417, ICON_18B's four frames: dropped coins' pictures, the coin balloons, item
// lists' coin): the remake's own four turns of it (ui/event: its four coin frames), each
// onto the game's frame of the same turn at that frame's own outline (front, turning, edge on, back)
{kUiCell, {"tex1_40x40_d5c6e198e985b7ab_14"}, "icon.tpl", "ui/event/#hb15bb23a277eaab4.bfres.zst", "#heb8f7ce5e5bfe808.1", nullptr, 0, "spinning coin, front", {3, 1, 37, 39}, {}},
{kUiCell, {"tex1_40x40_4fb1225f6f92d5cd_14"}, "icon.tpl", "ui/event/#hb15bb23a277eaab4.bfres.zst", "#heb8f7ce5e5bfe808.2", nullptr, 0, "spinning coin, turning", {10, 1, 36, 39}, {}},
{kUiCell, {"tex1_40x40_69a4c37f77ed61bf_14"}, "icon.tpl", "ui/event/#hb15bb23a277eaab4.bfres.zst", "#heb8f7ce5e5bfe808.3", nullptr, 0, "spinning coin, edge on", {16, 1, 24, 39}, {}},
{kUiCell, {"tex1_40x40_4d25cc6fe7fc4479_14"}, "icon.tpl", "ui/event/#hb15bb23a277eaab4.bfres.zst", "#heb8f7ce5e5bfe808.4", nullptr, 0, "spinning coin, back", {4, 1, 30, 39}, {}},
#include "remake_ui_table_w3b.inc"
#include "remake_ui_table_p1.inc"
// ---- end of title / file select
// The partner wheel in the remake's partner ring (port/src/aurora/remake_partywheel_aurora.c): its ring, faces,
// smiling faces and glow
{kUiOwn, {"tex1_72x72_c0ae4aed7dafb1c3_14"}, "f/msgWindow.tpl", "ui/cmn/#he9169a606135390e.bfres.zst", "Ring", nullptr, 0, "partner wheel ring", {}, {}, "pw_ring"},
{kUiOwn, {"tex1_72x72_c0ae4aed7dafb1c3_14"}, "f/msgWindow.tpl", "ui/cmn/#haca2b18a983cd582.bfres.zst", "#h071dc899521a4814", nullptr, 0, "partner wheel glow", {}, {}, "pw_glow"},
{kUiOwn, {"tex1_72x72_c0ae4aed7dafb1c3_14"}, "f/msgWindow.tpl", "ui/cmn/#haca2b18a983cd582.bfres.zst", "#h58e87822ffe14dec.01", nullptr, 0, "partner wheel face: Goombella", {}, {}, "pw_chara1"},
{kUiOwn, {"tex1_72x72_c0ae4aed7dafb1c3_14"}, "f/msgWindow.tpl", "ui/cmn/#haca2b18a983cd582.bfres.zst", "#h58e87822ffe14dec.02", nullptr, 0, "partner wheel face: Koops", {}, {}, "pw_chara2"},
{kUiOwn, {"tex1_72x72_c0ae4aed7dafb1c3_14"}, "f/msgWindow.tpl", "ui/cmn/#haca2b18a983cd582.bfres.zst", "#h58e87822ffe14dec.03", nullptr, 0, "partner wheel face: Bobbery", {}, {}, "pw_chara3"},
{kUiOwn, {"tex1_72x72_c0ae4aed7dafb1c3_14"}, "f/msgWindow.tpl", "ui/cmn/#haca2b18a983cd582.bfres.zst", "#h58e87822ffe14dec.04", nullptr, 0, "partner wheel face: Yoshi (green)", {}, {}, "pw_chara4"},
{kUiOwn, {"tex1_72x72_c0ae4aed7dafb1c3_14"}, "f/msgWindow.tpl", "ui/cmn/#haca2b18a983cd582.bfres.zst", "#h58e87822ffe14dec.05", nullptr, 0, "partner wheel face: Flurrie", {}, {}, "pw_chara5"},
{kUiOwn, {"tex1_72x72_c0ae4aed7dafb1c3_14"}, "f/msgWindow.tpl", "ui/cmn/#haca2b18a983cd582.bfres.zst", "#h58e87822ffe14dec.06", nullptr, 0, "partner wheel face: Vivian", {}, {}, "pw_chara6"},
{kUiOwn, {"tex1_72x72_c0ae4aed7dafb1c3_14"}, "f/msgWindow.tpl", "ui/cmn/#haca2b18a983cd582.bfres.zst", "#h58e87822ffe14dec.07", nullptr, 0, "partner wheel face: Ms. Mowz", {}, {}, "pw_chara7"},
{kUiOwn, {"tex1_72x72_c0ae4aed7dafb1c3_14"}, "f/msgWindow.tpl", "ui/cmn/#haca2b18a983cd582.bfres.zst", "#h58e87822ffe14dec.08", nullptr, 0, "partner wheel face: Yoshi (red)", {}, {}, "pw_chara8"},
{kUiOwn, {"tex1_72x72_c0ae4aed7dafb1c3_14"}, "f/msgWindow.tpl", "ui/cmn/#haca2b18a983cd582.bfres.zst", "#h58e87822ffe14dec.09", nullptr, 0, "partner wheel face: Yoshi (blue)", {}, {}, "pw_chara9"},
{kUiOwn, {"tex1_72x72_c0ae4aed7dafb1c3_14"}, "f/msgWindow.tpl", "ui/cmn/#haca2b18a983cd582.bfres.zst", "#h58e87822ffe14dec.10", nullptr, 0, "partner wheel face: Yoshi (orange)", {}, {}, "pw_chara10"},
{kUiOwn, {"tex1_72x72_c0ae4aed7dafb1c3_14"}, "f/msgWindow.tpl", "ui/cmn/#haca2b18a983cd582.bfres.zst", "#h58e87822ffe14dec.11", nullptr, 0, "partner wheel face: Yoshi (pink)", {}, {}, "pw_chara11"},
{kUiOwn, {"tex1_72x72_c0ae4aed7dafb1c3_14"}, "f/msgWindow.tpl", "ui/cmn/#haca2b18a983cd582.bfres.zst", "#h58e87822ffe14dec.12", nullptr, 0, "partner wheel face: Yoshi (black)", {}, {}, "pw_chara12"},
{kUiOwn, {"tex1_72x72_c0ae4aed7dafb1c3_14"}, "f/msgWindow.tpl", "ui/cmn/#haca2b18a983cd582.bfres.zst", "#h58e87822ffe14dec.13", nullptr, 0, "partner wheel face: Yoshi (white)", {}, {}, "pw_chara13"},
{kUiOwn, {"tex1_72x72_c0ae4aed7dafb1c3_14"}, "f/msgWindow.tpl", "ui/cmn/#haca2b18a983cd582.bfres.zst", "#h9ebf88043ce150a0.01", nullptr, 0, "partner wheel face pointed at: Goombella", {}, {}, "pw_smile1"},
{kUiOwn, {"tex1_72x72_c0ae4aed7dafb1c3_14"}, "f/msgWindow.tpl", "ui/cmn/#haca2b18a983cd582.bfres.zst", "#h9ebf88043ce150a0.02", nullptr, 0, "partner wheel face pointed at: Koops", {}, {}, "pw_smile2"},
{kUiOwn, {"tex1_72x72_c0ae4aed7dafb1c3_14"}, "f/msgWindow.tpl", "ui/cmn/#haca2b18a983cd582.bfres.zst", "#h9ebf88043ce150a0.03", nullptr, 0, "partner wheel face pointed at: Bobbery", {}, {}, "pw_smile3"},
{kUiOwn, {"tex1_72x72_c0ae4aed7dafb1c3_14"}, "f/msgWindow.tpl", "ui/cmn/#haca2b18a983cd582.bfres.zst", "#h9ebf88043ce150a0.04", nullptr, 0, "partner wheel face pointed at: Yoshi (green)", {}, {}, "pw_smile4"},
{kUiOwn, {"tex1_72x72_c0ae4aed7dafb1c3_14"}, "f/msgWindow.tpl", "ui/cmn/#haca2b18a983cd582.bfres.zst", "#h9ebf88043ce150a0.05", nullptr, 0, "partner wheel face pointed at: Flurrie", {}, {}, "pw_smile5"},
{kUiOwn, {"tex1_72x72_c0ae4aed7dafb1c3_14"}, "f/msgWindow.tpl", "ui/cmn/#haca2b18a983cd582.bfres.zst", "#h9ebf88043ce150a0.06", nullptr, 0, "partner wheel face pointed at: Vivian", {}, {}, "pw_smile6"},
{kUiOwn, {"tex1_72x72_c0ae4aed7dafb1c3_14"}, "f/msgWindow.tpl", "ui/cmn/#haca2b18a983cd582.bfres.zst", "#h9ebf88043ce150a0.07", nullptr, 0, "partner wheel face pointed at: Ms. Mowz", {}, {}, "pw_smile7"},
{kUiOwn, {"tex1_72x72_c0ae4aed7dafb1c3_14"}, "f/msgWindow.tpl", "ui/cmn/#haca2b18a983cd582.bfres.zst", "#h9ebf88043ce150a0.08", nullptr, 0, "partner wheel face pointed at: Yoshi (red)", {}, {}, "pw_smile8"},
{kUiOwn, {"tex1_72x72_c0ae4aed7dafb1c3_14"}, "f/msgWindow.tpl", "ui/cmn/#haca2b18a983cd582.bfres.zst", "#h9ebf88043ce150a0.09", nullptr, 0, "partner wheel face pointed at: Yoshi (blue)", {}, {}, "pw_smile9"},
{kUiOwn, {"tex1_72x72_c0ae4aed7dafb1c3_14"}, "f/msgWindow.tpl", "ui/cmn/#haca2b18a983cd582.bfres.zst", "#h9ebf88043ce150a0.10", nullptr, 0, "partner wheel face pointed at: Yoshi (orange)", {}, {}, "pw_smile10"},
{kUiOwn, {"tex1_72x72_c0ae4aed7dafb1c3_14"}, "f/msgWindow.tpl", "ui/cmn/#haca2b18a983cd582.bfres.zst", "#h9ebf88043ce150a0.11", nullptr, 0, "partner wheel face pointed at: Yoshi (pink)", {}, {}, "pw_smile11"},
{kUiOwn, {"tex1_72x72_c0ae4aed7dafb1c3_14"}, "f/msgWindow.tpl", "ui/cmn/#haca2b18a983cd582.bfres.zst", "#h9ebf88043ce150a0.12", nullptr, 0, "partner wheel face pointed at: Yoshi (black)", {}, {}, "pw_smile12"},
{kUiOwn, {"tex1_72x72_c0ae4aed7dafb1c3_14"}, "f/msgWindow.tpl", "ui/cmn/#haca2b18a983cd582.bfres.zst", "#h9ebf88043ce150a0.13", nullptr, 0, "partner wheel face pointed at: Yoshi (white)", {}, {}, "pw_smile13"},
