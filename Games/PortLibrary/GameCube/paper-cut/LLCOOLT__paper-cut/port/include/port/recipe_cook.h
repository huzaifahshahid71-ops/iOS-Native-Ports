/* Cook from the recipe book (the setting "recipe_cook", on by default, Experimental): at Zess T.'s, "Want me to
 * cook?" gains a row to cook a dish already in the recipe book (cooked before on this file). She picks the
 * ingredients from the bag herself (the cheapest way the bag can make it) or says which one is missing; from the
 * pick on, everything is her own cooking (rels/gor/src/gor_01.c cooking_evt: the confirm, the scene, the dish,
 * the recipe flag, an Archipelago seed's Cooksanity). The list is the game's item-select window
 * (PORT_SELECT_RECIPE_BOOK, src/manager/winmgr.c): the dishes the bag can make first, the others greyed. */
#ifndef PORT_RECIPE_COOK_H
#define PORT_RECIPE_COOK_H

#ifdef __cplusplus
extern "C" {
#endif

/* evt_win_item_select's window type for the recipe book's dishes (src/manager/winmgr.c) */
#define PORT_SELECT_RECIPE_BOOK 0x7F03

/* the setting */
int portRecipeCookOn(void);

/* The dishes the list shows (gor_01.c sets them before opening it): item ids, each greyed when the bag can't
 * make it now (still chosen: she then says what's missing) */
#define PORT_RECIPE_COOK_MAX 160
void portRecipeCookSetList(const int* ids, const int* grey, int n);
int portRecipeCookListCount(void);
int portRecipeCookListAt(int i, int* grey);

/* The game's "Want me to cook?" choice (msgSearch("gor_01_select"): its Yes and No rows) with the recipe book's
 * row between them: Yes 0, From the recipe book 1, No 2 (the cancel). NULL when the game's text isn't the two
 * rows it should be (the game's own choice is shown then). */
const char* portRecipeCookChoice(const char* gameSelect);

/* An ingredient's name with its article as the game's own messages give it ("a Fire Flower", "eine
 * Feuerblume", "une ..."; evt_msg.c evtMsgFmtStr), where her line's language is the item names' own; else the
 * name alone. Into out (at least 64), returned. */
const char* portRecipeCookAnItem(const char* name, char* out, int size);

/* Zess T.'s lines, in the game's encoding, laid out for her window, ending as given ("<k>" or "<o>"); fmt is
 * the English (port/assets/lang/<code>/recipe-cook.txt), its %s filled from a..c (game-encoding names). Each
 * which (0..3) keeps its own buffer, valid until the next call with the same which. */
const char* portRecipeCookSay(int which, const char* fmt, const char* a, const char* b, const char* c,
                              const char* end);

#ifdef __cplusplus
}
#endif

#endif
