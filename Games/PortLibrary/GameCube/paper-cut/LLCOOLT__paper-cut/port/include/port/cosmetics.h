#ifndef PORT_COSMETICS_H
#define PORT_COSMETICS_H

/* Cosmetics (port/settings/features/cosmetics.cpp): Mario's, the partners' and
 * the status bar's colours, recoloured as their textures are drawn (Aurora's
 * texture replacement, by the texels' address). Only read here: the game's
 * memory is never written, so it plays out the same. */

#ifdef __cplusplus
extern "C" {
#endif

/* One texture as the game has it in memory: its texels (GX layout,
 * big-endian), size and GX format, and a colour-indexed one's palette. */
typedef struct PortTexInfo {
    const void* data;
    int width, height;
    int format;
    const void* tlut; /* NULL: not colour-indexed */
    int tlutFormat;
    int tlutCount;
    int mipmap; /* more levels than the first (an animation file's textures only: the others leave it) */
} PortTexInfo;

/* The animation driver's loaded texture file named file ("a/a_mario-"): up
 * to max of its textures; 0 when it isn't loaded (src/driver/animdrv.c). */
int portAnimTextures(const char* file, PortTexInfo* out, int max);
/* The same for the driver's texture file slot slot, whatever its name: 0
 * when the slot is empty, -1 past the last slot (the partners' textures are
 * looked for in every file loaded). */
int portAnimTexturesAt(int slot, PortTexInfo* out, int max);
/* The status bar's and menus' icons' textures (part: the banners 0 HP, 1 FP,
 * 2 Star Power; the faces 3 Mario's, 4 Goombella's, 5 Koops's, 6 Bobbery's,
 * 7 Flurrie's, 8 Vivian's, 9 Ms. Mowz's; the menus' partner pictures 10
 * Goombella's, 11 Koops's, 12 Bobbery's, 13 Flurrie's, 14 Vivian's, 15 Ms.
 * Mowz's), each frame's, once icon.tpl and icon.bin are in, else 0
 * (src/driver/icondrv.c). */
int portHudIconTextures(int part, PortTexInfo* out, int max);
/* An icon's (an item's icon_id) first frame's texture: 1, or 0 before icon.tpl and icon.bin are in. */
int portIconTexture(int icon, PortTexInfo* out);
/* The Play as pick chr's faces (Luigi's, Peach's, Bowser's: the status bar's
 * face, the menus' head and emblem; port/src/aurora/luigi_faces_aurora.c),
 * made once asked for: up to max, 0 for Mario or none made. */
int portPlayAsFaceTextures(int chr, PortTexInfo* out, int max);

/* The Start menu's Wardrobe (port/src/aurora/wardrobe_aurora.c): the slots
 * (0 Mario's cap and shirt, 1 his overalls, 2 Goombella's hair, 3-5 the HP,
 * FP and Star Power banners, 6 and 7 Koops's shell and hoodie, 8 Flurrie's
 * hair, 9 Bobbery's body, 10 Ms. Mowz's mask, 11 Vivian's body, 12
 * Goombella's helmet, 13 Flurrie's dress, 14 Bobbery's fuse, 15 Vivian's
 * hat, 16 her hair, 17 Ms. Mowz's cape, 18 the menus (the Start menu's pages);
 * Yoshi's colour is the game's own, pouchGetPartyColor; the outline slots, one for each character, colour the
 * ink line round their parts), their labels and notes (English, for
 * portTrGame), the colour chosen (0 the game's own, then the named ones, the
 * last the slot's custom one; an outline also has Auto, PORT_COSMETIC_AUTO, its default: a darker shade of that
 * part it borders, each stretch of the line, as the game's own line is of that part's own colour; the game's own while none is recoloured) and stepped (dir -1 or 1, wrapping; saved),
 * a colour's name, and the slot's colour now as 0xRRGGBB (the game's own
 * an approximation). The looks: 0 the game's own, then Luigi, Wario,
 * Waluigi and Fire Mario (his cap and overalls), the one he has now (-1:
 * none of them) and putting one on (saved). */
enum { PORT_COSMETIC_CAP, PORT_COSMETIC_OVERALLS, PORT_COSMETIC_PARTNER, PORT_COSMETIC_HUD_HP, PORT_COSMETIC_HUD_FP,
       PORT_COSMETIC_HUD_SP, PORT_COSMETIC_KOOPS_SHELL, PORT_COSMETIC_KOOPS_HOODIE, PORT_COSMETIC_FLURRIE_HAIR,
       PORT_COSMETIC_BOBBERY_BODY, PORT_COSMETIC_MOWZ_MASK, PORT_COSMETIC_VIVIAN, PORT_COSMETIC_GOOMBELLA_HELMET,
       PORT_COSMETIC_FLURRIE_DRESS, PORT_COSMETIC_BOBBERY_FUSE, PORT_COSMETIC_VIVIAN_HAT, PORT_COSMETIC_VIVIAN_HAIR,
       PORT_COSMETIC_MOWZ_CAPE, PORT_COSMETIC_HUD_MENU,
       /* who Play as picks (docs/PLAY_AS.md), each their own, saved apart from
        * Mario's: Luigi's cap and shirt and overalls; Peach's dress, crown,
        * hair, gloves, earrings and shoes; Bowser's shell, hair, skin, horns
        * and spikes, and bracelets */
       PORT_COSMETIC_LUIGI_CAP, PORT_COSMETIC_LUIGI_OVERALLS, PORT_COSMETIC_PEACH_DRESS, PORT_COSMETIC_PEACH_CROWN,
       PORT_COSMETIC_PEACH_HAIR, PORT_COSMETIC_PEACH_GLOVES, PORT_COSMETIC_PEACH_EARRINGS, PORT_COSMETIC_PEACH_SHOES,
       PORT_COSMETIC_BOWSER_SHELL, PORT_COSMETIC_BOWSER_HAIR, PORT_COSMETIC_BOWSER_SKIN, PORT_COSMETIC_BOWSER_SPIKES,
       PORT_COSMETIC_BOWSER_BRACELETS,
       /* the outline: the ink line round every part of one character, one colour each (0 the game's own) */
       PORT_COSMETIC_MARIO_OUTLINE, PORT_COSMETIC_LUIGI_OUTLINE, PORT_COSMETIC_PEACH_OUTLINE,
       PORT_COSMETIC_BOWSER_OUTLINE, PORT_COSMETIC_GOOMBELLA_OUTLINE, PORT_COSMETIC_KOOPS_OUTLINE,
       PORT_COSMETIC_FLURRIE_OUTLINE, PORT_COSMETIC_VIVIAN_OUTLINE, PORT_COSMETIC_BOBBERY_OUTLINE,
       PORT_COSMETIC_MOWZ_OUTLINE, PORT_COSMETIC_YOSHI_OUTLINE,
       /* Flurrie's jewelry: her necklace, earrings and bracelets (after the outlines: slot numbers travel online) */
       PORT_COSMETIC_FLURRIE_JEWELRY };
#define PORT_COSMETIC_AUTO 15 /* an outline's Auto choice (portCosmeticsChoice) */
/* an outline's colour on Auto as TexColours gives it: this bit over its one colour (the main part's shade): each
 * stretch of the line takes the shade of the part it borders, portCosmeticsAutoInk */
#define PORT_COSMETIC_INK_AUTO 0x1000000
int portCosmeticsSlotCount(void);
/* whose a slot is: the Play as pick (0 Mario .. 3 Bowser) it dresses, or -1
 * (a partner's, the status bar's, the menus') */
int portCosmeticsSlotPick(int slot);
const char* portCosmeticsSlotLabel(int slot);
const char* portCosmeticsSlotNote(int slot);
int portCosmeticsChoice(int slot);
void portCosmeticsStep(int slot, int dir);
const char* portCosmeticsColourName(int colour);
unsigned portCosmeticsSlotRgb(int slot);
/* the Start menu's colour picker (port/src/aurora/pause_picker_aurora.c): the slot's own colour set
 * (its _rgb key) and the slot set to it (Custom), saved */
void portCosmeticsSetRgb(int slot, unsigned rgb);
/* (the looks are the Play as pick's: Mario's, or Luigi's as his brother,
 * Wario, Waluigi, Fire Luigi and Mr. L; none for Peach and Bowser) */
int portCosmeticsLookCount(void);
const char* portCosmeticsLookName(int look);
int portCosmeticsLook(void);
void portCosmeticsSetLook(int look);
/* the same for whom (a PORT_PLAY_AS_*: Luigi's while player 2 plays him in Brothers mode, Mario picked) */
int portCosmeticsLookCountOf(int who);
const char* portCosmeticsLookNameOf(int who, int look);
int portCosmeticsLookOf(int who);
void portCosmeticsSetLookOf(int who, int look);
/* The status bar's and menus' themes (0 the game's own, then Night, Forest,
 * Ocean, Candy and High contrast): how many, a name (English, for
 * portTrGame), the one on, stepping it (saved), and whether a slot shows its
 * theme's colour (its own is the game's). A slot of the status bar or the
 * menus with no colour of its own takes the theme's. */
int portCosmeticsThemeCount(void);
const char* portCosmeticsThemeName(int theme);
int portCosmeticsTheme(void);
void portCosmeticsStepTheme(int dir);
int portCosmeticsSlotThemed(int slot);
/* The Wardrobe's saved looks (port/include/port/wardrobe_looks.h): a slot's own (Custom) colour as kept
 * (-1 none yet); a slot's choice and own colour (rgb -1: kept as is) and the theme put back, not saved
 * (the caller saves once, portSettingsSave). */
int portCosmeticsSlotOwnRgb(int slot);
void portCosmeticsSetSlot(int slot, int choice, int rgb);
void portCosmeticsSetTheme(int theme);
/* The Start menu pages' three shades (deep, middle, light; 0xRRGGBB) in the
 * menus' colour, or 0: the game's own (src/window/win_root.c's winBgGX). */
int portCosmeticsMenuShades(unsigned* rgb);

/* Other players' colours (0.6.0, docs/ONLINE_COLOURS.md): a look is a player's list of (slot, colour) for every
 * slot that isn't the game's own, the status bar's and the menus' left out (those stay each player's).
 * LookWrite: this player's, as the message's entries (slot, r, g, b each; the bytes written, at most cap).
 * LookHeard: player's (1-4) entries as they came (n bytes; n < 0: that player forgotten); a slot not known
 * here is skipped. Online play (port/src/common/statesync_modes_pc.inc's M_LOOK) carries them.
 * With "Show other players' colours" (cosmetic_others) off, or nothing heard from a player, the characters
 * they play are drawn in the game's own colours. */
#define PORT_COSMETIC_LOOK_MAX 64 /* entries in a message */
int portCosmeticsLookWrite(unsigned char* out, int cap);
void portCosmeticsLookHeard(int player, const unsigned char* p, int n);
/* how many different looks of player's came so far and are on the picture (each change is one; tests wait on
 * it: wait_peer look=P,N) */
int portCosmeticsLookTaken(int player);
/* playing together online: the other player (1-4) who plays slot's character on this screen, whose colours it
 * shows there (the Wardrobe says so on its rows); 0 when it is this player's own, or nobody else's.
 * OthersShown: "Show other players' colours" is on. */
int portCosmeticsSlotPlayer(int slot);
int portCosmeticsOthersShown(void);
/* Another player's character drawn beside this player's own of the same kind (their ghost outside co-op,
 * statesync_ghost_pc.c): between Begin and End its textures are that player's (pick: their Play as pick), as
 * copies recoloured for them. WornTex: the texels to draw for data while one is worn (src/driver/animdrv.c);
 * data itself otherwise. */
void portCosmeticsWearBegin(int player, int pick);
void portCosmeticsWearEnd(void);
const void* portCosmeticsWornTex(const void* data);
/* The remake's models (port/src/common/remake_3d_pc.c): AnyRecoloured, something of the game's is drawn in other
 * colours now (this player's Wardrobe, other players' colours, a ghost's worn ones); TexRecoloured, the texture with
 * texels data is (recoloured where it is, or worn as a copy now). */
int portCosmeticsAnyRecoloured(void);
int portCosmeticsTexRecoloured(const void* data);
/* TexColours: the same texture's Wardrobe colours, for the remake's model to wear (port/settings/hd/remake_tint.cpp):
 * each slot (PORT_COSMETIC_*) it is recoloured in, as 0xRRGGBB into rgb[slot] (slots below n; the others left as
 * they are), from this player's Wardrobe, a co-op owner's look or a worn ghost's; 1 if it is recoloured, else 0. */
int portCosmeticsTexColours(const void* data, int* rgb, int n);
/* AutoInk: an outline's Auto line beside a part (slot part) in colour rgb (0xRRGGBB): the part's shade, as the game's
 * line is of the part's own colour; -1 for a slot that isn't one. */
int portCosmeticsAutoInk(int outlineSlot, int part, int rgb);
/* SlotPart: the GameCube part slot recolours, as its region (the remake's generic tint, for a model or slot with no
 * rule of its own): v[0..10] hue, half, soft, satMin, lMin, lMax, ref h, s, l, satMax, grey (1 or 0); 0 if no
 * model's part has that slot (an outline, the status bar's, the menus'). */
#define PORT_COSMETIC_PART_N 11
int portCosmeticsSlotPart(int slot, float* v);

#ifdef __cplusplus
}
#endif

#endif
