// More accessibility and comfort (idea ballot 2): their rows. Each its own switch:
// - Music dips (music_duck, Audio > Volume, on): the music dips under Read text aloud and the partner voices
//   (port/src/common/audio_mix_pc.c, portMusicDuckHold);
// - Hazard outlines (hazard_outline, Accessibility > Finding your way, off; Things to try): what hurts, outlined
//   in a bright colour (port/src/aurora/hazard_view_aurora.c);
// - Auto-turn pages (auto_pages, Accessibility > Hearing and reading, off; Things to try): message pages turn
//   themselves after a reading time (port/src/common/auto_pages_pc.c);
// - Install expiry (install_expiry_warn, General > Tips, on; iOS only): a sideloaded install about to run out
//   (port/src/aurora/ios_expiry_aurora.c).
// Battle status on one key is a binding (Controls > Bindings, port/src/aurora/battle_status_aurora.c).
#include "port/settings.h"

#ifdef __APPLE__
#include <TargetConditionals.h>
#endif

namespace {

constexpr unsigned kPlay = PORT_SETTING_CHANGES_PLAY;

int onIos() {
#if defined(TARGET_OS_IOS) && TARGET_OS_IOS
  return 1;
#else
  return 0;
#endif
}

const bool sAdded = [] {
  portSettingsDeclare("music_duck", 1, 0, 1);
  portSettingsAddToggle("Audio", "Music dips",
                        "While Read text aloud speaks or a partner voice plays, the music dips and comes back after.",
                        0, "music_duck", "music duck dip voice speech read aloud tts lower quieter partner voices");
  portSettingsDeclare("hazard_outline", 0, 0, 1);
  portSettingsAddToggle("Accessibility", "Hazard outlines",
                        "What hurts in the field is shaded or ringed in a bright pink: spikes and electric floors, "
                        "water that hurts, fire bars and Bullet Bills.",
                        0, "hazard_outline",
                        "hazard danger spikes lava fire outline high contrast low vision see highlight projectile");
  portSettingsDeclare("auto_pages", 0, 0, 1);
  portSettingsAddToggle("Accessibility", "Auto-turn pages",
                        "Message pages turn themselves after time to read them, longer for longer pages. A choice "
                        "still waits for you. Not online.",
                        kPlay, "auto_pages",
                        "auto advance text message pages turn automatic reading mash a button hands free");
  portSettingsDeclare("install_expiry_warn", 1, 0, 1);
  portSettingsAddToggle("General", "Install expiry",
                        "From three days before a sideloaded install runs out, a daily reminder to refresh it in "
                        "AltStore or SideStore. Your saves stay.",
                        0, "install_expiry_warn", "iphone ipad ios install expire expiry refresh altstore sidestore");
  portSettingsSetShown("install_expiry_warn", onIos);
  return true;
}();

} // namespace
