/* The Playbill's unlocks (port/include/port/playbill.h): one row each,
 *   {id, name, note, kind, cost, mode, wired, item, coins, lab}
 * id: never renamed (playbill.txt keeps the ids owned). name/note: English, each with its line in
 * port/assets/lang/<code>/playbill.txt. cost: tickets (0: not sold, only earned through portUnlockGrant).
 * mode: PB_* or NULL (the Box Office's own). wired: 1 once its owner offers it (a row with 0 is never shown or
 * sold, so a writer can add the row first and wire it after). item: a gift's item (ItemType) or 0; coins: a
 * gift's coins. lab: the Lab that must be on for it to show (its mode's), or NULL.
 *
 * Fair to the adventure: a gift is only what the game itself hands out (cosmetic badges, a single consumable,
 * a few coins), once per save file; a mode's option changes only that mode; a look only how things look.
 * Prices: a mode's unlocks together cost at most about 60% of what its goals and ranks pay, so playing a mode
 * broadly buys its own things with tickets to spare for others' (MODES_PURPOSE.md, "The economy"). */

/* titles, the Box Office's own (each mode's Superstar title is earned at rank 5: "rank.<mode>", not here) */
{"title.regular", "Rogueport regular", "A title to wear: shown on the Box Office and the results.", PB_UNLOCK_TITLE, 20,
 NULL, 1, 0, 0, NULL},
{"title.critic", "Theatre critic", "A title to wear: shown on the Box Office and the results.", PB_UNLOCK_TITLE, 30,
 NULL, 1, 0, 0, NULL},
{"title.gonzales", "The Great Gonzales", "A title to wear: shown on the Box Office and the results.",
 PB_UNLOCK_TITLE, 40, NULL, 1, 0, 0, NULL},
{"title.troupe", "Head of the troupe", "A title to wear: shown on the Box Office and the results.", PB_UNLOCK_TITLE,
 60, NULL, 1, 0, 0, NULL},
{"title.door", "Keeper of the Door", "A title to wear: shown on the Box Office and the results.", PB_UNLOCK_TITLE, 100,
 NULL, 1, 0, 0, NULL},

/* gifts: bought once, then claimed once by each save file at the Box Office */
{"gift.fx_b", "Attack FX B", "A badge: your attacks sound different. Once for each save file.", PB_UNLOCK_GIFT, 15,
 NULL, 1, ITEM_ATTACK_FX_B, 0, NULL},
{"gift.fx_g", "Attack FX G", "A badge: your attacks sound different. Once for each save file.", PB_UNLOCK_GIFT, 15,
 NULL, 1, ITEM_ATTACK_FX_G, 0, NULL},
{"gift.fx_y", "Attack FX Y", "A badge: your attacks sound different. Once for each save file.", PB_UNLOCK_GIFT, 15,
 NULL, 1, ITEM_ATTACK_FX_Y, 0, NULL},
{"gift.fx_p", "Attack FX P", "A badge: your attacks sound different. Once for each save file.", PB_UNLOCK_GIFT, 15,
 NULL, 1, ITEM_ATTACK_FX_P, 0, NULL},
{"gift.tutor", "Timing Tutor", "A badge that shows when to press in action commands. Once for each save file.",
 PB_UNLOCK_GIFT, 20, NULL, 1, ITEM_TIMING_TUTOR, 0, NULL},
{"gift.life", "Life Shroom", "One Life Shroom in the bag. Once for each save file.", PB_UNLOCK_GIFT, 25, NULL, 1,
 ITEM_LIFE_SHROOM, 0, NULL},
{"gift.coins", "A purse of 50 coins", "50 coins for the pouch. Once for each save file.", PB_UNLOCK_GIFT, 20, NULL, 1,
 0, 50, NULL},

/* the modes' and the Wardrobe's (wired by their owners; 0 until then) */
{"look.glitz_theme", "Glitz Pit theme", "The Wardrobe's crimson and gold menus. Earned by winning the career's belt.",
 PB_UNLOCK_LOOK, 0, PB_CAREER, 1, 0, 0, "glitz_career"},
{"look.tower_gilt", "Gilded flats", "The Paper Tower's scenery flats in gold and crimson. Earned by climbing the whole tower.",
 PB_UNLOCK_LOOK, 0, PB_TOWER, 1, 0, 0, "paper_tower2"},
{"look.community", "Weekend colours", "The Wardrobe's Weekend theme. Earned by helping the weekend goal.",
 PB_UNLOCK_LOOK, 0, NULL, 1, 0, 0, "weekend_goal"},

/* the roguelike's (rogue_meta_aurora.c: the run's starts and rules, bought here or on its own unlocks page; a
   profile's medals and unlocks became the Playbill's once) */
{"rogue.coin_purse", "A coin purse", "Each run starts with 20 coins for the shops.", PB_UNLOCK_OPTION, 5, PB_ROGUE, 1,
 0, 0, "rogue"},
{"rogue.start_badge", "A badge to start", "Each run starts with a 1 BP badge, worn.", PB_UNLOCK_OPTION, 8, PB_ROGUE, 1,
 0, 0, "rogue"},
{"rogue.start_badge2", "A second badge to start", "Each run starts with another 1 BP badge, worn.", PB_UNLOCK_OPTION,
 18, PB_ROGUE, 1, 0, 0, "rogue"},
{"rogue.start_partner", "A partner to start", "Each run starts with a partner beside Mario.", PB_UNLOCK_OPTION, 13,
 PB_ROGUE, 1, 0, 0, "rogue"},
{"rogue.revive", "A revive",
 "Once a run, a battle lost is fought again with HP and FP full instead of ending the run.", PB_UNLOCK_OPTION, 15,
 PB_ROGUE, 1, 0, 0, "rogue"},
{"rogue.revive2", "A second revive", "A second revive in each run.", PB_UNLOCK_OPTION, 30, PB_ROGUE, 1, 0, 0, "rogue"},
{"rogue.fourth_choice", "A fourth choice", "Every pick offers four rewards instead of three.", PB_UNLOCK_OPTION, 20,
 PB_ROGUE, 1, 0, 0, "rogue"},
{"rogue.new_events", "New events",
 "Event floors can also be a dojo (a partner's next rank for coins) or a bargain bin (an item swapped for a "
 "better one).",
 PB_UNLOCK_OPTION, 10, PB_ROGUE, 1, 0, 0, "rogue"},
