#ifndef PORT_HD_PREPARE_H
#define PORT_HD_PREPARE_H
/* HD textures' Prepare seen from another page (Settings Plan 2, G5: Your games; port/settings/features/
 * hd_prepare_api.inc, inside hd_textures.cpp). */

#ifdef __cplusplus
extern "C" {
#endif

enum {
    PORT_HD_PREP_OFF = 0,     /* HD textures is Off: nothing to prepare */
    PORT_HD_PREP_NOT_MADE = 1, /* the chosen set isn't prepared yet */
    PORT_HD_PREP_RUNNING = 2, /* preparing now (made of total; minutes left, or -1 not known yet) */
    PORT_HD_PREP_READY = 3,   /* prepared: made textures */
};
int portHdPrepareState(int* made, int* total, int* minutesLeft);
/* About how long preparing the chosen set takes on this device, in minutes: the last run's measured pace when
 * there was one, else a first guess by the scaler (the network takes longer than the smooth scaler). */
int portHdPrepareEstimate(void);
/* Prepare pressed elsewhere (in the launcher, or in the game: then the game's own disc is read and each texture
 * shows as it is made). */
void portHdPrepareStart(void);

#ifdef __cplusplus
}
#endif

#endif
