#include <fcntl.h>
#include <sys/stat.h>
#include <unistd.h>
// SPDX-License-Identifier: Apache-2.0
// UIKit presentation only. All story commands run on the Godot thread.
#import <UIKit/UIKit.h>
#import <AVFoundation/AVFoundation.h>
#import <PDFKit/PDFKit.h>
#import <CoreHaptics/CoreHaptics.h>
#import <GameController/GameController.h>
#import <UIKit/UIGestureRecognizerSubclass.h>
#include <stdlib.h>
#include <stdint.h>
#include <string.h>
#include "WA2Theme.h"

static NSMutableArray<NSString *> *WA2Events;
static NSData *WA2Metrics;
static uint64_t WA2MetricsRevision;
static NSObject *WA2Lock;
static void WA2Enqueue(NSString *action) {
    if (action.length) @synchronized (WA2Lock) { [WA2Events addObject:action]; }
}
static UIColor *WA2Ink(void) { return [UIColor colorWithRed:0.01 green:0.14 blue:0.20 alpha:1]; }
static UIColor *WA2Accent(void) { return [UIColor colorWithRed:0.54 green:0.87 blue:0.94 alpha:1]; }
static NSString *WA2BuildLabel(void) {
    NSBundle *bundle = NSBundle.mainBundle;
    NSString *version = [bundle objectForInfoDictionaryKey:@"CFBundleShortVersionString"];
    NSString *build = [bundle objectForInfoDictionaryKey:@"CFBundleVersion"];
    return version.length && build.length ? [NSString stringWithFormat:@"Version %@ · Build %@", version, build] : @"";
}
static BOOL WA2ApplyAudioMix(BOOL mix) {
    AVAudioSession *session = AVAudioSession.sharedInstance;
    AVAudioSessionCategoryOptions options = session.categoryOptions;
    if (mix) options |= AVAudioSessionCategoryOptionMixWithOthers;
    else options &= ~AVAudioSessionCategoryOptionMixWithOthers;
    if ([session.category isEqual:AVAudioSessionCategoryPlayback] && session.categoryOptions == options) return YES;
    NSError *error = nil;
    if ([session setCategory:AVAudioSessionCategoryPlayback withOptions:options error:&error]) return YES;
    NSLog(@"WA2 audio session: %@", error.localizedDescription);
    return NO;
}
static BOOL WA2LowPowerActive(void) {
    NSInteger mode = [NSUserDefaults.standardUserDefaults integerForKey:@"WA2LowPower"];
    return mode == 1 || (mode != 2 && NSProcessInfo.processInfo.lowPowerModeEnabled);
}
static BOOL WA2MotionEnabled(void) {
    return !WA2LowPowerActive() && !UIAccessibilityIsReduceMotionEnabled() && (![NSUserDefaults.standardUserDefaults objectForKey:@"WA2MenuAnimations"] || [NSUserDefaults.standardUserDefaults boolForKey:@"WA2MenuAnimations"]);
}
static CGFloat WA2MotionScale(void) {
    NSInteger strength=[NSUserDefaults.standardUserDefaults integerForKey:@"WA2AnimationStrength"];
    return strength == 1 ? 0.6 : 1.0;
}

// Accessibility fallback uses the same engine-owned reading preference as
// the shared canvas. Preserve its other text attributes, including glyph fades.
static void WA2ApplyReadingSpacing(UITextView *view, NSDictionary *state) {
    if (!view.textStorage.length || !view.font) return;
    NSInteger spacing=state[@"readerSpacing"] ? [state[@"readerSpacing"] integerValue] : 1;
    CGFloat ratio=spacing==0 ? 1.20 : spacing==2 ? 1.55 : 1.35;
    NSMutableParagraphStyle *paragraph=[[view.textStorage attribute:NSParagraphStyleAttributeName atIndex:0 effectiveRange:NULL] mutableCopy];
    if (!paragraph) paragraph=[[NSMutableParagraphStyle alloc] init];
    paragraph.minimumLineHeight=paragraph.maximumLineHeight=view.font.pointSize*ratio;
    [view.textStorage addAttribute:NSParagraphStyleAttributeName value:paragraph range:NSMakeRange(0,view.textStorage.length)];
}

@class WA2PhoneView, WA2MusicView, WA2ArtworkView, WA2Dock, WA2MenuRibbon, WA2SettingsHeader, WA2BacklogScroll;
static WA2PhoneView *WA2Phone;

// Keep the publisher's typesetting, page order and zoomable artwork in PDFKit.
@interface WA2NovelDocument : UIViewController
@property(nonatomic,strong) PDFView *reader;
@property(nonatomic,strong) PDFDocument *document;
@property(nonatomic,copy) NSString *positionKey;
@property(nonatomic,strong) UIImage *backArt;
@property(nonatomic,strong) UIImage *pressedBackArt;
@end
@implementation WA2NovelDocument
- (void)loadView {
    self.view=[[UIView alloc] initWithFrame:CGRectZero];
    self.view.backgroundColor=[UIColor colorWithRed:.035 green:.09 blue:.11 alpha:1];
    self.reader=[[PDFView alloc] initWithFrame:CGRectZero];
    self.reader.translatesAutoresizingMaskIntoConstraints=NO;
    [self.view addSubview:self.reader];
    self.reader.autoScales=YES;
    self.reader.displayMode=kPDFDisplaySinglePageContinuous;
    self.reader.displayDirection=kPDFDisplayDirectionVertical;
    self.reader.document=self.document;
    self.reader.accessibilityLabel=self.title;
    UIButton *back=[UIButton buttonWithType:UIButtonTypeCustom];
    back.translatesAutoresizingMaskIntoConstraints=NO;
    [back setImage:self.backArt forState:UIControlStateNormal];
    [back setImage:self.pressedBackArt forState:UIControlStateHighlighted];
    back.accessibilityLabel=@"Back to Digital Novels";
    [back addTarget:self action:@selector(closeDocument) forControlEvents:UIControlEventTouchUpInside];
    [self.view addSubview:back];
    UILayoutGuide *safe=self.view.safeAreaLayoutGuide;
    [NSLayoutConstraint activateConstraints:@[
        [back.leadingAnchor constraintEqualToAnchor:safe.leadingAnchor constant:4],
        [back.topAnchor constraintEqualToAnchor:safe.topAnchor],
        [back.widthAnchor constraintEqualToConstant:44], [back.heightAnchor constraintEqualToConstant:44],
        [self.reader.topAnchor constraintEqualToAnchor:back.bottomAnchor],
        [self.reader.leadingAnchor constraintEqualToAnchor:safe.leadingAnchor],
        [self.reader.trailingAnchor constraintEqualToAnchor:safe.trailingAnchor],
        [self.reader.bottomAnchor constraintEqualToAnchor:safe.bottomAnchor]]];
}
- (void)viewDidAppear:(BOOL)animated {
    [super viewDidAppear:animated];
    NSInteger page=[NSUserDefaults.standardUserDefaults integerForKey:self.positionKey];
    if(page>0 && (NSUInteger)page<self.document.pageCount)
        [self.reader goToPage:[self.document pageAtIndex:(NSUInteger)page]];
    [NSNotificationCenter.defaultCenter addObserver:self selector:@selector(remember:) name:PDFViewPageChangedNotification object:self.reader];
}
- (void)remember:(NSNotification *)notification {
    if(!self.reader.currentPage)return;
    NSUInteger page=[self.document indexForPage:self.reader.currentPage];
    if(page!=NSNotFound)[NSUserDefaults.standardUserDefaults setInteger:page forKey:self.positionKey];
}
- (void)viewWillDisappear:(BOOL)animated {
    [self remember:nil];
    [NSNotificationCenter.defaultCenter removeObserver:self name:PDFViewPageChangedNotification object:self.reader];
    [super viewWillDisappear:animated];
}
- (void)closeDocument { [self dismissViewControllerAnimated:YES completion:nil]; }
@end

@interface WA2NavigationController : UINavigationController
@end
@implementation WA2NavigationController
- (void)viewDidLayoutSubviews {
    [super viewDidLayoutSubviews];
    // The exported landscape host can leave UIKit's bar a few points above
    // the portrait safe area after rotation. Move the whole bar, preserving
    // its 44-point targets, rather than clipping or shrinking the Back button.
    CGRect bar=self.navigationBar.frame;
    CGFloat top=self.view.safeAreaInsets.top;
    if (bar.origin.y < top-0.5) { bar.origin.y=top; self.navigationBar.frame=bar; }
}
- (BOOL)shouldAutorotate { return YES; }
- (UIInterfaceOrientationMask)supportedInterfaceOrientations {
    NSString *preference = [NSUserDefaults.standardUserDefaults stringForKey:@"WA2Orientation"];
    if ([preference isEqual:@"portrait"]) return UIInterfaceOrientationMaskPortrait;
    if ([preference isEqual:@"landscape"]) return UIInterfaceOrientationMaskLandscape;
    return UIInterfaceOrientationMaskAllButUpsideDown;
}
@end

@interface WA2MenuController : UIViewController <UITableViewDelegate, UITableViewDataSource, UIAdaptivePresentationControllerDelegate, UIDocumentPickerDelegate>
@property(nonatomic, strong) UITableView *tableView;
@property(nonatomic, strong) NSDictionary *model;
@property(nonatomic, strong) UITextView *document;
@property(nonatomic, strong) NSDictionary *parentModel;
@property(nonatomic, copy) void (^optionHandler)(NSInteger);
@property(nonatomic) NSInteger settingsPage;
@property(nonatomic) BOOL platformServiceOnly;
- (void)openTranslationPicker;
- (void)openGameArchive;
@property(nonatomic, weak) UIDocumentPickerViewController *gameArchivePicker;
- (void)openSavePicker:(NSDictionary *)request importing:(BOOL)importing;
@property(nonatomic, weak) UIDocumentPickerViewController *savePicker;
@property(nonatomic, copy) NSDictionary *savePickerRequest;
@property(nonatomic) CGSize lastLayoutSize;
@property(nonatomic, strong) WA2MusicView *music;
@property(nonatomic, strong) WA2ArtworkView *artwork;
@property(nonatomic, strong) WA2MenuRibbon *footer;
@property(nonatomic, strong) WA2MenuRibbon *ribbon;
@property(nonatomic, strong) WA2SettingsHeader *settingsHeader;
@property(nonatomic, strong) UIButton *defaults;
@property(nonatomic, strong) UIButton *exitButton;
@property(nonatomic, strong) UIImageView *backlogBacking;
@property(nonatomic, strong) WA2BacklogScroll *backlogScroll;
- (NSArray *)visibleRows;
- (void)options:(NSString *)title choices:(NSArray<NSString *> *)labels handler:(void (^)(NSInteger))handler;
- (void)replaceModel:(NSDictionary *)model;
- (void)updatePlayback;
- (NSInteger)gridColumns;
- (instancetype)initWithStyle:(UITableViewStyle)style;
- (void)scrollToLatestHistory;
@end

@interface WA2PhoneView : UIView <UIGestureRecognizerDelegate>
@property(nonatomic, strong) NSDictionary *state;
@property(nonatomic, strong) UIVisualEffectView *reader;
@property(nonatomic, strong) UITextView *speaker;
@property(nonatomic, strong) UIImageView *panel;
@property(nonatomic, strong) CAGradientLayer *panelFade;
@property(nonatomic, strong) CAGradientLayer *panelSideFade;
@property(nonatomic, strong) UIImageView *ornament;
@property(nonatomic, strong) UIImageView *readMark;
@property(nonatomic, strong) UITextView *dialogue;
@property(nonatomic, strong) UITextView *caption;
@property(nonatomic, strong) WA2Dock *toolbar;
@property(nonatomic, strong) UIVisualEffectView *dock;
@property(nonatomic, strong) CAGradientLayer *scrim;
@property(nonatomic, strong) UIButton *advanceButton;
@property(nonatomic, strong) UIButton *imageButton;
@property(nonatomic, strong) UIStackView *choices;
@property(nonatomic, strong) UIScrollView *choiceScroll;
@property(nonatomic, strong) UIView *home;
@property(nonatomic, strong) UIImageView *homeBackground;
@property(nonatomic, strong) CAEmitterLayer *homeSnow;
@property(nonatomic, strong) UIView *homeBrand;
@property(nonatomic, strong) UIImageView *homeCredit;
@property(nonatomic, strong) UIImageView *homeRule;
@property(nonatomic, strong) UIStackView *homeStack;
@property(nonatomic, strong) UIButton *movieTapArea;
@property(nonatomic, strong) UITapGestureRecognizer *movieDoubleTap;
@property(nonatomic, strong) UILongPressGestureRecognizer *readerHold;
@property(nonatomic, strong) UINavigationController *menu;
@property(nonatomic, strong) WA2MenuController *platformServices;
@property(nonatomic, strong) UIView *notice;
@property(nonatomic, weak) UIViewController *controller;
@property(nonatomic) CGRect artFrame;
- (void)updateState:(NSDictionary *)state;
- (void)showMenu:(NSDictionary *)model;
- (BOOL)applyPhonePreference:(NSString *)action index:(NSInteger)index;
- (void)requestOrientation;
- (void)refreshFonts;
- (void)advance:(UITapGestureRecognizer *)tap;
- (void)skipMovie:(UITapGestureRecognizer *)tap;
- (CGFloat)dialogueOverflow;
@end

static UIButton *WA2Button(NSString *title, NSString *symbol, NSString *action) {
    UIButtonConfiguration *config = UIButtonConfiguration.plainButtonConfiguration;
    // The imported-font caption is the only text layer. UIKit otherwise draws
    // its disabled-state title again despite a transparent foreground color.
    config.title = nil;
    config.image = nil;
    config.imagePadding = 8;
    config.baseForegroundColor = UIColor.clearColor;
    config.background = UIBackgroundConfiguration.clearConfiguration;
    config.background.image = WA2PanelArt(CGSizeMake(161,36),NO,NO);
    config.contentInsets = NSDirectionalEdgeInsetsMake(12, 12, 12, 12);
    UIButton *button = [WA2ThemedButton buttonWithConfiguration:config primaryAction:
        [UIAction actionWithHandler:^(__kindof UIAction *unused) { WA2Enqueue(action); }]];
    ((WA2ThemedButton *)button).lastPanel = config.background.image;
    button.configurationUpdateHandler = ^(UIButton *control) {
        for (NSNumber *tag in @[@901,@902,@924]) {
            UIView *caption=[control viewWithTag:tag.integerValue];
            if ([caption isKindOfClass:UITextView.class]) WA2TintCaption((UITextView *)caption,control.highlighted || control.selected);
        }
        float opacity = control.enabled ? (control.highlighted ? 0.72 : 1) : 0.4;
        if (WA2MotionEnabled() && control.layer.opacity != opacity) {
            CABasicAnimation *fade = [CABasicAnimation animationWithKeyPath:@"opacity"];
            fade.fromValue = @(control.layer.opacity); fade.toValue = @(opacity); fade.duration = 0.12 * WA2MotionScale();
            [control.layer addAnimation:fade forKey:@"wa2-button-response"];
        }
        control.layer.opacity = opacity;
    };
    button.accessibilityLabel = title;
    UITextView *caption = WA2Caption(title, 18, NSTextAlignmentCenter);
    caption.tag = 901; caption.translatesAutoresizingMaskIntoConstraints = NO;
    [button addSubview:caption];
    [NSLayoutConstraint activateConstraints:@[
        [caption.leadingAnchor constraintEqualToAnchor:button.leadingAnchor constant:14],
        [caption.trailingAnchor constraintEqualToAnchor:button.trailingAnchor constant:-14],
        [caption.centerYAnchor constraintEqualToAnchor:button.centerYAnchor],
        [caption.heightAnchor constraintGreaterThanOrEqualToConstant:28]]];
    return button;
}

#include "WA2SpecialsViews.h"

static BOOL WA2ShowTap(UIView *host, CGPoint point) {
    NSInteger mode = [NSUserDefaults.standardUserDefaults objectForKey:@"WA2TapFeedback"] ? [NSUserDefaults.standardUserDefaults integerForKey:@"WA2TapFeedback"] : 1;
    if (!mode || !WA2MotionEnabled()) return NO;
    UIImage *image = WA2ThemeImage(@"tap_snow");
    if (!image) return NO;
    // Feedback never participates in hit testing or queues a story command.
    NSArray *previous = [host.subviews filteredArrayUsingPredicate:[NSPredicate predicateWithBlock:^BOOL(UIView *view, NSDictionary *bindings) { return view.tag == 922; }]];
    if (previous.count >= 4) [previous.firstObject removeFromSuperview];
    CGFloat size = mode == 2 ? 46 : 30;
    UIImageView *flake = [[UIImageView alloc] initWithImage:image]; flake.tag = 922;
    flake.userInteractionEnabled = NO; flake.isAccessibilityElement = NO;
    flake.frame = CGRectMake(point.x-size/2,point.y-size/2,size,size); flake.alpha = mode == 2 ? 0.8 : 0.55;
    flake.transform = CGAffineTransformMakeScale(0.7,0.7); [host addSubview:flake];
    for (int n=0; n<3; n++) {
        UIImageView *spark = [[UIImageView alloc] initWithImage:image]; spark.tag = 923;
        spark.frame = CGRectMake(size/2-3,size/2-3,6,6); spark.alpha = 0;
        [flake addSubview:spark];
    }
    [UIView animateKeyframesWithDuration:0.48*WA2MotionScale() delay:0 options:UIViewKeyframeAnimationOptionCalculationModeCubic animations:^{
        [UIView addKeyframeWithRelativeStartTime:0 relativeDuration:0.25 animations:^{
            flake.transform = CGAffineTransformMakeScale(1,1);
            for (UIView *spark in flake.subviews) spark.alpha = 0.7;
        }];
        [UIView addKeyframeWithRelativeStartTime:0.18 relativeDuration:0.82 animations:^{
            flake.alpha = 0; flake.transform = CGAffineTransformRotate(CGAffineTransformMakeScale(1.2,1.2),0.22);
            int n=0; for (UIView *spark in flake.subviews) {
                CGFloat angle = n++ * M_PI*2/3 - M_PI/2;
                spark.center = CGPointMake(size/2+cos(angle)*size*0.72,size/2+sin(angle)*size*0.72);
                spark.transform = CGAffineTransformMakeScale(0.5,0.5);
            }
        }];
    } completion:^(BOOL finished) { [flake removeFromSuperview]; }];
    return YES;
}
@interface WA2TouchFeedback : UIGestureRecognizer
@property(nonatomic) CGPoint start;
@property(nonatomic) NSTimeInterval startTime;
@property(nonatomic) BOOL tracking;
@end
@implementation WA2TouchFeedback
- (BOOL)canPreventGestureRecognizer:(UIGestureRecognizer *)other { return NO; }
- (BOOL)canBePreventedByGestureRecognizer:(UIGestureRecognizer *)other { return NO; }
- (void)touchesBegan:(NSSet<UITouch *> *)touches withEvent:(UIEvent *)event {
    UITouch *touch = touches.anyObject; self.tracking = event.allTouches.count == 1;
    self.start = [touch locationInView:self.view]; self.startTime = touch.timestamp;
}
- (void)touchesMoved:(NSSet<UITouch *> *)touches withEvent:(UIEvent *)event {
    CGPoint point = [touches.anyObject locationInView:self.view];
    if (hypot(point.x-self.start.x,point.y-self.start.y)>10) self.tracking = NO;
}
- (void)touchesEnded:(NSSet<UITouch *> *)touches withEvent:(UIEvent *)event {
    UITouch *touch = touches.anyObject;
    if (self.tracking && touch.timestamp-self.startTime < 0.45) WA2ShowTap(self.view,[touch locationInView:self.view]);
    self.state = UIGestureRecognizerStateFailed;
}
- (void)touchesCancelled:(NSSet<UITouch *> *)touches withEvent:(UIEvent *)event { self.state = UIGestureRecognizerStateFailed; }
- (void)reset { [super reset]; self.tracking = NO; }
@end

// A notice sits above the current menu without replacing its model or selection.
// Dismissal returns to that exact context; only the engine owns pause/resume.
@interface WA2NoticeView : UIView
@property(nonatomic, strong) UIView *card;
@property(nonatomic, strong) UIImageView *icon;
@property(nonatomic, strong) UITextView *heading;
@property(nonatomic, strong) UITextView *body;
@property(nonatomic, strong) UIButton *accept;
@property(nonatomic, strong) UIButton *suppress;
- (instancetype)initWithModel:(NSDictionary *)model;
@end
@implementation WA2NoticeView
- (instancetype)initWithModel:(NSDictionary *)model {
    if (!(self = [super initWithFrame:CGRectZero])) return nil;
    self.autoresizingMask = UIViewAutoresizingFlexibleWidth | UIViewAutoresizingFlexibleHeight;
    self.backgroundColor = [UIColor.blackColor colorWithAlphaComponent:0.55];
    self.accessibilityViewIsModal = YES;
    self.card = [[UIView alloc] init]; self.card.backgroundColor = [WA2Ink() colorWithAlphaComponent:0.98];
    self.card.layer.borderWidth = 1; self.card.layer.borderColor = [WA2Accent() colorWithAlphaComponent:0.6].CGColor;
    self.card.clipsToBounds = YES; [self addSubview:self.card];
    self.icon = [[UIImageView alloc] initWithImage:WA2Crop(@"page_01", CGRectMake(1,1,28,28))];
    self.icon.contentMode = UIViewContentModeScaleAspectFit; [self.card addSubview:self.icon];
    self.heading = WA2Caption(model[@"title"] ?: @"Notice", 21, NSTextAlignmentLeft); [self.card addSubview:self.heading];
    self.body = WA2Caption(model[@"message"] ?: @"", 17, NSTextAlignmentLeft);
    self.body.scrollEnabled = YES; self.body.userInteractionEnabled = YES;
    WA2UseNativeScrollInk(self.body, YES); [self.card addSubview:self.body];
    __weak WA2NoticeView *weakSelf = self;
    self.accept = WA2Button(@"Return", nil, nil);
    [self.accept addAction:[UIAction actionWithHandler:^(__kindof UIAction *action) {
        [weakSelf removeFromSuperview]; WA2Phone.notice = nil; WA2Enqueue(@"notice_close");
    }] forControlEvents:UIControlEventPrimaryActionTriggered];
    [self.card addSubview:self.accept];
    if ([model[@"warning"] isEqual:@"translation"]) {
        self.suppress = WA2Button(@"Don't remind me again", nil, nil);
        [self.suppress addAction:[UIAction actionWithHandler:^(__kindof UIAction *action) {
            [weakSelf removeFromSuperview]; WA2Phone.notice = nil; WA2Enqueue(@"notice_suppress:translation");
        }] forControlEvents:UIControlEventPrimaryActionTriggered];
        [self.card addSubview:self.suppress];
    }
    return self;
}
- (void)layoutSubviews {
    [super layoutSubviews];
    [self.superview bringSubviewToFront:self];
    CGRect safe = UIEdgeInsetsInsetRect(self.bounds, self.safeAreaInsets);
    CGFloat width = MIN(540, MAX(0, safe.size.width - 32));
    CGFloat headingHeight = MIN(64, MAX(32, [self.heading sizeThatFits:CGSizeMake(MAX(1,width-88),CGFLOAT_MAX)].height));
    CGFloat buttonsHeight = self.suppress ? 100 : 48;
    CGFloat maximum = MIN(520, MAX(0, safe.size.height - 24));
    CGFloat bodyDesired = [self.body sizeThatFits:CGSizeMake(MAX(1,width-40),CGFLOAT_MAX)].height;
    CGFloat bodyHeight = MIN(MAX(40,bodyDesired), MAX(0,maximum-headingHeight-buttonsHeight-48));
    CGFloat height = MIN(maximum, headingHeight+bodyHeight+buttonsHeight+48);
    self.card.frame = CGRectMake(CGRectGetMidX(safe)-width/2, CGRectGetMidY(safe)-height/2, width, height);
    self.icon.frame = CGRectMake(18,18,28,28);
    self.heading.frame = CGRectMake(56,16,MAX(0,width-76),headingHeight);
    self.body.frame = CGRectMake(20,headingHeight+28,MAX(0,width-40),bodyHeight);
    CGFloat buttonY = height-buttonsHeight-12;
    self.accept.frame = CGRectMake(20,buttonY,MAX(0,width-40),44);
    if (self.suppress) self.suppress.frame = CGRectMake(20,buttonY+52,MAX(0,width-40),44);
}
@end

static NSDictionary *WA2PhonePreferences(void) {
    NSUserDefaults *prefs=NSUserDefaults.standardUserDefaults;
    NSString *orientation=[prefs stringForKey:@"WA2Orientation"] ?: @"auto";
    double font=[prefs doubleForKey:@"WA2ReaderSize"];
    return @{@"native_orientation":@([orientation isEqual:@"portrait"]?1:[orientation isEqual:@"landscape"]?2:0),
        @"native_text_size":@(font==17?0:font==23?2:1),
        @"native_text_layout":@([prefs boolForKey:@"WA2FullScreenText"]?1:0),
        @"native_scene_layout":@([prefs boolForKey:@"WA2PortraitReflow"]?1:0),
        @"native_animations":@([prefs objectForKey:@"WA2AnimationStrength"]?MIN(2,[prefs integerForKey:@"WA2AnimationStrength"]):2),
        @"native_tap_feedback":@([prefs objectForKey:@"WA2TapFeedback"]?[prefs integerForKey:@"WA2TapFeedback"]:1),
        @"native_backdrop":@([prefs boolForKey:@"WA2WinterBackdrop"]?2:[prefs boolForKey:@"WA2SoftBackdrop"]?1:0),
        @"native_low_power":@([prefs integerForKey:@"WA2LowPower"]),
        @"native_mix_audio":@([prefs boolForKey:@"WA2MixOtherAudio"]?1:0)};
}

@implementation WA2PhoneView
// The production Godot dock owns these touches. Returning NO here lets the
// underlying game view receive the original buttons without also advancing text.
- (BOOL)pointInside:(CGPoint)point withEvent:(UIEvent *)event {
    NSArray *rect=self.state[@"sharedDockTouchRect"];
    NSArray *recovery=self.state[@"sharedDockRecoveryRect"];
    NSArray *readerRect=self.state[@"sharedReaderRect"];
    NSArray *choiceRect=self.state[@"sharedChoiceRect"];
    NSArray *movieSkipRect=self.state[@"sharedMovieSkipRect"];
    if (!self.menu && movieSkipRect.count==4 &&
        CGRectContainsPoint(CGRectMake([movieSkipRect[0] doubleValue],[movieSkipRect[1] doubleValue],[movieSkipRect[2] doubleValue],[movieSkipRect[3] doubleValue]),point)) return NO;
    if (!self.menu && [self.state[@"sharedChoices"] boolValue] && choiceRect.count==4 &&
        CGRectContainsPoint(CGRectMake([choiceRect[0] doubleValue],[choiceRect[1] doubleValue],[choiceRect[2] doubleValue],[choiceRect[3] doubleValue]),point)) return NO;
    if (!self.menu && [self.state[@"sharedReader"] boolValue] && readerRect.count==4 &&
        CGRectContainsPoint(CGRectMake([readerRect[0] doubleValue],[readerRect[1] doubleValue],[readerRect[2] doubleValue],[readerRect[3] doubleValue]),point)) return NO;
    if (!self.menu && [self.state[@"sharedDock"] boolValue] && rect.count==4 &&
        CGRectContainsPoint(CGRectMake([rect[0] doubleValue],[rect[1] doubleValue],[rect[2] doubleValue],[rect[3] doubleValue]),point)) return NO;
    if (!self.menu && recovery.count==4 &&
        CGRectContainsPoint(CGRectMake([recovery[0] doubleValue],[recovery[1] doubleValue],[recovery[2] doubleValue],[recovery[3] doubleValue]),point)) return NO;
    return [super pointInside:point withEvent:event];
}

- (instancetype)initWithFrame:(CGRect)frame {
    if (!(self = [super initWithFrame:frame])) return nil;
    self.autoresizingMask = UIViewAutoresizingFlexibleWidth | UIViewAutoresizingFlexibleHeight;
    self.overrideUserInterfaceStyle = UIUserInterfaceStyleDark;
    self.backgroundColor = UIColor.clearColor;
    self.scrim = [CAGradientLayer layer];
    self.scrim.colors = @[(id)[UIColor.blackColor colorWithAlphaComponent:0].CGColor,
        (id)[WA2Ink() colorWithAlphaComponent:0.72].CGColor, (id)[WA2Ink() colorWithAlphaComponent:0.94].CGColor];
    self.scrim.locations = @[@0, @0.43, @1];
    [self.layer addSublayer:self.scrim];
    self.reader = [[UIVisualEffectView alloc] initWithEffect:nil];
    self.reader.hidden = YES;
    self.reader.backgroundColor = UIColor.clearColor;
    self.reader.layer.cornerRadius = 3;
    self.reader.clipsToBounds = YES;
    [self addSubview:self.reader];
    self.panel = [[UIImageView alloc] init];
    self.panel.contentMode = UIViewContentModeScaleAspectFill; self.panel.clipsToBounds = YES;
    self.panelFade = [CAGradientLayer layer];
    self.panelFade.colors = @[(id)UIColor.clearColor.CGColor, (id)UIColor.blackColor.CGColor, (id)UIColor.blackColor.CGColor, (id)UIColor.clearColor.CGColor];
    self.panelFade.locations = @[@0, @0.13, @0.75, @1];
    self.panelSideFade = [CAGradientLayer layer];
    self.panelSideFade.colors = self.panelFade.colors; self.panelSideFade.locations = @[@0, @0.08, @0.92, @1];
    self.panelSideFade.startPoint = CGPointMake(0,0.5); self.panelSideFade.endPoint = CGPointMake(1,0.5);
    self.panelFade.mask = self.panelSideFade; self.panel.layer.mask = self.panelFade;
    self.panel.alpha = 0.5;
    [self.reader.contentView addSubview:self.panel];
    self.ornament = [[UIImageView alloc] init];
    self.ornament.contentMode = UIViewContentModeScaleAspectFit;
    self.ornament.alpha = 1;
    [self.reader.contentView addSubview:self.ornament];
    self.speaker = WA2TextView();
    self.speaker.backgroundColor = UIColor.clearColor;
    self.speaker.editable = NO; self.speaker.selectable = NO;
    self.speaker.scrollEnabled = NO; self.speaker.userInteractionEnabled = NO;
    self.speaker.textContainerInset = UIEdgeInsetsZero;
    self.speaker.textContainer.lineFragmentPadding = 0;
    self.speaker.textColor = UIColor.whiteColor;
    self.speaker.font = [UIFont preferredFontForTextStyle:UIFontTextStyleHeadline];
    self.speaker.adjustsFontForContentSizeCategory = NO; // refreshFonts owns scaling once.
    [self.reader.contentView addSubview:self.speaker];
    self.dialogue = WA2TextView();
    self.dialogue.backgroundColor = UIColor.clearColor;
    self.dialogue.textColor = UIColor.whiteColor;
    self.dialogue.editable = NO;
    self.dialogue.selectable = NO;
    self.dialogue.alwaysBounceVertical = NO;
    self.dialogue.showsHorizontalScrollIndicator = NO;
    WA2UseNativeScrollInk(self.dialogue, YES);
    self.dialogue.automaticallyAdjustsScrollIndicatorInsets = NO;
    self.dialogue.contentInsetAdjustmentBehavior = UIScrollViewContentInsetAdjustmentNever;
    self.dialogue.textContainerInset = UIEdgeInsetsMake(0, 0, 12, 0);
    self.dialogue.textContainer.lineFragmentPadding = 0;
    self.dialogue.adjustsFontForContentSizeCategory = NO;
    self.dialogue.accessibilityLabel = @"Dialogue";
    [self.reader.contentView addSubview:self.dialogue];
    self.toolbar = [[WA2Dock alloc] initWithArrangedSubviews:@[
        WA2Button(@"Quick save", nil, @"quick_save"), WA2Button(@"Quick load", nil, @"confirm_quick_load"),
        WA2Button(@"Menu", nil, @"menu"), WA2Button(@"Save", nil, @"saves"), WA2Button(@"Load", nil, @"loads"),
        WA2Button(@"Backlog", nil, @"history"), WA2Button(@"Auto", nil, @"auto"),
        WA2Button(@"Skip", nil, @"skip"), WA2Button(@"Hide", nil, @"hide")]];
    for (UIButton *button in self.toolbar.arrangedSubviews) {
        [button viewWithTag:901].hidden = YES;
        button.maximumContentSizeCategory = UIContentSizeCategoryLarge;
        button.showsLargeContentViewer = YES;
        button.largeContentTitle = button.accessibilityLabel;
        [button addInteraction:[[UILargeContentViewerInteraction alloc] init]];
        UIButtonConfiguration *config = button.configuration;
        config.imagePlacement = NSDirectionalRectEdgeTop;
        config.imagePadding = 4;
        config.contentInsets = NSDirectionalEdgeInsetsMake(6, 6, 6, 6);
        config.titleTextAttributesTransformer = ^NSDictionary *(NSDictionary *attributes) {
            NSMutableDictionary *result = [attributes mutableCopy];
            result[NSFontAttributeName] = [UIFont preferredFontForTextStyle:UIFontTextStyleCaption1];
            return result;
        };
        config.title = nil;
        config.baseForegroundColor = WA2Accent(); config.background.image = nil;
        config.contentInsets = NSDirectionalEdgeInsetsMake(0, 6, 17, 6);
        button.configuration = config;
        UITextView *caption = WA2Caption(button.accessibilityLabel, 11, NSTextAlignmentCenter);
        caption.tag = 902; caption.translatesAutoresizingMaskIntoConstraints = NO;
        [button addSubview:caption];
        [NSLayoutConstraint activateConstraints:@[
            [caption.leadingAnchor constraintEqualToAnchor:button.leadingAnchor],
            [caption.trailingAnchor constraintEqualToAnchor:button.trailingAnchor],
            [caption.bottomAnchor constraintEqualToAnchor:button.bottomAnchor],
            [caption.heightAnchor constraintEqualToConstant:19]]];
    }
    self.dock = [[UIVisualEffectView alloc] initWithEffect:nil];
    self.dock.hidden = YES;
    self.dock.backgroundColor = UIColor.clearColor;
    self.dock.layer.cornerRadius = 3;
    self.dock.clipsToBounds = YES;
    [self.dock.contentView addSubview:self.toolbar];
    [self addSubview:self.dock];
    self.advanceButton = [UIButton buttonWithConfiguration:UIButtonConfiguration.plainButtonConfiguration primaryAction:
        [UIAction actionWithHandler:^(__kindof UIAction *action) { [WA2Phone advance:nil]; }]];
    UIButtonConfiguration *nextConfig = self.advanceButton.configuration;
    nextConfig.title = nil;
    nextConfig.image = [UIImage systemImageNamed:@"chevron.right"];
    nextConfig.imagePlacement = NSDirectionalRectEdgeTrailing;
    nextConfig.imagePadding = 8;
    nextConfig.baseForegroundColor = WA2Accent();
    self.advanceButton.configuration = nextConfig;
    self.advanceButton.accessibilityLabel = @"Continue";
    self.advanceButton.maximumContentSizeCategory = UIContentSizeCategoryLarge;
    self.advanceButton.showsLargeContentViewer = YES;
    self.advanceButton.largeContentTitle = @"Continue";
    [self.advanceButton addInteraction:[[UILargeContentViewerInteraction alloc] init]];
    self.advanceButton.accessibilityHint = @"Read the next portion of a long passage, or advance the story";
    [self.reader.contentView addSubview:self.advanceButton];
    self.readMark = [[UIImageView alloc] init];
    self.readMark.hidden = YES;
    self.readMark.isAccessibilityElement = YES;
    self.readMark.accessibilityLabel = @"Previously read dialogue";
    [self addSubview:self.readMark];
    self.imageButton = WA2Button(@"View scene", @"photo", @"hide");
    // Layout assigns this legacy control its upper-right frame before the
    // first engine state arrives. It must not appear over the startup cover.
    self.imageButton.hidden = YES;
    [self.imageButton viewWithTag:901].hidden = YES;
    UIButtonConfiguration *imageConfig = self.imageButton.configuration;
    imageConfig.title = nil;
    imageConfig.background.image = nil; imageConfig.baseForegroundColor = WA2Accent();
    self.imageButton.configuration = imageConfig;
    self.imageButton.maximumContentSizeCategory = UIContentSizeCategoryLarge;
    [self addSubview:self.imageButton];
    self.choiceScroll = [[WA2ScrollView alloc] init];
    WA2UseNativeScrollInk(self.choiceScroll, YES);
    self.choiceScroll.backgroundColor = [UIColor.blackColor colorWithAlphaComponent:0.56];
    self.choiceScroll.layer.cornerRadius = 0;
    [self addSubview:self.choiceScroll];
    self.choices = [[UIStackView alloc] init];
    self.choices.axis = UILayoutConstraintAxisVertical;
    self.choices.spacing = 8;
    [self.choiceScroll addSubview:self.choices];
    self.caption = WA2Caption(@"", 17, NSTextAlignmentCenter);
    self.caption.backgroundColor = [UIColor.blackColor colorWithAlphaComponent:0.65];
    [self addSubview:self.caption];
    self.movieTapArea = [UIButton buttonWithType:UIButtonTypeCustom];
    self.movieTapArea.hidden = YES;
    [self.movieTapArea addAction:[UIAction actionWithHandler:^(__kindof UIAction *action) {
        if (UIAccessibilityIsVoiceOverRunning()) WA2Enqueue(@"skip_movie");
    }] forControlEvents:UIControlEventPrimaryActionTriggered];
    self.movieDoubleTap = [[UITapGestureRecognizer alloc] initWithTarget:self action:@selector(skipMovie:)];
    self.movieDoubleTap.numberOfTapsRequired = 2;
    [self.movieTapArea addGestureRecognizer:self.movieDoubleTap];
    [self addSubview:self.movieTapArea];
    self.home = [[UIView alloc] init];
    self.home.backgroundColor = UIColor.blackColor; self.home.clipsToBounds=YES;
    self.home.hidden = YES;
    [self addSubview:self.home];
    self.homeBackground = [[UIImageView alloc] init];
    self.homeBackground.contentMode = UIViewContentModeScaleAspectFill; self.homeBackground.clipsToBounds = YES;
    [self.home addSubview:self.homeBackground];
    self.homeSnow = [CAEmitterLayer layer]; self.homeSnow.emitterShape = kCAEmitterLayerRectangle;
    self.homeSnow.emitterMode = kCAEmitterLayerVolume;
    UIGraphicsImageRenderer *snowRenderer = [[UIGraphicsImageRenderer alloc] initWithSize:CGSizeMake(6,6)];
    UIImage *snow = [snowRenderer imageWithActions:^(UIGraphicsImageRendererContext *context) {
        [UIColor.whiteColor setFill]; [[UIBezierPath bezierPathWithOvalInRect:CGRectMake(1,1,4,4)] fill];
    }];
    CAEmitterCell *flake = [CAEmitterCell emitterCell]; flake.contents = (id)snow.CGImage;
    flake.birthRate = 10; flake.lifetime = 30; flake.velocity = 38; flake.velocityRange = 10;
    flake.emissionLongitude = M_PI_2; flake.emissionRange = 0.25; flake.scale = 0.45; flake.scaleRange = 0.35;
    flake.alphaSpeed = -0.014; self.homeSnow.emitterCells = @[flake];
    self.homeSnow.hidden = YES;
    self.homeSnow.birthRate = 0;
    [self.home.layer addSublayer:self.homeSnow];
    self.homeStack = [[UIStackView alloc] init];
    self.homeStack.axis = UILayoutConstraintAxisVertical;
    self.homeStack.spacing = 12;
    [self.home addSubview:self.homeStack];
    UITapGestureRecognizer *tap = [[UITapGestureRecognizer alloc] initWithTarget:self action:@selector(advance:)];
    tap.delegate = self;
    [self addGestureRecognizer:tap];
    self.readerHold = [[UILongPressGestureRecognizer alloc] initWithTarget:self action:@selector(performReaderHold:)];
    self.readerHold.minimumPressDuration = 0.6; self.readerHold.delegate = self;
    [self addGestureRecognizer:self.readerHold];
    [tap requireGestureRecognizerToFail:self.readerHold];
    [self refreshFonts];
    [NSNotificationCenter.defaultCenter addObserver:self selector:@selector(orientationChanged:)
        name:UIDeviceOrientationDidChangeNotification object:nil];
    [NSNotificationCenter.defaultCenter addObserver:self selector:@selector(fontsChanged:)
        name:UIContentSizeCategoryDidChangeNotification object:nil];
    [NSNotificationCenter.defaultCenter addObserver:self selector:@selector(memoryWarning:)
        name:UIApplicationDidReceiveMemoryWarningNotification object:nil];
    [NSNotificationCenter.defaultCenter addObserver:self selector:@selector(powerStateChanged:)
        name:NSProcessInfoPowerStateDidChangeNotification object:nil];
    [NSNotificationCenter.defaultCenter addObserver:self selector:@selector(powerStateChanged:)
        name:UIAccessibilityReduceMotionStatusDidChangeNotification object:nil];
    [NSNotificationCenter.defaultCenter addObserver:self selector:@selector(powerStateChanged:)
        name:UIApplicationDidBecomeActiveNotification object:nil];
    [UIDevice.currentDevice beginGeneratingDeviceOrientationNotifications];
    return self;
}
- (void)fontsChanged:(NSNotification *)notification { [self refreshFonts]; }
- (void)refreshHomeSnow {
    BOOL show = !self.home.hidden && !self.menu && WA2MotionEnabled();
    self.homeSnow.hidden = !show;
    self.homeSnow.birthRate = show ? 1 : 0;
}
- (void)refreshPowerPresentation {
    BOOL lowPower = WA2LowPowerActive();
    [self refreshHomeSnow];
    if (lowPower) {
        [self.homeStack.layer removeAllAnimations];
        for (UIView *view in self.window.subviews.copy)
            if (view.tag == 922) [view removeFromSuperview];
    }
    [self setNeedsLayout];
    [self layoutIfNeeded];
}
- (void)powerStateChanged:(NSNotification *)notification {
    dispatch_async(dispatch_get_main_queue(), ^{
        if ([notification.name isEqual:UIApplicationDidBecomeActiveNotification])
            WA2ApplyAudioMix([NSUserDefaults.standardUserDefaults boolForKey:@"WA2MixOtherAudio"]);
        [self refreshPowerPresentation];
    });
}
- (void)memoryWarning:(NSNotification *)notification {
    // Visible views retain their images. Discard only reusable decoded copies;
    // subsequent requests load them from the user's disposable theme cache.
    [WA2GlyphImages removeAllObjects]; [WA2ThemeImages removeAllObjects];
}
- (void)traitCollectionDidChange:(UITraitCollection *)previous {
    [super traitCollectionDidChange:previous];
    if (![previous.preferredContentSizeCategory isEqual:self.traitCollection.preferredContentSizeCategory]) [self refreshFonts];
}
- (void)refreshFonts {
    double size = [NSUserDefaults.standardUserDefaults doubleForKey:@"WA2ReaderSize"];
    if (size < 16 || size > 28) size = 19;
    self.dialogue.font = [[UIFontMetrics metricsForTextStyle:UIFontTextStyleBody]
        scaledFontForFont:[UIFont monospacedSystemFontOfSize:size weight:UIFontWeightRegular] compatibleWithTraitCollection:self.traitCollection];
    self.speaker.font = self.dialogue.font;
    WA2StyleText(self.dialogue); WA2ApplyReadingSpacing(self.dialogue,self.state); WA2StyleText(self.speaker);
    [self setNeedsLayout];
}
- (BOOL)gestureRecognizer:(UIGestureRecognizer *)gesture shouldReceiveTouch:(UITouch *)touch {
    if (![self.state[@"mode"] isEqual:@"story"] || self.menu || !self.choiceScroll.hidden || [self.state[@"sharedChoices"] boolValue]) return NO;
    // The shared reader receives eligible taps through pointInside, including
    // empty scene space when enabled. UIKit must not advance a second time.
    if ([self.state[@"sharedReader"] boolValue]) return NO;
    if (!self.reader.hidden && !CGRectContainsPoint(self.reader.bounds,[touch locationInView:self.reader]) &&
        (gesture == self.readerHold || ![self.state[@"tapAnywhere"] boolValue])) return NO;
    for (UIView *view = touch.view; view && view != self; view = view.superview)
        if ([view isKindOfClass:UIControl.class]) return NO;
    return YES;
}
- (void)advance:(UITapGestureRecognizer *)tap {
    // Long lines stay scrollable; a tap reads the next screen before advancing.
    CGFloat bottom = [self dialogueOverflow];
    if (!self.reader.hidden &&
        self.dialogue.contentOffset.y + 4 < bottom) {
        [self.dialogue setContentOffset:CGPointMake(0, MIN(bottom, self.dialogue.contentOffset.y + self.dialogue.bounds.size.height * 0.8)) animated:YES];
        return;
    }
    WA2Enqueue(@"advance");
}
- (CGFloat)dialogueOverflow {
    // UITextView makes a non-scrolling container height-track its viewport.
    // Restore an unbounded text layout before measuring newly appended text.
    self.dialogue.textContainer.heightTracksTextView = NO;
    self.dialogue.textContainer.size = CGSizeMake(MAX(1,self.dialogue.bounds.size.width-self.dialogue.textContainerInset.left-self.dialogue.textContainerInset.right),CGFLOAT_MAX);
    [self.dialogue.layoutManager ensureLayoutForTextContainer:self.dialogue.textContainer];
    CGRect ink = [self.dialogue.layoutManager usedRectForTextContainer:self.dialogue.textContainer];
    // Padding and fractional baseline rounding are not unread dialogue.
    CGFloat overflow = CGRectGetMaxY(ink) + self.dialogue.textContainerInset.top - self.dialogue.bounds.size.height;
    return overflow > 1 ? ceil(overflow) + 4 : 0;
}
- (void)performReaderHold:(UILongPressGestureRecognizer *)gesture {
    if (gesture.state == UIGestureRecognizerStateBegan) WA2Enqueue(@"hold_action:start");
    else if (gesture.state == UIGestureRecognizerStateEnded || gesture.state == UIGestureRecognizerStateCancelled || gesture.state == UIGestureRecognizerStateFailed) WA2Enqueue(@"hold_action:stop");
}
- (void)safeAreaInsetsDidChange { [super safeAreaInsetsDidChange]; [self setNeedsLayout]; }
- (void)layoutSubviews {
    [super layoutSubviews];
    CGFloat w = self.bounds.size.width, h = self.bounds.size.height;
    UIEdgeInsets safe = self.safeAreaInsets;
    UIEdgeInsets windowSafe = self.window.safeAreaInsets;
    BOOL portrait = h > w;
    if (!portrait) {
        safe.left = MAX(safe.left,windowSafe.left);
        safe.right = MAX(safe.right,windowSafe.right);
    }
    CGFloat available = w - safe.left - safe.right;
    BOOL story = [self.state[@"mode"] isEqual:@"story"];
    BOOL movie = [self.state[@"mode"] isEqual:@"movie"];
    CGFloat artWidth = portrait ? w : MIN(w, h * 16.0 / 9.0);
    CGFloat artHeight = artWidth * 9.0 / 16.0;
    BOOL composed = [self.state[@"recomposed"] boolValue];
    CGFloat contentLeft = portrait ? safe.left : MAX(safe.left, (w - artWidth) / 2);
    CGFloat contentRight = portrait ? w - safe.right : MIN(w - safe.right, (w + artWidth) / 2);
    CGFloat contentWidth = contentRight - contentLeft;
    CGFloat dockHeight = portrait ? 96 : 48;
    CGFloat toolbarY = h - safe.bottom - dockHeight - (portrait ? 20 : 8);
    if (portrait) toolbarY += [self.state[@"portraitDockOffset"] doubleValue];
    CGFloat dockWidth = MIN(720, contentWidth - 48);
    self.dock.frame = CGRectMake(contentLeft + (contentWidth - dockWidth) / 2, toolbarY, dockWidth, dockHeight);
    self.toolbar.frame = self.dock.bounds;
    // The authored name band remains reserved during narration. Neither the
    // panel nor the first dialogue baseline moves when the speaker disappears.
    BOOL novel = [self.state[@"novel"] boolValue] || [NSUserDefaults.standardUserDefaults boolForKey:@"WA2FullScreenText"];
    CGFloat nameHeight = novel ? 0 : self.speaker.font.pointSize * 1.35 + 6;
    CGFloat readerHeight = portrait ? MIN(h * 0.31, MAX(196, self.dialogue.font.pointSize * 1.35 * 6 + nameHeight + 32)) : MIN(h * 0.28, 124);
    NSArray *sharedDockRect=self.state[@"sharedDockRect"];
    CGFloat readerBottom=([self.state[@"sharedDock"] boolValue] && sharedDockRect.count==4) ? [sharedDockRect[1] doubleValue] : toolbarY;
    CGFloat readerY = MAX(safe.top + 48, readerBottom - readerHeight - 10);
    if (novel) {
        readerY = safe.top + ([self.state[@"fullPageCaptionClearance"] doubleValue] ?: 74);
        readerHeight = MAX(80, readerBottom - readerY - 12);
    }
    if (portrait) {
        readerY = MIN(readerBottom-64,MAX(safe.top+48,readerY+[self.state[@"portraitReaderOffset"] doubleValue]));
        readerHeight = MAX(40,MIN(readerHeight,readerBottom-readerY-6));
    }
    self.panel.hidden = novel; self.ornament.hidden = novel;
    self.reader.backgroundColor = novel ? [UIColor.blackColor colorWithAlphaComponent:self.state[@"novelOpacity"] ? [self.state[@"novelOpacity"] doubleValue] : 0.5] : UIColor.clearColor;
    // Scene composition must never grow the text box upwards into the faces.
    // Long passages scroll inside this bounded reading area.
    NSArray *bookRect = self.state[@"nativeBookRect"];
    if (bookRect.count == 4) {
        contentLeft = [bookRect[0] doubleValue] - 12;
        contentWidth = [bookRect[2] doubleValue] + 24;
        readerY = [bookRect[1] doubleValue];
        readerHeight = [bookRect[3] doubleValue];
    }
    self.reader.frame = CGRectMake(contentLeft + 12, readerY, contentWidth - 24, readerHeight);
    self.panel.frame = self.reader.bounds;
    [CATransaction begin]; [CATransaction setDisableActions:YES];
    self.panelFade.frame = self.panel.bounds; self.panelSideFade.frame = self.panel.bounds;
    [CATransaction commit];
    self.readMark.frame = CGRectMake(contentLeft + (portrait ? 18 : 4), toolbarY - 28, 24, 24);
    self.speaker.frame = CGRectMake(18, 12, self.reader.bounds.size.width - 80, nameHeight);
    // Keep the same text measure, but give the scroll indicator its own outer
    // gutter. It must not cut through the text or the page-turn ornament.
    self.dialogue.frame = CGRectMake(18, 12 + nameHeight, self.reader.bounds.size.width - 36, MAX(1, self.reader.bounds.size.height - 28 - nameHeight));
    self.dialogue.textContainerInset = UIEdgeInsetsMake(0, 0, 4, 44);
    self.dialogue.verticalScrollIndicatorInsets = UIEdgeInsetsMake(2, 0, MIN(40, MAX(0, self.dialogue.bounds.size.height - 18)), 0);
    CGFloat overflow = [self dialogueOverflow];
    // Keep TextKit's unbounded scroll layout even when all ink fits. Indicators
    // and bounce are disabled in that case; there is no extra empty scroll step.
    self.dialogue.scrollEnabled = YES;
    if (!overflow) self.dialogue.contentOffset = CGPointZero;
    else if (self.dialogue.contentOffset.y > overflow) self.dialogue.contentOffset = CGPointMake(0, overflow);
    CGFloat ornamentHeight = self.reader.bounds.size.width / 6.0;
    // Center the original oval behind the reading area, never anchor it as a
    // footer or stretch its snowflakes to match a taller phone text panel.
    self.ornament.frame = CGRectMake(0, CGRectGetMidY(self.dialogue.frame) - ornamentHeight / 2, self.reader.bounds.size.width, ornamentHeight);
    self.advanceButton.frame = CGRectMake(self.reader.bounds.size.width - 50, self.reader.bounds.size.height - 48, 44, 44);
    // Layered scenes fill portrait in the renderer. This rectangle is reserved
    // for indivisible CGs, original-layout scenes and movies: keep every pixel.
    CGFloat artY = (h - artHeight) / 2;
    if (portrait && !movie) {
        // Anchor the scene above the original reading band, independently of
        // menus, drawer visibility, captions and the full-page reader.
        CGFloat reservedReaderTop = toolbarY - MIN(h * 0.31, 237) - 10;
        artY = MAX(safe.top + 48, (safe.top + 48 + reservedReaderTop - artHeight) / 2);
    }
    self.artFrame = CGRectMake((w - artWidth) / 2, artY, artWidth, artHeight);
    self.imageButton.frame = CGRectMake(contentRight - 52, safe.top, 44, 44);
    self.imageButton.hidden = YES; // Original Hide control now lives in the bottom dock.
    [CATransaction begin]; [CATransaction setDisableActions:YES];
    self.scrim.frame = CGRectMake(contentLeft, MAX(0, readerY - 100), contentWidth, h - MAX(0, readerY - 100));
    self.scrim.hidden = [self.state[@"sharedDock"] boolValue] || [self.state[@"scriptedSequence"] boolValue] || novel || !story || [self.state[@"readerHidden"] boolValue];
    [CATransaction commit];
    CGFloat choiceWidth = MIN(600, contentWidth - 32);
    CGSize choiceSize = [self.choices systemLayoutSizeFittingSize:CGSizeMake(choiceWidth - 24, UILayoutFittingCompressedSize.height)
        withHorizontalFittingPriority:UILayoutPriorityRequired verticalFittingPriority:UILayoutPriorityFittingSizeLevel];
    CGFloat choiceHeight = MIN(choiceSize.height + 24, toolbarY - safe.top - 24);
    self.choiceScroll.frame = CGRectMake((w - choiceWidth) / 2, portrait ? MAX(safe.top + 8, toolbarY - choiceHeight - 8) : safe.top + (toolbarY - safe.top - choiceHeight) / 2, choiceWidth, choiceHeight);
    self.choices.frame = CGRectMake(12, 12, choiceWidth - 24, choiceSize.height);
    self.choiceScroll.contentSize = CGSizeMake(choiceWidth, choiceSize.height + 24);
    CGFloat captionHeight = [self.caption sizeThatFits:CGSizeMake(artWidth - 32, CGFLOAT_MAX)].height + 10;
    CGFloat captionBottom = story && (novel || composed) ? readerY - 8 : CGRectGetMaxY(self.artFrame) - 12;
    if (story && novel) captionHeight=MIN(captionHeight, MAX(1,captionBottom-safe.top-8));
    self.caption.frame = CGRectMake(CGRectGetMinX(self.artFrame) + 16, captionBottom - captionHeight, artWidth - 32, captionHeight);
    if (!CGRectEqualToRect(self.movieTapArea.frame,self.bounds)) {
        self.movieDoubleTap.enabled = NO;
        self.movieDoubleTap.enabled = !UIAccessibilityIsVoiceOverRunning();
        self.movieTapArea.frame = self.bounds;
    }
    self.home.frame = self.bounds;
    self.homeBackground.frame = self.home.bounds;
    self.homeStack.spacing = portrait ? 8 : 4;
    self.homeSnow.emitterPosition = CGPointMake(w/2,h/2); self.homeSnow.emitterSize = CGSizeMake(w,h);
    CGFloat homeWidth = portrait ? MIN(380, available - 48) : MIN(320, (available - 72) / 2);
    CGSize homeSize = [self.homeStack systemLayoutSizeFittingSize:CGSizeMake(homeWidth, UILayoutFittingCompressedSize.height)
        withHorizontalFittingPriority:UILayoutPriorityRequired verticalFittingPriority:UILayoutPriorityFittingSizeLevel];
    CGFloat brandHeight = [self.homeBrand isKindOfClass:UIImageView.class] ? homeWidth * 448.0 / 752.0 : 44;
    if (portrait) {
        CGFloat clusterHeight = brandHeight + 20 + homeSize.height;
        CGFloat top = MAX(safe.top + 12, safe.top + (h-safe.top-safe.bottom-clusterHeight) * 0.42);
        self.homeBrand.frame = CGRectMake((w-homeWidth)/2, top, homeWidth, brandHeight);
        self.homeStack.frame = CGRectMake((w-homeWidth)/2, top+brandHeight+20, homeWidth, homeSize.height);
    } else {
        self.homeBrand.frame = CGRectMake(safe.left+24, (h-brandHeight)/2, homeWidth, brandHeight);
        self.homeStack.frame = CGRectMake(w-safe.right-24-homeWidth, MAX(safe.top+8,(h-homeSize.height)/2), homeWidth, homeSize.height);
    }
    CGFloat creditWidth=MIN(220,available-32);
    self.homeCredit.frame=CGRectMake(w-safe.right-creditWidth-16,h-safe.bottom-24,creditWidth,20);
    self.homeRule.frame=CGRectMake(CGRectGetMidX(self.homeStack.frame)-144,CGRectGetMaxY(self.homeStack.frame)+8,288,40);
    if (self.menu) {
        self.reader.hidden = YES; self.dock.hidden = YES;
        self.imageButton.hidden = YES; self.choiceScroll.hidden = YES; self.caption.hidden = YES;
        self.readMark.hidden = YES;
        self.home.hidden = ![@[@"title",@"launcher"] containsObject:self.state[@"mode"] ?: @""];
        self.homeStack.hidden=YES; self.homeBrand.hidden=YES; self.homeCredit.hidden=YES; self.homeRule.hidden=YES;
        self.movieTapArea.hidden = YES;
    }
    NSDictionary *metrics = @{@"width":@(w), @"height":@(h), @"x":@(self.artFrame.origin.x), @"y":@(self.artFrame.origin.y), @"artWidth":@(artWidth), @"safeTop":@(safe.top),
        @"phone":@(self.traitCollection.userInterfaceIdiom == UIUserInterfaceIdiomPhone),
        @"safeLeft":@(safe.left), @"safeRight":@(safe.right), @"safeBottom":@(safe.bottom),
        @"portraitReflow":@([NSUserDefaults.standardUserDefaults boolForKey:@"WA2PortraitReflow"]),
        @"softBackdrop":@([NSUserDefaults.standardUserDefaults boolForKey:@"WA2SoftBackdrop"]),
        @"winterBackdrop":@([NSUserDefaults.standardUserDefaults boolForKey:@"WA2WinterBackdrop"]),
        @"fullScreenText":@([NSUserDefaults.standardUserDefaults boolForKey:@"WA2FullScreenText"]),
        @"motionEnabled":@(WA2MotionEnabled()), @"motionScale":@(WA2MotionScale()),
        @"systemLowPower":@(NSProcessInfo.processInfo.lowPowerModeEnabled),
        @"settingsMenu":@([self.menu.topViewController.title isEqualToString:@"Settings"]),
        @"buildLabel":WA2BuildLabel(),
        @"phonePreferences":WA2PhonePreferences(),
        @"readerFont":@(self.dialogue.font.pointSize), @"voiceOver":@(UIAccessibilityIsVoiceOverRunning()),
        @"musicMeter":@(self.menu != nil && WA2MotionEnabled() && UIApplication.sharedApplication.applicationState == UIApplicationStateActive)};
    NSData *data = [NSJSONSerialization dataWithJSONObject:metrics options:NSJSONWritingSortedKeys error:nil];
    @synchronized (WA2Lock) {
        if (data && ![WA2Metrics isEqualToData:data]) {
            WA2Metrics = data;
            ++WA2MetricsRevision;
        }
    }
}
- (void)skipMovie:(UITapGestureRecognizer *)tap {
    if (tap.state == UIGestureRecognizerStateRecognized && !self.movieTapArea.hidden)
        WA2Enqueue(@"skip_movie");
}
- (void)updateState:(NSDictionary *)state {
    NSDictionary *old = self.state;
    self.state = state;
    [(WA2MenuController *)self.menu.topViewController updatePlayback];
    self.readerHold.enabled = [state[@"readerHold"] boolValue] && !self.menu;
    self.panel.alpha = state[@"windowOpacity"] ? [state[@"windowOpacity"] doubleValue] * 0.5 : 0.5;
    self.ornament.alpha = state[@"windowOpacity"] ? [state[@"windowOpacity"] doubleValue] : 1;
    self.dock.alpha = state[@"dockOpacity"] ? MAX(0.15, [state[@"dockOpacity"] doubleValue]) : 1;
    if (WA2LoadTheme(state[@"theme"])) {
        self.panel.image = WA2ThemeImage(@"sys_00001");
        self.ornament.image = WA2ThemeImage(@"sys_00000");
        self.readMark.image = WA2Crop(@"sys_00011", CGRectMake(212, 64, 32, 32));
        NSArray *columns = @[@0, @40, @80, @120, @160, @200, @240, @280, @320];
        for (NSUInteger n = 0; n < columns.count; n++) {
            UIButton *button = (UIButton *)self.toolbar.arrangedSubviews[n];
            UIButtonConfiguration *c = button.configuration;
            UIImage *icon = WA2Crop(@"sys_00010", CGRectMake([columns[n] intValue], 0, 40, 40));
            if (icon) c.image = [UIImage imageWithCGImage:icon.CGImage scale:1.6 orientation:UIImageOrientationUp];
            button.configuration = c;
        }
        UIButtonConfiguration *c = self.advanceButton.configuration;
        c.image = WA2Crop(@"page_01", CGRectMake(1, 1, 28, 28));
        self.advanceButton.configuration = c;
        UIImage *hideIcon = WA2Crop(@"sys_00010", CGRectMake(320, 0, 40, 28));
        if (hideIcon) {
            UIButtonConfiguration *hide = self.imageButton.configuration;
            hide.image = [UIImage imageWithCGImage:hideIcon.CGImage scale:1.6 orientation:UIImageOrientationUp];
            self.imageButton.configuration = hide;
        }
        for (UIButton *button in self.toolbar.arrangedSubviews) WA2StyleText((UITextView *)[button viewWithTag:902]);
        [self refreshFonts];
        WA2MenuController *currentMenu=(WA2MenuController *)self.menu.topViewController;
        currentMenu.music.track=-2; [currentMenu updatePlayback];
    }
    NSString *mode = state[@"mode"];
    BOOL story = [mode isEqual:@"story"], movie = [mode isEqual:@"movie"];
    self.reader.hidden = [state[@"sharedReader"] boolValue] || [state[@"sharedChoices"] boolValue] || self.menu || !story || ![state[@"visible"] boolValue];
    BOOL nativeDock = UIAccessibilityIsVoiceOverRunning() && story && [state[@"visible"] boolValue] && !self.menu &&
        ![state[@"sharedDock"] boolValue] && ![state[@"scriptedSequence"] boolValue] && ![state[@"readerHidden"] boolValue];
    self.dock.hidden = !nativeDock;
    self.imageButton.hidden = YES;
    BOOL opening = [state[@"opening"] boolValue];
    BOOL nativeSkip = !self.menu && [state[@"skippableVideo"] boolValue] && [state[@"sharedMovieSkipRect"] count]!=4;
    if (!nativeSkip || ![old[@"movieRevision"] isEqual:state[@"movieRevision"]] ||
        ![old[@"movieState"] isEqual:state[@"movieState"]]) self.movieDoubleTap.enabled = NO;
    self.movieDoubleTap.enabled = nativeSkip && !UIAccessibilityIsVoiceOverRunning();
    self.movieTapArea.hidden = !nativeSkip;
    self.movieTapArea.accessibilityLabel = opening ? @"Skip opening" : @"Skip video";
    self.caption.text = state[@"caption"]; WA2StyleText(self.caption);
    self.caption.hidden = [state[@"sharedCaption"] boolValue] || !self.caption.text.length || !(story || movie);
    BOOL bookMode = [NSUserDefaults.standardUserDefaults boolForKey:@"WA2FullScreenText"] && ![state[@"novel"] boolValue];
    NSString *speaker = bookMode ? @"" : state[@"speaker"];
    if (![self.speaker.text isEqual:speaker]) {
        self.speaker.text = speaker; WA2StyleText(self.speaker);
        [self.speaker.layer removeAllAnimations];
        if (speaker.length && story && WA2MotionEnabled() && ![state[@"skipping"] boolValue]) {
            CABasicAnimation *slide=[CABasicAnimation animationWithKeyPath:@"transform.translation.x"];
            slide.fromValue=@(-12); slide.toValue=@0; slide.duration=0.18*WA2MotionScale();
            [self.speaker.layer addAnimation:slide forKey:@"wa2-speaker-slide"];
            CABasicAnimation *fade=[CABasicAnimation animationWithKeyPath:@"opacity"];
            fade.fromValue=@0; fade.toValue=@1; fade.duration=slide.duration;
            [self.speaker.layer addAnimation:fade forKey:@"wa2-speaker-fade"];
        }
    }
    self.readMark.hidden = !nativeDock || ![state[@"read"] boolValue];
    self.advanceButton.hidden = !story || [state[@"scriptedSequence"] boolValue] || ![state[@"visible"] boolValue] || ![state[@"waiting"] boolValue] || [state[@"choices"] count] > 0;
    self.advanceButton.alpha=state[@"markerOpacity"] ? [state[@"markerOpacity"] doubleValue] : 1;
    if ([state[@"waiting"] boolValue] && ![old[@"waiting"] boolValue] && WA2MotionEnabled()) {
        CABasicAnimation *fade=[CABasicAnimation animationWithKeyPath:@"opacity"];
        fade.fromValue=@0; fade.toValue=@(self.advanceButton.alpha); fade.duration=0.16*WA2MotionScale();
        [self.advanceButton.layer addAnimation:fade forKey:@"wa2-page-ready"];
    }
    if (state[@"opacity"]) {
        CGFloat opacity = [state[@"opacity"] doubleValue];
        [UIView animateWithDuration:0.05 delay:0 options:UIViewAnimationOptionBeginFromCurrentState | UIViewAnimationOptionCurveLinear
            animations:^{ self.reader.alpha = opacity; } completion:nil];
    }
    NSArray *marker = state[@"marker"];
    if (marker.count == 4 && (![marker isEqual:old[@"marker"]] || ![state[@"markerPage"] isEqual:old[@"markerPage"]])) {
        NSString *key = [NSString stringWithFormat:@"marker:%@:%@", state[@"markerPage"], marker];
        UIImage *icon = WA2ThemeImages[key];
        if (!icon) {
            icon = WA2Crop(state[@"markerPage"], CGRectMake([marker[0] doubleValue], [marker[1] doubleValue], [marker[2] doubleValue], [marker[3] doubleValue]));
            if (icon) WA2ThemeImages[key] = icon;
        }
        if (icon) { UIButtonConfiguration *c = self.advanceButton.configuration; c.image = icon; self.advanceButton.configuration = c; }
    }
    NSString *text = state[@"text"] ?: @"";
    if (bookMode && story) {
        NSString *name = [state[@"speaker"] length] ? [state[@"speaker"] stringByAppendingString:@":\n"] : @"";
        text = [NSString stringWithFormat:@"%@%@%@",state[@"bookPrefix"] ?: @"",name,text];
    }
    BOOL spacingChanged=[(state[@"readerSpacing"] ?: @1) integerValue] != [(old[@"readerSpacing"] ?: @1) integerValue];
    BOOL textChanged=![text isEqual:self.dialogue.text];
    if (textChanged || spacingChanged) {
        BOOL appended = [text hasPrefix:self.dialogue.text] && self.dialogue.text.length;
        CGPoint offset = self.dialogue.contentOffset;
        if (textChanged) self.dialogue.text = text;
        WA2StyleText(self.dialogue);
        WA2ApplyReadingSpacing(self.dialogue,state);
        [self.dialogue setContentOffset:appended ? offset : CGPointZero animated:NO];
        if (textChanged && !appended) WA2ShowNativeScrollHint(self.dialogue);
    }
    NSArray *alphas=state[@"glyphAlpha"];
    if (![alphas isEqual:old[@"glyphAlpha"]] || ![text isEqual:old[@"text"]]) {
        NSTextStorage *storage=self.dialogue.textStorage;
        [storage removeAttribute:@"WA2GlyphOpacity" range:NSMakeRange(0,storage.length)];
        NSUInteger liveLength=[state[@"text"] length], start=storage.length>=liveLength ? storage.length-liveLength : 0;
        if (WA2MotionEnabled() && alphas.count==liveLength) for (NSUInteger n=0;n<alphas.count && start+n<storage.length;n++)
            if ([alphas[n] doubleValue]<1) [storage addAttribute:@"WA2GlyphOpacity" value:alphas[n] range:NSMakeRange(start+n,1)];
    }
    UIButton *autoButton = (UIButton *)self.toolbar.arrangedSubviews[6];
    UIButtonConfiguration *autoConfig = autoButton.configuration;
    autoConfig.title = nil;
    UITextView *autoCaption = (UITextView *)[autoButton viewWithTag:902];
    autoCaption.text = [state[@"auto"] boolValue] ? @"Stop" : @"Auto"; WA2StyleText(autoCaption);
    UIImage *autoIcon = WA2Crop(@"sys_00010", CGRectMake(240, [state[@"auto"] boolValue] ? 40 : 0, 40, 40));
    if (autoIcon) autoConfig.image = [UIImage imageWithCGImage:autoIcon.CGImage scale:1.6 orientation:UIImageOrientationUp];
    else autoConfig.image = [UIImage systemImageNamed:[state[@"auto"] boolValue] ? @"pause.circle.fill" : @"play.circle"];
    autoConfig.baseForegroundColor = [state[@"auto"] boolValue] ? UIColor.whiteColor : WA2Accent();
    autoButton.configuration = autoConfig;
    autoButton.accessibilityLabel = [state[@"auto"] boolValue] ? @"Stop auto advance" : @"Auto advance";
    ((UIButton *)self.toolbar.arrangedSubviews[3]).enabled = [state[@"canSave"] boolValue];
    ((UIButton *)self.toolbar.arrangedSubviews[0]).enabled = [state[@"canSave"] boolValue];
    ((UIButton *)self.toolbar.arrangedSubviews[1]).enabled = [state[@"canQuickLoad"] boolValue];
    BOOL replay = [state[@"replay"] boolValue];
    const NSUInteger storageButtons[] = {0, 1, 3, 4};
    for (NSUInteger index : storageButtons) self.toolbar.arrangedSubviews[index].hidden = replay;
    UIButton *skipButton=(UIButton *)self.toolbar.arrangedSubviews[7];
    BOOL skipping=[state[@"skipping"] boolValue];
    UIButtonConfiguration *skipConfig=skipButton.configuration;
    UIImage *skipIcon=WA2Crop(@"sys_00010",CGRectMake(280,skipping ? 40 : 0,40,40));
    if (skipIcon) skipConfig.image=[UIImage imageWithCGImage:skipIcon.CGImage scale:1.6 orientation:UIImageOrientationUp];
    skipButton.configuration=skipConfig; skipButton.selected=skipping; autoButton.selected=[state[@"auto"] boolValue];
    UITextView *skipCaption=(UITextView *)[skipButton viewWithTag:902]; skipCaption.text=skipping ? @"Skip on" : @"Skip"; WA2StyleText(skipCaption);
    skipButton.accessibilityValue=skipping ? @"On" : @"Off"; autoButton.accessibilityValue=[state[@"auto"] boolValue] ? @"On" : @"Off";
    UIButtonConfiguration *nextConfig = self.advanceButton.configuration;
    nextConfig.title = nil;
    self.advanceButton.accessibilityLabel = [state[@"waiting"] boolValue] ? @"Continue" : @"Reveal text";
    self.advanceButton.configuration = nextConfig;
    NSArray *choices = state[@"choices"];
    self.choiceScroll.hidden = choices.count == 0 || [state[@"sharedChoices"] boolValue];
    if (![choices isEqual:old[@"choices"]]) {
        for (UIView *view in self.choices.arrangedSubviews) { [self.choices removeArrangedSubview:view]; [view removeFromSuperview]; }
        for (NSDictionary *row in choices) {
            UIButton *button = WA2Button(row[@"title"], nil, row[@"action"]);
            button.enabled = [row[@"enabled"] boolValue];
            button.titleLabel.numberOfLines = 0;
            [button.heightAnchor constraintGreaterThanOrEqualToConstant:52].active = YES;
            [self.choices addArrangedSubview:button];
        }
    }
    BOOL homeMode = [mode isEqual:@"launcher"] || [mode isEqual:@"title"];
    self.hidden = [mode isEqual:@"legacy"];
    self.homeBackground.image = WA2ThemeImage(@"t0000");
    self.home.hidden = !homeMode;
    [self refreshHomeSnow];
    self.homeStack.hidden = self.menu != nil; self.homeBrand.hidden = self.menu != nil;
    if (!self.homeCredit) {
        self.homeCredit=[[UIImageView alloc] init]; self.homeCredit.contentMode=UIViewContentModeScaleAspectFit;
        self.homeCredit.isAccessibilityElement=YES; self.homeCredit.accessibilityLabel=@"Copyright 2009, 2011 Leaf / AQUAPLUS";
        self.homeRule=[[UIImageView alloc] init]; self.homeRule.contentMode=UIViewContentModeScaleAspectFit;
        [self.home addSubview:self.homeCredit]; [self.home addSubview:self.homeRule];
    }
    self.homeCredit.image=WA2ThemeImage(@"t0020"); self.homeRule.image=WA2Crop(@"t0201",CGRectMake(0,0,288,40));
    self.homeCredit.hidden=self.menu!=nil; self.homeRule.hidden=self.menu!=nil;
    BOOL specialsUnlocked = [state[@"specialsUnlocked"] boolValue];
    if (homeMode && (![mode isEqual:old[@"mode"]] || ![state[@"status"] isEqual:old[@"status"]] ||
        ![state[@"installBusy"] isEqual:old[@"installBusy"]] || ![state[@"canCancelInstall"] isEqual:old[@"canCancelInstall"]] ||
        ([mode isEqual:@"title"] && specialsUnlocked != [old[@"specialsUnlocked"] boolValue]) ||
        !self.homeStack.arrangedSubviews.count)) {
        for (UIView *view in self.homeStack.arrangedSubviews) { [self.homeStack removeArrangedSubview:view]; [view removeFromSuperview]; }
        [self.homeBrand removeFromSuperview];
        UIImage *logo = WA2ThemeImage(@"t0011");
        if (logo) {
            UIImageView *title = [[UIImageView alloc] initWithImage:logo]; title.contentMode = UIViewContentModeScaleAspectFit;
            title.isAccessibilityElement = YES; title.accessibilityLabel = @"WHITE ALBUM2";
            self.homeBrand = title;
        } else self.homeBrand = WA2Caption(@"WHITE ALBUM2", 30, NSTextAlignmentCenter);
        [self.home addSubview:self.homeBrand]; self.homeBrand.hidden=self.menu!=nil;
        if ([mode isEqual:@"launcher"]) {
            BOOL installBusy=[state[@"installBusy"] boolValue];
            UIButton *play=WA2Button(@"Play", @"play.fill", @"launch");
            play.enabled=!installBusy;
            [self.homeStack addArrangedSubview:play];
            if([state[@"canCancelInstall"] boolValue])
                [self.homeStack addArrangedSubview:WA2Button(@"Cancel transfer", nil, @"game_install_cancel")];
            else if(!installBusy)
                [self.homeStack addArrangedSubview:WA2Button(@"Install game files", nil, @"game_install_menu")];
            [self.homeStack addArrangedSubview:WA2Button(@"Translations", nil, @"translations")];
            [self.homeStack addArrangedSubview:WA2Button(@"Game language", nil, @"languages")];
            [self.homeStack addArrangedSubview:WA2Button(@"About & licenses", @"info.circle", @"licenses")];
            for (UIButton *button in self.homeStack.arrangedSubviews)
                [button.heightAnchor constraintEqualToConstant:52].active=YES;
            UILabel *build = [[UILabel alloc] init];
            build.text = WA2BuildLabel();
            build.textColor = WA2Accent();
            build.font = [UIFont preferredFontForTextStyle:UIFontTextStyleCaption1];
            build.adjustsFontForContentSizeCategory = YES;
            build.textAlignment = NSTextAlignmentCenter;
            build.numberOfLines = 0;
            if (build.text.length) [self.homeStack addArrangedSubview:build];
            NSString *status = state[@"status"];
            if (status.length && ![status hasPrefix:@"Add your game files"]) {
                UITextView *label = WA2Caption(status, 16, NSTextAlignmentLeft);
                [self.homeStack addArrangedSubview:label];
            }
        } else {
            NSArray *labels = @[@"New game", @"Continue", @"Options", @"Specials"];
            NSArray *commands = @[@"chapters", @"continue", @"settings", @"specials"];
            for (NSInteger n = 0; n < labels.count; n++) {
                if (n == 3 && !specialsUnlocked) {
                    UIView *space = [[UIView alloc] init];
                    space.userInteractionEnabled = NO;
                    [space.heightAnchor constraintEqualToConstant:44].active = YES;
                    [self.homeStack addArrangedSubview:space];
                    continue;
                }
                UIButton *button = WA2Button(labels[n], nil, commands[n]);
                UIButtonConfiguration *style = button.configuration;
                style.title = nil;
                style.background.image = WA2Crop(@"t0101", CGRectMake(0,0,320,40));
                style.contentInsets = NSDirectionalEdgeInsetsZero; button.configuration = style;
                UIImage *title = n < 4 ? WA2TitleLabel(n, NO) : nil;
                if (title) {
                    [button viewWithTag:901].hidden = YES;
                    style.image = [UIImage imageWithCGImage:title.CGImage scale:1.25 orientation:UIImageOrientationUp]; button.configuration = style;
                    button.configurationUpdateHandler = ^(UIButton *control) {
                        UIButtonConfiguration *updated = control.configuration;
                        UIImage *label = WA2TitleLabel(n, control.highlighted);
                        updated.image = [UIImage imageWithCGImage:label.CGImage scale:1.25 orientation:UIImageOrientationUp]; control.configuration = updated;
                    };
                }
                [button.heightAnchor constraintEqualToConstant:44].active = YES;
                [self.homeStack addArrangedSubview:button];
            }
        }
        if ([mode isEqual:@"title"] && ![old[@"mode"] isEqual:@"title"] && WA2MotionEnabled()) {
            CABasicAnimation *descent = [CABasicAnimation animationWithKeyPath:@"transform.translation.y"];
            descent.fromValue = @(-24); descent.toValue = @0; descent.duration = 0.65;
            descent.timingFunction = [CAMediaTimingFunction functionWithName:kCAMediaTimingFunctionEaseOut];
            [self.homeStack.layer addAnimation:descent forKey:@"wa2-title-descent"];
            CABasicAnimation *appear = [CABasicAnimation animationWithKeyPath:@"opacity"];
            appear.fromValue = @0; appear.toValue = @1; appear.duration = 0.65;
            [self.homeStack.layer addAnimation:appear forKey:@"wa2-title-appear"];
        }
    }
    [self setNeedsLayout];
}
- (BOOL)applyPhonePreference:(NSString *)action index:(NSInteger)index {
    NSDictionary *counts=@{@"native_orientation":@3,@"native_text_size":@3,@"native_text_layout":@2,
        @"native_scene_layout":@2,@"native_animations":@3,@"native_tap_feedback":@3,@"native_backdrop":@3,@"native_low_power":@3,@"native_mix_audio":@2};
    if(!counts[action] || index<0 || index>=[counts[action] integerValue])return NO;
    if(WA2LowPowerActive() && ([action isEqual:@"native_animations"] || [action isEqual:@"native_tap_feedback"]))return NO;
    NSUserDefaults *prefs=NSUserDefaults.standardUserDefaults;
    if([action isEqual:@"native_orientation"]){
        NSString *orientation=@[@"auto",@"portrait",@"landscape"][index];
        [prefs setObject:orientation forKey:@"WA2Orientation"];WA2Enqueue([@"orientation:" stringByAppendingString:orientation]);[self requestOrientation];
    } else if([action isEqual:@"native_text_size"]){[prefs setDouble:[@[@17,@19,@23][index] doubleValue] forKey:@"WA2ReaderSize"];[self refreshFonts];}
    else if([action isEqual:@"native_text_layout"])[prefs setBool:index==1 forKey:@"WA2FullScreenText"];
    else if([action isEqual:@"native_scene_layout"])[prefs setBool:index==1 forKey:@"WA2PortraitReflow"];
    else if([action isEqual:@"native_low_power"]){[prefs setInteger:index forKey:@"WA2LowPower"];[self refreshPowerPresentation];}
    else if([action isEqual:@"native_mix_audio"]){
        if(!WA2ApplyAudioMix(index==1)) { WA2Enqueue(@"phone_audio_unavailable"); return NO; }
        [prefs setBool:index==1 forKey:@"WA2MixOtherAudio"];
    }
    else if([action isEqual:@"native_animations"]){
        [prefs setBool:index!=0 forKey:@"WA2MenuAnimations"];[prefs setInteger:index forKey:@"WA2AnimationStrength"];
        if(!index)[self.homeStack.layer removeAllAnimations];
        [self refreshHomeSnow];
    } else if([action isEqual:@"native_tap_feedback"])[prefs setInteger:index forKey:@"WA2TapFeedback"];
    else if([action isEqual:@"native_backdrop"]){[prefs setBool:index==1 forKey:@"WA2SoftBackdrop"];[prefs setBool:index==2 forKey:@"WA2WinterBackdrop"];}
    [self setNeedsLayout];return YES;
}
- (void)showMenu:(NSDictionary *)model {
    NSString *pdf=model[@"editionPdf"];
    if([pdf isKindOfClass:NSString.class]){
        if(self.controller.presentedViewController)return;
        PDFDocument *document=[[PDFDocument alloc] initWithURL:[NSURL fileURLWithPath:pdf]];
        if(!document.pageCount || document.isLocked){
            WA2Enqueue(@"edition_pdf_unavailable");
            return;
        }
        WA2NovelDocument *viewer=[WA2NovelDocument new];
        viewer.title=model[@"title"];
        viewer.backArt=[UIImage imageWithData:[[NSData alloc] initWithBase64EncodedString:model[@"backArt"] options:0] scale:2];
        viewer.pressedBackArt=[UIImage imageWithData:[[NSData alloc] initWithBase64EncodedString:model[@"pressedBackArt"] options:0] scale:2];
        viewer.document=document;
        viewer.positionKey=[NSString stringWithFormat:@"WA2.Special.PDF.%@.%lu",pdf.lastPathComponent,(unsigned long)document.pageCount];
        viewer.modalPresentationStyle=UIModalPresentationFullScreen;
        [self.controller presentViewController:viewer animated:YES completion:nil];
        return;
    }
    NSDictionary *selection=model[@"platformSelection"];
    if([selection isKindOfClass:NSDictionary.class]){
        NSString *action=selection[@"action"];NSNumber *index=selection[@"index"];
        if([action isKindOfClass:NSString.class] && [index isKindOfClass:NSNumber.class] && [self applyPhonePreference:action index:index.integerValue])
            WA2Enqueue([NSString stringWithFormat:@"phone_applied:%@:%ld",action,(long)index.integerValue]);
        return;
    }
    NSString *platformAction=model[@"platformAction"];
    if(platformAction){
        if([platformAction isEqual:@"native_factory_reset"]){
            NSUserDefaults *prefs=NSUserDefaults.standardUserDefaults;
            for(NSString *key in prefs.dictionaryRepresentation)
                if([key hasPrefix:@"WA2"])[prefs removeObjectForKey:key];
            WA2ApplyAudioMix(NO);
            [self refreshFonts];[self requestOrientation];[self refreshPowerPresentation];
            WA2Enqueue(@"orientation:auto");
            WA2Enqueue(@"phone_factory_reset_done");
        } else if([platformAction isEqual:@"native_restore_mobile_defaults"]){
            NSUserDefaults *prefs=NSUserDefaults.standardUserDefaults;
            if(!WA2ApplyAudioMix(NO)) { WA2Enqueue(@"phone_audio_reset_failed"); return; }
            for(NSString *key in @[@"WA2Orientation",@"WA2ReaderSize",@"WA2FullScreenText",@"WA2PortraitReflow",
                @"WA2MenuAnimations",@"WA2AnimationStrength",@"WA2TapFeedback",@"WA2SoftBackdrop",@"WA2WinterBackdrop",@"WA2LowPower",@"WA2MixOtherAudio"])
                [prefs removeObjectForKey:key];
            [self refreshFonts];[self requestOrientation];[self refreshPowerPresentation];
            WA2Enqueue(@"orientation:auto");
            WA2Enqueue(@"phone_mobile_defaults_restored");
        } else if([platformAction isEqual:@"native_import_game_archive"]){
            if(!self.platformServices){self.platformServices=[[WA2MenuController alloc] initWithStyle:UITableViewStylePlain];self.platformServices.platformServiceOnly=YES;}
            [self.platformServices openGameArchive];
        } else if([platformAction isEqual:@"native_import_translation"]){
            if(!self.platformServices){self.platformServices=[[WA2MenuController alloc] initWithStyle:UITableViewStylePlain];self.platformServices.platformServiceOnly=YES;}
            [self.platformServices openTranslationPicker];
        } else if([platformAction isEqual:@"native_import_save"] || [platformAction isEqual:@"native_export_save"]){
            if(!self.platformServices){self.platformServices=[[WA2MenuController alloc] initWithStyle:UITableViewStylePlain];self.platformServices.platformServiceOnly=YES;}
            [self.platformServices openSavePicker:model importing:[platformAction isEqual:@"native_import_save"]];
        } else if([platformAction isEqual:@"native_mao_release"])
            [UIApplication.sharedApplication openURL:[NSURL URLWithString:@"https://github.com/MAO-TLs/white-album-2/releases/tag/v2.1.0"] options:@{} completionHandler:nil];
        return;
    }

    if ([model[@"notice"] boolValue]) {
        [self.notice removeFromSuperview];
        WA2NoticeView *notice = [[WA2NoticeView alloc] initWithModel:model];
        UIView *host = self.menu ? self.menu.view : self.controller.view;
        self.notice = notice; notice.frame = host.bounds;
        [host addSubview:notice]; [notice setNeedsLayout];
        UIAccessibilityPostNotification(UIAccessibilityScreenChangedNotification, notice.heading);
        return;
    }
    if ([model[@"dismiss"] boolValue]) {
        [self.menu dismissViewControllerAnimated:NO completion:nil]; self.menu = nil;
        if ([model[@"deferState"] boolValue]) {
            self.home.hidden=YES; self.reader.hidden=YES; self.dock.hidden=YES;
            self.readMark.hidden=YES; self.choiceScroll.hidden=YES; self.imageButton.hidden=YES;
        } else [self updateState:self.state];
        return;
    }
    if (self.menu) {
        WA2MenuController *table = (WA2MenuController *)self.menu.topViewController;
        BOOL refreshSettings = [table.title isEqual:@"Settings"] && [model[@"title"] isEqual:@"Settings"];
        CGPoint offset = table.tableView.contentOffset;
        [table replaceModel:model];
        // A setting update is not a tab change. Keep the character being edited
        // visible; explicit tab navigation still opens at the top.
        if (refreshSettings) {
            CGFloat top = -table.tableView.adjustedContentInset.top;
            CGFloat bottom = MAX(top, table.tableView.contentSize.height - table.tableView.bounds.size.height + table.tableView.adjustedContentInset.bottom);
            [table.tableView setContentOffset:CGPointMake(0, MAX(top, MIN(bottom, offset.y))) animated:NO];
        }
        return;
    }
    WA2MenuController *table = [[WA2MenuController alloc] initWithStyle:UITableViewStylePlain];
    [table loadViewIfNeeded];
    [table replaceModel:model];
    self.menu = [[WA2NavigationController alloc] initWithRootViewController:table];
    self.menu.navigationBarHidden=YES;
    self.menu.overrideUserInterfaceStyle = UIUserInterfaceStyleDark;
    self.menu.modalPresentationStyle = UIModalPresentationOverFullScreen;
    self.menu.presentationController.delegate = table;
    // Hide title controls before UIKit takes its presentation snapshot. Waiting
    // for the next layout pass exposed one frame of the old title under a menu.
    self.homeStack.hidden=YES; self.homeBrand.hidden=YES; self.homeCredit.hidden=YES; self.homeRule.hidden=YES;
    [self.homeStack.layer removeAllAnimations]; [self refreshHomeSnow];
    [self setNeedsLayout]; [self layoutIfNeeded];
    [self.controller presentViewController:self.menu animated:NO completion:nil];
    [self setNeedsLayout];
}
- (void)orientationChanged:(NSNotification *)notification { [self requestOrientation]; }
- (void)requestOrientation {
    UIWindowScene *scene = self.window.windowScene;
    if (!scene) return;
    NSString *preference = [NSUserDefaults.standardUserDefaults stringForKey:@"WA2Orientation"] ?: @"auto";
    UIInterfaceOrientationMask mask = UIInterfaceOrientationMaskAllButUpsideDown;
    if ([preference isEqual:@"portrait"]) mask = UIInterfaceOrientationMaskPortrait;
    else if ([preference isEqual:@"landscape"]) mask = UIInterfaceOrientationMaskLandscape;
    else {
        switch (UIDevice.currentDevice.orientation) {
            case UIDeviceOrientationPortrait: mask = UIInterfaceOrientationMaskPortrait; break;
            case UIDeviceOrientationLandscapeLeft: mask = UIInterfaceOrientationMaskLandscapeRight; break;
            case UIDeviceOrientationLandscapeRight: mask = UIInterfaceOrientationMaskLandscapeLeft; break;
            default: break;
        }
    }
    if (@available(iOS 16.0, *)) {
        [self.controller setNeedsUpdateOfSupportedInterfaceOrientations];
        [self.menu setNeedsUpdateOfSupportedInterfaceOrientations];
        [scene requestGeometryUpdateWithPreferences:[[UIWindowSceneGeometryPreferencesIOS alloc] initWithInterfaceOrientations:mask]
            errorHandler:^(NSError *error) { NSLog(@"WA2 orientation: %@", error.localizedDescription); }];
    } else [UIViewController attemptRotationToDeviceOrientation];
    [self setNeedsLayout];
}
@end

@implementation WA2MenuController
- (instancetype)initWithStyle:(UITableViewStyle)style { return [super initWithNibName:nil bundle:nil]; }
- (BOOL)prefersStatusBarHidden { return YES; }
- (BOOL)prefersHomeIndicatorAutoHidden { return YES; }
- (void)viewDidAppear:(BOOL)animated {
    [super viewDidAppear:animated];
    // A geometry request made during presentation can be ignored. Reapply the
    // current preference once this controller actually owns the screen.
    dispatch_async(dispatch_get_main_queue(), ^{ [WA2Phone requestOrientation]; [self scrollToLatestHistory]; });
}
- (void)scrollToLatestHistory {
    if (![self.title isEqual:@"Backlog"] || !self.tableView.window || ![self visibleRows].count) return;
    [self.tableView layoutIfNeeded];
    [self.tableView scrollToRowAtIndexPath:[NSIndexPath indexPathForRow:[self visibleRows].count-1 inSection:0]
        atScrollPosition:UITableViewScrollPositionBottom animated:NO];
    [self.backlogScroll updatePosition];
}
- (void)viewDidLoad {
    [super viewDidLoad];
    self.view.backgroundColor=[UIColor.blackColor colorWithAlphaComponent:0.564706];
    self.tableView=[[UITableView alloc] initWithFrame:CGRectZero style:UITableViewStylePlain];
    self.tableView.delegate=self; self.tableView.dataSource=self;
    self.tableView.contentInsetAdjustmentBehavior=UIScrollViewContentInsetAdjustmentNever;
    self.tableView.clipsToBounds=YES; [self.view addSubview:self.tableView];
    self.backlogBacking=[[UIImageView alloc] initWithImage:WA2ThemeImage(@"sys_00033")];
    [self.view insertSubview:self.backlogBacking belowSubview:self.tableView];
    self.backlogScroll=[[WA2BacklogScroll alloc] init]; self.backlogScroll.scrollView=self.tableView;
    [self.view addSubview:self.backlogScroll];
    UIButton *back = WA2Button(@"Exit", nil, nil);
    back.frame = CGRectMake(0, 0, 68, 44);
    UIButtonConfiguration *style = back.configuration; style.title = nil; style.background.image = nil; back.configuration = style;
    UITextView *caption = (UITextView *)[back viewWithTag:901]; caption.font = [UIFont monospacedSystemFontOfSize:16 weight:UIFontWeightRegular]; WA2StyleText(caption);
    back.accessibilityLabel = @"Return";
    [back addTarget:self action:@selector(done) forControlEvents:UIControlEventPrimaryActionTriggered];
    self.exitButton=back;
    [self.view addSubview:back];
    self.tableView.rowHeight = UITableViewAutomaticDimension;
    self.tableView.estimatedRowHeight = 84;
    self.tableView.backgroundColor = UIColor.clearColor;
    self.tableView.separatorStyle = UITableViewCellSeparatorStyleNone;
    self.tableView.contentInset = UIEdgeInsetsMake(8, 0, 20, 0);
    self.music=[[WA2MusicView alloc] init];
    self.ribbon=[[WA2MenuRibbon alloc] init]; self.footer=[[WA2MenuRibbon alloc] init]; self.footer.footer=YES;
    [self.footer useAsset:@"sys_09000"];
    [self.view addSubview:self.ribbon]; [self.view addSubview:self.footer]; [self.view addSubview:self.music];
    self.defaults=WA2Button(@"Defaults",nil,nil);
    [self.view addSubview:self.defaults]; [self.view bringSubviewToFront:back];
    for (UIButton *button in @[back,self.defaults]) {
        BOOL isExit=button==back;
        UIButtonConfiguration *c=button.configuration; c.background=UIBackgroundConfiguration.clearConfiguration;
        c.contentInsets=NSDirectionalEdgeInsetsZero;
        UIImage *art=button==back ? WA2Crop(@"sys_09100",CGRectMake(0,0,56,24)) : WA2Crop(@"sys_03030",CGRectMake(0,0,208,24));
        [button viewWithTag:901].hidden=art!=nil;
        c.image=art ? [UIImage imageWithCGImage:art.CGImage scale:button==back ? 1 : 1.6 orientation:UIImageOrientationUp] : nil;
        button.configuration=c;
        button.accessibilityLabel=button==back ? @"Exit menu" : @"Restore defaults";
        button.configurationUpdateHandler=^(UIButton *control) {
            NSString *source=isExit ? @"sys_09100" : @"sys_03030";
            UIImage *image=WA2Crop(source,CGRectMake(0,control.highlighted ? 48 : 0,isExit ? 56 : 208,24));
            [control viewWithTag:901].hidden=image!=nil;
            UIButtonConfiguration *config=control.configuration;
            CGFloat imageScale=isExit ? 1 : control.bounds.size.width<120 ? 2 : 1.6;
            config.image=image ? [UIImage imageWithCGImage:image.CGImage scale:imageScale orientation:UIImageOrientationUp] : nil;
            control.configuration=config;
        };
    }
    __weak WA2MenuController *weakSelf=self;
    [self.defaults addAction:[UIAction actionWithHandler:^(__kindof UIAction *action) {
        [weakSelf options:@"Restore the default settings?" choices:@[@"Cancel",@"Restore defaults"] handler:^(NSInteger index) { if (index==1) WA2Enqueue(@"restore_settings:1"); }];
    }] forControlEvents:UIControlEventPrimaryActionTriggered];
}
- (void)updatePlayback {
    BOOL wasHidden=self.music.hidden;
    [self.music updateMusic:WA2Phone.state[@"music"]];
    if (self.artwork) {
        NSString *caption=WA2Phone.state[@"caption"] ?: @"";
        if (![caption isEqual:self.artwork.caption.text]) { self.artwork.caption.text=caption; WA2StyleText(self.artwork.caption); [self.artwork setNeedsLayout]; }
    }
    if (wasHidden!=self.music.hidden) [self.view setNeedsLayout];
}
- (NSInteger)gridColumns { return self.tableView.bounds.size.width > 700 ? 3 : 2; }
- (NSArray *)visibleRows {
    NSArray *rows = self.model[@"rows"] ?: @[];
    if (![self.title isEqual:@"Settings"]) return rows;
    return [rows filteredArrayUsingPredicate:[NSPredicate predicateWithBlock:^BOOL(NSDictionary *row, NSDictionary *bindings) {
        if (row[@"page"]) return [row[@"page"] integerValue] == self.settingsPage;
        NSString *action = row[@"action"];
        BOOL audio = [action hasPrefix:@"volume:"];
        BOOL phone = [@[@"native_orientation", @"native_scene_layout", @"native_backdrop", @"native_low_power", @"licenses"] containsObject:action];
        return self.settingsPage == 1 ? audio : self.settingsPage == 3 ? phone : self.settingsPage == 0 && !audio && !phone;
    }]];
}
- (void)replaceModel:(NSDictionary *)model {
    self.model = model; self.title = model[@"title"];
    // Invalidate UIKit's old row count before changing viewport/header geometry.
    // A tall Voices page can otherwise request row 7 from the next one-row page
    // during the synchronous layout pass, before the later reload is reached.
    [self.tableView reloadData];
    UITextView *heading = WA2Caption(self.title, 22, NSTextAlignmentCenter);
    heading.textContainer.maximumNumberOfLines = 1;
    heading.textContainer.lineBreakMode = NSLineBreakByTruncatingTail;
    heading.frame = CGRectMake(0, 0, 200, 30);
    self.tableView.tableHeaderView = nil; self.document = nil; self.artwork=nil;
    [self.settingsHeader removeFromSuperview]; self.settingsHeader=nil;
    [[self.ribbon viewWithTag:928] removeFromSuperview];
    NSString *header=[self.title isEqual:@"Settings"] ? @"sys_03000" : [self.title isEqual:@"Load game"] ? @"sys_02000" : [self.title isEqual:@"Save game"] ? @"sys_01000" : [self.title isEqual:@"Backlog"] ? @"sys_00032" : [self.title isEqual:@"CG gallery"] ? @"sys_05000" : nil;
    [self.ribbon useAsset:header ?: @"sys_03000"];
    // Phone-only pages have no original calligraphic heading. Their imported
    // font caption replaces only the left label, not the original ribbon.
    self.ribbon.label.hidden=header==nil || self.ribbon.label.image==nil;
    heading.hidden=!self.ribbon.label.hidden; [self.ribbon addSubview:heading]; heading.tag=928;
    if ([model[@"layout"] isEqual:@"artwork"]) {
        self.artwork=[[WA2ArtworkView alloc] initWithModel:model];
        self.artwork.frame=CGRectMake(0,0,self.view.bounds.size.width,400); self.tableView.tableHeaderView=self.artwork;
    } else if ([model[@"body"] length] || [model[@"message"] length]) {
        NSString *text=model[@"body"] ?: model[@"message"];
        if ([model[@"setupPage"] boolValue]) {
            self.document=[[UITextView alloc] initWithFrame:CGRectZero];
            self.document.text=text;
            self.document.font=[UIFont preferredFontForTextStyle:UIFontTextStyleBody];
            self.document.adjustsFontForContentSizeCategory=YES;
            self.document.textColor=UIColor.labelColor;
            self.document.backgroundColor=UIColor.clearColor;
            self.document.editable=NO;
            self.document.scrollEnabled=NO;
            self.document.textContainer.lineBreakMode=NSLineBreakByWordWrapping;
        } else self.document=WA2Caption(text,[model[@"body"] length] ? 17 : 15,NSTextAlignmentLeft);
        self.document.textContainerInset = UIEdgeInsetsMake(16, 24, 16, 24);
        self.tableView.tableHeaderView = self.document;
    } else if ([self.title isEqual:@"Settings"]) {
        __weak WA2MenuController *weakSelf=self;
        UIStackView *tabs = [[UIStackView alloc] init]; tabs.distribution = UIStackViewDistributionFillEqually; tabs.spacing = 6;
        tabs.frame = CGRectMake(0, 0, self.view.bounds.size.width, 52);
        NSArray *labels = @[@"Option 1", @"Option 2", @"Option 3", @"Option 4"];
        for (NSInteger n = 0; n < 4; n++) {
            UIButton *tab = WA2Button(labels[n],nil,nil); tab.selected = self.settingsPage == n;
            UITextView *caption = (UITextView *)[tab viewWithTag:901]; WA2StyleText(caption);
            WA2TintCaption(caption,tab.selected);
            tab.accessibilityLabel = labels[n]; tab.accessibilityTraits |= self.settingsPage == n ? UIAccessibilityTraitSelected : 0;
            [tab addAction:[UIAction actionWithHandler:^(__kindof UIAction *action) {
                weakSelf.settingsPage = n; WA2Enqueue(@"ui_click"); [weakSelf replaceModel:weakSelf.model];
            }] forControlEvents:UIControlEventPrimaryActionTriggered];
            [tabs addArrangedSubview:tab];
        }
        WA2SettingsHeader *header=[[WA2SettingsHeader alloc] initWithTabs:tabs];
        header.frame=CGRectMake(0,0,self.view.bounds.size.width,self.view.bounds.size.width>700 ? 76 : 136);
        self.settingsHeader=header; [self.view addSubview:header];
    }
    [self.view setNeedsLayout]; [self.view layoutIfNeeded];
    // Settle self-sizing rows before resetting the tab. Resetting to zero
    // beforehand lets UITableView preserve an estimated row anchor instead.
    [self.tableView layoutIfNeeded];
    CGFloat openingOffset=-self.tableView.adjustedContentInset.top;
    if ([self.title isEqual:@"Backlog"]) openingOffset=MAX(openingOffset,self.tableView.contentSize.height-self.tableView.bounds.size.height+self.tableView.adjustedContentInset.bottom);
    [self.tableView setContentOffset:CGPointMake(0,openingOffset) animated:NO];
    [self scrollToLatestHistory];
    [self.backlogScroll showIdleIndicator];
    WA2ShowNativeScrollHint(self.tableView);
    [self updatePlayback];
}
- (void)viewDidLayoutSubviews {
    [super viewDidLayoutSubviews];
    UIView *host=self.view; UIEdgeInsets safe=host.safeAreaInsets;
    BOOL backlog=[self.title isEqual:@"Backlog"];
    CGFloat previousBottom=MAX(-self.tableView.adjustedContentInset.top,self.tableView.contentSize.height-self.tableView.bounds.size.height+self.tableView.adjustedContentInset.bottom);
    BOOL followLatest=backlog && self.lastLayoutSize.width>0 && fabs(self.tableView.contentOffset.y-previousBottom)<4;
    NSIndexPath *historyAnchor=backlog ? self.tableView.indexPathsForVisibleRows.firstObject : nil;
    CGFloat anchorOffset=historyAnchor ? self.tableView.contentOffset.y-[self.tableView rectForRowAtIndexPath:historyAnchor].origin.y : 0;
    CGFloat w=host.bounds.size.width,h=host.bounds.size.height;
    CGFloat headerScale=MIN(0.75,(w-safe.left-safe.right)/800.0);
    CGFloat headerHeight=36*headerScale,top=safe.top+headerHeight;
    CGFloat footerHeight=self.artwork ? 0 : 44+safe.bottom;
    CGFloat tabsHeight=self.settingsHeader ? (w>700 ? 76 : 136) : 0;
    self.ribbon.contentSafeArea=safe; self.ribbon.artScale=headerScale;
    // Safe-area space belongs to the underlying scene. Never stretch the short
    // original header through the entire notch inset or offset its two labels.
    self.ribbon.frame=CGRectMake(0,safe.top,w,headerHeight);
    [self.ribbon setNeedsLayout];
    [self.ribbon viewWithTag:928].frame=CGRectMake(safe.left+12,0,MIN(220,w*0.46),headerHeight);
    self.settingsHeader.frame=CGRectMake(safe.left,top,w-safe.left-safe.right,tabsHeight);
    CGRect readingFrame=CGRectMake(safe.left,top+tabsHeight,w-safe.left-safe.right,MAX(1,h-footerHeight-top-tabsHeight));
    self.backlogBacking.hidden=!backlog; self.backlogScroll.hidden=!backlog;
    if (backlog) {
        CGFloat available=w-safe.left-safe.right;
        CGFloat column=available>700 ? available*879/1280 : available;
        CGFloat left=safe.left+(available-column)/2;
        self.backlogBacking.frame=CGRectMake(left,top,column,MAX(1,h-footerHeight-top));
        readingFrame=CGRectMake(left,top,column-44,MAX(1,h-footerHeight-top));
        self.backlogScroll.frame=CGRectMake(left+column-44,top,44,MAX(1,h-footerHeight-top));
    }
    if (!CGRectEqualToRect(self.tableView.frame,readingFrame)) self.tableView.frame=readingFrame;
    WA2UseNativeScrollInk(self.tableView, !backlog);
    self.footer.hidden=self.artwork!=nil; self.footer.artScale=0.75;
    self.footer.frame=CGRectMake(0,h-footerHeight,w,footerHeight); [self.footer setNeedsLayout];
    self.defaults.hidden=![self.title isEqual:@"Settings"];
    CGFloat defaultsWidth=w>700 ? 136 : 108;
    BOOL defaultsSizeChanged=self.defaults.bounds.size.width!=defaultsWidth;
    self.defaults.frame=CGRectMake(w-safe.right-80-defaultsWidth,h-safe.bottom-44,defaultsWidth,44);
    if (defaultsSizeChanged) [self.defaults setNeedsUpdateConfiguration];
    UIView *back=self.exitButton;
    back.frame=CGRectMake(w-safe.right-76,self.artwork ? safe.top : h-safe.bottom-44,68,44);
    [host bringSubviewToFront:back];
    self.music.frame=CGRectMake(safe.left+12,h-safe.bottom-44,MIN(220,(w-safe.left-safe.right)*0.30),44);
    self.tableView.contentInset=UIEdgeInsetsMake(6,0,8,0);
    self.tableView.verticalScrollIndicatorInsets=UIEdgeInsetsMake(2,0,2,0);
    if (!CGSizeEqualToSize(self.lastLayoutSize, self.tableView.bounds.size)) {
        self.lastLayoutSize = self.tableView.bounds.size;
        [self.tableView reloadData];
        if (backlog) {
            [self.tableView layoutIfNeeded];
            CGFloat first=-self.tableView.adjustedContentInset.top;
            CGFloat last=MAX(first,self.tableView.contentSize.height-self.tableView.bounds.size.height+self.tableView.adjustedContentInset.bottom);
            if (followLatest) [self scrollToLatestHistory];
            else if (historyAnchor && historyAnchor.row<[self visibleRows].count)
                [self.tableView setContentOffset:CGPointMake(0,MAX(first,MIN(last,[self.tableView rectForRowAtIndexPath:historyAnchor].origin.y+anchorOffset))) animated:NO];
        }
    }
    if (self.document) {
        CGFloat width = self.tableView.bounds.size.width;
        CGFloat height = [self.document sizeThatFits:CGSizeMake(width, CGFLOAT_MAX)].height;
        if (fabs(self.document.frame.size.width-width)>0.5 || fabs(self.document.frame.size.height-height)>0.5) {
            self.document.frame = CGRectMake(0,0,width,height); self.tableView.tableHeaderView = self.document;
        }
    }
    if (self.artwork) {
        CGFloat height=MAX(120,self.tableView.bounds.size.height-self.tableView.adjustedContentInset.top-self.tableView.adjustedContentInset.bottom);
        CGRect frame=CGRectMake(0,0,self.tableView.bounds.size.width,height);
        if (!CGRectEqualToRect(self.artwork.frame,frame)) { self.artwork.frame=frame; self.tableView.tableHeaderView=self.artwork; }
    }
}
- (void)scrollViewDidScroll:(UIScrollView *)scrollView {
    [self.backlogScroll updatePosition];
    WA2LayoutNativeScrollInk(scrollView);
}
- (void)done {
    if (self.parentModel) { NSDictionary *parent = self.parentModel; self.parentModel = nil; self.optionHandler = nil; [self replaceModel:parent]; WA2Enqueue(@"ui_click"); }
    else WA2Enqueue(self.model[@"back"] ?: @"dismiss");
}
- (void)presentationControllerDidDismiss:(UIPresentationController *)controller { WA2Phone.menu = nil; [WA2Phone updateState:WA2Phone.state]; WA2Enqueue(@"resume"); }
- (NSInteger)tableView:(UITableView *)table numberOfRowsInSection:(NSInteger)section {
    if (self.artwork) return 0;
    NSInteger count=[self visibleRows].count;
    return [self.model[@"layout"] isEqual:@"grid"] ? (count+[self gridColumns]-1)/[self gridColumns] : count;
}
- (void)tableView:(UITableView *)table didHighlightRowAtIndexPath:(NSIndexPath *)path {
    if (![[self visibleRows][path.row][@"enabled"] boolValue]) return;
    UIView *card=[[table cellForRowAtIndexPath:path] viewWithTag:915];
    WA2TintCaption((UITextView *)[card viewWithTag:910],YES);
    [UIView animateWithDuration:WA2MotionEnabled() ? 0.1*WA2MotionScale() : 0 animations:^{ card.alpha=0.72; }];
}
- (void)tableView:(UITableView *)table didUnhighlightRowAtIndexPath:(NSIndexPath *)path {
    UIView *card=[[table cellForRowAtIndexPath:path] viewWithTag:915];
    WA2TintCaption((UITextView *)[card viewWithTag:910],NO);
    [UIView animateWithDuration:WA2MotionEnabled() ? 0.16*WA2MotionScale() : 0 animations:^{ card.alpha=1; }];
}
- (UITableViewCell *)tableView:(UITableView *)table cellForRowAtIndexPath:(NSIndexPath *)path {
    if ([self.model[@"layout"] isEqual:@"grid"]) {
        UITableViewCell *cell=[[UITableViewCell alloc] initWithStyle:UITableViewCellStyleDefault reuseIdentifier:nil];
        cell.backgroundColor=UIColor.clearColor; cell.selectionStyle=UITableViewCellSelectionStyleNone;
        NSInteger columns=[self gridColumns]; NSArray *rows=[self visibleRows];
        CGFloat available=table.bounds.size.width-table.safeAreaInsets.left-table.safeAreaInsets.right;
        CGFloat width=(available-24-(columns-1)*10)/columns, height=width*9/16+68;
        [cell.contentView.heightAnchor constraintEqualToConstant:height+12].active=YES;
        for (NSInteger col=0; col<columns; col++) {
            NSInteger index=path.row*columns+col; if (index>=rows.count) break;
            NSDictionary *row=rows[index]; UIButton *tile=WA2Button(row[@"title"],nil,row[@"action"]);
            tile.enabled=[row[@"enabled"] boolValue]; [tile viewWithTag:901].hidden=YES;
            tile.frame=CGRectMake(12+col*(width+10),6,width,height);
            UIImageView *preview=[[UIImageView alloc] initWithImage:[UIImage imageWithContentsOfFile:row[@"thumbnail"] ?: @""]];
            preview.contentMode=UIViewContentModeScaleAspectFit; preview.frame=CGRectMake(6,6,width-12,width*9/16);
            UITextView *label=WA2Caption(row[@"title"] ?: @"",16,NSTextAlignmentCenter); label.tag=924;
            label.frame=CGRectMake(8,width*9/16+12,width-16,48);
            [tile addSubview:preview]; [tile addSubview:label]; [cell.contentView addSubview:tile];
            tile.accessibilityHint=row[@"detail"];
        }
        return cell;
    }
    NSDictionary *row = [self visibleRows][path.row];
    UITableViewCell *cell = [[UITableViewCell alloc] initWithStyle:UITableViewCellStyleDefault reuseIdentifier:nil];
    cell.backgroundColor = UIColor.clearColor; cell.selectionStyle = UITableViewCellSelectionStyleNone;
    if ([self.model[@"setupPage"] boolValue]) {
        UIListContentConfiguration *content=[UIListContentConfiguration subtitleCellConfiguration];
        content.text=row[@"title"];
        content.secondaryText=row[@"detail"];
        content.textProperties.numberOfLines=0;
        content.secondaryTextProperties.numberOfLines=0;
        BOOL selected=[@[@"Active",@"Selected"] containsObject:row[@"badge"] ?: @""];
        BOOL enabled=[row[@"enabled"] boolValue];
        if (!enabled && !selected) content.textProperties.color=UIColor.secondaryLabelColor;
        cell.contentConfiguration=content;
        cell.selectionStyle=enabled ? UITableViewCellSelectionStyleDefault : UITableViewCellSelectionStyleNone;
        if (selected) { cell.accessoryType=UITableViewCellAccessoryCheckmark; cell.accessibilityTraits|=UIAccessibilityTraitSelected; }
        else if (!enabled) cell.accessibilityTraits|=UIAccessibilityTraitNotEnabled;
        return cell;
    }
    if ([self.title isEqual:@"Backlog"]) {
        // back_log_item.tscn: voice at (20,4), name at (62,4), text at
        // (63,42), minimum 160 logical px. Reflow only the reading width.
        CGFloat fontSize=[[UIFontMetrics metricsForTextStyle:UIFontTextStyleBody] scaledValueForValue:18];
        CGFloat scale=fontSize/28, left=MAX(44,63*scale), width=MAX(1,table.bounds.size.width-left-12);
        UITextView *name=WA2Caption(row[@"title"] ?: @"",fontSize,NSTextAlignmentLeft);
        UITextView *body=WA2Caption(row[@"detail"] ?: @"",fontSize,NSTextAlignmentLeft);
        name.tag=910; body.tag=911;
        CGFloat nameHeight=name.text.length ? ceil([name sizeThatFits:CGSizeMake(width,CGFLOAT_MAX)].height) : 0;
        CGFloat bodyTop=MAX(42*scale,4*scale+nameHeight+4);
        CGFloat bodyHeight=ceil([body sizeThatFits:CGSizeMake(width,CGFLOAT_MAX)].height);
        name.frame=CGRectMake(left,4*scale,width,nameHeight); body.frame=CGRectMake(left,bodyTop,width,bodyHeight);
        [cell.contentView addSubview:name]; [cell.contentView addSubview:body];
        [cell.contentView.heightAnchor constraintEqualToConstant:MAX(160*scale,bodyTop+bodyHeight+30*scale)].active=YES;
        cell.accessibilityLabel=[NSString stringWithFormat:@"%@ %@",row[@"title"] ?: @"",row[@"detail"] ?: @""];
        if ([row[@"action"] hasPrefix:@"voice:"]) {
            UIButton *voice=[UIButton buttonWithType:UIButtonTypeCustom]; voice.tag=912;
            [voice setImage:WA2Crop(@"sys_00031",CGRectMake(0,28,28,28)) forState:UIControlStateNormal];
            [voice setImage:WA2Crop(@"sys_00031",CGRectMake(0,56,28,28)) forState:UIControlStateHighlighted];
            voice.frame=CGRectMake(0,0,44,44); voice.accessibilityLabel=@"Replay this line's voice";
            [voice addAction:[UIAction actionWithHandler:^(__kindof UIAction *action) { WA2Enqueue(row[@"action"]); }]
                forControlEvents:UIControlEventPrimaryActionTriggered];
            [cell.contentView addSubview:voice];
        }
        return cell;
    }
    BOOL save = [row[@"kind"] isEqual:@"save"], voiceRow = [row[@"kind"] isEqual:@"voice"];
    BOOL sliderRow = [row[@"kind"] isEqual:@"slider"];
    BOOL primary = [row[@"primary"] boolValue];
    // UITableView already insets cell content for its safe area. Applying it
    // a second time measures text narrower than the actual row on rotation.
    CGFloat total = table.bounds.size.width - table.safeAreaInsets.left - table.safeAreaInsets.right;
    CGFloat cardWidth = MIN(680, total - 24), inset = MAX(12, (total-cardWidth)/2);
    CGFloat groupHeight=[row[@"group"] length] ? 28 : 0;
    if (groupHeight) {
        UITextView *group=WA2Caption(row[@"group"],14,NSTextAlignmentLeft);
        group.frame=CGRectMake(inset+12,2,cardWidth-24,24);
        group.textColor=WA2Accent();
        [group.textStorage addAttribute:NSForegroundColorAttributeName value:WA2Accent() range:NSMakeRange(0,group.textStorage.length)];
        [cell.contentView addSubview:group];
    }
    UIView *card = [[UIView alloc] init]; card.translatesAutoresizingMaskIntoConstraints = NO;
    card.tag=915;
    card.frame = CGRectMake(0,0,cardWidth,112);
    [cell.contentView addSubview:card];
    WA2PanelView *background = [[WA2PanelView alloc] init];
    background.saveArtwork = save; background.contentMode = UIViewContentModeScaleAspectFit;
    background.highlighted = primary;
    background.clipsToBounds = YES; background.tag = 913;
    background.frame = card.bounds; background.autoresizingMask = UIViewAutoresizingFlexibleWidth | UIViewAutoresizingFlexibleHeight;
    [card addSubview:background];
    CGFloat reserved = save ? 144 : 0;
    NSString *body = [row[@"detail"] length] ? [NSString stringWithFormat:@"%@\n%@", row[@"title"] ?: @"", row[@"detail"]] : row[@"title"];
    CGFloat textWidth = cardWidth - 40 - reserved - (voiceRow ? 90 : 0);
    NSString *badge = row[@"badge"];
    CGFloat titleWidth = textWidth - (badge.length ? 94 : 0);
    CGFloat titleSize = [[UIFontMetrics metricsForTextStyle:UIFontTextStyleHeadline] scaledValueForValue:save ? 16 : 20];
    CGFloat detailSize = [[UIFontMetrics metricsForTextStyle:UIFontTextStyleSubheadline] scaledValueForValue:14];
    UITextView *title = WA2Caption(row[@"title"] ?: @"", titleSize, NSTextAlignmentLeft);
    UITextView *detail = WA2Caption(row[@"detail"] ?: @"", detailSize, NSTextAlignmentLeft);
    title.tag = 910; detail.tag = 911;
    if (save) {
        title.textContainer.maximumNumberOfLines = 2;
        detail.textContainer.maximumNumberOfLines = 4;
        title.textContainer.lineBreakMode = NSLineBreakByTruncatingTail;
        detail.textContainer.lineBreakMode = NSLineBreakByTruncatingTail;
    }
    CGFloat titleInkHeight = title.text.length ? ceil([title sizeThatFits:CGSizeMake(titleWidth, CGFLOAT_MAX)].height) : 0;
    if (save) titleInkHeight = MIN(titleInkHeight, ceil(titleSize * 1.35 * 2));
    CGFloat titleHeight = titleInkHeight;
    if (voiceRow) titleHeight = MAX(44, titleHeight);
    CGFloat detailHeight = detail.text.length ? ceil([detail sizeThatFits:CGSizeMake(textWidth, CGFLOAT_MAX)].height) : 0;
    if (save) detailHeight = MIN(detailHeight, ceil(detailSize * 1.35 * 4));
    CGFloat gap = titleHeight && detailHeight ? 6 : 0;
    CGFloat height = MAX(save ? 154 : 58, titleHeight + gap + detailHeight + 24 + (sliderRow ? 50 : 0));
    title.frame = CGRectMake(20+reserved, 12 + (titleHeight-titleInkHeight)/2, titleWidth, titleInkHeight);
    detail.frame = CGRectMake(20+reserved, 12+titleHeight+gap, textWidth, detailHeight);
    BOOL enabled = [row[@"enabled"] boolValue];
    title.alpha = enabled ? 1 : 0.55;
    detail.alpha = enabled ? 0.85 : 0.5;
    for (UITextView *text in @[title, detail]) {
        text.autoresizingMask = UIViewAutoresizingFlexibleWidth; [card addSubview:text];
    }
    if (row[@"musicIndex"]) {
        UIImageView *song=[[UIImageView alloc] initWithImage:WA2Crop(@"sys_00300",CGRectMake(0,[row[@"musicIndex"] integerValue]*16,264,16))];
        song.contentMode=UIViewContentModeScaleAspectFit; song.frame=CGRectMake(20,12,MIN(396,cardWidth-40),32);
        if (song.image) { title.hidden=YES; [card addSubview:song]; }
    }
    [NSLayoutConstraint activateConstraints:@[[card.leadingAnchor constraintEqualToAnchor:cell.contentView.leadingAnchor constant:inset],
        [card.trailingAnchor constraintEqualToAnchor:cell.contentView.trailingAnchor constant:-inset],
        [card.topAnchor constraintEqualToAnchor:cell.contentView.topAnchor constant:4+groupHeight],
        [card.bottomAnchor constraintEqualToAnchor:cell.contentView.bottomAnchor constant:-4],
        [card.heightAnchor constraintEqualToConstant:height]]];
    cell.accessibilityLabel = body;
    if (badge.length) {
        UITextView *label = WA2Caption(badge,13,NSTextAlignmentCenter); label.tag=916;
        label.frame=CGRectMake(cardWidth-104,12,84,28);
        label.textContainerInset=UIEdgeInsetsMake(5,4,3,4); label.autoresizingMask=UIViewAutoresizingFlexibleLeftMargin;
        BOOL active=[badge isEqual:@"Active"], selected=[badge isEqual:@"Selected"];
        label.backgroundColor=active ? [UIColor colorWithRed:0.16 green:0.28 blue:0.20 alpha:1] : [UIColor colorWithRed:0.04 green:0.18 blue:0.24 alpha:1];
        label.layer.borderWidth=1; label.layer.cornerRadius=2;
        label.layer.borderColor=(active ? [UIColor colorWithRed:0.93 green:0.84 blue:0.52 alpha:1] : [WA2Accent() colorWithAlphaComponent:selected ? 1 : 0.35]).CGColor;
        [card addSubview:label]; cell.accessibilityLabel=[body stringByAppendingFormat:@". %@",badge];
    }
    if (voiceRow) {
        BOOL on = [row[@"voiceOn"] boolValue];
        UIButton *toggle = WA2Button(on ? @"On" : @"Off", nil,
            [NSString stringWithFormat:@"%@:%d", row[@"action"], on ? 0 : 1]);
        toggle.tag = 912;
        toggle.selected = on;
        toggle.frame = CGRectMake(cardWidth-98,12,78,44);
        toggle.autoresizingMask = UIViewAutoresizingFlexibleLeftMargin;
        toggle.accessibilityLabel = [row[@"title"] stringByAppendingString:@" voice"];
        toggle.accessibilityValue = on ? @"On" : @"Off";
        toggle.accessibilityHint = @"Turn this character's voice on or off";
        if (on) toggle.accessibilityTraits |= UIAccessibilityTraitSelected;
        [card addSubview:toggle];
    }
    if (save) {
        UIImageView *preview = [[UIImageView alloc] initWithImage:[UIImage imageWithContentsOfFile:row[@"thumbnail"] ?: @""]];
        preview.frame = CGRectMake(24,20,128,72); preview.contentMode = UIViewContentModeScaleAspectFit;
        preview.backgroundColor = [UIColor.blackColor colorWithAlphaComponent:0.5];
        preview.layer.borderWidth = 1; preview.layer.borderColor = [WA2Accent() colorWithAlphaComponent:0.5].CGColor;
        [card addSubview:preview];
        if ([row[@"occupied"] boolValue]) {
            UIButton *details = WA2Button(@"Details", nil, nil);
            details.tag = 914; details.frame = CGRectMake(24,98,128,44);
            details.accessibilityLabel = [NSString stringWithFormat:@"Read %@ details", row[@"title"]];
            __weak WA2MenuController *weakSelf = self;
            [details addAction:[UIAction actionWithHandler:^(__kindof UIAction *action) {
                WA2MenuController *menu = weakSelf;
                if (!menu) return;
                menu.parentModel = menu.model; menu.optionHandler = nil;
                [menu replaceModel:@{@"title":row[@"title"] ?: @"Save details", @"message":row[@"detail"] ?: @"", @"rows":@[]}];
                WA2Enqueue(@"ui_click");
            }] forControlEvents:UIControlEventPrimaryActionTriggered];
            [card addSubview:details];
        }
    }
    if (sliderRow) {
        WA2LevelControl *slider = [[WA2LevelControl alloc] initWithFrame:CGRectMake(20,height-50,cardWidth-40,44)];
        slider.autoresizingMask = UIViewAutoresizingFlexibleWidth;
        if ([row[@"maximum"] floatValue] > 0) slider.maximum=[row[@"maximum"] floatValue];
        slider.value=[row[@"value"] floatValue]; slider.accessibilityLabel=row[@"title"];
        [slider addAction:[UIAction actionWithHandler:^(__kindof UIAction *action) {
            WA2Enqueue([NSString stringWithFormat:@"%@:%d",row[@"action"],(int)((WA2LevelControl *)action.sender).value]);
        }] forControlEvents:UIControlEventValueChanged];
        [card addSubview:slider];
    }
    return cell;
}
- (void)options:(NSString *)title choices:(NSArray<NSString *> *)labels handler:(void (^)(NSInteger))handler {
    self.parentModel = self.model; self.optionHandler = handler;
    NSMutableArray *rows = [NSMutableArray array];
    for (NSString *label in labels) [rows addObject:@{@"title":label,@"action":@"local_option",@"enabled":@YES}];
    WA2Enqueue(@"ui_click"); [self replaceModel:@{@"title":title,@"rows":rows}];
}
- (void)openTranslationPicker {
    UIViewController *presenter=self.platformServiceOnly?WA2Phone.controller:self;
    if(presenter.presentedViewController)return;
    UIDocumentPickerViewController *picker=[[UIDocumentPickerViewController alloc] initWithDocumentTypes:@[@"public.data"] inMode:UIDocumentPickerModeImport];
    picker.delegate=self;picker.allowsMultipleSelection=NO;[presenter presentViewController:picker animated:YES completion:nil];
}
- (void)openGameArchive {
    UIViewController *presenter=WA2Phone.menu ?: WA2Phone.controller;
    if(!presenter || presenter.presentedViewController || self.gameArchivePicker){
        WA2Enqueue(@"game_archive_error:Close the current file picker and try again.");return;
    }
    UIDocumentPickerViewController *picker=[[UIDocumentPickerViewController alloc]
        initWithDocumentTypes:@[@"public.zip-archive"] inMode:UIDocumentPickerModeOpen];
    self.gameArchivePicker=picker;
    picker.delegate=self;
    picker.allowsMultipleSelection=NO;
    [presenter presentViewController:picker animated:YES completion:nil];
}
- (void)openSavePicker:(NSDictionary *)request importing:(BOOL)importing {
    NSString *identifier=request[@"request"], *path=request[@"path"];
    if(![identifier isKindOfClass:NSString.class] || ![path isKindOfClass:NSString.class])return;
    UIViewController *presenter=WA2Phone.menu ?: WA2Phone.controller;
    if(!presenter || presenter.presentedViewController || self.savePickerRequest){
        WA2Enqueue([@"save_transfer:file:error:" stringByAppendingString:identifier]);return;
    }
    UIDocumentPickerViewController *picker=importing
        ? [[UIDocumentPickerViewController alloc] initWithDocumentTypes:@[@"public.data"] inMode:UIDocumentPickerModeImport]
        : [[UIDocumentPickerViewController alloc] initForExportingURLs:@[[NSURL fileURLWithPath:path]] asCopy:YES];
    self.savePicker=picker;
    self.savePickerRequest=request;
    picker.delegate=self;picker.allowsMultipleSelection=NO;
    [presenter presentViewController:picker animated:YES completion:nil];
}
- (void)documentPickerWasCancelled:(UIDocumentPickerViewController *)controller {
    if(controller==self.gameArchivePicker){
        self.gameArchivePicker=nil;WA2Enqueue(@"game_archive_cancel");return;
    }
    if(controller==self.savePicker){
        NSString *identifier=self.savePickerRequest[@"request"];
        self.savePickerRequest=nil;self.savePicker=nil;
        WA2Enqueue([@"save_transfer:file:cancel:" stringByAppendingString:identifier]);return;
    }
    if(self.platformServiceOnly)WA2Enqueue(@"phone_import_cancelled");
}
- (void)documentPicker:(UIDocumentPickerViewController *)controller didPickDocumentsAtURLs:(NSArray<NSURL *> *)urls {
    NSURL *url = urls.firstObject;
    if(controller==self.gameArchivePicker){
        self.gameArchivePicker=nil;
        if(!url){WA2Enqueue(@"game_archive_cancel");return;}
        BOOL access=[url startAccessingSecurityScopedResource];
        dispatch_async(dispatch_get_global_queue(QOS_CLASS_USER_INITIATED,0), ^{
            NSError *error=nil;
            __block int descriptor=-1;
            [[[NSFileCoordinator alloc] initWithFilePresenter:nil] coordinateReadingItemAtURL:url
                options:NSFileCoordinatorReadingWithoutChanges error:&error byAccessor:^(NSURL *source){
                    descriptor=open(source.fileSystemRepresentation,O_RDONLY | O_NOFOLLOW | O_CLOEXEC);
                    struct stat fileInfo;
                    if(descriptor>=0 && (fstat(descriptor,&fileInfo)!=0 || !S_ISREG(fileInfo.st_mode))){
                        close(descriptor);descriptor=-1;
                    }
                }];
            if(access)[url stopAccessingSecurityScopedResource];
            if(descriptor<0)WA2Enqueue(@"game_archive_error:Could not open this ZIP. Download a local copy and try again.");
            else WA2Enqueue([NSString stringWithFormat:@"game_archive_fd:%d",descriptor]);
        });
        return;
    }
    if(controller==self.savePicker){
        NSDictionary *request=self.savePickerRequest;
        NSString *identifier=request[@"request"];
        self.savePickerRequest=nil;self.savePicker=nil;
        if(!url){WA2Enqueue([@"save_transfer:file:error:" stringByAppendingString:identifier]);return;}
        if([request[@"platformAction"] isEqual:@"native_export_save"]){
            WA2Enqueue([@"save_transfer:file:done:" stringByAppendingString:identifier]);return;
        }
        BOOL access=[url startAccessingSecurityScopedResource];
        dispatch_async(dispatch_get_global_queue(QOS_CLASS_USER_INITIATED,0), ^{
            NSError *error=nil;
            NSFileManager *files=NSFileManager.defaultManager;
            NSDictionary *attributes=[files attributesOfItemAtPath:url.path error:&error];
            unsigned long long size=[attributes fileSize];
            BOOL valid=!error && [attributes[NSFileType] isEqual:NSFileTypeRegular] &&
                size>=74 && size<=[request[@"limit"] unsignedLongLongValue];
            if(valid)valid=[files copyItemAtURL:url toURL:[NSURL fileURLWithPath:request[@"path"]] error:&error];
            if(access)[url stopAccessingSecurityScopedResource];
            NSString *result=valid?@"save_transfer:file:done:":@"save_transfer:file:error:";
            WA2Enqueue([result stringByAppendingString:identifier]);
        });
        return;
    }
    if (!url) return;
    BOOL access = [url startAccessingSecurityScopedResource];
    dispatch_async(dispatch_get_global_queue(QOS_CLASS_USER_INITIATED, 0), ^{
        NSError *error = nil;
        NSDictionary *attributes = [NSFileManager.defaultManager attributesOfItemAtPath:url.path error:&error];
        unsigned long long size = [attributes fileSize];
        NSURL *cache = [NSFileManager.defaultManager URLsForDirectory:NSCachesDirectory inDomains:NSUserDomainMask].firstObject;
        NSURL *copy = [cache URLByAppendingPathComponent:[NSString stringWithFormat:@"translation-%@.pak", NSUUID.UUID.UUIDString]];
        BOOL valid = !error && [attributes[NSFileType] isEqual:NSFileTypeRegular] &&
            size >= 16 && size <= 1024ULL * 1024 * 1024;
        if (valid) valid = [NSFileManager.defaultManager copyItemAtURL:url toURL:copy error:&error];
        if (access) [url stopAccessingSecurityScopedResource];
        if (valid) WA2Enqueue([@"import_translation:" stringByAppendingString:copy.path]);
        else dispatch_async(dispatch_get_main_queue(), ^{
            NSString *message=@"Choose en.pak or a patch ZIP smaller than 1 GB. Your existing files were not changed.";
            if(self.platformServiceOnly)WA2Enqueue([@"phone_import_error:" stringByAppendingString:message]);
            else [self replaceModel:@{@"title":@"Import unavailable",@"rows":@[],@"message":message}];
        });
    });
}
- (void)tableView:(UITableView *)table didSelectRowAtIndexPath:(NSIndexPath *)path {
    __weak WA2MenuController *weakSelf=self;
    [table deselectRowAtIndexPath:path animated:YES];
    if ([self.title isEqual:@"Backlog"]) return; // Replay belongs to its original left-hand control.
    if ([self.model[@"layout"] isEqual:@"grid"]) return;
    NSDictionary *row = [self visibleRows][path.row];
    if (self.optionHandler) {
        void (^handler)(NSInteger) = self.optionHandler;
        NSDictionary *parent = self.parentModel; self.optionHandler = nil; self.parentModel = nil;
        [self replaceModel:parent]; WA2Enqueue(@"ui_click"); handler(path.row); return;
    }
    if (![row[@"enabled"] boolValue]) return;
    NSString *action = row[@"action"];
    if ([action isEqual:@"native_import_translation"]) {
        [self openTranslationPicker];
    } else if ([action isEqual:@"native_mao_release"]) {
        [UIApplication.sharedApplication openURL:[NSURL URLWithString:@"https://github.com/MAO-TLs/white-album-2/releases/tag/v2.1.0"] options:@{} completionHandler:nil];
    } else if ([action isEqual:@"restore_notices"]) {
        [self options:@"Restore dismissed notices?" choices:@[@"Cancel",@"Restore notices"] handler:^(NSInteger index) {
            if (index==1) WA2Enqueue(@"restore_notices:1");
        }];
    } else if ([row[@"kind"] isEqual:@"option"]) {
        [self options:row[@"title"] choices:row[@"choices"] handler:^(NSInteger index) {
            WA2Enqueue([NSString stringWithFormat:@"%@:%@", action, row[@"values"][index]]);
        }];
    } else if ([action isEqual:@"native_orientation"]) {
        [self options:@"Orientation" choices:@[@"Automatic", @"Portrait", @"Landscape"] handler:^(NSInteger index) {
            [WA2Phone applyPhonePreference:@"native_orientation" index:index];
        }];
    } else if ([action isEqual:@"native_text_size"]) {
        [self options:@"Text size" choices:@[@"Small", @"Normal", @"Large"] handler:^(NSInteger index) {
            [WA2Phone applyPhonePreference:@"native_text_size" index:index];
        }];
    } else if ([action isEqual:@"native_text_layout"]) {
        [self options:@"Text layout" choices:@[@"Dialogue panel", @"Full-screen text"] handler:^(NSInteger index) {
            [WA2Phone applyPhonePreference:@"native_text_layout" index:index];
        }];
    } else if ([action isEqual:@"native_speed"]) {
        [self options:@"Text speed" choices:@[@"Instant", @"Fast", @"Normal", @"Slow"] handler:^(NSInteger index) {
            WA2Enqueue([@"speed:" stringByAppendingString:@[@"0", @"4", @"2", @"1"][index]]);
        }];
    } else if ([action isEqual:@"native_scene_layout"]) {
        [self options:@"Scene layout" choices:@[@"Original framing", @"Portrait composition (experimental)"] handler:^(NSInteger index) {
            [WA2Phone applyPhonePreference:@"native_scene_layout" index:index];
        }];
    } else if ([action isEqual:@"native_mix_audio"]) {
        [self options:@"Allow other audio" choices:@[@"Off",@"On"] handler:^(NSInteger index) {
            if ([WA2Phone applyPhonePreference:action index:index])
                WA2Enqueue([NSString stringWithFormat:@"phone_applied:%@:%ld",action,(long)index]);
        }];
    } else if ([action isEqual:@"native_low_power"]) {
        [self options:@"Low Power Mode" choices:@[@"Follow System", @"On", @"Off"] handler:^(NSInteger index) {
            if ([WA2Phone applyPhonePreference:action index:index])
                WA2Enqueue([NSString stringWithFormat:@"phone_applied:%@:%ld",action,(long)index]);
        }];
    } else if ([action isEqual:@"native_animations"]) {
        [self options:@"Animations" choices:@[@"Off", @"Subtle", @"Normal"] handler:^(NSInteger index) {
            [WA2Phone applyPhonePreference:@"native_animations" index:index];
        }];
    } else if ([action isEqual:@"native_tap_feedback"]) {
        [self options:@"Touch feedback" choices:@[@"Off", @"Subtle snowflake", @"Larger snowflake"] handler:^(NSInteger index) {
            [WA2Phone applyPhonePreference:@"native_tap_feedback" index:index];
        }];
    } else if ([action isEqual:@"native_backdrop"]) {
        [self options:@"Backdrop" choices:@[@"Plain", @"Soft scene colors", @"Winter ornaments"] handler:^(NSInteger index) {
            [WA2Phone applyPhonePreference:@"native_backdrop" index:index];
        }];
    } else if ([action isEqual:@"native_skip_policy"]) {
        [self options:@"Skipping" choices:@[@"Read text only", @"Allow skipping unread text"] handler:^(NSInteger index) {
            if (!index) WA2Enqueue(@"skip_policy:read");
            else [weakSelf options:@"Skip dialogue you have not read?" choices:@[@"Keep read-only skipping", @"Confirm unread skipping"] handler:^(NSInteger confirm) {
                WA2Enqueue(confirm ? @"skip_policy:unread" : @"skip_policy:read");
            }];
        }];
    } else if ([row[@"confirm"] boolValue] || [action isEqual:@"confirm_title"] || ([action hasPrefix:@"load:"] && [WA2Phone.state[@"confirmDialogs"] boolValue])) {
        BOOL overwrite = [row[@"confirm"] boolValue];
        NSString *warning = [WA2Phone.state[@"replay"] boolValue] ? @"Leave this replay?" : @"Leave unsaved progress?";
        [self options:overwrite ? @"Replace this save?" : warning choices:@[@"Cancel", overwrite ? @"Replace save" : @"Continue"] handler:^(NSInteger index) {
            if (index == 1) WA2Enqueue([action isEqual:@"confirm_title"] ? @"title" : action);
        }];
    } else if (![@[@"slider", @"voice"] containsObject:row[@"kind"] ?: @""]) WA2Enqueue(action);
}
@end

// Mark exported functions as linker roots in prepare_ios_project.py as well:
// NativeAOT resolves these by name rather than a conventional static reference.
#define WA2_EXPORT extern "C" __attribute__((visibility("default"), used))
static bool WA2PlayStoryPattern(CHHapticEngine *engine, NSData *pattern) {
    if (!engine) return false;
    NSError *error = nil;
    if (![engine startAndReturnError:&error] || ![engine playPatternFromData:pattern error:&error]) {
        NSLog(@"WA2 story haptic failed: %@", error);
        return false;
    }
    return true;
}

static GCController *WA2StoryController(NSString *name) {
    NSArray<GCController *> *controllers = GCController.controllers;
    if (name.length) for (GCController *controller in controllers) {
        BOOL matchesVendor = controller.vendorName.length && [controller.vendorName caseInsensitiveCompare:name] == NSOrderedSame;
        BOOL matchesCategory = controller.productCategory.length && [controller.productCategory caseInsensitiveCompare:name] == NSOrderedSame;
        if (controller.haptics && (matchesVendor || matchesCategory)) return controller;
    }
    GCController *only = controllers.count == 1 ? controllers.firstObject : nil;
    return only.haptics ? only : nil;
}

WA2_EXPORT void wa2_phone_haptic(const uint8_t *bytes, int length, const char *controllerName, int controllerOnly) {
    if (!bytes || length <= 0) return;
    // The managed buffer is pinned only for the duration of this call.
    NSData *pattern = [NSData dataWithBytes:bytes length:(NSUInteger)length];
    NSString *selectedController = controllerName ? [NSString stringWithUTF8String:controllerName] : nil;
    dispatch_async(dispatch_get_main_queue(), ^{
        if (UIApplication.sharedApplication.applicationState != UIApplicationStateActive) return;
        static NSMapTable<GCController *, CHHapticEngine *> *controllerEngines;
        if (!controllerEngines) controllerEngines = [NSMapTable weakToStrongObjectsMapTable];
        GCController *selected = controllerOnly || selectedController.length ? WA2StoryController(selectedController) : nil;
        if (GCController *controller = selected) {
            CHHapticEngine *engine = [controllerEngines objectForKey:controller];
            if (!engine) {
                engine = [controller.haptics createEngineWithLocality:GCHapticsLocalityDefault];
                engine.playsHapticsOnly = YES;
                engine.autoShutdownEnabled = YES;
                if (engine) [controllerEngines setObject:engine forKey:controller];
            }
            if (WA2PlayStoryPattern(engine, pattern)) return;
            [controllerEngines removeObjectForKey:controller];
        }
        if (controllerOnly) return;
        if ([CHHapticEngine capabilitiesForHardware].supportsHaptics) {
            static CHHapticEngine *engine;
            if (!engine) {
                engine = [[CHHapticEngine alloc] initAndReturnError:nullptr];
                engine.playsHapticsOnly = YES;
                engine.autoShutdownEnabled = YES;
            }
            if (!WA2PlayStoryPattern(engine, pattern)) engine = nil;
        }
    });
}
WA2_EXPORT void wa2_phone_start(void) {
    static dispatch_once_t once;
    dispatch_once(&once, ^{ WA2Lock = [[NSObject alloc] init]; WA2Events = [[NSMutableArray alloc] init]; });
    dispatch_async(dispatch_get_main_queue(), ^{
        if (WA2Phone) return;
        UIWindow *window = UIApplication.sharedApplication.delegate.window;
        if (!window.rootViewController) {
            for (UIScene *scene in UIApplication.sharedApplication.connectedScenes) {
                if (![scene isKindOfClass:UIWindowScene.class] || scene.activationState == UISceneActivationStateUnattached) continue;
                UIWindow *keyWindow = ((UIWindowScene *)scene).keyWindow;
                if (keyWindow.rootViewController) { window=keyWindow; break; }
            }
        }
        UIViewController *controller = window.rootViewController;
        if (!window.windowScene || !controller || CGRectIsEmpty(controller.view.bounds)) return;
        WA2ApplyAudioMix([NSUserDefaults.standardUserDefaults boolForKey:@"WA2MixOtherAudio"]);
        WA2Phone = [[WA2PhoneView alloc] initWithFrame:controller.view.bounds];
        WA2Phone.controller = controller;
        [controller.view addSubview:WA2Phone];
        WA2TouchFeedback *feedback = [[WA2TouchFeedback alloc] init];
        feedback.cancelsTouchesInView = NO; feedback.delaysTouchesBegan = NO; feedback.delaysTouchesEnded = NO;
        [window addGestureRecognizer:feedback];
        WA2Enqueue([@"orientation:" stringByAppendingString:[NSUserDefaults.standardUserDefaults stringForKey:@"WA2Orientation"] ?: @"auto"]);
        [WA2Phone requestOrientation];
        [WA2Phone setNeedsLayout];
        [WA2Phone layoutIfNeeded];
    });
}
WA2_EXPORT void wa2_phone_update(const char *json) {
    NSData *data = [NSData dataWithBytes:json length:strlen(json)];
    NSDictionary *state = [NSJSONSerialization JSONObjectWithData:data options:0 error:nil];
    dispatch_async(dispatch_get_main_queue(), ^{ [WA2Phone updateState:state]; });
}
WA2_EXPORT void wa2_phone_present(const char *json) {
    NSData *data = [NSData dataWithBytes:json length:strlen(json)];
    NSDictionary *model = [NSJSONSerialization JSONObjectWithData:data options:0 error:nil];
    dispatch_async(dispatch_get_main_queue(), ^{ [WA2Phone showMenu:model]; });
}
WA2_EXPORT char *wa2_phone_poll(void) {
    @synchronized (WA2Lock) {
        if (!WA2Events.count) return NULL;
        NSString *event = WA2Events.firstObject;
        char *value = strdup(event.UTF8String);
        [WA2Events removeObjectAtIndex:0];
        return value;
    }
}
WA2_EXPORT char *wa2_phone_metrics(uint64_t *revision) {
    @synchronized (WA2Lock) {
        if (!WA2Metrics || *revision == WA2MetricsRevision) return NULL;
        char *value = strdup([[NSString alloc] initWithData:WA2Metrics encoding:NSUTF8StringEncoding].UTF8String);
        if (value) *revision = WA2MetricsRevision;
        return value;
    }
}
WA2_EXPORT void wa2_phone_free(void *value) { free(value); }
