/* The 3D camera's look-at point (cameraAt, GameCube world) for the remake look's per-frame node rules
 * (port/settings/hd/remake_3d_api/node_cutaways.inc), which can't include the game's camera header. */
#include "driver/camdrv.h"

int portRemakeCamAt3d(float out[3]) {
    CameraEntry* cam = camGetPtr(CAMERA_3D);
    if (cam == 0) {
        return 0;
    }
    out[0] = cam->cameraAt.x;
    out[1] = cam->cameraAt.y;
    out[2] = cam->cameraAt.z;
    return 1;
}

/* the 3D camera's yaw (viewYaw, degrees; las_10's octant formula is the GameCube's temae_kesu one): the camera
 * direction the cutaways read, and negated their rotY */
int portRemakeCamYaw3d(float* out) {
    CameraEntry* cam = camGetPtr(CAMERA_3D);
    if (cam == 0) {
        return 0;
    }
    *out = cam->viewYaw;
    return 1;
}
