#pragma once

#import <UIKit/UIKit.h>

NS_ASSUME_NONNULL_BEGIN

/* Persisted touch-control settings, adapted from SunPadSettings. Game
 * settings stay in reG2's own gta2_registry.ini. */
@interface TPSettings : NSObject

+ (instancetype)sharedSettings;

@property(nonatomic, assign) BOOL hideTouchControlsWhenControllerConnected;
@property(nonatomic, assign) BOOL leftHanded;            // mirrors the layout
@property(nonatomic, assign) BOOL floatingMoveStick;     // the move stick centres where the thumb lands
@property(nonatomic, assign) BOOL aimStick;              // the aiming stick shown without TWIN STICK
@property(nonatomic, assign) CGFloat controlOpacity;     // 0.25..1
@property(nonatomic, assign) CGFloat controlSizeScale;   // 0.70..1.35

/* Per-control size overrides (1.0 = default), keyed by control identifier. */
- (CGFloat)sizeScaleForControl:(NSString *)identifier;
- (void)setSizeScale:(CGFloat)scale forControl:(NSString *)identifier;

/* Normalized control centers in the safe area, per device class. */
- (nullable NSValue *)savedCenterForControl:(NSString *)identifier;
- (void)setSavedCenter:(CGPoint)normalized forControl:(NSString *)identifier;

/* Positions, sizes and opacity back to their defaults. */
- (void)resetLayout;

@end

NS_ASSUME_NONNULL_END
