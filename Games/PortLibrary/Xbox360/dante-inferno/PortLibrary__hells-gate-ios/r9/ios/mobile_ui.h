#pragma once
#include <functional>
namespace ios_mobile {
void ApplySettings();
void LockLandscape();
void ShowSettings(bool running,std::function<void()> done);
void ShowControllers(bool running,std::function<void()> done);
void InstallControls();
}
