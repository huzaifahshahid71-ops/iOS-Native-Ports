// The in-game menu: GameMenu.swift builds it, and the gamepad's menu button opens it (DmGamepad.m). It holds the controller layout and the launcher
// settings the running game takes at once (front_ios.m dm_setting_live); the other settings stay on the settings screen before the game starts.
#pragma once
#include <stdbool.h>

#ifdef __cplusplus
extern "C" {
#endif
void *dm_game_menu(void);   // GameMenu.swift: a retained UIMenu, rebuilt each time it opens
void front_screenshot_take(void);   // front_ios.m: clean async screenshot of the next presented frame → Photos (fallback: DM_ALBUM_DIR / Documents/album)
int dm_pad_layout(void);   // DmGamepad.m: 0 = 2D, 1 = 3D, 2 = Tap (DM_GAME_PAD_LAYOUT's numbers)
bool dm_pad_layout_offered(int layout);   // Tap only in handheld mode
void dm_pad_layout_set(int layout);   // releases every touch first, and is saved for the next start
void dm_gamepad_opacity(const char *value);   // DM_TOUCH_OPACITY, 0.10 to 1.00
void dm_gamepad_touch_feedback(bool on);   // DM_TOUCH_HAPTICS
bool dm_pad_can_edit(void);   // DmGamepad.m: the touch controls are on the screen
void dm_pad_edit(void);   // opens the controls editor; every change is saved at once
bool dm_pad_opacity_editable(void);   // GameMenu.swift: no env file or launch override fixes DM_TOUCH_OPACITY
void dm_pad_opacity_save(const char *value);   // GameMenu.swift: saved as the settings screen saves it
bool dm_setting_live(const char *env, const char *value);   // front_ios.m: value NULL asks whether the running game takes env at once; otherwise applies it
#ifdef __cplusplus
}
#endif
