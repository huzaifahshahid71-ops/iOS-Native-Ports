#ifndef PORT_TEXT_SCALE_H
#define PORT_TEXT_SCALE_H

/* Paper Cut's own text, one size rule (port/settings/text_scale.cpp, port/src/common/text_scale_pc.c).
 *
 * Everything Paper Cut draws in letters of its own (the overlays over the game: toasts, wheels, timers,
 * HUD labels; the pages; the screens drawn with the game's font: the hub, the notes, the draft and shop,
 * the recap, the title band...) takes its size from here, so it grows with the window, follows Large text
 * (Accessibility, port/include/port/large_text.h) and never drops below a size a phone can read. The
 * game's own text is not touched: it scales with the picture as the game drew it.
 *
 *   window   min(height / 720, width / 960): a 1280x720 window is 1, 1080p 1.5, 4K 3; 4:3 by its height
 *            (1024x768 1.07); 21:9 by its height too (2560x1080 1.5); a phone upright by its width.
 *   user     Large text's 1 to 2.
 *   floor    PORT_UI_TEXT_MIN_PX, or PORT_UI_TEXT_MIN_MM of the real screen (a phone's 2.2 mm is about
 *            14 points), whichever is larger, times Large text.
 *   ceiling  a twelfth of the window's short side: the largest letters still leave room for a box.
 *
 * Boxes, padding and wrapping follow the text: a site sizes them from the px it draws at (or multiplies
 * them by portUiTextK()), wraps to the room the window leaves (portUiTextWrap), and keeps the box on the
 * screen. Draw-only: nothing here touches the game's state or its random numbers. */

#ifdef __cplusplus
extern "C" {
#endif

#define PORT_UI_TEXT_BASE_PX 15.f /* body text of the overlays at a 1280x720 window, 100 % */
#define PORT_UI_TEXT_MIN_PX 13.f  /* never smaller, in window points */
#define PORT_UI_TEXT_MIN_MM 2.2f  /* nor smaller than this on the real screen (phones, tablets) */

/* --- Dear ImGui text (port/settings/text_scale.cpp; Aurora builds) --- */

/* The window's factor (above) this frame, before Large text and the floor. */
float portUiWindowScale(void);
/* px: a size designed for a 1280x720 window at 100 % (15 body, 18 a heading, 12 a note). The size to draw
 * at now: the window's factor and Large text applied, the floor and the ceiling kept. */
float portUiTextPx(float px);
/* The body text's growth now: portUiTextPx(PORT_UI_TEXT_BASE_PX) / PORT_UI_TEXT_BASE_PX. Multiply a box's
 * padding, gaps, icons and radii designed at 720p by it, so the box follows its text. */
float portUiTextK(void);
/* The widest a wrapped line may be: want (already scaled) but no wider than the window less margin on
 * each side (scaled too), so a toast or panel never runs off a 4:3 or upright phone screen. */
float portUiTextWrap(float want, float margin);
/* Once a frame, before the overlays (portSettingsDraw): the window's size and the picture's (for the
 * game-font screens below) are taken from the frame. */
void portUiTextFrame(void);

/* --- The game's font (port/src/common/text_scale_pc.c; every build) --- */

/* A FontDrawScale for Paper Cut's own text drawn with the game's font in the game's 608x480 space: base
 * (the site's size, 0.6 to 1) times Large text, no more than most (the largest the site's box and screen
 * position take, >= base), and on a small screen at least the size that keeps the letters
 * PORT_UI_TEXT_MIN_MM tall (never past most). Headless: base times Large text, to most. */
float portUiGameScale(float base, float most);
/* portUiGameScale(base, most) / base: the site's line steps, padding and box heights times this. */
float portUiGameScaleK(float base, float most);
/* A Start-menu or mode page's growth (its rows' letters about 0.75): Large text up to 1.5, and a phone's
 * floor. Such a page draws its letters at s * this, steps its rows by ROW_STEP * this and shows
 * (int)(rows / this) of them a view, scrolling or paging the rest, as the Settings tab does with Large text. */
float portUiPageGrow(void);
/* (port/settings/text_scale.cpp, each frame) the picture's height in window points and the screen's
 * window points per mm; 0 unknown */
void portUiGameTextPicture(float picH, float pointsPerMm);

#ifdef __cplusplus
}
#endif

#endif
