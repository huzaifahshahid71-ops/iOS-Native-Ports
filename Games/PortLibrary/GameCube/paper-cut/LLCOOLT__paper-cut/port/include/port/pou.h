#ifndef PORT_POU_H
#define PORT_POU_H
/* Options where you meet a feature ("So many things are buried for users"; the plan's first
 * rule, the 0.6.0 settings plan 2.1). Anything Paper Cut adds that a player meets while playing (a
 * note, a wheel, a pop-up, an overlay, a mode's host) offers a small Options window right there, in the game's own
 * windows: the feature's own switch first, its main options under it, and "All settings" last, which opens the
 * Start menu's Settings on that row. Each row IS a settings row (the same key, the same setter): the window only
 * shows rows that exist on the settings page, found as the page finds them, by the tab its feature names and its
 * English label. (port/src/aurora/pou_aurora.c; the headless build has none: its calls do nothing.)
 *
 * By controller (up, down, A, B), keyboard, a click and a tap alike. It never moves for the touch controls and
 * never stands where they are. While it is up the game beneath takes no input. */
#ifdef __cplusplus
extern "C" {
#endif

typedef struct PortPouRow {
    const char* tab;   /* the tab its feature names when it adds the control (portSettingsAdd*'s first argument) */
    const char* label; /* its English label there */
} PortPouRow;

/* Opens the window: title (English, translated inside), then the rows that exist now, then "All settings"
 * (opens Settings on rows[0]). Does nothing in a replay or while another is up. Prints
 * "[s3] options: <title> opened (<n> rows)". */
void portPouOpen(const char* title, const PortPouRow* rows, int count);
/* The same, by a feature's name in pou_aurora.c's own table (the wheels, the pop-ups, the overlays: "item_wheel",
 * "partner_wheel", "battle_popups", "story_recap", "achievements", "overlay", "timer", "notes", "echoes", "pings",
 * "retry", "pm64_bosses", "specials"); 0 when it has no such feature. */
int portPouOpenFor(const char* feature);
/* 1 while the window is up (the game's own input is held) */
int portPouShowing(void);
/* each frame, from the game's 2D draw and input: draws it and takes its input */
void portPouFrame(void);
/* The small prompt a thing shows to say Options is there: the button's glyph and the word "Options", for drawing
 * through the UI kit's text (a translated string with the kit's button tag in it; never NULL). */
const char* portPouPrompt(void);

/* --- Options on the things themselves (W7's additions) ---------------------------------------------------------
 * A thing that shows over the game (a card, a pop-up, an overlay, a timer) says where it stands each frame it is
 * drawn; a click or a tap there, or (button) the Options button, opens portPouOpenFor(feature). Never marks a
 * menu as up: the field's own clicks and taps stay the field's everywhere else. Nothing in a replay or while the
 * window is up. */
#define PORT_POU_NO_BUTTON 0 /* a click or a tap only */
#define PORT_POU_IN_FIELD 1  /* the button too, while Mario has his controls in the field (never in a battle) */
#define PORT_POU_HELD 2      /* the button too, whenever: the thing holds the game itself (the story recap) */
/* its box in the game's 2D units (top-left at x, y; y up), as the UI kit's. 1 when the button opens it now: the
 * thing then draws portPouPrompt(); 0: no prompt (a click or a tap still opens it) */
int portPouOffer(const char* feature, float x, float y, float w, float h, int button);
/* the same for a thing drawn in the window's points (Dear ImGui's: left, top, right, bottom), click and tap only */
void portPouOfferPoints(const char* feature, float left, float top, float right, float bottom);
/* A box of a thing's own that a click or a tap presses (2D units, as portPouOffer's): 1 on the frame after it
 * was pressed (the Game Over screen's "Don't offer this again"). id names it from frame to frame. */
int portPouBoxTap(const char* id, float x, float y, float w, float h);
/* port/settings/features/pou_pointer.cpp: the mouse's left button or a finger (finger 1) went down at a window
 * point; 1 when a thing's box took it (a finger never where a touch control lies under the box) */
int portPouPointerDown(float wx, float wy, int finger);
#ifndef __cplusplus
struct PADStatus;
/* src/sdk/DEMOPad.c, each pad read: the window's input (the game gets none while it is up), the things' Options
 * button, and portPouFrame */
void portPouPad(struct PADStatus* pads);
#endif

#ifdef __cplusplus
}
#endif
#endif
