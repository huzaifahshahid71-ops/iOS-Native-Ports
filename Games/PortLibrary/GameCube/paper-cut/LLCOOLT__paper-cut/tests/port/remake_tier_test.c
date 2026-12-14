/* remake_tier_test: the remake look's quality tiers (port/include/port/remake_tiers.h). Every tier draws every
 * part of the remake look (all or nothing); a lighter tier only costs less; Auto picks Balanced
 * on a phone and a hot device steps Auto down; a phone's internal resolution follows its tier and heat. The game
 * prints the same table with $TTYD_REMAKE_TIERCHECK=1. */
#include <stdio.h>

#include "port/remake_tiers.h"

static int sFailed;

#define CHECK(cond)                                                                                                    \
    do {                                                                                                               \
        if (!(cond)) {                                                                                                 \
            printf("FAILED line %d: %s\n", __LINE__, #cond);                                                          \
            sFailed++;                                                                                                 \
        }                                                                                                              \
    } while (0)

static int near(float a, float b) {
    return a - b < 0.001f && b - a < 0.001f;
}

int main(void) {
    int ph, t;
    for (ph = 0; ph < 2; ph++) {
        PortRemakeTierPlan p[3];
        for (t = 0; t < 3; t++) {
            portRemakeTierPlan(t, ph, &p[t]);
            /* all or nothing: every part at every tier */
            CHECK(p[t].textures && p[t].contactShade && p[t].rim && p[t].grading && p[t].backgroundBlur &&
                  p[t].bloom && p[t].ambientFx && p[t].sunShadow);
            CHECK(p[t].sunMap >= 512 && p[t].sunCascades >= 1 && p[t].sunCascades <= 2 && p[t].sunTaps >= 4);
            CHECK(p[t].texCap >= 128 && p[t].aoSamples >= 1 && p[t].dofTaps >= 1 && p[t].rimTaps >= 1);
            CHECK(p[t].lampCap >= 1 && p[t].bloomRadius > 0.0f);
            printf("%s %s: textures %d aniso %d lamps %d shade %d blur %d rim %d bloom %.1f phone res %.2f\n",
                   portRemakeTierName(t), ph ? "phone" : "desktop", p[t].texCap, p[t].aniso, p[t].lampCap,
                   p[t].aoSamples, p[t].dofTaps, p[t].rimTaps, p[t].bloomRadius, p[t].phoneResCap);
        }
        for (t = 1; t < 3; t++) {
            /* a lighter tier never costs more */
            CHECK(p[t].texCap <= p[t - 1].texCap && p[t].aniso <= p[t - 1].aniso && p[t].lampCap <= p[t - 1].lampCap);
            CHECK(p[t].aoSamples <= p[t - 1].aoSamples && p[t].dofTaps <= p[t - 1].dofTaps &&
                  p[t].rimTaps <= p[t - 1].rimTaps && p[t].bloomRadius <= p[t - 1].bloomRadius);
            CHECK(p[t].sunMap < p[t - 1].sunMap && p[t].sunTaps < p[t - 1].sunTaps &&
                  p[t].sunCascades <= p[t - 1].sunCascades);
        }
        /* and Balanced really is lighter than High, Light than Balanced, where the GPU spends it */
        CHECK(p[1].aoSamples < p[0].aoSamples && p[2].aoSamples < p[1].aoSamples);
        CHECK(p[1].dofTaps < p[0].dofTaps && p[2].dofTaps < p[1].dofTaps);
        CHECK(p[1].rimTaps < p[0].rimTaps && p[2].rimTaps < p[1].rimTaps);
        CHECK(p[1].texCap < p[0].texCap && p[2].texCap < p[1].texCap);
        CHECK(p[1].bloomRadius < p[0].bloomRadius);
        /* High keeps the remake's own look: its full samples, 1024 textures, 18-tap bloom */
        CHECK(p[0].aoSamples == 10 && p[0].dofTaps == 20 && p[0].rimTaps == 8 && p[0].texCap == 1024);
        CHECK(near(p[0].bloomRadius, 2.5f));
        /* and the remake's own sun shadow map: 2^11 texels, two cascades */
        CHECK(p[0].sunMap == 2048 && p[0].sunCascades == 2);
    }
    {
        PortRemakeTierPlan d, f;
        portRemakeTierPlan(PORT_REMAKE_HIGH, 0, &d);
        portRemakeTierPlan(PORT_REMAKE_HIGH, 1, &f);
        CHECK(d.lampCap == 7 && f.lampCap == 3);
        portRemakeTierPlan(PORT_REMAKE_LIGHT, 0, &d);
        CHECK(d.lampCap == 2);
    }
    /* Auto */
    CHECK(portRemakeTierPick(0, 0, 0, 0, 0) == PORT_REMAKE_HIGH);
    CHECK(portRemakeTierPick(0, 1, 0, 0, 0) == PORT_REMAKE_BALANCED);
    CHECK(portRemakeTierPick(0, 0, 1, 0, 0) == PORT_REMAKE_LIGHT);
    CHECK(portRemakeTierPick(0, 1, 0, 1, 0) == PORT_REMAKE_LIGHT);
    /* hot: Auto one tier lighter, never past Light; a tier picked by hand stays */
    CHECK(portRemakeTierPick(0, 0, 0, 0, 1) == PORT_REMAKE_BALANCED);
    CHECK(portRemakeTierPick(0, 1, 0, 0, 1) == PORT_REMAKE_LIGHT);
    CHECK(portRemakeTierPick(0, 1, 0, 0, 2) == PORT_REMAKE_LIGHT);
    CHECK(portRemakeTierPick(0, 1, 0, 1, 2) == PORT_REMAKE_LIGHT);
    for (t = 1; t <= 3; t++) {
        CHECK(portRemakeTierPick(t, 1, 0, 0, 2) == t - 1);
        CHECK(portRemakeTierPick(t, 0, 1, 1, 0) == t - 1);
    }
    /* a phone's resolution (a 1206-line iPhone): High the screen's own, Balanced 960 lines, Light 480 */
    CHECK(near(portRemakePhoneResolution(0, PORT_REMAKE_HIGH, 0, 1206.0f, 0), 0.0f));
    CHECK(near(portRemakePhoneResolution(0, PORT_REMAKE_BALANCED, 0, 1206.0f, 0), 2.0f));
    CHECK(near(portRemakePhoneResolution(0, PORT_REMAKE_LIGHT, 0, 1206.0f, 0), 1.0f));
    /* hot: one tier lower at once; Light stays at 480 lines */
    CHECK(near(portRemakePhoneResolution(0, PORT_REMAKE_HIGH, 1, 1206.0f, 0), 2.0f));
    CHECK(near(portRemakePhoneResolution(0, PORT_REMAKE_BALANCED, 1, 1206.0f, 0), 1.5f));
    CHECK(near(portRemakePhoneResolution(0, PORT_REMAKE_LIGHT, 1, 1206.0f, 0), 1.0f));
    /* never above the screen's own; a resolution picked by hand stays */
    CHECK(near(portRemakePhoneResolution(0, PORT_REMAKE_BALANCED, 0, 720.0f, 0), 0.0f));
    CHECK(near(portRemakePhoneResolution(0, PORT_REMAKE_LIGHT, 0, 720.0f, 0), 1.0f));
    CHECK(near(portRemakePhoneResolution(0, PORT_REMAKE_LIGHT, 0, 480.0f, 0), 0.0f));
    CHECK(near(portRemakePhoneResolution(3, PORT_REMAKE_LIGHT, 2, 1206.0f, 0), 3.0f));
    /* the rooms on lighter or lighting off: Light's 480 lines on any tier, cool or hot; full light as the tier */
    CHECK(near(portRemakePhoneResolution(0, PORT_REMAKE_BALANCED, 0, 1206.0f, 1), 1.0f));
    CHECK(near(portRemakePhoneResolution(0, PORT_REMAKE_HIGH, 0, 1206.0f, 2), 1.0f));
    CHECK(near(portRemakePhoneResolution(0, PORT_REMAKE_BALANCED, 1, 1206.0f, 1), 1.0f));
    CHECK(near(portRemakePhoneResolution(0, PORT_REMAKE_BALANCED, 0, 480.0f, 1), 0.0f));
    CHECK(near(portRemakePhoneResolution(2, PORT_REMAKE_BALANCED, 0, 1206.0f, 1), 2.0f));
    if (sFailed) {
        printf("remake_tier_test: %d FAILED\n", sFailed);
        return 1;
    }
    printf("remake_tier_test: ok\n");
    return 0;
}
