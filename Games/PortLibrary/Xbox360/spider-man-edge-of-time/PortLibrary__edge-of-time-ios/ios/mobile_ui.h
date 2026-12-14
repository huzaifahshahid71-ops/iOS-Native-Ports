#pragma once
#include <functional>
#include <cstdint>
namespace ios_mobile {
void ApplySettings();
void LockLandscape();
void ShowSettings(bool running,std::function<void()> done);
void ShowControllers(bool running,std::function<void()> done);
void InstallControls();
void CountPresentedFrame();
uint64_t ReadPresentedFrames();
void SetFrameCounter(std::function<uint64_t()> counter);
void StopControls();
}
