// TheftPad's entry point. SDL owns the UIApplication (SDL_RunApp, through
// SDL_main.h) and calls main below as SDL_main on the main thread. TheftPad
// makes sure the owner's GTA2 data is installed, then loads reg2.framework,
// whose initializers enter the game folder (GTA2_DIR), and runs the game.
#import <UIKit/UIKit.h>

#import "TPGameData.h"
#import "TPGameOverlay.h"
#import "TPImportViewController.h"
#import "TPVirtualPad.h"

#include <SDL3/SDL.h>
#include <SDL3/SDL_main.h>

#include "ios_host.h"

#include <dlfcn.h>
#include <stdlib.h>

static NSString *TPVersionString(void) {
    NSDictionary *info = NSBundle.mainBundle.infoDictionary;
    return [NSString stringWithFormat:@"%@ (%@)", info[@"CFBundleShortVersionString"], info[@"CFBundleVersion"]];
}

static void TPShowAlert(UIViewController *presenter, NSString *title, NSString *message) {
    UIAlertController *alert = [UIAlertController alertControllerWithTitle:title message:message
                                                            preferredStyle:UIAlertControllerStyleAlert];
    [alert addAction:[UIAlertAction actionWithTitle:@"OK" style:UIAlertActionStyleDefault handler:nil]];
    [presenter presentViewController:alert animated:YES completion:nil];
}

#pragma mark - Host

/* The game's window and TheftPad's views over it, the state the touch
 * controls follow, and the three-dot menu's actions. */
@interface TPHost : NSObject <TPGameOverlayDelegate>
@property(nonatomic, assign) Reg2GameStateFn gameState;
+ (instancetype)sharedHost;
- (void)attachToWindow:(SDL_Window *)window;
@end

@implementation TPHost {
    SDL_Window *_sdlWindow;
    UIWindow *_window;
    TPGameOverlay *_overlay;
    CADisplayLink *_stateLink;
    TPImportPresenter *_importPresenter;
    BOOL _typing;
    UIImageView *_readmeBackdrop;
}

+ (instancetype)sharedHost {
    static TPHost *shared = nil;
    static dispatch_once_t once;
    dispatch_once(&once, ^{
        shared = [TPHost new];
    });
    return shared;
}

- (void)attachToWindow:(SDL_Window *)window {
    _sdlWindow = window;
    _window = (__bridge UIWindow *)SDL_GetPointerProperty(SDL_GetWindowProperties(window),
                                                          SDL_PROP_WINDOW_UIKIT_WINDOW_POINTER, NULL);
    [[TPVirtualPad sharedPad] attach];
    _overlay = [[TPGameOverlay alloc] initWithFrame:_window.bounds];
    _overlay.autoresizingMask = UIViewAutoresizingFlexibleWidth | UIViewAutoresizingFlexibleHeight;
    _overlay.delegate = self;
    _overlay.gameStateReader = self.gameState;
    [self keepOverlayInGameView];

    _stateLink = [CADisplayLink displayLinkWithTarget:self selector:@selector(followGameState)];
    _stateLink.preferredFrameRateRange = CAFrameRateRangeMake(10, 15, 15);
    [_stateLink addToRunLoop:NSRunLoop.mainRunLoop forMode:NSRunLoopCommonModes];

    NSNotificationCenter *center = NSNotificationCenter.defaultCenter;
    [center addObserver:self selector:@selector(willResignActive) name:UIApplicationWillResignActiveNotification object:nil];
    [center addObserver:self selector:@selector(didBecomeActive) name:UIApplicationDidBecomeActiveNotification object:nil];
    SDL_Log("TheftPad %s: overlay attached", TPVersionString().UTF8String);
}

/* The overlay lives in the view of SDL's root view controller, which presents
 * its menus and alerts. SDL replaces that view with its OpenGL ES view when it
 * creates the GL context; the overlay then moves into the new one. Touches on
 * no control fall through to SDL's view. */
- (void)keepOverlayInGameView {
    UIView *gameView = _window.rootViewController.view;
    if (gameView == nil || _overlay.superview == gameView)
        return;
    _overlay.frame = gameView.bounds;
    [gameView addSubview:_overlay];
    // For the README's pictures (scripts/readme-images.sh, through a UI
    // test's launch environment): an image of TheftPad's own over the game,
    // so the touch controls and menus are captured without GTA2's artwork.
    const char *backdropPath = getenv("TP_README_BACKDROP");
    if (backdropPath != NULL) {
        if (_readmeBackdrop == nil) {
            _readmeBackdrop = [[UIImageView alloc] initWithImage:[UIImage imageWithContentsOfFile:@(backdropPath)]];
            _readmeBackdrop.contentMode = UIViewContentModeScaleAspectFill;
            _readmeBackdrop.clipsToBounds = YES;
            _readmeBackdrop.autoresizingMask = UIViewAutoresizingFlexibleWidth | UIViewAutoresizingFlexibleHeight;
        }
        _readmeBackdrop.frame = gameView.bounds;
        [gameView insertSubview:_readmeBackdrop belowSubview:_overlay];
    }
}

- (void)followGameState {
    [self keepOverlayInGameView];
    int state = self.gameState ? self.gameState() : 0;
    [_overlay updateForGameState:state];
    // A name to type in the start menu: the system keyboard, whose keys SDL
    // turns into the key presses reG2 reads.
    BOOL typing = (state & REG2_STATE_TYPING) != 0;
    if (typing != _typing) {
        _typing = typing;
        if (typing)
            SDL_StartTextInput(_sdlWindow);
        else
            SDL_StopTextInput(_sdlWindow);
    }
}

// Control Center, a call or the app switcher: touches end, and a game in
// progress pauses. The game stops drawing in the background
// (port_IosWaitWhileInBackground) and is paused on return if the press came
// too late.
- (void)willResignActive {
    [_overlay clearTouchInput];
    [_overlay setGamePaused:YES];
}

- (void)didBecomeActive {
    [_overlay refreshControllerVisibility];
    [_overlay setGamePaused:YES];
}

- (UIViewController *)presenter {
    UIViewController *controller = _window.rootViewController;
    while (controller.presentedViewController != nil)
        controller = controller.presentedViewController;
    return controller;
}

#pragma mark - Three-dot menu actions

- (void)importFrom:(NSURL *)source {
    UIAlertController *confirm = [UIAlertController
        alertControllerWithTitle:@"Import Game Data?"
                         message:@"TheftPad replaces its GTA2 data with the folder or file you choose, then closes so the "
                                 @"game starts fresh with it. Saves and settings are kept."
                  preferredStyle:UIAlertControllerStyleAlert];
    [confirm addAction:[UIAlertAction actionWithTitle:@"Cancel" style:UIAlertActionStyleCancel handler:nil]];
    [confirm addAction:[UIAlertAction actionWithTitle:@"Continue" style:UIAlertActionStyleDefault
                                              handler:^(UIAlertAction *action) {
        (void)action;
        self->_importPresenter = [TPImportPresenter new];
        [self->_importPresenter importFrom:source presentedBy:[self presenter] completion:^(NSString *error) {
            if (error.length) {
                TPShowAlert([self presenter], @"Import Failed", error);
            } else if (error != nil) {
                return; // picker cancelled
            } else {
                [self restartWithTitle:@"Game Data Imported" message:[TPGameData installedSummary]];
            }
        }];
    }]];
    [[self presenter] presentViewController:confirm animated:YES completion:nil];
}

- (void)restartWithTitle:(NSString *)title message:(NSString *)message {
    UIAlertController *alert = [UIAlertController
        alertControllerWithTitle:title
                         message:[message stringByAppendingString:@"\n\nTheftPad closes now. Open it again to play."]
                  preferredStyle:UIAlertControllerStyleAlert];
    [alert addAction:[UIAlertAction actionWithTitle:@"Close TheftPad" style:UIAlertActionStyleDefault
                                            handler:^(UIAlertAction *action) {
        (void)action;
        exit(0);
    }]];
    [[self presenter] presentViewController:alert animated:YES completion:nil];
}

- (void)gameOverlayRequestsGameDataImport:(TPGameOverlay *)overlay {
    [self importFrom:nil];
}

- (void)gameOverlayRequestsGameDataFolderImport:(TPGameOverlay *)overlay {
    NSURL *candidate = [TPGameData importCandidate];
    if (candidate == nil) {
        TPShowAlert([self presenter], @"Nothing to Import",
                    @"Copy your GTA2 folder (or a .zip of it) into Files › TheftPad › Import first.");
        return;
    }
    [self importFrom:candidate];
}

- (void)gameOverlayRequestsGameDataRemoval:(TPGameOverlay *)overlay {
    UIAlertController *confirm = [UIAlertController
        alertControllerWithTitle:@"Remove Stored Game Data?"
                         message:@"TheftPad deletes its copy of the GTA2 data and closes. Saves and settings are kept; "
                                 @"import the game again to play."
                  preferredStyle:UIAlertControllerStyleAlert];
    [confirm addAction:[UIAlertAction actionWithTitle:@"Cancel" style:UIAlertActionStyleCancel handler:nil]];
    [confirm addAction:[UIAlertAction actionWithTitle:@"Remove" style:UIAlertActionStyleDestructive
                                              handler:^(UIAlertAction *action) {
        (void)action;
        NSString *error = nil;
        if ([TPGameData removeGameData:&error])
            [self restartWithTitle:@"Game Data Removed" message:@"Your saves and settings are still on this device."];
        else
            TPShowAlert([self presenter], @"Could Not Remove Game Data", error ?: @"");
    }]];
    [[self presenter] presentViewController:confirm animated:YES completion:nil];
}

- (void)gameOverlayRequestsSaveBackup:(TPGameOverlay *)overlay {
    NSString *error = nil;
    NSURL *backup = [TPGameData backUpSaves:&error];
    if (backup == nil)
        TPShowAlert([self presenter], @"No Backup Made", error ?: @"");
    else
        TPShowAlert([self presenter], @"Saves Backed Up",
                    [NSString stringWithFormat:@"Files › TheftPad › Save Backups › %@", backup.lastPathComponent]);
}

- (void)gameOverlayRequestsDiagnosticLog:(TPGameOverlay *)overlay {
    NSMutableArray<NSURL *> *logs = [NSMutableArray array];
    for (NSString *name in @[@"TheftPad.log", @"TheftPad-previous.log"]) {
        NSURL *log = [TPGameData.logFolderURL URLByAppendingPathComponent:name];
        if ([NSFileManager.defaultManager fileExistsAtPath:log.path])
            [logs addObject:log];
    }
    if (logs.count == 0) {
        TPShowAlert([self presenter], @"No Log Yet", @"TheftPad has not written a diagnostic log yet.");
        return;
    }
    UIActivityViewController *share = [[UIActivityViewController alloc] initWithActivityItems:logs
                                                                        applicationActivities:nil];
    share.popoverPresentationController.sourceView = _overlay;
    share.popoverPresentationController.sourceRect =
        CGRectMake(CGRectGetMaxX(_overlay.bounds) - 60.0, 60.0, 1.0, 1.0);
    [[self presenter] presentViewController:share animated:YES completion:nil];
}

- (void)gameOverlayRequestsAbout:(TPGameOverlay *)overlay {
    NSString *message = [NSString stringWithFormat:
        @"Version %@\n\nGrand Theft Auto 2 running natively, built on reG2 (reG2-project, AGPL-3.0, revision %@) "
        @"and the gta2_re decompilation by the CriminalRETeam, with SDL 3.\n\n%@\n\nUnofficial. Not affiliated with "
        @"or endorsed by Rockstar Games or Take-Two Interactive. Grand Theft Auto and GTA2 are trademarks of "
        @"Take-Two Interactive. No game data is included.",
        TPVersionString(), [NSBundle.mainBundle objectForInfoDictionaryKey:@"TPReG2Revision"],
        [TPGameData installedSummary]];
    TPShowAlert([self presenter], @"TheftPad", message);
}

@end

#pragma mark - Engine

static void TPWindowCreated(SDL_Window *window) {
    [[TPHost sharedHost] attachToWindow:window];
}

// The game's log, written as it runs (GTA2_LOG_FILE), and the previous
// session's beside it for Share Diagnostic Log.
static void TPPrepareLog(void) {
    NSURL *folder = TPGameData.logFolderURL;
    NSURL *current = [folder URLByAppendingPathComponent:@"TheftPad.log"];
    NSURL *previous = [folder URLByAppendingPathComponent:@"TheftPad-previous.log"];
    [NSFileManager.defaultManager removeItemAtURL:previous error:nil];
    [NSFileManager.defaultManager moveItemAtURL:current toURL:previous error:nil];
    setenv("GTA2_LOG_FILE", current.fileSystemRepresentation, 1);
}

int main(int argc, char *argv[]) {
    @autoreleasepool {
        if (![TPGameData isInstalled])
            [TPImportViewController runUntilGameDataInstalled];
        TPPrepareLog();
        setenv("GTA2_DIR", TPGameData.gameFolderURL.fileSystemRepresentation, 1);
        NSString *engine = [NSBundle.mainBundle.privateFrameworksPath stringByAppendingPathComponent:@"reg2.framework/reg2"];
        void *library = dlopen(engine.fileSystemRepresentation, RTLD_NOW | RTLD_LOCAL);
        if (library == nullptr) {
            NSLog(@"TheftPad: cannot load %@: %s", engine, dlerror());
            return 1;
        }
        auto setCallbacks = (Reg2SetHostCallbacksFn)dlsym(library, "reg2_SetHostCallbacks");
        auto gameState = (Reg2GameStateFn)dlsym(library, "reg2_GameState");
        auto gameMain = (Reg2MainFn)dlsym(library, "reg2_Main");
        if (setCallbacks == nullptr || gameState == nullptr || gameMain == nullptr) {
            NSLog(@"TheftPad: reg2.framework lacks the iOS entry points");
            return 1;
        }
        [TPHost sharedHost].gameState = gameState;
        Reg2HostCallbacks callbacks = {};
        callbacks.windowCreated = TPWindowCreated;
        setCallbacks(&callbacks);
        return gameMain(argc, argv);
    }
}
