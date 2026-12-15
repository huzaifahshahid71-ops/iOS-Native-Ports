// The launcher's first-run step (Settings Plan 2, G4; port/settings/features/first_run.cpp): on a new install's
// first start, one page before "How do you want to play?": the menu language, the text size, captions for sounds
// and less flashing, each changed right there. Launcher only. General's "Set up again" brings the step and the
// presets back (in the launcher at once; from the game, the next time the launcher opens).
#pragma once

// "Set up again" was asked for: the step and the presets are due again (saved: first_run_again).
bool portFirstRunAgain();
// The presets were answered after it: not due again.
void portFirstRunAgainDone();
// The step is shown now, before the presets (a new install's first start, or Set up again; not in a test of the
// presets alone: $TTYD_PRESET_PICKER_* without $TTYD_FIRST_RUN=1).
bool portFirstRunStepDue();
// The step's page, filling the launcher's page room (a paper card), for a controller, the keyboard, the mouse and
// touch. back: this frame's way back (B, Escape, Android's back), which is Next here: nothing is lost. Returns
// true once it is done (Next): the presets follow.
bool portFirstRunStepDraw(float scale, bool back, float time);
