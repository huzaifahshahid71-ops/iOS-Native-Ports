#ifndef PORT_WIDE_AUDIENCE_H
#define PORT_WIDE_AUDIENCE_H

/* A wider audience (port/src/common/wide_audience_pc.c; ballot 2 #82): on a battle picture wider than 16:9 (21:9,
 * 32:9 with "Bars where a scene ends" off, aspect_scene_limits 0), the battle audience's ten rows go on past the
 * stands' twenty seats on both sides, onto the hall's floor beside the theatre that is otherwise bare. The
 * stands already reach a 16:9 picture's edges, and with the bars on (the default) battles stop at 16:9, so then
 * nothing changes. Each wing seat is a copy of one of the real seats' fans in the same row (its kind, its pose, its
 * hops and cheers), drawn by the audience's own draw (src/battle/battle_audience.c, BattleAudienceDispAudience)
 * from its own place. A copy follows its fan while the fan sits; when the fan gets up (to the stage, after an
 * item), it keeps the last seated pose; when the fan's seat empties (it left, or never came), the copy fades
 * out, and back in as a fan takes that seat. Drawing only: the audience's count, Star Power, throws, sounds
 * and online state never see the copies, so nothing about play changes.
 *
 * The setting "wide_audience" (Graphics > Paper and 3D; on by default), Experimental (labs "wide_audience"). */

#ifdef __cplusplus
extern "C" {
#endif

struct BattleAudienceMember;

/* BattleAudience_Init: a new battle's audience (the copies start faded out) */
void portWideAudienceReset(void);
/* BattleAudience_Disp, each frame after the members' animations: each copy's fan and fade */
void portWideAudienceFrame(void);
/* the copies the draw goes through after the 200 seats this frame (0: none; not wide, off, hidden) */
int portWideAudienceCount(void);
/* copy k (0..count-1) to draw now, as a member at its own seat (NULL: faded out); *src: its fan's seat (for
   the draw's facing test and the remake audience's model) */
struct BattleAudienceMember* portWideAudienceMember(int k, int* src);

#ifdef __cplusplus
}
#endif

#endif
