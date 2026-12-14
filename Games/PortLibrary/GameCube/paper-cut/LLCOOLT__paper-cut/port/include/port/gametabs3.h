#ifndef PORT_GAMETABS3_H
#define PORT_GAMETABS3_H
/* The game's own five tabs of the Start menu, each with its features' doors (the 0.6.0 settings plan
 * 2.1 and 2.4: "meet it there"): one small key at the end of a page, never a moved or restyled piece of the page.
 *
 *   Mario    "Play as: <hero>" (a pick list: the picks Settings' Play as offers now, and Brothers mode) and
 *            "Wardrobe..."
 *   Party    each linked game's tab (src/window/win_party.c's strip): the Thousand-Year Door's "Looks...", the
 *            others' switch ("Partners: On", "Pixls: Off", Sticker Star's "Kersti: On"); a linked game's tab with
 *            nobody on it: its card, in the moves window's place
 *   Gear     "Item wheel..."
 *   Badges   Badge presets, a row of the Loadouts page
 *
 * Every key changes the SAME setting its Settings row changes, through that row's own setter (a choice made of
 * other settings: its copy and portSettingsApply; a form's row: the form's act), and prints one "[s3] ..." line.
 * The keys and the lists are drawn in the game's windows and font (the kit's key, the game's small window) and
 * work by controller, keyboard, a click and a tap. (port/src/aurora/badge_loadouts_aurora.c; Aurora only: the
 * window files call these under TTYD_BACKEND_AURORA.) */
#ifdef __cplusplus
extern "C" {
#endif

struct WindowWork;

/* --- a key on a page ---
 * Its box: left x, top y (the page unslid), w across and h down, in the 2D units. */
#define PORT_TAB3_KEY_H 20.0f     /* a key's height (the Badges page's Loadouts key is 21) */
#define PORT_TAB3_KEY_TEXT 0.62f  /* its letters (the Loadouts key's) */
#define PORT_TAB3_KEY_PAD 10.0f   /* the letters' inset from its left and right edges */
#define PORT_TAB3_KEY_ICON 0.44f  /* a button picture in its words ("{Y} Wardrobe..."): inside the key's 20, not over its edge */
/* the width its text wants (the game's encoding), no less than least and no more than most */
float portTab3KeyWidth(const char* text, float least, float most);
/* drawn at the page's (xo, yo) slide: chosen (the hand on it) in the chosen cream, dim in grey letters. name: its
 * name for the tests' taps ("dev finger btn:s3_<name>"), kept with its middle for portTab3TargetAt */
void portTab3KeyDraw(float xo, float yo, float x, float top, float w, float h, const char* text, int chosen,
                     int dim, const char* name);
/* the pointer on it this frame: 1 moved over it (the hand goes to it), 2 clicked or tapped, else 0 */
int portTab3KeyPoint(float x, float top, float w, float h);
/* the hand's place for a key (left of it, its finger at the edge) */
void portTab3KeyHand(float x, float top, float h, float* hx, float* hy);
/* a help box message for an English text (the help box shows messages by their tag): made the first time and again
 * when the language changes; returns the message's own tag ("pc_s3_help_NN"), for winMsgEntry. tag: unused (NULL) */
const char* portTab3Msg(const char* tag, const char* english);

/* --- the lists a key opens (one at a time, over the page; B closes) --- */
enum {
    PORT_TAB3_LIST_NONE = 0,
    PORT_TAB3_LIST_PLAY_AS,      /* the Mario tab's: the picks, then Brothers mode */
    /* the Party tab's card for a game's tab with nobody on it: its one switch, the game's name over it (in the
       strip's order: PORT_TAB3_LIST_GAME_TTYD + the game) */
    PORT_TAB3_LIST_GAME_TTYD,
    PORT_TAB3_LIST_GAME_PM64,
    PORT_TAB3_LIST_GAME_SPM,
    PORT_TAB3_LIST_GAME_SS, /* (Sticker Star's: Kersti's switch, the key on its tab; no card of its own) */
};
void portTab3ListOpen(int which);
/* the list up now (PORT_TAB3_LIST_*), 0 none */
int portTab3ListUp(void);
/* each frame its page has the pad: 1 while it is up (it took the input: the page does nothing else this frame);
 * the frame it closes it returns 1 too, with portTab3ListUp() 0 after */
int portTab3ListMain(struct WindowWork* wp);
/* drawn over the page at its slide (the hand's place set to its row) */
void portTab3ListDisp(struct WindowWork* wp, float xo, float yo);
/* a setting changed from a list since this was last asked (the Party tab loads its partners' looks again) */
int portTab3ListChanged(void);

/* --- the Party tab's games (0 Thousand-Year Door, 1 Paper Mario 64, 2 Super Paper Mario, 3 Sticker Star) --- */
/* the game's switch as its key says it ("Partners: On", the game's encoding); help: what the help box says for it
 * (English: the last answer, why it can't change, or what it does); grey: it can't change now */
const char* portTab3GameKey(int game, const char** help, int* grey);
/* the key pressed: the Settings row's own setter, or the reason it can't, in the key's help ("[s3] party tab: ..."
 * lines); 1 when the setting changed */
int portTab3GamePress(int game);
/* the game's name (English, for portTrGame) */
const char* portTab3GameName(int game);
/* tests: a target of the page's own ("party_game_0" ..), its middle in the 2D units, for portTab3TargetAt */
void portTab3TargetSet(const char* name, float gx, float gy);

/* --- what the keys say --- */
/* the Mario tab's "Play as: <hero>" (the game's encoding); NULL while Settings shows no Play as row */
const char* portTab3PlayAsText(void);
/* 1 while Dress-up is on (the setting "dress_up", the Explorer pack's): the Mario tab's Play as and Wardrobe keys and
 * the Party tab's Looks are shown; 0: the game's pages as they were (Classic, Classic+) */
int portDressUpOn(void);
/* 1 while the Play as row can't change now (Brothers mode, console-accurate mode): the key in grey */
int portTab3PlayAsLocked(void);

/* tests (flows_pc.c's targetAt, "btn:s3_<name>"): a key's or a list row's middle as last drawn, in the 2D units;
 * 0 when it was not drawn within the last frames. Keys: mario_playas, mario_wardrobe, party_switch, party_looks,
 * gear_wheel; the Party tab's games: party_game_0 .. party_game_3; list rows: list_0 .. list_9 */
int portTab3TargetAt(const char* name, float* gx, float* gy);

#ifdef __cplusplus
}
#endif
#endif
