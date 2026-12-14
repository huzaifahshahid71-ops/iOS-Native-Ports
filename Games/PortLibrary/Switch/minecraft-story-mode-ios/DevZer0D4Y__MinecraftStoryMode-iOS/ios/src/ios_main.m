// Minecraft Story Mode on iOS: the app's entry. SDL runs UIKit (SDL_main.h turns main into SDL_main, called once the app
// has finished launching, on the main thread); this shows the launcher, then boots the game and runs its window loop.
//
// Files (the app's Documents folder, open in the Files app):
//   game/exefs/   main, main.npdm, sdk, subsdk0, rtld  - the player's own extracted game files
//   game/romfs/   CPK/ALL_USEU.CPK, CPK/PATCH1.CPK, app_config/
//   Save/         the game's save data (swap a save in and out here)
//   mcsm.ini       settings          log.txt, log.prev.txt, log.prev2.txt, log.prev3.txt  the last four runs' logs
#import <UIKit/UIKit.h>
#import <QuartzCore/QuartzCore.h>
#include <SDL3/SDL.h>
#include <SDL3/SDL_main.h>
#include <stdio.h>
#include <sys/stat.h>
#include <unistd.h>

#include "launcher.h"
#include "nvn/mobile_power.h"

void rt_boot(const char *root);
int ui_run(void);
void plat_init(void);
void rt_paths_init(void);
void rt_ios_log_startup_info(void);
void settings_load(void);

static NSString *documents(void) {
    return NSSearchPathForDirectoriesInDomains(NSDocumentDirectory, NSUserDomainMask, YES).firstObject;
}

// stderr (the runtime's log) into Documents/log.txt; the three runs before kept as log.prev.txt (the last),
// log.prev2.txt, log.prev3.txt - a player who opens the app again after a crash, maybe twice, still has that run's
static void open_log(NSString *docs) {
    NSFileManager *fm = [NSFileManager defaultManager];
    NSArray<NSString *> *names = @[@"log.txt", @"log.prev.txt", @"log.prev2.txt", @"log.prev3.txt"];
    [fm removeItemAtPath:[docs stringByAppendingPathComponent:names.lastObject] error:nil];
    for (NSInteger i = (NSInteger)names.count - 2; i >= 0; i--)
        [fm moveItemAtPath:[docs stringByAppendingPathComponent:names[i]]
                    toPath:[docs stringByAppendingPathComponent:names[i + 1]] error:nil];
    freopen([docs stringByAppendingPathComponent:@"log.txt"].fileSystemRepresentation, "w", stderr);
    setvbuf(stderr, NULL, _IOLBF, 0);
}

// The app's life in the log, with the time since launch: the system ending a run (memory, a hang, the background)
// leaves no crash report of ours, so the last of these lines says what the app was doing
static double g_t0;
static void app_note(const char *what) { fprintf(stderr, "[app] t=%.1f %s\n", CACurrentMediaTime() - g_t0, what); }
static void uncaught(NSException *e) {
    fprintf(stderr, "[app] FATAL uncaught exception %s: %s\n", e.name.UTF8String, e.reason.UTF8String);
    for (NSString *s in e.callStackSymbols) fprintf(stderr, "  %s\n", s.UTF8String);
}
static const char *thermal_name(NSProcessInfoThermalState s) {
    return s == NSProcessInfoThermalStateNominal ? "nominal" : s == NSProcessInfoThermalStateFair ? "fair"
         : s == NSProcessInfoThermalStateSerious ? "serious" : "critical";
}

// Environment switches from Documents/env.txt (KEY=VALUE lines): for diagnostic runs without a rebuild
static void load_env_file(NSString *docs) {
    NSString *text = [NSString stringWithContentsOfFile:[docs stringByAppendingPathComponent:@"env.txt"]
                                               encoding:NSUTF8StringEncoding error:nil];
    for (NSString *line in [text componentsSeparatedByCharactersInSet:NSCharacterSet.newlineCharacterSet]) {
        NSString *l = [line stringByTrimmingCharactersInSet:NSCharacterSet.whitespaceCharacterSet];
        NSRange eq = [l rangeOfString:@"="];
        if (!l.length || [l hasPrefix:@"#"] || eq.location == NSNotFound) continue;
        setenv([l substringToIndex:eq.location].UTF8String, [l substringFromIndex:eq.location + 1].UTF8String, 1);
        fprintf(stderr, "[env] %s\n", l.UTF8String);
    }
}

// The screen's long side over its short side (the app is landscape): hle/mcsm.c sizes the game's display by it
double ios_screen_aspect(void) {
    CGSize n = UIScreen.mainScreen.nativeBounds.size;
    double a = fmax(n.width, n.height) / fmax(fmin(n.width, n.height), 1);
    return a > 1 ? a : 16.0 / 9.0;
}

int main(int argc, char *argv[]) {
    (void)argc, (void)argv;
    NSString *docs = documents();
    for (NSString *d in @[@"game", @"game/exefs", @"game/romfs", @"Save"])
        [[NSFileManager defaultManager] createDirectoryAtPath:[docs stringByAppendingPathComponent:d]
                                  withIntermediateDirectories:YES attributes:nil error:nil];
    g_t0 = CACurrentMediaTime();
    open_log(docs);
    NSSetUncaughtExceptionHandler(uncaught);
    load_env_file(docs);
    setenv("MCSM_DATA_ROOT", docs.fileSystemRepresentation, 1);
    plat_init();
    rt_ios_log_startup_info();
    rt_paths_init();  // (the data root becomes the working directory: mcsm.ini, Save/ are relative to it)
    settings_load();
    if (getenv("MCSM_GUEST_RANGE_TAKEN")) {  // (runtime/main.c reserve_guest_space)
        extern const char *rt_vm_report(void);
        if (rt_vm_report()) fputs(rt_vm_report(), stderr);
        mcsm_launcher_fatal(@"iOS didn't give the game its memory window. Close other apps and open Minecraft Story Mode "
                           @"again. If it keeps happening, send Documents/log.txt.");
        return 1;
    }
    // sound with the ring / silent switch on, like other games (SDL's default category is ambient)
    SDL_SetHint(SDL_HINT_AUDIO_CATEGORY, "playback");
    // In the background iOS refuses GPU work: the game is held at its next frame until the app is back in front
    // (runtime/nvn/metal.m backend_present_now waits on g_app_inactive)
    extern volatile int g_app_inactive;
    NSNotificationCenter *nc = NSNotificationCenter.defaultCenter;
    mobile_power_set_thermal_state((int)NSProcessInfo.processInfo.thermalState);
    {
        char buf[80];
        snprintf(buf, sizeof buf, "thermal state %s; adaptive rendering enabled", thermal_name(NSProcessInfo.processInfo.thermalState));
        app_note(buf);
    }
    [nc addObserverForName:UIApplicationWillResignActiveNotification object:nil queue:nil
                usingBlock:^(NSNotification *n) { g_app_inactive = 1; app_note("inactive: game held"); }];
    [nc addObserverForName:UIApplicationDidBecomeActiveNotification object:nil queue:nil
                usingBlock:^(NSNotification *n) { g_app_inactive = 0; app_note("active again"); }];
    [nc addObserverForName:UIApplicationDidEnterBackgroundNotification object:nil queue:nil
                usingBlock:^(NSNotification *n) { app_note("in the background"); }];
    [nc addObserverForName:UIApplicationWillEnterForegroundNotification object:nil queue:nil
                usingBlock:^(NSNotification *n) { app_note("coming back to the foreground"); }];
    [nc addObserverForName:UIApplicationWillTerminateNotification object:nil queue:nil
                usingBlock:^(NSNotification *n) { app_note("closing (the system or the player ended the app)"); }];
    [nc addObserverForName:UIApplicationDidReceiveMemoryWarningNotification object:nil queue:nil
                usingBlock:^(NSNotification *n) { app_note("MEMORY WARNING from iOS"); }];
    [nc addObserverForName:NSProcessInfoThermalStateDidChangeNotification object:nil queue:nil usingBlock:^(NSNotification *n) {
        mobile_power_set_thermal_state((int)NSProcessInfo.processInfo.thermalState);
        char buf[64];
        snprintf(buf, sizeof buf, "thermal state %s", thermal_name(NSProcessInfo.processInfo.thermalState));
        app_note(buf);
    }];
    NSString *game = [docs stringByAppendingPathComponent:@"game"];
    mcsm_launcher_run(game);  // (returns when Play is tapped with the game files in place)
    rt_boot(game.fileSystemRepresentation);
    ui_run();
    return 0;
}
