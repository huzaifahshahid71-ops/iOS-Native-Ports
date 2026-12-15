// Remake menus and windows: pictures each a screen's own switch keeps the game's (remake_ui.cpp registerSet). With
// the switch set (any value but empty or "0"), the set's picture for each key here is not registered, so the game
// draws its own; the rest of the set stays. For the screens the remake set changes by picture alone (no draw code of
// their own to switch off): {switch, the game picture's texture-pack name}.
// the hand cursors (remake_ui_table.inc: win.tpl's hand, the lists' turning hand, icon.tpl 533-542)
{"TTYD_REMAKE_GC_HAND", "tex1_32x32_aeae698ba56187f6_14"},
{"TTYD_REMAKE_GC_HAND", "tex1_40x40_7eb411d82ce837b3_14"},
{"TTYD_REMAKE_GC_HAND", "tex1_40x40_69a6fd8030424028_14"},
{"TTYD_REMAKE_GC_HAND", "tex1_40x40_d7ab34c66952b854_14"},
{"TTYD_REMAKE_GC_HAND", "tex1_40x40_3d99c9d0c9d4af37_14"},
{"TTYD_REMAKE_GC_HAND", "tex1_40x40_fca8817b96b06e45_14"},
{"TTYD_REMAKE_GC_HAND", "tex1_40x40_4a6aca8fc43301e5_14"},
// the spinning Star Point (icon.tpl 418-421)
{"TTYD_REMAKE_GC_STARPOINT", "tex1_40x40_d76c1fa07df59577_14"},
{"TTYD_REMAKE_GC_STARPOINT", "tex1_40x40_2305b4465aa506bb_14"},
{"TTYD_REMAKE_GC_STARPOINT", "tex1_40x40_6633fea76b1b86e5_14"},
{"TTYD_REMAKE_GC_STARPOINT", "tex1_40x40_dab663964ed0d4ef_14"},
// the battle's target hand (icon.tpl 523-532)
{"TTYD_REMAKE_GC_TARGETHAND", "tex1_40x40_728a9b7c342b21c6_14"},
{"TTYD_REMAKE_GC_TARGETHAND", "tex1_40x40_f4ed8a8de9bd42db_14"},
{"TTYD_REMAKE_GC_TARGETHAND", "tex1_40x40_45294a646782a6ba_14"},
{"TTYD_REMAKE_GC_TARGETHAND", "tex1_40x40_2d331ff46b6d6066_14"},
{"TTYD_REMAKE_GC_TARGETHAND", "tex1_40x40_2b12c593e0c121c5_14"},
{"TTYD_REMAKE_GC_TARGETHAND", "tex1_40x40_8784a56650090a33_14"},
{"TTYD_REMAKE_GC_TARGETHAND", "tex1_40x40_8e2eb23f895a3d87_14"},
// the spinning coin (icon.tpl 414-417)
{"TTYD_REMAKE_GC_COIN", "tex1_40x40_d5c6e198e985b7ab_14"},
{"TTYD_REMAKE_GC_COIN", "tex1_40x40_4fb1225f6f92d5cd_14"},
{"TTYD_REMAKE_GC_COIN", "tex1_40x40_69a4c37f77ed61bf_14"},
{"TTYD_REMAKE_GC_COIN", "tex1_40x40_4d25cc6fe7fc4479_14"},
// the action commands' timing lights (icon.tpl 154-156; the track itself is remake_actrack_aurora.c's, same switch)
{"TTYD_REMAKE_GC_ACTRACK", "tex1_24x24_188bacc28887ad38_14"},
{"TTYD_REMAKE_GC_ACTRACK", "tex1_24x24_5b2b6b16bd42d8e1_14"},
{"TTYD_REMAKE_GC_ACTRACK", "tex1_24x24_33bd1b1ae84b89a9_14"},
