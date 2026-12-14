/* A screen while the start's data step runs (portIosRunWithScreen, port/include/port/ios_pc.h), in the launcher's
 * look: the dark stage between red curtains, a cream paper card with the Paper Cut logo, the words in Fredoka (the
 * launcher's font) and a curtain-red bar. Plain UIKit and files of the app's own bundle (start_screen_logo.png,
 * Fredoka-*.ttf), no SDL and no disc, so it shows at once, before the game's window exists. Landscape, as the
 * launcher. Tried on its own in the simulator: tools/port/ios_work_screen_test.sh. */
#import <CoreText/CoreText.h>
#import <UIKit/UIKit.h>
#include "port/ios_pc.h"
#include "port/start_screen_text.h"

@interface PCWorkScreenController : UIViewController
@end

@implementation PCWorkScreenController
- (UIInterfaceOrientationMask)supportedInterfaceOrientations {
    return UIInterfaceOrientationMaskLandscape;
}
- (BOOL)prefersStatusBarHidden {
    return YES;
}
- (BOOL)prefersHomeIndicatorAutoHidden {
    return YES;
}
@end

static UIColor* rgb(int r, int g, int b) {
    return [UIColor colorWithRed:r / 255.0 green:g / 255.0 blue:b / 255.0 alpha:1];
}

/* The launcher's language: settings.txt's menu_language (0 Auto, then 1 English ... 12 Korean), Auto or none: the
 * system's first preferred language among the 12; else English. */
static int screenLanguage(const char* settingsPath) {
    NSString* text = settingsPath != NULL
                         ? [NSString stringWithContentsOfFile:@(settingsPath) encoding:NSUTF8StringEncoding error:nil]
                         : nil;
    for (NSString* line in [text componentsSeparatedByString:@"\n"]) {
        if ([line hasPrefix:@"menu_language="]) {
            const int v = [line substringFromIndex:14].intValue;
            if (v >= 1 && v <= 12) {
                return v - 1;
            }
        }
    }
    for (NSString* pref in [NSLocale preferredLanguages]) {
        NSString* code = [[pref componentsSeparatedByString:@"-"].firstObject lowercaseString];
        for (int i = 0; i < 12; i++) {
            if ([code isEqualToString:@(kStartLangCodes[i])]) {
                return i;
            }
        }
    }
    return 0;
}

/* Fredoka (Latin) when the language is written in it, else the system's font (Russian, Japanese, Chinese,
 * Korean). */
static UIFont* screenFont(NSString* file, CGFloat size, int lang, BOOL bold) {
    const BOOL latin = lang != 5 && lang != 7 && lang != 10 && lang != 11;
    if (latin) {
        NSURL* url = [[NSBundle mainBundle] URLForResource:file withExtension:@"ttf"];
        if (url != nil) {
            CTFontManagerRegisterFontsForURL((__bridge CFURLRef)url, kCTFontManagerScopeProcess, NULL);
        }
        UIFont* f = [UIFont fontWithName:(bold ? @"Fredoka-Bold" : @"Fredoka-Medium") size:size];
        if (f != nil) {
            return f;
        }
    }
    return bold ? [UIFont boldSystemFontOfSize:size] : [UIFont systemFontOfSize:size weight:UIFontWeightMedium];
}

void portIosRunWithScreen(void (*work)(void* ctx), void* ctx, int (*poll)(char* step, int size),
                          const char* settingsPath) {
    __block volatile int finished = 0;
    const int lang = screenLanguage(settingsPath);
    UIWindowScene* scene = nil;
    for (UIScene* s in [UIApplication sharedApplication].connectedScenes) {
        if ([s isKindOfClass:[UIWindowScene class]]) {
            scene = (UIWindowScene*)s;
            break;
        }
    }
    UIWindow* window = scene != nil ? [[UIWindow alloc] initWithWindowScene:scene]
                                    : [[UIWindow alloc] initWithFrame:[UIScreen mainScreen].bounds];
    PCWorkScreenController* vc = [[PCWorkScreenController alloc] init];
    UIView* root = vc.view;
    root.backgroundColor = rgb(24, 14, 34); /* the stage, dark */

    /* the curtains at the sides */
    UIView* left = [[UIView alloc] init];
    UIView* right = [[UIView alloc] init];
    for (UIView* c in @[ left, right ]) {
        c.backgroundColor = rgb(196, 32, 42);
        c.translatesAutoresizingMaskIntoConstraints = NO;
        [root addSubview:c];
    }

    /* the paper card */
    UIView* card = [[UIView alloc] init];
    card.backgroundColor = rgb(255, 247, 228);
    card.layer.cornerRadius = 18;
    card.layer.borderWidth = 3;
    card.layer.borderColor = rgb(190, 156, 116).CGColor;
    card.layer.shadowColor = [UIColor blackColor].CGColor;
    card.layer.shadowOpacity = 0.45f;
    card.layer.shadowRadius = 14;
    card.layer.shadowOffset = CGSizeMake(0, 6);
    card.translatesAutoresizingMaskIntoConstraints = NO;
    [root addSubview:card];

    UIImageView* logo = [[UIImageView alloc]
        initWithImage:[UIImage imageWithContentsOfFile:[[NSBundle mainBundle] pathForResource:@"start_screen_logo"
                                                                                       ofType:@"png"]]];
    logo.contentMode = UIViewContentModeScaleAspectFit;
    logo.layer.cornerRadius = 16;
    logo.clipsToBounds = YES;
    logo.translatesAutoresizingMaskIntoConstraints = NO;

    UILabel* label = [[UILabel alloc] init];
    label.textColor = rgb(59, 36, 22);
    label.textAlignment = NSTextAlignmentCenter;
    label.numberOfLines = 0;
    label.font = screenFont(@"Fredoka-Bold", 24, lang, YES);
    label.text = @(kStartText[lang][kStartTextReady]);

    UIProgressView* bar = [[UIProgressView alloc] initWithProgressViewStyle:UIProgressViewStyleBar];
    bar.progressTintColor = rgb(196, 32, 42);
    bar.trackTintColor = rgb(232, 210, 172);
    bar.layer.cornerRadius = 5;
    bar.clipsToBounds = YES;
    bar.translatesAutoresizingMaskIntoConstraints = NO;

    UILabel* note = [[UILabel alloc] init];
    note.textColor = rgb(108, 80, 58);
    note.textAlignment = NSTextAlignmentCenter;
    note.numberOfLines = 0;
    note.font = screenFont(@"Fredoka-Medium", 16, lang, NO);
    note.text = @(kStartText[lang][kStartTextNote]);

    UIStackView* stack = [[UIStackView alloc] initWithArrangedSubviews:@[ logo, label, bar, note ]];
    stack.axis = UILayoutConstraintAxisVertical;
    stack.alignment = UIStackViewAlignmentCenter;
    stack.spacing = 16;
    stack.translatesAutoresizingMaskIntoConstraints = NO;
    [card addSubview:stack];

    [NSLayoutConstraint activateConstraints:@[
        [left.leadingAnchor constraintEqualToAnchor:root.leadingAnchor],
        [left.topAnchor constraintEqualToAnchor:root.topAnchor],
        [left.bottomAnchor constraintEqualToAnchor:root.bottomAnchor],
        [left.widthAnchor constraintEqualToAnchor:root.widthAnchor multiplier:0.07],
        [right.trailingAnchor constraintEqualToAnchor:root.trailingAnchor],
        [right.topAnchor constraintEqualToAnchor:root.topAnchor],
        [right.bottomAnchor constraintEqualToAnchor:root.bottomAnchor],
        [right.widthAnchor constraintEqualToAnchor:root.widthAnchor multiplier:0.07],
        [card.centerXAnchor constraintEqualToAnchor:root.centerXAnchor],
        [card.centerYAnchor constraintEqualToAnchor:root.centerYAnchor],
        [card.widthAnchor constraintEqualToAnchor:root.widthAnchor multiplier:0.6],
        [card.heightAnchor constraintLessThanOrEqualToAnchor:root.heightAnchor multiplier:0.86],
        [stack.topAnchor constraintEqualToAnchor:card.topAnchor constant:24],
        [stack.bottomAnchor constraintEqualToAnchor:card.bottomAnchor constant:-24],
        [stack.leadingAnchor constraintEqualToAnchor:card.leadingAnchor constant:32],
        [stack.trailingAnchor constraintEqualToAnchor:card.trailingAnchor constant:-32],
        [logo.widthAnchor constraintEqualToConstant:84],
        [logo.heightAnchor constraintEqualToConstant:84],
        [bar.heightAnchor constraintEqualToConstant:10],
        [bar.widthAnchor constraintEqualToAnchor:stack.widthAnchor],
    ]];
    window.rootViewController = vc;
    [window makeKeyAndVisible];
    dispatch_async(dispatch_get_global_queue(QOS_CLASS_USER_INITIATED, 0), ^{
        work(ctx);
        finished = 1;
    });
    char step[64];
    while (!finished) {
        @autoreleasepool {
            step[0] = 0;
            const int percent = poll(step, (int)sizeof(step));
            const int which = strcmp(step, "backup") == 0    ? kStartTextBackup
                              : strcmp(step, "restore") == 0 ? kStartTextRestore
                              : strcmp(step, "import") == 0  ? kStartTextImport
                                                              : kStartTextReady;
            NSString* want = @(kStartText[lang][which]);
            if (![label.text isEqualToString:want]) {
                label.text = want;
            }
            bar.progress = percent / 100.0f;
            [[NSRunLoop currentRunLoop] runMode:NSDefaultRunLoopMode beforeDate:[NSDate dateWithTimeIntervalSinceNow:0.05]];
        }
    }
    window.hidden = YES;
    window.rootViewController = nil;
    window = nil;
}
