# Rumble for controllers on Android 9 to 11 (API 28-30). SDL 3.4 asks a
# controller's InputDevice for its motors only through VibratorManager
# (Android 12+): below that, every controller the system drives (any USB or
# Bluetooth pad that SDL's HIDAPI does not open itself) is taken as having no
# motors, and SDL_RumbleGamepad does nothing on it. Those Android versions
# still have InputDevice.getVibrator() (one motor, API 16+), which the kernel's
# force feedback for xpad, hid-sony, hid-playstation, hid-nintendo and others
# drives: this patch marks such a controller as able to rumble and sends its
# rumble there (the two motors mixed as SDL mixes them for one vibrator).
# Run as: cmake -DSDL_SOURCE_DIR=<SDL tree> -P this-file (port/android/app/build.gradle).
if (NOT DEFINED SDL_SOURCE_DIR)
  message(FATAL_ERROR "SDL_SOURCE_DIR is required")
endif ()

set(_file "${SDL_SOURCE_DIR}/android-project/app/src/main/java/org/libsdl/app/SDLControllerManager.java")
if (NOT EXISTS "${_file}")
  message(FATAL_ERROR "SDL Android controller manager source is missing: ${_file}")
endif ()

file(READ "${_file}" _source)
set(_marker "Paper Cut: legacy controller rumble")
string(FIND "${_source}" "${_marker}" _already_patched)
if (NOT _already_patched EQUAL -1)
  message(STATUS "SDL3 Android legacy controller rumble patch already applied")
  return()
endif ()

# 1. A controller with a vibrator of its own can rumble (below Android 12).
set(_old1 "boolean has_gyroscope = false;")
set(_new1 "boolean has_gyroscope = false;
                    if (Build.VERSION.SDK_INT < 31 /* ${_marker} */) {
                        Vibrator legacyVibrator = joystickDevice.getVibrator();
                        can_rumble = legacyVibrator != null && legacyVibrator.hasVibrator();
                    }")

# 2. Its rumble goes to that vibrator (the API 26 handler serves Android 8 to 11).
set(_old2 "class SDLHapticHandler_API26 extends SDLHapticHandler {")
set(_new2 "class SDLHapticHandler_API26 extends SDLHapticHandler {
    // ${_marker}: a controller's own vibrator below Android 12
    @Override
    void rumble(int device_id, float low_frequency_intensity, float high_frequency_intensity, int length) {
        InputDevice device = InputDevice.getDevice(device_id);
        if (device == null) {
            return;
        }
        Vibrator vib = device.getVibrator();
        if (vib == null || !vib.hasVibrator()) {
            return;
        }
        float intensity = (low_frequency_intensity * 0.6f) + (high_frequency_intensity * 0.4f);
        int value = Math.round(intensity * 255);
        if (value > 255) {
            value = 255;
        }
        if (value < 1) {
            vib.cancel();
            return;
        }
        try {
            vib.vibrate(VibrationEffect.createOneShot(length, value));
        } catch (Exception e) {
            vib.vibrate(length);
        }
    }
")

foreach (_i 1 2)
  string(FIND "${_source}" "${_old${_i}}" _site)
  if (_site EQUAL -1)
    message(FATAL_ERROR "Failed to apply SDL3 Android legacy controller rumble patch: \"${_old${_i}}\" not found")
  endif ()
  string(REPLACE "${_old${_i}}" "${_new${_i}}" _source "${_source}")
endforeach ()
file(WRITE "${_file}" "${_source}")
message(STATUS "Applied SDL3 Android legacy controller rumble patch")
