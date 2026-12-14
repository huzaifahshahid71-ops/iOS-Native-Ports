// UI table rows of 2D writer (included at the end of remake_ui_table.inc's title / file select block, after w3b's).
// ---- action command plates (port/src/aurora/remake_acplate_aurora.c draws them over the game's bar, the lights in
// their holes: port/include/port/remake_acplate.h)
// The stick held left until the lights fill (ac_stick_keep_left.c: the bar of icon.tpl 150-152, ICON_08F / 08E / 090)
// as the remake's Hammer plates for 3, 4, 6 and 9 lights (its four plates on its frame
// bones: each picture is its bone's box), whole, holes and dim star included
// (the key: the light track piece ac_track stands in for, icon.tpl 150-152, for the disc check only)
{kUiOwn, {"tex1_192x32_9226d56594e42e18_14"}, "icon.tpl", "ui/battle/#h56b4b2827089afb8.bfres.zst", "#hb72be8825e915435.1", nullptr, 0, "action command plate, stick held left, 3 lights", {}, {}, "ac_ham3"},
{kUiOwn, {"tex1_192x32_9226d56594e42e18_14"}, "icon.tpl", "ui/battle/#h56b4b2827089afb8.bfres.zst", "#hb72be8825e915435.2", nullptr, 0, "action command plate, stick held left, 4 lights", {}, {}, "ac_ham4"},
{kUiOwn, {"tex1_192x32_9226d56594e42e18_14"}, "icon.tpl", "ui/battle/#h56b4b2827089afb8.bfres.zst", "#hb72be8825e915435.3", nullptr, 0, "action command plate, stick held left, 6 lights", {}, {}, "ac_ham6"},
{kUiOwn, {"tex1_192x32_9226d56594e42e18_14"}, "icon.tpl", "ui/battle/#h56b4b2827089afb8.bfres.zst", "#hb72be8825e915435.4", nullptr, 0, "action command plate, stick held left, 9 lights", {}, {}, "ac_ham9"},
// The signal timing (ac_signal_timing.c: lights, then signals; the same bar) as the remake's own plates for the three
// moves that use it: Vivian's Shade Fist (3 lights, a button), Flurrie's Dodgy Fog (2 lights, three stick
// directions) and Bobbery's Hold Fast (2 lights, three buttons); each picture its Frame bone's box
{kUiOwn, {"tex1_192x32_9226d56594e42e18_14"}, "icon.tpl", "ui/battle/#h08e05e2074b52f48.bfres.zst", "#hcf431445b302611d", nullptr, 0, "action command plate, signal timing, 3 lights and a button", {}, {}, "ac_vva1"},
{kUiOwn, {"tex1_192x32_9226d56594e42e18_14"}, "icon.tpl", "ui/battle/#h1cac5f1735cae7e2.bfres.zst", "#h6f60f114c7bc22dd", nullptr, 0, "action command plate, signal timing, 2 lights and three stick directions", {}, {}, "ac_clda4"},
{kUiOwn, {"tex1_192x32_9226d56594e42e18_14"}, "icon.tpl", "ui/battle/#hf415be331ddac7cb.bfres.zst", "#hb9263764f6e8c960", nullptr, 0, "action command plate, signal timing, 2 lights and three buttons", {}, {}, "ac_bomb3"},
