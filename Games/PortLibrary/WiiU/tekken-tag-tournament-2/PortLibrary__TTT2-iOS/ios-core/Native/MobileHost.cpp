// First visual test: silent audio, single GamePad; no multi-controller routing yet.
#include "host/window.h"
#include "host/audio.h"
namespace cafe::host {
Controller active_controller(){return Controller::kOther;}
std::array<std::optional<Device>,kControllers> controller_devices(){return {};}
void on_own_controllers(std::function<bool(bool)>){}
void on_controller_change(std::function<void(Controller)>){}
void on_controller_devices_change(std::function<void()>){}
}
