/* A hot phone steps down (thermal_aurora.c). The system's heat state (iOS NSProcessInfo.thermalState, Android
 * AThermal_getCurrentThermalStatus), read every 5 seconds on phones; $TTYD_REMAKE_THERMAL=0..3 fakes it anywhere
 * (0 nominal, 1 fair, 2 serious, 3 critical).
 *
 *  - serious: step 1 (PORT_THERMAL_STEP_LIGHTER, port/remake_tiers.h): no in-between frames (battery_aurora.c),
 *    the remake look's Auto tier one lighter from the next room (remake_perf.cpp) and the phone's internal
 *    resolution one tier lower at once (portRemakeResolution);
 *  - critical, or serious for over a minute: step 2, also the battery saver's undrawn frames (30 a second drawn,
 *    the game still at 60) and half resolution;
 *  - back to fair or nominal for 30 seconds: one step back up (and 30 seconds more for the next).
 * A step down shows a small notice for a few seconds and logs "[remakeperf] device hot". */
#ifndef PORT_THERMAL_H
#define PORT_THERMAL_H

#ifdef __cplusplus
extern "C" {
#endif

/* 0, 1 or 2 (PORT_THERMAL_STEP_*) */
int portThermalStep(void);
/* the system's state as last read (0-3), -1 where it isn't known */
int portThermalState(void);
/* once a frame (battery_aurora.c): the state read when due, the notice posted; 1 when the step changed (the
 * settings to apply again) */
int portThermalPoll(void);

#ifdef __cplusplus
}
#endif

#endif
