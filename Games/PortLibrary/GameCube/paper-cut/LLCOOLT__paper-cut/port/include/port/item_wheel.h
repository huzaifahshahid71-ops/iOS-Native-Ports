#ifndef PORT_ITEM_WHEEL_H
#define PORT_ITEM_WHEEL_H

/* The item wheel ("item_wheel", Controls; port/settings/features/item_wheel.cpp draws it, the game side is
 * port/src/common/item_wheel_pc.c). Modelled on the partner wheel (port/include/port/gameplus.h): hold the
 * game's R in the field (a controller's right trigger, the keyboard's 3, the touch controls' R button) or
 * the Item wheel binding (I) for about a quarter of a second and a ring of the field items in the bag opens
 * round the picture's middle. Point at one with the stick (the touch stick, the movement keys), the mouse or a
 * finger, then let go: the item is used as the Start menu's Items list uses it (on Mario, or on the partner
 * out when Mario's HP is full and the partner's isn't). A or a click (a tap) on one uses it at once; B closes
 * the ring. The choice goes into the controller's input as the second screen's item tap (port/include/port/
 * companion.h), so online play and replays carry it like any input, and the field applies it where the Start
 * menu could open. */

#ifdef __cplusplus
extern "C" {
#endif

#define PORT_ITEM_WHEEL_MAX 12 /* the ring's slots (distinct items; the bag holds at most 20) */

typedef struct PortItemWheelEntry {
    int id;    /* the item (ItemType) */
    int index; /* its first place in the bag (pouch heldItems) */
    int count; /* how many of it the bag has */
} PortItemWheelEntry;

/* DEMOPad.c, after the partner wheel's: player 1's R (and the binding) held opens it; while it is open the
 * stick points (not Mario's walk), and R, A and B are the wheel's, not the game's. */
struct PADStatus;
void portItemWheelPad(struct PADStatus* pads);

/* The ring now: 0 when it isn't open; else its entries (up to max), the one pointed at (*choice, -1 none) and
 * who it would be used on (*target: 0 Mario, 1 the partner out). */
int portItemWheelState(PortItemWheelEntry* out, int max, int* count, int* choice, int* target);
/* An entry's item name, UTF-8 (the game's own text, in the game's language). */
void portItemWheelName(int id, char* out, int size);
/* The partner out's name, UTF-8 ("" with none). */
void portItemWheelPartnerName(char* out, int size);
/* The mouse or a finger over slot (0 at the top, round to the right), or -1 off the ring; use: a click or tap
 * on it (used at once). */
void portItemWheelPoint(int slot, int use);
/* An item's name in the game's own text and encoding (the JP release's table has it in place). */
const char* portItemNameText(int id);
/* An item's icon (the game's icon id, as its lists draw it), -1 for none */
int portItemIcon(int id);
/* Why it couldn't open (English, for portTr), or NULL: said once a hold. NULL too where R is another's (a
 * battle, a menu or a choice up, not in the game): a hold there was never meant for the wheel. */
const char* portItemWheelWhyNot(void);
/* tests (flows_pc.c's "slot:K"): slot K's middle as a fraction of the window while the ring is drawn, else 0 */
int portItemWheelSlotAt(int slot, float* fx, float* fy);

#ifdef __cplusplus
}
#endif

#endif
