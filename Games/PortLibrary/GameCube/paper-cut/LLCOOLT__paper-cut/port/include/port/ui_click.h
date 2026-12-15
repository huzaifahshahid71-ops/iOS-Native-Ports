#ifndef PORT_UI_CLICK_H
#define PORT_UI_CLICK_H

/* Tests: a settings page button pressed by a script, as a click on it does (its own code runs, from the page
 * as drawn): the page's buttons that open the system's file manager, restart, write or remove saves.
 * The items wait in a queue, in order; each is taken by the first button drawn that it names (the queue's
 * head only: the next waits for a later frame), logged "[ui] click ITEM (LABEL)".
 *   $TTYD_UI_CLICK="ITEM|ITEM|..."   queued at the start
 *   ui_click ITEM                    the input script's step (port/src/common/input_pc.c): queued then
 * ITEM names a button by its id (a label's part after "##": "settings_leave", "dolphin", "crash_zip") or its
 * shown text (English runs: "Open the save folder", "Rename", "Delete it for good"); "ITEM=VALUE" hands the
 * button VALUE too (portUiClickValue): what a dialog or a text box would have given it (a folder chosen, a
 * new name). A button pressed twice to confirm takes two items. With the page shut, nothing is taken
 * ($TTYD_SETTINGS_OPEN=1 and $TTYD_SETTINGS_TAB open it at the start). port/src/common/ui_click_pc.c. */

#ifdef __cplusplus
extern "C" {
#endif

void portUiClickQueue(const char* item);
/* 1 when the queue's head names the button with this label (an ImGui label, "Text##id"): taken, logged */
int portUiClickTake(const char* label);
/* the last item taken's VALUE ("" none) */
const char* portUiClickValue(void);
/* items still queued (a script's check that every one was taken) */
int portUiClickPending(void);
/* The input script's wheel N (up > 0) over the settings page's list as well, as the mouse's wheel there: the
 * page takes the notches the next frame it is drawn (portUiWheelTake) and hands ImGui the pointer over its
 * list's scroll bar, the wheel, then the pointer away; logged "[ui] wheel N over the settings page's list". */
void portUiWheelQueue(int notches);
int portUiWheelTake(void);

#ifdef __cplusplus
}
#endif

#endif
