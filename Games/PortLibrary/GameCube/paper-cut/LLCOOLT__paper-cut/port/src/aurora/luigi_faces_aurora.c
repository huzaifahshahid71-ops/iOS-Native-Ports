/* Luigi's faces in Play as Luigi (port/include/port/luigi.h, docs/PLAYABLE_LUIGI.md):
 * the game has no icons of him, so its icons of Mario's head are made at the
 * start from Luigi's own head on the player's disc by the art recipes
 * (port/assets/luigi/art/recipes/luigi_icons.recipe, art_recipes_aurora.c),
 * with drawn ones (port/assets/luigi/art/icons/luigi/drawn/) standing in where
 * they can't be made. While the option is on, icondrv.c draws them in place
 * of Mario's (portIconTexOverride), and level-up's BP panel is his through
 * the "*#luigi" texture set. With the option off, nothing here changes a
 * texel: the game's own icons.
 *
 * Also the built-in art: port/assets/luigi/art's recipes and PNGs, built into
 * the executable by CMakeLists.txt (generated/luigi_art.c). */
#include "port/badge_builder.h"
#include "port/art_recipe.h"
#include "port/cosmetics.h"
#include "port/luigi.h"
#include "port/play_as_picks.h"
#include "port/char_pack.h"
#include "port/costume.h" /* a partner's character pack worn: its face */
#include "port/mods.h"
#include "icon_ids.h"
#include "mario/mario_pouch.h"
#include "mario/mariost.h"
#include <dolphin/gx.h>
#include <SDL3/SDL.h>
#include "port/pm64_media.h"
#include "port/button_markup.h"
#include "port/pm64.h"
#include "port/pm64_spirits.h"
#include "port/ss_things.h"
#include "port/nostalgic.h"
#include "port/spm.h"
#include "port/toggles.h"
#include "port/ap_native.h"
#include "port/remake_icons.h" /* portRemakeIconPickTex */
#include "port/superluigi.h"
#include "port/members.h" /* portIconOwnFaceGame: a named partner's own face */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

extern const struct {
    const char* path;
    const unsigned char* data;
    unsigned int size;
} portLuigiArtTable[];

/* --- the assets --- */

const void* portArtAssetData(const char* path, unsigned int* size) {
    const void* data = NULL;
    if (path != NULL && portArtAsset(path, &data, size)) {
        return data;
    }
    return portArtBuiltIn(path, size);
}

const void* portArtBuiltIn(const char* path, unsigned int* size) {
    int i;
    for (i = 0; path != NULL && portLuigiArtTable[i].path != NULL; i++) {
        if (strcmp(portLuigiArtTable[i].path, path) == 0) {
            if (size != NULL) {
                *size = portLuigiArtTable[i].size;
            }
            return portLuigiArtTable[i].data;
        }
    }
    return NULL;
}

const char* portArtBuiltInIn(const char* folder, int index) {
    const size_t n = strlen(folder);
    int i;
    for (i = 0; portLuigiArtTable[i].path != NULL; i++) {
        if (strncmp(portLuigiArtTable[i].path, folder, n) == 0 && index-- == 0) {
            return portLuigiArtTable[i].path;
        }
    }
    /* then the recipes' images there */
    return portArtAssetIn(folder, index);
}

/* --- PNGs to GX textures --- */

#define TEXTURES 64 /* (the picks' faces, character packs' too, and Cool Mode's glasses) */

static struct {
    char key[96];
    void* data; /* GX_TF_RGBA8, 4x4 tiles */
    int w, h;
} sTex[TEXTURES];
static int sTexCount;

/* rgba (w x h, 4 bytes a pixel, rows of pitch bytes) as GX RGBA8: each 4x4 tile is
 * 32 bytes of alpha-red pairs, then 32 of green-blue */
static void* toGx(const uint8_t* rgba, int w, int h, int pitch) {
    const int tw = (w + 3) / 4, th = (h + 3) / 4;
    uint8_t* out = (uint8_t*)SDL_aligned_alloc(32, (size_t)tw * th * 64);
    int tx, ty, x, y;
    if (out == NULL) {
        return NULL;
    }
    for (ty = 0; ty < th; ty++) {
        for (tx = 0; tx < tw; tx++) {
            uint8_t* tile = out + ((size_t)ty * tw + tx) * 64;
            for (y = 0; y < 4; y++) {
                for (x = 0; x < 4; x++) {
                    const int px = tx * 4 + x, py = ty * 4 + y, k = y * 4 + x;
                    const uint8_t* p = px < w && py < h ? rgba + (size_t)py * pitch + (size_t)px * 4 : NULL;
                    tile[k * 2] = p != NULL ? p[3] : 0;
                    tile[k * 2 + 1] = p != NULL ? p[0] : 0;
                    tile[32 + k * 2] = p != NULL ? p[1] : 0;
                    tile[32 + k * 2 + 1] = p != NULL ? p[2] : 0;
                }
            }
        }
    }
    return out;
}

static int find(const char* key) {
    int i;
    for (i = 0; i < sTexCount; i++) {
        if (strcmp(sTex[i].key, key) == 0) {
            return i;
        }
    }
    return -1;
}

/* the faces that couldn't be had (no asset, not a PNG, no memory): not looked up and decoded again every
   frame for every icon */
#define FAILED_MAX 16
static char sFailed[FAILED_MAX][sizeof(sTex[0].key)];
static int sFailedCount;

static int failedBefore(const char* path) {
    int i;
    for (i = 0; i < sFailedCount; i++) {
        if (strcmp(sFailed[i], path) == 0) {
            return 1;
        }
    }
    return 0;
}

static int failed(const char* path) {
    if (sFailedCount < FAILED_MAX) {
        snprintf(sFailed[sFailedCount++], sizeof(sFailed[0]), "%s", path);
    }
    return -1;
}

/* the asset's PNG as a texture, decoded once and kept: its index, or -1 */
static int texture(const char* path) {
    unsigned int size = 0;
    const void* png;
    SDL_Surface* s;
    SDL_Surface* c;
    int i = find(path);
    if (i >= 0) {
        return i;
    }
    if (sTexCount == TEXTURES || failedBefore(path)) {
        return -1;
    }
    if (strncmp(path, "charpack:", 9) == 0) {
        /* a character pack's face ("charpack:<n>/faces/hud.png", char_pack.h): its PNG, up to 1 MB and 256 a side */
        void* own;
        size_t got = 0;
        const char* slash = strchr(path, '/');
        if (slash == NULL || (own = portCharPackRead(atoi(path + 9), slash + 1, 1u << 20, &got)) == NULL) {
            return failed(path);
        }
        s = SDL_LoadPNG_IO(SDL_IOFromConstMem(own, got), true);
        free(own);
        if (s != NULL && (s->w > 256 || s->h > 256)) {
            SDL_Log("charpack: %s is over 256 pixels a side", path);
            SDL_DestroySurface(s);
            return failed(path);
        }
    } else if ((png = portArtAssetData(path, &size)) == NULL) {
        return failed(path);
    } else {
        s = SDL_LoadPNG_IO(SDL_IOFromConstMem(png, size), true);
    }
    if (s == NULL) {
        SDL_Log("luigi: %s: not a PNG (%s)", path, SDL_GetError());
        return failed(path);
    }
    c = SDL_ConvertSurface(s, SDL_PIXELFORMAT_RGBA32);
    SDL_DestroySurface(s);
    if (c == NULL) {
        return failed(path);
    }
    sTex[sTexCount].data = toGx((const uint8_t*)c->pixels, c->w, c->h, c->pitch);
    if (sTex[sTexCount].data == NULL) {
        SDL_DestroySurface(c);
        return failed(path);
    }
    snprintf(sTex[sTexCount].key, sizeof(sTex[0].key), "%s", path);
    sTex[sTexCount].w = c->w;
    sTex[sTexCount].h = c->h;
    SDL_DestroySurface(c);
    return sTexCount++;
}

/* --- the faces --- */

/* Mario's own faces, the pick's while it is one (the picks' table, play_as_picks.h: Luigi's, Peach's and
 * Bowser's heads from their own models, luigi_icons.recipe and the like; a character pack's own, else its
 * base's): the HP face (the status bar, field and battle; Sweet Treat), the head (the pause menu's Mario
 * page, the item menu's "use on"), the emblem (the Mario page's level row, the status tables) */
static const u16 kFaceIcons[PORT_PICK_FACES] = {ICON_1A3, ICON_19E, ICON_1A1};

/* the pick's face k (NULL: none, Mario's) */
static const char* facePath(int chr, int k) {
    const PortPick* p = portPick(chr);
    return p != NULL && k >= 0 && k < PORT_PICK_FACES ? p->faces[k] : NULL;
}

static int sFaceForce = -1;

void portLuigiFaceForce(int luigi) {
    sFaceForce = luigi;
}

/* Cool Mode's sunglasses (port/include/port/toggles.h): the recipe's image (art/recipes/fun.recipe) */
int portFunCoolTexture(void* out) {
    static int sNoGlasses; /* (not sFailed: that's the file's list of failed paths) */
    const int i = sNoGlasses ? -1 : texture("art/fun/sunglasses.png");
    if (i < 0) {
        sNoGlasses = 1; /* (can't be made on this disc: no glasses, and no retry every frame) */
        return 0;
    }
    GXInitTexObj((GXTexObj*)out, sTex[i].data, (u16)sTex[i].w, (u16)sTex[i].h, GX_TF_RGBA8, GX_CLAMP, GX_CLAMP,
                 GX_FALSE);
    GXInitTexObjLOD((GXTexObj*)out, GX_LINEAR, GX_LINEAR, 0.0f, 0.0f, 0.0f, GX_FALSE, GX_FALSE, GX_ANISO_1);
    return 1;
}

static int iconTexOverride(unsigned int iconId, void* out) {
    size_t k;
    if (portPadIconTex(iconId, out)) {
        return 1; /* players 2-4's own button icons (button_prompts.cpp) */
    }
    {
        /* Remake icons: an item's own remake icon where the game shares one picture (port/include/port/remake_icons.h) */
        int w, h;
        const void* pick = portRemakeIconPickTex(iconId, &w, &h);
        if (pick != NULL) {
            GXInitTexObj((GXTexObj*)out, (void*)pick, (u16)w, (u16)h, GX_TF_RGBA8, GX_CLAMP, GX_CLAMP, GX_FALSE);
            GXInitTexObjLOD((GXTexObj*)out, GX_LINEAR, GX_LINEAR, 0.0f, 0.0f, 0.0f, GX_FALSE, GX_FALSE, GX_ANISO_1);
            return 1;
        }
    }
    {
        /* the badge builder's combined badges: both badges' pictures (port/include/port/badge_builder.h) */
        int w, h;
        const void* combo = portBadgeComboIcon(iconId, &w, &h);
        if (combo != NULL) {
            GXInitTexObj((GXTexObj*)out, (void*)combo, (u16)w, (u16)h, GX_TF_RGBA8, GX_CLAMP, GX_CLAMP, GX_FALSE);
            GXInitTexObjLOD((GXTexObj*)out, GX_LINEAR, GX_LINEAR, 0.0f, 0.0f, 0.0f, GX_FALSE, GX_FALSE, GX_ANISO_1);
            return 1;
        }
    }
    {
        /* Paper Mario 64's badges: their icons from the linked ROM (port/include/port/pm64_media.h) */
        int w, h;
        const void* pm64 = portPm64BadgeIcon((int)iconId, &w, &h);
        if (pm64 == NULL) {
            pm64 = portPm64HudFace(iconId, GXGetTexObjData((GXTexObj*)out), (int)GXGetTexObjFmt((GXTexObj*)out),
                                   GXGetTexObjWidth((GXTexObj*)out), GXGetTexObjHeight((GXTexObj*)out), &w,
                                   &h); /* (and the HUD's face of a Paper Mario 64 partner out) */
        }
        if (pm64 == NULL) {
            pm64 = portSpmPixlIcon(iconId, &w, &h); /* (a Super Paper Mario Pixl's own: port/include/port/spm.h) */
        }
        if (pm64 == NULL) {
            pm64 = portPm64SpiritIcon(iconId, &w, &h); /* (a Star Spirit move's: its Spirit's face, pm64_spirits.h) */
        }
        if (pm64 == NULL) {
            pm64 = portSsThingIcon(iconId, &w, &h); /* (a Sticker Star Thing's: its own sticker, ss_things.h) */
        }
        if (pm64 == NULL) {
            /* (Nostalgic Tunes: Attack FX R's picture, the frame's own texture, in sepia: nostalgic.h) */
            pm64 = portNostalgicIcon(iconId, GXGetTexObjData((GXTexObj*)out), (int)GXGetTexObjFmt((GXTexObj*)out),
                                     GXGetTexObjWidth((GXTexObj*)out), GXGetTexObjHeight((GXTexObj*)out), &w, &h);
        }
        if (pm64 != NULL) {
            GXInitTexObj((GXTexObj*)out, (void*)pm64, (u16)w, (u16)h, GX_TF_RGBA8, GX_CLAMP, GX_CLAMP, GX_FALSE);
            GXInitTexObjLOD((GXTexObj*)out, GX_LINEAR, GX_LINEAR, 0.0f, 0.0f, 0.0f, GX_FALSE, GX_FALSE, GX_ANISO_1);
            return 1;
        }
    }
    {
        /* a partner's character pack worn (port/include/port/costume.h): its faces/hud.png as that partner's HUD face
           and list picture; the partner's own when it has none */
        static const unsigned char kHost[] = {1, 2, 3, 4, 4, 4, 4, 4, 4, 4, 5, 6, 7}; /* (Yoshi's: one a colour) */
        int host = 0, pack;
        if (iconId >= ICON_1A4 && iconId <= ICON_1B0) {
            host = kHost[iconId - ICON_1A4];
        } else if (iconId >= ICON_155 && iconId <= ICON_161) {
            host = kHost[iconId - ICON_155];
        }
        if (host != 0 && (pack = portSkinFacePack(host)) >= 0) {
            char path[48];
            int i;
            snprintf(path, sizeof(path), "charpack:%d/faces/hud.png", pack);
            if ((i = texture(path)) >= 0) {
                GXInitTexObj((GXTexObj*)out, sTex[i].data, (u16)sTex[i].w, (u16)sTex[i].h, GX_TF_RGBA8, GX_CLAMP,
                             GX_CLAMP, GX_FALSE);
                GXInitTexObjLOD((GXTexObj*)out, GX_LINEAR, GX_LINEAR, 0.0f, 0.0f, 0.0f, GX_FALSE, GX_FALSE,
                                GX_ANISO_1);
                return 1;
            }
        }
    }
    if (portApNativeRemoteIcon(iconId)) {
        /* Archipelago: another world's item (the game's unused item 0x71) as an "AP item"
           (art/recipes/archipelago.recipe); the game's own picture if it can't be made */
        const int i = texture("art/icons/archipelago/ap_item.png");
        if (i >= 0) {
            GXInitTexObj((GXTexObj*)out, sTex[i].data, (u16)sTex[i].w, (u16)sTex[i].h, GX_TF_RGBA8, GX_CLAMP,
                         GX_CLAMP, GX_FALSE);
            GXInitTexObjLOD((GXTexObj*)out, GX_LINEAR, GX_LINEAR, 0.0f, 0.0f, 0.0f, GX_FALSE, GX_FALSE, GX_ANISO_1);
            return 1;
        }
    }
    /* (forced: a versus battle's Luigi side; otherwise whoever the text names,
     * portPlayAsText: Mario in versus and with Brothers mode on) */
    /* (a forced pick: a versus side, or another player's seat online, player_menu_pc.c) */
    const int chr = sFaceForce >= 0 && sFaceForce < portPickCount() ? sFaceForce : portPlayAsText();
    if (chr == PORT_PLAY_AS_MARIO) {
        return 0;
    }
    for (k = 0; k < PORT_PICK_FACES; k++) {
        if (iconId == kFaceIcons[k] && facePath(chr, k) != NULL) {
            int i = texture(facePath(chr, k));
            if (i < 0 && portPick(chr) != NULL && portPick(chr)->pack >= 0) {
                i = texture(facePath(portPickBase(chr), k)); /* (a pack's face that can't be read: its base's) */
            }
            if (i < 0) {
                return 0;
            }
            GXInitTexObj((GXTexObj*)out, sTex[i].data, (u16)sTex[i].w, (u16)sTex[i].h, GX_TF_RGBA8, GX_CLAMP,
                         GX_CLAMP, GX_FALSE);
            GXInitTexObjLOD((GXTexObj*)out, GX_LINEAR, GX_LINEAR, 0.0f, 0.0f, 0.0f, GX_FALSE, GX_FALSE, GX_ANISO_1);
            return 1;
        }
    }
    return 0;
}

/* Luigi's partners' portraits (menu, battle, partner wheel, HUD) */
static int sForcedFriend;

static void initTexObj(int i, GXTexObj* out) {
    GXInitTexObj(out, sTex[i].data, (u16)sTex[i].w, (u16)sTex[i].h, GX_TF_RGBA8, GX_CLAMP, GX_CLAMP, GX_FALSE);
    GXInitTexObjLOD(out, GX_LINEAR, GX_LINEAR, 0.0f, 0.0f, 0.0f, GX_FALSE, GX_FALSE, GX_ANISO_1);
}

void portSlFriendIconForce(int friendId) {
    sForcedFriend = friendId;
}

/* "[luigi icons] Patty: HUD picture art/icons/patty/patty_hud.png (icon 0x1a7)", once a friend, kind and picture */
static void iconLog(const PortSlFriend* f, const char* kind, const char* path, unsigned int iconId) {
    static unsigned char said[PORT_SL_FRIENDS][3];
    const int which = kind[0] == 'H' ? 0 : kind[0] == 'm' ? 1 : 2;
    if (f == NULL || f->id < 1 || f->id >= PORT_SL_FRIENDS || said[f->id][which]) {
        return;
    }
    said[f->id][which] = 1;
    printf("[luigi icons] %s: %s picture %s (icon 0x%x)\n", f->name, kind, path, iconId);
    fflush(stdout);
}

int portSlFriendIconOverride(unsigned int iconId, void* out) {
    /* each place's pictures: its menu/list face and its HUD face; Yoshi's are one per colour (evt_win.c's
       party_icon_table, battle_seq_command.c, sac_genki.c): 0x158-0x15e and 0x1a7-0x1ad. Patty is on Yoshi's
       place: every colour's picture is his while he is worn there (0x15c-0x15e were Goombella's, Koops's and
       Bobbery's here: Yoshi colours, so a Yoshi of those colours showed Blooey, Torque or Jerry) */
    static const struct {
        int partyId;
        u16 menuLo, menuHi, hudLo, hudHi;
    } kFaces[] = {
        {1, ICON_155, ICON_155, ICON_1A4, ICON_1A4}, {2, ICON_156, ICON_156, ICON_1A5, ICON_1A5},
        {3, ICON_157, ICON_157, ICON_1A6, ICON_1A6}, {4, ICON_158, ICON_15E, ICON_1A7, ICON_1AD},
        {5, ICON_15F, ICON_15F, ICON_1AE, ICON_1AE}, {6, ICON_160, ICON_160, ICON_1AF, ICON_1AF},
    };
    size_t k;
    if (sForcedFriend < 0) {
        return 0; /* (a partner herself, ui_kit_pc.c iconAt: her own face, whoever is worn in her place) */
    }
    for (k = 0; k < sizeof(kFaces) / sizeof(kFaces[0]); k++) {
        const int isMenu = iconId >= kFaces[k].menuLo && iconId <= kFaces[k].menuHi;
        const int isHud = iconId >= kFaces[k].hudLo && iconId <= kFaces[k].hudHi;
        const PortSlFriend* f;
        const char* path;
        int i;
        if (!isMenu && !isHud) {
            continue;
        }
        if (sForcedFriend > 0) {
            /* (a list's row of one of Luigi's partners: his own picture; only a partner's picture is his, never the
               row's other icons) */
            f = portSlGetFriend(sForcedFriend);
            path = f != NULL ? f->iconMenu : NULL;
        } else if (isHud) {
            /* (the HUD's face of the one out: the friend worn in this place, its worn word) */
            f = portSlFriendInSlot(kFaces[k].partyId);
            path = f != NULL ? (f->iconHud != NULL ? f->iconHud : f->iconMenu) : NULL;
        } else {
            /* a list or menu picture (ICON_155 ..) names one partner: hers, whoever is worn in her place. A row of
               Luigi's partner asks for his own (portSlFriendIconForce); by the place's worn friend every TTYD row
               of a list (the battle's Change Partner, the item menu's targets, Merlon's, the partner wheel's Pixls)
               showed him (0.7.0 playtest 3: Goombella's and the Pixls' rows wore Blooey's picture) */
            return 0;
        }
        i = path != NULL ? texture(path) : -1;
        if (i >= 0) {
            iconLog(f, sForcedFriend > 0 ? "list" : "HUD", path, iconId);
            initTexObj(i, (GXTexObj*)out);
            return 1;
        }
        return 0;
    }
    return 0;
}

/* $TTYD_ICON_TEX_LOG=1 (diagnosis): each icon's picture as drawn, once a room and icon: the game's own or the
   override that replaced it, with its address and size ("[icon tex] ..."), to tell which picture a world icon wore */
int portIconTexOverride(unsigned int iconId, void* out) {
    static int on = -1;
    static char room[16];
    static unsigned char seen[0x1000 / 8];
    const void* before = on > 0 ? GXGetTexObjData((const GXTexObj*)out) : NULL;
    int r;
    if (portIconOwnFaceGame(iconId) != iconId) {
        /* a named partner's own face (port/members.h PORT_ICON_OWN_FACE_BASE): the game icon's picture with every
           worn look's override off (Luigi's partners, the Pixls, Paper Mario 64's), whoever is worn in her place;
           her own character pack still hers. The forces are put back as they were. */
        const int sl = sForcedFriend, pixl = portSpmPixlIconForced(), pm64 = portPm64IconFaced();
        sForcedFriend = -1;
        portSpmPixlIconForce(-1);
        portPm64IconFace(-1);
        r = portIconTexOverride(portIconOwnFaceGame(iconId), out);
        sForcedFriend = sl;
        portSpmPixlIconForce(pixl);
        portPm64IconFace(pm64);
        return r;
    }
    r = portSlFriendIconOverride(iconId, out) || iconTexOverride(iconId, out);
    if (on < 0) {
        const char* e = getenv("TTYD_ICON_TEX_LOG");
        on = e != NULL && e[0] == '1';
    }
    if (on > 0 && iconId < 0x1000) {
        const char* map = gp != NULL ? gp->currentMapName : "-";
        if (strncmp(room, map, sizeof(room) - 1) != 0) {
            snprintf(room, sizeof(room), "%s", map);
            memset(seen, 0, sizeof(seen));
        }
        if (!(seen[iconId / 8] & (1u << (iconId % 8)))) {
            const GXTexObj* t = (const GXTexObj*)out;
            seen[iconId / 8] |= (unsigned char)(1u << (iconId % 8));
            printf("[icon tex] %s icon %u: %s %p %ux%u format %d (the game's %p)\n", room, iconId,
                   r ? "override" : "the game's", GXGetTexObjData(t), (unsigned)GXGetTexObjWidth(t),
                   (unsigned)GXGetTexObjHeight(t), (int)GXGetTexObjFmt(t), before);
            fflush(stdout);
        }
    }
    return r;
}

/* the Wardrobe's colours on the pick's faces (cosmetics.cpp recolours them by
 * their texels' address, as it does the game's icons) */
int portPlayAsFaceTextures(int chr, PortTexInfo* out, int max) {
    int k, n = 0;
    if (chr <= PORT_PLAY_AS_MARIO || chr >= portPickCount()) {
        return 0;
    }
    for (k = 0; k < PORT_PICK_FACES && n < max; k++) {
        const int i = facePath(chr, k) != NULL ? texture(facePath(chr, k)) : -1;
        if (i < 0) {
            continue;
        }
        out[n].data = sTex[i].data;
        out[n].width = sTex[i].w;
        out[n].height = sTex[i].h;
        out[n].format = GX_TF_RGBA8;
        out[n].tlut = NULL;
        out[n].tlutFormat = 0;
        out[n].tlutCount = 0;
        n++;
    }
    return n;
}

/* a folder's images (named as their texture's replacement, tex1_...) in the map-scoped texture set pattern */
static void mapTextures(const char* pattern, const char* folder) {
    const char* path;
    int i;
    for (i = 0; (path = portArtBuiltInIn(folder, i)) != NULL; i++) {
        unsigned int size = 0;
        const void* data = portArtAssetData(path, &size);
        if (data != NULL && strstr(path, "tex1_") != NULL) {
            portModsAddMapTexture(pattern, path, data, size);
        }
    }
}

void portLuigiFacesInit(void) {
    /* level-up's BP panel (battle_common.tpl image 51; 38 on the JP disc, the same data), in every map
     * while the option is on: mod_game_aurora.c names the map with "#luigi" then */
    mapTextures("*#luigi", "art/icons/luigi/ui/");
    mapTextures("*#luigi", "art/icons/luigi/ui_jp/");
    /* Peach's and Bowser's (their recipes' level-up panel), "#peach" / "#bowser" likewise */
    mapTextures("*#peach", "art/icons/peach/ui/");
    mapTextures("*#peach", "art/icons/peach/ui_jp/");
    mapTextures("*#bowser", "art/icons/bowser/ui/");
    mapTextures("*#bowser", "art/icons/bowser/ui_jp/");
    /* a character pack's lettering (its tabs/, Dolphin's names), "#cpk<n>" (docs/CHARACTER_PACKS.md) */
    portCharPacksInit();
    {
        int p, k;
        for (p = 0; p < portCharPackCount(); p++) {
            const char* rel;
            char pattern[24];
            snprintf(pattern, sizeof(pattern), "*#cpk%d", p);
            for (k = 0; (rel = portCharPackListed(p, "tabs/", k)) != NULL; k++) {
                size_t size = 0;
                void* data;
                if (strstr(rel, "tex1_") == NULL || (data = portCharPackRead(p, rel, 4u << 20, &size)) == NULL) {
                    continue;
                }
                portModsAddMapTexture(pattern, rel, data, size); /* (kept: the set reads it as it loads) */
            }
        }
    }
}

/* Peach's parasol (art/recipes/peach_parasol.recipe, docs/PLAY_AS.md): the cards the recipe made from
 * the disc onto her models, in the hammer drawings' places (luigi_model_pc.c). Any card missing: her
 * models keep Mario's hammer drawings, and she stands without it. */
void portPeachParasolInit(void) {
    enum { CARDS = 15 };
    PortArtImage cards[CARDS];
    SDL_Surface* conv[CARDS];
    int i, ok = 1;
    memset(cards, 0, sizeof(cards));
    memset(conv, 0, sizeof(conv));
    for (i = 0; i < CARDS && ok; i++) {
        char path[64];
        unsigned int size = 0;
        const void* png;
        SDL_Surface* s;
        if (i < 12) {
            snprintf(path, sizeof(path), "art/parasol/peach_%d_%d.png", 1 + i / 4, i % 4);
        } else {
            snprintf(path, sizeof(path), "art/parasol/peach_%d_open.png", 1 + (i - 12));
        }
        png = portArtAssetData(path, &size);
        s = png != NULL ? SDL_LoadPNG_IO(SDL_IOFromConstMem(png, size), true) : NULL;
        conv[i] = s != NULL ? SDL_ConvertSurface(s, SDL_PIXELFORMAT_RGBA32) : NULL;
        if (s != NULL) {
            SDL_DestroySurface(s);
        }
        if (conv[i] == NULL || conv[i]->pitch != conv[i]->w * 4) {
            SDL_Log("parasol: %s isn't there; Peach keeps the hammer", path);
            ok = 0;
            break;
        }
        cards[i].w = conv[i]->w;
        cards[i].h = conv[i]->h;
        cards[i].px = (uint8_t*)conv[i]->pixels;
    }
    if (ok) {
        portPlayAsHammerCards(PORT_PLAY_AS_PEACH, cards, CARDS);
    }
    for (i = 0; i < CARDS; i++) {
        if (conv[i] != NULL) {
            SDL_DestroySurface(conv[i]);
        }
    }
}
