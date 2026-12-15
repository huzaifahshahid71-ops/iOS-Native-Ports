#ifndef PORT_REMAKE_EVF_H
#define PORT_REMAKE_EVF_H
/* The remake look's event screen filters (port/settings/features/room_eventfilter.cpp): the GameCube game's side.
 * With the deferred path on, the screen effects the remake's event scripts switch on are drawn in the remake room's
 * frame: EventFilter's fills over marked models (in the HDR frame, before the bloom), and after the tone map the
 * radial blur and the feedback blur. Their triggers are the GameCube game's own: its scripts call the commands
 * below at the moments the remake's scripts call its natives (each is a no-op with the remake look off, and none
 * waits, so the GameCube's timing is kept), and its own motion blur (envBlurOn / envBlurOff) drives the feedback
 * blur, which then replaces the GameCube's draw. port/src/common/remake_evf_pc.c; the headless build's stand-ins in
 * port/src/headless/platform/remake_evf_headless.c. */

#ifdef __cplusplus
extern "C" {
#endif

struct EventEntry;

/* CALL(portEvtRemakeEvfStarWhite, ON): ON 1 paints the Crystal Stars drawn by their caller (the "everyone's voices"
 * ring) flat white (EventFilter, mask mode 1, white at alpha 1); ON 0 fades the white out over 1000 ms, then ends
 * the filter */
int portEvtRemakeEvfStarWhite(struct EventEntry* event, int isFirstCall);
/* CALL(portEvtRemakeEvfBattleBlur): the remake's zoom streak before a field boss battle (EventBattleRadialBlur with
 * its defaults: centre (0.5, 0.5), radius 0.7, 1300 ms), run on its own; the caller doesn't wait */
int portEvtRemakeEvfBattleBlur(struct EventEntry* event, int isFirstCall);
/* CALL(portEvtRemakeEvfBlurPulse): one radial blur pulse (radius 0.5 down to 0 over 333.3 ms) */
int portEvtRemakeEvfBlurPulse(struct EventEntry* event, int isFirstCall);
/* CALL(portEvtRemakeEvfFeedback, MSEC, ONCE): the feedback blur for MSEC ms (ONCE 1: one frame frozen and faded
 * out; 0: a trail); the caller doesn't wait */
int portEvtRemakeEvfFeedback(struct EventEntry* event, int isFirstCall);

/* envdrv.c: the GameCube's motion blur started (type 1: one frame, faded out; 0: a trail) and stopped, in the field */
void portRemakeEvfEnvBlurOn(int type, int msec);
void portRemakeEvfEnvBlurOff(void);
/* envdrv.c: 1 while the remake look's feedback blur draws the GameCube's motion blur (its own draw then drops) */
int portRemakeEvfEnvBlurOwns(void);
/* envdrv.c envReInit: a field map is set up (every filter off) */
void portRemakeEvfReset(void);
/* eff_starstone.c effStarStoneDraw: around a Crystal Star drawn by its caller, the EventFilter's mark (the scene's
 * alpha) while its fill wants the stars; Begin returns 1 when it marked */
int portRemakeEvfStarstoneMarkBegin(void);
void portRemakeEvfStarstoneMarkEnd(void);

/* (room_eventfilter.cpp, the core; stand-ins in the headless build) one command: see remake_evf_pc.c */
void portRemakeEvfCmd(int cmd, float a, float b, float c);
int portRemakeEvfFeedbackOwns(void);
int portRemakeEvfMarkWanted(int what);
unsigned char portRemakeEvfMaskAlpha(void);
/* (remake_evf_pc.c) the game's retrace count: the filters' clock, 1/60 s a count */
unsigned portRemakeEvfRetrace(void);

enum {
    PORT_EVF_STAR_WHITE_ON = 1,
    PORT_EVF_STAR_WHITE_OFF = 2,
    PORT_EVF_BATTLE_BLUR = 3, /* a: centre x, b: centre y, c: radius */
    PORT_EVF_BLUR_PULSE = 4,
    PORT_EVF_FEEDBACK_ON = 5, /* a: msec, b: once (1) or trail (0) */
    PORT_EVF_FEEDBACK_OFF = 6,
    PORT_EVF_RESET = 7,
};
#define PORT_EVF_MARK_STARSTONE 1

#ifdef __cplusplus
}
#endif

#endif
