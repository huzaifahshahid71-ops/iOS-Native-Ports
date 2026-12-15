#ifndef PORT_CODE_KNOBS_H
#define PORT_CODE_KNOBS_H

/* Code knobs: the few instructions a GameCube code mod commonly retunes (an immediate in main.dol) that Paper Cut's
 * C code reads from here instead of a constant. port/mods/code_import.cpp knows where each is in main.dol; an
 * installed code mod's tweak comes across as a patch line on portCodeKnobs ("portCodeKnobs.hpPlusHp = 7"), and
 * mods reloaded put the game's values back. PORT_KNOB(field, value) in the game's sources: the knob on PC, the
 * constant otherwise. */

#ifdef __cplusplus
extern "C" {
#endif

typedef struct PortCodeKnobs {
    int hpPlusHp;  /* HP Plus: max HP per badge worn (pouchReviseMarioParam): 5 */
    int fpPlusFp;  /* FP Plus: max FP per badge worn: 5 */
    int levelUpHp; /* a level-up's HP choice (btlseqEnd): 5 */
    int levelUpFp; /* a level-up's FP choice: 5 */
    int levelUpBp; /* a level-up's BP choice: 3 */
} PortCodeKnobs;
extern PortCodeKnobs portCodeKnobs;

#ifdef __cplusplus
}
#endif

#ifdef TARGET_PC
#define PORT_KNOB(field, value) (portCodeKnobs.field)
#else
#define PORT_KNOB(field, value) (value)
#endif

#endif
