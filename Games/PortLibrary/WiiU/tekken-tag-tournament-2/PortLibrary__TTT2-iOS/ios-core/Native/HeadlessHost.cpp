// Diagnostic host only. No display, audio output or controller connection.
#include "host/window.h"
#include "host/audio.h"
#include "gpu/backend.h"
namespace cafe::host {
bool window_open() { return false; }
Controller active_controller() { return Controller::kOther; }
std::array<std::optional<Device>, kControllers> controller_devices() { return {}; }
void on_own_controllers(std::function<bool(bool)>) {}
void on_controller_change(std::function<void(Controller)>) {}
void on_controller_devices_change(std::function<void()>) {}
bool audio_device_active() { return false; }
void queue_audio(const float*, uint32_t) {}
uint32_t queued_audio_frames() { return 0; }
}
namespace cafe::gpu {
std::unique_ptr<Backend> make_vulkan_backend() { return make_null_backend(); }
}
