/* Remake effects for the stage nozzles (port/include/port/remake_fx_nozle.h): the port's half of
 * src/effect/eff_nozle.c effNozleEntry, so remake effect work on the nozzles stays out of the game file. */
#include <stdlib.h>

#include "battle/battle_stage_object.h"
#include "port/remake_fx.h"
#include "port/remake_fx_nozle.h"

/* a side nozzle (the stage's tilted ones, rx -80) is the remake's own side set (the stage's smoke, explosion and fire
 * each have one beside the upright ones): type + 10 in the table, turned by the nozzle's yaw only (the
 * set is drawn tilted). Type 3's dry ice has no side set. $TTYD_REMAKE_FX_NOZZLESIDE=0: the upright set pitched, as
 * before */
static int nozleSide(int type, float rx) {
    static int sideSets = -1;
    if (sideSets < 0) {
        const char* s = getenv("TTYD_REMAKE_FX_NOZZLESIDE");
        sideSets = !(s != NULL && s[0] == '0');
    }
    return sideSets && rx != 0.0f && type != 3;
}

void* portRemakeFxNozleBlast(void* effect, float x, float y, float z, float rx, float ry) {
    /* the blast is a kemuri_test 3 puff: its remake set (the stage's explosion, or its side set) is the nozzle's row (1, side 11)
     * bound to the puff's effect, sprayed the way the nozzle points */
    const int side = nozleSide(1, rx);
    portRemakeFxEntry("effNozleEntry", side ? 11 : 1, x, y, z, 1.0f, effect);
    PORT_REMAKE_FX_ORIENT(effect, ry, side ? 0.0f : rx, 0.0f, 0, 0, 0, 2);
    return effect;
}

/* type 3's dry ice: the GameCube's is one fog over the whole stage (made at 0, 0, 0); the remake's is a left and a
 * right set (its two rows, in that order), each the same mist made about its own nozzle. Both stood at the stage's
 * middle, one band behind the actors; each now stands across from its nozzle (the stage's own nozzle_l and
 * nozzle_r, x) on the actors' line (z 0: at the nozzles' own z, by the stage's front lip, the mist hung over the
 * edge below the floor), so the two make one bank across the stage as the GameCube's fog does.
 * $TTYD_REMAKE_FX_DRYICE_PLACE=0: both at the effect's place, as before */
static void dryIcePlace(void* effect) {
    static const char* const kSides[2] = {"nozzle_l", "nozzle_r"};
    static int on = -1;
    int i;
    if (on < 0) {
        const char* s = getenv("TTYD_REMAKE_FX_DRYICE_PLACE");
        on = !(s != NULL && s[0] == '0');
    }
    if (!on) {
        return;
    }
    for (i = 0; i < 2; i++) {
        BattleStageObject* obj = BattleSearchObjectPtr(kSides[i]);
        if (obj != NULL) {
            portRemakeFxSetPlace(effect, i, obj->position.x, 0.0f, 0.0f);
        }
    }
}

void portRemakeFxNozleEntry(void* effect, int type, float x, float y, float z, float rx, float ry) {
    (void)ry;
    portRemakeFxEntry("effNozleEntry", nozleSide(type, rx) ? type + 10 : type, x, y, z, 1.0f, effect);
    if (type == 3) {
        dryIcePlace(effect);
    }
}

void portRemakeFxNozleAim(void* effect, int type, float rx, float ry) {
    if (type != 3) {
        /* the remake smoke, blast and fire sprayed the way the nozzle model points (yaw rotY, then pitch rotX, its
         * spout +y at no turn): the stage's side nozzles lie at -80, their side sets turned by the yaw alone. Type
         * 3's dry ice spreads over the floor */
        PORT_REMAKE_FX_ORIENT(effect, ry, nozleSide(type, rx) ? 0.0f : rx, 0.0f, 0, 0, 0, 2);
    }
}
