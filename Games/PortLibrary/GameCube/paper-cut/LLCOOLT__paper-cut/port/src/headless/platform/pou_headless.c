/* The Options window on the headless build (port/include/port/pou.h): the window and the things' own boxes are
 * Aurora's (port/src/aurora/pou_aurora.c), so no window is ever up here and nothing is offered. */
#include "port/pou.h"
#include <dolphin/pad.h>

void portPouOpen(const char* title, const PortPouRow* rows, int count) {
    (void)title;
    (void)rows;
    (void)count;
}

int portPouOpenFor(const char* feature) {
    (void)feature;
    return 0;
}

int portPouShowing(void) {
    return 0;
}

void portPouFrame(void) {}

const char* portPouPrompt(void) {
    return "";
}

int portPouOffer(const char* feature, float x, float y, float w, float h, int button) {
    (void)feature;
    (void)x;
    (void)y;
    (void)w;
    (void)h;
    (void)button;
    return 0;
}

void portPouOfferPoints(const char* feature, float left, float top, float right, float bottom) {
    (void)feature;
    (void)left;
    (void)top;
    (void)right;
    (void)bottom;
}

int portPouBoxTap(const char* id, float x, float y, float w, float h) {
    (void)id;
    (void)x;
    (void)y;
    (void)w;
    (void)h;
    return 0;
}

int portPouPointerDown(float wx, float wy, int finger) {
    (void)wx;
    (void)wy;
    (void)finger;
    return 0;
}

void portPouPad(PADStatus* pads) {
    (void)pads;
}
