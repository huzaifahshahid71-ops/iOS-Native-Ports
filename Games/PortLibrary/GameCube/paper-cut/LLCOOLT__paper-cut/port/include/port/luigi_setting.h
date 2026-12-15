#ifndef PORT_LUIGI_SETTING_H
#define PORT_LUIGI_SETTING_H
/* Luigi's partners' setting: one switch ("luigi_partners", Off / On) and
 * its sub-row "luigi_met_all" (all from the start). port/src/common/luigi_setting_pc.c, both backends;
 * the rows are port/settings/features/luigi_partners.cpp's. */
#ifdef __cplusplus
extern "C" {
#endif

/* Old values: before 0.7.0's own set, "luigi_partners" was 0 Off, 1 Selectable, 2 Luigi & his partners. 1 is On now;
 * 2 is On plus Play as Luigi, once, only if Play as was Mario. The value the file was played with goes to
 * portLuigiPartnersLegacySet (superluigi.h) first, for the members migration. Safe to run again: it acts only on a 2.
 * Logged "[settings] luigi_partners 2 -> on + play as Luigi" (or "-> on" when Play as was not Mario).
 * Returns 1 when it changed the value. */
int portLuigiPartnersAlias(void);

/* settings.txt read (settings_aurora.c portSettingsLoad, headless.c portHeadlessSettingsLoad): the alias above, and
 * a 1 logged once as "[settings] luigi_partners 1 -> on" (the same value, only its name changed) */
void portLuigiPartnersCarryOver(void);

/* "Luigi's partners from the start" (luigi_met_all): every friend joins with his host, without the scene */
int portLuigiMetAll(void);

/* The join lines' two variants (sec. 1.5): 1 when Luigi is the one playing (a reunion: "Luigi! You came back for
 * me!"), 0 for anyone else (Mario, Peach, Bowser: "You're Luigi's pal, right?"). portLuigiPlayerName: who plays, in
 * the play-as text path's name (portPlayAsName), for the second variant. portLuigiJoinVariant also logs
 * "[luigi] join lines: reunion" or "[luigi] join lines: friend of <name>" (M3's talk calls it once per offer). */
int portLuigiPlayerIsLuigi(void);
const char* portLuigiPlayerName(void);
int portLuigiJoinVariant(void);
/* $TTYD_LUIGI_VARIANT=1 (tests): portLuigiJoinVariant once, from the discover poll (a row needs no talk to see it) */
void portLuigiTraceVariant(void);

#ifdef __cplusplus
}
#endif
#endif
