#ifndef PORT_REMAKE_VIVIAN_H
#define PORT_REMAKE_VIVIAN_H

/* Vivian's lines as in the remake (Graphics > Remake look; GitHub #99; docs/DELOCALIZATION.md): with the player's
 * own remake linked (Your games > Link the remake), the lines the remake changed about Vivian are read from its
 * text in the game's text language and shown in place of the disc's. Nothing else: no wording of Paper Cut's, no
 * copy kept or written. Off by default; greyed without a linked remake. A text only, so each player's own online
 * and in replays (online_local.h).
 *
 * The lines: the Shadow Sirens' first meeting in Boggly Woods (win_00, stg2_win_e07_02_02..10: the whole exchange,
 * so it reads as one translation), Goombella's battle Tattle (btl_hlp_vivian), the Tattle Log (menu_enemy_112,
 * under the disc's own two lines of numbers), the party menu (msg_menu_party_vivi), Vivian's words in Twilight Town
 * (stg4_usu_121) and the epilogue's letter (ep_41). */

#ifdef __cplusplus
extern "C" {
#endif

/* Its settings key */
#define PORT_REMAKE_VIVIAN_KEY "remake_vivian_lines"

/* Each frame of the game (restorations_aurora.c): the texts set or cleared */
void portRemakeVivianFrame(void);
/* 1 when a remake folder with text is linked (looked at again every second or so) */
int portRemakeVivianLinked(void);
/* Where the lines come from now, for the row: 0 off, 1 the remake's, 2 on but no remake linked, 3 on but the
 * linked remake lacks one of them (the disc's then) */
int portRemakeVivianSource(void);

#ifdef __cplusplus
}
#endif

#endif
