#ifndef OPENBLOOD_INCLUDE_HITMAN3_GUI_OSDSOUND_H
#define OPENBLOOD_INCLUDE_HITMAN3_GUI_OSDSOUND_H

// Sound indices of the OSD sound definition set (ZGameData::GetAudioOSDInterface).
// Names are the debug enumerators, prefixed because several collide with other enums.
enum EOSDSound {
    OSDSND_Weapon_Select = 0,
    OSDSND_Weapon_Scroll = 1,
    OSDSND_StartGame = 2,
    OSDSND_Select_Upgrade = 3,
    OSDSND_Scroll = 4,
    OSDSND_Select = 5,
    OSDSND_Map_Zoom = 6,
    OSDSND_Map_Open = 7,
    OSDSND_Inventory_Close = 8,
    OSDSND_Inventory_Open = 9,
    OSDSND_Inventory_Scroll = 10,
    OSDSND_Error = 11,
    OSDSND_Cancel = 12,
    OSDSND_Back = 13,
    OSDSND_MissionBriefing = 14,
    OSDSND_Ambient = 15,
    OSDSND_InScopeCamera = 16,
    OSDSND_Hint_PipDisabled = 17,
    OSDSND_Hint_ExclamationMark = 18,
    OSDSND_Hint = 19,
    OSDSND_Binocular_ZoomIn = 20,
    OSDSND_Binocular_ZoomOut = 21
};

#endif
