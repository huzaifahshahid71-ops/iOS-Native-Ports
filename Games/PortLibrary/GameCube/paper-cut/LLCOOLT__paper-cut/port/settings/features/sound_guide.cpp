// Find your way by sound (port/include/port/sound_guide.h): its rows (Accessibility > Finding your way), its key
// (Where am I?, J: port/include/port/bindings.h) and its sounds. The room is looked at and the sounds are chosen by
// port/src/common/sound_guide_pc.c; here they are made and played.
//
// The sounds are Paper Cut's own, made here as they play: short tones and chimes, one kind each, so a player learns
// them by ear (none of the game's, which mean other things in it):
//   a way out     two notes rising, as a doorbell
//   a person      two soft wooden taps
//   an enemy      a low buzz falling
//   a Save Block  a bright bell
//   a Heart Block a lower, warmer bell
//   an item       three quick high sparkles
//   the way on    a soft two-note hum, rising
// Each is placed left or right by an equal-power pan; its pitch and gain come with it. The sound device is opened
// at the first sound and closed as soon as the guide is off: nothing at all for a player who never turns it on.
#include "port/companion_menu.h"
#include "port/pause_forms.h"
#include "port/savestate.h" // portSaveStateNoticeMade: the reading shown too
#include "port/settings.h"
#include "port/audio_mix.h" // salPcMono: the game's Mono
#include "port/bindings.h"
#include "port/sound_guide.h"
#include "port/speech.h"
#include "port/tr.h"

#include <imgui.h>

#include <SDL3/SDL.h>

#include <algorithm>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <vector>

namespace {

constexpr int kRate = 48000;
constexpr float kPi = 3.14159265f;

// --- the sounds ---

enum Wave { kSine, kTriangle, kBuzz, kBell };

struct Note {
  float start, length; // seconds
  float freq;          // Hz, before the voice's pitch
  Wave wave;
  float level;
  float fall; // the frequency's fall over the note (0 none, 0.2: a fifth of it)
};

struct Sound {
  const Note* notes;
  int count;
  float length;
};

const Note kWayOut[] = {{0.00f, 0.10f, 660.f, kSine, 1.0f, 0.f}, {0.10f, 0.14f, 990.f, kSine, 0.9f, 0.f}};
const Note kPerson[] = {{0.00f, 0.05f, 520.f, kTriangle, 1.0f, 0.f}, {0.09f, 0.05f, 620.f, kTriangle, 0.8f, 0.f}};
const Note kEnemy[] = {{0.00f, 0.18f, 160.f, kBuzz, 0.8f, 0.25f}};
const Note kSave[] = {{0.00f, 0.50f, 880.f, kBell, 1.0f, 0.f}};
const Note kHeart[] = {{0.00f, 0.45f, 587.f, kBell, 1.0f, 0.f}};
const Note kItem[] = {{0.00f, 0.04f, 1568.f, kSine, 0.7f, 0.f},
                      {0.05f, 0.04f, 1976.f, kSine, 0.7f, 0.f},
                      {0.10f, 0.05f, 2349.f, kSine, 0.7f, 0.f}};
const Note kWayOn[] = {{0.00f, 0.16f, 392.f, kSine, 0.9f, 0.f}, {0.17f, 0.20f, 523.f, kSine, 1.0f, 0.f}};

const Sound kSounds[PORT_GUIDE_SOUND_COUNT] = {
    {kWayOut, 2, 0.24f}, {kPerson, 2, 0.14f}, {kEnemy, 1, 0.18f}, {kSave, 1, 0.50f},
    {kHeart, 1, 0.45f},  {kItem, 3, 0.15f},   {kWayOn, 2, 0.37f},
};

float wave(Wave w, float phase) { // phase in cycles
  const float x = phase - std::floor(phase);
  switch (w) {
  case kTriangle:
    return 4.f * std::fabs(x - 0.5f) - 1.f;
  case kBuzz: // the first odd harmonics: soft, not a harsh square
    return std::sin(2 * kPi * x) + std::sin(6 * kPi * x) / 3.f + std::sin(10 * kPi * x) / 5.f;
  case kBell: // a bell's partials (inharmonic), the high ones dying first: in envelope()
  case kSine:
  default:
    return std::sin(2 * kPi * x);
  }
}

// one note's sample at t seconds into it
float noteAt(const Note& n, float t, float pitch) {
  if (t < 0.f || t >= n.length) {
    return 0.f;
  }
  const float attack = std::min(0.006f, n.length * 0.2f);
  float env = t < attack ? t / attack : 1.f;
  if (n.wave == kBell) {
    const float f = n.freq * pitch;
    env *= std::exp(-t * 7.f);
    return n.level * env *
           (std::sin(2 * kPi * f * t) + 0.45f * std::exp(-t * 9.f) * std::sin(2 * kPi * f * 2.76f * t) +
            0.25f * std::exp(-t * 14.f) * std::sin(2 * kPi * f * 5.4f * t));
  }
  // a smooth end (raised cosine over the last third), never a click
  const float tail = n.length * 0.35f;
  if (t > n.length - tail) {
    env *= 0.5f + 0.5f * std::cos(kPi * (t - (n.length - tail)) / tail);
  }
  // the frequency falling over the note: the phase is its integral
  const float f0 = n.freq * pitch;
  const float k = n.fall / n.length;
  const float phase = f0 * (t - 0.5f * k * t * t);
  return n.level * env * wave(n.wave, phase);
}

struct Voice {
  int sound;
  int at; // samples played
  float left, right, pitch;
};

SDL_Mutex* sLock;
std::vector<Voice>& sVoices = *new std::vector<Voice>; // (the device's thread's too: left allocated at exit)
SDL_AudioStream* sStream;

void SDLCALL fill(void*, SDL_AudioStream* stream, int additional, int) {
  const int frames = additional / int(sizeof(float) * 2);
  if (frames <= 0) {
    return;
  }
  std::vector<float> out(size_t(frames) * 2, 0.f);
  SDL_LockMutex(sLock);
  for (Voice& v : sVoices) {
    const Sound& s = kSounds[v.sound];
    for (int i = 0; i < frames; i++) {
      const float t = float(v.at + i) / kRate;
      if (t >= s.length) {
        break;
      }
      float x = 0.f;
      for (int n = 0; n < s.count; n++) {
        x += noteAt(s.notes[n], t - s.notes[n].start, v.pitch);
      }
      out[size_t(i) * 2] += x * v.left;
      out[size_t(i) * 2 + 1] += x * v.right;
    }
    v.at += frames;
  }
  sVoices.erase(std::remove_if(sVoices.begin(), sVoices.end(),
                               [](const Voice& v) { return float(v.at) / kRate >= kSounds[v.sound].length; }),
                sVoices.end());
  SDL_UnlockMutex(sLock);
  for (float& x : out) {
    x = std::clamp(x, -1.f, 1.f);
  }
  SDL_PutAudioStreamData(stream, out.data(), int(out.size() * sizeof(float)));
}

// the device: opened at the first sound, closed once the guide is off
bool openDevice() {
  if (sStream != nullptr) {
    return true;
  }
  if (sLock == nullptr) {
    sLock = SDL_CreateMutex();
  }
  const SDL_AudioSpec spec{SDL_AUDIO_F32, 2, kRate};
  sStream = SDL_OpenAudioDeviceStream(SDL_AUDIO_DEVICE_DEFAULT_PLAYBACK, &spec, fill, nullptr);
  if (sStream == nullptr) {
    std::printf("[soundguide] no sound device: %s\n", SDL_GetError());
    std::fflush(stdout);
    return false;
  }
  SDL_ResumeAudioStreamDevice(sStream);
  return true;
}

void closeDevice() {
  if (sStream != nullptr) {
    SDL_DestroyAudioStream(sStream); // (stops the device's thread first: no fill after this)
    sStream = nullptr;
  }
  if (sLock != nullptr) {
    SDL_LockMutex(sLock);
    sVoices.clear();
    SDL_UnlockMutex(sLock);
  }
}

// the master volume and its mute (Audio > Volume) over the guide's own
float master() {
  static int* sMute = portSettingsDeclare("mute", 0, 0, 1);
  if (*sMute) {
    return 0.f;
  }
  return float(std::clamp(portSettings()->volume, 0, 100)) / 100.f;
}

void play(int sound, float pan, float pitch, float gain) {
  if (sound < 0 || sound >= PORT_GUIDE_SOUND_COUNT) {
    return;
  }
  // equal power; the game's Mono (Sound: Mono at its file select) centres it, as the game's own sounds are: a player
  // who hears from one side only hears every sound (the spoken reading still says where)
  const float a = ((salPcMono() ? 0.f : std::clamp(pan, -1.f, 1.f)) + 1.f) * kPi / 4.f;
  static const bool sBalanceLog = std::getenv("TTYD_BUS_BALANCE") != nullptr; // (tests: as the mix's buses log)
  if (sBalanceLog) {
    static int sPlays;
    std::printf("[bus-balance] guide#%d: left/right %+.1f dB (pan %+.2f)\n", ++sPlays,
                20.0 * std::log10((std::cos(a) + 1e-9) / (std::sin(a) + 1e-9)), pan);
    std::fflush(stdout);
  }
  const float g = gain * master() * 0.3f; // (a few at once stay under full scale)
  if (g <= 0.001f || !openDevice()) {
    return;
  }
  SDL_LockMutex(sLock);
  if (sVoices.size() < 12) {
    sVoices.push_back({sound, 0, std::cos(a) * g, std::sin(a) * g, std::clamp(pitch, 0.5f, 2.f)});
  }
  SDL_UnlockMutex(sLock);
}

void say(const char* text, const char* shown) {
  portSpeechSay(text);
  if (shown != nullptr && shown[0] != 0) {
    char utf8[1024];
    portTextFromGame(shown, utf8, sizeof(utf8));
    portSaveStateNoticeMade(utf8, utf8);
  }
}

// each frame drawn: the device closed once the guide is off
void tick(int) {
  if (sStream != nullptr && !portSoundGuideOn()) {
    closeDevice();
  }
}

// Where am I? (J): nothing while the guide is off, the key then anyone's
int whereKey(int down, int repeat) {
  if (!down || repeat) {
    return 0;
  }
  return portSoundGuideAskWhere();
}

// A button for the same: a controller or a touch screen has no key for it (the Start menu's Settings has one too).
// One name for the action everywhere, the shorter: Where am I? (the key, the binding, the home row, this)
void whereSection(int) {
  ImGui::BeginDisabled(!portSoundGuideOn());
  if (ImGui::Button(portTrLabel("Where am I?##where_am_i"))) {
    portSoundGuideAskWhere();
  }
  ImGui::EndDisabled();
  ImGui::SameLine();
  ImGui::TextDisabled("%s", portTr(portSoundGuideOn() ? "Reads the room aloud." : "Turn the Sound guide on first."));
}

// The Start menu's row for it (in the Sound guide's panel, where the full page has the button): A reads the room
// aloud there and then, as the home page's Where am I? key does; it never opens the full page
int whereRows(PortPauseRow* out, int max) {
  if (max < 1) {
    return 0;
  }
  out[0] = portPauseRow("Where am I?",
                        "Says where you are: the place, the ways out, who and what is near, and the way on.", nullptr,
                        0, portSoundGuideOn() ? 0u : static_cast<unsigned>(PORT_PAUSE_ROW_DIM));
  return 1;
}

const char* whereAct(int, int dir) {
  if (dir != 0) {
    return nullptr;
  }
  if (!portSoundGuideOn()) {
    return "Turn the Sound guide on first.";
  }
  if (gPortCompanionMenu) {
    return portPauseSecondScreenAct(0, dir); // (the second screen's menu: read in the game)
  }
  portSoundGuideAskWhere();
  return "Reading where you are aloud.";
}

const PortPauseForm kWhereForm = {"Accessibility", "Where am I?", whereRows, whereAct};

const char* kModes[] = {"Off", "Things nearby", "Things nearby and the way on"};
const char* kReach[] = {"Near", "Around you", "The whole room"};
const char* kPace[] = {"Often", "Now and then", "Seldom"};

const bool sAdded = [] {
  portSettingsDeclare("sound_guide", 0, 0, 2);
  portSettingsDeclare("sound_guide_volume", 70, 10, 100);
  portSettingsDeclare("sound_guide_reach", 1, 0, 2);
  portSettingsDeclare("sound_guide_pace", 1, 0, 2);
  portSettingsAddChoice("Accessibility", "Sound guide",
                        "Soft sounds from the ways out, people, enemies, Save Blocks and items near Mario, to play "
                        "without sight. Where am I? (J, or the Start menu's Settings) reads the room aloud.",
                        0, "sound_guide", kModes, 3,
                        "find your way by sound guide blind low vision audio cues beacon navigation where am i exits "
                        "accessibility");
  portSettingsAddSlider("Accessibility", "Guide volume", "How loud the guide's sounds are.", 0, "sound_guide_volume",
                        10, 100, "%d%%", "sound guide volume loud quiet blind");
  portSettingsAddChoice("Accessibility", "Guide reach", "How far off things can be and still sound.", 0,
                        "sound_guide_reach", kReach, 3, "sound guide reach distance range far near blind");
  portSettingsAddChoice("Accessibility", "Guide pace", "How often the sounds come.", 0, "sound_guide_pace", kPace, 3,
                        "sound guide pace often how often rate speed blind");
  // (its three options in its own panel: Finding your way keeps to 8 rows a page)
  portSettingsAddSection("Accessibility", "Where am I?", "Reads the room aloud, as the Where am I? key does.", 0,
                         whereSection, "where am i say read room aloud sound guide blind controller touch");
  portSettingsSetInside("Where am I?", "Sound guide");
  portPauseAddForm(&kWhereForm);
  portSettingsSetInside("Guide volume", "Sound guide");
  portSettingsSetInside("Guide reach", "Sound guide");
  portSettingsSetInside("Guide pace", "Sound guide");
  portSoundGuideSetOutput(play, say);
  portBindingsSetHandler(PORT_BIND_WHERE_AM_I, whereKey);
  portSettingsAddOverlay(tick, nullptr);
  return true;
}();

} // namespace
