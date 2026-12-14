#ifndef PORT_REMAKE_REVERB_H
#define PORT_REMAKE_REVERB_H

/* The room effect on the remake's sounds (remake_reverb_pc.c): our own reverb (Freeverb), set per room from the name
   of the effect preset the player's remake files give that room. Each remake sound sends a share of itself to the
   effect's input; the effect comes back wet only into the mix. Remake sound effects only: the game's own sounds and
   the music don't go through it. */

#ifdef __cplusplus
extern "C" {
#endif

/* how much of the remake's sound named sound (its archive name) goes to the room effect (bus 0; bus 1 gets
   nothing: our effect has one input) */
float portRemakeReverbSend(const char* sound, int bus);

/* the room the effect is for (game thread; its map name, "" or NULL none: no effect) */
void portRemakeReverbRoom(const char* room);

/* a fight's effect instead (game thread): our stage sound, a little bigger with Mario's rank (0 Rookie .. 3+) */
void portRemakeReverbBattle(int rank);

/* (mixer thread) aux, auxB: frames of interleaved stereo the sounds sent to buses 0 and 1; aux is replaced by the
   effect's output (auxB is used up). 1: aux holds something to mix (the effect has input or a tail still ringing),
   0: silent */
int portRemakeReverbProcess(float* aux, float* auxB, unsigned frames, int rate);

#ifdef __cplusplus
}
#endif

#endif
