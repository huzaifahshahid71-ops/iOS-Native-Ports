#ifndef PORT_TEXTURE_PACKS_H
#define PORT_TEXTURE_PACKS_H
/* The texture pack list (Experimental "texture_packs", port/settings/features/texture_packs.cpp): the easy way to
 * an HD look of the GameCube's textures, as Paper Mario ReCut has it.
 *
 *  - A pack is a folder or a .zip in <user>/textures, with an optional pack.json (no code: name, author,
 *    description, version and a thumbnail picture's path in the pack); its textures are Dolphin-named .png or .dds
 *    files anywhere in it. The files loose in the textures folder are one more pack ("Loose textures").
 *  - Each pack is on or off (<user>/texture_packs.txt), in the full page's list and the Start menu's.
 *  - A PNG is compressed for the GPU as it loads (BC7 where the GPU has BC, ASTC 4x4 where it has ASTC: patch
 *    0087's compressed path), kept in <cache>/pack_cache for the next time.
 *  - The textures folder is watched while the game runs: a file added, changed or removed reloads the packs.
 *  - Dump this scene (T, the Start menu): every texture the scene draws that no pack replaces is saved as a PNG
 *    named by its content (the name a pack uses) in <user>/texture_dumps; one already there is skipped.
 *
 * Packs apply to the GameCube look only: the remake's textures are all or nothing (remake_toggle.h). Nothing is
 * downloaded or shipped: dumps come from the player's own disc. tools/port/tex_atlas.py stitches dumped pieces into
 * one picture to edit and splits it back. */

#ifdef __cplusplus
extern "C" {
#endif

/* 1: the list is in charge of the textures folder (the feature on); 0: mods.cpp loads the folder as before */
int portTexPacksActive(void);
/* the scene's dump started (the T key's, the Start menu's); returns why not (English) or NULL */
const char* portTexPacksDumpScene(void);

#ifdef __cplusplus
}
#include <string>
namespace aurora::texture {
struct ReplacementGroup;
}
/* The packs of root (the textures folder) that are on, registered (mods.cpp's applyTextures, after unregistering
 * the last group): the files loose in it and each pack folder or zip, at priority 0 as the folder had them. */
aurora::texture::ReplacementGroup portTexPacksGroup(const std::string& root);
#endif

#endif
