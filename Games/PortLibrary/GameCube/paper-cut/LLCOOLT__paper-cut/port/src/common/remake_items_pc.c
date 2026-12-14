/* Remake models: every field item (icondrv.c's world icons that are an item's picture: coins, hearts, flowers,
 * items, badges, Star Pieces, Shine Sprites, keys ...) drawn as the remake's own 3D item model, where the GameCube
 * draws a camera-facing picture.
 *
 * Which model, as the remake's item model table gives each item's: models of its own for the coin, the heart and
 * the flower (item/Item_Coin and its two: rows "#item_coin/heart/flower" in remake_3d_chars_c3.inc), the Skull Gem
 * and the Superbombomb; the Crystal Stars' model is the effect's (eff_starstone, remake_3d_fx.inc's prop rows); its
 * two Pianta coin models are for items the GameCube hasn't (its one Pianta token is the card there too). Every other
 * item lies in the field as the remake's common item model, a paper card whose picture slot is a stand-in the
 * remake fills with that item's icon (row "#item_common"; the picture here is the icon's own frame, which the
 * Remake icons set replaces with the remake's). No item is ever drawn as another's model; an icon no item uses,
 * or a row whose model isn't in the folder, keeps the GameCube picture (logged).
 *
 * Its size: what shows of it as tall as what shows of the GameCube picture (the picture's drawn texels, alpha at
 * the icon's 0x80 test, not its frame; the model's drawn shapes at rest, a card's cut to its picture's opaque rows),
 * standing where the picture's drawn part stands. Sized by the frame, as at first, the coin drew about twice the
 * GameCube coin's size.
 *
 * Each icon's pick is logged once with TTYD_REMAKE_MODEL_LOG=1: "[remake3d] item <name> icon 0x.. -> <model>". */
#include "port/remake_3d.h"
#include "port/bg_write.h" /* (portLogFlushSoon: the log's lines out at most every 50 ms) */
#include "port/remake_look.h"
#include "port/remake_names.h" /* rtNameKey: the log names the remake model by its key */
#include "port/cosmetics.h" /* PortTexInfo */
#include "port/paper_box.h"
#include "../../settings/hd/remake_3d_internal.h"

#include <dolphin/mtx.h>
#include <dolphin/vi.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "data/item_data.h"
#include "icon_ids.h"
#include "port/battlex.h" /* PORT_ITEM_TABLE_SIZE */
#include "port/remake_icons.h" /* portRemakeIconPickBin */

#define ITEM_ICON_MAX 0x1000 /* icon ids looked after (the game's and the port's own items' icons are below) */

/* per icon id: 0 not looked at, 1 no item's, 2 an item's; the first item using it (for the log); logged yet */
static unsigned char sIconKind[ITEM_ICON_MAX];
static short sIconItem[ITEM_ICON_MAX];
static unsigned char sIconLogged[ITEM_ICON_MAX];

static void iconTable(void) {
    static int made;
    int i;
    if (made) {
        return;
    }
    made = 1;
    memset(sIconKind, 1, sizeof sIconKind);
    for (i = 1; i < PORT_ITEM_TABLE_SIZE; i++) {
        const unsigned icon = itemDataTable[i].icon_id;
        if (icon != 0 && icon < ITEM_ICON_MAX && sIconKind[icon] != 2) {
            sIconKind[icon] = 2;
            sIconItem[icon] = (short)i;
        }
    }
}

static int logOn(void) {
    static int on = -1;
    if (on < 0) {
        const char* e = getenv("TTYD_REMAKE_MODEL_LOG");
        on = e != NULL && e[0] != '\0' && e[0] != '0';
    }
    return on;
}

static const char* itemName(unsigned iconId) {
    const char* n = itemDataTable[sIconItem[iconId]].name;
    return n != NULL ? n : "?";
}

/* the drawn rows of an icon frame's texture (texels at alpha 0x80, the icon draw's test): 1 and the first row and
 * one past the last, as fractions of its height from the top; 0 none or not readable. Cached by texel pointer. */
static int pictureRows(const PortTexInfo* tex, float* top, float* bottom) {
    enum { kCache = 64 };
    static struct {
        const void* data;
        float top, bottom;
        int ok;
    } cache[kCache];
    static int next;
    PortBoxTex t;
    int i, x, y, first = -1, last = -1;
    if (tex == NULL || tex->data == NULL || tex->width <= 0 || tex->height <= 0) {
        return 0;
    }
    for (i = 0; i < kCache; i++) {
        if (cache[i].data == tex->data) {
            *top = cache[i].top;
            *bottom = cache[i].bottom;
            return cache[i].ok;
        }
    }
    memset(&t, 0, sizeof t);
    t.hasTex = 1;
    t.data = (const u8*)tex->data;
    t.width = tex->width;
    t.height = tex->height;
    t.format = tex->format;
    t.tlut = (const u8*)tex->tlut;
    t.tlutFormat = tex->tlutFormat;
    t.tlutCount = tex->tlutCount;
    for (y = 0; y < t.height; y++) {
        for (x = 0; x < t.width; x++) {
            if (portBoxTexelAlpha(&t, x, y) >= 0x80) {
                first = first < 0 ? y : first;
                last = y;
                break;
            }
        }
    }
    i = next;
    next = (next + 1) % kCache;
    cache[i].data = tex->data;
    cache[i].ok = first >= 0;
    cache[i].top = first >= 0 ? (float)first / (float)t.height : 0.0f;
    cache[i].bottom = first >= 0 ? (float)(last + 1) / (float)t.height : 1.0f;
    *top = cache[i].top;
    *bottom = cache[i].bottom;
    return cache[i].ok;
}

int portRemakeItemDraw(unsigned iconId, const float* pos, float scale, float frameH, const struct PortTexInfo* tex,
                       const void* texObj, float yawDeg, unsigned char alpha, float (*view)[4]) {
    const char* row;
    const char* model;
    float full, lo, hi, top = 0.0f, bottom = 1.0f, artLo, artH, k;
    int common, drawn, measured;
    Mtx m;
    unsigned char tint[4] = {0xFF, 0xFF, 0xFF, 0xFF};
    if (view == NULL || pos == NULL || !portRemakeModelsOn() || !portRemakeLookPart(PORT_RM_ITEMS)) {
        return 0;
    }
    iconTable();
    if (portRemakeIconPickBin(iconId) >= 0) {
        /* (a remake icon's per-item pick: its item's own icon decides the model; the card shows the pick's picture,
           texObj, which portIconTexOverride already gave it) */
        iconId = (unsigned)portRemakeIconPickBin(iconId);
    }
    if (iconId >= ITEM_ICON_MAX || sIconKind[iconId] != 2) {
        return 0; /* (not an item's picture: the GameCube's) */
    }
    /* the coin, heart and flower by their field icons; the Skull Gem and the Superbombomb (key items, one icon each)
     * by the item's name; the rest the card */
    row = iconId == ICON_18B                                    ? "#item_coin"
          : iconId == ICON_189                                  ? "#item_heart"
          : iconId == ICON_18A                                  ? "#item_flower"
          : strcmp(itemName(iconId), "in_skull_jewel") == 0     ? "#item_skulljewel"
          : strcmp(itemName(iconId), "in_ichikorori_ball") == 0 ? "#item_ichikoro"
                                                                : "#item_common";
    common = strcmp(row, "#item_common") == 0;
    model = portRemake3dRowModel(row);
    if (model == NULL || (common && texObj == NULL) || !portRemake3dItemBox(row, &full, &lo, &hi)) {
        if (logOn() && !sIconLogged[iconId]) {
            sIconLogged[iconId] = 1;
            printf("[remake3d] item %s icon 0x%x -> GameCube picture (%s)\n", itemName(iconId), iconId,
                   model == NULL                 ? "no row"
                   : common && texObj == NULL ? "no picture for the card"
                                              : "the remake model isn't in the folder");
            portLogFlushSoon();
        }
        return 0;
    }
    /* the GameCube picture's drawn part: the card takes the whole frame (its picture is the frame's own), the
     * coin, heart and flower their drawn texels */
    measured = !common && pictureRows(tex, &top, &bottom);
    artLo = common ? 0.0f : frameH * (1.0f - bottom);
    artH = common ? frameH : frameH * (bottom - top);
    if (logOn() && !sIconLogged[iconId]) {
        char mk[20];
        const char* leaf = strrchr(model, '/') != NULL ? strrchr(model, '/') + 1 : model;
        sIconLogged[iconId] = 1;
        printf("[remake3d] item %s icon 0x%x -> %.*s%s (%s; GameCube %.1f tall from %.1f up, %s; model %.2f..%.2f of "
               "%.2f)\n",
               itemName(iconId), iconId, (int)(leaf - model), model, rtNameHasKey(leaf) ? leaf : rtNameKey(leaf, mk),
               common ? "its icon on the remake's card" : "its own model",
               (double)artH, (double)artLo, common ? "the whole frame" : measured ? "its drawn texels" : "the frame",
               (double)lo, (double)hi, (double)full);
        portLogFlushSoon();
    }
    /* portRemake3dCharDraw sizes the model by gcH / full: its lo..hi to artH, lo standing at artLo */
    k = artH / (hi - lo);
    tint[3] = alpha;
    PSMTXTrans(m, pos[0], pos[1] + (artLo - lo * k) * scale, pos[2]);
    portRemake3dItemAlbedo(common ? texObj : NULL);
    portRemake3dItemPicture(common ? tex : NULL);
    portRemake3dItemDrawing(1); /* (the deferred path: its stencil-shadow records are an item's) */
    drawn = portRemake3dCharDraw(row, "C1", (float)VIGetRetraceCount(), m, view, k * full, yawDeg, scale, tint);
    portRemake3dItemDrawing(0);
    portRemake3dItemAlbedo(NULL);
    portRemake3dItemPicture(NULL);
    return drawn;
}
