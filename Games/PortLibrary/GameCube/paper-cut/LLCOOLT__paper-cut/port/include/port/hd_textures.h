#ifndef PORT_HD_TEXTURES_H
#define PORT_HD_TEXTURES_H
/* HD textures prepared from the player's own disc (Labs "hd_textures", docs/HD_TEXTURES.md,
 * port/settings/features/hd_textures.cpp). Made once on the player's device, in the launcher, into
 * <user>/textures/_hd/<set>/ under texture-pack names; the game loads the chosen set as a texture pack below the
 * player's own packs and mods. Nothing is shipped, uploaded or exported: only the scaler's code and weights
 * ship. */
#include <stddef.h>
#include <stdint.h>

#ifdef __cplusplus
#include <vector>
extern "C" {
#endif

/* The launcher's frame (launcher_ui.cpp): the preparing's work on the main thread (reading the disc, the GPU's
 * share), throttled to about half the GPU. */
void portHdLauncherFrame(void);
/* A frame that can't begin because the graphics device was lost while preparing (vi_aurora.c's
 * portAuroraBeginFrame, aurora_device_lost()): no frame is drawn again, so neither the launcher's frame nor the
 * game's takes the loss; this does (the run ended, the program started again), and quits with a message when the
 * program is still here seconds later. */
void portHdDeviceLostFrame(void);
/* Another part of the launcher opens a disc image now (the art cache, the remake's icons and windows): a launcher
 * disc read in progress lends it and opens it again on its next step, going on where it was; one reading the
 * game's own disc stops with a note. */
void portHdDiscYield(void);
/* The game starts (port/mods/mods.cpp, the texture packs applied), or the set is changed, deleted or begun in the
 * game: a run making another set stops (what is made stays; one making this set goes on between the game's frames),
 * and the chosen set is registered (or none, Lab off or setting Off). */
void portHdTexturesRegister(void);
/* <user>/textures/_hd: the texture packs' walk leaves it to portHdTexturesRegister */
#define PORT_HD_FOLDER "_hd"

#ifdef __cplusplus
}
/* Cosmetics (cosmetics.cpp) on an HD texture: the game's texture (texels as GX has them, its size, format and
 * base level's bytes), its colours before (was) and after (now) the recolour at the game's size (RGBA8); when the
 * chosen set has this texture, out is the HD texture with the same recolour (outW x outH, RGBA8) and it returns
 * true. */
bool portHdRecolour(const void* texels, int w, int h, int format, size_t bytes, const std::vector<uint8_t>& was,
                    const std::vector<uint8_t>& now, std::vector<uint8_t>& out, int& outW, int& outH);
#endif

#endif
