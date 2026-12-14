// Setups (port/settings/features/enhancement_presets.cpp), for the launcher's setup page (launcher_ui.cpp): "Set up
// your adventure" on a new install's first start, and again from the Play tab's Setup line and Settings' Setup row.
// The setups themselves (bases, rules, packs, what is in place now) are port/include/port/presets.h.
#pragma once

#include "port/presets.h"

// The page is due: a new install's first start (no settings.txt found), not shown before
// ($TTYD_PRESET_PICKER=1 shows it anyway: tests).
bool portPresetPickerDue();
// It was answered (a setup put in place, or Skip): never shown again.
void portPresetPickerDone();

// The setup page asked for again (the Play tab's Change, Settings' Setup row in the launcher): the launcher shows it
// over the tabs, filled in from the settings now, until it is closed (portSetupPageClosed).
void portSetupPageRequest();
bool portSetupPageRequested();
void portSetupPageClosed();
// A setup by a test's name: a quick pick's ("Story", "Everything"), or "base,rules,packs" (classic or plus; original,
// remake, story or challenge; packs joined by +: pm64 spm ss party bros explorer rando access speed, or all)
bool portSetupFromName(const char* name, PortSetup* out);

// A Paper Mario ROM was just linked (pm64_link.cpp): "Turn on all Paper Mario 64 content?" is asked
// (where the link was made: the launcher, the settings page, the Start menu's form) until answered.
// Yes turns the Everything Paper Mario 64 switch on; No leaves the settings as they are.
void portPresetPm64Linked();
bool portPresetPm64AskPending();
void portPresetPm64Answer(bool yes);
// the question and its note (English)
extern const char* const kPresetPm64Ask;
extern const char* const kPresetPm64AskNote;

// Your games' checklist (Settings Plan 2, G5): how many of the Remake page's rule changes are on (total: how many
// there are)
int portRemakeRulesOn(int* total);
