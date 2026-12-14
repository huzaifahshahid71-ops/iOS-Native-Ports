#pragma once

#import <Foundation/Foundation.h>

#include <SDL3/SDL_gamepad.h>

NS_ASSUME_NONNULL_BEGIN

/* The touch controls as one SDL virtual gamepad. reG2 opens it like any other
 * pad (compat/src/pad.cpp), so touch drives the game through the same
 * bindings, twin-stick aiming, analog driving and menu navigation as a
 * physical controller, which SDL reports separately. */
@interface TPVirtualPad : NSObject

+ (instancetype)sharedPad;

/* Creates the virtual pad; after SDL_Init, once the game's window exists. */
- (void)attach;

- (void)setButton:(SDL_GamepadButton)button down:(BOOL)down;
/* Sticks: -1..1 with positive Y down, as SDL reports them. Triggers: 0..1. */
- (void)setAxis:(SDL_GamepadAxis)axis value:(float)value;
/* Holds the button until done returns YES (checked 30 times a second) or the
 * timeout passes: a press the game is sure to read, whatever its frame rate. */
- (void)holdButton:(SDL_GamepadButton)button until:(BOOL (^)(void))done timeout:(NSTimeInterval)timeout;
/* Every button up and every axis centered. */
- (void)releaseAll;

@end

NS_ASSUME_NONNULL_END
