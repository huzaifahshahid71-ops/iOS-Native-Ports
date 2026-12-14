// The frame-rate counter over the game (launcher setting "Show FPS"). There is no on-screen controller: Minecraft Story
// Mode has its own touch screen support (handheld mode, runtime/services/am.c), and the player's fingers reach it through
// SDL (runtime/hle/input.c -> runtime/hle/mcsm.c GetTouchScreenStates). A controller works too.
#import <UIKit/UIKit.h>
#include <SDL3/SDL.h>

#include "settings.h"

static UILabel *g_fps;

static void fps_tick(UIView *host) {
    extern uint64_t renderer_present_count(void);
    extern volatile int g_app_inactive;
    static uint64_t last_frames;
    static CFTimeInterval last_time;
    uint64_t frames = renderer_present_count();
    CFTimeInterval now = CACurrentMediaTime();
    if (last_time > 0 && now > last_time && !g_app_inactive)
        g_fps.text = [NSString stringWithFormat:@"%.0f FPS", (double)(frames - last_frames) / (now - last_time)];
    last_frames = frames, last_time = now;
    UIEdgeInsets in = host.safeAreaInsets;
    [g_fps sizeToFit];
    CGRect f = g_fps.frame;
    g_fps.frame = CGRectMake(fmax(in.left, 18), fmax(in.top, 10), f.size.width + 14, 22);
}

static void fps_attach(UIView *host) {
    g_fps = [UILabel new];
    g_fps.font = [UIFont monospacedDigitSystemFontOfSize:13 weight:UIFontWeightHeavy];
    g_fps.textColor = [UIColor colorWithRed:0.416 green:0.690 blue:0.255 alpha:1];
    g_fps.backgroundColor = [UIColor colorWithWhite:0 alpha:0.55];
    g_fps.textAlignment = NSTextAlignmentCenter;
    g_fps.layer.cornerRadius = 4;
    g_fps.layer.masksToBounds = YES;
    g_fps.userInteractionEnabled = NO;  // (touches go on to the game)
    g_fps.text = @"-- FPS";
    [host addSubview:g_fps];
    fps_tick(host);
    [NSTimer scheduledTimerWithTimeInterval:0.5 repeats:YES block:^(NSTimer *t) { fps_tick(host); }];
}

// Called once the game's SDL window exists (runtime/nvn/metal.m ui_window_init)
void ios_touch_attach(SDL_Window *window) {
    UIWindow *w = (__bridge UIWindow *)SDL_GetPointerProperty(SDL_GetWindowProperties(window),
                                                              SDL_PROP_WINDOW_UIKIT_WINDOW_POINTER, NULL);
    UIView *host = w.rootViewController.view ?: w;
    if (host && g_settings.show_fps) fps_attach(host);
}
