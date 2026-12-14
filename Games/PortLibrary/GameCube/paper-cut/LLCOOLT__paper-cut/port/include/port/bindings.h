/* Bindings (port/settings/features/bindings.cpp): the keys and controller
 * buttons for the game's buttons and for Paper Cut's own actions, on one page
 * (Controls > Bindings), as other PC games have it.
 *
 *  - The game's buttons (A, B, X, Y, Z, L, R, Start, the D-pad, both sticks'
 *    directions): a key and a second key on the keyboard (player 1), and the
 *    chosen player's controller button or stick direction and a second one
 *    (any button, stick or trigger direction: a trigger as A). Aurora keeps
 *    the first key and the controller's (PADKeyButtonBinding,
 *    PADButtonMapping, PADAxisMapping, saved by PADSerializeMappings per
 *    controller model); the second keys and second buttons are Paper Cut's
 *    settings (key2_*, pad2_<row>_p<player>).
 *  - Paper Cut's actions (below): a key and a second key, each with Ctrl,
 *    Shift, Alt or Cmd/Win held if wanted (Ctrl + F5: the most modifiers
 *    held wins), and two controller bindings, each a button or two held
 *    together (a combo, such as Back + R), in settings.txt (bind_<action>_key,
 *    _key2, _pad, _pad2). Any controller does them.
 *  - Profiles: the whole set under a name (<user>/bindings/<name>.txt), the
 *    controller's part loaded onto the chosen player; each player's active
 *    profile takes their changes, and one can be loaded whenever a kind of
 *    controller connects (<user>/bindings/defaults.ini).
 *
 * The rules: a key or controller button the player gave to one of the game's
 * buttons doesn't also do an action (the game's wins; a combo needs one of
 * its two buttons free); a button that starts a combo still does its own
 * action alone, when it is let go without the combo; the game doesn't see a
 * combo's buttons while both are held, nor the one still held after the
 * other is let go (until it is let go too). An action that is off online (rewind,
 * save states...) stays off there: its feature decides. */
#ifndef PORT_BINDINGS_H
#define PORT_BINDINGS_H

#ifdef __cplusplus
extern "C" {
#endif

enum PortBindAction {
    PORT_BIND_SETTINGS,      /* F1, Back: the settings page */
    PORT_BIND_FAST_FORWARD,  /* Tab, Back + the right stick pressed in: held (or toggles, as the setting says) */
    PORT_BIND_FF_TOGGLE,     /* none: fast-forward on and off */
    PORT_BIND_REWIND,        /* Backspace (rewind_key), Back + B (or rewind_pad's old choice): held */
    PORT_BIND_PHOTO,         /* P, both sticks pressed in */
    PORT_BIND_SCREENSHOT,    /* F12, Back + Y */
    PORT_BIND_SAVE_STATE,    /* F5, Back + D-pad up */
    PORT_BIND_LOAD_STATE,    /* F8, Back + D-pad down */
    PORT_BIND_FRAME_HOLD,    /* F6, Back + D-pad left: frame advance on and off */
    PORT_BIND_FRAME_STEP,    /* F7, Back + D-pad right: one frame (held: one per key repeat) */
    PORT_BIND_MESSAGE_LOG,   /* L, Back + X */
    PORT_BIND_DISPLAY_MODE,  /* F11 (and Alt+Enter, fixed) */
    PORT_BIND_VOLUME_DOWN,   /* F9 */
    PORT_BIND_VOLUME_UP,     /* F10 */
    PORT_BIND_MUTE,          /* F3 */
    PORT_BIND_QUICK_SWAP,    /* V, the left stick pressed in: held (polled) */
    PORT_BIND_WALK_BOOST,    /* Sprint: Left Shift, the right stick pressed in (walk_boost_key/_pad): held (polled) */
    PORT_BIND_PING,          /* G, Share/Capture: co-op pings, held to aim (polled per player, port/include/port/ping.h) */
    PORT_BIND_LUA_CONSOLE,   /* F4: Lua mods' console (port/settings/features/lua_console.cpp) */
    PORT_BIND_PARTNER_HINT,  /* H, Back + A: the partner says where to go next (port/include/port/qol.h) */
    PORT_BIND_LAUNCHER,      /* F2, Back + Start: Back to the launcher's question (port/include/port/launcher_back.h) */
    PORT_BIND_NOTE_READ,     /* C, LB / L1: tapped, opens the paper note Mario stands at (A opens the one he faces);
                                held, the notes' quick wheel (polled, player 1's; the game's L, which Mario doesn't use
                                in the field, does it too, but for a tap with the Spin Dash on: port/include/port/notes.h) */
    PORT_BIND_SPIN_DASH,     /* Z: Paper Mario 64's Spin Dash (polled per player; a tap of the game's L, a controller's
                                left trigger, does it too, a paper note nearby or not: port/include/port/pm64_spin.h) */
    PORT_BIND_ITEM_WHEEL,    /* I: the item wheel, held (polled, player 1's; the game's R held, a controller's right
                                trigger, does it too: port/include/port/item_wheel.h) */
    PORT_BIND_REMAKE_LOOK,   /* none: the remake's look and the GameCube's, live (port/include/port/remake_toggle.h;
                                a controller's way: the Start menu's Settings front page, or a combo bound here) */
    PORT_BIND_AC_AUTO,       /* O: automatic action commands on and off (port/include/port/gameplus.h
                                portAcAutoToggle; GitHub #89; the Start menu's Settings, Accessibility, too) */
    PORT_BIND_TEX_DUMP,      /* T: the scene's textures saved as PNGs for a texture pack (port/include/port/
                                texture_packs.h; the Start menu's Mods > Texture pack list too) */
    PORT_BIND_QUICK_SAVE,    /* none: a save state in the quick slot used last, with Quick states on (port/include/
                                port/quick_states.h; the Start menu's Settings: Save state) */
    PORT_BIND_QUICK_LOAD,    /* none: that slot loaded (the Start menu's Settings: Load state) */
    PORT_BIND_CLIP,          /* K, Back + the left stick pressed in: the last moments saved as a video, with Clip
                                that on (port/include/port/clip.h; the Start menu's Settings: Clip that) */
    PORT_BIND_WHERE_AM_I,    /* J: Find your way by sound's reading of the room, with it on (port/include/port/
                                sound_guide.h; the Start menu's Settings: Where am I?) */
    PORT_BIND_BATTLE_LOG,    /* U: the Battle log's reader, with it on (port/include/port/battle_notes.h; Tactics:
                                Battle log) */
    PORT_BIND_BATTLE_STATUS, /* B: the battle read aloud (port/src/aurora/battle_status_aurora.c; a tap or a click on
                                Mario's HP and FP in a battle too) */
    PORT_BIND_ASK_KERSTI,    /* none: ask Kersti, with her out (port/include/port/ss_kersti.h); the game's Y does it
                                too in the field while nothing else there has Y (a controller's Y, the keyboard's F;
                                touch: a tap on her) */
    PORT_BIND_STICK_SPIN,    /* N: that player's stick turned round while held, for Tube Mode, the spin hammer and the
                                Spring Jump (polled per player, port/src/common/assist_pc.c; no controller button by
                                default: Hold to spin does it on every device, GitHub #129) */
    PORT_BIND_COUNT
};

/* A feature's action: called with down 1 on its press (repeat: a held key's
 * repeat) and 0 on its release; returns nonzero when it did something (the
 * key or button is then nobody else's). Set at start (a static initializer). */
typedef int (*PortBindHandler)(int down, int repeat);
void portBindingsSetHandler(int action, PortBindHandler handler);

/* Every SDL event, first (port/settings/settings_ui.cpp's portSettingsEvent):
 * a key or button being chosen on the page, then the actions. Nonzero: used. */
int portBindingsEvent(const void* sdlEvent);
/* A key or controller button is being chosen on the page (B and Escape don't
 * close it meanwhile). */
int portBindingsCapturing(void);
/* An action's key or controller binding held now (the polled ones: quick swap,
 * walk boost). */
int portBindingsHeld(int action);
/* The same for one player: port 0's keys and controller, or port 1-3's
 * controller (the keyboard is player 1's). */
int portBindingsHeldOn(int action, int port);
/* An action's first controller binding works on that port's controller (0-3): a button or combo that isn't
 * also one of the game's buttons there (a GameCube-layout controller's left shoulder is the game's L); 0
 * none, or no controller in that port. */
int portBindingsPadUsableOn(int action, int port);
/* An action's first key's name ("F12"), or "" without one; its controller
 * binding's ("Back + R"), as printed on player 1's controller, or "". */
const char* portBindingsKeyName(int action);
const char* portBindingsPadName(int action);
/* The same two in the game's encoding (portTrGame's), for text its font draws: a Start menu form's value */
const char* portBindingsKeyNameGame(int action);
const char* portBindingsPadNameGame(int action);
/* What player 1's binding is, for the text's button icons (port/include/port/
 * button_markup.h): an action's (action >= 0) or a game row's (action -1;
 * row 0-19: A B X Y Z L R Start, the D-pad's up down left right, the stick's,
 * the C-stick's), its key (pad 0) or controller binding (pad 1). Returns 0
 * none; 1 a key (a the scancode, b its modifiers: 1 Ctrl, 2 Shift, 4 Alt, 8
 * Cmd/Win); 2 a button (a, SDL_GamepadButton); 3 two buttons together (a, b);
 * 4 a stick or trigger direction (a the SDL_GamepadAxis, b its sign). */
int portBindingsWhat(int action, int row, int pad, int* a, int* b);
/* A game row's key or second key (player 1's keyboard) held now (port/include/port/menu_buttons.h). */
int portBindingsGameKeyHeld(int row);
/* The game's rows (portBindingsWhat's row, portBindingsGameKeyHeld's) */
enum {
  PORT_GAME_ROW_A = 0,
  PORT_GAME_ROW_B = 1,
  PORT_GAME_ROW_X = 2,
  PORT_GAME_ROW_Y = 3,
  PORT_GAME_ROW_DPAD_UP = 8,
  PORT_GAME_ROW_DPAD_DOWN = 9,
  PORT_GAME_ROW_DPAD_LEFT = 10,
  PORT_GAME_ROW_DPAD_RIGHT = 11,
  PORT_GAME_ROW_STICK_UP = 12,
  PORT_GAME_ROW_STICK_DOWN = 13,
  PORT_GAME_ROW_STICK_LEFT = 14,
  PORT_GAME_ROW_STICK_RIGHT = 15,
  PORT_GAME_ROW_CSTICK_UP = 16,
  PORT_GAME_ROW_CSTICK_DOWN = 17,
};
/* A game row's key or second key, as the player bound them, held now (a test script's held key too): for Paper Cut's
 * own windows that move by the game's keys (the battle log's and the message log's scrolling, the partner wheel,
 * photo mode), never WASD and the arrows by name, which a player who moved the stick elsewhere no longer has for it
 * (and may have given to something else). 0 while typing in a box. */
int portBindingsGameRowKeyHeld(int row);
/* scancode is one of a game row's keys (either column) */
int portBindingsGameRowKeyIs(int row, int scancode);
/* A key's name as the player's keyboard layout prints it: the character a letter, digit or symbol key types there
 * (a German keyboard: the key SDL names Z prints Y, ';' prints Ö), upper case, in out (UTF-8, or latin1: one
 * Latin-1 byte, the glyph labels' and the game font's). 0 for any other key (Space, Enter, F1, the keypad...) or a
 * character that can't be written so: then SDL's own name, the US layout's. Bindings are kept by scancode (where
 * the key is), so they work on any layout; only the names shown follow it. */
int portKeyLayoutName(int scancode, int latin1, char* out, int size);
/* Tests: an input script's held "key NAME" on one of the game's keys put into controller 1 (pad: that one
 * PADStatus) after the script's step, as the keyboard gives it (input_pc.c's applyScript, Aurora). */
struct PADStatus;
void portBindingsApplyTestKeys(struct PADStatus* pad);

/* The Start menu's bindings page (port/src/aurora/pause_bindings_aurora.c),
 * player 1's, in the game's windows and font. Rows: the game's buttons and
 * stick directions (portBindingsGameRows of them), then Paper Cut's actions;
 * four columns: 0 the keyboard's key, 1 the second key, 2 the controller's
 * button, 3 the second button.
 *   portBindingsRowName      a row's name (English, for portTrGame)
 *   portBindingsCellText     what a cell is now, in the game's encoding (for
 *                            its font, translated): a key's name, a button's
 *                            ("Cross", "View + RB"), "(none)", or "Press a
 *                            key..." / "Press a button..." while asked
 *   portBindingsAsk          ask for the cell's key or button (5 seconds;
 *                            portBindingsCancel, Escape, or Start held
 *                            for a second leave it; a key's question takes
 *                            Escape held for a second as the key Escape)
 *   portBindingsAskNeedsPad  1 when the cell is a controller's and none is
 *                            connected (portBindingsAsk would ask nothing)
 *   portBindingsKeyQuestionPadToo  a key's question names the controller's
 *                            ways out too (a controller in hand, its prompts
 *                            a controller's)
 *   portBindingsClear        the cell's binding taken off (none)
 *   portBindingsBusy         asking, or waiting for everything to be let go
 *                            after: the menu takes no input meanwhile
 *   portBindingsConflict     the cell's binding is also another row's: that
 *                            row's name (English), or NULL
 *   portBindingsResetRow / portBindingsResetAll   the defaults (all: player 1's) */
int portBindingsGameRows(void);
int portBindingsRowCount(void);
const char* portBindingsRowName(int row);
const char* portBindingsCellText(int row, int col);
void portBindingsAsk(int row, int col);
int portBindingsAskNeedsPad(int row, int col);
void portBindingsCancel(void);
int portBindingsKeyQuestionPadToo(void);
void portBindingsClear(int row, int col);
int portBindingsBusy(void);
const char* portBindingsConflict(int row, int col);
void portBindingsResetRow(int row);
void portBindingsResetAll(void);
/* The question (or the wait after it) is the second screen's Start menu's
 * (port/companion_menu.h): the game plays on under it, so the controllers and
 * the keyboard play nothing until it is done (input_pc.c). */
int portBindingsAskedFromSecondScreen(void);

/* Profiles (names as the Start menu's letters can show them; indexes in the
 * list's order, by name, until it changes):
 *   portBindingsProfileCount / Name     the list (read from the folder once)
 *   portBindingsProfileActive(player)   the player's profile, or -1
 *   portBindingsProfileLoad(i, player)  put in: the keyboard's and actions' part
 *                                       for everyone, the controller's onto the
 *                                       player's; it becomes the player's
 *   portBindingsProfileSaveAs(name, player)  the bindings now (the player's
 *                                       controller) under name (one of that name
 *                                       written over); its index, or -1
 *   portBindingsProfileRename(i, name)  its new index, or -1
 *   portBindingsProfileDelete(i)        nonzero when deleted
 *   portBindingsProfileIsDefault(i, player)  1 it is loaded whenever a
 *                                       controller of the kind the player has
 *                                       connects, 0 not, -1 no controller
 *   portBindingsProfileSetDefault(i, player, on)
 *   portBindingsProfilesRefresh         the folder read again */
int portBindingsProfileCount(void);
const char* portBindingsProfileName(int i);
int portBindingsProfileActive(int player);
int portBindingsProfileLoad(int i, int player);
int portBindingsProfileSaveAs(const char* name, int player);
int portBindingsProfileRename(int i, const char* name);
int portBindingsProfileDelete(int i);
int portBindingsProfileIsDefault(int i, int player);
void portBindingsProfileSetDefault(int i, int player, int on);
void portBindingsProfilesRefresh(void);

/* A player's controller back to its defaults (C++ feature files): Aurora's, with the game's A, B, X and Y on
 * the buttons printed A, B, X and Y on a Nintendo-lettered one (a Switch Pro Controller, a Joy-Con pair, an
 * NSO SNES pad, an 8BitDo in Switch mode), where Aurora's go by place. */
void portPadRestoreDefaults(unsigned port);

/* settings.txt read (settings_aurora.c portSettingsLoad): a file from before 0.7.0 (mark bindings_070) gets its new
 * default keys checked once, at the first event: one the player already uses is left unbound, with a notice */
void portBindingsCarryOver(void);

#ifdef __cplusplus
}
#endif

#endif
