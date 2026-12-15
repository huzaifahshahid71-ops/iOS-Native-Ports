#ifndef OPENBLOOD_PORT_MOBILE_HAPTICS_H
#define OPENBLOOD_PORT_MOBILE_HAPTICS_H

enum ETouchHapticSDL {
    TOUCH_HAPTIC_TICK = 0,
    TOUCH_HAPTIC_TAP = 1,
    TOUCH_HAPTIC_HEAVY = 2
};

#ifdef __cplusplus
extern "C" {
#endif
void MobileTriggerHaptic(int lStrength);
#ifdef __cplusplus
}
#endif

#endif
