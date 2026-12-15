#import "TPVirtualPad.h"

#import <QuartzCore/QuartzCore.h>

#include <SDL3/SDL.h>

#include <algorithm>
#include <cmath>

// A press shorter than this reaches the game as this long: reG2 polls the pads
// once per step, and a quick tap between two polls would be lost (SunPad's
// input mixer latches presses for the same reason).
static const double TPMinimumPressSeconds = 0.10;

@implementation TPVirtualPad {
    SDL_Joystick *_joystick;
    CFTimeInterval _pressedAt[SDL_GAMEPAD_BUTTON_COUNT];
    NSUInteger _pressCount[SDL_GAMEPAD_BUTTON_COUNT];
}

+ (instancetype)sharedPad {
    static TPVirtualPad *shared = nil;
    static dispatch_once_t once;
    dispatch_once(&once, ^{
        shared = [[TPVirtualPad alloc] init];
    });
    return shared;
}

- (void)attach {
    if (_joystick != nullptr)
        return;
    SDL_VirtualJoystickDesc desc;
    SDL_INIT_INTERFACE(&desc);
    desc.type = SDL_JOYSTICK_TYPE_GAMEPAD;
    desc.naxes = SDL_GAMEPAD_AXIS_COUNT;
    desc.nbuttons = SDL_GAMEPAD_BUTTON_COUNT;
    desc.name = "TheftPad Touch Controls";
    SDL_JoystickID identifier = SDL_AttachVirtualJoystick(&desc);
    _joystick = identifier ? SDL_OpenJoystick(identifier) : nullptr;
    if (_joystick == nullptr)
        SDL_Log("TheftPad: no virtual gamepad for the touch controls: %s", SDL_GetError());
    else
        SDL_Log("TheftPad: touch controls attached as gamepad %u", (unsigned)identifier);
}

- (void)setButton:(SDL_GamepadButton)button down:(BOOL)down {
    if (_joystick == nullptr || button < 0 || button >= SDL_GAMEPAD_BUTTON_COUNT)
        return;
    if (down) {
        _pressedAt[button] = CACurrentMediaTime();
        _pressCount[button]++;
        SDL_SetJoystickVirtualButton(_joystick, button, true);
        return;
    }
    double remaining = TPMinimumPressSeconds - (CACurrentMediaTime() - _pressedAt[button]);
    if (remaining <= 0.0) {
        SDL_SetJoystickVirtualButton(_joystick, button, false);
        return;
    }
    // Released later, unless the button was pressed again meanwhile.
    NSUInteger press = _pressCount[button];
    dispatch_after(dispatch_time(DISPATCH_TIME_NOW, (int64_t)(remaining * NSEC_PER_SEC)), dispatch_get_main_queue(), ^{
        if (self->_pressCount[button] == press)
            SDL_SetJoystickVirtualButton(self->_joystick, button, false);
    });
}

- (void)setAxis:(SDL_GamepadAxis)axis value:(float)value {
    if (_joystick == nullptr)
        return;
    BOOL trigger = axis == SDL_GAMEPAD_AXIS_LEFT_TRIGGER || axis == SDL_GAMEPAD_AXIS_RIGHT_TRIGGER;
    float clamped = std::clamp(value, trigger ? 0.0f : -1.0f, 1.0f);
    // SDL maps the joystick's entire signed range onto a gamepad trigger's 0…32767.
    float raw = trigger ? SDL_JOYSTICK_AXIS_MIN + clamped * (SDL_JOYSTICK_AXIS_MAX - SDL_JOYSTICK_AXIS_MIN)
                        : clamped * SDL_JOYSTICK_AXIS_MAX;
    SDL_SetJoystickVirtualAxis(_joystick, axis, (Sint16)std::lround(raw));
}

- (void)releaseAll {
    for (int button = 0; button < SDL_GAMEPAD_BUTTON_COUNT; button++)
        [self setButton:(SDL_GamepadButton)button down:NO];
    for (int axis = 0; axis < SDL_GAMEPAD_AXIS_COUNT; axis++)
        [self setAxis:(SDL_GamepadAxis)axis value:0.0f];
}

- (void)holdButton:(SDL_GamepadButton)button until:(BOOL (^)(void))done timeout:(NSTimeInterval)timeout {
    [self setButton:button down:YES];
    CFTimeInterval deadline = CACurrentMediaTime() + timeout;
    NSTimer *timer = [NSTimer timerWithTimeInterval:1.0 / 30.0 repeats:YES block:^(NSTimer *t) {
        if (done() || CACurrentMediaTime() > deadline) {
            [t invalidate];
            [self setButton:button down:NO];
        }
    }];
    // Common modes: the press ends while a menu is tracking touches too.
    [NSRunLoop.mainRunLoop addTimer:timer forMode:NSRunLoopCommonModes];
}

@end
