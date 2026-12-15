// Texture pack memory (setting texture_pack_memory, Graphics tab): how much of the GPU a texture pack's pictures
// may take and the largest size they load at, for Aurora's streaming of them (aurora/texture.hpp,
// set_streaming_options; port/patches/aurora/0031). A pack's pictures always load on worker threads, the game's own
// drawn until each is ready; this sets the budget the least recently drawn are let go past, the largest side a
// picture loads at (its top mip levels dropped), and how much is uploaded in a frame. Auto picks for the device:
// Low on phones, tablets, Linux handhelds and machines short of memory, Medium on a Steam Deck, Maximum elsewhere (Aurora's own defaults, as before).
#include <dolphin/gx.h> // GXTexObj, for aurora/texture.hpp
#include <aurora/texture.hpp>

#include <cstdlib>

#include "port/handheld.h"
#include "port/settings.h"

#if defined(__APPLE__)
#include <TargetConditionals.h>
#endif

namespace {

const char* const kLevels[] = {"Auto", "Low", "Medium", "High", "Maximum"};

struct Level {
  uint64_t budgetMiB;
  uint32_t maxDimension;
  uint64_t uploadMiB;
};
// Low, Medium, High, Maximum
constexpr Level kLevelValues[] = {
    {512, 1024, 6},
    {1024, 2048, 8},
    {2048, 0, 12},
    {4096, 0, 12},
};

int* sLevel;
int sApplied = -1;

int autoLevel() {
#if defined(__ANDROID__) || (defined(__APPLE__) && TARGET_OS_IPHONE)
  return 1;
#else
  // Linux handhelds and machines short of memory (the smaller graphics buffers chosen): 1-2 GB shared between
  // the CPU and the GPU, so Low as on phones
  if (portHandheld() || portLowMemoryGfx()) {
    return 1;
  }
  return portSteamDeck() ? 2 : 4;
#endif
}

void tick(int /*pageOpen*/) {
  const int level = *sLevel == 0 ? autoLevel() : *sLevel;
  if (level == sApplied || level < 1 || level > 4) {
    return;
  }
  sApplied = level;
  Level l = kLevelValues[level - 1];
  // $TTYD_TEXPACK_BUDGET_MB (tests): the level's budget squeezed to this, so a test pack is let go and loaded again
  // as a big pack is on a small card
  if (const char* e = std::getenv("TTYD_TEXPACK_BUDGET_MB"); e != nullptr && std::atoi(e) > 0) {
    l.budgetMiB = uint64_t(std::atoi(e));
  }
  std::printf("[texpack] memory level %d: %u MiB, textures up to %u px\n", level, unsigned(l.budgetMiB),
              unsigned(l.maxDimension));
  aurora::texture::set_streaming_options({
      .memoryBudgetBytes = l.budgetMiB << 20,
      .maxDimension = l.maxDimension,
      .uploadBytesPerFrame = l.uploadMiB << 20,
  });
}

const bool sAdded = [] {
  sLevel = portSettingsDeclare("texture_pack_memory", 0, 0, 4);
  // Texture pack memory and Compress for the GPU (texture_packs.cpp's texture_packs_compress) one choice, in the
  // Texture packs panel (settings merge 10): Uncompressed is the compression off; the other values its Auto with
  // that level. Both keys stay as saved.
  static const char* const kMemory[] = {"Auto", "Low", "Medium", "High", "Maximum", "Uncompressed"};
  portSettingsDeclare("texture_packs_compress", 1, 0, 1);
  portSettingsAddChoiceOf("Mods", "Texture pack memory",
                          "How much graphics memory a texture pack may use: lower saves memory with less detailed "
                          "pictures; Auto picks for your device. Each pack picture is compressed as it loads (BC7 on "
                          "computers, ASTC on phones), except Uncompressed: as the files are, the most memory.",
                          0, "texture_pack_memory_choice",
                          [] {
                            const int* compress = portSettingsFind("texture_packs_compress");
                            if (compress != nullptr && *compress == 0) {
                              return 5;
                            }
                            return sLevel != nullptr && *sLevel >= 0 && *sLevel <= 4 ? *sLevel : 0;
                          },
                          [](int v) {
                            int* compress = portSettingsFind("texture_packs_compress");
                            if (compress != nullptr) {
                              *compress = v == 5 ? 0 : 1;
                            }
                            if (v < 5 && sLevel != nullptr) {
                              *sLevel = v;
                            }
                          },
                          kMemory, 6,
                          "texture pack memory vram streaming hd budget compress bc7 astc gpu uncompressed");
  (void)kLevels;
  portSettingsAddOverlay(tick, nullptr);
  return true;
}();

} // namespace
