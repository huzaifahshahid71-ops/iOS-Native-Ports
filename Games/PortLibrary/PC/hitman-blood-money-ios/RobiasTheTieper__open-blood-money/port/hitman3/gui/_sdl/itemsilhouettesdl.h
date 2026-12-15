// White side-view silhouettes of items' own 3D models, for HUDs that picture
// the held weapon the way Hitman: Blood Money - Reprisal does
// (obm.hud.item_silhouette).

#ifndef OPENBLOOD_PORT_HITMAN3_GUI__SDL_ITEMSILHOUETTESDL_H
#define OPENBLOOD_PORT_HITMAN3_GUI__SDL_ITEMSILHOUETTESDL_H

#include "openblood/engine_types.h"
#include <SDL3/SDL.h>

class ZItem;

struct SItemSilhouetteSDL {
    SDL_GPUTexture *pTexture;
    // The texture's size in pixels: the silhouette fills it, less a one-pixel
    // margin.
    int32 lWidth;
    int32 lHeight;
};

// The silhouette of an item's model drawn to fit a box of fBoxW by fBoxH
// framebuffer pixels: pItem's when given (47's held item, whose parts are the
// ones currently shown), else the one made earlier for the item template
// named pszTemplate. Its longest side runs across: a weapon with the muzzle
// right and the grip down, anything else showing the side that best fills a
// box of the first call's proportions, its handle or thicker end left and a
// blade's back up. Made once per template and remade only when the box
// changes size; null when the item has no model to show.
const SItemSilhouetteSDL *ItemSilhouette(SDL_GPUDevice *pDevice, ZItem *pItem, const char *pszTemplate, float fBoxW, float fBoxH);
// Forgets every silhouette when a level ends, as the next may give the same
// item other parts (a custom weapon's upgrades); each is made again when next
// held, and the textures are released on the next draw.
void ItemSilhouetteForget();
void ItemSilhouetteShutdown(SDL_GPUDevice *pDevice);

#endif
