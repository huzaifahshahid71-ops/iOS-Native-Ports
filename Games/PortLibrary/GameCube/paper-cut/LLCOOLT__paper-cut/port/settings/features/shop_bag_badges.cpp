// Four helpers' settings, each off by default and its own one switch (Experimental: settings_layout.cpp's kLabs):
// buying and selling several at once (port/include/port/shop_qty.h), the full bag's item sent to storage
// (port/include/port/full_bag_store.h), badge favourites and filters in Find (port/include/port/badge_favs.h) and
// Rowf's parcel of the player's own Paper Mario 64 save's badges (port/include/port/pm64_gift.h).
#include "port/settings.h"

namespace {

const bool sAdded = [] {
  portSettingsDeclare("shop_qty", 0, 0, 1);
  portSettingsAddToggle("Enhancements", "Buy several at once",
                        "In shops, after Yes to an item, choose how many, each with its total; selling an item "
                        "you hold more than one of asks too. Each still earns its shop point; the bag limit stays.",
                        PORT_SETTING_CHANGES_PLAY, "shop_qty",
                        "shop buy sell several many quantity stack how many mushrooms bulk");
  portSettingsDeclare("full_bag_store", 0, 0, 1);
  portSettingsAddToggle("Enhancements", "Send it to storage",
                        "With the bag full, the item you choose to leave behind goes to the item storage instead, "
                        "while it has room. Badges and key items as before.",
                        PORT_SETTING_CHANGES_PLAY, "full_bag_store",
                        "bag full storage store keep throw away discard item pickup");
  portSettingsDeclare("badge_favs", 0, 0, 1);
  portSettingsAddToggle("Enhancements", "Badge favourites",
                        "In Find on the Badges list, {X} or a tap on the star stars a badge; Show lists your "
                        "favourites or one kind: Jump, Hammer, Partner, Defence or FP.",
                        0, "badge_favs", "badge favourite favorite star filter kind jump hammer partner defence fp find");
  portSettingsDeclare("pm64_save_gift", 0, 0, 1);
  portSettingsAddToggle("Enhancements", "Rowf's parcel",
                        "With your Paper Mario 64 ROM linked and its save picked (A Paper Mario save), Rowf gives each "
                        "file one of each of his badges that save owned. Picked before? Pick it again.",
                        PORT_SETTING_CHANGES_PLAY | PORT_SETTING_CHANGES_SAVES, "pm64_save_gift",
                        "paper mario 64 pm64 save badges gift parcel rowf free");
  return true;
}();

} // namespace
