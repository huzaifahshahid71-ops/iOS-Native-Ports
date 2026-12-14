/* The remake look's quality tiers as one table (port/src/common/remake_tiers_pc.c): what each tier draws and at
 * what cost, on a phone and elsewhere, and how a hot phone steps down. Pure (no settings, no GPU), so
 * tests/port/remake_tier_test.c checks it and $TTYD_REMAKE_TIERCHECK=1 prints it (remake_perf.cpp).
 *
 * The remake look is all or nothing: every tier draws every part of it (remake textures, the
 * soft contact shade, rim light, grading, background blur, bloom, ambient effects, the sun shadow). A tier only changes what each
 * part costs: texture size and filtering, the number of lamps, the shade's / blur's / rim's samples per pixel,
 * bloom's taps, the sun shadow's map size and taps, and on phones the internal resolution. */
#ifndef PORT_REMAKE_TIERS_H
#define PORT_REMAKE_TIERS_H

#ifdef __cplusplus
extern "C" {
#endif

enum { PORT_REMAKE_HIGH = 0, PORT_REMAKE_BALANCED = 1, PORT_REMAKE_LIGHT = 2 };

/* how a hot device steps down (port/include/port/thermal.h): 0 none, 1 one tier lighter (Auto's tier, the phone's
 * resolution, no in-between frames), 2 also the battery saver's undrawn frames (30 a second, half resolution) */
enum { PORT_THERMAL_STEP_NONE = 0, PORT_THERMAL_STEP_LIGHTER = 1, PORT_THERMAL_STEP_SAVER = 2 };

typedef struct PortRemakeTierPlan {
    /* the parts drawn: 1 each at every tier (all or nothing) */
    int textures, contactShade, rim, grading, backgroundBlur, bloom, ambientFx, sunShadow;
    /* the costs */
    int texCap;        /* the largest remake texture side kept */
    int aniso;         /* 0 GX_ANISO_1, 1 GX_ANISO_2, 2 GX_ANISO_4 */
    int lampCap;       /* lamps lighting the room at once */
    int aoSamples;     /* the contact shade's rays per pixel */
    int dofTaps;       /* the background blur's taps per blurred pixel */
    int rimTaps;       /* the rim light's depth taps per pixel */
    float bloomRadius; /* 2.5: 18 full-frame taps; 1.5: 7 */
    /* the real-time sun shadow (no pass draws it now): a cascade's map side in texels (at most the room's own
     * /depthShadow/shadowMapSizeSet, 2^11 in most), cascades (at most the room's, 2) and comparison taps a pixel */
    int sunMap, sunCascades, sunTaps;
    /* a phone's internal resolution with the Resolution setting on Auto: at most this many 480-line multiples
     * (0: the screen's own) */
    float phoneResCap;
} PortRemakeTierPlan;

/* the tier in use: setting 0 Auto, 1 High, 2 Balanced, 3 Light. Auto is High on a desktop, Balanced on a phone,
 * Light on low-memory graphics or memory running short (memLight); a hot device (thermalStep >= 1) takes Auto one
 * tier lighter. A tier picked by hand stays. */
int portRemakeTierPick(int setting, int phone, int lowMemGfx, int memLight, int thermalStep);
/* the tier's table (tier 0-2) */
void portRemakeTierPlan(int tier, int phone, PortRemakeTierPlan* out);
/* a phone's internal resolution (480-line multiples) for the Resolution setting `resolution` (0 Auto: the screen's
 * own, windowLines lines tall), the tier, the thermal step and the remake rooms' light (0 full, 1 lighter, 2 off:
 * lighter or off draws as Light, 480 lines): 0 keeps the screen's own. A resolution picked by hand (> 0) always
 * stays. */
float portRemakePhoneResolution(int resolution, int tier, int thermalStep, float windowLines, int roomLight);
const char* portRemakeTierName(int tier);

#ifdef __cplusplus
}
#endif

#endif
