# Reprisal Differences: Menus and Front End

This page covers Reprisal's menus: how Feral reworked the game's own XML menu system, the new
menu element classes, each menu screen and how it differs from the PC, the options and the
values they store, achievements, and the press-and-hold skip. Addresses are Ghidra's (ELF
virtual address + 0x100000).

Two limits apply throughout. The menu layouts (`/feralui/*.xml`) sit in the encrypted
`data_core.pack`, so what each window contains, which text key each `TextBlock` shows and which
element type each button uses is known only where the code names it. And Ghidra did not create
functions for a large part of Feral's GUI code (both element factories, most `ZFeral*` virtuals,
`ZHM3MenuElements::ReadXML`), so those parts were read from `llvm-objdump` output and are cited
by their start address without a decompiled header.

## Summary

| Feature | PC | Reprisal |
|---|---|---|
| Menu XML | `default.xml` plus one to three files per scene from the disc (`ZHM3MenuElements::ReadXML`), plus `online.xml` | 2 to 7 files per scene from `Final\Menu\feralui\` or `feralui\`, with `_4k` sets for high-resolution screens; `online.xml` is no longer loaded |
| Element types | `ZHM3MenuFactory` and `ZStandardMenuFactory` | the same two factories with about 60 new XML element names, most backed by `ZFeral*` classes |
| Text | game locale files | Feral string table first (`HitmanBloodMoney.<key>`, then `HitmanBloodMoney.Override.<key>`), then the game's own text |
| Start screen | PRESS START, then the profile menu | TAP TO START / PRESS A; with *Skip Profile Manager* the last profile loads directly |
| Briefing | objectives, info list, details panel | Background/Details panes switched with L1/R1, a target picture panel, a scrollable objective info panel with height, weight, hair, age |
| Equipment | weapon list with details | sidearm, concealable and heavy-weapon (briefcase) slots, standard equipment list, a "no weapons selected" confirmation |
| Upgrades | `ZWeaponUpgradeSelector` | Feral weapon and item upgrade selectors with an inspect view; item upgrades (lock pick, vest, painkillers …) get their own screen |
| Inventory | `ZHM3InventoryMenu` | adds Equip/Inspect/Cancel buttons, `<<`/`>>` cycling, an illegal-item marker, place/retrieve container prompts |
| Map | pad and mouse | adds touch pan and pinch zoom, zoom in/out actions, go to player, Feral map and legend icons |
| Options | PS2's 3 game options and 11 engine options, PC 14 and 12 | 29 game options and 22 engine options (gameplay, controls, graphics presets, vibration, motion aim) |
| Invert horizontal | the PC fixed the PS2 bug that ignored the menu value | the PS2 bug is back: the option is ignored for player 0 |
| Start of a new career | mission select | the tutorial first (difficulty menu, then M00) unless M00 is complete or `SelectLevelOnIncompleteM00` |
| Skip | press a key (`DropVideo`, `DropCutSequence`) | press and hold for `SkipUIPressLength` (1.0 s) with a filling bar, in cutscenes, videos and dialogue |
| Achievements | none in the PC game code | none: `assets/Achievements/` holds a 404 page and an empty JSON object, and the game's trophy interface is a stub |

## The menu system

Blood Money's menus are `zwindows` XML windows: `ZXMLGUISystem` reads a list of XML files for
the current scene, and two factories turn each XML element name into a C++ element
(`src/engine/zwindows/xmlinterface/`, `src/hitman3/gui/menu/`). Reprisal keeps that system,
its classes and its window names, and changes three things: which files it reads, which element
names it knows, and where text comes from. Feral's source paths in asserts name the same files
as the PC: `engine/zwindows/xmlinterface/system/openmenu.cpp` and
`hitman3/gui/menu/system/hm3openmenu.cpp`.

### Menu files

**PC.** `ZHM3MenuElements::ReadXML` (`src/hitman3/gui/menu/system/hm3menuelements.cpp`) matches
the scene name with wildcards and reads `default.xml` plus the scene's files; the PC appends
`online.xml` to every list ([PC Differences: GUI and Input](../pc-differences/gui-and-input.md)).

**Reprisal.** The function at `0x175ee70` (no Ghidra function; reached through
`ZHM3MenuElements`' vtable) asks the platform layer whether to use the high-resolution set
(virtual `+0x198` of the global system object) and builds a NULL-terminated list:

| Scene name matches | Normal set | High-resolution set |
|---|---|---|
| `*postmission*` | `default`, `default_postmiss`, `postmiss`, `postmiss_accomplished`, `postmiss_breakdown`, `postmiss_bribes`, `postmiss_performance` | `default_4k`, `postmiss_4k` |
| `*bootmenu*` | `default`, `boot` | `default_4k`, `boot_4k` |
| `*hitmanbloodmoney.*` (the front end) | `default`, `default_frontend`, `frontend`, `frontend_options`, `frontend_profilemenu` | `default_4k`, `frontend_4k` |
| `*premission*` | `default`, `premiss`, `briefing` | `default_4k`, `premiss_4k`, `briefing_4k` |
| `*saveandcontinue*` | `default`, `saveandc` | `default_4k`, `saveandc_4k` |
| anything else (in game) | `default`, `briefing`, `inventory`, `default_ingame`, `ingame`, `ingame_options`, `ingame_saveload` | `default_4k`, `briefing_4k`, `inventor_4k`, `ingame_4k` |

All names end in `.xml`. As on the PC, the second `*bootmenu*` test in the front-end branch can
never match. The PC's single files are split by purpose (`*_options`, `*_saveload`,
`*_profilemenu`, the four post-mission screens), and `default_<scene>.xml` files hold shared
definitions per scene group. `online.xml` is still in the pack (`/feralui/online.xml`) but no list
names it. The `_4k` files are not in the pack's `/feralui/` index, so they live elsewhere or are
unused in this build (unresolved).

The list goes to `0x157bdf8`, which resolves each name with `0x157b478` and parses it. The
resolver tries the prefixes `Final\Menu\feralui\` and `feralui\` in that order, asks the file
system whether `<prefix><name>` exists (virtual `+0x78`), and returns the first that does; when
neither exists it returns the last prefix. The pack index lists 21 files under `/feralui/`:
`boot`, `briefing`, `default`, `default_frontend`, `default_ingame`, `default_postmiss`,
`frontend`, `frontend_options`, `frontend_profilemenu`, `ingame`, `ingame_options`,
`ingame_saveload`, `inventory`, `online`, `postmiss`, `postmiss_accomplished`,
`postmiss_breakdown`, `postmiss_bribes`, `postmiss_performance`, `premiss`, `saveandc`
(readable in the index of `assets/data_core.pack` near offset 0x2af00). The game's
`otherxml\` files (`difficultysettings`, `money`, `notoriety`) are resolved the same way with
`Final\` and `otherxml\` (strings at `0x157bc94`).

**Window-closed hook.** `ZHM3MenuElements::WindowClosed` (`0x175f168`, no Ghidra function) keeps
the PS2 tests (`MissionBriefing`, `TrainingBriefing`, `IngameMenu`, `TutorialMenu`,
`InventoryMenu`, `LoadSuccessMenu`, `LoadErrorMenu`) and adds `TrainingBriefing*` by wildcard and
`TutorialPopup`, each reporting the menu closed to the GUI (`0x16ed350`).

### Element factories

Each XML element is built by name. Reprisal has the same two factories as the PC, both missing
from Ghidra's function list; the tables below were read from their `strcmp` chains and the
constructor and vtable each branch installs.

**Game factory** (`ZHM3MenuFactory::GUIElementFactory`, code from `0x175f6c4` to `0x17623ac`).
It keeps every PS2 and PC element except the online ones and `LaunchDemo`, and adds:

| XML name | Class | What it is |
|---|---|---|
| `MainMenuWindow`, `OptionWindow` (window factory) | `ZMainMenuWindow`, `ZOptionWindow` | windows derived from `ZStandardWindow` (below) |
| `GamePausedTextblock`, `GamerTagTextBlock`, `Header` | `ZGamePausedTextblock`, `ZGamerTagTextBlock`, `ZHeader` | PC-era text blocks kept |
| `HSpinboxLabelled` | `ZFeralHM3HSpinbox` | left/right spin box bound to an option, with a label |
| `ExecuteOnSelected`, `OpenOnSelected` | `ZFeralExecuteOnSelected`, `ZFeralOpenOnSelected` | run an action or open a window when the element gains focus |
| `CycleInventory` | `ZFeralCycleInventory` | `<<` / `>>` arrows that cycle the inventory category |
| `InventoryButton`, `InventoryText` | `ZFeralInventoryButton`, `ZFeralInventoryText` | Equip / Inspect / Cancel prompts and the category text of the inventory |
| `IllegalItem` | `ZFeralIllegalItem` | "Illegal item" / "Detected during frisk" marker on an inventory entry |
| `OpenBriefingMenu` | `ZFeralOpenBriefingMenu` | the pause menu's briefing button |
| `BriefingText`, `MissionRewardText` | `ZFeralBasicBriefingText`, `ZFeralMissionRewardText` | briefing text and the `$%d` reward line |
| `OpenCheats` | `ZFeralOpenCheats` | opens the cheat menu (see [Gameplay Rules](gameplay-rules.md)) |
| `TutorialPopup` | `ZHM3TrainingInfo` | a second name for the training window, used for Feral's tutorial and hint popups |
| `ContinueButton` | `ZFeralContinueButton` | continue after loading, with save-error handling |
| `BriefingTargetPicture`, `BriefingTargetDetails`, `BriefingObjectiveInfo` | `ZFeralBriefingPicture`, `ZFeralBriefingDetails`, `ZFeralBriefingObjectiveInfo` | the new briefing panels |
| `BriefingInfoActivate`, `BriefingDetailsActivate` | `ZFeralInfoActivateButton`, `ZFeralDetailsActivateButton` | switch the briefing between Background and Details |
| `BriefingSidearmButton`, `BriefingConcealedButton`, `BriefingBriefcaseButton` | `ZFeralSidearmButton`, `ZFeralConcealedButton`, `ZFeralBriefcaseButton` | the three loadout slots |
| `CheckForWeapons` | `ZFeralCheckWeapons` | start-mission button that warns when no weapon is chosen |
| `StandardEquipment` | `ZFeralStandardEquipment` | list of the standard kit |
| `OpenItemUpgradeScreen` | `ZOpenItemUpgradeScreen` | opens the item-upgrade screen |
| `UpgradeInspect` | `ZFeralUpgradeInspect` | 3D inspect view of an upgrade |
| `FeralWeaponUpgradeSelector`, `FeralItemUpgradeSelector` | `ZFeralWeaponUpgradeSelector`, `ZFeralItemUpgradeSelector` | the new upgrade lists |
| `OpenUpgradeWeaponSelect` | `ZOpenUpgradeWeaponSelect` | opens the weapon list of the upgrade screen |
| `LastCloudSyncedTextBlock` | `ZLastCloudSyncedTextBlock` | "last cloud sync" time |
| `DisablerToggleOption` | `ZDisablerToggleOption` | toggle that enables or disables other elements (`EnablesWhat`, `DisablesWhat`) |
| `ControlLayoutMenu` | `ZFeralControlLayoutMenu` | the control-scheme page |
| `ControlLayoutDeleteButton`, `ControlLayoutCustomiseButton`, `ControlLayoutCycleButton` | `ZControlLayout…Button` | delete, customise, previous/next scheme |
| `ExternalAppGraphic` | `ZExternalAppGraphic` | "opens in another app" icon (`ExternalAppIcon#*`) |
| `FeralSkipProfileToggleOption` | `ZFeralSkipProfileToggleOption` | the *Skip Profile Manager* toggle |
| `LastStandTextBlock` | `ZLastStandTutorialTextBlock` | last-stand tutorial text |
| `VibrationToggle`, `VCPVibrationToggle` | `ZFeralVibrationToggleOption`, `ZFeralVCPVibrationToggleOption` | vibration toggles |
| `OptionsButtonPrompt` | `ZFeralOptionButtonPrompt` | the {leftright} CHANGE / {ZW_SELECT} TOGGLE prompt |
| `EnumerateProfilesHeader` | `ZEnumerateProfilesHeader` | profile menu header with `(n/max)` |
| `ConfictingControlsConfirmation` (sic) | `ZFeralConflictingOptions` | aim assist / motion aim conflict dialog |
| `SelfPositioningScrollHeader` | `ZSelfPositioningScrollHeader` | header that follows a scroll region |
| `ZContinueToNextMission` | `ZContinueToNextMission` | post-mission continue |
| `GraphicTier`, `ForceDeviceCheck` | `ZGraphicTier`, `ZForceDeviceCheck` | graphics tier selection (`Tier1` … `Tier5`); see [Rendering and Platform](rendering-and-platform.md) |
| `LoadSceneReplay`, `LoadSceneUncomplete`, `ResetActiveController`, `FadeGraphic`, `CompleteMission`, `HM3ToggleOption` | as named | scene loading, fades, toggles |
| `CheckForNonConcealableWeapons`, `LimitSaves`, `SaveGameCountTextBlock`, `LimitSaveGameTextBlock`, `QuitLevel`, `SignOutProfile`, `LevelCompletedBeforeLoadNextScene` | as named | PC-era elements kept |
| `ShowTBYBInfo`, `ShowTBYBInfoPostMission` | `ZShowTBYBInfo`, `ZShowTBYBInfoPostMission` | trial-version information (not described further) |

**Engine factory** (`ZStandardMenuFactory::GUIElementFactory`, code around `0x1581a00`). After
the PS2 and PC elements (`ZGuiEdit`, `Slider`, `TextBlock`, `OpenWindow` …) it adds:

| XML name | Class | What it is |
|---|---|---|
| `Component`, `ComponentWithScroll` | `ZComponentWindow`, `ZComponentWindowWithScrollArea` | containers; the second scrolls (`ScrollAreaSizeX/Y`, `ScrollOffsetX/Y`, `ExtraScroll`) |
| `GUIList`, `GUITable`, `Animation`, `GUIToggle` | `ZGUIList`, `ZGUITable`, `ZAnimation`, `ZGUIToggle` | list, table, animation, checkbox |
| `ShowSupportDialog` | `ZShowSupportDialog` | opens `SupportQRCodePopup` |
| `OpenURL`, `ContactSupport` | `ZOpenURL`, `ZContactSupport` | open a Feral URL; build a support request |
| `HSpinbox`, `HSpinboxText` | `ZFeralHSpinbox`, `ZFeralHSpinboxText` | spin box of numbers or of `HSpinboxTextItem` children |
| `ScrollRegion` | `ZFeralScrollRegion` | scrollable region with a scrollbar (`Scrollbar*`) |
| `AdvancedOptions` | `ZAdvancedOptions` | opens Feral's platform settings page `general` |
| `CloseAndResetOptions` | `ZCloseAndResetOptions` | closes the window and restores the option defaults |
| `RotatingGraphic`, `StartGame`, `DifficultyGradientGraphic`, `ControllerGraphic`, `SaveTipGradientGraphic` | as named | front-end graphics (`ControllerLayoutXbox` picture, difficulty and save-tip panels) |
| `KeybindingsGUIList` | `ZKeybindingsGUIList` | keyboard binding list (only with `EnableKeyboardRebinding`; see [Controls, Camera and Aiming](controls-camera-aim.md)) |
| `CloseAndOpenInventory` | `ZCloseAndOpenInventory` | closes the pause menu and opens the inventory |
| `FullGameButton` | `ZBuyFullGameButton` | the trial's UNLOCK FULL GAME button |

Every element now also reads a common set of Feral attributes in `ZNavigator`'s and
`IGUIElement`'s `readParams` (strings at `0x1562e80` – `0x1562f80` and `0x156e73c` –
`0x156e8f4`): `ReceiveAllInput`, `ReceiveAllTaps`, `ReceiveAllGamepadInput`,
`CanFocusWithGamepad`, `BlockMouseSelect`, `GamepadFocus`, `PositioningRequiresController`,
`HitboxW`/`HitboxH`/`HitboxAnchor`, `SafeTextWidth`/`SafeWidthShrinkAnchor`, `FontScale`,
`FontScalingCentre`, `ForceUppercase`, `AlwaysRemoveIconsFromText`, `AddActivateButtonAsPrompt`,
`AddPromptInfront`, `ClickOnFocus`, `TakeFocus`, `Hide`; windows add `PopOnBack`,
`RollBackWindow`, `HorizNavSpacing`, `DesiredResolution`, `ShrinkToFit`, `AddOverlayFrame`,
`BackgroundMask`, `UpdateOnControllerChange`, `UseBackgroundIngame`, `PauseEngine` (strings at
`0x158c1e8` – `0x158c484`). A trial filter (`TBYBX`, `TBYBY`, `TBYBOnly`, `TBYBHidden…`,
`UnavailableInTBYB`) hides or greys elements in the trial. The names show what they do; their
code was not read element by element.

### Text and the Override strings

**PC.** `ResourceCollection::GetResourceText` looks a key up in the level's locale resources.

**Reprisal.** `ResourceCollection::v2` (`0x13ecb90`) first tries Feral's string table, with two
prefixes in order: `HitmanBloodMoney.<key>` and `HitmanBloodMoney.Override.<key>`. The first hit
is cached in a map on the collection and returned. Only when neither exists (and the caller did
not ask for Feral text only) does it fall back to the game's own resource (`0x13eca74`). The
strings file, `assets/<lang>.lproj/Localizable_Game.strings`, holds both kinds:

- `HitmanBloodMoney.InGame.*`: 551 new UI strings (`build/reprisal/ingame_strings.txt`), named in
  the code and in the menu XML. Some have platform variants (`InGame.AND.*`, `.iOS.*`, `.SWI.*`);
  Feral's string layer picks the variant for the running platform (inferred from the names).
- `HitmanBloodMoney.Override.*`: 1,603 replacements for the game's own text, 403 shared and 400 per
  platform (Android, iOS, Switch). The key is the game's resource path with `/` written as `_`
  (inferred from the keys, for example `AllLevels_Items_Custom_SniperRifle_Shortname`). By
  count, platform variants included: item names and descriptions (555), upgrade descriptions (471, rewritten as short
  bullet lists such as `{bullet_square} LESS RECOIL`), mission objective details (217, target
  heights and weights given in feet and pounds, for example `6'2 ft`, `205 lbs`), interface
  text (174: option labels such as SIMPLIFY STRANGLE for `AutoCrouchWhenTighteningFiberWire`,
  bribe texts, save-limit and difficulty texts, the credits, which now begin "Hitman: Blood Money
  HD"), newspaper articles and weapon names in the newspaper statistics (146), costume names (12),
  map legend names (8), and a few save/load messages and action names.

## Menu element classes

Classes are grouped by screen. "PC-era" means the name is in the PC's factory or in
[PC Differences: GUI and Input](../pc-differences/gui-and-input.md) but not in `src/`; "Feral"
means new in Reprisal. Addresses are vtable slots unless noted (`v5` is `Click`, `v12` `Setup`,
`v22` `SetText` or the text update of text blocks, following the `ZNavigator` and `ZTextBlock`
vtables).

| Class | Origin | Behaviour |
|---|---|---|
| `ZMainMenuWindow` | PC-era | `ZStandardWindow` subclass. Its slot 8 (`0x174ebfc`) runs when it becomes active again. If an options window has just closed (flag `0x3745864`, cleared here) and the `DefaultScene` preference is empty or `hitmanbloodmoney.gms` (the front end), it reopens the window stack recorded by `ZOptionWindow` (`0x3745868`) and opens `SaveProfileMenu`, so changed options are saved to the profile |
| `ZOptionWindow` | Feral | `ZMainMenuWindow` subclass for the options windows. `v4` (`0x174ee5c`) records the open window stack in `0x3745868`/`0x3745870`; `Click` (`0x174edf4`) sets the flag above and closes |
| `ZAdvancedOptions` | Feral | `Click` (`0x1570550`) opens Feral's native settings screen at the `general` page and pauses the game |
| `ZCloseAndResetOptions` | Feral | `Click` (`0x156f4a8`) closes the window and restores the defaults, behind the RESTORE DEFAULTS confirmation (from the name and strings) |
| `ZCloseAndOpenInventory` | Feral | `Click` (`0x156f558`) closes the pause menu and opens the inventory (from the name) |
| `ZFeralHSpinbox`, `ZFeralHSpinboxText`, `ZFeralHM3HSpinbox` | Feral | spin boxes: `ButtonGraphicLeft`/`ButtonGraphicRight` arrows, `Padding`, `ReportSelectedTo`; the text version's items are `HSpinboxTextItem` children; the HM3 version binds to an option (`OptionOffset`) and looks its label up in `AllLevels/Interface` (`0x172c750`) |
| `ZFeralScrollRegion` | Feral | scroll area: `Width`, `Height`, `CameraXOffset/YOffset`, `ExtraScroll`, `ButtonOffset`, `OnlyCheckButtonsVertically`, `ElementToDetermineHeight`, `ShrinkHeightForContent`, `GiveFocusOnHover`; touch scrolling through `ScrollXTouch` |
| `ZComponentWindow`, `ZComponentWindowWithScrollArea` | Feral | container windows; the scroll version adds a scrollbar and touch drag |
| `ZKeybindingsGUIList` | Feral | `ZGUIList` subclass listing keyboard bindings (`KeybindingsScroll`) |
| `ZFeralControlLayoutMenu` | Feral | control-scheme page, see [Options menus](#options-menus) |
| `ZControlLayoutDeleteButton`, `…CustomiseButton`, `…CycleButton` | Feral | delete a custom touch layout, open the layout editor, step to the previous or next scheme |
| `ZDisablerToggleOption` | Feral | `ZHM3ToggleOption` that greys the elements named in `DisablesWhat` and enables those in `EnablesWhat` |
| `ZFeralVibrationToggleOption`, `ZFeralVCPVibrationToggleOption` | Feral | toggles that show ENABLED/DISABLED (`InGame.On`/`InGame.Off`) with `ToggleOn#`/`ToggleOff#`/`ToggleOnGray#` graphics; they ask the input manager for the active device and use the grey graphic when it cannot vibrate (inferred) |
| `ZFeralSkipProfileToggleOption` | Feral | reads and writes the `SkipProfileManager` preference instead of a profile option (`0x17431e4`, `0x17431fc`); shows `RedGradientSelectionBox*` when focused |
| `ZFeralConflictingOptions` | Feral | `Click` (`0x173b04c`) confirms the aim assist / motion aim conflict, see [Options](#options) |
| `ZFeralOptionButtonPrompt` | Feral | an `OpenOnSelected` that shows the prompt for the focused option: `InGame.AdjustSetting` ({leftright} CHANGE) or `InGame.Toggle` ({ZW_SELECT} TOGGLE), with special cases for `AdvancedGraphicsOpener` and `ControlLayoutOpener` (from the strings at `0x173ade8` – `0x173aebc`) |
| `ZEnumerateProfilesHeader` | Feral | profile menu header with ` (n/max)` in colour `ffd1ca00` (`0x173f3d4`) |
| `ZSelfPositioningScrollHeader`, `ZHeader` | PC-era / Feral | header text, the first one placed by its scroll region (`ScrollRegionName`) |
| `ZLastCloudSyncedTextBlock` | Feral | `0x173fc98`: CLOUD SYNC DISABLED when the `CloudSavesEnabled` preference is off; otherwise the time of the last cloud sync, or "Never" |
| `ZLoadGameTextBlock`, `ZSaveGameCountTextBlock`, `ZLimitSaves` | PC-era, changed | save and load menus, see [Save and load](#save-and-load) |
| `ZLastStandTutorialTextBlock` | Feral | `0x17411e0`: `InGame.LastStandTutorialTextSingular` when one headshot is needed, else `InGame.LastStandTutorialText` with the count |
| `ZStatBloodMoneyText`, `ZStatCareerEarningText`, `ZStatFrenzyKillerText`, `ZStatLevelRatingText` | PC-era | statistics text blocks; each `Setup` (`0x1752dbc`, `0x1752e48`, `0x1752ed4`, `0x1752f60`) moves the element 50 px right (adds 50.0 to its x) and calls the `ZTextBlock` setup. No factory branch creates them (unresolved where they are built) |
| `ZGamePausedTextblock`, `ZGamerTagTextBlock` | PC-era | pause header, profile name |
| `ZFeralBriefingPicture`, `ZFeralBriefingDetails`, `ZFeralBriefingObjectiveInfo`, `ZFeralInfoActivateButton`, `ZFeralDetailsActivateButton`, `ZFeralBasicBriefingText`, `ZFeralMissionRewardText`, `ZFeralOpenBriefingMenu` | Feral | briefing, see [Briefing](#briefing) |
| `ZFeralSidearmButton`, `ZFeralConcealedButton`, `ZFeralBriefcaseButton`, `ZFeralSelectedWeapons`, `ZFeralStandardEquipment`, `ZFeralCheckWeapons` | Feral | equipment, see [Equipment](#equipment-and-weapon-selection) |
| `ZFeralUpgradeSelector`, `ZFeralWeaponUpgradeSelector`, `ZFeralItemUpgradeSelector`, `ZFeralUpgradeInspect`, `ZOpenUpgradeScreenBase`, `ZOpenItemUpgradeScreen` | Feral | upgrades, see [Upgrades](#weapon-and-item-upgrades) |
| `ZFeralInventoryButton`, `ZFeralInventoryText`, `ZFeralCycleInventory`, `ZFeralIllegalItem` | Feral | inventory, see [Inventory](#inventory-and-containers) |
| `ZFeralTextBase` | Feral | base of the small text elements (`Text` attribute) |
| `ZFeralContinueButton` | Feral | continue after a load; opens `LoadSaveErrorMenu` with `CorruptSaveWarning` or `VersionMismatchWarning` when the save failed (`LoadCorrupted`) (from strings) |
| `ZFeralOpenCheats`, `ZFeralExecuteOnSelected`, `ZFeralOpenOnSelected` | Feral | open the cheat window; run or open on focus |
| `ZFeralSkipUI` | Feral | the hold-to-skip bar, see [Skip](#press-and-hold-skip) |
| `ZFeralSkipLastStandUIGamepad` | Feral | the pad version of SKIP LAST STAND (`InGame.LastStandSkip`, `{ZW_START}`) |
| `ZContactSupport`, `ZShowSupportDialog`, `ZOpenURL` | Feral | help and support, see [Help and support](#help-and-support) |
| `ZExternalAppGraphic` | Feral | icon on buttons that leave the app |
| `ZBuyFullGameButton`, `ZShowTBYBInfo`, `ZShowTBYBInfoPostMission` | Feral | trial screens |
| `ZLocationMenu` | Feral debug | shares its vtable slots with `ZSimpleDebugMenu` (`0x1395cc8`, `0x138c08c` …); a debug teleport list, not a player menu (inferred) |
| `ZGuiToggleBribes` (`…Civi`, `…Police`, `…Identity`) | PC-era | post-mission bribe toggles; text from the Override strings |

## Menu screens

### Boot, start screen and profiles

**PC.** The press-start screen (`ZPressStart`) waits for a key, then the profile menu
(`ZEnumerateProfiles`, `ZCreateProfile`, `ZEnterProfileName`) lets the player pick or create a
career.

**Reprisal.** The prompt depends on the input: TAP TO START (touch), `{ZW_SELECT} START` (mouse),
`{ZW_L1} + {ZW_R1} START` (pad) (`InGame.TapToStart`, `InGame.ClickToStart`,
`InGame.PressAToStart`, `InGame.TapRedText`, in `ZPressStart` at `0x173ba14` – `0x173bc3c`).
`ZPressStart::Click` (`0x173bfe0`) then:

```
on Select (event 0x112) or the start action:
    if SkipProfileManager:
        enumerate the profiles
        name = LastUsedProfile preference
        list = element "ProfileList" of window "LoadProfileMenu"
        if list selects name (result 2):
            send Click 0x108 to that entry      # loads the profile at once
            return
    open the profile menu as on the PC (Click 0x108)
```

`SkipProfileManager` has no registered default (its getter `0x11a9a68` falls back to off,
inferred) and is set by the SKIP PROFILE MANAGER toggle
(`InGame.SkipProfileManager`, values `InGame.OnSkipProfileManager` / `OffSkipProfileManager`).
The profile option slot that once held it is renamed `NOLONGERUSED_SkipProfileManager`
(game option 17, below), so older profiles' value is ignored.

The profile menu header shows the count of careers (`ZEnumerateProfilesHeader`), profiles saved
by an older version are marked `[OLD]` in red (`InGame.OldProfileVersion`, `ZProfileList::v2` at
`0x174f288`, governed by `ProfileVersioningWarningLevel`), the name field shows "Enter a name"
when empty (`InGame.EmptyProfileNamePlaceholder`), and CHANGE PROFILE asks "Unsaved progress on
this profile will be lost." Deleting a profile shows DELETING… and "Deletion successful.";
saving shows SAVING… and the platform's "do not turn off your device" text.

### Main menu and mission select

The main menu is a `MainMenuWindow`. Its options pages are `OptionWindow`s; leaving them from
the front end writes the profile through `SaveProfileMenu` (above). Mission selection keeps the
PC's `LevelList`, `DifficultySelectMenu` and `SelectMissionMenu` windows (`0x1763994`). The
new-game button (`ZStartGame`'s `Click`, `0x157086c`) checks whether the profile has completed
M00 (`0x17d8f64` on the career at game data `+0x14b8`). If it has, or `SelectLevelOnIncompleteM00`
is set, it goes on to mission selection as before (`ZEnterGame`'s handler `0x156efd0`);
otherwise it prepares M00 (`0x17d8158`) and opens `DifficultySelectMenu`, so a new career starts
with the tutorial (see [Gameplay Rules](gameplay-rules.md)). The Hideout is listed with "Sharpen your shooting skills
and get to know your weapons at the Hideout." (`InGame.HideoutDescription`). A trial build marks
later missions UNAVAILABLE IN TRIAL VERSION and shows an UNLOCK FULL GAME entry
(`InGame.BuyFullGame`); this page does not describe the trial further.

### Briefing

**PC.** `briefing.xml` lays out the objectives (`ZHM3Objectives`), the info list
(`ZHM3InfoList`) and a details panel (`ZHM3BriefingDetail`) with a picture and slider text
(`src/hitman3/gui/menu/elements/briefingmenu.cpp`).

**Reprisal.** The PC classes remain, and Feral adds a two-pane briefing:

- **Background and Details.** `ZFeralInfoActivateButton` (`0x17314e0`) and
  `ZFeralDetailsActivateButton` (`0x173167c`) show one pane and hide the other: BACKGROUND
  (`InGame.Info`, the info list) or DETAILS (`InGame.Details`). The pad switches with L1/R1
  (`InGame.InfoDetailsButtonPrompt` = `{ZW_L1} {ZW_R1} Background/Details`). The windows are
  `FeralBriefingInfo` and `FeralBriefingDetails`, with the activators `FeralBriefingInfoActivate`
  and `FeralBriefingDetailsActivate` (`0x1731134`).
- **Target picture** (`ZFeralBriefingPicture::Setup`, `0x172e3e0`). Shows `<target>Picture`,
  with `_4k` appended on high-resolution screens, beside the objective buttons
  (`NewBriefingObjectiveButton*`) over `MissionBriefingBackground*`; M04 is special-cased (its
  picture set differs; the exact change was not read).
- **Target details** (`ZFeralBriefingDetails::Setup`, `0x172eda0`). Rows for Height, Weight,
  Hair and Age read from `<mission>/MissionObjectives/<n>/<field>` (`AllLevels/Interface`
  labels), headed DETAILS, using the colour sets `Green` and `Yellow` (which rows get which
  colour was not read).
- **Objective info** (`ZFeralBriefingObjectiveInfo`, constructor `0x172fd00`, 2,416 bytes).
  A scrolling text panel with its own scrollbar (`ScrollbarTop*`, `ScrollbarBottom*`) built from
  `%s/MissionObjectives/%s/ObjectiveDetail` and `WhoOrWhat`, with a prompt
  `BackgroundDetailsPrompt` and an `ObjectivesBack` button. VIEW ALL (`InGame.ViewAllObjectives`,
  `InGame.ViewAllInfo`) opens the full list; an empty list says "No info available".
- **Reward.** `ZFeralMissionRewardText` prints the contract fee as `$%d` (`REWARD`).
- **Briefing button in the pause menu.** `ZFeralOpenBriefingMenu::Setup` (`0x172ddc4`) hides
  the button in the Hideout and relabels it TUTORIAL (`InGame.Tutorial`) in M00.
- **Prompts.** `{ZW_SELECT3} BRIEFING`, `{ZW_SELECT4} PLAY BRIEFING`, `{ZW_SELECT3} EXAMINE`,
  `{ZW_SELECT3} SKIP`; the briefing video uses the hold-to-skip bar.

The `SkipBriefings` preference skips the briefing altogether ([Gameplay Rules](gameplay-rules.md)).

### Equipment and weapon selection

**PC.** `ZWeaponSelector` lists the owned weapons; `ZSelectedWeapons` shows the chosen ones;
`ZCheckForNonConcealableWeapons` warns when a weapon cannot be hidden
(`AllLevels/Interface/Dialog/NonConcealableWeaponDialog`).

**Reprisal.** The loadout is three slots and a fixed kit:

| Slot | Element | Label | Empty text |
|---|---|---|---|
| Sidearm | `BriefingSidearmButton` (`ZFeralSidearmButton`) | `InGame.Sidearm` "Sidearm" | NO SIDEARM |
| Concealable weapon | `BriefingConcealedButton` (`ZFeralConcealedButton`) | `InGame.ConcealedWeapon` | NO CONCEABLE WEAPON (sic) |
| Heavy weapon (in the briefcase) | `BriefingBriefcaseButton` (`ZFeralBriefcaseButton`) | `InGame.BriefcaseWeapon` "Heavy Weapon" | NO HEAVY WEAPON |
| Standard equipment | `StandardEquipment` (`ZFeralStandardEquipment`) | `InGame.StandardEquipment` | — |

Each slot button shows the chosen item's `AllLevels/Items/<item>/Shortname` and picture
(`ZFeralSelectedWeapons::SetButtonTextAndGraphic`, by `EHM3ItemCategory`), or `AddWeaponPlus*`
when empty. The standard-equipment list reads `AllLevels/Items/` and adds the owned item
upgrades by name (`CrattSchultzLockPick`, `ImprovedLockPick`, `FlexibleFlakVest`, `FlakVest`,
`KevlarVest`, `Painkillers`, `ImprovedBinocularOptics`, `EnhancedBombRemote`, `Adrenaline`,
`FoilPaddedSafeSuitcase`, and "2x RU-AP Mines" as `InGame.TwoMines`) (strings at
`0x17357ac` – `0x17359d0`). The non-concealable warning is headed NON-CONCEALABLES.

**Start check.** `ZFeralCheckWeapons::Click` (`0x173abe8`):

```
on Click:
    clear the loadout iterator (game data +0x2ff8)
    for each selected item (game data +0x14b8):
        if its category (0x166eb5c) <= 2:      # a weapon category
            ZCheckForNonConcealableWeapons::Click   # the PC's check, then start
            return
    open the window named by the NoWeaponsWindow attribute
```

The window is the confirmation NO WEAPONS SELECTED, "Start the mission with standard equipment
only?" (`InGame.NoWeaponsConfirmationHeader`, `InGame.NoWeaponsConfirmation`). Its attributes are
`Scene`, `Window` and `NoWeaponsWindow` (`0x173acd0`).

### Weapon and item upgrades

**PC.** `ZWeaponUpgradeSelector` and `ZItemUpgradeSelector` with `ZUpgradeInfo`, opened by
`ZOpenUpgradeScreen` ([PC Differences: GUI and Input](../pc-differences/gui-and-input.md) has the
PC's mouse changes).

**Reprisal.** The PC selectors remain; Feral adds `ZFeralUpgradeSelector` with two subclasses
for weapons and items (`v5` at `0x1733418`, `v12` at `0x1732ba4`):

- each upgrade is a button (`UpgradeButtonGraphic`) with its `Name` from
  `AllLevels/Upgrades/ItemUpgrades/` or the weapon's upgrade list; bought upgrades use the
  `PurchasedColorSet`; unavailable ones say `NotAvailable`;
- `UpgradeInspectButton` opens `ZFeralUpgradeInspect` (`v12` at `0x1756bbc`), a `ZUpgradeInfo`
  subclass that shows the upgrade's 3D model; `ClosePrompt` closes it;
- a buy prompt `{ZW_SELECT} UPGRADE` (`InGame.UpgradeItem`) or `UPGRADE {ZW_SELECT4}`
  (`Buttons/Upgrade`, overridden), CUSTOMIZE `{ZW_SELECT3}` (`InGame.Upgrade`), and UPGRADE
  REQUIRED when a prerequisite is missing (`InGame.UpgradeDependencyHeader`);
- the list scrolls with the right stick or the mouse wheel (`{rightstick}`, `{ZW_MWHEELUP}`)
  and has its own scrollbar.

`ZOpenUpgradeScreenBase::Setup` (`0x17399a8`) draws the opener with a checkbox
(`WhiteCheckboxFrame*`, `WhiteCheckboxWithCheck*`) and greys it with `WeaponUpgradeOOS` when no
upgrade is available; `ZOpenItemUpgradeScreen` opens the item list, `ZOpenUpgradeScreen` the
weapon list (`UpgradeType`).

### Inventory and containers

**PC.** `ZHM3InventoryMenu` (`inventorymenu.cpp`) and the container menu of
`ingamemenus.cpp`.

**Reprisal.** Feral's assert path names the same `hitman3/gui/menu/elements/inventorymenu.cpp`
(`0x1743c64`). Additions:

- `ZFeralInventoryButton` (`0x172d2bc`, `0x172d384`, `0x172d664`): `{ZW_SELECT} EQUIP`,
  `{ZW_SELECT3} INSPECT`, `{ZW_CANCEL} CANCEL`, chosen by the focused item (`InventoryType`);
  equipped items say (EQUIPPED) and an empty container (EMPTY).
- `ZFeralCycleInventory` (`0x172b45c`, `0x172b618`): `<<` and `>>` buttons, and the action
  `CycleRight`, that step the inventory category (`InventoryMenu`).
- `ZFeralIllegalItem` (`0x172c8b8`): an icon `IllegalItemIcon_4k` with "Illegal item", or
  `DetectedDuringFriskIcon_4k` with "Detected during frisk", on items a frisk would find.
- Holding the inventory button opens it; when a weapon runs dry with OUT OF AMMO HOT-SWAP on, the
  inventory opens by itself (`InGame.OutOfAmmoPopupText` explains it once; see
  [Gameplay Rules](gameplay-rules.md)).
- **Container menu.** `0x170d200` and `0x1716a68` draw the place/retrieve list: empty slots read
  `<Empty>` and the prompt "Place/retrieve items" (`InGame.ContainerMenu_*`), with the
  `PlaceRetrieve` binding shown as TAP, PRESS or HOLD. `0x1715cc0` and `0x171a92c` label the
  confirm button PLACE %s or RETRIEVE %s with the item's short name, and Cancel with
  `{ContainerMenuClose}`.

### Pause menu

The in-game menu keeps the PC's `IngameMenu`. Feral's entries and dialogs, by their strings:
EXIT TO MAIN MENU with "Are you sure you want to quit to the Main Menu?"; RESTART
(`{ZW_SELECT3} RESTART`, RESTART MISSION?) and the PC's warning, overridden to "In-mission saves
will be lost."; `CloseAndOpenInventory` to jump to the inventory; the briefing button above; the
options pages; and HELP & SUPPORT. Labels for the pad (`InGame.*.GamepadLabel_*`, "View
Objectives", "Pause" …) feed the controls diagram ([Controls](controls-camera-aim.md)).

### Map

**PC.** `CIngameMap` (`src/hitman3/gui/ingamemap.cpp`) reads `MapLegend`, `MapSelect`,
`MapCameraLeft/Right/Up/Down`, `MapMoveUp/Down`, `MapPrev`, `MapNext` and `Map`.

**Reprisal.** The constructor (`0x16fa930`) adds `MapCameraRightTouch`, `MapCameraDownTouch`,
`MapMoveDownTouch`, `MapPinchDistance`, `MapPinchX`, `MapPinchY`, `MapZoomIn`, `MapZoomOut` and
`MapGoToHitman`: the map pans by dragging, zooms by pinching or with the zoom actions, and
recentres on 47 (`{MapGoToHitman} PLAYER LOCATION`). The prompts are `{leftright} CHANGE FLOOR`
and SELECT FLOOR (floor list), `{ZW_SELECT3} KEY` (legend), `{MapZoomOut}{MapZoomIn} ZOOM`.
`0x16f8c00` builds Feral's icon layers: `FeralMapIconGroup` for the map and
`FeralLegendIconGroup` for the key, cloning `FeralMapIcon_Placeholder` as `FeralMapIcon_<type>`
(with `_Neutral` variants), scaled by `MapIconScale` (11). The map's own legend names are partly
overridden (CIVILIAN, POLICE). Icon drawing and the minimap are on [HUD](hud.md).

### Newspaper and statistics

**PC.** `ZStatisticsTest::ControlMoveSmooth` pans and zooms the newspaper with the stick and
the `StatIn`/`StatOut` actions.

**Reprisal.** The statistics screen's constructor (`0x1781fac` – `0x1782254`) adds
`StatUpTouch`, `StatInTouch`, `StatLeftTouch`, `StatPinchDistance`, `StatPinchX`, `StatPinchY`
(drag to pan, pinch to zoom). `0x177ec28` builds an on-screen bar over a gradient
(`NewspaperMenuGradientBg`) with a CONTINUE button and the prompts `{leftstick} Pan` and
`{StatOut}{StatIn} Zoom` (`{StatOut} Zoom` with a keyboard). The articles are partly rewritten
through the Override strings (146 entries). The post-mission statistics keep the PC's screens
(`ZMissionBreakDown`, `ZLevelPerformanceViolence/Noise`, the bribe toggles), with level-stat
labels and payouts (`Gross`, `RatingBonus`, `SuitRetrieval`, `CustomWeaponsRetrieval`,
`TotalPayment`) in the PC's text blocks (strings `0x173d264` – `0x173e148`).

### Save and load

**PC.** `ZLimitSaves`, `ZSaveGameCountTextBlock` and the save list
(`src/hitman3/gui/menu/elements/loadsave.cpp`); the difficulty limits come from the difficulty
settings.

**Reprisal.** The save rules are on [Gameplay Rules](gameplay-rules.md). The menus:

- **Save count in the header** (`ZSaveGameCountTextBlock`, `0x1740b9c`): the header
  `AllLevels/Interface/Headers/SaveGameMenu` formatted `%s (%d/%d)` with the saves used and
  allowed, or `%s (%s)` with UNLIMITED.
- **Limit popup** (`ZLimitSaves`, `0x173a8e0`): when the limit is reached it opens the
  `LimitSaveDialog`, `NoSavesDialog` or `LoadDisable` window named in its attributes. The body is
  `InGame.SaveLimitPopupBody`: "{savesnumber} save files are allowed when playing on
  {difficultyname} difficulty.", where `{difficultyname}` is the frontend name of Normal, Expert
  or Pro and a count of 0 reads "No" (`InGame.Zero`) (strings at `0x174079c` – `0x1740960`).
  A tip says "On higher difficulty levels, in-mission saves are limited. Use them wisely."
- **Load list** (`ZLoadGameTextBlock`, `0x1740318`, and `0x1773284`): each save shows
  LAST SAVED: and its date and time, or the PC's corrupted-save text; `<NEW SAVE>` starts a new
  slot; OVERWRITE asks "Are you sure you want to overwrite '%s'?"; loading asks LOAD? "Are you
  sure you want to load '%s'? Any unsaved progress will be lost."; "No save files available." when
  empty.
- **Load errors** (`ZFeralContinueButton`): a corrupted save opens "Your save file is corrupted
  and cannot be loaded. Continue to attempt to load a recovery autosave."; a save from an older
  version shows "Warning: This save was created on an old version of the game! It may not work
  correctly!" (`SaveVersioningWarningLevel`).
- **Cloud sync** (`ZLastCloudSyncedTextBlock`): the time of the last sync, "Never", or Cloud Sync
  Disabled.
- **Continue without saving** after a mission: CONTINUE WITHOUT SAVING? with a warning that
  progress may be lost.

### Options menus

The options are split into GAMEPLAY, CONTROLS, GRAPHICS (with ADVANCED GRAPHICS) and SOUND
pages, each an `OptionWindow`. Every option is listed in [Options](#options). Page-specific
behaviour:

- **Controls: control scheme** (`ZFeralControlLayoutMenu::Setup`, `0x1725594`). Shows the scheme
  name (`ControlLayoutNameText`), a picture of the pad (`ControllerImage`) with a label per button
  (`ControllerLabel_<control>`, filled from `HitmanBloodMoney.InGame.GamepadLabel_<action>`, with
  `(PRESS)`/`(HOLD)` hints in the `HoldColorHint` colour), or, for touch, a preview of the virtual
  pad (`VCPPreviewPad`, `ActionAreaPreview`, `VCPPreviewLabel_*`), and the buttons
  `ControlLayoutCycleLeftButton`, `ControlLayoutCycleRightButton`, `ControlLayoutCustomiseButton`
  and `ControlLayoutDeleteButton`. The schemes are CLASSIC (ORIGINAL CAMERA) and MODERN (ENHANCED
  CAMERA) for a pad (`GamepadLayout`), CLASSIC and MODERN for the keyboard (`KeyboardLayout`,
  marked (MODIFIED) after rebinding), and DEFAULT, LEFT-HANDED, HIGHER, HIGHER LEFT-HANDED and
  CUSTOM %d for touch (`VCPSelectedLayout`). Customise opens the layout editor (CONTINUE, CANCEL,
  EXIT WITHOUT SAVING?); Delete removes a custom layout (DELETE?). The schemes themselves are on
  [Controls](controls-camera-aim.md) and [Touch Controls](touch-controls.md).
- **Graphics.** OPTIMISATION PRESET, PRESET OVERRIDE and ADVANCED GRAPHICS. The advanced page opens
  with a disclaimer ("Default presets offer the best balance … use the Defaults button to return
  to presets.") and has `{ZW_SELECT3} DEFAULTS`. With `DisableGraphicsMenuFade` the scene behind
  the graphics menu is not dimmed ([below](#disablegraphicsmenufade)). What the presets set is on
  [Rendering and Platform](rendering-and-platform.md).
- **Restore defaults.** RESTORE DEFAULTS, "Are you sure you want to restore defaults?", then
  `CloseAndResetOptions`.
- **Language** (Switch only, `InGame.SWI.Language*`): the game must restart. On Android the
  language is in the system settings screen (`res/xml/standard_settings_generic.xml`).
- **Advanced options** (`ZAdvancedOptions`): opens Feral's native settings (language, analytics,
  crash reports, Google Play sign-in and Drive saves, clear preferences or data on launch,
  prioritise touch).

### Death and last stand

When 47's health reaches zero in a mission that allows it, the last stand begins; its rules are
on [Gameplay Rules](gameplay-rules.md). The menus involved: a tutorial popup
(`LastStandTutorialPopup`, `0x1699660`) the first time, with LAST STAND and the text
"When your health drops to zero you enter Last Stand and must fight to survive. Land %d headshots
before bleeding out to gain a second wind. Success will grant five seconds of invincibility."
(singular form for one headshot); the objective line "Land %d headshots" / "Land a headshot";
and `{ZW_START}: SKIP LAST STAND` on a pad (`ZFeralSkipLastStandUIGamepad`, `0x17329bc`). The
death cutscene can be skipped (SKIP, "Press {ZW_START} to skip").

### Hideout and tutorial popups

On entering the Hideout a popup says "Welcome to the Hideout. Here you can let your hair down and
get to know your weapons in safety." (`InGame.EnterHideoutPopupText`). Tutorial hints use the
`TutorialPopup` window (a `ZHM3TrainingInfo`) with HINT and `{ZW_SELECT3} SKIP` / CLOSE
(`0x1722b0c`); Feral rewrote the M00 tutorial texts per input (`InGame.Tutorial_*_Gamepad`,
`_M&K`, `_Touch`, `GamepadClassic`, `GamepadModern`) and added hints such as HEADLINES and
UNPACKING THE SNIPER RIFLE. Their triggers are on [Gameplay Rules](gameplay-rules.md).

### Help and support

HELP & SUPPORT (`InGame.SupportMenuTitle`) has CONTACT SUPPORT, FAQS, PRIVACY POLICY and OPEN
SOURCE LICENSES:

- `ZOpenURL` (`0x156f7a4`) opens a URL from its `URL` attribute or from a Feral setting
  (`Feral.FeralStoreURL`, `Feral.FeralSupportURL`, default `https://support.feralinteractive.com/`,
  with a `Prefix` and `SupportURL`; `faqs` selects the FAQ page). Leaving the app first asks
  LEAVE HITMAN: BLOOD MONEY — REPRISAL? and the button carries `ExternalAppGraphic`.
- `ZContactSupport::Click` (`0x156ff1c`) gathers the save data and the audio configuration
  (`SaveData`, `audio.txt`, `AudioConfig`) for a support request.
- `ZShowSupportDialog::Click` (`0x15704bc`) opens `SupportQRCodePopup`: "To contact our Support
  team, scan the QR code or visit hitmanbloodmoney.feralinteractive.com."

### Help overlay

Feral's framework has a help overlay (`CFeralHelpOverlay`, `CFeralHelpOverlayRenderer`,
`HelpOverlayPropertyManager`) drawn over the game; its content comes from the framework and was
not examined.

### Trial

The Android release offers a trial ("Try Before You Buy"): the first mission is free, and an
UNLOCK FULL GAME screen offers the rest in one purchase. Elements marked `UnavailableInTBYB` are
greyed with UNAVAILABLE IN TRIAL VERSION. How the trial is unlocked is out of scope.

## Options

**PC.** Two option interfaces: the engine's `ZDefaultOptions`
(`src/engine/zwindows/xmlinterface/system/defaultoptions.cpp`, 11 options on the PS2, 12 on the
PC with `UseEAX`) and the game's `ZHM3Options` (`src/hitman3/gui/menu/system/hm3options.cpp`, 3 on
the PS2, 14 on the PC with the render options).

**Reprisal.** Both grow. A menu element names an option; the interface maps the name to an index
(`0x1576d78`, `0x1764424`) and reads or writes it. Values are stored in the profile's settings
object through Feral's typed accessors (virtual `+0x88` reads an integer, `+0x90` a bool, `+0xa0`
writes a bool, `0x14e4ec4` writes an integer). When a mission is running, game options also go
straight to the player object (game data `+0x1480`), so they take effect at once. Every change is
reported to Feral's analytics as `Feral.HitmanBloodMoney.OptionChanged` with `OptionName`,
`ValueOld`, `ValueNew` and `UserType` (`ZDefaultOptions::v8`, `0x15784e0`).

### Engine options (`ZDefaultOptions`)

Index order from the constructor (`0x15765e4`); setter `0x1577364`, getter `0x15770ac`, set-all
`0x1577e58`, get-all `0x1577c78`.

| # | Option | Menu label (`InGame.*` or game text) | Values | Notes |
|---|---|---|---|---|
| 0–4 | `Audio_Volume_Sfx`, `_Dialog`, `_Music`, `_Ambience`, `_Movie` | the game's SOUND page; MOVIE VOLUME is overridden text | 0–100 | applied to the mixer as value / 100 |
| 5 | `MouseSensitivity` | the game's | slider | stored as value / 5.0 |
| 6 | `InvertVertical` | the game's | on/off | `0x14fad1c(value != 0, player)` |
| 7 | `InvertHorizontal` | the game's | on/off | **the PS2 bug is back**: the setter (`0x1577704`) calls `0x14fad2c(player != 0, player)`, ignoring the menu value, as the PS2's `ZDefaultOptions::SetOption` does; the PC passed `value != 0` ([PC Differences: GUI and Input](../pc-differences/gui-and-input.md)). So player 0 can never invert the horizontal axis through this option |
| 8 | `Subtitles` | the game's | on/off | stored in a global flag (`0x329fb8c`) read by the subtitle code |
| 9 | `ShowBlood` | the game's | on/off | writes `WantBlood`; turning it off also removes the blood stains, splatters and trails already in the scene (`rBloodStains`, `rBloodSplatters`, `rBloodTrails`) |
| 10 | `Vibration` | GAMEPLAY VIBRATION / RUMBLE | on/off | writes `VibrationMode`; turning it on plays a test vibration |
| 11 | `Brightness` | — | slider | new |
| 12 | `Gamma` | — | slider | new (the PC's gamma was a render option) |
| 13 | `FieldOfView` | FIELD OF VIEW | slider | new |
| 14 | `GraphicsPreset` | OPTIMISATION PRESET | BATTERY SAVER, GRAPHICS, PERFORMANCE, PERFORMANCE+ | new |
| 15 | `AdvancedGraphicsPreset` | DEVICE PRESET | LOW, MEDIUM, HIGH | new |
| 16 | `AdvancedGraphicsFrameLimitIndex` | FRAME RATE LIMITER | index | new |
| 17 | `VirtualControllerVibration` | VIRTUAL CONTROLLER VIBRATION | on/off | new |
| 18 | `VibrationStrength` | RUMBLE STRENGTH | level | new; a change plays a test vibration at strength 1.0 |
| 19 | `VCPAimInputStyle` | AIM STYLE | JOYSTICK-STYLE, TRACKPAD-STYLE | new |
| 20 | `MotionAimEnabled` | MOTION AIM | on/off | new; turning it on while aim assist is on opens `ConflictingControlsMotionAim` instead |
| 21 | `MotionAimSensitivity` | MOTION AIM SENSITIVITY | slider | new |

The PC's `UseEAX` is gone. Where the graphics values go is on
[Rendering and Platform](rendering-and-platform.md); the aim values on
[Controls](controls-camera-aim.md).

### Game options (`ZHM3Options`)

Index order from the table built at `0x17640e0`; getter `0x1764850`, setter `0x1764da8`. The
default is the value returned when the profile has no entry.

| # | Option | Menu label | Values | Default | What a change does |
|---|---|---|---|---|---|
| 0 | `AutoAim` (with `Lockon`) | AIM ASSIST | 0 off, 1 aim slowdown, 2 lock-on | 1 or 2, see below | writes `AutoAim` and `Lockon` and sets both on the player |
| 1 | `PipCam` | PIP CAM | on/off | on (`PipCamEnabled`) | |
| 2 | `AutoCrouchWhenTighteningFiberWire` | SIMPLIFY STRANGLE | on/off | 2 (read as an integer) | |
| 3–12 | `GfxTextureResolution` … `GfxWeatherEffects` | — | — | — | names kept from the PC, no effect (the setter ignores 3–12) |
| 13 | `Autoreload` | AUTO RELOAD | on/off | on | |
| 14 | `OutOfAmmoHotSwap` | OUT OF AMMO HOT-SWAP | on/off | on | |
| 15 | `PreferFirstPerson` | AIM PERSPECTIVE | ORIGINAL (on) / ENHANCED (off) | off | |
| 16 | `GraphicsPresetOverridden` | PRESET OVERRIDE | on/off | off | turning it off returns the advanced preset to the device's and, if the optimisation preset is PERFORMANCE+ (3) on a device whose preset is not 2, sets it to 2; then reapplies the graphics settings |
| 17 | `NOLONGERUSED_SkipProfileManager` | — | — | — | replaced by the `SkipProfileManager` preference |
| 18 | `AllowInstinctMode` | INSTINCT MODE | on/off | on | |
| 19 | `UseFeralMinimap` | MINIMAP | on/off | on | |
| 20 | `AllowAlerts` | ALERTS | on/off | on | |
| 21 | `UseGazeHighlight` | HIGHLIGHT INTERACTABLE OBJECTS | on/off | on | |
| 22 | `UseAimIndicator` | VIEW RETICLE | on/off | on | |
| 23 | `VCPSelectedLayout` | CONTROL SCHEME (touch) | 0 … | 0 | |
| 24 | `GamepadLayout` | CONTROL SCHEME (pad) | 0 CLASSIC, 1 MODERN (inferred order) | 1 | re-applies aim assist to the player |
| 25 | `KeyboardLayout` | CONTROL SCHEME (keyboard) | as above | 1 | re-applies aim assist |
| 26 | `TrackpadAcceleration` | TRACKPAD ACCELERATION | level | 5 | |
| 27 | `TrackpadSensitivity` | TRACKPAD SENSITIVITY | level | 5 | |
| 28 | `ColourCorrection` | COLOUR CORRECTION | index | 1 | passed to the renderer at once |

**Aim assist value.** With `WorkaroundClassicAimAssist` on (the default), lock-on is not offered
under the Classic schemes: the getter returns 1 where the stored value would be 2, and the setter
stores `AutoAim = (v == 1) or (classic and v > 0)`, `Lockon = (v == 2) and not classic`. Choosing
1 or 2 while `MotionAimEnabled` is on opens `ConflictingControlsAimAssistAutoAim` or
`…LockOn` (CONTROL CONFLICT, "Enabling Aim Assist will disable Motion Aim. Do you want to
continue?") instead of storing; `ZFeralConflictingOptions::Click` (`0x173b04c`) applies the
choice, writes `AutoAim`/`Lockon`, updates the `AimAssistSpinBox` and turns off the
`MotionAimToggle`. The opposite dialog ("Enabling Motion Aim will disable Aim Assist.") guards
`MotionAimEnabled`. What aim slowdown and lock-on do is on [Controls](controls-camera-aim.md).

### Options that are preferences, not profile values

`SkipProfileManager` (the SKIP PROFILE MANAGER toggle) is a device preference, so it applies to
every profile. The [Preferences table](README.md) lists the rest of the menu preferences, which
are not in any menu: `SkipUIPressLength`, `SliderGamepadSpeed`, `FillTextEntriesWithDefault`,
`DisableGraphicsMenuFade` and `FeralUIModeOverride` (next section).

### Labels without an option in code

These option labels exist in `ingame_strings.txt` but no option name above matches them; they
are bound in the encrypted XML (unresolved which option each writes): DEPTH OF FIELD, POST
PROCESSING (`PostProcessing` is a rendering preference), JUMP DOWN (`InGame.FastDismount`),
HOLD/TAP choices (`InGame.Hold`, `InGame.Tap`, `InGame.Press`), USAGE STATISTICS and PRIVACY
(Switch only).

## Achievements

**PC.** The game code in `src/` has no achievements, and the PC release has none.

**Reprisal.** None are defined in this build:

- `assets/Achievements/achievements.xml` is 18 bytes, the text "HTTP 404 Not Found", and
  `statistics.json` is an empty object; Feral's build fetched them from a server that returned
  an error.
- The game's trophy interface, `ZSysTrophyWintel` (vtable at `0x3064118`, functions
  `0x14f5a94` – `0x14f5acc`, destructor `0x1510834`), is a stub: every slot returns nothing, 0 or
  1. Nothing the game does reaches an achievement service through it.
- Feral's framework keeps per-user achievement state in the preference `Achievements-<user>`
  (`0x1260f8c`) and has Google Play hooks (`awardAchievement`, `setAchievementSteps`,
  `showAchievements`), but no game code calls them (no caller found).

So there are no achievements to list or award; the conditions in other releases of Reprisal are
not recoverable from this APK.

## Skip, sliders and text entry

### Press-and-hold skip

**PC.** Cutscenes and videos are dropped by tapping `DropVideo` or `DropCutSequence`.

**Reprisal.** `ZFeralSkipUI` replaces the tap with a hold. The object (constructor `0x173182c`)
holds three input handles, `DropVideo`, `TapSelectLocationX`, `TapSelectLocationY`, and four
GUI elements: background, filling, box and text (`FeralSkipBackground`, `FeralSkipFilling`,
`FeralSkipBox`, `FeralSkipText`, with `…Winpic` pictures, created in `0x1732070`). It is used by
`ZCutSequencePlayer` (`0x1409700`), `ZVideoPlayer` (`0x14c2424`), `ZHM3DialogControl`
(`0x166d244`) and two other sequences (`0x17d3b90`, the funeral's `RequiemTap`, and
`0x17d4948`).

Layout (`0x1731bdc`, on each press): the text is `InGame.VideoSkipPrompt` ("Tap and Hold to
Skip") for touch and `InGame.VideoSkipPromptGamepad` ("Hold {skipvideo} to Skip") for a pad;
its font height is screen height × 0.33 / the UI scale; the box is anchored at x = 0.95 ×
screen width and y = screen height × 0.067 on a phone or × 0.134 on other devices, and its
width is the text width, at least 332 px (field `+0x94`).

Per frame (`0x173190c`), with times in game ticks of 1/1024 s:

```
if not enabled: return false
now   = game time
held  = DropVideo is down
if held and not was_held:                  # press starts
    start_pos  = tap position
    start_time = now
was_held = held
if held:
    moved   = distance(tap position, start_pos) >= 40 px
    showing = not moved and start_time >= opened_time + 716   # 0.7 s after the skip UI was enabled
else:
    showing = false
    if previously showing: released_time = now
visible = showing or (released_time != 0 and now - released_time < 256)   # 0.25 s linger
fill    = min(1, (now - start_time) / 1024 / SkipUIPressLength)
set the filling's width to fill × box width
skip    = showing and the filling has reached the box width
return skip
```

`opened_time` is the game time stored when the owner enables the skip UI (the function ending
at `0x17324ac`, which also sets the enabled flag); the draw function (`0x17324b4`) likewise draws nothing until 717
ticks have passed unless the bar is already showing. `SkipUIPressLength` defaults to 1.0 s
(getter `0x11a5db0`). So a held press skips after 1 s; a press that drags 40 px or more (a
camera swipe) never skips; and presses that begin in the first 0.7 s after a cutscene or video
starts are ignored, so the tap that started it cannot skip it.

### `SliderGamepadSpeed`

**PC.** A slider moves one step per left/right event.

**Reprisal.** In the slider's input update (`0x159c94c`), when the pad is the active device and
the slider has focus, two hold counters (`+0x270` left, `+0x274` right) count the frames each
direction has been held (reset to 0 on release). When only one direction is held and its count is
a multiple of `SliderGamepadSpeed` (default 5, read once into `0x37390e0`), the slider moves one
step (`+0x170`) that way. So a held direction steps on frames 5, 10, 15 …; the first step comes
on the fifth frame.

### `FillTextEntriesWithDefault`

Registered on (default true) with a getter at `0x11a5a3c` and a setter at `0x11a5b94`, but no
code calls either (no direct call found). Its name suggests the profile-name entry is filled with
a default name; the `ZGUIEdit` element instead shows `EmptyTextPlaceholder` ("Enter a name")
when empty. Unresolved whether anything reads it.

### `DisableGraphicsMenuFade`

**PC.** Opening a menu window dims the scene behind it.

**Reprisal.** With `DisableGraphicsMenuFade` on (the default), `ZXMLGUISystem`'s window open
(`0x15836ac`) and close (`0x1584460`) code checks the window name. Opening `GraphicMenu` sets the
two blend values of the menu backdrop object (game data `+0x14a0`, fields `+0xcc` and `+0xd0`) to
(0.0, −1.0) (`0x16f0ae8`); leaving it sets them back to (1.0, 1.0) (`0x16f0adc`). The effect is
that the scene stays visible, undimmed, while graphics settings change (inferred from the
values). The open path also handles `MainMenu` and `SwapProfileConfirmation` (logo and
`rLoadProfileMonitor`), as the PC does.

### `FeralUIModeOverride`

Not registered (no default). The UI-mode function `0x11b3608` reads it once: `phone` → 1,
`tablet` → 2, `switch` → 3, `original` → 0, anything else → 4 (detect the device). The caller
`0x11b35c4` maps 1, 2, 3 to the values 2, 1, 3 used by the GUI (2 means phone). The phone/other
split chooses the skip box position above and the UI widths `PhoneTargetUIWidth` /
`TabletTargetUIWidth` ([HUD](hud.md)).

## Port

The port has no reimplementation of these menus: `port/` reads the disc's PS2 menu XML and
keeps its options, and none of `port/builtin_mods/reprisal_*` touches the front end.

## Unresolved

- The content of every `/feralui/*.xml` window: which option each label writes, which text
  blocks exist, layout. Only element and window names the code uses are known.
- Where the `_4k` menu files come from: the high-resolution branch of `ReadXML` names them but
  the pack's `/feralui/` index does not list them.
- Who builds `ZStatBloodMoneyText`, `ZStatCareerEarningText`, `ZStatFrenzyKillerText` and
  `ZStatLevelRatingText` (no factory branch).
- The exact M04 special case of `ZFeralBriefingPicture`.
- The values of `GamepadLayout` (which index is Classic) and of the aim-assist spin box labels,
  which come from the XML.
- `FillTextEntriesWithDefault` has no caller.
- Most `ZFeral*` virtual functions were not decompiled by Ghidra; their descriptions above come
  from the disassembly's strings and calls, not a full reading.
