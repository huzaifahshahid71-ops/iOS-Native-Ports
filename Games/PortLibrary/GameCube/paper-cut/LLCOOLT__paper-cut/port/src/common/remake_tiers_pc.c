/* The remake look's quality tiers (port/include/port/remake_tiers.h). */
#include "port/remake_tiers.h"

#include <string.h>

int portRemakeTierPick(int setting, int phone, int lowMemGfx, int memLight, int thermalStep) {
    int t;
    if (setting >= 1 && setting <= 3) {
        return setting - 1; /* picked by hand: kept, hot or not (the resolution and frame rate still step down) */
    }
    t = lowMemGfx || memLight ? PORT_REMAKE_LIGHT : phone ? PORT_REMAKE_BALANCED : PORT_REMAKE_HIGH;
    if (thermalStep >= PORT_THERMAL_STEP_LIGHTER && t < PORT_REMAKE_LIGHT) {
        t++;
    }
    return t;
}

void portRemakeTierPlan(int tier, int phone, PortRemakeTierPlan* out) {
    if (tier < PORT_REMAKE_HIGH) {
        tier = PORT_REMAKE_HIGH;
    }
    if (tier > PORT_REMAKE_LIGHT) {
        tier = PORT_REMAKE_LIGHT;
    }
    memset(out, 0, sizeof(*out));
    out->textures = out->contactShade = out->rim = out->grading = out->backgroundBlur = out->bloom =
        out->ambientFx = out->sunShadow = 1;
    switch (tier) {
    case PORT_REMAKE_HIGH:
        out->texCap = 1024;
        out->aniso = 2;
        out->lampCap = phone ? 3 : 7;
        out->aoSamples = 10;
        out->dofTaps = 20;
        out->rimTaps = 8;
        out->bloomRadius = 2.5f;
        out->sunMap = 2048; /* the remake's own: 2^11, two cascades */
        out->sunCascades = 2;
        out->sunTaps = 12;
        out->phoneResCap = 0.0f;
        break;
    case PORT_REMAKE_BALANCED:
        out->texCap = 512;
        out->aniso = 1;
        out->lampCap = phone ? 3 : 7;
        out->aoSamples = 6;
        out->dofTaps = 12;
        out->rimTaps = 6;
        out->bloomRadius = 1.5f;
        out->sunMap = phone ? 1024 : 1536;
        out->sunCascades = 2;
        out->sunTaps = 8;
        out->phoneResCap = 2.0f; /* 960 lines: a 1206-line iPhone draws 63% of its pixels */
        break;
    default:
        out->texCap = 256;
        out->aniso = 0;
        out->lampCap = 2;
        out->aoSamples = 4;
        out->dofTaps = 8;
        out->rimTaps = 4;
        out->bloomRadius = 1.5f;
        out->sunMap = phone ? 512 : 1024; /* one cascade reaching as far as the remake's two */
        out->sunCascades = 1;
        out->sunTaps = 4;
        out->phoneResCap = 1.0f; /* 480 lines: a phone at 20 a second with the rooms lighter at 720 (Thor, 12-12) */
        break;
    }
}

float portRemakePhoneResolution(int resolution, int tier, int thermalStep, float windowLines, int roomLight) {
    PortRemakeTierPlan plan;
    float cap;
    if (resolution > 0) {
        return (float)resolution; /* picked by hand */
    }
    if (roomLight > 0 && tier < PORT_REMAKE_LIGHT) {
        tier = PORT_REMAKE_LIGHT; /* the rooms on lighter (or lighting off): Light's 480 lines, characters on or not */
    }
    portRemakeTierPlan(tier, 1, &plan);
    cap = plan.phoneResCap;
    if (thermalStep >= PORT_THERMAL_STEP_LIGHTER) {
        /* hot: High takes Balanced's, Balanced 720 lines; Light stays at its 480, the least drawn */
        cap = tier >= PORT_REMAKE_LIGHT ? plan.phoneResCap : tier == PORT_REMAKE_BALANCED ? 1.5f : 2.0f;
    }
    if (cap <= 0.0f || windowLines <= 0.0f || cap * 480.0f >= windowLines) {
        return 0.0f; /* the screen's own */
    }
    return cap;
}

const char* portRemakeTierName(int tier) {
    return tier <= PORT_REMAKE_HIGH ? "High" : tier == PORT_REMAKE_BALANCED ? "Balanced" : "Light";
}
