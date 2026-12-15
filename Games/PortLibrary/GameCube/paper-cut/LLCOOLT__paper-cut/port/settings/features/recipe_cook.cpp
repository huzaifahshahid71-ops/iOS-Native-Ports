// Cook from the recipe book (port/include/port/recipe_cook.h): its row, on by default and tagged Experimental
// (settings_layout.cpp places it). The game's side: rels/gor/src/gor_01.c (pc_book_*), port/src/common/recipe_cook_pc.c
// and the list's window in src/manager/winmgr.c (PORT_SELECT_RECIPE_BOOK).
#include "port/settings.h"

namespace {

const bool sAdded = [] {
  portSettingsDeclare("recipe_cook", 1, 0, 1);
  portSettingsAddToggle("Extras", "Cook from the book",
                        "At Zess T.'s, pick a dish you've cooked before from the recipe book: she takes the "
                        "ingredients from your bag, or says which one is missing.",
                        PORT_SETTING_CHANGES_PLAY, "recipe_cook",
                        "recipe book cook zess dish ingredients bag again repeat cooking");
  return true;
}();

} // namespace
