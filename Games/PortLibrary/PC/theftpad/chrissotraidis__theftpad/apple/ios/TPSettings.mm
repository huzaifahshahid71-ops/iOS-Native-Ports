#import "TPSettings.h"

static NSString *const TPHideOnControllerKey = @"TheftPadHideControlsOnController";
static NSString *const TPLeftHandedKey = @"TheftPadLeftHanded";
static NSString *const TPFloatingMoveStickKey = @"TheftPadFloatingMoveStick";
static NSString *const TPAimStickKey = @"TheftPadAimStick";
static NSString *const TPOpacityKey = @"TheftPadControlOpacity";
static NSString *const TPSizeScaleKey = @"TheftPadControlSizeScale";

/* iPhone and iPad layouts are saved apart: one device class's edits never
 * move the other's controls. */
static NSString *TPDeviceClassKey(NSString *base) {
    BOOL pad = UIDevice.currentDevice.userInterfaceIdiom == UIUserInterfaceIdiomPad;
    return [base stringByAppendingString:pad ? @".pad" : @".phone"];
}

@implementation TPSettings

+ (instancetype)sharedSettings {
    static TPSettings *shared = nil;
    static dispatch_once_t once;
    dispatch_once(&once, ^{
        shared = [[TPSettings alloc] init];
    });
    return shared;
}

- (BOOL)hideTouchControlsWhenControllerConnected {
    NSNumber *value = [NSUserDefaults.standardUserDefaults objectForKey:TPHideOnControllerKey];
    return value == nil ? YES : value.boolValue;
}

- (void)setHideTouchControlsWhenControllerConnected:(BOOL)value {
    [NSUserDefaults.standardUserDefaults setBool:value forKey:TPHideOnControllerKey];
}

- (BOOL)leftHanded {
    return [NSUserDefaults.standardUserDefaults boolForKey:TPLeftHandedKey];
}

- (void)setLeftHanded:(BOOL)value {
    [NSUserDefaults.standardUserDefaults setBool:value forKey:TPLeftHandedKey];
}

- (BOOL)floatingMoveStick {
    NSNumber *value = [NSUserDefaults.standardUserDefaults objectForKey:TPFloatingMoveStickKey];
    return value == nil ? YES : value.boolValue;
}

- (void)setFloatingMoveStick:(BOOL)value {
    [NSUserDefaults.standardUserDefaults setBool:value forKey:TPFloatingMoveStickKey];
}

- (BOOL)aimStick {
    return [NSUserDefaults.standardUserDefaults boolForKey:TPAimStickKey];
}

- (void)setAimStick:(BOOL)value {
    [NSUserDefaults.standardUserDefaults setBool:value forKey:TPAimStickKey];
}

- (CGFloat)controlOpacity {
    NSNumber *value = [NSUserDefaults.standardUserDefaults objectForKey:TPOpacityKey];
    return value == nil ? 0.82 : MAX(0.25, MIN(1.0, value.doubleValue));
}

- (void)setControlOpacity:(CGFloat)value {
    [NSUserDefaults.standardUserDefaults setDouble:MAX(0.25, MIN(1.0, value)) forKey:TPOpacityKey];
}

- (CGFloat)controlSizeScale {
    NSNumber *value = [NSUserDefaults.standardUserDefaults objectForKey:TPSizeScaleKey];
    return value == nil ? 1.0 : MAX(0.70, MIN(1.35, value.doubleValue));
}

- (void)setControlSizeScale:(CGFloat)value {
    [NSUserDefaults.standardUserDefaults setDouble:MAX(0.70, MIN(1.35, value)) forKey:TPSizeScaleKey];
}

- (CGFloat)sizeScaleForControl:(NSString *)identifier {
    NSDictionary *scales = [NSUserDefaults.standardUserDefaults
        dictionaryForKey:TPDeviceClassKey(@"TheftPadControlSizeScales")];
    NSNumber *saved = scales[identifier];
    return saved == nil ? 1.0 : MAX(0.60, MIN(1.75, saved.doubleValue));
}

- (void)setSizeScale:(CGFloat)scale forControl:(NSString *)identifier {
    NSString *key = TPDeviceClassKey(@"TheftPadControlSizeScales");
    NSMutableDictionary *scales = [[NSUserDefaults.standardUserDefaults dictionaryForKey:key] mutableCopy]
        ?: [NSMutableDictionary dictionary];
    scales[identifier] = @(MAX(0.60, MIN(1.75, scale)));
    [NSUserDefaults.standardUserDefaults setObject:scales forKey:key];
}

- (NSValue *)savedCenterForControl:(NSString *)identifier {
    NSDictionary *centers = [NSUserDefaults.standardUserDefaults
        dictionaryForKey:TPDeviceClassKey(@"TheftPadControlCenters")];
    NSString *saved = centers[identifier];
    if (![saved isKindOfClass:NSString.class])
        return nil;
    CGPoint point = CGPointFromString(saved);
    point.x = MAX(0.0, MIN(1.0, point.x));
    point.y = MAX(0.0, MIN(1.0, point.y));
    return [NSValue valueWithCGPoint:point];
}

- (void)setSavedCenter:(CGPoint)normalized forControl:(NSString *)identifier {
    NSString *key = TPDeviceClassKey(@"TheftPadControlCenters");
    NSMutableDictionary *centers = [[NSUserDefaults.standardUserDefaults dictionaryForKey:key] mutableCopy]
        ?: [NSMutableDictionary dictionary];
    centers[identifier] = NSStringFromCGPoint(normalized);
    [NSUserDefaults.standardUserDefaults setObject:centers forKey:key];
}

- (void)resetLayout {
    NSUserDefaults *defaults = NSUserDefaults.standardUserDefaults;
    [defaults removeObjectForKey:TPDeviceClassKey(@"TheftPadControlCenters")];
    [defaults removeObjectForKey:TPDeviceClassKey(@"TheftPadControlSizeScales")];
    [defaults removeObjectForKey:TPOpacityKey];
    [defaults removeObjectForKey:TPSizeScaleKey];
}

@end
