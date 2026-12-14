// UI table rows of 2D writer's second list (included at the end of remake_ui_table.inc's title / file select block).
// ---- action command light track (port/src/aurora/remake_actrack_aurora.c draws "ac_track" along the game's pieces)
// The bar under the timing lights (icon.tpl 150-152: ICON_08F / 08E / 090, the brown ends and middle the game builds
// it of) as the remake's plain gauge frame (its fifth, at its layout's frame), cut to the
// frame, its channel filled with the gauge's navy as the gauge's own frame row has it
{kUiOwn, {"tex1_192x32_9226d56594e42e18_14"}, "icon.tpl", "ui/battle/#h9659ed60eb6f0f5f.bfres.zst", "#h62d0399e2207fcc4.5", "#h7a023a2cf45e6950", 0, "action command light track", {181, 40, 779, 169}, {}, "ac_track"},
// The timing lights (icon.tpl 154-156: ICON_092-094, the first, second and later lights as they come on) as the
// remake's timing light (tinted by its material) in the game's colours
{kUiContain, {"tex1_24x24_188bacc28887ad38_14"}, "icon.tpl", "ui/battle/#h8bdb5f9ccb2fbe0c.bfres.zst", "#h39322e8d1438a3ae", "~game", 0, "action command light, first (green)", {}, {}},
{kUiContain, {"tex1_24x24_5b2b6b16bd42d8e1_14"}, "icon.tpl", "ui/battle/#h8bdb5f9ccb2fbe0c.bfres.zst", "#h39322e8d1438a3ae", "~game", 0, "action command light, second (yellow)", {}, {}},
{kUiContain, {"tex1_24x24_33bd1b1ae84b89a9_14"}, "icon.tpl", "ui/battle/#h8bdb5f9ccb2fbe0c.bfres.zst", "#h39322e8d1438a3ae", "~game", 0, "action command light, later (orange)", {}, {}},
// ---- end of action command light track
// ---- area name banner (port/src/aurora/remake_telop_aurora.c draws "place_wdw" where the remake's place scroll layout puts it)
// The remake's place scroll whole, under its own name: drawn at the remake's place and size
// with the name on it (the game's banner, e/us/effect.tpl 101, keeps its own stretched row for the game's draw)
{kUiOwn, {"tex1_288x80_c3d86c91de5ed108_14"}, "e/us/effect.tpl", "ui/cmn/#ha2253476d9702b51.bfres.zst", "#h4bc0ee13ed4862ff", nullptr, 0, "area name scroll", {}, {}, "place_wdw"},
// ---- end of area name banner
// ---- Peach's dance button bubbles (aji_17: eff_peach_fukidashi.c; port/src/aurora/remake_peachfuki_aurora.c
// draws them as the remake's dance layout places them): the balloon's ring (Bln_*), the button's disc lit
// (Base_<button>.2) or out (.1, a missed step), and its letter (A/B/X: the shape in its G channel, made white;
// the draw tints it by Mt_<button>'s colour)
{kUiOwn, {"tex1_64x80_1689964fbd65e325_14"}, "icon.tpl", "ui/event/#h3a2af46e01ddb76e.bfres.zst", "#h73d63fd4ce57c7e8", nullptr, 0, "dance bubble ring", {}, {}, "tec_frame"},
{kUiOwn, {"tex1_64x80_1689964fbd65e325_14"}, "icon.tpl", "ui/event/#h3a2af46e01ddb76e.bfres.zst", "#hfb913d2c968ea886.2", nullptr, 0, "dance bubble A disc", {}, {}, "tec_base_a"},
{kUiOwn, {"tex1_64x80_1689964fbd65e325_14"}, "icon.tpl", "ui/event/#h3a2af46e01ddb76e.bfres.zst", "#hfb913d2c968ea886.1", nullptr, 0, "dance bubble A disc, missed", {}, {}, "tec_base_a_off"},
{kUiOwn, {"tex1_64x80_1689964fbd65e325_14"}, "icon.tpl", "ui/event/#h3a2af46e01ddb76e.bfres.zst", "#hcd0afa0154545b66", nullptr, -2, "dance bubble A letter", {}, {}, "tec_a"},
{kUiOwn, {"tex1_64x80_1689964fbd65e325_14"}, "icon.tpl", "ui/event/#h3a2af46e01ddb76e.bfres.zst", "#hfb913c2c968ea6d3.2", nullptr, 0, "dance bubble B disc", {}, {}, "tec_base_b"},
{kUiOwn, {"tex1_64x80_1689964fbd65e325_14"}, "icon.tpl", "ui/event/#h3a2af46e01ddb76e.bfres.zst", "#hfb913c2c968ea6d3.1", nullptr, 0, "dance bubble B disc, missed", {}, {}, "tec_base_b_off"},
{kUiOwn, {"tex1_64x80_1689964fbd65e325_14"}, "icon.tpl", "ui/event/#h3a2af46e01ddb76e.bfres.zst", "#hcd0af901545459b3", nullptr, -2, "dance bubble B letter", {}, {}, "tec_b"},
{kUiOwn, {"tex1_64x80_1689964fbd65e325_14"}, "icon.tpl", "ui/event/#h3a2af46e01ddb76e.bfres.zst", "#hfb91562c968ed301.2", nullptr, 0, "dance bubble X disc", {}, {}, "tec_base_x"},
{kUiOwn, {"tex1_64x80_1689964fbd65e325_14"}, "icon.tpl", "ui/event/#h3a2af46e01ddb76e.bfres.zst", "#hfb91562c968ed301.1", nullptr, 0, "dance bubble X disc, missed", {}, {}, "tec_base_x_off"},
{kUiOwn, {"tex1_64x80_1689964fbd65e325_14"}, "icon.tpl", "ui/event/#h3a2af46e01ddb76e.bfres.zst", "#hcd0b1301545485e1", nullptr, -2, "dance bubble X letter", {}, {}, "tec_x"},
// ---- end of Peach's dance button bubbles
