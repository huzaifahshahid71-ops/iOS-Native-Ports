#ifndef PORT_TUTORIALS_H
#define PORT_TUTORIALS_H

/* Skip the tutorials ("skip_tutorials", off by default; port/src/common/tutorials_pc.c, the row:
 * port/settings/features/tutorials.cpp; Experimental). For a second run, the story's lessons are left out and
 * what they give is still given, as the lessons themselves never give anything:
 *   - Goombella's lessons in the prologue's fight with Lord Crump (unit_boss_kanbu1.c, through
 *     portEvtCrumpTutorialDone: the fight as after the prologue);
 *   - a new partner's lesson (each area's all_party_lecture): the partner joins and says so as ever ("joined your
 *     party"), then the lesson's demonstration is left out (the jingle's held field music back, the backdrop gone);
 *   - the curses' lessons from the black chests' demon (plane, paper, tube, boat: *_majin_lecture_init and
 *     *_majin_lecture): the curse is already in the bag; the chest's scene around it plays;
 *   - the boots' and hammers' lessons after Super and Ultra Boots and Hammers (evt_lecture.c lect_juyoitem_rel_get:
 *     the plain ending an important item without a lesson has).
 * Frankly's lessons in his house are offered by a choice already, so they stay. Never online or in a replay.
 * Tests: "[tutorials] <what> left out (map '<map>')". */

#ifdef __cplusplus
extern "C" {
#endif

struct EventEntry;

/* the setting on, and the lessons can be left out here (not online, not in a replay) */
int portTutorialsSkipped(void);
/* the same, said for the tests: what, the lesson left out (NULL: just asked) */
int portTutorialsSkip(const char* what);
/* An event command (CALL(portEvtTutorialSkip, LW(n))): LW(n) = 1 when the lesson running is left out. */
int portEvtTutorialSkip(struct EventEntry* event, int isFirstCall);

#ifdef __cplusplus
}
#endif

#endif
