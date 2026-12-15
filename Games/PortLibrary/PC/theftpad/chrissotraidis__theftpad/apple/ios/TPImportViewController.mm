#import "TPImportViewController.h"

#import "TPGameData.h"

#import <UniformTypeIdentifiers/UniformTypeIdentifiers.h>

static NSArray<UTType *> *TPImportTypes(void) {
    NSMutableArray<UTType *> *types = [NSMutableArray arrayWithObjects:UTTypeFolder, UTTypeZIP,
                                       UTTypeDiskImage, UTTypeExecutable, UTTypeArchive, nil];
    for (NSString *extension in @[@"iso", @"7z", @"exe", @"hdr", @"cab"]) {
        UTType *type = [UTType typeWithFilenameExtension:extension];
        if (type != nil)
            [types addObject:type];
    }
    return types;
}

#pragma mark - Presenter

@implementation TPImportPresenter {
    __weak UIViewController *_presenter;
    void (^_completion)(NSString *);
    UIAlertController *_progressAlert;
    UIProgressView *_progressView;
}

- (void)importFrom:(NSURL *)source presentedBy:(UIViewController *)presenter completion:(void (^)(NSString *))completion {
    _presenter = presenter;
    _completion = [completion copy];
    if (source != nil) {
        [self startImport:source];
        return;
    }
    UIDocumentPickerViewController *picker =
        [[UIDocumentPickerViewController alloc] initForOpeningContentTypes:TPImportTypes() asCopy:NO];
    picker.delegate = self;
    picker.allowsMultipleSelection = NO;
    [presenter presentViewController:picker animated:YES completion:nil];
}

- (void)documentPicker:(UIDocumentPickerViewController *)controller didPickDocumentsAtURLs:(NSArray<NSURL *> *)urls {
    (void)controller;
    [self startImport:urls.firstObject];
}

- (void)documentPickerWasCancelled:(UIDocumentPickerViewController *)controller {
    (void)controller;
    _completion(@"");
}

- (void)startImport:(NSURL *)source {
    _progressAlert = [UIAlertController alertControllerWithTitle:@"Importing GTA2"
                                                         message:@"Preparing…\n\n"
                                                  preferredStyle:UIAlertControllerStyleAlert];
    _progressView = [[UIProgressView alloc] initWithProgressViewStyle:UIProgressViewStyleDefault];
    _progressView.translatesAutoresizingMaskIntoConstraints = NO;
    [_progressAlert.view addSubview:_progressView];
    [NSLayoutConstraint activateConstraints:@[
        [_progressView.leadingAnchor constraintEqualToAnchor:_progressAlert.view.leadingAnchor constant:24.0],
        [_progressView.trailingAnchor constraintEqualToAnchor:_progressAlert.view.trailingAnchor constant:-24.0],
        [_progressView.bottomAnchor constraintEqualToAnchor:_progressAlert.view.bottomAnchor constant:-24.0],
    ]];
    [_presenter presentViewController:_progressAlert animated:YES completion:nil];
    UIAlertController *alert = _progressAlert;
    UIProgressView *bar = _progressView;
    void (^completion)(NSString *) = _completion;
    [TPGameData importFromURL:source
        progress:^(double fraction, NSString *status) {
            bar.progress = (float)fraction;
            alert.message = [NSString stringWithFormat:@"%@\n\n", status.length ? status : @"Copying…"];
        }
        completion:^(NSString *error) {
            [alert dismissViewControllerAnimated:YES completion:^{
                completion(error);
            }];
        }];
}

@end

#pragma mark - First launch

@implementation TPImportViewController {
    UIScrollView *_scroll;
    UILabel *_statusLabel;
    UIProgressView *_progressView;
    UIButton *_chooseButton;
    UIButton *_folderButton;
    TPImportPresenter *_presenter;
    BOOL _installed;
}

+ (void)runUntilGameDataInstalled {
    UIWindowScene *scene = nil;
    while (scene == nil) {
        for (UIScene *connected in UIApplication.sharedApplication.connectedScenes) {
            if ([connected isKindOfClass:UIWindowScene.class])
                scene = (UIWindowScene *)connected;
        }
        if (scene == nil)
            CFRunLoopRunInMode(kCFRunLoopDefaultMode, 0.05, true);
    }
    TPImportViewController *controller = [TPImportViewController new];
    UIWindow *window = [[UIWindow alloc] initWithWindowScene:scene];
    window.windowLevel = UIWindowLevelNormal + 2.0; // over SDL's launch window
    window.rootViewController = controller;
    [window makeKeyAndVisible];
    // SDL_main is running: the screen lives on a nested run loop until the
    // game data is in place, then reg2.framework can load.
    while (!controller->_installed)
        CFRunLoopRunInMode(kCFRunLoopDefaultMode, 0.05, false);
    window.hidden = YES;
}

- (UIStatusBarStyle)preferredStatusBarStyle {
    return UIStatusBarStyleLightContent;
}

- (void)viewDidLoad {
    [super viewDidLoad];
    self.view.backgroundColor = [UIColor colorWithRed:0.035 green:0.035 blue:0.045 alpha:1.0];

    UIImageView *icon = [[UIImageView alloc] initWithImage:[UIImage imageNamed:@"LaunchMark"]];
    icon.contentMode = UIViewContentModeScaleAspectFit;
    // Smaller on a short screen (an iPhone in landscape), so the buttons stay in view.
    BOOL compact = self.traitCollection.verticalSizeClass == UIUserInterfaceSizeClassCompact ||
                   UIScreen.mainScreen.bounds.size.height < 500.0;
    CGFloat iconSide = compact ? 56.0 : 96.0;
    icon.layer.cornerRadius = iconSide * 0.23;
    icon.layer.masksToBounds = YES;
    [icon.widthAnchor constraintEqualToConstant:iconSide].active = YES;
    [icon.heightAnchor constraintEqualToConstant:iconSide].active = YES;

    UILabel *title = [UILabel new];
    title.text = @"TheftPad";
    title.textColor = UIColor.whiteColor;
    title.font = [UIFont systemFontOfSize:compact ? 26.0 : 34.0 weight:UIFontWeightHeavy];

    UILabel *body = [UILabel new];
    body.numberOfLines = 0;
    body.textAlignment = NSTextAlignmentCenter;
    body.textColor = [UIColor colorWithWhite:0.82 alpha:1.0];
    body.font = [UIFont systemFontOfSize:16.0 weight:UIFontWeightRegular];
    body.text = @"TheftPad plays Grand Theft Auto 2 from your own copy of the PC game: the Steam release, the "
                @"original CD or the 2004 Rockstar Classics installer. Choose your GTA2 folder (or its data "
                @"folder), a .zip of it, the disc image or the installer. TheftPad copies the game data into "
                @"its own storage on this device. Nothing is uploaded.";

    UILabel *hint = [UILabel new];
    hint.numberOfLines = 0;
    hint.textAlignment = NSTextAlignmentCenter;
    hint.textColor = [UIColor colorWithWhite:0.60 alpha:1.0];
    hint.font = [UIFont systemFontOfSize:13.0 weight:UIFontWeightRegular];
    hint.text = @"From a Mac, you can also copy the folder into Files › On My iPad (or iPhone) › TheftPad › Import, "
                @"then choose Import from TheftPad Folder.";

    _chooseButton = [self actionButton:@"Choose GTA2 Folder or File…" primary:YES action:@selector(choose)];
    _folderButton = [self actionButton:@"Import from TheftPad Folder" primary:NO action:@selector(importFolder)];

    _progressView = [[UIProgressView alloc] initWithProgressViewStyle:UIProgressViewStyleDefault];
    _progressView.hidden = YES;
    _progressView.progressTintColor = [UIColor colorWithRed:0.12 green:0.48 blue:0.82 alpha:1.0];

    _statusLabel = [UILabel new];
    _statusLabel.numberOfLines = 0;
    _statusLabel.textAlignment = NSTextAlignmentCenter;
    _statusLabel.textColor = [UIColor colorWithRed:1.0 green:0.78 blue:0.20 alpha:1.0];
    _statusLabel.font = [UIFont systemFontOfSize:14.0 weight:UIFontWeightSemibold];

    UILabel *legal = [UILabel new];
    legal.numberOfLines = 0;
    legal.textAlignment = NSTextAlignmentCenter;
    legal.textColor = [UIColor colorWithWhite:0.45 alpha:1.0];
    legal.font = [UIFont systemFontOfSize:11.0];
    legal.text = @"Unofficial. Not affiliated with or endorsed by Rockstar Games or Take-Two Interactive. "
                 @"No game data is included.";

    UIStackView *stack = [[UIStackView alloc] initWithArrangedSubviews:@[
        icon, title, body, _chooseButton, _folderButton, _progressView, _statusLabel, hint, legal
    ]];
    stack.axis = UILayoutConstraintAxisVertical;
    stack.alignment = UIStackViewAlignmentCenter;
    stack.spacing = 14.0;
    [stack setCustomSpacing:4.0 afterView:icon];
    [stack setCustomSpacing:22.0 afterView:body];
    stack.translatesAutoresizingMaskIntoConstraints = NO;

    UIScrollView *scroll = [UIScrollView new];
    scroll.translatesAutoresizingMaskIntoConstraints = NO;
    _scroll = scroll;
    [self.view addSubview:scroll];
    [scroll addSubview:stack];
    UILayoutGuide *safe = self.view.safeAreaLayoutGuide;
    UILayoutGuide *content = scroll.contentLayoutGuide;
    UILayoutGuide *frame = scroll.frameLayoutGuide;
    // Centered when it fits; on a short screen (an iPhone in landscape) the
    // content keeps its height and scrolls.
    NSLayoutConstraint *fitHeight = [content.heightAnchor constraintEqualToAnchor:frame.heightAnchor];
    fitHeight.priority = UILayoutPriorityDefaultLow;
    [NSLayoutConstraint activateConstraints:@[
        [scroll.leadingAnchor constraintEqualToAnchor:safe.leadingAnchor],
        [scroll.trailingAnchor constraintEqualToAnchor:safe.trailingAnchor],
        [scroll.topAnchor constraintEqualToAnchor:safe.topAnchor],
        [scroll.bottomAnchor constraintEqualToAnchor:safe.bottomAnchor],
        [content.widthAnchor constraintEqualToAnchor:frame.widthAnchor],
        [content.heightAnchor constraintGreaterThanOrEqualToAnchor:frame.heightAnchor],
        fitHeight,
        [stack.topAnchor constraintGreaterThanOrEqualToAnchor:content.topAnchor constant:24.0],
        [stack.bottomAnchor constraintLessThanOrEqualToAnchor:content.bottomAnchor constant:-24.0],
        [stack.centerXAnchor constraintEqualToAnchor:content.centerXAnchor],
        [stack.centerYAnchor constraintEqualToAnchor:content.centerYAnchor],
        [stack.widthAnchor constraintLessThanOrEqualToConstant:560.0],
        [stack.widthAnchor constraintLessThanOrEqualToAnchor:frame.widthAnchor constant:-48.0],
        [_chooseButton.widthAnchor constraintEqualToConstant:320.0],
        [_folderButton.widthAnchor constraintEqualToConstant:320.0],
        [_progressView.widthAnchor constraintEqualToConstant:320.0],
        [body.widthAnchor constraintEqualToAnchor:stack.widthAnchor],
        [hint.widthAnchor constraintEqualToAnchor:stack.widthAnchor],
        [legal.widthAnchor constraintEqualToAnchor:stack.widthAnchor],
        [_statusLabel.widthAnchor constraintEqualToAnchor:stack.widthAnchor],
    ]];
    // As wide as allowed: the labels wrap at that width.
    NSLayoutConstraint *wide = [stack.widthAnchor constraintEqualToConstant:560.0];
    wide.priority = UILayoutPriorityDefaultHigh;
    wide.active = YES;
}

- (UIButton *)actionButton:(NSString *)title primary:(BOOL)primary action:(SEL)action {
    UIButton *button = [UIButton buttonWithType:UIButtonTypeSystem];
    [button setTitle:title forState:UIControlStateNormal];
    [button setTitleColor:UIColor.whiteColor forState:UIControlStateNormal];
    [button setTitleColor:[UIColor colorWithWhite:1.0 alpha:0.4] forState:UIControlStateDisabled];
    button.titleLabel.font = [UIFont systemFontOfSize:17.0 weight:UIFontWeightBold];
    button.backgroundColor = primary ? [UIColor colorWithRed:0.12 green:0.48 blue:0.82 alpha:1.0]
                                     : [UIColor colorWithWhite:0.18 alpha:0.88];
    button.layer.cornerRadius = 12.0;
    [button.heightAnchor constraintEqualToConstant:50.0].active = YES;
    [button addTarget:self action:action forControlEvents:UIControlEventTouchUpInside];
    return button;
}

- (void)choose {
    [self importFrom:nil];
}

- (void)importFolder {
    NSURL *candidate = [TPGameData importCandidate];
    if (candidate == nil) {
        [self showStatus:@"The TheftPad › Import folder in Files is empty. Copy your GTA2 folder (or a .zip of it) "
                         @"there first."];
        return;
    }
    [self importFrom:candidate];
}

- (void)showStatus:(NSString *)status {
    _statusLabel.text = status;
    [self.view layoutIfNeeded];
    [_scroll scrollRectToVisible:[_scroll convertRect:_statusLabel.bounds fromView:_statusLabel] animated:YES];
}

- (void)importFrom:(NSURL *)source {
    _chooseButton.enabled = NO;
    _folderButton.enabled = NO;
    _statusLabel.text = @"";
    _presenter = [TPImportPresenter new];
    __weak TPImportViewController *weakSelf = self;
    [_presenter importFrom:source presentedBy:self completion:^(NSString *error) {
        [weakSelf importFinished:error];
    }];
}

- (void)importFinished:(NSString *)error {
    _chooseButton.enabled = YES;
    _folderButton.enabled = YES;
    if (error == nil && [TPGameData isInstalled]) {
        _installed = YES;
        return;
    }
    [self showStatus:error.length ? error : @""];
}

@end
