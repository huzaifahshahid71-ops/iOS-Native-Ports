#ifndef PORT_WHEEL_OPTIONS_H
#define PORT_WHEEL_OPTIONS_H
/* Options on the quick wheels and the prompts beside them (the Options window: port/include/port/pou.h). While
 * the item wheel or the partner wheel is open a small prompt (portPouPrompt) stands in the picture's lower left
 * corner, clear of the ring and of the touch controls; the game's Y (a button neither wheel uses: the item wheel
 * has the stick, R, Z, A and B, the partner wheel the stick and X), a click or a tap on the prompt closes the
 * wheel, choosing nothing, and opens the wheel's Options. The same button and prompt serve a paper echo Mario
 * stands by (echoes_aurora.c) and a co-op ping being aimed or just placed (ping_pc.c). Y is kept from the game
 * until it is let go. */
#ifdef __cplusplus
extern "C" {
#endif

struct PADStatus;

/* item_wheel.cpp: the prompt posted for the UI kit group (a wheel's own), drawn with it; hit: its box in window
 * points for a click or a tap (left, top, right, bottom); 0 before there is a window */
int portWheelOptionsPrompt(const char* group, float hit[4]);
/* item_wheel_pc.c: a click or a tap on the item wheel's prompt (taken at the next pad read) */
void portItemWheelOptions(void);
/* partner_wheel_pc.c, from the item wheel's pad read (DEMOPad.c, right after the partner wheel's own): the wheel
 * player's Y while the partner wheel is open is counted here and kept from the game until it is let go */
void portPartnerWheelOptionsPad(struct PADStatus* pads);
extern volatile int gPortPartnerWheelOptionsPresses;
/* partner_wheel.cpp, tests: the middle of the partner wheel's prompt as a window fraction while it is drawn */
int portPartnerWheelOptionsAt(float* fx, float* fy);

#ifdef __cplusplus
}
#endif
#endif
