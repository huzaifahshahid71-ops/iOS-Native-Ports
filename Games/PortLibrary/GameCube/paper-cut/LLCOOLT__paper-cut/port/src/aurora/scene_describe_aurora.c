/* Scene descriptions (port/include/port/scene_describe.h): the story's scenes, each a story step in the room it
 * plays in (src/event.c's table), with a sentence or two of Paper Cut's own on what is seen there, said by
 * Read text aloud between the lines of the scene's text: the main story chapter by chapter with its keys and
 * locks, Professor Frankly's readings of the map between chapters, the Peach and Bowser interludes, the ending,
 * the post-game's Pit, and each Trouble as it is taken on and solved (its own title and client from the disc).
 *
 * A name in braces ("{Hooktail}") is said as the player's own disc names it: a battle unit's name (btl_un_*), a
 * key item's (the item table's) or an area's (the Journal's menu_monosiri_<area>); one the disc has no text for is
 * said in English, as the description's translation keeps it. */
#include "port/scene_describe.h"
#include "port/discover.h"
#include "port/hook_list.h"
#include "port/mod_host.h"
#include "port/modes.h"
#include "port/qol.h"
#include "port/settings.h"
#include "port/speech.h"
#include "port/tr.h"
#include "port/troubles_more.h"
#include "data/item_data.h"
#include "driver/msgdrv.h"
#include "driver/seqdrv.h"
#include "driver/swdrv.h"
#include "evt/evt_story.h"
#include "mario/mario_pouch.h"
#include "mario/mariost.h"
#include <stdio.h>
#include <string.h>

#define PORT_HOOK(index, name) static const int kSlot_##name = index;
PORT_HOOK_LIST
#undef PORT_HOOK

typedef struct Scene {
    short story;      /* the story step (GSW(0)) the scene leads to (src/event.c's row) */
    const char* map;  /* the room it plays in */
    short chapter;    /* a chapter's title page: its name said first (1-8); else 0 */
    const char* text; /* English (a portTr key): what is seen, in Paper Cut's words */
} Scene;

/* the chapters' names as the title pages give them (chapters_aurora.c's, translated already) */
static const char* const kChapter[9] = {
    "",
    "Chapter 1: Castle and Dragon",
    "Chapter 2: The Great Boggly Tree",
    "Chapter 3: Of Glitz and Glory",
    "Chapter 4: For Pigs the Bell Tolls",
    "Chapter 5: The Key to Pirates",
    "Chapter 6: 3 Days of Excess",
    "Chapter 7: Mario Shoots the Moon",
    "Chapter 8: The Thousand-Year Door",
};

/* the names said as the disc has them: a battle unit's message tag, else a key item, else an area code */
typedef struct Name {
    const char* token; /* inside the braces, as the English text writes it */
    const char* unit;  /* btl_un_* */
    short item;        /* ITEM_* */
    const char* area;  /* menu_monosiri_<area> */
} Name;

static const Name kNames[] = {
    {"Hooktail", "btl_un_gonbaba", 0, NULL},
    {"Gloomtail", "btl_un_bunbaba", 0, NULL},
    {"Goombella", "btl_un_christine", 0, NULL},
    {"Koops", "btl_un_nokotarou", 0, NULL},
    {"Flurrie", "btl_un_clauda", 0, NULL},
    {"Vivian", "btl_un_vivian", 0, NULL},
    {"Bobbery", "btl_un_sanders", 0, NULL},
    {"Yoshi", "btl_un_yoshi", 0, NULL},
    {"Ms. Mowz", "btl_un_chuchurina", 0, NULL},
    {"Lord Crump", "btl_un_kanbu1", 0, NULL},
    {"Beldam", "btl_un_majolyne1", 0, NULL},
    {"Marilyn", "btl_un_marilyn1", 0, NULL},
    {"Kammy Koopa", "btl_un_kamec_obaba", 0, NULL},
    {"Doopliss", "btl_un_rampell", 0, NULL},
    {"Cortez", "btl_un_cortez", 0, NULL},
    {"Blooper", "btl_un_gesso", 0, NULL},
    {"Frankly", "btl_un_frankli", 0, NULL},
    {"Bowser", "btl_un_koopa", 0, NULL},
    {"Grodus", "btl_un_batten_leader", 0, NULL},
    {"Shadow Queen", "btl_un_shadow_queen", 0, NULL},
    {"Rawk Hawk", "btl_un_champion", 0, NULL},
    {"Macho Grubba", "btl_un_macho_gance", 0, NULL},
    {"Magnus von Grapple", "btl_un_magnum_battender", 0, NULL},
    {"Magnus von Grapple 2.0", "btl_un_magnum_battender_mkii", 0, NULL},
    {"Smorg", "btl_un_moamoa", 0, NULL},
    {"Magical Map", NULL, ITEM_MAGICAL_MAP, NULL},
    {"Sun Stone", NULL, ITEM_SUN_STONE, NULL},
    {"Moon Stone", NULL, ITEM_MOON_STONE, NULL},
    {"Necklace", NULL, ITEM_NECKLACE, NULL},
    {"Super Boots", NULL, ITEM_SUPER_BOOTS, NULL},
    {"Super Hammer", NULL, ITEM_SUPER_HAMMER, NULL},
    {"Ultra Boots", NULL, ITEM_ULTRA_BOOTS, NULL},
    {"Ultra Hammer", NULL, ITEM_ULTRA_HAMMER, NULL},
    {"Galley Pot", NULL, ITEM_GALLEY_POT, NULL},
    {"Autograph", NULL, ITEM_AUTOGRAPH, NULL},
    {"Ragged Diary", NULL, ITEM_RAGGED_DIARY, NULL},
    {"Blanket", NULL, ITEM_BLANKET, NULL},
    {"Vital Paper", NULL, ITEM_VITAL_PAPER, NULL},
    {"Briefcase", NULL, ITEM_BRIEFCASE, NULL},
    {"Data Disk", NULL, ITEM_DATA_DISK, NULL},
    {"Star Key", NULL, ITEM_STAR_KEY, NULL},
    {"Diamond Star", NULL, ITEM_DIAMOND_STAR, NULL},
    {"Emerald Star", NULL, ITEM_EMERALD_STAR, NULL},
    {"Gold Star", NULL, ITEM_GOLD_STAR, NULL},
    {"Ruby Star", NULL, ITEM_RUBY_STAR, NULL},
    {"Sapphire Star", NULL, ITEM_SAPPHIRE_STAR, NULL},
    {"Garnet Star", NULL, ITEM_GARNET_STAR, NULL},
    {"Crystal Star", NULL, ITEM_CRYSTAL_STAR, NULL},
    {"Rogueport", NULL, 0, "gor"},
    {"Rogueport Sewers", NULL, 0, "tik"},
    {"Petal Meadows", NULL, 0, "hei"},
    {"Petalburg", NULL, 0, "nok"},
    {"Hooktail Castle", NULL, 0, "gon"},
    {"Boggly Woods", NULL, 0, "win"},
    {"Great Tree", NULL, 0, "mri"},
    {"Glitzville", NULL, 0, "tou"},
    {"Twilight Town", NULL, 0, "usu"},
    {"Creepy Steeple", NULL, 0, "jin"},
    {"Keelhaul Key", NULL, 0, "muj"},
    {"Pirate's Grotto", NULL, 0, "dou"},
    {"Excess Express", NULL, 0, "rsh"},
    {"Riverside Station", NULL, 0, "eki"},
    {"Poshley Heights", NULL, 0, "pik"},
    {"Fahr Outpost", NULL, 0, "bom"},
    {"X-Naut Fortress", NULL, 0, "aji"},
    {"Palace of Shadow", NULL, 0, "las"},
    {"Twilight Trail", NULL, 0, "gra"},
    {"Pit of 100 Trials", NULL, 0, "jon"},
    {"Bonetail", "btl_un_zonbaba", 0, NULL},
};
#define NAMES ((int)(sizeof(kNames) / sizeof(kNames[0])))

/* the same words for the many keys and locks */
#define KEY "A key is waiting to be found in this room."
#define LOCK "A locked door is here, and Mario carries a key for it."
#define PAPER "A spot here looks strangely flat, as if it were made of paper."

static const Scene kScenes[] = {
    /* the prologue */
    {STORY_STG0_00_PROLOGUE, "aaa_00", 0,
     "A storybook opens on an old legend: a town lost long ago, and a treasure sealed behind a great door beneath it."},
    {STORY_STG0_01_PLAZA, "aaa_00", 0,
     "In a crowded harbour square, a hooded traveller buys an old map from a merchant. Under the hood is Princess Peach."},
    {STORY_STG0_02_MARIOS_HOUSE, "aaa_00", 0,
     "At home, Mario opens a letter from Peach. A treasure map is folded inside, and she asks him to join her."},
    {STORY_STG0_03_TO_ROGUEPORT, "sys_01", 0, "A ship carries Mario across the sea toward {Rogueport}."},
    {STORY_STG0_03_TO_ROGUEPORT, "gor_00", 0,
     "The ship ties up at {Rogueport}, a rough harbour town of crooked houses. Mario steps onto the dock."},
    {STORY_STG0_04_GOOMBELLA_ASSAULTED, "gor_00", 0,
     "In the square by the docks, a young Goomba in an explorer's helmet is being pushed around by {Lord Crump}."},
    {STORY_STG0_05_1000_X_NAUTS_BEFORE, "gor_00", 0,
     "{Lord Crump} calls for help, and a flood of X-Naut soldiers pours into the square and piles onto Mario."},
    {STORY_STG0_06_1000_X_NAUTS_AFTER, "gor_00", 0,
     "The brawl rolls away in a cloud of dust, and Mario and the young Goomba slip out of it."},
    {STORY_STG0_07_GOOMBELLA_JOINS, "gor_01", 0,
     "Out of breath in the next square, {Goombella} thanks Mario. She is hunting for the same treasure."},
    {STORY_STG0_09_PROF_FRANKLY, "gor_02", 0,
     "{Goombella} brings Mario to her old teacher, {Frankly}, an elderly Goomba among piles of books."},
    {STORY_STG0_12_02_PAPER_MAGE_1, "tik_19", 0,
     "A black chest rattles and a voice inside begs to be let out. When it opens, a curse swirls out around Mario."},
    {STORY_STG0_13_FIRST_FLIGHT, "tik_05", 0,
     "Deep under {Rogueport}, a huge stone door stands at the end of a dark hall: the Thousand-Year Door."},
    {STORY_STG0_15_THE_PEDESTAL, "tik_05", 0,
     "Mario holds the {Magical Map} up on the pedestal before the door. The map glows and marks where a Crystal Star "
     "lies."},
    {STORY_STG0_16_FRANKLYS_HOUSE, "gor_02", 0,
     "Back at {Frankly}'s house, the professor bends over the {Magical Map} to read what it showed."},
    {STORY_STG0_19_BLOOPER_BATTLE, "tik_02", 0,
     "A giant {Blooper} rises out of the sewer water, its tentacles slapping at the walkway."},

    /* chapter 1 */
    {STORY_STG1_00_PETAL_MEADOWS, "sys_01", 1, "A new page of the storybook turns."},
    {STORY_STG1_00_01_THE_SHADOW_OF_HOOKTAIL, "hei_00", 0,
     "Mario comes out into the green fields of {Petal Meadows}. A great shadow sweeps over them: a dragon flying "
     "toward a far-off castle."},
    {STORY_STG1_01A_PETALBURG_1ST_TIME, "nok_00", 0, "Mario reaches {Petalburg}, a quiet village of Koopas."},
    {STORY_STG1_02_TALKING_WITH_KROOP, "nok_01", 0,
     "The village's mayor, an old Koopa, tells how the dragon {Hooktail} has frightened the village for years."},
    {STORY_STG1_07_KOOPS_JOINS, "hei_01", 0,
     "{Koops}, a shy young Koopa in a hooded top, comes running after Mario. He wants to face {Hooktail} too."},
    {STORY_STG1_08_OPENING_THE_PATH, "hei_00", 0,
     "Mario sets the {Sun Stone} and the {Moon Stone} in their places, and a way opens toward {Hooktail Castle}."},
    {STORY_STG1_09_HOOKTAIL_CASTLE, "gon_01", 0,
     "{Hooktail Castle} rises ahead, its old stone walls cracked and crumbling."},
    {STORY_STG1_12_PAPER_STAIRS, "gon_04", 0, PAPER},
    {STORY_STG1_12_01_KEY, "gon_04", 0, KEY},
    {STORY_STG1_12_02_LOCK, "gon_04", 0, LOCK},
    {STORY_STG1_13_01_01_PAPER_MAGE_2, "gon_06", 0,
     "Another black chest rattles and pleads to be opened. A curse pours out of it around Mario."},
    {STORY_STG1_13_02_KEY_2, "gon_03", 0, KEY},
    {STORY_STG1_13_03_LOCK_2, "gon_05", 0, LOCK},
    {STORY_STG1_14_PAPER_BRIDGE_RIGHT, "gon_04", 0, PAPER},
    {STORY_STG1_15_MS_MOWZ, "gon_12", 0,
     "A masked mouse appears on a ledge, {Ms. Mowz}, a thief after the same treasure. She teases Mario and vanishes."},
    {STORY_STG1_15_01_KEY_3, "gon_12", 0, KEY},
    {STORY_STG1_15_02_LOCK_3, "gon_08", 0, LOCK},
    {STORY_STG1_15_03_KEY_4, "gon_05", 0, KEY},
    {STORY_STG1_15_04_LOCK_4, "gon_05", 0, LOCK},
    {STORY_STG1_16_HOOKTAIL, "gon_11", 0,
     "On the castle's roof, the red dragon {Hooktail} swoops down and lands in front of Mario."},
    {STORY_STG1_17_FATHER_AND_SON_REUNITED, "gon_11", 0,
     "{Hooktail} is beaten. The {Diamond Star} shines, and {Koops} finds the father he thought he had lost."},
    {STORY_STG1_18_PEACH_CAUGHT, "aji_10", 0,
     "Far away, in a cold metal fortress, Princess Peach is held prisoner before the X-Nauts' leader, {Grodus}."},
    {STORY_STG1_18_01_PEACH_AN_OPEN_DOOR, "aji_16", 0, "Alone in her locked room, Peach hears the door slide open by itself."},
    {STORY_STG1_19_PEACH_TEC, "aji_17", 0,
     "In a room full of machines, a voice speaks from a giant screen: TEC, the fortress's computer."},
    {STORY_STG1_19_01_BOWSER_CASTLE, "kpa_00", 0, "Meanwhile, at {Bowser}'s castle, {Bowser} storms about his throne room."},
    {STORY_STG1_19_02_BOWSER_CASTLE_INTERIOR, "kpa_01", 0,
     "{Kammy Koopa} flies in with news of the Crystal Stars, and {Bowser} decides they will be his."},
    {STORY_STG1_20_KOOPS_LEAVES, "nok_01", 0, "{Koops} says goodbye to {Petalburg} and sets off with Mario."},
    {STORY_STG1_30_ZESS_T, "tik_05", 0,
     "Back before the Thousand-Year Door, Mario raises the {Magical Map}. The {Diamond Star} glows, and the map shows "
     "where the next Crystal Star lies."},
    {STORY_STG1_31_FRANKLYS_HOUSE, "gor_02", 0,
     "At {Frankly}'s house, the professor studies the {Magical Map} with Mario and talks over where to go next."},

    /* chapter 2 */
    {STORY_STG2_00_BOGGLY_WOODS, "sys_01", 2, "A new page of the storybook turns."},
    {STORY_STG2_01_A_SIREN_ARGUMENT, "win_00", 0,
     "In the pale woods, three witches, the Shadow Sirens, bicker about their orders."},
    {STORY_STG2_03_THE_GREAT_TREE, "mri_00", 0,
     "The {Great Tree} towers over {Boggly Woods}, so tall its top is lost in the sky."},
    {STORY_STG2_05_A_SHY_FLURRIE, "win_04", 0,
     "In a house among the trees lives {Flurrie}, a wind spirit and a famous actress, hiding away and upset."},
    {STORY_STG2_06_THE_SKETCH, "win_00", 0,
     "The Shadow Sirens hold up a rough drawing of Mario and decide he is the one they were sent for."},
    {STORY_STG2_07_MARIO_VS_SHADOW_SIRENS, "win_00", 0, "The three Shadow Sirens block the path and attack."},
    {STORY_STG2_08_SHADOW_SIRENS_LOSE, "win_00", 0, "Beaten, the Shadow Sirens flee, quarrelling as they go."},
    {STORY_STG2_09_FLURRIE_JOINS, "win_04", 0, "With her {Necklace} back, {Flurrie} beams and joins Mario."},
    {STORY_STG2_10_SECRET_ENTRANCE_REVEALED, "mri_00", 0,
     "{Flurrie} blows a strong gust at the tree's bark, and a hidden door appears."},
    {STORY_STG2_11_X_NAUT_BATTLE, "mri_01", 0,
     "Inside the {Great Tree}, X-Naut soldiers have taken over the Punies' home."},
    {STORY_STG2_12_02_PUNI_ELDER_IMPRISONED, "mri_03", 0, "The Punies' elder sits locked in a cell."},
    {STORY_STG2_23_TIME_BOMB_ACTIVATED, "mri_14", 0,
     "{Lord Crump} has planted a time bomb deep in the tree, and its countdown begins."},
    {STORY_STG2_24_BOSS_BATTLE, "mri_01", 0,
     "{Lord Crump} climbs into a giant robot, {Magnus von Grapple}, to fight Mario."},
    {STORY_STG2_25_AFTER_THE_BOSS_BATTLE, "mri_01", 0,
     "The robot falls apart and {Lord Crump} flees. The {Emerald Star} is Mario's, and the Punies cheer."},
    {STORY_STG2_25_01_PEACH_CRUMP_AND_X_NAUTS, "aji_16", 0, "Once more, Peach's door slides open on its own."},
    {STORY_STG2_25_02_PEACH_SHALL_WE_DANCE, "aji_17", 0, "TEC wants to learn about dancing, and asks Peach to show him."},
    {STORY_STG2_25_03_BOWSER_MEADOWS, "hei_00", 0,
     "{Bowser} and {Kammy Koopa} arrive in {Petal Meadows}, hunting for a Crystal Star."},
    {STORY_STG2_25_04_BOWSER_ACTION_STAGE, "kpa_02", 0,
     "{Bowser}'s own stage begins, running and stomping from left to right in the old style."},
    {STORY_STG2_25_05_BOWSER_PETALBURG, "nok_00", 0,
     "{Bowser} bursts into {Petalburg}, but the Crystal Star there is long gone."},
    {STORY_STG2_40_THOUSAND_YEAR_DOOR, "tik_05", 0,
     "Before the Thousand-Year Door, the {Emerald Star} glows, and the {Magical Map} shows the next Crystal Star's "
     "place."},
    {STORY_STG2_41_FRANKLYS_HOUSE, "gor_02", 0,
     "At {Frankly}'s house, the professor reads the {Magical Map} again: the next star is somewhere up in the sky."},
    {STORY_STG2_47_AFTER_GETTING_THE_TICKET, "gor_04", 0, "A blimp waits here to carry Mario up from {Rogueport} into the clouds."},

    /* chapter 3 */
    {STORY_STG3_00_WELCOME_TO_GLITZVILLE, "tou_20", 0,
     "The blimp docks at {Glitzville}, a city floating in the sky, built around a great fighting arena."},
    {STORY_STG3_01_ARENA_INTRO, "tou_03", 0, "The arena is ringed with seats, and a fight is going on under bright lights."},
    {STORY_STG3_03_GRUBBA, "tou_05", 0, "In his office, Grubba, the arena's loud and lively promoter, sizes Mario up."},
    {STORY_STG3_04_GONZALES_IS_BORN, "tou_05", 0,
     "Grubba signs Mario up as a new fighter, under a ring name: the Great Gonzales."},
    {STORY_STG3_05_MATCH, "tou_10", 0, "In the fighters' locker room, a board lists the league and its ranks."},
    {STORY_STG3_06_1ST_MATCH, "tou_03", 0, "The arena roars as Mario steps into the ring for his first match."},
    {STORY_STG3_07_MINORS_9TH_TO_6TH, "tou_10", 0,
     "Back in the locker room: another match is set, and Mario climbs the minor league one rank at a time."},
    {STORY_STG3_10_MINORS_5TH_PL_EGG, "tou_01", 0, "Somewhere nearby, an egg rolls about on its own."},
    {STORY_STG3_11_RUNAWAY_EGG, "tou_01", 0, "The egg bounces away from Mario, again and again."},
    {STORY_STG3_12_MINI_YOSHI_EGG, "tou_01", 0,
     "The egg Mario has carried cracks open, and a baby Yoshi hops out and takes him for its parent."},
    {STORY_STG3_20_MAJORS_10TH, "tou_08", 0,
     "The major league's locker room is grander, and its fighters bigger. Mario starts at the bottom again."},
    {STORY_STG3_20_01_SUPER_HAMMER, "tou_01", 0, "A big chest holds the {Super Hammer}: now Mario can smash heavier things."},
    {STORY_STG3_20_02_BACK_TO_THE_MINORS, "tou_04", 0, "Mario is back among the minor league's fighters for a while."},
    {STORY_STG3_20_03_THE_YELLOW_BLOCK, "tou_10", 0, "A big yellow block stands in the locker room, waiting for a heavy hammer."},
    {STORY_STG3_20_04_CONFISCATED, "tou_10", 0, "A strict assistant takes something from Mario and will not give it back."},
    {STORY_STG3_20_05_MAJORS_4TH_PL, "tou_08", 0, "Only a few fighters now stand between Mario and the champion."},
    {STORY_STG3_20_06_RAWK_HAWKS_WARNING, "tou_04", 0,
     "The champion, {Rawk Hawk}, a big, swaggering bird, sneers at Mario."},
    {STORY_STG3_20_07_STORAGE_KEY, "tou_01", 0, KEY},
    {STORY_STG3_20_07_00_STORAGE_ROOM_UNLOCKED, "tou_04", 0, LOCK},
    {STORY_STG3_20_08_MS_MOWZ, "tou_06", 0, "{Ms. Mowz} slips out of the shadows of the storeroom with a wink."},
    {STORY_STG3_20_09_BLOWING_CONTAINERS, "tou_06", 0, "The storeroom is stacked with crates and boxes."},
    {STORY_STG3_20_10_HIDDEN_STAIRWAY, "tou_06", 0, "Behind the boxes, a hidden stairway is revealed."},
    {STORY_STG3_20_11_HOLE_IN_THE_FLOOR, "tou_06", 0, "A weak spot in the floor breaks open into a hole."},
    {STORY_STG3_20_12_JOLENES_SECRET, "tou_05", 0, "Someone talks in a low voice behind a closed door."},
    {STORY_STG3_20_13_MAJORS_1ST_PL, "tou_08", 0, "Mario is at the top of the major league, one match from the title."},
    {STORY_STG3_20_14_LOBBY_POSTER, "tou_02", 0, "A big poster hangs on the lobby wall."},
    {STORY_STG3_20_15_UNLOCKING_THE_DOOR, "tou_06", 0, LOCK},
    {STORY_STG3_20_16_FLATTENED, "tou_12", 0, "In a dusty back room, someone lies flat and dried out, like a forgotten paper."},
    {STORY_STG3_21_1ST_MATCH_WITH_RAWK_HAWK, "tou_08", 0,
     "The title match: Mario against the champion, {Rawk Hawk}, under the arena's bright lights."},
    {STORY_STG3_30_NEW_CHAMPION, "tou_08", 0,
     "{Rawk Hawk} is beaten, and the crowd cheers its new champion, the Great Gonzales."},
    {STORY_STG3_30_NEW_CHAMPION, "tou_07", 0, "The champion's room is large and lavish."},
    {STORY_STG3_30_02_AIR_DUCT_1ST_TIME, "tou_13", 0, "The air duct is narrow and dark, and voices carry through it."},
    {STORY_STG3_30_03_EAVESDROPPING, "tou_13", 0, "Hidden in the air duct, Mario overhears a secret talk below."},
    {STORY_STG3_32_BOSS_BATTLE, "tou_03", 0,
     "Grubba draws on the Crystal Star's power and swells into a huge, muscled {Macho Grubba}."},
    {STORY_STG3_33_PEACH_THE_SECRET_WEAPON, "aji_10", 0, "The Shadow Sirens come before {Grodus} to make their report."},
    {STORY_STG3_33_02_PEACH_INCOGNITO, "aji_09", 0, "Peach puts on an X-Naut's uniform to sneak through the fortress."},
    {STORY_STG3_33_03_PEACH_GRODUS, "aji_10", 0, "In disguise, Peach slips in where {Grodus} is talking with his men."},
    {STORY_STG3_33_05_BOWSER_THE_GREAT_TREE, "mri_01", 0, "{Bowser} marches into the {Great Tree}, looking for treasure."},
    {STORY_STG3_50_THOUSAND_YEAR_DOOR, "tik_05", 0,
     "Before the Thousand-Year Door, the {Gold Star} glows, and the {Magical Map} shows the next Crystal Star's place."},
    {STORY_STG3_51_FRANKLYS_HOUSE, "gor_02", 0,
     "At {Frankly}'s house, the professor pores over the {Magical Map} and its newest mark."},

    /* chapter 4 */
    {STORY_STG4_00_WELCOME_TO_STAGE_4, "sys_01", 4, "A new page of the storybook turns."},
    {STORY_STG4_01_THE_MAYORS_A_PIG, "usu_00", 0,
     "{Twilight Town} is a gloomy village under a dusky sky. A bell tolls, and a villager turns into a pig."},
    {STORY_STG4_02_02_THE_GATEKEEPERS_A_PIG, "usu_01", 0, "The bell tolls again, and the gatekeeper turns into a pig."},
    {STORY_STG4_03_SHOP_KEY, "gra_02", 0, KEY},
    {STORY_STG4_04_STORAGE_ROOM_UNLOCKED, "usu_01", 0, LOCK},
    {STORY_STG4_02_03_OPENING_THE_GATE, "usu_01", 0, "The village's back gate swings open onto the {Twilight Trail}."},
    {STORY_STG4_04_01_PAPER_MAGE_TUBE_MOD, "usu_01", 0,
     "In the back room, a black chest rattles and begs to be opened. Another curse swirls out around Mario."},
    {STORY_STG4_05_STRAW_TEPEE, "gra_02", 0, "A small hut of straw stands beside the trail."},
    {STORY_STG4_06_TREE_TRUNK, "gra_04", 0, "A big hollow tree trunk lies across the trail."},
    {STORY_STG4_06_01_BLOW_THE_FLOOR, "gra_05", 0, "Part of the ground here looks loose, as if something lay under it."},
    {STORY_STG4_06_02_THROUGH_THE_HOLE, "gra_05", 0, "A hole in the ground leads down and onward."},
    {STORY_STG4_07_TRICK_ROCK, "gra_05", 0, "A big rock sits in the way, and it does not look quite right."},
    {STORY_STG4_08_STEEPLE_DEMO_EXT, "gra_06", 0, "The {Creepy Steeple} stands dark and silent on its hill."},
    {STORY_STG4_09_STEEPLE_DEMO_INT, "jin_00", 0, "Inside the steeple, the air is cold, and Boos drift through the shadows."},
    {STORY_STG4_09_01_PUSH_THE_STATUE, "jin_00", 0, "A heavy statue stands in the hall. It looks as if it could be pushed."},
    {STORY_STG4_09_02_BOO_BOX, "jin_07", 0, "A big box sits here, and something rattles inside it."},
    {STORY_STG4_09_03_1000_BOOS, "jin_00", 0, "A swarm of Boos fills the hall and closes in around Mario."},
    {STORY_STG4_09_04_KEY, "jin_00", 0, KEY},
    {STORY_STG4_09_05_LOCK, "jin_00", 0, LOCK},
    {STORY_STG4_10_DOOPLISS_BATTLE, "jin_04", 0,
     "A giggling ghost shaped like a bedsheet, {Doopliss}, appears and wants to play."},
    {STORY_STG4_10_02_TRADING_PLACES, "jin_04", 0,
     "{Doopliss} takes Mario's name and his looks. Mario is left a dark shadow, and his partners follow the fake."},
    {STORY_STG4_12_VIVIAN, "usu_00", 0,
     "{Vivian}, the youngest Shadow Siren, sits alone in the village, hurt by her sisters."},
    {STORY_STG4_13_VIVIAN_JOINS, "usu_00", 0, "{Vivian} decides to stay with Mario, the shadow who was kind to her."},
    {STORY_STG4_11_02_WAITING_DOOPLISS, "gra_00", 0, "On the trail, the false Mario waits: {Doopliss}, still in Mario's shape."},
    {STORY_STG4_13_03_BREAKING_THE_FLOOR, "jin_11", 0, "A worn patch of floor gives way into the dark below."},
    {STORY_STG4_14_NAME_GUESSING, "gra_00", 0,
     "{Doopliss} stands smug on the trail, sure that nobody knows his real name."},
    {STORY_STG4_15_DOOPLISS_BATTLE_2, "jin_04", 0,
     "Back in the steeple, Mario faces {Doopliss} again, who still wears his looks."},
    {STORY_STG4_15_02_BACK_TO_NORMAL, "jin_04", 0, "{Doopliss}'s spell breaks, and Mario gets his own name and body back."},
    {STORY_STG4_15_05_PEACH_X_NAUT_PHD_REPORT, "aji_17", 0, "TEC has a quiz ready for Peach."},
    {STORY_STG4_15_07_BOWSER_ACTION_STAGE, "kpa_03", 0, "Another of {Bowser}'s own stages begins."},
    {STORY_STG4_30_THOUSAND_YEAR_DOOR, "tik_05", 0,
     "Before the Thousand-Year Door, the {Ruby Star} glows, and the {Magical Map} shows the next Crystal Star's place."},
    {STORY_STG4_31_FRANKLYS_HOUSE, "gor_02", 0,
     "At {Frankly}'s house, the professor reads the {Magical Map}: this time the star lies across the sea."},
    {STORY_STG4_34_BOBBERY_DECLINES, "gor_02", 0,
     "{Bobbery}, an old Bob-omb sailor with a white beard, refuses to go to sea again."},
    {STORY_STG4_END_OFF_TO_THE_KEYS, "gor_00", 0, "A ship leaves {Rogueport}'s harbour and heads out to the open sea."},

    /* chapter 5 */
    {STORY_STG5_00_LOGBOOK, "sys_01", 5, "A new page of the storybook turns."},
    {STORY_STG5_10_HAUNTED, "muj_20", 0, "Far out at sea, something ghostly attacks the ship, and it runs aground."},
    {STORY_STG5_11_DESERTED_ISLAND, "muj_00", 0,
     "Mario wakes on the beach of {Keelhaul Key}, a jungle island, the wrecked ship behind him."},
    {STORY_STG5_18_01_BOBBERY_JOINS, "muj_05", 0, "{Bobbery} is ready for one more voyage, and joins Mario."},
    {STORY_STG5_12_FLAVIO_AND_PA_PATCH, "muj_01", 0, "On the beach, the shipwrecked crew have made a camp."},
    {STORY_STG5_15_RUNAWAY_SAILORS, "muj_03", 0, "Some of the crew have run off into the jungle in fright."},
    {STORY_STG5_19_SKULL_ROCK, "muj_05", 0, "A huge rock shaped like a skull looms over the shore."},
    {STORY_STG5_19_01_ENTERING_THE_GROTTO, "dou_00", 0, "Mario steps into the {Pirate's Grotto}, dark and dripping."},
    {STORY_STG5_19_02_CALL_OF_CORTEZ, "dou_01", 0, "A deep voice echoes through the grotto, warning intruders away."},
    {STORY_STG5_19_02_CALL_OF_CORTEZ, "dou_02", 0, "Spikes jab up from the floor and sink back, again and again."},
    {STORY_STG5_20_THE_BLUE_BLOCK, "dou_05", 0, "A big blue block stands in the way."},
    {STORY_STG5_21_GROTTO_KEY, "dou_04", 0, KEY},
    {STORY_STG5_21_GROTTO_KEY, "dou_10", 0, "Spiked walls push out and pull back along the passage."},
    {STORY_STG5_21_GROTTO_KEY, "dou_09", 0, "The wreck of an old ship lies here, a hole torn in its side."},
    {STORY_STG5_21_GROTTO_KEY, "dou_07", 0,
     "A black chest rattles and begs to be opened. Another curse swirls out around Mario."},
    {STORY_STG5_22_FLOODGATE, "dou_03", 0, "A great floodgate holds back the grotto's water."},
    {STORY_STG5_29_WAVE_DODGING, "dou_10", 0, "Waves roll down the channel toward Mario, out on the water."},
    {STORY_STG5_31_FOUR_EYES, "muj_10", 0, "Aboard the ship, a sailor in glasses keeps a close watch."},
    {STORY_STG5_32_CORTEZS_WARNING, "muj_11", 0, "A cold voice warns Mario to turn back before it is too late."},
    {STORY_STG5_35_ESCAPE_ROUTE, "dou_11", 0, "Water rises in the grotto, and a way out has to be found."},
    {STORY_STG5_36_HOLE_IN_THE_WALL, "dou_11", 0, "{Bobbery} blasts a hole through the rock wall."},
    {STORY_STG5_33_CORTEZ_AND_THE_TREASURE, "muj_12", 0,
     "In a cave piled with gold, a skeleton pirate, {Cortez}, rises to guard his treasure."},
    {STORY_STG5_40_TRUE_IDENTITY, "muj_00", 0, "One of the ship's crew throws off his disguise: it is {Lord Crump}."},
    {STORY_STG5_42_PIRATES_VS_X_NAUTS, "muj_00", 0,
     "{Cortez}'s ghostly ship joins the fight against {Lord Crump} and his X-Nauts."},
    {STORY_STG5_45_PEACH_POTION_PUZZLE, "aji_06", 0, "In a laboratory, Peach mixes a potion from a row of bottles."},
    {STORY_STG5_46_PEACH_DISK_SEARCH, "aji_11", 0, "Unseen, Peach searches the fortress for a {Data Disk}."},
    {STORY_STG5_48_BOWSER_TWILIGHT_TOWN, "usu_00", 0, "{Bowser} stomps into {Twilight Town}."},
    {STORY_STG5_58_FAIR_WINDS, "muj_00", 0, "{Cortez}'s ship carries Mario and his friends back toward {Rogueport}."},
    {STORY_STG5_61_FRANKLYS_HOUSE, "gor_02", 0,
     "At {Frankly}'s house, the {Sapphire Star}'s place is marked off, and the professor reads the {Magical Map} "
     "for the next."},
    {STORY_STG5_66_BELDAM_FINDS_OUT, "gor_04", 0, "A train waits at the station, ready to leave: the {Excess Express}."},

    /* chapter 6 */
    {STORY_STG6_00_START, "sys_01", 6, "A new page of the storybook turns."},
    {STORY_STG6_01_THE_CONDUCTOR, "rsh_04_a", 0,
     "Aboard the {Excess Express}, a grand old train of polished wood, the conductor welcomes Mario."},
    {STORY_STG6_02_A_CASE_OF_LOST_STEW, "rsh_03_a", 0, "In the kitchen, the cook is upset: the lunch has gone missing."},
    {STORY_STG6_03_STAINED_CARPET, "rsh_03_a", 0, "Marks on the carpet lead away from the kitchen."},
    {STORY_STG6_04_GRILLING_HEFF_T, "rsh_02_a", 0, "A passenger with a big appetite is asked a few questions."},
    {STORY_STG6_05_GALLEY_KETTLE_DISCOVERED, "rsh_02_a", 0, "The cook's {Galley Pot} turns up where it shouldn't be."},
    {STORY_STG6_06_PENNINGTONS_ASSISTANT, "rsh_04_a", 0,
     "A penguin detective, Pennington, takes Mario on as his assistant."},
    {STORY_STG6_07_SYLVIA, "rsh_04_b", 0, "In a fine cabin, a well-dressed passenger and her son are travelling together."},
    {STORY_STG6_09_BUBS_REQUEST, "rsh_04_b", 0, "The boy has a favour to ask of Mario."},
    {STORY_STG6_10_THE_CONDUCTOR_ZIP_TOAD, "rsh_04_b", 0, "The conductor stops by with worrying news."},
    {STORY_STG6_11_OBTAIN_AUTOGRAPH, "rsh_00_b", 0, "Mario gets an {Autograph}."},
    {STORY_STG6_12_GIVE_AUTOGRAPH, "rsh_04_b", 0, "Mario hands over the {Autograph}."},
    {STORY_STG6_14_GHOST_T, "rsh_02_c", 0, "In a cabin at night, a pale ghost floats above the floor."},
    {STORY_STG6_15_GHOST_REQUEST, "rsh_02_c", 0, "The ghost asks Mario to find something it lost."},
    {STORY_STG6_16_THE_BAGGAGE_CAR, "rsh_04_c", 0, "Mario is let into the baggage car at the back of the train."},
    {STORY_STG6_17_GHOST_DIARY, "rsh_05_a", 0, "Among the dark, stacked crates lies a {Ragged Diary}."},
    {STORY_STG6_18_BLANKET_EXCHANGE, "rsh_02_c", 0, "The ghost gives Mario a {Blanket} for his help."},
    {STORY_STG6_19_GIVE_BLANKET, "rsh_04_c", 0, "Mario brings the {Blanket} to the conductor."},
    {STORY_STG6_20_END_OF_DAY_1, "rsh_02_c", 0, "Night falls over the train, and Mario goes to bed in his cabin."},
    {STORY_STG6_21_DAY_2, "rsh_02_a", 0, "Morning: the second day of the journey."},
    {STORY_STG6_22_DOCUMENT, "rsh_04_a", 0, "A passenger's {Briefcase} has been opened, and papers are missing."},
    {STORY_STG6_23_VITAL_PAPER, "rsh_01_a", 0, "A {Vital Paper} lies where nobody would look for it."},
    {STORY_STG6_24_A_VITAL_CLUE, "rsh_04_a", 0, "The detective looks over a new clue."},
    {STORY_STG6_25_ZIP_TOAD_APPEARS, "rsh_02_a", 0, "The thief shows himself at last: Zip Toad."},
    {STORY_STG6_26_ZIP_TOAD_CAUGHT, "rsh_02_a", 0, "The thief is caught: Zip Toad."},
    {STORY_STG6_27_RIVERSIDE_STATION, "hom_00", 0,
     "The train stops at {Riverside Station}. The bridge ahead is raised, and the station stands empty."},
    {STORY_STG6_28_STATION_KEY_OBTAINED, "hom_00", 0, KEY},
    {STORY_STG6_29_STATION_DOOR_UNLOCKED, "hom_00", 0, LOCK},
    {STORY_STG6_30_ORIGAMI_STAIRS, "eki_01", 0, PAPER},
    {STORY_STG6_31_KEY, "eki_02", 0, KEY},
    {STORY_STG6_32_UNLOCKING_THE_DOOR, "eki_01", 0, LOCK},
    {STORY_STG6_33_BLOW_THE_POSTER, "eki_03", 0, "A torn poster flaps on the wall. Something may be behind it."},
    {STORY_STG6_35_ORIGAMI_STAIRS, "eki_06", 0, PAPER},
    {STORY_STG6_36_SPRING_JUMP, "eki_05", 0, "A big chest holds the {Ultra Boots}: now Mario can spring high into the air."},
    {STORY_STG6_37_ELEVATOR_KEY, "eki_05", 0, KEY},
    {STORY_STG6_38_RIDE_THE_ELEVATOR, "eki_00", 0, "An old elevator waits to carry Mario up."},
    {STORY_STG6_39_SMORG_1ST_ENCOUNTER, "eki_00", 0, "Dark, wriggling shapes, the Smorgs, swarm out of the shadows."},
    {STORY_STG6_41_ORIGAMI_STAIRS, "eki_00", 0, PAPER},
    {STORY_STG6_42_DRAWBRIDGE_DOWN, "eki_00", 0, "The drawbridge comes down, and the way is open for the train."},
    {STORY_STG6_43_CONDUCTOR_APPEARS, "hom_00", 0, "The conductor hurries up, glad to see the way open."},
    {STORY_STG6_44_END_OF_DAY_2, "rsh_02_c", 0, "Night falls on the second day."},
    {STORY_STG6_45_DAY_3_STARTS, "rsh_02_a", 0, "Morning: the third day of the journey."},
    {STORY_STG6_46_ENGINEER, "rsh_00_a", 0, "At the front of the train, the engineer keeps the engine running."},
    {STORY_STG6_47_00_BAGGAGE_CAR_SMORGS, "rsh_05_a", 0, "Smorgs flood into the baggage car."},
    {STORY_STG6_48_SMORG_MIASMA, "rsh_06_a", 0, "The Smorgs gather into one huge, dark mass on the train: the {Smorg}."},
    {STORY_STG6_49_POSHLEY_HEIGHTS, "rsh_01_a", 0, "The train arrives at {Poshley Heights}, a sunny town of fine villas."},
    {STORY_STG6_51_3_SURPRISE_GUESTS, "pik_02", 0, "Three unexpected guests turn up: the Shadow Sirens."},
    {STORY_STG6_55_01_PEACH_TEC_DELETED, "aji_17", 0,
     "{Grodus} finds out that TEC has been helping Peach, and starts to erase him."},
    {STORY_STG6_55_03_BOWSER_ACTION_STAGE, "kpa_05", 0, "Another of {Bowser}'s own stages begins."},
    {STORY_STG6_70_THOUSAND_YEAR_DOOR, "tik_05", 0,
     "Before the Thousand-Year Door, the {Garnet Star} glows, and the {Magical Map} shows the last star's place."},
    {STORY_STG6_71_FRANKLYS_HOUSE, "gor_02", 0,
     "At {Frankly}'s house, the professor stares at the {Magical Map}: the last star seems to be on the moon."},

    /* chapter 7 */
    {STORY_STG7_00_START, "sys_01", 7, "A new page of the storybook turns."},
    {STORY_STG7_01_FAHR_OUTPOST_1ST_VISIT, "bom_01", 0, "{Fahr Outpost} is a tiny village of Bob-ombs, deep in snow."},
    {STORY_STG7_02_MAYOR_BOB, "bom_02", 0, "In a snug house, the village's mayor hears Mario out."},
    {STORY_STG7_04_BACK_ONLINE, "bom_01", 0, "A giant cannon stands ready in the snow, aimed at the moon."},
    {STORY_STG7_06_TO_THE_MOON, "moo_00", 0, "The cannon fires, and Mario lands on the grey, cratered surface of the moon."},
    {STORY_STG7_07_A_PIPE_APPEARS, "moo_02", 0, "A pipe rises out of the moon's dust."},
    {STORY_STG7_07_01_INSIDE_THE_BUILDING, "aji_19", 0,
     "On the far side of the moon stands the {X-Naut Fortress}, all metal walls and humming machines."},
    {STORY_STG7_08_ELITE_X_NAUTS, "aji_00", 0, "Inside, tougher X-Naut guards stand watch."},
    {STORY_STG7_09_ELEVATOR_KEY_A_LIT_FLOOR, "aji_02", 0, "The floor here is made of tiles that light up underfoot."},
    {STORY_STG7_10_ELEVATOR_ACTIVATED, "aji_01", 0, "The fortress's elevator hums to life."},
    {STORY_STG7_11_PASSWORD_FOR_TODAY, "aji_09", 0, "X-Nauts here know today's password."},
    {STORY_STG7_12_PASSWORD_ENTRY, "aji_01", 0, "A door asks for the password."},
    {STORY_STG7_13_QUIZ_CLEARED, "aji_04", 0, "The quiz is over, and a way opens."},
    {STORY_STG7_14_ELEVATOR_KEY_B, "aji_04", 0, KEY},
    {STORY_STG7_16_FACTORY_DOOR, "aji_18", 0, "A heavy door leads into the fortress's factory."},
    {STORY_STG7_17_CONVEYOR_BELT, "aji_13", 0, "Conveyor belts rumble across the factory floor."},
    {STORY_STG7_18_OFF_SCREEN_STAIRS, "aji_13", 0, "Stairs hide just out of sight, at the edge of the room."},
    {STORY_STG7_19_THE_DOOR_TO_LORD_CRUMP, "aji_13", 0, "A big door stands at the end of the factory."},
    {STORY_STG7_20_LORD_CRUMP_DEFEATED, "aji_14", 0,
     "{Lord Crump}'s machine, {Magnus von Grapple 2.0}, falls apart, and he is beaten for good."},
    {STORY_STG7_25_00_BOWSER_POSHLEY_HEIGHTS, "pik_01", 0, "{Bowser} storms into {Poshley Heights}."},
    {STORY_STG7_25_THE_LAST_MAIL, "aji_18", 0, "One last message comes in, from TEC."},
    {STORY_STG7_26_THE_HIDEOUT_EXPLODES, "aji_07", 0,
     "The {X-Naut Fortress} shakes apart in explosions as Mario escapes."},
    {STORY_STG7_50_A_WAITING_PROF_FRANKLY, "tik_00", 0, "{Frankly} is waiting for Mario down in the sewers."},
    {STORY_STG7_51_THOUSAND_YEAR_DOOR, "tik_05", 0, "Mario stands before the Thousand-Year Door with every Crystal Star."},
    {STORY_STG7_52_THE_PEDESTAL, "tik_05", 0,
     "Mario raises the {Magical Map} before the great door. The seven Crystal Stars rise around him, and the "
     "Thousand-Year Door begins to open."},

    /* chapter 8 */
    {STORY_STG8_00_START, "sys_01", 8, "The last page of the storybook turns."},
    {STORY_STG8_01_1000_DRY_BONES, "las_05", 0, "Skeletons rattle out of the dark, a whole crowd of them."},
    {STORY_STG8_01_01_KEY, "las_05", 0, KEY},
    {STORY_STG8_01_02_LOCK, "las_05", 0, LOCK},
    {STORY_STG8_02_FOLLOW_THE_LIT_TORCHES, "las_08", 0,
     "Torches flicker along the halls. Only the lit ones show the true way through."},
    {STORY_STG8_03_THE_PALACE_GARDEN, "las_09", 0, "A garden lies inside the palace walls, overgrown and still."},
    {STORY_STG8_04_GLOOMTAIL, "las_26", 0, "In a dark chamber, the huge dragon {Gloomtail} rears up."},
    {STORY_STG8_05_STAR_KEY_SLOT, "las_10", 0, "A slot in the stone waits for the {Star Key}."},
    {STORY_STG8_06_MOVING_PLANETS, "las_10", 0, "Stone planets turn slowly around the room."},
    {STORY_STG8_07_BELDAM_CONFRONTATION, "las_09", 0, "{Beldam} and {Marilyn} block the way for a last battle."},
    {STORY_STG8_08_THE_NEW_PATH, "las_19", 0, "A new path has opened deeper into the palace."},
    {STORY_STG8_09_KEY, "las_22", 0, KEY},
    {STORY_STG8_10_LOCK, "las_22", 0, LOCK},
    {STORY_STG8_11_STAR_PUZZLE, "las_20", 0, "Stars are set into the floor, a puzzle waiting to be solved."},
    {STORY_STG8_12_LARGE_STONE_BLOCK, "las_24", 0, "A huge block of stone fills the way."},
    {STORY_STG8_13_KEY, "las_24", 0, KEY},
    {STORY_STG8_14_LOCK, "las_25", 0, LOCK},
    {STORY_STG8_14_01_QUEENS_CHAMBER, "las_28", 0,
     "In a vast chamber at the palace's heart, {Grodus} waits, with Peach held beside him."},
    {STORY_STG8_15_GRODUS, "las_28", 0, "Mario faces {Grodus}."},
    {STORY_STG8_16_SHADOW_QUEEN, "las_29", 0,
     "In the Queen's tomb, the {Shadow Queen} rises, using Peach's body as her own."},
    {STORY_STG8_16_SHADOW_QUEEN, "gor_01", 0, "Darkness falls over {Rogueport}, and its people look up at a black sky."},
    {STORY_STG8_16_SHADOW_QUEEN, "usu_00", 0, "Over {Twilight Town} too, the sky turns black."},
    {STORY_STG8_END_AFTER_THE_BATTLE, "las_29", 0, "The {Shadow Queen} is gone. Light fills the tomb, and Peach is free."},

    /* the ending: one room each for the partners */
    {STORY_STG9_00_EPILOGUE, "gor_00", 0, "At {Rogueport}'s dock, Mario's friends gather to see him off."},
    {STORY_STG9_00_EPILOGUE, "muj_21", 0, "The ship sails away from {Rogueport}, toward home."},
    {STORY_STG9_00_EPILOGUE, "aaa_00", 0, "Back home, Mario sits down with Luigi, who has an adventure of his own to tell."},
    {STORY_STG9_00_EPILOGUE, "gor_02", 0, "At home among his books, {Frankly} goes back to his studies."},
    {STORY_STG9_00_EPILOGUE, "hei_00", 0, "{Goombella} is out in the green fields of {Petal Meadows}."},
    {STORY_STG9_00_EPILOGUE, "nok_01", 0, "In {Petalburg}, {Koops} is home again."},
    {STORY_STG9_00_EPILOGUE, "tou_08", 0, "In the arena of {Glitzville}, {Yoshi} fights on under the bright lights."},
    {STORY_STG9_00_EPILOGUE, "usu_00", 0, "{Vivian} is back in {Twilight Town}."},
    {STORY_STG9_00_EPILOGUE, "muj_20", 0, "Out on the open sea, {Bobbery} sails again."},
    {STORY_STG9_00_EPILOGUE, "gor_01", 0, "In {Rogueport}, {Ms. Mowz} slips through the crowd on business of her own."},
    {STORY_STG9_00_EPILOGUE, "pik_04", 0, "What is left of the X-Nauts gathers in a quiet room."},
    {STORY_STG9_00_EPILOGUE, "tik_00", 0, "Under {Rogueport}, the sewers are quiet."},
    {STORY_STG9_01_END_CREDITS, "end_00", 0, "The credits roll."},
    {STORY_STG9_02_RETURN_TO_ROGUEPORT, "gor_00", 0,
     "Back in {Rogueport} after the adventure: the sky is clear, and the town is busy again."},
};
#define SCENES ((int)(sizeof(kScenes) / sizeof(kScenes[0])))

/* When a row's scene plays. Most scenes play while the story is still one step short of their row and set the
   row's step as they end (hei_00's Hooktail shadow plays at 23 and sets 24; a key's or a lock's step is set as it
   is taken or opened), so a row is said one step before its own. These rows' steps are set before their scene
   instead (by the room before, or at the scene's start): said at their own step. A chapter's title page (sys_01)
   shows while the story is one to three steps short of the chapter's first. Found from the rooms' scripts: the
   step's SET_VALUE in that room's events after their text, before it, or none in that room. */
static const struct {
    short story;
    const char* map;
} kAtOwnStep[] = {
    {STORY_STG0_00_PROLOGUE, "aaa_00"},
    {STORY_STG1_15_MS_MOWZ, "gon_12"},
    {STORY_STG1_18_PEACH_CAUGHT, "aji_10"},
    {STORY_STG1_19_01_BOWSER_CASTLE, "kpa_00"},
    {STORY_STG1_19_02_BOWSER_CASTLE_INTERIOR, "kpa_01"},
    {STORY_STG2_47_AFTER_GETTING_THE_TICKET, "gor_04"},
    {STORY_STG3_00_WELCOME_TO_GLITZVILLE, "tou_20"},
    {STORY_STG3_01_ARENA_INTRO, "tou_03"},
    {STORY_STG3_05_MATCH, "tou_10"},
    {STORY_STG3_12_MINI_YOSHI_EGG, "tou_01"},
    {STORY_STG3_20_14_LOBBY_POSTER, "tou_02"},
    {STORY_STG3_30_NEW_CHAMPION, "tou_08"},
    {STORY_STG3_33_PEACH_THE_SECRET_WEAPON, "aji_10"},
    {STORY_STG4_15_07_BOWSER_ACTION_STAGE, "kpa_03"},
    {STORY_STG5_15_RUNAWAY_SAILORS, "muj_03"},
    {STORY_STG5_19_02_CALL_OF_CORTEZ, "dou_02"},
    {STORY_STG5_21_GROTTO_KEY, "dou_04"},
    {STORY_STG5_21_GROTTO_KEY, "dou_10"},
    {STORY_STG5_21_GROTTO_KEY, "dou_09"},
    {STORY_STG5_66_BELDAM_FINDS_OUT, "gor_04"},
    {STORY_STG6_14_GHOST_T, "rsh_02_c"},
    {STORY_STG6_38_RIDE_THE_ELEVATOR, "eki_00"},
    {STORY_STG6_49_POSHLEY_HEIGHTS, "rsh_01_a"},
    {STORY_STG6_55_03_BOWSER_ACTION_STAGE, "kpa_05"},
    {STORY_STG7_04_BACK_ONLINE, "bom_01"},
    {STORY_STG7_25_THE_LAST_MAIL, "aji_18"},
    {STORY_STG7_26_THE_HIDEOUT_EXPLODES, "aji_07"},
    {STORY_STG8_16_SHADOW_QUEEN, "gor_01"},
    {STORY_STG8_16_SHADOW_QUEEN, "usu_00"},
    {STORY_STG9_00_EPILOGUE, "gor_00"},
    {STORY_STG9_00_EPILOGUE, "muj_21"},
    {STORY_STG9_00_EPILOGUE, "gor_02"},
    {STORY_STG9_00_EPILOGUE, "hei_00"},
    {STORY_STG9_00_EPILOGUE, "nok_01"},
    {STORY_STG9_00_EPILOGUE, "tou_08"},
    {STORY_STG9_00_EPILOGUE, "usu_00"},
    {STORY_STG9_00_EPILOGUE, "muj_20"},
    {STORY_STG9_00_EPILOGUE, "gor_01"},
    {STORY_STG9_00_EPILOGUE, "pik_04"},
    {STORY_STG9_00_EPILOGUE, "tik_00"},
};
#define AT_OWN_STEP ((int)(sizeof(kAtOwnStep) / sizeof(kAtOwnStep[0])))

/* the story steps at which row i's scene plays: [*lo, *hi] */
static void playsAt(int i, int* lo, int* hi) {
    int k;
    *lo = *hi = kScenes[i].story - 1;
    if (strcmp(kScenes[i].map, "sys_01") == 0) {
        *lo = kScenes[i].story - 3;
        return;
    }
    for (k = 0; k < AT_OWN_STEP; k++) {
        if (kAtOwnStep[k].story == kScenes[i].story && strcmp(kAtOwnStep[k].map, kScenes[i].map) == 0) {
            *lo = *hi = kScenes[i].story;
            return;
        }
    }
    if (kScenes[i].story == STORY_STG0_01_PLAZA) {
        *lo = *hi = STORY_STG0_00_PROLOGUE; /* (the prologue's second page, at its first step: 1 is never held) */
    }
}

/* row i plays at a step in [from, to], in this room */
static int playsIn(int i, int from, int to) {
    int lo, hi;
    playsAt(i, &lo, &hi);
    return hi >= from && lo <= to && strcmp(kScenes[i].map, gp->currentMapName) == 0;
}

static unsigned char sSaid[SCENES]; /* each scene said since the story last went back */
static int sLastStory = -1;
static int sFrom;          /* the first step this room has passed through, not yet all said */
static char sLastMap[16];
static int sLastTrouble = -1; /* the Trouble taken on (GSW_TROUBLE_ACTIVE), as last seen */
static unsigned sLastHeld;    /* the Troubles held (bit per id), as last seen (port/troubles_more.h) */

static unsigned heldMask(void) {
    int k, ids[PORT_TROUBLES_MAX];
    const int n = portTroublesHeld(ids);
    unsigned mask = 0;
    for (k = 0; k < n; k++) {
        mask |= 1u << ids[k];
    }
    return mask;
}
static int sPending = -1;     /* a scene waiting for no message window, or -1 */
static const char* sPendingText; /* a description not of a scene (a Trouble's), waiting the same way */
static int sTroubleId;        /* the Trouble its {Trouble} and {Client} name */
static int sPitSaid;          /* the Pit's last floor said, while Mario is on it */
static int sWaited;           /* frames it has waited */
static char sText[768];       /* what is said (the game's encoding) */

static int on(void) {
    static int* sOn;
    static int* sTts;
    if (sOn == NULL) {
        sOn = portSettingsFind("scene_describe");
    }
    if (sTts == NULL) {
        sTts = portSettingsFind("tts");
    }
    return sOn != NULL && *sOn != 0 && sTts != NULL && *sTts != 0;
}

static int said(int i) { return sSaid[i] != 0; }

/* a name as the disc has it (the game's encoding, its tags taken out), or NULL */
static const char* discName(const char* token, size_t len) {
    static char sName[96];
    const char* game = NULL;
    char tag[32];
    int i;
    for (i = 0; i < NAMES; i++) {
        if (strlen(kNames[i].token) == len && strncmp(kNames[i].token, token, len) == 0) {
            break;
        }
    }
    if (i == NAMES) {
        static char sClient[96], sContents[256];
        const int client = len == 6 && strncmp(token, "Client", 6) == 0;
        char* p;
        if (!(client || (len == 7 && strncmp(token, "Trouble", 7) == 0)) || sTroubleId <= 0) {
            return NULL;
        }
        sClient[0] = sContents[0] = '\0';
        portNotesTroubleText(sTroubleId, sClient, sizeof(sClient), sContents, sizeof(sContents));
        for (p = client ? sClient : sContents; *p != '\0'; p++) {
            if (*p == '\n') {
                *p = ' '; /* (the board's line breaks) */
            }
        }
        p = client ? sClient : sContents;
        return p[0] != '\0' ? p : NULL;
    }
    if (kNames[i].unit != NULL && portMsgHas(kNames[i].unit)) {
        game = msgSearch(kNames[i].unit);
    } else if (kNames[i].item > 0 && itemDataTable[kNames[i].item].name != NULL &&
               portMsgHas(itemDataTable[kNames[i].item].name)) {
        game = msgSearch(itemDataTable[kNames[i].item].name);
    } else if (kNames[i].area != NULL) {
        snprintf(tag, sizeof(tag), "menu_monosiri_%s", kNames[i].area);
        if (portMsgHas(tag)) {
            game = msgSearch(tag);
        }
    }
    if (game == NULL || game[0] == '\0') {
        return NULL;
    }
    {
        size_t n = 0;
        int inTag = 0;
        for (; *game != '\0' && n + 1 < sizeof(sName); game++) {
            if (*game == '<') {
                inTag = 1;
            } else if (*game == '>') {
                inTag = 0;
            } else if (!inTag && *game != '\n') {
                sName[n++] = *game;
            }
        }
        sName[n] = '\0';
        return n > 0 ? sName : NULL;
    }
}

/* text (the game's encoding) into out, each {Name} as the disc names it; a name the disc has no text for keeps the
 * translation's own words (the braces taken off) */
static void fillNames(const char* text, char* out, size_t size) {
    size_t n = 0;
    while (*text != '\0' && n + 1 < size) {
        const char* end = *text == '{' ? strchr(text, '}') : NULL;
        if (end != NULL) {
            const char* name = discName(text + 1, (size_t)(end - text - 1));
            const char* from = name != NULL ? name : text + 1;
            size_t len = name != NULL ? strlen(name) : (size_t)(end - text - 1);
            while (len-- > 0 && n + 1 < size) {
                out[n++] = *from++;
            }
            text = end + 1;
        } else {
            out[n++] = *text++;
        }
    }
    out[n] = '\0';
}

static void say(const char* english, int chapter) {
    char raw[768];
    if (chapter > 0) {
        snprintf(raw, sizeof(raw), "%s. %s", portTrGame(kChapter[chapter]), portTrGame(english));
    } else {
        snprintf(raw, sizeof(raw), "%s", portTrGame(english));
    }
    fillNames(raw, sText, sizeof(sText));
    portSpeechDescribe(sText);
}

/* a row of this room for a step in [from, to] not said yet */
static int rowLeft(int from, int to) {
    int i;
    for (i = 0; i < SCENES; i++) {
        if (playsIn(i, from, to) && !said(i)) {
            return 1;
        }
    }
    return 0;
}

static void frameHook(void) {
    const PortModeStatus* m;
    int story, trouble, i;
    if (gp == NULL || seqGetSeq() != SEQ_GAME || seqCheckSeq()) {
        return;
    }
    story = swStoryPeek();
    trouble = swByteGet(GSW_TROUBLE_ACTIVE);
    /* The steps the room has been at since it was entered: a scene's step is often held for less than a frame or
       not at all (gon_01's init raises the story from before 35 straight to 37 as the room loads, the blimp and
       the train leave from 125 and 280 straight to the next chapter's step), so a row matches any step the story
       passed through in its room, not only the one it stops at. */
    if (story < sLastStory) {
        memset(sSaid, 0, sizeof(sSaid)); /* (the story went back: a file loaded) */
        sPending = -1;
        sLastTrouble = trouble;
        sLastHeld = heldMask();
        sFrom = story;
    } else if (strcmp(gp->currentMapName, sLastMap) != 0) {
        /* (raised as the room loaded; a jump of more than a few steps is a file loaded from the title instead) */
        sFrom = sLastStory >= 0 && story > sLastStory && story - sLastStory <= 4 ? sLastStory : story;
    } else if (story > sLastStory && sLastStory >= 0) {
        if (sFrom > sLastStory) {
            sFrom = sLastStory; /* (the steps passed in this room since the last frame: the last one too) */
        }
    } else if (sPending < 0 && sFrom < story && !rowLeft(sFrom, story)) {
        sFrom = story; /* (every step passed through has been said) */
    }
    sLastStory = story;
    snprintf(sLastMap, sizeof(sLastMap), "%s", gp->currentMapName);
    if (strncmp(gp->currentMapName, "gor_", 4) == 0 || on()) {
        portDiscoverReady("scene_describe"); /* (Things to try: in Rogueport, or once Read text aloud is on) */
    }
    m = portModeStatus();
    if (!on() || gp->inBattle || (m->mode != PORT_MODE_NONE && !m->finished)) {
        sPending = -1;
        sPendingText = NULL;
        sLastTrouble = trouble;
        sLastHeld = heldMask();
        sFrom = story; /* (off: nothing kept back to say once on) */
        return;
    }
    /* a Trouble taken on at the Trouble Center's board (a new one: not one already running as a file loads), and
       one solved (it leaves the board's slot, solved) */
    /* (several held, port/troubles_more.h: each script asking about its own makes it the one taken, so a change of
       the one taken is no news; a Trouble new to the held ones is, and one leaving them solved) */
    if (sLastTrouble >= 0 && trouble != sLastTrouble) {
        const unsigned mask = heldMask();
        if (trouble > 0 && !(sLastHeld & (1u << trouble))) {
            sTroubleId = trouble;
            sPendingText = "A Trouble is taken on: {Trouble}, from {Client}.";
            sWaited = 0;
        } else if (sLastTrouble > 0 && trouble == 0 && portNotesTroubleSolved(sLastTrouble) == 1) {
            sTroubleId = sLastTrouble;
            sPendingText = "The Trouble is solved: {Trouble}.";
            sWaited = 0;
        }
        sLastHeld = mask;
    }
    sLastTrouble = trouble;
    /* the Pit of 100 Trials' last floor (any time in the story, most often after it) */
    {
        const int pit100 = strncmp(gp->currentMapName, "jon_", 4) == 0 && swByteGet(GSW_JON_FLOOR) == 99;
        if (pit100 && !sPitSaid) {
            sPendingText = "The hundredth floor of the {Pit of 100 Trials}. Something huge stirs in the dark: {Bonetail}.";
            sWaited = 0;
        }
        sPitSaid = pit100;
    }
    if (sPending >= 0 && !playsIn(sPending, sFrom, story)) {
        sPending = -1; /* (moved on before it could be said) */
    }
    if (sPending < 0) {
        for (i = 0; i < SCENES; i++) {
            if (playsIn(i, sFrom, story) && !said(i)) {
                sPending = i;
                sWaited = 0;
                sSaid[i] = 1;
                break;
            }
        }
    }
    if (sPending < 0 && sPendingText == NULL) {
        return;
    }
    /* between the lines: once no message window is up (a page being read isn't cut off); a scene whose text
       never pauses for ten seconds has moved past what it would describe */
    if (portSpeechWindowUp()) {
        if (++sWaited > 600) {
            sPending = -1;
            sPendingText = NULL;
        }
        return;
    }
    if (sPending >= 0) {
        printf("[scene] said %d %s\n", kScenes[sPending].story, kScenes[sPending].map);
        say(kScenes[sPending].text, kScenes[sPending].chapter);
        sPending = -1;
    } else {
        printf("[scene] said %s\n", strstr(sPendingText, "{Trouble}") != NULL ? "trouble" : "pit 100");
        say(sPendingText, 0);
        sPendingText = NULL;
    }
    fflush(stdout);
}

void portSceneDescribeInit(void) {
    portModHostAddHook(1, kSlot_marioStMain, (void*)frameHook);
}
