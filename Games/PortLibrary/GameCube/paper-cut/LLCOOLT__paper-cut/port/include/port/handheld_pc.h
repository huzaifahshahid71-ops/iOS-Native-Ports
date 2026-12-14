#ifndef PORT_HANDHELD_PC_H
#define PORT_HANDHELD_PC_H
/* Handheld gaming PCs (port/settings/features/handheld_pc.cpp; Experimental): the ROG Ally and ROG Xbox Ally, the
 * Legion Go and Go S, the MSI Claw and AYANEO's handhelds, found by the firmware's names for the machine (Windows:
 * the registry's HARDWARE\DESCRIPTION\System\BIOS; Linux: /sys/devices/virtual/dmi/id). On one, the first start
 * (no settings.txt yet) gets its own settings as the Steam Deck does (settings_aurora.c): full screen, the picture in
 * its screen's shape (16:9 or 16:10) with the HUD at its edges, the text a little larger for the small screen, the
 * button prompts of its built-in controller (Xbox's layout on all of them: Auto followed a touch or the keyboard),
 * and Battery saver while on battery. Settings > Display > Handheld setup (shown only on one) puts them back.
 *
 * The screens and controllers are the makers' published specs: none of these were played on, so testers'
 * reports decide the defaults from here. $TTYD_HANDHELD_PC=<a name below> (or 0) says which for tests. */
#ifdef __cplusplus
extern "C" {
#endif

/* the handheld's name ("ROG Ally"), or NULL on anything else */
const char* portHandheldPcName(void);
/* its first start's settings as settings.txt lines into out: 1 on a handheld, 0 (out empty) otherwise */
int portHandheldPcProfile(char* out, int size);

#ifdef __cplusplus
}
#endif

#endif
