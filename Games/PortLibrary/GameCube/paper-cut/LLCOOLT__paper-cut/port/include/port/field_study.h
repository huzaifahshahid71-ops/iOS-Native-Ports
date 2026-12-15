#ifndef PORT_FIELD_STUDY_H
#define PORT_FIELD_STUDY_H

/* Field studies at Professor Frankly's (the setting "field_study", off by default; Experimental "field_study";
 * port/src/aurora/field_study_aurora.c). After the story, Frankly's own talk in his house (gor_02.c
 * kurihakase_talk) ends with his offer while the Tattle Log still lacks a foe met in some ordinary fight (port/
 * include/port/game_tables.h portEnemyFightArea: the field's, the Pit of 100's, the Glitz Pit's ring):
 * "Study the next one" takes Mario to a stage of that foe's own area (a map of the mode's: the area's REL and
 * battle table, its stage's ground), where the first fight in the area's table with that foe in it starts at
 * once; won, the fight's foes go in the Tattle Log (Frankly took the notes), then Mario is back in Frankly's
 * house where he stood. Lost or fled, nothing is lost and nothing logged (no Game Over). With every such foe in
 * the log, Frankly's thesis: a plaque ("Frankly's Thesis") and a badge (Peekaboo). The bosses' own fights hold
 * the rest of the log (Boss refights, the Start menu's Modes, can bring them back); Frankly says how many.
 *
 * Never online or in a replay, nor while another mode runs. Logged "[fieldstudy] ...". */

#ifdef __cplusplus
extern "C" {
#endif

int portFieldStudyOn(void);
/* at start (the host maps: before the mods) */
void portFieldStudyInit(void);
void portFieldStudyFrame(void);
/* a study's fight or its room is under way */
int portFieldStudyActive(void);

/* gor_02.c kurihakase_talk's end (the headless build's: nothing) */
#ifndef __cplusplus
#include "evt/evt_word.h"
extern EvtWord portFieldStudyFrankly[];
#endif

#ifdef __cplusplus
}
#endif

#endif
