/* The pause menu's Settings tab (port/include/port/pause_settings.h): the
 * settings in the game's own menu, so nobody has to know about F1 or
 * Back/Select. A tab after the Journal and the Wardrobe, in the game's windows
 * and font. It opens as the Journal does, on its entries' buttons (two
 * columns, each category's picture from the game's icons): the settings
 * page's tabs that hold plain settings (an on/off, a choice, a number;
 * portSettingsControls), not its modes and tools. A opens one's own page (a
 * book, as the Journal's Tattle log), B goes back; each page keeps its cursor
 * while the menu is open. There each setting is changed with left and right
 * (A: the next value) where it is, the selected one's explanation in the help
 * box. A category with pages (Enhancements: port/settings/settings_layout.cpp's PAGE lines) opens
 * on buttons of its own as the front page's, a page each, as the Modes page's hub does; B on one of
 * its pages goes back to them. After the settings come the features' Start menu forms
 * (port/include/port/pause_forms.h: the window, presets, the saves' tools,
 * the controllers) and, for a section of the full page with no form, a row
 * that opens the full page on its tab. The buttons end with
 * "Full settings page", which opens the full page over the menu (closing it
 * comes back here). A setting that applies from the next start, once changed,
 * brings a "Restart now" row (port/include/port/restart.h), which restarts
 * after a second A. The help box shows the whole note, two lines at a time
 * as the game's own help: the C-stick turns its page, and a longer one turns
 * by itself now and then (portPauseHelpTurn).
 *
 * From 0.6.0 (the 0.6.0 settings plan): the front page is the Settings home (homeRows, homeLayout,
 * homeDisp): a quick row of keys, the layout's tabs in two columns (The game, This device) and a foot row of
 * keys; each tab's page is a strip of its layout groups, one map with the launcher and the full page; and the
 * same page machinery is the Start menu's Modes tab (portPauseSettingsAsModes, port/include/port/menu3.h).
 *
 * src/window/win_root.c adds the tab (TARGET_PC blocks): its place in the
 * row, its label, its page (menu id 5, active 16) and its help text, which
 * msgSearch takes from portPauseSettingsMsg. */
/* the Start menu's statics in a block of their own, the second screen's menu's while it runs (port/companion_section.h) */
#define PORT_SECTION_MENU
#include "port/companion_section.h"
#include "port/ap_native.h"
#include "port/text_fit.h"
#include "port/font_ext.h" /* portTextLead: walking the game's text a letter at a time */
#include "port/menu_crawl.h"
#include "port/pause_settings.h"
#include "port/bindings.h"
#include "port/photo.h"
#include "port/stats.h"
#include "port/rando_tracker.h"
#include "port/journal_quests.h"
#include "port/cards_journey.h"
#include "port/story_recap.h"
#include "port/scrapbook.h"
#include "port/progress_hub.h"
#include "port/pm64.h"
#include "port/pm64_media.h"
#include "port/spm.h"
#include "port/sticker_star.h"
#include "port/remake_music.h"
#include "port/replay.h"
#include "port/pause_bindings.h"
#include "port/menu_speed.h"
#include "port/menu_tap.h"
#include "port/menu3.h"
#include "port/modes_hub.h"
#include "port/mode_leave.h"
#include "port/mode_tags.h"
#include "port/launcher_back.h"
#include "port/warp_map.h"
#include "port/companion.h"
#include "port/companion_menu.h"
#include "port/pause_forms.h"
#include "port/presets.h"
#include "port/quick_states.h"
#include "port/clip.h"
#include "port/sound_guide.h"
#include "port/restart.h"
#include "port/remake_toggle.h"
#include "port/settings.h"
#include "port/changed_settings.h"
#include "port/settings_search.h"
#include "port/settings_moment.h"
#include "port/discover.h"
#include "port/labs.h"
#include "port/remake_icons.h"
#include "port/title_menu.h"
#include "port/speech.h"
#include "port/tr.h"
#include "port/ui_kit.h"
#include "port/button_markup.h"
#include "port/view.h"
#include "port/versus.h"
#include "port/luigi.h" /* portLuigiFaceForce: versus is the brothers */
#ifdef PORT_TOUCH_OVERLAY
#include "port/touch_overlay.h"
#endif
#include "port/map_edits.h"
#include "port/statesync.h"
#include "port/large_text.h"
#include "driver/seqdrv.h"
#include "driver/camdrv.h"
#include "icon_ids.h"
#include "data/item_data.h"
#include "mario/mario_pouch.h"
#include "manager/fontmgr.h"
#include "mario/mariost.h"
#include "pmario_sound.h"
#include <demo/DEMOPad.h>
#include <dolphin/gx.h>
#include <dolphin/pad.h>
#include <dolphin/vi.h> /* (VIGetRetraceCount: when the page last drew) */
#include <ctype.h>
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void portSettingsToggle(void); /* port/settings/settings_ui.cpp: the full page */
void portSettingsOpenAt(const char* tab); /* the full page on one of its tabs */
void portSettingsOpenFold(const char* label); /* a section's fold there opened (settings_ui.cpp) */
int portPauseSubtabKeyTake(void);         /* port/settings/features/pause_subtabs.cpp: the keyboard's turns */
int portPauseSubtabShiftHeld(void);
int portPauseSubtabsUp(void);

/* KIND_BINDINGS: the Controls page's Bindings row; KIND_FORM: a feature's Start menu form's row
 * (port/include/port/pause_forms.h), KIND_SUBHEAD its heading; KIND_SECTION: a section of the full
 * page with no form here, which opens the full page */
enum { KIND_HEADING = -1, KIND_RATE = 3, KIND_ALL = 4, KIND_RESTART = 5, KIND_PHOTO = 6, KIND_CATEGORY = 7,
       KIND_BINDINGS = 8, KIND_FORM = 9, KIND_SUBHEAD = 10, KIND_SECTION = 11, KIND_VERSUS = 12, KIND_GROUP = 13,
       KIND_MAPEDIT = 14 /* the Map editor (port/settings/features/map_editor.cpp): the menu closed, the editor */,
       KIND_TOUCHEDIT = 15 /* the on-screen controls' layout editor (port/touch): the menu closed, the editor */,
       KIND_LEAVE = 16 /* "Leave <mode>" (port/include/port/mode_leave.h): the front page's first, A twice */,
       KIND_LAUNCHER = 17 /* Back to the launcher (port/include/port/launcher_back.h): the front page's last; A
                             asks first, as General's row and its binding do */,
       KIND_REMAKELOOK = 18 /* the live remake toggle (port/include/port/remake_toggle.h): the front page's button,
                               shown while a remake look is on; A flips the look, the menu stays open */,
       KIND_SEARCH = 19 /* the search (Settings Plan 2, G1): the front page's "Search settings..." and the results
                           page's words row; A opens the game's keyboard, Done shows what it found */,
       KIND_PANEL = 20 /* layout B: a mode or a setting with rows of its own (its form's, its options': port/settings/
                          features/mode_panels.cpp) as one row, "Raid boss...": A puts them alone on the book (its
                          panel, sPanel), B comes back */,
       KIND_MODES = 21 /* the Settings home's foot: "Modes", which opens the Start menu's Modes tab
                          (port/include/port/menu3.h) */,
       KIND_PAGEKEY = 22 /* the Settings home's quick row: a page of a tab by its own name ("Language", General's
                            first page; "Mods", a page of Games and mods): A opens that page on its rows. They were
                            tabs of their own until 0.6.0, one choice from the front page, and stay so */,
       KIND_QSTATE = 23 /* the Settings home's quick row, with Quick states on: Save state (cat 0) and Load state
                           (cat 1), each opening the quick slots' page (port/include/port/quick_states.h) */,
       KIND_CLIP = 41 /* the Settings home's quick row, with Clip that on: the moments before the menu saved as a
                         video (port/include/port/clip.h) */,
       KIND_WHEREAMI = 46 /* the Settings home's quick row, with Find your way by sound on: the room read aloud once the
                             menu closes (port/include/port/sound_guide.h) */ };
/* The Settings home (the gear tab's front page; the 0.6.0 settings plan 4.2): where a row stands on it.
 * A quick row of small keys along the top (the remake look's two switches, Photo mode, the search, Leave <mode>
 * while one runs), two columns of the tabs under small headings ("The game", "This device"), and a foot row of
 * small keys on the Back button's line (Modes, the full page, Back to the launcher, Restart now when pending). */
enum { HOME_NONE = 0, HOME_QUICK = 1, HOME_GAME = 2, HOME_DEVICE = 3, HOME_FOOT = 4 };
/* layout B: the panel open (its row's English label), or NULL; the row and view to go back to */
static const char* sPanel;
static int sPanelRow, sPanelTop;
/* the Bindings page open (port/include/port/pause_bindings.h): it has the input and the panel */
static int sBindings;
#define MAX_ROWS 1024 /* every setting listed fits, with room for the features still coming */
/* The front page: the Journal's entry buttons (win_log.c: 224 x 32, the
 * cursor's lifted 8 up and left over its shadow, the others grey) in two
 * columns, filled down the left first; up and down go through them in order,
 * left and right across. Spaced as the Journal's (45) while they fit, closer
 * when they don't. */
#define BANNER_W 200.0f
#define BANNER_COL_X 130.0f /* each column's middle, either side */
#define BANNER_MID 12.0f    /* the middle of the column: the page's */
#define BANNER_SPAN 228.0f  /* the most from the first's middle to the last's */
/* A category's page: a book as the Journal's Tattle log (winBookGX), wider:
 * the category's picture and name heading the left page, then a row a
 * setting, its name on the left page and its value on the right. */
#define BOOK_X (-264.0f)
#define BOOK_W 528.0f
#define BOOK_TOP 144.0f
/* Large text (port/include/port/large_text.h): rows its scale taller, fewer to a view (7 at 100 %) */
#define LARGE (portLargeTextScale())
#define VISIBLE (visibleRows())
/* The two-page view: a page whose rows all open something (the Modes tab's six, a Settings page
 * of panels) lists them on the left page and shows the chosen one's own rows on the right page, following the
 * cursor; A, a click or a second tap moves the hand into the right page, B (or a tap on the left page) back. A
 * panel opened from a page of value rows shows the same way: that page's rows' names on the left, the panel on the
 * right. Nothing opens over the book. The rows' code draws and hit-tests between ROW_X and VALUE_X: the whole book
 * (bookSide(0)), its left page (1) or its right page (2). */
static f32 sRowX = -236.0f, sValueX = 244.0f;
static int sBookSide;  /* 0 the whole book, 1 its left page, 2 its right page */
static int sRowDrop;   /* lines the rows start lower by: the right page's title line */
static int sNamesOnly; /* drawing the left page under an open panel: the rows' names, no values */
static int sSecondPass; /* drawing the right page after the left: no book, strip or legend again */
static void bookSide(int side) {
    sBookSide = side;
    sRowX = side == 2 ? 26.0f : -236.0f;
    sValueX = side == 1 ? -26.0f : 244.0f;
    sRowDrop = side == 2 ? 1 : 0;
}
#define ROW_X sRowX
/* a page's room for a name or a value beside the other (the two-page view: half of the one page) */
#define ROW_HALF (sBookSide != 0 ? (sValueX - sRowX) / 2.0f - 4.0f : BOOK_W / 2.0f - 44.0f)
/* the first row's top: under the page's heading, or (a page of sub-tabs: layout B, stripShown) higher, under the
 * strip of tabs on the book's top edge in the heading's place */
#define ROW_TOP_PLAIN 94.0f
#define ROW_TOP_STRIP 120.0f
static f32 rowTop(void);
#define ROW_TOP (rowTop())
#define ROW_STEP (24.0f * LARGE)
/* the help box's top above its 100 % place (Large text's taller box, the touch lift: win_root.c) */
float portPauseHelpRise(void);
/* The tab's way out by a finger or a click, as the Wardrobe's and the Multiplayer page's (beside the touch
 * controls' B, which the Start menu keeps as in 0.5.1): "{B} Back" at the right,
 * 4 over the help box (its top at -130 at 100 %, up with its rise), under the book and the front page's buttons,
 * which end above it. A tap or a click on it is the tab's B. */
#define BACK_W 128.0f
#define BACK_H 24.0f
#define BACK_RIGHT (BOOK_X + BOOK_W)
static f32 backTop(void) {
    return -130.0f + 4.0f + BACK_H + portPauseHelpRise();
}
/* the book's pages' height: its bottom edge (16 under the pages; the spine's 24 is in the middle, clear of the
 * Back) 6 over the Back, so the book is never over the button nor the button over the book; at the least two
 * rows' room. Judge #16: at 200 % on 4:3 the 4th row ran under the taller help box. */
static f32 bookPageH(void) {
    const f32 h = BOOK_TOP - 8.0f - 16.0f - (backTop() + 6.0f);
    const f32 least = (BOOK_TOP - 8.0f - ROW_TOP) + 2.0f * ROW_STEP + 2.0f;
    return h < least ? least : h;
}
#define BOOK_PAGE_H (bookPageH())
/* the book's view: the room from ROW_TOP down to 2 over its pages' bottom, in rows of ROW_STEP; at least 2 */
static int visibleRows(void) {
    const f32 room = ROW_TOP - (BOOK_TOP - 8.0f - BOOK_PAGE_H) - 2.0f;
    const int n = (int)(room / ROW_STEP + 0.001f);
    return n < 2 ? 2 : n;
}
#define VALUE_X sValueX
/* the air between a row's name and its value: grows with Large text (at 175% the fixed 16 read as "Play with
   one button" running into "Off") */
#define VALUE_GAP (16.0f * LARGE)
/* a page's heading grows less: at 175% "Labs" lay on its sticker and the rule under it */
#define HEAD_LARGE (LARGE < 1.2f ? LARGE : 1.2f)
/* the cursor's number (a slider) for a mouse or a finger: "-" at BAR_X0, "+" ending at VALUE_X, a bar between
 * them (BAR_PAD in from each), its value left of it. A click or tap on - or + steps it, on the bar (or a drag
 * along it) sets it there: barDisp, sliderPoint */
#define BAR_X0 (VALUE_X - sBarLen)
#define BAR_PAD (20.0f * LARGE) /* (the keys grow with Large text: at 200 % a fixed 20 put them over the bar's ends) */
#define BAR_IN 8.0f   /* the bar's ends in from the keys (the knob's half, and a clear gap at either end) */
#define BAR_GAP 14.0f /* between the value and the - key */
/* the bar's length: BAR_FULL where the row has the room, shorter down to BAR_LEAST beside a longer name (the right
   page's half width), else none (barRoom). sBarLen: the cursor's row's as last drawn, 0 with none shown (a click
   there is then the row's, not the bar's) */
#define BAR_FULL (90.0f + 2.0f * BAR_PAD)
#define BAR_LEAST (2.0f * (BAR_PAD + BAR_IN) + 12.0f) /* (the keys whole, a short bar between: the right page's Master) */
static f32 sBarLen = 130.0f;
/* the help box holds about 30 letters a line (15 of Japanese) */
/* a row that opens a page: its arrow's room at the row's right end, and the arrow's size (the map's is 32) */
#define OPENS_W 18.0f
#define OPENS_S 0.9f
#define HELP_COLS 30
#define HELP_MARK_COLS 4 /* the R page mark's room at the lines' end, when there are more pages */

typedef struct Row {
    int kind; /* KIND_HEADING, a control's (0-2), KIND_RATE or KIND_ALL */
    const char* label;
    PortSettingsControl c;
    int form;         /* KIND_FORM: its form (sForms) */
    PortPauseRow f;   /* KIND_FORM: the form's row */
    const char* tab;  /* KIND_SECTION: the full page's tab it opens; a Modes hub page's heading: its button */
    int group;        /* KIND_SUBHEAD: a group's heading (port/settings/settings_layout.cpp), not a form's;
                       * KIND_HEADING: a Modes hub button's page (port/include/port/modes_hub.h) */
    int held;         /* the title menu's (no file in play): one that works on a file, greyed (kNoFileNote) */
    int cat;          /* KIND_CATEGORY: the category it opens (sCats) */
    int home;         /* the Settings home: where it stands (HOME_QUICK, HOME_GAME, HOME_DEVICE, HOME_FOOT) */
    const char* desc; /* KIND_SECTION: what the section is (its own note, English), shown on the right page */
    int vform;        /* KIND_PANEL: 1 + a one-row form named as the panel (Badge presets) whose row's value the panel's
                       * row shows and left and right change, as the form's own row would (f: that row); 0 none */
} Row;

static void sectionPreviewDisp(const Row* r, f32 x, f32 y);

/* The title menu's scopes (port/include/port/title_menu.h): over the title with no file, the rows
 * that work on the file in play are greyed (PORT_SETTING_IN_GAME) and the Modes page is the title
 * menu's own; on its temporary file, the Modes hub shows the modes that need no file of the player's */
static const char kNoFileNote[] = "This one works on the file in play: load a file, then find it in the Start menu.";

static int titleNoFile(void) {
    return portTitleScope() == PORT_TITLE_NO_FILE;
}

/* a Modes page row (its section's label, its group) shown on the temporary file: the modes that need no file of
 * the player's and end by themselves (back to the title's Modes list, title_menu.h), their settings, and the
 * story's remixes (switches for the next adventure; Master Quest remixes the Pit too) */
static int titleModeShown(const char* label, const char* group) {
    static const char* const kShown[] = {
        "Versus battle",        "Raid boss",            "Quiz party",
        "Tattle cards",         "Dungeon master",       "Pit of 100 Trials in co-op",
        "Boss rush",            "Boss refights",        "Paper Mario 64 bosses",
        "Endless Glitz Pit",    "Battle puzzles",       "Action-command dojo",
        "Roguelike",            "Roguelike difficulty", "Roguelike floors",
        "Roguelike seed",       "The Paper Tower",      "Paper Tower seed",
        "Remix",                "Remix: fights",        "Remix: area traits",   "Remix: bosses",
        "Remix seed",           "Master Quest set",
        /* (the checklist of the modes shown: a setup with no mode pack, Classic+ or the Remake style tile, has every
           mode off, and without it the title's hub had no button at all, an empty page under "Modes" with the help
           box left on the home's first row. With it the hub always has Shown, and a mode ticked there is on the
           hub at once) */
        "Modes shown",
    };
    size_t i;
    if (portTitleScope() != PORT_TITLE_TEMP_FILE) {
        return 1;
    }
    if (group != NULL && strcmp(group, "Just for fun") == 0) {
        return 1; /* (switches: they go with whichever mode is played) */
    }
    for (i = 0; label != NULL && i < sizeof(kShown) / sizeof(kShown[0]); i++) {
        if (strcmp(label, kShown[i]) == 0) {
            return 1;
        }
    }
    return 0;
}

/* the features' Start menu forms (portPauseAddForm: pause_forms_aurora.c, outside this file's block, so the
 * second screen's copy of the menu has them too) */
#define sForms gPortPauseForms
#define sFormCount gPortPauseFormCount
static const char* sMessage; /* a form's answer, in the help box until the cursor moves (English) */
static int sMessageN;        /* (each answer its own help tag) */
/* A start refused because another mode runs asks to leave it first (port/include/port/mode_leave.h): the ask,
 * already in the game's encoding (two names in a translated sentence), shown while sMessage points at it */
static char sSwitchAsk[256];

/* sMessage in the game's encoding */
static const char* messageText(void) {
    return sMessage == sSwitchAsk ? sSwitchAsk : portTrGame(sMessage);
}


/* a form's category: where its section is shown (port/settings/settings_layout.cpp) */
static const char* formTab(int f) {
    PortSettingsPlaceInfo p;
    portSettingsPlace(sForms[f]->tab, sForms[f]->section, &p);
    return p.tab;
}

/* a form's page of its tab (layout B): its section's group in the table (Archipelago on Adventure > Randomizer, Fuse
   badges on Extras > New badges and dishes), or "\x01", no group of the table's: the tab's last page */
static const char* formGroup(int f) {
    PortSettingsPlaceInfo p;
    if (sForms[f]->section == NULL || !portSettingsPlace(sForms[f]->tab, sForms[f]->section, &p) || p.group == NULL) {
        return "\x01";
    }
    return p.group;
}

/* a form hidden now: its section's row is (a Lab switched off: port/settings/settings_layout.cpp), or it is built-in Archipelago's page while that Lab is off */
static int formHidden(int f) {
    PortSettingsPlaceInfo p;
    portSettingsPlace(sForms[f]->tab, sForms[f]->section, &p);
    return portSettingsPlaceHidden(&p) ||
           (sForms[f]->section != NULL && strcmp(sForms[f]->section, "Archipelago") == 0 && !portLabOn("archipelago"));
}

static int selectable(int kind) {
    return kind != KIND_HEADING && kind != KIND_SUBHEAD;
}

/* A row named as its page or panel (its sub-tab or heading just above says it): on the Start menu by a short name of
 * its own, never longer, the page giving the context (playtest1 read "Volume" three times on Audio's Volume panel).
 * The rows keep their labels (tests, search, the full page); the search's results, under no such heading, keep the
 * names too. NULL: the row's own name */
static const struct {
    const char* label;
    const char* shown;
} kShownAs[] = {
    {"Volume", "Master"},         /* Audio > Volume: the whole game's, as the full page's mixer names it */
    {"Frame rate", "Rate"},       /* Display > Frame rate */
    {"Soundtrack", "Source"},     /* Audio > Soundtrack */
    {"Controllers", "Connected"}, /* Controls > Controllers: the ones plugged in */
    /* Games and mods: each game's page (its sub-tab) names the game, so its rows drop it: every row one line at one
       size ("Paper Mario 64 bosses" shrank, "Super Paper / Mario bosses" wrapped, "Everything Paper
       Mario 64" wrapped when chosen). The panels' headings on the right page keep the full names */
    {"Link the remake", "Link"},
    {"Remake sound effects", "Sound effects"},
    {"Link Paper Mario 64", "Link"},
    {"Everything Paper Mario 64", "Everything"},
    {"Paper Mario 64 partners", "Partners"},
    {"Paper Mario 64 Star Spirits", "Star Spirits"},
    {"PM64 reunions", "Reunions"},
    {"Paper Mario 64 bosses", "Bosses"},
    {"PM64 dojo", "Dojo"},
    {"Paper Mario 64 enemies", "Enemies"},
    {"Tattle Log: Paper Mario 64", "Tattle Log"},
    {"Paper Mario 64 badges", "Badges"},
    {"PM64 sounds", "Sounds"},
    {"Link Super Paper Mario", "Link"},
    {"Super Paper Mario bosses", "Bosses"},
    {"Super Paper Mario foes", "Foes"},
    {"Link Sticker Star", "Link"},
    {"Sticker Star bosses", "Bosses"},
    {"Sticker Star Things", "Things"},
    {"Sticker Star looks", "Looks"},
    /* (Games and mods > Mods and Journal > Notes keep their names) */
};

/* a sub-tab's name on the strip: short, the page's heading and the search keep the group's full name
   (Games and mods' seven names squeezed to 40% and "Mods" clipped). Never longer than the group's name */
static const struct {
    const char* group;
    const char* shown;
} kStripAs[] = {
    {"Your games", "Games"},
    {"Paper Mario 64", "PM64"},
    {"PM64: foes and more", "PM64 foes"},
    {"Super Paper Mario", "SPM"},
};
static const char* stripName(const char* name) {
    int i;
    for (i = 0; name != NULL && i < (int)(sizeof(kStripAs) / sizeof(kStripAs[0])); i++) {
        if (strcmp(name, kStripAs[i].group) == 0) {
            return kStripAs[i].shown;
        }
    }
    return name;
}
static int searchShown(void);
static const char* shownAs(const Row* r) {
    int i;
    if (r->label == NULL || r->kind == KIND_HEADING || r->kind == KIND_SUBHEAD || r->kind == KIND_CATEGORY ||
        r->kind == KIND_GROUP || r->kind == KIND_PAGEKEY || r->kind == KIND_MODES || r->kind == KIND_SEARCH ||
        searchShown()) {
        return NULL;
    }
    for (i = 0; i < (int)(sizeof(kShownAs) / sizeof(kShownAs[0])); i++) {
        if (strcmp(r->label, kShownAs[i].label) == 0) {
            return kShownAs[i].shown;
        }
    }
    return NULL;
}

/* a panel's row, heading or section named as another place's row that opens the same panel (portSettingsShownAs:
 * Audio's Remake music is Games and mods' Link the remake), search results too: that name; NULL its own. Never a
 * form's row (Link your games' "Remake music" switch keeps its name) */
static const char* linkedAs(const Row* r) {
    if (r->label == NULL || !(r->kind == KIND_PANEL || r->kind == KIND_SECTION || r->kind == KIND_HEADING ||
                              (r->kind == KIND_SUBHEAD && r->form < 0))) {
        return NULL;
    }
    return portSettingsShownAs(r->label);
}

/* a row's name for the game's text: a form's row's own text as it is */
static const char* rowLabelOf(const Row* r) {
    if (r->kind == KIND_REMAKELOOK) { /* (what A does now; the row's own label stays one, for the cursor's place) */
        return portTrGame(portRemakeLookHeld() ? "Show the remake look" : "Show the GameCube look");
    }
    if (r->kind == KIND_GROUP) { /* a Modes hub button: its name on the hub */
        return portTrGame(portModesHubName(r->label));
    }
    if (linkedAs(r) != NULL) {
        return portTrGame(linkedAs(r));
    }
    {
        const char* shown = shownAs(r);
        if (shown != NULL) {
            return portTrGame(shown);
        }
    }
    if (r->kind == KIND_PANEL) { /* layout B: a panel's row: its name (the arrow at its right edge says it opens) */
        return portTrGame(r->label);
    }
    return (r->kind == KIND_FORM || (r->kind == KIND_SUBHEAD && r->form >= 0)) && r->f.label == NULL
               ? r->f.text
               : portTrGame(r->label);
}

/* A row's text, never NULL: what measures or draws it (FontGetMessageWidth, fitText) reads it from its first letter;
 * a row with none (a feature's list gone from under it) is said once and drawn empty */
static const char* rowSaidNull(const char* what, const Row* r) {
    static int sSaid;
    if (!sSaid) {
        sSaid = 1;
        printf("[pause] a row with no %s (kind %d, '%s'): drawn empty\n", what, r->kind,
               r->label != NULL ? r->label : "");
        fflush(stdout);
    }
    return "";
}

/* text's end as a label that opens a page ("Search settings...", a form's "Choose a seed..."): the length without
 * its "..." (ASCII's three dots, the Japanese font's one), or -1 when it has none */
static int opensDots(const char* t) {
    const size_t n = t != NULL ? strlen(t) : 0;
    if (n > 3 && strcmp(t + n - 3, "...") == 0) {
        return (int)n - 3;
    }
    if (n > 2 && (unsigned char)t[n - 2] == 0x81 && (unsigned char)t[n - 1] == 0x63 &&
        strcmp(PORT_GAME_ID, "G8MJ01") == 0) {
        return (int)n - 2;
    }
    return -1;
}

static int panelValued(const Row* r);
static int panelFormValued(const Row* r);
static int splitList(void);

/* a game's link row (Games and mods): "Linked" or "Not linked" as its value, NULL for any other row (the
   link rows said nothing of their state though all three games were linked) */
static const char* linkState(const Row* r) {
    int on;
    if (r->kind != KIND_PANEL || r->label == NULL || panelValued(r)) {
        return NULL;
    }
    if (strcmp(r->label, "Link Paper Mario 64") == 0) {
        on = portPm64Linked();
    } else if (strcmp(r->label, "Link Super Paper Mario") == 0) {
        on = portSpmLinked();
    } else if (strcmp(r->label, "Link Sticker Star") == 0) {
        on = portSsLinked();
    } else if (strcmp(r->label, "Link the remake") == 0) {
        on = portRemakeMusicFolder()[0] != '\0';
    } else {
        return NULL;
    }
    return on ? "Linked" : "Not linked";
}

/* a row that opens a page or a panel (never one that starts something at once: Photo mode, a mode's Start): no
 * "..." after its name, a small arrow at its right edge, where a value would be (rowOpensDisp) */
static int rowOpens(const Row* r) {
    if (r->kind == KIND_BINDINGS || (r->kind == KIND_PANEL && linkedAs(r) != NULL)) {
        return 1; /* (a panel named as another place's row: its arrow, as the links' rows read) */
    }
    if (r->kind == KIND_PANEL && !panelValued(r) && !panelFormValued(r)) {
        return 1; /* (a panel's row with no setting of its own: the arrow says A opens it, its rows on the right page;
                     Mods and the link rows read as dead rows) */
    }
    if (r->kind == KIND_PANEL && !splitList()) {
        /* (a setting with options of its own, on a page that isn't the two-page view: its value, then the arrow.
           Without it the row read as a plain On/Off and its panel was never found: playtest 3 looked for Luigi's
           partners from the start, inside Luigi's partners; Spin Dash look, Difficulty's custom numbers, New Game+
           from file and Challenge seals were as hidden) */
        return 1;
    }
    if (r->kind == KIND_HEADING || r->kind == KIND_SUBHEAD || r->kind == KIND_PHOTO || r->kind == KIND_MAPEDIT ||
        r->kind == KIND_PANEL) { /* (a panel's rows show on the right page: no arrow, the two-page view) */
        return 0;
    }
    return opensDots(rowLabelOf(r)) >= 0;
}

static const char* rowLabel(const Row* r) {
    static char sName[8][192];
    static int sAt;
    const char* t = rowLabelOf(r);
    int cut;
    if (t == NULL) {
        return rowSaidNull("name", r);
    }
    cut = opensDots(t);
    if (cut >= 0 && cut < (int)sizeof(sName[0])) {
        char* out = sName[sAt++ & 7];
        memcpy(out, t, (size_t)cut);
        out[cut] = '\0';
        return out;
    }
    return t;
}

/* choice v's text (its translation), never NULL */
static const char* rowChoice(const Row* r, int v) {
    const char* t = r->c.choices != NULL && v >= 0 && v < r->c.count ? portTrGame(r->c.choices[v]) : NULL;
    return t != NULL ? t : rowSaidNull("value", r);
}

static Row sRows[MAX_ROWS];
static int sCount;
static s32 sRow, sTop;

/* A choice row whose name and value don't fit the line side by side (a long name with a long
 * value: "Battle music: <area>" with a boss theme, "Colour-blind filter" with "Deuteranopia
 * (green-blind)", in most languages): two lines, the name on its own line at full width and the
 * value under it, so neither is narrowed. The value shown decides (value index v; the row's own
 * when v < 0): a short one ("Off") sits on the name's line, at its right, as every other row's.
 * Measured once a language and value. */
static int rowTaggedAt(const Row* r);
static void valueText(const Row* r, char* out, size_t size);
static const char* rowModeStart(const Row* rows, int i);

#define ROW_NAME_GIVE 0.88f /* the smallest share of its size a row's name keeps to stay on one line with its value */
#define FORM_NAME_GIVE 0.775f /* a form row's name on the left page: down to the rows' least letters (0.62 of 0.8) */
/* The two-page view's lists, kept here for the rows' measuring below (their use: splitOpen, splitList, previewBuild) */
#define SIDE_MAX 96
static Row sLeft[SIDE_MAX];  /* a panel open: the page it was opened from, drawn on the left page */
static int sLeftCount, sLeftRow, sLeftTop;
static Row sPrev[SIDE_MAX];  /* a page of panels, none open: the chosen one's rows, shown on the right page */
static int sPrevCount;

/* One page of the book (sBookSide), the rule: a row is one line, its name and its value side by
 * side, the letters of every row of the page narrowed alike (never under PAGE_NARROW_LEAST of their width: modest,
 * not squashed) so the widest row fits; only a row that could not fit even so has its value under its name.
 * Measured once a frame and list: the page's narrowing and each row's "value under". (0.75, not 0.8: an
 * Experimental row's "E" and its gap left "Daily shop specials E" just short of it, its "Off" alone on a line under
 * it on the Daily page's left page) */
#define PAGE_NARROW_LEAST 0.75f
static struct PageFit {
    u32 at;
    int count, side, lang;
    f32 large, k;
    unsigned char under[MAX_ROWS];
} sPageFit[3];

static const struct PageFit* pageFit(const Row* r, int* index) {
    const Row* base;
    struct PageFit* m;
    int count, i;
    if (r >= sRows && r < sRows + MAX_ROWS) {
        base = sRows;
        count = sCount;
        m = &sPageFit[0];
    } else if (r >= sPrev && r < sPrev + SIDE_MAX) {
        base = sPrev;
        count = sPrevCount;
        m = &sPageFit[1];
    } else if (r >= sLeft && r < sLeft + SIDE_MAX) {
        base = sLeft;
        count = sLeftCount;
        m = &sPageFit[2];
    } else {
        return NULL;
    }
    *index = (int)(r - base);
    if (m->at == VIGetRetraceCount() && m->count == count && m->side == sBookSide && m->lang == portTrLanguage() &&
        m->large == LARGE) {
        return m;
    }
    m->at = VIGetRetraceCount();
    m->count = count;
    m->side = sBookSide;
    m->lang = portTrLanguage();
    m->large = LARGE;
    m->k = 1.0f;
    for (i = 0; i < count && i < MAX_ROWS; i++) {
        char t[160];
        f32 need, fit;
        m->under[i] = 0;
        if (base[i].kind == KIND_HEADING || base[i].kind == KIND_SUBHEAD) {
            continue;
        }
        valueText(&base[i], t, sizeof(t));
        if (t[0] == '\0') {
            continue;
        }
        need = ((f32)FontGetMessageWidth(rowLabel(&base[i])) + (f32)FontGetMessageWidth(t)) * 0.8f * LARGE;
        {
            /* (an "E" after the name takes its room and its gap from the line: Paper Tower seed's number sat on its
               "E" on the half page) */
            const f32 tagW = rowTaggedAt(&base[i])
                                 ? PORT_UI_TAG_GAP + portUiTagWidth(0.8f * LARGE) + PORT_UI_TAG_ROOM
                                 : 0.0f;
            fit = need > 0.0f ? (VALUE_X - ROW_X - VALUE_GAP - tagW) / need : 1.0f;
        }
        if (fit < PAGE_NARROW_LEAST) {
            /* (past the page's least narrowing: the value goes under its name, the name whole on its own line.
               A name is never made smaller than its page's other names for its value: "Remake rooms E" beside
               "Auto (On)" shrank to two-thirds of "Remake menus" over it, RC 0.7.0 grad_remake_maps_key labs_on.
               The other rows keep their one line and their size) */
            m->under[i] = 1;
        } else if (fit < m->k) {
            m->k = fit;
        }
    }
    return m;
}

/* row r's value goes under its name on this page (it can't fit beside it even narrowed) */
static int pageStacked(const Row* r) {
    int i = 0;
    const struct PageFit* m = pageFit(r, &i);
    return m != NULL && i >= 0 && i < MAX_ROWS && m->under[i];
}

/* this page's letters' width, of 1 (all its rows alike) */
static f32 pageNarrow(const Row* r) {
    int i = 0;
    const struct PageFit* m = pageFit(r, &i);
    return m != NULL ? m->k : 1.0f;
}

/* A form's dimmed note (a row with no value that only says something: "Turn on Jukebox above: tracks are listed
 * once heard on this file.") at the rows' size, in up to NOTE_LINES lines broken at its spaces, not squeezed onto
 * one line in letters too small to read (the polish pass, 11-23): as wide as one page of the two-page view, or the
 * whole book's left page (never over its spine). Returns its lines (1: it fits one, or it can't be broken so). */
#define NOTE_LINES 5
static int isNote(const Row* r) {
    return r->kind == KIND_FORM && (r->f.flags & PORT_PAUSE_ROW_DIM) != 0 && r->f.id < 0;
}
static int noteWrap(const Row* r, char lines[NOTE_LINES][192]) {
    const f32 s = 0.8f * LARGE, room = sBookSide != 0 ? VALUE_X - ROW_X : ROW_HALF;
    const char* t;
    const char* p;
    int n = 0;
    if (!isNote(r)) {
        return 1;
    }
    t = rowLabel(r);
    if (t == NULL || (f32)FontGetMessageWidth(t) * s <= room || strchr(t, ' ') == NULL) {
        return 1;
    }
    lines[0][0] = '\0';
    for (p = t; *p != '\0';) {
        char word[192], tryLine[192];
        size_t k = 0;
        while (p[k] != '\0' && p[k] != ' ') {
            k++;
        }
        if (k >= sizeof(word)) {
            return 1;
        }
        memcpy(word, p, k);
        word[k] = '\0';
        p += k;
        while (*p == ' ') {
            p++;
        }
        snprintf(tryLine, sizeof(tryLine), "%s%s%s", lines[n], lines[n][0] != '\0' ? " " : "", word);
        if (lines[n][0] != '\0' && (f32)FontGetMessageWidth(tryLine) * s > room) {
            if (++n >= NOTE_LINES) {
                return 1; /* (too long even in NOTE_LINES lines: as before) */
            }
            snprintf(lines[n], sizeof(lines[n]), "%s", word);
        } else {
            snprintf(lines[n], sizeof(lines[n]), "%s", tryLine);
        }
    }
    return n + 1;
}

static int rowSlotsFor(const Row* r, int v) {
    static struct {
        const char* label;
        const char* const* choices;
        int lang, v, slots, tagged;
        f32 large; /* (Large text's scale it was measured at) */
    } cache[128];
    static int next;
    const int lang = portTrLanguage();
    f32 lw, vw;
    int i, tagged;
    if (sBookSide != 0) {
        /* one page of the book: a name and its value on one line when every row of the page fits so, else
           every value under its name (never some rows one way and some the other) */
        char t[160];
        if (r->kind == KIND_HEADING || r->kind == KIND_SUBHEAD || sNamesOnly) {
            return 1;
        }
        valueText(r, t, sizeof(t));
        if (t[0] == '\0') {
            char lines[NOTE_LINES][192];
            const int n = noteWrap(r, lines);
            return n > 1 ? n : 1;
        }
        return pageStacked(r) ? 2 : 1;
    }
    if (isNote(r)) {
        char t[160], lines[NOTE_LINES][192];
        valueText(r, t, sizeof(t));
        if (t[0] == '\0') {
            const int n = noteWrap(r, lines);
            return n > 1 ? n : 1;
        }
    }
    if (r->kind == KIND_FORM || r->kind == KIND_SECTION || r->kind == KIND_PANEL ||
        ((r->kind == 0 || r->kind == 1) && (r->c.choices == NULL || r->c.count <= 0))) {
        /* (and a switch with no choices of its own (On/Off), or a panel's row showing its setting's value: the same,
           never over the spine (the polish pass, 11-23: French "Affichage des performances" ran across it beside
           "Non")) */
        /* (a form's row or a page's "On the full page": the same two lines for a name wider than the left page
           over a value that fits the right one, as a choice's below; J1 #6: es/it "En la página completa" rows) */
        /* (a name that fits the left page in smaller letters, down to the rows' least (FORM_NAME_GIVE), stays on
           one line beside its value: J1, this_week de/es/fr/it "Rätsel / des Tages spielen", "Jugar / el puzle del
           día" split from their values and pushed the page's last rows off it) */
        char t[160];
        const f32 half = ROW_HALF;
        const f32 tagW = rowTaggedAt(r) ? PORT_UI_TAG_GAP + portUiTagWidth(0.8f * LARGE) : 0.0f;
        valueText(r, t, sizeof(t));
        if (r->kind == KIND_FORM && (r->f.flags & PORT_PAUSE_ROW_WRAP) && t[0] != '\0' && sBookSide != 0) {
            /* (a name the form doesn't choose, a mod's setting: two lines at full size when it and its value don't
               share one, never smaller letters; the draw's wrapName) */
            return ((f32)FontGetMessageWidth(rowLabel(r)) + (f32)FontGetMessageWidth(t)) * 0.8f * LARGE + VALUE_GAP >
                           VALUE_X - ROW_X
                       ? 2
                       : 1;
        }
        return t[0] != '\0' && (f32)FontGetMessageWidth(t) * 0.8f * LARGE <= half &&
                       (f32)FontGetMessageWidth(rowLabel(r)) * 0.8f * LARGE * FORM_NAME_GIVE + tagW > half &&
                       strchr(rowLabel(r), ' ') != NULL
                   ? 2
                   : 1;
    }
    if ((r->kind != 0 && r->kind != 1) || r->c.choices == NULL || r->c.count <= 0) {
        return 1;
    }
    tagged = rowTaggedAt(r);
    if (v < 0) {
        v = r->c.value != NULL ? *r->c.value : 0;
    }
    if (v < 0 || v >= r->c.count) {
        return 1; /* (valueText's "?") */
    }
    for (i = 0; i < (int)(sizeof(cache) / sizeof(cache[0])); i++) {
        if (cache[i].label == r->label && cache[i].choices == r->c.choices && cache[i].lang == lang &&
            cache[i].v == v && cache[i].large == LARGE && cache[i].tagged == tagged) {
            return cache[i].slots;
        }
    }
    /* (a name may give up to an eighth of its size to keep a short value on its line: r62's "Paper Mario 64
       bosses" put "Off" / "Aus" / "Non" alone on a second line; the draw's one-line branch does the same) */
    lw = (f32)FontGetMessageWidth(rowLabel(r)) * 0.8f * LARGE * ROW_NAME_GIVE;
    if (tagged) {
        /* (an Experimental row: its "E" after the name, then the gap a name keeps from its value (the "E" had
           nearly touched "Aus" at 175% in German); the name is never made smaller for it, so a row they don't fit beside the value goes on two lines) */
        lw += PORT_UI_TAG_GAP + portUiTagWidth(0.8f * LARGE); /* (then the name's own gap, VALUE_GAP) */
    }
    vw = (f32)FontGetMessageWidth(rowChoice(r, v)) * 0.8f * LARGE;
    i = next++ % (int)(sizeof(cache) / sizeof(cache[0]));
    cache[i].label = r->label;
    cache[i].choices = r->c.choices;
    cache[i].lang = lang;
    cache[i].v = v;
    cache[i].large = LARGE;
    cache[i].tagged = tagged;
    cache[i].slots = lw + vw > VALUE_X - ROW_X - VALUE_GAP ? 2 : 1;
    if (cache[i].slots == 1 && vw <= ROW_HALF &&
        (f32)FontGetMessageWidth(rowLabel(r)) * 0.8f * LARGE * FORM_NAME_GIVE +
                (tagged ? PORT_UI_TAG_GAP + portUiTagWidth(0.8f * LARGE) : 0.0f) >
            ROW_HALF &&
        strchr(rowLabel(r), ' ')) {
        /* (one that fits the left page in smaller letters, down to the rows' least, stays on one line: J1 es/fr
           "Dificultad / del roguelike" over "Normal", lab_rogue_look) */
        /* (a name wider than the left page over a short value: two lines, the name in two on the left page and
           the value on the right one's second line (the draw's nameOnLeftPage), never across the spine (J1 #6:
           "Show my room on this network", "Untätige Spieler ins Publikum" ran over the fold)) */
        cache[i].slots = 2;
    }
    return cache[i].slots;
}

static int rowSlots(const Row* r) {
    return rowSlotsFor(r, -1);
}

/* the lines rows a..b-1 take (a <= b) */
static int slotsBetween(const Row* rows, int a, int b) {
    int n = 0;
    for (; a < b; a++) {
        n += rowSlots(&rows[a]);
    }
    return n;
}

/* row i wholly in the view of VISIBLE lines from row top */
static int inView(const Row* rows, int top, int i) {
    return i >= top && slotsBetween(rows, top, i) + rowSlots(&rows[i]) <= VISIBLE;
}
static char sHelp[1024];
static char sPageHelp[512]; /* a form's page's help (portPausePageMain) */
static int sConfirm; /* the Restart now row's first A was pressed (2: a form's start asked to leave a mode first) */
static int sConfirmTap; /* that first A was a tap (1) or the mouse's click (2): said as such */
static int sTapMoved;   /* this frame's tap moved the cursor to the row it acts on (pointer) */
#define MAX_CATS 48
static const char* sCats[MAX_CATS]; /* the categories: the settings page's tabs, in its order */
static int sCatParent[MAX_CATS];    /* a page's category (Enhancements for Field), or -1 */
static int sCatCount;
static int sCat = -1;                          /* the category's page shown, or -1: the list */
/* the search's results (Settings Plan 2, G1; port/include/port/settings_search.h): a category of its own, last,
 * never a front page button ("Search settings..." is) */
#define SEARCH_TAB "Search settings"
static char sQuery[48]; /* the words searched for (typed on the game's keyboard, or a keyboard's keys) */
static int sSearchCat = -1;
static int searchShown(void) { /* (shownAs: the search's results page is up) */
    return sCat >= 0 && sCat == sSearchCat;
}
static int sSearchGo;  /* Done on the search's keyboard: its results' page next frame */
/* the results page shows the moment's rows, not the words' (port/include/port/settings_moment.h): the home's
 * moment key (a KIND_SEARCH row, cat 1) sets it, the search's Done clears it */
static int sMoment;
static int sSearchCalm; /* frames the results take no A (the A that chose Done still held) */
static s32 sPageRow[MAX_CATS + 1], sPageTop[MAX_CATS + 1]; /* each page's cursor and view (the list's at 0) */
/* the front page's buttons as last built (drawn while they slide away), and
 * the slide: 0 the front page, 1 a category's (its book up, the buttons down
 * behind the help box, as the Journal's entries go to their pages) */
static Row sFront[MAX_CATS + 8];
static int sFrontCount;
static s32 sFrontRow;
static f32 sSlide, sSlideTo;
static Row sOut[MAX_ROWS]; /* the page leaving: its rows, kept while the book slides away */
static int sOutCount;
static s32 sOutRow, sOutTop;
/* The Modes page (port/include/port/modes_hub.h): a hub of picture buttons as the front page's, one
 * a group of the Modes tab, each opening its group's rows on the book. The hub's buttons come in
 * from the right as the front page's go out to the left (sSide: 0 the front page's, 1 the hub's). */
#define MAX_HUB 16
static int sGroup = -1;           /* on the Modes page: the button's page shown, or -1: the hub */
static const char* sHub[MAX_HUB]; /* the hub's buttons (each its group's English name), in the page's order */
static int sHubCount;
static s32 sGroupRow[MAX_HUB], sGroupTop[MAX_HUB]; /* each button's page's cursor and view */
static Row sHubFront[MAX_HUB];    /* the hub's buttons as last built (drawn while they slide) */
static int sHubFrontCount;
static s32 sHubFrontRow;
static f32 sSide, sSideTo;
#define HUB_SLIDE_X 640.0f

/* A tab's pages (layout B; from 0.6.0 one map for the launcher, the full page and the
 * Start menu, the 0.6.0 settings plan 2.2): a strip of tabs on the book's top edge in its heading's place,
 * one for each GROUP of the tab in port/settings/settings_layout.cpp, in its order, each one page of that group's
 * rows (its heading left out: the strip names it). ZL and ZR (the game's L and R) turn them from any row; the
 * keyboard's Page Up and Page Down or Shift with Left and Right (port/settings/features/pause_subtabs.cpp); a click
 * or tap on a tab, the wheel over the strip, a finger's sideways swipe on the rows; and up from the first row puts
 * the cursor on the strip, where left and right turn them. A tab with one group (or none) has a strip of one tab,
 * its own name. A row with rows of its own (a mode's form and options, a feature's list) is one row opening its
 * panel (KIND_PANEL). settings_subtabs (pause_subtabs.cpp, on, no row) is its kill-switch: off, the pages are one
 * list each again. */
#define MAX_SUBS 12
typedef struct SubTab {
    const char* name;  /* (English: portTrGame) the group's name, or the tab's on a strip of one */
    const char* group; /* the layout's group it holds (NULL on a strip of one: every row) */
} SubTab;
typedef struct SubTabs {
    const char* tab;
    int count;
    SubTab subs[MAX_SUBS];
} SubTabs;
static int sSub[MAX_CATS];                              /* each category's sub-tab shown (its table's index) */
static s32 sSubRow[MAX_CATS][MAX_SUBS], sSubTop[MAX_CATS][MAX_SUBS]; /* each sub-tab's cursor and view */
static int sSubShown[MAX_SUBS];                         /* the page's sub-tabs with rows now, in order */
static int sSubShownCount;                              /* (0: the page has none, or the prototype is off) */
static const SubTabs* sSubTabs;                         /* the page's table, while sSubShownCount */
static int sStrip;      /* the cursor on the strip (its sub-tab's tab), not on a row */
static int sStripActed; /* this frame's click or tap turned the page (pointer): nothing else of it */
static int sSwipeOn;    /* a finger or the mouse went down on the rows: its drag may be a sideways swipe */
static f32 sSwipeX, sSwipeY;
static u32 sStripAt;    /* the retrace the strip last took input (portPauseSubtabsUp) */
static int subGo(int to, const char* how);
static int subStep(int dir, const char* how);
/* each row's layout group (buildRows: the page row it came from), for the sub-tabs' check (TTYD_SUBTABS_DUMP) */
static const char* sRowGroup[MAX_ROWS];
static void rowGroupFill(int from, const char* group) {
    int i;
    for (i = from < 0 ? 0 : from; i < sCount && i < MAX_ROWS; i++) {
        sRowGroup[i] = group;
    }
}

static int subTabsOn(void) {
    static int* sOn;
    if (sOn == NULL) {
        sOn = portSettingsFind("settings_subtabs"); /* (declared by pause_subtabs.cpp) */
    }
    return sOn != NULL && *sOn != 0;
}

/* the sub-tab a page row goes on: its group's, else the last (a row added later shows somewhere, never lost) */
static int subOf(const SubTabs* s, const PortSettingsPageRow* p) {
    const char* group = p->group;
    int i;
    if (group == NULL) {
        return 0; /* (a page's rows before its first group: its first sub-tab) */
    }
    for (i = 0; i < s->count; i++) {
        if (s->subs[i].group != NULL && strcmp(s->subs[i].group, group) == 0) {
            return i;
        }
    }
    return s->count - 1;
}

/* The Start menu's Modes tab (port/include/port/menu3.h; src/window/win_root.c turns it on while that tab is the
 * one chosen): this file's page machinery showing the layout's "Modes" tab alone, its strip Party, Battles, Runs,
 * Story, Daily, Shown; no Settings home, and B on the page goes back to the tab row */
static int sAsModes;

/* the category is the Modes page, with its hub */
static int subTabsOn(void);
static int isModes(int cat) {
    /* (layout B: the Modes page is a page of sub-tabs like the others in a game; the title menu's Modes, over the
       title or its temporary file, keeps its hub) */
    return cat >= 0 && cat < sCatCount && strcmp(sCats[cat], "Modes") == 0 &&
           !(subTabsOn() && portTitleScope() != PORT_TITLE_TEMP_FILE && !titleNoFile());
}

/* the category has pages (Enhancements): its own buttons, a page each */
static int hasPages(int cat) {
    int i;
    for (i = 0; cat >= 0 && i < sCatCount; i++) {
        if (sCatParent[i] == cat) {
            return 1;
        }
    }
    return 0;
}

/* the category is a page of another's (Field, of Enhancements): its index, or -1 */
static int parentCat(int cat) {
    return cat >= 0 && cat < sCatCount ? sCatParent[cat] : -1;
}

/* the hub shown (rather than a button's page): the Modes page's, or a category's with pages */
static int hubShown(void) {
    return (isModes(sCat) && sGroup < 0) || hasPages(sCat);
}

/* the hub's name over its buttons (hubTitleDisp): the Modes page's or the category's */
static const char* sHubTitle = "Modes";

/* buttons shown: the front page's or the hub's */
static int buttonsShown(void) {
    return sCat < 0 || hubShown();
}

/* a page of sub-tabs shown, its strip on the book (layout B) */
static int stripShown(void) {
    return sCat >= 0 && !hubShown() && sSubShownCount > 0 && sSubTabs != NULL && sPanel == NULL;
}

static int splitOpen(void);
/* the title menu's Modes hub, a button's page in the two-page view: no strip of sub-tabs there, so the button's
 * name and picture head the left page (pageDisp) and its rows start under them, as a whole-book page's do. They
 * started at the strip's height, and the first mode's row ("Boss rush") was drawn over the "Battles" heading */
static int leftPageHeaded(void) {
    return sBookSide == 1 && sSubTabs == NULL && isModes(sCat) && sGroup >= 0;
}

static f32 rowTop(void) {
    return (leftPageHeaded()                                    ? ROW_TOP_PLAIN
            : stripShown() || splitOpen() || sBookSide != 0 ? ROW_TOP_STRIP
                                                              : ROW_TOP_PLAIN) -
           (f32)sRowDrop * ROW_STEP;
}

/* the strip's tabs: each one's middle and width (the game's 2D units, from the page's middle), as wide as its name
 * wants, all of them across the book; their top and bottom */
#define STRIP_H 30.0f
#define STRIP_MID (BOOK_TOP + 6.0f) /* (its tabs on the book's top edge: the book over their lower part) */
#define STRIP_PAD 14.0f
#define STRIP_LETTERS 0.72f
#define STRIP_HAND 0.6f /* (the strip's hand: small, under its sub-tab, pointing up) */
static void stripLayout(f32* mid, f32* width, f32* sx) {
    const f32 room = BOOK_W - 36.0f, gap = 4.0f;
    f32 want[MAX_SUBS], sum = 0.0f, k = 1.0f, at;
    int i;
    for (i = 0; i < sSubShownCount; i++) {
        want[i] = (f32)FontGetMessageWidth(portTrGame(stripName(sSubTabs->subs[sSubShown[i]].name))) * STRIP_LETTERS;
        sum += want[i];
    }
    if (sum + (STRIP_PAD + gap) * sSubShownCount > room) {
        /* (narrower letters for all, to half: a long name never squeezes its neighbours alone) */
        k = (room - (STRIP_PAD + gap) * sSubShownCount) / sum;
        k = k < 0.4f ? 0.4f : k; /* (never past the book: narrower letters first; the short names, stripName, keep it near 1) */
    }
    *sx = STRIP_LETTERS * k;
    for (i = 0, sum = 0.0f; i < sSubShownCount; i++) {
        width[i] = want[i] * k + STRIP_PAD;
        sum += width[i] + (i > 0 ? gap : 0.0f);
    }
    at = -sum / 2.0f; /* (the strip centred on the book) */
    if (at < BOOK_X + 18.0f) {
        at = BOOK_X + 18.0f; /* (too wide even so: from the left, the last ones narrower, fitText) */
    }
    for (i = 0; i < sSubShownCount; i++) {
        mid[i] = at + width[i] / 2.0f;
        at += width[i] + gap;
    }
}

/* the strip's tab at (gx, gy) (portMenuPoint's units), or -1 */
static int stripAt(f32 gx, f32 gy) {
    f32 mid[MAX_SUBS], width[MAX_SUBS], sx;
    int i;
    /* (its place with the menu's tabs down for the touch controls, and without: a finger's touch shows the controls,
       and the strip goes down under it as it lands) */
    if (!stripShown() || gy > BOOK_TOP + 6.0f + STRIP_H / 2.0f || gy < STRIP_MID - STRIP_H / 2.0f - 2.0f) {
        return -1;
    }
    stripLayout(mid, width, &sx);
    for (i = 0; i < sSubShownCount; i++) {
        if (gx >= mid[i] - width[i] / 2.0f - 2.0f && gx <= mid[i] + width[i] / 2.0f + 2.0f) {
            return i;
        }
    }
    return -1;
}

/* the page's sub-tab shown, as its place on the strip */
static int stripCur(void) {
    int i;
    for (i = 0; sSubTabs != NULL && i < sSubShownCount; i++) {
        if (sSubShown[i] == sSub[sCat]) {
            return i;
        }
    }
    return 0;
}

/* the strip up and taking input just now (pause_subtabs.cpp: the keyboard's Page Up and Page Down are its then) */
int portPauseSubtabsUp(void) {
    return VIGetRetraceCount() - sStripAt < 3u;
}

static const char* const kRates[] = {"60", "90", "120", "144", "165", "240", "display"};
static const char* const kRateNames[] = {"60 Hz", "90 Hz", "120 Hz", "144 Hz", "165 Hz", "240 Hz", "The display's rate"};
#define RATE_COUNT ((int)(sizeof(kRates) / sizeof(kRates[0])))

/* (eight tabs: a little smaller and spread wider, a gap between them for the tab hand; at 0.7 and 70 apart
   they touched and the hand sat on the neighbour's word) */
float portPauseTabX(int n, int i) {
    return n >= 8 ? i * 74.0f - 259.0f : n >= 7 ? i * 78.0f - 234.0f : n >= 6 ? i * 90.0f - 225.0f : i * 105.0f - 205.0f;
}

float portPauseTabScale(int n) {
    return n >= 8 ? 0.64f : n >= 7 ? 0.76f : n >= 6 ? 0.86f : 1.0f;
}

/* Quit's small X at the row's end (PORT_PAUSE_QUIT_TAB): the other m tabs as a row of m, a little narrower for
   eight (70 apart, 0.62), moved left until their right edge leaves room for it; the X after them, half their
   size. The whole row stays within the picture's 608 (eight tabs and the X: -298 to 297) */
#define QUIT_ROW_RIGHT 256.0f
/* (the X: four fifths of the others' size: at half it was missed; the eight others 67 apart for it) */
#define QUIT_TAB_K 0.8f
static int rowHasQuit(WindowWork* w) {
    return w->tabNum > 1 && w->tabNum <= 9 && w->tab[w->tabNum - 1].id == PORT_PAUSE_QUIT_TAB;
}

static float quitRowScale(int m) {
    return m >= 8 ? 0.62f : portPauseTabScale(m);
}

static float quitRowX(int m, int i) {
    return m >= 8 ? i * 67.0f - 265.0f : portPauseTabX(m, i);
}

float portPauseRowTabScale(WindowWork* w, int i) {
    if (!rowHasQuit(w)) {
        return portPauseTabScale(w->tabNum);
    }
    return i == w->tabNum - 1 ? quitRowScale(w->tabNum - 1) * QUIT_TAB_K : quitRowScale(w->tabNum - 1);
}

static float rowTabXBase(WindowWork* w, int i) {
    int m;
    float s, right, shift;
    if (!rowHasQuit(w)) {
        return portPauseTabX(w->tabNum, i);
    }
    m = w->tabNum - 1;
    s = quitRowScale(m);
    right = quitRowX(m, m - 1) + 54.0f * s;
    shift = right > QUIT_ROW_RIGHT ? right - QUIT_ROW_RIGHT : 0.0f;
    if (i < m) {
        return quitRowX(m, i) - shift;
    }
    return right - shift + 4.0f + 54.0f * s * QUIT_TAB_K; /* (the X's half width: 108 x its half scale, halved) */
}

/* a row of eight or more on a narrow picture (a phone's 4:3, 640 across): the whole row a little right, so the hand
   left of the first tab (win_root.c's winRootHandGap: 47 of the tab's scale, the small hand 0.6 of 30 across) is on
   the picture, not cut by its edge; as far as the last tab's painted edge allows. A wide picture: no change */
static float rowTabNudge(WindowWork* w) {
    const float hw = portUiHalfWidth();
    float hand, last, need, room;
    if (w->tabNum < 8) {
        return 0.0f;
    }
    hand = rowTabXBase(w, 0) - (47.0f * portPauseRowTabScale(w, 0) - 3.0f + 9.0f) - 9.0f - 2.0f;
    need = -hw - hand;
    if (need <= 0.0f) {
        return 0.0f;
    }
    last = rowTabXBase(w, w->tabNum - 1) + 47.0f * portPauseRowTabScale(w, w->tabNum - 1);
    room = hw - 2.0f - last;
    return room <= 0.0f ? 0.0f : need < room ? need : room;
}

float portPauseRowTabX(WindowWork* w, int i) {
    return rowTabXBase(w, i) + rowTabNudge(w);
}

static float sHandScale = 1.0f;

void portPauseHandScale(float scale) {
    sHandScale = scale;
}

float portPauseHandScaleTake(void) {
    const float s = sHandScale;
    sHandScale = 1.0f;
    return s;
}

static float sHandTurn;

void portPauseHandTurn(float degrees) {
    sHandTurn = degrees;
}

float portPauseHandTurnTake(void) {
    const float t = sHandTurn;
    sHandTurn = 0.0f;
    return t;
}

static int rateIndex(void) {
    int i;
    for (i = 0; i < RATE_COUNT; i++) {
        if (strcmp(portSettings()->framerate, kRates[i]) == 0) {
            return i;
        }
    }
    return 0;
}

/* The layout's tabs the Settings home has no button for (every other tab is a Settings category, Tools too): Modes
 * is the Start menu's own tab (and the home's foot key), the Journal's lists are read in the Journal and the
 * Wardrobe's colours picked in the Wardrobe. Their pages stay pages here (a search's Go there, a test's path, a
 * host's row in the world open them). */
static int homeHides(const char* tab) {
    return strcmp(tab, "Modes") == 0 || strcmp(tab, "Journal") == 0 || strcmp(tab, "Wardrobe") == 0;
}

/* the home's right column, "This device" (every other tab listed: the left one, "The game"), as the layout has it
 * (portSettingsTabKind), so a tab moved in the layout lands in the same column here */
static int homeDevice(const char* tab) {
    return tab != NULL && portSettingsTabKind(tab) == 2;
}

/* the category named tab (English), a tab of its own; -1 none */
static int catNamed(const char* tab) {
    int i;
    for (i = 0; tab != NULL && i < sCatCount; i++) {
        if (i != sSearchCat && strcmp(sCats[i], tab) == 0) {
            return i;
        }
    }
    return -1;
}

/* the category a path's or a caller's tab name means: the tab itself, else the old name's new tab (a tab or page
 * name from before 0.6.0's 13 tabs, "Gameplay", "Field", "Practice": port/include/port/settings.h
 * portSettingsTabAlias); -1 none */
static int catMeant(const char* tab) {
    int c = catNamed(tab);
    if (c < 0 && tab != NULL) {
        c = catNamed(portSettingsTabAlias(tab));
    }
    return c;
}

/* a form's rows on the page shown, under its section's name when it has more than one (or only a
 * note) and no heading of its own first */
#define OWN_ROW_ID (-0x0E1E) /* the one row of a device's own form online and in replays */
static const char kOwnNote[] = "This one is this device's own (its files, controllers or screen): it waits until the "
                               "online game or the replay is over.";

static int formOwnHeld(int f) {
    return (sForms[f]->flags & PORT_PAUSE_FORM_OWN) && portReplayActive();
}

static int sActing = -1; /* the form whose act runs (formAct): the second screen's tap names it */

static const char* formAct(int f, int id, int dir) {
    if (id == OWN_ROW_ID) {
        return dir == 0 ? kOwnNote : NULL;
    }
    {
        const char* said;
        sActing = f;
        said = sForms[f]->act(id, dir);
        sActing = -1;
        if (dir == 0 && said != NULL) { /* (A on a row: its answer, shown in the help box, in the log too) */
            printf("[pause] %s: %s\n", sForms[f]->section != NULL ? sForms[f]->section : sForms[f]->tab, said);
            fflush(stdout);
        }
        return said;
    }
}

void portCoopNotice(const char* english); /* second_player_pc.c: a notice over the picture (keeps the pointer) */

static const char kSent[] ="Sent to the game: it happens there as soon as Mario is free.";

const char* portPauseSecondScreenAct(int id, int dir) {
    if (!gPortCompanionMenu || sActing < 0 || id < 0 || id > 0xFFFF || dir < -1 || dir > 1) {
        return NULL;
    }
    /* form (7 bits) << 18 | dir + 1 << 16 | id */
    portCompanionTapValue(PORT_COMPANION_TAP_FORM, ((unsigned)sActing << 18) | ((unsigned)(dir + 1) << 16) | (unsigned)id);
    return kSent;
}

void portPauseFormTapped(unsigned value) {
    const int f = (int)(value >> 18), dir = (int)((value >> 16) & 3) - 1, id = (int)(value & 0xFFFF);
    const char* said;
    if (f >= sFormCount || dir > 1) {
        return;
    }
    if (formOwnHeld(f)) {
        said = kOwnNote;
    } else {
        said = formAct(f, id, dir);
    }
    printf("[companion] form %s, row %d (%d): %s\n", sForms[f]->section != NULL ? sForms[f]->section : sForms[f]->tab,
           id, dir, said != NULL ? said : "done");
    fflush(stdout);
    /* its answer over the picture, as the help box would say it; a start's "once the menu is closed" is
       nothing to say here (the menu is closed: it starts) */
    if (said != NULL && dir == 0 && strstr(said, "once the menu is closed") == NULL) {
        portCoopNotice(said);
    }
}

/* A form row's text cut short in its buffer (the game's text, a name, can carry tags) may end inside a
 * tag: the font's measuring and drawing read past a '<' with no '>' (a crash), so the open tag goes. */
static void cutOpenTag(char* text) {
    char* open = strrchr(text, '<');
    if (open != NULL && strchr(open, '>') == NULL) {
        *open = '\0';
    }
}

/* A form row's text or value that filled its buffer was cut there, mid-word or mid-number ("..., 18, 19, 2"):
 * it ends in "..." instead, after its last whole letter (a Shift-JIS letter's two bytes kept together; on the
 * Latin-1 releases an accented letter can pass for a first byte, which only ends it a letter sooner). */
static void cutShort(char* text, size_t size) {
    size_t i = 0, keep = 0;
    if (strlen(text) + 1 < size) {
        cutOpenTag(text);
        return;
    }
    cutOpenTag(text);
    while (text[i] != '\0') {
        const unsigned char c = (unsigned char)text[i];
        const size_t n = ((c >= 0x81 && c <= 0x9F) || (c >= 0xE0 && c <= 0xFC)) && text[i + 1] != '\0' ? 2 : 1;
        if (i + n + 3 >= size) {
            break;
        }
        i += n;
        keep = i;
    }
    while (keep > 0 && (text[keep - 1] == ' ' || text[keep - 1] == ',')) {
        keep--; /* ("19..." rather than "19, ...") */
    }
    snprintf(text + keep, size - keep, "...");
}

/* a form's section is a feature still tagged Experimental (port/include/port/labs.h) */
static int formExperimental(int f) {
    PortSettingsPlaceInfo p;
    portSettingsPlace(sForms[f]->tab, sForms[f]->section, &p);
    return sForms[f]->section != NULL && p.experimental;
}

/* tag: the form's own heading (or, with none, its first row) carries the Experimental tag when its feature is
   tagged (0: its control's row above already does) */
static void addForm(int f, int tag) {
    static PortPauseRow got[48];
    const int from = sCount;
    const char* above = sCount > 0 ? sRows[sCount - 1].label : NULL;
    int m, k, named;
    if (formOwnHeld(f)) {
        memset(&got[0], 0, sizeof(got[0]));
        got[0].label = "Not during online play or a replay";
        got[0].note = kOwnNote;
        got[0].id = OWN_ROW_ID;
        got[0].flags = PORT_PAUSE_ROW_DIM;
        m = 1;
    } else {
        m = sForms[f]->rows(got, 48);
    }
    /* the row right above already says the form's name (its switch, or its control): no heading under it of the
       same name (Party games had "Glitz Pit Showdown" twice); the Experimental tag goes on that row */
    named = above != NULL && sForms[f]->section != NULL && strcmp(above, sForms[f]->section) == 0;
    if (named && m > 0 && (got[0].flags & PORT_PAUSE_ROW_HEADING) && got[0].label != NULL &&
        strcmp(got[0].label, above) == 0) {
        memmove(&got[0], &got[1], (size_t)(m - 1) * sizeof(got[0]));
        m--;
    }
    if (named && tag && m > 0 && formExperimental(f)) {
        sRows[sCount - 1].c.experimental = 1;
        tag = 0;
    }
    if (!named && (m > 1 || (m == 1 && (got[0].flags & PORT_PAUSE_ROW_DIM))) &&
        !(got[0].flags & PORT_PAUSE_ROW_HEADING) && sForms[f]->section != NULL && sCount < MAX_ROWS - 3) {
        Row* r = &sRows[sCount++];
        memset(r, 0, sizeof(*r));
        r->kind = KIND_SUBHEAD;
        r->label = sForms[f]->section;
        r->form = -1;
    }
    for (k = 0; k < m && sCount < MAX_ROWS - 3; k++) {
        Row* r = &sRows[sCount++];
        memset(r, 0, sizeof(*r));
        r->kind = (got[k].flags & PORT_PAUSE_ROW_HEADING) ? KIND_SUBHEAD : KIND_FORM;
        r->label = got[k].label != NULL ? got[k].label : "";
        r->c.note = got[k].note;
        r->form = f;
        r->f = got[k];
        r->c.experimental = (got[k].flags & PORT_PAUSE_ROW_EXPERIMENTAL) != 0;
        cutShort(r->f.text, sizeof(r->f.text));
        cutShort(r->f.value, sizeof(r->f.value));
    }
    if (tag && sCount > from && formExperimental(f)) {
        sRows[from].c.experimental = 1;
    }
}

static int pageRowHidden(const PortSettingsPageRow* p);

/* layout B: the labels of the page's own rows, as its layout lists them (buildRows), and whether one is there */
static const char* sOrig[MAX_ROWS];
static int sOrigCount;
static int origHas(const char* label) {
    int i;
    for (i = 0; i < sOrigCount; i++) {
        if (sOrig[i] != NULL && strcmp(sOrig[i], label) == 0) {
            return 1;
        }
    }
    return 0;
}

/* layout B: a group whose rows are one row of the page opening their panel (Audio's ten battle musics) */
static int groupPanel(const char* group) {
    static const char* const kGroupPanels[] = {"Battle music"};
    size_t i;
    for (i = 0; group != NULL && i < sizeof(kGroupPanels) / sizeof(kGroupPanels[0]); i++) {
        if (strcmp(kGroupPanels[i], group) == 0) {
            return 1;
        }
    }
    return 0;
}

/* layout B: the page has a row (shown) labelled label */
static int pageHasRow(const PortSettingsPageRow* page, int m, const char* label) {
    int k;
    for (k = 0; k < m; k++) {
        if (!pageRowHidden(&page[k]) && page[k].c.label != NULL && strcmp(page[k].c.label, label) == 0) {
            return 1;
        }
    }
    return 0;
}

/* layout B: the rows page row p would show with its own: itself (a control), its forms' rows and the rows drawn
 * inside it (mode_panels.cpp); more than one makes it a panel's row */
static int panelRowsOf(const PortSettingsPageRow* page, int m, const PortSettingsPageRow* p, const char* tab) {
    static PortPauseRow got[48];
    int n = p->c.kind != 3, forms = 0, f, k;
    for (f = 0; f < sFormCount && n < 2; f++) {
        if (sForms[f]->section != NULL && strcmp(sForms[f]->section, p->c.label) == 0 && strcmp(formTab(f), tab) == 0 &&
            !formHidden(f)) {
            const int rows = formOwnHeld(f) ? 1 : sForms[f]->rows(got, 48);
            n += rows + (rows == 1 && (got[0].flags & PORT_PAUSE_ROW_DIM) != 0); /* (a dimmed one: its heading too) */
            forms = 1;
        }
    }
    /* a section with no form here is still a row (the full page's link): with a row drawn inside it, a panel of
       the two, else that row is lost here (settings merge 8: Character packs held the pack's pick, and the Start
       menu showed only the link) */
    n += p->c.kind == 3 && !forms;
    for (k = 0; k < m && n < 2; k++) {
        const char* in = page[k].c.label != NULL ? portSettingsInsideOf(page[k].c.tab, page[k].c.label) : NULL;
        n += in != NULL && strcmp(in, p->c.label) == 0 && !pageRowHidden(&page[k]);
    }
    return n;
}

/* Versus battle's row works here: in a room, not in a battle, and not on the second screen (its
 * menu is one player's alone, and the page's set-up and Fight! change the game) */
static int fieldHere(void) {
    return gp != NULL && seqGetSeq() == SEQ_GAME && !gp->inBattle && !gPortCompanionMenu;
}

/* (and on the title's Modes hub: its Fight! is kept for the hold room, port/include/port/title_menu.h) */
static int versusHere(void) {
    return fieldHere() || (portTitleModesOverTitle() && !gPortCompanionMenu);
}

/* a row of General's the Settings home shows itself (the layout's home mark, port/include/port/settings.h: Photo
 * mode on its quick row, Back to the launcher on its foot): not listed on General > More here */
static int homeOwnRow(const PortSettingsPageRow* p) {
    PortSettingsPlaceInfo at;
    if (p->c.label == NULL || p->c.tab == NULL || strcmp(p->c.tab, "General") != 0) {
        return 0;
    }
    return portSettingsPlaceByLabel(p->c.tab, p->c.label, &at) && at.home != 0;
}

/* a page's row not shown in the Start menu: Photo mode (on the front page), and Versus battle where
 * it can't start */
static int pageRowHidden(const PortSettingsPageRow* p) {
    return (p->c.kind == 3 && ((strcmp(p->c.label, "Photo mode") == 0 && !portPhotoAvailable()) ||
                               (strcmp(p->c.label, "Versus battle") == 0 && !versusHere()))) ||
           /* (as buildRows leaves it out: a hub button whose only row it is isn't shown either) */
           /* (the editor's own row only, a section: its switch of the same name stays, or once off it could never be
              turned back on from the Start menu) */
           (strcmp(p->c.label, "Map editor") == 0 && p->c.kind == 3 &&
            (!fieldHere() || portReplayActive() || portStateSyncOn() || !portLabOn("map_editor") ||
             !portModeOn("map_editor"))) ||
           (p->c.tab != NULL && strcmp(p->c.tab, "Modes") == 0 && !titleModeShown(p->c.label, p->group)) ||
           homeOwnRow(p);
}

/* a page row's hub button (port/include/port/modes_hub.h): its group's, or "More" with none */
static const char* hubButton(const PortSettingsPageRow* p) {
    return portModesHubButton(p->group != NULL ? p->group : "More");
}

/* the Modes hub's buttons from its page's rows, in their order: the buttons with a row shown */
static int hubButtons(const PortSettingsPageRow* page, int m, const char** out) {
    int k, i, n = 0;
    for (k = 0; k < m; k++) {
        const char* b = hubButton(&page[k]);
        int have = 0;
        if (pageRowHidden(&page[k])) {
            continue;
        }
        for (i = 0; i < n && !have; i++) {
            have = strcmp(out[i], b) == 0;
        }
        if (!have && n < MAX_HUB) {
            out[n++] = b;
        }
    }
    return n;
}

/* a Modes form with no section of the page's (a row to another tab's setting): the hub button of
 * the group its section is placed in (port/settings/settings_layout.cpp), or the last one */
static int formHubPage(int f) {
    PortSettingsPlaceInfo p;
    int i;
    portSettingsPlace(sForms[f]->tab, sForms[f]->section, &p);
    for (i = 0; i < sHubCount; i++) {
        if (strcmp(sHub[i], portModesHubButton(p.group != NULL ? p.group : "More")) == 0) {
            return i;
        }
    }
    return sHubCount - 1;
}

/* a category, once (a page's after its category: Field after Enhancements, which has no settings of its own) */
static void addCat(const char* tab) {
    const char* parent;
    int k, p = -1;
    for (k = 0; k < sCatCount; k++) {
        if (strcmp(sCats[k], tab) == 0) {
            return;
        }
    }
    parent = portSettingsTabParent(tab);
    if (parent != NULL) {
        addCat(parent);
        for (k = 0; k < sCatCount && p < 0; k++) {
            p = strcmp(sCats[k], parent) == 0 ? k : -1;
        }
    }
    if (sCatCount < MAX_CATS) {
        sCatParent[sCatCount] = p;
        sCats[sCatCount++] = tab;
    }
}

/* the home as the tab opens (portPauseSettingsInit, or back to it for the first time): its cursor on the first
 * tab, set once its rows are built */
static int sHomeFresh;

static Row* homeAdd(int kind, const char* label, const char* note, int zone) {
    Row* r = &sRows[sCount < MAX_ROWS - 1 ? sCount++ : MAX_ROWS - 1];
    memset(r, 0, sizeof(*r));
    r->form = -1;
    r->kind = kind;
    r->label = label;
    r->c.note = note;
    r->home = zone;
    return r;
}

/* a quick key that is a page of a tab (KIND_PAGEKEY): the page's name on it; none when the tab isn't shown or the
 * page has no row to show now */
__attribute__((unused)) static void homePageKey(const char* tab, const char* page) {
    static PortSettingsPageRow rows[MAX_ROWS];
    const int cat = catNamed(tab);
    const int m = cat >= 0 ? portSettingsPageRows(tab, rows, MAX_ROWS - 24) : 0;
    int k, any = 0;
    for (k = 0; k < m && !any; k++) {
        any = rows[k].group != NULL && strcmp(rows[k].group, page) == 0 && !pageRowHidden(&rows[k]);
    }
    if (any) {
        Row* r = homeAdd(KIND_PAGEKEY, page, NULL, HOME_QUICK);
        r->cat = cat;
        r->tab = tab;
    }
}

/* The Settings home's rows, in the order they are walked: the quick row (the live look swap while a remake look
 * is on; Photo mode; the search; the Language and Mods pages' keys; Leave <mode> while one runs), the left column's tabs ("The game") and the right one's ("This device") in the
 * layout's order, and the foot (Modes, the full page, Back to the launcher, Restart now when pending). */
static void homeRows(const PortSettingsControl* controls, int n, int pending) {
    static const char* order[MAX_CATS];
    int added[MAX_CATS] = {0};
    const int tabs = portSettingsTabOrder(order, MAX_CATS);
    int zone, j;
    /* (the remake look's two switches are not here: on their own page, Graphics > Remake look and HD; they were
       too prominent on this row) */
    (void)controls;
    (void)n;
    if (portRemakeLookAvailable() && !titleNoFile()) { /* (port/settings/features/remake_toggle.cpp) */
        homeAdd(KIND_REMAKELOOK, "Remake look",
                "Swaps between the remake's look and the GameCube's, to compare them. Only for "
                "now: your settings stay as they are, and play is the same either way.",
                HOME_QUICK)
            ->c.experimental = 1;
    }
    /* (Photo mode is a row of Tools > Streaming now, not a key here, a home of fewer keys) */
    /* Settings for this moment (port/include/port/settings_moment.h): first, while a moment applies and one of its
       rows shows; its rows on the search's results page */
    if (!titleNoFile() && !sAsModes && portSettingsMomentKey() != NULL) {
        static PortSettingsPageRow moment[4];
        const int m = portSettingsMomentRows(moment, 4);
        int k, shown = 0;
        for (k = 0; k < m; k++) {
            shown += !pageRowHidden(&moment[k]);
        }
        if (shown > 0) {
            homeAdd(KIND_SEARCH, portSettingsMomentKey(),
                    "The few settings that fit what you're doing now, to change right here.", HOME_QUICK)
                ->cat = 1; /* (the moment's key, not the search's) */
        }
    }
    /* the search (Settings Plan 2, G1): the game's keyboard, then what it found, changed right there */
    homeAdd(KIND_SEARCH, "Search settings...",
            "Find any setting by its name, or by where it used to be: type, then change it right "
            "here or go to its page.",
            HOME_QUICK);
    if (portQuickStatesShown()) { /* Quick states on (Tools > Practice states): its two keys, each the slots' page */
        homeAdd(KIND_QSTATE, "Save state",
                "Saves the whole game in one of three quick slots, for this run. Your save file stays as it is.",
                HOME_QUICK)
            ->cat = 0;
        homeAdd(KIND_QSTATE, "Load state",
                "Puts the game back as a quick slot kept it: what you played since is lost. Counts as practice: "
                "no achievements until a file is loaded.",
                HOME_QUICK)
            ->cat = 1;
    }
    if (portClipShown() && !titleNoFile()) { /* Clip that on (Tools > Streaming): the moments before the menu, saved */
        homeAdd(KIND_CLIP, "Clip that",
                "Saves the moments before this menu opened as a video in the Videos folder. The menu closes while "
                "it is made.",
                HOME_QUICK);
    }
    if (portSoundGuideOn() && !titleNoFile()) { /* Find your way by sound on (Accessibility): the room read aloud */
        homeAdd(KIND_WHEREAMI, "Where am I?",
                "Closes the menu and says where you are: the place, the ways out, who and what is near, and the way "
                "on.",
                HOME_QUICK);
    }
    if (!titleNoFile() && portModeLeaveLabel() != NULL) { /* a mode runs: leaving it (A twice) */
        homeAdd(KIND_LEAVE, portModeLeaveLabel(),
                "Ends it as its own Stop does: the lent loadout given back and Mario back where it "
                "started. Press {A} twice.",
                HOME_QUICK);
    }
    for (zone = HOME_GAME; zone <= HOME_DEVICE; zone++) {
        for (j = 0; j < tabs + sCatCount; j++) {
            /* (the layout's order first; then any category it doesn't list, in the categories' own) */
            const int c = j < tabs ? catNamed(order[j]) : j - tabs;
            Row* r;
            if (c < 0 || c >= sCatCount || c == sSearchCat || added[c] || sCatParent[c] >= 0 ||
                homeHides(sCats[c]) || homeDevice(sCats[c]) != (zone == HOME_DEVICE)) {
                continue;
            }
            added[c] = 1;
            r = homeAdd(KIND_CATEGORY, sCats[c], NULL, zone);
            r->cat = c;
        }
    }
    if (catNamed("Modes") >= 0 && !portMenu3ModesTabShown()) {
        /* (only where the tab row has no Modes tab, the title's menu and a guest's: there this key is the one way
           to the Modes pages; with the tab in the row the key was a second Modes on the same screen) */
        homeAdd(KIND_MODES, "Modes",
                "Party games, battles, runs, the story's extras and the daily ones: every mode, each on its own "
                "page. Opens the Modes tab.",
                HOME_FOOT);
    }
    homeAdd(KIND_ALL, "Full settings page...",
            "Paper Cut's full settings page, over the game: every setting, and remapping, mods "
            "and practice.",
            HOME_FOOT);
    if (portLauncherBackAvailable()) { /* (General's row too: launcher_back.cpp) */
        homeAdd(KIND_LAUNCHER, "Back to the launcher",
                "The launcher's screen, without closing Paper Cut: it asks first, and says if there is "
                "progress since your last save.",
                HOME_FOOT);
    }
    if (pending) {
        homeAdd(KIND_RESTART, "Restart now", "Press {A} twice to restart; quick resume brings you back.", HOME_FOOT);
    }
}

/* The rows of the page shown: the Settings home (sCat -1: homeRows); or a category's page: its name,
 * its controls (Display's frame rate, a string, first), and Restart now when
 * one is pending and the page has a next-start setting. The cursor kept on
 * the same row. */
static void buildRows(void) {
    static PortSettingsControl controls[MAX_ROWS];
    /* (by label and kind: a tab and its only setting can share a name, and one string) */
    const char* was = sCount > 0 && sRow < sCount ? sRows[sRow].label : NULL;
    const int wasKind = sCount > 0 && sRow < sCount ? sRows[sRow].kind : 0;
    const int wasForm = sCount > 0 && sRow < sCount ? sRows[sRow].form : -1;
    const int wasId = sCount > 0 && sRow < sCount ? sRows[sRow].f.id : 0;
    /* which of the form's rows with that id (a list's text rows share id -1: the cursor stays on its own one,
       not the first, so it can go down past them) */
    int wasNth = 0, nth = 0, at = -1;
    const int n = portSettingsControls(controls, MAX_ROWS - 24);
    const int pending = portRestartSupported() && portRestartPending();
    int i, nextStart = 0;
    for (i = 0; was != NULL && wasKind == KIND_FORM && i < sRow; i++) {
        wasNth += sRows[i].kind == KIND_FORM && sRows[i].form == wasForm && sRows[i].f.id == wasId;
    }
    sCatCount = 0;
    sSubShownCount = 0; /* (a page of sub-tabs says so below) */
    sSubTabs = NULL;
    for (i = 0; i < n; i++) {
        if (titleNoFile() && strcmp(controls[i].tab, "Modes") == 0) {
            continue; /* (over the title: the title menu's own Modes) */
        }
        if (sCatCount == 0 || strcmp(sCats[sCatCount - 1], controls[i].tab) != 0) {
            addCat(controls[i].tab);
        }
    }
    /* and a tab with only forms, after them */
    for (i = 0; i < sFormCount; i++) {
        if (!formHidden(i) && !(titleNoFile() && strcmp(formTab(i), "Modes") == 0)) {
            addCat(formTab(i));
        }
    }
    addCat(SEARCH_TAB); /* (last; never a front page button: "Search settings..." is) */
    sSearchCat = sCatCount - 1;
    if (sCat >= sCatCount) {
        sCat = -1;
    }
    sCount = 0;
    if (sCat < 0) {
        homeRows(controls, n, pending); /* the Settings home: its quick row, the two columns, its foot */
    } else if (hasPages(sCat)) { /* a category's pages' buttons */
        for (i = 0; i < sCatCount; i++) {
            if (sCatParent[i] != sCat || i == sSearchCat) {
                continue;
            }
            memset(&sRows[sCount], 0, sizeof(Row));
            sRows[sCount].kind = KIND_CATEGORY;
            sRows[sCount].label = sCats[i];
            sRows[sCount].form = -1;
            sRows[sCount++].cat = i;
        }
    } else {
        /* the category's rows in the page's order (port/settings/settings_layout.cpp), each group
         * under its heading: its plain controls, and for each of the full page's sections its form
         * (a heading over it when it has more than one row) or a row to the full page; then any
         * form of no section */
        static PortSettingsPageRow page[MAX_ROWS];
        const char* tab = sCats[sCat];
        const int search = sCat == sSearchCat; /* (its rows: what the words found, each under its page's name) */
        /* (the moment's: its two or three rows, port/include/port/settings_moment.h) */
        const char* momentKey = search && sMoment ? portSettingsMomentKey() : NULL;
        int m = momentKey != NULL ? portSettingsMomentRows(page, MAX_ROWS - 24)
                : search          ? portSettingsSearchRows(sQuery, page, MAX_ROWS - 24)
                                  : portSettingsPageRows(tab, page, MAX_ROWS - 24);
        const char* group = NULL;
        int done[PORT_PAUSE_FORMS_MAX] = {0};
        int k, f;
        /* the Modes page: its hub's buttons, a group each (a small one folded into another's), in
         * the page's order; on the hub only they are its rows, on a button's page only its groups' */
        const int modes = isModes(sCat);
        /* the tab's pages: a sub-tab for each of its layout groups with a row to show now, in the layout's order, and
           only the shown one's rows; none while a panel is open, on the search's results or on the title's hub */
        const SubTabs* subs = NULL;
        for (k = 0, sOrigCount = 0; k < m && k < MAX_ROWS; k++) {
            sOrig[sOrigCount++] = page[k].c.label; /* (every row of the page's: origHas) */
        }
        if (!modes && !search && sPanel == NULL && subTabsOn()) {
            static SubTabs sAutoTabs;
            memset(&sAutoTabs, 0, sizeof(sAutoTabs));
            sAutoTabs.tab = tab;
            for (k = 0; k < m; k++) {
                const char* g = page[k].group;
                int seen = 0, j;
                for (j = 0; j < sAutoTabs.count; j++) {
                    seen |= g != NULL && sAutoTabs.subs[j].group != NULL && strcmp(sAutoTabs.subs[j].group, g) == 0;
                }
                if (g != NULL && !seen && sAutoTabs.count < MAX_SUBS) {
                    sAutoTabs.subs[sAutoTabs.count].name = g;
                    sAutoTabs.subs[sAutoTabs.count++].group = g;
                }
            }
            if (sAutoTabs.count < 2) {
                /* (one group, or none: its strip is one tab, the tab's name, in the heading's place, so the page has
                   the strip's room too) */
                memset(&sAutoTabs, 0, sizeof(sAutoTabs));
                sAutoTabs.tab = tab;
                sAutoTabs.count = 1;
                sAutoTabs.subs[0].name = tab;
            }
            subs = &sAutoTabs;
        }
        if (subs != NULL) {
            int has[MAX_SUBS] = {0};
            for (k = 0; k < m; k++) {
                if (!pageRowHidden(&page[k])) {
                    has[subOf(subs, &page[k])] = 1;
                }
            }
            for (f = 0; f < sFormCount; f++) { /* (a form of no row of the page: as the trailing loop below places it) */
                if (!formHidden(f) && strcmp(formTab(f), tab) == 0 &&
                    (sForms[f]->section == NULL || !origHas(sForms[f]->section))) {
                    PortSettingsPageRow as;
                    memset(&as, 0, sizeof(as));
                    as.c.label = sForms[f]->section;
                    as.group = formGroup(f);
                    has[subOf(subs, &as)] = 1;
                }
            }
            for (k = 0; k < subs->count; k++) {
                if (has[k]) {
                    sSubShown[sSubShownCount++] = k;
                }
            }
            if (sSubShownCount > 0 && !has[sSub[sCat]]) {
                sSub[sCat] = sSubShown[0];
            }
            sSubTabs = sSubShownCount > 0 ? subs : NULL;
        }
        if (modes) {
            sHubCount = hubButtons(page, m, sHub);
            if (sGroup >= sHubCount) {
                sGroup = -1;
            }
        }
        if (modes && sGroup < 0) {
            for (i = 0; i < sHubCount; i++) {
                memset(&sRows[sCount], 0, sizeof(Row));
                sRows[sCount].kind = KIND_GROUP;
                sRows[sCount].form = -1;
                sRows[sCount++].label = sHub[i];
            }
            m = 0; /* (no rows of the page's own) */
        }
        if (modes && sGroup >= 0) { /* the button's name and picture heading its page */
            memset(&sRows[sCount], 0, sizeof(Row));
            sRows[sCount].kind = KIND_HEADING;
            sRows[sCount].label = portModesHubName(sHub[sGroup]);
            sRows[sCount].tab = sHub[sGroup];
            sRows[sCount].form = -1;
            sRows[sCount++].group = 1;
        } else if (!modes) {
            memset(&sRows[sCount], 0, sizeof(Row)); /* (not the last page's row's held, form or tab) */
            sRows[sCount].kind = KIND_HEADING;
            sRows[sCount].form = -1;
            sRows[sCount].group = 0;
            sRows[sCount++].label = tab;
        }
        if (sPanel != NULL && !search) {
            /* layout B: a panel: its name heading the book, its rows alone (panelHas below) */
            int has = 0;
            for (k = 0; k < m; k++) {
                has |= !pageRowHidden(&page[k]) &&
                       ((page[k].c.label != NULL && strcmp(page[k].c.label, sPanel) == 0) ||
                        (groupPanel(page[k].group) && strcmp(page[k].group, sPanel) == 0));
            }
            for (f = 0; f < sFormCount && !has; f++) { /* (a form of no row of the page: its own panel) */
                has = sForms[f]->section != NULL && strcmp(sForms[f]->section, sPanel) == 0 &&
                      strcmp(formTab(f), tab) == 0 && !formHidden(f);
            }
            if (has) {
                sRows[sCount - 1].label = sPanel;
            } else {
                sPanel = NULL; /* (its row gone: the page as it is) */
            }
        }
        if (search) { /* the words searched for: A types them again; then the rows found, under their pages' names */
            static char sQueryRow[96];
            memset(&sRows[sCount], 0, sizeof(Row));
            sRows[sCount].kind = KIND_SEARCH;
            sRows[sCount].form = -1;
            snprintf(sQueryRow, sizeof(sQueryRow), "%s %s", portTrGame("Search:"), sQuery);
            sRows[sCount].label = sQueryRow;
            sRows[sCount++].c.note = m > 0 ? "Change a setting right here, or {X} Go there for its own page. {A} here: "
                                             "search again."
                                           : "Nothing found for these words. {A}: search again.";
            if (momentKey != NULL) { /* the moment's name heading its rows; A on it: the search, as on the home */
                sRows[sCount - 1].label = momentKey;
                sRows[sCount - 1].c.note = "Settings that fit what you're doing now: change them right here, or {X} Go "
                                           "there for their page. {A} here: search every setting.";
            }
        }
        int gFrom = sCount;
        for (k = 0; k < m && sCount < MAX_ROWS - 6; rowGroupFill(gFrom, page[k].group), gFrom = sCount, k++) {
            const PortSettingsPageRow* p = &page[k];
            const char* label = p->c.label;
            /* (the tab the row's forms are on: the search's row's own, else this page's) */
            const char* rowTab = search ? p->c.tab : tab;
            int any = 0;
            if (pageRowHidden(p)) {
                continue;
            }
            if (modes && strcmp(hubButton(p), sHub[sGroup]) != 0) {
                continue; /* (another button's) */
            }
            if (sSubTabs != NULL && subOf(sSubTabs, p) != sSub[sCat]) {
                continue; /* (another sub-tab's) */
            }
            if (sSubTabs != NULL) {
                group = p->group; /* (no group's heading on a sub-tab's page: its tab names it) */
            }
            if (subTabsOn() && !search && (!modes || sGroup >= 0) && label != NULL) {
                /* layout B's panels: a row drawn inside another's (mode_panels.cpp) is in that one's panel; a row
                   with rows of its own beside it is one row opening its panel; in a panel, only its rows. The title
                   menu's Modes hub too, on a button's page: each mode one row on the left page, its rows on the
                   right (its forms were one list across both pages, the highlight over the spine) */
                const char* in = portSettingsInsideOf(p->c.tab, label);
                const int gp = groupPanel(p->group);
                if (sPanel != NULL) {
                    if (strcmp(label, sPanel) != 0 && (in == NULL || strcmp(in, sPanel) != 0) &&
                        !(gp && strcmp(p->group, sPanel) == 0)) {
                        continue;
                    }
                    group = p->group; /* (no group's heading in a panel) */
                } else if (in != NULL && (pageHasRow(page, m, in) || origHas(in) || portSettingsInsideOnly(p->c.tab, label))) {
                    continue;
                } else if (gp || panelRowsOf(page, m, p, rowTab) > 1 ||
                           /* (the Modes tab: every mode's row opens its own page, a one-row mode's and Versus
                              battle's too: its rows, then what it needs, where else it is and Hide this mode) */
                           (strcmp(tab, "Modes") == 0 && portModeIdOfRow(label) != NULL)) {
                    const char* pl = gp ? p->group : label; /* (a group whose rows are one panel: its name) */
                    Row* r = &sRows[sCount];
                    int seen = 0, j;
                    for (j = 1; j < sCount; j++) {
                        seen |= sRows[j].kind == KIND_PANEL && strcmp(sRows[j].label, pl) == 0;
                    }
                    if (seen) {
                        continue; /* (its panel's row already here: a group's, or a row listed twice) */
                    }
                    sCount++;
                    memset(r, 0, sizeof(*r));
                    r->kind = KIND_PANEL;
                    r->label = pl;
                    r->form = -1;
                    r->c.experimental = p->c.experimental;
                    r->held = titleNoFile() && (p->c.flags & PORT_SETTING_IN_GAME);
                    r->c.note = "Its rows are on the right page: {A} goes to them, {B} comes back.";
                    if (!gp && (p->c.kind == 0 || p->c.kind == 1) && p->c.value != NULL) {
                        /* a setting with options of its own (Difficulty and its two custom numbers, Rumble and its
                           strength): its value on its row and changed there, as any setting's (left and right, a
                           click or tap on the value); A opens the options. Before, the panel had to be opened to
                           change the setting itself: one press more than when it was a plain row. */
                        r->c = p->c;
                        nextStart |= (p->c.flags & PORT_SETTING_NEXT_START) != 0;
                    }
                    continue;
                }
            }
            if (modes && p->group != NULL && strcmp(p->group, sHub[sGroup]) == 0) {
                group = p->group; /* (the button's own group: its name heads the page) */
            }
            if (p->group != NULL && (group == NULL || strcmp(p->group, group) != 0)) {
                Row* r = &sRows[sCount++];
                memset(r, 0, sizeof(*r));
                r->kind = KIND_SUBHEAD;
                r->label = p->group;
                r->form = -1;
                r->group = 1;
                group = p->group;
            }
            if (modes && label != NULL) {
                /* the title's Modes hub: an option of a mode whose own row isn't shown here (Paper Tower seed, The
                   Paper Tower needing a finished file) under the mode's name, never alone as if it were the mode
                   (the polish pass, 11-23: Runs listed "Paper Tower seed" where "The Paper Tower" belongs) */
                const char* host = portSettingsInsideOf(p->c.tab, label);
                if (host != NULL && portModeIdOfRow(host) != NULL && !pageHasRow(page, m, host)) {
                    int seen = 0, j;
                    for (j = 1; j < sCount; j++) {
                        seen |= sRows[j].kind == KIND_SUBHEAD && !sRows[j].group && sRows[j].form < 0 &&
                                sRows[j].label != NULL && strcmp(sRows[j].label, host) == 0;
                    }
                    if (!seen) {
                        Row* r = &sRows[sCount++];
                        memset(r, 0, sizeof(*r));
                        r->kind = KIND_SUBHEAD;
                        r->label = host;
                        r->form = -1;
                    }
                }
            }
            if (p->c.kind != 3) {
                if (strcmp(rowTab, "Display") == 0 && strcmp(label, "VSync") == 0) { /* (a string: its own row) */
                    memset(&sRows[sCount], 0, sizeof(Row));
                    sRows[sCount].form = -1;
                    sRows[sCount].kind = KIND_RATE;
                    sRows[sCount].label = "Frame rate";
                    sRows[sCount++].c.note = "Smoother motion on high-refresh screens; uses more power.";
                }
                nextStart |= (p->c.flags & PORT_SETTING_NEXT_START) != 0;
                memset(&sRows[sCount], 0, sizeof(Row));
                sRows[sCount].form = -1;
                sRows[sCount].kind = p->c.kind;
                sRows[sCount].label = label;
                sRows[sCount].held = titleNoFile() && (p->c.flags & PORT_SETTING_IN_GAME);
                sRows[sCount++].c = p->c;
                /* a control's own form (its section named as the control: what the full page draws under
                   its row, portSettingsSetBelow): its rows right under it (not the Modes hub's: its links) */
                for (f = 0; f < sFormCount && !modes; f++) {
                    if (!done[f] && sForms[f]->section != NULL && strcmp(sForms[f]->section, label) == 0 &&
                        strcmp(formTab(f), rowTab) == 0 && !formHidden(f)) {
                        done[f] = 1;
                        addForm(f, 0);
                    }
                }
                continue;
            }
            if (strcmp(rowTab, "Controls") == 0 && strcmp(label, "Bindings") == 0) {
                /* the Bindings page's row (pause_bindings_aurora.c) */
                memset(&sRows[sCount], 0, sizeof(Row));
                sRows[sCount].form = -1;
                sRows[sCount].kind = KIND_BINDINGS;
                sRows[sCount].label = "Bindings...";
                sRows[sCount++].c.note = "Every key and controller button: the game's, and Paper Cut's own shortcuts.";
                continue;
            }
            if (strcmp(label, "Versus battle") == 0) { /* (port/include/port/versus.h) */
                memset(&sRows[sCount], 0, sizeof(Row));
                sRows[sCount].form = -1;
                sRows[sCount].kind = KIND_VERSUS;
                sRows[sCount].label = "Versus battle";
                /* (short sentences: the help box gives each its own page, so the first reads whole) */
                sRows[sCount++].c.note = "Mario's team against Luigi's. Two players, one screen. "
                                         "Set up both sides, then fight in the Glitz Pit.";
                continue;
            }
#ifdef PORT_TOUCH_OVERLAY
            if (strcmp(label, "Move the on-screen controls") == 0) { /* (port/include/port/touch_overlay.h) */
                memset(&sRows[sCount], 0, sizeof(Row));
                sRows[sCount].form = -1;
                sRows[sCount].kind = KIND_TOUCHEDIT;
                sRows[sCount].label = label;
                sRows[sCount++].c.note = "Closes the menu: over the paused game, drag the on-screen controls where you "
                                         "like and size them.";
                continue;
            }
#endif
            if (strcmp(label, "Photo mode") == 0) { /* (port/settings/features/photo_mode.cpp: A starts it) */
                memset(&sRows[sCount], 0, sizeof(Row));
                sRows[sCount].form = -1;
                sRows[sCount].kind = KIND_PHOTO;
                sRows[sCount].label = "Photo mode";
                sRows[sCount++].c.note = "Closes the menu and holds the game: the sticks move the camera, "
                                         "{OK:Return} takes a picture, {NORTH:H} hides the HUD, {BACK:Escape} goes "
                                         "back.";
                continue;
            }
            if (strcmp(label, "Map editor") == 0) { /* (port/include/port/map_edits.h) */
                if (!fieldHere() || portReplayActive() || portStateSyncOn() || !portLabOn("map_editor") ||
                    !portModeOn("map_editor")) {
                    continue; /* (in the field, not online or in a replay; not turned off: port/labs.h) */
                }
                memset(&sRows[sCount], 0, sizeof(Row));
                sRows[sCount].form = -1;
                sRows[sCount].kind = KIND_MAPEDIT;
                sRows[sCount].label = "Map editor";
                sRows[sCount].c.experimental = p->c.experimental; /* (its Experimental tag, port/labs.h) */
                sRows[sCount++].c.note = "Closes the menu: place pipes, blocks, NPCs and doors in this room, and save "
                                         "them as a mod.";
                continue;
            }
            {
                const int from = sCount;
                for (f = 0; f < sFormCount; f++) {
                    if (!done[f] && sForms[f]->section != NULL && strcmp(sForms[f]->section, label) == 0 &&
                        strcmp(formTab(f), rowTab) == 0 && !formHidden(f)) {
                        done[f] = any = 1;
                        addForm(f, 1);
                    }
                }
                if (!any) {
                    Row* r = &sRows[sCount++];
                    memset(r, 0, sizeof(*r));
                    r->kind = KIND_SECTION;
                    r->label = label;
                    {
                        /* (a section named as its group or a row above it in the group, Audio's Volume mixer under the
                           Volume heading and its Volume row: "More" (On the full page), never the name again; it
                           opens by its tab and group, not its name) */
                        int j;
                        if (p->group != NULL && strcmp(p->group, label) == 0) {
                            r->label = "More";
                        }
                        for (j = sCount - 2; j >= 0 && sRows[j].kind != KIND_SUBHEAD && sRows[j].kind != KIND_HEADING;
                             j--) {
                            if (sRows[j].label != NULL && strcmp(sRows[j].label, label) == 0) {
                                r->label = "More";
                            }
                        }
                    }
                    r->tab = rowTab; /* (a search's result: the full page on its own tab) */
                    r->form = -1;
                    r->c.experimental = p->c.experimental;
                    r->c.note = "Opens Paper Cut's full settings page on this category: this one isn't in the Start menu.";
                    r->desc = p->c.note; /* (the two-page view's right page says what it is, not left blank) */
                    r->c.label = label;  /* (its own name, "More" or not: the full page opens its fold) */
                }
                if (titleNoFile() && (p->c.flags & PORT_SETTING_IN_GAME) && strcmp(label, "Mods") != 0) {
                    /* (the title menu: no file to work on; the mod manager's needs none) */
                    int k2;
                    for (k2 = from; k2 < sCount; k2++) {
                        sRows[k2].held = sRows[k2].kind != KIND_SUBHEAD;
                    }
                }
            }
        }
        for (f = 0; f < sFormCount && sCount < MAX_ROWS - 6 && !search; f++) {
            if (subTabsOn() && !modes) {
                /* layout B: a form of no row of the page (its section not in the layout): on the last sub-tab, one
                   row opening its panel when it has more than one; a form whose section is a row of the page (on
                   another sub-tab, in a panel, lent away) never here */
                static PortPauseRow got[48];
                const char* sec = sForms[f]->section;
                if (done[f] || formHidden(f) || strcmp(formTab(f), tab) != 0 || (sec != NULL && origHas(sec))) {
                    continue;
                }
                if (sPanel != NULL) {
                    if (sec != NULL && strcmp(sec, sPanel) == 0) {
                        addForm(f, 1);
                    }
                    continue;
                }
                if (sSubTabs != NULL) {
                    /* (on the sub-tab naming its section, else the last) */
                    PortSettingsPageRow as;
                    memset(&as, 0, sizeof(as));
                    as.c.label = sec;
                    as.group = formGroup(f); /* (its section's page; no group of the table's: the last) */
                    if (subOf(sSubTabs, &as) != sSub[sCat]) {
                        continue;
                    }
                }
                const int rows = sec != NULL && !formOwnHeld(f) ? sForms[f]->rows(got, 48) : 0;
                if (rows > 1 || (rows == 1 && (got[0].flags & PORT_PAUSE_ROW_DIM) != 0)) {
                    Row* r = &sRows[sCount++];
                    memset(r, 0, sizeof(*r));
                    r->kind = KIND_PANEL;
                    r->label = sec;
                    r->form = f;
                    r->c.experimental = formExperimental(f);
                    r->c.note = "Its rows are on the right page: {A} goes to them, {B} comes back.";
                    for (k = 0; k < m; k++) {
                        /* (a form named as its own switch, the switch folded under a row not shown now: "Fuse
                           badges" with Badge presets off. The switch's value on this row and changed there, as any
                           setting with options of its own: else its row could only be reached inside the panel) */
                        if (page[k].c.label != NULL && strcmp(page[k].c.label, sec) == 0 &&
                            (page[k].c.kind == 0 || page[k].c.kind == 1) && page[k].c.value != NULL &&
                            !pageRowHidden(&page[k])) {
                            const int tag = r->c.experimental;
                            r->c = page[k].c;
                            r->c.experimental = tag || page[k].c.experimental;
                            break;
                        }
                    }
                } else {
                    addForm(f, 1);
                }
                continue;
            }
            if (modes && subTabsOn() && sForms[f]->section != NULL && origHas(sForms[f]->section)) {
                continue; /* (a mode's form whose row is on the hub's pages: its panel's, never loose in the list) */
            }
            if (!done[f] && !formHidden(f) && strcmp(formTab(f), tab) == 0 && (!modes || formHubPage(f) == sGroup) &&
                (!modes || titleModeShown(sForms[f]->section, NULL)) &&
                (!modes || sPanel == NULL || (sForms[f]->section != NULL && strcmp(sForms[f]->section, sPanel) == 0))) {
                addForm(f, 1);
            }
        }
        if (sPanel != NULL && !search && !modes && strcmp(tab, "Modes") == 0 && portModeIdOfRow(sPanel) != NULL) {
            /* a mode's own page (port/include/port/modes_hub.h): after its start buttons and options, Needs, Also at
               and Hide this mode, rows of mode_pages.cpp's form */
            static PortPauseRow got[4];
            const int rows = portModePageRows(sPanel, got, 4);
            int form = -1;
            for (f = 0; f < sFormCount && form < 0; f++) {
                form = sForms[f] == portModePageForm() ? f : -1;
            }
            for (k = 0; form >= 0 && k < rows && sCount < MAX_ROWS - 3; k++) {
                Row* r = &sRows[sCount++];
                memset(r, 0, sizeof(*r));
                r->kind = KIND_FORM;
                r->label = got[k].label != NULL ? got[k].label : "";
                r->c.note = got[k].note;
                r->form = form;
                r->f = got[k];
                cutShort(r->f.text, sizeof(r->f.text));
                cutShort(r->f.value, sizeof(r->f.value));
            }
        }
    }
    /* a panel named as a form with one row of a value (Badge presets: Original, New badges, New and balanced): that
       value on the panel's row, and left or right changes it there, by any input, as the form's comment promises;
       A still opens the panel. Before, the preset could only be changed inside the panel, and right on the row did
       nothing (sp_tag_badge_presets_look_*, _mouse, _touch) */
    for (i = 0; i < sCount; i++) {
        Row* r = &sRows[i];
        int f;
        if (r->kind != KIND_PANEL || r->label == NULL || panelValued(r)) {
            continue;
        }
        for (f = 0; f < sFormCount; f++) {
            static PortPauseRow one[2];
            if (sForms[f]->section == NULL || strcmp(sForms[f]->section, r->label) != 0 || formHidden(f) ||
                formOwnHeld(f) || sForms[f]->act == NULL) {
                continue;
            }
            if (sForms[f]->rows(one, 2) == 1 && (one[0].value[0] != '\0' || one[0].valueTr != NULL) &&
                !(one[0].flags & (PORT_PAUSE_ROW_HEADING | PORT_PAUSE_ROW_DIM | PORT_PAUSE_ROW_CONFIRM))) {
                r->vform = f + 1;
                r->f = one[0];
                cutShort(r->f.value, sizeof(r->f.value));
            }
            break;
        }
    }
    if (pending && sCat >= 0 && nextStart) { /* (the home has its own, on its foot: homeRows) */
        memset(&sRows[sCount], 0, sizeof(Row));
        sRows[sCount].form = -1;
        sRows[sCount].kind = KIND_RESTART;
        sRows[sCount].label = "Restart now";
        sRows[sCount].c.flags = 0;
        sRows[sCount++].c.note = "Press {A} twice to restart; quick resume brings you back.";
    }
    if (sCat < 0 && sHomeFresh && was == NULL) {
        /* the home as the tab opens: the cursor on its first tab (Adventure), not on the quick row over it */
        sHomeFresh = 0;
        for (i = 0; i < sCount; i++) {
            if (sRows[i].home == HOME_GAME || sRows[i].home == HOME_DEVICE) {
                sRow = i;
                break;
            }
        }
    }
    for (i = 0; was != NULL && i < sCount; i++) {
        if (sRows[i].kind == wasKind &&
            (wasKind == KIND_FORM ? sRows[i].form == wasForm && sRows[i].f.id == wasId : sRows[i].label == was)) {
            at = i;
            if (wasKind != KIND_FORM || nth++ == wasNth) {
                break;
            }
        }
    }
    if (at >= 0) { /* (the n-th such row, else the last of them when fewer are left) */
        sRow = at;
        return; /* (the same row: a first A on it, Restart now's or a form row's, still waits for the second) */
    }
    sConfirm = 0; /* (the row asking is gone: Restart now once nothing is pending) */
    if (sRow >= sCount || !selectable(sRows[sRow].kind)) {
        sRow = buttonsShown() ? 0 : 1;
        while (sRow + 1 < sCount && !selectable(sRows[sRow].kind)) {
            sRow++;
        }
    }
}

static const SubTabs* sLeftSubs; /* ... and that page's strip (none is kept while a panel is open) */
static int sLeftSubN, sLeftSubShown[MAX_SUBS];
static const char* sPrevOf;  /* the panel sPrev was built for, */
static int sPrevCat, sPrevSub; /* on this tab and page, */
static u32 sPrevAt;          /* at this rows' build (built again when the settings changed: sRowsGen) */
/* The rows are built again (build) only when what they come from changed: the settings' values (another's
   setting shows or hides a row: widescreen's HUD), the language, the game's state the home reads. Every page
   turn, panel, sub-tab and search builds its own. Built every frame before, the whole settings table each time,
   the Settings ran at a few frames a second (an iPhone 17 Pro in a playtest: 9 fps). */
static unsigned sRowsSig;
static u32 sRowsGen;
static unsigned rowsSig(void) {
    const unsigned char* p = (const unsigned char*)portSettings();
    unsigned h = 2166136261u;
    size_t i;
    for (i = 0; i < sizeof(PortSettings); i++) {
        h = (h ^ p[i]) * 16777619u;
    }
    h = portSettingsValuesHash(h);
    /* (rows shown by state no setting holds: Remaster's Custom picked on its row changes no value, and its parts
       stayed hidden in the Start menu until another row changed one) */
    h = portSettingsShownHash(h);
    h = (h ^ (unsigned)portTrLanguage()) * 16777619u;
    h = (h ^ (unsigned)titleNoFile()) * 16777619u;
    h = (h ^ (unsigned)(size_t)portModeLeaveLabel()) * 16777619u;
    h = (h ^ (unsigned)portRemakeLookAvailable()) * 16777619u;
    h = (h ^ (unsigned)portLauncherBackAvailable()) * 16777619u;
    /* (a game linked or unlinked from a row: Link your games' rows read it, not a setting; they stayed
       "Not linked" until another row's A, the link itself landing after the press) */
    h = (h ^ (unsigned)portSpmLinked()) * 16777619u;
    h = (h ^ (unsigned)portPm64Linked()) * 16777619u;
    /* the forms on the page: their rows are the game's state as it is now (pause_forms.h: rows() each frame), not
       a setting's. Left out, a form's rows stayed as first built: the Raid page kept Quick join and Open a lobby
       once a lobby had opened (no Start now, no Leave the lobby; A on them "You're in a raid lobby already"),
       its clock stood still. Only the forms shown are asked, not the settings table */
    {
        static PortPauseRow got[48];
        unsigned char asked[PORT_PAUSE_FORMS_MAX];
        int r, k, m;
        memset(asked, 0, sizeof(asked));
        for (r = 0; r < sCount; r++) {
            const int f = sRows[r].form;
            if (sRows[r].kind != KIND_FORM || f < 0 || f >= sFormCount || f >= PORT_PAUSE_FORMS_MAX || asked[f] ||
                formOwnHeld(f)) {
                continue;
            }
            asked[f] = 1;
            m = sForms[f]->rows(got, 48);
            h = (h ^ (unsigned)m) * 16777619u;
            for (k = 0; k < m; k++) {
                const char* s;
                h = (h ^ (unsigned)got[k].id) * 16777619u;
                h = (h ^ got[k].flags) * 16777619u;
                h = (h ^ (unsigned)(size_t)got[k].label) * 16777619u;
                h = (h ^ (unsigned)(size_t)got[k].valueTr) * 16777619u;
                for (s = got[k].text; *s != '\0' && s < got[k].text + sizeof(got[k].text); s++) {
                    h = (h ^ (unsigned char)*s) * 16777619u;
                }
                for (s = got[k].value; *s != '\0' && s < got[k].value + sizeof(got[k].value); s++) {
                    h = (h ^ (unsigned char)*s) * 16777619u;
                }
            }
        }
    }
    return h;
}
static int sSplitList;       /* the page shown is a list of panels alone (build) */
static int sPageWasOver;     /* a page was over the rows (portPausePage): the rows built again when it closes */

/* a panel is open over a page of the book: that page on the left, the panel on the right */
static int splitOpen(void) {
    return sPanel != NULL && sLeftCount > 0 && sCat >= 0 && sCat != sSearchCat && !buttonsShown();
}

/* the page shown lists panels alone, none open: the chosen one's rows on the right page (a page of sub-tabs, or a
 * button's page of the title menu's Modes hub) */
static int splitList(void) {
    return sSplitList && sPanel == NULL && sCat >= 0 && sCat != sSearchCat && !buttonsShown() &&
           (stripShown() || (isModes(sCat) && sGroup >= 0 && subTabsOn()));
}

/* a row other than a panel's fits the left page of the two-page view: its name, its value (and its Experimental tag)
 * side by side in the page's room (bookSide(1): sValueX - sRowX), the page's letters narrowed a little at most
 * (pageNarrow: 0.85 of their width here, well above PAGE_NARROW_LEAST) */
static int fitsLeftPage(const Row* r) {
    const f32 S = 0.8f * LARGE, room = 210.0f;
    char text[64];
    f32 w;
    if (r->kind == KIND_FORM && rowSlots(r) > 1) {
        return 0;
    }
    valueText(r, text, sizeof(text));
    w = (f32)FontGetMessageWidth(rowLabel(r)) * S;
    if (text[0] != '\0') {
        w += VALUE_GAP + (f32)FontGetMessageWidth(text) * S;
    }
    if (r->c.experimental) {
        w += PORT_UI_TAG_GAP + portUiTagWidth(S);
    }
    if (rowOpens(r)) {
        w += OPENS_W;
    }
    return w * 0.85f <= room;
}

/* the extents for the rows that have the hand: the right page under an open panel, the left over a list of
 * panels, else the whole book */
static void bookSideNow(void) {
    bookSide(splitOpen() ? 2 : splitList() ? 1 : 0);
}

static void build(void) {
    buildRows();
    {
        int i, panels = 0, others = 0, othersFit = 1;
        for (i = 0; i < sCount; i++) {
            if (sRows[i].kind == KIND_PANEL) {
                panels++;
            } else if (selectable(sRows[i].kind)) {
                others++;
            }
        }
        for (i = 0; panels > 0 && others > 1 && others <= 3 && sPanel == NULL && subTabsOn() && i < sCount; i++) {
            if (sRows[i].kind != KIND_PANEL && selectable(sRows[i].kind)) {
                othersFit &= fitsLeftPage(&sRows[i]);
            }
        }
        /* (a page of panels with one row of its own is one too, that row's value on the left page: Games and mods >
           Your games, its links and PM64 sounds, left the right page blank under each link's "Its rows are on the
           right page", and a phone showed them only on a second tap. Up to three such rows too while each fits the
           left page, narrowed a little at most (Challenges: Smarter enemies, Partner permadeath and More rules were one list
           across the book, the highlight over the spine). Rows that don't fit keep the whole book: at half width
           Controls' "Auto (the controller used last)" and "Controllers in the background" shrank) */
        sSplitList = sPanel == NULL && panels > 0 && (others <= 1 || (others <= 3 && othersFit)) && subTabsOn();
    }
    bookSideNow();
    if (hubShown()) {
        sHubTitle = isModes(sCat) ? "Modes" : sCats[sCat];
    }
    if (sCat < 0) { /* (kept for the slide) */
        sFrontCount = sCount < (int)(sizeof(sFront) / sizeof(sFront[0])) ? sCount : (int)(sizeof(sFront) / sizeof(sFront[0]));
        memcpy(sFront, sRows, sFrontCount * sizeof(Row));
        sFrontRow = sRow;
    } else if (hubShown()) {
        sHubFrontCount = sCount < MAX_HUB ? sCount : MAX_HUB;
        memcpy(sHubFront, sRows, sHubFrontCount * sizeof(Row));
        sHubFrontRow = sRow;
    }
}

/* the front page's grid: rows a column, and button k's middle */
static int frontRows(int n) {
    return (n + 1) / 2;
}

static f32 frontStep(int n) {
    const int rows = frontRows(n);
    return rows <= 1 || BANNER_SPAN / (rows - 1) > 45.0f ? 45.0f : BANNER_SPAN / (rows - 1);
}

/* hub: a hub's buttons (Modes, Enhancements), under its title: the first row's middle at HUB_TOP, clear
 * of the title with the cursor's lift, the rows closer when they'd reach the front page's last row */
#define HUB_TOP 58.0f
/* the rows' step, the hub's closer when it would reach past the front page's last row */
static f32 frontStepOf(int n, int hub) {
    const int rows = frontRows(n);
    f32 step = frontStep(n);
    if (hub && rows > 1 && step * (rows - 1) > HUB_TOP - (BANNER_MID - BANNER_SPAN / 2.0f)) {
        step = (HUB_TOP - (BANNER_MID - BANNER_SPAN / 2.0f)) / (rows - 1);
    }
    return step;
}

/* how far up the cursor's button stands: the Journal's 8 where the rows are far enough apart, less as they close up,
 * none once they touch, so it never reaches into the button above and over its name (the judge: "Photo mode" half
 * covered at 9 rows a column, 28.5 apart). A button's band is about FRONT_BAND tall of its 32 (the rest: the art's
 * soft edge). Taller rows (Large text) only give it more room: keep the lift from this. */
#define FRONT_BAND 26.0f

/* The column's place above the help box (review: at Large text the taller help box, win_root.c's
 * portPauseHelpRise, covered the bottom buttons) and the tab's Back button over it (backTop). The last row's middle
 * stays 22 over the Back's top (its button's bottom 6 clear of it). A column reaching under it
 * goes up first (to the page's top: the hub's to its title), then closes up to FRONT_BAND apart (never closer than
 * it already was), and with more rows than fit even then, shows as many as fit and scrolls with the cursor
 * (sFrontFirst: each page's first row shown). */
static int sFrontFirst[2];

typedef struct {
    f32 top, step;
    int rows, shown, first;
} FrontLayout;

static FrontLayout frontLayout(int n, int hub) {
    FrontLayout l;
    const f32 hi = hub ? HUB_TOP : BANNER_MID + BANNER_SPAN / 2.0f;
    f32 lo = backTop() + 22.0f;
    l.rows = frontRows(n);
    l.step = frontStepOf(n, hub);
    l.top = hub ? HUB_TOP : BANNER_MID + l.step * (l.rows - 1) / 2.0f;
    l.shown = l.rows;
    if (lo < BANNER_MID - BANNER_SPAN / 2.0f) {
        lo = BANNER_MID - BANNER_SPAN / 2.0f;
    }
    if (l.rows > 1 && l.top - l.step * (l.rows - 1) < lo - 0.01f) {
        const f32 least = l.step < FRONT_BAND ? l.step : FRONT_BAND;
        l.top = lo + l.step * (l.rows - 1) > hi ? hi : lo + l.step * (l.rows - 1);
        if (l.top - l.step * (l.rows - 1) < lo - 0.01f) {
            l.step = (l.top - lo) / (l.rows - 1);
            if (l.step < least) {
                l.step = least;
                l.shown = (int)((l.top - lo) / l.step + 0.001f) + 1;
                l.shown = l.shown < 1 ? 1 : l.shown > l.rows ? l.rows : l.shown;
            }
        }
    }
    l.first = sFrontFirst[hub != 0];
    l.first = l.first > l.rows - l.shown ? l.rows - l.shown : l.first;
    l.first = l.first < 0 ? 0 : l.first;
    return l;
}

/* the page's view moved so button k's row is in it (the cursor's, or a test's row looked up by name) */
static void frontShow(int k, int n, int hub) {
    const FrontLayout l = frontLayout(n, hub);
    const int row = l.rows > 0 ? k % l.rows : 0;
    int first = l.first;
    if (row < first) {
        first = row;
    } else if (row >= first + l.shown) {
        first = row - l.shown + 1;
    }
    sFrontFirst[hub != 0] = first;
}

/* button k's row in the view (rows scrolled away are neither drawn nor pointed at) */
static int frontInView(int k, int n, int hub) {
    const FrontLayout l = frontLayout(n, hub);
    const int row = l.rows > 0 ? k % l.rows : 0;
    return row >= l.first && row < l.first + l.shown;
}

static f32 frontLift(int n, int hub) {
    const f32 room = frontLayout(n, hub).step - FRONT_BAND;
    return room <= 0.0f ? 0.0f : room > 8.0f ? 8.0f : room;
}

static void frontAt(int k, int n, int hub, f32* x, f32* y) {
    const FrontLayout l = frontLayout(n, hub);
    *x = k < l.rows ? -BANNER_COL_X : BANNER_COL_X;
    *y = l.top - l.step * (k % l.rows - l.first);
}

/* --- The Settings home's places (the 0.6.0 settings plan 4.2). One layout for all that asks where a
 * button is: its drawing (homeDisp), the hand (pointAt), a click or a tap (pointer), the pad's and the keys' walk
 * (homeMove) and the tests' "row:NAME" (portPauseRowAt).
 *
 * From the top: the quick keys on one line, as wide as their words (two lines when one is too narrow for them: a
 * long language, a mode running), then the two columns' headings, then the columns, the Journal's entry buttons as
 * the front page always had them, a row a tab, as far apart as the room lets them (closer and a little smaller
 * under Large text's taller help box; then scrolled with the cursor); and the foot's keys on the Back button's
 * line, left of it. Nothing here asks where the touch controls are: the menu's own fit keeps its pages above the
 * help box on a phone (win_root.c), and these end above the Back as the old front page did. */
#define HOME_MAX (MAX_CATS + 8)
#define HOME_TOP 150.0f        /* the quick keys' top */
#define HOME_KEY_H 22.0f       /* a quick key's height (the foot's: the Back button's, BACK_H) */
#define HOME_KEY_GAP 4.0f      /* between keys, and between their lines */
#define HOME_KEY_LEFT 14.0f    /* a key's words from its left edge: the small hand's room */
#define HOME_KEY_RIGHT 8.0f
#define HOME_KEY_S 0.62f       /* its letters */
#define HOME_KEY_HAND 0.6f     /* the hand on a key: small, as the strip's */
#define HOME_HEAD_H 15.0f      /* the columns' headings' line */
#define HOME_HEAD_S 0.6f
#define HOME_STEP 28.0f        /* the columns' rows apart, at the most */
#define HOME_STEP_FULL 27.0f   /* ... and where their buttons are full size */
#define HOME_STEP_LEAST 20.0f  /* ... and at the least: fewer rows shown then, scrolled */
#define HOME_FOOT_RIGHT (BACK_RIGHT - BACK_W - 8.0f)

typedef struct HomeRect {
    f32 x, y, w, h; /* its middle and its size (the columns': the row's whole band, for the pointer) */
    f32 s;          /* a key's letters; a column button's size against the Journal's */
    f32 kx;         /* a key: how much narrower than its words wanted (1: as wide; a crowded line's less) */
    int shown;      /* in view (a column's row scrolled away is not) */
} HomeRect;

typedef struct HomeLayout {
    HomeRect r[HOME_MAX];
    int lines;              /* the quick keys' lines (0-2) */
    f32 headY;              /* the headings' top */
    f32 step, lift;         /* the columns' rows apart; how far up the cursor's button stands */
    int rows, shown, first; /* the longer column's rows, those in view, the first of them */
} HomeLayout;

static int sHomeFirst; /* the columns' first row in view */

/* a key's words (the game's encoding): a switch's name and its value, a button's name */
static void homeKeyText(const Row* r, char* out, size_t size) {
    if (r->kind == 0 || r->kind == 1) {
        char name[96];
        snprintf(name, sizeof(name), "%s", portTrGame(r->label));
        snprintf(out, size, "%s: %s", name, portTrGame(r->c.value != NULL && *r->c.value != 0 ? "On" : "Off"));
    } else {
        snprintf(out, size, "%s", rowLabel(r));
    }
    for (; *out != '\0'; out++) { /* ('<' starts a tag in the game's text) */
        *out = *out == '<' ? '(' : *out == '>' ? ')' : *out;
    }
}

/* a key's width as its words want it */
static f32 homeKeyWant(const Row* r) {
    char text[192];
    homeKeyText(r, text, sizeof(text));
    return (f32)FontGetMessageWidth(text) * HOME_KEY_S + HOME_KEY_LEFT + HOME_KEY_RIGHT +
           (r->c.experimental ? PORT_UI_TAG_GAP + portUiTagWidth(HOME_KEY_S) : 0.0f);
}

/* a line of keys (the rows idx[0..n)) from x0 across room, its top at top: side by side, each as wide as its
 * words, all narrower alike when they are too many for the line; centred, or from the left */
static void homeLine(HomeLayout* l, const f32* want, const int* idx, int n, f32 x0, f32 room, f32 top, f32 h,
                     int centred) {
    f32 sum = 0.0f, k = 1.0f, at;
    int i;
    for (i = 0; i < n; i++) {
        sum += want[idx[i]];
    }
    if (n > 0 && sum + HOME_KEY_GAP * (n - 1) > room) {
        k = (room - HOME_KEY_GAP * (n - 1)) / sum;
        k = k < 0.4f ? 0.4f : k;
    }
    at = centred ? x0 + (room - (sum * k + HOME_KEY_GAP * (n - 1))) / 2.0f : x0;
    at = at < x0 ? x0 : at;
    for (i = 0; i < n; i++) {
        HomeRect* r = &l->r[idx[i]];
        r->w = want[idx[i]] * k;
        r->h = h;
        r->x = at + r->w / 2.0f;
        r->y = top - h / 2.0f;
        /* (its letters keep their height on a crowded line: only narrower, as its words are fitted to the key,
           homeDisp's fitText; smaller too they read as lesser buttons beside the Back) */
        r->s = HOME_KEY_S;
        r->kx = k;
        r->shown = 1;
        at += r->w + HOME_KEY_GAP;
    }
}

static void homeLayout(const Row* rows, int count, HomeLayout* l) {
    f32 want[HOME_MAX];
    int quick[HOME_MAX], foot[HOME_MAX];
    const int n = count < HOME_MAX ? count : HOME_MAX;
    int i, q = 0, f = 0, game = 0, device = 0, split;
    f32 sum = 0.0f, acc = 0.0f, top, firstMid, lo;
    memset(l, 0, sizeof(*l));
    for (i = 0; i < n; i++) {
        want[i] = 0.0f;
        if (rows[i].home == HOME_QUICK) {
            want[i] = homeKeyWant(&rows[i]);
            sum += want[i] + (q > 0 ? HOME_KEY_GAP : 0.0f);
            quick[q++] = i;
        } else if (rows[i].home == HOME_FOOT) {
            want[i] = homeKeyWant(&rows[i]);
            foot[f++] = i;
        }
    }
    /* the quick keys: one line while their words fit it, else two, the first as near half of them as it comes */
    l->lines = q == 0 ? 0 : sum <= BOOK_W || q < 2 ? 1 : 2;
    split = q;
    if (l->lines == 2) {
        for (i = 0; i < q; i++) {
            if (i > 0 && acc + want[quick[i]] / 2.0f > sum / 2.0f) {
                split = i;
                break;
            }
            acc += want[quick[i]] + HOME_KEY_GAP;
        }
        split = split >= q ? q - 1 : split;
    }
    homeLine(l, want, quick, split, BOOK_X, BOOK_W, HOME_TOP, HOME_KEY_H, 1);
    if (l->lines == 2) {
        homeLine(l, want, quick + split, q - split, BOOK_X, BOOK_W, HOME_TOP - HOME_KEY_H - HOME_KEY_GAP, HOME_KEY_H,
                 1);
    }
    homeLine(l, want, foot, f, BOOK_X, HOME_FOOT_RIGHT - BOOK_X, backTop(), BACK_H, 0);
    /* the columns: from under their headings down to 6 over the foot */
    for (i = 0; i < n; i++) {
        game += rows[i].home == HOME_GAME;
        device += rows[i].home == HOME_DEVICE;
    }
    top = HOME_TOP - l->lines * (HOME_KEY_H + HOME_KEY_GAP);
    l->headY = top - 1.0f;
    firstMid = top - HOME_HEAD_H - 2.0f - 17.0f; /* (the headings clear of the first buttons at their full size) */
    lo = backTop() + 6.0f + 18.0f; /* (the last button's 32 high: its bottom 8 clear of the foot's keys, the cursor's shadow too) */
    l->rows = game > device ? game : device;
    l->shown = l->rows;
    l->step = HOME_STEP;
    if (l->rows > 1 && firstMid - l->step * (l->rows - 1) < lo - 0.01f) {
        l->step = (firstMid - lo) / (l->rows - 1);
        if (l->step < HOME_STEP_LEAST) {
            l->step = HOME_STEP_LEAST;
            l->shown = (int)((firstMid - lo) / l->step + 0.001f) + 1;
            l->shown = l->shown < 1 ? 1 : l->shown > l->rows ? l->rows : l->shown;
        }
    }
    l->first = sHomeFirst > l->rows - l->shown ? l->rows - l->shown : sHomeFirst;
    l->first = l->first < 0 ? 0 : l->first;
    {
        const f32 size = l->step >= HOME_STEP_FULL ? 1.0f : l->step / HOME_STEP_FULL;
        const f32 room = l->step - FRONT_BAND * size;
        int g = 0, d = 0;
        l->lift = room <= 0.0f ? 0.0f : room > 6.0f ? 6.0f : room;
        for (i = 0; i < n; i++) {
            if (rows[i].home == HOME_GAME || rows[i].home == HOME_DEVICE) {
                const int at = rows[i].home == HOME_GAME ? g++ : d++;
                HomeRect* r = &l->r[i];
                r->x = rows[i].home == HOME_GAME ? -BANNER_COL_X : BANNER_COL_X;
                r->y = firstMid - l->step * (at - l->first);
                r->w = BANNER_W;
                r->h = l->step;
                r->s = size;
                r->shown = at >= l->first && at < l->first + l->shown;
            }
        }
    }
}

/* row k's place in its column (0 on), or its place among its line's keys; -1 for another zone's */
static int homeIndex(const Row* rows, int count, int k, int zone) {
    int i, at = 0;
    if (k < 0 || k >= count || rows[k].home != zone) {
        return -1;
    }
    for (i = 0; i < k; i++) {
        at += rows[i].home == zone;
    }
    return at;
}

/* the zone's at-th row (-1: its last), or -1 */
static int homeNth(const Row* rows, int count, int zone, int at) {
    int i, n = 0, last = -1;
    for (i = 0; i < count; i++) {
        if (rows[i].home == zone) {
            if (n++ == at) {
                return i;
            }
            last = i;
        }
    }
    return at < 0 ? last : -1;
}

/* the columns' view moved so row k (a column's) is in it */
static void homeShow(const Row* rows, int count, int k) {
    HomeLayout l;
    int at;
    if (k < 0 || k >= count || (rows[k].home != HOME_GAME && rows[k].home != HOME_DEVICE)) {
        return;
    }
    homeLayout(rows, count, &l);
    at = homeIndex(rows, count, k, rows[k].home);
    if (at < l.first) {
        sHomeFirst = at;
    } else if (at >= l.first + l.shown) {
        sHomeFirst = at - l.shown + 1;
    } else {
        sHomeFirst = l.first;
    }
}

/* of the zone's keys on the line whose middle is nearest y (any line: y far off), the one nearest x; -1 none */
static int homeNearest(const Row* rows, int count, const HomeLayout* l, int zone, f32 x, f32 y, int line) {
    int i, best = -1;
    f32 bestD = 0.0f;
    for (i = 0; i < count && i < HOME_MAX; i++) {
        f32 d;
        if (rows[i].home != zone || !l->r[i].shown || (line && fabsf(l->r[i].y - y) > 1.0f)) {
            continue;
        }
        d = fabsf(l->r[i].x - x);
        /* (a key the place stands under or over: that one, whichever's middle is nearer) */
        if (x >= l->r[i].x - l->r[i].w / 2.0f && x <= l->r[i].x + l->r[i].w / 2.0f) {
            d = 0.0f;
        }
        if (best < 0 || d < bestD) {
            best = i;
            bestD = d;
        }
    }
    return best;
}

/* The home walked by the pad or the keys: dx -1 left, 1 right; dy 1 up, -1 down. Along the quick keys and the
 * foot's left and right; up and down a column, left and right to the row beside it in the other; up from a
 * column's first row to the quick key over it, down from its last to the foot's key under it, and back the same
 * way; round from the foot down to the quick keys and from them up to the foot, as the game's lists go round.
 * 1: the cursor moved. */
static int homeMove(int dx, int dy) {
    HomeLayout l;
    const int zone = sRow < sCount ? sRows[sRow].home : HOME_NONE;
    const f32 quickY1 = HOME_TOP - HOME_KEY_H / 2.0f, quickY2 = quickY1 - HOME_KEY_H - HOME_KEY_GAP;
    int to = -1;
    f32 x, y;
    if (sCount <= 0 || sRow >= sCount) {
        return 0;
    }
    homeLayout(sRows, sCount, &l);
    x = sRow < HOME_MAX ? l.r[sRow].x : 0.0f;
    y = sRow < HOME_MAX ? l.r[sRow].y : 0.0f;
    if (zone == HOME_GAME || zone == HOME_DEVICE) {
        const int at = homeIndex(sRows, sCount, (int)sRow, zone);
        const int other = zone == HOME_GAME ? HOME_DEVICE : HOME_GAME;
        if (dy != 0) {
            to = at - dy >= 0 ? homeNth(sRows, sCount, zone, at - dy) : -1;
            if (to < 0 && dy > 0) { /* (off its top: the quick key over it, its lower line's; none: the foot's) */
                to = homeNearest(sRows, sCount, &l, HOME_QUICK, x, l.lines == 2 ? quickY2 : quickY1, 1);
                to = to < 0 ? homeNearest(sRows, sCount, &l, HOME_FOOT, x, 0.0f, 0) : to;
            } else if (to < 0) { /* (off its end: the foot's key under it; none: the quick keys') */
                to = homeNearest(sRows, sCount, &l, HOME_FOOT, x, 0.0f, 0);
                to = to < 0 ? homeNearest(sRows, sCount, &l, HOME_QUICK, x, quickY1, 1) : to;
            }
        } else if ((dx > 0) == (zone == HOME_GAME)) {
            to = homeNth(sRows, sCount, other, at);
            to = to < 0 ? homeNth(sRows, sCount, other, -1) : to; /* (the shorter column's last) */
        }
    } else if (zone == HOME_QUICK || zone == HOME_FOOT) {
        if (dx != 0) {
            const int at = homeIndex(sRows, sCount, (int)sRow, zone);
            to = at + dx >= 0 ? homeNth(sRows, sCount, zone, at + dx) : -1;
        } else if (zone == HOME_QUICK) {
            const int second = l.lines == 2 && fabsf(y - quickY2) < 1.0f;
            if (dy > 0 && second) {
                to = homeNearest(sRows, sCount, &l, HOME_QUICK, x, quickY1, 1);
            } else if (dy > 0) {
                to = homeNearest(sRows, sCount, &l, HOME_FOOT, x, 0.0f, 0);
            } else if (l.lines == 2 && !second) {
                to = homeNearest(sRows, sCount, &l, HOME_QUICK, x, quickY2, 1);
            } else {
                to = homeNth(sRows, sCount, x < 0.0f ? HOME_GAME : HOME_DEVICE, 0);
                to = to < 0 ? homeNth(sRows, sCount, x < 0.0f ? HOME_DEVICE : HOME_GAME, 0) : to;
                to = to < 0 ? homeNearest(sRows, sCount, &l, HOME_FOOT, x, 0.0f, 0) : to;
            }
        } else if (dy > 0) {
            to = homeNth(sRows, sCount, x < 0.0f ? HOME_GAME : HOME_DEVICE, -1);
            to = to < 0 ? homeNth(sRows, sCount, x < 0.0f ? HOME_DEVICE : HOME_GAME, -1) : to;
            to = to < 0 ? homeNearest(sRows, sCount, &l, HOME_QUICK, x, quickY1, 1) : to;
        } else {
            to = homeNearest(sRows, sCount, &l, HOME_QUICK, x, quickY1, 1);
        }
    } else { /* (a row of no place: the first) */
        to = 0;
    }
    if (to < 0 || to >= sCount || to == sRow) {
        return 0;
    }
    sRow = to;
    homeShow(sRows, sCount, to);
    return 1;
}

/* the home's row k: its middle, where a click or a tap takes it (pointer); 0 while it is scrolled out of view */
static int homeAt(int k, f32* gx, f32* gy) {
    HomeLayout l;
    if (k < 0 || k >= sCount || k >= HOME_MAX) {
        return 0;
    }
    homeLayout(sRows, sCount, &l);
    if (!l.r[k].shown) {
        return 0;
    }
    *gx = l.r[k].x;
    *gy = l.r[k].y;
    return 1;
}

/* a category page's row i (1 on: 0 is its heading): its text's top on the book */
static f32 pageRowY(int i) {
    return ROW_TOP - (i < sTop ? i - sTop : slotsBetween(sRows, sTop, i)) * ROW_STEP;
}

/* a category's help: the first few of its settings' names, in the game's encoding */
static void categoryNote(const char* tab, char* out, size_t size) {
    static PortSettingsControl controls[MAX_ROWS];
    const int n = portSettingsControls(controls, MAX_ROWS - 24);
    const int jp = strcmp(PORT_GAME_ID, "G8MJ01") == 0;
    int i, shown = 0, more = 0;
    size_t len = 0;
    out[0] = '\0';
    if (strcmp(tab, "Modes") == 0 || strncmp(tab, "hub:", 4) == 0) { /* the hub's buttons; "hub:<button>": its rows */
        static PortSettingsPageRow page[MAX_ROWS];
        static const char* buttons[MAX_HUB];
        const int m = portSettingsPageRows("Modes", page, MAX_ROWS - 24);
        const int hub = tab[0] == 'M';
        const int count = hub ? hubButtons(page, m, buttons) : m;
        for (i = 0; i < count; i++) {
            const char* name;
            if (hub) {
                name = portModesHubName(buttons[i]);
            } else if (pageRowHidden(&page[i]) || strcmp(hubButton(&page[i]), tab + 4) != 0) {
                continue;
            } else {
                name = page[i].c.label;
            }
            if (shown >= 3) {
                more = 1;
                break;
            }
            if (len < size) {
                len += snprintf(out + len, size - len, "%s%s", shown > 0 ? (jp ? "\x81\x45" : ", ") : "",
                                portTrGame(name));
            }
            shown++;
        }
        if (more && len < size) {
            snprintf(out + len, size - len, "%s", jp ? "\x81\x44\x81\x44\x81\x44" : "...");
        }
        return;
    }
    {
        /* a tab's pages (the layout's groups, as its strip names them): the first few */
        static PortSettingsPageRow page[MAX_ROWS];
        const int m = portSettingsPageRows(tab, page, MAX_ROWS - 24);
        const char* last = NULL;
        for (i = 0; i < m; i++) {
            const char* g = page[i].group;
            if (g == NULL || (last != NULL && strcmp(last, g) == 0) || pageRowHidden(&page[i])) {
                continue;
            }
            last = g;
            if (shown >= 4) {
                more = 1;
                break;
            }
            if (len < size) {
                len += snprintf(out + len, size - len, "%s%s", shown > 0 ? (jp ? "\x81\x45" : ", ") : "",
                                portTrGame(g));
            }
            shown++;
        }
        if (shown > 1 || more) { /* (pages to name: said; one page or none: its first settings instead) */
            if (more && len < size) {
                snprintf(out + len, size - len, "%s", jp ? "\x81\x44\x81\x44\x81\x44" : "...");
            }
            return;
        }
        out[0] = '\0';
        len = 0;
        shown = 0;
    }
    for (i = 0; i < sCatCount; i++) { /* a category with pages: their names */
        if (sCatParent[i] < 0 || strcmp(sCats[sCatParent[i]], tab) != 0) {
            continue;
        }
        if (shown >= 4) {
            more = 1;
            break;
        }
        if (len < size) {
            len += snprintf(out + len, size - len, "%s%s", shown > 0 ? (jp ? "\x81\x45" : ", ") : "",
                            portTrGame(sCats[i]));
        }
        shown++;
    }
    for (i = 0; i < n && !more; i++) {
        if (strcmp(controls[i].tab, tab) != 0) {
            continue;
        }
        if (shown >= 3) {
            more = 1;
            break;
        }
        if (len < size) {
            len += snprintf(out + len, size - len, "%s%s", shown > 0 ? (jp ? "\x81\x45" : ", ") : "",
                            portTrGame(controls[i].label));
        }
        shown++;
    }
    if (more && len < size) {
        snprintf(out + len, size - len, "%s", jp ? "\x81\x44\x81\x44\x81\x44" : "...");
    }
}

/* a button's help: what's in its page (a Modes hub button's, its rows) */
static void buttonNoteMake(const Row* r, char* out, size_t size) {
    char key[96];
    if (r->kind == KIND_GROUP) {
        snprintf(key, sizeof(key), "hub:%s", r->label);
        categoryNote(key, out, size);
    } else if (r->kind == KIND_PAGEKEY) { /* a page's key: the page's first settings' names */
        static PortSettingsPageRow page[MAX_ROWS];
        const int m = portSettingsPageRows(r->tab, page, MAX_ROWS - 24);
        const int jp = strcmp(PORT_GAME_ID, "G8MJ01") == 0;
        int i, shown = 0;
        size_t len = 0;
        out[0] = '\0';
        for (i = 0; i < m && len < size; i++) {
            if (page[i].group == NULL || strcmp(page[i].group, r->label) != 0 || pageRowHidden(&page[i]) ||
                page[i].c.label == NULL || portSettingsInsideOf(page[i].c.tab, page[i].c.label) != NULL) {
                continue;
            }
            if (shown >= 3) {
                snprintf(out + len, size - len, "%s", jp ? "\x81\x44\x81\x44\x81\x44" : "...");
                break;
            }
            len += snprintf(out + len, size - len, "%s%s", shown > 0 ? (jp ? "\x81\x45" : ", ") : "",
                            portTrGame(page[i].c.label));
            shown++;
        }
    } else if (r->kind == KIND_CATEGORY && strcmp(r->label, "Presets") == 0) {
        /* (the setup: what its page does, as the Presets row's note said) */
        snprintf(out, size, "%s",
                 portTrGame("A base, rules and packs: one choice sets every setting that changes play and every "
                            "extra. {A}: change the setup."));
    } else {
        categoryNote(r->label, out, size);
    }
}

/* buttonNoteMake's, kept: it reads the whole settings table, and the help box and speech ask every frame. Made
   again for another button or size, a language, or rows built anew (sRowsGen: a setting changed) */
static void buttonNote(const Row* r, char* out, size_t size) {
    static struct {
        int kind, lang;
        const char *label, *tab;
        size_t size;
        u32 gen;
        char text[600];
    } sKept[4];
    static int sNext;
    const int lang = portTrLanguage();
    int i;
    for (i = 0; i < 4; i++) {
        if (sKept[i].size == size && sKept[i].kind == r->kind && sKept[i].label == r->label &&
            sKept[i].tab == r->tab && sKept[i].gen == sRowsGen && sKept[i].lang == lang) {
            snprintf(out, size, "%s", sKept[i].text);
            return;
        }
    }
    buttonNoteMake(r, out, size);
    i = sNext++ & 3;
    sKept[i].kind = r->kind;
    sKept[i].lang = lang;
    sKept[i].label = r->label;
    sKept[i].tab = r->tab;
    sKept[i].size = size;
    sKept[i].gen = sRowsGen;
    snprintf(sKept[i].text, sizeof(sKept[i].text), "%s", out);
}

/* layout B: a panel's row that is a setting too (buildRows: its control kept on it): its value shown and changed
 * on the row */
static int panelValued(const Row* r) {
    return r->kind == KIND_PANEL && r->c.value != NULL && (r->c.kind == 0 || r->c.kind == 1);
}

/* a panel's row that shows a one-row form's value (Row.vform), changed by left and right as that form's row */
static int panelFormValued(const Row* r) {
    return r->kind == KIND_PANEL && r->vform > 0;
}

/* left (-1) or right (+1) on a panel's row that has a value: its setting's or its form's */
static int panelStep(const Row* r, int dir);

static void valueText(const Row* r, char* out, size_t size) {
    const PortSettingsControl* c = &r->c;
    out[0] = '\0';
    if (sNamesOnly) {
        return; /* (the left page under an open panel: the rows' names alone) */
    }
    if (r->kind == KIND_FORM || panelFormValued(r)) {
        snprintf(out, size, "%s", r->f.valueTr != NULL ? portTrGame(r->f.valueTr) : r->f.value);
    } else if (r->kind == KIND_SECTION) {
        snprintf(out, size, "%s", portTrGame("On the full page"));
    } else if (linkState(r) != NULL) {
        snprintf(out, size, "%s", portTrGame(linkState(r)));
    } else if (r->kind == KIND_RATE) {
        snprintf(out, size, "%s", portTrGame(kRateNames[rateIndex()]));
    } else if (r->kind == 0 || r->kind == 1 || panelValued(r)) {
        const int v = *c->value;
        snprintf(out, size, "%s", v >= 0 && v < c->count && c->choices != NULL && c->choices[v] != NULL ? portTrGame(c->choices[v]) : "?");
    } else if (r->kind == 2) {
        snprintf(out, size, c->format != NULL ? portTrGame(c->format) : "%d", *c->value);
    }
    /* '<' starts a tag in the game's text: shown as a look-alike */
    for (; *out != '\0'; out++) {
        *out = *out == '<' ? '(' : *out == '>' ? ')' : *out;
    }
}

/* left (-1) or right (+1): the next value, wrapping like the game's own option
 * lists; numbers step and stop at the ends */
int portConsoleAccurateLockedValue(unsigned flags, const int* value); /* console_accurate.cpp */
const char* portConsoleAccurateWhy(const char* key, const int* value); /* console_accurate.cpp */

/* a row console-accurate mode locks (its value kept, not changeable): why, in English for portTrGame; NULL when
   it isn't locked. Drawn dimmed and said first in its help (review: the Remake icons and Remake models rows
   read "On" in full ink, as if live, under Console-accurate's GameCube look) */
static const char* caLockedWhy(const Row* r) {
    const char* why;
    if (!(r->kind == 0 || r->kind == 1 || r->kind == 2 || panelValued(r))) {
        return NULL;
    }
    if (!portConsoleAccurateLockedValue(r->c.flags, r->c.value)) {
        /* (the other reasons a row can't change now, gameplus.cpp's: dimmed and said the same way; Vivian's lines
           as in the remake without a linked remake, GitHub #99) */
        return portSettingWhyLocked(r->c.value);
    }
    why = portConsoleAccurateWhy(NULL, r->c.value);
    return why != NULL ? why : "Console-accurate mode is on: rules that change play stay as the original's.";
}

static int change(const Row* r, int dir);

static int panelStep(const Row* r, int dir) {
    if (panelFormValued(r)) {
        sMessage = formAct(r->vform - 1, r->f.id, dir);
        sMessageN++;
        return 1;
    }
    return change(r, dir);
}

static int change(const Row* r, int dir) {
    static Row own; /* (a panel's row that is a setting: changed as that setting's own row) */
    PortSettings* s = portSettings();
    const PortSettingsControl* c;
    int v;
    if (panelValued(r)) {
        own = *r;
        own.kind = r->c.kind;
        r = &own;
    }
    c = &r->c;
    if ((r->kind == 0 || r->kind == 1 || r->kind == 2) && portConsoleAccurateLockedValue(c->flags, c->value)) {
        /* console-accurate mode keeps it at the original's: said, with the buzzer (it was silent) */
        sMessage = portConsoleAccurateWhy(NULL, c->value) != NULL
                       ? portConsoleAccurateWhy(NULL, c->value) /* (the remake look's rows) */
                       : "Console-accurate mode is on: rules that change play stay as the original's.";
        sMessageN++;
        psndSFXOn((const char*)0x20014);
        return 0;
    }
    if ((r->kind == 0 || r->kind == 1 || r->kind == 2) && portSettingWhyLocked(c->value) != NULL) {
        sMessage = portSettingWhyLocked(c->value); /* (Play as with Brothers mode on) */
        sMessageN++;
        psndSFXOn((const char*)0x20014);
        return 0;
    }
    switch (r->kind) {
        case KIND_RATE:
            snprintf(s->framerate, sizeof(s->framerate), "%s", kRates[(rateIndex() + dir + RATE_COUNT) % RATE_COUNT]);
            break;
        case 0:
        case 1: {
            /* (a phone's memory: the choices above what it can hold are passed over, and said why) */
            const char* why = NULL;
            const int maxOk = r->kind == 1 ? portSettingChoiceMax(c->value, &why) : -1;
            const int count = maxOk >= 0 && maxOk < c->count - 1 ? maxOk + 1 : c->count;
            /* (and past a value this build can't use: the menu language's Japanese outside the JP release) */
            {
                int tries = count;
                v = *c->value;
                do {
                    v = (v + dir + count) % count;
                } while (--tries > 0 && v != *c->value && portSettingChoiceOff(c->value, v) != NULL);
            }
            *c->value = v;
            if (count < c->count && why != NULL) {
                sMessage = why;
                sMessageN++;
            }
            break;
        }
        case 2:
            v = *c->value + dir * c->step;
            v = v < c->min ? c->min : v > c->max ? c->max : v;
            if (v == *c->value) {
                return 0;
            }
            *c->value = v;
            break;
        default:
            return 0;
    }
    portSettingsApply();
    portSettingsSave();
    if (getenv("TTYD_INPUT") != NULL) { /* scripted runs (tests): the row changed from the menu, and to what */
        char shown[96];
        valueText(r, shown, sizeof(shown));
        printf("[pause] set %s: %s (%d)\n", r->label != NULL ? r->label : "?", shown,
               r->kind == KIND_RATE ? rateIndex() : *c->value);
        if (r->kind != KIND_RATE && (c->flags & PORT_SETTING_NEXT_START)) {
            /* (its help says so too: the change waits for Restart now) */
            printf("[pause] %s: applies from the next start\n", r->label != NULL ? r->label : "?");
        }
        fflush(stdout);
    }
    return 1;
}

/* A settings row's control (portSettingsControls', kind 0-2) changed as its row here changes it (change: the same
 * locks and their reasons, the choices a device can't use passed over, applied and saved), for a window that shows
 * the row somewhere else (the Options window, port/src/aurora/pou_aurora.c). dir: -1 or 1. 1 changed; 0 not, and
 * *why (when not NULL) the reason in English for portTrGame, or NULL at a number's end. The Start menu's own
 * help message is left as it was. */
int portPauseSettingsRowChange(const struct PortSettingsControl* c, int dir, const char** why) {
    const char* const wasMessage = sMessage;
    const int wasN = sMessageN;
    Row r;
    int changed;
    if (why != NULL) {
        *why = NULL;
    }
    if (c == NULL || c->value == NULL || c->kind < 0 || c->kind > 2) {
        return 0;
    }
    memset(&r, 0, sizeof(r));
    r.form = -1;
    r.kind = c->kind;
    r.label = c->label;
    r.c = *c;
    sMessage = NULL;
    changed = change(&r, dir);
    if (why != NULL) {
        *why = sMessage;
    }
    sMessage = wasMessage;
    sMessageN = wasN;
    return changed;
}

/* a two-byte letter's first byte: the JP release's Shift-JIS, or Paper Cut's own letters (Russian, Korean,
 * Chinese... font_ext.h) on any release; never cut in half (a line measured up to a lone first byte drew it as
 * the font's replacement). Its columns: portTextCharCols (a Russian letter one, a Chinese one two) */
static int sjisLead(unsigned char c) {
    return portTextLead(c);
}

/* Chinese and Japanese of Paper Cut's own (font_ext.h) have no spaces: a line may break between two of their
   letters and between one and a Latin word, never before closing punctuation (。，、」）. , ! ?...) nor after
   opening ( (「《“). Before, a run of Hanzi was one word: cut anywhere when longer than a line ("带mes /
   sages") and moved down whole after a Latin name (r64_fonts2). Hangul isn't in it (Korean is spaced like
   English); the JP release's Shift-JIS keeps its own rule (the ・ ： ） breaks below). */
static int extCjkCodepoint(unsigned cp) {
    return (cp >= 0x2E80 && cp <= 0x30FF) || (cp >= 0x31F0 && cp <= 0x31FF) || (cp >= 0x3400 && cp <= 0x4DBF) ||
           (cp >= 0x4E00 && cp <= 0x9FFF) || (cp >= 0xF900 && cp <= 0xFAFF) || (cp >= 0xFE30 && cp <= 0xFE4F) ||
           (cp >= 0xFF00 && cp <= 0xFF60) || (cp >= 0xFFE0 && cp <= 0xFFE6);
}

static int extCjkNoBreakBefore(const char* p) {
    static const unsigned kClose[] = {0x2019, 0x201D, 0x2026, 0x00B7, 0x3001, 0x3002, 0x3009, 0x300B, 0x300D,
                                      0x300F, 0x3011, 0x3015, 0x3017, 0x3019, 0x301B, 0x301E, 0x301F, 0x30FC,
                                      0x30FB, 0x3005, 0xFF01, 0xFF09, 0xFF0C, 0xFF0E, 0xFF1A, 0xFF1B, 0xFF1F,
                                      0xFF3D, 0xFF5D, 0xFF05};
    const unsigned cp = portTextExtCodepoint(p);
    size_t i;
    if (cp == 0) {
        return *p != '\0' && strchr(".,;:!?)]%'\"", *p) != NULL;
    }
    for (i = 0; i < sizeof(kClose) / sizeof(kClose[0]); i++) {
        if (cp == kClose[i]) {
            return 1;
        }
    }
    return 0;
}

static int extCjkNoBreakAfter(const char* p) {
    static const unsigned kOpen[] = {0x2018, 0x201C, 0x3008, 0x300A, 0x300C, 0x300E, 0x3010,
                                     0x3014, 0x3016, 0x3018, 0x301A, 0x301D, 0xFF08, 0xFF3B};
    const unsigned cp = portTextExtCodepoint(p);
    size_t i;
    if (cp == 0) {
        return *p == '(' || *p == '[';
    }
    for (i = 0; i < sizeof(kOpen) / sizeof(kOpen[0]); i++) {
        if (cp == kOpen[i]) {
            return 1;
        }
    }
    return 0;
}

/* a break allowed between the letter at prev and the one at p (neither a space) */
static int extCjkBreakBetween(const char* prev, const char* p) {
    if (extCjkNoBreakBefore(p) || extCjkNoBreakAfter(prev)) {
        return 0;
    }
    return extCjkCodepoint(portTextExtCodepoint(prev)) || extCjkCodepoint(portTextExtCodepoint(p));
}

/* a word's separator: a space, or the full-width space the Japanese text puts
 * between words (as the game's own does); its width in columns, or 0 */
static size_t separator(const char* p) {
    if (*p == ' ') {
        return 1;
    }
    return sjisLead((unsigned char)p[0]) && (unsigned char)p[0] == 0x81 && (unsigned char)p[1] == 0x40 ? 2 : 0;
}

/* lines in a wrapped text (a last break with nothing after it isn't one) */
static size_t wrappedLines(const char* s) {
    size_t lines = s[0] != '\0', n;
    for (n = 0; s[n] != '\0'; n++) {
        lines += s[n] == '\n' && s[n + 1] != '\0';
    }
    return lines;
}

/* the end of the sentence that starts at p: just past its . ! ? (followed by a space or the end; a '.' of an
   initial, title, abbreviation or German ordinal is none: portUiDotInSentence), the JP release's full stop, or
   before a break of the text's own; the text's end when none */
static const char* sentenceEnd(const char* p) {
    const char* const start = p;
    for (; *p != '\0'; p++) {
        if (*p == '\n' || *p == '\f') {
            return p;
        }
        if ((*p == '.' || *p == '!' || *p == '?') && (p[1] == ' ' || p[1] == '\0' || p[1] == '\n' || p[1] == '\f') &&
            !(*p == '.' && p[1] == ' ' && portUiDotInSentence(start, p))) {
            return p + 1;
        }
        if (sjisLead((unsigned char)p[0]) && p[1] != '\0') {
            if ((unsigned char)p[0] == 0x81 && ((unsigned char)p[1] == 0x42 || (unsigned char)p[1] == 0x49 ||
                                                (unsigned char)p[1] == 0x48)) {
                return p + 2; /* (。 ！ ？) */
            }
            p++;
        }
    }
    return p;
}

/* The box shows two lines a page. A text of several pages has its pages end where a sentence ends whenever
   the sentence fits on a page of its own: a page broken in mid-sentence read as cut off ("...in the field and
   in battle (also" on one page, "Audio > Soundtrack)." on the next). Sentences pack two lines a page; one that
   doesn't fit what is left of a page starts the next (that page's second line left empty); one longer than a
   page runs over pages as it must, the next sentence going on from its last line. 1 when the last page starts
   with a sentence (then shown alone, never padded with the line before) */
static int sentencePages(const char* text, char* out, size_t size, int cols) {
    static char page[1024], trial[1024], wrapped[1280];
    size_t n = 0, pageLen = 0;
    int lastWhole = 1, pageWhole = 1;
    const char* p = text;
    page[0] = '\0';
    out[0] = '\0';
#define EMIT(str, pad)                                                                                                 \
    do {                                                                                                               \
        portPauseWrapCols((str), wrapped, sizeof(wrapped), cols);                                                      \
        if (wrappedLines(wrapped) > 0 && n + strlen(wrapped) + 3 < size) {                                             \
            size_t k = strlen(wrapped);                                                                                \
            while (k > 0 && wrapped[k - 1] == '\n') {                                                                  \
                wrapped[--k] = '\0';                                                                                   \
            }                                                                                                          \
            n += (size_t)snprintf(out + n, size - n, "%s%s%s", n > 0 ? "\n" : "", wrapped,                             \
                                  (pad) && wrappedLines(wrapped) % 2 == 1 ? "\n" : "");                                \
        }                                                                                                              \
    } while (0)
    while (*p != '\0') {
        const char* end = sentenceEnd(p);
        const size_t len = (size_t)(end - p);
        size_t lines;
        if (*p == '\f') { /* (a page break of the text's own: the page so far out, what follows a page's start) */
            if (pageLen > 0) {
                EMIT(page, 1);
                page[0] = '\0';
                pageLen = 0;
            }
            pageWhole = lastWhole = 1;
            for (p++; *p == ' ' || *p == '\n'; p++) {
            }
            continue;
        }
        if (len == 0) { /* (a break of the text's own: kept as a line's end) */
            if (pageLen > 0 && pageLen + 1 < sizeof(page)) {
                page[pageLen++] = '\n';
                page[pageLen] = '\0';
            }
            p++;
            continue;
        }
        if (len + pageLen + 2 >= sizeof(trial)) {
            return -1; /* (too long to page: as before) */
        }
        snprintf(trial, sizeof(trial), "%s%s%.*s", page, pageLen > 0 ? " " : "", (int)len, p);
        portPauseWrapCols(trial, wrapped, sizeof(wrapped), cols);
        lines = wrappedLines(wrapped);
        if (lines <= 2) {
            snprintf(page, sizeof(page), "%s", trial);
            pageLen = strlen(page);
        } else if (pageLen > 0) {
            /* (the page as lines: raw, a second line in it made the repeat a page of three, and the box, finding
               a line wider than itself, joined every break and wrapped again, the repeated line in mid-sentence:
               "Screamy and Hayzee, Screamy" for "Screamy and Patty") */
            portPauseWrapCols(page, wrapped, sizeof(wrapped), cols);
            if (!pageWhole && n > 0 && n < size && wrappedLines(wrapped) == 1) {
                /* the last line of a sentence longer than a page, and the next sentence doesn't fit beside it:
                   that line shown with the one before it again, as a page's whole end, never alone on a page
                   (de "Raum." by itself under the hub's help, r60) */
                static char two[512];
                const char* nl = strrchr(out, '\n');
                size_t k = strlen(wrapped);
                while (k > 0 && wrapped[k - 1] == '\n') {
                    wrapped[--k] = '\0';
                }
                snprintf(two, sizeof(two), "%s\n%s", nl != NULL ? nl + 1 : out, wrapped);
                if (n + strlen(two) + 2 < size) {
                    n += (size_t)snprintf(out + n, size - n, "\n%s", two);
                } else {
                    EMIT(page, 1);
                }
            } else {
                EMIT(page, 1); /* (this page ends with its last whole sentence; the sentence starts the next) */
            }
            page[0] = '\0';
            pageLen = 0;
            pageWhole = 1;
            continue;
        } else {
            /* longer than a page alone: its whole pages out, its odd last line the next page's start */
            char* cut;
            size_t keep;
            {
                size_t k = strlen(wrapped);
                while (k > 0 && wrapped[k - 1] == '\n') {
                    wrapped[--k] = '\0';
                }
            }
            cut = strrchr(wrapped, '\n');
            if (lines % 2 == 0 || cut == NULL) {
                n += (size_t)snprintf(out + n, size > n ? size - n : 0, "%s%s", n > 0 ? "\n" : "", wrapped);
                page[0] = '\0';
                pageLen = 0;
            } else {
                *cut = '\0';
                keep = strlen(cut + 1);
                n += (size_t)snprintf(out + n, size > n ? size - n : 0, "%s%s", n > 0 ? "\n" : "", wrapped);
                snprintf(page, sizeof(page), "%.*s", (int)keep, cut + 1);
                pageLen = strlen(page);
                pageWhole = 0;
            }
            if (n >= size) {
                return -1;
            }
        }
        p = end;
        while (*p == ' ') {
            p++;
        }
        if (pageLen == 0) {
            pageWhole = 1;
        }
        lastWhole = pageWhole;
    }
    if (pageLen > 0) {
        EMIT(page, 0);
    }
#undef EMIT
    return lastWhole;
}

/* text in the game's encoding wrapped at about HELP_COLS columns, its '<'
 * made '(' (a tag in the game's text): between words, and inside a word only
 * when it is longer than a line */
void portPauseWrap(const char* text, char* out, size_t size) {
    /* (a '\f' in text: what follows starts a page of its own, sentencePages; plain wrapping reads it as a line's
       end) */
    static char lined[1024];
    const int paged = strchr(text, '\f') != NULL;
    size_t lines = 1, n, lastStart = 0, prevStart = 0;
    int whole = 0;
    snprintf(lined, sizeof(lined), "%s", text);
    for (n = 0; lined[n] != '\0'; n++) {
        if (lined[n] == '\f') {
            lined[n] = '\n';
        }
    }
    portPauseWrapCols(lined, out, size, (int)(HELP_COLS / LARGE)); /* (Large text: fewer, bigger letters a line) */
    /* more than one page: the box draws its R page mark at the lines' right end, so the lines wrap shorter
       (at full width the words ran under the mark: "It's" in the Badge builder's) */
    {
        size_t breaks = 0;
        for (n = 0; out[n] != '\0'; n++) {
            breaks += out[n] == '\n' && out[n + 1] != '\0';
        }
        if (breaks >= 2 || paged) {
            const int cols = (int)((HELP_COLS - HELP_MARK_COLS) / LARGE);
            whole = sentencePages(text, out, size, cols);
            if (whole < 0) {
                portPauseWrapCols(lined, out, size, cols);
                whole = 0;
            }
        }
    }
    /* The box shows two lines a page. An odd count past two left a last page of one line alone ("now."
       under the box's arrows, the note looking cut off): that page shows the two last lines instead,
       the one before the last again above it, so every page reads as a whole (not when that line is a
       sentence of its own: sentencePages). */
    for (n = 0; whole == 0 && out[n] != '\0'; n++) {
        if (out[n] == '\n' && out[n + 1] != '\0') {
            lines++;
            prevStart = lastStart;
            lastStart = n + 1;
        }
    }
    if (lines > 2 && lines % 2 == 1 && n + (lastStart - prevStart) + 1 < size) {
        const size_t dup = lastStart - prevStart; /* the line before the last, with its break */
        memmove(out + lastStart + dup, out + lastStart, n - lastStart + 1);
        memcpy(out + lastStart, out + prevStart, dup);
    }
}

void portPauseWrapCols(const char* text, char* out, size_t size, int cols) {
    const size_t maxCols = (size_t)cols;
    size_t n = 0, line = 0, lineStart = 0;
    size_t prevAt[4] = {0, 0, 0, 0}; /* (where the last letters written start, the latest first) */
    while (*text != '\0' && n + 4 < size) {
        const char* end = text;
        size_t width = 0, sep;
        if (*text == '\n') { /* a break the text has itself */
            out[n++] = '\n';
            line = 0;
            lineStart = n;
            text++;
            continue;
        }
        if ((sep = separator(text)) != 0) {
            const int two = sep == 2;
            text += two ? 2 : 1;
            prevAt[0] = prevAt[1] = prevAt[2] = prevAt[3] = 0; /* (kinsoku moves a word's letters, not a space) */
            if (line > 0 && line + sep <= maxCols && *text != '\0' && *text != '\n') {
                out[n++] = two ? (char)0x81 : ' ';
                if (two) {
                    out[n++] = 0x40;
                }
                line += sep;
            }
            continue;
        }
        /* the word: up to the next separator or break; letters 1 or 2 columns */
        const char* prevLetter = NULL;
        for (;;) {
            while (*end != '\0' && *end != '\n' && separator(end) == 0) {
                const int two = sjisLead((unsigned char)*end) && end[1] != '\0';
                int len, cols;
                if (prevLetter != NULL && end > text && extCjkBreakBetween(prevLetter, end)) {
                    break; /* (a Chinese letter ends or starts a word: extCjkBreakBetween) */
                }
                prevLetter = end;
                if (*end == '{' && (cols = portButtonsGameColumns(end, &len)) >= 0) { /* a button: as it shows */
                    end += len;
                    width += (size_t)cols;
                    continue;
                }
                width += portTextCharCols(end);
                end += two ? 2 : 1;
                /* Japanese: a line may also end after ・ ： ） (a list with no spaces, "A・B・C",
                   breaks between its items, not inside one) */
                if (two && (unsigned char)end[-2] == 0x81 &&
                    ((unsigned char)end[-1] == 0x45 || (unsigned char)end[-1] == 0x46 ||
                     (unsigned char)end[-1] == 0x6A)) {
                    break;
                }
                /* a word's own hyphen between letters ("Level-Aufstiege"): a line may end after it, the next
                   part then going on with no space when it fits (J2: Large text broke "Level-Aufstie|ge") */
                if (!two && end[-1] == '-' && end - 1 > text && isalpha((unsigned char)end[-2]) &&
                    isalpha((unsigned char)*end)) {
                    break;
                }
            }
            /* French puts a space before : ; ! ? ("{A} : copie"): that space never breaks, the mark stays with
               its word (the Scrapbook's help ended a line on "{A}" and began the next with ": copie") */
            if (end > text && *end == ' ' && end[1] != '\0' && strchr(":;!?", end[1]) != NULL) {
                end++;
                width++;
                continue;
            }
            /* "{X}: reset": a label's colon keeps its next word on its line (no line ending in "X:") */
            if (end > text && end[-1] == ':' && *end == ' ' && end[1] != '\0' && end[1] != '\n' && end[1] != ' ') {
                end++;
                width++;
                continue;
            }
            break;
        }
        if (line > 0 && line + width <= maxCols) {
            /* the columns fit, the letters may not (wide ones, a translation's): the line with the word,
               measured in the game's font, kept inside about 15 a column (the help box's 450 at 30) */
            char probe[256];
            const size_t a = n - lineStart, b = (size_t)(end - text);
            size_t i;
            if (a + b < sizeof(probe)) {
                memcpy(probe, out + lineStart, a);
                for (i = 0; i < b; i++) {
                    probe[a + i] = text[i] == '<' ? '(' : text[i] == '>' ? ')' : text[i];
                }
                probe[a + b] = '\0';
                if ((f32)FontGetMessageWidth(probe) > (f32)maxCols * 15.0f) {
                    width = maxCols + 1; /* (a break before it, below) */
                }
            }
        }
        if (line > 0 && line + width > maxCols) {
            out[n++] = '\n';
            line = 0;
            lineStart = n;
        }
        while (text < end && n + 4 < size) {
            const int two = sjisLead((unsigned char)*text) && text[1] != '\0';
            int len, cols;
            if (*text == '{' && (cols = portButtonsGameColumns(text, &len)) >= 0 && n + (size_t)len + 4 < size) {
                memcpy(out + n, text, (size_t)len); /* a button whole */
                prevAt[0] = prevAt[1] = prevAt[2] = prevAt[3] = 0; /* (kinsoku moves letters only, never it) */
                n += (size_t)len;
                text += len;
                line += (size_t)cols;
                continue;
            }
            const size_t letterCols = portTextCharCols(text);
            /* a word longer than a line: cut with a hyphen at the line's end when it is a letter of the plain
               alphabet's after another ("Spielstand-|dateien", not "Spielstanddat|eien" bare); the hyphen's
               column kept free for it */
            const int hyphen = !two && line > 1 && n > lineStart && isalpha((unsigned char)out[n - 1]) &&
                               isalpha((unsigned char)*text) && text + 1 < end;
            if (line + letterCols + (hyphen ? 1u : 0u) > maxCols && line > 0) {
                if (hyphen) {
                    out[n++] = '-';
                }
                /* (kinsoku: no line starts with ー, a small kana or a closing mark: the letters before it go down
                   with it, back to one a line may start with, "スタートメ|ニュー" not "スタートメニュ|ー" nor
                   "スタートメニ|ュー"; J2 r60_eja 175%, ccfull_74d0ebf44_ja uis20_tag_ja_175) */
                size_t down = 0;
                int k;
                for (k = 0; !hyphen && portTextNoLineStart(text) && k < 4 && prevAt[k] > lineStart; k++) {
                    if (!portTextNoLineStart(out + prevAt[k])) {
                        down = prevAt[k];
                        break;
                    }
                }
                if (down > 0) {
                    size_t i;
                    memmove(out + down + 1, out + down, n - down);
                    out[down] = '\n';
                    n++;
                    lineStart = down + 1;
                    line = 0;
                    for (i = lineStart; i < n; i += (size_t)portTextCharLen(out + i)) {
                        line += portTextCharCols(out + i);
                    }
                    for (k = 0; k < 4; k++) {
                        prevAt[k] = prevAt[k] >= down ? prevAt[k] + 1 : 0; /* (moved down with them) */
                    }
                } else {
                    out[n++] = '\n';
                    line = 0;
                    lineStart = n;
                }
            }
            prevAt[3] = prevAt[2];
            prevAt[2] = prevAt[1];
            prevAt[1] = prevAt[0];
            prevAt[0] = n;
            out[n++] = *text == '<' ? '(' : *text == '>' ? ')' : *text;
            if (two) {
                out[n++] = text[1];
            }
            text += two ? 2 : 1;
            line += letterCols;
        }
    }
    out[n] = '\0';
}

int portPauseWrapLines(const char* text, float w, float s, char lines[][PORT_PAUSE_WRAP_LINE], int max) {
    const char* p = text != NULL ? text : "";
    int count = 0;
    while (*p != '\0' && count < max) {
        char* line = lines[count];
        const int last = count == max - 1;
        size_t n = 0, brk = 0;
        const char* resume = NULL;
        const char* prev = p; /* (the letter before p in this line, once n > 0) */
        const char* back[4] = {NULL, NULL, NULL, NULL}; /* (the letters before p in this line, the nearest first) */
        line[0] = '\0';
        for (;;) {
            size_t len, sep;
            if (*p == '\0') {
                break;
            }
            if (*p == '\n' && !last) {
                p++;
                break;
            }
            len = sjisLead((unsigned char)*p) && p[1] != '\0' ? 2 : 1;
            if (n + len >= PORT_PAUSE_WRAP_LINE) {
                break; /* (a line this long: the rest on the next) */
            }
            /* (never before a button picture: it stays with its words, not alone on the next line with its ".") */
            if ((sep = separator(p)) != 0 && n > 0 && p[sep] != '{') {
                brk = n; /* the line can end before this space */
                resume = p + sep;
            } else if (sep == 0 && n > 0 && *p != '\n' && separator(prev) == 0 && extCjkBreakBetween(prev, p) &&
                       !portTextNoLineStart(p)) {
                brk = n; /* or before this letter: Chinese (extCjkBreakBetween) */
                resume = p;
            }
            if (n > 0) {
                back[3] = back[2];
                back[2] = back[1];
                back[1] = back[0];
                back[0] = prev;
            }
            prev = p;
            memcpy(line + n, p, len);
            if (*p == '\n') {
                line[n] = ' '; /* (the last line: its breaks as spaces, every word kept) */
            }
            line[n + len] = '\0';
            if (!last && n > 0 && (f32)FontGetMessageWidth(line) * s > w) {
                const char* down = NULL; /* (the letter the next line starts with, kinsoku's) */
                int k;
                /* (kinsoku: never a line starting with ー, a small kana or a closing mark: the letters before it
                   go down too, back to one a line may start with: "スタートメ|ニュー", not "スタートメニ|ュー",
                   whose ュ began the line as ー had; J2 r60_eja, ccfull_74d0ebf44_ja uis20_tag_ja_175) */
                for (k = 0; brk == 0 && portTextNoLineStart(p) && k < 4 && back[k] != NULL; k++) {
                    if ((size_t)(p - back[k]) >= n) {
                        break; /* (the line's first letter: nothing would stay on it) */
                    }
                    if (!portTextNoLineStart(back[k])) {
                        down = back[k];
                        break;
                    }
                }
                if (brk > 0) {
                    line[brk] = '\0';
                    p = resume;
                } else if (down != NULL) {
                    line[n - (size_t)(p - down)] = '\0';
                    p = down;
                } else {
                    line[n] = '\0'; /* a word longer than the line: broken inside it */
                }
                break;
            }
            n += len;
            p += len;
        }
        count++;
    }
    return count;
}

/* each frame of the help box (win_root.c's winMsgMain) on the port's tabs: a
 * note longer than the box's two lines turns its page by itself every few
 * seconds, back to the first after the last (the C-stick still turns it at
 * once, and the wait starts again); each menu its own (the second screen's) */
void portPauseHelpTurn(WindowWork* wp) {
    static const char* sMsg[2];
    static s32 sLine[2];
    static int sWait[2];
    const int k = gPortCompanionMenu != 0;
    if (wp->msg != sMsg[k] || wp->msgLine != sLine[k]) { /* another note, or the C-stick */
        sMsg[k] = wp->msg;
        sLine[k] = wp->msgLine;
        sWait[k] = 0;
        return;
    }
    if (wp->msgLines <= 2 || ++sWait[k] < FPS_FRAMES(210)) {
        return;
    }
    wp->msgLine = wp->msgLine / 2 < (wp->msgLines + 1) / 2 - 1 ? wp->msgLine + 2 : 0;
    sLine[k] = wp->msgLine;
    sWait[k] = 0;
}

/* the help box shows the row's note (winMsgEntry keeps the text while the tag
 * is the same, so each row has its own tag) and the hand points at the row */
#define TAG_ROWS 64
static int headOf(const Row* rows, int i);
static int headTagged(const Row* rows, int count, int h);
static void pointAt(WindowWork* wp) {
    /* (one tag a page's row: each page's rows are its own) */
    static char tags[MAX_CATS + 1 + MAX_HUB][TAG_ROWS][28];
    const Row* r = &sRows[sRow];
    const int page = isModes(sCat) && sGroup >= 0 ? MAX_CATS + 1 + sGroup : sCat + 1; /* (a hub button's its own) */
    char* tag = tags[page][sRow % TAG_ROWS];
    char text[1024];
    char note[160]; /* (the Experimental note, after the row's help) */
    if (tag[0] == '\0') {
        snprintf(tag, sizeof(tags[0][0]), "pc_menu_settings_%d_%d", page, (int)(sRow % TAG_ROWS));
    }
    if (sCat < 0) { /* the home: at a column's button's left end, as the Journal's; small on a key's left edge */
        HomeLayout l;
        const int k = sRow < HOME_MAX ? (int)sRow : 0;
        homeShow(sRows, sCount, (int)sRow); /* (the cursor's row in the view: Large text's scrolled columns) */
        homeLayout(sRows, sCount, &l);
        if (r->home == HOME_GAME || r->home == HOME_DEVICE) {
            wp->helpTgtX = l.r[k].x - BANNER_W / 2.0f - 16.0f;
            wp->helpTgtY = l.r[k].y + l.lift;
        } else {
            wp->helpTgtX = l.r[k].x - l.r[k].w / 2.0f + 1.0f;
            wp->helpTgtY = l.r[k].y - 1.0f;
        }
    } else if (buttonsShown()) { /* as the Journal's: the hand at the button's left end */
        f32 bx, by;
        frontShow((int)sRow, sCount, hubShown()); /* (the cursor's row in the view: Large text's scrolled page) */
        frontAt((int)sRow, sCount, hubShown(), &bx, &by);
        wp->helpTgtX = bx - BANNER_W / 2.0f - (r->kind == KIND_GROUP ? 30.0f : 16.0f); /* (clear of a hub button's sticker) */
        wp->helpTgtY = by + frontLift(sCount, hubShown()); /* (with the button, as high as it stands) */
    } else {
        wp->helpTgtX = ROW_X - 24.0f;
        wp->helpTgtY = pageRowY((int)sRow) - 8.0f;
    }
    if (sStrip && stripShown()) {
        /* layout B, the cursor on the strip: the hand at its sub-tab's tab, the help what the strip does */
        static char tags[MAX_SUBS][24];
        f32 mid[MAX_SUBS], width[MAX_SUBS], sx;
        const int cur = stripCur();
        stripLayout(mid, width, &sx);
        /* (a small hand under its middle, pointing up at it (portPauseSettingsDisp turns it): beside it, the tabs
           side by side, it covered the sub-tab before's name, "Brothers and te...", an iPhone) */
        wp->helpTgtX = mid[cur] + 3.0f;
        wp->helpTgtY = STRIP_MID - STRIP_H / 2.0f - 15.0f * STRIP_HAND + 2.0f;
        if (tags[cur][0] == '\0') {
            snprintf(tags[cur], sizeof(tags[cur]), "pc_menu_settings_sub%d", cur);
        }
        snprintf(text, sizeof(text), "%s: %s", portTrGame(sSubTabs->subs[sSub[sCat]].name),
                 portTrGame("{L} and {R} turn these pages from any row; left and right here."));
        portPauseWrap(text, sHelp, sizeof(sHelp));
        winMsgEntry(wp, 0, tags[cur], 0);
        return;
    }
    if (sMessage != NULL) { /* a form's answer */
        static char tagm[32]; /* (winMsgEntry keeps the tag's address) */
        snprintf(tagm, sizeof(tagm), "pc_menu_settings_msg%d", sMessageN);
        portPauseWrap(messageText(), sHelp, sizeof(sHelp));
        winMsgEntry(wp, 0, tagm, 0);
        return;
    }
    if (r->kind == KIND_FORM && sConfirm) {
        /* (armed by a tap or a click: said as one, "{A}" means nothing to a finger) */
        portPauseWrap(portTrGame(sConfirmTap == 2   ? "Click again to confirm."
                                 : sConfirmTap ? "Tap again to confirm."
                                               : "Press {A} again to confirm."), sHelp,
                      sizeof(sHelp));
        winMsgEntry(wp, 0, sConfirmTap == 2   ? "pc_menu_settings_confirm_click"
                           : sConfirmTap ? "pc_menu_settings_confirm_tap"
                                         : "pc_menu_settings_confirm", 0);
        return;
    }
    if (r->kind == KIND_LEAVE && sConfirm) {
        portPauseWrap(portTrGame(sConfirmTap == 2   ? "Click again to leave it."
                                 : sConfirmTap ? "Tap again to leave it."
                                               : "Press {A} again to leave it."), sHelp,
                      sizeof(sHelp));
        winMsgEntry(wp, 0, sConfirmTap == 2   ? "pc_menu_settings_leave_click"
                           : sConfirmTap ? "pc_menu_settings_leave_tap"
                                         : "pc_menu_settings_leave", 0);
        return;
    }
    if (r->kind == KIND_RESTART && sConfirm) {
        /* (a tag of its own: the text changes on the same row) */
        portPauseWrap(portTrGame("Press {A} again to restart."), sHelp, sizeof(sHelp));
        winMsgEntry(wp, 0, "pc_menu_settings_restart", 0);
        return;
    }
    /* an Experimental feature's row (its tag, the "E" pill, beside it or its heading): after the row's own help,
       on a page of its own ('\f', portPauseWrap), the help says what the pill means, alike in every language (on
       a line of its own it shared the first page in es/it, where the row's help is one line, and was on the
       second in en/de/fr, review r64_adfix19). (It came first: in English and German the note's
       two lines filled the box's first page and the row's help waited on the second, read as stale help on the
       Glitz Pit career's Leave row, review r62_adfix17) */
    text[0] = '\0';
    note[0] = '\0';
    if (r->c.experimental || (r->kind != KIND_CATEGORY && r->kind != KIND_GROUP &&
                              headTagged(sRows, sCount, headOf(sRows, (int)sRow)))) {
        /* (where the note can't fit two lines, as at 175% Large text, it ran across pages mid-sentence,
           "Experimental: / still being" ... "tested.": then the word alone, the page's legend beside the pill) */
        char one[256];
        const char* p;
        int lines = 1;
        snprintf(note, sizeof(note), "\f%s", portTrGame(PORT_UI_TAG_HELP));
        portPauseWrapCols(portTrGame(PORT_UI_TAG_HELP), one, sizeof(one),
                          (int)((HELP_COLS - HELP_MARK_COLS) / LARGE)); /* (a note of pages: its narrower lines) */
        for (p = one; *p != '\0'; p++) {
            lines += *p == '\n' && p[1] != '\0';
        }
        if (lines > 2) {
            snprintf(note, sizeof(note), "\f%s.", portTrGame(PORT_UI_TAG_WORD));
        }
    }
    if (r->kind == KIND_CATEGORY || r->kind == KIND_GROUP || r->kind == KIND_PAGEKEY) {
        size_t at;
        buttonNote(r, text, sizeof(text));
        at = strlen(text);
        /* (no note of the button's own: the note alone, without its leading line break) */
        snprintf(text + at, sizeof(text) - at, "%s", at > 0 || note[0] == '\0' ? note : note + 1);
        portPauseWrap(text, sHelp, sizeof(sHelp));
        winMsgEntry(wp, 0, tag, 0);
        return;
    }
    if (caLockedWhy(r) != NULL) { /* (locked by console-accurate mode: why first, on a line of its own) */
        const size_t at = strlen(text);
        snprintf(text + at, sizeof(text) - at, "%s\n", portTrGame(caLockedWhy(r)));
    }
    if (panelValued(r) || panelFormValued(r)) {
        /* (what A does on its row first, on the box's first page: after a long note, Luigi's partners', it waited
           on a later page and the panel went unfound, playtest 3) */
        const size_t at = strlen(text);
        snprintf(text + at, sizeof(text) - at, "%s\n", portTrGame("{A}: more options."));
    }
    {
        const size_t at = strlen(text);
        /* (a form's note made in the menu language already, a count or a name in it: as it is, not looked up) */
        const int made = r->kind == KIND_FORM && (r->f.flags & PORT_PAUSE_ROW_NOTE_MADE) && r->c.note != NULL;
        snprintf(text + at, sizeof(text) - at, "%s",
                 made ? portUiGameTextMade(r->c.note) : portTrGame(r->c.note != NULL ? r->c.note : r->label));
    }
    if (r->kind >= 0 && r->kind <= 2 && (r->c.flags & PORT_SETTING_NEXT_START)) {
        /* applies from the next start: why it can't apply while playing (restart.h), and how to get there now */
        const char* why = portRestartWhy(r->c.value);
        size_t len = strlen(text);
        if (why != NULL) {
            snprintf(text + len, sizeof(text) - len, "\n%s ", portTrGame(why));
            len = strlen(text);
        } else {
            snprintf(text + len, sizeof(text) - len, "\n");
            len = strlen(text);
        }
        snprintf(text + len, sizeof(text) - len, "%s",
                 portTrGame(portRestartSupported() ? "Applies after Restart now." : "Applies when the app reopens."));
    }
    if (r->kind >= 0 && r->kind <= 2 && (r->c.flags & PORT_SETTING_PER_FILE)) {
        /* kept with each save file (Settings per save file): said, so a change between files isn't a surprise; on a
           help page of its own ('\f', portPauseWrap): sideways it ran "Saved with" / "this save file." over two */
        const size_t len = strlen(text);
        snprintf(text + len, sizeof(text) - len, "\f%s", portTrGame("Saved with this save file."));
    }
    {
        /* a mode's tags said (Plan 2 G3): on its first row, the one under its heading where it has one */
        const char* mode = rowModeStart(sRows, (int)sRow);
        char said[256];
        if (mode == NULL && sRow > 0 && sRows[sRow - 1].kind == KIND_SUBHEAD && sRows[sRow - 1].form < 0 &&
            !sRows[sRow - 1].group) {
            mode = rowModeStart(sRows, (int)sRow - 1);
        }
        if (portModeTags(mode, said, sizeof(said), 1, 1) > 0) {
            static const char* sLogged;
            const size_t len = strlen(text);
            snprintf(text + len, sizeof(text) - len, "\n%s", said);
            if (sLogged != mode) { /* (the tests' line: each mode's tags once as the cursor comes to it) */
                char words[96];
                sLogged = mode;
                portModeTags(mode, words, sizeof(words), 0, 0);
                printf("[pause] mode tags '%s': %s\n", mode, words);
                fflush(stdout);
            }
        }
    }
    {
        const size_t len = strlen(text);
        snprintf(text + len, sizeof(text) - len, "%s", note);
    }
    portPauseWrap(text, sHelp, sizeof(sHelp));
    winMsgEntry(wp, 0, tag, 0);
}

/* a category page's view: VISIBLE rows from sTop (1 on), the cursor in it */
static void follow(void) {
    if (sTop < 1) {
        sTop = 1;
    }
    if (sRow < sTop) {
        sTop = sRow < 1 ? 1 : sRow;
    }
    while (sTop < sRow && !inView(sRows, sTop, sRow)) { /* (a two-line row: a line more) */
        sTop++;
    }
}

static void move(int dir) {
    int tries = 0;
    if (sCount <= 0) {
        return;
    }
    do {
        sRow = (sRow + dir + sCount) % sCount;
    } while (!selectable(sRows[sRow].kind) && ++tries < sCount); /* (a page with nothing to pick: once round) */
    if (!buttonsShown()) {
        follow();
    }
}

/* the front page, left or right: the button beside it in the other column
 * (the column's last when that one is shorter); FALSE at the edge */
static int across(int dir) {
    const int rows = frontRows(sCount);
    int to = (int)sRow + dir * rows;
    if (dir > 0 && sRow < rows && to >= sCount) {
        to = sCount - 1;
    }
    if (to < 0 || to >= sCount || to == sRow) {
        return 0;
    }
    sRow = to;
    return 1;
}

static int sBarHeld; /* a click or tap went down on the cursor's number's bar: a drag (3) moves it there */

/* a click or tap (1) or a drag (3) at gx on the cursor's number: - and + step it, the bar sets it there */
static void sliderPoint(const Row* r, f32 gx, int kind) {
    const PortSettingsControl* c = &r->c;
    const int step = c->step > 0 ? c->step : 1;
    int dir;
    if (kind == 1 && gx < BAR_X0 + BAR_PAD) {
        dir = -1;
    } else if (kind == 1 && gx > VALUE_X - BAR_PAD) {
        dir = 1;
    } else {
        f32 t = (gx - (BAR_X0 + BAR_PAD + BAR_IN)) / (VALUE_X - BAR_X0 - 2.0f * (BAR_PAD + BAR_IN));
        int v;
        t = t < 0.0f ? 0.0f : t > 1.0f ? 1.0f : t;
        v = c->min + (int)(t * (f32)(c->max - c->min) / (f32)step + 0.5f) * step;
        dir = (v - *c->value) / step;
    }
    sBarHeld = 1;
    if (kind == 3) {
        portMenuDragTake(); /* (the finger's drag is the bar's: its lift no swipe step too, menu_tap.h) */
    }
    if (dir != 0 && change(r, dir)) {
        psndSFXOn((const char*)0x20005);
    }
}

/* the mouse and touch (port/include/port/menu_tap.h), as on the Journal's
 * lists: the button or row under the pointer is selected; a click on the
 * selected one is A */
static int pointer(void) {
    static HomeLayout home; /* (the home's places this frame: static, a big one for the stack) */
    f32 gx, gy, bx, by;
    const int kind = portMenuPoint(&gx, &gy);
    int i;
    if (kind == 0 || (sSlide > 0.05f && sSlide < 0.95f) || (sSide > 0.05f && sSide < 0.95f)) {
        return 0;
    }
    if (kind == 3 && sBarHeld && !buttonsShown() && sRow < sCount && sRows[sRow].kind == 2) {
        sliderPoint(&sRows[sRow], gx, kind); /* (the drag along the bar keeps it, wherever it wanders up or down) */
        return 0;
    }
    if (kind != 3) {
        sBarHeld = 0;
    }
    if (stripShown()) {
        /* layout B: a click or tap on the strip's tab turns to its page; a finger (or the mouse held) gone down on
           the rows and drawn sideways a good way is a swipe: the next page (to the left) or the one before */
        const int at = stripAt(gx, gy);
        if (kind == 1 && at >= 0) {
            sSwipeOn = 0;
            if (!subGo(at, portMenuPointMouse() ? "click" : "tap") && sStrip == 0) {
                psndSFXOn((const char*)0x20005); /* (its own: the cursor to the strip) */
            }
            sStrip = 1;
            sStripActed = 1;
            return 0;
        }
        if (kind == 2 && at >= 0) {
            return 0; /* (the mouse over the strip: the wheel's there, the rows' cursor stays) */
        }
        if (kind == 1) {
            sSwipeOn = 1;
            sSwipeX = gx;
            sSwipeY = gy;
        } else if (kind == 3 && sSwipeOn && !sBarHeld && fabsf(gx - sSwipeX) >= 80.0f &&
                   fabsf(gx - sSwipeX) > 2.0f * fabsf(gy - sSwipeY)) {
            sSwipeOn = 0;
            portMenuDragTake();
            subStep(gx < sSwipeX ? 1 : -1, "swipe");
            sStripActed = 1;
            return 0;
        } else if (kind == 2) {
            sSwipeOn = 0;
        }
    }
    if (sCat < 0) {
        homeLayout(sRows, sCount, &home);
    }
    if (splitOpen() && kind == 1 && gx < -8.0f && gx >= BOOK_X && gy <= BOOK_TOP - 8.0f &&
        gy >= BOOK_TOP - 8.0f - BOOK_PAGE_H) {
        /* the two-page view, a panel open: a click or tap on the left page is B (back to the list), on the row
           it touched */
        int at = -1;
        sPanel = NULL;
        sCount = 0;
        sRow = sPanelRow;
        sTop = sPanelTop;
        build();
        follow();
        for (i = 0; i < sCount; i++) {
            const f32 y = pageRowY(i) - 8.0f;
            if (selectable(sRows[i].kind) && inView(sRows, sTop, i) && gy <= y + ROW_STEP / 2.0f &&
                gy > y - ROW_STEP / 2.0f - (rowSlots(&sRows[i]) - 1) * ROW_STEP) {
                at = i;
            }
        }
        if (at >= 0) {
            sRow = at;
        }
        psndSFXOn((const char*)0x20013);
        printf("[book] back to the list by a %s on the left page\n", portMenuPointMouse() ? "click" : "tap");
        fflush(stdout);
        return 0;
    }
    if (splitList() && kind == 1 && !sStrip && gx > 8.0f && gx <= BOOK_X + BOOK_W && gy <= BOOK_TOP - 8.0f &&
        gy >= BOOK_TOP - 8.0f - BOOK_PAGE_H && sRow < sCount && sRows[sRow].kind == KIND_PANEL) {
        return 1; /* (a click or tap on the right page's preview: into it, as A) */
    }
    for (i = 0; i < sCount; i++) {
        if (!selectable(sRows[i].kind)) {
            continue;
        }
        if (sCat < 0) { /* the home: a key, or a column's row's band */
            const HomeRect* hr = &home.r[i < HOME_MAX ? i : 0];
            if (i >= HOME_MAX || !hr->shown || gx < hr->x - hr->w / 2.0f || gx > hr->x + hr->w / 2.0f ||
                gy > hr->y + hr->h / 2.0f || gy <= hr->y - hr->h / 2.0f) {
                continue;
            }
        } else if (buttonsShown()) {
            if (!frontInView(i, sCount, hubShown())) {
                continue; /* (scrolled away under the help box's rise) */
            }
            frontAt(i, sCount, hubShown(), &bx, &by);
            if (gx < bx - BANNER_W / 2.0f || gx > bx + BANNER_W / 2.0f || gy > by + 16.0f || gy <= by - 16.0f) {
                continue;
            }
        } else {
            const f32 y = pageRowY(i) - 8.0f; /* (the row's middle: the text hangs from its y) */
            if (!inView(sRows, sTop, i) || gx < ROW_X - 16.0f || gx > VALUE_X + 8.0f || gy > y + ROW_STEP / 2.0f ||
                gy <= y - ROW_STEP / 2.0f - (rowSlots(&sRows[i]) - 1) * ROW_STEP) {
                continue;
            }
        }
        if (i == sRow) {
            if (sStrip) {
                sStrip = 0; /* (from the strip back to its row: the pointer there, nothing done to it yet) */
                return 0;
            }
            if (!buttonsShown() && sRows[i].kind == 2 && kind != 2 && sBarLen > 0.0f && gx >= BAR_X0 - 4.0f) {
                sliderPoint(&sRows[i], gx, kind); /* (on its - , + or bar: never A, which only goes up) */
                return 0;
            }
            if (!buttonsShown() && sCat >= 0 && kind == 1 && (panelValued(&sRows[i]) || panelFormValued(&sRows[i])) &&
                gx >= (ROW_X + VALUE_X) / 2.0f + 24.0f) {
                /* a panel's row that is a setting: a click or tap on its value (the right page) changes it, as A
                   does a plain row's; on its name: A, its options */
                if (panelStep(&sRows[i], 1)) {
                    psndSFXOn((const char*)0x20005);
                }
                return 0;
            }
            return kind == 1;
        }
        sRow = i;
        sStrip = 0;
        psndSFXOn((const char*)0x20005);
        if (kind == 1 && sCat < 0) {
            /* the home's buttons and keys: one tap or click presses it, as a button anywhere (two, the first only
               moving the hand, read on a phone as a button that did nothing; Leave and Restart now still ask) */
            sConfirm = 0;
            sTapMoved = 1;
            return 1;
        }
        if (kind == 1 && (sRows[i].kind == KIND_LEAVE ||
                          (sRows[i].kind == KIND_FORM &&
                           (sRows[i].f.flags & (PORT_PAUSE_ROW_CONFIRM | PORT_PAUSE_ROW_DIM)) != 0))) {
            /* a tap on a row that asks to be sure (a mode's start, Leave), or a dimmed one: as A at once, so the
               first tap asks (or says why not) and the second does it. Three taps once (point, ask, do): on a
               phone the first two looked like a button that did nothing. */
            sConfirm = 0;
            sTapMoved = 1;
            return 1;
        }
        return 0;
    }
    return 0;
}

/* to page cat (-1: the list), each page's cursor and view kept while the menu is open */
static void showPage(int cat) {
    const int toButtons = cat < 0 || isModes(cat) || hasPages(cat);
    if (toButtons && sCat >= 0 && !hubShown()) { /* (drawn as the book goes) */
        memcpy(sOut, sRows, sCount * sizeof(Row));
        sOutCount = sCount;
        sOutRow = sRow;
        sOutTop = sTop;
    }
    sPageRow[sCat + 1] = sRow;
    sPageTop[sCat + 1] = sTop;
    sCat = cat;
    sStrip = 0;
    sPanel = NULL;
    sGroup = -1; /* (the Modes page opens on its hub) */
    sRow = sPageRow[cat + 1] >= 0 ? sPageRow[cat + 1] : toButtons ? 0 : 1;
    sTop = sPageTop[cat + 1];
    sCount = 0; /* (the cursor from this page's own, not the last one's row) */
    sHomeFresh = cat < 0 && sPageRow[0] < 0; /* (the home never shown yet: on its first tab, buildRows) */
    sConfirm = 0;
    /* the Modes page, or a category with pages: the hub's buttons in from the right, no book (a page of
     * the category's: the book over them); back: the front page's in from the left */
    sSlideTo = toButtons ? 0.0f : 1.0f;
    sSideTo = isModes(cat) || hasPages(cat) || parentCat(cat) >= 0 ? 1.0f : 0.0f;
    build();
    if (!buttonsShown()) {
        follow();
    }
}

/* on the Modes page: to hub button g's page (its book up, the hub's buttons down, as a category's
 * page from the front page), or back to the hub (-1); each page's cursor and view kept */
static void showGroup(int g) {
    if (g < 0 && sGroup >= 0) { /* (drawn as the book goes) */
        memcpy(sOut, sRows, sCount * sizeof(Row));
        sOutCount = sCount;
        sOutRow = sRow;
        sOutTop = sTop;
        sGroupRow[sGroup] = sRow;
        sGroupTop[sGroup] = sTop;
        sRow = sPageRow[sCat + 1] >= 0 ? sPageRow[sCat + 1] : 0;
    } else if (g >= 0) {
        sPageRow[sCat + 1] = sRow; /* (the hub's cursor) */
        sRow = sGroupRow[g] >= 0 ? sGroupRow[g] : 1;
        sTop = sGroupTop[g];
    }
    sGroup = g;
    sCount = 0;
    sConfirm = 0;
    sSlideTo = g < 0 ? 0.0f : 1.0f;
    build();
    if (g >= 0) {
        follow();
    }
}

/* the two-page view: the right page's rows for the list's chosen panel (its own page's, as A would open them),
 * built when the hand comes to another row, and again now and then */
static void follow(void);
static void previewBuild(void) {
    const int row = (int)sRow, top = (int)sTop;
    const char* label;
    if (!splitList() || sRow >= sCount || sRows[sRow].kind != KIND_PANEL) {
        sPrevCount = 0;
        sPrevOf = NULL;
        return;
    }
    label = sRows[sRow].label;
    if (sPrevOf == label && sPrevCat == sCat && sPrevSub == stripCur() && sPrevAt == sRowsGen) {
        return;
    }
    sPanel = label;
    sCount = 0;
    sRow = 1;
    sTop = 1;
    build();
    sPrevCount = sCount < SIDE_MAX ? sCount : SIDE_MAX;
    memcpy(sPrev, sRows, (size_t)sPrevCount * sizeof(Row));
    sPanel = NULL;
    sCount = 0;
    sRow = row;
    sTop = top;
    build();
    follow();
    if (sPrevOf != label || sPrevCat != sCat || sPrevSub != stripCur()) {
        printf("[book] right page: %s (%d rows)\n", label, sPrevCount > 0 ? sPrevCount - 1 : 0);
        fflush(stdout);
    }
    sPrevOf = label;
    sPrevCat = sCat;
    sPrevSub = stripCur();
    sPrevAt = sRowsGen;
}

/* layout B: a form's rows alone on the book (a KIND_PANEL row's A), the page's row and view kept for B */
static void panelOpen(const char* label) {
    if (label == NULL) {
        return;
    }
    psndSFXOn((const char*)0x20012);
    if (sPanel == NULL && sCat >= 0 && sCat != sSearchCat && subTabsOn()) {
        /* (the two-page view: the page it is opened from stays on the left page) */
        sLeftCount = sCount < SIDE_MAX ? sCount : SIDE_MAX;
        memcpy(sLeft, sRows, (size_t)sLeftCount * sizeof(Row));
        sLeftRow = (int)sRow;
        sLeftTop = (int)sTop;
        sLeftSubs = sSubTabs;
        sLeftSubN = sSubTabs != NULL ? sSubShownCount : 0;
        memcpy(sLeftSubShown, sSubShown, sizeof(sLeftSubShown));
    } else if (sPanel == NULL) {
        sLeftCount = 0;
    }
    sPanelRow = sRow;
    sPanelTop = sTop;
    sPanel = label;
    sStrip = 0;
    sMessage = NULL;
    sConfirm = 0;
    sCount = 0;
    sRow = 1;
    sTop = 1;
    build();
    follow();
    printf("[pause] panel %s: %d rows\n", label, sCount - 1);
    if (splitOpen() && sPrevOf != label) { /* (a list's preview said it already) */
        printf("[book] right page: %s (%d rows)\n", label, sCount - 1);
    }
    fflush(stdout);
}

/* layout B: to the strip's tab at place `to` (sSubShown's), each sub-tab's cursor and view kept; how: the device,
 * for the tests' line. 1 the page turned. */
static int subGo(int to, const char* how) {
    const int was = stripCur();
    int slots;
    if (!stripShown() || to < 0 || to >= sSubShownCount || to == was) {
        return 0;
    }
    sSubRow[sCat][sSub[sCat]] = sRow;
    sSubTop[sCat][sSub[sCat]] = sTop;
    sSub[sCat] = sSubShown[to];
    sRow = sSubRow[sCat][sSub[sCat]] >= 1 ? sSubRow[sCat][sSub[sCat]] : 1;
    sTop = sSubTop[sCat][sSub[sCat]] >= 1 ? sSubTop[sCat][sSub[sCat]] : 1;
    sCount = 0; /* (the cursor from the sub-tab's own, not the last one's row) */
    sConfirm = 0;
    sMessage = NULL;
    build();
    follow();
    psndSFXOn((const char*)0x20005);
    slots = slotsBetween(sRows, 1, sCount);
    printf("[pause] sub-tab %s (by %s): %d of %d rows' room%s\n", sSubTabs->subs[sSub[sCat]].name, how, slots,
           VISIBLE, slots > VISIBLE ? " (scrolls)" : "");
    fflush(stdout);
    portSpeechMenu(portTrGame(sSubTabs->subs[sSub[sCat]].name));
    return 1;
}

/* tests and the sub-tabs' design ($TTYD_SUBTABS_DUMP): every page's rows as the Start menu builds them now, each
 * with its layout group, kind and lines ("[subtabs-dump] page<TAB>group<TAB>kind<TAB>slots<TAB>label") */
static void subDumpRows(const char* page) {
    int i;
    for (i = 1; i < sCount; i++) {
        const char* label = sRows[i].kind == KIND_FORM && sRows[i].label != NULL && sRows[i].label[0] == '\0'
                                ? sRows[i].f.text
                                : sRows[i].label;
        printf("[subtabs-dump] %s\t%s\t%d\t%d\t%s\n", page, sRowGroup[i] != NULL ? sRowGroup[i] : "-", sRows[i].kind,
               rowSlots(&sRows[i]), label != NULL ? label : "");
    }
}

/* (and each panel's rows on that page, as its A opens them: "[subtabs-dump] panel <page>/<panel>: | row | ... |",
   so a row drawn inside another's panel (portSettingsSetInside) is seen to be reachable, or "(none)") */
static void subDumpPanels(const char* page) {
    const char* panels[32];
    int n = 0, i, k;
    const s32 row = sRow, top = sTop;
    for (i = 1; i < sCount && n < 32; i++) {
        if (sRows[i].kind == KIND_PANEL && sRows[i].label != NULL) {
            panels[n++] = sRows[i].label;
        }
    }
    for (k = 0; k < n; k++) {
        char list[1024];
        int len = 0;
        sPanel = panels[k];
        sCount = 0;
        sRow = 1;
        sTop = 1;
        build();
        list[0] = '\0';
        for (i = 1; i < sCount && len < (int)sizeof(list) - 8; i++) {
            const char* label = sRows[i].kind == KIND_FORM && sRows[i].label != NULL && sRows[i].label[0] == '\0'
                                    ? sRows[i].f.text
                                    : sRows[i].label;
            len += snprintf(list + len, sizeof(list) - (size_t)len, " | %s", label != NULL ? label : "");
        }
        printf("[subtabs-dump] panel %s/%s:%s |\n", page, panels[k], len > 0 ? list : " (none)");
        sPanel = NULL;
        sCount = 0;
        build();
    }
    sRow = row;
    sTop = top;
}

static void subDump(void) {
    int i, g;
    char page[96];
    build();
    for (i = 0; i < sCatCount; i++) {
        if (i == sSearchCat || hasPages(i)) {
            continue;
        }
        showPage(i);
        if (isModes(i)) {
            const int hubs = sHubCount;
            for (g = 0; g < hubs; g++) {
                showGroup(g);
                snprintf(page, sizeof(page), "Modes/%s", sHub[g]);
                subDumpRows(page);
                showGroup(-1);
            }
        } else if (stripShown()) {
            const int subs = sSubShownCount;
            for (g = 0; g < subs; g++) {
                subGo(g, "dump");
                snprintf(page, sizeof(page), "%s/%s", sCats[i], sSubTabs->subs[sSub[i]].name);
                subDumpRows(page);
                subDumpPanels(page);
                printf("[subtabs-dump] room %s: %d of %d%s\n", page, slotsBetween(sRows, 1, sCount), VISIBLE,
                       slotsBetween(sRows, 1, sCount) > VISIBLE ? " OVER" : "");
            }
        } else {
            subDumpRows(sCats[i]);
            subDumpPanels(sCats[i]);
            printf("[subtabs-dump] room %s: %d of %d%s\n", sCats[i], slotsBetween(sRows, 1, sCount), VISIBLE,
                   slotsBetween(sRows, 1, sCount) > VISIBLE ? " OVER" : "");
        }
    }
    showPage(-1);
    printf("[subtabs-dump] done\n");
    fflush(stdout);
}

/* a step along the strip (-1 left, 1 right), round from either end */
/* layout B (on a phone the sub-tab shown first was not the one selected): a page of sub-tabs
 * opens with the cursor on its strip, its sub-tab chosen; left and right pick another, down or A go into its rows.
 * A one-tab page opens on its first row. (A path to a row, tests' and the world's entrances': on that row.) */
static void stripFocusFirst(void) {
    if (stripShown() && sSubShownCount > 1) {
        if (!sStrip) {
            printf("[pause] the strip chosen first (%s)\n", sSubTabs->subs[sSub[sCat]].name);
            fflush(stdout);
        }
        sStrip = 1;
    }
}

static int subStep(int dir, const char* how) {
    if (!stripShown() || sSubShownCount < 2) {
        return 0;
    }
    return subGo((stripCur() + dir + sSubShownCount) % sSubShownCount, how);
}

/* The title's Modes hub: the page and row a start was kept from (opened there again once the mode is over), and
 * the help box's message then */
static int sTitleGroup = -1;
static s32 sTitleRow, sTitleTop;
static const char* sTitleSay;

static void titleKeep(void) {
    sTitleGroup = sGroup;
    sTitleRow = sRow;
    sTitleTop = sTop;
    sMessage = NULL;
    sConfirm = 0;
}

void portPauseSettingsSay(const char* english) {
    sTitleSay = english;
}

static int pauseRowFind(const char* want);

/* the strip's tab named page (English: a layout group's name) turned to; 1 when the page shown has it */
static int subGoNamed(const char* page) {
    int i;
    if (page == NULL || !stripShown()) {
        return 0;
    }
    for (i = 0; i < sSubShownCount; i++) {
        if (strcmp(sSubTabs->subs[sSubShown[i]].name, page) == 0) {
            if (i != stripCur()) {
                subGo(i, "row");
            }
            return 1;
        }
    }
    return 0;
}

/* Where a row is now, by its English label: the category (a tab of the layout) and the page (its group; NULL none)
 * that list it and show it now. modesFirst: the Modes tab looked at first (a mode's own row, not its switch of the
 * same name on another tab). 1 found. */
static int rowHome(const char* label, int modesFirst, int* cat, const char** group) {
    static PortSettingsPageRow page[MAX_ROWS];
    const int modes = catNamed("Modes");
    int pass, c, k;
    for (pass = 0; label != NULL && pass < (modesFirst ? 2 : 1); pass++) {
        for (c = 0; c < sCatCount; c++) {
            int m;
            if (c == sSearchCat || hasPages(c) || (modesFirst && (pass == 0) != (c == modes))) {
                continue;
            }
            m = portSettingsPageRows(sCats[c], page, MAX_ROWS - 24);
            for (k = 0; k < m; k++) {
                if (page[k].c.label != NULL && strcmp(page[k].c.label, label) == 0 && !pageRowHidden(&page[k])) {
                    *cat = c;
                    *group = page[k].group;
                    return 1;
                }
            }
        }
    }
    return 0;
}

/* The Modes hub's buttons from before 0.6.0 (the groups a host in the world, a results screen and a test's path
 * still name) and where each one's rows went: the tab and its page. A row named with the group is looked up by
 * its own label first (rowHome): the eight after-the-story switches are on Extras, the modes of that group on
 * Modes > Story. */
static const struct {
    const char* old;
    const char* tab;
    const char* page;
} kOldModes[] = {
    {"Party games", "Modes", "Party"},     {"Battles", "Modes", "Battles"},
    {"After the story", "Modes", "Story"}, {"Every day", "Modes", "Daily"},
    {"Modes shown", "Modes", "Shown"},     {"Story twists", "Adventure", "Twists"},
    {"Just for fun", "Extras", "Just for fun"},
};

static int oldModes(const char* group) {
    size_t i;
    for (i = 0; group != NULL && i < sizeof(kOldModes) / sizeof(kOldModes[0]); i++) {
        if (strcmp(kOldModes[i].old, group) == 0) {
            return (int)i;
        }
    }
    return -1;
}

/* The title menu's Modes (port/include/port/title_menu.h) and a results screen's: the tab entered straight on the
 * Modes page. Over the title's temporary file that is its hub, the buttons already in place; back from a mode
 * picked there, on the page and the row it was picked on. In a game: the Modes page, its strip chosen. */
void portPauseSettingsOpenModes(void) {
    int cat;
    build();
    if (sCat >= 0 && strcmp(sCats[sCat], "Modes") == 0) {
        return; /* (tests: $TTYD_PAUSE_ROW already opened it on its page and row, portPauseSettingsInit2) */
    }
    cat = catNamed("Modes");
    if (cat < 0) {
        return;
    }
    showPage(cat);
    sSlide = sSlideTo;
    sSide = sSideTo;
    if (isModes(cat)) {
        if (sTitleGroup >= 0 && sTitleGroup < sCount && sRows[sTitleGroup].kind == KIND_GROUP) {
            sRow = sTitleGroup;
            showGroup(sTitleGroup);
            if (sTitleRow >= 0 && sTitleRow < sCount && selectable(sRows[sTitleRow].kind)) {
                sRow = sTitleRow;
                sTop = sTitleTop;
            }
            sSlide = sSlideTo;
            sSide = sSideTo;
        }
    } else {
        stripFocusFirst();
        printf("[s3] modes page: opened on its strip\n");
        fflush(stdout);
    }
    sTitleGroup = -1;
    sMessage = sTitleSay;
    sMessageN++;
    sTitleSay = NULL;
}

/* Modes in the world (port/include/port/world_entrances.h), by the hub's old names: the page that holds group's
 * rows now and the cursor on the row labelled row there (row NULL or not there: the page's first row). The row's
 * own label decides where (rowHome), the old group only when there is no row or it isn't a row of the layout (a
 * form's own line). Over the title's temporary file: the hub, on the button that holds it. 1 the group was found. */
int portPauseSettingsOpenModesAt(const char* group, const char* row) {
    int i;
    const char* button = group != NULL ? portModesHubButton(group) : NULL;
    const int old = oldModes(group);
    if (subTabsOn() && portTitleScope() != PORT_TITLE_TEMP_FILE && !titleNoFile() && group != NULL) {
        const char* page = old >= 0 ? kOldModes[old].page : group;
        const char* rowGroup = NULL;
        int cat, rowCat = -1, found = 0;
        build();
        cat = catMeant(old >= 0 ? kOldModes[old].tab : "Modes");
        if (row != NULL && rowHome(row, 1, &rowCat, &rowGroup)) {
            cat = rowCat;
            page = rowGroup;
        }
        if (cat < 0) {
            cat = catNamed("Modes");
        }
        if (cat >= 0) {
            showPage(cat);
            sSlide = sSlideTo = 1.0f;
            sSide = sSideTo;
            found = subGoNamed(page);
            if (row != NULL) {
                found = pauseRowFind(row) < sCount;
            }
            if (row != NULL && !found && catNamed("Modes") >= 0 && cat != catNamed("Modes")) {
                showPage(catNamed("Modes")); /* (a form's own line: on the Modes page, whichever of its pages) */
                sSlide = sSlideTo = 1.0f;
                sSide = sSideTo;
                found = pauseRowFind(row) < sCount;
            }
        }
        if (!found && row != NULL) {
            printf("[world] the Start menu: '%s' isn't on %s's page\n", row, group);
        }
        sMessage = NULL;
        printf("[world] the Start menu on Modes, %s%s%s\n", group, row != NULL ? ", " : "", row != NULL ? row : "");
        printf("[s3] modes: %s%s%s is on %s/%s\n", group, row != NULL ? "/" : "", row != NULL ? row : "",
               sCat >= 0 ? sCats[sCat] : "-", stripShown() ? sSubTabs->subs[sSub[sCat]].name : "-");
        fflush(stdout);
        return 1;
    }
    portPauseSettingsOpenModes();
    if (!isModes(sCat) || group == NULL) {
        return 0;
    }
    if (sGroup >= 0) {
        showGroup(-1);
    }
    {
        /* (the hub's buttons are the layout's groups: the old group's new page, or the row's own) */
        const char* now = old >= 0 && strcmp(kOldModes[old].tab, "Modes") == 0 ? kOldModes[old].page : NULL;
        const char* rowGroup = NULL;
        int rowCat = -1;
        if (row != NULL && rowHome(row, 1, &rowCat, &rowGroup) && rowCat == sCat && rowGroup != NULL) {
            now = portModesHubButton(rowGroup);
        }
        for (i = 0; i < sCount; i++) {
            if (sRows[i].kind == KIND_GROUP && sRows[i].label != NULL &&
                (strcmp(sRows[i].label, group) == 0 || (button != NULL && strcmp(sRows[i].label, button) == 0) ||
                 (now != NULL && strcmp(sRows[i].label, now) == 0))) {
                sRow = i;
                showGroup(i);
                sSlide = 1.0f;
                sSlideTo = 1.0f;
                sSide = sSideTo;
                if (row != NULL && pauseRowFind(row) >= sCount) {
                    printf("[world] the Start menu: '%s' isn't on %s's page\n", row, group);
                }
                sMessage = NULL;
                printf("[world] the Start menu on Modes, %s%s%s\n", group, row != NULL ? ", " : "",
                       row != NULL ? row : "");
                fflush(stdout);
                return 1;
            }
        }
    }
    printf("[world] the Start menu: no hub button for %s\n", group);
    fflush(stdout);
    return 0;
}

/* A category's page opened from another tab's page (the Multiplayer page's "Multiplayer settings...",
 * pause_online_aurora.c): that page draws and runs this one in its place, and B on it gives -1 to that
 * page (its own list again, never this tab's front page) */
static int sHosted;

int portPauseSettingsOpenOn(WindowWork* wp, const char* cat) {
    int i;
    build();
    for (i = 0; i < sCatCount; i++) {
        /* (the category as named, or an old name's new tab) */
        if (i == catMeant(cat) && sCatParent[i] < 0) {
            sHosted = 1;
            sMessage = NULL;
            showPage(i);
            sSlide = sSlideTo;
            sSide = sSideTo;
            pointAt(wp);
            return 1;
        }
    }
    return 0;
}

void portPauseSettingsCloseHosted(void) {
    if (!sHosted) {
        return;
    }
    sHosted = 0;
    sMessage = NULL;
    sConfirm = 0;
    sBindings = 0;
    portPauseOpenPage(NULL, 0);
    showPage(-1); /* (the Settings tab opens on its front page as ever) */
    sSlide = sSlideTo;
    sSide = sSideTo;
}

/* --- The Start menu's Modes tab (port/include/port/menu3.h) --- */

/* portPauseSettingsModesAt put the cursor on a row before the tab was entered: portPauseSettingsInit2 leaves it
 * there (it would choose the strip) */
static int sModesAtRow;

int portPauseSettingsIsModes(void) {
    return sAsModes;
}

int portPauseSettingsOnModes(void) {
    return !sAsModes && !sHosted && sCat >= 0 && sCat < sCatCount && isModes(sCat) && !titleNoFile() &&
           portMenu3ModesTabShown();
}

void portPauseSettingsTakeAsModes(void) {
    if (!sAsModes) {
        sAsModes = 1;
        printf("[s3] modes tab: lit for the Modes page the Settings tab went to\n");
        fflush(stdout);
    }
}

/* on: the page machinery is the Modes tab's (the Modes page alone, B back to the tab row); off: the Settings
 * tab's again, on its home. Asked as often as win_root.c likes: only a change does anything. */
void portPauseSettingsAsModes(int on) {
    on = on != 0;
    if (on == sAsModes) {
        return;
    }
    sAsModes = on;
    sModesAtRow = 0;
    printf("[s3] modes tab: %s\n", on ? "its page is the Modes strip" : "left, Settings on its home");
    fflush(stdout);
    if (sHosted) {
        return; /* (the Multiplayer page has a category open: its own, till it closes it) */
    }
    sMessage = NULL;
    sConfirm = 0;
    build();
    if (on && catNamed("Modes") >= 0) {
        showPage(catNamed("Modes"));
    } else if (sCat >= 0) {
        showPage(-1);
    }
    sSlide = sSlideTo;
    sSide = sSideTo;
}

/* the Modes page on the strip page named (English: Party, Battles, Runs, Story, Daily, Shown; NULL: as it is) and
 * the cursor on the mode's row labelled row (NULL: the page's strip chosen). 1 when found. */
int portPauseSettingsModesAt(const char* page, const char* row) {
    const char* rowGroup = NULL;
    int cat, rowCat = -1, found = page == NULL && row == NULL, i;
    build();
    cat = catNamed("Modes");
    if (cat < 0) {
        return 0;
    }
    showPage(cat);
    sSlide = sSlideTo;
    sSide = sSideTo;
    sMessage = NULL;
    if (page == NULL && row != NULL && rowHome(row, 1, &rowCat, &rowGroup) && rowCat == cat) {
        page = rowGroup; /* (the row's own page) */
    }
    if (isModes(cat)) { /* the title's hub: the page is its button */
        const char* button = page != NULL ? portModesHubButton(page) : NULL;
        for (i = 0; button != NULL && i < sCount; i++) {
            if (sRows[i].kind == KIND_GROUP && sRows[i].label != NULL && strcmp(sRows[i].label, button) == 0) {
                sRow = i;
                showGroup(i);
                sSlide = sSlideTo = 1.0f;
                sSide = sSideTo;
                found = row == NULL || pauseRowFind(row) < sCount;
                break;
            }
        }
    } else {
        if (page != NULL) {
            found = subGoNamed(page);
        }
        if (row != NULL) {
            found = pauseRowFind(row) < sCount;
            sModesAtRow = found;
        } else {
            stripFocusFirst();
        }
    }
    printf("[s3] modes page: %s%s%s%s\n", page != NULL ? page : "(as it was)", row != NULL ? ", " : "",
           row != NULL ? row : "", found ? "" : " (not found)");
    fflush(stdout);
    return found;
}

void portPauseSettingsInit(WindowWork* wp) {
    int i;
    (void)wp;
    sHosted = 0;
    for (i = 0; i <= MAX_CATS; i++) {
        sPageRow[i] = -1;
        sPageTop[i] = 0;
    }
    for (i = 0; i < MAX_HUB; i++) {
        sGroupRow[i] = -1;
        sGroupTop[i] = 0;
    }
    for (i = 0; i < MAX_CATS; i++) { /* (layout B: each page opens on its first sub-tab, at its top) */
        int k;
        sSub[i] = 0;
        for (k = 0; k < MAX_SUBS; k++) {
            sSubRow[i][k] = -1;
            sSubTop[i][k] = 0;
        }
    }
    sStrip = 0;
    sCat = -1;
    sGroup = -1;
    sSide = sSideTo = 0.0f;
    sBindings = 0;
    /* (a form's answer is the menu it was given in: a start's "The career goes on once the menu is closed." closed
       that menu at once and stayed for the next, the help of whatever row the cursor then opened on, "Leave the
       career" in r62_adfix_b2) */
    sMessage = NULL;
    sConfirm = 0;
    sCount = 0;
    sRow = 0;
    sTop = 0;
    sSlide = sSlideTo = 0.0f;
    sHomeFresh = 1; /* (the home's cursor on its first tab) */
    sHomeFirst = 0;
    /* (the Settings tab's own until win_root.c says Modes' again, portPauseSettingsAsModes: it asks each frame, and
       a change is what puts the Modes page under that tab) */
    sAsModes = 0;
    sModesAtRow = 0;
    build();
}

/* tests ($TTYD_PAUSE_ROW): the row on the page shown by its label or the settings' name for it ("Bindings" finds
 * "Bindings..."), the cursor put on it; its index, or sCount when it isn't there */
static int pauseRowFindHere(const char* want);

/* layout B, tests: the panel a "Modes/<panel>/Row" path names ("Modes/Modes shown/Dungeon master"), searched
 * before anything else; "" none. Set by portPauseSettingsInit2 for its search alone. */
static char sPanelWant[64];

/* the panel labelled sPanelWant, on whichever sub-tab holds it, opened and searched for want; 1 found (the cursor on
 * it), else the page as it was */
static int pauseRowFindInNamedPanel(const char* want) {
    const int was = stripCur();
    const int subs = stripShown() ? sSubShownCount : 1;
    int s, r;
    if (sPanelWant[0] == '\0' || sPanel != NULL || !subTabsOn() || sCat < 0) {
        return 0;
    }
    for (s = 0; s < subs; s++) {
        if (stripShown() && s != stripCur()) {
            subGo(s, "row");
        }
        for (r = 1; r < sCount; r++) {
            if (sRows[r].kind == KIND_PANEL && sRows[r].label != NULL && strcmp(sRows[r].label, sPanelWant) == 0) {
                const int keepRow = r;
                sRow = r;
                panelOpen(sRows[r].label);
                if (pauseRowFindHere(want) < sCount) {
                    return 1;
                }
                sPanel = NULL; /* (the panel named, but not the row in it: closed again) */
                sCount = 0;
                sRow = keepRow;
                sTop = 1;
                build();
                break;
            }
        }
    }
    if (stripShown() && stripCur() != was) {
        subGo(was, "row");
    }
    return 0;
}

static int sFindOpensMode; /* (set by the menu's own path, portPauseSettingsInit2: a mode named opens its page) */
static int pauseRowFind(const char* want) {
    /* layout B: a row on another sub-tab's page turns to it first (the tests' paths name a page and a row); found
       is said by a flag (each page built anew has its own count of rows, the index alone can't say). A path that
       names a panel (Modes shown's checklist: the only place a mode switched off can be turned back on) looks in
       that panel first: the same name as a mode's own row elsewhere must not win, nor a mode off miss */
    int found, i;
    if (pauseRowFindInNamedPanel(want)) {
        return (int)sRow;
    }
    found = pauseRowFindHere(want) < sCount;
    const int was = stripCur();
    for (i = 0; !found && stripShown() && i < sSubShownCount; i++) {
        if (i != was && subGo(i, "row")) {
            found = pauseRowFindHere(want) < sCount;
        }
    }
    if (!found && stripShown() && stripCur() != was) {
        subGo(was, "row"); /* (not there either: back where it was) */
    }
    if (!found && sPanel == NULL && subTabsOn() && sCat >= 0) {
        /* a row inside a form's panel (layout B): that panel opened on it, on whichever sub-tab holds it */
        const int subs = stripShown() ? sSubShownCount : 1;
        int k, s, r;
        for (k = 0; k < subs && !found; k++) {
            /* (the page the path named first: "Modes/Runs/Start a run" is the Roguelike's row on Runs, not the
               row of that name in a panel of an earlier page) */
            s = stripShown() && was >= 0 && was < subs ? (was + k) % subs : k;
            if (stripShown() && s != stripCur()) {
                subGo(s, "row");
            }
            for (r = 1; r < sCount && !found; r++) {
                /* (not Modes shown's: its checklist names every mode, and a mode's own row is wanted) */
                if (sRows[r].kind == KIND_PANEL && strcmp(sRows[r].label, "Modes shown") != 0) {
                    const int keepRow = r;
                    sRow = r;
                    panelOpen(sRows[r].label);
                    found = pauseRowFindHere(want) < sCount;
                    if (!found) {
                        sPanel = NULL;
                        sCount = 0;
                        sRow = keepRow;
                        sTop = 1;
                        build();
                    }
                }
            }
        }
        if (!found && stripShown() && stripCur() != was) {
            subGo(was, "row");
        }
    }
    if (found && sFindOpensMode && sPanel == NULL && sCat >= 0 && sCat < sCatCount &&
        strcmp(sCats[sCat], "Modes") == 0 &&
        sRow < sCount && sRows[sRow].kind == KIND_PANEL && !panelValued(&sRows[sRow]) && sRows[sRow].label != NULL &&
        strcmp(sRows[sRow].label, want) == 0 && portModeIdOfRow(sRows[sRow].label) != NULL) {
        /* a path that names a mode ("Modes/Party/Raid boss": a host in the world, the scenarios from before the
           Modes tab): into the mode's own page, the cursor on its first row, as the mode's rows were reached under
           its name before it had a page. (The path's own log line still names the mode.) */
        panelOpen(sRows[sRow].label);
    }
    return found ? (int)sRow : sCount;
}

static int pauseRowFindHere(const char* want) {
    int i;
    for (i = 0; i < sCount; i++) {
        /* (a form's row with no label of its own shows its text: Chapter select's "Chapter 1" rows, r67_mpfix10's
           "no match for Modes/After the story/Chapter 1") */
        const char* name = sRows[i].kind == KIND_FORM && sRows[i].label != NULL && sRows[i].label[0] == '\0'
                               ? sRows[i].f.text
                               : sRows[i].label;
        if (name != NULL && selectable(sRows[i].kind) &&
            (strcmp(name, want) == 0 ||
             (strncmp(name, want, strlen(want)) == 0 && strcmp(name + strlen(want), "...") == 0))) {
            sRow = i;
            sTop = i - 1 < 1 ? 1 : i - 1;
            if (!buttonsShown()) {
                follow();
            }
            return i;
        }
    }
    /* a form's name heading its rows (a form of more than one row: the shipping raid's "Raid boss" over Quick join
     * ... Play here): its first row. Else the same name elsewhere won (the Box Office's "Raid boss" line, which
     * opens the Playbill: r64_fonts2's mode rows) */
    for (i = 0; i < sCount; i++) {
        if (sRows[i].label != NULL && sRows[i].kind == KIND_SUBHEAD && strcmp(sRows[i].label, want) == 0 &&
            i + 1 < sCount && selectable(sRows[i + 1].kind)) {
            sRow = i + 1;
            sTop = i < 1 ? 1 : i;
            if (!buttonsShown()) {
                follow();
            }
            return i + 1;
        }
    }
    /* a form with no heading of its name, named by its section (the mode's name): its first row ("Quiz party" is
     * "Start a quiz party", "Trophy room" "Visit the trophy room", the Box Office's and This week's first line;
     * before Plan 1 these matched only the mode's switch on Enhancements > Field) */
    for (i = 0; i < sCount; i++) {
        if (sRows[i].form >= 0 && sRows[i].form < sFormCount && selectable(sRows[i].kind) &&
            sForms[sRows[i].form]->section != NULL && strcmp(sForms[sRows[i].form]->section, want) == 0) {
            sRow = i;
            sTop = i - 1 < 1 ? 1 : i - 1;
            if (!buttonsShown()) {
                follow();
            }
            return i;
        }
    }
    return sCount;
}

/* tests (an input script's "dev click row:NAME" or "dev finger row:NAME", port/src/common/flows_pc.c): the middle
 * of the row NAME (its label, as $TTYD_PAUSE_ROW names it) on the page shown, in the game's 2D units, where
 * pointer() takes it; 0 when it isn't in view or a page is still sliding in. "Back": the tab's Back button
 * (backTop) while the tab has the cursor with no form's page or Bindings over it (a test's B by touch, the
 * touch controls hidden over it on a phone held sideways), the Multiplayer page's Multiplayer settings... too */
static u32 sDrawnAt; /* the retrace the page last drew (portPauseSettingsDisp; rows only while it is up) */
static u32 sMainAt;  /* the retrace portPauseSettingsMain last took input with the Back (this screen's menu) */

int portPauseRowAt(const char* want, float* gx, float* gy) {
    int i;
    if (strcmp(want, "Back") == 0) {
        if (portPausePage() != NULL || sBindings || VIGetRetraceCount() - sMainAt > 2u ||
            VIGetRetraceCount() - sDrawnAt > 2u) {
            return 0;
        }
        portFlowsRowCursor(2); /* (a button: one tap presses it) */
        *gx = BACK_RIGHT - BACK_W / 2.0f;
        *gy = backTop() - BACK_H / 2.0f;
        return 1;
    }
    if ((sSlide > 0.05f && sSlide < 0.95f) || (sSide > 0.05f && sSide < 0.95f) ||
        VIGetRetraceCount() - sDrawnAt > 2u) {
        return 0; /* (mid-slide, or not drawn just now: an old page's rows, another tab's place) */
    }
    if (strcmp(want, "book:left") == 0 || strcmp(want, "book:right") == 0) {
        /* the two-page view: the middle of the left page under an open panel (a tap there goes back to the list),
           or of the right page's preview over a list of panels (a tap there goes into it) */
        const int left = want[5] == 'l';
        if (portPausePage() != NULL || sBindings || VIGetRetraceCount() - sMainAt > 2u ||
            !(left ? splitOpen() : splitList())) {
            return 0;
        }
        portFlowsRowCursor(2); /* (one tap does it) */
        *gx = left ? -130.0f : 130.0f;
        *gy = BOOK_TOP - 8.0f - BOOK_PAGE_H / 2.0f;
        return 1;
    }
    if (strncmp(want, "sub:", 4) == 0) {
        /* layout B: the strip's tab of that sub-tab (its English name) */
        f32 mid[MAX_SUBS], width[MAX_SUBS], sx;
        if (!stripShown() || VIGetRetraceCount() - sMainAt > 2u) {
            return 0;
        }
        stripLayout(mid, width, &sx);
        for (i = 0; i < sSubShownCount; i++) {
            if (strcmp(sSubTabs->subs[sSubShown[i]].name, want + 4) == 0) {
                portFlowsRowCursor(2); /* (a button: one tap presses it) */
                *gx = mid[i];
                /* (a finger's touch shows the touch controls and the strip goes down for them as it lands, or the
                   other way: between its two places, on the tab in either) */
                *gy = STRIP_MID;
                return 1;
            }
        }
        return 0;
    }
    if (strcmp(want, "(cursor)") == 0) {
        /* the cursor's row (flows_pc.c: a touch control's A or stick done by a finger where the controls are
           hidden): on a page, its name's side, so a swipe there never reaches its bar; on the front page, its
           button */
        if (portPausePage() != NULL || sBindings || VIGetRetraceCount() - sMainAt > 2u || sRow >= sCount) {
            return 0;
        }
        if (sCat < 0) { /* (the home's key or column button) */
            return homeAt((int)sRow, gx, gy);
        }
        if (buttonsShown()) {
            if (!frontInView(sRow, sCount, hubShown())) {
                return 0;
            }
            frontAt(sRow, sCount, hubShown(), gx, gy);
            return 1;
        }
        if (!inView(sRows, sTop, sRow)) {
            return 0;
        }
        *gx = ROW_X + 60.0f;
        *gy = pageRowY(sRow) - 8.0f;
        return 1;
    }
    for (i = 0; i < sCount; i++) {
        /* (a form's row with no label of its own, a found file's: named by its text) */
        const char* label = sRows[i].label != NULL && sRows[i].label[0] == '\0' && sRows[i].kind == KIND_FORM
                                ? sRows[i].f.text
                                : sRows[i].label;
        /* (the Remake look button also by what it reads now, so a test that names it so finds it only while it
           says that: "Show the GameCube look" with the remake shown, "Show the remake look" with the GameCube's) */
        const int shownLook = sRows[i].kind == KIND_REMAKELOOK &&
                              strcmp(want, portRemakeLookHeld() ? "Show the remake look" : "Show the GameCube look") == 0;
        if (label != NULL && selectable(sRows[i].kind) &&
            (shownLook || strcmp(label, want) == 0 ||
             (strncmp(label, want, strlen(want)) == 0 && strcmp(label + strlen(want), "...") == 0))) {
            if (!buttonsShown() && !inView(sRows, sTop, i)) {
                portFlowsRowAway(i < sTop ? -1 : 1); /* (on the page, out of view: scrolled to first) */
                return 0;
            }
            portFlowsRowCursor(i == sRow && !sStrip);
            if (sCat < 0) { /* (the home: a key, or a column's button, brought into the view first) */
                portFlowsRowCursor(2); /* (a button: one tap presses it, pointer) */
                homeShow(sRows, sCount, i);
                return homeAt(i, gx, gy);
            }
            if (buttonsShown()) { /* (the front page's buttons: a category's, a hub's) */
                if (!frontInView(i, sCount, hubShown())) {
                    frontShow(i, sCount, hubShown()); /* (scrolled away: brought into the view first) */
                }
                frontAt(i, sCount, hubShown(), gx, gy);
                return 1;
            }
            *gx = (ROW_X + VALUE_X) / 2.0f;
            if (panelFormValued(&sRows[i])) {
                /* (a panel's row showing its form's value, Badge presets: on that value, where a click or tap
                   changes it as a plain choice row's does; its name opens the panel) */
                *gx += 48.0f;
            }
            *gy = pageRowY(i) - 8.0f;
            return 1;
        }
    }
    if (!buttonsShown() && subTabsOn() && sCat >= 0 && strncmp(want, "sub:", 4) != 0) {
        /* layout B, tests: a row on another sub-tab or inside a panel of this page: turned to (the page's own
           way, as a player's ZR or the panel's row would), the cursor on that page's first row, then pointed at */
        static int sDepth;
        const s32 wasCount = sCount;
        if (sDepth == 0 && pauseRowFind(want) < sCount) {
            int first = 1, ok;
            while (first < sCount && !selectable(sRows[first].kind)) {
                first++;
            }
            sRow = first;
            sTop = 1;
            follow();
            printf("[pause] row '%s': on another sub-tab or in a panel, turned to it\n", want);
            fflush(stdout);
            sDepth = 1;
            ok = portPauseRowAt(want, gx, gy);
            sDepth = 0;
            return ok;
        }
        (void)wasCount;
    }
    return 0;
}

/* tests ("dev click vrow:NAME", "dev finger vrow:NAME"): the row NAME's value side, where a click or tap changes a
 * panel's row that is a setting too (its name's side opens its rows, as A) */
int portPauseRowValueAt(const char* want, float* gx, float* gy) {
    if (!portPauseRowAt(want, gx, gy)) {
        return 0;
    }
    if (sCat >= 0 && !buttonsShown()) {
        *gx = ((ROW_X + VALUE_X) / 2.0f + 24.0f + VALUE_X + 8.0f) / 2.0f;
    }
    return 1;
}

/* flows_pc.c's "row=NAME": the Settings tab's page up (no page of a form over it) with its cursor on the row
   labelled want (a label-less form row by its text; "Name" also matches "Name..."), so a test walks to a row by
   its name rather than by a count of presses that a new row on the page throws off */
int portPauseCursorRowIs(const char* want) {
    const char* label;
    if (portPausePage() != NULL || sBindings || VIGetRetraceCount() - sMainAt > 2u || sRow < 0 || sRow >= sCount) {
        return 0;
    }
    label = sRows[sRow].label != NULL && sRows[sRow].label[0] == '\0' && sRows[sRow].kind == KIND_FORM
                ? sRows[sRow].f.text
                : sRows[sRow].label;
    return label != NULL && (strcmp(label, want) == 0 || (strncmp(label, want, strlen(want)) == 0 &&
                                                          strcmp(label + strlen(want), "...") == 0));
}

static char sOpenAt[128]; /* portPauseSettingsOpenAt's path, till the tab opens */

void portPauseSettingsOpenAt(const char* path) {
    snprintf(sOpenAt, sizeof(sOpenAt), "%s", path != NULL ? path : "");
}

int portPauseSettingsOpenAtPoll(void) {
    return sOpenAt[0] != '\0';
}

void portPauseSettingsInit2(WindowWork* wp) {
    /* tests: the row chosen first, by its label; "Category/Row": that category's page open on that row;
     * "Modes/Button/Row": the Modes hub's button's page (by its group's name or the button's). Several joined
     * by '|': the first for the tab's first opening, the next for the next (a setting turned on from its row,
     * then the page it shows on: the Journal, the Jukebox), the last for any after */
    static int sOpens;
    static char sWant[256];
    static char sAsked[128];
    const char* want = getenv("TTYD_PAUSE_ROW");
    const char* slash;
    int i;
    if (sOpenAt[0] != '\0') { /* (asked from the field: portPauseSettingsOpenAt) */
        snprintf(sAsked, sizeof(sAsked), "%s", sOpenAt);
        sOpenAt[0] = '\0';
        want = sAsked;
    }
    const char* said = want != NULL ? want : ""; /* (the row asked for, for the log) */
    if (want != NULL && strchr(want, '|') != NULL) {
        const char* p = want;
        for (i = 0; i < sOpens && strchr(p, '|') != NULL; i++) {
            p = strchr(p, '|') + 1;
        }
        snprintf(sWant, sizeof(sWant), "%.*s", (int)(strchr(p, '|') != NULL ? strchr(p, '|') - p : (long)strlen(p)),
                 p);
        want = sWant;
        said = sWant; /* (the log names this opening's path, not all of them joined: a row checks each opening's
                       * landing, r70_setdetail; and a later "Modes/..." path searches Modes first by its own name) */
        sOpens++;
    }
    slash = want != NULL ? strchr(want, '/') : NULL;
    int missed = 0; /* (a category, page or Modes group the path names that isn't there: said and failed, no fallback) */
    sPanelWant[0] = '\0';
    wp->flags |= WIN_FLAG_SUBMENU;
    build();
    if (sAsModes && want == NULL && catNamed("Modes") >= 0 && sCat != catNamed("Modes")) {
        /* the Modes tab entered (portPauseSettingsAsModes): its page is the Modes strip, never the Settings home */
        showPage(catNamed("Modes"));
        sSlide = sSlideTo;
        sSide = sSideTo;
    }
    int noTab = 0; /* (the path's tab is no tab now and no old one the layout knows: the row looked for by its name) */
    if (slash != NULL) {
        /* The path's tab: a tab of the layout; else a name from before 0.6.0's 13 tabs, through the layout's aliases
           (port/include/port/settings.h portSettingsTabAlias), the more exact name first: "Enhancements/Field/Row"
           is where Field's rows went. Every old path still opens its row's page: the row itself is found by its
           label, on that page or, moved again, on any (below). */
        char first[64], second[64], placed[64];
        const char* rest = slash + 1;
        const char* slash2 = strchr(rest, '/');
        int cat;
        snprintf(first, sizeof(first), "%.*s", (int)(slash - want), want);
        second[0] = placed[0] = '\0';
        if (slash2 != NULL) {
            snprintf(second, sizeof(second), "%.*s", (int)(slash2 - rest), rest);
        }
        cat = catNamed(first);
        if (cat < 0) {
            /* (an old tab: where the row is now by its own label, the old page or tab only choosing between rows
               that share one; else where most of the old page's or tab's rows went) */
            PortSettingsPlaceInfo now;
            const char* label = strrchr(rest, '/') != NULL ? strrchr(rest, '/') + 1 : rest;
            if (portSettingsPlaceByLabel(second[0] != '\0' ? second : first, label, &now) && now.tab != NULL) {
                cat = catNamed(now.tab);
                if (cat >= 0 && now.group != NULL) {
                    snprintf(placed, sizeof(placed), "%s", now.group);
                }
            }
            if (cat < 0 && second[0] != '\0') {
                cat = catNamed(portSettingsTabAlias(second));
            }
            if (cat < 0) {
                cat = catNamed(portSettingsTabAlias(first));
            }
        }
        if (cat >= 0) {
            showPage(cat);
            sSlide = sSlideTo;
            sSide = sSideTo;
            if (placed[0] != '\0') {
                subGoNamed(placed); /* (the row's own page first) */
            }
        }
        noTab = cat < 0;
        want = rest;
        /* (found said by a flag: showPage/showGroup rebuild sRows, so the button's index against the new page's
           sCount said "missed" for any page button further down than the page it opened has rows) */
        int found = 0;
        slash = hasPages(sCat) ? strchr(want, '/') : NULL; /* (a category with pages of its own: "Tab/Page/Row") */
        for (i = 0; slash != NULL && i < sCount; i++) {
            if (sRows[i].kind == KIND_CATEGORY && strncmp(sRows[i].label, want, (size_t)(slash - want)) == 0 &&
                sRows[i].label[slash - want] == 0) {
                showPage(sRows[i].cat);
                sSlide = sSlideTo;
                want = slash + 1;
                found = 1;
                break;
            }
        }
        missed |= slash != NULL && !found;
        found = 0;
        slash = !noTab && hubShown() && isModes(sCat) ? strchr(want, '/') : NULL;
        if (slash != NULL) {
            /* the title's hub: its button by the path's name, an old button's by its new page (kOldModes), or the
               button that holds the row now */
            char mid[64];
            const char* now = NULL;
            const char* rowGroup = NULL;
            int rowCat = -1;
            snprintf(mid, sizeof(mid), "%.*s", (int)(slash - want), want);
            if (oldModes(mid) >= 0 && strcmp(kOldModes[oldModes(mid)].tab, "Modes") == 0) {
                now = kOldModes[oldModes(mid)].page;
            }
            if (rowHome(strrchr(want, '/') + 1, 1, &rowCat, &rowGroup) && rowCat == sCat && rowGroup != NULL) {
                now = portModesHubButton(rowGroup);
            }
            for (i = 0; i < sCount; i++) {
                const char* name = portModesHubName(sRows[i].label);
                if (sRows[i].kind == KIND_GROUP &&
                    (strcmp(sRows[i].label, mid) == 0 || (name != NULL && strcmp(name, mid) == 0) ||
                     (now != NULL && strcmp(sRows[i].label, now) == 0))) {
                    sRow = i;
                    showGroup(i);
                    sSlide = 1.0f;
                    want = slash + 1;
                    found = 1;
                    break;
                }
            }
        }
        missed |= slash != NULL && !found;
        if (!noTab && subTabsOn() && sCat >= 0 && !hubShown() && strrchr(want, '/') != NULL) {
            /* "Tab/Page/Row": the tab's page of that name (its strip's tab) turned to. A middle name that is no
               page of this tab: an old page whose rows are on another tab now (the alias: that tab's page), else
               a panel's name ("Modes/Modes shown/Row" is that panel's row: pauseRowFindInNamedPanel), else only
               where the row used to be: the row is found by its label, on whichever of the tab's pages */
            const char* last = strrchr(want, '/');
            const char* mid = last;
            char page[64];
            while (mid > want && mid[-1] != '/') {
                mid--;
            }
            snprintf(page, sizeof(page), "%.*s", (int)(last - mid), mid);
            if (strcmp(sCats[sCat], "Modes") == 0 && strcmp(page, "Shown") == 0) {
                /* "Modes/Shown/<mode>": that mode's switch on the checklist (the Modes shown panel), never the
                   mode's own row on another page */
                subGoNamed(page);
                snprintf(sPanelWant, sizeof(sPanelWant), "%s", "Modes shown");
            } else if (!subGoNamed(page)) {
                PortSettingsPlaceInfo now;
                const int moved = portSettingsPlaceByLabel(page, last + 1, &now) && now.tab != NULL
                                      ? catNamed(now.tab)
                                      : catNamed(portSettingsTabAlias(page));
                if (moved >= 0 && moved != sCat) {
                    showPage(moved);
                    sSlide = sSlideTo;
                    sSide = sSideTo;
                }
                snprintf(sPanelWant, sizeof(sPanelWant), "%s", page);
            }
            want = last + 1;
        }
    }
    sFindOpensMode = 1; /* (the path asked for as the tab opens: a mode's name is its page, the hand in it) */
    i = want != NULL && !missed && !noTab ? pauseRowFind(want) : sCount;
    sFindOpensMode = 0;
    sPanelWant[0] = '\0'; /* (the path's own page alone: the search of every page below, and a later "dev click row:",
                             look the page's own way) */
    if (want != NULL && i >= sCount && !missed) {
        /* (rows move: a Lab's rows live on the Labs page until it graduates, a page splits. The row by its
         * name on any page then, said as such, so a scenario names the row and not where it was) */
        const char* name = strrchr(want, '/') != NULL ? strrchr(want, '/') + 1 : want;
        const int wasCat = sCat, wasGroup = sGroup;
        const s32 wasRow = sRow, wasTop = sTop;
        /* (a path into Modes: the Modes page searched first, so a mode's own row wins over its on/off switch of
           the same name on Enhancements' Field page, mode_switches.cpp: "Modes/Party games/Raid boss" landed on
           that switch, and the scenario's A turned the raid off, r62_fonts1) */
        const int modesFirst = strncmp(said, "Modes/", 6) == 0;
        /* (and in a "Modes/<button>/Row" path, that button's page alone first: the other buttons' pages come after
           every other page, for a mode moved between them. A mode switched off has no row on its button's page,
           and the same name on another one, the Every day playbill's mastery line "Ghost races  - 0/3", took the
           cursor before Enhancements' Field switch the scenario wanted: J1 r71_adfix2 world_mode_ghost_races/
           _puzzles/_raid) */
        const char* gWant = modesFirst ? said + 6 : NULL;
        const char* gEnd = gWant != NULL ? strchr(gWant, '/') : NULL;
        const size_t gLen = gEnd != NULL ? (size_t)(gEnd - gWant) : 0;
        int pass, c = 0, k;
        for (pass = 0, k = 0; k < sCatCount * 3; k++) {
            pass = k / sCatCount;
            c = k % sCatCount;
            /* (the Modes page, a page of sub-tabs or the title's hub: first) */
            const int modesPage = isModes(c) || strcmp(sCats[c], "Modes") == 0;
            if (modesFirst ? (pass == 1) == modesPage || (pass == 2 && (gLen == 0 || subTabsOn())) : pass != 0) {
                continue;
            }
            if (hasPages(c) || c == sSearchCat) {
                continue; /* (its pages are categories of their own: searched as such; the search's results: none) */
            }
            showPage(c);
            sSlide = sSlideTo;
            sSide = sSideTo;
            if (isModes(c)) {
                /* the Modes hub: each button's page (a mode's rows move between its groups too: the settings'
                 * revert, a Lab's tag gone) */
                int groups[32], n = 0, g;
                for (g = 0; g < sCount && n < 32; g++) {
                    if (sRows[g].kind == KIND_GROUP) {
                        groups[n++] = g;
                    }
                }
                i = sCount;
                for (g = 0; g < n; g++) {
                    if (gLen > 0) {
                        const char* label = sRows[groups[g]].label;
                        const char* hub = portModesHubName(label);
                        const int named = (strncmp(label, gWant, gLen) == 0 && label[gLen] == 0) ||
                                          (hub != NULL && strncmp(hub, gWant, gLen) == 0 && hub[gLen] == 0);
                        if (named != (pass == 0)) {
                            continue; /* (pass 0: the named button's page; pass 2: the others) */
                        }
                    }
                    showPage(c);
                    sRow = groups[g];
                    showGroup(groups[g]);
                    sSlide = 1.0f;
                    i = pauseRowFind(name);
                    if (i < sCount) {
                        break;
                    }
                }
                if (i >= sCount && modesFirst && pass == 0) { /* (tests: what the hub had instead, for the scenario's fix) */
                    printf("[pause] row '%s': not on the Modes page; its buttons:", said);
                    for (g = 0; g < sHubCount; g++) {
                        printf(" '%s'", sHub[g]);
                    }
                    printf("\n");
                    if (gLen > 0 && sGroup >= 0) { /* (and the named button's page as built: its rows' names) */
                        printf("[pause] row '%s': the '%s' page's rows:", said, sHub[sGroup]);
                        for (g = 0; g < sCount; g++) {
                            const char* nm = sRows[g].kind == KIND_FORM && sRows[g].label != NULL &&
                                                     sRows[g].label[0] == '\0'
                                                 ? sRows[g].f.text
                                                 : sRows[g].label;
                            printf(" '%s'%s", nm != NULL ? nm : "", selectable(sRows[g].kind) ? "" : "(-)");
                        }
                        printf("\n");
                    }
                }
            } else {
                i = pauseRowFind(name);
            }
            if (i < sCount) {
                printf("[pause] row '%s': found on the %s page\n", said, sCats[c]);
                break;
            }
        }
        if (i >= sCount) { /* (nowhere: the page the path opened, as before) */
            showPage(wasCat);
            if (wasGroup >= 0) {
                sRow = wasGroup;
                showGroup(wasGroup);
            }
            sSlide = wasGroup >= 0 ? 1.0f : sSlideTo;
            sSide = sSideTo;
            sRow = wasRow;
            sTop = wasTop;
            i = sCount;
        }
    }
    if (want != NULL) { /* (tests: a row's label not found is a scenario's mistake or a row gone: said) */
        printf("[pause] row '%s': %s\n", said, i < sCount ? "the cursor on it" : "not found");
        if (i < sCount && sRow < sCount && linkedAs(&sRows[sRow]) != NULL) { /* (named as another place's row) */
            printf("[pause] row '%s' shown as '%s'%s\n", said, rowLabel(&sRows[sRow]),
                   rowOpens(&sRows[sRow]) ? ", its arrow drawn" : "");
        }
        if (i < sCount && strchr(said, '/') != NULL && sRow < sCount) {
            /* where the path's row is now (once a resolve): its tab, its page (the strip's tab; a panel's name
               when it is in one; a hub button's) and its label */
            const Row* r = &sRows[sRow];
            const char* label = r->kind == KIND_FORM && r->label != NULL && r->label[0] == '\0' ? r->f.text : r->label;
            printf("[pause] row path %s -> %s/%s/%s\n", said, sCat >= 0 ? sCats[sCat] : "-",
                   sPanel != NULL                     ? sPanel
                   : stripShown()                     ? sSubTabs->subs[sSub[sCat]].name
                   : isModes(sCat) && sGroup >= 0     ? sHub[sGroup]
                                                      : "-",
                   label != NULL ? label : "");
        }
        if (i >= sCount) {
            /* (testpass fails the row on this: a path matched in another menu language, or a row gone, must not
             * quietly leave the cursor on some other row) */
            printf("[pause_row] no match for %s%s\n", said,
                   missed || noTab ? " (a category, page or group in the path)" : "");
            if (missed && isModes(sCat)) { /* (the Modes hub's buttons as built, for the scenario's fix) */
                int g;
                printf("[pause] row '%s': the Modes page's buttons:", said);
                for (g = 0; g < sHubCount; g++) {
                    printf(" '%s'", sHub[g]);
                }
                printf("\n");
            }
        }
        fflush(stdout);
    }
    if (want == NULL && !sModesAtRow) {
        stripFocusFirst(); /* (the tab opened on a page of sub-tabs: its strip first) */
    }
    sModesAtRow = 0;
    if (sCat < 0 && want == NULL) {
        printf("[s3] home: shown (%d buttons)\n", sCount);
        fflush(stdout);
    }
    pointAt(wp);
}

/* --- Tests: the tab walked through by itself ($TTYD_MENU_CRAWL, port/include/port/menu_crawl.h) --- */

enum { CRAWL_START, CRAWL_FRONT, CRAWL_PAGE, CRAWL_HUB, CRAWL_SUBPAGE, CRAWL_PAGES, CRAWL_DONE };
static struct {
    int phase, next;                        /* the step, and the one after a sub-page */
    int cats[MAX_CATS], catCount, cat;      /* the front page's categories (their rows), the one walked */
    const char* catNames[MAX_CATS];         /* (their English names) */
    char pageNames[MAX_CATS][48];           /* a category's page's: "Enhancements_Field" */
    int groups[MAX_HUB], groupCount, group; /* the Modes hub's buttons, the one walked (-1: the hub) */
    int row, wait, top, shoot, subs;        /* the row walked, frames to wait, the view's top shot, a shot due */
    int versus, bindings;                   /* the page has its row: walked after it */
    char name[96];
} sCw;

static void crawlName(const char* what) {
    char screen[112];
    snprintf(sCw.name, sizeof(sCw.name), "set_%s", what);
    snprintf(screen, sizeof(screen), "Settings/%s", what);
    portTextFitScreen(screen);
}

/* each of a choice row's values measured, as its value is drawn (pageDisp) */
static void crawlChoices(const Row* r) {
    int j;
    if ((r->kind != 0 && r->kind != 1) || r->c.choices == NULL) {
        return;
    }
    for (j = 0; j < r->c.count; j++) {
        /* (as pageDisp lays out the row: the name and the value in the row's room together; a two-line
           row's value alone on its line: below 80% of the room, its letters would be under 0.64) */
        const char* t = rowChoice(r, j);
        const f32 lw = (f32)FontGetMessageWidth(rowLabel(r)) * 0.8f;
        if (rowSlotsFor(r, j) > 1) {
            portTextFit("settings-value", t, (f32)FontGetMessageWidth(t) * 0.8f, VALUE_X - ROW_X - 40.0f, 1);
        } else {
            portTextFit("settings-value", t, lw + (f32)FontGetMessageWidth(t) * 0.8f, VALUE_X - ROW_X - VALUE_GAP, 1);
        }
    }
}

/* the page shown (a category's or a hub button's), a row a step: 1 while going */
static int crawlRows(WindowWork* wp) {
    char shot[128];
    if (sCw.shoot) {
        snprintf(shot, sizeof(shot), "%s_%02d", sCw.name, (int)sTop);
        portMenuCrawlShot(shot);
        sCw.shoot = 0;
        sCw.wait = 8;
        return 1;
    }
    while (sCw.row < sCount && !selectable(sRows[sCw.row].kind)) {
        sCw.row++;
    }
    if (sCw.row >= sCount) {
        return 0;
    }
    sRow = sCw.row++;
    follow();
    pointAt(wp);
    crawlChoices(&sRows[sRow]);
    sCw.versus |= sRows[sRow].kind == KIND_VERSUS;
    sCw.bindings |= sRows[sRow].kind == KIND_BINDINGS;
    if (sCw.top < 0 || (sTop > sCw.top && slotsBetween(sRows, sCw.top, sTop) >= VISIBLE - 1) ||
        (sCw.row >= sCount && sTop != sCw.top)) { /* (a view a picture) */
        sCw.top = sTop;
        sCw.shoot = 1;
        sCw.wait = 16; /* (the help box and the band settled) */
    } else {
        sCw.wait = 3;
    }
    return 1;
}

/* a page with the pad (the versus set-up, the Bindings page) open: walked, then B; 1 once it's closed */
static int crawlSub(WindowWork* wp) {
    if (portPausePage() == NULL && !sBindings) {
        return 1;
    }
    if (!portMenuCrawlPad(wp, sCw.name, 24)) {
        wp->buttonTrg = PAD_BUTTON_B;
        if (++sCw.subs > 8) { /* (a page that keeps B for itself) */
            portPauseOpenPage(NULL, 0);
            sBindings = 0;
        }
    }
    return 0;
}

static void crawlPage(int cat, int group) {
    if (group < 0) {
        showPage(cat);
    } else {
        sRow = group;
        showGroup(group);
    }
    sSlide = sSlideTo;
    sSide = sSideTo;
    sCw.row = buttonsShown() ? 0 : 1;
    sCw.top = -1;
    sCw.shoot = 0;
    sCw.wait = 30;
    sCw.versus = sCw.bindings = 0;
}

/* on the Modes hub: its buttons, then each one's page */
static void crawlHub(void) {
    int i;
    sCw.groupCount = 0;
    for (i = 0; i < sCount && sCw.groupCount < MAX_HUB; i++) {
        if (sRows[i].kind == KIND_GROUP) {
            sCw.groups[sCw.groupCount++] = i;
        }
    }
    sCw.group = -1;
    sCw.row = 0;
    sCw.top = 0;
    sCw.wait = 30;
    sCw.phase = CRAWL_HUB;
}

/* a sub-page from the page walked: open it, walk it, then back to step next */
static int crawlOpenSub(WindowWork* wp, int bindings, int next) {
    snprintf(sCw.name, sizeof(sCw.name), bindings ? "bindings" : "versus_setup");
    portTextFitScreen(bindings ? "Bindings" : "Versus set-up");
    if (bindings) {
        sBindings = 1;
        portPauseBindingsOpen(wp);
    } else {
        portPauseOpenPage(&gPortVersusSetupPage, 0);
    }
    sCw.subs = 0;
    sCw.next = next;
    sCw.phase = CRAWL_SUBPAGE;
    return 1;
}

/* each frame of the tab: 1 when the crawl had it (the tab's own main skipped), 0 to go on to it (a
 * sub-page's, with the crawl's pad) */
static void sliderSweep(void); /* (below pageDisp's layout: $TTYD_SLIDER_CHECK) */
static int crawlTick(WindowWork* wp) {
    int i;
    wp->buttonTrg = 0;
    wp->dirRep = 0;
    if (sCw.phase == CRAWL_SUBPAGE) {
        if (!crawlSub(wp)) {
            return 0;
        }
        sCw.phase = sCw.next;
        sCw.wait = 20;
        pointAt(wp);
        return 1;
    }
    build();
    if (getenv("TTYD_SLIDER_CHECK") != NULL) { /* (tests: the number rows' layout checked, then the game ends) */
        static int sChecked;
        if (!sChecked) {
            sChecked = 1;
            sliderSweep();
        }
        portMenuCrawlDone();
        return 1;
    }
    if (sCw.wait > 0) {
        sCw.wait--;
        pointAt(wp);
        return 1;
    }
    switch (sCw.phase) {
        case CRAWL_START:
            if (sCat >= 0 && isModes(sCat)) { /* the title menu's Modes: its hub alone */
                sCw.catCount = 1;
                sCw.cats[0] = sCat;
                sCw.catNames[0] = "Modes";
                sCw.cat = 0;
                crawlName("Modes");
                crawlHub();
                printf("[crawl] modes: %d buttons\n", sCw.groupCount);
                return 1;
            }
            crawlPage(-1, -1);
            crawlName("front");
            sCw.catCount = 0;
            for (i = 0; i < sCount && sCw.catCount < MAX_CATS; i++) {
                if (sRows[i].kind == KIND_CATEGORY) {
                    const int cat = sRows[i].cat;
                    int k;
                    sCw.catNames[sCw.catCount] = sRows[i].label;
                    sCw.cats[sCw.catCount++] = cat;
                    for (k = 0; k < sCatCount && sCw.catCount < MAX_CATS; k++) { /* (its pages, after it) */
                        if (sCatParent[k] == cat) {
                            snprintf(sCw.pageNames[sCw.catCount], sizeof(sCw.pageNames[0]), "%s_%s", sCats[cat],
                                     sCats[k]);
                            sCw.catNames[sCw.catCount] = sCw.pageNames[sCw.catCount];
                            sCw.cats[sCw.catCount++] = k;
                        }
                    }
                }
            }
            for (i = 0; i < sCatCount && sCw.catCount < MAX_CATS; i++) {
                /* (the tabs the home has no button for, Modes, Journal and Wardrobe: their pages walked too) */
                if (i != sSearchCat && sCatParent[i] < 0 && homeHides(sCats[i])) {
                    sCw.catNames[sCw.catCount] = sCats[i];
                    sCw.cats[sCw.catCount++] = i;
                }
            }
            sCw.cat = -1;
            sCw.top = 0;
            sCw.phase = CRAWL_FRONT;
            printf("[crawl] settings: %d categories\n", sCw.catCount);
            return 1;
        case CRAWL_FRONT: /* the buttons: one picture, each one's note */
            if (sCw.top == 0) {
                sCw.top = 1;
                portMenuCrawlShot("set_front");
                sCw.wait = 8;
                return 1;
            }
            if (sCw.row < sCount) {
                sRow = sCw.row++;
                pointAt(wp);
                sCw.wait = 3;
                return 1;
            }
            sCw.phase = CRAWL_PAGE;
            return 1;
        case CRAWL_PAGE:
            if (sCw.cat >= 0 && crawlRows(wp)) {
                return 1;
            }
            if (sCw.cat >= 0 && sCw.versus) {
                sCw.versus = 0;
                return crawlOpenSub(wp, 0, CRAWL_PAGE);
            }
            if (sCw.cat >= 0 && sCw.bindings) {
                sCw.bindings = 0;
                return crawlOpenSub(wp, 1, CRAWL_PAGE);
            }
            if (sCw.cat >= 0 && stripShown() && subGo(stripCur() + 1, "crawl")) {
                /* (layout B: the page's next sub-tab, walked as its own page: "set_Adventure_Randomizer";
                   the first keeps the page's name. Without this the crawl saw only each page's first) */
                char sub[96];
                snprintf(sub, sizeof(sub), "%s_%s", sCw.catNames[sCw.cat] != NULL ? sCw.catNames[sCw.cat] : "page",
                         sSubTabs->subs[sSub[sCat]].name);
                crawlName(sub);
                sCw.row = 1;
                sCw.top = -1;
                sCw.shoot = 0;
                sCw.wait = 30;
                sCw.versus = sCw.bindings = 0;
                return 1;
            }
            if (sCw.cat >= 0) {
                showPage(-1);
            }
            if (++sCw.cat >= sCw.catCount) {
                sCw.phase = CRAWL_DONE;
                return 1;
            }
            crawlPage(sCw.cats[sCw.cat], -1);
            crawlName(sCw.catNames[sCw.cat] != NULL ? sCw.catNames[sCw.cat] : "page");
            if (isModes(sCat)) { /* the hub: its buttons, then each one's page */
                crawlHub();
            } else if (hasPages(sCat)) { /* its pages' buttons (the pages: the categories after it) */
                sCw.top = 0;
                sCw.row = 0;
                sCw.phase = CRAWL_PAGES;
            }
            return 1;
        case CRAWL_PAGES: /* a category's pages' buttons: one picture, each one's note */
            if (sCw.top == 0) {
                char shot[96];
                sCw.top = 1;
                snprintf(shot, sizeof(shot), "set_%s_hub", sCats[sCat]);
                portMenuCrawlShot(shot);
                sCw.wait = 8;
                return 1;
            }
            if (sCw.row < sCount) {
                sRow = sCw.row++;
                pointAt(wp);
                sCw.wait = 3;
                return 1;
            }
            sCw.phase = CRAWL_PAGE; /* (on to the next category: its first page) */
            sCw.versus = sCw.bindings = 0;
            return 1;
        case CRAWL_HUB:
            if (sCw.group < 0) { /* the hub's buttons */
                if (sCw.top == 0) {
                    sCw.top = 1;
                    portMenuCrawlShot("set_Modes_hub");
                    sCw.wait = 8;
                    return 1;
                }
                if (sCw.row < sCount) {
                    sRow = sCw.row++;
                    pointAt(wp);
                    sCw.wait = 3;
                    return 1;
                }
            } else if (crawlRows(wp)) {
                return 1;
            }
            if (sCw.group >= 0 && sCw.versus) {
                sCw.versus = 0;
                return crawlOpenSub(wp, 0, CRAWL_HUB);
            }
            if (sCw.group >= 0) {
                showGroup(-1);
            }
            if (++sCw.group >= sCw.groupCount) {
                sCw.phase = CRAWL_PAGE;
                sCw.row = sCount; /* (the Modes page walked: on to the next category) */
                sCw.versus = sCw.bindings = 0;
                return 1;
            }
            {
                char what[96];
                const int g = sCw.groups[sCw.group];
                snprintf(what, sizeof(what), "Modes_%s", portModesHubName(sRows[g].label));
                crawlPage(sCat, g);
                crawlName(what);
            }
            return 1;
        default:
            portMenuCrawlDone();
            return 1;
    }
}

/* this frame's tap or click on the tab's Back button (backTop) */
/* The search's results (SEARCH_TAB): "{X} Go there", a key at the book's top right (a click or a tap on it, as X):
 * the row's own page, the cursor on it */
#define GO_W 112.0f
#define GO_H 24.0f
#define GO_X (VALUE_X - GO_W)
#define GO_TOP (BOOK_TOP - 2.0f)
static int goHere(void) {
    const Row* r = sRow < sCount ? &sRows[sRow] : NULL;
    return !buttonsShown() && sCat >= 0 && sCat == sSearchCat && r != NULL && r->kind != KIND_SEARCH &&
           selectable(r->kind) && (r->form >= 0 || (r->c.tab != NULL && r->c.label != NULL) || r->tab != NULL);
}

static int goTapped(void) {
    f32 gx, gy;
    return portMenuPoint(&gx, &gy) == 1 && gx >= GO_X && gx <= GO_X + GO_W && gy <= GO_TOP && gy >= GO_TOP - GO_H;
}

static void searchTyped(const char* text) {
    snprintf(sQuery, sizeof(sQuery), "%s", text != NULL ? text : "");
    sSearchGo = sQuery[0] != '\0';
    if (sSearchGo) {
        sMoment = 0; /* (the words' results now, not the moment's) */
    }
}

/* the search's keyboard (the game's own keys on screen; a keyboard's keys type straight into it, menu_typing.h) */
static void searchOpen(void) {
    const char* test = getenv("TTYD_SETTINGS_SEARCH"); /* (tests: the words already typed) */
    if (sQuery[0] == '\0' && test != NULL) {
        snprintf(sQuery, sizeof(sQuery), "%s", test);
    }
    portPauseTextOpen("Search settings", sQuery, (int)sizeof(sQuery) - 1, PORT_PAUSE_CHARS_NAME, searchTyped);
}

/* a result's own place: its page (a mode's hub button's page), the cursor on its row */
static void goThereAt(const char* tab, const char* label);
static void goThere(const Row* from) {
    goThereAt(from->form >= 0 ? formTab(from->form) : from->kind == KIND_SECTION ? from->tab : from->c.tab,
              from->form >= 0 ? sForms[from->form]->section : from->label);
}

/* Go there asked by a form (Your games' rows, port/include/port/settings_search.h): done next frame, the form's act
 * over by then */
static const char* sGoTab;
static const char* sGoLabel;
void portPauseSettingsGoTo(const char* tab, const char* label) {
    sGoTab = tab;
    sGoLabel = label;
}

static void goThereAt(const char* tab, const char* label) {
    int cat, i;
    if (tab == NULL || label == NULL) {
        return;
    }
    {
        /* (the tab as named, or an old tab's name's new one; the row's own tab by its label when it is on another
           now: "Remake" / "Remake rules", asked by Your games' rows) */
        const char* group = NULL;
        int rowCat = -1;
        cat = catMeant(tab);
        if (rowHome(label, 0, &rowCat, &group) && rowCat != cat) {
            static PortSettingsPageRow page[MAX_ROWS];
            const int m = cat >= 0 ? portSettingsPageRows(sCats[cat], page, MAX_ROWS - 24) : 0;
            int here = 0;
            for (i = 0; i < m && !here; i++) {
                here = page[i].c.label != NULL && strcmp(page[i].c.label, label) == 0;
            }
            if (!here) {
                cat = rowCat;
            }
        }
    }
    if (cat < 0 || cat >= sCatCount || cat == sSearchCat) {
        return;
    }
    printf("[pause] search: to %s on %s\n", label, tab);
    fflush(stdout);
    showPage(cat);
    if (isModes(cat)) {
        static PortSettingsPageRow page[MAX_ROWS];
        const int m = portSettingsPageRows("Modes", page, MAX_ROWS - 24);
        const char* button = NULL;
        for (i = 0; i < m && button == NULL; i++) {
            button = strcmp(page[i].c.label, label) == 0 ? hubButton(&page[i]) : NULL;
        }
        for (i = 0; button != NULL && i < sCount; i++) {
            if (sRows[i].kind == KIND_GROUP && strcmp(sRows[i].label, button) == 0) {
                sRow = i;
                showGroup(i);
                break;
            }
        }
    }
    for (i = 0; i < sCount; i++) {
        const Row* r = &sRows[i];
        if (selectable(r->kind) && ((r->form >= 0 && sForms[r->form]->section != NULL &&
                                     strcmp(sForms[r->form]->section, label) == 0) ||
                                    (r->form < 0 && r->label != NULL && strcmp(r->label, label) == 0))) {
            sRow = i;
            break;
        }
    }
    if (i >= sCount && strchr(label, '/') != NULL) {
        /* ("Panel/Row": a row of that named panel, Modes shown's Remix or Curtain call switch, Things to try's Show
           me for them) */
        const char* slash = strchr(label, '/');
        snprintf(sPanelWant, sizeof(sPanelWant), "%.*s", (int)(slash - label), label);
        i = pauseRowFindInNamedPanel(slash + 1) ? (int)sRow : sCount;
        sPanelWant[0] = '\0';
    } else if (i >= sCount && !buttonsShown()) {
        /* (layout B: a row on another of the page's sub-tabs, or inside one of its panels, as $TTYD_PAUSE_ROW finds
           one: Things to try's Show me for Brothers mode, Photo mode, a switch under More...) */
        i = pauseRowFind(label);
    }
    /* (tests: whether the row was found on that page, or the page alone shown) */
    printf("[pause] search: %s %s\n", i < sCount ? "landed on" : "no row", label);
    fflush(stdout);
    sSlide = sSlideTo;
    follow();
}

static int backTapped(void) {
    f32 gx, gy;
    if (portMenuPoint(&gx, &gy) != 1) {
        return 0;
    }
    return gx >= BACK_RIGHT - BACK_W && gx <= BACK_RIGHT && gy <= backTop() && gy > backTop() - BACK_H;
}

s32 portPauseSettingsMain(WindowWork* wp) {
    u32 wasTrg, wasRep;
    s32 wasRow;
    int tapped;
    if (portMenuCrawl() != NULL && strcmp(portMenuCrawl(), "settings") == 0 && crawlTick(wp)) {
        return 0; /* tests: walked through by itself */
    }
    if (portPausePage() == NULL && !sBindings && portWarpMapOpenIfRequested()) {
        return 0; /* the full settings page's warp map, asked for over this tab (port/include/port/warp_map.h) */
    }
    wasTrg = wp->buttonTrg;
    wasRep = wp->dirRep;
    wasRow = sRow;
    /* a form's page of its own (port/include/port/pause_forms.h) first: the Bindings page opens one
     * (a profile's name typed) over itself */
    if (portPausePage() != NULL) {
        sPageWasOver = 1;
        return portPausePageMain(wp) == -2 ? -2 : 0; /* (-2: the whole menu closed, as for Photo mode) */
    }
    if (sBindings) {
        if (portPauseBindingsMain(wp) < 0) {
            sBindings = 0;
            pointAt(wp);
        }
        return 0;
    }
    if (!gPortCompanionMenu) {
        /* its Back button, a finger's or a click's extra way out (opened from the Multiplayer page too: Multiplayer
           settings...). The touch controls stay over it as everywhere (they never hide for a page): A/B/X/Y,
           the stick and Start, as in 0.5.1 (on a phone they had gone from it) */
        sMainAt = VIGetRetraceCount();
        if (backTapped()) {
            printf("[settings] the tab's Back button\n");
            fflush(stdout);
            wp->buttonTrg |= PAD_BUTTON_B;
        }
    }
    {
        /* a feature's setting shown or hidden by another (widescreen's HUD): built again only when the settings or
           the state the rows read changed (rowsSig) */
        const unsigned sig = rowsSig();
        if (sig != sRowsSig || sPageWasOver) {
            /* (and back from a page over the rows, a form's text typed on its keyboard: the form's rows read what
               was typed, Archipelago's Connect no longer dimmed once the server and slot are in; kept dimmed, a
               click on it acted at once, as on a dimmed row, and the second click undid it) */
            sPageWasOver = 0;
            sRowsSig = sig;
            sRowsGen++;
            build();
        }
    }
    {
        static int sDumped;
        if (!sDumped && getenv("TTYD_SUBTABS_DUMP") != NULL) {
            sDumped = 1;
            subDump();
        }
    }
    if (sSearchGo) {
        /* Done (Start, Enter or a tap) on the search's keyboard: its results, the cursor on the first one found */
        int i;
        sSearchGo = 0;
        sSearchCalm = FPS_FRAMES(20);
        sPageRow[sSearchCat + 1] = -1;
        sPageTop[sSearchCat + 1] = 0;
        showPage(sSearchCat);
        for (i = 0; i < sCount; i++) {
            if (sRows[i].kind != KIND_SEARCH && selectable(sRows[i].kind)) {
                sRow = i;
                break;
            }
        }
        if (sMoment && portSettingsMomentId() != NULL) {
            printf("[pause] moment %s: %d rows\n", portSettingsMomentId(), sCount);
            portDiscoverUsed("settings_moment");
        } else {
            printf("[pause] search \"%s\": %d rows\n", sQuery, sCount);
        }
        fflush(stdout);
        follow();
        pointAt(wp);
        return 0;
    }
    if (sGoTab != NULL && sGoLabel != NULL) {
        const char *tab = sGoTab, *label = sGoLabel;
        sGoTab = sGoLabel = NULL;
        sMessage = NULL;
        psndSFXOn((const char*)0x20012);
        goThereAt(tab, label);
        pointAt(wp);
        return 0;
    }
    if (sSearchCalm > 0) {
        /* (the A or tap that chose Done is not the first result's change) */
        sSearchCalm--;
        wp->buttonTrg &= ~PAD_BUTTON_A;
    }
    if (goHere() && ((wp->buttonTrg & PAD_BUTTON_X) || goTapped())) {
        const Row r = sRows[sRow];
        psndSFXOn((const char*)0x20012);
        goThere(&r);
        pointAt(wp);
        return 0;
    }
    if (splitOpen() && (wp->buttonTrg & (PAD_TRIGGER_L | PAD_TRIGGER_R))) {
        /* the two-page view, a panel open: L and R still turn the tab's pages (the panel shut first, the turn
           below) */
        sPanel = NULL;
        sCount = 0;
        sRow = sPanelRow;
        sTop = sPanelTop;
        build();
        follow();
    }
    previewBuild();
    if (stripShown()) {
        /* layout B: ZL and ZR (the game's L and R), the keyboard's Page Up and Page Down or Shift with an arrow
           (pause_subtabs.cpp), the wheel over the strip: the page before or the next, from any row */
        int dir = 0, k;
        const char* how = "pad";
        sStripAt = VIGetRetraceCount();
        portMenuWheelZone(BOOK_X, STRIP_MID - STRIP_H / 2.0f - 2.0f, BOOK_X + BOOK_W, STRIP_MID + STRIP_H / 2.0f);
        if (wp->buttonTrg & PAD_TRIGGER_L) {
            dir = -1;
        } else if (wp->buttonTrg & PAD_TRIGGER_R) {
            dir = 1;
        } else if ((k = portPauseSubtabKeyTake()) != 0) {
            dir = k;
            how = "keys";
        } else if ((k = portMenuWheelZoneTake()) != 0) {
            dir = k > 0 ? -1 : 1; /* (the wheel up: the one before) */
            how = "wheel";
        }
        if (portPauseSubtabShiftHeld()) {
            wp->dirRep &= ~(DEMO_STICK_LEFT | DEMO_STICK_RIGHT); /* (Shift with an arrow: the page's, not the row's) */
        }
        if (dir != 0) {
            subStep(dir, how);
            if (strcmp(how, "wheel") != 0) {
                stripFocusFirst(); /* (L, R or Page Up/Down: the turned-to sub-tab chosen, on the strip) */
            }
            pointAt(wp);
            return 0;
        }
    } else {
        (void)portPauseSubtabKeyTake(); /* (a key pressed as the strip went: not the next page's turn) */
        (void)portMenuWheelZoneTake();
    }
    if (wp->buttonTrg & PAD_BUTTON_B) {
        sMessage = NULL;
        psndSFXOn((const char*)0x20013);
        if (sCat < 0 || sHosted) {
            return -1; /* (opened from the Multiplayer page: back to it) */
        }
        if (hubShown() && portTitleScope() == PORT_TITLE_TEMP_FILE) {
            portTitleModesBack();
            return -2; /* the title menu's Modes: the whole menu closes, back to the title */
        }
        if (sPanel != NULL) {
            /* layout B: a panel: back to its page, on its row */
            sPanel = NULL;
            sCount = 0;
            sRow = sPanelRow;
            sTop = sPanelTop;
            build();
            follow();
            pointAt(wp);
            return 0;
        }
        if (isModes(sCat) && sGroup >= 0) {
            showGroup(-1); /* a Modes hub button's page: back to the hub */
            pointAt(wp);
            return 0;
        }
        if (sAsModes) {
            /* the Start menu's Modes tab: no Settings home under its page; back to the tab row, the page kept as
               it is for the next A on the tab */
            printf("[s3] modes tab: back to the tab row\n");
            fflush(stdout);
            return -1;
        }
        showPage(parentCat(sCat)); /* a category's page (or a hub): back to the list, or its category's pages */
        pointAt(wp);
        return 0;
    }
    if (!(wp->buttonTrg & PAD_BUTTON_A) && (wp->buttonTrg != 0 || wp->dirRep != 0)) {
        sConfirm = 0; /* anything else: Restart now asks again */
    }
    if (sRow < sCount && sRows[sRow].held &&
        ((wp->buttonTrg & PAD_BUTTON_A) ||
         /* (on the home left and right walk its keys: only A asks a held one) */
         (sCat >= 0 && (wp->dirRep & (DEMO_STICK_LEFT | DEMO_STICK_RIGHT))))) {
        psndSFXOn((const char*)0x20014); /* (the game's buzzer, a badge with too little BP: no file to work on) */
        sMessage = kNoFileNote;
        sMessageN++;
        wp->buttonTrg &= ~PAD_BUTTON_A;
        wp->dirRep &= ~(DEMO_STICK_LEFT | DEMO_STICK_RIGHT);
    }
    sTapMoved = 0;
    sStripActed = 0;
    tapped = pointer();
    if (sStripActed) { /* (a tap or click on the strip, or a swipe: the page turned, nothing else) */
        sStripActed = 0;
        pointAt(wp);
        return 0;
    }
    if (sStrip && !stripShown()) {
        sStrip = 0;
    }
    if (sStrip && !tapped) {
        /* the cursor on the strip: left and right turn the pages, down or A back to the rows */
        if (wp->dirRep & (DEMO_STICK_LEFT | DEMO_STICK_RIGHT)) {
            subStep((wp->dirRep & DEMO_STICK_LEFT) ? -1 : 1, "pad");
        } else if ((wp->dirRep & DEMO_STICK_DOWN) || (wp->buttonTrg & PAD_BUTTON_A)) {
            sStrip = 0;
            psndSFXOn((const char*)0x20005);
        }
        pointAt(wp);
        return 0;
    }
    if (tapped || (wp->buttonTrg & PAD_BUTTON_A)) {
        if (sRows[sRow].held) {
            /* (a click on it: as A above) */
            psndSFXOn((const char*)0x20014);
            sMessage = kNoFileNote;
            sMessageN++;
        } else if (sRows[sRow].kind == KIND_CATEGORY && sCat < 0 && strcmp(sRows[sRow].label, "Presets") == 0) {
            /* the setup (Presets, the home's first choice): its page straight away (pause_presets_aurora.c) */
            psndSFXOn((const char*)0x20012);
            printf("[s3] home: Presets opened, the setup page (by %s)\n",
                   !tapped ? "pad" : portMenuPointMouse() ? "click" : "tap");
            fflush(stdout);
            portPresetsPageOpen();
        } else if (sRows[sRow].kind == KIND_CATEGORY) {
            psndSFXOn((const char*)0x20012);
            if (sCat < 0) {
                printf("[s3] home: %s opened (by %s)\n", sRows[sRow].label,
                       !tapped ? "pad" : portMenuPointMouse() ? "click" : "tap");
                fflush(stdout);
            }
            showPage(sRows[sRow].cat);
            if (!tapped) {
                stripFocusFirst(); /* (a click or tap: its page as before, the finger goes to the row itself) */
            }
        } else if (sRows[sRow].kind == KIND_MODES) {
            /* the home's Modes key: the Start menu's Modes tab (win_root.c, port/include/port/menu3.h); where that
               tab isn't in the row (the title's file-less menu, a guest's), the Modes page here, as before 0.6.0 */
            const int cat = catNamed("Modes");
            psndSFXOn((const char*)0x20012);
            printf("[s3] home: Modes (by %s)\n", !tapped ? "pad" : portMenuPointMouse() ? "click" : "tap");
            fflush(stdout);
            if (portMenu3ModesTabShown() && portMenu3OpenModes(NULL, NULL)) {
                return 0; /* (the tab row has it now) */
            }
            if (cat >= 0) {
                showPage(cat);
                if (!tapped) {
                    stripFocusFirst();
                }
            }
        } else if (sRows[sRow].kind == KIND_PAGEKEY) {
            /* a quick key that is a page of a tab: that page, on its rows (not on the strip: the page is chosen) */
            const char* page = sRows[sRow].label;
            const int cat = sRows[sRow].cat;
            psndSFXOn((const char*)0x20012);
            printf("[s3] home: %s key (by %s)\n", page, !tapped ? "pad" : portMenuPointMouse() ? "click" : "tap");
            fflush(stdout);
            showPage(cat);
            if (!subGoNamed(page) && !tapped) {
                stripFocusFirst();
            }
        } else if (sCat < 0 && sRows[sRow].home == HOME_QUICK && (sRows[sRow].kind == 0 || sRows[sRow].kind == 1)) {
            /* a quick key that is a settings row (the remake look's two): on or off, through the row's own setter;
               a choice of more than two (Remake characters: Off, Auto, On, On, lighter, Custom) goes off from any On
               and on to its first */
            const Row* r = &sRows[sRow];
            const int v = r->c.value != NULL ? *r->c.value : 0;
            if (change(r, r->kind == 1 && v != 0 && v != r->c.count - 1 ? -v : 1)) {
                psndSFXOn((const char*)0x20005);
                printf("[s3] home: %s set to %d\n", r->label, *r->c.value);
                fflush(stdout);
            }
        } else if (sRows[sRow].kind == KIND_GROUP) {
            psndSFXOn((const char*)0x20012);
            showGroup((int)sRow);
        } else if (sRows[sRow].kind == KIND_PANEL) {
            panelOpen(sRows[sRow].label);
        } else if (sRows[sRow].kind == KIND_BINDINGS) {
            psndSFXOn((const char*)0x20012);
            sBindings = 1;
            portPauseBindingsOpen(wp);
            return 0;
        } else if (sRows[sRow].kind == KIND_ALL) {
            psndSFXOn((const char*)0x20012);
            portSettingsToggle();
        } else if (sRows[sRow].kind == KIND_SEARCH && sRows[sRow].cat == 1) {
            /* the moment's key (port/include/port/settings_moment.h): its rows on the results page, next frame */
            psndSFXOn((const char*)0x20012);
            sMoment = 1;
            sSearchGo = 1;
        } else if (sRows[sRow].kind == KIND_SEARCH) {
            /* the search: the game's keyboard (a keyboard's keys type straight in), then its results here */
            psndSFXOn((const char*)0x20012);
            searchOpen();
        } else if (sRows[sRow].kind == KIND_VERSUS) {
            psndSFXOn((const char*)0x20012);
            portPauseOpenPage(&gPortVersusSetupPage, 0);
            return 0;
        } else if (sRows[sRow].kind == KIND_QSTATE) {
            /* Save state or Load state: the quick slots' page over the tab */
            psndSFXOn((const char*)0x20012);
            printf("[s3] home: %s (by %s)\n", sRows[sRow].label, !tapped ? "pad" : portMenuPointMouse() ? "click" : "tap");
            fflush(stdout);
            portQuickStatesPageOpen(sRows[sRow].cat);
            return 0;
        } else if (sRows[sRow].kind == KIND_CLIP) {
            /* Clip that: the clip made (a notice says where it went, or why not), the whole menu closed meanwhile */
            printf("[s3] home: Clip that (by %s)\n", !tapped ? "pad" : portMenuPointMouse() ? "click" : "tap");
            fflush(stdout);
            if (portClipNow()) {
                psndSFXOn((const char*)0x20012);
                return -2;
            }
            psndSFXOn((const char*)0x20014); /* (not now, the game's buzzer: the notice says why) */
        } else if (sRows[sRow].kind == KIND_WHEREAMI) {
            /* Where am I?: the whole menu closed, the reading on the field's next frame */
            printf("[s3] home: Where am I? (by %s)\n", !tapped ? "pad" : portMenuPointMouse() ? "click" : "tap");
            fflush(stdout);
            if (portSoundGuideAskWhere()) {
                psndSFXOn((const char*)0x20012);
                return -2;
            }
            psndSFXOn((const char*)0x20014);
#ifdef PORT_TOUCH_OVERLAY
        } else if (sRows[sRow].kind == KIND_TOUCHEDIT) {
            psndSFXOn((const char*)0x20012);
            portTouchEditRequest();
            return -2; /* the whole menu closed: the editor a moment later */
#endif
        } else if (sRows[sRow].kind == KIND_MAPEDIT) {
            psndSFXOn((const char*)0x20012);
            portMapEditorRequest();
            return -2; /* the whole menu closed: the editor once Mario has the controls */
        } else if (sRows[sRow].kind == KIND_LAUNCHER) {
            /* the question in the game's window (A to go, B to stay), or why not */
            psndSFXOn((const char*)0x20012);
            sMessage = portLauncherBackAskStartMenu();
            sMessageN++;
        } else if (sRows[sRow].kind == KIND_REMAKELOOK) {
            /* the look flips on the next frame, the menu open over it (its remake windows and Mario flip too) */
            psndSFXOn(portRemakeLookRequest() ? (const char*)0x20012 : (const char*)0x20014);
        } else if (sRows[sRow].kind == KIND_PHOTO) {
            psndSFXOn((const char*)0x20012);
            portPhotoRequest();
            return -2; /* the whole menu closed: photo mode once Mario has the controls */
        } else if (sRows[sRow].kind == KIND_RESTART) {
            psndSFXOn((const char*)0x20012);
            if (sConfirm) {
                portRestartRequest(1);
            }
            sConfirm = !sConfirm;
        } else if (sRows[sRow].kind == KIND_LEAVE) {
            psndSFXOn((const char*)0x20012);
            if (!sConfirm) {
                sConfirm = 1;
                sConfirmTap = tapped ? 1 + (portMenuPointMouse() != 0) : 0; /* (2: the mouse's click) */
                sMessage = NULL;
            } else {
                const char* why = portModeLeaveRefusal();
                sConfirm = 0;
                if (why == NULL) {
                    if (gPortCompanionMenu) {
                        /* the second screen's: the game leaves it, at the point its Start menu could open */
                        portCompanionTap(PORT_COMPANION_TAP_ASK, PORT_COMPANION_ASK_LEAVE, 0);
                    } else {
                        portModeLeaveAsk(NULL, 0, NULL);
                    }
                    return -2; /* the whole menu closed: the mode's stop and the way back once it's shut */
                }
                psndSFXOn((const char*)0x20014);
                sMessage = why;
                sMessageN++;
            }
        } else if (sRows[sRow].kind == KIND_SECTION) { /* not in the Start menu: the full page on its tab */
            /* (on the row's own page of that tab, "Tab/Page": port/settings/settings_ui.cpp portSettingsOpenAt) */
            static char sAt[160];
            const char* group = sRow < MAX_ROWS ? sRowGroup[sRow] : NULL;
            snprintf(sAt, sizeof(sAt), "%s%s%s", sRows[sRow].tab != NULL ? sRows[sRow].tab : "",
                     group != NULL && sCat != sSearchCat ? "/" : "", group != NULL && sCat != sSearchCat ? group : "");
            psndSFXOn((const char*)0x20012);
            portSettingsOpenFold(sRows[sRow].c.label); /* (its section unfolded there: a folded Modes panel showed none
                                                          of what the row promised) */
            portSettingsOpenAt(sAt);
        } else if (sRows[sRow].kind == KIND_FORM) {
            const Row* r = &sRows[sRow];
            psndSFXOn((const char*)0x20012);
            if (sConfirm == 2) {
                /* yes to "leave <the mode running> and start this": the leave now, the start once it's over */
                const char* why = portModeLeaveRefusal();
                sConfirm = 0;
                if (why == NULL) {
                    portModeLeaveAsk(sForms[r->form]->act, r->f.id,
                                     sForms[r->form]->section != NULL ? sForms[r->form]->section : "a mode");
                    return -2; /* (the leave once the menu is shut, the start once the mode left is over) */
                }
                psndSFXOn((const char*)0x20014);
                sMessage = why;
                sMessageN++;
            } else if ((r->f.flags & PORT_PAUSE_ROW_CONFIRM) && !sConfirm) {
                sConfirm = 1;
                sConfirmTap = tapped ? 1 + (portMenuPointMouse() != 0) : 0; /* (2: the mouse's click) */
                sMessage = NULL;
            } else {
                sConfirm = 0;
                sMessage = formAct(r->form, r->f.id, 0);
                sMessageN++;
                if (portModePageTakeClose() && sPanel != NULL) {
                    /* Hide this mode, on its own page: the page is a hidden mode's now, so back to the strip's
                       page as B goes, the answer kept in the help box */
                    printf("[s3] modes: page %s closed (hidden)\n", sPanel);
                    fflush(stdout);
                    sPanel = NULL;
                    sCount = 0;
                    sRow = sPanelRow;
                    sTop = sPanelTop;
                    build();
                    follow();
                    pointAt(wp);
                    return 0;
                }
                if (portTitleModesDefer(sForms[r->form]->act, r->f.id,
                                        sForms[r->form]->section != NULL ? sForms[r->form]->section : "a mode",
                                        sMessage)) {
                    /* the title's Modes hub: the start is kept for the hold room, and the hub opens here again
                       once the mode is over (port/include/port/title_menu.h) */
                    titleKeep();
                    return -2;
                }
                if (portModeAnotherRuns(sMessage) && portModeLeaveName() != NULL && !gPortCompanionMenu) {
                    /* another mode runs: ask to leave it and start this one instead of only refusing */
                    char leave[96], start[96];
                    snprintf(leave, sizeof(leave), "%s", portTrGame(portModeLeaveName()));
                    snprintf(start, sizeof(start), "%s",
                             portTrGame(sForms[r->form]->section != NULL ? sForms[r->form]->section : rowLabel(r)));
                    snprintf(sSwitchAsk, sizeof(sSwitchAsk),
                             portTrGame(tapped ? "Tap again to leave %s and start %s." : "Press {A} again to leave %s and start %s."),
                             leave, start);
                    printf("[pause] another mode runs: asked to leave %s and start %s\n", portModeLeaveName(),
                           sForms[r->form]->section != NULL ? sForms[r->form]->section : "a mode");
                    fflush(stdout);
                    sMessage = sSwitchAsk;
                    sConfirm = 2;
                    sConfirmTap = tapped ? 1 + (portMenuPointMouse() != 0) : 0; /* (2: the mouse's click) */
                } else if (sMessage != NULL && strstr(sMessage, "once the menu is closed") != NULL) {
                    /* a mode started: the menu closes for it at once (before, it waited for the player to close
                       it, and a start read as a button that did nothing, on a phone above all) */
                    return -2;
                } else if (sMessage != NULL && portModeAnotherRuns(sMessage) == 0 && (r->f.flags & PORT_PAUSE_ROW_DIM)) {
                    psndSFXOn((const char*)0x20014); /* (a dimmed row's why: the game's buzzer with it) */
                }
            }
        } else if (change(&sRows[sRow], 1)) {
            psndSFXOn((const char*)0x20005);
        }
    } else if (sCat < 0 && (wp->dirRep & (DEMO_STICK_UP | DEMO_STICK_DOWN | DEMO_STICK_LEFT | DEMO_STICK_RIGHT))) {
        /* the home: its keys and columns walked (homeMove) */
        const int dy = (wp->dirRep & DEMO_STICK_UP) ? 1 : (wp->dirRep & DEMO_STICK_DOWN) ? -1 : 0;
        const int dx = dy != 0 ? 0 : (wp->dirRep & DEMO_STICK_LEFT) ? -1 : 1;
        if (homeMove(dx, dy)) {
            psndSFXOn((const char*)0x20005);
            if (getenv("TTYD_INPUT") != NULL) { /* scripted runs (tests): where the walk went */
                printf("[s3] home cursor: %s\n", sRows[sRow].label != NULL ? sRows[sRow].label : "?");
                fflush(stdout);
            }
        }
    } else if (wp->dirRep & DEMO_STICK_UP) {
        int first = 1;
        while (first < sCount && !selectable(sRows[first].kind)) {
            first++;
        }
        if (stripShown() && sRow == first) {
            sStrip = 1; /* (layout B: up from the first row, the strip) */
        } else {
            move(-1);
        }
        psndSFXOn((const char*)0x20005);
    } else if (wp->dirRep & DEMO_STICK_DOWN) {
        move(1);
        psndSFXOn((const char*)0x20005);
    } else if (wp->dirRep & (DEMO_STICK_LEFT | DEMO_STICK_RIGHT)) {
        const int dir = (wp->dirRep & DEMO_STICK_LEFT) ? -1 : 1;
        if (sCat >= 0 && sRows[sRow].kind == KIND_FORM) {
            sMessage = formAct(sRows[sRow].form, sRows[sRow].f.id, dir);
            sMessageN++;
            psndSFXOn((const char*)0x20005);
        } else if (sCat >= 0 && panelFormValued(&sRows[sRow]) && !buttonsShown()) {
            if (panelStep(&sRows[sRow], dir)) {
                psndSFXOn((const char*)0x20005);
            }
        } else if (buttonsShown() ? across(dir) : change(&sRows[sRow], dir)) {
            psndSFXOn((const char*)0x20005);
        }
    }
    /* (a tap that moved to a row and acted on it at once: its answer or ask is this row's own, kept) */
    if ((sRow != wasRow && !sTapMoved) || (!(wasTrg & PAD_BUTTON_A) && wasTrg != 0) ||
        ((wasRep & (DEMO_STICK_UP | DEMO_STICK_DOWN)) != 0)) {
        if (!((wasRep & (DEMO_STICK_LEFT | DEMO_STICK_RIGHT)) && sRows[sRow].kind == KIND_FORM)) {
            sMessage = NULL; /* the cursor moved on: the rows' own help again */
        }
    }
    if (sRow != wasRow && !sTapMoved) {
        sConfirm = 0;
    }
    if (!sConfirm) {
        sConfirmTap = 0;
    }
    pointAt(wp);
    if (sRow < sCount) { /* read aloud: the row, its value and note, when either changes */
        static char sSaid[600];
        char text[600], value[64], note[256];
        valueText(&sRows[sRow], value, sizeof(value));
        if (sMessage != NULL) {
            snprintf(note, sizeof(note), "%s", messageText());
        } else if (sRows[sRow].kind == KIND_CATEGORY || sRows[sRow].kind == KIND_GROUP ||
                   sRows[sRow].kind == KIND_PAGEKEY) {
            buttonNote(&sRows[sRow], note, sizeof(note)); /* (what's in it) */
        } else {
            const Row* nr = &sRows[sRow];
            const int made = nr->kind == KIND_FORM && (nr->f.flags & PORT_PAUSE_ROW_NOTE_MADE);
            snprintf(note, sizeof(note), "%s",
                     nr->c.note == NULL ? "" : made ? portUiGameTextMade(nr->c.note) : portTrGame(nr->c.note));
        }
        snprintf(text, sizeof(text), "%s%s%s. %s", rowLabel(&sRows[sRow]), value[0] != '\0' ? ", " : "",
                 value, note);
        if (strcmp(text, sSaid) != 0) {
            snprintf(sSaid, sizeof(sSaid), "%s", text);
            portSpeechMenu(text);
        }
    }
    return 0;
}

/* text at (x, y) no wider than w: scaled down from s to fit */
static void fitText(f32 x, f32 y, f32 w, f32 s, GXColor c, const char* text, int right) {
    const f32 textWas = portButtonsGameTextScale(s); /* (a {A} in it: centred on the letters at s, button_markup.h) */
    const f32 full = (f32)FontGetMessageWidth(text);
    const f32 k = full * s > w ? w / full : s;
    portTextFit(right ? "settings-value" : "settings-label", text, full * s, w, 1);
    winFontSet((Vec){right ? x - full * k : x, y, 0.0f}, (Vec){k, portTextFitHeight(k, s), portTextFitHeight(k, s)}, c, "%s", text);
    portButtonsGameTextScale(textWas);
}

/* a two-line row's name kept on the left page: split at the space that makes its longer half shortest, at s down to
 * least, no wider than room (the second half's end plus extra, an "E", too). 1 = l1/l2/*sOut set; 0 = no split fits
 * (one word, or a language without spaces): the name runs across the line as before. J1, r70_setdetail: at 200 %
 * "Variable refresh rate (G-Sync, FreeSync)" crossed the book's fold in every language. The second half hangs
 * NAME_HANG in (its room that much less) and of the splits that fit at the same size the most even one wins: the
 * first space won every tie at full size, so "Enemies" / "match your level" read as two settings */
#define NAME_HANG 14.0f
static int nameOnLeftPage(const char* name, f32 room, f32 extra, f32 s, f32 least, char* l1, char* l2, size_t n,
                          f32* sOut) {
    char a[160], b[160];
    f32 best = 0.0f, bestK = 0.0f, bestW = 0.0f;
    const char* p;
    int found = 0;
    for (p = strchr(name, ' '); p != NULL; p = strchr(p + 1, ' ')) {
        const size_t k = (size_t)(p - name);
        f32 wa, wb, w, fit;
        if (k == 0 || p[1] == '\0' || k >= sizeof(a) || strlen(p + 1) >= sizeof(b)) {
            continue;
        }
        memcpy(a, name, k);
        a[k] = '\0';
        snprintf(b, sizeof(b), "%s", p + 1);
        wa = (f32)FontGetMessageWidth(a);
        wb = (f32)FontGetMessageWidth(b);
        if (wa <= 0.0f || wb <= 0.0f) {
            continue;
        }
        /* (the scale both halves fit at: the second, hung in, also holds extra after it) */
        w = wa > wb + NAME_HANG / s ? wa : wb + NAME_HANG / s;
        fit = room / wa < s ? room / wa : s;
        if ((room - NAME_HANG - extra) / wb < fit) {
            fit = (room - NAME_HANG - extra) / wb;
        }
        /* (among splits that fit at the same size, the most even: each fit at full size and the first space won,
           "Your" alone over "Super Paper Mario", J2 rf_spm_pixl_partners' settings pages) */
        if (fit >= least && (fit > best + 0.0001f || (found && fit >= best - 0.0001f && w < bestW))) {
            best = fit;
            bestW = w;
            bestK = (f32)k;
            found = 1;
        }
    }
    if (!found) {
        return 0;
    }
    snprintf(l1, n, "%.*s", (int)bestK, name);
    snprintf(l2, n, "%s", name + (size_t)bestK + 1);
    *sOut = best;
    return 1;
}

/* --- The tab's label, painted as the game's other tabs are. Those are
 * pictures in the menu's TPL (win.tpl 1-5: a painted tab with its word, cut
 * out by 0xB2's shape). The Settings tab's is made from the Journal's (5) at
 * load, by recipe: its word taken out (the pale letters and their dark
 * outline painted over with the row's own panel or rim colour), the blue
 * turned violet, 0xB2's shape as its alpha; then "Settings" goes on it
 * in the game's font, as pale as the other tabs' words. Nothing of the disc
 * is kept outside the game's memory. */

#define TAB_TEX_W 96
#define TAB_TEX_H 40

/* a painted tab: the Settings tab's (the Journal's blue turned 55 degrees, to
 * violet) or the Wardrobe's (-35, to teal) */
typedef struct PaintedTab {
    u8 pixels[TAB_TEX_W * TAB_TEX_H * 4] __attribute__((aligned(32))); /* GX RGBA8 */
    GXTexObj obj;
    const void* from; /* the TPL image it was made from (made again when the TPL is) */
    int ready;
    int remake; /* made from the remake set's blank Journal tab and tab shape (Remake menus and windows) */
    int generation; /* the remake set's registration it was made in (made again when that changes) */
    float hue; /* degrees */
} PaintedTab;

static PaintedTab sSettingsTab = {.hue = 55.0f};
static PaintedTab sWardrobeTab = {.hue = -35.0f};
static PaintedTab sOnlineTab = {.hue = 180.0f}; /* the Journal's blue to orange */
static PaintedTab sQuitTab = {.hue = 150.0f};   /* the Journal's blue to red */

static u32 rd16(const u8* p) {
    return ((u32)p[0] << 8) | p[1];
}

static void rgb565(u32 v, u8* out) {
    out[0] = (u8)(((v >> 11) & 31) * 255 / 31);
    out[1] = (u8)(((v >> 5) & 63) * 255 / 63);
    out[2] = (u8)((v & 31) * 255 / 31);
    out[3] = 0xFF;
}

/* a CMPR (S3TC in 8x8 tiles of 2x2 blocks, big-endian) image into RGBA */
static void decodeCmpr(const u8* src, int w, int h, u8* rgba) {
    int tx, ty, b, i;
    for (ty = 0; ty < h; ty += 8) {
        for (tx = 0; tx < w; tx += 8) {
            for (b = 0; b < 4; b++, src += 8) {
                const int bx = tx + (b & 1) * 4, by = ty + (b >> 1) * 4;
                const u32 c0 = rd16(src), c1 = rd16(src + 2);
                u8 pal[4][4];
                rgb565(c0, pal[0]);
                rgb565(c1, pal[1]);
                for (i = 0; i < 3; i++) {
                    if (c0 > c1) {
                        pal[2][i] = (u8)((2 * pal[0][i] + pal[1][i]) / 3);
                        pal[3][i] = (u8)((pal[0][i] + 2 * pal[1][i]) / 3);
                    } else {
                        pal[2][i] = (u8)((pal[0][i] + pal[1][i]) / 2);
                        pal[3][i] = 0;
                    }
                }
                pal[2][3] = 0xFF;
                pal[3][3] = c0 > c1 ? 0xFF : 0x00;
                for (i = 0; i < 16; i++) {
                    const int px = bx + (i & 3), py = by + (i >> 2);
                    const int sel = (src[4 + (i >> 2)] >> (6 - 2 * (i & 3))) & 3;
                    if (px < w && py < h) {
                        memcpy(rgba + (py * w + px) * 4, pal[sel], 4);
                    }
                }
            }
        }
    }
}

/* an I4 image (8x8 tiles, the high nibble first) into one byte a pixel */
static void decodeI4(const u8* src, int w, int h, u8* out) {
    int tx, ty, i;
    for (ty = 0; ty < h; ty += 8) {
        for (tx = 0; tx < w; tx += 8) {
            for (i = 0; i < 64; i++) {
                const int px = tx + (i & 7), py = ty + (i >> 3);
                const int v = (i & 1) ? (src[i >> 1] & 15) : (src[i >> 1] >> 4);
                if (px < w && py < h) {
                    out[py * w + px] = (u8)(v * 17);
                }
            }
            src += 32;
        }
    }
}

/* the colour turned around the hue circle by deg */
static void hueShift(u8* p, float deg) {
    const float r = p[0] / 255.0f, g = p[1] / 255.0f, b = p[2] / 255.0f;
    const float mx = r > g ? (r > b ? r : b) : (g > b ? g : b), mn = r < g ? (r < b ? r : b) : (g < b ? g : b);
    const float d = mx - mn;
    float h = 0.0f, f, q, t, rgb[3];
    int sector;
    if (d <= 0.0f) {
        return;
    }
    h = mx == r ? (g - b) / d : mx == g ? 2.0f + (b - r) / d : 4.0f + (r - g) / d;
    h = h * 60.0f + deg;
    while (h < 0.0f) {
        h += 360.0f;
    }
    while (h >= 360.0f) {
        h -= 360.0f;
    }
    sector = (int)(h / 60.0f);
    f = h / 60.0f - sector;
    q = mx - d * f;
    t = mn + d * f;
    switch (sector) {
        case 0: rgb[0] = mx, rgb[1] = t, rgb[2] = mn; break;
        case 1: rgb[0] = q, rgb[1] = mx, rgb[2] = mn; break;
        case 2: rgb[0] = mn, rgb[1] = mx, rgb[2] = t; break;
        case 3: rgb[0] = mn, rgb[1] = q, rgb[2] = mx; break;
        case 4: rgb[0] = t, rgb[1] = mn, rgb[2] = mx; break;
        default: rgb[0] = mx, rgb[1] = mn, rgb[2] = q; break;
    }
    p[0] = (u8)(rgb[0] * 255.0f + 0.5f);
    p[1] = (u8)(rgb[1] * 255.0f + 0.5f);
    p[2] = (u8)(rgb[2] * 255.0f + 0.5f);
}

/* a letter's pale paint (its fill): bright and nearly grey */
static int pale(const u8* p) {
    const int mx = p[0] > p[1] ? (p[0] > p[2] ? p[0] : p[2]) : (p[1] > p[2] ? p[1] : p[2]);
    const int mn = p[0] < p[1] ? (p[0] < p[2] ? p[0] : p[2]) : (p[1] < p[2] ? p[1] : p[2]);
    return mx >= 120 && (mx - mn) * 100 < 55 * mx;
}

static int colorDist(const u8* a, const u8* b) {
    const int r = a[0] - b[0], g = a[1] - b[1], bl = a[2] - b[2];
    return r * r + g * g + bl * bl;
}

/* the median of some colours, each channel on its own */
typedef struct Median {
    int count[3][256];
    int n;
} Median;

static void medianClear(Median* m) {
    memset(m, 0, sizeof(*m));
}

static void medianAdd(Median* m, const u8* p) {
    m->count[0][p[0]]++;
    m->count[1][p[1]]++;
    m->count[2][p[2]]++;
    m->n++;
}

static BOOL medianGet(const Median* m, u8* out) {
    int i, v;
    if (m->n == 0) {
        return FALSE;
    }
    for (i = 0; i < 3; i++) {
        int seen = 0;
        for (v = 0; v < 256; v++) {
            seen += m->count[i][v];
            if (seen * 2 > m->n) {
                break;
            }
        }
        out[i] = (u8)(v < 256 ? v : 255);
    }
    return TRUE;
}

/* The Settings tab's picture from the TPL's Journal tab (5) and tab shape
 * (0xB2); FALSE when they aren't what the recipe expects (a plain tab then) */
static BOOL makeTab(TEXPalette* tpl, PaintedTab* pt) {
    static u8 rgba[TAB_TEX_W * TAB_TEX_H * 4], out[TAB_TEX_W * TAB_TEX_H * 4];
    static u8 shape[TAB_TEX_W * TAB_TEX_H], letter[TAB_TEX_W * TAB_TEX_H], grown[TAB_TEX_W * TAB_TEX_H];
    const int w = TAB_TEX_W, h = TAB_TEX_H;
    TEXDescriptor* tab = TEXGet(tpl, 5);
    TEXDescriptor* cut = TEXGet(tpl, 0xB2);
    int x, y, top = h, bottom = -1;
    if (tab == NULL || cut == NULL || tab->textureHeader == NULL || cut->textureHeader == NULL ||
        tab->textureHeader->format != GX_TF_CMPR || tab->textureHeader->width != w ||
        tab->textureHeader->height != h || cut->textureHeader->format != GX_TF_I4 ||
        cut->textureHeader->width != w || cut->textureHeader->height != h) {
        return FALSE;
    }
    /* Remake menus and windows on: the remake's blank Journal tab the set made, in the remake's tab shape (the set's
       0xB2), turned as the game's is below; its word goes on as the game's tabs' do (portRemakeLabelWord) */
    pt->remake = portRemakeUiPicture(tab->textureHeader->data, w, h, GX_TF_CMPR, rgba) &&
                 portRemakeUiPicture(cut->textureHeader->data, w, h, GX_TF_I4, out);
    if (pt->remake) {
        for (y = 0; y < h; y++) {
            for (x = 0; x < w; x++) {
                u8* p = rgba + (y * w + x) * 4;
                u8* tile = pt->pixels + ((y / 4) * (w / 4) + x / 4) * 64;
                const int at = ((y & 3) * 4 + (x & 3)) * 2;
                const u8 cutA = out[(y * w + x) * 4 + 3];
                hueShift(p, pt->hue);
                tile[at] = (u8)(p[3] * cutA / 0xFF);
                tile[at + 1] = p[0];
                tile[32 + at] = p[1];
                tile[32 + at + 1] = p[2];
            }
        }
        GXInitTexObj(&pt->obj, pt->pixels, w, h, GX_TF_RGBA8, GX_CLAMP, GX_CLAMP, GX_FALSE);
        GXInitTexObjLOD(&pt->obj, GX_LINEAR, GX_LINEAR, 0.0f, 0.0f, 0.0f, GX_FALSE, GX_FALSE, GX_ANISO_1);
        return TRUE;
    }
    decodeCmpr((const u8*)tab->textureHeader->data, w, h, rgba);
    decodeI4((const u8*)cut->textureHeader->data, w, h, shape);
    /* the word's rows: where the pale fill is */
    for (y = 0; y < h; y++) {
        for (x = 0; x < w; x++) {
            if (shape[y * w + x] > 0x80 && pale(rgba + (y * w + x) * 4)) {
                top = y < top ? y : top;
                bottom = y > bottom ? y : bottom;
            }
        }
    }
    /* the letters: their fill, and their dark outline within those rows; then a
     * little more around them (their soft edges) */
    for (y = 0; y < h; y++) {
        for (x = 0; x < w; x++) {
            const u8* p = rgba + (y * w + x) * 4;
            const int mx = p[0] > p[1] ? (p[0] > p[2] ? p[0] : p[2]) : (p[1] > p[2] ? p[1] : p[2]);
            letter[y * w + x] = shape[y * w + x] > 0x80 &&
                                (pale(p) || (mx < 120 && y >= top - 1 && y <= bottom + 1));
        }
    }
    for (y = 0; y < h; y++) {
        for (x = 0; x < w; x++) {
            int yy, xx, any = 0;
            for (yy = y - 2; yy <= y + 2 && !any; yy++) {
                for (xx = x - 1; xx <= x + 1 && !any; xx++) {
                    any = yy >= 0 && yy < h && xx >= 0 && xx < w && letter[yy * w + xx];
                }
            }
            grown[y * w + x] = (u8)any;
        }
    }
    /* The tab is a darker rim around a lighter panel. Where the letters were,
     * each row gets the paint of its own panel (inside the panel's box) or of
     * its rim, as the rest of the row has it: */
    {
        static u8 edge[TAB_TEX_W * TAB_TEX_H], panel[TAB_TEX_W * TAB_TEX_H];
        u8 rimRef[3], panRef[3], rowPan[3], rowRim[3];
        int pass, x0, x1, y0, y1;
        Median m;
        /* each pixel's distance from the shape's edge (to 12) */
        for (y = 0; y < h; y++) {
            for (x = 0; x < w; x++) {
                edge[y * w + x] = shape[y * w + x] > 0x80 ? 12 : 0;
            }
        }
        for (pass = 0; pass < 12; pass++) {
            for (y = 0; y < h; y++) {
                for (x = 0; x < w; x++) {
                    int yy, xx, d = edge[y * w + x];
                    for (yy = y - 1; yy <= y + 1; yy++) {
                        for (xx = x - 1; xx <= x + 1; xx++) {
                            const int n = yy < 0 || yy >= h || xx < 0 || xx >= w ? 0 : edge[yy * w + xx];
                            d = n + 1 < d ? n + 1 : d;
                        }
                    }
                    edge[y * w + x] = (u8)d;
                }
            }
        }
        /* the rim's paint: next to the edge (not the black past it); the panel's: well inside */
        medianClear(&m);
        for (y = 0; y < h; y++) {
            for (x = 0; x < w; x++) {
                const u8* p = rgba + (y * w + x) * 4;
                if (!grown[y * w + x] && edge[y * w + x] >= 1 && edge[y * w + x] <= 3 &&
                    (p[0] > 60 || p[1] > 60 || p[2] > 60)) {
                    medianAdd(&m, p);
                }
            }
        }
        if (!medianGet(&m, rimRef)) {
            return FALSE;
        }
        medianClear(&m);
        for (y = 0; y < h; y++) {
            for (x = 0; x < w; x++) {
                if (!grown[y * w + x] && edge[y * w + x] >= 7) {
                    medianAdd(&m, rgba + (y * w + x) * 4);
                }
            }
        }
        if (!medianGet(&m, panRef)) {
            return FALSE;
        }
        /* each paint pixel the panel's or the rim's (the nearer), and the panel's box */
        {
            static int xs[TAB_TEX_W], ys[TAB_TEX_H];
            int count = 0, k, seen;
            memset(xs, 0, sizeof(xs));
            memset(ys, 0, sizeof(ys));
            for (y = 0; y < h; y++) {
                for (x = 0; x < w; x++) {
                    const u8* p = rgba + (y * w + x) * 4;
                    panel[y * w + x] = shape[y * w + x] > 0x80 && !grown[y * w + x] &&
                                       colorDist(p, panRef) < colorDist(p, rimRef);
                    if (panel[y * w + x]) {
                        xs[x]++, ys[y]++, count++;
                    }
                }
            }
            if (count == 0) {
                return FALSE;
            }
            /* (its 2% to 98% of the panel's pixels, either way) */
            for (k = 0, seen = 0, x0 = 0; k < w && seen <= count / 50; k++) seen += xs[k], x0 = k;
            for (k = w - 1, seen = 0, x1 = w - 1; k >= 0 && seen <= count / 50; k--) seen += xs[k], x1 = k;
            for (k = 0, seen = 0, y0 = 0; k < h && seen <= count / 50; k++) seen += ys[k], y0 = k;
            for (k = h - 1, seen = 0, y1 = h - 1; k >= 0 && seen <= count / 50; k--) seen += ys[k], y1 = k;
        }
        memcpy(out, rgba, sizeof(out));
        for (y = 0; y < h; y++) {
            /* this row's panel and rim paint (the whole tab's when the row has none) */
            medianClear(&m);
            for (x = 0; x < w; x++) {
                if (panel[y * w + x]) {
                    medianAdd(&m, rgba + (y * w + x) * 4);
                }
            }
            if (!medianGet(&m, rowPan)) {
                memcpy(rowPan, panRef, 3);
            }
            medianClear(&m);
            for (x = 0; x < w; x++) {
                const u8* p = rgba + (y * w + x) * 4;
                if (shape[y * w + x] > 0x80 && !grown[y * w + x] && !panel[y * w + x] &&
                    (p[0] > 60 || p[1] > 60 || p[2] > 60)) {
                    medianAdd(&m, p);
                }
            }
            if (!medianGet(&m, rowRim)) {
                memcpy(rowRim, rimRef, 3);
            }
            for (x = 0; x < w; x++) {
                if (grown[y * w + x]) {
                    memcpy(out + (y * w + x) * 4, x >= x0 && x <= x1 && y >= y0 && y <= y1 ? rowPan : rowRim, 3);
                }
            }
        }
    }
    /* the tab's colour, the shape as alpha, in GX's RGBA8 (4x4 tiles: AR pairs, then GB) */
    for (y = 0; y < h; y++) {
        for (x = 0; x < w; x++) {
            u8* p = out + (y * w + x) * 4;
            u8* tile = pt->pixels + ((y / 4) * (w / 4) + x / 4) * 64;
            const int at = ((y & 3) * 4 + (x & 3)) * 2;
            hueShift(p, pt->hue);
            tile[at] = shape[y * w + x];
            tile[at + 1] = p[0];
            tile[32 + at] = p[1];
            tile[32 + at + 1] = p[2];
        }
    }
    GXInitTexObj(&pt->obj, pt->pixels, w, h, GX_TF_RGBA8, GX_CLAMP, GX_CLAMP, GX_FALSE);
    GXInitTexObjLOD(&pt->obj, GX_NEAR, GX_NEAR, 0.0f, 0.0f, 0.0f, GX_FALSE, GX_FALSE, GX_ANISO_1);
    return TRUE;
}

/* a picture made at load (GX RGBA8) drawn w x h about (x, y), tinted by c
 * (its colour and alpha times c's) */
static void tintedQuad(GXTexObj* obj, float x, float y, float w, float h, GXColor c) {
    Mtx m;
    GXSetBlendMode(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_INVSRCALPHA, GX_LO_CLEAR);
    GXSetZCompLoc(GX_TRUE);
    GXSetAlphaCompare(GX_ALWAYS, 0, GX_AOP_AND, GX_ALWAYS, 0);
    GXSetZMode(GX_FALSE, GX_ALWAYS, GX_FALSE);
    GXSetFog(GX_FOG_NONE, 0.0f, 0.0f, 0.0f, 0.0f, (GXColor){0xFF, 0xFF, 0xFF, 0xFF});
    GXSetNumChans(0);
    GXSetNumTevStages(1);
    GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD0, GX_TEXMAP0, GX_COLOR_NULL);
    GXSetTevColor(GX_TEVREG0, c);
    GXSetTevColorOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
    GXSetTevAlphaOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
    GXSetTevColorIn(GX_TEVSTAGE0, GX_CC_ZERO, GX_CC_TEXC, GX_CC_C0, GX_CC_ZERO);
    GXSetTevAlphaIn(GX_TEVSTAGE0, GX_CA_ZERO, GX_CA_TEXA, GX_CA_A0, GX_CA_ZERO);
    GXSetTevSwapMode(GX_TEVSTAGE0, GX_TEV_SWAP0, GX_TEV_SWAP0);
    PSMTXTrans(m, x, y, 0.0f);
    PSMTXConcat(camGetPtr(CAMERA_2D)->view, m, m);
    GXLoadPosMtxImm(m, 0);
    GXSetCurrentMtx(0);
    GXSetCullMode(GX_CULL_NONE);
    GXClearVtxDesc();
    GXSetVtxDesc(GX_VA_POS, GX_DIRECT);
    GXSetVtxDesc(GX_VA_TEX0, GX_DIRECT);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_POS, GX_POS_XYZ, GX_F32, 0);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_TEX0, GX_TEX_ST, GX_F32, 0);
    GXLoadTexObj(obj, GX_TEXMAP0);
    GXSetNumTexGens(1);
    GXSetTexCoordGen2(GX_TEXCOORD0, GX_TG_MTX2x4, GX_TG_TEX0, GX_IDENTITY, GX_FALSE, GX_PTIDENTITY);
    GXBegin(GX_QUADS, GX_VTXFMT0, 4);
    GXPosition3f32(-w / 2, h / 2, 0.0f);
    GXTexCoord2f32(0.0f, 0.0f);
    GXPosition3f32(-w / 2, -h / 2, 0.0f);
    GXTexCoord2f32(0.0f, 1.0f);
    GXPosition3f32(w / 2, -h / 2, 0.0f);
    GXTexCoord2f32(1.0f, 1.0f);
    GXPosition3f32(w / 2, h / 2, 0.0f);
    GXTexCoord2f32(1.0f, 0.0f);
}

/* the tab drawn from the picture made above, tinted by c as the game's tabs
 * are (grey when not selected); FALSE when there is no picture */
static BOOL paintedTab(WindowWork* wp, PaintedTab* pt, float x, float y, float scale, GXColor c) {
    TEXPalette* tpl = (TEXPalette*)*wp->res->data;
    TEXDescriptor* tab = TEXGet(tpl, 5);
    const void* from = tab != NULL && tab->textureHeader != NULL ? tab->textureHeader->data : NULL;
    if (from != pt->from || pt->generation != portRemakeUiGeneration()) {
        pt->from = from;
        pt->generation = portRemakeUiGeneration();
        pt->ready = from != NULL && makeTab(tpl, pt);
    }
    if (!pt->ready) {
        return FALSE;
    }
    tintedQuad(&pt->obj, x, y, TAB_TEX_W * scale, TAB_TEX_H * scale, c);
    return TRUE;
}

/* a word in the game's font, pale on a dark outline as the tabs' and the
 * Journal's buttons' words, its left at x */
/* the Journal's own entries' words (Photos, Records...): beside the game's painted Map and Tattle Log, as big
 * as their rows take */
#define JOURNAL_LABEL 0.95f
static void outlinedText(f32 x, f32 y, f32 sx, f32 sy, GXColor dark, GXColor fill, const char* text) {
    /* the outline as thick as the letters are big (1.5 at the tabs' 0.8 and over): small labels kept their
       fill instead of drowning in it */
    const f32 o = sy >= 0.8f ? 1.5f : 1.5f * sy / 0.8f;
    int dx, dy;
    winFontInit();
    for (dy = -1; dy <= 1; dy++) {
        for (dx = -1; dx <= 1; dx++) {
            if (dx != 0 || dy != 0) {
                winFontSet((Vec){x + dx * o, y + dy * o, 0.0f}, (Vec){sx, sy, sy}, dark, "%s", text);
            }
        }
    }
    /* the fill a little bold (the game's tabs and Journal rows are painted in heavy letters; its font is a
       thin hand beside them) */
    winFontSet((Vec){x - o * 0.3f, y, 0.0f}, (Vec){sx, sy, sy}, fill, "%s", text);
    winFontSet((Vec){x + o * 0.3f, y, 0.0f}, (Vec){sx, sy, sy}, fill, "%s", text);
    winFontSet((Vec){x, y, 0.0f}, (Vec){sx, sy, sy}, fill, "%s", text);
}

/* the game's own tabs' lettering is painted tall and condensed, filling the tab: the painted tabs' words as
   tall (1.1), letters narrowed to the tab down to TAB_SQUEEZE of their width before they get smaller */
#define TAB_LABEL 1.1f
#define TAB_SQUEEZE 0.5f
#define TAB_MARGIN 10.0f
static const char* settingsTabWord(void);
static const char* onlineTabWord(void);

/* a painted tab's letter height at this tab scale: full (TAB_LABEL) unless its own word is too long even narrowed
 * to TAB_SQUEEZE, then the tallest it fits. Each tab its own: one height for all three, the longest's, made German's
 * "Mehrspieler" shrink Settings and Wardrobe beside it (the game's own tabs are each as tall as they can be too) */
static f32 tabLetterHeight(const char* word, f32 scale) {
    const f32 room = TAB_TEX_W * scale - TAB_MARGIN * scale;
    const f32 full = (f32)FontGetMessageWidth(word);
    const f32 sy = TAB_LABEL * scale;
    return full > 0.0f && full * sy * TAB_SQUEEZE > room ? room / (full * TAB_SQUEEZE) : sy;
}

/* a tab's label: the painted tab (above; a tinted plain one, the page panel's
 * shape and color, if the TPL isn't as expected) with its word on it in the
 * game's font, pale on a dark outline (dark's colour) as the other tabs' words */
static void tabDisp(WindowWork* wp, PaintedTab* pt, const char* kLabel, GXColor dark, GXColor pale, GXColor plain,
                    float x, float y, float scale, GXColor c) {
    /* the tab's size, and its middle below the label's top as the game's tabs sit */
    const f32 w = 108.0f * scale, h = 40.0f * scale, cy = y - 6.0f * scale;
    const u8 k = c.r; /* 0xFF selected, 0x80 not: the tab darkens with its label */
    const GXColor shadow = {(u8)(dark.r * k / 0xFF), (u8)(dark.g * k / 0xFF), (u8)(dark.b * k / 0xFF), c.a};
    const GXColor fill = {(u8)(pale.r * k / 0xFF), (u8)(pale.g * k / 0xFF), (u8)(pale.b * k / 0xFF), 0xFF};
    Mtx m;
    GXTexObj obj;
    f32 tw;

    if (paintedTab(wp, pt, x, y, scale, c)) {
        if (pt->remake) {
            /* the word as the remake tabs beside it carry theirs: same size, place and paint */
            portRemakeLabelWord(kLabel, ((unsigned)dark.r << 16) | ((unsigned)dark.g << 8) | dark.b, x, y,
                                TAB_TEX_W * scale, TAB_TEX_H * scale,
                                ((unsigned)c.r << 24) | ((unsigned)c.g << 16) | ((unsigned)c.b << 8) | c.a);
            return;
        }
        goto label;
    }
    GXSetBlendMode(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_INVSRCALPHA, GX_LO_CLEAR);
    GXSetZCompLoc(GX_FALSE);
    GXSetAlphaCompare(GX_GEQUAL, 0x80, GX_AOP_OR, GX_NEVER, 0);
    GXSetZMode(GX_FALSE, GX_ALWAYS, GX_FALSE);
    GXSetFog(GX_FOG_NONE, 0.0f, 0.0f, 0.0f, 0.0f, (GXColor){0xFF, 0xFF, 0xFF, 0xFF});
    GXSetNumChans(0);
    GXSetNumTevStages(1);
    GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD0, GX_TEXMAP0, GX_COLOR_NULL);
    GXSetTevColor(GX_TEVREG0, (GXColor){(u8)(plain.r * k / 0xFF), (u8)(plain.g * k / 0xFF), (u8)(plain.b * k / 0xFF), 0xFF});
    GXSetTevColorOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
    GXSetTevAlphaOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
    GXSetTevColorIn(GX_TEVSTAGE0, GX_CC_ZERO, GX_CC_ZERO, GX_CC_ZERO, GX_CC_C0);
    GXSetTevAlphaIn(GX_TEVSTAGE0, GX_CA_ZERO, GX_CA_ZERO, GX_CA_ZERO, GX_CA_TEXA);
    GXSetTevSwapMode(GX_TEVSTAGE0, GX_TEV_SWAP0, GX_TEV_SWAP0);
    PSMTXTrans(m, x, cy, 0.0f);
    PSMTXConcat(camGetPtr(CAMERA_2D)->view, m, m);
    GXLoadPosMtxImm(m, 0);
    GXSetCurrentMtx(0);
    GXSetCullMode(GX_CULL_NONE);
    GXClearVtxDesc();
    GXSetVtxDesc(GX_VA_POS, GX_DIRECT);
    GXSetVtxDesc(GX_VA_TEX0, GX_DIRECT);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_POS, GX_POS_XYZ, GX_F32, 0);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_TEX0, GX_TEX_ST, GX_F32, 0);
    TEXGetGXTexObjFromPalette((TEXPalette*)*wp->res->data, &obj, 7);
    GXInitTexObjLOD(&obj, GX_LINEAR, GX_LINEAR, 0.0f, 0.0f, 0.0f, GX_FALSE, GX_FALSE, GX_ANISO_1);
    GXLoadTexObj(&obj, GX_TEXMAP0);
    GXSetNumTexGens(1);
    GXSetTexCoordGen2(GX_TEXCOORD0, GX_TG_MTX2x4, GX_TG_TEX0, GX_IDENTITY, GX_FALSE, GX_PTIDENTITY);
    GXBegin(GX_QUADS, GX_VTXFMT0, 4);
    GXPosition3f32(-w / 2, h / 2, 0.0f);
    GXTexCoord2f32(0.0f, 0.0f);
    GXPosition3f32(-w / 2, -h / 2, 0.0f);
    GXTexCoord2f32(0.0f, 1.0f);
    GXPosition3f32(w / 2, -h / 2, 0.0f);
    GXTexCoord2f32(1.0f, 1.0f);
    GXPosition3f32(w / 2, h / 2, 0.0f);
    GXTexCoord2f32(1.0f, 0.0f);

label:
    winFontInit();
    /* as wide as the tab's middle at most: narrower letters for a longer word (Einstellungen) */
    {
        const f32 full = (f32)FontGetMessageWidth(kLabel);
        const f32 room = TAB_TEX_W * scale - TAB_MARGIN * scale;
        const f32 base = TAB_LABEL * scale;
        /* (its own word's height: a long word beside it no longer shrinks it) */
        const f32 sy = tabLetterHeight(kLabel, scale);
        const f32 sx = full * sy > room ? room / full : sy;
        portTextFit("tab-label", kLabel, full * base, room, 1);
        tw = sx * full;
        outlinedText(x - tw / 2, y + 15.0f * scale - (base - sy) * 12.0f, sx, sy, shadow, fill, kLabel);
    }
}

/* the Settings tab's word: a short one of its own where the language's "Settings" is too long for the
 * painted tab (German's, Italian's), else "Settings" */
static const char* settingsTabWord(void) {
    const char* t;
    /* over the title (its lone tab): the page shown, not "Settings" (the Modes hub, the Versus set-up) */
    if (portTitleModesOverTitle()) {
        if (portPausePage() == &gPortVersusSetupPage) {
            return portTrGame("Versus");
        }
        if (isModes(sCat)) {
            return portTrGame("Modes");
        }
    }
    t = portTrGame("Settings tab");
    return strcmp(t, "Settings tab") == 0 ? portTrGame("Settings") : t;
}

void portPauseSettingsTabDisp(WindowWork* wp, float x, float y, float scale, GXColor c) {
    tabDisp(wp, &sSettingsTab, settingsTabWord(), (GXColor){0x3A, 0x1C, 0x66, 0xFF},
            (GXColor){0xF6, 0xEA, 0xF4, 0xFF}, (GXColor){0x6E, 0x5A, 0xB4, 0xFF}, x, y, scale, c);
}

void portPauseWardrobeTabDisp(WindowWork* wp, float x, float y, float scale, GXColor c) {
    /* (a tab-only word where the language's "Wardrobe" squeezes on the painted tab: review, Garderobe, Garde-robe,
       Guardaroba, Vestuario) */
    /* (0.6.0: the tab in the Wardrobe's place is Modes, port/include/port/menu3.h; the card and its colours kept) */
    const char* t = portTrGame("Modes tab");
    tabDisp(wp, &sWardrobeTab, strcmp(t, "Modes tab") == 0 ? portTrGame("Modes") : t, (GXColor){0x0E, 0x46, 0x40, 0xFF},
            (GXColor){0xEA, 0xF6, 0xF2, 0xFF}, (GXColor){0x2A, 0x9A, 0x8E, 0xFF}, x, y, scale, c);
}

/* the same for the Multiplayer tab (Japanese: みんなで, みんなであそぶ squeezed past reading on the painted tab) */
static const char* onlineTabWord(void) {
    const char* t = portTrGame("Multiplayer tab");
    if (strcmp(t, "Multiplayer tab") != 0) {
        return t;
    }
    /* (English's: Multiplayer, as the remake look's card and the Settings tab say it: "I don't
       like the 'together' label". Its letters a little narrower on the painted tab: tabDisp) */
    return portTrGame("Multiplayer");
}

/* Quit's: a small red tab with an X (its scale already half the row's: portPauseRowTabScale) */
void portPauseQuitTabDisp(WindowWork* wp, float x, float y, float scale, GXColor c) {
    tabDisp(wp, &sQuitTab, "X", (GXColor){0x5A, 0x10, 0x10, 0xFF}, (GXColor){0xFA, 0xEC, 0xEA, 0xFF},
            (GXColor){0xC0, 0x3A, 0x3A, 0xFF}, x, y, scale, c);
}

void portPauseOnlineTabDisp(WindowWork* wp, float x, float y, float scale, GXColor c) {
    tabDisp(wp, &sOnlineTab, onlineTabWord(), (GXColor){0x5A, 0x28, 0x06, 0xFF},
            (GXColor){0xFA, 0xEE, 0xE0, 0xFF}, (GXColor){0xCE, 0x76, 0x2C, 0xFF}, x, y, scale, c);
}

/* --- The front page's buttons, painted as the Journal's are. Those are
 * pictures in the menu's TPL (win.tpl 0x1F-0x23: a blue painted strip with
 * its word, cut out by 0xB5's shape). The Settings tab's are made from the
 * Journal's first (0x1F, the map's: its word the shortest) at load, by
 * recipe: its word taken out (the pale letters and their dark outline, each
 * row painted over with the median of that row's own paint either side of
 * the word), the blue turned violet as the Settings tab's, 0xB5's shape as
 * its alpha. Each category's picture and name go on it from the game's icons
 * and font. Nothing of the disc is kept outside the game's memory. */

#define BANNER_TEX_W 224
#define BANNER_TEX_H 32

typedef struct Banner {
    u8 pixels[BANNER_TEX_W * BANNER_TEX_H * 4] __attribute__((aligned(32))); /* GX RGBA8 */
    GXTexObj obj;
    const void* from;
    int ready;
    int generation; /* the remake set's registration it was made in */
} Banner;
/* the Settings tab's (violet), and the Journal's Photos entry's (its own blue: port/include/port/photo.h) */
static Banner sBanner, sJournalBanner;
static u8 sBannerCut[BANNER_TEX_W * BANNER_TEX_H * 4]; /* the remake set's button shape, while a banner is made */

/* a letter's pale paint on the Journal's buttons: bright and nearly grey */
static int bannerLetter(const u8* p) {
    const int mx = p[0] > p[1] ? (p[0] > p[2] ? p[0] : p[2]) : (p[1] > p[2] ? p[1] : p[2]);
    const int mn = p[0] < p[1] ? (p[0] < p[2] ? p[0] : p[2]) : (p[1] < p[2] ? p[1] : p[2]);
    return mx >= 150 && (mx - mn) * 100 < 45 * mx;
}

static BOOL makeBanner(Banner* banner, TEXPalette* tpl, float hue) {
    static u8 rgba[BANNER_TEX_W * BANNER_TEX_H * 4], shape[BANNER_TEX_W * BANNER_TEX_H];
    const int w = BANNER_TEX_W, h = BANNER_TEX_H;
    TEXDescriptor* strip = TEXGet(tpl, 0x1F);
    TEXDescriptor* cut = TEXGet(tpl, 0xB5);
    int x, y, x0 = w, x1 = -1;
    if (strip == NULL || cut == NULL || strip->textureHeader == NULL || cut->textureHeader == NULL ||
        strip->textureHeader->format != GX_TF_CMPR || strip->textureHeader->width != w ||
        strip->textureHeader->height != h || cut->textureHeader->format != GX_TF_I4 ||
        cut->textureHeader->width != w || cut->textureHeader->height != h) {
        return FALSE;
    }
    /* Remake menus and windows on: the remake's blank Journal button the set made, in its shape (the set's 0xB5) */
    if (portRemakeUiPicture(strip->textureHeader->data, w, h, GX_TF_CMPR, rgba) &&
        portRemakeUiPicture(cut->textureHeader->data, w, h, GX_TF_I4, sBannerCut)) {
        for (y = 0; y < h; y++) {
            for (x = 0; x < w; x++) {
                u8* p = rgba + (y * w + x) * 4;
                u8* tile = banner->pixels + ((y / 4) * (w / 4) + x / 4) * 64;
                const int at = ((y & 3) * 4 + (x & 3)) * 2;
                if (hue != 0.0f) {
                    hueShift(p, hue);
                }
                tile[at] = (u8)(p[3] * sBannerCut[(y * w + x) * 4 + 3] / 0xFF);
                tile[at + 1] = p[0];
                tile[32 + at] = p[1];
                tile[32 + at + 1] = p[2];
            }
        }
        GXInitTexObj(&banner->obj, banner->pixels, w, h, GX_TF_RGBA8, GX_CLAMP, GX_CLAMP, GX_FALSE);
        GXInitTexObjLOD(&banner->obj, GX_LINEAR, GX_LINEAR, 0.0f, 0.0f, 0.0f, GX_FALSE, GX_FALSE, GX_ANISO_1);
        return TRUE;
    }
    decodeCmpr((const u8*)strip->textureHeader->data, w, h, rgba);
    decodeI4((const u8*)cut->textureHeader->data, w, h, shape);
    /* the word's columns: where the pale fill is */
    for (y = 0; y < h; y++) {
        for (x = 0; x < w; x++) {
            if (shape[y * w + x] > 0x80 && bannerLetter(rgba + (y * w + x) * 4)) {
                x0 = x < x0 ? x : x0;
                x1 = x > x1 ? x : x1;
            }
        }
    }
    /* with its outline and shadow (a little more to the right) */
    x0 -= 4;
    x1 += 6;
    if (x1 < x0 || x0 < 14 || x1 > w - 16) {
        return FALSE;
    }
    for (y = 0; y < h; y++) {
        Median m;
        u8 paint[3];
        medianClear(&m);
        for (x = 10; x < w - 12; x++) {
            if ((x < x0 - 2 || x > x1 + 2) && shape[y * w + x] > 0x80) {
                medianAdd(&m, rgba + (y * w + x) * 4);
            }
        }
        if (!medianGet(&m, paint)) {
            continue;
        }
        for (x = x0; x <= x1; x++) {
            memcpy(rgba + (y * w + x) * 4, paint, 3);
        }
    }
    for (y = 0; y < h; y++) {
        for (x = 0; x < w; x++) {
            u8* p = rgba + (y * w + x) * 4;
            u8* tile = banner->pixels + ((y / 4) * (w / 4) + x / 4) * 64;
            const int at = ((y & 3) * 4 + (x & 3)) * 2;
            if (hue != 0.0f) {
                hueShift(p, hue);
            }
            tile[at] = shape[y * w + x];
            tile[at + 1] = p[0];
            tile[32 + at] = p[1];
            tile[32 + at + 1] = p[2];
        }
    }
    GXInitTexObj(&banner->obj, banner->pixels, w, h, GX_TF_RGBA8, GX_CLAMP, GX_CLAMP, GX_FALSE);
    GXInitTexObjLOD(&banner->obj, GX_LINEAR, GX_LINEAR, 0.0f, 0.0f, 0.0f, GX_FALSE, GX_FALSE, GX_ANISO_1);
    return TRUE;
}

static BOOL bannerMade(WindowWork* wp, Banner* banner, float hue) {
    TEXPalette* tpl = (TEXPalette*)*wp->res->data;
    TEXDescriptor* strip = TEXGet(tpl, 0x1F);
    const void* from = strip != NULL && strip->textureHeader != NULL ? strip->textureHeader->data : NULL;
    if (from != banner->from || banner->generation != portRemakeUiGeneration()) {
        banner->from = from;
        banner->generation = portRemakeUiGeneration();
        banner->ready = from != NULL && makeBanner(banner, tpl, hue);
    }
    return banner->ready;
}

static BOOL bannerReady(WindowWork* wp) {
    return bannerMade(wp, &sBanner, sSettingsTab.hue);
}

/* A category's picture: the game's own icons (by their ids in every
 * release, icon_ids.h), one or two of them composed. */
typedef struct Picture {
    s32 icon[2];
    f32 dx[2], dy[2], scale[2];
} Picture;

static Picture picture(const Row* r) {
    static const struct {
        const char* tab;
        Picture p;
    } kPictures[] = {
        {"Gameplay", {{ICON_146, -1}, {0}, {0}, {0.8f}}},     /* Mario's boots */
        {"Enhancements", {{ICON_102, -1}, {0}, {0}, {0.8f}}}, /* a Shine Sprite */
        /* 0.6.0's tabs (port/settings/settings_layout.cpp): the hero's own head (Play as: the pick's), the boots
           that help him along, a Shine Sprite for what is added, and the Journal's book */
        {"Adventure", {{ICON_19E, -1}, {0}, {0}, {0.8f}}},
        {"Helpers", {{ICON_146, -1}, {0}, {0}, {0.8f}}},
        {"Extras", {{ICON_102, -1}, {0}, {0}, {0.8f}}},
        {"Journal", {{ICON_117, -1}, {0}, {0}, {0.8f}}},
        {"Display", {{ICON_10B, -1}, {0}, {0}, {0.8f}}},      /* the Mailbox SP: a screen */
        {"Graphics", {{ICON_01B, -1}, {0}, {0}, {0.8f}}},     /* a painted picture */
        {"Interface", {{ICON_19F, -1}, {0}, {0}, {0.8f}}},    /* the HUD's HP heart */
        {"Audio", {{ICON_016, -1}, {0}, {0}, {0.8f}}},        /* a music note */
        {"Controls", {{ICON_212, -1}, {0}, {0}, {0.52f}}},    /* the control pad */
        {"Multiplayer", {{ICON_19E, ICON_155}, {-6.0f, 7.0f}, {3.0f, -3.0f}, {0.62f, 0.62f}}}, /* Mario and Goombella */
        {"Accessibility", {{ICON_008, -1}, {0}, {0}, {0.66f}}}, /* two hearts: care */
        {"Language", {{ICON_117, -1}, {0}, {0}, {0.8f}}},      /* a book */
        {"Saves", {{ICON_134, -1}, {0}, {0}, {0.8f}}},         /* a written page */
        {"General", {{ICON_107, -1}, {0}, {0}, {0.8f}}},       /* a cog */
    };
    static const Picture kPhoto = {{ICON_03B, ICON_19E}, {0.0f, 0.0f}, {0.0f, 1.0f}, {0.8f, 0.4f}}; /* Mario in a frame */
    static const Picture kAll = {{ICON_191, -1}, {0}, {0}, {0.8f}};                                  /* the Strange Sack */
    static const Picture kRestart = {{ICON_034, -1}, {0}, {0}, {0.8f}};                              /* round arrows */
    static const Picture kVersus = {{ICON_19E, ICON_19E}, {-7.0f, 7.0f}, {3.0f, -3.0f}, {0.62f, 0.62f}}; /* the brothers */
    /* the Remake page and Enhancements' pages: an item's own icon each */
    static const struct {
        const char* tab;
        int item, second; /* second: the game's icon beside it, or -1 */
    } kItemPictures[] = {
        {"Presets", ITEM_SUPER_SHROOM, -1}, /* (Classic+'s picture: the setup) */
        {"Remake", ITEM_DIAMOND_STAR, -1},
        {"Field", ITEM_MAGICAL_MAP, -1},
        {"Battle", ITEM_POW_BLOCK, -1},
        {"Characters", ITEM_L_EMBLEM, ICON_155}, /* Luigi's emblem and Goombella */
        {"Items and badges", ITEM_MUSHROOM, -1},
        {"Story", ITEM_RAGGED_DIARY, -1},
        {"Lists", ITEM_OLD_LETTER, -1},
        {"Restorations", ITEM_ULTRA_STONE, -1},
        {"Your games", ITEM_MAILBOX_SP, -1}, /* the game's own handheld */
        {"Paper Mario 64", ITEM_SHOOTING_STAR, -1},
        {"Games and mods", ITEM_MAILBOX_SP, -1}, /* (0.6.0's tabs: your other games, on the game's handheld) */
        {"Tools", ITEM_ULTRA_STONE, -1},
        {"Wardrobe", ITEM_L_EMBLEM, -1},
    };
    size_t i;
    for (i = 0; (r->kind == KIND_CATEGORY || r->kind == KIND_HEADING) && !r->group &&
                i < sizeof(kItemPictures) / sizeof(kItemPictures[0]);
         i++) {
        if (strcmp(r->label, kItemPictures[i].tab) == 0) {
            Picture p = {{itemDataTable[kItemPictures[i].item].icon_id, kItemPictures[i].second}, {0}, {0}, {0.8f}};
            if (kItemPictures[i].second >= 0) { /* (two, as Multiplayer's) */
                p.dx[0] = -6.0f;
                p.dx[1] = 7.0f;
                p.dy[0] = 3.0f;
                p.dy[1] = -3.0f;
                p.scale[0] = p.scale[1] = 0.62f;
            }
            return p;
        }
    }
    if ((r->kind == KIND_CATEGORY || r->kind == KIND_HEADING) && strcmp(r->label, "Archipelago") == 0) {
        Picture p = {{PORT_ICON_AP, -1}, {0}, {0}, {0.8f}}; /* the AP item (art/recipes/archipelago.recipe) */
        return p;
    }
    if ((r->kind == KIND_CATEGORY || r->kind == KIND_HEADING) && strcmp(r->label, "Randomizer") == 0) { /* a Star Piece (the item's own icon) */
        Picture p = {{itemDataTable[ITEM_STAR_PIECE].icon_id, -1}, {0}, {0}, {0.8f}};
        return p;
    }
    if (((r->kind == KIND_CATEGORY || r->kind == KIND_HEADING) && strcmp(r->label, "Modes") == 0) ||
        r->kind == KIND_GROUP || r->kind == KIND_LEAVE ||
        (r->kind == KIND_HEADING && r->group)) { /* the Glitz Pit's Champ's Belt */
        Picture p = {{itemDataTable[ITEM_CHAMPS_BELT].icon_id, -1}, {0}, {0}, {0.8f}};
        return p;
    }
    if (r->kind == KIND_REMAKELOOK) { /* a Shine Sprite: the remake's preset's picture too */
        Picture p = {{itemDataTable[ITEM_SHINE_SPRITE].icon_id, -1}, {0}, {0}, {0.8f}};
        return p;
    }
    if (r->kind == KIND_PHOTO || r->kind == KIND_MAPEDIT) {
        return kPhoto;
    }
    if (r->kind == KIND_VERSUS) {
        return kVersus;
    }
    if (r->kind == KIND_ALL) {
        return kAll;
    }
    if (r->kind == KIND_SEARCH || (r->kind == KIND_HEADING && strcmp(r->label, SEARCH_TAB) == 0)) {
        Picture p = {{ICON_155, -1}, {0}, {0}, {0.8f}}; /* Goombella: she looks things up */
        return p;
    }
    if (r->kind == KIND_RESTART) {
        return kRestart;
    }
    if (r->kind == KIND_LAUNCHER) { /* the House Key: home */
        Picture p = {{itemDataTable[ITEM_HOUSE_KEY].icon_id, -1}, {0}, {0}, {0.8f}};
        return p;
    }
    for (i = 0; i < sizeof(kPictures) / sizeof(kPictures[0]); i++) {
        if (strcmp(r->label, kPictures[i].tab) == 0) {
            return kPictures[i].p;
        }
    }
    return kPictures[sizeof(kPictures) / sizeof(kPictures[0]) - 1].p; /* (another: the cog) */
}

/* a Modes hub button's picture (port/include/port/modes_hub.h): the recipe's sticker, or the game's
 * icon it is made from; FALSE: neither (the Modes page's own picture then) */
static BOOL hubPictureDisp(const Row* r, f32 x, f32 y, f32 scale, GXColor c) {
    const char* button = r->kind == KIND_GROUP ? r->label : r->kind == KIND_HEADING && r->group ? r->tab : NULL;
    GXTexObj obj;
    f32 w, h;
    int icon = -1;
    if (button == NULL) {
        return FALSE;
    }
    if (portModesHubPicture(button, &obj, &w, &h, &icon)) {
        tintedQuad(&obj, x, y, w * scale, h * scale, c);
        return TRUE;
    }
    if (icon >= 0) {
        winIconInit();
        winIconSet(icon, (Vec){x, y, 0.0f}, (Vec){0.8f * scale, 0.8f * scale, 1.0f}, c);
        return TRUE;
    }
    return FALSE;
}

static void pictureDisp(const Row* r, f32 x, f32 y, f32 scale, GXColor c) {
    const Picture p = picture(r);
    int i;
    if (hubPictureDisp(r, x, y, scale, c)) {
        return;
    }
    winIconInit();
    for (i = 0; i < 2 && p.icon[i] >= 0; i++) {
        const f32 s = p.scale[i] * scale;
        if (r->kind == KIND_VERSUS) {
            portLuigiFaceForce(i); /* (versus is the brothers whoever is the pick: Mario's head, then Luigi's) */
        }
        winIconSet(p.icon[i], (Vec){x + p.dx[i] * scale, y + p.dy[i] * scale, 0.0f}, (Vec){s, s, 1.0f}, c);
    }
    portLuigiFaceForce(-1);
}

/* a front page button at (x, y): as the Journal draws its entries, the
 * cursor's lifted over its shadow, the others a little shaded (lighter than the Journal's grey,
 * so every name reads at a glance); on it the
 * category's picture, and its name pale on a dark outline as the Journal's */
/* part: 1 the button alone, 2 its picture and name alone, 3 both (the cursor's, last). The others' names go on after
 * every button: each button overlaps the one above by a little, and drawn button by button the next one hid the
 * descenders of the name above ("Accessibilitu", "Displau", 11-19) */
#define BANNER_PLATE 1
#define BANNER_WORDS 2
static void bannerDisp(WindowWork* wp, const Row* r, f32 x, f32 y, int selected, f32 lift, int part) {
    const u8 k = selected ? 0xFF : 0xC8;
    const GXColor c = {k, k, k, 0xFF};
    const GXColor dark = {(u8)(0x3A * k / 0xFF), (u8)(0x1C * k / 0xFF), (u8)(0x66 * k / 0xFF), 0xFF};
    const GXColor fill = {(u8)(0xF6 * k / 0xFF), (u8)(0xEA * k / 0xFF), (u8)(0xF4 * k / 0xFF), 0xFF};
    const char* name = rowLabel(r);
    const int hub = r->kind == KIND_GROUP; /* (its sticker wider than an icon: the name a little right) */
    const f32 room = BANNER_W - (hub ? 68.0f : 58.0f);
    f32 full, sx;
    if (bannerReady(wp)) {
        if (selected && (part & BANNER_PLATE)) {
            tintedQuad(&sBanner.obj, x, y, BANNER_W, BANNER_TEX_H, (GXColor){0x00, 0x00, 0x00, 0x80});
        }
        if (selected) {
            x -= 8.0f;
            y += lift; /* (frontLift: clear of the button above) */
        }
        if (part & BANNER_PLATE) {
            tintedQuad(&sBanner.obj, x, y, BANNER_W, BANNER_TEX_H, c);
        }
    } else if (selected) {
        x -= 8.0f;
        y += lift;
    }
    if (!(part & BANNER_WORDS)) {
        return;
    }
    pictureDisp(r, x - BANNER_W / 2.0f + (hub ? 20.0f : 24.0f), y - 1.0f, 1.0f, c);
    /* the name in the rest, in its middle; narrower letters when long */
    full = (f32)FontGetMessageWidth(name);
    sx = full * 0.8f > room ? room / full : 0.8f;
    portTextFit("settings-button", name, full * 0.8f, room, 1);
    outlinedText(x - BANNER_W / 2.0f + (hub ? 58.0f : 48.0f) + (room - full * sx) / 2.0f, y + 10.0f, sx, 0.8f, dark,
                 fill, name);
}

/* The title menu's buttons (port/include/port/title_menu.h): a front page button as above, s times its
 * size (the whole of it: the banner, the lift, the icons and the word), with one or two of the game's
 * icons (-1: none) and a word, at alpha a (their drop-in) */
void portPauseTitleButton(WindowWork* wp, float x, float y, float s, const char* name, int icon, int icon2,
                          int selected, int a) {
    const u8 k = selected ? 0xFF : 0xC8;
    const GXColor c = {k, k, k, (u8)a};
    const GXColor dark = {(u8)(0x3A * k / 0xFF), (u8)(0x1C * k / 0xFF), (u8)(0x66 * k / 0xFF), (u8)a};
    const GXColor fill = {(u8)(0xF6 * k / 0xFF), (u8)(0xEA * k / 0xFF), (u8)(0xF4 * k / 0xFF), (u8)a};
    const f32 bw = BANNER_W * s, room = (BANNER_W - (icon2 >= 0 ? 68.0f : 54.0f)) * s, lift = 8.0f * s;
    f32 full, sx;
    if (bannerReady(wp)) {
        if (selected) {
            tintedQuad(&sBanner.obj, x, y, bw, BANNER_TEX_H * s, (GXColor){0x00, 0x00, 0x00, (u8)(a / 2)});
            x -= lift;
            y += lift;
        }
        tintedQuad(&sBanner.obj, x, y, bw, BANNER_TEX_H * s, c);
    } else if (selected) {
        x -= lift;
        y += lift;
    }
    winIconInit();
    /* (two: side by side, a little smaller, as Multiplayer's; a little further left and the word 8 further right:
       at 4:3 Goombella's face touched "Multiplayer") */
    if (icon >= 0 && icon2 >= 0) {
        winIconSet(icon, (Vec){x - bw / 2.0f + 16.0f * s, y + 2.0f * s, 0.0f}, (Vec){0.62f * s, 0.62f * s, 1.0f}, c);
        winIconSet(icon2, (Vec){x - bw / 2.0f + 28.0f * s, y - 4.0f * s, 0.0f}, (Vec){0.62f * s, 0.62f * s, 1.0f}, c);
    } else if (icon >= 0) {
        winIconSet(icon, (Vec){x - bw / 2.0f + 24.0f * s, y - 1.0f * s, 0.0f}, (Vec){0.8f * s, 0.8f * s, 1.0f}, c);
    }
    full = (f32)FontGetMessageWidth(name);
    /* (the label a little over the band's note under it, 0.6, at 4:3 where the buttons are 0.6 of their size) */
#define TITLE_LABEL 1.05f
    sx = full * TITLE_LABEL * s > room ? room / full : TITLE_LABEL * s;
    portTextFit("title-button", name, full * TITLE_LABEL * s, room, 1);
    outlinedText(x - bw / 2.0f + 44.0f * s + (icon2 >= 0 ? 14.0f * s : 0.0f) + (room - full * sx) / 2.0f, y + 12.5f * s, sx, TITLE_LABEL * s, dark,
                 fill, name);
}

/* how far up the Journal's chosen entry stands (win_log.c sets it: the game's 8 for its six entries a row apart;
 * less once Paper Cut's entries bring the rows closer, where 8 laid the chosen one over the one above) */
float gPortJournalSelLift = 8.0f;
int gPortJournalPass;

/* The Journal's Photos entry (port/include/port/photo.h): its button as the Journal's own, made as the front
 * page's are but its blue kept (the Journal's 224 wide), Mario in a frame and its word on it as theirs */
void portPhotoJournalButton(WindowWork* wp, float x, float y, int selected) {
    const u8 k = selected ? 0xFF : 0x80;
    const GXColor c = {k, k, k, 0xFF};
    const GXColor dark = {(u8)(0x14 * k / 0xFF), (u8)(0x2C * k / 0xFF), (u8)(0x6E * k / 0xFF), 0xFF};
    const GXColor fill = {(u8)(0xF2 * k / 0xFF), (u8)(0xF4 * k / 0xFF), (u8)(0xFA * k / 0xFF), 0xFF};
    const char* name = portTrGame("Photos");
    const f32 w = (f32)BANNER_TEX_W, room = w - 64.0f;
    const Row photo = {.kind = KIND_PHOTO};
    f32 full, sx;
    if (bannerMade(wp, &sJournalBanner, 0.0f)) {
        if (selected) {
            if (gPortJournalPass != 2) {
                tintedQuad(&sJournalBanner.obj, x, y, w, BANNER_TEX_H, (GXColor){0x00, 0x00, 0x00, 0x80});
            }
            x -= 8.0f;
            y += gPortJournalSelLift;
        }
        if (gPortJournalPass != 2) {
            tintedQuad(&sJournalBanner.obj, x, y, w, BANNER_TEX_H, c);
        }
    } else if (selected) {
        x -= 8.0f;
        y += gPortJournalSelLift;
    }
    if (gPortJournalPass == 1) {
        return; /* (its picture and name in the second pass, over the buttons below it: win_log.c) */
    }
    pictureDisp(&photo, x - w / 2.0f + 28.0f, y - 1.0f, 1.0f, c);
    full = (f32)FontGetMessageWidth(name);
    sx = full * JOURNAL_LABEL > room ? room / full : JOURNAL_LABEL;
    outlinedText(x - w / 2.0f + 50.0f + (room - full * sx) / 2.0f, y + 12.0f, sx, JOURNAL_LABEL, dark, fill, name);
}

/* The Journal's Stats entry (port/include/port/stats.h): the same button as the Photos', the Champ's Belt on it */
void portStatsJournalButton(WindowWork* wp, float x, float y, int selected) {
    const u8 k = selected ? 0xFF : 0x80;
    const GXColor c = {k, k, k, 0xFF};
    const GXColor dark = {(u8)(0x14 * k / 0xFF), (u8)(0x2C * k / 0xFF), (u8)(0x6E * k / 0xFF), 0xFF};
    const GXColor fill = {(u8)(0xF2 * k / 0xFF), (u8)(0xF4 * k / 0xFF), (u8)(0xFA * k / 0xFF), 0xFF};
    const char* name = portTrGame("Records");
    const f32 w = (f32)BANNER_TEX_W, room = w - 64.0f;
    f32 full, sx;
    if (bannerMade(wp, &sJournalBanner, 0.0f)) {
        if (selected) {
            if (gPortJournalPass != 2) {
                tintedQuad(&sJournalBanner.obj, x, y, w, BANNER_TEX_H, (GXColor){0x00, 0x00, 0x00, 0x80});
            }
            x -= 8.0f;
            y += gPortJournalSelLift;
        }
        if (gPortJournalPass != 2) {
            tintedQuad(&sJournalBanner.obj, x, y, w, BANNER_TEX_H, c);
        }
    } else if (selected) {
        x -= 8.0f;
        y += gPortJournalSelLift;
    }
    if (gPortJournalPass == 1) {
        return; /* (its picture and name in the second pass, over the buttons below it: win_log.c) */
    }
    winIconInit();
    winIconSet(itemDataTable[ITEM_CHAMPS_BELT].icon_id, (Vec){x - w / 2.0f + 28.0f, y - 1.0f, 0.0f},
               (Vec){0.7f, 0.7f, 1.0f}, c);
    full = (f32)FontGetMessageWidth(name);
    sx = full * JOURNAL_LABEL > room ? room / full : JOURNAL_LABEL;
    outlinedText(x - w / 2.0f + 50.0f + (room - full * sx) / 2.0f, y + 12.0f, sx, JOURNAL_LABEL, dark, fill, name);
}

/* The Journal's Tracker entry (port/include/port/rando_tracker.h): the same button, the Magical Map on it */
void portTrackerJournalButton(WindowWork* wp, float x, float y, int selected) {
    const u8 k = selected ? 0xFF : 0x80;
    const GXColor c = {k, k, k, 0xFF};
    const GXColor dark = {(u8)(0x14 * k / 0xFF), (u8)(0x2C * k / 0xFF), (u8)(0x6E * k / 0xFF), 0xFF};
    const GXColor fill = {(u8)(0xF2 * k / 0xFF), (u8)(0xF4 * k / 0xFF), (u8)(0xFA * k / 0xFF), 0xFF};
    const char* name = portTrGame("Tracker");
    const f32 w = (f32)BANNER_TEX_W, room = w - 64.0f;
    f32 full, sx;
    if (bannerMade(wp, &sJournalBanner, 0.0f)) {
        if (selected) {
            if (gPortJournalPass != 2) {
                tintedQuad(&sJournalBanner.obj, x, y, w, BANNER_TEX_H, (GXColor){0x00, 0x00, 0x00, 0x80});
            }
            x -= 8.0f;
            y += gPortJournalSelLift;
        }
        if (gPortJournalPass != 2) {
            tintedQuad(&sJournalBanner.obj, x, y, w, BANNER_TEX_H, c);
        }
    } else if (selected) {
        x -= 8.0f;
        y += gPortJournalSelLift;
    }
    if (gPortJournalPass == 1) {
        return; /* (its picture and name in the second pass, over the buttons below it: win_log.c) */
    }
    winIconInit();
    winIconSet(itemDataTable[ITEM_MAGICAL_MAP].icon_id, (Vec){x - w / 2.0f + 28.0f, y - 1.0f, 0.0f},
               (Vec){0.7f, 0.7f, 1.0f}, c);
    full = (f32)FontGetMessageWidth(name);
    sx = full * JOURNAL_LABEL > room ? room / full : JOURNAL_LABEL;
    outlinedText(x - w / 2.0f + 50.0f + (room - full * sx) / 2.0f, y + 12.0f, sx, JOURNAL_LABEL, dark, fill, name);
}

/* The Journal's Quests entry (port/include/port/journal_quests.h): the same button, the Trouble Center's mail on it */
void portQuestJournalButton(WindowWork* wp, float x, float y, int selected) {
    const u8 k = selected ? 0xFF : 0x80;
    const GXColor c = {k, k, k, 0xFF};
    const GXColor dark = {(u8)(0x14 * k / 0xFF), (u8)(0x2C * k / 0xFF), (u8)(0x6E * k / 0xFF), 0xFF};
    const GXColor fill = {(u8)(0xF2 * k / 0xFF), (u8)(0xF4 * k / 0xFF), (u8)(0xFA * k / 0xFF), 0xFF};
    const char* name = portTrGame("Quests");
    const f32 w = (f32)BANNER_TEX_W, room = w - 64.0f;
    f32 full, sx;
    if (bannerMade(wp, &sJournalBanner, 0.0f)) {
        if (selected) {
            if (gPortJournalPass != 2) {
                tintedQuad(&sJournalBanner.obj, x, y, w, BANNER_TEX_H, (GXColor){0x00, 0x00, 0x00, 0x80});
            }
            x -= 8.0f;
            y += gPortJournalSelLift;
        }
        if (gPortJournalPass != 2) {
            tintedQuad(&sJournalBanner.obj, x, y, w, BANNER_TEX_H, c);
        }
    } else if (selected) {
        x -= 8.0f;
        y += gPortJournalSelLift;
    }
    if (gPortJournalPass == 1) {
        return; /* (its picture and name in the second pass, over the buttons below it: win_log.c) */
    }
    winIconInit();
    winIconSet(itemDataTable[ITEM_MAILBOX_SP].icon_id, (Vec){x - w / 2.0f + 28.0f, y - 1.0f, 0.0f},
               (Vec){0.7f, 0.7f, 1.0f}, c);
    full = (f32)FontGetMessageWidth(name);
    sx = full * JOURNAL_LABEL > room ? room / full : JOURNAL_LABEL;
    outlinedText(x - w / 2.0f + 50.0f + (room - full * sx) / 2.0f, y + 12.0f, sx, JOURNAL_LABEL, dark, fill, name);
}

/* The Journal's Card players entry (port/include/port/cards_journey.h): the same button, the Pianta Parlor's
 * Special Card on it */
void portCardsJournalButton(WindowWork* wp, float x, float y, int selected) {
    const u8 k = selected ? 0xFF : 0x80;
    const GXColor c = {k, k, k, 0xFF};
    const GXColor dark = {(u8)(0x14 * k / 0xFF), (u8)(0x2C * k / 0xFF), (u8)(0x6E * k / 0xFF), 0xFF};
    const GXColor fill = {(u8)(0xF2 * k / 0xFF), (u8)(0xF4 * k / 0xFF), (u8)(0xFA * k / 0xFF), 0xFF};
    const char* name = portTrGame("Card players");
    const f32 w = (f32)BANNER_TEX_W, room = w - 64.0f;
    f32 full, sx;
    if (bannerMade(wp, &sJournalBanner, 0.0f)) {
        if (selected) {
            if (gPortJournalPass != 2) {
                tintedQuad(&sJournalBanner.obj, x, y, w, BANNER_TEX_H, (GXColor){0x00, 0x00, 0x00, 0x80});
            }
            x -= 8.0f;
            y += gPortJournalSelLift;
        }
        if (gPortJournalPass != 2) {
            tintedQuad(&sJournalBanner.obj, x, y, w, BANNER_TEX_H, c);
        }
    } else if (selected) {
        x -= 8.0f;
        y += gPortJournalSelLift;
    }
    if (gPortJournalPass == 1) {
        return; /* (its picture and name in the second pass, over the buttons below it: win_log.c) */
    }
    winIconInit();
    winIconSet(itemDataTable[ITEM_SPECIAL_CARD].icon_id, (Vec){x - w / 2.0f + 28.0f, y - 1.0f, 0.0f},
               (Vec){0.7f, 0.7f, 1.0f}, c);
    full = (f32)FontGetMessageWidth(name);
    sx = full * JOURNAL_LABEL > room ? room / full : JOURNAL_LABEL;
    outlinedText(x - w / 2.0f + 50.0f + (room - full * sx) / 2.0f, y + 12.0f, sx, JOURNAL_LABEL, dark, fill, name);
}

/* The Journal's Recap entry (port/include/port/story_recap.h): the same button, the hero's face on it (the
 * status bar's: the Play as pick's) */
void portStoryRecapJournalButton(WindowWork* wp, float x, float y, int selected) {
    const u8 k = selected ? 0xFF : 0x80;
    const GXColor c = {k, k, k, 0xFF};
    const GXColor dark = {(u8)(0x14 * k / 0xFF), (u8)(0x2C * k / 0xFF), (u8)(0x6E * k / 0xFF), 0xFF};
    const GXColor fill = {(u8)(0xF2 * k / 0xFF), (u8)(0xF4 * k / 0xFF), (u8)(0xFA * k / 0xFF), 0xFF};
    const char* name = portTrGame("Recap");
    const f32 w = (f32)BANNER_TEX_W, room = w - 64.0f;
    f32 full, sx;
    if (bannerMade(wp, &sJournalBanner, 0.0f)) {
        if (selected) {
            if (gPortJournalPass != 2) {
                tintedQuad(&sJournalBanner.obj, x, y, w, BANNER_TEX_H, (GXColor){0x00, 0x00, 0x00, 0x80});
            }
            x -= 8.0f;
            y += gPortJournalSelLift;
        }
        if (gPortJournalPass != 2) {
            tintedQuad(&sJournalBanner.obj, x, y, w, BANNER_TEX_H, c);
        }
    } else if (selected) {
        x -= 8.0f;
        y += gPortJournalSelLift;
    }
    if (gPortJournalPass == 1) {
        return; /* (its picture and name in the second pass, over the buttons below it: win_log.c) */
    }
    winIconInit();
    winIconSet(ICON_1A3, (Vec){x - w / 2.0f + 28.0f, y - 1.0f, 0.0f}, (Vec){0.6f, 0.6f, 1.0f}, c);
    full = (f32)FontGetMessageWidth(name);
    sx = full * JOURNAL_LABEL > room ? room / full : JOURNAL_LABEL;
    outlinedText(x - w / 2.0f + 50.0f + (room - full * sx) / 2.0f, y + 12.0f, sx, JOURNAL_LABEL, dark, fill, name);
}

/* The Journal's Scrapbook entry (port/include/port/scrapbook.h): the same button, the Ragged Diary on it; the
 * Progress book in its place (port/include/port/progress_hub.h), the Diamond Star */
void portScrapbookJournalButton(WindowWork* wp, float x, float y, int selected) {
    const u8 k = selected ? 0xFF : 0x80;
    const GXColor c = {k, k, k, 0xFF};
    const GXColor dark = {(u8)(0x14 * k / 0xFF), (u8)(0x2C * k / 0xFF), (u8)(0x6E * k / 0xFF), 0xFF};
    const GXColor fill = {(u8)(0xF2 * k / 0xFF), (u8)(0xF4 * k / 0xFF), (u8)(0xFA * k / 0xFF), 0xFF};
    const int hub = portProgressHubOn();
    const char* name = portTrGame(hub ? "Progress" : "Scrapbook");
    const f32 w = (f32)BANNER_TEX_W, room = w - 64.0f;
    f32 full, sx;
    if (bannerMade(wp, &sJournalBanner, 0.0f)) {
        if (selected) {
            if (gPortJournalPass != 2) {
                tintedQuad(&sJournalBanner.obj, x, y, w, BANNER_TEX_H, (GXColor){0x00, 0x00, 0x00, 0x80});
            }
            x -= 8.0f;
            y += gPortJournalSelLift;
        }
        if (gPortJournalPass != 2) {
            tintedQuad(&sJournalBanner.obj, x, y, w, BANNER_TEX_H, c);
        }
    } else if (selected) {
        x -= 8.0f;
        y += gPortJournalSelLift;
    }
    if (gPortJournalPass == 1) {
        return; /* (its picture and name in the second pass, over the buttons below it: win_log.c) */
    }
    winIconInit();
    winIconSet(itemDataTable[hub ? ITEM_DIAMOND_STAR : ITEM_RAGGED_DIARY].icon_id, (Vec){x - w / 2.0f + 28.0f, y - 1.0f, 0.0f},
               (Vec){0.7f, 0.7f, 1.0f}, c);
    full = (f32)FontGetMessageWidth(name);
    sx = full * JOURNAL_LABEL > room ? room / full : JOURNAL_LABEL;
    outlinedText(x - w / 2.0f + 50.0f + (room - full * sx) / 2.0f, y + 12.0f, sx, JOURNAL_LABEL, dark, fill, name);
}

/* The Journal's Paper Mario 64 Tattle Log entry (port/include/port/pm64_media.h): the same button, Goombario
 * from the linked ROM on it (his first raster), the Tattle Log's icon without one */
void portPm64JournalButton(WindowWork* wp, float x, float y, int selected) {
    const u8 k = selected ? 0xFF : 0x80;
    const GXColor c = {k, k, k, 0xFF};
    const GXColor dark = {(u8)(0x14 * k / 0xFF), (u8)(0x2C * k / 0xFF), (u8)(0x6E * k / 0xFF), 0xFF};
    const GXColor fill = {(u8)(0xF2 * k / 0xFF), (u8)(0xF4 * k / 0xFF), (u8)(0xFA * k / 0xFF), 0xFF};
    const char* name = portTrGame("Paper Mario");
    const f32 w = (f32)BANNER_TEX_W, room = w - 64.0f;
    const Pm64Sprite* g = portPm64NpcSprite(PM64_SPR_WORLD_GOOMBARIO);
    const void* tex;
    int rw, rh, tw, th;
    f32 full, sx;
    if (bannerMade(wp, &sJournalBanner, 0.0f)) {
        if (selected) {
            if (gPortJournalPass != 2) {
                tintedQuad(&sJournalBanner.obj, x, y, w, BANNER_TEX_H, (GXColor){0x00, 0x00, 0x00, 0x80});
            }
            x -= 8.0f;
            y += gPortJournalSelLift;
        }
        if (gPortJournalPass != 2) {
            tintedQuad(&sJournalBanner.obj, x, y, w, BANNER_TEX_H, c);
        }
    } else if (selected) {
        x -= 8.0f;
        y += gPortJournalSelLift;
    }
    if (gPortJournalPass == 1) {
        return; /* (its picture and name in the second pass, over the buttons below it: win_log.c) */
    }
    if (g != NULL && portPm64SpriteRaster(g, 0, &rw, &rh, NULL) && (tex = portPm64RasterTexture(g, 0, -1, &tw, &th)) != NULL) {
        const f32 sc = 30.0f / (f32)(rw > rh ? rw : rh);
        portPm64Quad2D(tex, tw, th, (f32)rw / (f32)tw, (f32)rh / (f32)th, x - w / 2.0f + 28.0f, y - 1.0f, rw * sc,
                       rh * sc, (u32)k << 24 | (u32)k << 16 | (u32)k << 8 | 0xFFu);
    }
    full = (f32)FontGetMessageWidth(name);
    sx = full * JOURNAL_LABEL > room ? room / full : JOURNAL_LABEL;
    outlinedText(x - w / 2.0f + 50.0f + (room - full * sx) / 2.0f, y + 12.0f, sx, JOURNAL_LABEL, dark, fill, name);
}

/* the Journal's book's pieces (win.tpl 0x26-0x34), each over w x h from its
 * top left, as winBookGX lays them */
static void bookTex(WindowWork* wp, s32 id, f32 x, f32 y, f32 w, f32 h) {
    GXTexObj obj;
    Mtx m;
    TEXGetGXTexObjFromPalette((TEXPalette*)*wp->res->data, &obj, id);
    GXInitTexObjLOD(&obj, GX_LINEAR, GX_LINEAR, 0.0f, 0.0f, 0.0f, GX_FALSE, GX_FALSE, GX_ANISO_1);
    GXLoadTexObj(&obj, GX_TEXMAP0);
    GXSetNumTexGens(1);
    GXSetTexCoordGen2(GX_TEXCOORD0, GX_TG_MTX2x4, GX_TG_TEX0, GX_TEXMTX0, GX_FALSE, GX_PTIDENTITY);
    PSMTXScale(m, w / GXGetTexObjWidth(&obj), h / GXGetTexObjHeight(&obj), 1.0f);
    GXLoadTexMtxImm(m, GX_TEXMTX0, GX_MTX2x4);
    GXBegin(GX_QUADS, GX_VTXFMT0, 4);
    GXPosition3f32(x, y, 0.0f);
    GXTexCoord2f32(0.0f, 0.0f);
    GXPosition3f32(x, y - h, 0.0f);
    GXTexCoord2f32(0.0f, 1.0f);
    GXPosition3f32(x + w, y - h, 0.0f);
    GXTexCoord2f32(1.0f, 1.0f);
    GXPosition3f32(x + w, y, 0.0f);
    GXTexCoord2f32(1.0f, 0.0f);
}

/* The Tattle log's open book (winBookGX), w wide with pages h tall, its top
 * left at (x, y); one of its entries' torn paper slips under the heading */
static void bookGX(WindowWork* wp, f32 x, f32 y, f32 w, f32 h) {
    const f32 p = (w - 80.0f) / 2.0f; /* each page's edge, either side of the spine's 48 */
    const f32 yb = y - 8.0f - h;
    GXSetBlendMode(GX_BM_NONE, GX_BL_ONE, GX_BL_ZERO, GX_LO_CLEAR);
    GXSetZCompLoc(GX_FALSE);
    GXSetAlphaCompare(GX_GEQUAL, 0x80, GX_AOP_OR, GX_NEVER, 0);
    GXSetZMode(GX_FALSE, GX_ALWAYS, GX_FALSE);
    GXSetFog(GX_FOG_NONE, 0.0f, 0.0f, 0.0f, 0.0f, (GXColor){0xFF, 0xFF, 0xFF, 0xFF});
    GXSetNumChans(0);
    GXSetChanCtrl(GX_COLOR0A0, GX_FALSE, GX_SRC_REG, GX_SRC_REG, GX_LIGHT_NULL, GX_DF_NONE, GX_AF_NONE);
    GXSetNumTevStages(1);
    GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD0, GX_TEXMAP0, GX_COLOR_NULL);
    GXSetTevOp(GX_TEVSTAGE0, GX_REPLACE);
    GXSetCullMode(GX_CULL_NONE);
    GXClearVtxDesc();
    GXSetVtxDesc(GX_VA_POS, GX_DIRECT);
    GXSetVtxDesc(GX_VA_TEX0, GX_DIRECT);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_POS, GX_POS_XYZ, GX_F32, 0);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_TEX0, GX_TEX_ST, GX_F32, 0);
    GXLoadPosMtxImm(camGetPtr(CAMERA_2D)->view, GX_PNMTX0);
    GXSetCurrentMtx(GX_PNMTX0);
    bookTex(wp, 0x33, x + 8.0f, y - 8.0f, w - 16.0f, h);
    bookTex(wp, 0x28, x, y, 16.0f, 8.0f);
    bookTex(wp, 0x2C, x + 16.0f, y, p, 8.0f);
    bookTex(wp, 0x26, x + 16.0f + p, y, 48.0f, 16.0f);
    bookTex(wp, 0x2D, x + 64.0f + p, y, p, 8.0f);
    bookTex(wp, 0x2A, x + 64.0f + 2.0f * p, y, 16.0f, 8.0f);
    bookTex(wp, 0x30, x, y - 8.0f, 8.0f, h);
    bookTex(wp, 0x32, x + 24.0f + p, y - 16.0f, 16.0f, h - 8.0f);
    bookTex(wp, 0x31, x + w - 8.0f, y - 8.0f, 8.0f, h);
    bookTex(wp, 0x29, x, yb, 16.0f, 16.0f);
    bookTex(wp, 0x2E, x + 16.0f, yb, p, 16.0f);
    bookTex(wp, 0x27, x + 16.0f + p, yb, 48.0f, 24.0f);
    bookTex(wp, 0x2F, x + 64.0f + p, yb, p, 16.0f);
    bookTex(wp, 0x2B, x + 64.0f + 2.0f * p, yb, 16.0f, 16.0f);
    if (!stripShown() && sBookSide == 0) {
        /* (the torn slip under the heading; a page of sub-tabs has no heading, and it showed as a faint squiggle
           under the first row) */
        bookTex(wp, 0x34, x + 16.0f, y - 12.0f, p, 32.0f);
    }
}

/* the cursor's number's - , + and bar (BAR_X0), at the row's line ry */
static void barDisp(const PortSettingsControl* c, f32 x, f32 ry, f32 s, GXColor ink) {
    /* the bar between the two keys, BAR_IN in from each (sliderPoint's ends); the knob a block, the part up to
       it filled; - and + two keys of one size, each a tinted square with its sign in the middle. The signs are
       strokes, not letters: the font's hyphen is short and sits low, off its key's middle (s: unused now) */
    const f32 x0 = x + BAR_X0 + BAR_PAD + BAR_IN, x1 = x + VALUE_X - BAR_PAD - BAR_IN, mid = ry - 9.0f * LARGE;
    const f32 raw = c->max > c->min ? (f32)(*c->value - c->min) / (f32)(c->max - c->min) : 0.0f;
    const f32 t = raw < 0.0f ? 0.0f : raw > 1.0f ? 1.0f : raw;
    const f32 key = 18.0f * LARGE, len = 10.0f * LARGE, th = 2.5f * LARGE;
    const GXColor track = {ink.r, ink.g, ink.b, 0x50};
    const GXColor face = {ink.r, ink.g, ink.b, 0x30};
    int i;
    (void)s;
    portPauseBox(x0, mid + 1.0f, x1 - x0, 2.0f, track);
    portPauseBox(x0, mid + 2.0f, (x1 - x0) * t, 4.0f, ink);
    portPauseBox(x0 + (x1 - x0) * t - 4.0f, mid + 8.0f, 8.0f, 16.0f, ink);
    for (i = 0; i < 2; i++) {
        const f32 cx = x + (i == 0 ? BAR_X0 + BAR_PAD / 2.0f : VALUE_X - BAR_PAD / 2.0f);
        portPauseBox(cx - key / 2.0f, mid + key / 2.0f, key, key, face);
        portPauseBox(cx - len / 2.0f, mid + th / 2.0f, len, th, ink);
        if (i == 1) {
            portPauseBox(cx - th / 2.0f, mid + len / 2.0f, th, len, ink);
        }
    }
    winFontInit();
}

/* The Experimental tag (port/include/port/labs.h) once per heading: a heading whose feature is Experimental, or
 * whose rows all are, wears it; its rows then don't (each row under an Experimental heading repeated it). The
 * heading row i stands under (a form's or a group's), -1 for none. */
static int headOf(const Row* rows, int i) {
    int j;
    for (j = i - 1; j >= 0; j--) {
        if (rows[j].kind == KIND_SUBHEAD || rows[j].kind == KIND_HEADING) {
            return rows[j].kind == KIND_SUBHEAD ? j : -1;
        }
    }
    return -1;
}

static int headTagged(const Row* rows, int count, int h) {
    int j, any = 0;
    if (h < 0 || rows[h].kind != KIND_SUBHEAD) {
        return 0;
    }
    if (rows[h].c.experimental) {
        return 1;
    }
    for (j = h + 1; j < count && rows[j].kind != KIND_SUBHEAD && rows[j].kind != KIND_HEADING; j++) {
        if (!rows[j].c.experimental) {
            return 0;
        }
        any = 1;
    }
    return any;
}

/* row i's own tag: it is Experimental and its heading doesn't say so already */
static int rowTagged(const Row* rows, int count, int i) {
    return rows[i].c.experimental && !headTagged(rows, count, headOf(rows, i));
}

/* the same for a row of the page shown or the one going (rowSlotsFor's measure: a row elsewhere, its own flag) */
static int rowTaggedAt(const Row* r) {
    if (r >= sRows && r < sRows + sCount) {
        return rowTagged(sRows, sCount, (int)(r - sRows));
    }
    if (r >= sOut && r < sOut + sOutCount) {
        return rowTagged(sOut, sOutCount, (int)(r - sOut));
    }
    return r->c.experimental != 0;
}

/* the tag (the "E" pill, port/ui_kit.h) after a name ending at labelEnd; the name is never made smaller for it
 * (the word's pill took its room out of the name's: "Large text" read tiny at 175%). The rows make its room: a choice
 * row the "E" and the name's gap don't fit beside the value goes on two lines (rowSlotsFor), another's value is
 * narrowed to leave PORT_UI_TAG_ROOM (tagRoomFor) */
static void tagAfter(f32 labelEnd, f32 y, f32 s) {
    portUiTag(labelEnd + PORT_UI_TAG_GAP, y, s, 0xFF);
    winFontInit();
}

/* the most a value right-aligned to valueEnd may take beside a tagged name ending at labelEnd */
static f32 tagRoomFor(f32 labelEnd, f32 valueEnd, f32 s) {
    const f32 w = valueEnd - (labelEnd + PORT_UI_TAG_GAP + portUiTagWidth(s) + PORT_UI_TAG_ROOM);
    return w > 8.0f ? w : 8.0f;
}

/* row i's heading wears its tag but is scrolled out of view above top: the row shows the "E" itself where it fits
   (Graphics' Area colours, under Remaster past the page's top, had the help's "still being tested" and no "E" in
   sight, r62_usspell). A form's rows (no flag of their own) show it on the first row in view: Boss Rush 2.0's
   Difficulty, Loadout and Start rows, under its tagged heading past the top, had no "E" in sight */
static int headTagHidden(const Row* rows, int count, int top, int i) {
    const int h = headOf(rows, i);
    return (rows[i].c.experimental || i == top) && h >= 0 && h < top && headTagged(rows, count, h);
}

/* a page's legend for the tag: the "E" pill and its word on the heading line, at the right page's start (the place
 * count, "3/12", stays at its end). Shown only while an "E" is drawn in view, whatever row the cursor is on: not for
 * a tag somewhere else in the category (the legend stood over Color-blind filter and Area colours with no "E" beside
 * them, r62_usspell), nor for the cursor's Experimental row whose own "E" isn't drawn (its help's first line says it) */
static void tagLegend(int show, f32 x, f32 y) {
    const GXColor grey = {0x60, 0x60, 0x60, 0xFF};
    const GXColor white = {0xFF, 0xFF, 0xFF, 0xFF};
    /* (a page of sub-tabs: the strip has the heading's line, so the legend goes on the book's lower edge, under the
       right page's left, in white on its green: at the top it lay over the first row) */
    /* (the two-page view keeps the strip over its pages, an open panel's too: the lower edge there as well; at the
       top it lay over the right page's title, the Modes pages' and a mode's own) */
    const int low = stripShown() || sBookSide != 0;
    const f32 s = low ? 0.5f : 0.62f;
    const f32 ly = low ? BOOK_TOP - 8.0f - BOOK_PAGE_H - 1.0f : BOOK_TOP - 20.0f;
    if (!show) {
        return;
    }
    f32 room = VALUE_X - 80.0f - 22.0f - portUiTagWidth(s);
    if (sBookSide != 0) {
        /* (the two-page view: VALUE_X is the page's, the room above went under nothing and the word was drawn
           mirrored, a negative width; the book's half) */
        room = BOOK_W / 2.0f - 60.0f - portUiTagWidth(s);
    }
    portUiTag(x + 14.0f, y + ly, s, 0xFF);
    winFontInit();
    fitText(x + 14.0f + portUiTagWidth(s) + 4.0f, y + ly, room, s, low ? white : grey, portTrGame(PORT_UI_TAG_WORD), 0);
}

/* --- Mode tags (port/include/port/mode_tags.h, Plan 2 G3): "2+ players", "after the story"... on the Modes hub's
 * pages --------------------------------------------------------------------------------------------------- */

/* the mode a row is part of on a Modes hub button's page (English, its Modes row's name), or NULL */
static const char* rowMode(const Row* r) {
    /* (layout B: a mode's row wherever it is, its panel's row too: Modes' sub-tabs, Multiplayer's party games; a row
       that is no mode's has no tags, portModeTags) */
    if ((!isModes(sCat) || sGroup < 0) && !(subTabsOn() && sCat >= 0 && sCat != sSearchCat)) {
        return NULL;
    }
    return r->form >= 0 && sForms[r->form]->section != NULL ? sForms[r->form]->section : r->label;
}

/* the mode row i starts, its tags drawn on it: its form's heading, or its first row where it has none, or a mode's
 * own row (a choice: Dungeon master; a section) */
static const char* rowModeStart(const Row* rows, int i) {
    const Row* r = &rows[i];
    if (r->form >= 0 && i > 0 &&
        (rows[i - 1].form == r->form || (rows[i - 1].kind == KIND_SUBHEAD && rows[i - 1].form < 0 && !rows[i - 1].group))) {
        return NULL; /* (inside its form: the heading or the first row has them) */
    }
    return r->kind == KIND_SUBHEAD && r->group ? NULL : rowMode(r);
}

/* a row's tags' width at the rows' scale s (0: none) and their words */
static f32 modeTagWidth(const Row* rows, int i, f32 s, char* words, int size) {
    if (portModeTags(rowModeStart(rows, i), words, size, 0, 1) <= 0) {
        return 0.0f;
    }
    return (f32)FontGetMessageWidth(words) * s * 0.78f + 14.0f;
}

/* the tags as one small pill in the page's own inks (a cream ground in a brown line, brown letters), right end at
 * right, its middle on the name's at y (the rows' letters' scale s) */
static void modeTagDisp(f32 right, f32 y, f32 s, const char* words) {
    const GXColor brown = {0x70, 0x54, 0x3A, 0xFF};
    const f32 ts = s * 0.78f, w = (f32)FontGetMessageWidth(words) * ts + 14.0f, h = 24.0f * ts + 2.0f;
    const f32 top = y - 12.0f * s + h / 2.0f;
    portUiFlat(right - w - 1.5f, top + 1.5f, w + 3.0f, h + 3.0f, 0x84684EFFu, (h + 3.0f) / 2.0f);
    portUiFlat(right - w, top, w, h, 0xF6EED6FFu, h / 2.0f);
    winFontInit();
    fitText(right - w + 7.0f, top - (h - 24.0f * ts) / 2.0f, w - 13.0f, ts, brown, words, 0);
}

/* a category's page on the book at (x, y): the category's picture and name
 * heading the left page, its rows' names there and their values on the right.
 * As the game's own lists (items, badges): every row in dark ink, the cursor's
 * shown by the hand and a band of highlight behind it; a row not available
 * now in a lighter ink. Each group's heading in the heading's violet over a
 * rule, a form's own heading in brown. */
/* Layout B's strip (stripLayout): the sub-tabs as tabs on the book's top edge, in the Settings tab's own painted
 * tab (the GameCube menu's violet tab; with Remake menus and windows, the remake's tab shape and its words, as
 * makeTab and tabDisp make them), stretched to each name. The others behind the book's edge, grey as the game's
 * tabs not chosen (front 0); the shown one in front, joined to its page (front 1). */
static void stripDisp(WindowWork* wp, f32 x, f32 y, int front) {
    f32 mid[MAX_SUBS], width[MAX_SUBS], sx;
    const int cur = stripCur();
    int i;
    stripLayout(mid, width, &sx);
    for (i = 0; i < sSubShownCount; i++) {
        const int on = i == cur;
        if (on != front) {
            continue;
        }
        portPauseStripTab(wp, x + mid[i], y + STRIP_MID + (on ? 2.0f : 0.0f), width[i], STRIP_H + (on ? 4.0f : 0.0f),
                          on, 0, sx, STRIP_LETTERS + (on ? 0.04f : 0.0f),
                          portTrGame(stripName(sSubTabs->subs[sSubShown[i]].name)));
    }
}

/* One tab of the strip (stripDisp's, port/include/port/menu3.h): w x h about (cx, cy), its word at sx across and sy
 * tall (narrowed to the tab). The one shown full bright; the others grey as the game's tabs not chosen; dim: greyer
 * still (a page with nobody on it: the Party tab's games). */
void portPauseStripTab(WindowWork* wp, f32 cx, f32 cy, f32 w, f32 h, int on, int dim, f32 sx, f32 sy,
                       const char* word) {
    const GXColor dark = {0x3A, 0x1C, 0x66, 0xFF}, pale = {0xF6, 0xEA, 0xF4, 0xFF};
    const GXColor plain = {0x6E, 0x5A, 0xB4, 0xFF};
    const u8 k = on ? 0xFF : dim ? 0x58 : 0x80; /* (as the game's tabs not chosen) */
    const GXColor c = {k, k, k, 0xFF};
    const GXColor shadow = {(u8)(dark.r * k / 0xFF), (u8)(dark.g * k / 0xFF), (u8)(dark.b * k / 0xFF), 0xFF};
    const GXColor fill = {(u8)(pale.r * k / 0xFF), (u8)(pale.g * k / 0xFF), (u8)(pale.b * k / 0xFF), 0xFF};
    if (paintedTab(wp, &sSettingsTab, -10000.0f, -10000.0f, 0.01f, c)) { /* (made, drawn nowhere) */
        tintedQuad(&sSettingsTab.obj, cx, cy, w, h, c);
        if (sSettingsTab.remake) {
            portRemakeLabelWord(word, ((unsigned)dark.r << 16) | ((unsigned)dark.g << 8) | dark.b, cx, cy, w, h,
                                ((unsigned)c.r << 24) | ((unsigned)c.g << 16) | ((unsigned)c.b << 8) | 0xFF);
            return;
        }
    } else {
        portUiFlat(cx - w / 2.0f, cy + h / 2.0f, w, h,
                   ((u32)(plain.r * k / 0xFF) << 24) | ((u32)(plain.g * k / 0xFF) << 16) |
                       ((u32)(plain.b * k / 0xFF) << 8) | 0xFFu,
                   8.0f);
    }
    {
        /* the word as the game's tabs carry theirs: pale on a dark outline, as tall as the strip lets it */
        const f32 full = (f32)FontGetMessageWidth(word);
        const f32 room = w - 8.0f;
        const f32 wx = full * sx > room && full > 0.0f ? room / full : sx;
        outlinedText(cx - full * wx / 2.0f, cy + sy * 13.0f, wx, sy, shadow, fill, word);
    }
}

/* another page's strip up and taking input this frame (menu3.h): the keyboard's Page Up and Page Down are its */
void portPauseStripHold(void) {
    sStripAt = VIGetRetraceCount();
}

/* row i's one line (pageDisp): the name's room *lwOut and the value's *vwOut (with the bar's barW), as drawn. The
 * name from the left, the value to the right: each its own page while they fit there, else the room of the two
 * shared (a long name past the fold over a short value, a translation's), and narrowed together only when even
 * that is too little; a row with no value, a note: all of it. Never the name under the value or its bar (lineEnds) */
static void lineFit(const Row* rows, int count, int top, int i, const char* text, f32 barW, f32 S, f32 M, f32* lwOut,
                    f32* vwOut) {
    const Row* r = &rows[i];
    const f32 room = VALUE_X - ROW_X - VALUE_GAP, half = ROW_HALF;
    f32 lw = (f32)FontGetMessageWidth(rowLabel(r)) * S;
    f32 vw = text[0] != '\0' ? (f32)FontGetMessageWidth(text) * S + barW : 0.0f;
    if (text[0] == '\0') {
        lw = room + 16.0f - barW;
        if (sBookSide == 0 && !isNote(r)) {
            /* (a name with no value, a row that opens a panel: on the left page, never over the spine,
               smaller letters first (the polish pass, 11-23: "Looks und Farbauswahl", "Tenues et
               selecteur de couleur" crossed it); a note too long for its lines keeps the line) */
            const f32 tagW = rowTagged(rows, count, i) || headTagHidden(rows, count, top, i)
                                 ? PORT_UI_TAG_GAP + portUiTagWidth(S)
                                 : 0.0f;
            lw = lw < half - tagW ? lw : half - tagW;
        }
    } else if (lw <= half && vw <= half) {
        const f32 tagW = rowTagged(rows, count, i) || headTagHidden(rows, count, top, i)
                             ? PORT_UI_TAG_GAP + portUiTagWidth(S)
                             : 0.0f;
        /* (an Experimental row's "E" stays on the left page too: the name a little smaller for it,
           J1 #6 "Lua-Entwicklermodus E" over the spine) */
        lw = tagW > 0.0f && lw + tagW > half ? half - tagW : half;
        vw = half;
    } else if (lw > half && vw <= half && strchr(rowLabel(r), ' ') != NULL &&
               lw * FORM_NAME_GIVE +
                       (rowTagged(rows, count, i) || headTagHidden(rows, count, top, i)
                            ? PORT_UI_TAG_GAP + portUiTagWidth(S)
                            : 0.0f) <=
                   half) {
        /* (a name in smaller letters, to the rows' least, on the left page, its value on the right one:
           rowSlotsFor kept them on one line for it, never over the spine) */
        lw = half - (rowTagged(rows, count, i) || headTagHidden(rows, count, top, i)
                         ? PORT_UI_TAG_GAP + portUiTagWidth(S)
                         : 0.0f);
        vw = half;
    } else if (lw + vw <= room) {
        const f32 tagW = rowTagged(rows, count, i) || headTagHidden(rows, count, top, i)
                             ? PORT_UI_TAG_GAP + portUiTagWidth(S)
                             : 0.0f;
        if (lw > half && vw <= half && strchr(rowLabel(r), ' ') == NULL && (half - tagW) >= lw * M / S) {
            /* (one long word, so no two lines for it: a little smaller, it and its "E" on the left page,
               never over the spine: J1 #6 "Lua-Entwicklermodus E") */
            lw = half - tagW;
            vw = half;
        } else if (sBookSide == 0 && lw > half && vw <= half) {
            /* (the whole book: a long name kept on its left page, in smaller letters, never over the spine
               (the polish pass, 11-23)) */
            lw = half - tagW;
            vw = half;
        } else {
            lw = lw > half ? room - vw : half;
            vw = room - lw;
        }
    } else if (lw * ROW_NAME_GIVE + vw +
                   (rowTagged(rows, count, i) ? PORT_UI_TAG_GAP + portUiTagWidth(S) : 0.0f) <=
               room) {
        /* (the name smaller, the value whole: rowSlotsFor kept them on one line for it; the tag's own room
           from the value, PORT_UI_TAG_ROOM, comes out of VALUE_GAP) */
        lw = room - vw -
             (rowTagged(rows, count, i) ? PORT_UI_TAG_GAP + portUiTagWidth(S) : 0.0f);
    } else {
        /* (the letters narrowed together; the bar keeps its length, its room taken first) */
        const f32 k = room > barW ? (room - barW) / (lw + vw - barW) : 0.1f;
        lw *= k;
        vw = (vw - barW) * k + barW;
    }
    if (sBookSide != 0) {
        /* one page of the book: the name and the value side by side, their letters narrowed as every row
           of the page is (pageNarrow), no smaller */
        const f32 k = pageNarrow(r);
        const f32 nameW = (f32)FontGetMessageWidth(rowLabel(r)) * S * k;
        if (text[0] != '\0') {
            /* (the page's narrowing is measured without the cursor's bar: the name narrowed further for it, never
               under it or the value; playtest1: Volume's "45%" sat on "Volume" on the right page) */
            const f32 tagW = rowTagged(rows, count, i) ? PORT_UI_TAG_GAP + portUiTagWidth(S) + PORT_UI_TAG_ROOM
                                                       : 0.0f;
            vw = (f32)FontGetMessageWidth(text) * S * k + barW;
            lw = nameW + tagW + vw <= room ? nameW : room - tagW - vw;
            lw = lw > 8.0f ? lw : 8.0f;
        } else {
            /* (a name with no value beside it, the left page's under an open panel: its "E" on the page too, the
               name narrowed for it, never onto the spine or under the hand there: "Merluvlee's readings E") */
            const f32 tagW = rowTagged(rows, count, i) || headTagHidden(rows, count, top, i)
                                 ? PORT_UI_TAG_GAP + portUiTagWidth(S)
                                 : 0.0f;
            if (lw > nameW) {
                lw = nameW;
            }
            if (lw + tagW > room - barW) { /* (and clear of an opening row's arrow, barW) */
                lw = room - barW - tagW > 8.0f ? room - barW - tagW : 8.0f;
            }
        }
    }
    if (text[0] != '\0' && rowTagged(rows, count, i)) {
        /* (an "E" after the name keeps PORT_UI_TAG_ROOM from the value, the name narrowed for it, not the value
           squeezed to nothing under the tag: $TTYD_SLIDER_CHECK, "Paper Tower seed" at 150 %) */
        const f32 tagW = PORT_UI_TAG_GAP + portUiTagWidth(S) + PORT_UI_TAG_ROOM;
        const f32 vfull = (f32)FontGetMessageWidth(text) * S + barW;
        const f32 vreal = vw < vfull ? vw : vfull;
        if (lw + tagW + vreal > room) {
            lw = room - tagW - vreal;
            lw = lw > 8.0f ? lw : 8.0f;
        }
    }
    *lwOut = lw;
    *vwOut = vw;
}

/* the cursor's number's bar beside row i's name and value (text): BAR_FULL, or shorter down to BAR_LEAST, the name
 * whole first, else narrowed to PAGE_NARROW_LEAST; 0 when even that leaves no room (the number alone: left and
 * right and a click on it still change it). A two-line row's bar shares the value's line only. */
static f32 barRoom(const Row* rows, int count, int top, int i, const char* text, f32 S) {
    const Row* r = &rows[i];
    const f32 vw = (f32)FontGetMessageWidth(text) * S;
    f32 avail;
    if (rowSlots(r) > 1) {
        avail = VALUE_X - ROW_X - 40.0f - vw - BAR_GAP;
    } else {
        const int tagged = rowTagged(rows, count, i) || headTagHidden(rows, count, top, i);
        const f32 tagW = tagged ? PORT_UI_TAG_GAP + portUiTagWidth(S) + PORT_UI_TAG_ROOM : 0.0f;
        const f32 name = (f32)FontGetMessageWidth(rowLabel(r)) * S;
        avail = VALUE_X - ROW_X - VALUE_GAP - tagW - name - vw - BAR_GAP;
        if (avail < BAR_LEAST) {
            avail += name * (1.0f - PAGE_NARROW_LEAST);
        }
    }
    return avail >= BAR_FULL ? BAR_FULL : avail >= BAR_LEAST ? avail : 0.0f;
}

/* row i's one line as lineFit lays it out and pageDisp draws it: where its name (and its "E") ends and where its
 * value starts, from the page's left (x 0); the layout check (lineCheck) and $TTYD_SLIDER_CHECK compare them */
static void lineEnds(const Row* rows, int count, int i, const char* text, f32 lw, f32 vw, f32 barW, f32 S, f32 M,
                     f32* nameEnd, f32* valueStart) {
    const Row* r = &rows[i];
    const f32 full = (f32)FontGetMessageWidth(rowLabel(r)) * S;
    const int tagged = rowTagged(rows, count, i);
    f32 end = ROW_X + (full < lw ? full : lw), vroom, vfull;
    (void)M;
    *nameEnd = end + (tagged ? PORT_UI_TAG_GAP + portUiTagWidth(S) : 0.0f);
    if (text[0] == '\0') {
        *valueStart = VALUE_X;
        return;
    }
    vroom = vw - barW > 8.0f ? vw - barW : 8.0f;
    if (tagged) {
        const f32 t = tagRoomFor(end, VALUE_X - barW, S);
        vroom = vroom < t ? vroom : t;
    }
    vfull = (f32)FontGetMessageWidth(text) * S;
    *valueStart = VALUE_X - barW - (vfull < vroom + 0.5f ? vfull : vroom + 0.5f);
}

/* the least air between a name (or its "E") and its value on one line */
#define LINE_AIR 4.0f

/* $TTYD_SLIDER_CHECK (tests, with $TTYD_MENU_CRAWL: run once the Settings tab is open, then the game ends): every
 * number setting's row, the Settings pages' and the Start menu panels' alike, laid out as the cursor's (its bar
 * shown) at each Large text size, on the whole book and on either page of the two-page view, with its least and
 * most value, in the menu language. A name (or its "E") under its value is said ("[slider] overlap ...") and
 * counted, as is a row left without its bar; then "[slider] lang L: N lines, M overlaps, K without their bar".
 * The layout is the drawing's own (barRoom, lineFit, lineEnds); the screen's shape doesn't change it (the book
 * keeps its size in the menu's units on 16:9, 4:3 and a phone). */
static void sliderSweepLang(void);
static void sliderSweep(void) {
    /* =all: each built-in menu language in turn (Japanese on the JP release only: the others' font has none) */
    const char* how = getenv("TTYD_SLIDER_CHECK");
    int* lang = portSettingsDeclare("menu_language", 0, 0, 64);
    const int langWas = *lang;
    int li;
    if (how == NULL || strcmp(how, "all") != 0) {
        sliderSweepLang();
        return;
    }
    for (li = 0; li < 12; li++) {
        if (li == 5 && strcmp(PORT_GAME_ID, "G8MJ01") != 0) {
            continue;
        }
        *lang = 1 + li;
        sliderSweepLang();
    }
    *lang = langWas;
}

static void sliderSweepLang(void) {
    static PortSettingsControl all[1024];
    const int n = portSettingsControls(all, 1024);
    int* large = portSettingsDeclare("large_text", 0, 0, 4);
    const int largeWas = *large, sideWas = sBookSide, namesWas = sNamesOnly;
    const f32 lenWas = sBarLen;
    int lv, side, k, vi, lines = 0, bad = 0, bare = 0;
    f32 most = 1.0f;
    sNamesOnly = 0;
    for (lv = 0; lv <= 4; lv++) {
        *large = lv;
        most = LARGE > most ? LARGE : most;
        for (side = 0; side <= 2; side++) {
            bookSide(side);
            for (k = 0; k < n; k++) {
                if (all[k].kind != 2 || all[k].value == NULL || all[k].label == NULL) {
                    continue;
                }
                for (vi = 0; vi < 2; vi++) {
                    int v = vi == 0 ? all[k].min : all[k].max;
                    const f32 S = 0.8f * LARGE, M = 0.62f * LARGE;
                    char text[64];
                    f32 barW, lw, vw, nameEnd, valueStart;
                    Row row;
                    memset(&row, 0, sizeof(row));
                    row.kind = 2;
                    row.label = all[k].label;
                    row.c = all[k];
                    row.c.value = &v;
                    row.form = -1;
                    valueText(&row, text, sizeof(text));
                    sBarLen = barRoom(&row, 1, 0, 0, text, S);
                    barW = sBarLen > 0.0f ? sBarLen + BAR_GAP : 0.0f;
                    lines++;
                    if (sBarLen <= 0.0f) {
                        bare++;
                        printf("[slider] no bar: '%s' (%s) large %.2f side %d\n", all[k].label, text, LARGE, side);
                    }
                    if (rowSlots(&row) > 1 ||
                        (side != 0 &&
                         (VALUE_X - ROW_X - VALUE_GAP -
                          (row.c.experimental ? PORT_UI_TAG_GAP + portUiTagWidth(S) + PORT_UI_TAG_ROOM : 0.0f)) <
                             PAGE_NARROW_LEAST * ((f32)FontGetMessageWidth(rowLabel(&row)) +
                                                  (f32)FontGetMessageWidth(text)) * S)) {
                        /* (its value under its name, as pageFit puts a page's row too: the value and the bar alone
                           on their line, the value no wider than the line less 40 (an "E" there), as drawn) */
                        const f32 vfull = (f32)FontGetMessageWidth(text) * S, vroom = VALUE_X - ROW_X - 40.0f - barW;
                        nameEnd = ROW_X + 40.0f - LINE_AIR;
                        valueStart = VALUE_X - barW - (vfull < vroom ? vfull : vroom);
                    } else {
                        lineFit(&row, 1, 0, 0, text, barW, S, M, &lw, &vw);
                        lineEnds(&row, 1, 0, text, lw, vw, barW, S, M, &nameEnd, &valueStart);
                    }
                    if (nameEnd + LINE_AIR > valueStart + 0.01f) {
                        bad++;
                        printf("[slider] overlap: '%s' (%s) large %.2f side %d: the name ends at %.1f, the value "
                               "starts at %.1f\n",
                               rowLabel(&row), text, LARGE, side, nameEnd, valueStart);
                    }
                }
            }
        }
    }
    *large = largeWas;
    bookSide(sideWas);
    sNamesOnly = namesWas;
    sBarLen = lenWas;
    printf("[slider] lang %d: %d lines, %d overlaps, %d without their bar (Large text up to %.0f %%)\n",
           portTrLanguage(), lines, bad, bare, most * 100.0f);
    fflush(stdout);
}

static void pageDisp(WindowWork* wp, const Row* rows, int count, s32 row, s32 top, f32 x, f32 y, int inside) {
    const GXColor ink = {0x1E, 0x16, 0x10, 0xFF};
    const GXColor value = {0x2A, 0x2E, 0x6E, 0xFF}; /* the values: a blue ink, apart from the names */
    const GXColor dim = {0x74, 0x6A, 0x60, 0xFF}; /* (lighter, still readable) */
    const GXColor heading = {0x3A, 0x1C, 0x66, 0xFF};
    const GXColor subhead = {0x5A, 0x46, 0x9C, 0xFF}; /* (the headings' purple, lighter: brown read as another page's; the Bindings page's) */
    const GXColor rule = {0x3A, 0x1C, 0x66, 0x50};
    const GXColor white = {0xFF, 0xFF, 0xFF, 0xFF};
    const f32 S = 0.8f * LARGE, M = 0.62f * LARGE; /* (the rows' letters, at Large text's scale) */
    int i, pills = 0; /* (an "E" drawn in view: tagLegend) */
    /* (the two-page view's pages: the strip's tabs stay over them, no heading on the left page) */
    const int strip = (rows == sRows && stripShown()) || (sBookSide != 0 && sSubTabs != NULL && sSubShownCount > 0);
    if (strip && !sSecondPass) {
        stripDisp(wp, x, y, 0); /* (the other sub-tabs' tabs behind the book's edge) */
    }
    if (!sSecondPass) {
        bookGX(wp, x + BOOK_X, y + BOOK_TOP, BOOK_W, BOOK_PAGE_H);
    }
    if (strip && !sSecondPass) {
        stripDisp(wp, x, y, 1); /* (the shown one's in front, joined to its page) */
    }
    if (sBookSide == 1 && (inside || sNamesOnly) && row >= 0 && row < count && inView(rows, top, row) &&
        selectable(rows[row].kind)) {
        /* the two-page view's left page ("like a folder tab"): the chosen row's band, a deeper
           amber than the kit's cream, runs over the spine into a soft tint of the same paint behind the right
           page, so the row and the page it shows read as one piece. Paint over the book's own pictures, so the
           spine's shade and the pages' edges still show through it. The hand on the left: the band full, the
           page's tint light; the hand on the right page (a panel open): the band dimmer, the tint a little
           stronger. */
        const u32 paint = 0xF0B84C00u;
        const f32 ty = y + ROW_TOP - slotsBetween(rows, top, row) * ROW_STEP + 1.0f;
        portUiFlat(x + 12.0f, y + BOOK_TOP - 12.0f, 244.0f, BOOK_PAGE_H - 4.0f, paint | (sNamesOnly ? 0x58u : 0x34u),
                   10.0f);
        portUiFlat(x + ROW_X - 12.0f, ty, 26.0f - ROW_X, rowSlots(&rows[row]) * ROW_STEP - 2.0f,
                   paint | (sNamesOnly ? 0x80u : 0xE6u), 8.0f);
    } else if ((inside || sNamesOnly) && row >= 0 && row < count && inView(rows, top, row) &&
               selectable(rows[row].kind) && !(strip && sStrip && !sNamesOnly)) {
        /* the cursor's row: the kit's chosen cream (port/ui_kit.h: as the keys and tiles), in the window's
           rounded shape, not a flat yellow bar (paler on the left page under an open panel: the row it is of) */
        portUiFlat(x + ROW_X - 12.0f, y + ROW_TOP - slotsBetween(rows, top, row) * ROW_STEP + 1.0f,
                   VALUE_X - ROW_X + 22.0f, rowSlots(&rows[row]) * ROW_STEP - 2.0f,
                   (PORT_UI_CHOSEN & 0xFFFFFF00u) | (sNamesOnly ? 0x70u : 0xC8u), 8.0f);
    }
    if (sBookSide == 2 && count > 0 && rows[0].kind == KIND_HEADING && rows[0].label != NULL) {
        /* the right page's title: the panel's name over its rows, a thin rule under it */
        winFontInit();
        fitText(x + ROW_X - 6.0f, y + ROW_TOP + ROW_STEP - 2.0f, VALUE_X - ROW_X + 10.0f, 0.74f * LARGE, heading,
                portTrGame(linkedAs(&rows[0]) != NULL ? linkedAs(&rows[0]) : rows[0].label), 0);
        portPauseBox(x + ROW_X - 8.0f, y + ROW_TOP + 3.0f, VALUE_X - ROW_X + 14.0f, 1.5f, rule);
    }
    if (count > 0 && rows[0].kind == KIND_HEADING && !strip && (sBookSide == 0 || (sBookSide == 1 && isModes(sCat)))) {
        /* (the title menu's Modes hub's button page in the two-page view: its heading over the left page too) */
        /* (a Modes hub button's page: its sticker, wider than an icon, a little smaller) */
        const f32 shift = rows[0].group ? 10.0f : 0.0f;
        pictureDisp(&rows[0], x + BOOK_X + 40.0f, y + BOOK_TOP - 28.0f, rows[0].group ? 0.85f : 1.0f, white);
        winFontInit();
        fitText(x + BOOK_X + 62.0f + shift, y + BOOK_TOP - 17.0f, 184.0f - shift /* (short of the fold: a long name ran up to it) */, 0.95f * HEAD_LARGE, heading,
                portTrGame(linkedAs(&rows[0]) != NULL ? linkedAs(&rows[0]) : rows[0].label), 0);
    }
    for (i = top; i < count && inView(rows, top, i); i++) {
        const Row* r = &rows[i];
        const f32 ry = y + ROW_TOP - slotsBetween(rows, top, i) * ROW_STEP;
        const int off = (r->kind == KIND_FORM && (r->f.flags & PORT_PAUSE_ROW_DIM)) || r->held || caLockedWhy(r) != NULL;
        char text[64];
        int bar;
        f32 barW;
        if (r->kind == KIND_HEADING) {
            continue;
        }
        if (r->kind == KIND_SUBHEAD && r->group) {
            portPauseBox(x + ROW_X - 10.0f, ry - ROW_STEP + 4.0f, VALUE_X - ROW_X + 18.0f, 1.5f, rule);
            winFontInit();
            fitText(x + ROW_X - 10.0f, ry, BOOK_W - 60.0f, 0.78f * LARGE, heading, rowLabel(r), 0);
            if (headTagged(rows, count, i)) {
                /* (a group whose rows are all Experimental: the tag once, on its heading) */
                const f32 hs = 0.78f * LARGE, full = (f32)FontGetMessageWidth(rowLabel(r)) * hs;
                tagAfter(x + ROW_X - 10.0f + (full < BOOK_W - 60.0f ? full : BOOK_W - 60.0f), ry, hs);
                pills = 1;
            }
            continue;
        }
        if (r->kind >= 0 && r->kind <= 2 && r->c.value != NULL && portSettingChanged(r->c.value)) {
            /* off its default (port/include/port/changed_settings.h): a small dot in the row's margin, left of its
               name, the layout as it is */
            portUiFlat(x + ROW_X - 11.0f, ry - ROW_STEP / 2.0f + 5.0f, 6.0f, 6.0f, 0x5440A0FFu, 3.0f);
        }
        winFontInit();
        if (r->kind == KIND_SUBHEAD) {
            /* (a form's heading: an Experimental feature's tag after its name, port/include/port/labs.h; the
               heading runs across the book, so the tag goes after it, the name never smaller for it) */
            const f32 hs = 0.72f * LARGE, hroom = BOOK_W / 2.0f - 36.0f;
            fitText(x + ROW_X - 4.0f, ry, hroom, hs, subhead, rowLabel(r), 0);
            if (headTagged(rows, count, i)) {
                const f32 full = (f32)FontGetMessageWidth(rowLabel(r)) * hs;
                tagAfter(x + ROW_X - 4.0f + (full < hroom ? full : hroom), ry, hs);
                pills = 1;
            }
            {
                /* (a mode's tags at the heading's right end, on the right page: the heading keeps the left one) */
                char words[96];
                const f32 tw = modeTagWidth(rows, i, S, words, sizeof(words));
                if (tw > 0.0f && tw <= ROW_HALF) {
                    modeTagDisp(x + VALUE_X, ry, S, words);
                }
            }
            continue;
        }
        valueText(r, text, sizeof(text));
        /* the cursor's number: its - and + and its bar beside the value (barDisp), for a mouse or a finger */
        bar = inside && i == row && r->kind == 2 && !off;
        if (bar) {
            /* (the right page is half the book: a name, its "E" and its number leave less room for the bar there,
               Paper Tower seed's ran over its name and Volume's "45%" over "Volume" (playtest1): a shorter bar, or
               the number alone, left and right still changing it) */
            sBarLen = barRoom(rows, count, top, i, text, S);
            bar = sBarLen > 0.0f;
        } else if (inside && i == row) {
            sBarLen = 0.0f;
        }
        barW = bar ? sBarLen + BAR_GAP : 0.0f;
        if (!bar && rowOpens(r) && rows[i].home == HOME_NONE) {
            /* a row that opens a page or panel: the game's own small arrow (the map's right one, win_log.c) at its
               right edge, where a value would be; a value it has (a setting with options of its own) left of it */
            const GXColor tint = {0x3A, 0x1C, 0x66, (u8)(off ? 0x70 : 0xFF)}; /* (the headings' purple: white was lost on the page) */
            winTexInit(*wp->res->data);
            winTexSet(0xBC, (Vec){x + VALUE_X - OPENS_W / 2.0f + 2.0f, ry - 9.0f, 0.0f},
                      (Vec){OPENS_S, OPENS_S, OPENS_S}, tint);
            winFontInit();
            barW = OPENS_W;
        }
        if (text[0] == '\0') {
            /* a dimmed note: its lines at the rows' size (noteWrap) */
            char lines[NOTE_LINES][192];
            const int nl = noteWrap(r, lines);
            if (nl > 1) {
                int ln;
                for (ln = 0; ln < nl; ln++) {
                    fitText(x + ROW_X, ry - ln * ROW_STEP, VALUE_X - ROW_X + 0.5f, S, off ? dim : ink, lines[ln], 0);
                }
                continue;
            }
        }
        if (rowSlots(r) > 1 && r->kind == KIND_FORM && (r->f.flags & PORT_PAUSE_ROW_WRAP) && sBookSide != 0) {
            /* wrapName: a name the form doesn't choose (a mod's setting) in two lines at the rows' full size, the
               second hung in and ending short of the value at its right (nameOnLeftPage's split, the page's room);
               a name that won't split (one long word) runs across the first line in smaller letters as before */
            /* (its leading spaces, the indent under the row it belongs to (a mod's name), kept as an indent) */
            const char* name = rowLabel(r);
            char lead[8];
            size_t nl = 0;
            while (name[nl] == ' ' && nl + 1 < sizeof(lead)) {
                lead[nl] = ' ';
                nl++;
            }
            lead[nl] = '\0';
            const f32 in = nl > 0 ? (f32)FontGetMessageWidth(lead) * S : 0.0f;
            const f32 room = VALUE_X - ROW_X - in, vw = (f32)FontGetMessageWidth(text) * S;
            char l1[160], l2[160];
            f32 ss;
            if (nameOnLeftPage(name + nl, room, vw + VALUE_GAP + barW, S, 0.9f * S, l1, l2, sizeof(l1), &ss)) {
                const f32 pull = ROW_STEP * 0.12f, y2 = ry - ROW_STEP + pull;
                if (bar) {
                    barDisp(&r->c, x, y2, S, value);
                }
                fitText(x + ROW_X + in, ry - pull - (S - ss) * 10.0f, room + 0.5f, ss, off ? dim : ink, l1, 0);
                fitText(x + ROW_X + in + NAME_HANG, y2 - (S - ss) * 10.0f, room - NAME_HANG + 0.5f, ss,
                        off ? dim : ink, l2, 0);
                fitText(x + VALUE_X - barW, y2, vw + 0.5f, S, off ? dim : value, text, 1);
                continue;
            }
        }
        if (rowSlots(r) > 1) {
            /* two lines: the name across the line, the value under it to the right, each in smaller
               letters (to 0.62) before narrower ones */
            const int tagged = rowTagged(rows, count, i);
            /* (the whole book: the name on its left page, never over the spine (the polish pass, 11-23: German and
               French "Variable Bildwiederholrate (G-Sync, FreeSync)" ran across it when it couldn't be split)) */
            const f32 lroom = sBookSide == 0 ? ROW_HALF - (tagged ? PORT_UI_TAG_GAP + portUiTagWidth(S) : 0.0f)
                                             : VALUE_X - ROW_X;
            const f32 lfull = (f32)FontGetMessageWidth(rowLabel(r)), vfull = (f32)FontGetMessageWidth(text);
            f32 ls = lfull * S <= lroom ? S : (lroom / lfull > M ? lroom / lfull : M);
            f32 lend;
            int tagOnName;
            {
                /* the name in two lines on the left page and the value on the right one's second line, when the
                   name would run over the fold and the value fits its page: the book's halves, as the one-line
                   rows' (J1: at 200 % "Variable refresh rate (G-Sync, FreeSync)" crossed the spine) */
                const f32 half = ROW_HALF;
                const f32 tagW = tagged || headTagHidden(rows, count, top, i) ? PORT_UI_TAG_GAP + portUiTagWidth(S)
                                                                             : 0.0f;
                char l1[160], l2[160];
                f32 ss;
                if (sBookSide == 0 && lfull * S > half && vfull * S + barW <= half &&
                    nameOnLeftPage(rowLabel(r), half, tagW, S, M, l1, l2, sizeof(l1), &ss)) {
                    /* (the second half hung in and the two lines a little closer than two rows: one setting, not a
                       name and a lowercase one under it; the value and its "E" on the second line) */
                    const f32 pull = ROW_STEP * 0.12f, y2 = ry - ROW_STEP + pull;
                    const f32 end2 = x + ROW_X + NAME_HANG + (f32)FontGetMessageWidth(l2) * ss;
                    if (bar) {
                        barDisp(&r->c, x, y2, S, value);
                    }
                    fitText(x + ROW_X, ry - pull - (S - ss) * 10.0f, half + 0.5f, ss, off ? dim : ink, l1, 0);
                    fitText(x + ROW_X + NAME_HANG, y2 - (S - ss) * 10.0f, half - NAME_HANG + 0.5f, ss, off ? dim : ink,
                            l2, 0);
                    fitText(x + VALUE_X - barW, y2, half + 0.5f, S, off ? dim : value, text, 1);
                    if (tagW > 0.0f) {
                        tagAfter(end2, y2, S);
                        pills = 1;
                    }
                    continue;
                }
            }
            /* (the "E" after the name on its line when there is room; a name that just fills the line gives up to
               a tenth of its size for it (r62: the German and French "Paper Mario 64 bosses in their chapters" left
               the "E" alone on the value's line, read as a stray). Only past that, the value's line at the left: the
               value's room then starts after it and its gap) */
            if (tagged) {
                const f32 fit = (lroom + 8.0f - PORT_UI_TAG_GAP - portUiTagWidth(S)) / lfull;
                if (fit < ls && fit >= ls * 0.9f && fit >= M) {
                    ls = fit;
                }
            }
            lend = x + ROW_X + (lfull * ls < lroom ? lfull * ls : lroom);
            tagOnName = lend + PORT_UI_TAG_GAP + portUiTagWidth(S) <= x + VALUE_X + 8.0f + 0.01f;
            const f32 tagLeft = portUiTagWidth(S) + PORT_UI_TAG_ROOM;
            const f32 vroom = VALUE_X - ROW_X - (tagged && !tagOnName && tagLeft > 40.0f ? tagLeft : 40.0f) - barW;
            const f32 vs = vfull * S <= vroom ? S : (vroom / vfull > M ? vroom / vfull : M);
            if (bar) {
                barDisp(&r->c, x, ry - ROW_STEP, S, value);
            }
            fitText(x + ROW_X, ry - (S - ls) * 10.0f, lroom + 0.5f, ls, off ? dim : ink, rowLabel(r), 0);
            fitText(x + VALUE_X - barW, ry - ROW_STEP - (S - vs) * 10.0f, vroom + 0.5f, vs, off ? dim : value, text,
                    1);
            if (tagged) {
                tagAfter(tagOnName ? lend : x + ROW_X - PORT_UI_TAG_GAP, tagOnName ? ry : ry - ROW_STEP, S);
                pills = 1;
            } else if (headTagHidden(rows, count, top, i) && tagOnName) {
                tagAfter(lend, ry, S); /* (its heading's "E" scrolled away, headTagHidden) */
                pills = 1;
            }
            continue;
        }
        {
            /* the name from the left, the value to the right: each its own page while they fit there, else
               the room of the two shared (a long name past the fold over a short value, a translation's), and
               narrowed together only when even that is too little; a row with no value, a note: all of it */
            if (bar) {
                barDisp(&r->c, x, ry, S, value);
                winFontInit();
            }
            f32 lw, vw;
            lineFit(rows, count, top, i, text, barW, S, M, &lw, &vw);
            /* an Experimental feature's row (port/include/port/labs.h): its tag after the name, in the room between
               the name and the value (never out of the name's: "Roguelike difficulty" and "Player Troubles" shrank) */
            const int tagged = rowTagged(rows, count, i);
            f32 labelEnd;
            if (sBookSide == 0 && lw < (f32)FontGetMessageWidth(rowLabel(r)) * S) {
                /* a long name or note: smaller letters (to 0.62) before narrower ones, not squashed */
                const f32 full = (f32)FontGetMessageWidth(rowLabel(r));
                const f32 s = lw / full > M ? lw / full : M;
                fitText(x + ROW_X, ry - (S - s) * 10.0f, lw + 0.5f, s, off ? dim : ink, rowLabel(r), 0);
            } else {
                fitText(x + ROW_X, ry, lw + 0.5f, S, off ? dim : ink, rowLabel(r), 0);
            }
            {
                const f32 full = (f32)FontGetMessageWidth(rowLabel(r)) * S;
                labelEnd = x + ROW_X + (full < lw ? full : lw);
            }
            if (text[0] != '\0') {
                f32 vroom = vw - barW > 8.0f ? vw - barW : 8.0f;
                if (tagged) {
                    /* (never closer than PORT_UI_TAG_ROOM to the "E": a choice row that can't keep the name's gap
                       went on two lines; a number's or a form's value is narrowed instead) */
                    const f32 t = tagRoomFor(labelEnd, x + VALUE_X - barW, S);
                    vroom = vroom < t ? vroom : t;
                }
                fitText(x + VALUE_X - barW, ry, vroom + 0.5f, S, off ? dim : value, text, 1);
                if (portTextFitOn()) {
                    /* the layout check ($TTYD_TEXT_FIT): a name (or its "E") running under its value is an "over" */
                    f32 nameEnd, valueStart;
                    lineEnds(rows, count, i, text, lw, vw, barW, S, M, &nameEnd, &valueStart);
                    portTextFit("settings-overlap", rowLabel(r), nameEnd + LINE_AIR - ROW_X, valueStart - ROW_X, 0);
                }
            }
            {
                /* a mode's tags (Plan 2 G3): at the line's right end on a row with no value; after the name (and
                   its "E") where the room between it and the value takes them, else none (its help says them) */
                char words[96];
                const f32 tw = modeTagWidth(rows, i, S, words, sizeof(words));
                if (tw > 0.0f) {
                    const f32 from = labelEnd + (tagged ? PORT_UI_TAG_GAP + portUiTagWidth(S) : 0.0f) + 10.0f;
                    const f32 vleft = text[0] != '\0'
                                          ? x + VALUE_X - barW - (f32)FontGetMessageWidth(text) * S - PORT_UI_TAG_ROOM
                                          : x + VALUE_X;
                    if (from + tw <= vleft) {
                        modeTagDisp(text[0] != '\0' ? from + tw : x + VALUE_X, ry, S, words);
                    }
                }
            }
            if (tagged) {
                tagAfter(labelEnd, ry, S);
                pills = 1;
            } else if (headTagHidden(rows, count, top, i)) {
                /* (its heading's "E" scrolled away: the row's own where the room between name and value takes it
                   and its gap, the layout as measured without it) */
                const f32 vleft = text[0] != '\0'
                                      ? x + VALUE_X - barW - (f32)FontGetMessageWidth(text) * S
                                      : x + VALUE_X;
                if (labelEnd + PORT_UI_TAG_GAP + portUiTagWidth(S) + PORT_UI_TAG_ROOM <= vleft) {
                    tagAfter(labelEnd, ry, S);
                    pills = 1;
                }
            }
        }
    }
    if (!sSecondPass || pills) {
        tagLegend(pills, x, y);
    }
    if (inside && rows == sRows && goHere()) { /* a search's result: its "Go there" key */
        const f32 iconWas = portButtonsGameIconScale(PORT_UI_KEY_ICON);
        portUiKey(x + GO_X, y + GO_TOP, GO_W, GO_H, 0, 0xFF);
        winFontInit();
        fitText(x + GO_X + 8.0f, y + GO_TOP - 2.0f, GO_W - 16.0f, 0.6f, ink, portTrGame("{X} Go there"), 0);
        portButtonsGameIconScale(iconWas);
    }
    /* rows past the book's view: the game's own list arrows (the item and badge lists' red ones, win_item.c), up at
       the page's top while rows are hidden above, down at its foot while rows are hidden below (a page
       of 10 rows in 8's room said so only by a small white "1/8" on the book's edge, read as a page count). Not on
       the search's results (their Go there key) */
    if (count > 1 && top >= 0 && slotsBetween(rows, 0, count) > VISIBLE &&
        !(rows == sRows && sCat >= 0 && sCat == sSearchCat && sBookSide != 2 && !strip)) {
        const f32 ax = x + VALUE_X + 12.0f;
        winTexInit(*wp->res->data);
        if (top > 0) {
            winTexSet(0x17, (Vec){ax, y + ROW_TOP + 6.0f, 0.0f}, (Vec){-0.8f, -0.8f, -0.8f}, white);
        }
        if (slotsBetween(rows, top, count) > VISIBLE) {
            winTexSet(0x17, (Vec){ax, y + BOOK_TOP - 8.0f - BOOK_PAGE_H + 12.0f, 0.0f}, (Vec){0.8f, 0.8f, 0.8f},
                      white);
        }
        winFontInit();
    }
}

/* the Modes hub's title over its buttons: the Modes page's picture and its name, as a button's (it
 * goes up as the book comes) */
static void hubTitleDisp(f32 x, f32 y) {
    const GXColor white = {0xFF, 0xFF, 0xFF, 0xFF};
    const GXColor dark = {0x3A, 0x1C, 0x66, 0xFF};
    const GXColor fill = {0xF6, 0xEA, 0xF4, 0xFF};
    const Row modes = {.kind = KIND_HEADING, .label = sHubTitle};
    const char* name = portTrGame(sHubTitle);
    const f32 full = (f32)FontGetMessageWidth(name) * 1.0f;
    const f32 left = x - (full + 40.0f) / 2.0f;
    pictureDisp(&modes, left + 14.0f, y + 113.0f, 1.0f, white);
    outlinedText(left + 36.0f, y + 124.0f, 1.0f, 1.0f, dark, fill, name);
}

/* the front page's or the Modes hub's buttons at (x, y), the cursor on cur's, all down behind the
 * help box as the book comes up (sSlide) */
static void buttonsDisp(WindowWork* wp, const Row* rows, int count, s32 cur, int hub, f32 x, f32 y) {
    int i, pass;
    if (cur >= 0 && cur < count) {
        frontShow((int)cur, count, hub); /* (the cursor's row in the view, when they don't all fit: frontLayout) */
    }
    /* the others' buttons, then their pictures and names (bannerDisp: over the buttons below them), then the
       cursor's whole, over them all */
    for (pass = 0; pass < 3; pass++) {
        for (i = 0; i < count; i++) {
            const int selected = i == cur;
            f32 bx, by;
            if ((pass == 2) != selected || !frontInView(i, count, hub)) {
                continue;
            }
            frontAt(i, count, hub, &bx, &by);
            by += (-160.0f - by) * sSlide;
            bannerDisp(wp, &rows[i], x + bx, y + by, selected, frontLift(count, hub),
                       pass == 0 ? BANNER_PLATE : pass == 1 ? BANNER_WORDS : BANNER_PLATE | BANNER_WORDS);
        }
    }
    {
        /* rows scrolled away (frontLayout: Large text's taller help box, the touch controls' lift): where the
           cursor's row is in the column, as the book's view counts its rows (review: on touch, Language and
           Back to the launcher were out of view with no hint) */
        const FrontLayout l = frontLayout(count, hub);
        if (l.shown < l.rows && cur >= 0 && cur < count) {
            const GXColor grey = {0x60, 0x60, 0x60, 0xFF};
            /* by the cursor's own column, at its last row shown (where its hidden rows go on); it stood by the right
               column's middle whichever column the cursor was in (review: a lone "1/10" by Mods at 4:3). The left
               column's goes under its last row (beside it is the cursor's hand), the right one's beside it (under it
               is the Back button) */
            const int leftCol = cur < l.rows;
            f32 my = l.top - l.step * (l.shown - 1) - (leftCol ? l.step * 0.75f : 0.0f);
            const f32 mx = leftCol ? -BANNER_COL_X + 18.0f : BANNER_COL_X + BANNER_W / 2.0f + 40.0f;
            char pos[16];
            my += (-160.0f - my) * sSlide;
            snprintf(pos, sizeof(pos), "%d/%d", (int)cur % l.rows + 1, l.rows);
            winFontInit();
            fitText(x + mx, y + my + 8.0f, 36.0f, 0.6f, grey, pos, 1);
        }
    }
}

/* A home column's button at (x, y): the front page's (bannerDisp), size times the Journal's (the columns closer
 * under a taller help box), and on the Adventure tab's, after its name, the hero of the file in play (Play as's
 * pick; the tab's picture is that hero's head already) where the button has the room */
#define HOME_HERO_S 0.56f
static void homeBannerDisp(WindowWork* wp, const Row* r, f32 x, f32 y, int selected, f32 lift, int part, f32 size) {
    const u8 k = selected ? 0xFF : 0xC8;
    const GXColor c = {k, k, k, 0xFF};
    const GXColor dark = {(u8)(0x3A * k / 0xFF), (u8)(0x1C * k / 0xFF), (u8)(0x66 * k / 0xFF), 0xFF};
    const GXColor fill = {(u8)(0xF6 * k / 0xFF), (u8)(0xEA * k / 0xFF), (u8)(0xF4 * k / 0xFF), 0xFF};
    const char* name = rowLabel(r);
    const f32 room = BANNER_W - 58.0f;
    const f32 h = BANNER_TEX_H * size, ls = 0.8f * size, hs = HOME_HERO_S * size;
    char hero[64];
    f32 full, sx, heroW = 0.0f;
    if (bannerReady(wp)) {
        if (selected && (part & BANNER_PLATE)) {
            tintedQuad(&sBanner.obj, x, y, BANNER_W, h, (GXColor){0x00, 0x00, 0x00, 0x80});
        }
        if (selected) {
            x -= 8.0f;
            y += lift;
        }
        if (part & BANNER_PLATE) {
            tintedQuad(&sBanner.obj, x, y, BANNER_W, h, c);
        }
    } else if (selected) {
        x -= 8.0f;
        y += lift;
    }
    if (!(part & BANNER_WORDS)) {
        return;
    }
    pictureDisp(r, x - BANNER_W / 2.0f + 24.0f, y - 1.0f * size, size, c);
    full = (f32)FontGetMessageWidth(name);
    hero[0] = '\0';
    if (r->label != NULL && strcmp(r->label, "Adventure") == 0 && !titleNoFile() && portPlayAsName() != NULL) {
        snprintf(hero, sizeof(hero), "%s", portTrGame(portPlayAsName()));
        heroW = (f32)FontGetMessageWidth(hero) * hs;
        if (full * ls + 10.0f + heroW > room) {
            hero[0] = '\0'; /* (no room beside the name: the name alone, and the hero's head) */
        }
    }
    sx = full * ls > room ? room / full : ls;
    portTextFit("settings-button", name, full * ls, room, 1);
    if (hero[0] != '\0') {
        /* (the name from the room's left, the hero at its right end, smaller, on the name's line) */
        outlinedText(x - BANNER_W / 2.0f + 48.0f, y + 10.0f * size, sx, ls, dark, fill, name);
        outlinedText(x - BANNER_W / 2.0f + 48.0f + room - heroW, y + 10.0f * size - (ls - hs) * 12.0f, hs, hs, dark,
                     fill, hero);
    } else {
        outlinedText(x - BANNER_W / 2.0f + 48.0f + (room - full * sx) / 2.0f, y + 10.0f * size, sx, ls, dark, fill,
                     name);
    }
}

/* The Settings home at (x, y), the cursor on cur's (homeLayout's places): the quick keys, the columns' headings
 * and buttons, the foot's keys; all down behind the help box as a tab's book comes up (sSlide), as the front page
 * always went. A key is the kit's (port/ui_kit.h: the game's small window in either menu look, the chosen one
 * cream), its words in ink, grey for a switch that can't change now (its help says why), an Experimental one's
 * "E" after its words. */
static void homeDisp(WindowWork* wp, const Row* rows, int count, s32 cur, f32 x, f32 y, int inside) {
    static HomeLayout l; /* (this frame's places) */
    const GXColor dark = {0x3A, 0x1C, 0x66, 0xFF}, fill = {0xF6, 0xEA, 0xF4, 0xFF};
    const GXColor ink = {0x1E, 0x16, 0x10, 0xFF}, dim = {0x74, 0x6A, 0x60, 0xFF};
    const int n = count < HOME_MAX ? count : HOME_MAX;
    int i, pass, game = 0, device = 0;
    if (cur >= 0 && cur < count) {
        homeShow(rows, count, (int)cur); /* (the cursor's row in the view, when the columns don't all fit) */
    }
    homeLayout(rows, count, &l);
    for (i = 0; i < n; i++) {
        game += rows[i].home == HOME_GAME;
        device += rows[i].home == HOME_DEVICE;
    }
    {
        const f32 hy = y + l.headY + (-160.0f - l.headY) * sSlide;
        if (game > 0) {
            outlinedText(x - BANNER_COL_X - BANNER_W / 2.0f + 10.0f, hy, HOME_HEAD_S, HOME_HEAD_S, dark, fill,
                         portTrGame("The game"));
        }
        if (device > 0) {
            outlinedText(x + BANNER_COL_X - BANNER_W / 2.0f + 10.0f, hy, HOME_HEAD_S, HOME_HEAD_S, dark, fill,
                         portTrGame("This device"));
        }
    }
    /* the columns: the others' buttons, then their pictures and names (over the buttons below them), then the
       cursor's whole, over them all (as buttonsDisp) */
    for (pass = 0; pass < 3; pass++) {
        for (i = 0; i < n; i++) {
            const int selected = i == cur;
            if ((rows[i].home != HOME_GAME && rows[i].home != HOME_DEVICE) || (pass == 2) != selected ||
                !l.r[i].shown) {
                continue;
            }
            homeBannerDisp(wp, &rows[i], x + l.r[i].x, y + l.r[i].y + (-160.0f - l.r[i].y) * sSlide, selected, l.lift,
                           pass == 0 ? BANNER_PLATE : pass == 1 ? BANNER_WORDS : BANNER_PLATE | BANNER_WORDS,
                           l.r[i].s);
        }
    }
    if (l.shown < l.rows && cur >= 0 && cur < n && (rows[cur].home == HOME_GAME || rows[cur].home == HOME_DEVICE)) {
        /* columns scrolled (Large text's taller help box): where the cursor's row is in its column, beside the
           right column's last row shown */
        const GXColor grey = {0x60, 0x60, 0x60, 0xFF};
        const f32 my = l.r[cur].y + l.step * (homeIndex(rows, count, (int)cur, rows[cur].home) - l.first) -
                       l.step * (l.shown - 1);
        char pos[16];
        snprintf(pos, sizeof(pos), "%d/%d", homeIndex(rows, count, (int)cur, rows[cur].home) + 1,
                 rows[cur].home == HOME_GAME ? game : device);
        winFontInit();
        fitText(x + BANNER_COL_X + BANNER_W / 2.0f + 40.0f, y + my + (-160.0f - my) * sSlide + 8.0f, 36.0f, 0.6f, grey,
                pos, 1);
    }
    for (i = 0; i < n; i++) {
        const HomeRect* k = &l.r[i];
        const Row* r = &rows[i];
        char text[192];
        f32 left, top, kx, tagW, room, ty, tw;
        if (r->home != HOME_QUICK && r->home != HOME_FOOT) {
            continue;
        }
        left = x + k->x - k->w / 2.0f;
        top = y + k->y + (-160.0f - k->y) * sSlide + k->h / 2.0f;
        kx = k->kx; /* (all of a line narrower alike when its words were too many for it) */
        tagW = r->c.experimental ? (PORT_UI_TAG_GAP + portUiTagWidth(HOME_KEY_S)) * kx : 0.0f;
        room = k->w - (HOME_KEY_LEFT + HOME_KEY_RIGHT) * kx - tagW;
        ty = top - (k->h - 22.0f * k->s) / 2.0f;
        homeKeyText(r, text, sizeof(text));
        portUiKey(left, top, k->w, k->h, inside && i == cur, 0xFF);
        winFontInit();
        tw = (f32)FontGetMessageWidth(text) * k->s;
        tw = tw > room ? room : tw;
        fitText(left + HOME_KEY_LEFT * kx, ty, room, k->s, r->held || caLockedWhy(r) != NULL ? dim : ink, text, 0);
        if (r->c.experimental) {
            tagAfter(left + HOME_KEY_LEFT * kx + tw, ty, k->s);
        }
    }
}

/* the tab's Back button (backTop), as the Wardrobe's: its {B} centred on the letters (button_markup.h) */
static void backDisp(WindowWork* wp, f32 x, f32 y) {
    const GXColor black = {0x00, 0x00, 0x00, 0xFF};
    const char* label = portTrGame("{B} Back");
    const f32 full = (f32)FontGetMessageWidth(label);
    const f32 room = BACK_W - 12.0f;
    const f32 k = full * 0.7f > room ? room / full : 0.7f;
    f32 textWas;
    winKirinukiGX(wp, 0, x + BACK_RIGHT - BACK_W, y + backTop(), BACK_W, BACK_H);
    winFontInit();
    textWas = portButtonsGameTextScale(k);
    portTextFit("settings-back", label, full * 0.7f, room, 1);
    winFontSet((Vec){x + BACK_RIGHT - BACK_W / 2.0f - full * k / 2.0f, y + backTop() - 4.0f, 0.0f}, (Vec){k, k, k},
               black, "%s", label);
    portButtonsGameTextScale(textWas);
}

void portPauseSettingsDisp(s32 camId, WindowWork* wp, s32 idx) {
    static u32 sStepped;
    const f32 x = wp->menu[idx].x;
    const f32 y = wp->menu[idx].y;
    /* (opened from the Multiplayer page: on its tab, in its colour) */
    /* (as the Start menu's Modes tab, portPauseSettingsAsModes: on that tab, in its colour) */
    const int inside = wp->active == PORT_PAUSE_SETTINGS_TAB + 11 ||
                       (sHosted && wp->active == PORT_PAUSE_ONLINE_TAB + 11) ||
                       (sAsModes && wp->active == PORT_PAUSE_MODES_TAB + 11);
    (void)camId;
    sDrawnAt = VIGetRetraceCount();
    if (inside && sStrip && stripShown()) {
        portPauseHandScale(STRIP_HAND); /* (the strip's hand: small, pointing up at its sub-tab: pointAt) */
        portPauseHandTurn(90.0f);
    } else if (inside && sCat < 0 && portPausePage() == NULL && !sBindings && sRow < sCount &&
               (sRows[sRow].home == HOME_QUICK || sRows[sRow].home == HOME_FOOT)) {
        portPauseHandScale(HOME_KEY_HAND); /* (the home's keys: a small hand on the key's left edge, pointAt) */
    }

    /* the slide between the pages, once a frame, at the menu's speed (port/include/port/menu_speed.h) */
    if (sStepped != gp->retraceCount) {
        f32 d = (f32)portMenuFrames(FPS_FRAMES(8));
        sStepped = gp->retraceCount;
        d = d < 1.0f ? 1.0f : d;
        sSlide += (sSlideTo - sSlide) / d;
        if (fabsf(sSlideTo - sSlide) < 0.002f) {
            sSlide = sSlideTo;
        }
        sSide += (sSideTo - sSide) / d;
        if (fabsf(sSideTo - sSide) < 0.002f) {
            sSide = sSideTo;
        }
    }

    winBgGX(wp, sHosted ? PORT_PAUSE_ONLINE_TAB : sAsModes ? PORT_PAUSE_MODES_TAB : PORT_PAUSE_SETTINGS_TAB, x, y);
    if (portPausePage() != NULL) { /* (over the Bindings page too) */
        portPausePageDisp(wp, x, y);
        return;
    }
    if (sBindings) { /* the Bindings page (pause_bindings_aurora.c): on the page's panel */
        winKirinukiGX(wp, 0, x - 270.0f, y + 144.0f, 540.0f, 270.0f);
        portPauseBindingsDisp(wp, x, y, inside);
        return;
    }
    if (sSlide < 1.0f) { /* the buttons: down behind the help box, the book over them, as it comes up */
        if (sSide < 1.0f) { /* the home (out to the left as a hub's buttons come in) */
            if (sCat < 0) {
                homeDisp(wp, sRows, sCount, sRow, x - HUB_SLIDE_X * sSide, y, inside);
            } else {
                homeDisp(wp, sFront, sFrontCount, sFrontRow, x - HUB_SLIDE_X * sSide, y, 0);
            }
        }
        if (sSide > 0.0f) { /* the Modes hub's: in from the right */
            buttonsDisp(wp, sHubFront, sHubFrontCount, hubShown() ? sRow : sHubFrontRow, 1,
                        x + HUB_SLIDE_X * (1.0f - sSide), y);
            hubTitleDisp(x + HUB_SLIDE_X * (1.0f - sSide), y + 200.0f * sSlide);
        }
    }
    if (sSlide > 0.0f) { /* the book: up from below, as the Journal's map comes */
        const f32 by = y - 480.0f * (1.0f - sSlide);
        if (sCat >= 0 && !hubShown()) {
            if (!buttonsShown()) {
                follow(); /* (the view's rows fewer since the last move: Large text changed, the help box rose) */
            }
            if (splitOpen()) {
                /* the two-page view: the page the panel was opened from on the left (names alone, its row marked),
                   the panel's rows on the right with the hand */
                const SubTabs* const subsWas = sSubTabs;
                const int subNWas = sSubShownCount;
                int shownWas[MAX_SUBS];
                memcpy(shownWas, sSubShown, sizeof(shownWas));
                sSubTabs = sLeftSubs; /* (the page's strip stays over the book: its tabs as they were) */
                sSubShownCount = sLeftSubN;
                memcpy(sSubShown, sLeftSubShown, sizeof(sLeftSubShown));
                bookSide(1);
                sNamesOnly = 1;
                pageDisp(wp, sLeft, sLeftCount, sLeftRow, sLeftTop, x, by, 0);
                sNamesOnly = 0;
                sSubTabs = subsWas;
                sSubShownCount = subNWas;
                memcpy(sSubShown, shownWas, sizeof(shownWas));
                bookSide(2);
                sSecondPass = 1;
                pageDisp(wp, sRows, sCount, sRow, sTop, x, by, inside);
                sSecondPass = 0;
            } else if (splitList()) {
                /* ... a list of panels on the left with the hand, the chosen one's rows on the right */
                bookSide(1);
                pageDisp(wp, sRows, sCount, sRow, sTop, x, by, inside);
                if (sPrevCount > 0 && sRow < sCount && sRows[sRow].label == sPrevOf) {
                    bookSide(2);
                    sSecondPass = 1;
                    pageDisp(wp, sPrev, sPrevCount, -1, 1, x, by, 0);
                    sSecondPass = 0;
                } else if (sRow < sCount && sRows[sRow].kind == KIND_SECTION && sRows[sRow].desc != NULL) {
                    /* a section on the full page only (Modes > Battles' Battle maker): its name and what it is on the
                       right page, as a panel's rows stand there, {A} taking it to the full page */
                    sectionPreviewDisp(&sRows[sRow], x, by);
                }
                bookSide(1);
            } else {
                bookSide(0);
                pageDisp(wp, sRows, sCount, sRow, sTop, x, by, inside);
            }
        } else {
            bookSide(0);
            pageDisp(wp, sOut, sOutCount, sOutRow, sOutTop, x, by, inside);
            bookSideNow();
        }
    }
    backDisp(wp, x, y); /* (the way out, on the front page, the hubs and every category's page) */
}

/* the two-page view's right page for a KIND_SECTION row (a section only on Paper Cut's full page): its name as a
 * panel's title, a rule under it, and what it is, in the game's font */
static void sectionPreviewDisp(const Row* r, f32 x, f32 y) {
    static const GXColor kHeading = {0x3A, 0x1C, 0x66, 0xFF}; /* (pageDisp's heading and rule) */
    static const GXColor kRule = {0x3A, 0x1C, 0x66, 0x50};
    const f32 left = 26.0f, right = 244.0f; /* (bookSide(2)'s ROW_X and VALUE_X) */
    bookSide(2);
    winFontInit();
    fitText(x + left - 6.0f, y + ROW_TOP + ROW_STEP - 2.0f, right - left + 10.0f, 0.74f * LARGE, kHeading,
            portTrGame(r->c.label != NULL ? r->c.label : r->label), 0);
    portPauseBox(x + left - 8.0f, y + ROW_TOP + 3.0f, right - left + 14.0f, 1.5f, kRule);
    portUiText(x + left, y + ROW_TOP - 6.0f, 0.62f * LARGE, PORT_UI_INK, PORT_UI_LEFT, right - left,
               portUiGameText(r->desc));
}

/* --- A form's page of its own (port/include/port/pause_forms.h), over the
 * Settings or the Wardrobe tab */

static const PortPausePage* sPage;

void portPauseOpenPage(const PortPausePage* page, int arg) {
    sPage = page;
    if (page != NULL && page->open != NULL) {
        page->open(arg);
    }
}

void portPauseResumePage(const PortPausePage* page) {
    sPage = page;
}

int portPauseStartTaken(void) {
    return sConfirm != 0 || portPauseTextUp() || portPauseOnlineTakesStart() || portBindingsCapturing();
}

int portPauseSettingsConfirming(void) {
    return sConfirm != 0;
}

const PortPausePage* portPausePage(void) {
    return sPage;
}

int portPausePageMain(WindowWork* wp) {
    static char sShown[sizeof(sPageHelp)];
    static int sN;
    const PortPausePage* page = sPage;
    const char* help;
    int ret;
    if (page == NULL) {
        return -1;
    }
    ret = page->main(wp);
    if (ret < 0) {
        sPage = NULL;
        sConfirm = 0;
        return ret;
    }
    help = page->help != NULL ? page->help() : NULL;
    if (help != NULL) {
        static char tag[32]; /* (winMsgEntry keeps the tag's address) */
        if (strcmp(help, sShown) != 0) { /* (a tag a text: winMsgEntry keeps the text while the tag is the same) */
            snprintf(sShown, sizeof(sShown), "%s", help);
            snprintf(sPageHelp, sizeof(sPageHelp), "%s", help);
            sN++;
            portSpeechMenu(help);
        }
        snprintf(tag, sizeof(tag), "pc_menu_page%d", sN);
        winMsgEntry(wp, 0, tag, 0);
    }
    return 0;
}

void portPausePageDisp(WindowWork* wp, float x, float y) {
    if (sPage != NULL && sPage->disp != NULL) {
        sPage->disp(wp, x, y);
    }
}

const char* portPauseSettingsMsg(const char* tag) {
    if (strncmp(tag, "pc_menu_", 8) != 0) {
        return NULL;
    }
    if (strncmp(tag, "pc_menu_page", 12) == 0) {
        return sPageHelp; /* a form's page's (portPausePageMain) */
    }
    if (strncmp(tag, "pc_menu_wardrobe", 16) == 0) {
        return portPauseWardrobeMsg(tag);
    }
    if (strncmp(tag, "pc_menu_online", 14) == 0) {
        return portPauseOnlineMsg(tag);
    }
    if (strncmp(tag, "pc_menu_quit", 12) == 0) {
        return portPauseQuitMsg(tag);
    }
    if (portPauseBindingsHelp(tag) != NULL) {
        return portPauseBindingsHelp(tag);
    }
    if (strcmp(tag, "pc_menu_settings") == 0) {
        static char sTab[256];
        portPauseWrap(portTrGame("Change Paper Cut's settings here."), sTab, sizeof(sTab));
        return sTab;
    }
    if (strncmp(tag, "pc_menu_settings_", 17) == 0) {
        return sHelp; /* the selected row's (pointAt) */
    }
    return NULL;
}
