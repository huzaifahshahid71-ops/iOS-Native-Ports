#ifndef OPENBLOOD_PORT_ENGINE_SYSTEM__SDL_INPUTPORTSDL_H
#define OPENBLOOD_PORT_ENGINE_SYSTEM__SDL_INPUTPORTSDL_H

#include "openblood/engine_types.h"

class ZActionManager;
class ZActionMapTree;

// Button prompts. The port shows keyboard and mouse controls while no gamepad is
// connected or the keyboard or mouse was used last (inputpromptsdl.cpp).
bool InputKeyboardPrompts();
int32 InputPadBindingSlot(int32 button);
// LT held with the modern layout: the shoulder camera, armed or not.
bool InputShoulderFocusHeld();
// The shoulder camera is up (Reprisal's camera mode 10), which LT held does not
// always bring: not during a link action such as a throw, with a human shield or
// on a climb (poseoffsetoverridesdl.cpp). It caps the modern layout's speed.
bool ReprisalShoulderCameraActive();
// The modern layout drives 47 from the pad (not the keyboard and mouse or the
// touch controls): its throw mode and fast dismount apply.
bool InputModernPadDrives();
// The modern keyboard and mouse layout (openblood.reprisal_aim "modern_kbm",
// SModernKbmSDL) is on; it drives 47 (the keyboard and mouse are in use, the
// PC version's controls); either modern layout drives him.
bool InputModernKbmLayout();
bool InputModernKbmDrives();
bool InputModernDrives();
// Prompts name the modern keyboard and mouse layout's keys: it is on and the
// prompts are the keyboard's (InputKeyboardPrompts).
bool InputModernKbmPrompts();
// Reprisal's throw mode as ThrowItem is to read it (ZHM3InputControl::
// m_bThrowItem, inputcontroloverridesdl.cpp), and the throw state
// (EModernThrowStateSDL) ZHitmanActionThrowItem::Update reads
// (throwoverridesdl.cpp).
bool InputModernThrowItem();
int32 InputModernThrowState();
// FastDescend: RS held on a ladder, drainpipe or climbing wall.
bool InputModernFastDescend();
// The touch controls' Reprisal layout drives 47: its crouch button held past
// its hold is FastDescend (*pbHeld), as RS is the modern layout's.
bool InputTouchFastDescend(bool *pbHeld);
// Reprisal's JUMP DOWN prompt applies: the pad (modern layout) or the Reprisal
// touch layout drives 47 on a ladder, drainpipe or climbing wall (0x1718bf4
// shows it for movement types 10, 17 and 18).
bool InputModernFastDescendPrompt();
// Reprisal's M13 heartbeat on the pad (effect 13, or its echo, effect 14), with
// openblood.reprisal_aim "vibration" on.
void InputRumbleHeartbeat(bool bEcho);
// The shoulder camera's and its aim assist's factor for the look input, beside
// the aim slowdown mod's (InputSetLookScale).
void InputSetAimLookScale(float fScale);
// The right stick (or the input script's) is tilted past the dead zone: it
// breaks the aim assist's lock.
bool InputLookStickMoved();
// The captured mouse moved this frame, before the sensitivity: it breaks the
// lock too.
bool InputMouseLookMoved();
// Reprisal's "pad active" (input device mode 2): the pad drives the game. The
// port's game-controller flag is also set by the touch controls, which Reprisal
// counts as a device of their own (mode 3).
bool InputPadActive();
// Takes the bindings and the stick dead zone again after they changed
// mid-game (the launcher's settings over the game).
void InputApplySettings();
// OPENBLOOD_TRACE_MODERN=1 logs the modern layout's and the Reprisal camera's
// workings (read once).
bool PortTraceModern();
// The text a prompt shows for an action or pad button ("[ENTER]") in keyboard
// mode, or 0 to show the pad icon.
const char *InputPromptKeyText(const char *pszAction);
// The pad control bound to an action, skipping the keyboard and mouse half of a
// combined gameplay binding.
const char *InputPromptPadName(const char *pszAction);
// The label of the controller button bound to a PS2 button ("[A]", "[RB]") when the
// button icons are not PlayStation ones, or 0 to show the PS2 glyph.
const char *InputPromptPadLabel(const char *pszPadName);
// The keyboard text or the pad label for an action, or 0 for the PS2 picture.
const char *InputPromptLabel(const char *pszAction);
// The modern controller layout (openblood.reprisal_aim "modern"): Feral's "Modern
// (Enhanced Camera)" layout of Hitman: Blood Money - Reprisal, laid over the
// launcher's bindings (sysinputsdl.cpp, SModernPadSDL). Its Instinct button (RB
// held, or Q with the modern keyboard and mouse layout), which the Instinct mod
// reads beside its own binding.
bool InputModernLayout();
bool InputModernInstinctHeld();
// The label of the button that runs an action or pickup list entry
// (ZHM3ActionControl::EHM3Action) under the modern layout: "B" drags a body, "Y"
// takes clothes, "X" strangles, pushes, takes or knocks out a human shield and
// places or retrieves an item, "A" does the rest. The player's bindings and the
// pad's own lettering apply; PlayStation glyphs give "CROSS" and the like.
const char *InputModernActionButton(int32 eActionType);
// The same under the modern keyboard and mouse layout: the key or mouse button
// its action is bound to (Back drags, Reload takes clothes, Melee strangles and
// places, Interact the rest; "E", "MIDDLE CLICK"), bare, or "UNBOUND".
const char *InputModernActionKey(int32 eActionType);
// What a modern keyboard and mouse action (EModernKbmAction) is bound to, as a
// prompt names it, bare: its first binding, or the alternate when that is empty
// ("E", "RIGHT CLICK", "WHEEL" for both wheel directions); "" when unbound.
const char *InputKbmActionLabel(int32 lAction);
// The FastDescend button: the modern layout's right stick as the pad names it,
// or "crouch" for the touch controls' crouch button ({crouch} in Reprisal).
const char *InputModernFastDescendButton();
// What the modern layout's buttons ask of the GUI, carried out by
// ZGui::ClassFrameUpdate: an action or pickup list entry, the scope, or leaving the
// inventory, list or container unchanged. Taking them clears them; they lapse
// unless taken within a quarter of a second.
enum EInputModernRequest {
    INPUT_MODERN_CANCEL = 1,
    INPUT_MODERN_DRAG = 2,
    INPUT_MODERN_CLOTHES = 4,
    INPUT_MODERN_MELEE = 8,
    INPUT_MODERN_PLACE = 16,
    INPUT_MODERN_SCOPE_IN = 32,
    INPUT_MODERN_SCOPE_OUT = 64,
    // The inventory, opened at once (D-left or D-right tapped).
    INPUT_MODERN_INVENTORY = 128,
    // A tapped: the first action list entry that is not a drag or melee move,
    // else the pickup list's first entry.
    INPUT_MODERN_INTERACT = 256
};
uint32 InputModernTakeRequests();
// The PS2 slot whose bound button does the given PS2 button's job under the modern
// layout (the action, such as "DropItem", may be 0), or -1 where the plain mapping
// applies: menus, cut sequences, or the layout off.
int32 InputModernPromptSlot(int32 lButton, const char *pszAction);
// The PC version's extra movie skip key (Video.DropVideo, hold(kb,esc)).
bool InputVideoSkipKey();
// Suppresses held movie-skip keys/buttons until released so skipping a movie
// cannot leak ZW_CANCEL / ZW_SELECT into a menu that opens right after it
// (such as M00's TrainingBriefing after M00_Star).
void InputConsumeVideoSkipKey();

// The port can run faster than the PS2's 30 gameplay frames a second. Code that
// moves by a fixed amount each frame multiplies it by this: the part of a 1/30 s
// frame the current frame covers (1 at 30 frames a second, about 0.21 at 144).
float PS2FrameFraction();

// Key bindings (sysinputsdl.cpp): a keyboard key bound in 47's controls; whether
// the disc's bindings are loading; the merge of the disc's pad binding of one of 47's
// actions with the PC version's keyboard or mouse one; the first digital control of a
// device in a binding.
void InputRegisterGameplayKey(int key);
// ZActionMapTree::m_eMods flag of a merged keyboard-and-pad binding
// (PortMergeGameplayBinding, ZActionMapTree::Digital); the game uses bits below it.
enum { PORT_ACTION_COMBINED_INPUT = 64 };
extern bool g_bPortLoadingDiscBindings;
bool PortMergeGameplayBinding(ZActionManager *pManager, ZActionMapTree *previous, ZActionMapTree *&incoming);
bool PortTreeFindDigitalControl(const ZActionMapTree *pTree, int device, int *piControl);
// The PC version's key rebinding (pc_mouse): whether a binding holds a device's
// digital control, and unbinding those controls (they get device -1).
bool PortTreeUsesControl(const ZActionMapTree *pTree, int device, int control);
int PortTreeUnbindControl(ZActionMapTree *pTree, int device, int control);
// Clear Action::instance's disable-input timer and every action node's
// m_fLastFired when ClearTime() resets m_fRealTime to 0 on scene transitions.
void PortActionResetTimers();

#endif
