#ifndef PORT_PM64_SAVE_H
#define PORT_PM64_SAVE_H

/* The Paper Mario 64 save bonus (docs/ROM_LINK.md, "A Paper Mario save"): the player points Paper Cut at an
 * emulator's save file of their own Paper Mario (Project64's or mupen64plus' .fla, RetroArch's .srm, any byte
 * order). It is read once, on this device, for Paper Mario's save block (port/include/port/pm64_rom_id.h,
 * portPm64SaveScan); only "one was found" is kept (the setting "achievements_pm64_save": its "achievements" prefix keeps it
 * each player's own online, port/include/port/online_local.h), never the file, its
 * contents or where it was. It unlocks a cosmetic nod: the "Star Rod Veteran" achievement, whose plaque
 * shows in the trophy room. No ROM link needed, nothing that changes play, nothing online. (With the ROM linked,
 * which of Rowf's badges the save owned is kept too, one bit a badge, for his parcel: port/include/port/pm64_gift.h.)
 *
 * Settings page and Start menu: port/settings/features/pm64_save.cpp. Tests: TTYD_PM64_SAVE=<file> checks
 * that file at the first look, as picking it would ("[pm64] save: ..." in the log); TTYD_PM64_SAVE=forget
 * forgets. */

#include <stddef.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

/* A Paper Mario save was found on this device (once found, kept until forgotten). */
int portPm64SaveFound(void);
/* The bytes of a file the player picked: 1 if they hold a Paper Mario save (then it's kept as found, the
 * settings saved); 0 if not (nothing changes). Nothing of data is kept. */
int portPm64SaveCheck(const uint8_t* data, size_t size);
/* The same from a path (stdio; the page reads picked files through SDL, Android's content:// ones too).
 * -1: it couldn't be read, or is too big to be a save (over PM64_SAVE_FILE_MAX). */
#define PM64_SAVE_FILE_MAX (1024 * 1024)
int portPm64SaveCheckFile(const char* path);
/* Found no more (the page's Forget). */
void portPm64SaveForget(void);

#ifdef __cplusplus
}
#endif

#endif
