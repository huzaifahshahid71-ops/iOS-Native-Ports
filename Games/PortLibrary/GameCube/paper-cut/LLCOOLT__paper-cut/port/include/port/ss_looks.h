#ifndef PORT_SS_LOOKS_H
#define PORT_SS_LOOKS_H

/* Sticker Star looks (setting "ss_looks", Experimental; port/src/common/ss_looks_pc.c, settings in
 * port/settings/features/ss_looks.cpp): with your own Paper Mario: Sticker Star linked (port/include/port/sticker_star.h)
 * and the switch on, the Thousand-Year Door's foes that have a cousin there are drawn with Sticker Star's own model and
 * animations: Goombas, Paragoombas, Spiky Goombas, Koopas, Paratroopas, Boos, Swoopers, Bob-ombs, Hammer Bros.,
 * Fuzzies, Magikoopas, Bullet Bills, Buzzy Beetles, Spike Tops, Spinies, Piranha Plants, Dull Bones, Chain Chomps,
 * Lakitus and the Fire and Boomerang Bros. Only how they look: their fights, sizes, hit boxes and sounds are the game's.
 *
 * How it is done: the foe's own pose keeps running exactly as before (every wait the game's scripts make on it is
 * still answered), and beside it a stand-in pose of the Sticker Star model plays the animation the foe's plays, found
 * by a table per foe (the same letters Paper Mario's models share: S stand, W walk, R run, D hurt, K knocked out, T
 * talk, A attack ...; an animation Sticker Star's model has no match for is not made up: for that moment the
 * foe's own TTYD model is drawn, and a foe with no model there stays as it is). The stand-in is drawn where the foe is,
 * with the foe's material state (fades, flashes), scaled to the foe's own size.
 *
 * Drawn only while portSsOn() and the setting is on, never with the Paper Mario 64 cousins (they come first) and
 * never in the game's menus' second pose pool (portAnimGamePool). */

#ifdef __cplusplus
extern "C" {
#endif

/* The switch is on and a Sticker Star is linked: nothing else is asked */
int portSsLooksOn(void);

/* How many foes (a TTYD model's tribe: Goomba, Koopa ...) have a Sticker Star look; their English names */
int portSsLooksFoeCount(void);
const char* portSsLooksFoeName(int i);

/* Once a frame for each field NPC and battle unit part (luigi_pc.c's portLuigiNpcUpdate calls it first): the foe
 * pose poseId's stand-in follows it (made on first use, released with the switch). Main thread. */
void portSsLooksStep(int poseId);

/* animPoseDrawMtx for pose poseId (luigi_pc.c's luigiDrawMtx, in the chain of the foes' replacements): 1 if the
 * stand-in was drawn instead, 0 to draw the pose itself. */
int portSsLooksDrawPose(int poseId, float (*mtx)[4], int xluMode, float rotY, float scale);

/* animPoseRelease: pose poseId (any) is gone; the stand-in made for it goes with it. */
void portSsLooksPoseGone(int poseId);

/* The animation (a Sticker Star name) the foe whose TTYD model is model and animation is anim plays, "" for none
 * (tests, tools). The table is built from the linked game's own animation names: "" also when none is linked. */
const char* portSsLooksAnimFor(const char* model, const char* anim);

#ifdef __cplusplus
}
#endif

#endif
