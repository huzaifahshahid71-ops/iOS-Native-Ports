#ifndef PORT_WHEEL_PREVIEW_H
#define PORT_WHEEL_PREVIEW_H
/* The partner wheel's preview (port/settings/features/partner_wheel.cpp, the GameCube look's ring): the partner
 * pointed at shown small beside Mario in the ring's middle, in their own field look, fading from one to the next.
 * port/src/common/wheel_preview_pc.c: each of the wheel's ids drawn as what its set has (both backends; the headless
 * build draws nothing):
 *   1-7     the Thousand-Year Door partner's own model (the Party tab's, win_party.c, walking as it does there);
 *   8+p     Paper Mario 64 partner p on his host's model, as the field draws him (the ROM's sprite, or his TTYD look:
 *           portPm64DrawPoseAs); none without the ROM;
 *   17+k    Pixl k's own model from the linked Super Paper Mario disc (portSpmPixlModelFile); none without it.
 * The models are the game's own poses (animPoseEntry), made as one is first pointed at and let go when the wheel has
 * closed (portWheelPreviewRelease); a pose the game freed meanwhile (a room change) is made again. */

#ifdef __cplusplus
extern "C" {
#endif

/* id can be shown (its set has a model of it, and there is room for one more pose) */
int portWheelPreviewCan(int id);
/* drawn on the 2D camera (port/ui_kit.h's kit, portUiPostModel): id's model with its feet at (x, footY) in the 2D
 * units, scale 2D units a model unit, alpha 0..1, face 1 turned right, -1 left */
void portWheelPreviewDraw(int id, float x, float footY, float scale, float alpha, int face);
/* the wheel is up (called each frame it draws a preview): models may be made; portWheelPreviewRelease ends that, so a
 * draw the kit still makes as it closes the ring's windows makes none again */
void portWheelPreviewArm(void);
/* every pose made let go */
void portWheelPreviewRelease(void);
/* where to stand one beside Mario on the 2D camera: his feet's x and y, how many 2D units a model unit is at his
 * distance, and the side away from the partner out with him (1 right, -1 left); 0 when Mario isn't in the field */
int portWheelPreviewSpot(float* x, float* footY, float* scale, int* side);

#ifdef __cplusplus
}
#endif
#endif
