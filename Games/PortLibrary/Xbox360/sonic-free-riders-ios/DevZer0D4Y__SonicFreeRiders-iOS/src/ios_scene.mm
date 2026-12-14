// The UIScene lifecycle on iOS. Newer iOS releases only launch apps that
// adopt it, and SDL2 does not: Info.plist declares one scene with
// SFRSceneDelegate, and every UIWindow SDL makes (the launcher's, the game's,
// message boxes) is attached to that scene as it is created, or it would never
// be shown. Adapted from Marathon Recompiled's iOS port.
#import <QuartzCore/QuartzCore.h>
#import <UIKit/UIKit.h>
#import <objc/runtime.h>

static UIWindowScene* sfr_scene = nil;
// A black window from the moment the scene connects, so iOS can take down the
// launch screen before SDL makes its first window.
static UIWindow* sfr_placeholder = nil;

static void sfr_attach(UIWindow* window) {
    if (window == nil || sfr_scene == nil) return;
    if (window.windowScene != sfr_scene) {
        window.windowScene = sfr_scene;
        window.frame = sfr_scene.coordinateSpace.bounds;
    }
    if (window != sfr_placeholder && sfr_placeholder != nil) {
        sfr_placeholder.hidden = YES;
        sfr_placeholder = nil;
    }
}

@interface UIWindow (SFRScene)
- (instancetype)sfr_initWithFrame:(CGRect)frame __attribute__((objc_method_family(init)));
@end

@implementation UIWindow (SFRScene)
+ (void)load {
    Class type = [UIWindow class];
    SEL original_selector = @selector(initWithFrame:), replacement_selector = @selector(sfr_initWithFrame:);
    Method original = class_getInstanceMethod(type, original_selector);
    Method replacement = class_getInstanceMethod(type, replacement_selector);
    // UIWindow may only inherit initWithFrame: from UIView: then add it to UIWindow alone.
    if (class_addMethod(type, original_selector, method_getImplementation(replacement), method_getTypeEncoding(replacement)))
        class_replaceMethod(type, replacement_selector, method_getImplementation(original), method_getTypeEncoding(original));
    else
        method_exchangeImplementations(original, replacement);
}

- (instancetype)sfr_initWithFrame:(CGRect)frame {
    self = [self sfr_initWithFrame:frame];  // the original, as the two are swapped
    if (self != nil && self.windowScene == nil && sfr_scene != nil) self.windowScene = sfr_scene;
    return self;
}
@end

// Named in Info.plist (UIApplicationSceneManifest).
@interface SFRSceneDelegate : UIResponder <UIWindowSceneDelegate>
@property(nonatomic, strong) UIWindow* window;
@end

@implementation SFRSceneDelegate
- (void)scene:(UIScene*)scene willConnectToSession:(UISceneSession*)session options:(UISceneConnectionOptions*)options {
    if (![scene isKindOfClass:[UIWindowScene class]]) return;
    sfr_scene = (UIWindowScene*)scene;
    // Windows SDL made before the scene connected join it now.
    for (UIWindow* window in UIApplication.sharedApplication.windows) {
        if (window.windowScene == nil) sfr_attach(window);
        if (!window.hidden) [window makeKeyAndVisible];
    }
    if (sfr_scene.windows.count == 0) {
        UIViewController* controller = [[UIViewController alloc] init];
        controller.view.backgroundColor = UIColor.blackColor;
        sfr_placeholder = [[UIWindow alloc] initWithWindowScene:sfr_scene];
        sfr_placeholder.backgroundColor = UIColor.blackColor;
        sfr_placeholder.rootViewController = controller;
        [sfr_placeholder makeKeyAndVisible];
    }
    self.window = sfr_scene.windows.firstObject;
    [CATransaction flush];
}

- (void)sceneDidDisconnect:(UIScene*)scene {
    if (scene == sfr_scene) sfr_scene = nil;
}
@end

namespace sfr::launcher {
// Runs the main run loop until the scene has connected (it does shortly
// after launch), so the first window can be shown.
void wait_for_scene() {
    for (int i = 0; i < 300 && sfr_scene == nil; ++i) CFRunLoopRunInMode(kCFRunLoopDefaultMode, 0.01, true);
}
}
