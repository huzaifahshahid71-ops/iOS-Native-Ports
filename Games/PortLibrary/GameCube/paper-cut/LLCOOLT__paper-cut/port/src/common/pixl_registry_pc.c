/* Pixls v2: every Pixl's PixlDef (port/include/port/pixl.h), one file each (pixl_<name>_pc.c). */
#include "port/pixl.h"

extern const PixlDef gPixl_tippi, gPixl_thoreau, gPixl_boomer, gPixl_slim, gPixl_thudley, gPixl_carrie, gPixl_fleep,
    gPixl_cudge, gPixl_dottie, gPixl_barry, gPixl_dashell, gPixl_piccolo, gPixl_tiptron;

static const PixlDef* const kDefs[PIXL_COUNT] = {
    NULL,          &gPixl_tippi,  &gPixl_thoreau, &gPixl_boomer,  &gPixl_slim,    &gPixl_thudley, &gPixl_carrie,
    &gPixl_fleep,  &gPixl_cudge,  &gPixl_dottie,  &gPixl_barry,   &gPixl_dashell, &gPixl_piccolo, &gPixl_tiptron,
};

const PixlDef* pixlDef(int which) {
    const PixlDef* d = which > 0 && which < PIXL_COUNT ? kDefs[which] : NULL;
    return d != NULL && d->which == which ? d : NULL;
}
