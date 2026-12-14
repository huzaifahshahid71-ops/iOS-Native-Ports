#ifndef PORT_UI_KIT_H
#define PORT_UI_KIT_H

/* Paper Cut's UI in the game's own look (port/src/common/ui_kit_pc.c): one place for every window, notice and
 * line of text the port adds, built from the game's window manager (winmgr.c) so all of it reads as TTYD's.
 *
 *  - The window: the item and badge lists' white frame (windowDispGX2_Waku_col(0), corners 20), black ink,
 *    grey for what can't be chosen, the blue title tab (2BA4FF, white letters), the hand cursor (ICON_1F0).
 *  - Opening and closing as winmgr.c's windows do (winMgrSeq type 0): over 8 frames, turning in from 30
 *    degrees while growing from nothing (curve 12); the reverse to close; text shows once it stands still.
 *    Sounds: 0x2002A opening, 0x2002B closing, 0x20005 a move, 0x20012 OK, 0x20013 back, 0x20014 can't.
 *  - Text: the game's font (FontDrawMessageMtx: the port's {A} button tokens become the game's button
 *    pictures), broken between words to a width, centred or right-aligned, edged for text over the picture
 *    (the HUD's numbers' white with an outline).
 *
 * Coordinates are the 2D camera's: x right from the middle (+-304 the 4:3 picture, portUiHalfWidth() the
 * frame's edge in widescreen), y up from the middle (+-240); a box is (left, top, width, height).
 *
 * Drawing calls go inside a CAMERA_2D dispEntry callback. The post calls (portUiPost*) can be made from
 * anywhere: what is posted in a game frame is drawn in the next one; a poster (portUiAddPoster) posts in the
 * frame it is drawn, so an ImGui overlay keeps its logic and only hands its drawing over. A posted group that appears opens with the
 * window's animation, and one no longer posted closes with it. */

#ifdef __cplusplus
extern "C" {
#endif

/* --- sounds (winmgr.c's) ------------------------------------------------------------------------- */
#define PORT_UI_SFX_OPEN 0x2002A
#define PORT_UI_SFX_CLOSE 0x2002B
#define PORT_UI_SFX_MOVE 0x20005
#define PORT_UI_SFX_OK 0x20012
#define PORT_UI_SFX_BACK 0x20013
#define PORT_UI_SFX_CANT 0x20014
void portUiSfx(int id);

/* --- colours (0xRRGGBBAA) -------------------------------------------------------------------------- */
#define PORT_UI_WHITE 0xFFFFFFFFu  /* the window */
#define PORT_UI_INK 0x000000FFu    /* its text */
#define PORT_UI_GREY 0xA0A0A0FFu   /* a row that can't be chosen */
#define PORT_UI_TAB 0x2BA4FFFFu    /* the title tab */
#define PORT_UI_RED 0xD02020FFu    /* the help box's warnings, a chosen answer */
#define PORT_UI_BLUE 0x2050B0FFu   /* a chosen row's text where the hand isn't enough */
#define PORT_UI_GOLD 0xB05A00FFu   /* ink-on-white tones: what to do now, a condition (a dark orange) */
#define PORT_UI_GOOD 0x1E8A2EFFu   /* ahead, won, got */
#define PORT_UI_DIM 0x808080FFu    /* a quiet note */
#define PORT_UI_HEAD 0x505050FFu   /* a box's heading */
/* a partner's face (the battle menu's icon; partner 1 Goombella .. 7 Ms. Mowz), -1 for another */
int portUiPartnerIcon(int partner);
/* the field HUD's own pictures (statuswindow.c): PORT_UI_HUD_MARIO Mario's face, _HP the HP banner's red, _FP_ICON
 * the FP flower, _FP the FP banner's orange; a partner's HUD face by the party's ids (1 Goombella .. 7 Ms. Mowz) */
#define PORT_UI_HUD_MARIO 0
#define PORT_UI_HUD_HP 1
#define PORT_UI_HUD_FP_ICON 2
#define PORT_UI_HUD_FP 3
int portUiHudIcon(int which);
int portUiHudPartnerIcon(int partner);
/* the battle prompts' picture of a button (PAD_BUTTON_A...; the stick: 0x10000 up, 0x20000 down, 0x40000 left, 0x80000 right), pressed (a stick: tilted) or not */
int portUiPadIcon(int button, int pressed);
/* a colour's alpha multiplied by a (0..1): a fading window or text */
unsigned portUiFade(unsigned rgba, float a);

/* --- the open/close animation (winMgrSeq type 0) ------------------------------------------------ */
#define PORT_UI_OPEN_FRAMES 8
/* age: frames since it began opening (closing 0) or closing (closing 1); scale 0..1 and turn in degrees */
float portUiOpenScale(int age, int closing);
float portUiOpenTurn(int age, int closing);
/* still: fully open (text and contents show) */
int portUiOpenStill(int age, int closing);

/* --- drawing (in a CAMERA_2D callback) ------------------------------------------------------------ */
/* the frame's half width in 2D units: 304 at 4:3, more in widescreen */
float portUiHalfWidth(void);
/* the top of the space under the HUD's rows (the status bar's, when out), gap units below; 240 - gap when none */
float portUiTopClear(float gap);
/* the same for what stands over the 2D units' x0..x1: under the modes' boxes over that span only (the replay's
   and a board run's labels at the left went down under the right's box, onto a battle's command ring) */
float portUiTopClearOver(float x0, float x1, float gap);
/* portUiTopClearOver for a label in the top left (left 1) or top right corner: the 240 units in from the safe edge */
float portUiTopClearCorner(int left, float gap);
/* The picture's edges a HUD piece may go up to, in 2D units: the half width and the top and bottom pulled in by
 * what the device's safe area cuts off the picture (a notch, rounded corners, the home indicator;
 * port/layout.h), the same on both sides. Everything placed at an edge uses these, never portUiHalfWidth or
 * +-240 themselves (those are the picture's own edges: for a dim, a conversion to pixels). */
float portUiSafeHalfWidth(void);
float portUiSafeTop(void);
float portUiSafeBottom(void);
/* the top of a cutscene's black bar at the foot (camdrv.c's letterbox), -1000 when none shows: low boxes stand
   on it, not across its edge */
float portUiLetterboxFoot(void);
/* A box of the game's 2D units (top-left at x, y; y up) as the window's points for the mouse and touch: out =
 * left, top, right, bottom. Never under PORT_UI_TOUCH_MM across or tall on the screen's real size (a finger's
 * 9 mm; port/layout.h's points per mm): a small key keeps its look and gets the room around it. 0 before there
 * is a window (out all 0). Every clickable kit piece takes its hit box from here. */
#define PORT_UI_TOUCH_MM 9.0f
int portUiHitRect(float x, float y, float w, float h, float out[4]);
/* The touch controls and the content are laid out apart: the on-screen controls live
 * where they live (along the bottom, their own fixed layout) and the game's content never moves, shrinks or
 * rewraps because of them; nor do the controls move because of content. So the layout helpers below (Right,
 * Left, RightFrom, LeftFrom, ShiftX, Lift, Drop, Place, ColumnX, BookArrowsX) always answer as with no controls:
 * the box as it is, 0 moves. Only the input and query ones (On, Under, HoldArea) see the controls. Content
 * still keeps to the screen's own safe area and edges (portUiSafe*). A box is (x, y, w, h) as everywhere here
 * (top-left, y up). */
int portUiTouchOn(void); /* the controls show now */
/* the farthest right the box may reach, from x, with no control under it (x + w when none is in the way; a
 * control left of the box's middle does not count: portUiTouchLeft's) */
float portUiTouchRight(float x, float y, float w, float h);
/* the farthest left it may start, up to x + w (x when none is in the way) */
float portUiTouchLeft(float x, float y, float w, float h);
/* the same counting only the controls whose middle is right of from (Right) or left of it (Left): a wide box
 * (the Start menu's help) gives way to the controls at its ends, not to a row of them across its middle */
float portUiTouchRightFrom(float x, float y, float w, float h, float from);
float portUiTouchLeftFrom(float x, float y, float w, float h, float from);
/* how far to move the box across (towards the picture's middle) for no control to lie under it: 0 when none
 * does, and 0 when no move gets it clear (a row of controls across its middle: it stays where it was) */
float portUiTouchShiftX(float x, float y, float w, float h);
/* how far to move the box up (Lift: the controls under its lower half) or down (Drop: over its upper half) for
 * none to lie under it: 0 when none does. For what can't get clear sideways (a phone held sideways at 16:9 and
 * wider has a row of controls across the bottom middle): the help box, a bottom notice and the dojo's box move
 * up into the menu's room instead; the controls stay where they are */
float portUiTouchLift(float x, float y, float w, float h);
float portUiTouchDrop(float x, float y, float w, float h);
/* a control lies under the box now */
int portUiTouchUnder(float x, float y, float w, float h);
/* The one way for a pill, key, card or notice over the game to keep out of the controls: moved across towards
 * the middle when that clears it (ShiftX), else down when it stands in the upper half (Drop), up in the lower
 * (Lift), a little past the circles; left as it is when nothing is under it. Whatever stands under the box
 * moves by the same (the caller's: the box's y difference). */
void portUiTouchPlace(float* x, float* y, float w, float h);
/* a column of page arrows (each about 48 across) at x from top to bottom: its x moved in together off any control */
float portUiTouchColumnX(float x, float top, float bottom);
/* the journal books' page arrows' x (the game's win_log.c pair, 440 right of the book's x, its top arrow at the
 * book's y and the other 240 under), moved in together off any control */
float portUiBookArrowsX(float bookX, float bookY);
/* The game's window for each role. Every window the port adds takes the kind whose job it does, so a box in a
 * battle looks like the battle's own and a counter in the field like the field's:
 *   MENU      a list, a dialog, a help box or a notice in the field: winmgr.c's window (corner 20, solid white,
 *             the blue title tab; opens turning in and growing).
 *   BATTLE    a label or a box of the battle's HUD: the battle menu's command and target names and its help
 *             (battle_seq_command.c, battle_menu_disp.c: corner 10, white at 0xCF, the picture showing through).
 *   ANNOUNCE  a notice in a battle: the battle's announcement (battle_message.c, battle_seq.c: corner 10, solid).
 *   HUD       a counter or readout over the field: the Pianta Parlor's token counter (evt_yuugijou.c: corner 16,
 *             translucent; 0xCF here as the battle's labels, for ink to be read on it).
 * BATTLE, ANNOUNCE and HUD never turn: they fade in and out. AUTO: BATTLE in a battle, HUD out of one. */
#define PORT_UI_WIN_AUTO 0
#define PORT_UI_WIN_MENU 1
#define PORT_UI_WIN_BATTLE 2
#define PORT_UI_WIN_ANNOUNCE 3
#define PORT_UI_WIN_HUD 4
int portUiWindowKindNow(void);
/* a window of a kind, standing (alpha 0..1 fades it) */
void portUiWindowKind(int kind, float x, float y, float w, float h, unsigned rgba, float alpha);
/* a menu's window (rgba: PORT_UI_WHITE, or a tint), grown by scale and turned by turn degrees about its middle */
void portUiWindow(float x, float y, float w, float h, unsigned rgba, float scale, float turn);
/* the same with a winmgr-style open: age/closing as above */
void portUiWindowOpen(float x, float y, float w, float h, unsigned rgba, int age, int closing);
/* A dialog's own open state (a dialog drawn by its own code, not posted). portUiDialog, called where it draws
 * each frame, dims the screen behind as its window grows (opening as the game's windows when it starts being
 * drawn, or after a gap) and says whether its contents show yet; when it stops being drawn the kit closes the
 * window (shrinking and turning away). portUiOpenStart / portUiOpenEnd do the same by hand, with the sounds. */
typedef struct PortUiOpen {
    int live;
    unsigned start, last; /* frames (retraceCount) it opened and was last drawn */
    float x, y, w, h;     /* the window as last drawn */
    int sound;            /* set by its owner: the open and close sounds when it opens and closes by itself */
    int closing;          /* portUiDialogFade: closing with its contents, from closeStart */
    unsigned closeStart;
} PortUiOpen;
/* A dialog that opens AND closes with its contents (the kit's own close of a dialog no longer drawn is a blank
 * card). Call it every frame, shown or not: it returns the contents' alpha (0..1; 0: draw nothing this frame).
 * While shown it is portUiDialog (the contents fading in with the window); once shown goes 0 the window fades out
 * where it last stood and the owner keeps drawing its contents at the returned alpha until it reaches 0. */
float portUiDialogFade(PortUiOpen* o, int shown, float x, float y, float w, float h, unsigned char dim);
/* the contents' alpha of a dialog drawn with portUiDialog this frame (its window's fade-in) */
float portUiDialogAlpha(const PortUiOpen* o);
void portUiOpenStart(PortUiOpen* o, int sound);
int portUiOpenAge(const PortUiOpen* o);
int portUiDialog(PortUiOpen* o, float x, float y, float w, float h, unsigned char dim);
void portUiOpenEnd(PortUiOpen* o, int sound);
/* A flat rounded box with no frame's shading (a meter's trough, a tile, a cell): the window's shape, tinted */
void portUiFlat(float x, float y, float w, float h, unsigned rgba, float corner);
/* A key or a tile (an on-screen keyboard's key, a swatch's or a preset's frame): the game's small window, its face
 * white, the chosen one the chosen cream; one palette for every page. alpha 0..255. */
#define PORT_UI_KEY 0xFAF8F0FFu    /* a key's face */
#define PORT_UI_CHOSEN 0xFFE890FFu /* the chosen key or tile */
void portUiKey(float x, float y, float w, float h, int chosen, unsigned char alpha);
/* A button's picture beside a key's word ("{A} Choose" on the title band, a card's "{A} Next"): the size the game
 * draws its own button icons at beside its words (a controller's button, a keyboard's key cap and the touch
 * controls' alike), for portButtonsGameIconScale around the key's text. In running text (a help line, a notice)
 * the pictures stay a capital's height. */
#define PORT_UI_KEY_ICON 0.55f
/* A meter across w at (x, y top), 9 high: its trough, fill 0..1 in rgba, parts - 1 white lines dividing it */
void portUiBar(float x, float y, float w, float fill, unsigned rgba, int parts, float alpha);
/* A bar graph across w at (x, y top), h high: n bars side by side (n <= PORT_UI_GRAPH_MAX), each with two heights
 * 0..255 (of h): a's from the floor in rgbaA, b's in front in rgbaB (either may be NULL). Drawn in one go, so a
 * graph of hundreds of bars is one item of the kit's (MAX_ITEMS is 256). */
#define PORT_UI_GRAPH_MAX 256
void portUiGraph(float x, float y, float w, float h, const unsigned char* a, const unsigned char* b, int n,
                 unsigned rgbaA, unsigned rgbaB, float alpha);
/* the blue title tab centred on cx, its top at y (winmgr's: 28 high, 14 into the window), with text */
void portUiTitleTab(float cx, float y, float w, const char* text, unsigned char alpha);
/* the screen dimmed behind a dialog */
void portUiDim(unsigned char alpha);
/* A ring about (cx, cy) from radius inner out to outer, the game's window bent round (its frame at both edges, its
 * paper between), tinted rgba; x radii times kx (the wheels' picture-to-units ratio). A wheel's backdrop: the middle
 * stays clear. */
void portUiRing(float cx, float cy, float outer, float inner, float kx, unsigned rgba);
/* the hand pointing right at a row whose text starts just right of x, its middle about y */
void portUiCursor(float x, float y);
/* The "Experimental" tag (port/include/port/labs.h) beside a feature's name: a round pill in the kit's dark orange
 * with the translated word's first letter ("E") in white, one line of the name's text high and as wide, its top-left
 * at (x, y top) for a name whose letters are scale. Returns its width. It goes PORT_UI_TAG_GAP after the name, and
 * at least PORT_UI_TAG_ROOM before whatever follows on its line (a row's value). Its meaning is said in words where
 * it shows: the focused row's help ends "Experimental: still being tested." and a page with the tag has a legend
 * (the pill and the word) on its heading line. */
#define PORT_UI_TAG_GAP 6.0f
#define PORT_UI_TAG_ROOM 12.0f
#define PORT_UI_TAG_WORD "Experimental" /* (labs.h's PORT_EXPERIMENTAL_WORD) */
#define PORT_UI_TAG_HELP "Experimental: still being tested."
float portUiTagWidth(float scale);
float portUiTag(float x, float y, float scale, unsigned char alpha);
/* the same (kept for callers that had a narrower form: the pill is the only look) */
float portUiTagCompact(float x, float y, float scale, unsigned char alpha);

/* The smallest text: no line of the port's is drawn under this scale of the game's font (its 24-unit cell at 12:
 * capitals about 8 pixels at 480 lines). A line too long for its room at that height is narrowed across, wrapped
 * or reworded, never made smaller; lines that stand side by side as equals (tiles' captions) share one scale. */
#define PORT_UI_TEXT_MIN 0.5f
/* How much bigger the port's notices draw on a small screen (a phone held upright, where the picture is a third
 * of it): the picture's real height (port/layout.h's points per mm) decides, so their capitals stay about
 * PORT_UI_READ_MM tall whatever the picture's size. 1 on a desktop, a television, a phone held sideways; at most
 * 1.6. Times Large text (Accessibility; port/include/port/text_scale.h), at most 2 in all. */
#define PORT_UI_READ_MM 1.5f
float portUiReadScale(void);
/* the same for capitals mm tall (a label read at a glance in play: the item wheel's, 2.2 mm) */
float portUiReadScaleMm(float mm);
/* text flags */
#define PORT_UI_LEFT 0
#define PORT_UI_CENTRE 1   /* x is the middle */
#define PORT_UI_RIGHT 2    /* x is the right end */
#define PORT_UI_EDGE 4     /* outlined (text over the picture) */
#define PORT_UI_SQUEEZE 8  /* one line, narrowed to width instead of broken */
#define PORT_UI_SOUND 16   /* (posts) the open and close sounds */
#define PORT_UI_ENGLISH 32 /* (posts) the text is an English key: portTrGame'd here */
#define PORT_UI_TITLED 64  /* (notices) the text's first line is the window's blue title tab ("Achievement" over
                              the name): the game's list window then, in a battle too, opening and closing as it */
#define PORT_UI_FIXED 128 /* (notices) placed by the screen and its safe area only: never moved, narrowed or rewrapped
                              for touch controls (the rule: content and controls never move for each
                              other) */
/* text in the game's encoding (with {A} tokens), its top-left at (x, y) (or as flags say), broken between
 * words to width (0: no limit), at most 8 lines a 24 * scale apart; returns the lines */
int portUiText(float x, float y, float scale, unsigned rgba, int flags, float width, const char* text);
int portUiTextLines(float scale, float width, const char* text);
/* 1 when the '.' at dot (text from start) ends no sentence: an initial or title (Huff N. Puff, Jr. Troopa, Mr. L,
 * the Koopa Bros.), an abbreviation (z. B., Nr.), a German ordinal ("vom 20. Platz"), or the next word in lower
 * case. Every page or cut "at a sentence's end" asks it */
int portUiDotInSentence(const char* start, const char* dot);
/* the widest of its lines as portUiText would break and draw them (lines: how many; may be NULL) */
float portUiTextWidest(float scale, float width, const char* text, int* lines);
/* The game's speech balloon (windowDispGX_Message, WINDOW_TYPE_NORMAL) round content cw x ch. Its picture is two
 * overlapping ovals stretched over the box, so text placed by the box's corners runs past its outline: the box
 * (w x h, at least minW x minH) whose inside holds the content, and where the content's top-left goes from the
 * box's top-left (dx right, dy down). The tail's tip hangs 1.2 h under the box's top, its foot at 0.38 of the
 * way along (windowdrv.c). */
void portUiBalloonFit(float cw, float ch, float minW, float minH, float* w, float* h, float* dx, float* dy);
/* the widest content a balloon at most maxW across holds (wider text wraps) */
float portUiBalloonContentMax(float maxW);
float portUiTextWidth(const char* text, float scale);

/* English (a portTr key) in the game's encoding, the translation where the release's font shows it; an
 * untranslated or made-up text (UTF-8) folded to what the font has. Valid until 8 more calls. */
const char* portUiGameText(const char* english);
/* shown (UTF-8, in the menu language) for the game's font, or english where the font can't show its letters
 * (Japanese menus on the US and EU releases) */
const char* portUiGameTextOr(const char* shown, const char* english);
/* shown (UTF-8) already in the menu language, or no words to translate (a time, "RTA 1:02.33"): the font's form
 * of it, never looked up (a lookup would miss and the tests' text check list it as left in English). Valid until
 * 4 more calls. */
const char* portUiGameTextMade(const char* shown);

/* --- posting (from anywhere, drawn next frame) ---------------------------------------------------- */
/* where a notice stands */
#define PORT_UI_AT_TOP 0    /* top middle, under the HUD's rows; several stack down */
#define PORT_UI_AT_BOTTOM 1 /* low middle, over where message windows sit; several stack up */
#define PORT_UI_AT_CENTRE 2
/* A notice: a white window with the text (game encoding, or English with PORT_UI_ENGLISH) centred in it,
 * opening and closing as the game's windows. id names it from frame to frame (the same id: the same window,
 * its text may change). Post it every frame while it's up. */
void portUiPostNotice(const char* id, int at, int flags, const char* text);
/* A low notice with its foot at bottom (2D y) instead of the stack's (PORT_UI_BOTTOM) */
#define PORT_UI_BOTTOM -196.0f
void portUiPostNoticeY(const char* id, float bottom, int flags, const char* text);
/* a notice was drawn over this 2D rect last frame (y0 < y1, y up): a name tag there steps out from under it
   (top, if not NULL: that notice's top edge) */
int portUiNoticeCovers(float x0, float y0, float x1, float y1, float* top);
/* the notice id as drawn last frame (2D units, y up): out = left, bottom, right, top; 0 when it wasn't drawn (a
   notice a click or tap answers: port/src/aurora/mode_leave_aurora.c's leave ask in a battle) */
int portUiNoticeRect(const char* id, float out[4]);
/* a dialog (portUiDialog / portUiDialogFade) drawn this frame or the last over that 2D rect (y up): what
   stands in the world under it (the players' name tags) hides */
int portUiDialogCovers(float x0, float y0, float x1, float y1);
/* A notice with an icon (the game's icon id) left of its text, as the game's "got" windows. */
void portUiPostNoticeIcon(const char* id, int at, int flags, int icon, const char* text);
/* A notice whose window is tinted rgba instead of the paper's white (the randomizer's finds, port/rando_seeds.h) */
void portUiPostNoticeTint(const char* id, int at, int flags, unsigned rgba, const char* text);
/* A window of the group id, opening as a whole; and text, drawn when it stands still (2D units). Its kind is
 * the kit's choice (a menu's when the group has a title tab, else PORT_UI_WIN_AUTO's), or said with ...Kind. */
void portUiPostWindow(const char* id, float x, float y, float w, float h, unsigned rgba);
void portUiPostWindowKind(const char* id, int kind, float x, float y, float w, float h, unsigned rgba);
void portUiPostText(const char* id, float x, float y, float scale, unsigned rgba, int flags, float width,
                    const char* text);
/* a flat box (portUiFlat) and one of the game's icons (centre x, y; alpha in rgba's low byte) of the group,
 * drawn when its window stands still */
void portUiPostFlat(const char* id, float x, float y, float w, float h, unsigned rgba, float corner);
void portUiPostIcon(const char* id, float x, float y, int icon, float scale, unsigned rgba);
/* the hand (portUiCursor) of the group, pointing right at what starts just right of x, its middle about y */
void portUiPostCursor(const char* id, float x, float y);
/* a graph (portUiGraph) of the group, shown with its contents (the bars copied: a and b need not outlive the call) */
void portUiPostGraph(const char* id, float x, float y, float w, float h, const unsigned char* a,
                     const unsigned char* b, int n, unsigned rgbaA, unsigned rgbaB);
/* a ring (portUiRing) of the group, opening and closing with it; dim > 0 also dims the picture behind it by that
 * much (post it first: what is posted after draws over it) */
void portUiPostRing(const char* id, float cx, float cy, float outer, float inner, float kx, unsigned rgba,
                    unsigned char dim);
/* a picture of a backend's own (pic: its number) of the group, w x h centred on (cx, cy), alpha its opacity, fading
 * as the group opens and closes; drawn by the function set with portUiSetPicDraw (none set: nothing drawn; the
 * Aurora build's remake partner wheel, port/include/port/remake_partywheel.h) */
typedef void (*PortUiPicDraw)(int pic, float cx, float cy, float w, float h, float alpha);
void portUiSetPicDraw(PortUiPicDraw fn);
void portUiPostPic(const char* id, int pic, float cx, float cy, float w, float h, float alpha);
/* a soft glow of the group, size across centred on (cx, cy), tinted rgba (its alpha the glow's strength), fading as
 * the group opens and closes: the Charge move's glow (effect.tpl's image 30, src/effect/eff_charge.c) laid three
 * times, wide and faint to small and bright, added over what is behind (the GameCube partner wheel's pointed face) */
void portUiPostGlow(const char* id, float cx, float cy, float size, unsigned rgba);
/* a partner's own field model of the group (port/include/port/wheel_preview.h: who is the partner wheel's id),
 * standing with its feet at (cx, footY), scale 2D units a model unit, alpha its opacity, fading as the group opens and closes;
 * face: 1 turned to the right, -1 to the left */
void portUiPostModel(const char* id, int who, float cx, float footY, float scale, float alpha, int face);
/* the quick wheels' ring (items, partners): the window's paper dark and a little see-through, the field dimmed a
 * touch, so the white tiles, the gold one pointed at and the hand read on it */
#define PORT_UI_WHEEL_RING 0x343C58C8u
#define PORT_UI_WHEEL_DIM 0x30
/* the blue title tab (portUiTitleTab) of the group: centred on cx, its top at y (14 over its window's top) */
void portUiPostTitle(const char* id, float cx, float y, float w, const char* text);
/* The same for 640 x 480 picture units from the top-left, y down (port/mod_host.h's) */
void portUiPostWindow480(const char* id, float x, float y, float w, float h, unsigned rgba);
void portUiPostText480(const char* id, float x, float y, float scale, unsigned rgba, int flags, float width,
                       const char* text);
/* text's width in the game's font at scale, for a layout made before drawing (0 before the font loads) */
float portUiMeasure(const char* text, float scale);

/* vi_aurora.c endFrame, around the ImGui overlays' pass (mods' draws, the settings overlays): what is posted
 * between the two is kept and drawn by every game frame until the next pass */
void portUiPassBegin(void);
void portUiPassEnd(void);
/* printf with the format looked up first (portTr), in the game's encoding; the English format where the font
 * can't show the translation (Japanese menus on the US and EU releases). Valid until 8 more calls. */
const char* portUiGameFormat(const char* english, ...);

/* once a game frame (system.c makeKey): last frame's posts become this frame's, the groups age */
void portUiKitFrame(void);
/* fn runs once a game frame, just before the swap, to post what it shows (a C++ overlay's drawing moved onto
 * the game's: posted in the game's frame it is drawn in that frame, also when frames aren't shown) */
void portUiAddPoster(void (*fn)(void));
/* A full window posted this frame (one that dims the picture and takes the input: the Battle log's reader) asks for
 * the kit's drawing to go over the game's own HUD this frame and the next, the status bar, a battle's menus and its
 * units' status icons (otherwise the kit draws under them: notices stay out of their way) */
void portUiKitOverHud(void);
/* What shows while the game is held (frame advance, photo mode, a lost controller), when no game frame runs and
 * a poster's posts would never be drawn: fn runs in each of the hold's redraws (portUiHeldPass) and what it posts
 * is drawn over the held picture, standing open (no window animation: the picture itself stands still). Only
 * then: its posts are not the game frame's. */
void portUiAddHeldPoster(void (*fn)(void));
/* vi_aurora.c, in a hold's loop after the held frame is drawn again: the held posters' pass, drawn through the
 * 2D camera (camdrv.c portCamDrawOne) */
void portUiHeldPass(void);
/* camdrv.c camDraw (and the in-between frames' draw), after every camera: Skip any scene's shade (port/scene_skip.h
 * portSceneSkipShade) black over the whole picture, the game's message windows and fades included, and the kit's
 * own drawing over it (while shaded, its pass moves here from the 2D camera's list, so the ring shows) */
void portUiShadePass(void);

#ifdef __cplusplus
}
#endif

#endif
