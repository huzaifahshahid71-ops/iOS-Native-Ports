// Multiplayer > Co-op > Second window (port/include/port/p2_window.h; GitHub #52).
// Off by default; off online.
#include "port/p2_window.h"
#include "port/offscreen.h"
#include "port/settings.h"

#include <SDL3/SDL.h>
#include <cstdio>
#include <cstring>
#include <mutex>
#include <vector>

namespace {

int* sSetting;
SDL_Window* sWindow;
SDL_Renderer* sRenderer;
SDL_Texture* sTexture;
int sTexW;
int sTexH;

std::mutex sFrameMutex;
std::vector<unsigned char> sPendingRgba;
int sPendingW;
int sPendingH;
bool sHasPending;

void closeWindow() {
  if (sTexture != nullptr) {
    SDL_DestroyTexture(sTexture);
    sTexture = nullptr;
  }
  if (sRenderer != nullptr) {
    SDL_DestroyRenderer(sRenderer);
    sRenderer = nullptr;
  }
  if (sWindow != nullptr) {
    SDL_DestroyWindow(sWindow);
    sWindow = nullptr;
  }
  sTexW = 0;
  sTexH = 0;
}

bool ensureWindow(int w, int h) {
  if (sWindow != nullptr) {
    return true;
  }
  SDL_PropertiesID props = SDL_CreateProperties();
  SDL_SetStringProperty(props, SDL_PROP_WINDOW_CREATE_TITLE_STRING, "Paper Cut - Player 2");
  SDL_SetNumberProperty(props, SDL_PROP_WINDOW_CREATE_X_NUMBER, SDL_WINDOWPOS_UNDEFINED);
  SDL_SetNumberProperty(props, SDL_PROP_WINDOW_CREATE_Y_NUMBER, SDL_WINDOWPOS_UNDEFINED);
  SDL_SetNumberProperty(props, SDL_PROP_WINDOW_CREATE_WIDTH_NUMBER, w > 0 ? w : 640);
  SDL_SetNumberProperty(props, SDL_PROP_WINDOW_CREATE_HEIGHT_NUMBER, h > 0 ? h : 480);
  SDL_SetBooleanProperty(props, SDL_PROP_WINDOW_CREATE_RESIZABLE_BOOLEAN, true);
  SDL_SetBooleanProperty(props, SDL_PROP_WINDOW_CREATE_FOCUSABLE_BOOLEAN, false);
  SDL_SetBooleanProperty(props, SDL_PROP_WINDOW_CREATE_HIDDEN_BOOLEAN, portOffscreen() != 0);
  sWindow = SDL_CreateWindowWithProperties(props);
  SDL_DestroyProperties(props);
  if (sWindow == nullptr) {
    std::printf("[p2window] no window: %s\n", SDL_GetError());
    return false;
  }
  sRenderer = SDL_CreateRenderer(sWindow, nullptr);
  if (sRenderer == nullptr) {
    std::printf("[p2window] no renderer: %s\n", SDL_GetError());
    SDL_DestroyWindow(sWindow);
    sWindow = nullptr;
    return false;
  }
  SDL_SetRenderVSync(sRenderer, 0);
  std::printf("[p2window] window open (%dx%d)\n", w, h);
  std::fflush(stdout);
  return true;
}

const bool sAdded = [] {
  sSetting = portSettingsDeclare("p2_window", 0, 0, 1);
  portSettingsAddToggle("Multiplayer", "Second window",
                        "Shows players 2 to 4's camera in a second window while player 1 keeps the main "
                        "window full screen. Off online.",
                        PORT_SETTING_CHANGES_PLAY, "p2_window",
                        "player 2 p2 second window split screen coop co-op multiplayer camera");
  return true;
}();

} // namespace

extern "C" void portP2WindowPresentFrame(const void* rgba, int w, int h) {
  if (rgba == nullptr || w <= 0 || h <= 0) {
    return;
  }
  const size_t bytes = static_cast<size_t>(w) * static_cast<size_t>(h) * 4;
  std::lock_guard<std::mutex> lock(sFrameMutex);
  sPendingRgba.resize(bytes);
  std::memcpy(sPendingRgba.data(), rgba, bytes);
  sPendingW = w;
  sPendingH = h;
  sHasPending = true;
}

extern "C" void portP2WindowDraw(void) {
  if (!portP2WindowSetting() || !portP2WindowActive()) {
    if (sWindow != nullptr && !portP2WindowSetting()) {
      closeWindow();
    }
    return;
  }
  int w = 0, h = 0;
  std::vector<unsigned char> frame;
  {
    std::lock_guard<std::mutex> lock(sFrameMutex);
    if (sHasPending) {
      frame.swap(sPendingRgba);
      w = sPendingW;
      h = sPendingH;
      sHasPending = false;
    }
  }
  if (!frame.empty() && ensureWindow(w, h)) {
    if (sTexture == nullptr || sTexW != w || sTexH != h) {
      if (sTexture != nullptr) {
        SDL_DestroyTexture(sTexture);
      }
      sTexture = SDL_CreateTexture(sRenderer, SDL_PIXELFORMAT_RGBA32, SDL_TEXTUREACCESS_STREAMING, w, h);
      sTexW = w;
      sTexH = h;
    }
    if (sTexture != nullptr) {
      SDL_UpdateTexture(sTexture, nullptr, frame.data(), w * 4);
    }
  }
  if (sWindow != nullptr && sRenderer != nullptr) {
    SDL_SetRenderDrawColor(sRenderer, 0, 0, 0, 255);
    SDL_RenderClear(sRenderer);
    if (sTexture != nullptr) {
      SDL_RenderTexture(sRenderer, sTexture, nullptr, nullptr);
    }
    SDL_RenderPresent(sRenderer);
  }
}

extern "C" int portP2WindowEvent(const void* sdlEvent) {
  if (sWindow == nullptr || sdlEvent == nullptr) {
    return 0;
  }
  const auto* ev = static_cast<const SDL_Event*>(sdlEvent);
  const SDL_WindowID id = SDL_GetWindowID(sWindow);
  if (ev->type == SDL_EVENT_WINDOW_CLOSE_REQUESTED && ev->window.windowID == id) {
    if (sSetting != nullptr) {
      *sSetting = 0;
    }
    closeWindow();
    return 1;
  }
  if (ev->type >= SDL_EVENT_WINDOW_FIRST && ev->type <= SDL_EVENT_WINDOW_LAST && ev->window.windowID == id) {
    return 1;
  }
  return 0;
}

extern "C" void portP2WindowShutdown(void) {
  closeWindow();
}
