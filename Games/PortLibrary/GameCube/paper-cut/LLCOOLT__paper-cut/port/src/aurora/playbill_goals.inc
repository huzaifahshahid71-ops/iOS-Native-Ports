/* The Playbill's goals (port/include/port/playbill.h): one row each, {mode, key, name, tickets}. A mode meets one
 * with portModeGoal(mode, key); its tickets are paid once, for the device. Names are English (portTr), and each
 * has its line in port/assets/lang/<code>/playbill.txt. Add a mode's goals at its own block's end (merges stay
 * one line each); never rename a key (playbill.txt keeps the keys met). Firsts and milestones only: never a
 * goal that asks for the same thing done many times over. */

/* the adventure: a chapter cleared on any file, the first time on this device (achievements_pc.c's chapters) */
{PB_STORY, "ch1", "The first Crystal Star", 10},
{PB_STORY, "ch4", "Halfway to the Door", 15},
{PB_STORY, "end", "The Thousand-Year Door", 30},

{PB_ROGUE, "first_run", "Opening night", 10},
{PB_ROGUE, "win", "The tour is a hit", 20},
{PB_ROGUE, "encore3", "Three encores", 30},
{PB_ROGUE, "daily", "Today's tour", 10},

{PB_CAREER, "major", "Into the major league", 10},
{PB_CAREER, "belt", "The champion's belt", 20},
{PB_CAREER, "hall", "Into the Hall of Fame", 30},

{PB_PUZZLES, "first", "First puzzle solved", 5},
{PB_PUZZLES, "par10", "Ten at par", 15},
{PB_PUZZLES, "master", "A Master solved", 20},
{PB_PUZZLES, "daily", "Today's puzzle solved", 10},

{PB_CARDS, "first_win", "First duel won", 10},
{PB_CARDS, "regular", "A Westside regular beaten", 15},
{PB_CARDS, "champion", "The Westside champion beaten", 25},
{PB_CARDS, "road_first", "A card player on the road beaten", 10},
{PB_CARDS, "road_ten", "Ten card players beaten", 20},
{PB_CARDS, "road_all", "Every card player beaten", 30},
{PB_CARDS, "grand_master", "The grand master beaten", 30},
{PB_CARDS, "signatures", "Every signature card won", 25},

{PB_TOWER, "act1", "Act I cleared", 10},
{PB_TOWER, "climb", "The whole climb", 25},
{PB_TOWER, "gold_act", "An act of gold stamps", 20},

{PB_RAID, "played", "First raid", 10},
{PB_RAID, "won", "Raid won", 20},
{PB_RAID, "four", "Four raids won", 25},

{PB_BOSSES, "rush", "Boss rush finished", 15},
{PB_BOSSES, "no_damage", "A refight without a scratch", 20},
{PB_BOSSES, "rush2", "Remixed rush finished", 25},

{PB_PIT, "floor50", "Floor 50", 10},
{PB_PIT, "floor100", "Floor 100", 20},
{PB_PIT, "coop", "Ten floors in co-op", 15},

{PB_QUIZ, "played", "First quiz", 5},
{PB_QUIZ, "won", "Quiz won", 10},
{PB_QUIZ, "perfect", "A perfect round", 20},
{PB_QUIZ, "trial", "Thwomp's gate opened", 10},

{PB_VERSUS, "played", "First match", 5},
{PB_VERSUS, "won", "First win", 10},
{PB_VERSUS, "exhibition", "Exhibition champion", 20},

{PB_CHAPTERS, "played", "A chapter played again", 5},
{PB_CHAPTERS, "par", "A chapter under par", 15},
{PB_CHAPTERS, "all", "Every chapter again", 25},
{PB_CHAPTERS, "screen_first", "A scene watched again", 5},
{PB_CHAPTERS, "screen_card", "A chapter's whole card", 10},
{PB_CHAPTERS, "screen_all", "The whole programme", 25},

{PB_REMIX, "mq_chapter", "A Master Quest chapter", 15},
{PB_REMIX, "mq_end", "Master Quest finished", 40},
{PB_REMIX, "remix_end", "A Remix finished", 25},

{PB_RACES, "ghost", "A ghost beaten", 10},
{PB_RACES, "room", "A race room won", 15},
{PB_RACES, "best", "Your own best beaten", 10},

{PB_TROUBLES, "made", "A Trouble made", 10},
{PB_TROUBLES, "shared", "A Trouble shared", 10},
{PB_TROUBLES, "codes5", "Finish 5 Troubles from codes you added", 20},

{PB_EDITOR, "room", "A room made", 10},
{PB_EDITOR, "shared", "A level shared", 10},
{PB_EDITOR, "played", "Someone's level played", 10},

{PB_BADGES, "loadout", "A loadout saved", 5},
{PB_BADGES, "draft", "A badge draft won", 15},
{PB_BADGES, "built", "A badge built", 15},
