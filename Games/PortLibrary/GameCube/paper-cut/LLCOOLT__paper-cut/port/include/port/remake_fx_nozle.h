#ifndef PORT_REMAKE_FX_NOZLE_H
#define PORT_REMAKE_FX_NOZLE_H

/* Remake effects for the stage nozzles (src/effect/eff_nozle.c effNozleEntry): the game file only calls these three,
 * and what the remake does with a nozzle lives in port/src/common/remake_fx_nozle_pc.c, so remake effect work never
 * edits the shared game source (hot files split, 0.6.0). Included only by eff_nozle.c, under #ifdef TARGET_PC. A
 * new effect's port logic goes the same way: port/include/port/remake_fx_<effect>.h + port/src/common/
 * remake_fx_<effect>_pc.c, with one call per hook point in the game file. */

#ifdef __cplusplus
extern "C" {
#endif

/* type 1 (the blast): the kemuri_test 3 puff effNozleEntry returns instead of a nozzle effect; returns it */
void* portRemakeFxNozleBlast(void* effect, float x, float y, float z, float rx, float ry);
/* right after effEntry(), in place of the PORT_REMAKE_FX line */
void portRemakeFxNozleEntry(void* effect, int type, float x, float y, float z, float rx, float ry);
/* once the work is filled in (the nozzle's turn, rx pitch and ry yaw in degrees) */
void portRemakeFxNozleAim(void* effect, int type, float rx, float ry);

#ifdef __cplusplus
}
#endif

#endif
