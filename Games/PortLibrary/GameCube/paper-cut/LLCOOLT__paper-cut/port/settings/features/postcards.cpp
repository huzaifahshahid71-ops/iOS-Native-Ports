// Postcards (Journal tab, Progress page): port/src/aurora/scrapbook_aurora.c, port/include/port/scrapbook.h.
#include "port/settings.h"

namespace {

const bool sAdded = [] {
  portSettingsDeclare("postcards", 1, 0, 1);
  portSettingsAddToggle("Journal", "Postcards",
                        "At each chapter's end a postcard of it comes by Mailbox SP, from a picture you took in that "
                        "chapter or a still of its end; they go in the Journal's Scrapbook.",
                        0, "postcards", "postcard mailbox picture photo chapter scrapbook journal");
  return true;
}();

} // namespace
