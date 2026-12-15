// The iOS bridge's one screen (CMakeLists.txt): Paper Cut (JP) or (EU)'s Saves folder packed into one move file
// (app_data_core.h: every file with its SHA-256, checked by the universal app before anything changes there) and
// offered through the share sheet. Nothing in this app's folder is changed or removed; the move file goes to the
// app's temporary folder and is gone once shared.
#import <UIKit/UIKit.h>
#include "port/app_data_core.h"
#include <string>

static NSString* fromCode(void) {
    NSString* bundle = [[NSBundle mainBundle] bundleIdentifier] ?: @"";
    // <prefix>.jp or <prefix>.eu (a sideloading tool may add its own suffix after it)
    for (NSString* code in @[ @"jp", @"eu" ]) {
        if ([bundle hasSuffix:[@"." stringByAppendingString:code]] ||
            [bundle rangeOfString:[NSString stringWithFormat:@".%@.", code]].location != NSNotFound) {
            return code;
        }
    }
    NSString* name = [[NSBundle mainBundle] objectForInfoDictionaryKey:@"CFBundleDisplayName"];
    return [name containsString:@"EU"] ? @"eu" : @"jp";
}

@interface BridgeController : UIViewController
@property(nonatomic, strong) UILabel* text;
@property(nonatomic, strong) UIButton* button;
@end

@implementation BridgeController

- (void)viewDidLoad {
    [super viewDidLoad];
    self.view.backgroundColor = UIColor.systemBackgroundColor;
    NSString* name = [NSString stringWithFormat:@"Paper Cut (%@)", fromCode().uppercaseString];
    UILabel* title = [UILabel new];
    title.text = @"Move to Paper Cut";
    title.font = [UIFont preferredFontForTextStyle:UIFontTextStyleTitle1];
    self.text = [UILabel new];
    self.text.numberOfLines = 0;
    self.text.font = [UIFont preferredFontForTextStyle:UIFontTextStyleBody];
    self.text.text = [NSString stringWithFormat:
        @"Paper Cut is one app for every release now. Tap Export to pack %@'s saves and settings into one file, "
        @"then save it to Files (or AirDrop it).\n\nIn Paper Cut: "
        @"Settings > Saves > Move from an older Paper Cut > Import from an older Paper Cut, and pick that file. "
        @"Paper Cut checks every file before anything changes there.\n\nNothing here is changed or removed. "
        @"Keep %@ until you've seen your saves in Paper Cut: deleting it deletes its copy.",
        name, name];
    self.button = [UIButton buttonWithType:UIButtonTypeSystem];
    [self.button setTitle:@"Export" forState:UIControlStateNormal];
    self.button.titleLabel.font = [UIFont preferredFontForTextStyle:UIFontTextStyleTitle2];
    [self.button addTarget:self action:@selector(exportSaves) forControlEvents:UIControlEventTouchUpInside];
    UIStackView* stack = [[UIStackView alloc] initWithArrangedSubviews:@[ title, self.text, self.button ]];
    stack.axis = UILayoutConstraintAxisVertical;
    stack.spacing = 16;
    stack.alignment = UIStackViewAlignmentLeading;
    stack.translatesAutoresizingMaskIntoConstraints = NO;
    UIScrollView* scroll = [UIScrollView new];
    scroll.translatesAutoresizingMaskIntoConstraints = NO;
    [scroll addSubview:stack];
    [self.view addSubview:scroll];
    UILayoutGuide* g = self.view.safeAreaLayoutGuide;
    [NSLayoutConstraint activateConstraints:@[
        [scroll.leadingAnchor constraintEqualToAnchor:g.leadingAnchor],
        [scroll.trailingAnchor constraintEqualToAnchor:g.trailingAnchor],
        [scroll.topAnchor constraintEqualToAnchor:g.topAnchor],
        [scroll.bottomAnchor constraintEqualToAnchor:g.bottomAnchor],
        [stack.leadingAnchor constraintEqualToAnchor:scroll.leadingAnchor constant:24],
        [stack.trailingAnchor constraintEqualToAnchor:scroll.trailingAnchor constant:-24],
        [stack.topAnchor constraintEqualToAnchor:scroll.topAnchor constant:24],
        [stack.bottomAnchor constraintEqualToAnchor:scroll.bottomAnchor constant:-24],
        [stack.widthAnchor constraintEqualToAnchor:scroll.widthAnchor constant:-48],
    ]];
}

- (void)exportSaves {
    NSString* docs = NSSearchPathForDirectoriesInDomains(NSDocumentDirectory, NSUserDomainMask, YES).firstObject;
    NSString* saves = [docs stringByAppendingPathComponent:@"Saves"];
    NSDateFormatter* f = [NSDateFormatter new];
    f.dateFormat = @"yyyyMMdd-HHmm";
    NSString* file = [NSString stringWithFormat:@"papercut-move-from-%@-%@.zip", fromCode(), [f stringFromDate:[NSDate date]]];
    NSString* zip = [NSTemporaryDirectory() stringByAppendingPathComponent:file];
    [[NSFileManager defaultManager] removeItemAtPath:zip error:nil];
    std::string why;
    int files = 0;
    if (!appdata::writeMoveArchive(saves.fileSystemRepresentation, fromCode().UTF8String, zip.fileSystemRepresentation,
                                   &files, why)) {
        [self show:[NSString stringWithFormat:@"The move file couldn't be made: %s. Nothing was changed.", why.c_str()]];
        return;
    }
    if (files == 0) {
        [self show:@"There are no saves or settings here to move."];
        return;
    }
    UIActivityViewController* share =
        [[UIActivityViewController alloc] initWithActivityItems:@[ [NSURL fileURLWithPath:zip] ] applicationActivities:nil];
    share.popoverPresentationController.sourceView = self.button;
    share.completionWithItemsHandler = ^(UIActivityType type, BOOL completed, NSArray* items, NSError* error) {
        if (completed) {
            [self show:[NSString stringWithFormat:@"Exported %d files. Now open Paper Cut: "
                                                  @"Settings > Saves > Move from an older Paper Cut > Import from an older Paper Cut.", files]];
        }
    };
    [self presentViewController:share animated:YES completion:nil];
}

- (void)show:(NSString*)message {
    UIAlertController* a = [UIAlertController alertControllerWithTitle:nil
                                                               message:message
                                                        preferredStyle:UIAlertControllerStyleAlert];
    [a addAction:[UIAlertAction actionWithTitle:@"OK" style:UIAlertActionStyleDefault handler:nil]];
    [self presentViewController:a animated:YES completion:nil];
}

@end

@interface BridgeDelegate : UIResponder <UIApplicationDelegate>
@property(nonatomic, strong) UIWindow* window;
@end

@implementation BridgeDelegate
- (BOOL)application:(UIApplication*)app didFinishLaunchingWithOptions:(NSDictionary*)options {
    self.window = [[UIWindow alloc] initWithFrame:UIScreen.mainScreen.bounds];
    self.window.rootViewController = [BridgeController new];
    [self.window makeKeyAndVisible];
    return YES;
}
@end

int main(int argc, char* argv[]) {
    @autoreleasepool {
        return UIApplicationMain(argc, argv, nil, NSStringFromClass([BridgeDelegate class]));
    }
}
