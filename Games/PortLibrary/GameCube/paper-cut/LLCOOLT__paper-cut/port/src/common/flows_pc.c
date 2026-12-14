/* The device flows (tests: tests/port/testpass/flows_*.json, docs/TESTING.md): an input script's "dev"
 * steps play a session as a player's own devices would, not as the script's controller 1:
 *
 *   dev wait N                  N frames with controller 1 left to the devices (the script's plain steps
 *                               write controller 1 every frame; a dev step never does)
 *   dev pad N attach [KIND]     a virtual SDL controller N (1-4) plugged in: xbox (default), ps, switch, deck
 *   dev pad N detach            ... switched off
 *   dev spin N DEG F [EVERY]    test pad N's stick at full tilt turned round DEG degrees a frame for F frames,
 *                               written to the pad every EVERY-th frame (default 1; 4: a pad that reports at 15 Hz,
 *                               GitHub #129's handheld), then let go; a dev hold's button stays held meanwhile
 *   dev pad N KEYS F            KEYS held on it for F frames, then let go (a b x y z l r start back share,
 *                               rstick lstick the sticks pressed in, paddle1 the right back paddle (a button of
 *                               the player's own choosing on the Bindings page),
 *                               dup ddown dleft dright, left right up down the stick, cleft cright cup cdown
 *                               the C-stick, joined with '+'; the
 *                               GameCube's buttons as the port maps them, or south east west north: the
 *                               controller's own face buttons, as Paper Cut's own pages read them)
 *                               a stick that isn't a new controller's (stick calibration's tests): lx=P ly=P
 *                               cx=P cy=P an axis at P percent (y up) while held; skew=PX:PY the stick rests
 *                               that far off centre and gate=P both sticks reach only P percent in an
 *                               eight-cornered gate, from then on (skew=0:0, gate=0: as new)
 *   dev key KEY F               a keyboard key held F frames: a GameCube button's name as the keyboard's
 *                               port has it bound, or esc, enter, tab, f1, backspace, pageup, pagedown, shift,
 *                               arrowleft/right/up/down (the arrow keys themselves: the full settings page's lists)
 *   dev touch CONTROL F         a finger on a touch control F frames (a b x y z l r start menu swap,
 *                               stick-left stick-right stick-up stick-down: the touch build)
 *   dev finger NX NY F          a finger at window fraction NX, NY (a tap on a menu's row, on the picture)
 *   dev click NX NY [left|middle|right|x1] [F]  the mouse's left (middle, right, side) button clicked at window fraction
 *                               NX, NY, held F frames (default 4: a click; longer, a long press, the one-button
 *                               switch's held back)
 *   dev click|finger row:NAME|key:K|tab:T [..]  the same at a place by what is there (partner:out, the field partner
 *                               out with Mario): a Start menu Settings row or
 *                               front-page button by its label (row:Back, wrow:Back, orow:Back: the Settings
 *                               tab's, the Wardrobe's, the Multiplayer page's Back button; spaces as they are,
 *                               '_' or "quoted": the words
 *                               up to a button or a number are the name), the text page's key (a letter,
 *                               Space, Delete, Paste, Done), a Start menu tab (settings, online, or its id);
 *                               wrow:NAME a Wardrobe row in view, prow:NAME a row of the open Badges loadouts or
 *                               badge builder page, btn:loadouts the Badges page's Loadouts button, pick:N|last a mode's
 *                               window's choice (the roguelike's and the Pit of 1000's pick of three, a shop's
 *                               ware or Leave, an event's choice), card:NAME a level's results card key,
 *                               choice:N|last|TEXT a talk's choice's row (from 0, or the one whose text starts with
 *                               TEXT, '_' for a space, any case: choice:Yes), lvup:N the level-up's block (0 HP,
 *                               1 FP, 2 BP), name:K the name entry's letter K, back, end, or its question's yes, no,
 *                               srow:N|last the game's open list's row N (a shop's wares, an item, a partner:
 *                               winMgrSelect), punctuation in TEXT optional (choice:no_thanks)
 *                               troom:MAP a room's tile on fast travel's map, tway:N its ways in's row N (from 0)
 *                               nrow:NAME the Progress book's Numbers page entry by name (nrow:Records, nrow:last)
 *                               ptab:NAME the Progress book's tab (Plaques, Scrapbook, Numbers, This_week, Recap)
 *                               srow:NAME the full settings page's row (srow:Label/Choice a choice's entry,
 *                               srow:Close its Close). A row on its page but out of view is scrolled to first
 *                               (the wheel's notches, the touch stick's tilts); a second press on a row the
 *                               first already chose (the page moved on) is let be
 *   dev text WORD              WORD typed on the keyboard (SDL's text input: the on-screen keyboards' typing)
 *   dev hover NX NY|TARGET      the mouse moved there with no button (a pointer over a thing picks it)
 *   dev until WHAT [MAX]        devices' frames until WHAT: field, battle, menu, nomenu, settled, players=N,
 *                               seq=N (seqdrv.h: 1 title, 6 file select), lvend (a level-up's curtain or
 *                               after), lvup (its blocks taking the pick), lvbox (the Director's Cut box), naming
 *                               (the name entry), asking (its End question), pick changed (the window a pick:N
 *                               aimed at gone: none, or the next one), map=NAME (default at most 3600
 *                               frames; not reached: "[flows] FAIL"), and the waits that stand in for a fixed
 *                               count of frames (0.6.0, docs/TESTING.md): still (Mario on the floor, at rest and
 *                               not moved for 4 frames: a warp's fall over), hammer over (no hammer swing or spin
 *                               going on, or not in the field: a battle, a room change), hub walkers=N (the hub
 *                               joined holds N walkers, this player too), map ready (map ready=NAME: the room
 *                               in and on screen, no change pending, Mario posed), battle start, battle menu
 *                               (battle menu mario|partner: a command menu taking input), battle cursor=jump|hammer|
 *                               item|special|tactics|partner|bros (the ring at rest on it), battle pick=KEY (a move
 *                               list at rest on the duo move or Bros. Attack KEY, or the move whose name tag is KEY), battle over (the field
 *                               again), message idle (no message or choice window up), message waiting (a message
 *                               printed, waiting for A), language applied (the menu language the setting asks
 *                               for, two frames drawn in it), setting KEY=V (a declared setting at V), drawn (a
 *                               frame drawn since the step began), remake scripts (the remake's
 *                               scripts read: the title's characters, the credits), message none (the same as message idle),
 *                               message up (a message window up, waiting for A or not),
 *                               list (the game's list window taking keys: a shop's wares), message typed (a message
 *                               window's page all typed: waiting for A, or its choice up), message typing (a
 *                               page still typing: the next page begun), cards turn=S (the Tattle cards duel:
 *                               side S's turn taking its keys), cards playable=S (that, its cursor on a card it
 *                               can play, or none it can), cards curtain=S (that, its cursor on Curtain), cards
 *                               over (the duel decided; holds for the others as well)
 *   dev mash DEVICE KEY WHAT [MAX]  the same, KEY pressed every 24 frames meanwhile on DEVICE: pad N, key or
 *                               touch (a title, a file menu, a battle played with A)
 *   dev units                   the battle's units (kind, name, side, position, parts' models) and the NPCs in
 *                               use, in a battle the field's NPCs and every model in use by its file too,
 *                               logged "[flows] unit/npc/field npc/pose ..." (who is that in the still)
 *   dev watch N                 the motion watch on: Mario's and each party member's motion logged as it
 *                               changes ("[motion] ..."), and a jump, fall, hop or hammer not back to standing
 *                               or walking within N frames (anything else within 6 N) is "[flows] STUCK"
 *   dev state [LABEL]           the devices' state now, one line ("[flows] state LABEL: ...")
 *   dev ifnot COND then STEP    STEP (a dev step) only when COND doesn't hold: a player's own way out after
 *                               a check failed, so the rest of the flow still runs
 *   dev online leave           the Online page's Leave; dev online join CODE: its Join with a room's code
 *   dev mark                    the partner's place noted, its hops counted from here (partner moved, hopped)
 *   dev editor                  the touch layout editor opened, as its button does (the touch build)
 *   dev back                    a right click with a menu up (the mouse's back in the game's menus)
 *   dev expect COND             "[flows] ok: COND" or "[flows] FAIL: COND (...)": pad N port P (P 1-4 or
 *                               none), keyboard port P, players N, touch shown|hidden, menu open|closed,
 *                               card open|closed (a player's own card: a co-op guest's Start),
 *                               row=NAME / orow=NAME / wrow=NAME (the page's cursor on that row: by keys,
 *                               "dev ifnot row=NAME then key down" until it holds),
 *                               page open|closed (the settings page), editor open|closed (the touch layout
 *                               editor), settled, control (the field, Mario's keys on, no menu: a talk
 *                               over), pick open|closed (a roguelike run's pick, shop or event window up),
 *                               level started (a level played, its timer running, its goal not met),
 *                               tab=ID (the Start menu's tabs have the cursor on tab ID: settings, modes,
 *                               online or its number; wardrobe: on the Mario tab, the Wardrobe asked for as
 *                               its page next opens), page=ID (that tab's page open; wardrobe: the
 *                               Wardrobe up over a page), row=NAME
 *                               (the Settings page's cursor on the row NAME, '_' for a space),
 *                               seq field|battle, partner N (the member out), partner moved
 *                               (20 units or more from the mark), partner hopped (since the mark; the watch on)
 *
 * Each step after the first frame of a press or a key adds 6 frames of nothing held, so a press's release
 * reaches the game before the next one. testpass.py fails a run with any "[flows] FAIL" or "STUCK" line.
 * The devices are Aurora's (port/settings/features/flows_devices.cpp); the headless build has none, and a
 * device step there fails. */
#include "driver/npcdrv.h"
#include "driver/animdrv.h"     /* (dev units: the models in use) */
#include "manager/filemgr.h"
#include "battle/battle.h"      /* (dev units: _battleWorkPointer's units) */
#include "battle/battle_unit.h"
#include "driver/seqdrv.h"
#include "driver/hitdrv.h"
#include "driver/swdrv.h" /* (swGet: "gswf N") */
#include "evt/evt_msg.h"
#include "evt/evt_window.h"
#include "manager/evtmgr.h"
#include "mario/mario.h"
#include "mario/mario_party.h"
#include "mario/mariost.h"
#include "party.h"
#include "port/platform.h"
#include "port/menu_tap.h"
#include "port/players.h"
#include "port/player_menu.h" /* (portPlayerMenuAny: "until card") */
#ifdef TTYD_BACKEND_AURORA
#include "port/rogue.h"
#include "port/title_menu.h" /* (portTitleMenuShown: "until menu" on the title) */
#include "port/levels.h"
#include "port/results.h"
#include "port/lua_mods.h"
#include "port/mods.h" /* (portModInstallIdle: "until mods idle") */
#include "port/remake_icons.h" /* (portRemakeArtSettled: "until remake art") */
#endif
#include "port/statesync.h"
#include "port/lan_find.h" /* (portLanFindCount: "until lan rooms N") */
#include "port/screen_live.h" /* ("until map ready") */
#include "port/settings.h"    /* ("until setting KEY=V", "until language applied") */
#include "port/story_test.h"  /* (portBattleCommandMenuUp: "until battle menu") */
#include "port/remake_movie.h" /* (portRemakeMoviePlaying: "movie over"; both backends) */
#include "port/tr.h"          /* (portTrLanguage: "until language applied") */
#include "port/spm.h"         /* (portPartyLookAt: "hint:look:N") */
int portPartySwapAt(float* gx, float* gy); /* win_party.c: "hint:swap" */
#include "driver/hitdrv.h" /* (hitObjGetPos: "hit NAME y<V") */
#include "win/win_main.h"
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int portMenuListRowAt(int k, float* gx, float* gy); /* menu_tap_pc.c ("srow:", "until list"; every backend) */

#include "port/hub.h"            /* (portHubWalkers: "hub walkers=N"; every backend) */
#include "port/remake_movie.h"   /* (portRemakeMoviePlaying: "movie over"; every backend, headless's the stubs) */

#ifdef TTYD_BACKEND_AURORA
#include "port/pause_settings.h" /* (the tabs' ids: targetAt) */
#include "port/menu3.h"          /* (the Modes tab's id; the Wardrobe, a page over the Mario tab: "tab=wardrobe") */
#include "port/adventure_setup.h" /* (portAdventureTileAt: targetAt's "arow:") */
#include "port/gametabs3.h"      /* (portTab3TargetAt: targetAt's "btn:s3_") */
int portCardsStageTest(int s, int what); /* cards_stage_aurora.c ("cards turn=S", "cards playable=S") */
int portFlowsPadAttach(int n, const char* kind); /* port/settings/features/flows_devices.cpp */
void portFlowsPadDetach(int n);
int portFlowsPadSet(int n, const char* keys, int down);
int portFlowsPadPort(int n);
int portFlowsKey(const char* key, int down);
int portFlowsTouchShown(void);
int portFlowsTouchStill(int frames);
int portFlowsTouch(const char* name, float x, float y, int down);
int portFlowsTouchCovered(float x, float y);
int portFlowsMouse(float x, float y, int button, int down);
int portFlowsMouseMove(float x, float y);
int portTravelRoomAt(const char* map, float* gx, float* gy); /* warp_map_aurora.c: fast travel's room tile */
int portTravelWayAt(int row, float* gx, float* gy);        /* and a row of its ways in */
int portFlowsPageOpen(void);
int portFlowsEditor(int open);
int portFlowsText(const char* text);
int portFlowsGameToWindow(float gx, float gy, float* fx, float* fy);
void portStartMenuFitOut(float* gx, float* gy); /* src/window/win_root.c */
int portSettingsRowAt(const char* name, float* fx, float* fy); /* settings_ui.cpp: "srow:" */
int portPauseRowAt(const char* want, float* gx, float* gy); /* pause_settings_aurora.c */
int portPauseRowValueAt(const char* want, float* gx, float* gy); /* pause_settings_aurora.c ("vrow:") */
int portPauseSettingsConfirming(void);                       /* pause_settings_aurora.c */
int portPauseOnlineTakesStart(void); /* pause_online_aurora.c: its keyboard up, or a row asking (Leave the room) */
int portPauseCursorRowIs(const char* want);                  /* pause_settings_aurora.c ("row=NAME") */
int portOnlineRowAt(const char* want, float* gx, float* gy); /* pause_online_aurora.c */
int portPlayerMenuButtonAt(const char* name, float* gx, float* gy); /* player_menu_pc.c ("pcard:") */
int portOnlinePictureAt(int i, float* gx, float* gy);         /* pause_online_aurora.c ("tile:") */
int portWardrobeRowAt(const char* want, float* gx, float* gy); /* wardrobe_aurora.c */
#include "port/badge_builder.h"  /* (portBadgeBuilderRowAt: targetAt's "prow:") */
#include "port/badge_loadouts.h" /* (portBadgeLoadoutsRowAt, portBadgeLoadoutsButtonAt) */
#include "port/pause_forms.h"    /* (portPausePage: which page "prow:" aims in) */
#include "port/playmodes.h"      /* (portChapterPlaybillRowAt: the Playbill's "prow:") */
#include "port/quick_states.h"   /* (portQuickStatesRowAt: the quick slots' page's "prow:Slot_1") */
int portPauseTextKeyAt(const char* name, float* gx, float* gy); /* pause_pages_aurora.c */
int portPauseTabAt(int id, float* gx, float* gy); /* src/window/win_root.c */
int portWinRowAt(int k, float* gx, float* gy);     /* src/window/win_root.c (the game's lists: portWinMouse) */
#include "port/menu_search.h"    /* (portMenuSearchRowAt, portMenuSearchHintAt: "prow:", "hint:find") */
#include "port/journal_quests.h" /* (portJournalPinHintAt, portQuestBookPageAt: "hint:pin", "book:") */
#include "port/cards_journey.h"   /* (portCardsJournalPageAt: "book:" in the Card players book) */
#include "port/journal_notes.h"   /* (portJournalNotesPageAt: "book:" in the Notes book's list) */
#include "port/progress_hub.h"    /* (portProgressNumRowAt: "nrow:" on the Progress book's Numbers page) */
#include "port/album.h"           /* (portAlbumCellAt: "acell:" on the Progress book's Album tab) */
#include "port/item_wheel.h"     /* (portItemWheelSlotAt: "slot:") */
#include "port/hub.h"            /* (portHubWalkers: "hub walkers=N") */
#include "port/file_backups.h"   /* (portFileBackupsHintAt: "hint:backups") */
#include "port/pm64_enemy.h"     /* (portPm64EnemyDrawnLately: "pm64 drawn") */
#include "port/remake_script_prep.h" /* (portRemakeScriptReady: "remake scripts") */
#include "port/ss_kersti.h"         /* (portSsKerstiScreen: "kersti:") */
int portPauseTabState(int* cursor, int* open);    /* src/window/win_root.c */
int portWrappedKeyAt(const char* name, float* gx, float* gy); /* curtain_call_aurora.c: "wrapped:Close|Save" */
int portMsgChoiceRowAt(int k, const char* name, float* gx, float* gy); /* msgdrv.c ("choice:") */
int portLvupBlockPlace(int k, float* gx, float* gy);                  /* battle_seq_end.c ("lvup:") */
int portLvupConfirmRowAt(int k, float* gx, float* gy);                /* battle_seq_end.c ("lvbox:yes|no") */
int portNameEntPlace(const char* what, float* gx, float* gy);         /* nameent.c ("name:") */

/* "row:NAME" (a Start menu Settings row or front-page button; '_' for a space), "orow:NAME" (a Multiplayer page
 * row, pause_online_aurora.c), "pcard:NAME" (the open player card's home button: Multiplayer..., Leave_the_room),
 * "key:K" (the text page's key: a
 * letter, Space, Delete, Paste, Done) or "tab:settings|online|N" (a Start menu tab, while the tabs have the
 * cursor), "lrow:K" (row K of the game's list the mouse reads now: the Journal's entries, a tab's list),
 * "hint:find" / "hint:pin" / "hint:backups" (the item and badge lists' Find hint, the Journal map's Pin hint, the
 * file select's Backups hint), "book:left|right"
 * (the Quests book's page), "slot:K" (the item wheel's slot K): its middle as a window fraction, for a click or a
 * finger there */
static int sPickWas; /* portRogueWindowKind() when pick:N was last aimed ("pick changed") */

static int targetAt(const char* what, float* fx, float* fy) {
    char name[96];
    float gx = 0.f, gy = 0.f;
    int ok = 0, i;
    snprintf(name, sizeof(name), "%s", what + 4);
    if (strncmp(what, "slot:", 5) == 0) { /* (the ring's own place, already a window fraction) */
        return portItemWheelSlotAt(atoi(what + 5), fx, fy);
    }
    if (strncmp(what, "srow:", 5) == 0 && !(what[5] >= '0' && what[5] <= '9') && strcmp(what + 5, "last") != 0) {
        /* (the full settings page's row, a choice's entry, Close: a fraction) */
        snprintf(name, sizeof(name), "%s", what + 5);
        for (i = 0; name[i] != '\0'; i++) {
            name[i] = name[i] == '_' ? ' ' : name[i];
        }
        return portSettingsRowAt(name, fx, fy);
    }
    if (strncmp(what, "row:", 4) == 0) {
        for (i = 0; name[i] != '\0'; i++) {
            name[i] = name[i] == '_' ? ' ' : name[i];
        }
        ok = portPauseRowAt(name, &gx, &gy);
    } else if (strncmp(what, "vrow:", 5) == 0) { /* (a Settings row's value side: a panel's row that is a setting) */
        snprintf(name, sizeof(name), "%s", what + 5);
        for (i = 0; name[i] != '\0'; i++) {
            name[i] = name[i] == '_' ? ' ' : name[i];
        }
        ok = portPauseRowValueAt(name, &gx, &gy);
    } else if (strncmp(what, "orow:", 5) == 0) { /* (the Multiplayer page's row: pause_online_aurora.c) */
        snprintf(name, sizeof(name), "%s", what + 5);
        for (i = 0; name[i] != '\0'; i++) {
            name[i] = name[i] == '_' ? ' ' : name[i];
        }
        ok = portOnlineRowAt(name, &gx, &gy);
    } else if (strncmp(what, "pcard:", 6) == 0) { /* (the open player card's home button: player_menu_pc.c) */
        snprintf(name, sizeof(name), "%s", what + 6);
        for (i = 0; name[i] != 0; i++) {
            name[i] = name[i] == '_' ? ' ' : name[i];
        }
        ok = portPlayerMenuButtonAt(name, &gx, &gy);
    } else if (strncmp(what, "tile:", 5) == 0) { /* (the party games' picture N: pause_online_aurora.c) */
        ok = portOnlinePictureAt(atoi(what + 5), &gx, &gy);
    } else if (strncmp(what, "arow:", 5) == 0) { /* (the Adventure setup page's tile: adventure_setup_aurora.c) */
        snprintf(name, sizeof(name), "%s", what + 5);
        for (i = 0; name[i] != '\0'; i++) {
            name[i] = name[i] == '_' ? ' ' : name[i];
        }
        ok = portAdventureTileAt(name, &gx, &gy);
    } else if (strncmp(what, "wrow:", 5) == 0 || strncmp(what, "prow:", 5) == 0) {
        /* (the Wardrobe tab's row; the open port page's row: the Badges page's loadouts page or the builder's) */
        snprintf(name, sizeof(name), "%s", what + 5);
        for (i = 0; name[i] != '\0'; i++) {
            name[i] = name[i] == '_' ? ' ' : name[i];
        }
        if (what[0] == 'w') {
            ok = portWardrobeRowAt(name, &gx, &gy);
        } else if (portPausePage() == &gPortBadgeLoadouts) {
            ok = portBadgeLoadoutsRowAt(name, &gx, &gy);
        } else if (portPausePage() == (const PortPausePage*)&gPortBadgeBuilder) {
            ok = portBadgeBuilderRowAt(name, &gx, &gy);
        } else if (portPausePage() == &gPortMenuSearch) {
            ok = portMenuSearchRowAt(name, &gx, &gy); /* (Find, Show, or a match by its number from 1) */
        } else if (portPausePage() == &gPortQuickStatesPage) {
            ok = portQuickStatesRowAt(name, &gx, &gy); /* (Slot 1, Slot 2, Slot 3) */
        } else {
            ok = portChapterPlaybillRowAt(name, &gx, &gy); /* (the Playbill: Kit, Start, Next, Previous) */
        }
    } else if (strcmp(what, "btn:loadouts") == 0 || strcmp(what, "hint:loadouts") == 0) {
        /* (the Badges page's Loadouts button; hint: its old name) */
        ok = portBadgeLoadoutsButtonAt(&gx, &gy);
    } else if (strncmp(what, "btn:s3_", 7) == 0) {
        /* (a key at the end of one of the game's tabs, or a row of the list it opened: port/include/port/gametabs3.h) */
        ok = portTab3TargetAt(what + 7, &gx, &gy);
    } else if (strncmp(what, "pick:", 5) == 0) { /* (a mode's window: the draft's pick, a ware or Leave, a choice) */
        ok = portRogueWindowChoiceAt(strcmp(what + 5, "last") == 0 ? -1 : atoi(what + 5), &gx, &gy) ||
             portRemixDraftChoiceAt(strcmp(what + 5, "last") == 0 ? -1 : atoi(what + 5), &gx, &gy); /* (the badge draft's) */
#ifdef TTYD_BACKEND_AURORA
        sPickWas = portRogueWindowKind(); /* (the window aimed at: "pick changed" waits for another or none) */
#endif
    } else if (strncmp(what, "results:", 8) == 0) { /* (a results screen's button: Retry, Next, Back_to_Modes, Leave) */
        snprintf(name, sizeof(name), "%s", what + 8);
        for (i = 0; name[i] != 0; i++) {
            name[i] = name[i] == '_' ? ' ' : name[i];
        }
        ok = portResultsButtonAt(name, &gx, &gy);
    } else if (strncmp(what, "card:", 5) == 0) { /* (a level's results card: Play_again, Edit, Leave) */
        snprintf(name, sizeof(name), "%s", what + 5);
        for (i = 0; name[i] != '\0'; i++) {
            name[i] = name[i] == '_' ? ' ' : name[i];
        }
        ok = portLevelCardKeyAt(name, &gx, &gy);
    } else if (strncmp(what, "wrapped:", 8) == 0) { /* (the Wrapped card's keys: Close, Save) */
        ok = portWrappedKeyAt(what + 8, &gx, &gy);
    } else if (strcmp(what, "hint:find") == 0) { /* (the item or badge list's "{Y} Find") */
        ok = portMenuSearchHintAt(&gx, &gy);
    } else if (strcmp(what, "hint:pin") == 0) { /* (the Journal map's "{Y} Pin") */
        ok = portJournalPinHintAt(&gx, &gy);
    } else if (strcmp(what, "hint:backups") == 0) { /* (the file select's "{Y} Backups") */
        ok = portFileBackupsHintAt(&gx, &gy);
    } else if (strcmp(what, "hint:swap") == 0) { /* (the Party tab's swap plate: Swap Partners, or Go Alone) */
        ok = portPartySwapAt(&gx, &gy);
    } else if (strncmp(what, "hint:look:", 10) == 0) { /* (the Party tab's looks row: a name N from 0, "label",
                                                          "next": its next page's arrow) */
        ok = portPartyLookAt(strcmp(what + 10, "label") == 0  ? -1
                             : strcmp(what + 10, "next") == 0 ? -2
                                                              : atoi(what + 10),
                             &gx, &gy);
    } else if (strncmp(what, "book:", 5) == 0) { /* (the Quests book's left or right page: a turn that way) */
        ok = portQuestBookPageAt(strcmp(what + 5, "left") == 0 ? 0 : 1, &gx, &gy);
#ifdef TTYD_BACKEND_AURORA
        if (!ok) { /* (or the Card players book: port/include/port/cards_journey.h) */
            ok = portCardsJournalPageAt(strcmp(what + 5, "left") == 0 ? 0 : 1, &gx, &gy);
        }
        if (!ok) { /* (or the Notes book's list: its right page opens the chosen row, as A) */
            ok = portJournalNotesPageAt(strcmp(what + 5, "left") == 0 ? 0 : 1, &gx, &gy);
        }
#endif
    } else if (strncmp(what, "bact:", 5) == 0) { /* (the battle command ring's entry: jump, hammer, bros, ...) */
        static const char* const kActs[] = {"jump", "hammer", "item", "", "special", "tactics", "partner", "bros"};
        for (i = 0; i < (int)(sizeof(kActs) / sizeof(kActs[0])); i++) {
            if (kActs[i][0] != '\0' && strcmp(what + 5, kActs[i]) == 0) {
                ok = portBattleMenuActPlace(i, &gx, &gy);
            }
        }
    } else if (strncmp(what, "brow:", 5) == 0) { /* (a battle move list's row by its move's key: catapult) */
        ok = portBattleMenuRowPlace(what + 5, &gx, &gy);
    } else if (strncmp(what, "btgt:", 5) == 0) { /* (the target pick's enemy under the hand) */
        ok = portBattleTargetPlace(&gx, &gy);
    } else if (strncmp(what, "lrow:", 5) == 0) {
        ok = portWinRowAt(atoi(what + 5), &gx, &gy);
    } else if (strncmp(what, "choice:", 7) == 0) { /* (a talk's choice: its row N from 0, last, or by its text) */
        const char* c = what + 7;
        const int byNumber = (c[0] >= '0' && c[0] <= '9') || strcmp(c, "last") == 0;
        ok = portMsgChoiceRowAt(strcmp(c, "last") == 0 ? -1 : byNumber ? atoi(c) : 0, byNumber ? NULL : c, &gx, &gy);
    } else if (strncmp(what, "srow:", 5) == 0) { /* (the game's open list: a shop's, an item's, a partner's) */
        ok = portMenuListRowAt(strcmp(what + 5, "last") == 0 ? -1 : atoi(what + 5), &gx, &gy);
    } else if (strncmp(what, "lvup:", 5) == 0) { /* (the level-up's block: 0 HP, 1 FP, 2 BP) */
        ok = portLvupBlockPlace(atoi(what + 5), &gx, &gy);
    } else if (strncmp(what, "lvbox:", 6) == 0) { /* (the level-up box's Yes or No: Director's Cut's confirm) */
        ok = portLvupConfirmRowAt(strcmp(what + 6, "no") == 0 ? 1 : 0, &gx, &gy);
    } else if (strncmp(what, "name:", 5) == 0) { /* (the name entry's letter, back, end; its question's yes, no) */
        ok = portNameEntPlace(what + 5, &gx, &gy);
    } else if (strncmp(what, "troom:", 6) == 0) { /* (fast travel's map: a room's tile, "troom:gor_02") */
        ok = portTravelRoomAt(what + 6, &gx, &gy);
    } else if (strncmp(what, "tway:", 5) == 0) { /* (and a row of the room's ways in: "tway:0") */
        ok = portTravelWayAt(atoi(what + 5), &gx, &gy);
#ifdef TTYD_BACKEND_AURORA
    } else if (strncmp(what, "nrow:", 5) == 0) { /* (the Progress book's Numbers entry by name: "nrow:Records") */
        ok = portProgressNumRowAt(what + 5, &gx, &gy);
    } else if (strncmp(what, "ptab:", 5) == 0) { /* (the Progress book's tab by its name: "ptab:Scrapbook") */
        ok = portProgressTabAt(what + 5, &gx, &gy);
    } else if (strncmp(what, "acell:", 6) == 0) { /* (the Album tab's icon K of the page, or "acell:key") */
        ok = portAlbumCellAt(strcmp(what + 6, "key") == 0 ? -1 : atoi(what + 6), &gx, &gy);
#endif
    } else if (strncmp(what, "key:", 4) == 0) {
        ok = portPauseTextKeyAt(name, &gx, &gy);
    } else if (strncmp(what, "partner:", 8) == 0) { /* (the field partner out with Mario: menu_tap_pc.c) */
        ok = portFieldPartnerScreen(&gx, &gy);
    } else if (strncmp(what, "kersti:", 7) == 0) { /* (Kersti beside Mario: ss_kersti_pc.c) */
        ok = portSsKerstiScreen(&gx, &gy);
    } else if (strncmp(what, "tab:", 4) == 0) {
        /* (wardrobe: the Mario tab, and the Wardrobe asked for as its page next opens: port/include/port/menu3.h) */
        const int wardrobe = strcmp(name, "wardrobe") == 0;
        const int id = strcmp(name, "settings") == 0 ? PORT_PAUSE_SETTINGS_TAB
                       : strcmp(name, "online") == 0 ? PORT_PAUSE_ONLINE_TAB
                       : strcmp(name, "modes") == 0  ? PORT_PAUSE_MODES_TAB
                       : wardrobe                    ? 0
                                                     : atoi(name);
        ok = portPauseTabAt(id, &gx, &gy);
        if (ok && wardrobe) {
            portMenu3TestWardrobe(NULL);
        }
    }
    if (ok) {
        portStartMenuFitOut(&gx, &gy); /* (the Start menu drawn smaller over its help box: where it shows) */
    }
    return ok && portFlowsGameToWindow(gx, gy, fx, fy);
}
#endif

/* the settings page (F1): 1 open, 0 closed, -1 none (headless) */
static int pageOpen(void) {
#ifdef TTYD_BACKEND_AURORA
    return portFlowsPageOpen();
#else
    return -1;
#endif
}

/* the touch layout editor: 1 open, 0 closed, -1 none in this build; open: asked open now */
static int editorOpen(int open) {
#ifdef TTYD_BACKEND_AURORA
    return portFlowsEditor(open);
#else
    (void)open;
    return -1;
#endif
}

#define RELEASE_GAP 6
#define ACTORS (1 + PORT_PARTY_SLOTS)

/* the press being held: let go when its frames are up */
static struct {
    int left;  /* frames until it is let go (0 none) */
    int kind;  /* 1 pad, 2 key, 3 touch control, 4 finger, 5 mouse (pad: its button) */
    int pad;
    char what[32];
    float x, y;
} sHeld;

/* "dev hold key|touch|padN NAME FRAMES": a press held while the script goes on (R held for the item wheel while the
   stick, a click or a finger picks on it; Sprint's stick pressed in on test pad N while the script's controller 1
   walks), let go when its frames are up; not cut short by the next step */
static struct {
    int left;
    int kind; /* 1 test pad (pad), 2 key, 3 touch control */
    int pad;
    char what[32];
} sBg;

/* "dev spin N DEG F [EVERY]": test pad N's stick turned round at full tilt (Tube Mode, the spin hammer: GitHub #129) */
static struct {
    int pad, left, every, clock;
    float deg, angle;
} sSpin;

/* an "until" step's condition (0 none) and its frames */
static char sUntil[64]; /* (setting KEY=V, map ready=NAME: room for a long key) */
static int sUntilLeft, sUntilMet;
static unsigned long long sUntilBy; /* an "until" on another game's news: the clock's end (ssNetMs), 0 frames only */

/* a page's row finder: its row on the page but out of view, below (1) or above (-1) (menu_tap.h); 0 none */
static int sRowAway;

void portFlowsRowAway(int dir) {
    sRowAway = dir;
}

/* ... and one found in view: the page's cursor on it (1) or not (0), or a button (2: one tap presses it); -1 not
   said */
static int sRowCursor = -1;

void portFlowsRowCursor(int on) {
    sRowCursor = on;
}

#ifdef TTYD_BACKEND_AURORA
/* "dev click|finger row:NAME" whose row is on its page but out of view: scrolled to as a player does (the wheel's
   notches for a click, the touch stick's tilts for a finger, the cursor and the view going with them), then
   pressed; the step ends when that press is over. The last press by name, too: a second click on a row the
   first click already chose (the cursor was on it, so the first was A and the page moved on) is let be. */
#define SEEK_TRIES 48 /* (the Settings tab's longest page, Multiplayer's 23 rows, twice over) */
#define SEEK_GAP 10   /* frames between notches: each a new move (portMenuApplyPad's 4) */
static struct {
    int on, left, tries, dir, finger, endIn, tilt;
    char args[160], what[112], target[96];
} sSeek;
static struct {
    char what[64];
    int clock;
    int acted; /* (the cursor was on its row: that tap or click was A) */
} sLastPress;
int portFlowsStep(const char* args);
static void say(const char* fmt, const char* a, const char* b);

/* A touch control pressed (NAME, down 1) or let go (0) by a step: "dev touch", "hold touch", "mash touch", a
   finger's scroll to a row. The controls are always there to put a finger on: nothing hides them */
static int devTouch(const char* name, int down) {
    return portFlowsTouch(name, 0.f, 0.f, down);
}

static void seekNotch(void) {
    if (strncmp(sSeek.target, "srow:", 5) == 0) {
        /* (the full settings page scrolls itself to the row asked for, settings_ui.cpp: a wheel notch or a tilt
           would go to the game's menu under it) */
    } else if (sSeek.finger) {
        devTouch(sSeek.dir > 0 ? "stick-down" : "stick-up", 1);
        sSeek.tilt = 4;
    } else {
        portMenuWheel(sSeek.dir > 0 ? -1 : 1); /* (up > 0: the stick up) */
    }
    sSeek.left = SEEK_GAP;
    sSeek.tries++;
}
#endif

/* the motion watch */
static int sWatch; /* its limit in frames (0 off) */
static struct {
    int motion; /* last seen (-1 none there) */
    int busy;   /* 0 at rest (standing, walking), 1 quick (a jump, a hop...), 2 slow (anything else) */
    int frames; /* frames counted in this busy spell */
    int stuck;  /* said so this spell */
} sActor[ACTORS];
static int sSettledFrames;
/* dev mark: the partner's place then, and whether it has hopped (a jump motion) since */
static float sMarkX, sMarkZ;
static int sPartnerHopped;
static unsigned sClock; /* game frames seen (portFlowsFrame): the motion lines' */

static void say(const char* fmt, const char* a, const char* b) {
    printf(fmt, a, b);
    fflush(stdout);
}

/* the motion class of Mario's motion m */
static int marioBusy(int m) {
    switch (m) {
    case MARIO_MOTION_STAY:
    case MARIO_MOTION_WALK:
    case MARIO_MOTION_DASH:
        return 0;
    case MARIO_MOTION_JUMP:
    case MARIO_MOTION_JUMP_NPC:
    case MARIO_MOTION_JUMP_SW:
    case MARIO_MOTION_JUMP_STAND:
    case MARIO_MOTION_JUMP_2:
    case MARIO_MOTION_JUMP_3:
    case MARIO_MOTION_JUMP_SMALL:
    case MARIO_MOTION_FALL:
    case MARIO_MOTION_FALL_2:
    case MARIO_MOTION_UPSTAIRS:
    case MARIO_MOTION_LAND:
    case MARIO_MOTION_HIP:
    case MARIO_MOTION_HIP_2:
    case MARIO_MOTION_HAMMER:
    case MARIO_MOTION_HAMMER_2:
    case MARIO_MOTION_DAMAGE:
    case MARIO_MOTION_DAMAGE_TOGE:
        return 1;
    default:
        return 2;
    }
}

/* (input_pc.c's watch step: the same classes, headless too) */
int portFlowsMarioBusy(int motion) {
    return marioBusy(motion);
}

/* a party member's: its walk mode's motions (party_move.c) 0 stand, 1 walk, 2 jump, 3 fall, 6 upstairs,
   7 damage; in the air (jumping, falling) is a quick motion whatever its number; in use (its field move) slow */
static int partyBusy(const PartyEntry* p) {
    if (p->flags & PARTY_FLAG_IS_BEING_USED) {
        return 2;
    }
    if ((p->flags & (PARTY_FLAG_IS_JUMPING | PARTY_FLAG_IS_FALLING)) || p->motionId == 2 || p->motionId == 3 ||
        p->motionId == 6 || p->motionId == 7) {
        return 1;
    }
    return p->motionId <= 1 ? 0 : 2;
}

static void actorName(int i, char* out, size_t size) {
    const PartyEntry* p = i > 0 ? partyGetPtr(i - 1) : NULL;
    if (i == 0) {
        snprintf(out, size, "mario");
    } else if (p != NULL) {
        snprintf(out, size, "party slot %d (member %d%s)", i - 1, (int)p->currentMemberId,
                 i - 1 == marioGetPartyId() ? ", the partner" : "");
    } else {
        snprintf(out, size, "party slot %d", i - 1);
    }
}

/* the field with its player in control, no menu up: where a motion should come back to rest */
static int watchCounts(void) {
    const WindowWork* w = winGetPtr();
    return gp != NULL && seqGetSeq() == SEQ_GAME && !gp->inBattle && (w == NULL || w->menuState == 0) &&
           marioChkKey();
}

static int allSettled(void) {
    int i;
    for (i = 0; i < ACTORS; i++) {
        if (sActor[i].motion >= 0 && sActor[i].busy != 0) {
            return 0;
        }
    }
    return 1;
}

static void watchFrame(void) {
    const int counts = watchCounts();
    int i;
    if (gp == NULL || seqGetSeq() != SEQ_GAME || gp->inBattle) {
        for (i = 0; i < ACTORS; i++) {
            sActor[i].motion = -1; /* (a battle, a map change: each starts again) */
        }
        sSettledFrames = 0;
        return;
    }
    for (i = 0; i < ACTORS; i++) {
        const MarioWork* m = i == 0 ? marioGetPtr() : NULL;
        const PartyEntry* p = i > 0 ? partyGetPtr(i - 1) : NULL;
        int motion, busy;
        char who[48];
        float x, y, z;
        if (i == 0 && m != NULL) {
            motion = (int)m->currMotionId;
            busy = marioBusy(motion);
            x = m->position.x, y = m->position.y, z = m->position.z;
        } else if (p != NULL && (p->flags & PARTY_FLAG_IS_ACTIVE)) {
            motion = (int)p->motionId;
            busy = partyBusy(p);
            x = p->position.x, y = p->position.y, z = p->position.z;
            if (i - 1 == marioGetPartyId() && motion == 2) {
                sPartnerHopped = 1; /* (dev expect partner hopped) */
            }
        } else {
            sActor[i].motion = -1;
            continue;
        }
        actorName(i, who, sizeof(who));
        if (sActor[i].motion < 0) {
            sActor[i].motion = motion;
            sActor[i].busy = busy;
            sActor[i].frames = 0;
            sActor[i].stuck = 0;
            continue;
        }
        if (motion != sActor[i].motion || busy != sActor[i].busy) {
            if (busy == 0 && sActor[i].busy != 0) {
                printf("[motion] frame %u: %s: back to %d after %d frames (from %d)\n", sClock, who, motion,
                       sActor[i].frames, sActor[i].motion);
                sActor[i].frames = 0;
                sActor[i].stuck = 0;
            } else if (busy != 0) {
                printf("[motion] frame %u: %s: %d (%s)\n", sClock, who, motion, busy == 1 ? "quick" : "slow");
                if (sActor[i].busy == 0) {
                    sActor[i].frames = 0;
                    sActor[i].stuck = 0;
                }
            }
            fflush(stdout);
            sActor[i].motion = motion;
            sActor[i].busy = busy;
        }
        if (busy != 0 && counts) {
            const int limit = busy == 1 ? sWatch : sWatch * 6;
            if (++sActor[i].frames > limit && !sActor[i].stuck) {
                sActor[i].stuck = 1;
                printf("[flows] STUCK: %s in motion %d for %d frames at (%.1f, %.1f, %.1f)\n", who, motion,
                       sActor[i].frames, x, y, z);
                fflush(stdout);
            }
        }
    }
    sSettledFrames = allSettled() ? sSettledFrames + 1 : 0;
}

static const char* seqName(void) {
    const int s = seqGetSeq();
    return s == SEQ_GAME ? (gp != NULL && gp->inBattle ? "battle" : "field") : s == SEQ_BATTLE ? "battle" : "other";
}

int portMsgWaiting(int* sel, int* numSel, const char** tag); /* msgdrv.c */
int portMsgWindowUp(void);                                    /* msgdrv.c ("until message idle") */
int portLvupStage(void);                                    /* battle_seq_end.c ("until lvup") */
int portNameEntPlace(const char* what, float* gx, float* gy); /* nameent.c ("until naming") */

/* a talk's choice up, taking keys */
static int choiceOpen(void) {
    int sel = 0, num = 0;
    const char* tag = NULL;
    return portMsgWaiting(&sel, &num, &tag) == 2;
}

/* a message window up and all of its page typed: waiting for A, or its choice taking keys (a still of a speech
   balloon mid-typing read "Bil", r62_gc2 gc2_look_de_43 10b_card) */
static int msgTyped(void) {
    int sel = 0, num = 0;
    const char* tag = NULL;
    const int w = portMsgWaiting(&sel, &num, &tag);
    return w == 1 || w == 2;
}

/* dev units: what is on the stage, logged "[flows] unit ..." / "[flows] npc ...": the battle's units (id, kind,
   name, side, position, each part's model) and the NPCs of the list in use (a figure in a still nobody could name:
   review's pink shape by Pit floor 11's Pokeys, r62_adfix_d3) */
static void dumpUnits(void) {
    NpcWork* nw = npcGetWorkPtr();
    int i;
    if (gp != NULL && gp->inBattle && _battleWorkPointer != NULL) {
        for (i = 0; i < BATTLE_UNIT_MAX; i++) {
            const BattleUnit* u = _battleWorkPointer->units[i];
            const BattleUnitPart* part;
            if (u == NULL) {
                continue;
            }
            printf("[flows] unit %d: id %d kind %d (%s) side %d at %.0f %.0f %.0f\n", i, (int)u->unitId,
                   (int)u->currentKind, u->kindParams != NULL && u->kindParams->name != NULL ? u->kindParams->name : "?",
                   (int)u->alliance, u->position.x, u->position.y, u->position.z);
            for (part = u->parts; part != NULL; part = part->nextPart) {
                const BattleUnitKindPart* kp = part->kindPartParams;
                printf("[flows]   part %s, model %s at %.0f %.0f %.0f\n",
                       kp != NULL && kp->partName != NULL ? kp->partName : "?",
                       kp != NULL && kp->modelName != NULL ? kp->modelName : "?", part->position.x, part->position.y,
                       part->position.z);
            }
        }
    }
    for (i = 0; nw != NULL && nw->entries != NULL && i < nw->total; i++) {
        const NpcEntry* n = &nw->entries[i];
        if (!(n->flags & NPC_FLAG_USED)) {
            continue;
        }
        printf("[flows] npc %d: %s (%s)%s at %.0f %.0f %.0f\n", i, n->description, n->currentAnim,
               (n->flags & NPC_FLAG_HIDDEN) ? " hidden" : "", n->position.x, n->position.y, n->position.z);
    }
#ifdef TARGET_PC
    /* (in a battle: the field's NPCs too, kept under the stage; then every model in use by its file, so a figure
       no unit or NPC names is still named: review's pink shape behind Pit floor 11's Pokeys on the continued
       run, r64_adfix19, in no list above) */
    if (gp != NULL && gp->inBattle) {
        NpcWork* fw = portNpcFieldWork();
        for (i = 0; fw != NULL && fw->entries != NULL && i < fw->total; i++) {
            const NpcEntry* n = &fw->entries[i];
            if (!(n->flags & NPC_FLAG_USED)) {
                continue;
            }
            printf("[flows] field npc %d: %s (%s)%s at %.0f %.0f %.0f\n", i, n->description, n->currentAnim,
                   (n->flags & NPC_FLAG_HIDDEN) ? " hidden" : "", n->position.x, n->position.y, n->position.z);
        }
    }
#endif
    {
        AnimationWork* aw = animGetPtr();
        for (i = 0; aw != NULL && aw->poses != NULL && i < aw->totalPoses; i++) {
            const AnimationPose* p = &aw->poses[i];
            const AnimationPoseFile* f;
            if (!(p->flags & ANIM_POSE_FLAG_USED)) {
                continue;
            }
            f = p->fileId >= 0 && p->fileId < aw->totalFiles ? &aw->files[p->fileId] : NULL;
            printf("[flows] pose %d: %s, anim %d, type %d%s\n", i,
                   f != NULL && f->handle != NULL ? f->handle->filename : "?", (int)p->animId, (int)p->type,
                   (p->typeFlags & ANIM_POSE_TYPE_PAPER) ? ", paper" : "");
        }
    }
    fflush(stdout);
}

static int menuOpen(void) {
    const WindowWork* w = winGetPtr();
#ifdef TTYD_BACKEND_AURORA
    if (seqGetSeq() == SEQ_TITLE && portTitleMenuShown()) {
        return 1; /* (the title menu's buttons or its pages: the title row's "until menu" after Press Start) */
    }
#endif
    return seqGetSeq() == SEQ_GAME && w != NULL && w->menuState > 0 && w->menuState < 100;
}

static int padPort(int n) {
#ifdef TTYD_BACKEND_AURORA
    return portFlowsPadPort(n);
#else
    (void)n;
    return -1;
#endif
}

static int touchShown(void) {
#ifdef TTYD_BACKEND_AURORA
    return portFlowsTouchShown();
#else
    return -1;
#endif
}

/* the field's talk (or sign) event still running: the user function it waits in, by name for the window ones */
static const char* talkWaits(void) {
    static char buf[48];
    static const struct {
        UserFunction fn;
        const char* name;
    } kNames[] = {{evt_msg_print, "evt_msg_print"},       {evt_msg_select, "evt_msg_select"},
                  {evt_msg_continue, "evt_msg_continue"}, {evt_win_other_select, "evt_win_other_select"},
                  {evt_win_coin_off, "evt_win_coin_off"}, {evt_win_coin_wait, "evt_win_coin_wait"}};
    const EventEntry* e = evtGetPtrID(gp->fbatData->evtId);
    size_t i;
    if (e == NULL) {
        return "running";
    }
    for (i = 0; i < sizeof(kNames) / sizeof(kNames[0]); i++) {
        if (e->userfunc == kNames[i].fn) {
            snprintf(buf, sizeof(buf), "running, in %s", kNames[i].name);
            return buf;
        }
    }
    snprintf(buf, sizeof(buf), "running, in %p", (void*)e->userfunc);
    return buf;
}

static void stateLine(char* out, size_t size) {
    const WindowWork* w = winGetPtr();
    int n, len;
    const PartyEntry* partner = partyGetPtr(marioGetPartyId());
    len = snprintf(out, size, "players %d, partner %d, keyboard port %d,", portCoopPlayers(),
                   partner != NULL ? (int)partner->currentMemberId : 0, portInputHomePort() + 1);
    for (n = 1; n <= 4 && len > 0 && (size_t)len < size; n++) {
        const int p = padPort(n);
        if (p >= 0) {
            len += snprintf(out + len, size - (size_t)len, " pad %d port %d,", n, p + 1);
        }
    }
    if (len > 0 && (size_t)len < size) {
        const int t = touchShown();
        const MarioWork* m = marioGetPtr();
        snprintf(out + len, size - (size_t)len,
                 " touch %s, menu %d, %s (seq %d), settled %d, Mario at %.0f %.0f %.0f, keys off %d, ctrl off %d, "
                 "field mode %d.%d (event %d %s), Mario's motion %d",
                 t < 0 ? "none" : t ? "shown" : "hidden", w != NULL ? (int)w->menuState : -1, seqName(), seqGetSeq(),
                 allSettled(), m != NULL ? m->position.x : 0.f, m != NULL ? m->position.y : 0.f,
                 m != NULL ? m->position.z : 0.f, m != NULL ? (int)m->keyOffCount : -1, marioCtrlOffChk(),
                 gp != NULL && gp->fbatData != NULL ? (int)gp->fbatData->mode : -1,
                 gp != NULL && gp->fbatData != NULL ? (int)gp->fbatData->subState : -1,
                 gp != NULL && gp->fbatData != NULL ? (int)gp->fbatData->evtId : -1,
                 gp != NULL && gp->fbatData != NULL && evtCheckID(gp->fbatData->evtId) ? talkWaits() : "over",
                 m != NULL ? (int)m->currMotionId : -1); /* (mario.h's MARIO_MOTION_*: 19 the spin hammer, 22 the tube) */
    }
}

/* --- the waits for an event that stand in for fixed frame counts (0.6.0 test sweep): a row's still taken as
 * soon as what it pictures is there, however long that took on a loaded machine (a fixed wait came too soon or
 * caught the next change) --- */
static unsigned sCondStart;   /* sClock when the until (or expect) now asking began ("drawn") */
static int sStillFrames;      /* frames Mario has stood on a floor at rest, unmoved ("still") */
static float sStillX, sStillY, sStillZ;
static int sLangSeen = -1;    /* the menu language last frame ("language applied") */
static unsigned sLangSince;   /* sClock when it last changed */

/* each frame (portFlowsFrame): Mario's stillness, the menu language's age */
static void eventFrame(void) {
    const MarioWork* m = gp != NULL && seqGetSeq() == SEQ_GAME && !gp->inBattle ? marioGetPtr() : NULL;
    const int lang = portTrLanguage();
    if (m != NULL && m->airTimer == 0 && m->hitobjStandOn != NULL && marioBusy((int)m->currMotionId) == 0 &&
        (m->position.x - sStillX) * (m->position.x - sStillX) + (m->position.y - sStillY) * (m->position.y - sStillY) +
                (m->position.z - sStillZ) * (m->position.z - sStillZ) < 0.01f) {
        sStillFrames++;
    } else {
        sStillFrames = 0;
    }
    if (m != NULL) {
        sStillX = m->position.x, sStillY = m->position.y, sStillZ = m->position.z;
    }
    if (lang != sLangSeen) {
        sLangSeen = lang;
        sLangSince = sClock;
    }
}

/* the event conditions (holds, below): 1 holds, 0 not yet, -1 not one of these */
static int holdsEvent(const char* cond) {
    char key[48], word[16] = "";
    int v = 0;
    if (strcmp(cond, "still") == 0 || strcmp(cond, "grounded") == 0) {
        return sStillFrames >= 4; /* (a warp's fall, a landing, a walk's last step over) */
    }
    if (strcmp(cond, "hammer over") == 0) {
        /* (53's spin rounds: the next round's charge only from standing. A fixed 45 or 90 frames after B let go
           began it while the spin (48-72 frames turning, then its finish) still ran, and it turned nothing: the
           host spun every second round online, rel1210h, and 20 Boos clung between. Holds in a battle or a room
           change too, so a fight the spins bring on or a carry out never fails it) */
        const MarioWork* m = gp != NULL && seqGetSeq() == SEQ_GAME && !gp->inBattle ? marioGetPtr() : NULL;
        return m == NULL || (m->currMotionId != MARIO_MOTION_HAMMER && m->currMotionId != MARIO_MOTION_HAMMER_2);
    }
    if (sscanf(cond, "hub walkers=%d", &v) == 1) {
        /* (the hub joined holds N walkers, this player too: two games of a hub row wait for each other, as
           their frames run at different speeds; grad_hub_in_touch's guest had left before the host came) */
        return portHubWalkers() == v;
    }
    if (strcmp(cond, "map ready") == 0 || strncmp(cond, "map ready=", 10) == 0) {
        char why[64];
        const MarioWork* m = marioGetPtr();
        return gp != NULL && seqGetSeq() == SEQ_GAME && !seqCheckSeq() && !gp->inBattle && m != NULL &&
               m->animName != NULL && portScreenLive(why, sizeof(why)) == 1 &&
               (cond[9] != '=' || strcmp(gp->currentMapName, cond + 10) == 0);
    }
    if (strcmp(cond, "battle start") == 0) {
        return seqGetSeq() == SEQ_BATTLE || (gp != NULL && seqGetSeq() == SEQ_GAME && gp->inBattle);
    }
    if (strcmp(cond, "battle menu") == 0 || sscanf(cond, "battle menu %15s", word) == 1) {
        const int kind = portBattleCommandMenuUp(); /* (0 Mario's, 1 the partner's, -1 none) */
        return kind >= 0 && (word[0] == '\0' || (strcmp(word, "mario") == 0) == (kind == 0));
    }
    if (strncmp(cond, "battle cursor=", 14) == 0) {
        /* the command ring at rest (not turning) with its cursor on that entry: a press then is never lost, as one
           during the ring's turn was (vfx_bowser_quake ended in the Jump list, gw12_e) */
        static const struct {
            const char* name;
            int type;
        } kActs[] = {{"jump", 0}, {"hammer", 1}, {"item", 2}, {"special", 4}, {"tactics", 5}, {"partner", 6}, {"bros", 7}};
        const int now = portBattleCommandCursor();
        size_t i;
        for (i = 0; i < sizeof(kActs) / sizeof(kActs[0]); i++) {
            if (strcmp(cond + 14, kActs[i].name) == 0) {
                return now == kActs[i].type;
            }
        }
        return 0;
    }
    if (strncmp(cond, "battle pick=", 12) == 0) {
        /* a move list's cursor at rest on the move KEY (a duo move's or Bros. Attack's key, or a name tag) */
        const char* tag = portBattleCommandPick();
        const size_t n = strlen(tag != NULL ? tag : ""), k = strlen(cond + 12);
        return tag != NULL && (strcmp(tag, cond + 12) == 0 ||
                               (n > k + 6 && strcmp(tag + n - k, cond + 12) == 0 && strncmp(tag + n - k - 6, "_name_", 6) == 0));
    }
    if (strcmp(cond, "battle over") == 0) {
        return gp != NULL && seqGetSeq() == SEQ_GAME && !gp->inBattle && !seqCheckSeq();
    }
    if (strcmp(cond, "message idle") == 0) {
        return !portMsgWindowUp(); /* (no message or choice window up, opening or closing either) */
    }
    if (strcmp(cond, "message waiting") == 0) {
        int sel = 0, num = 0;
        const char* tag = NULL;
        return portMsgWaiting(&sel, &num, &tag) == 1; /* (printed, waiting for A) */
    }
    if (strcmp(cond, "movie over") == 0) {
        return !portRemakeMoviePlaying(); /* (a remake movie done: an A while it plays skips it) */
    }
    if (strcmp(cond, "language applied") == 0) {
        /* the menu language the setting asks for (0 Auto: whichever), two frames drawn in it: a still of a page
           in each language once its own text is there, not the frame the setting changed on */
        const int* want = portSettingsFind("menu_language");
        return (want == NULL || *want == 0 || portTrLanguage() == *want - 1) && sClock - sLangSince >= 2;
    }
    if (sscanf(cond, "setting %47[^=]=%d", key, &v) == 2) {
        const int* at = portSettingsFind(key); /* (a ui_click's apply taken, nothing else put back) */
        return at != NULL && *at == v;
    }
    if (strcmp(cond, "remake scripts") == 0) {
        /* the remake's scripts read on their own thread (the title's characters, the credits): a fast run is over
           before the first boot's read is, so a row that logs from them waits for this (no remake files: also
           over, and the row fails on its own log lines) */
#ifdef TTYD_BACKEND_AURORA
        return portRemakeScriptReady() != 0 && sClock - sCondStart >= 1;
#else
        return 1; /* (no remake scripts headless) */
#endif
    }
    if (strcmp(cond, "drawn") == 0) {
        return sClock - sCondStart >= 1; /* (the frame the step began on drawn: its result on the screen) */
    }
    if (strncmp(cond, "pm64 drawn ", 11) == 0) {
        /* a PM64 enemy's thrown thing, what it holds up, or the enemy named (port/include/port/pm64_enemy.h) */
#ifdef TTYD_BACKEND_AURORA
        return portPm64EnemyDrawnLately(cond + 11);
#else
        return 0; /* (no PM64 enemy drawing headless) */
#endif
    }
    return -1;
}

/* COND true now (expect, until) */
static int holds(const char* cond) {
    int n = 0, p = 0;
    char word[16] = "";
    {
        const int e = holdsEvent(cond);
        if (e >= 0) {
            return e;
        }
    }
    if (sscanf(cond, "pad %d port %15s", &n, word) == 2) {
        return strcmp(word, "none") == 0 ? padPort(n) < 0 : padPort(n) == atoi(word) - 1;
    }
    if (sscanf(cond, "lan rooms %d", &n) == 1) {
        /* (rooms heard on this network: two games not yet linked count their frames apart, so a fixed wait for
           the host's room came too soon on a slower host) */
        return portLanFindCount() >= n;
    }
    if (strncmp(cond, "lan rooms none", 14) == 0) {
        /* (every room heard gone again, ROOM_KEPT_MS after its host stopped saying it: a fixed wait for that
           ran out first on a faster guest, its host still showing the room, cov_lan_find_gone_keys) */
        return portLanFindCount() == 0;
    }
    if (sscanf(cond, "keyboard port %d", &p) == 1) {
        return portInputHomePort() == p - 1;
    }
    if (sscanf(cond, "players %d", &n) == 1 || sscanf(cond, "players=%d", &n) == 1) {
        return portCoopPlayers() == n;
    }
    if (sscanf(cond, "touch %15s", word) == 1) {
        return touchShown() == (strcmp(word, "shown") == 0 ? 1 : 0);
    }
#ifdef TTYD_BACKEND_AURORA
    if (strncmp(cond, "cards turn=", 11) == 0 || strncmp(cond, "cards playable=", 15) == 0 ||
        strncmp(cond, "cards curtain=", 14) == 0 || strcmp(cond, "cards over") == 0) {
        /* the Tattle cards duel on the stage: side S's turn taking its keys (cards turn=S), that with its cursor on
           a card it can play or none it can (cards playable=S: "dev ifnot cards playable=1 then pad 2 right 4",
           or the script's "press_until_holds right cards playable=0 300", walks the hand to one whatever the
           deal), that with its cursor on Curtain (cards curtain=S), the duel decided (cards over; it holds for
           the others as well) */
        const char* eq = strchr(cond, '=');
        return portCardsStageTest(eq != NULL ? atoi(eq + 1) : -1,
                                  eq == NULL ? 2 : cond[6] == 'p' ? 1 : cond[6] == 'c' ? 3 : 0);
    }
    if (strncmp(cond, "row=", 4) == 0 || strncmp(cond, "orow=", 5) == 0 || strncmp(cond, "wrow=", 5) == 0) {
        /* row=NAME (orow=, wrow=): the page's cursor on that row now, as its finder says (targetAt: a Settings row
           or a form's, the Multiplayer page's, the Wardrobe's; '_' or a space between words). By keys a row whose
           place moves with the page's contents is reached with "dev ifnot row=NAME then key down" in a loop of
           "until": a count of downs would guess (writer B: the Link form's rows move with what is linked) */
        char target[100];
        float fx, fy;
        const char* eq = strchr(cond, '=');
        const int awayWas = sRowAway;
        snprintf(target, sizeof(target), "%.*s:%s", (int)(eq - cond), cond, eq + 1);
        sRowCursor = -1;
        n = targetAt(target, &fx, &fy) && sRowCursor == 1;
        sRowAway = awayWas;
        return n;
    }
#endif
    if (strncmp(cond, "hostrow=", 8) == 0) {
        /* (a world host's offers with the cursor on the row named, '_' for a space: world_entrances_aurora.c) */
#ifdef TTYD_BACKEND_AURORA
        extern int portWorldHostRowIs(const char* want);
        char name[96];
        int i;
        snprintf(name, sizeof(name), "%s", cond + 8);
        for (i = 0; name[i] != 0; i++) {
            name[i] = name[i] == '_' ? ' ' : name[i];
        }
        return portWorldHostRowIs(name);
#else
        return 0;
#endif
    }
    if (strcmp(cond, "menu open") == 0 || strcmp(cond, "menu") == 0) {
        return menuOpen();
    }
    if (strcmp(cond, "menu closed") == 0 || strcmp(cond, "nomenu") == 0) {
        return !menuOpen();
    }
    if (strcmp(cond, "card open") == 0 || strcmp(cond, "card") == 0 || strcmp(cond, "card closed") == 0) {
        /* (a player's own card, player_menu_pc.c: a co-op guest's Start, which isn't the Start menu, "menu") */
        return (portPlayerMenuAny() != 0) == (strcmp(cond, "card closed") != 0);
    }
    if (strcmp(cond, "remake art") == 0) {
        /* (the remake's 2D sets made by themselves and registered, or nothing to make: remake_art_auto.cpp) */
#ifdef TTYD_BACKEND_AURORA
        return portRemakeArtSettled();
#else
        return 1;
#endif
    }
    if (strcmp(cond, "mods idle") == 0) {
        /* (the Mods page's installs: none running or waiting; a disc patch takes a while) */
#ifdef TTYD_BACKEND_AURORA
        return portModInstallIdle();
#else
        return 1;
#endif
    }
    if (strcmp(cond, "luadev error") == 0 || strcmp(cond, "luadev reloaded") == 0) {
        /* (Lua dev mode: a mod stopped by an error now; one brought back by a reload in the last 2 seconds) */
#ifdef TTYD_BACKEND_AURORA
        unsigned ago = 0;
        return cond[7] == 'e' ? portLuaDevErrors(NULL, 0) > 0 : portLuaDevReloaded(&ago) != NULL && ago <= 120u;
#else
        return 0;
#endif
    }
    if (strcmp(cond, "choice open") == 0 || strcmp(cond, "choice") == 0) {
        return choiceOpen();
    }
    if (strcmp(cond, "results open") == 0 || strcmp(cond, "results") == 0) { /* (results v2's screen, all drawn) */
#ifdef TTYD_BACKEND_AURORA
        return portResultsUp() == 2;
#else
        return 0;
#endif
    }
    if (strncmp(cond, "orow at ", 8) == 0) {
        /* (the Multiplayer page's cursor on the row named, '_' for a space: pause_online_aurora.c) */
#ifdef TTYD_BACKEND_AURORA
        extern int portOnlineCursorOn(const char* want);
        char name[96];
        int i;
        snprintf(name, sizeof(name), "%s", cond + 8);
        for (i = 0; name[i] != 0; i++) {
            name[i] = name[i] == '_' ? ' ' : name[i];
        }
        return portOnlineCursorOn(name);
#else
        return 0;
#endif
    }
    if (strcmp(cond, "results closed") == 0) {
#ifdef TTYD_BACKEND_AURORA
        return portResultsUp() == 0;
#else
        return 1; /* (no results screen without Aurora) */
#endif
    }
    if (strcmp(cond, "choice closed") == 0) {
        return !choiceOpen();
    }
    if (strcmp(cond, "message none") == 0) {
        /* no message or choice window of the game up at all (a talk's or the file select's text gone by); the same
           as testwait's "message idle" above ("message waiting": a page printed out, waiting for A) */
        return !portMsgWindowUp();
    }
    if (strcmp(cond, "message up") == 0) {
        /* a message window of the game up (opening, typing, waiting or turning its pages itself: a scene's timed
           lines, as the opening's Peach scene's, which never wait for A) */
        return portMsgWindowUp();
    }
    if (strcmp(cond, "list") == 0 || strcmp(cond, "list open") == 0) {
        /* the game's own list window up, taking keys (a shop's wares, an item list: winMgrSelect) */
        float gx, gy;
        return portMenuListRowAt(0, &gx, &gy) || portMenuListRowAt(-1, &gx, &gy);
    }
    if (strcmp(cond, "message typed") == 0) {
        return msgTyped();
    }
    if (strcmp(cond, "message typing") == 0) { /* (a page still typing: the next page begun) */
        int sel = 0, num = 0;
        const char* tag = NULL;
        return portMsgWaiting(&sel, &num, &tag) == 3;
    }
    if (strcmp(cond, "page open") == 0 || strcmp(cond, "page closed") == 0) {
        return pageOpen() == (cond[5] == 'o' ? 1 : 0);
    }
    if (strcmp(cond, "editor open") == 0 || strcmp(cond, "editor closed") == 0) {
        return editorOpen(0) == (cond[7] == 'o' ? 1 : 0);
    }
    if (strncmp(cond, "row=", 4) == 0) {
        /* row=NAME: the Settings tab's page with its cursor on the row NAME ('_' for a space): a walk to a row by
           its name ("dev ifnot row=What's_remixed then pad 1 down 4"), not by a count a new row throws off */
#ifdef TTYD_BACKEND_AURORA
        char name[64];
        size_t k;
        snprintf(name, sizeof(name), "%s", cond + 4);
        for (k = 0; name[k] != '\0'; k++) {
            name[k] = name[k] == '_' ? ' ' : name[k];
        }
        return portPauseCursorRowIs(name);
#else
        return 0;
#endif
    }
    if (strncmp(cond, "tab=", 4) == 0 || strncmp(cond, "page=", 5) == 0) {
        /* tab=ID: the Start menu's tabs have the cursor on tab ID; page=ID: tab ID's page is open (ID: settings,
           modes, online, wardrobe, or the number). By name, not by a count of presses: the tabs before Settings
           come with the story (a file at 405 has eight, an early one fewer). The Wardrobe has no tab from 0.6.0
           (a page over the Mario tab, port/include/port/menu3.h): tab=wardrobe is the cursor on the Mario tab,
           the Wardrobe asked for the next time that tab's page runs (the A after it); page=wardrobe is the
           Wardrobe up */
#ifdef TTYD_BACKEND_AURORA
        const int tab = cond[1] == 'a' && cond[2] == 'b';
        const char* id = cond + (tab ? 4 : 5);
        const int wardrobe = strcmp(id, "wardrobe") == 0;
        const int want = strcmp(id, "settings") == 0 ? PORT_PAUSE_SETTINGS_TAB
                         : strcmp(id, "online") == 0 ? PORT_PAUSE_ONLINE_TAB
                         : strcmp(id, "modes") == 0  ? PORT_PAUSE_MODES_TAB
                         : wardrobe                  ? 0
                                                     : atoi(id);
        int cursor = -1, open = -1;
        if (!portPauseTabState(&cursor, &open)) {
            return 0;
        }
        if (wardrobe && !tab) {
            return portMenu3WardrobeUp();
        }
        if (wardrobe && cursor == want) {
            portMenu3TestWardrobe(NULL);
        }
        return (tab ? cursor : open) == want;
#else
        return 0;
#endif
    }
    if (strcmp(cond, "pick open") == 0 || strcmp(cond, "pick") == 0 || strcmp(cond, "pick closed") == 0) {
        /* a mode's own window waiting for a pick (the roguelike's pick of three, shop or event; a level's results
           card) */
#ifdef TTYD_BACKEND_AURORA
        return (portRogueWindowUp() || portLevelCardUp()) == (strcmp(cond, "pick closed") != 0 ? 1 : 0);
#else
        return strcmp(cond, "pick closed") == 0;
#endif
    }
    if (strcmp(cond, "pick changed") == 0) {
        /* the window last aimed at by pick:N is gone: none up now, or another (a pick taken opens the tour map the
           same frame, where "pick closed" never holds) */
#ifdef TTYD_BACKEND_AURORA
        const int now = portRogueWindowKind();
        return sPickWas == 0 ? now == 0 : now != sPickWas;
#else
        return 1;
#endif
    }
    if (strcmp(cond, "level started") == 0) {
        /* a level played, Mario at its start and its timer running (levels.h's status): its goal not met yet */
#ifdef TTYD_BACKEND_AURORA
        PortLevelStatus st;
        portLevelStatusGet(&st);
        return st.playing && st.started && st.result == PORT_LEVEL_RUNNING;
#else
        return 0;
#endif
    }
    if (strcmp(cond, "settled") == 0) {
        return sSettledFrames >= 2;
    }
    if (strcmp(cond, "lvend") == 0 || strcmp(cond, "lvup") == 0 || strcmp(cond, "lvbox") == 0) {
        /* (the level-up: its curtain or after; its blocks taking the pick; the Director's Cut box) */
        const int stage = portLvupStage();
        return cond[2] == 'e' ? stage != 0 : cond[2] == 'u' ? stage == 2 : stage == 3;
    }
    if (strcmp(cond, "naming") == 0 || strcmp(cond, "asking") == 0) { /* (the name entry; its End question) */
        float x, y;
        return portNameEntPlace(cond[0] == 'n' ? "end" : "yes", &x, &y);
    }
    if (strcmp(cond, "control") == 0) {
        return watchCounts(); /* (a talk over: Mario free to walk, no window or menu up) */
    }
    if (sscanf(cond, "seq %15s", word) == 1) {
        return strcmp(seqName(), word) == 0;
    }
    if (strcmp(cond, "field") == 0 || strcmp(cond, "battle") == 0) {
        return strcmp(seqName(), cond) == 0;
    }
    if (strcmp(cond, "partner hopped") == 0) {
        return sPartnerHopped;
    }
    if (strcmp(cond, "partner moved") == 0) {
        const PartyEntry* p = partyGetPtr(marioGetPartyId());
        return p != NULL && (p->position.x - sMarkX) * (p->position.x - sMarkX) +
                                    (p->position.z - sMarkZ) * (p->position.z - sMarkZ) > 20.f * 20.f;
    }
    if (sscanf(cond, "partner %d", &n) == 1) {
        const PartyEntry* p = partyGetPtr(marioGetPartyId());
        return p != NULL && p->currentMemberId == n;
    }
    if (strcmp(cond, "floor hazard") == 0 || strcmp(cond, "floor safe") == 0) {
        /* the floor under Mario spiked or burning now (a timed trap's cycle differs by disc: tik_21's) */
        MarioWork* m = marioGetPtr();
        const int hazard = m != NULL && m->hitobjStandOn != NULL &&
                           (hitGetAttr(m->hitobjStandOn) & (HIT_ATTR_SPIKES | HIT_ATTR_DAMAGE_LIQUID)) != 0;
        return m != NULL && m->hitobjStandOn != NULL && hazard == (cond[6] == 'h');
    }
    {
        /* "gw N=V" / "gw N!=V": the scripts' global word GW(N) (a room's random pick: aji_02's lit route in GW(10)) */
        int v;
        char op[3] = "";
        if (sscanf(cond, "gw %d%2[!=]%d", &n, op, &v) == 3 && n >= 0 && n < EVT_GW_COUNT &&
            (strcmp(op, "=") == 0 || strcmp(op, "!=") == 0)) {
            const int eq = (int)evtGetWork()->gwData[n] == v;
            return op[0] == '!' ? !eq : eq;
        }
    }
    {
        /* "mario y>V" / "mario y<V": Mario's height in the field (a climb that a fight on the way undid: 27's side
           pipe in win_02, its top at y 300, taken again only when he is still below); "mario x>V" / "mario x<V":
           how far across (59e's swim begun again when Bowser was sent back to the start; 84a's slit strip) */
        int v;
        char axis[2] = "", op[2] = "";
        if (sscanf(cond, "mario %1[xy]%1[<>]%d", axis, op, &v) == 3) {
            const MarioWork* m = gp != NULL && seqGetSeq() == SEQ_GAME && !gp->inBattle ? marioGetPtr() : NULL;
            const float c = m == NULL ? 0.0f : axis[0] == 'x' ? m->position.x : m->position.y;
            return m != NULL && (op[0] == '>' ? c > (float)v : c < (float)v);
        }
    }
    {
        /* "hit NAME y<V" (x, y, z; < or >): a hit object's centre, a moving platform's (84a's: Mario held on a
           clockwork that carries him off until h_5 has come down, however long that takes) */
        int v;
        char hit[32] = "", axis[2] = "", op[2] = "";
        if (sscanf(cond, "hit %31s %1[xyz]%1[<>]%d", hit, axis, op, &v) == 4) {
            Vec pos = {0.0f, 0.0f, 0.0f};
            float c;
            if (gp == NULL || seqGetSeq() != SEQ_GAME || hitNameToPtr(hit) == NULL) {
                return 0;
            }
            hitObjGetPos(hit, &pos);
            c = axis[0] == 'x' ? pos.x : axis[0] == 'y' ? pos.y : pos.z;
            return op[0] == '>' ? c > (float)v : c < (float)v;
        }
    }
    if (sscanf(cond, "gswf %d", &n) == 1 && n >= 0) {
        /* "gswf N": saved flag N set (53's 1000 Boos begun again unless GSWF_JIN00_ATOMIC_BOO_DEFEATED, 2226) */
        return swGet(n) != 0;
    }
    if (sscanf(cond, "seq=%d", &n) == 1) {
        return seqGetSeq() == n;
    }
    if (sscanf(cond, "ac %d", &n) == 1) {
        /* action command n started and drawn (ac_table.c's ids: 10 the buttons in order): a still of its prompt */
        extern int gPortAcSetupId; /* (ac_help_check_pc.c) */
        const BattleWork* wp = _battleWorkPointer;
        return wp != NULL && strcmp(seqName(), "battle") == 0 && gPortAcSetupId == n &&
               wp->actionCommands.dispcb != NULL && wp->actionCommands.acState != 0;
    }
    if (sscanf(cond, "map=%15s", word) == 1) {
        return gp != NULL && seqGetSeq() == SEQ_GAME && strcmp(gp->currentMapName, word) == 0;
    }
    return -1;
}

/* a device's press (kind 1 pad, 2 key, 3 touch control) held or let go: 0 none such */
#ifdef TTYD_BACKEND_AURORA
/* "dev key right+r 150": keys held together (a player walking side-on in Paper Mode holds R with the arrow, the
   Paper Tower's tower2_act1_play_keys); each by its own name, all or none */
static int keyCombo(const char* what, int down) {
    char one[32];
    const char* p = what;
    int ok = 1;
    while (*p != '\0') {
        const char* end = strchr(p, '+');
        const size_t n = end != NULL ? (size_t)(end - p) : strlen(p);
        snprintf(one, sizeof(one), "%.*s", (int)(n < sizeof(one) ? n : sizeof(one) - 1), p);
        ok = portFlowsKey(one, down) && ok;
        p += n;
        if (*p == '+') {
            p++;
        }
    }
    return ok;
}
#endif

static int devPress(int kind, int pad, const char* what, int down) {
#ifdef TTYD_BACKEND_AURORA
    switch (kind) {
    case 1:
        return portFlowsPadSet(pad, what, down);
    case 2:
        return keyCombo(what, down);
    case 3:
        return devTouch(what, down); /* (hidden under a full panel: a finger as a player's there) */
    default:
        return 0;
    }
#else
    (void)kind, (void)pad, (void)what, (void)down;
    return 0;
#endif
}

static void release(void) {
    if (sHeld.kind == 4) {
#ifdef TTYD_BACKEND_AURORA
        portFlowsTouch(NULL, sHeld.x, sHeld.y, 0);
#endif
    } else if (sHeld.kind == 5) {
#ifdef TTYD_BACKEND_AURORA
        portFlowsMouse(sHeld.x, sHeld.y, sHeld.pad, 0);
#endif
    } else {
        devPress(sHeld.kind, sHeld.pad, sHeld.what, 0);
    }
    sHeld.left = 0;
    sHeld.kind = 0;
}

/* dev mash: a press every MASH_EVERY frames (held MASH_HOLD) until its "until" is met */
#define MASH_EVERY 24
#define MASH_HOLD 4
static struct {
    int kind, pad, clock;
    char what[16];
} sMash;

static void mashFrame(void) {
    if (sMash.kind == 0) {
        return;
    }
    if (sUntil[0] == '\0') {
        devPress(sMash.kind, sMash.pad, sMash.what, 0);
        sMash.kind = 0;
        return;
    }
    if (sMash.clock % MASH_EVERY == 0) {
        devPress(sMash.kind, sMash.pad, sMash.what, 1);
    } else if (sMash.clock % MASH_EVERY == MASH_HOLD) {
        devPress(sMash.kind, sMash.pad, sMash.what, 0);
    }
    sMash.clock++;
}

/* dev spin: the stick where it points now written to its test pad (lx= ly=, percent), or let go */
static void spinWrite(int down) {
#ifdef TTYD_BACKEND_AURORA
    char keys[48];
    const float rad = sSpin.angle * 0.017453292f;
    snprintf(keys, sizeof(keys), "lx=%d+ly=%d", down ? (int)lroundf(cosf(rad) * 100.0f) : 0,
             down ? (int)lroundf(sinf(rad) * 100.0f) : 0);
    portFlowsPadSet(sSpin.pad, keys, down);
#else
    (void)down;
#endif
}

/* each frame of a dev spin: turned on, written every EVERY-th frame (a pad reporting slower than the game reads
   holds its stick still between reports), let go at its end */
static void spinFrame(void) {
    if (sSpin.left <= 0) {
        return;
    }
    sSpin.angle += sSpin.deg;
    if (sSpin.angle >= 360.0f) {
        sSpin.angle -= 360.0f;
    } else if (sSpin.angle < 0.0f) {
        sSpin.angle += 360.0f;
    }
    if (--sSpin.left == 0) {
        spinWrite(0);
    } else if (++sSpin.clock % sSpin.every == 0) {
        spinWrite(1);
    }
}

/* each game frame (portInputApply): a held press let go when its time is up, an "until" checked, the watch */
void portFlowsFrame(void) {
    sClock++;
    eventFrame(); /* (still, language applied: counted every frame, whatever step is on) */
    if (sHeld.left > 0 && --sHeld.left == 0) {
        release();
    }
    if (sBg.left > 0 && --sBg.left == 0) {
        devPress(sBg.kind, sBg.pad, sBg.what, 0);
        sBg.kind = 0;
    }
    spinFrame();
    mashFrame();
#ifdef TTYD_BACKEND_AURORA
    if (sSeek.on) {
        float fx, fy;
        if (sSeek.tilt > 0 && --sSeek.tilt == 0) {
            devTouch(sSeek.dir > 0 ? "stick-down" : "stick-up", 0);
        }
        if (sSeek.endIn > 0) {
            if (--sSeek.endIn == 0) { /* (its press over: the step too) */
                sSeek.on = 0;
                sUntilMet = 1;
            }
        } else if (--sSeek.left <= 0 && sSeek.tilt == 0) {
            sRowAway = 0;
            sRowCursor = -1;
            if (targetAt(sSeek.target, &fx, &fy) && sRowCursor == 1) {
                /* (the scroll moved the cursor onto it, as a first click would: this press is done; the
                   flow's next press on it is the A) */
                say("[flows] scrolled: %s in view, the cursor on it%s\n", sSeek.what, "");
                sSeek.on = 0;
                sUntilMet = 1;
            } else if (sRowCursor != 1 && targetAt(sSeek.target, &fx, &fy)) {
                char line[96];
                snprintf(line, sizeof(line), "%s in view after %d %s", sSeek.what, sSeek.tries,
                         sSeek.finger ? "tilts of the touch stick" : "notches of the wheel");
                say("[flows] scrolled: %s%s\n", line, "");
                sSeek.on = 0; /* (the step's press as at its start, now that its row is there) */
                sSeek.endIn = portFlowsStep(sSeek.args) + 1;
                sSeek.on = 1;
            } else if (sRowAway != 0 && sSeek.tries < SEEK_TRIES) {
                sSeek.dir = sRowAway;
                seekNotch();
            } else {
                say("[flows] FAIL: %s: not on the screen after scrolling toward it%s\n", sSeek.what, "");
                sSeek.on = 0;
                sUntilMet = 1;
            }
        }
    }
#endif
    if (sWatch > 0) {
        watchFrame();
    }
    if (sUntil[0] != '\0') {
        if (!sWatch && strcmp(sUntil, "settled") == 0) {
            watchFrame();
        }
        if (holds(sUntil) == 1) {
            say("[flows] reached: %s%s\n", sUntil, "");
            sUntil[0] = '\0';
            sUntilMet = 1;
        } else if (--sUntilLeft <= 0 || (sUntilBy != 0 && ssNetMs() > sUntilBy)) {
            char line[384];
            stateLine(line, sizeof(line));
            say("[flows] FAIL: until %s not reached (%s)\n", sUntil, line);
            sUntil[0] = '\0';
            sUntilMet = 1;
        }
    }
}

/* an "until" step is over (input_pc.c ends the step) */
int portFlowsStepDone(void) {
    const int met = sUntilMet;
    sUntilMet = 0;
    return met;
}

/* the input script's own "until COND [MAX]" (input_pc.c, controller 1 the script's, left still): COND now as
   "dev until" reads it (1, 0, -1 no such check); begin: the step's first frame ("drawn" counts from it). Once a
   frame */
int portFlowsHolds(const char* cond, int begin) {
    if (begin) {
        sCondStart = sClock;
    }
    if (!sWatch && strcmp(cond, "settled") == 0) {
        watchFrame(); /* (as dev until's: the motions followed while it is asked) */
    }
    return holds(cond);
}

/* the devices' and the field's state, one line (an until's FAIL says it) */
void portFlowsStateLine(char* out, size_t size) {
    stateLine(out, size);
}

/* an "until" begins: WHAT [MAX]; its step's frames */
static int startUntil(const char* what) {
    char* sp;
    while (*what == ' ') {
        what++;
    }
    snprintf(sUntil, sizeof(sUntil), "%s", what);
    sUntilLeft = 3600;
    sCondStart = sClock;
    sUntilBy = 0;
    /* a number at its end: at most that many frames */
    sp = strrchr(sUntil, ' ');
    if (sp != NULL && atoi(sp + 1) > 0) {
        /* (not a count the check itself takes: "lan rooms 1" alone was MAX 1, a FAIL the next frame) */
        const char* prev = sp;
        while (prev > sUntil && prev[-1] != ' ') {
            prev--;
        }
        if (!((sp - prev == 5 && strncmp(prev, "rooms", 5) == 0) ||
              (sp - prev == 7 && strncmp(prev, "partner", 7) == 0) ||
              (sp - prev == 7 && strncmp(prev, "players", 7) == 0) ||
              (sp - prev == 4 && strncmp(prev, "port", 4) == 0))) {
            sUntilLeft = atoi(sp + 1);
            *sp = '\0';
        }
    }
    if (holds(sUntil) < 0) {
        say("[flows] FAIL: until %s: no such check%s\n", sUntil, "");
        sUntil[0] = '\0';
        return 0;
    }
    sUntilMet = 0;
    if (strncmp(sUntil, "lan ", 4) == 0 || portStateSyncOn()) {
        /* (online, every until: players=N, map=NAME on a guest following the host, settled, a shared battle go at
           the other games' pace, as "<here2" did in input_pc.c, r62_mpfix6) */
        /* another game's news (a room heard on this network): its time is the clock's, the frames as at 60 a
           second. Two games not yet linked count their frames apart, a fast-forwarded one many times faster than
           the other: the guest's 3000 frames were over before the host had shown its room (r62_mpfix5 look_es,
           size_21x9: the room heard just after the FAIL). The step's own frames then never end it first */
        sUntilBy = ssNetMs() + (unsigned long long)sUntilLeft * 1000ull / 60ull;
        sUntilLeft = 0x3FFFFFFF;
    }
    return sUntilLeft + 1;
}

/* a click's or a finger's target by name (args: the step's words after "dev"): "row:Climb the Paper Tower",
   'row:"Climb the Paper Tower"' or row:Climb_the_Paper_Tower, so a label's spaces don't cut it at its first word
   (sscanf's %s did: "row:Climb"). The name runs to its closing quote, or up to a word that is a button (left,
   middle, right) or a number (frames); into target, and *rest the words after it */
static void targetWords(const char* args, char* target, size_t size, const char** rest) {
    const char* p = args;
    size_t n = 0;
    int quoted = 0;
    while (*p == ' ') {
        p++;
    }
    while (*p != '\0' && *p != ' ') { /* (the command: click or finger) */
        p++;
    }
    while (*p == ' ') {
        p++;
    }
    while (*p != '\0') {
        const char* w = p;
        size_t len = 0, i;
        int hadQuote = 0;
        while (w[len] != '\0' && w[len] != ' ') {
            len++;
        }
        if (n > 0 && !quoted) { /* (a word after the name's first: a button or frames end it) */
            int digits = 1;
            for (i = 0; i < len; i++) {
                digits = digits && w[i] >= '0' && w[i] <= '9';
            }
            if (digits || (len == 4 && strncmp(w, "left", 4) == 0) || (len == 6 && strncmp(w, "middle", 6) == 0) ||
                (len == 5 && strncmp(w, "right", 5) == 0) || (len == 2 && strncmp(w, "x1", 2) == 0)) {
                break;
            }
        }
        if (n > 0 && n + 1 < size) {
            target[n++] = ' ';
        }
        for (i = 0; i < len; i++) {
            if (w[i] == '"') {
                quoted = !quoted;
                hadQuote = 1;
                continue;
            }
            if (n + 1 < size) {
                target[n++] = w[i];
            }
        }
        p = w + len;
        while (*p == ' ') {
            p++;
        }
        if (hadQuote && !quoted) {
            break; /* (a quoted name closed) */
        }
    }
    target[n] = '\0';
    *rest = p;
}

/* a "dev" step begins (input_pc.c): its frames (0: done at once) */
int portFlowsStep(const char* args) {
    /* (a1 takes a target by name: "row:" and a Settings row's label of up to 59 letters; at 31 the Labs'
       28-letter switches, "Find in item and badge menus", were cut and never found) */
    char cmd[16] = "", a1[64] = "", a2[32] = "", a3[16] = "", a4[16] = "";
    int n = 0;
    sscanf(args, "%15s %63s %31s %15s %15s", cmd, a1, a2, a3, a4);
    if (sHeld.left > 0) {
        release(); /* (a step cut short: nothing stays held into the next) */
    }
    if (sSpin.left > 0) {
        sSpin.left = 0;
        spinWrite(0);
    }
    if (sMash.kind != 0) {
        devPress(sMash.kind, sMash.pad, sMash.what, 0);
        sMash.kind = 0;
    }
    sUntil[0] = '\0';
#ifdef TTYD_BACKEND_AURORA
    if (sSeek.on) { /* (its frames ran out before the row came into view and was pressed) */
        if (sSeek.tilt > 0) {
            devTouch(sSeek.dir > 0 ? "stick-down" : "stick-up", 0);
        }
        if (sSeek.endIn == 0) {
            say("[flows] FAIL: %s: still out of view when the step's time ran out%s\n", sSeek.what, "");
        }
        memset(&sSeek, 0, sizeof(sSeek));
    }
#endif
    if (strcmp(cmd, "wait") == 0) {
        return atoi(a1);
    }
    if (strcmp(cmd, "units") == 0) {
        dumpUnits();
        return 0;
    }
    if (strcmp(cmd, "watch") == 0) {
        sWatch = atoi(a1);
        return 0;
    }
    if (strcmp(cmd, "ifnot") == 0) {
        /* ifnot COND then STEP: STEP only when COND doesn't hold (a player's way out after a failed check) */
        const char* then = strstr(args, " then ");
        char cond[48];
        if (then == NULL) {
            say("[flows] FAIL: ifnot without then: %s%s\n", args, "");
            return 0;
        }
        snprintf(cond, sizeof(cond), "%.*s", (int)(then - (args + 6)), args + 6);
        if (holds(cond) == 1) {
            return 0;
        }
        say("[flows] %s doesn't hold: %s\n", cond, then + 6);
        return portFlowsStep(then + 6);
    }
    if (strcmp(cmd, "online") == 0) {
        /* online leave | online join CODE: the Online page's Leave, or its Join with a room's code typed */
        if (strcmp(a1, "leave") == 0) {
            portStateSyncLeave();
            say("[flows] online: left%s%s\n", "", "");
        } else if (strcmp(a1, "join") == 0 && a2[0]) {
            const int on = portStateSyncJoin(a2);
            say("[flows] online: join %s: %s\n", a2, on ? "on" : portStateSyncNote());
        } else {
            say("[flows] FAIL: online %s: leave or join CODE%s\n", a1, "");
        }
        return 0;
    }
    if (strcmp(cmd, "back") == 0) {
        portMenuBack(); /* a right click (or the mouse's back button) with a menu up (menu_mouse.cpp) */
        return RELEASE_GAP;
    }
    if (strcmp(cmd, "editor") == 0) {
        if (editorOpen(1) < 0) {
            say("[flows] FAIL: editor: no touch controls in this build%s%s\n", "", "");
        }
        return 0;
    }
    if (strcmp(cmd, "touchstill") == 0) {
        /* "dev touchstill N": the touch controls watched over the next N frames with no input, the overlay's
           drawn state frame by frame ("[touch] still: N frames, the overlay unchanged" or "[touch] NOT still";
           they never move, hide, fade or flicker for what is on the screen) */
        const int n = atoi(a1) > 0 ? atoi(a1) : 60;
#ifdef TTYD_BACKEND_AURORA
        if (!portFlowsTouchStill(n)) {
            say("[flows] FAIL: touchstill: no touch controls in this build%s%s\n", "", "");
        }
#else
        say("[flows] FAIL: touchstill: no touch controls in this build%s%s\n", "", "");
#endif
        return n + 4;
    }
    if (strcmp(cmd, "mark") == 0) {
        const PartyEntry* p = partyGetPtr(marioGetPartyId());
        sMarkX = p != NULL ? p->position.x : 0.f;
        sMarkZ = p != NULL ? p->position.z : 0.f;
        sPartnerHopped = 0;
        return 0;
    }
    if (strcmp(cmd, "state") == 0) {
        char line[384];
        stateLine(line, sizeof(line));
        printf("[flows] state%s%s: %s\n", a1[0] ? " " : "", a1, line);
        fflush(stdout);
        return 0;
    }
    if (strcmp(cmd, "expect") == 0) {
        const char* cond = strstr(args, "expect") + 6;
        int r;
        while (*cond == ' ') {
            cond++;
        }
        if (strcmp(cond, "settled") == 0 && !sWatch) {
            watchFrame();
            watchFrame();
        }
        r = holds(cond);
        if (r == 1) {
            say("[flows] ok: %s%s\n", cond, "");
        } else {
            char line[384];
            stateLine(line, sizeof(line));
            printf("[flows] FAIL: %s (%s%s)\n", cond, r < 0 ? "no such check; " : "now ", line);
            fflush(stdout);
        }
        return 0;
    }
    if (strcmp(cmd, "until") == 0) {
        return startUntil(strstr(args, "until") + 5);
    }
    if (strcmp(cmd, "mash") == 0) {
        /* mash pad N KEY WHAT [MAX] | mash key KEY WHAT [MAX] | mash touch CONTROL WHAT [MAX] */
        const int kind = strcmp(a1, "pad") == 0 ? 1 : strcmp(a1, "key") == 0 ? 2 : strcmp(a1, "touch") == 0 ? 3 : 0;
        const char* p = strstr(args, a1) + strlen(a1);
        int skip = kind == 1 ? 2 : 1, frames;
        memset(&sMash, 0, sizeof(sMash));
        if (kind == 1) {
            sMash.pad = atoi(a2);
        }
        snprintf(sMash.what, sizeof(sMash.what), "%s", kind == 1 ? a3 : a2);
        for (; skip > 0 && *p != '\0'; skip--) { /* past its device's words to WHAT */
            while (*p == ' ') {
                p++;
            }
            while (*p != ' ' && *p != '\0') {
                p++;
            }
        }
        if (kind == 0) {
            say("[flows] FAIL: mash %s: no such device%s\n", a1, "");
            return 0;
        }
        if (kind == 2 && !devPress(kind, 0, sMash.what, 0)) {
            /* (a key name the keyboard has none for, "Right" or "E" for right and b: once mashed as nothing for
               600 frames, grad_e_place_names_de/_it) */
            say("[flows] FAIL: mash key %s: no such key (names as dev key's: a, b, right, esc...)%s\n", sMash.what, "");
            return 0;
        }
        frames = startUntil(p);
        if (frames > 0) {
            sMash.kind = kind;
        }
        return frames;
    }
#ifdef TTYD_BACKEND_AURORA
    if (strcmp(cmd, "spin") == 0) {
        /* spin N DEG F [EVERY]: test pad N's stick at full tilt, turned DEG degrees a frame (minus: the other way)
           for F frames, written every EVERY-th frame (default 1; 4: a pad that reports at 15 Hz), then let go;
           a dev hold's button stays held meanwhile */
        sSpin.pad = atoi(a1);
        sSpin.deg = (float)atof(a2);
        sSpin.left = atoi(a3) > 0 ? atoi(a3) : 60;
        sSpin.every = atoi(a4) > 0 ? atoi(a4) : 1;
        sSpin.clock = 0;
        sSpin.angle = 0.0f;
        say("[flows] spin: pad %s, %s degrees a frame\n", a1, a2);
        spinWrite(1);
        return sSpin.left + RELEASE_GAP;
    }
    if (strcmp(cmd, "pad") == 0) {
        n = atoi(a1);
        if (strcmp(a2, "attach") == 0) {
            if (!portFlowsPadAttach(n, a3[0] ? a3 : NULL)) {
                say("[flows] FAIL: pad %s attach%s\n", a1, "");
            }
            return 0;
        }
        if (strcmp(a2, "detach") == 0) {
            portFlowsPadDetach(n);
            return 0;
        }
        if (!portFlowsPadSet(n, a2, 1)) {
            say("[flows] FAIL: pad %s: can't press %s\n", a1, a2);
            return 0;
        }
        sHeld.kind = 1;
        sHeld.pad = n;
        snprintf(sHeld.what, sizeof(sHeld.what), "%s", a2);
        sHeld.left = atoi(a3) > 0 ? atoi(a3) : 4;
        return sHeld.left + RELEASE_GAP;
    }
    if (strcmp(cmd, "hold") == 0) {
        /* hold key|touch|padN NAME [FRAMES]: pressed now, let go FRAMES later (default 60); the script goes on */
        const int padN = strncmp(a1, "pad", 3) == 0 ? atoi(a1 + 3) : 0;
        const int kind = strcmp(a1, "key") == 0 ? 2 : strcmp(a1, "touch") == 0 ? 3 : padN > 0 ? 1 : 0;
        if (sBg.left > 0) {
            devPress(sBg.kind, sBg.pad, sBg.what, 0);
            sBg.left = 0;
        }
        if (kind == 0 || !devPress(kind, padN, a2, 1)) {
            say("[flows] FAIL: hold %s %s: no such key or control\n", a1, a2);
            return 0;
        }
        sBg.kind = kind;
        sBg.pad = padN;
        snprintf(sBg.what, sizeof(sBg.what), "%s", a2);
        sBg.left = atoi(a3) > 0 ? atoi(a3) : 60;
        return 0;
    }
    if (strcmp(cmd, "key") == 0) {
        if (!devPress(2, 0, a1, 1)) {
            say("[flows] FAIL: key %s: no such key bound%s\n", a1, "");
            return 0;
        }
        sHeld.kind = 2;
        snprintf(sHeld.what, sizeof(sHeld.what), "%s", a1);
        sHeld.left = atoi(a2) > 0 ? atoi(a2) : 4;
        return sHeld.left + RELEASE_GAP;
    }
    if (strcmp(cmd, "touch") == 0) {
        if (!devTouch(a1, 1)) {
            say("[flows] FAIL: touch %s: no such control (a build without the touch controls?)%s\n", a1, "");
            return 0;
        }
        sHeld.kind = 3;
        snprintf(sHeld.what, sizeof(sHeld.what), "%s", a1);
        sHeld.left = atoi(a2) > 0 ? atoi(a2) : 4;
        return sHeld.left + RELEASE_GAP;
    }
    if (strcmp(cmd, "text") == 0) {
        if (!portFlowsText(a1)) {
            say("[flows] FAIL: text %s: no window%s\n", a1, "");
        }
        return 2;
    }
    if ((strcmp(cmd, "finger") == 0 || strcmp(cmd, "click") == 0 || strcmp(cmd, "hover") == 0) &&
        strchr(a1, ':') != NULL &&
        (strncmp(a1, "row:", 4) == 0 || strncmp(a1, "vrow:", 5) == 0 || strncmp(a1, "orow:", 5) == 0 ||
         strncmp(a1, "tile:", 5) == 0 ||
         strncmp(a1, "arow:", 5) == 0 || strncmp(a1, "key:", 4) == 0 ||
         strncmp(a1, "tab:", 4) == 0 || strncmp(a1, "wrow:", 5) == 0 || strncmp(a1, "prow:", 5) == 0 ||
         strncmp(a1, "hint:", 5) == 0 || strncmp(a1, "btn:", 4) == 0 || strncmp(a1, "pick:", 5) == 0 ||
         strncmp(a1, "card:", 5) == 0 || strncmp(a1, "wrapped:", 8) == 0 || strncmp(a1, "results:", 8) == 0 ||
         strncmp(a1, "choice:", 7) == 0 || strncmp(a1, "lvup:", 5) == 0 || strncmp(a1, "lvbox:", 6) == 0 ||
         strncmp(a1, "name:", 5) == 0 || strncmp(a1, "srow:", 5) == 0 ||
         strncmp(a1, "troom:", 6) == 0 || strncmp(a1, "tway:", 5) == 0 || strncmp(a1, "nrow:", 5) == 0 || strncmp(a1, "ptab:", 5) == 0 || strncmp(a1, "acell:", 6) == 0 || strncmp(a1, "partner:", 8) == 0 || strncmp(a1, "kersti:", 7) == 0 ||
         strncmp(a1, "lrow:", 5) == 0 || strncmp(a1, "book:", 5) == 0 || strncmp(a1, "slot:", 5) == 0 ||
         strncmp(a1, "bact:", 5) == 0 || strncmp(a1, "brow:", 5) == 0 || strncmp(a1, "btgt:", 5) == 0 ||
         strncmp(a1, "pcard:", 6) == 0)) {
        /* a place by what is there (a row, an on-screen key, a Start menu tab), the rest as after NX NY */
        float fx, fy;
        char target[96];
        const char* rest = "";
        targetWords(args, target, sizeof(target), &rest);
        a3[0] = a4[0] = '\0';
        sscanf(rest, "%15s %15s", a3, a4); /* (a click's button and frames, or a finger's frames) */
        sRowAway = 0;
        sRowCursor = -1;
        if (!targetAt(target, &fx, &fy)) {
            char what[112];
            snprintf(what, sizeof(what), "%s %s", cmd, target);
            if (sRowAway != 0) { /* on its page, out of view: scrolled to, then pressed (portFlowsFrame) */
                memset(&sSeek, 0, sizeof(sSeek));
                sSeek.on = 1;
                sSeek.dir = sRowAway;
                sSeek.finger = strcmp(cmd, "finger") == 0;
                snprintf(sSeek.args, sizeof(sSeek.args), "%s", args);
                snprintf(sSeek.what, sizeof(sSeek.what), "%s", what);
                snprintf(sSeek.target, sizeof(sSeek.target), "%s", target);
                say("[flows] %s: out of view, scrolling %s\n", what, sRowAway > 0 ? "down" : "up");
                seekNotch();
                sUntilMet = 0;
                return SEEK_TRIES * (SEEK_GAP + 4) + 60; /* (the step ends when its press is over) */
            }
            if (strcmp(sLastPress.what, target) == 0 && sClock - (unsigned)sLastPress.clock < 240 &&
                (strncmp(target, "row:", 4) == 0 || strncmp(target, "orow:", 5) == 0 ||
                 strncmp(target, "wrow:", 5) == 0 ||
                 strncmp(target, "prow:", 5) == 0 || strncmp(target, "choice:", 7) == 0)) {
                /* the press before on the same row chose it (the cursor was on it: A) and its page moved on (a
                   talk's choice: the hand starts on row 0, so a click on it is the pick and the choice closes,
                   grad_e_moon_cannon_es) */
                say("[flows] %s: chosen by the press before (the page moved on)%s\n", what, "");
                sLastPress.what[0] = '\0';
                return 2;
            }
            say("[flows] FAIL: %s: not on the screen now%s\n", what, "");
            return 0;
        }
        if (strcmp(cmd, "hover") != 0 && sRowCursor == 1 && sLastPress.acted &&
            strcmp(sLastPress.what, target) == 0 && sClock - (unsigned)sLastPress.clock < 240
#ifdef TTYD_BACKEND_AURORA
            && !portPauseSettingsConfirming() && !portPauseOnlineTakesStart()
#endif
        ) {
            /* A row tapped (or clicked) twice in a row: the first selects it, the second is A. When the cursor
               was already on it, the first was the A, so the second would do it again (grad_handoff_in_touch:
               a second "Pass the room" ask, "already under way"). Let be, as a player who saw it act. Not when
               that A asked "Tap again to confirm.": the second is the confirming one (J1 g1a lab_rogue_mouse
               'Start a run', r71_adfix2 gc2_play_mouse 'New career' sat at the ask; the Multiplayer page's Leave the room, online_core_leave_mouse) */
            char what[112];
            snprintf(what, sizeof(what), "%s %s", cmd, target);
            say("[flows] %s: chosen by the press before (the cursor was on it, so that press was A)%s\n", what, "");
            sLastPress.what[0] = '\0';
            return 2;
        }
        if (strcmp(cmd, "finger") == 0 && portFlowsTouchCovered(fx, fy) &&
            (strncmp(target, "row:", 4) == 0 || strncmp(target, "orow:", 5) == 0 || strncmp(target, "wrow:", 5) == 0 ||
             strncmp(target, "srow:", 5) == 0 || strncmp(target, "prow:", 5) == 0 || strncmp(target, "nrow:", 5) == 0 ||
             strncmp(target, "lrow:", 5) == 0)) {
            /* an on-screen control drawn over the row's tap point (the D-pad over the Multiplayer rows' left at
               phone landscape, grad_lan_find_in_touch): a finger there is the control's, so tap the row where it
               shows, further along it, as a player would */
            float gx = fx;
            while (gx < fx + 0.3f && portFlowsTouchCovered(gx, fy)) gx += 0.02f;
            if (!portFlowsTouchCovered(gx, fy)) {
                say("[flows] finger %s: a touch control over its tap point, tapped further along the row%s\n", target, "");
                fx = gx;
            }
        }
        snprintf(sLastPress.what, sizeof(sLastPress.what), "%s", target);
        sLastPress.clock = (int)sClock;
        sLastPress.acted = sRowCursor == 1 && strcmp(cmd, "hover") != 0;
        {
            char at[128];
            snprintf(at, sizeof(at), "%s: at %.3f, %.3f", target, fx, fy);
            say("[flows] %s %s\n", cmd, at);
        }
        snprintf(a1, sizeof(a1), "%.4f", fx);
        snprintf(a2, sizeof(a2), "%.4f", fy);
    }
    if (strcmp(cmd, "hover") == 0) {
        /* hover NX NY | hover TARGET: the mouse moved there, no button (a pointer over a thing picks it);
           hover here [DX]: a motion where the last hover left it, DX of the window's width to the right (a
           resting mouse's jitter: keybind_battle_mouse_rest) */
        static float sHoverX = -1.0f, sHoverY = -1.0f;
        if (strcmp(a1, "here") == 0) {
            if (sHoverX < 0.0f) {
                say("[flows] FAIL: hover here: no hover before it%s%s\n", "", "");
                return 0;
            }
            snprintf(a1, sizeof(a1), "%.5f", sHoverX + (float)atof(a2));
            snprintf(a2, sizeof(a2), "%.5f", sHoverY);
        } else {
            sHoverX = (float)atof(a1);
            sHoverY = (float)atof(a2);
        }
        if (!portFlowsMouseMove((float)atof(a1), (float)atof(a2))) {
            say("[flows] FAIL: hover: no window%s%s\n", "", "");
            return 0;
        }
        return 2;
    }
    if (strcmp(cmd, "finger") == 0) {
        sHeld.x = (float)atof(a1);
        sHeld.y = (float)atof(a2);
        if (!portFlowsTouch(NULL, sHeld.x, sHeld.y, 1)) {
            say("[flows] FAIL: finger: no touch controls in this build%s%s\n", "", "");
            return 0;
        }
        sHeld.kind = 4;
        sHeld.left = atoi(a3) > 0 ? atoi(a3) : 4;
        return sHeld.left + RELEASE_GAP;
    }
    if (strcmp(cmd, "click") == 0) {
        sHeld.x = (float)atof(a1);
        sHeld.y = (float)atof(a2);
        /* (right: a mouse alone's Start and back, menu_mouse.cpp); then its frames held, or frames alone (left) */
        const int frames = atoi(a3) > 0 ? atoi(a3) : atoi(a4);
        if (a3[0] != '\0' && atoi(a3) <= 0 && strcmp(a3, "left") != 0 && strcmp(a3, "middle") != 0 &&
            strcmp(a3, "right") != 0 && strcmp(a3, "x1") != 0) {
            say("[flows] FAIL: click: no such button '%s'%s\n", a3, "");
            return 0;
        }
        sHeld.pad = strcmp(a3, "middle") == 0 ? 2 : strcmp(a3, "right") == 0 ? 3 : strcmp(a3, "x1") == 0 ? 4 : 1;
        if (!portFlowsMouse(sHeld.x, sHeld.y, sHeld.pad, 1)) {
            say("[flows] FAIL: click: no window%s%s\n", "", "");
            return 0;
        }
        sHeld.kind = 5;
        sHeld.left = frames > 0 ? frames : 4;
        return sHeld.left + RELEASE_GAP;
    }
#else
    if (strcmp(cmd, "pad") == 0 || strcmp(cmd, "key") == 0 || strcmp(cmd, "touch") == 0 || strcmp(cmd, "finger") == 0 ||
        strcmp(cmd, "click") == 0 || strcmp(cmd, "text") == 0 || strcmp(cmd, "hover") == 0) {
        say("[flows] FAIL: %s: the devices need the Aurora build%s\n", cmd, "");
        return 0;
    }
#endif
    (void)n;
    say("[flows] FAIL: unknown step '%s'%s\n", args, "");
    return 0;
}
