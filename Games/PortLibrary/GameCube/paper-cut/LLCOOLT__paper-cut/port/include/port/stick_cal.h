#ifndef PORT_STICK_CAL_H
#define PORT_STICK_CAL_H

/* Stick calibration (a Lab, "stick_cal": port/include/port/labs.h; port/src/common/stick_cal_pc.c).
 *
 * Why: the game takes a stick through the GameCube's clamp (PADClamp: 15 off, then scaled so that 127 is the
 * full 72, 40/40 on a diagonal) and Mario runs only past radius 55 of that. A stick that reads short of full
 * (a GameCube controller through an adapter: about 100 of 127 straight, 72/72 diagonally; a worn stick) or
 * rests off centre then walks where it should run, in some directions only.
 *
 * What: per controller (its SDL GUID: a model, not one unit), for the stick and the C-stick, where the stick
 * rests and how far it reaches in each of 32 directions around; a controller's raw stick is moved to its
 * centre and stretched so that a full push is the game's full range in every direction. Two plain numbers
 * besides: an inner dead zone and an outer range (both percent of the reach). Kept in
 * <user>/stick_calibration.txt.
 *
 * Where: on each controller port's own raw read, right after PADRead (src/sdk/DEMOPad.c), before anything
 * else sees the pad: a test's scripted input, a replay's or an online game's input come later and are never
 * touched, and what is recorded or sent is the corrected stick, the same in every game of a session. A
 * controller with no calibration (or the Lab off) is read exactly as before. */

#ifdef __cplusplus
extern "C" {
#endif

#define PORT_STICKCAL_SECTORS 32
#define PORT_STICKCAL_MAX 16

enum { PORT_STICKCAL_NONE, PORT_STICKCAL_MEASURED, PORT_STICKCAL_GAMECUBE, PORT_STICKCAL_MANUAL };

typedef struct PortStickCalStick {
    signed char cx, cy;                         /* where it rests (the pad's units, -127..127) */
    unsigned char reach[PORT_STICKCAL_SECTORS]; /* how far it goes from there, sector k at k * 11.25 degrees
                                                   (0 right, counter-clockwise); 0: not measured (127) */
} PortStickCalStick;

typedef struct PortStickCal {
    char guid[33];
    int on;     /* used */
    int source; /* PORT_STICKCAL_*: how it was made (shown) */
    int inner;  /* dead zone, percent of the reach (0..40) */
    int outer;  /* the part of the reach that is a full push, percent (50..100) */
    PortStickCalStick stick[2]; /* 0 the stick, 1 the C-stick */
} PortStickCal;

/* --- the numbers --------------------------------------------------------------------------------- */
/* a raw stick (x, y) corrected by c's stick (0, 1); a raw 0, 0 stays 0, 0 */
void portStickCalMap(const PortStickCal* c, int stick, signed char* x, signed char* y);
/* 1 when the game makes Mario run with this stick (after its own clamp) */
int portStickCalRuns(int x, int y);
/* c as the GameCube controller's preset: centred, an eight-cornered gate at about three quarters */
void portStickCalPreset(PortStickCal* c);
/* c as nothing: centred, full reach, no dead zone (its guid kept) */
void portStickCalClear(PortStickCal* c);

/* --- the controllers' records ---------------------------------------------------------------------- */
/* guid's record, or NULL */
const PortStickCal* portStickCalFind(const char* guid);
/* c kept as its guid's record (replacing it) and saved; 0 when there is no room */
int portStickCalPut(const PortStickCal* c);
/* guid's record gone (its controller read as before) and saved */
void portStickCalRemove(const char* guid);

/* --- the ports -------------------------------------------------------------------------------------- */
/* Aurora (port/settings/features/stick_cal.cpp): the controller in a port now: its GUID (33 bytes) and its
 * name in the game's encoding (64); 0 when none, or the Lab is off. Asked twice a second. */
void portStickCalSetResolver(int (*resolve)(int port, char* guid, char* name));
/* DEMOPad.c, right after PADRead: each port's raw stick kept, then corrected by its controller's record */
struct PADStatus;
void portStickCalPad(struct PADStatus* pads);
/* a port's controller: its GUID ("" none) and name; its raw stick (0) or C-stick (1) this frame */
const char* portStickCalPortGuid(int port);
const char* portStickCalPortName(int port);
void portStickCalRaw(int port, int stick, int* x, int* y);

/* --- the guided measuring (the Start menu's page: port/src/aurora/pause_stickcal_aurora.c) ----------- */
enum {
    PORT_STICKCAL_STEP_NONE,
    PORT_STICKCAL_STEP_REST,   /* let go of both sticks */
    PORT_STICKCAL_STEP_ROLL,   /* the stick around its edge twice */
    PORT_STICKCAL_STEP_ROLL_C, /* the C-stick the same (or skipped) */
    PORT_STICKCAL_STEP_REVIEW, /* try it; save or cancel */
};
void portStickCalWizardBegin(int port);
/* once a frame while it is up: the port's raw sticks taken */
void portStickCalWizardFrame(void);
int portStickCalWizardStep(void);
/* the turns made in a roll step so far, in hundredths (200: done) */
int portStickCalWizardTurns(void);
/* the C-stick's roll passed over (it keeps what it had) */
void portStickCalWizardSkip(void);
/* what it has measured so far (the review's correction) */
const PortStickCal* portStickCalWizardDraft(void);
/* kept and saved (1), or dropped */
int portStickCalWizardSave(void);
void portStickCalWizardCancel(void);

#ifdef __cplusplus
}
#endif

#endif
