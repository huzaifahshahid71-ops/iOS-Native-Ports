/* The remake's 2D layouts on the headless build (port/include/port/remake_layout.h): no remake folder is read there,
 * so every layout is missing and the remake look's UI choice is off; the common remake_fx_*_pc.c hooks then leave the
 * game's own drawing alone. */
#include "port/remake_layout.h"

#include <stddef.h>

int portRemakeUiChosen(void) { return 0; }

const PortRemakeLayout* portRemakeLayout(const char* rel) {
    (void)rel;
    return NULL;
}
int portRemakeLayoutBone(const PortRemakeLayout* l, const char* bone, float* x, float* y) {
    (void)l; (void)bone; (void)x; (void)y;
    return 0;
}
int portRemakeLayoutScale(const PortRemakeLayout* l, const char* bone, float* sx, float* sy) {
    (void)l; (void)bone; (void)sx; (void)sy;
    return 0;
}
int portRemakeLayoutBox(const PortRemakeLayout* l, const char* bone, float* x0, float* y0, float* x1, float* y1) {
    (void)l; (void)bone; (void)x0; (void)y0; (void)x1; (void)y1;
    return 0;
}
int portRemakeLayoutAnim(const PortRemakeLayout* l, const char* anim, const char* bone, int value, float frame,
                         float* out) {
    (void)l; (void)anim; (void)bone; (void)value; (void)frame; (void)out;
    return 0;
}
int portRemakeLayoutParam(const PortRemakeLayout* l, const char* material, const char* param, float* out, int n) {
    (void)l; (void)material; (void)param; (void)out; (void)n;
    return 0;
}
int portRemakeLayoutMatAnim(const PortRemakeLayout* l, const char* anim, const char* material, const char* param,
                            int component, float frame, float* out) {
    (void)l; (void)anim; (void)material; (void)param; (void)component; (void)frame; (void)out;
    return 0;
}
int portRemakeLayoutMatAnimFrames(const PortRemakeLayout* l, const char* anim) {
    (void)l; (void)anim;
    return -1;
}
int portRemakeLayoutAnimFrames(const PortRemakeLayout* l, const char* anim) {
    (void)l; (void)anim;
    return -1;
}
