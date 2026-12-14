#pragma once

#include <cstdint>

#ifdef __cplusplus
extern "C" {
#endif

// Presents an RGBA8 framebuffer from the GS scanout to the Metal MTKView.
void ps2_ios_present_rgba(const uint8_t *rgba, uint32_t width, uint32_t height, uint32_t rowPixels, float aspect);

// Zero-copy GPU presentation handoff on shared Metal device/shared event.
void ps2_ios_present_gpu_latch(void *mtlTexture, uint32_t width, uint32_t height, uint64_t signalValue);
void ps2_ios_present_gpu_commit(uint32_t width, uint32_t height, float aspect);
void ps2_ios_wait_texture_in_flight(void *mtlTexture);

// Shared Metal device/event and app active/menu-pause state.
void *ps2_ios_metal_device();
void *ps2_ios_metal_shared_event();
bool ps2_ios_is_active();
bool ps2_ios_is_paused();
void ps2_ios_set_paused(bool paused);

// Returns true when the iOS app is terminating and the runtime loop should exit.
bool ps2_ios_should_close();
void ps2_ios_request_close();

// Optional quick save/load triggers from the iOS overlay menu.
bool ps2_ios_consume_save_state_request();
bool ps2_ios_consume_load_state_request();

// Graphics & HUD options on iOS host.
bool ps2_ios_anisotropy_enabled();
void ps2_ios_set_anisotropy_available(bool available);
uint32_t ps2_ios_internal_scale();
void ps2_ios_set_hires_max_scale(uint32_t maxScale);
void ps2_ios_set_texture_renderer_scale_limit(uint32_t maxScale);
void ps2_ios_set_fps_text(const char *text);
bool ps2_ios_software_present();
bool ps2_ios_vu1_interpreter();

// Pad & rumble bridge for PSPadBackend on iOS.
void ps2_ios_read_pad(int port, uint16_t *buttonsOut, uint8_t *lxOut, uint8_t *lyOut,
                      uint8_t *rxOut, uint8_t *ryOut, uint8_t pressureOut[12]);
void ps2_ios_set_rumble(bool smallMotor, uint8_t largeMotor);

// AudioToolbox SPU2 output bridge (48 kHz stereo S16).
void ps2_ios_start_audio(void (*fillCallback)(int16_t *out, unsigned int frames));
void ps2_ios_stop_audio();

// Writes a bounded performance log to the app's Documents directory.
void ps2_ios_perf_log(const char *format, ...) __attribute__((format(printf, 1, 2)));

// Main entry point for God of War on iOS, called on the background game thread.
int gow_ios_main(const char *elfPath, const char *userDir, const char *cacheDir);

#ifdef __cplusplus
}
#endif
