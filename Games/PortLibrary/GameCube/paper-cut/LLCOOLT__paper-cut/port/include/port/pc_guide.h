#ifndef PORT_PC_GUIDE_H
#define PORT_PC_GUIDE_H

/* The Paper Cut guide (the setting "pc_guide", on by default; Experimental "pc_guide"; port/src/aurora/
 * pc_guide_aurora.c): a Toad in Rogueport's plaza (gor_01, by the inn's side of it; port/include/port/
 * world_people.h finds his spot) who talks Paper Cut's features through in the world, as Things to try does in
 * the Start menu. He only talks when spoken to (A, a click, a tap on the touch A), from the end of the prologue:
 *   What's new?          the features ready since he last told them (Things to try's new ones: their lines;
 *                        told is looked at, as Show me is)
 *   What's ready for me? a few of the features ready and not yet used, and how many there are
 *   Modes to try         modes with a host in the world (Modes in the world) that haven't run on this device yet,
 *                        and who to ask ("the Glitz Pit's clerk")
 *   Show me Things to try  the Start menu opens on the Things to try page
 * The modes run are kept in <user>/guide.txt (a device's, as Things to try's own file). Logged "[guide] ...". */

#ifdef __cplusplus
extern "C" {
#endif

int portGuideOn(void);
void portGuideInit(void);
void portGuideFrame(void);

#ifdef __cplusplus
}
#endif

#endif
