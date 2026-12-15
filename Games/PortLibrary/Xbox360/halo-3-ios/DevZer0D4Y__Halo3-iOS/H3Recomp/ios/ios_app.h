// iOS app glue: where the game's files live on the device, and the log.

#pragma once

#include <string>

namespace h3::ios
{
    // Sets up the app's Documents folder (the log, landscape-only hints) and
    // returns the path of the XEX to run there: default_patched.xex when a
    // title update was recompiled, else default.xex. Empty, after telling the
    // player what to copy, when the game isn't there yet.
    std::string PrepareDocuments();

    // A short message over the game (top center, fades after ~2.5 s), from
    // any thread.
    void ShowToast(const std::string& text);
}
