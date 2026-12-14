#ifndef PORT_LABS_H
#define PORT_LABS_H

/* Experimental features (once "Labs"): features that work but haven't been played end to end yet. Each is a
 * line of port/settings/settings_layout.cpp's kLabs (LAB or EXPERIMENTAL: tagged; FEATURE: the tag dropped).
 * There is no Labs page: every feature shows in its real place (its settings rows, its Modes entry, its Start
 * menu form, the title menu), with a small "Experimental" tag beside its name (portExperimental; the game's
 * menus draw it with the UI kit's portUiTag, the full settings page as a marker).
 *
 * The gate, portLabOn(id): one that changes play (flagged so, or listed in kOptIn) has a switch of its own,
 * the setting lab_<id> (0..1, 0 by default, 1 for the few graduated ones in settings_layout.cpp's kSwitchOn: the
 * old Labs switch's key, so a player's saved choice carries on),
 * placed just before its first row; while it is off, its rows and every other way in are hidden or do nothing,
 * and the game plays as before. A switch that changes play is a rule change as any other (Console-accurate mode
 * turns it off; online, the host's own goes). One that adds a mode or a page, or has its own setting off by
 * default, just appears: portLabOn is 1. Graduated (FEATURE), one whose own row does what the switch did loses
 * the switch: the row is its one switch (portLabsCarryOver); $TTYD_SET_lab_<id> still works for tests.
 *
 * $TTYD_LABS (tests, previews): "all" turns every one on, "none" every one off, else a comma list of the ids on
 * ("all,-id" every one but id); it overrides everything for the run. $TTYD_SET_lab_<id>=0 or 1 sets a switch, and
 * =0 hides even one with no switch (its old "off" tests). */

#ifdef __cplusplus
extern "C" {
#endif

/* 1: the feature is on its way (not listed, no switch of its own, or its switch on); 0: hide it, do nothing */
int portLabOn(const char* id);
/* The same before settings.txt is read (the launcher's fonts, made as the program starts): its line
 * for the switch looked at in userPath's settings.txt. */
int portLabOnAtStart(const char* id, const char* userPath);
/* Once settings.txt is read (both backends): a graduated feature whose own row became its one switch
 * (settings_layout.cpp's kOwnRow) gets that row off once when its old switch (lab_<id>) was off, so graduating
 * changes nobody's game. */
void portLabsCarryOver(void);
/* 1: still tagged "Experimental" (a LAB line, not yet a FEATURE) */
int portExperimental(const char* id);

/* Remake rooms (the Lab remake_maps; key remake_rooms, its Maps, Objects, Lighting, Shadows and Cameras): in the build
 * in 0.7.0, so 1 here. -DPORT_REMAKE_ROOMS=0 stashes them again: the rooms are off for everyone, whatever settings.txt,
 * $TTYD_SET_remake_rooms, _remake_maps or $TTYD_REMAKE_MAPS say: no row in Settings, the Start menu, Your games or the
 * notices, and remake_rooms written back Off once settings.txt is read (remake_look.cpp). Remake characters, menus,
 * music and Remake rules are not part of it. */
#ifndef PORT_REMAKE_ROOMS
#define PORT_REMAKE_ROOMS 1
#endif
/* Paper Mario: Sticker Star, every part of it (the Labs ss_link, ss_kersti, ss_looks, ss_things and ss_bosses). It was
 * stashed and put back for 0.7.0 (at least until the first playtest): 1 shows it, still only
 * with a linked dump. 0 (here, or -DPORT_STICKER_STAR=0) stashes it again: the Labs are off for everyone, no link is
 * read, and $TTYD_STICKER_STAR_DEV=1 brings it back for a developer's test run. */
#ifndef PORT_STICKER_STAR
#define PORT_STICKER_STAR 1
#endif
/* 1: id is stashed (portLabOn is 0 for it, its switch isn't made): remake_maps while PORT_REMAKE_ROOMS is 0 (unless
 * $TTYD_REMAKE_ROOMS_DEV=1), one of Sticker Star's while PORT_STICKER_STAR is 0 (unless $TTYD_STICKER_STAR_DEV=1).
 * Read once: cheap to ask every frame. */
int portLabStashed(const char* id);
/* the full page's tab a feature's own switch is added to; settings_layout.cpp places it with the feature's rows */
#define PORT_EXPERIMENTAL_TAB "Experimental"
/* the tag's word (English, for portTr / portUiGameText) */
#define PORT_EXPERIMENTAL_WORD "Experimental"

/* Every listed feature (tagged or not), for its switch (settings_ui.cpp). */
typedef struct PortLabInfo {
    const char* id;
    const char* name;     /* its switch's label (English, for portTr) */
    const char* note;     /* what it is, one sentence: the switch's explanation */
    unsigned flags;      /* PORT_SETTING_* (changes play, saves) */
    int lab;              /* 1: still tagged Experimental */
    const char* key;      /* lab_<id> */
    const char* keywords; /* its rows' labels: search finds the switch by them */
    int optIn;            /* 1: it has a switch of its own (key) */
    int on;               /* its switch's default: 1 for a graduated one that starts on (kSwitchOn) */
} PortLabInfo;
int portLabCount(void);
const PortLabInfo* portLabAt(int i);

/* Every mode's own on/off (0.6.0): one row each, "Show <mode>", in Modes > Show or hide modes, on by default
 * (settings_layout.cpp's kModes). Off: the mode's rows leave the Modes tab and the Start menu's Modes hub
 * (portSettingsPlaceHidden), so its host, sign or poster in the world offers it no more and a host with nothing
 * left isn't placed (world_entrances_aurora.c); the Box Office's usher and the card players' duels go with theirs.
 * Nothing is lost: a run, a career or a save's progress waits, and a mode running keeps its rows until it's left.
 * Online, the host's switches go (key mode_on_<id>, port/include/port/online_local.h). Remix and Curtain call keep
 * the switches they had (lab_remix_v2, lab_curtain_call), placed in the same group. */
typedef struct PortModeInfo {
    const char* id;    /* "rogue", "raid"... */
    const char* label; /* the mode's own name (English); its row is "Show <label>" */
    const char* key;   /* mode_on_<id>, or the Lab switch it shares (lab_<id>) */
    const char* lab;   /* the feature's Lab id (tagged Experimental while it is), or NULL */
    int own;           /* 1: a switch of its own (key mode_on_<id>, added by mode_switches.cpp); 0: its Lab's */
} PortModeInfo;
int portModeCount(void);
const PortModeInfo* portModeAt(int i);
/* 1: the mode is on (its switch, or its Lab's); an id not listed is on */
int portModeOn(const char* id);
/* The mode running now, by its Modes row's name (mode_leave_aurora.c's portModeLeaveName), so its rows stay while it
 * runs with its switch off: set once at start by the game (the settings' library has no modes of its own). */
void portModeSetRunning(const char* (*running)(void));
/* A mode the file in play doesn't have yet (a Paper Cut Archipelago slot's, port/include/port/ap_native.h
 * portPcApModeLocked): locked(its row in portModeAt's order) not 0 hides it as its switch off does, set once by the
 * game. */
void portModeSetLocked(int (*locked)(int row));

#ifdef __cplusplus
}
#endif

#endif
