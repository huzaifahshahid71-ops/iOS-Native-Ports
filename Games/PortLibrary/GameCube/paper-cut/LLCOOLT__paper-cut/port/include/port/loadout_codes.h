#ifndef PORT_LOADOUT_CODES_H
#define PORT_LOADOUT_CODES_H

/* Badge loadout codes ("loadout_codes", on by default): a badge loadout (port/include/port/gameplus.h's
 * portLoadout*) shared as a short code, or as a picture with Codes as pictures (port/settings/code_cards.h), and
 * someone's code loaded into a loadout, on the Badges page's loadouts page (port/src/aurora/badge_loadouts_aurora.c).
 * Aurora only. The codec: port/src/aurora/loadout_codes_aurora.c; the setting, the clipboard and the picture:
 * port/settings/features/loadout_codes.cpp.
 *
 *   PCBDG1:<base64url, no padding, of the bytes below>
 *
 *   [0]          the name's length n (0-23), then its n letters (ASCII, as Rename types them)
 *   then         the badges, two bytes each, high byte first:
 *                  0x0000-0x7FFF  an item id: the game's badges (0xF0-0x152: the same ids in the US, JP and EU
 *                                 releases), the Paper Cut badge set's (0x160-0x16B) and Paper Mario 64's
 *                                 (0x19C-0x19F, 0x1A0-0x1AF), ids that never change meaning (port/battlex.h)
 *                  0x8000 | a, b  a fused badge (the badge builder's), as its two badges a and b: a fused badge's
 *                                 own id is a save slot whose pair is that save's, so it travels as the pair
 *                The badge maker's badges are each player's own making: they stay out of a code.
 *   last 2       Fletcher-16 of everything before it (a mistyped code is refused, never half loaded)
 *
 * The 1 after PCBDG is the format's version: a later format takes a new number, and a code with a number this
 * build doesn't know is refused with "from a newer Paper Cut". Codes are at most PORT_LOADOUT_CODE_MAX letters
 * (64 badges with a long name are about 230). */

#ifdef __cplusplus
extern "C" {
#endif

#define PORT_LOADOUT_CODE_MAX 300 /* (the text page's most) */
/* the letters a code is made of: the text page's grid when one is typed */
#define PORT_LOADOUT_CODE_CHARS "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789-_:"

/* the setting on (loadout_codes.cpp) */
int portLoadoutCodesOn(void);

/* loadout set's code into out (size): its length, 0 when there's nothing to share (an empty loadout, or only badge
 * maker badges); *leftOut how many badges stayed out (the badge maker's) */
int portLoadoutCodeMake(int set, char* out, int size, int* leftOut);

/* the code copied to the clipboard, and with Codes as pictures on, its picture opened as a page of the Start menu
 * (loadout_codes.cpp): 1 when the picture's page opened */
int portLoadoutCodeShare(const char* code);

enum {
    PORT_LCODE_OK = 0,
    PORT_LCODE_BAD,     /* not a badge loadout code (or mistyped) */
    PORT_LCODE_NEWER,   /* a code of a later format */
    PORT_LCODE_NO_GAME, /* no file being played */
};

/* a badge of a loaded code that isn't in Mario's bag: a badge (b 0), or a fused badge's two (no fused badge of that
 * pair in this save); count: how many of it */
typedef struct PortLoadoutMissing {
    short a, b;
    int count;
} PortLoadoutMissing;

/* code put in place as loadout set (its name the code's): PORT_LCODE_*; *loaded the badges it holds now, missing
 * (at most maxMissing kinds, *missingKinds of them; *missingTotal every copy) what Mario's bag hasn't. The loadout
 * keeps the badges Mario doesn't own yet (worn once he has them), but not a fused pair this save hasn't made. */
int portLoadoutCodeLoad(int set, const char* code, int* loaded, PortLoadoutMissing* missing, int maxMissing,
                        int* missingKinds, int* missingTotal);

/* a missing badge's line, in the game's encoding ("Power Bounce", "Power Bounce x2", "Charge + Close Call") */
void portLoadoutMissingLine(const PortLoadoutMissing* m, char* out, int size);

#ifdef __cplusplus
}
#endif

#endif
