/* A GPU driver of the player's own (port/include/port/gpu_driver.h): only Android on arm64 has one
 * (port/android/native/gpu_driver_android.c). Every other Aurora build starts with the system's, as before. */
#include "port/gpu_driver.h"

#if !PORT_GPU_DRIVERS

void portGpuDriverConfig(void* auroraConfig) {
    (void)auroraConfig;
}

void portGpuDriverAfterInit(void) {
}

void portGpuDriverFrame(void) {
}

void portGpuDriverQuit(void) {
}

int portGpuDriverTookBlame(void) {
    return 0;
}

const char* portGpuDriverInUse(void) {
    return "";
}

const char* portGpuDriverInUseLabel(void) {
    return "";
}

#endif
