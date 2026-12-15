/* Local achievements (port/include/port/practice.h): read from the save's own
 * flags and the pouch, so a save from anywhere counts what it has done. Kept
 * per save file beside the memory cards, not in the .gci:
 *   <user>/Achievements/<game id>/file<N>.txt  "name=<player>", then "<id> <date>"
 * and its backup file<N>.txt.prev. 0.7.0: a record is never started over (one under another player's name is
 * kept as the file's) and a damaged one is read back from its backup.
 * Given only while the "achievements" setting is on and the practice tools
 * haven't changed the game since the file was loaded; what a file has already
 * done when it's loaded is recorded quietly, without a toast.
 *
 * 0.5.0: grouped on the page (a category each), each with an item's icon; Paper
 * Mario 64's listed only with a ROM linked; secrets named once earned. In co-op
 * every game present counts what the party does (its own record).
 *
 * Next release: one list for the page and for Recomp Achievements (RecompLauncher's, recomp_ach_pc.c),
 * in that list's model: each row's number is its id (in the record and on the launcher's list, never reused),
 * its points 5, 10, 25 or 50, and its type: the story's progression rows and its win (the credits) make the
 * file Beaten, every row but the bonus ones (online or more players, another game linked, a mode off by
 * default, the calendar, the long grinds and secrets) Mastered. The name key after it ("chapter1") is the
 * row's event on that list and its name in the logs and tests. A record from before keeps the name keys; they
 * are read and written back as the numbers (migrateKey). The leaderboards are kBoards. */
#include "port/turn_replay.h"
#include "port/replay.h"
#include "port/file_pc.h"
#include "port/labs.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include "battle/battle.h"
#include "battle/battle_mario.h"
#include "battle/battle_monosiri.h"
#include "battle/battle_unit.h"
#include "data/item_data.h"
#include "driver/fadedrv.h"
#include "driver/npcdrv.h"
#include "driver/seqdrv.h"
#include "driver/swdrv.h"
#include "evt/evt_story.h"
#include "mario/mario.h"
#include "mario/mario_party.h"
#include "mario/mario_pouch.h"
#include "mario/mariost.h"
#include "party.h"
#include "port/file_write.h"
#include "port/achievements.h"
#include "port/screen_live.h"
#include "port/area_maps.h"
#include "port/battlex.h"
#include "port/brothers.h"
#include "port/luigi.h"
#include "port/master_quest.h"
#include "port/legend_rank.h"
#include "port/pixl.h"
#include "port/flip3d.h"
#include "port/flip_secrets.h"
#include "port/pm64_spin.h"
#include "port/remix2.h"
#include "port/spm.h"
#include "port/platform.h"
#include "port/player_menu.h"
#include "port/menu_buttons.h"
#include "port/players.h"
#include "port/pm64.h"
#include "port/pm64_enemy.h"
#include "port/pm64_media.h"
#include "port/pm64_save.h"
#include "port/postgame_extra.h"
#include "port/practice.h"
#include "port/mode_lending.h"
int portPracticeInGame(void); /* (port/include/port/practice_tools.h, whose PORT_STAT_* differ from stats.h's) */
#include "port/settings.h"
#include "port/stats.h"
#include "port/together.h"
#include "port/toggles.h"
#include "port/tr.h"
#include "win/win_main.h"

typedef enum Kind {
    K_STORY,   /* GSW 0 reached a */
    K_FLAG,    /* GSWF a set */
    K_STAR_PIECES,
    K_SHINES,
    K_RECIPES,
    K_BADGES,
    K_TATTLES,
    K_TROUBLES, /* of the 30 (a: the goal) */
    K_PARTNERS,
    K_LEVEL,
    K_COINS,
    K_COUNTER, /* a counter of the modes' (port/include/port/achievements.h) reached a */
    K_ROOMS,   /* rooms visited on the area maps (a: the goal, 0 all) */
    K_AREA,    /* every room of one area visited (key: the area) */
    K_GOLD,    /* every Tattle, badge and recipe (the Gold Medal, port/include/port/postgame_extra.h) */
    /* 0.5.0 */
    K_BITS,      /* a counter used as a set (portAchievementCounterBit): a of its bits */
    K_BIT,       /* the same: bit b set */
    K_STAT,      /* the lifetime stat b (port/include/port/stats.h) reached a */
    K_PARTY,     /* each of the six party games won */
    K_PIPES,     /* the underground's warp pipes opened */
    K_EMAILS,    /* a Mailbox SP letters read */
    K_STAR_POWER, /* the Star Power gauge's maximum (100 a gauge) */
    K_FULL_BAG,  /* the bag's 20 places filled */
    K_WORN,      /* a different badges worn (the "worn" counters' bits) */
    K_SHOP_PRIZE, /* a shop-points prize claimed */
    K_BROKE,     /* no coins after chapter 1 */
    K_PM64_DISHES, /* Paper Mario 64 dishes cooked (a; 0 all) */
    K_PM64_FOES,   /* Paper Mario 64 enemies met (a; 0 all) */
    K_PM64_SAVE,   /* a Paper Mario 64 save found on this device (port/include/port/pm64_save.h) */
    K_FLIP_SECRETS, /* flip-only secrets found on this file (a; the save's own flags: port/include/port/flip_secrets.h) */
} Kind;

/* the page's groups (portAchievementCategoryName) */
enum { C_STORY, C_EXPLORE, C_COLLECT, C_BATTLE, C_PLAYAS, C_MODES, C_MULTI, C_PM64, C_SECRET, C_COUNT };
static const char* const kCategories[C_COUNT] = {
    "Story", "Exploration", "Collection", "Battle", "Play as", "Modes", "Multiplayer", "Paper Mario 64", "Secrets",
};
#define F_PM64 1   /* listed only with a Paper Mario 64 ROM linked */
#define F_SECRET 2 /* named once earned */
#define F_SPM 4    /* listed only with Super Paper Mario linked (port/include/port/spm.h) */

/* the row's type on Recomp Achievements' list (port/include/port/achievements.h) */
#define T_NONE PORT_ACH_PLAIN
#define T_PROG PORT_ACH_PROGRESSION
#define T_WIN PORT_ACH_WIN
#define T_MISS PORT_ACH_MISSABLE
#define T_BONUS PORT_ACH_BONUS

typedef struct Achievement {
    int num;          /* its id: in the record and on Recomp Achievements' list, never reused */
    int points;       /* 5, 10, 25 or 50 */
    int type;         /* T_* */
    const char* slug; /* its name key: the list's event, the logs', the tests' (an older record's id) */
    const char* name;
    const char* note;
    Kind kind;
    int a;           /* the story value or flag; for counts, the goal (0: all there are) */
    const char* key; /* K_COUNTER's, K_BITS' and K_BIT's counter, K_AREA's area */
    int b;           /* K_BIT's bit, K_STAT's stat */
    int cat;         /* C_* */
    int flags;       /* F_* */
    int item;        /* the item whose icon is its picture (never the Contact Lens: a small blue dot low in its frame) */
    const char* lab; /* the feature (port/include/port/labs.h) it is earned in: not listed while that is off and it
                        isn't earned (an Experimental mode off by default never stands unearnable on the page) */
} Achievement;

static const Achievement kList[] = {
    {1, 5, T_PROG, "prologue", "A Paper Adventure", "Finish the prologue.", K_STORY, STORY_STG1_00_PETAL_MEADOWS, NULL,
     0, C_STORY, 0, ITEM_MAGICAL_MAP},
    {2, 10, T_PROG, "chapter1", "Castle Crasher", "Finish Chapter 1: Castle and Dragon.", K_STORY,
     STORY_STG2_00_BOGGLY_WOODS, NULL, 0, C_STORY, 0, ITEM_DIAMOND_STAR},
    {3, 10, T_PROG, "chapter2", "Tree Hugger", "Finish Chapter 2: The Great Boggly Tree.", K_STORY,
     STORY_STG3_00_WELCOME_TO_GLITZVILLE, NULL, 0, C_STORY, 0, ITEM_EMERALD_STAR},
    {4, 10, T_PROG, "chapter3", "Champ", "Finish Chapter 3: Of Glitz and Glory.", K_STORY,
     STORY_STG4_00_WELCOME_TO_STAGE_4, NULL, 0, C_STORY, 0, ITEM_GOLD_STAR},
    {5, 10, T_PROG, "chapter4", "Name Recalled", "Finish Chapter 4: For Pigs the Bell Tolls.", K_STORY,
     STORY_STG5_00_LOGBOOK, NULL, 0, C_STORY, 0, ITEM_RUBY_STAR},
    {6, 10, T_PROG, "chapter5", "Shipwrecked", "Finish Chapter 5: The Key to Pirates.", K_STORY, STORY_STG6_00_START,
     NULL, 0, C_STORY, 0, ITEM_SAPPHIRE_STAR},
    {7, 10, T_PROG, "chapter6", "All Aboard", "Finish Chapter 6: 3 Days of Excess.", K_STORY, STORY_STG7_00_START, NULL,
     0, C_STORY, 0, ITEM_GARNET_STAR},
    {8, 10, T_PROG, "chapter7", "Moonwalker", "Finish Chapter 7: Mario Shoots the Moon.", K_STORY, STORY_STG8_00_START,
     NULL, 0, C_STORY, 0, ITEM_CRYSTAL_STAR},
    {9, 25, T_PROG, "chapter8", "The Door Closes", "Defeat the Shadow Queen.", K_STORY, STORY_STG8_END_AFTER_THE_BATTLE,
     NULL, 0, C_STORY, 0, ITEM_STAR_KEY},
    {10, 50, T_WIN, "credits", "Happily Ever After", "See the end credits.", K_STORY, STORY_STG9_01_END_CREDITS, NULL,
     0, C_STORY, 0, ITEM_PEACH_TART},
    {11, 25, T_NONE, "star_pieces_half", "Shiny Things", "Find 50 Star Pieces.", K_STAR_PIECES, 50, NULL, 0, C_COLLECT,
     0, ITEM_STAR_PIECE},
    {12, 50, T_NONE, "star_pieces_all", "Star Piece Collector", "Find every Star Piece.", K_STAR_PIECES, 0, NULL, 0,
     C_COLLECT, 0, ITEM_STAR_PIECE},
    {13, 50, T_NONE, "shine_sprites_all", "Sprite Hunter", "Find every Shine Sprite.", K_SHINES, 0, NULL, 0, C_COLLECT,
     0, ITEM_SHINE_SPRITE},
    {14, 5, T_NONE, "recipe_first", "First Course", "Have Zess T. cook a dish.", K_FLAG, GSWF_RECIPE_LOG_UNLOCKED, NULL,
     0, C_COLLECT, 0, ITEM_COOKBOOK},
    {15, 50, T_NONE, "recipes_all", "Master Chef", "Fill in every recipe in the Journal.", K_RECIPES, 0, NULL, 0,
     C_COLLECT, 0, ITEM_ZESS_DELUXE},
    {16, 25, T_NONE, "badges_half", "Badge Fan", "Find 40 kinds of badge.", K_BADGES, 40, NULL, 0, C_COLLECT, 0,
     ITEM_POWER_PLUS},
    {17, 50, T_NONE, "badges_all", "Badge Log Complete", "Find every kind of badge.", K_BADGES, 0, NULL, 0, C_COLLECT,
     0, ITEM_POWER_PLUS_P},
    {18, 25, T_NONE, "tattles_half", "Know Your Enemy", "Tattle 60 kinds of enemy.", K_TATTLES, 60, NULL, 0, C_COLLECT,
     0, ITEM_PEEKABOO},
    {19, 50, T_NONE, "tattles_all", "Tattle Log Complete", "Tattle every enemy in the Tattle Log.", K_TATTLES, 0, NULL,
     0, C_COLLECT, 0, ITEM_PEEKABOO},
    {20, 25, T_NONE, "pit_50", "Halfway Down", "Reach the 50th floor of the Pit of 100 Trials.", K_FLAG,
     GSWF_JON_FLOOR50_CHEST_OPENED, NULL, 0, C_BATTLE, 0, ITEM_STRANGE_SACK},
    {21, 50, T_NONE, "pit_cleared", "Pit of 100 Trials", "Defeat Bonetail at the bottom of the Pit.", K_FLAG,
     GSWF_JON_BONETAIL_DEFEATED, NULL, 0, C_BATTLE, 0, ITEM_RETURN_POSTAGE},
    {22, 50, T_NONE, "troubles_all", "Trouble Shooter", "Solve every trouble at the Trouble Center.", K_TROUBLES, 30,
     NULL, 0, C_EXPLORE, 0, ITEM_ROUTING_SLIP},
    {23, 25, T_NONE, "partners_all", "Full Party", "Have all seven partners join.", K_PARTNERS, 7, NULL, 0, C_STORY, 0,
     ITEM_HAPPY_HEART},
    {24, 10, T_NONE, "level_20", "Seasoned", "Reach level 20.", K_LEVEL, 20, NULL, 0, C_COLLECT, 0, ITEM_UP_ARROW},
    {25, 10, T_NONE, "coins_999", "Rich Uncle", "Carry 999 coins.", K_COINS, 999, NULL, 0, C_COLLECT, 0, ITEM_COIN},
    /* the post-game places and the modes. To add one: a row here
     * (a new id, never renamed) and, for a mode, a counter it counts with
     * portAchievementCounterAdd / portAchievementCounterMax
     * (port/include/port/achievements.h; most are watched from the modes' own
     * calls in port/src/aurora/achievements_modes_aurora.c). */
    {26, 10, T_NONE, "maps_rogueport", "Know Your Way Around", "Visit every room of Rogueport on its area map.", K_AREA,
     0, "gor", 0, C_EXPLORE, 0, ITEM_MAGICAL_MAP},
    {27, 10, T_NONE, "maps_sewers", "Down Under", "Visit every room of Rogueport's underground.", K_AREA, 0, "tik", 0,
     C_EXPLORE, 0, ITEM_MAGICAL_MAP},
    {28, 25, T_NONE, "maps_100", "Explorer", "Visit 100 rooms on the area maps.", K_ROOMS, 100, NULL, 0, C_EXPLORE, 0,
     ITEM_MAGICAL_MAP_LARGE},
    {29, 50, T_NONE, "maps_all", "Cartographer", "Visit every room on the area maps.", K_ROOMS, 0, NULL, 0, C_EXPLORE,
     0, ITEM_MAGICAL_MAP_LARGE},
    {30, 5, T_NONE, "trophy_visit", "Hall of Fame", "Visit the trophy room.", K_COUNTER, 1, "trophy_visit", 0,
     C_EXPLORE, 0, ITEM_CHAMPS_BELT},
    {31, 25, T_NONE, "trophy_full", "A Full Shelf",
     "Visit the trophy room with every Crystal Star and every boss in it.", K_COUNTER, 1, "trophy_full", 0, C_EXPLORE,
     0, ITEM_CRYSTAL_STAR},
    {32, 10, T_NONE, "tower_10", "Ten Floors Up", "Reach the 10th floor of the Paper Tower.", K_COUNTER, 10,
     "tower_floor", 0, C_MODES, 0, ITEM_UP_ARROW},
    {33, 25, T_NONE, "tower_20", "Thin Air", "Reach the 20th floor of the Paper Tower.", K_COUNTER, 20, "tower_floor",
     0, C_MODES, 0, ITEM_UP_ARROW},
    {34, 50, T_NONE, "tower_top", "Top of the Tower", "Climb all 30 floors of the Paper Tower.", K_COUNTER, 1,
     "tower_cleared", 0, C_MODES, 0, ITEM_UP_ARROW},
    {35, 25, T_NONE, "tower_fast", "Paper Airplane", "Climb the Paper Tower in under 30 minutes.", K_COUNTER, 1,
     "tower_fast", 0, C_MODES, 0, ITEM_STOPWATCH},
    {36, 5, T_NONE, "daily_first", "Bargain Hunter", "Buy a daily shop special.", K_COUNTER, 1, "daily_bought", 0,
     C_COLLECT, 0, ITEM_SILVER_CARD},
    {37, 10, T_BONUS, "daily_10", "Regular Customer", "Buy 10 daily shop specials.", K_COUNTER, 10, "daily_bought", 0,
     C_COLLECT, 0, ITEM_GOLD_CARD},
    {38, 5, T_BONUS, "versus_first", "Brotherly Rivalry", "Finish a versus battle.", K_COUNTER, 1, "versus_battles", 0,
     C_MULTI, 0, ITEM_L_EMBLEM},
    {39, 10, T_BONUS, "versus_10", "Old Rivals", "Finish 10 versus battles.", K_COUNTER, 10, "versus_battles", 0,
     C_MULTI, 0, ITEM_L_EMBLEM},
    {40, 5, T_NONE, "rando_file", "Shuffled", "Play an open-world randomizer file.", K_COUNTER, 1, "rando_file", 0,
     C_MODES, 0, ITEM_MYSTERY},
    {41, 10, T_NONE, "rando_3", "Stars Anywhere", "Hold three Crystal Stars on an open-world file.", K_COUNTER, 3,
     "rando_stars", 0, C_MODES, 0, ITEM_EMERALD_STAR},
    {42, 50, T_NONE, "rando_7", "Seed Master", "Hold all seven Crystal Stars on an open-world file.", K_COUNTER, 7,
     "rando_stars", 0, C_MODES, 0, ITEM_CRYSTAL_STAR},
    {43, 5, T_BONUS, "ghost_race", "Racing a Ghost", "Race a ghost.", K_COUNTER, 1, "ghost_race", 0, C_MODES, 0,
     ITEM_BOOS_SHEET, "ghost_races"},
    {44, 10, T_BONUS, "ghost_ahead", "Faster Than Your Shadow", "Get 10 seconds ahead of a ghost.", K_COUNTER, 1,
     "ghost_ahead", 0, C_MODES, 0, ITEM_STOPWATCH, "ghost_races"},
    {45, 10, T_BONUS, "pitcoop_25", "Better Together", "Reach the 25th floor of the Pit in co-op.", K_COUNTER, 25,
     "pitcoop_floor", 0, C_MULTI, 0, ITEM_STRANGE_SACK},
    {46, 25, T_BONUS, "pitcoop_100", "Rock Bottom, Together", "Reach the Pit's 100th floor in co-op.", K_COUNTER, 100,
     "pitcoop_floor", 0, C_MULTI, 0, ITEM_RETURN_POSTAGE},
    {47, 25, T_NONE, "bossrush_won", "Boss Rush", "Win a boss rush.", K_COUNTER, 1, "bossrush_won", 0, C_MODES, 0,
     ITEM_SKULL_GEM},
    {48, 10, T_NONE, "glitz_10", "Crowd Favorite", "Win 10 rounds in one endless Glitz Pit run.", K_COUNTER, 10,
     "glitz_rounds", 0, C_MODES, 0, ITEM_CHAMPS_BELT},
    /* the Glitz Pit career (port/include/port/glitz_career.h): listed while its feature is on */
    {49, 10, T_NONE, "gc_major", "Big League", "Reach the major league in a Glitz Pit career.", K_COUNTER, 1,
     "gc_major", 0, C_MODES, 0, ITEM_POWER_PUNCH, "glitz_career"},
    {50, 25, T_NONE, "gc_belt", "Champ of the Glitz Pit", "Win the champion's belt in a Glitz Pit career.", K_COUNTER,
     1, "gc_belt", 0, C_MODES, 0, ITEM_CHAMPS_BELT, "glitz_career"},
    {51, 50, T_NONE, "gc_hall", "Hall of Famer", "Beat Macho Grubba's title challenge in a Glitz Pit career.",
     K_COUNTER, 1, "gc_hall", 0, C_MODES, 0, ITEM_CHAMPS_BELT, "glitz_career"},
    {52, 25, T_NONE, "gc_sponsors", "Sponsored", "Sign all 8 sponsors in one Glitz Pit career.", K_COUNTER, 8,
     "gc_sponsors", 0, C_MODES, 0, ITEM_SUPER_APPEAL, "glitz_career"},
    {53, 25, T_NONE, "gc_fast", "Fast Track", "Win the belt in under an hour of a Glitz Pit career.", K_COUNTER, 1,
     "gc_fast", 0, C_MODES, 0, ITEM_TIMING_TUTOR, "glitz_career"},
    {54, 10, T_NONE, "refight_won", "Rematch", "Win a boss refight.", K_COUNTER, 1, "refight_won", 0, C_MODES, 0,
     ITEM_QUAKE_HAMMER},
    {55, 5, T_NONE, "chapter_replay", "Once More, With Feeling", "Finish a chapter again in chapter select.", K_COUNTER,
     1, "chapter_replay", 0, C_MODES, 0, ITEM_RAGGED_DIARY},
    {56, 25, T_NONE, "hardcore_ch1", "One Life", "Finish chapter 1 on a hardcore (one-life) file.", K_COUNTER, 1,
     "hardcore_ch1", 0, C_MODES, 0, ITEM_LAST_STAND},
    {57, 10, T_NONE, "remix_chapter", "Remixed", "Finish a chapter with remixed fights.", K_COUNTER, 1, "remix_chapter",
     0, C_MODES, 0, ITEM_MYSTERY},
    {58, 10, T_NONE, "luigi_chapter", "Green Thunder", "Finish a chapter playing as Luigi.", K_COUNTER, 1,
     "luigi_chapter", 0, C_PLAYAS, 0, ITEM_L_EMBLEM},
    {59, 5, T_NONE, "photo_first", "Say Cheese", "Take a picture in photo mode.", K_COUNTER, 1, "photos", 0, C_MODES, 0,
     ITEM_MARIO_POSTER},
    {60, 10, T_NONE, "photo_25", "Photo Album", "Take 25 pictures in photo mode.", K_COUNTER, 25, "photos", 0, C_MODES,
     0, ITEM_MARIO_POSTER},
    {61, 5, T_BONUS, "online_coop", "Two Plumbers, Two Places", "Play online co-op.", K_COUNTER, 1, "online_coop", 0,
     C_MULTI, 0, ITEM_MAILBOX_SP},
    {62, 5, T_BONUS, "raid_first", "Raid Party", "Beat a raid boss.", K_COUNTER, 1, "raid_wins", 0, C_MULTI, 0,
     ITEM_SUPERBOMBOMB},
    {63, 10, T_BONUS, "raid_5", "Weekly Regulars", "Beat five raid bosses.", K_COUNTER, 5, "raid_wins", 0, C_MULTI, 0,
     ITEM_SUPERBOMBOMB},
    {64, 10, T_BONUS, "raid_full", "Full House", "Beat a raid boss with four players.", K_COUNTER, 1, "raid_full", 0,
     C_MULTI, 0, ITEM_SUPERBOMBOMB},
    {65, 25, T_BONUS, "raid_all", "Every Boss in Turn", "Beat each of the raid rotation's six bosses.", K_COUNTER, 6,
     "raid_kinds", 0, C_MULTI, 0, ITEM_SKULL_GEM},
    /* 0.5.0: more after the story (port/include/port/postgame_extra.h) */
    {66, 50, T_NONE, "gold_medal", "Gold Medal", "Tattle every enemy, find every badge and have every recipe cooked.",
     K_GOLD, 3, NULL, 0, C_COLLECT, 0, ITEM_GOLD_BAR},
    {67, 25, T_NONE, "pit_whacka", "Bump in the Road", "Beat Whacka at the bottom of the Pit of 100 Trials.", K_FLAG,
     PORT_GSWF_PG_WHACKA_BEATEN, NULL, 0, C_BATTLE, 0, ITEM_WHACKA_BUMP},
    {68, 25, T_NONE, "pg_champion", "Talon Tamer", "Beat the returning champion in the Glitz Pit.", K_FLAG,
     PORT_GSWF_PG_CHAMPION_BEATEN, NULL, 0, C_BATTLE, 0, ITEM_CHAMPS_BELT},
    {69, 25, T_NONE, "pg_nighttail", "Lights Out", "Beat Nighttail in the Palace of Shadow.", K_FLAG,
     PORT_GSWF_PG_NIGHTTAIL_BEATEN, NULL, 0, C_BATTLE, 0, ITEM_SKULL_GEM},
    {70, 25, T_NONE, "pg_boo_quiz", "Ghost Scholar", "Answer every question of the Boo quiz in Creepy Steeple.", K_FLAG,
     PORT_GSWF_PG_QUIZ_WON, NULL, 0, C_EXPLORE, 0, ITEM_BOOS_SHEET},
    {71, 25, T_NONE, "pg_newsletter", "Extra! Extra!", "Deliver every newsletter for the Rogueport paper.", K_FLAG,
     PORT_GSWF_PG_NEWS_DONE, NULL, 0, C_EXPLORE, 0, ITEM_DUBIOUS_PAPER},

    /* --- 0.5.0's batch ------------------------------------------------------------------------------------ */
    /* Paper Mario 64 (a ROM linked): the partners out with Mario (bit = PM64_PARTNER_*), then their field moves */
    {72, 5, T_BONUS, "pm64_goombario", "Goomba Scholar", "Have Goombario join you.", K_BIT, 0, "pm64_party",
     PM64_PARTNER_GOOMBARIO, C_PM64, F_PM64, ITEM_PEEKABOO},
    {73, 5, T_BONUS, "pm64_kooper", "Shell Shocked", "Have Kooper join you.", K_BIT, 0, "pm64_party",
     PM64_PARTNER_KOOPER, C_PM64, F_PM64, ITEM_COURAGE_SHELL},
    {74, 5, T_BONUS, "pm64_bombette", "Pink and Explosive", "Have Bombette join you.", K_BIT, 0, "pm64_party",
     PM64_PARTNER_BOMBETTE, C_PM64, F_PM64, ITEM_FIRE_FLOWER},
    {75, 5, T_BONUS, "pm64_parakarry", "Special Delivery", "Have Parakarry join you.", K_BIT, 0, "pm64_party",
     PM64_PARTNER_PARAKARRY, C_PM64, F_PM64, ITEM_PACKAGE},
    {76, 5, T_BONUS, "pm64_watt", "Bright Idea", "Have Watt join you.", K_BIT, 0, "pm64_party", PM64_PARTNER_WATT,
     C_PM64, F_PM64, ITEM_THUNDER_BOLT},
    {77, 5, T_BONUS, "pm64_sushie", "Nanny on Board", "Have Sushie join you.", K_BIT, 0, "pm64_party",
     PM64_PARTNER_SUSHIE, C_PM64, F_PM64, ITEM_SNOW_BUNNY},
    {78, 5, T_BONUS, "pm64_lakilester", "On Cloud Nine", "Have Lakilester join you.", K_BIT, 0, "pm64_party",
     PM64_PARTNER_LAKILESTER, C_PM64, F_PM64, ITEM_SPIKE_SHIELD},
    {79, 5, T_BONUS, "pm64_bow", "Boo-tiful", "Have Bow join you.", K_BIT, 0, "pm64_party", PM64_PARTNER_BOW, C_PM64,
     F_PM64, ITEM_BOOS_SHEET},
    {80, 25, T_BONUS, "pm64_party_all", "Old Friends", "Have all eight Paper Mario 64 partners join you.", K_BITS, 8,
     "pm64_party", 0, C_PM64, F_PM64, ITEM_HAPPY_HEART},
    {81, 5, T_BONUS, "pm64_move_goombario", "Know-It-All", "Use Goombario's move in the field.", K_BIT, 0, "pm64_field",
     PM64_PARTNER_GOOMBARIO, C_PM64, F_PM64, ITEM_PEEKABOO},
    {82, 5, T_BONUS, "pm64_move_kooper", "Shell Game", "Toss Kooper's shell in the field.", K_BIT, 0, "pm64_field",
     PM64_PARTNER_KOOPER, C_PM64, F_PM64, ITEM_COURAGE_SHELL},
    {83, 5, T_BONUS, "pm64_move_bombette", "Blast Radius", "Set off Bombette in the field.", K_BIT, 0, "pm64_field",
     PM64_PARTNER_BOMBETTE, C_PM64, F_PM64, ITEM_FIRE_FLOWER},
    {84, 5, T_BONUS, "pm64_move_parakarry", "Airmail", "Fly with Parakarry.", K_BIT, 0, "pm64_field",
     PM64_PARTNER_PARAKARRY, C_PM64, F_PM64, ITEM_PACKAGE},
    {85, 5, T_BONUS, "pm64_move_watt", "Lights On", "Light the way with Watt.", K_BIT, 0, "pm64_field",
     PM64_PARTNER_WATT, C_PM64, F_PM64, ITEM_THUNDER_BOLT},
    {86, 5, T_BONUS, "pm64_move_sushie", "Smooth Sailing", "Swim with Sushie.", K_BIT, 0, "pm64_field",
     PM64_PARTNER_SUSHIE, C_PM64, F_PM64, ITEM_SNOW_BUNNY},
    {87, 5, T_BONUS, "pm64_move_lakilester", "Spike Strip", "Ride Lakilester.", K_BIT, 0, "pm64_field",
     PM64_PARTNER_LAKILESTER, C_PM64, F_PM64, ITEM_SPIKE_SHIELD},
    {88, 5, T_BONUS, "pm64_move_bow", "Now You See Me", "Hide with Bow.", K_BIT, 0, "pm64_field", PM64_PARTNER_BOW,
     C_PM64, F_PM64, ITEM_BOOS_SHEET},
    /* the bosses (pm64_bosses/registry.h's order), refought or in a boss rush */
    {89, 10, T_BONUS, "pm64_boss_jr_troopa", "Playground Bully", "Beat Jr. Troopa.", K_BIT, 0, "pm64_bosses", 0, C_PM64,
     F_PM64, ITEM_HAMMER},
    {90, 10, T_BONUS, "pm64_boss_koopa_bros", "Four Shells Down", "Beat the Koopa Bros.", K_BIT, 0, "pm64_bosses", 1,
     C_PM64, F_PM64, ITEM_COURAGE_SHELL},
    {91, 10, T_BONUS, "pm64_boss_tutankoopa", "Mummy's the Word", "Beat Tutankoopa.", K_BIT, 0, "pm64_bosses", 2,
     C_PM64, F_PM64, ITEM_RUIN_POWDER},
    {92, 10, T_BONUS, "pm64_boss_tubba", "Heart of the Matter", "Beat Tubba Blubba.", K_BIT, 0, "pm64_bosses", 3,
     C_PM64, F_PM64, ITEM_HAPPY_HEART},
    {93, 10, T_BONUS, "pm64_boss_general_guy", "Toy Box Shake-Up", "Beat General Guy.", K_BIT, 0, "pm64_bosses", 4,
     C_PM64, F_PM64, ITEM_BOX},
    {94, 10, T_BONUS, "pm64_boss_lava_piranha", "Hot Potted Plant", "Beat Lava Piranha.", K_BIT, 0, "pm64_bosses", 5,
     C_PM64, F_PM64, ITEM_FIRE_POP},
    {95, 10, T_BONUS, "pm64_boss_huff", "Blown Away", "Beat Huff N. Puff.", K_BIT, 0, "pm64_bosses", 6, C_PM64, F_PM64,
     ITEM_THUNDER_RAGE},
    {96, 10, T_BONUS, "pm64_boss_crystal_king", "Shattered Ice", "Beat the Crystal King.", K_BIT, 0, "pm64_bosses", 7,
     C_PM64, F_PM64, ITEM_ICE_STORM},
    {97, 10, T_BONUS, "pm64_boss_kammy", "Grounded Broom", "Beat Kammy Koopa.", K_BIT, 0, "pm64_bosses", 8, C_PM64,
     F_PM64, ITEM_SLOW_SHROOM},
    {98, 10, T_BONUS, "pm64_boss_bowser", "Koopa King, Again", "Beat Paper Mario 64's Bowser.", K_BIT, 0, "pm64_bosses",
     9, C_PM64, F_PM64, ITEM_BOWSER_BROS_MEAT},
    {99, 50, T_BONUS, "pm64_bosses_all", "Seven Stars Saved", "Beat all ten Paper Mario 64 bosses.", K_BITS, 10,
     "pm64_bosses", 0, C_PM64, F_PM64, ITEM_SKULL_GEM},
    {100, 25, T_BONUS, "pm64_rush", "Two Adventures, One Rush", "Win a boss rush with the Paper Mario 64 bosses in it.",
     K_COUNTER, 1, "pm64_rush", 0, C_PM64, F_PM64, ITEM_SKULL_GEM},
    {101, 5, T_BONUS, "pm64_dish_first", "Tayce T.'s Apprentice", "Cook a Paper Mario 64 dish.", K_PM64_DISHES, 1, NULL,
     0, C_PM64, F_PM64, ITEM_COOKBOOK},
    {102, 50, T_BONUS, "pm64_dishes_all", "Toad Town Gourmet", "Cook every Paper Mario 64 dish.", K_PM64_DISHES, 0,
     NULL, 0, C_PM64, F_PM64, ITEM_ZESS_DELUXE},
    {103, 25, T_BONUS, "pm64_rowf_all", "Rowf's Best Customer", "Own every badge from Rowf's shop.", K_BITS, 0,
     "pm64_rowf", 0, C_PM64, F_PM64, ITEM_POWER_PLUS},
    {104, 10, T_BONUS, "pm64_foes_20", "Mushroom Kingdom Field Guide", "Meet 20 kinds of Paper Mario 64 enemy.",
     K_PM64_FOES, 20, NULL, 0, C_PM64, F_PM64, ITEM_PEEKABOO},
    {105, 50, T_BONUS, "pm64_foes_all", "Know Your Goombas", "Meet every Paper Mario 64 enemy in its Tattle Log.",
     K_PM64_FOES, 0, NULL, 0, C_PM64, F_PM64, ITEM_PEEKABOO},
    {106, 5, T_BONUS, "pm64_spirit", "Star Spirit Sighting", "See a Star Spirit cheer on a Special move.", K_BITS, 1,
     "pm64_spirits", 0, C_PM64, F_PM64, ITEM_SHOOTING_STAR},
    {107, 25, T_BONUS, "pm64_spirits_all", "All Seven Stars", "See all seven Star Spirits cheer on Special moves.",
     K_BITS, 7, "pm64_spirits", 0, C_PM64, F_PM64, ITEM_SHOOTING_STAR},

    /* multiplayer: in co-op each game present counts */
    {108, 10, T_BONUS, "coop_chapter", "Two Heads Are Better", "Finish a chapter with two or more players.", K_COUNTER,
     1, "coop_chapter", 0, C_MULTI, 0, ITEM_HAPPY_HEART},
    {109, 10, T_BONUS, "coop_four", "Full Table", "Play with four players at once.", K_COUNTER, 1, "coop_four", 0,
     C_MULTI, 0, ITEM_COUPLES_CAKE},
    {110, 10, T_BONUS, "brothers_chapter", "Super Mario Bros.", "Finish a chapter in Brothers mode.", K_COUNTER, 1,
     "brothers_chapter", 0, C_MULTI, 0, ITEM_L_EMBLEM},
    {111, 5, T_BONUS, "lent_partner", "Borrowed Buddy", "Have a lent partner join another player.", K_COUNTER, 1,
     "lent_partner", 0, C_MULTI, 0, ITEM_PRESENT},
    {112, 5, T_BONUS, "crowd_throw", "From the Cheap Seats", "Land a throw from the audience.", K_COUNTER, 1,
     "crowd_throws", 0, C_MULTI, 0, ITEM_AUDIENCE_CAN},
    {113, 10, T_BONUS, "crowd_10", "Heckler", "Land 10 throws from the audience.", K_COUNTER, 10, "crowd_throws", 0,
     C_MULTI, 0, ITEM_AUDIENCE_ROCK},
    {114, 5, T_BONUS, "emotes_all", "Expressive", "Use all six emotes.", K_BITS, 6, "emotes", 0, C_MULTI, 0,
     ITEM_HAPPY_FLOWER},
    {115, 5, T_BONUS, "whos_who", "Musical Chairs", "Swap seats with Who's who.", K_COUNTER, 1, "seat_swaps", 0,
     C_MULTI, 0, ITEM_POINT_SWAP},
    {116, 5, T_BONUS, "team_bonus", "Teamwork!", "Earn a team bonus.", K_COUNTER, 1, "team_bonus", 0, C_MULTI, 0,
     ITEM_SUPER_APPEAL},
    {117, 10, T_BONUS, "team_bonus_10", "Dream Team", "Earn 10 team bonuses.", K_COUNTER, 10, "team_bonus", 0, C_MULTI,
     0, ITEM_SUPER_APPEAL_P},
    {118, 10, T_BONUS, "versus_won", "Bragging Rights", "Win a versus battle.", K_COUNTER, 1, "versus_won", 0, C_MULTI,
     0, ITEM_W_EMBLEM},
    {119, 10, T_BONUS, "quiz_won", "Quiz Whiz", "Win the party quiz.", K_COUNTER, 1, "quiz_won", 0, C_MULTI, 0,
     ITEM_DUBIOUS_PAPER},
    {120, 10, T_BONUS, "cards_won", "Card Shark", "Win a Tattle-card duel.", K_COUNTER, 1, "cards_won", 0, C_MULTI, 0,
     ITEM_SPECIAL_CARD},
    /* the card players across the journey (port/src/aurora/cards_journey_aurora.c) */
    {121, 10, T_NONE, "card_circuit", "On the Card Circuit", "Beat 5 card players on your journey.", K_COUNTER, 5,
     "card_players", 0, C_MODES, 0, ITEM_SILVER_CARD},
    {122, 50, T_NONE, "card_all", "Card Sharp of the Realm", "Beat every card player on your journey.", K_COUNTER, 27,
     "card_players", 0, C_MODES, 0, ITEM_GOLD_CARD},
    {123, 25, T_NONE, "card_grandmaster", "Grand Master", "Beat the grand master of Tattle cards.", K_COUNTER, 1,
     "card_grandmaster", 0, C_MODES, 0, ITEM_PLATINUM_CARD},
    {124, 5, T_BONUS, "bingo_line", "Bingo!", "Complete a line in Bingo.", K_COUNTER, 1, "bingo_line", 0, C_MULTI, 0,
     ITEM_LOTTERY_PICK},
    {125, 25, T_BONUS, "party_all", "Party Animal",
     "Win each party game: Versus, Raid, Boss rush, Quiz, Tattle-card duel and Bingo.", K_PARTY, 6, NULL, 0, C_MULTI, 0,
     ITEM_CAKE},
    {126, 10, T_BONUS, "online_four", "Long-Distance Party", "Play online with four games linked.", K_COUNTER, 1,
     "online_four", 0, C_MULTI, 0, ITEM_MAILBOX_SP},
    {127, 5, T_BONUS, "online_guest", "Plus One", "Join someone else's online game as a guest.", K_COUNTER, 1,
     "online_guest", 0, C_MULTI, 0, ITEM_TRAIN_TICKET},
    {128, 5, T_BONUS, "coop_copy", "Souvenir", "As a guest, keep the co-op copy in a file.", K_COUNTER, 1, "coop_copy",
     0, C_MULTI, 0, ITEM_PACKAGE},

    /* battle feats */
    {129, 25, T_NONE, "superguards_100", "Iron Wall", "Superguard 100 times.", K_STAT, 100, NULL, PORT_STAT_SUPERGUARDS,
     C_BATTLE, 0, ITEM_DEFEND_PLUS},
    {130, 25, T_BONUS, "stylish_500", "Showboat", "Pull off 500 Stylish moves.", K_STAT, 500, NULL, PORT_STAT_STYLISH,
     C_BATTLE, 0, ITEM_SUPER_APPEAL},
    {131, 25, T_NONE, "boss_flawless", "Untouchable", "Beat a chapter boss without Mario taking any damage.", K_COUNTER,
     1, "boss_flawless", 0, C_BATTLE, 0, ITEM_DAMAGE_DODGE},
    {132, 10, T_NONE, "win_1hp", "By a Thread", "Win a battle with Mario at 1 HP.", K_COUNTER, 1, "win_1hp", 0,
     C_BATTLE, 0, ITEM_LAST_STAND},
    {133, 10, T_NONE, "win_one_turn", "One and Done", "Win a battle in a single turn.", K_COUNTER, 1, "win_one_turn", 0,
     C_BATTLE, 0, ITEM_STOPWATCH},
    {134, 10, T_NONE, "win_danger", "Danger Zone", "Win a battle with Mario in Danger.", K_COUNTER, 1, "win_danger", 0,
     C_BATTLE, 0, ITEM_HP_DRAIN_BADGE},
    {135, 25, T_NONE, "specials_all", "Star Studded", "Use all eight Special moves.", K_BITS, 8, "specials", 0,
     C_BATTLE, 0, ITEM_SHOOTING_STAR},
    {136, 10, T_NONE, "hammer_only", "Hammer Time", "Win a battle with Mario using only his hammer.", K_COUNTER, 1,
     "hammer_only", 0, C_BATTLE, 0, ITEM_HAMMER},
    {137, 10, T_NONE, "first_strike_50", "Strike First", "Strike first in the field 50 times.", K_COUNTER, 50,
     "first_strikes", 0, C_BATTLE, 0, ITEM_FIRST_ATTACK},
    {138, 25, T_BONUS, "battles_500", "Seasoned Brawler", "Win 500 battles.", K_STAT, 500, NULL, PORT_STAT_BATTLES_WON,
     C_BATTLE, 0, ITEM_POWER_PUNCH},
    {139, 25, T_BONUS, "enemies_1000", "Thousand Foes", "Defeat 1,000 enemies.", K_STAT, 1000, NULL, PORT_STAT_ENEMIES,
     C_BATTLE, 0, ITEM_POWER_SMASH},
    {140, 10, T_NONE, "grade_s", "Top Marks", "Earn an S battle grade.", K_STAT, 1, NULL, PORT_STAT_GRADE_S, C_BATTLE,
     0, ITEM_GOLD_STAR},
    {141, 10, T_NONE, "appeals_100", "Crowd Pleaser", "Appeal to the audience 100 times.", K_STAT, 100, NULL,
     PORT_STAT_APPEALS, C_BATTLE, 0, ITEM_SUPER_APPEAL_P},

    /* play as */
    {142, 10, T_NONE, "peach_chapter", "Royal Rescue", "Finish a chapter playing as Peach.", K_BIT, 0, "playas",
     PORT_PLAY_AS_PEACH - 1, C_PLAYAS, 0, ITEM_PEACHY_PEACH},
    {143, 10, T_NONE, "bowser_chapter", "King of the Koopas", "Finish a chapter playing as Bowser.", K_BIT, 0, "playas",
     PORT_PLAY_AS_BOWSER - 1, C_PLAYAS, 0, ITEM_BOWSER_BROS_MEAT},
    {144, 25, T_NONE, "playas_all", "Change of Cast", "Finish a chapter as Luigi, as Peach and as Bowser.", K_BITS, 3,
     "playas", 0, C_PLAYAS, 0, ITEM_SUPER_LUIGI1},
    {145, 25, T_NONE, "luigi_three", "Year of Luigi", "Finish three chapters playing as Luigi.", K_COUNTER, 3,
     "luigi_chapters", 0, C_PLAYAS, 0, ITEM_SUPER_LUIGI2},
    {146, 10, T_NONE, "cool_chapter", "Too Cool", "Finish a chapter with Cool Mode on.", K_COUNTER, 1, "cool_chapter",
     0, C_PLAYAS, 0, ITEM_ICICLE_POP},

    /* exploration */
    {147, 10, T_NONE, "troubles_10", "Odd Jobs", "Solve 10 troubles at the Trouble Center.", K_TROUBLES, 10, NULL, 0,
     C_EXPLORE, 0, ITEM_ROUTING_SLIP},
    {148, 10, T_MISS, "shines_early", "Early Bird", "Find 10 Shine Sprites before Chapter 3 is over.", K_COUNTER, 10,
     "shines_early", 0, C_EXPLORE, 0, ITEM_SHINE_SPRITE},
    {149, 25, T_NONE, "shines_half", "Sprite Spotter", "Find 21 Shine Sprites.", K_SHINES, 21, NULL, 0, C_COLLECT, 0,
     ITEM_SHINE_SPRITE},
    {150, 10, T_NONE, "sewer_pipes", "Plumbing Inspector", "Open every warp pipe in Rogueport's underground.", K_PIPES,
     5, NULL, 0, C_EXPLORE, 0, ITEM_UP_ARROW},
    {151, 10, T_NONE, "emails_30", "Pen Pal", "Read 30 letters on the Mailbox SP.", K_EMAILS, 30, NULL, 0, C_EXPLORE, 0,
     ITEM_MAILBOX_SP},
    {152, 10, T_NONE, "maps_hei", "Stop and Smell the Petals", "Visit every room of Petal Meadows.", K_AREA, 0, "hei",
     0, C_EXPLORE, 0, ITEM_FLOWER},
    {153, 10, T_NONE, "maps_gon", "Castle Crawler", "Visit every room of Hooktail Castle.", K_AREA, 0, "gon", 0,
     C_EXPLORE, 0, ITEM_DIAMOND_STAR},
    {154, 10, T_NONE, "maps_win", "Into the Woods", "Visit every room of Boggly Woods.", K_AREA, 0, "win", 0, C_EXPLORE,
     0, ITEM_HORSETAIL},
    {155, 10, T_NONE, "maps_mri", "Branching Out", "Visit every room of the Great Tree.", K_AREA, 0, "mri", 0,
     C_EXPLORE, 0, ITEM_PUNI_ORB},
    {156, 10, T_NONE, "maps_tou", "Ringside Seat", "Visit every room of Glitzville.", K_AREA, 0, "tou", 0, C_EXPLORE, 0,
     ITEM_CHAMPS_BELT},
    {157, 10, T_NONE, "maps_jin", "Steeple Chase", "Visit every room of Creepy Steeple.", K_AREA, 0, "jin", 0,
     C_EXPLORE, 0, ITEM_RUBY_STAR},
    {158, 10, T_NONE, "maps_muj", "Castaway", "Visit every room of Keelhaul Key.", K_AREA, 0, "muj", 0, C_EXPLORE, 0,
     ITEM_COCONUT},
    {159, 10, T_NONE, "maps_dou", "Grotto Spelunker", "Visit every room of the Pirate's Grotto.", K_AREA, 0, "dou", 0,
     C_EXPLORE, 0, ITEM_GROTTO_KEY},
    {160, 10, T_NONE, "maps_rsh", "Every Car, Every Cabin", "Visit every room of the Excess Express.", K_AREA, 0, "rsh",
     0, C_EXPLORE, 0, ITEM_TRAIN_TICKET},
    {161, 10, T_NONE, "maps_bom", "Cold Feet", "Visit every room of Fahr Outpost.", K_AREA, 0, "bom", 0, C_EXPLORE, 0,
     ITEM_SNOW_BUNNY},
    {162, 10, T_NONE, "maps_aji", "Infiltrator", "Visit every room of the X-Naut Fortress.", K_AREA, 0, "aji", 0,
     C_EXPLORE, 0, ITEM_DATA_DISK},
    {163, 10, T_NONE, "maps_las", "Shadow Walker", "Visit every room of the Palace of Shadow.", K_AREA, 0, "las", 0,
     C_EXPLORE, 0, ITEM_SKULL_GEM},

    /* collection */
    {164, 5, T_NONE, "full_bag", "Packed to the Brim", "Carry 20 items at once.", K_FULL_BAG, 20, NULL, 0, C_COLLECT, 0,
     ITEM_STRANGE_SACK},
    {165, 25, T_NONE, "badges_worn_50", "Fashion Plate", "Wear 50 different badges.", K_WORN, 50, NULL, 0, C_COLLECT, 0,
     ITEM_DOUBLE_DIP},
    {166, 25, T_NONE, "star_power_max", "Full Gauge", "Have all eight Star Power gauges.", K_STAR_POWER, 800, NULL, 0,
     C_COLLECT, 0, ITEM_SHOOTING_STAR},
    {167, 25, T_NONE, "level_50", "Veteran", "Reach level 50.", K_LEVEL, 50, NULL, 0, C_COLLECT, 0, ITEM_UP_ARROW},
    {168, 50, T_BONUS, "level_99", "Maxed Out", "Reach level 99.", K_LEVEL, 99, NULL, 0, C_COLLECT, 0, ITEM_UP_ARROW},
    {169, 25, T_NONE, "coins_spent", "Big Spender", "Spend 5,000 coins.", K_COUNTER, 5000, "coins_spent", 0, C_COLLECT,
     0, ITEM_GOLD_BAR_X3},
    {170, 25, T_BONUS, "coins_10000", "Coin Magnet", "Collect 10,000 coins.", K_STAT, 10000, NULL, PORT_STAT_COINS,
     C_COLLECT, 0, ITEM_COIN},
    {171, 10, T_NONE, "shop_prize", "Points Card", "Claim a shop-points prize.", K_SHOP_PRIZE, 1, NULL, 0, C_COLLECT, 0,
     ITEM_PLATINUM_CARD},

    /* modes */
    {172, 10, T_NONE, "quick_start_ch1", "Fast Forward", "Start in Rogueport and finish Chapter 1.", K_COUNTER, 1,
     "quick_start_ch1", 0, C_MODES, 0, ITEM_STOPWATCH},
    {173, 5, T_BONUS, "skips_50", "Seen It Before", "Skip 50 scenes.", K_COUNTER, 50, "scene_skips", 0, C_MODES, 0,
     ITEM_SLOW_GO},
    {174, 25, T_NONE, "mq_chapter", "Quest Master", "Finish a chapter in Master Quest.", K_COUNTER, 1, "mq_chapter", 0,
     C_MODES, 0, ITEM_SKULL_GEM},
    {175, 50, T_NONE, "mq_done", "Master of the Door", "Defeat the Shadow Queen in Master Quest.", K_COUNTER, 1,
     "mq_done", 0, C_MODES, 0, ITEM_STAR_KEY},
    {176, 25, T_NONE, "rando_everything", "Everything Shuffled",
     "Play an open-world file with every pool, option and entrance shuffle on.", K_COUNTER, 1, "rando_everything", 0,
     C_MODES, 0, ITEM_MYSTERY},
    {177, 10, T_NONE, "daily_done", "Daily Grind", "Reach the goal of a daily seed.", K_COUNTER, 1, "daily_done", 0,
     C_MODES, 0, ITEM_LOTTERY_PICK},
    {178, 25, T_BONUS, "daily_7", "Seven-Day Streak", "Reach the daily seed's goal seven days in a row.", K_COUNTER, 7,
     "daily_streak", 0, C_MODES, 0, ITEM_LOTTERY_PICK},
    {179, 50, T_NONE, "hardcore_game", "Iron Plumber", "Defeat the Shadow Queen on a hardcore (one-life) file.",
     K_COUNTER, 1, "hardcore_game", 0, C_MODES, 0, ITEM_LAST_STAND_P},

    /* secrets */
    {180, 5, T_BONUS, "secret_lost", "Better Luck Next Time", "Lose a battle.", K_STAT, 1, NULL, PORT_STAT_BATTLES_LOST,
     C_SECRET, F_SECRET, ITEM_DRIED_SHROOM},
    {181, 10, T_BONUS, "secret_flee_50", "Strategic Retreat", "Run away from 50 battles.", K_STAT, 50, NULL,
     PORT_STAT_BATTLES_FLED, C_SECRET, F_SECRET, ITEM_REPEL_CAPE},
    {182, 10, T_BONUS, "secret_spin_1000", "Dizzy Yet?", "Spin Jump 1,000 times in the field.", K_STAT, 1000, NULL,
     PORT_STAT_SPIN_JUMPS, C_SECRET, F_SECRET, ITEM_DIZZY_DIAL},
    {183, 25, T_BONUS, "secret_marathon", "Marathon", "Walk 42.195 kilometres.", K_STAT, 4219500, NULL,
     PORT_STAT_DISTANCE, C_SECRET, F_SECRET, ITEM_BOOTS},
    {184, 10, T_BONUS, "secret_hammer_1000", "Whack-a-Lot", "Swing the hammer 1,000 times in the field.", K_STAT, 1000,
     NULL, PORT_STAT_FIELD_HAMMERS, C_SECRET, F_SECRET, ITEM_HAMMER},
    {185, 25, T_BONUS, "secret_jumps_10000", "Jumpman", "Jump 10,000 times in the field.", K_STAT, 10000, NULL,
     PORT_STAT_FIELD_JUMPS, C_SECRET, F_SECRET, ITEM_JUMPMAN},
    {186, 10, T_BONUS, "secret_big_hit", "Fifty-Point Smash", "Deal 50 damage in a single hit.", K_STAT, 50, NULL,
     PORT_STAT_BEST_HIT, C_SECRET, F_SECRET, ITEM_POWER_RUSH},
    {187, 50, T_BONUS, "secret_100h", "Dedicated", "Play this file for 100 hours.", K_STAT, 100 * 3600 * 60, NULL,
     PORT_STAT_PLAY_FRAMES, C_SECRET, F_SECRET, ITEM_STOPWATCH},
    {188, 5, T_BONUS, "secret_broke", "Flat Broke", "Have no coins at all after Chapter 1.", K_BROKE, 1, NULL, 0,
     C_SECRET, F_SECRET, ITEM_COIN},
    {189, 10, T_BONUS, "secret_fp_1000", "Flower Power", "Spend 1,000 FP in battle.", K_STAT, 1000, NULL,
     PORT_STAT_FP_SPENT, C_SECRET, F_SECRET, ITEM_FP_PLUS},
    /* 0.6.0: a Paper Mario 64 save of the player's own found on this device (port/include/port/pm64_save.h): no ROM
       needed, so listed without one */
    {190, 5, T_BONUS, "pm64_save", "Star Rod Veteran",
     "Show Paper Cut a Paper Mario 64 save of your own (Games and mods: A Paper Mario save).", K_PM64_SAVE, 1, NULL, 0,
     C_PM64, 0, ITEM_SHOOTING_STAR, "pm64_save"},

    /* --- 0.6.0's modes and moves (a small set each, as the older modes have) ----------------------------------- */
    /* the Roguelike (rogue_meta_aurora.c) and the Pit of 1000 (pit1000_aurora.c, a run from the first floor) */
    {191, 25, T_NONE, "rogue_won", "Rave Reviews", "Win a Roguelike run.", K_COUNTER, 1, "rogue_won", 0, C_MODES, 0,
     ITEM_STAR_PIECE, "rogue"},
    {192, 25, T_NONE, "rogue_encore", "Encore!", "Win a Roguelike run at encore 3 or higher.", K_COUNTER, 3,
     "rogue_encore", 0, C_MODES, 0, ITEM_STAR_PIECE, "rogue"},
    {193, 25, T_NONE, "pit1000_100", "Deeper Still", "Reach floor 100 of the Pit of 1000.", K_COUNTER, 100,
     "pit1000_floor", 0, C_MODES, 0, ITEM_SKULL_GEM, "pit1000"},
    {194, 50, T_NONE, "pit1000_won", "A Thousand Trials", "Reach the bottom of the Pit of 1000.", K_COUNTER, 1,
     "pit1000_won", 0, C_MODES, 0, ITEM_SKULL_GEM, "pit1000"},
    /* the Box Office (playbill_aurora.c): a ticket spent, a mode's top rank */
    {195, 5, T_NONE, "box_bought", "Front Row Seat", "Buy something at the Box Office.", K_COUNTER, 1, "box_bought", 0,
     C_MODES, 0, ITEM_TRAIN_TICKET, "playbill"},
    {196, 25, T_NONE, "box_superstar", "Superstar", "Reach a mode's Superstar rank at the Box Office.", K_COUNTER, 1,
     "box_superstar", 0, C_MODES, 0, ITEM_GOLD_STAR, "playbill"},
    /* Brothers mode: the Bros. Attacks (bros_attacks_pc.c, bit = the move), Luigi as the partner (watchChapter) */
    {197, 5, T_NONE, "bros_attack", "Bros. Moves", "Use a Bros. Attack in Brothers mode.", K_BITS, 1, "bros_attacks", 0,
     C_BATTLE, 0, ITEM_L_EMBLEM},
    {198, 25, T_NONE, "bros_attacks_all", "Every Bros. Attack", "Use all seven Bros. Attacks.", K_BITS, 7,
     "bros_attacks", 0, C_BATTLE, 0, ITEM_W_EMBLEM},
    {199, 10, T_BONUS, "luigi_partner", "Green Sidekick",
     "Finish a chapter with Luigi as your partner in Brothers mode.", K_COUNTER, 1, "luigi_partner", 0, C_MULTI, 0,
     ITEM_L_EMBLEM},
    /* moves and ranks: the Spin Dash, Legend rank (port/include/port/pm64_spin.h, legend_rank.h) */
    {200, 10, T_NONE, "spin_dash_100", "Spin Cycle", "Spin Dash 100 times.", K_COUNTER, 100, "spin_dashes", 0,
     C_EXPLORE, 0, ITEM_TORNADO_JUMP},
    {201, 25, T_NONE, "legend_rank", "Legendary", "Raise a partner to Legend rank.", K_COUNTER, 1, "legend_rank", 0,
     C_COLLECT, 0, ITEM_ULTRA_STONE},
    /* Super Paper Mario linked (port/include/port/spm.h): a Pixl out with Mario, Flip to 3D with Tippi */
    {202, 5, T_BONUS, "pixl_partner", "Pixl Pal", "Travel with a Pixl.", K_COUNTER, 1, "pixl_out", 0, C_EXPLORE, F_SPM,
     ITEM_SHINE_SPRITE, "spm_pixls"},
    {203, 5, T_BONUS, "flip_3d", "A New Dimension", "Flip to 3D with Tippi.", K_COUNTER, 1, "flip_3d", 0, C_EXPLORE,
     F_SPM, ITEM_DIZZY_DIAL, "spm_pixls"},

    /* --- next release: the Box Office's goals as the Recomp list's mode set has them (playbill_aurora.c) ------ */
    {204, 10, T_NONE, "box_full_week", "Sold Out", "Play all three acts of a week's bill at the Box Office.", K_COUNTER,
     1, "box_full_week", 0, C_MODES, 0, ITEM_TRAIN_TICKET, "playbill"},
    {205, 25, T_NONE, "box_mode_goals", "Smash Hit", "Meet every Box Office goal of one mode.", K_COUNTER, 1,
     "box_mode_goals", 0, C_MODES, 0, ITEM_SUPER_APPEAL_P, "playbill"},

    /* --- next release: challenge seals (port/include/port/seals.h; bits: the chapter, kBoss's boss) ------------- */
    {206, 10, T_NONE, "seal_chapter", "Sealed", "Finish a chapter with a challenge rule on from its start.", K_BITS, 1,
     "seal_chapters", 0, C_BATTLE, 0, ITEM_DIAMOND_STAR, "challenge_seals"},
    {207, 50, T_NONE, "seal_chapters_all", "Signed and Sealed",
     "Finish the prologue and every chapter with a challenge rule on from each one's start.", K_BITS, 9,
     "seal_chapters", 0, C_BATTLE, 0, ITEM_CRYSTAL_STAR, "challenge_seals"},
    {208, 10, T_NONE, "seal_boss", "Seal of Approval", "Beat a boss with a challenge rule on since its chapter began.",
     K_BITS, 1, "seal_bosses", 0, C_BATTLE, 0, ITEM_SKULL_GEM, "challenge_seals"},
    {209, 50, T_NONE, "seal_story", "Sealed Adventure",
     "Finish the story with a challenge rule on from the new game to the end.", K_COUNTER, 1, "seal_story", 0,
     C_BATTLE, 0, ITEM_CHAMPS_BELT, "challenge_seals"},

    /* --- next release: side jobs in the world (port/include/port/side_jobs.h) ------------------------------------ */
    {260, 25, T_NONE, "parlor_gold", "Gold Pianta", "Win every medal of the Pianta Parlor league.", K_BITS, 12,
     "parlor_medals", 0, C_MODES, 0, ITEM_GOLD_BAR_X3, "parlor_league"},
    {261, 25, T_NONE, "zess_orders_10", "Zess T.'s Right Hand", "Bring Zess T. ten of her orders.", K_COUNTER, 10,
     "zess_orders", 0, C_MODES, 0, ITEM_ZESS_DELUXE, "zess_orders"},
    {262, 25, T_NONE, "photo_jobs_all", "Front Page", "Finish every photo assignment of Rogueport's reporter.",
     K_COUNTER, 10, "photo_jobs", 0, C_MODES, 0, ITEM_MARIO_POSTER, "photo_jobs"},
    /* --- next release: ballot 2's adventure extras (port/include/port/b2_adventure.h) --------------------------- */
    {280, 25, T_NONE, "wanted_all", "Most Wanted", "Collect every bounty on Rogueport's wanted posters.", K_COUNTER, 8,
     "wanted_bounties", 0, C_MODES, 0, ITEM_GOLD_BAR_X3, "wanted_posters"},
    {281, 10, T_NONE, "treasure_maps_5", "X Marks the Spot", "Dig up the treasure of five weekly treasure maps.",
     K_COUNTER, 5, "treasure_maps", 0, C_EXPLORE, 0, ITEM_GOLD_BAR, "treasure_maps"},
    {282, 25, T_NONE, "prince_mush", "Royal Bout", "Beat Prince Mush in an Exhibition Match.",
     K_COUNTER, 1, "prince_mush", 0, C_BATTLE, 0, ITEM_CHAMPS_BELT, "prince_mush"},
    /* --- next release: the PM64 dojo in Star Haven (pm64_dojo_aurora.c; the counter's bits: each fight's first win,
       b0 Chan .. b4 The Master's third round) --- */
    {283, 10, T_BONUS, "pm64_dojo_first", "First Degree", "Beat Chan in The Master's dojo.", K_BIT, 0, "pm64_dojo", 0,
     C_PM64, F_PM64, ITEM_POWER_PUNCH, "pm64_dojo"},
    {284, 25, T_BONUS, "pm64_dojo_diploma", "Master's Diploma", "Beat The Master's third round in his dojo.", K_BIT, 0,
     "pm64_dojo", 4, C_PM64, F_PM64, ITEM_POWER_RUSH, "pm64_dojo"},
    /* --- next release: Professor Frankly's field studies (port/include/port/field_study.h; the counter: the thesis
       given) --- */
    {236, 25, T_BONUS, "frankly_thesis", "Frankly's Thesis",
     "Fill the Tattle Log with every foe Professor Frankly's field studies can show you.", K_COUNTER, 1,
     "frankly_thesis", 0, C_COLLECT, 0, ITEM_RAGGED_DIARY, "field_study"},
    /* --- next release: flip-only secrets (port/include/port/flip_secrets.h; the save's flags, 24 rooms; flipping
       needs Tippi: Super Paper Mario linked) --- */
    {230, 10, T_NONE, "flip_secret", "Flip Side", "Find a secret only the flipped view shows.", K_FLIP_SECRETS, 1,
     NULL, 0, C_EXPLORE, F_SPM, ITEM_PAPER_CURSE, "flip_secrets"},
    {231, 50, T_NONE, "flip_secrets_all", "Depth Perception",
     "Find all 24 secrets only the flipped view shows, across the adventure.", K_FLIP_SECRETS, 24, NULL, 0,
     C_EXPLORE, F_SPM, ITEM_PAPER_CURSE, "flip_secrets"},
};
#define COUNT ((int)(sizeof(kList) / sizeof(kList[0])))

/* The leaderboards (Recomp Achievements' list, recomp_ach_pc.c), from what the modes already keep: a
 * counter's new best on this file is sent as it comes (key), or the mode sends its time itself
 * (portAchievementBoard; key NULL). An id is never reused. */
typedef struct Board {
    int id;
    const char* title;
    const char* note;
    const char* format; /* the list's: "value", "millisecs", "frames" */
    int lowerBetter;
    const char* key; /* the counter it follows, or NULL */
} Board;
static const Board kBoards[] = {
    {1, "Paper Tower", "The fastest climb to the top of the Paper Tower, unhelped.", "millisecs", 1, NULL},
    {2, "Pit of 1000", "The deepest floor of the Pit of 1000, from the first floor.", "value", 0, "pit1000_floor"},
    {3, "Roguelike encore", "The highest encore of a Roguelike run won.", "value", 0, "rogue_encore"},
    {4, "Endless Glitz Pit", "The most rounds won in one endless Glitz Pit run.", "value", 0, "glitz_rounds"},
    {5, "The whole adventure", "This file's play time when the end credits roll.", "frames", 1, NULL},
    {11, "Chapter 1 replay", "The fastest replay of Chapter 1 in chapter select.", "millisecs", 1, NULL},
    {12, "Chapter 2 replay", "The fastest replay of Chapter 2 in chapter select.", "millisecs", 1, NULL},
    {13, "Chapter 3 replay", "The fastest replay of Chapter 3 in chapter select.", "millisecs", 1, NULL},
    {14, "Chapter 4 replay", "The fastest replay of Chapter 4 in chapter select.", "millisecs", 1, NULL},
    {15, "Chapter 5 replay", "The fastest replay of Chapter 5 in chapter select.", "millisecs", 1, NULL},
    {16, "Chapter 6 replay", "The fastest replay of Chapter 6 in chapter select.", "millisecs", 1, NULL},
    {17, "Chapter 7 replay", "The fastest replay of Chapter 7 in chapter select.", "millisecs", 1, NULL},
    {18, "Chapter 8 replay", "The fastest replay of Chapter 8 in chapter select.", "millisecs", 1, NULL},
};
#define BOARDS ((int)(sizeof(kBoards) / sizeof(kBoards[0])))

static char sEarned[COUNT][11]; /* "YYYY-MM-DD", or "" */
static char sPath[1024];        /* the file's record, "" with no save file */
static char sFile[128];          /* for the page: "File 1 (Mario)" */
static char sName[32];          /* the player's name the record is for */
static int sFirstCheck;         /* the first check after a load: quiet */
static int* sOn;
static int sGuest; /* the record is a co-op guest's (guestRecord) */

/* the modes' counters (port/include/port/achievements.h), kept in the record as "c <key> <value>" */
#define COUNTERS 192 /* (0.6.0: about 100 used) */
static struct {
    char key[24];
    int value;
    int raised; /* raised since the record was loaded (portAchievementCounterAdd, _Max, _Bit) */
} sCounters[COUNTERS];
static int sCounterCount;
static int sCountersChanged;

static int counterIndex(const char* key, int make) {
    int i;
    for (i = 0; i < sCounterCount; i++) {
        if (strcmp(sCounters[i].key, key) == 0) {
            return i;
        }
    }
    if (!make || sCounterCount >= COUNTERS) {
        return -1;
    }
    snprintf(sCounters[sCounterCount].key, sizeof(sCounters[0].key), "%s", key);
    sCounters[sCounterCount].value = 0;
    sCounters[sCounterCount].raised = 0;
    return sCounterCount++;
}

static int* counterSlot(const char* key, int make) {
    const int i = counterIndex(key, make);
    return i >= 0 ? &sCounters[i].value : NULL;
}

/* a counter raised since the record was loaded: an achievement it reaches on the first check after the load was
   earned in play just now (a randomizer file's stamp as the map loads: Shuffled), not "already done" before */
static int counterRaisedSinceLoad(const char* key) {
    const int i = key != NULL ? counterIndex(key, 0) : -1;
    return i >= 0 && sCounters[i].raised;
}

/* counted only as the achievements would be given: on, a file loaded, the practice tools not used */
static int counting(void) {
    return sOn != NULL && *sOn && sPath[0] != '\0' && !portPracticeTainted();
}

/* A mode lends Mario a pouch, its maps or the story's words (port/include/port/mode_lending.h): the game state
 * isn't the file's, so nothing is read from it (the raid's level 30, its seven partners and 800 SP earned "Full
 * Party", "Seasoned" and "Full Gauge" on a fresh file, the dojo's badges "Fashion Plate"). The modes' own
 * achievements still count: they come from the modes' calls (the counters), not from the pouch. */
static int lending(void) {
#ifdef TTYD_BACKEND_AURORA
    return portModeLending() != 0;
#else
    return 0;
#endif
}

/* a lent pouch alone (a boss rush on Mario's own loadout is his: its battles count) */
static int lentPouch(void) {
#ifdef TTYD_BACKEND_AURORA
    return (portModeLending() & PORT_LEND_POUCH) != 0;
#else
    return 0;
#endif
}

/* the kinds read from the modes' counters and the lifetime stats, not from the game's state */
static int countersOnly(Kind k) {
    return k == K_COUNTER || k == K_BITS || k == K_BIT || k == K_PARTY || k == K_STAT;
}

static void counterChanged(const char* key) {
    const int i = counterIndex(key, 0);
    int b;
    if (i >= 0) {
        sCounters[i].raised = 1;
        for (b = 0; b < BOARDS; b++) {
            if (kBoards[b].key != NULL && strcmp(kBoards[b].key, key) == 0) {
                portRecompAchBoard(kBoards[b].id, sCounters[i].value); /* (a new best of the file's) */
            }
        }
    }
    sCountersChanged = 1;
}

void portAchievementBoard(int id, long long value) {
    if (!counting() || value < 0) {
        return;
    }
    portRecompAchBoard(id, value > 0x7FFFFFFF ? 0x7FFFFFFF : (int)value);
}

void portAchievementCounterAdd(const char* key, int n) {
    int* v;
    if (key == NULL || n == 0 || !counting() || (v = counterSlot(key, 1)) == NULL) {
        return;
    }
    *v += n;
    counterChanged(key);
}

void portAchievementCounterMax(const char* key, int value) {
    int* v;
    if (key == NULL || !counting() || (v = counterSlot(key, 1)) == NULL || value <= *v) {
        return;
    }
    *v = value;
    counterChanged(key);
}

void portAchievementCounterBit(const char* key, int bit) {
    int* v;
    if (key == NULL || bit < 0 || bit > 30 || !counting() || (v = counterSlot(key, 1)) == NULL ||
        (*v & (1 << bit)) != 0) {
        return;
    }
    *v |= 1 << bit;
    counterChanged(key);
}

int portAchievementCounter(const char* key) {
    const int* v = key != NULL ? counterSlot(key, 0) : NULL;
    return v != NULL ? *v : 0;
}

#define TOASTS 8
static int sToasts[TOASTS];
static double sToastTimes[TOASTS];
static int sToastCount;

int portAchievementToastsPending(void) {
    return sToastCount;
}

/* --- counting ---------------------------------------------------------------- */

static int bitCount(unsigned v) {
    int n = 0;
    for (; v != 0; v &= v - 1) {
        n++;
    }
    return n;
}

static int countNamed(const char* part, int lo, int hi, int* total) {
    int i, n = 0;
    *total = 0;
    for (i = 0; i < portGswfNamesCount; i++) {
        const PortNamedValue* v = &portGswfNames[i];
        if (v->value >= lo && v->value <= hi && strstr(v->name, part) != NULL) {
            (*total)++;
            n += swGet(v->value) ? 1 : 0;
        }
    }
    return n;
}

/* the Journal's own counts (win_log.c) */
static int countRecipes(int* total) {
    int i, n = 0;
    *total = 0;
    for (i = WIN_RECIPE_MIN; i < ITEM_MAX; i++) {
        if (itemDataTable[i].type_sort_order != -1) {
            (*total)++;
            n += swGet(WIN_RECIPE_COOKED_SW(i - WIN_RECIPE_MIN)) ? 1 : 0;
        }
    }
    return n;
}

static int countBadges(int* total) {
    int i, n = 0;
    *total = 0;
    for (i = BADGE_MIN; i < 0x153; i++) {
        if (itemDataTable[i].type_sort_order != -1) {
            (*total)++;
            n += swGet(i - BADGE_MIN + GSWF_BADGE_FOUND_BASE) ? 1 : 0;
        }
    }
    return n;
}

static int countTattles(int* total) {
    int i, n = 0;
    *total = 0;
    for (i = 1; i < 0xD8; i++) {
        if (battleGetUnitMonosiriPtr(i)->tattleLogTag == NULL || i == UNIT_BELDAM_CHAPTER2 ||
            i == UNIT_MARILYN_CHAPTER2 || i == UNIT_DOOPLISS_CHAPTER4_FIGHT1 || i == UNIT_BOWSER_CHAPTER3) {
            continue;
        }
        (*total)++;
        n += swGet(i + GSWF_TATTLE_BASE) ? 1 : 0;
    }
    return n;
}

/* (port/include/port/postgame_extra.h) */
void portJournalCounts(int* tattles, int* tattleTotal, int* badges, int* badgeTotal, int* recipes, int* recipeTotal) {
    *tattles = countTattles(tattleTotal);
    *badges = countBadges(badgeTotal);
    *recipes = countRecipes(recipeTotal);
}

int portGoldMedal(void) {
    int t[6];
    if (gp == NULL) {
        return 0;
    }
    portJournalCounts(&t[0], &t[1], &t[2], &t[3], &t[4], &t[5]);
    return t[1] > 0 && t[0] >= t[1] && t[2] >= t[3] && t[4] >= t[5];
}

/* the badges worn, as bits of four counters ("worn0".."worn3", 30 badges each: BADGE_MIN + i) */
#define WORN_SETS 4
static int countWorn(void) {
    static const char* const kKeys[WORN_SETS] = {"worn0", "worn1", "worn2", "worn3"};
    int i, n = 0;
    for (i = 0; i < WORN_SETS; i++) {
        n += bitCount((unsigned)portAchievementCounter(kKeys[i]));
    }
    return n;
}

static void wornNow(const PouchData* pouch) {
    static const char* const kKeys[WORN_SETS] = {"worn0", "worn1", "worn2", "worn3"};
    int i;
    for (i = 0; i < MAX_BADGES; i++) {
        const int k = pouch->equippedBadges[i] - BADGE_MIN;
        if (pouch->equippedBadges[i] != 0 && k >= 0 && k < WORN_SETS * 30) {
            portAchievementCounterBit(kKeys[k / 30], k % 30);
        }
    }
}

/* the six party games, each won at least once */
static int partyGamesWon(void) {
    static const char* const kKeys[] = {"versus_won", "raid_wins", "bossrush_won", "quiz_won", "cards_won", "bingo_line"};
    int i, n = 0;
    for (i = 0; i < (int)(sizeof(kKeys) / sizeof(kKeys[0])); i++) {
        n += portAchievementCounter(kKeys[i]) > 0 ? 1 : 0;
    }
    return n;
}

static int progress(const Achievement* a, int* goal) {
    PouchData* pouch = pouchGetPtr();
    int total = 0, n = 0, i;
    switch (a->kind) {
    case K_STORY:
        *goal = 1;
        return swStoryPeek() >= a->a;
    case K_FLAG:
        *goal = 1;
        return swGet(a->a) ? 1 : 0;
    case K_STAR_PIECES:
        n = countNamed("STAR_PIECE", GSWF_GOR00_STAR_PIECE, GSWF_GOR00_STAR_PIECE + 99, &total);
        break;
    case K_SHINES:
        n = countNamed("SHINE_SPRITE", 0, 0x7FFFFFFF, &total);
        break;
    case K_RECIPES:
        n = countRecipes(&total);
        break;
    case K_BADGES:
        n = countBadges(&total);
        break;
    case K_TATTLES:
        n = countTattles(&total);
        break;
    case K_GOLD:
        *goal = 3;
        {
            int t[6];
            portJournalCounts(&t[0], &t[1], &t[2], &t[3], &t[4], &t[5]);
            return (t[0] >= t[1]) + (t[2] >= t[3]) + (t[4] >= t[5]);
        }
    case K_TROUBLES:
        total = 30;
        for (i = 1; i <= total; i++) {
            n += swGet(GSWF_TROUBLE_SOLVED_BASE + i) ? 1 : 0;
        }
        break;
    case K_PARTNERS:
        total = a->a;
        for (i = PARTNER_GOOMBELLA; i <= PARTNER_MSMOWZ; i++) {
            /* (Ms. Mowz's slot held by Paper Mario 64's Watt alone isn't her: port/include/port/pm64.h) */
            n += (pouch->partyData[i].flags & POUCH_PARTY_FLAG_JOINED) && !portPm64SlotStandIn(i) ? 1 : 0;
        }
        break;
    case K_LEVEL:
        *goal = a->a;
        return pouch->level;
    case K_COINS:
        *goal = a->a;
        return pouch->coins;
    case K_COUNTER:
        *goal = a->a;
        return portAchievementCounter(a->key);
    case K_ROOMS:
        n = portAreaMapsVisited(&total);
        break;
    case K_AREA: {
        /* the game's thread and the page's both come here: one each (a shared one
         * filled by both at once would run past its tables) */
        PortAreaView view;
        if (!portAreaMapBuild(a->key, &view)) {
            *goal = 0;
            return 0;
        }
        *goal = view.roomCount;
        return view.visited;
    }
    case K_BITS:
        *goal = a->a != 0 ? a->a : PORT_PM64_BADGES_BEFORE_SPIN; /* (0: Rowf's, every badge of his) */
        if (a->a == 0) {
            /* (the Spin Dash's badges, 0.5.1, are his only with that setting on: not needed, as before them) */
            return bitCount((unsigned)portAchievementCounter(a->key) & ((1u << PORT_PM64_BADGES_BEFORE_SPIN) - 1u));
        }
        if (strcmp(a->key, "pm64_bosses") == 0) {
            /* the ten bosses' bits only: a record from before 0.5.0 may hold bit 10, the Koopa Bros.' rematch (a
               refight of it set it), which counted towards "all ten" */
            return bitCount((unsigned)portAchievementCounter(a->key) & ((1u << PM64_BOSS_RUSH_FIGHTS) - 1u));
        }
        return bitCount((unsigned)portAchievementCounter(a->key));
    case K_BIT:
        *goal = 1;
        return (portAchievementCounter(a->key) >> a->b) & 1;
    case K_STAT: {
        const PortStats* s = portStatsFile();
        long long v = s != NULL && a->b >= 0 && a->b < PORT_STAT_COUNT ? s->v[a->b] : 0;
        *goal = a->a;
        return v > 0x7FFFFFFF ? 0x7FFFFFFF : (int)v;
    }
    case K_PARTY:
        *goal = a->a;
        return partyGamesWon();
    case K_PIPES:
        *goal = 5;
        return (swGet(GSWF_TIK16_PIPE_MRI_OPEN) ? 1 : 0) + (swGet(GSWF_TIK16_PIPE_NOK_OPEN) ? 1 : 0) +
               (swGet(GSWF_TIK17_PIPE_PIK_OPEN) ? 1 : 0) + (swGet(GSWF_TIK17_PIPE_MUJ_OPEN) ? 1 : 0) +
               (swGet(GSWF_TIK08_TWILIGHT_PIPE_REACHED) ? 1 : 0);
    case K_EMAILS:
        *goal = a->a;
        for (i = 0; i < 4; i++) {
            n += bitCount(pouch->emailReadFlags[i]);
        }
        return n;
    case K_STAR_POWER:
        *goal = 8;
        return pouch->maximumSP / 100;
    case K_FULL_BAG:
        *goal = a->a;
        for (i = 0; i < MAX_HELD_ITEMS; i++) {
            n += pouch->heldItems[i] != 0 ? 1 : 0;
        }
        return n;
    case K_WORN:
        *goal = a->a;
        return countWorn();
    case K_SHOP_PRIZE:
        *goal = 1;
        return pouch->shopPointRewardFlags != 0;
    case K_BROKE:
        *goal = 1;
        return swStoryPeek() >= STORY_STG2_00_BOGGLY_WOODS && pouch->coins == 0;
    case K_PM64_DISHES:
        total = portPm64DishCount();
        for (i = 0; i < total; i++) {
            n += portPm64FoodCooked(PORT_PM64_FOOD_MIN + i) ? 1 : 0;
        }
        break;
    case K_PM64_FOES:
        total = portPm64EnemyCount();
        for (i = 0; i < total; i++) {
            n += portPm64EnemySeen(i) ? 1 : 0;
        }
        break;
    case K_FLIP_SECRETS:
        *goal = a->a;
        return bitCount(portFlipSecretsMask());
    case K_PM64_SAVE:
        *goal = 1;
        return portLabOn("pm64_save") ? portPm64SaveFound() : 0;
    }
    *goal = a->a != 0 && a->a < total ? a->a : total;
    return n;
}

static int pm64Shown(void) {
    return portPm64Linked() != PM64_NONE;
}

static int spmShown(void) {
    return portSpmLinked() != 0;
}

/* --- what the game does, watched (each poll; the battle's end and a Special move from the battle) --- */

/* the chapters' ends (the next one's start), the prologue's not counted */
static const int kChapterEnds[] = {
    STORY_STG2_00_BOGGLY_WOODS, STORY_STG3_00_WELCOME_TO_GLITZVILLE, STORY_STG4_00_WELCOME_TO_STAGE_4,
    STORY_STG5_00_LOGBOOK,      STORY_STG6_00_START,                 STORY_STG7_00_START,
    STORY_STG8_00_START,        STORY_STG8_END_AFTER_THE_BATTLE,
};
static int sPrevStory = -1;
static unsigned sTeamBonuses;
static int sBossHere; /* a chapter boss in this battle (seen while it was up) */

/* the chapter bosses (rules_pc.c's bounties) */
static int chapterBoss(int kind) {
    switch (kind) {
        case UNIT_BLOOPER:
        case UNIT_GOLD_FUZZY:
        case UNIT_HOOKTAIL:
        case UNIT_MAGNUS:
        case UNIT_BELDAM_CHAPTER2:
        case UNIT_MACHO_GRUBBA:
        case UNIT_RAWK_HAWK:
        case UNIT_DOOPLISS_CHAPTER4_FIGHT2:
        case UNIT_CORTEZ:
        case UNIT_LORD_CRUMP_CHAPTER5:
        case UNIT_SMORG:
        case UNIT_MAGNUS2_0:
        case UNIT_GLOOMTAIL:
        case UNIT_BELDAM_CHAPTER8:
        case UNIT_DOOPLISS_CHAPTER8:
        case UNIT_BOWSER_CHAPTER8:
        case UNIT_GRODUS:
        case UNIT_SHADOW_QUEEN_DEMON:
        case UNIT_BONETAIL:
            return 1;
    }
    return 0;
}

static void bossLook(BattleWork* wp) {
    int i;
    for (i = 0; wp != NULL && i < BATTLE_UNIT_MAX; i++) {
        const BattleUnit* u = wp->units[i];
        if (u != NULL && u->alliance == 1 && chapterBoss(u->currentKind)) {
            sBossHere = 1;
        }
    }
}

void portAchievementsBattleOver(BattleWork* wp, int result) {
    const BattleActRecord* r;
    const BattleUnit* m;
    if (wp == NULL || !counting() || lentPouch()) {
        sBossHere = 0; /* (a lent loadout's battle: its level 30 and 800 SP aren't the file's) */
        return;
    }
    r = &wp->actRecord;
    m = BattleGetMarioPtr(wp);
    bossLook(wp);
    /* Mario's first strike (the field's hit into the battle: 1-6 his jumps and hammers) */
    if (wp->fbatInfo != NULL && wp->fbatInfo->partyId >= 1 && wp->fbatInfo->partyId <= 6) {
        portAchievementCounterAdd("first_strikes", 1);
    }
    if (result == 1 && m != NULL) {
        if (sBossHere && r->marioDamageTaken == 0) {
            portAchievementCounterMax("boss_flawless", 1);
        }
        if (m->currentHp == 1) {
            portAchievementCounterMax("win_1hp", 1);
        }
        if (m->statusFlags & (STATUS_FLAG_DANGER | STATUS_FLAG_PERIL)) {
            portAchievementCounterMax("win_danger", 1);
        }
        if (r->turnCount <= 1) {
            portAchievementCounterMax("win_one_turn", 1);
        }
        if (r->marioHammerMoves > 0 && r->marioJumpMoves == 0 && r->marioSpecialAttacks + r->marioSpecialSupports == 0 &&
            r->marioAttackItems + r->marioSupportItems == 0) {
            portAchievementCounterMax("hammer_only", 1);
        }
    }
    sBossHere = 0;
}

void portAchievementsSpecialUsed(const void* weapon) {
    int i;
    if (portTurnReplayPlaying()) {
        return; /* (a turn's instant replay: counted when it was played) */
    }
    if (lentPouch()) {
        return; /* (a loadout lends every Star Power: "Star Studded" isn't the file's) */
    }
    for (i = 0; i < 8; i++) {
        if (weapon != NULL && weapon == (const void*)superActionTable[i]) {
            portAchievementCounterBit("specials", i);
        }
    }
}

/* each poll, a file being counted: what the game state says now */
static void watch(const PouchData* pouch) {
    const int story = swStoryPeek();
    int i;
    /* in a battle: a chapter boss among the enemies (it may be gone by the end) */
    if (seqGetSeq() == SEQ_BATTLE) {
        bossLook(_battleWorkPointer);
    }
    /* co-op: four players; a lent partner come; team bonuses; an online guest; four games linked */
    if (portCoopPlayers() >= 4 || (portStateSyncCoopOn() && portStateSyncPlayersNow() >= 4)) {
        portAchievementCounterMax("coop_four", 1);
    }
    if (portStateSyncLinked() && portStateSyncPlayersNow() >= 4) {
        portAchievementCounterMax("online_four", 1);
    }
    if (portStateSyncLinked() && portStateSyncMe() >= 2) {
        portAchievementCounterMax("online_guest", 1);
    }
    for (i = 1; i <= 3; i++) {
        const int c = portCoopCharacterOf(i);
        if (c >= 1 && c <= 7 && !partyChkJoin((PartyId)c)) {
            portAchievementCounterMax("lent_partner", 1);
        }
    }
    if (portTeamBonusShown() > sTeamBonuses) {
        portAchievementCounterAdd("team_bonus", (int)(portTeamBonusShown() - sTeamBonuses));
    }
    sTeamBonuses = portTeamBonusShown();
    /* the badges worn; Shine Sprites found early */
    wornNow(pouch);
    if (story < STORY_STG4_00_WELCOME_TO_STAGE_4) {
        int total;
        portAchievementCounterMax("shines_early", countNamed("SHINE_SPRITE", 0, 0x7FFFFFFF, &total));
    }
    /* 0.6.0: a Pixl out with Mario; a partner at Legend rank */
    if (spmShown() && pixlOut() > PIXL_NONE) {
        portAchievementCounterMax("pixl_out", 1);
    }
    for (i = 1; i <= 7; i++) {
        if (portLegendRank(i)) {
            portAchievementCounterMax("legend_rank", 1);
            break;
        }
    }
    /* Paper Mario 64: the partner out, Rowf's badges owned */
    if (pm64Shown()) {
        const int out = portPm64PartnerOut();
        if (out >= PM64_PARTNER_GOOMBARIO && out <= PM64_PARTNER_BOW) {
            portAchievementCounterBit("pm64_party", out);
        }
        for (i = 0; i < MAX_BADGES; i++) {
            const int k = portPm64BadgeIndex(pouch->badges[i]);
            if (k >= 0) {
                portAchievementCounterBit("pm64_rowf", k);
            }
        }
    }
}

/* each frame: a chapter over, and how it was played (as the modes' watch: the story's rise seen in the field or a
 * battle, the story set by a load not counted) */
static void watchChapter(void) {
    const int story = swStoryPeek();
    int i;
    if (sPrevStory >= 0 && story > sPrevStory && seqGetSeq() == SEQ_GAME) {
        for (i = 0; i < (int)(sizeof(kChapterEnds) / sizeof(kChapterEnds[0])); i++) {
            if (sPrevStory < kChapterEnds[i] && story >= kChapterEnds[i]) {
                const int as = portPlayAs();
                if (portCoopPlayers() >= 2 || portStateSyncCoopOn()) {
                    portAchievementCounterMax("coop_chapter", 1);
                }
                if (portBrothersOn()) {
                    portAchievementCounterMax("brothers_chapter", 1);
                    if (portBrothersLuigiPartner()) {
                        portAchievementCounterMax("luigi_partner", 1);
                    }
                }
                if (as == PORT_PLAY_AS_LUIGI || as == PORT_PLAY_AS_PEACH || as == PORT_PLAY_AS_BOWSER) {
                    portAchievementCounterBit("playas", as - 1); /* (bits 0-2: Luigi, Peach, Bowser) */
                }
                if (as == PORT_PLAY_AS_LUIGI) {
                    portAchievementCounterAdd("luigi_chapters", 1);
                }
                if (portFunOn(PORT_FUN_COOL)) {
                    portAchievementCounterMax("cool_chapter", 1);
                }
                if (i == 0 && portAchievementCounter("quick_start") > 0) {
                    portAchievementCounterMax("quick_start_ch1", 1);
                }
                if (portMasterQuestActive() != NULL && (portRemix2Fights() == PORT_RX_FIGHTS_MASTER ||
                                                        portRemix2Fights() == PORT_RX_FIGHTS_CUSTOM)) {
                    /* (Master Quest's fights, its own or a set of the player's; since Remix took Master Quest in,
                       its Remixed fights or area traits alone made portMasterQuestActive too, and a plain Remix
                       chapter gave "Quest Master") */
                    portAchievementCounterMax("mq_chapter", 1);
                    if (i == 7) {
                        portAchievementCounterMax("mq_done", 1);
                    }
                }
            }
        }
    }
    sPrevStory = story;
}

/* each frame: Paper Mario 64's partners' field moves (short, so not left to the poll) */
static void watchFrame(void) {
    static int sSpinning;
    const MarioWork* mario;
    const PartyEntry* party;
    int out;
    /* 0.6.0: a Spin Dash begun (TTYD's own or Paper Mario 64's), Flip to 3D turned */
    {
        const int spinning = seqGetSeq() == SEQ_GAME && portSpinDashMoving();
        if (spinning && !sSpinning) {
            portAchievementCounterAdd("spin_dashes", 1);
        }
        sSpinning = spinning;
    }
    if (seqGetSeq() == SEQ_GAME && spmShown() && portFlip3dFlipped()) {
        portAchievementCounterMax("flip_3d", 1);
    }
    if (seqGetSeq() != SEQ_GAME || !pm64Shown() || (out = portPm64PartnerOut()) <= 0) {
        return;
    }
    mario = marioGetPtr();
    party = mario != NULL && mario->currPartySlotId[0] >= 0 ? partyGetPtr(mario->currPartySlotId[0]) : NULL;
    if ((party != NULL && party->runMode == 3) /* (its field move: partyDoWork) */ ||
        (out == PM64_PARTNER_SUSHIE && portPm64Swimming()) || (out == PM64_PARTNER_BOW && portPm64BowVeil() > 0)) {
        portAchievementCounterBit("pm64_field", out);
    }
}

/* --- the record -------------------------------------------------------------- */

/* The record is never started over (a player's report, 0.6.0 EU Android: achievements lost every so often).
 * Written whole (port/file_write.h: a temp file renamed over it), then the same again as "<record>.prev", its
 * backup: a record found unreadable, emptied or cut short is read back from that. */
static void backupPath(const char* path, char* out, size_t cap) {
    snprintf(out, cap, "%s.prev", path);
}

static int writeRecordTo(const char* path) {
    FILE* f;
    int i;
    f = portFileWriteOpen(path, "w");
    if (f == NULL) {
        return 0;
    }
    fprintf(f, "name=%s\n", sName);
    for (i = 0; i < COUNT; i++) {
        if (sEarned[i][0] != '\0') {
            fprintf(f, "%d %s\n", kList[i].num, sEarned[i]);
        }
    }
    for (i = 0; i < sCounterCount; i++) {
        fprintf(f, "c %s %d\n", sCounters[i].key, sCounters[i].value);
    }
    return portFileWriteClose(f, path);
}

static void save(void) {
    char prev[1040];
    if (sPath[0] == '\0') {
        return;
    }
    portPracticeGameDir("Achievements");
    if (sGuest) {
        portPracticeGameDir("Achievements/coop");
    }
    if (!writeRecordTo(sPath)) {
        static int sSaid;
        if (!sSaid) {
            sSaid = 1;
            printf("[achievement] %s couldn't be written: kept in memory, tried again\n", sPath);
            fflush(stdout);
        }
        sCountersChanged = 1; /* (tried again at the next check) */
        return; /* (the backup left as it was: the last whole record) */
    }
    backupPath(sPath, prev, sizeof(prev));
    writeRecordTo(prev);
}

/* a co-op guest (no save file of its own): its record is its copy of the host's adventure's,
 * <user>/Achievements/coop/<game id>/<host>_<room>.txt (coop_save_pc.c's name for the copy) */

static int sAdopted; /* the record was a guest's, kept as this file ("name=*"): it takes the file's name */
static char sOwnPath[1024], sOwnName[32], sOwnFile[128]; /* the record before joining as a guest ("" none) */

static void loadRecord(void);

static void guestRecord(void) {
    char key[96], path[1024];
    const int guest = portStateSyncCoopGuest();
    if (!guest) {
        /* the session over (or the host's link gone a moment). The host's world still in this game's memory
           (portStateSyncCopyHeld: "where now", Try again, played on until the title or a file): the guest's record
           keeps counting it. Gone (left before the first merge, or the title reached): the file played before
           joining has its record back, so a guest who plays on counts there */
        if (sGuest && !portStateSyncCopyHeld()) {
            save();
            sGuest = 0;
            snprintf(sPath, sizeof(sPath), "%s", sOwnPath);
            snprintf(sName, sizeof(sName), "%s", sOwnName);
            snprintf(sFile, sizeof(sFile), "%s", sOwnFile);
            if (sPath[0] != '\0') {
                loadRecord();
                printf("[achievement] the co-op session over: back to %s\n", sFile);
                fflush(stdout);
            }
        }
        return;
    }
    portCoopCopyKey(portStateSyncPlayerName(1), portStateSyncCode(), key, sizeof(key));
    snprintf(path, sizeof(path), "%s/Achievements/coop/%s/%s.txt", portPracticeUserDir(), PORT_GAME_ID, key);
    if (sGuest && strcmp(path, sPath) == 0) {
        return;
    }
    if (sPath[0] != '\0') {
        save(); /* (the file played before joining: its record as it stood) */
    }
    if (!sGuest) {
        /* (that file's record, for when the session is over: back to it) */
        snprintf(sOwnPath, sizeof(sOwnPath), "%s", sPath);
        snprintf(sOwnName, sizeof(sOwnName), "%s", sName);
        snprintf(sOwnFile, sizeof(sOwnFile), "%s", sFile);
    }
    sGuest = 1;
    snprintf(sPath, sizeof(sPath), "%s", path);
    snprintf(sName, sizeof(sName), "%s", key);
    snprintf(sFile, sizeof(sFile), portTr("Co-op (%.40s)"), portStateSyncPlayerName(1));
    loadRecord();
    printf("[achievement] a co-op guest: kept as %s\n", key);
    fflush(stdout);
}

/* the guest's copy kept in file slot (coop_copy_pc.c, the launcher): its record goes with it, to be that file's */
void portAchievementsCoopCopyKept(int slot) {
    char key[96], from[1024], to[1024], line[128];
    FILE *in, *out;
    if (slot < 0 || slot > 3 || !portCoopCopyPendingKey(key, sizeof(key))) {
        return;
    }
    snprintf(from, sizeof(from), "%s/Achievements/coop/%s/%s.txt", portPracticeUserDir(), PORT_GAME_ID, key);
    snprintf(to, sizeof(to), "%s/Achievements/%s/file%d.txt", portPracticeUserDir(), PORT_GAME_ID, slot + 1);
    if (sGuest && strcmp(sPath, from) == 0) {
        save();
    }
    portPracticeGameDir("Achievements");
    if ((out = portFileWriteOpen(to, "w")) == NULL) {
        return;
    }
    fprintf(out, "name=*\n"); /* (the file's player name, taken when it's loaded: the save's own encoding) */
    if ((in = portFopen(from, "r")) != NULL) {
        while (fgets(line, sizeof(line), in) != NULL) {
            if (strncmp(line, "name=", 5) != 0 && strncmp(line, "c coop_copy ", 12) != 0) {
                fputs(line, out);
            }
        }
        fclose(in);
    }
    fprintf(out, "c coop_copy 1\n"); /* (Souvenir) */
    if (!portFileWriteClose(out, to)) {
        printf("[achievement] the co-op copy's record couldn't be kept for file %d\n", slot + 1);
        fflush(stdout);
        return; /* (the guest's record stays where it was) */
    }
    portRemove(from); /* (only once the file's is in place) */
    {
        char prev[1040];
        backupPath(from, prev, sizeof(prev));
        portRemove(prev); /* (its backup too: never read back as the guest's again) */
        backupPath(to, prev, sizeof(prev));
        portRemove(prev); /* (the slot's old backup: the copy's record is the file's now, whole) */
    }
    if (sGuest && strcmp(sPath, from) == 0) {
        /* (the copy still played on: counted as that file's, its name taken when the file is loaded) */
        sGuest = 0;
        sOwnPath[0] = '\0';
        snprintf(sPath, sizeof(sPath), "%s", to);
        snprintf(sName, sizeof(sName), "*");
        snprintf(sFile, sizeof(sFile), portTr("File %d"), slot + 1);
        loadRecord();
    }
    printf("[achievement] the co-op copy's record kept for file %d\n", slot + 1);
    fflush(stdout);
}

void portAchievementsFileLoaded(void) {
    sPrevStory = -1;
    sBossHere = 0;
    sTeamBonuses = portTeamBonusShown();
    sGuest = 0;
    if (gp == NULL || gp->lastSlot < 0 || gp->lastSlot > 3) {
        sPath[0] = '\0';
        return;
    }
    if (portReplayPlaying()) {
        /* a replay's start loaded into its recorded slot (replay.cpp), maybe another player's: not this file's
           play, so nothing of it read or written into the file's record */
        sPath[0] = '\0';
        printf("[achievement] a replay plays: no file's record meanwhile\n");
        fflush(stdout);
        return;
    }
    snprintf(sName, sizeof(sName), "%.16s", (const char*)gp->playerName);
    snprintf(sPath, sizeof(sPath), "%s/Achievements/%s/file%d.txt", portPracticeUserDir(), PORT_GAME_ID,
             (int)gp->lastSlot + 1);
    snprintf(sFile, sizeof(sFile), portTr("File %d (%s)"), (int)gp->lastSlot + 1, sName);
    loadRecord();
}

static int indexOfNum(int num) {
    int i;
    for (i = 0; i < COUNT; i++) {
        if (kList[i].num == num) {
            return i;
        }
    }
    return -1;
}

/* one record file read into sEarned and the counters, kept with what is there already (a union: an earned one
   stays earned, a counter keeps the higher value). 0: no file. *whole: it had its name line and every line's end;
   *other: the name in it, when it isn't sName's (nor "*") */
static int readRecord(const char* path, int* whole, int* migrated, char* other, size_t otherCap) {
    char line[128];
    FILE* f = portFopen(path, "r");
    int named = 0, cut = 0, i;
    *whole = 0;
    if (other != NULL && otherCap > 0) {
        other[0] = '\0';
    }
    if (f == NULL) {
        return 0;
    }
    while (fgets(line, sizeof(line), f) != NULL) {
        char id[64], date[16];
        const size_t len = strlen(line);
        if (len > 0 && line[len - 1] != '\n' && feof(f)) {
            cut = 1; /* (every line is written with its end: one without is a file cut short, not read) */
            break;
        }
        line[strcspn(line, "\r\n")] = '\0';
        if (strncmp(line, "name=", 5) == 0) {
            named = 1;
            if (strcmp(line + 5, "*") == 0) {
                sAdopted = 1;
            } else if (strcmp(line + 5, sName) != 0 && other != NULL && otherCap > 0) {
                snprintf(other, otherCap, "%s", line + 5);
            }
            continue;
        }
        /* (a record under another name is kept too: a file's achievements are never started over) */
        if (line[0] == 'c' && line[1] == ' ') {
            char key[24];
            int value, existed;
            int* v;
            if (sscanf(line + 2, "%23s %d", key, &value) == 2) {
                existed = counterIndex(key, 0) >= 0;
                if ((v = counterSlot(key, 1)) != NULL && (!existed || value > *v)) {
                    *v = value;
                }
            }
            continue;
        }
        if (sscanf(line, "%63s %15s", id, date) != 2) {
            continue;
        }
        /* "<number> <date>"; a record from before the numbers: "<name key> <date>", migrated (written back
           as the number with the next save) */
        if (id[0] >= '0' && id[0] <= '9') {
            i = indexOfNum(atoi(id));
        } else {
            i = portAchievementFind(id);
            *migrated += i >= 0;
        }
        if (i >= 0 && sEarned[i][0] == '\0') {
            snprintf(sEarned[i], sizeof(sEarned[i]), "%s", date);
        }
    }
    fclose(f);
    *whole = named && !cut;
    if (!*whole) {
        printf("[achievement] %s %s\n", path, cut ? "was cut short" : "had no name line");
        fflush(stdout);
    }
    return 1;
}

static int earnedCount(void) {
    int i, n = 0;
    for (i = 0; i < COUNT; i++) {
        n += sEarned[i][0] != '\0';
    }
    return n;
}

/* sPath's record, for sName */
static void loadRecord(void) {
    char prev[1040], other[40];
    int whole = 0, migrated = 0, found, recovered = 0, renamed = 0;
    memset(sEarned, 0, sizeof(sEarned));
    sCounterCount = 0;
    sCountersChanged = 0;
    sAdopted = 0;
    found = readRecord(sPath, &whole, &migrated, other, sizeof(other));
    if (found && other[0] != '\0') {
        /* another name in it (a new game begun in the slot, a save put there, a renamed file): kept as this
           file's all the same, under its name from now on; never started over and written over */
        printf("[achievement] %s was \"%s\"'s: kept, now \"%s\"'s (%d earned)\n", sPath, other, sName,
               earnedCount());
        fflush(stdout);
        renamed = 1;
    }
    if (!whole) {
        /* none, or unreadable, emptied or cut short: its backup read too (what was earned is never lost) */
        int prevWhole = 0;
        const int before = earnedCount() + sCounterCount;
        backupPath(sPath, prev, sizeof(prev));
        if (readRecord(prev, &prevWhole, &migrated, NULL, 0) && earnedCount() + sCounterCount > before) {
            recovered = 1;
            printf("[achievement] %s recovered from its backup (%d earned)\n", sPath, earnedCount());
            fflush(stdout);
        }
        if (found) {
            /* (the damaged one kept aside as it was, for a look; written again whole below) */
            char aside[1040];
            snprintf(aside, sizeof(aside), "%s.damaged", sPath);
            portRename(sPath, aside);
            printf("[achievement] %s kept as %s\n", sPath, aside);
            fflush(stdout);
        }
    }
    if (migrated > 0) {
        printf("[achievement] %d earned from before the ids were numbers: kept under their numbers\n", migrated);
        fflush(stdout);
    }
    /* (a kept co-op copy's: written again under the file's name; an older record's: under the numbers) */
    sCountersChanged = sAdopted || migrated > 0 || renamed || recovered || (found && !whole);
    sFirstCheck = 1;
    portRecompAchRecordLoaded(); /* (Recomp Achievements: a save loaded, then what this file has earned) */
    {
        /* $TTYD_ACHIEVEMENT_TOAST=<n> or <id> (tests): achievement n's (or the one with that id's) toast shown as
           the file loads (by id: a number moved when achievements were added, r57_toast showed another one) */
        const char* test = getenv("TTYD_ACHIEVEMENT_TOAST");
        const int n = test == NULL ? -1 : (test[0] >= '0' && test[0] <= '9') ? atoi(test) : portAchievementFind(test);
        if (n >= 0 && n < COUNT && sToastCount < TOASTS) {
            sToasts[sToastCount] = n;
            sToastTimes[sToastCount++] = 0.0;
        }
    }
}

void portAchievementsFrame(void) {
    static unsigned int sTick;
    static int sLentSaid;
    int i, changed = 0, lend;
    if (sOn == NULL) {
        sOn = portSettingsDeclare("achievements", 1, 0, 1);
    }
    if (*sOn && gp != NULL) {
        guestRecord(); /* (a co-op guest's record: its copy of the host's adventure) */
        if (sPath[0] == '\0' && !sGuest && seqGetSeq() == SEQ_GAME) {
            /* $TTYD_ACHIEVEMENT_FILE=<1-4> (tests): a game booted into a map counted as that file, as if loaded */
            static int sTestDone;
            const char* test = sTestDone ? NULL : getenv("TTYD_ACHIEVEMENT_FILE");
            sTestDone = 1;
            if (test != NULL && atoi(test) >= 1 && atoi(test) <= 4) {
                snprintf(sName, sizeof(sName), "%.16s", (const char*)gp->playerName);
                snprintf(sPath, sizeof(sPath), "%s/Achievements/%s/file%d.txt", portPracticeUserDir(), PORT_GAME_ID,
                         atoi(test));
                if (sName[0] != '\0') {
                    snprintf(sFile, sizeof(sFile), portTr("File %d (%s)"), atoi(test), sName);
                } else {
                    snprintf(sFile, sizeof(sFile), portTr("File %d"), atoi(test)); /* (a booted map's: no name) */
                }
                loadRecord();
            }
            if (test != NULL && getenv("TTYD_ACHIEVEMENT_ICONS") != NULL) {
                /* (tests: each achievement's picture, -1 for none; a badge's must have one) */
                for (i = 0; i < COUNT; i++) {
                    if (kList[i].item > 0) {
                        printf("[achievement] icon %s: item %d, icon %d\n", kList[i].name, kList[i].item,
                               portAchievementIcon(i));
                    }
                }
                fflush(stdout);
            }
        }
    }
    portRecompAchFrame(); /* (Recomp Achievements: its frame count; on connecting, this file's state) */
    if (*sOn && sPath[0] != '\0' && gp != NULL && portPracticeTainted()) {
        portRecompAchCasual("practice"); /* (the launcher keeps what comes after as Casual; said once a load) */
    }
    if (!*sOn || sPath[0] == '\0' || gp == NULL || portPracticeTainted()) {
        return;
    }
    if ((seqGetSeq() != SEQ_GAME && seqGetSeq() != SEQ_BATTLE) || pouchGetPtr() == NULL) {
        sPrevStory = -1;
        return;
    }
    lend = lending();
    if (lend != sLentSaid) {
        printf("[achievement] %s\n", lend ? "a mode lends: only the modes' own count meanwhile"
                                          : "the game is the file's own again: everything counts");
        fflush(stdout);
        sLentSaid = lend;
    }
    if (lend) {
        sPrevStory = -1; /* (versus's words put back aren't a story step; the first look after starts afresh) */
    } else {
        watchChapter();
        watchFrame();
    }
    if (++sTick % 30 != 0) {
        return;
    }
    if (!lend) {
        watch(pouchGetPtr());
    }
    for (i = 0; i < COUNT; i++) {
        int goal = 1;
        int done;
        if (sEarned[i][0] != '\0' && !sFirstCheck) {
            continue; /* (earned for good: its progress isn't counted again) */
        }
        if (lend && !countersOnly(kList[i].kind)) {
            continue; /* (a mode lends: see lending) */
        }
        if (((kList[i].flags & F_PM64) && !pm64Shown()) || ((kList[i].flags & F_SPM) && !spmShown())) {
            continue; /* (none to earn without the ROM or the disc) */
        }
        done = progress(&kList[i], &goal) >= goal && goal > 0;
        if (done && sEarned[i][0] == '\0') {
            /* (the first check's quiet "already done" is for what the loaded file had reached before; a counter
               raised since the load was earned now: its toast and its plain line) */
            const int before = sFirstCheck && !((kList[i].kind == K_COUNTER || kList[i].kind == K_BITS ||
                                                 kList[i].kind == K_BIT) &&
                                                counterRaisedSinceLoad(kList[i].key));
            const time_t t = time(NULL);
            struct tm tm;
#if defined(_WIN32)
            localtime_s(&tm, &t);
#else
            localtime_r(&t, &tm);
#endif
            strftime(sEarned[i], sizeof(sEarned[i]), "%Y-%m-%d", &tm);
            changed = 1;
            if (!before && sToastCount < TOASTS) {
                sToasts[sToastCount] = i;
                sToastTimes[sToastCount++] = 0.0; /* timed from when it shows */
            }
            printf("[achievement] %s%s\n", kList[i].name, before ? " (already done)" : "");
            fflush(stdout);
            portRecompAchEarned(i, before); /* (Recomp Achievements: its event; one the file had done, earlier) */
            if (!before && kList[i].kind == K_STORY && kList[i].a == STORY_STG9_01_END_CREDITS) {
                /* the whole adventure's board: this file's play time as the credits roll, live */
                const PortStats* s = portStatsFile();
                if (s != NULL) {
                    portAchievementBoard(5, s->v[PORT_STAT_PLAY_FRAMES]);
                }
            }
        } else if (sFirstCheck && !done && !portAchievementHidden(i)) {
            /* (one the page doesn't list, a Lab's that is off, isn't counted here either) */
            printf("[achievement] %s: %d of %d\n", kList[i].name, progress(&kList[i], &goal), goal);
            fflush(stdout);
        }
    }
    if (!lend) {
        sFirstCheck = 0; /* (the first full look, with every kind) */
    }
    if (changed || sCountersChanged) {
        sCountersChanged = 0;
        save();
    }
}

/* --- for the page ------------------------------------------------------------ */

int portAchievementCount(void) {
    return COUNT;
}

const char* portAchievementName(int i) {
    return i >= 0 && i < COUNT ? kList[i].name : "";
}

const char* portAchievementNote(int i) {
    return i >= 0 && i < COUNT ? kList[i].note : "";
}

int portAchievementCategory(int i) {
    return i >= 0 && i < COUNT ? kList[i].cat : 0;
}

int portAchievementCategoryCount(void) {
    return C_COUNT;
}

const char* portAchievementCategoryName(int category) {
    return category >= 0 && category < C_COUNT ? kCategories[category] : "";
}

/* (one earned stays listed whatever is linked or on now: never taken back) */
int portAchievementHidden(int i) {
    return i < 0 || i >= COUNT ||
           (portAchievementEarned(i) == NULL &&
            (((kList[i].flags & F_PM64) && !pm64Shown()) || ((kList[i].flags & F_SPM) && !spmShown()) ||
             (kList[i].lab != NULL && !portLabOn(kList[i].lab))));
}

int portAchievementSecret(int i) {
    return i >= 0 && i < COUNT && (kList[i].flags & F_SECRET) != 0;
}

/* (an achievement's item may be a badge: itemDataTable runs through the badges, ITEM_MAX stops before them) */
int portAchievementIcon(int i) {
    const int item = i >= 0 && i < COUNT ? kList[i].item : 0;
    return item > 0 && item < BADGE_MAX ? (int)itemDataTable[item].icon_id : -1;
}

int portAchievementItem(int i) {
    const int item = i >= 0 && i < COUNT ? kList[i].item : 0;
    return item > 0 && item < BADGE_MAX ? item : 0;
}

int portAchievementFind(const char* id) {
    int i;
    for (i = 0; id != NULL && i < COUNT; i++) {
        if (strcmp(kList[i].slug, id) == 0) {
            return i;
        }
    }
    return -1;
}

int portAchievementProgress(int i, int* goal) {
    *goal = 0;
    if (i < 0 || i >= COUNT || !portPracticeInGame() || pouchGetPtr() == NULL) {
        return 0;
    }
    return progress(&kList[i], goal);
}

const char* portAchievementEarned(int i) {
    return i >= 0 && i < COUNT && sPath[0] != '\0' && sEarned[i][0] != '\0' ? sEarned[i] : NULL;
}

const char* portAchievementFile(void) {
    return sPath[0] != '\0' ? sFile : "";
}

/* --- Recomp Achievements' model (port/include/port/achievements.h) ------------------------------------------ */

int portAchievementId(int i) {
    return i >= 0 && i < COUNT ? kList[i].num : 0;
}

const char* portAchievementSlug(int i) {
    return i >= 0 && i < COUNT ? kList[i].slug : "";
}

int portAchievementPoints(int i) {
    return i >= 0 && i < COUNT ? kList[i].points : 0;
}

int portAchievementType(int i) {
    return i >= 0 && i < COUNT ? kList[i].type : PORT_ACH_PLAIN;
}

/* this file's points earned, of all (the bonus ones' too, as the list counts them) */
int portAchievementPointsEarned(int* total) {
    int i, n = 0;
    *total = 0;
    for (i = 0; i < COUNT; i++) {
        *total += kList[i].points;
        n += portAchievementEarned(i) != NULL ? kList[i].points : 0;
    }
    return n;
}

/* Beaten: every progression row and a win; Mastered: every row but the bonus ones (the list's rules) */
int portAchievementsBeaten(void) {
    int i, win = 0;
    for (i = 0; i < COUNT; i++) {
        if (kList[i].type == T_PROG && portAchievementEarned(i) == NULL) {
            return 0;
        }
        win |= kList[i].type == T_WIN && portAchievementEarned(i) != NULL;
    }
    return win;
}

int portAchievementsMastered(void) {
    int i;
    for (i = 0; i < COUNT; i++) {
        if (kList[i].type != T_BONUS && portAchievementEarned(i) == NULL) {
            return 0;
        }
    }
    return COUNT > 0;
}

int portAchievementBoardCount(void) {
    return BOARDS;
}

int portAchievementBoardInfo(int b, const char** title, const char** note, const char** format, int* lowerBetter) {
    if (b < 0 || b >= BOARDS) {
        return 0;
    }
    *title = kBoards[b].title;
    *note = kBoards[b].note;
    *format = kBoards[b].format;
    *lowerBetter = kBoards[b].lowerBetter;
    return kBoards[b].id;
}

/* $TTYD_ACHIEVEMENT_SHOTS (tests): a named capture as achievement ID's toast comes up ("achv_ID") and as it
 * goes ("achv_ID_end"): the marks a review clip of a toast earned by real play starts and ends at (testpass.py
 * "clip": "@achv_ID" .. "@achv_ID_end") */
static void toastMark(int i, const char* suffix) {
    char name[64];
    if (getenv("TTYD_ACHIEVEMENT_SHOTS") == NULL || i < 0 || i >= COUNT) {
        return;
    }
    snprintf(name, sizeof(name), "achv_%s%s", kList[i].slug, suffix);
    portShotRequest(name);
}

/* A menu is up that a toast at the top would cover: any player's card or emote wheel, and outside a battle any
 * menu the game or the port marks (port/menu_buttons.h; the Start menu and its tabs, a shop's or an item's
 * list, the Multiplayer page, the port's pages). In a battle its opening and its command wheel and lists hold one
 * (portToastHeldByBattle). */
/* seconds between one toast going and the next coming, or after a menu that held one: a window's close
 * (PORT_UI_OPEN_FRAMES) played out before the next opens in its place */
#define TOAST_GAP 0.3
static double sToastGapUntil;

#ifdef TTYD_BACKEND_AURORA
int portHudBattleMenuShown(void); /* hud_aurora.c: the battle's command wheel or a list of it drawn now */
int portSettingsIsOpen(void);     /* port/settings/settings_ui.cpp: the settings page (F1) is up */
#endif

/* in a battle: its opening (the curtain rising, the first turn's start) not yet a second behind it, or its
   command wheel or one of its lists up (the toast at the top lay over the wheel above Mario's head) */
static int portToastHeldByBattle(void) {
    static unsigned sTurnSince;
    static int sWasTurn;
    const int turn = _battleWorkPointer != NULL && BattleGetSeq(_battleWorkPointer, SEQ_UNKNOWN) == 2;
    if (!turn) {
        sWasTurn = 0;
        return 1;
    }
    if (!sWasTurn) {
        sWasTurn = 1;
        sTurnSince = gp->retraceCount;
    }
    if (gp->retraceCount - sTurnSince < 60) {
        return 1;
    }
#ifdef TTYD_BACKEND_AURORA
    if (portHudBattleMenuShown()) {
        return 1;
    }
#endif
    return 0;
}

int portMsgWindowUp(void);     /* driver/msgdrv.c: a message or choice window of the game is up */
int portItemGetShowing(void); /* driver/itemdrv.c: a field item's "You got ...!" sequence is running */

#ifdef TTYD_BACKEND_AURORA
int portTowerToastHold(void); /* paper_tower_aurora.c */
#endif
static int portToastHeldByMenu(void) {
    if (portPlayerMenuAny()) {
        return 1;
    }
    if (portItemGetShowing()) {
        return 1; /* (the "You got a Mushroom!" banner and the full bag's list: a toast flashed in between them) */
    }
    if (portMsgWindowUp()) {
        return 1; /* (a text box: the toast took its place under it, "You got an item!" over all but its tab) */
    }
#ifdef TTYD_BACKEND_AURORA
    if (portSettingsIsOpen()) {
        return 1; /* (the settings page over the game: a toast under it showed its tab above the page's top) */
    }
    if (portTowerToastHold()) {
        return 1; /* (a Paper Tower floor's title card: the toast opened over its rows) */
    }
#endif
    if (seqGetSeq() == SEQ_BATTLE) {
        return portToastHeldByBattle();
    }
    return portMenuUpAny();
}

/* how long a toast stays: 5 s, 3 in a battle (it waits for the wheel to go: the moves play under it) */
static double portToastSeconds(void) {
    return seqGetSeq() == SEQ_BATTLE ? 3.0 : 5.0;
}

int portAchievementToast(double* age) {
    const double now = portHostSeconds();
    if (portRecompAchQuietToasts() && getenv("TTYD_ACHIEVEMENT_TOAST") == NULL) {
        /* RecompLauncher shows its own notice for each one (it said so: "quiet"): the game's would be a second */
        sToastCount = 0;
        return -1;
    }
    if (portCleanFrame() && getenv("TTYD_ACHIEVEMENT_TOAST") == NULL) {
        /* $TTYD_CLEAN_FRAME (media captures): earned and listed, no toast over the picture (settings_extra.c);
           a toast asked for by a test still shows */
        sToastCount = 0;
        return -1;
    }
    if (sToastCount > 0 && seqGetSeq() == SEQ_BATTLE && _battleWorkPointer != NULL &&
        BattleGetSeq(_battleWorkPointer, SEQ_UNKNOWN) >= 3) {
        /* any battle's end (3 its end, 4 over): "You got N Star Points!" flies across the top. A toast waits for
           the room after it, whole: one already up (a win's achievement, earned a moment before) goes back to
           the queue's head and shows again from the start, not through the banner */
        if (sToastTimes[0] != 0.0) {
            sToastTimes[0] = 0.0;
            printf("[achievement] toast held for the battle's Star Points: %s\n",
                   sToasts[0] >= 0 && sToasts[0] < COUNT ? kList[sToasts[0]].name : "?");
            fflush(stdout);
        }
        return -1;
    }
    if (sToastCount > 0 && portToastHeldByMenu()) {
        /* a menu up (the Start menu and its pages, a player's card, a shop's list, the port's own pages): a
           toast never draws over it. It waits, whole, and shows from the start once the menu closes; one
           already up goes back to the queue's head the same way */
        static int sHeldLogged = -1;
        static int sRestartOf = -1, sRestarts;
        if (sToastTimes[0] != 0.0) {
            /* (one read at least half way, or cut by a menu twice already, is done: the next menu doesn't start it
               over. Chapter 4's end talks in one message after another, and "Name Recalled" began again under every
               one, five times, its close never came, r62_gencheck gm_achv_chapter4) */
            if (sRestartOf != sToasts[0]) {
                sRestartOf = sToasts[0];
                sRestarts = 0;
            }
            /* (a cut before its window stood open, 0.4 s, isn't counted: in the credits one flashed open and shut
               three times and was done unseen, fin35 gm_achv_credits) */
            if (now - sToastTimes[0] >= 0.5 * portToastSeconds() || (now - sToastTimes[0] >= 0.4 && ++sRestarts > 2)) {
                printf("[achievement] toast done as a menu opens: %s\n",
                       sToasts[0] >= 0 && sToasts[0] < COUNT ? kList[sToasts[0]].name : "?");
                toastMark(sToasts[0], "_end");
                memmove(sToasts, sToasts + 1, sizeof(int) * (TOASTS - 1));
                memmove(sToastTimes, sToastTimes + 1, sizeof(double) * (TOASTS - 1));
                sToastCount--;
                sToastGapUntil = now + TOAST_GAP;
                return -1;
            }
            sToastTimes[0] = 0.0;
        }
        sToastGapUntil = now + TOAST_GAP; /* (and the menu's own close played out first) */
        if (sHeldLogged != sToasts[0]) {
            sHeldLogged = sToasts[0];
            printf("[achievement] toast held while a menu is up: %s\n",
                   sToasts[0] >= 0 && sToasts[0] < COUNT ? kList[sToasts[0]].name : "?");
            fflush(stdout);
        }
        return -1;
    }
    while (sToastCount > 0) {
        if (sToastTimes[0] == 0.0) {
            char why[64];
            if ((seqGetSeq() != SEQ_GAME && seqGetSeq() != SEQ_BATTLE) || !fadeIsFinish() ||
                (seqGetSeq() == SEQ_GAME && !portScreenLive(why, sizeof(why)))) {
                return -1; /* shown once the room or battle is up and its fade in over, not over a load or the
                              black of a room still coming in (r57_toast: its picture was black every time),
                              nor over a field a fade out left black (the Shadow Queen's fall into gor_11: "The
                              Door Closes" opened and closed on a black screen, fin35 gm_achv_chapter8) */
            }
            if (now < sToastGapUntil) {
                return -1; /* the last one's close plays out alone: the next opening on it was an empty box */
            }
            sToastTimes[0] = now;
            printf("[achievement] toast shown: %s\n", sToasts[0] >= 0 && sToasts[0] < COUNT ? kList[sToasts[0]].name : "?");
            fflush(stdout);
        }
        *age = now - sToastTimes[0];
        {
            /* (the test's picture once its window stands open: at its first frame there was none yet) */
            static double sMarked;
            if (*age >= 0.4 && sMarked != sToastTimes[0]) {
                sMarked = sToastTimes[0];
                toastMark(sToasts[0], "");
            }
        }
        if (*age < portToastSeconds()) {
            return sToasts[0];
        }
        toastMark(sToasts[0], "_end");
        sToastGapUntil = now + TOAST_GAP;
        memmove(sToasts, sToasts + 1, sizeof(int) * (TOASTS - 1));
        memmove(sToastTimes, sToastTimes + 1, sizeof(double) * (TOASTS - 1));
        sToastCount--;
    }
    return -1;
}
