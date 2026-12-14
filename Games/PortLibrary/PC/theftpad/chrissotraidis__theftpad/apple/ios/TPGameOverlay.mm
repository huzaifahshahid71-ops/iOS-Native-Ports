#import "TPGameOverlay.h"

#import "TPSettings.h"
#import "TPVirtualPad.h"

#import <GameController/GameController.h>
#import <QuartzCore/QuartzCore.h>

#include "ios_host.h"

#include <SDL3/SDL_log.h>

#include <algorithm>
#include <cmath>

// The touch controls of the owner's other ports (SunPad, MeleePad): round
// discs with a symbol, two sticks and a pressure slider, each bound to the SDL
// gamepad input reG2 reads for that GTA2 action (compat/src/pad.cpp's default
// pad bindings).
typedef NS_OPTIONS(NSUInteger, TPControlContext) {
    TPContextFrontend = 1 << 0,
    TPContextOnFoot = 1 << 1,
    TPContextDriving = 1 << 2,
    TPContextAlways = TPContextFrontend | TPContextOnFoot | TPContextDriving,
    TPContextGame = TPContextOnFoot | TPContextDriving,
};

static CGFloat const TPTriggerDetentEnter = 0.75;
static CGFloat const TPTriggerDetentExit = 0.70;
static CGFloat const TPTriggerAnalogMinimum = 0.25;
static CGFloat const TPTriggerAnalogMaximum = 0.89;

static CGRect TPSafeArea(UIView *view) {
    return UIEdgeInsetsInsetRect(view.bounds, view.safeAreaInsets);
}

// The first of the names this system has: the pedal symbols arrived in iOS 17.
static UIImage *TPSymbol(NSArray<NSString *> *names, CGFloat pointSize) {
    UIImageSymbolConfiguration *configuration =
        [UIImageSymbolConfiguration configurationWithPointSize:pointSize weight:UIImageSymbolWeightBold];
    for (NSString *name in names) {
        UIImage *image = [UIImage systemImageNamed:name withConfiguration:configuration];
        if (image != nil)
            return image;
    }
    return nil;
}

#pragma mark - Stick (SunPadStickView, MeleePad's floating stick)

@interface TPStickView : UIView
@property(nonatomic, copy) void (^valueChanged)(float x, float y);
/* Floating sticks use the first touch as their origin. */
@property(nonatomic, assign) BOOL floating;
- (void)applyBaseColor:(UIColor *)baseColor thumbColor:(UIColor *)thumbColor;
- (void)reset;
@end

@implementation TPStickView {
    UIView *_disc;
    UIView *_thumb;
    UITouch *_touch;
    CGPoint _anchor;
    float _valueX, _valueY;
}

- (instancetype)initWithFrame:(CGRect)frame {
    if ((self = [super initWithFrame:frame])) {
        self.multipleTouchEnabled = NO;
        self.clipsToBounds = NO;
        _disc = [[UIView alloc] initWithFrame:CGRectZero];
        _disc.userInteractionEnabled = NO;
        _disc.layer.borderColor = [UIColor colorWithWhite:1.0 alpha:0.68].CGColor;
        _disc.layer.borderWidth = 2.0;
        [self addSubview:_disc];
        _thumb = [[UIView alloc] initWithFrame:CGRectZero];
        _thumb.userInteractionEnabled = NO;
        [_disc addSubview:_thumb];
    }
    return self;
}

- (void)layoutSubviews {
    [super layoutSubviews];
    [self placeDisc];
}

- (void)placeDisc {
    CGFloat side = std::min(self.bounds.size.width, self.bounds.size.height);
    _disc.bounds = CGRectMake(0, 0, side, side);
    _disc.center = _touch != nil && self.floating ? _anchor
                                                  : CGPointMake(CGRectGetMidX(self.bounds), CGRectGetMidY(self.bounds));
    _disc.layer.cornerRadius = side * 0.5;
    CGFloat thumb = side * 0.42;
    _thumb.bounds = CGRectMake(0, 0, thumb, thumb);
    _thumb.layer.cornerRadius = thumb * 0.5;
    CGFloat travel = std::max<CGFloat>(0.0, (side - thumb) * 0.5 - 4.0);
    _thumb.center = CGPointMake(side * 0.5 + _valueX * travel, side * 0.5 + _valueY * travel);
    _disc.hidden = self.floating && _touch == nil;
}

- (void)applyBaseColor:(UIColor *)baseColor thumbColor:(UIColor *)thumbColor {
    _disc.backgroundColor = baseColor;
    _thumb.backgroundColor = thumbColor;
}

- (void)setFloating:(BOOL)floating {
    if (_floating == floating)
        return;
    _floating = floating;
    [self reset];
}

- (BOOL)pointInside:(CGPoint)point withEvent:(UIEvent *)event {
    if (!self.floating)
        return [super pointInside:point withEvent:event];
    // MeleePad's pickup zone around the resting place; buttons above keep
    // their own touches.
    return CGRectContainsPoint(CGRectInset(self.bounds, -self.bounds.size.width * 0.65,
                                           -self.bounds.size.height * 0.45), point);
}

- (void)reset {
    _touch = nil;
    _valueX = _valueY = 0.0f;
    [self placeDisc];
    if (self.valueChanged)
        self.valueChanged(0.0f, 0.0f);
}

- (void)updateWithTouch:(UITouch *)touch {
    CGPoint p = [touch locationInView:self];
    CGPoint center = self.floating ? _anchor : CGPointMake(CGRectGetMidX(self.bounds), CGRectGetMidY(self.bounds));
    CGFloat radius = std::max<CGFloat>(1.0, std::min(self.bounds.size.width, self.bounds.size.height) * 0.5);
    CGFloat dx = (p.x - center.x) / radius;
    CGFloat dy = (p.y - center.y) / radius;
    CGFloat length = hypot(dx, dy);
    if (length > 1.0) {
        dx /= length;
        dy /= length;
    }
    // SDL's sticks: positive Y is down, as in UIKit.
    _valueX = (float)dx;
    _valueY = (float)dy;
    [self placeDisc];
    if (self.valueChanged)
        self.valueChanged(_valueX, _valueY);
}

- (void)touchesBegan:(NSSet<UITouch *> *)touches withEvent:(UIEvent *)event {
    if (_touch != nil)
        return;
    _touch = touches.anyObject;
    _anchor = [_touch locationInView:self];
    [self updateWithTouch:_touch];
}

- (void)touchesMoved:(NSSet<UITouch *> *)touches withEvent:(UIEvent *)event {
    if (_touch != nil && [touches containsObject:_touch])
        [self updateWithTouch:_touch];
}

- (void)touchesEnded:(NSSet<UITouch *> *)touches withEvent:(UIEvent *)event {
    if (_touch != nil && [touches containsObject:_touch])
        [self reset];
}

- (void)touchesCancelled:(NSSet<UITouch *> *)touches withEvent:(UIEvent *)event {
    [self touchesEnded:touches withEvent:event];
}

@end

#pragma mark - Buttons (SunPadGameButton, SunPadTriggerButton)

@interface TPGameButton : UIButton
@property(nonatomic, assign) SDL_GamepadButton gamepadButton;
@property(nonatomic, assign) SDL_GamepadAxis triggerAxis; // SDL_GAMEPAD_AXIS_INVALID for a plain button
@property(nonatomic, assign) TPControlContext contexts;
@property(nonatomic, copy) NSArray<NSString *> *symbolNames;
@end

@implementation TPGameButton

- (void)layoutSubviews {
    [super layoutSubviews];
    CGFloat side = std::min(self.bounds.size.width, self.bounds.size.height);
    self.layer.cornerRadius = side * 0.5;
    // About the size of MeleePad's 18 pt bold letters on a 62-104 pt disc.
    [self setImage:TPSymbol(self.symbolNames, std::clamp<CGFloat>(side * 0.30, 13.0, 24.0))
          forState:UIControlStateNormal];
}

- (void)setSymbolNames:(NSArray<NSString *> *)symbolNames {
    _symbolNames = [symbolNames copy];
    [self setNeedsLayout];
}

@end

/* The accelerator: SunPad's horizontal pressure slider for analog R, here
 * reG2's analog throttle (the right trigger). */
@interface TPTriggerButton : TPGameButton
@property(nonatomic, copy) void (^pressureChanged)(float pressure);
- (void)resetState;
@end

@implementation TPTriggerButton {
    CAShapeLayer *_fillLayer;
    CAShapeLayer *_detentLayer;
    UIImpactFeedbackGenerator *_detentFeedback;
    CGFloat _pressure;
    BOOL _fullPress;
}

- (instancetype)initWithFrame:(CGRect)frame {
    if ((self = [super initWithFrame:frame])) {
        _fillLayer = [CAShapeLayer layer];
        [self.layer insertSublayer:_fillLayer atIndex:0];
        _detentLayer = [CAShapeLayer layer];
        _detentLayer.fillColor = UIColor.clearColor.CGColor;
        _detentLayer.strokeColor = [UIColor colorWithWhite:1.0 alpha:0.48].CGColor;
        _detentLayer.lineWidth = 1.5;
        [self.layer insertSublayer:_detentLayer above:_fillLayer];
        self.layer.masksToBounds = YES;
        self.accessibilityHint = @"Touch farther right to accelerate harder. The final section is full throttle.";
    }
    return self;
}

- (void)layoutSubviews {
    [super layoutSubviews];
    _fillLayer.frame = self.bounds;
    _detentLayer.frame = self.bounds;
    CGFloat width = CGRectGetWidth(self.bounds);
    CGFloat height = CGRectGetHeight(self.bounds);
    CGFloat x = width * TPTriggerDetentEnter;
    CGFloat slant = MIN(7.0, height * 0.14);
    UIBezierPath *path = [UIBezierPath bezierPath];
    [path moveToPoint:CGPointMake(x - slant, 0.0)];
    [path addLineToPoint:CGPointMake(x + slant, height)];
    _detentLayer.path = path.CGPath;
    [self updateFill];
}

- (void)updateFill {
    CGFloat width = CGRectGetWidth(self.bounds);
    CGFloat height = CGRectGetHeight(self.bounds);
    UIBezierPath *path = [UIBezierPath bezierPath];
    if (_pressure >= 1.0) {
        path = [UIBezierPath bezierPathWithRect:self.bounds];
    } else if (_pressure > 0.0 && width > 0.0) {
        CGFloat x = width * _pressure;
        CGFloat slant = MIN(10.0, height * 0.18);
        [path moveToPoint:CGPointZero];
        [path addLineToPoint:CGPointMake(MAX(0.0, x - slant), 0.0)];
        [path addLineToPoint:CGPointMake(MIN(width, x + slant), height)];
        [path addLineToPoint:CGPointMake(0.0, height)];
        [path closePath];
    }
    [CATransaction begin];
    [CATransaction setDisableActions:YES];
    _fillLayer.path = path.CGPath;
    _fillLayer.fillColor = (_fullPress ? [UIColor colorWithRed:0.08 green:0.76 blue:1.0 alpha:0.88]
                                       : [UIColor colorWithRed:0.10 green:0.67 blue:0.92 alpha:0.72]).CGColor;
    [CATransaction commit];
    self.accessibilityValue = _fullPress ? @"Full throttle"
        : [NSString stringWithFormat:@"%ld percent", (long)std::lround(_pressure * 100.0)];
}

- (void)updateFromTouch:(UITouch *)touch {
    CGFloat width = MAX(1.0, CGRectGetWidth(self.bounds));
    CGFloat position = std::clamp<CGFloat>([touch locationInView:self].x / width, 0.0, 1.0);
    BOOL wasFull = _fullPress;
    _fullPress = wasFull ? position >= TPTriggerDetentExit : position >= TPTriggerDetentEnter;
    CGFloat analogRange = TPTriggerAnalogMaximum - TPTriggerAnalogMinimum;
    _pressure = _fullPress ? 1.0
        : MIN(TPTriggerAnalogMaximum, TPTriggerAnalogMinimum + (position / TPTriggerDetentEnter) * analogRange);
    [self updateFill];
    if (_fullPress && !wasFull)
        [_detentFeedback impactOccurred];
    if (self.pressureChanged)
        self.pressureChanged((float)_pressure);
}

- (BOOL)beginTrackingWithTouch:(UITouch *)touch withEvent:(UIEvent *)event {
    _detentFeedback = [[UIImpactFeedbackGenerator alloc] initWithStyle:UIImpactFeedbackStyleLight];
    [_detentFeedback prepare];
    [self updateFromTouch:touch];
    return YES;
}

- (BOOL)continueTrackingWithTouch:(UITouch *)touch withEvent:(UIEvent *)event {
    // Clamped rather than cancelled when the finger drifts past an edge, so
    // steering with the other thumb never drops the throttle.
    [self updateFromTouch:touch];
    return YES;
}

- (void)endTrackingWithTouch:(UITouch *)touch withEvent:(UIEvent *)event {
    [self resetState];
}

- (void)cancelTrackingWithEvent:(UIEvent *)event {
    [self resetState];
}

- (void)resetState {
    _pressure = 0.0;
    _fullPress = NO;
    _detentFeedback = nil;
    [self updateFill];
    if (self.pressureChanged)
        self.pressureChanged(0.0f);
}

@end

/* Touches that land on no control fall through to the game, where SDL turns
 * them into mouse input for reG2's menus. */
@interface TPPassThroughView : UIView
@end

@implementation TPPassThroughView
- (UIView *)hitTest:(CGPoint)point withEvent:(UIEvent *)event {
    UIView *hit = [super hitTest:point withEvent:event];
    for (UIView *view = hit; view != nil && view != self; view = view.superview) {
        if ([view isKindOfClass:UIControl.class])
            return hit;
    }
    return nil;
}
@end

#pragma mark - Overlay

@interface TPGameOverlay () <UIGestureRecognizerDelegate>
@end

@implementation TPGameOverlay {
    UIButton *_menuButton;
    TPStickView *_moveStick;
    TPStickView *_aimStick;
    NSMutableArray<TPGameButton *> *_buttons;
    NSMutableArray<UIGestureRecognizer *> *_editGestures;
    UIImpactFeedbackGenerator *_pressFeedback;

    UIView *_settingsPanel;
    UISlider *_opacitySlider;
    UIStackView *_settingsStack;
    UISlider *_sizeSlider;
    UISlider *_selectedSizeSlider;
    UISwitch *_hideControlsSwitch;
    UISwitch *_floatingSwitch;
    UISwitch *_aimStickSwitch;
    UISwitch *_leftHandedSwitch;
    UISwitch *_editLayoutSwitch;
    UIView *_editorBar;
    UILabel *_editorHintLabel;
    __weak UIView *_selectedControl;

    int _gameState;
    BOOL _touchControlsHidden;
    BOOL _editingLayout;
}

- (instancetype)initWithFrame:(CGRect)frame {
    if ((self = [super initWithFrame:frame])) {
        self.multipleTouchEnabled = YES;
        _pressFeedback = [[UIImpactFeedbackGenerator alloc] initWithStyle:UIImpactFeedbackStyleLight];
        [self buildTouchControls];
        [self buildSettingsPanel];
        [self buildMenuButton];
        [self applyContextForState:REG2_STATE_FRONTEND];
        [self observeControllerConnection];
    }
    return self;
}

- (void)dealloc {
    [NSNotificationCenter.defaultCenter removeObserver:self];
}

- (UIView *)hitTest:(CGPoint)point withEvent:(UIEvent *)event {
    UIView *hit = [super hitTest:point withEvent:event];
    if (hit != self)
        return hit;
    // Buttons get first pick. During play the empty lower thumb area also
    // picks up movement, including when the layout is mirrored.
    if (_moveStick.floating && !_moveStick.hidden && _settingsPanel.hidden &&
        (_gameState & REG2_STATE_IN_GAME) && !(_gameState & REG2_STATE_PAUSED)) {
        CGRect safe = TPSafeArea(self);
        BOOL right = point.x >= CGRectGetMidX(safe);
        if (CGRectContainsPoint(safe, point) && point.y >= CGRectGetMidY(safe) &&
            right == TPSettings.sharedSettings.leftHanded)
            return _moveStick;
    }
    return nil;
}

#pragma mark - Three-dot menu (MeleePad's)

- (void)buildMenuButton {
    _menuButton = [UIButton buttonWithType:UIButtonTypeCustom];
    UIImageSymbolConfiguration *symbol =
        [UIImageSymbolConfiguration configurationWithPointSize:19.0 weight:UIImageSymbolWeightBold];
    UIImage *ellipsis = [UIImage systemImageNamed:@"ellipsis" withConfiguration:symbol];
    [_menuButton setImage:ellipsis forState:UIControlStateNormal];
    _menuButton.accessibilityLabel = @"TheftPad menu";
    _menuButton.accessibilityIdentifier = @"TheftPadMenu";
    _menuButton.showsMenuAsPrimaryAction = YES;
    _menuButton.changesSelectionAsPrimaryAction = NO;

    UIButtonConfiguration *configuration = [UIButtonConfiguration plainButtonConfiguration];
    configuration.image = ellipsis;
    configuration.baseForegroundColor = UIColor.whiteColor;
    configuration.contentInsets = NSDirectionalEdgeInsetsZero;
    configuration.cornerStyle = UIButtonConfigurationCornerStyleCapsule;
    UIBackgroundConfiguration *background = [UIBackgroundConfiguration clearConfiguration];
    background.backgroundColor = [UIColor colorWithWhite:0.06 alpha:0.72];
    background.cornerRadius = 20.0;
    background.strokeColor = [UIColor colorWithWhite:1.0 alpha:0.30];
    background.strokeWidth = 1.0;
    configuration.background = background;
    // One circular appearance through the menu's transition: otherwise iPadOS
    // can draw a rectangular selected state while the menu closes.
    _menuButton.automaticallyUpdatesConfiguration = NO;
    _menuButton.configuration = configuration;
    _menuButton.tintColor = UIColor.whiteColor;
    _menuButton.backgroundColor = UIColor.clearColor;

    // A game in progress pauses as the menu opens.
    [_menuButton addTarget:self action:@selector(pauseForMenu) forControlEvents:UIControlEventMenuActionTriggered];
    [self refreshMenu];
    [self addSubview:_menuButton];
}

- (void)pauseForMenu {
    SDL_Log("TheftPad: three-dot menu opened");
    [self clearTouchInput];
    [self setGamePaused:YES];
}

- (void)setGamePaused:(BOOL)paused {
    int (*gameState)(void) = self.gameStateReader;
    if (gameState == nullptr)
        return;
    BOOL (^settled)(void) = ^BOOL {
        int state = gameState();
        return !(state & REG2_STATE_IN_GAME) || ((state & REG2_STATE_PAUSED) != 0) == paused;
    };
    if (!settled())
        [[TPVirtualPad sharedPad] holdButton:SDL_GAMEPAD_BUTTON_START until:settled timeout:2.0];
}

- (void)refreshMenu {
    NSString *version = [NSBundle.mainBundle objectForInfoDictionaryKey:@"CFBundleShortVersionString"];
    _menuButton.menu = [UIMenu menuWithTitle:[NSString stringWithFormat:@"TheftPad · %@", version]
                                    children:[self menuElements]];
}

- (UIAction *)toggleTitled:(NSString *)title symbol:(NSString *)symbol on:(BOOL)on
                    change:(void (^)(BOOL on))change {
    __weak TPGameOverlay *weakSelf = self;
    UIAction *action = [UIAction actionWithTitle:title image:[UIImage systemImageNamed:symbol] identifier:nil
                                         handler:^(__kindof UIAction *a) {
        (void)a;
        change(!on);
        [weakSelf refreshMenu];
        [weakSelf syncSettingsPanel];
        [weakSelf setNeedsLayout];
    }];
    action.state = on ? UIMenuElementStateOn : UIMenuElementStateOff;
    return action;
}

- (NSArray<UIMenuElement *> *)menuElements {
    __weak TPGameOverlay *weakSelf = self;
    TPSettings *settings = TPSettings.sharedSettings;
    NSMutableArray<UIMenuElement *> *elements = [NSMutableArray array];
    if (_gameState & REG2_STATE_IN_GAME) {
        [elements addObject:[UIAction actionWithTitle:@"Resume Game"
                                                image:[UIImage systemImageNamed:@"play.fill"]
                                           identifier:nil handler:^(__kindof UIAction *action) {
            (void)action;
            [weakSelf setGamePaused:NO];
        }]];
    }
    [elements addObject:[UIMenu menuWithTitle:@"Controls"
                                        image:[UIImage systemImageNamed:@"gamecontroller"]
                                   identifier:nil options:0 children:@[
        [UIAction actionWithTitle:@"Touch Control Settings…"
                            image:[UIImage systemImageNamed:@"hand.draw"]
                       identifier:nil handler:^(__kindof UIAction *action) {
            (void)action;
            [weakSelf toggleSettingsPanel];
        }],
        [self toggleTitled:@"Aim Stick" symbol:@"scope" on:settings.aimStick change:^(BOOL on) {
            TPSettings.sharedSettings.aimStick = on;
        }],
        [self toggleTitled:@"Floating Move Stick" symbol:@"hand.point.up.left" on:settings.floatingMoveStick
                    change:^(BOOL on) {
            TPSettings.sharedSettings.floatingMoveStick = on;
        }],
        [self toggleTitled:@"Left-Handed Layout" symbol:@"arrow.left.and.right" on:settings.leftHanded
                    change:^(BOOL on) {
            TPSettings.sharedSettings.leftHanded = on;
        }],
        [self toggleTitled:@"Hide Touch Controls With a Controller" symbol:@"eye.slash"
                        on:settings.hideTouchControlsWhenControllerConnected change:^(BOOL on) {
            TPSettings.sharedSettings.hideTouchControlsWhenControllerConnected = on;
            [weakSelf applyControllerVisibility];
        }],
    ]]];
    [elements addObject:[UIMenu menuWithTitle:@"Game Data & Saves"
                                        image:[UIImage systemImageNamed:@"internaldrive"]
                                   identifier:nil options:0 children:@[
        [UIAction actionWithTitle:@"Import or Reimport Game Data…"
                            image:[UIImage systemImageNamed:@"arrow.triangle.2.circlepath"]
                       identifier:nil handler:^(__kindof UIAction *action) {
            (void)action;
            [weakSelf.delegate gameOverlayRequestsGameDataImport:weakSelf];
        }],
        [UIAction actionWithTitle:@"Import from TheftPad Folder"
                            image:[UIImage systemImageNamed:@"folder"]
                       identifier:nil handler:^(__kindof UIAction *action) {
            (void)action;
            [weakSelf.delegate gameOverlayRequestsGameDataFolderImport:weakSelf];
        }],
        [UIAction actionWithTitle:@"Back Up Saves to Files"
                            image:[UIImage systemImageNamed:@"square.and.arrow.down.on.square"]
                       identifier:nil handler:^(__kindof UIAction *action) {
            (void)action;
            [weakSelf.delegate gameOverlayRequestsSaveBackup:weakSelf];
        }],
        [UIAction actionWithTitle:@"Remove Stored Game Data"
                            image:[UIImage systemImageNamed:@"trash"]
                       identifier:nil handler:^(__kindof UIAction *action) {
            (void)action;
            [weakSelf.delegate gameOverlayRequestsGameDataRemoval:weakSelf];
        }],
    ]]];
    [elements addObject:[UIMenu menuWithTitle:@"Help & About"
                                        image:[UIImage systemImageNamed:@"questionmark.circle"]
                                   identifier:nil options:0 children:@[
        [UIAction actionWithTitle:@"Share Diagnostic Log…"
                            image:[UIImage systemImageNamed:@"doc.text.magnifyingglass"]
                       identifier:nil handler:^(__kindof UIAction *action) {
            (void)action;
            [weakSelf.delegate gameOverlayRequestsDiagnosticLog:weakSelf];
        }],
        [UIAction actionWithTitle:@"About TheftPad"
                            image:[UIImage systemImageNamed:@"info.circle"]
                       identifier:nil handler:^(__kindof UIAction *action) {
            (void)action;
            [weakSelf.delegate gameOverlayRequestsAbout:weakSelf];
        }],
    ]]];
    return elements;
}

#pragma mark - Controls

- (void)buildTouchControls {
    _buttons = [NSMutableArray array];
    _editGestures = [NSMutableArray array];

    _moveStick = [self makeStickWithIdentifier:@"move" label:@"Move stick"
                                          axisX:SDL_GAMEPAD_AXIS_LEFTX axisY:SDL_GAMEPAD_AXIS_LEFTY];
    [_moveStick applyBaseColor:[UIColor colorWithWhite:0.13 alpha:0.86]
                    thumbColor:[UIColor colorWithWhite:0.58 alpha:0.94]];
    _aimStick = [self makeStickWithIdentifier:@"aim" label:@"Aim stick"
                                         axisX:SDL_GAMEPAD_AXIS_RIGHTX axisY:SDL_GAMEPAD_AXIS_RIGHTY];
    [_aimStick applyBaseColor:[UIColor colorWithRed:0.91 green:0.66 blue:0.08 alpha:0.90]
                   thumbColor:[UIColor colorWithRed:1.00 green:0.84 blue:0.25 alpha:0.98]];

    // MeleePad's slots and palette: A green and large, B red, X and Y light,
    // Z purple, the L, R and START pills dark. GTA2's actions take the slots
    // whose role on a pad they share: FIRE on A, JUMP on B, ENTER on X, HORN
    // on Y, BRAKE on Z, the weapons on L and R, PAUSE on START. In a vehicle
    // the R slot is the accelerator, SunPad's pressure slider for R.
    UIColor *green = [UIColor colorWithRed:0.08 green:0.56 blue:0.29 alpha:0.92];
    UIColor *red = [UIColor colorWithRed:0.78 green:0.10 blue:0.13 alpha:0.92];
    UIColor *light = [UIColor colorWithWhite:0.72 alpha:0.92];
    UIColor *purple = [UIColor colorWithRed:0.38 green:0.18 blue:0.58 alpha:0.94];
    UIColor *shoulder = [UIColor colorWithWhite:0.22 alpha:0.88];
    UIColor *start = [UIColor colorWithWhite:0.28 alpha:0.92];
    [self addButton:@"fire" label:@"Fire" button:SDL_GAMEPAD_BUTTON_SOUTH fill:green contexts:TPContextAlways];
    [self addButton:@"jump" label:@"Jump" button:SDL_GAMEPAD_BUTTON_EAST fill:red contexts:TPContextAlways];
    [self addButton:@"enter" label:@"Enter vehicle" button:SDL_GAMEPAD_BUTTON_NORTH fill:light
           contexts:TPContextGame];
    [self addButton:@"horn" label:@"Horn" button:SDL_GAMEPAD_BUTTON_WEST fill:light contexts:TPContextGame];
    [self addButton:@"prev" label:@"Previous weapon" button:SDL_GAMEPAD_BUTTON_LEFT_SHOULDER fill:shoulder
           contexts:TPContextGame];
    [self addButton:@"next" label:@"Next weapon" button:SDL_GAMEPAD_BUTTON_RIGHT_SHOULDER fill:shoulder
           contexts:TPContextOnFoot];
    [self addButton:@"pause" label:@"Pause" button:SDL_GAMEPAD_BUTTON_START fill:start contexts:TPContextGame];
    [self addButton:@"brake" label:@"Brake" button:SDL_GAMEPAD_BUTTON_INVALID fill:purple contexts:TPContextDriving];
    [self buttonWithIdentifier:@"brake"].triggerAxis = SDL_GAMEPAD_AXIS_LEFT_TRIGGER;
    [self buttonWithIdentifier:@"prev"].symbolNames = @[@"chevron.left.2"];
    [self buttonWithIdentifier:@"next"].symbolNames = @[@"chevron.right.2"];
    [self buttonWithIdentifier:@"pause"].symbolNames = @[@"pause.fill"];
    [self buttonWithIdentifier:@"horn"].symbolNames = @[@"speaker.wave.2.fill"];
    [self buttonWithIdentifier:@"brake"].symbolNames = @[@"pedal.brake.fill", @"minus.circle.fill"];

    TPTriggerButton *gas = [TPTriggerButton buttonWithType:UIButtonTypeSystem];
    gas.gamepadButton = SDL_GAMEPAD_BUTTON_INVALID;
    [self configureButton:gas identifier:@"gas" label:@"Accelerator" fill:shoulder contexts:TPContextDriving];
    gas.triggerAxis = SDL_GAMEPAD_AXIS_RIGHT_TRIGGER;
    gas.symbolNames = @[@"pedal.accelerator.fill", @"plus.circle.fill"];
    __weak TPGameOverlay *weakSelf = self;
    gas.pressureChanged = ^(float pressure) {
        [weakSelf triggerChanged:SDL_GAMEPAD_AXIS_RIGHT_TRIGGER value:pressure];
    };
}

- (TPStickView *)makeStickWithIdentifier:(NSString *)identifier label:(NSString *)label
                                   axisX:(SDL_GamepadAxis)axisX axisY:(SDL_GamepadAxis)axisY {
    TPStickView *stick = [[TPStickView alloc] initWithFrame:CGRectMake(0, 0, 128, 128)];
    stick.accessibilityIdentifier = identifier;
    stick.accessibilityLabel = label;
    stick.isAccessibilityElement = YES;
    __weak TPGameOverlay *weakSelf = self;
    stick.valueChanged = ^(float x, float y) {
        [weakSelf stickChangedAxisX:axisX y:axisY valueX:x valueY:y];
    };
    [self addSubview:stick];
    [self addEditGesturesToControl:stick];
    return stick;
}

- (void)addButton:(NSString *)identifier label:(NSString *)label button:(SDL_GamepadButton)gamepadButton
             fill:(UIColor *)fill contexts:(TPControlContext)contexts {
    TPGameButton *button = [TPGameButton buttonWithType:UIButtonTypeSystem];
    button.gamepadButton = gamepadButton;
    [self configureButton:button identifier:identifier label:label fill:fill contexts:contexts];
    [button addTarget:self action:@selector(buttonDown:) forControlEvents:UIControlEventTouchDown];
    [button addTarget:self action:@selector(buttonUp:)
     forControlEvents:UIControlEventTouchUpInside | UIControlEventTouchUpOutside | UIControlEventTouchCancel];
}

- (void)configureButton:(TPGameButton *)button identifier:(NSString *)identifier label:(NSString *)label
                   fill:(UIColor *)fill contexts:(TPControlContext)contexts {
    button.triggerAxis = SDL_GAMEPAD_AXIS_INVALID;
    button.contexts = contexts;
    CGFloat white = 0.0;
    BOOL lightFill = [fill getWhite:&white alpha:NULL] && white > 0.5;
    button.tintColor = lightFill ? [UIColor colorWithWhite:0.12 alpha:1.0] : UIColor.whiteColor;
    button.backgroundColor = fill;
    button.layer.borderWidth = 2.0;
    button.layer.borderColor = [UIColor colorWithWhite:1.0 alpha:0.36].CGColor;
    button.accessibilityIdentifier = identifier;
    button.accessibilityLabel = label;
    [_buttons addObject:button];
    [self addSubview:button];
    [self addEditGesturesToControl:button];
}

- (TPGameButton *)buttonWithIdentifier:(NSString *)identifier {
    for (TPGameButton *button in _buttons) {
        if ([button.accessibilityIdentifier isEqualToString:identifier])
            return button;
    }
    return nil;
}

- (void)stickChangedAxisX:(SDL_GamepadAxis)axisX y:(SDL_GamepadAxis)axisY valueX:(float)x valueY:(float)y {
    if (_editingLayout)
        return;
    [[TPVirtualPad sharedPad] setAxis:axisX value:x];
    [[TPVirtualPad sharedPad] setAxis:axisY value:y];
}

- (void)triggerChanged:(SDL_GamepadAxis)axis value:(float)value {
    if (!_editingLayout)
        [[TPVirtualPad sharedPad] setAxis:axis value:value];
}

- (void)buttonDown:(TPGameButton *)button {
    if (_editingLayout)
        return;
    button.transform = CGAffineTransformMakeScale(0.92, 0.92);
    [_pressFeedback impactOccurred];
    if (button.triggerAxis != SDL_GAMEPAD_AXIS_INVALID)
        [[TPVirtualPad sharedPad] setAxis:button.triggerAxis value:1.0f];
    else
        [[TPVirtualPad sharedPad] setButton:button.gamepadButton down:YES];
}

- (void)buttonUp:(TPGameButton *)button {
    button.transform = CGAffineTransformIdentity;
    if (_editingLayout)
        return;
    if (button.triggerAxis != SDL_GAMEPAD_AXIS_INVALID)
        [[TPVirtualPad sharedPad] setAxis:button.triggerAxis value:0.0f];
    else
        [[TPVirtualPad sharedPad] setButton:button.gamepadButton down:NO];
}

- (void)clearTouchInput {
    for (TPGameButton *button in _buttons) {
        button.transform = CGAffineTransformIdentity;
        if ([button isKindOfClass:TPTriggerButton.class])
            [(TPTriggerButton *)button resetState];
    }
    [_moveStick reset];
    [_aimStick reset];
    [[TPVirtualPad sharedPad] releaseAll];
}

#pragma mark - Game state

- (void)updateForGameState:(int)state {
    if (state == _gameState)
        return;
    int shown = REG2_STATE_IN_GAME | REG2_STATE_DRIVING | REG2_STATE_FRONTEND | REG2_STATE_AIMS;
    if ((state & shown) == (_gameState & shown)) {
        _gameState = state;
        return;
    }
    [UIView animateWithDuration:0.15 animations:^{
        [self applyContextForState:state];
    }];
}

/* Symbols follow what the buttons do in reG2: menu keys in the start menu,
 * vehicle actions while driving. VoiceOver reads the same actions. */
- (void)applyContextForState:(int)state {
    BOOL gameChanged = (state & REG2_STATE_IN_GAME) != (_gameState & REG2_STATE_IN_GAME);
    _gameState = state;
    if (gameChanged && _menuButton != nil)
        [self refreshMenu];
    BOOL driving = (state & REG2_STATE_DRIVING) != 0;
    BOOL menus = !(state & REG2_STATE_IN_GAME);
    [self setButton:@"fire" symbols:menus ? @[@"checkmark"] : @[@"scope"] label:menus ? @"OK" : @"Fire"];
    [self setButton:@"jump"
            symbols:menus ? @[@"arrow.uturn.backward"] : driving ? @[@"parkingsign"] : @[@"arrow.up"]
              label:menus ? @"Back" : driving ? @"Handbrake" : @"Jump"];
    [self setButton:@"enter" symbols:driving ? @[@"figure.walk"] : @[@"car.fill"]
              label:driving ? @"Exit vehicle" : @"Enter vehicle"];
    [self updateControlAppearance];
}

- (void)setButton:(NSString *)identifier symbols:(NSArray<NSString *> *)symbols label:(NSString *)label {
    TPGameButton *button = [self buttonWithIdentifier:identifier];
    button.symbolNames = symbols;
    button.accessibilityLabel = label;
}

- (TPControlContext)currentContext {
    if (!(_gameState & REG2_STATE_IN_GAME))
        return TPContextFrontend;
    return (_gameState & REG2_STATE_DRIVING) ? TPContextDriving : TPContextOnFoot;
}

/* The aiming stick serves only TWIN STICK (reG2's CONTROLS), or the player's
 * choice in the three-dot menu. */
- (BOOL)aimStickWanted {
    return (_gameState & REG2_STATE_IN_GAME) &&
           ((_gameState & REG2_STATE_AIMS) || TPSettings.sharedSettings.aimStick);
}

- (BOOL)controlVisibleInContext:(UIView *)control {
    if (control == _aimStick)
        return _editingLayout || [self aimStickWanted];
    if (![control isKindOfClass:TPGameButton.class])
        return YES;
    // The editor shows the layout of the moment, on foot from the start menu:
    // the accelerator and the next weapon share the R slot.
    TPControlContext context = [self currentContext];
    if (_editingLayout && context == TPContextFrontend)
        context = TPContextOnFoot;
    return (((TPGameButton *)control).contexts & context) != 0;
}

#pragma mark - Layout

static CGRect TPFrameAtNormalizedCenter(CGRect safe, CGFloat x, CGFloat y, CGFloat width, CGFloat height) {
    return CGRectMake(CGRectGetMinX(safe) + x * safe.size.width - width * 0.5,
                      CGRectGetMinY(safe) + y * safe.size.height - height * 0.5, width, height);
}

/* MeleePad's layout (MeleePadGameOverlay.mm): its sizes, and its default
 * centres as fractions of the safe area, for iPad and iPhone. On iPhone
 * MeleePad puts L and START at the top left, where GTA2 draws its respect
 * bars; TheftPad moves them above the move stick. */
- (void)layoutSubviews {
    [super layoutSubviews];
    CGRect safe = TPSafeArea(self);
    BOOL pad = self.traitCollection.userInterfaceIdiom == UIUserInterfaceIdiomPad && safe.size.width >= 1000.0;
    BOOL phone = self.traitCollection.userInterfaceIdiom == UIUserInterfaceIdiomPhone;
    CGFloat baseScale = pad ? 1.0 : std::min<CGFloat>(1.0, std::min(safe.size.width / 800.0, safe.size.height / 380.0));
    CGFloat controlScale = TPSettings.sharedSettings.controlSizeScale;
    CGFloat scale = baseScale * controlScale;
    CGFloat margin = pad ? 34.0 : std::max<CGFloat>(8.0, 18.0 * baseScale);
    CGFloat stick = (pad ? 172.0 : 126.0 * baseScale) * controlScale;
    CGFloat camera = (pad ? 112.0 : 86.0 * baseScale) * controlScale;
    // MeleePad's small buttons, kept at Apple's 44 pt minimum on short iPhones.
    CGFloat small = std::max<CGFloat>(44.0, (pad ? 62.0 : 46.0 * baseScale) * controlScale);
    CGFloat medium = (pad ? 76.0 : 58.0 * baseScale) * controlScale;
    CGFloat large = (pad ? 104.0 : 78.0 * baseScale) * controlScale;
    CGFloat shoulderWidth = (pad ? 132.0 : 94.0 * baseScale) * controlScale;
    CGFloat startWidth = (pad ? 116.0 : 92.0 * baseScale) * controlScale;
    // SunPad's R: a longer pressure slider.
    CGFloat gasWidth = shoulderWidth + 2.0 * small + 24.0 * scale;

    _moveStick.floating = TPSettings.sharedSettings.floatingMoveStick && !_editingLayout;
    CGRect move = pad ? TPFrameAtNormalizedCenter(safe, 0.1310395315, 0.7905894519, stick, stick)
                      : TPFrameAtNormalizedCenter(safe, 0.1234722222, 0.7803490991, stick, stick);
    CGRect aim = pad ? TPFrameAtNormalizedCenter(safe, 0.9062957540, 0.8583247156, camera, camera)
                     : TPFrameAtNormalizedCenter(safe, 0.9233055556, 0.8130067568, camera, camera);
    CGRect fire = pad ? TPFrameAtNormalizedCenter(safe, 0.8916544656, 0.7409513961, large, large)
                      : CGRectMake(CGRectGetMaxX(safe) - margin - large,
                                   CGRectGetMaxY(safe) - margin - camera - large - 18.0 * scale, large, large);
    CGRect jump = pad ? TPFrameAtNormalizedCenter(safe, 0.8360175695, 0.8092037229, medium, medium)
                      : TPFrameAtNormalizedCenter(safe, 0.8398611111, 0.6898648649, medium, medium);
    CGRect enter = pad ? TPFrameAtNormalizedCenter(safe, 0.9593704246, 0.7156153051, small, small)
                       : TPFrameAtNormalizedCenter(safe, 0.9034166667, 0.4258445946, small, small);
    CGRect horn = pad ? TPFrameAtNormalizedCenter(safe, 0.9542459736, 0.7869700103, small, small)
                      : TPFrameAtNormalizedCenter(safe, 0.8452500000, 0.5268581081, small, small);
    CGRect prev = pad || !phone ? TPFrameAtNormalizedCenter(safe, 0.1281112738, 0.6633919338, shoulderWidth, small)
                                : TPFrameAtNormalizedCenter(safe, 0.1234722222, 0.4700000000, shoulderWidth, small);
    CGPoint r = pad ? CGPointMake(0.8960468521, 0.6478800414) : CGPointMake(0.8687500000, 0.2729166667);
    CGRect next = TPFrameAtNormalizedCenter(safe, r.x, r.y, shoulderWidth, small);
    // In a vehicle the pedals take the bottom right, where the aim stick
    // rests and the right thumb falls: the accelerator ends at the screen's
    // edge, the brake beside it.
    CGRect gas = CGRectMake(CGRectGetMaxX(aim) - gasWidth, CGRectGetMaxY(safe) - margin * 0.5 - small,
                            gasWidth, small);
    CGRect brake = CGRectMake(CGRectGetMinX(gas) - 12.0 * scale - small, CGRectGetMinY(gas), small, small);
    CGRect pause = pad || !phone ? TPFrameAtNormalizedCenter(safe, 0.8967789165, 0.5780765253, startWidth, small)
                                 : TPFrameAtNormalizedCenter(safe, 0.1234722222, 0.3100000000, startWidth, small);
    [self place:_moveStick frame:move];
    [self place:_aimStick frame:aim];
    [self place:[self buttonWithIdentifier:@"fire"] frame:fire];
    [self place:[self buttonWithIdentifier:@"jump"] frame:jump];
    [self place:[self buttonWithIdentifier:@"enter"] frame:enter];
    [self place:[self buttonWithIdentifier:@"horn"] frame:horn];
    [self place:[self buttonWithIdentifier:@"brake"] frame:brake];
    [self place:[self buttonWithIdentifier:@"prev"] frame:prev];
    [self place:[self buttonWithIdentifier:@"next"] frame:next];
    [self place:[self buttonWithIdentifier:@"gas"] frame:gas];
    [self place:[self buttonWithIdentifier:@"pause"] frame:pause];

    CGFloat menuSide = 40.0;
    CGFloat menuInset = 12.0;
    _menuButton.frame = CGRectMake(CGRectGetMaxX(safe) - menuSide - menuInset, CGRectGetMinY(safe) + menuInset,
                                   menuSide, menuSide);
    // Beside the menu button, as tall as its rows (the 50-point header and
    // the stack's 8-point margins) or the screen allows: on an iPhone in
    // landscape every row still fits or scrolls.
    CGFloat panelWidth = MIN(380.0, CGRectGetWidth(safe) - menuSide - 3.0 * menuInset);
    CGFloat rowsHeight = [_settingsStack systemLayoutSizeFittingSize:CGSizeMake(panelWidth - 32.0, 0)
                                       withHorizontalFittingPriority:UILayoutPriorityRequired
                                             verticalFittingPriority:UILayoutPriorityFittingSizeLevel].height;
    CGFloat panelHeight = MIN(50.0 + rowsHeight + 16.0, CGRectGetHeight(safe) - 2.0 * menuInset);
    _settingsPanel.frame = CGRectMake(CGRectGetMaxX(safe) - menuSide - 2.0 * menuInset - panelWidth,
                                      CGRectGetMinY(safe) + menuInset, panelWidth, panelHeight);
    CGFloat editorWidth = MIN(560.0, CGRectGetWidth(safe) - 24.0);
    // At the top centre, clear of every control's default place.
    _editorBar.frame = CGRectMake(CGRectGetMidX(safe) - editorWidth * 0.5, CGRectGetMinY(safe) + 12.0,
                                  editorWidth, 60.0);
    [self updateControlAppearance];
    [self bringSubviewToFront:_settingsPanel];
    [self bringSubviewToFront:_editorBar];
    [self bringSubviewToFront:_menuButton];
}

/* The saved centre, else the default, mirrored for left-handed play, at the
 * control's own size. */
- (void)place:(UIView *)control frame:(CGRect)defaultFrame {
    NSString *identifier = control.accessibilityIdentifier;
    CGFloat individualScale = [TPSettings.sharedSettings sizeScaleForControl:identifier];
    control.bounds = CGRectMake(0, 0, defaultFrame.size.width * individualScale,
                                defaultFrame.size.height * individualScale);
    CGRect safe = TPSafeArea(self);
    CGPoint center = CGPointMake(CGRectGetMidX(defaultFrame), CGRectGetMidY(defaultFrame));
    NSValue *saved = [TPSettings.sharedSettings savedCenterForControl:identifier];
    if (saved != nil) {
        center = CGPointMake(CGRectGetMinX(safe) + saved.CGPointValue.x * safe.size.width,
                             CGRectGetMinY(safe) + saved.CGPointValue.y * safe.size.height);
    }
    if (TPSettings.sharedSettings.leftHanded)
        center.x = CGRectGetMinX(safe) + CGRectGetMaxX(safe) - center.x;
    control.center = [self clampedCenter:center forControl:control];
}

- (CGPoint)clampedCenter:(CGPoint)center forControl:(UIView *)control {
    CGRect safe = TPSafeArea(self);
    CGFloat halfWidth = MIN(control.bounds.size.width * 0.5, safe.size.width * 0.5);
    CGFloat halfHeight = MIN(control.bounds.size.height * 0.5, safe.size.height * 0.5);
    return CGPointMake(std::clamp(center.x, CGRectGetMinX(safe) + halfWidth, CGRectGetMaxX(safe) - halfWidth),
                       std::clamp(center.y, CGRectGetMinY(safe) + halfHeight, CGRectGetMaxY(safe) - halfHeight));
}

#pragma mark - Settings panel (SunPad's)

- (void)buildSettingsPanel {
    _settingsPanel = [UIView new];
    _settingsPanel.backgroundColor = [UIColor colorWithWhite:0.035 alpha:0.94];
    _settingsPanel.layer.cornerRadius = 16.0;
    _settingsPanel.layer.borderWidth = 1.0;
    _settingsPanel.layer.borderColor = [UIColor colorWithWhite:1.0 alpha:0.22].CGColor;
    _settingsPanel.hidden = YES;
    _settingsPanel.accessibilityIdentifier = @"TouchControlSettings";
    [self addSubview:_settingsPanel];

    UILabel *title = [UILabel new];
    title.text = @"Touch Control Settings";
    title.textColor = UIColor.whiteColor;
    title.font = [UIFont systemFontOfSize:18.0 weight:UIFontWeightBold];

    UIButton *close = [UIButton buttonWithType:UIButtonTypeCustom];
    UIImageSymbolConfiguration *closeSymbol =
        [UIImageSymbolConfiguration configurationWithPointSize:16.0 weight:UIImageSymbolWeightBold];
    [close setImage:[UIImage systemImageNamed:@"xmark" withConfiguration:closeSymbol] forState:UIControlStateNormal];
    close.tintColor = UIColor.whiteColor;
    close.backgroundColor = [UIColor colorWithWhite:1.0 alpha:0.14];
    close.layer.cornerRadius = 16.0;
    close.accessibilityLabel = @"Close touch control settings";
    [close addTarget:self action:@selector(closeSettingsPanel) forControlEvents:UIControlEventTouchUpInside];

    UIStackView *header = [[UIStackView alloc] initWithArrangedSubviews:@[title, close]];
    header.translatesAutoresizingMaskIntoConstraints = NO;
    header.alignment = UIStackViewAlignmentCenter;
    header.spacing = 12.0;
    [_settingsPanel addSubview:header];

    TPSettings *settings = TPSettings.sharedSettings;
    _opacitySlider = [self sliderFrom:0.25 to:1.0 value:settings.controlOpacity label:@"Control opacity"
                               action:@selector(opacityChanged:)];
    _sizeSlider = [self sliderFrom:0.70 to:1.35 value:settings.controlSizeScale label:@"Control size"
                            action:@selector(sizeChanged:)];
    _selectedSizeSlider = [self sliderFrom:0.60 to:1.75 value:1.0 label:@"Selected control size"
                                    action:@selector(selectedSizeChanged:)];
    _selectedSizeSlider.enabled = NO;
    _floatingSwitch = [self switchOn:settings.floatingMoveStick label:@"Floating move stick"
                              action:@selector(floatingChanged:)];
    _aimStickSwitch = [self switchOn:settings.aimStick label:@"Aim stick" action:@selector(aimStickChanged:)];
    _leftHandedSwitch = [self switchOn:settings.leftHanded label:@"Left-handed layout"
                                action:@selector(leftHandedChanged:)];
    _hideControlsSwitch = [self switchOn:settings.hideTouchControlsWhenControllerConnected
                                   label:@"Auto-hide with controller" action:@selector(hideChanged:)];
    _editLayoutSwitch = [self switchOn:NO label:@"Move controls" action:@selector(editLayoutChanged:)];

    UIButton *reset = [UIButton buttonWithType:UIButtonTypeSystem];
    [reset setTitle:@"Reset This Device Layout" forState:UIControlStateNormal];
    [reset setTitleColor:UIColor.whiteColor forState:UIControlStateNormal];
    reset.titleLabel.font = [UIFont systemFontOfSize:15.0 weight:UIFontWeightSemibold];
    reset.backgroundColor = [UIColor colorWithWhite:0.18 alpha:0.88];
    reset.layer.cornerRadius = 10.0;
    [reset addTarget:self action:@selector(confirmResetLayout) forControlEvents:UIControlEventTouchUpInside];

    _settingsStack = [[UIStackView alloc] initWithArrangedSubviews:@[
        [self settingsRowWithTitle:@"Opacity" control:_opacitySlider],
        [self settingsRowWithTitle:@"All sizes" control:_sizeSlider],
        [self settingsRowWithTitle:@"Floating move stick" control:_floatingSwitch],
        [self settingsRowWithTitle:@"Aim stick" control:_aimStickSwitch],
        [self settingsRowWithTitle:@"Left-handed" control:_leftHandedSwitch],
        [self settingsRowWithTitle:@"Auto-hide with controller" control:_hideControlsSwitch],
        [self settingsRowWithTitle:@"Move controls" control:_editLayoutSwitch],
        reset,
    ]];
    UIStackView *stack = _settingsStack;
    stack.translatesAutoresizingMaskIntoConstraints = NO;
    stack.axis = UILayoutConstraintAxisVertical;
    stack.spacing = 6.0;

    UIScrollView *scroll = [UIScrollView new];
    scroll.translatesAutoresizingMaskIntoConstraints = NO;
    // Switches and sliders answer at once instead of waiting to see whether
    // the touch scrolls.
    scroll.delaysContentTouches = NO;
    [_settingsPanel addSubview:scroll];
    [scroll addSubview:stack];
    [NSLayoutConstraint activateConstraints:@[
        [header.leadingAnchor constraintEqualToAnchor:_settingsPanel.leadingAnchor constant:16.0],
        [header.trailingAnchor constraintEqualToAnchor:_settingsPanel.trailingAnchor constant:-12.0],
        [header.topAnchor constraintEqualToAnchor:_settingsPanel.topAnchor constant:8.0],
        [header.heightAnchor constraintEqualToConstant:40.0],
        [close.widthAnchor constraintEqualToConstant:32.0],
        [close.heightAnchor constraintEqualToConstant:32.0],
        [scroll.leadingAnchor constraintEqualToAnchor:_settingsPanel.leadingAnchor],
        [scroll.trailingAnchor constraintEqualToAnchor:_settingsPanel.trailingAnchor],
        [scroll.topAnchor constraintEqualToAnchor:header.bottomAnchor constant:2.0],
        [scroll.bottomAnchor constraintEqualToAnchor:_settingsPanel.bottomAnchor],
        [stack.leadingAnchor constraintEqualToAnchor:scroll.contentLayoutGuide.leadingAnchor constant:16.0],
        [stack.trailingAnchor constraintEqualToAnchor:scroll.contentLayoutGuide.trailingAnchor constant:-16.0],
        [stack.topAnchor constraintEqualToAnchor:scroll.contentLayoutGuide.topAnchor constant:8.0],
        [stack.bottomAnchor constraintEqualToAnchor:scroll.contentLayoutGuide.bottomAnchor constant:-8.0],
        [stack.widthAnchor constraintEqualToAnchor:scroll.frameLayoutGuide.widthAnchor constant:-32.0],
        [reset.heightAnchor constraintEqualToConstant:40.0],
    ]];

    _editorBar = [TPPassThroughView new];
    _editorBar.backgroundColor = [UIColor colorWithWhite:0.035 alpha:0.95];
    _editorBar.layer.cornerRadius = 16.0;
    _editorBar.layer.borderWidth = 1.0;
    _editorBar.layer.borderColor = [UIColor colorWithRed:1.0 green:0.78 blue:0.20 alpha:0.95].CGColor;
    _editorBar.hidden = YES;
    [self addSubview:_editorBar];

    _editorHintLabel = [UILabel new];
    _editorHintLabel.text = @"Drag controls • tap one to resize";
    _editorHintLabel.textColor = UIColor.whiteColor;
    _editorHintLabel.font = [UIFont systemFontOfSize:14.0 weight:UIFontWeightSemibold];
    _editorHintLabel.adjustsFontSizeToFitWidth = YES;
    _editorHintLabel.minimumScaleFactor = 0.75;

    UIButton *done = [UIButton buttonWithType:UIButtonTypeSystem];
    [done setTitle:@"Done" forState:UIControlStateNormal];
    [done setTitleColor:UIColor.whiteColor forState:UIControlStateNormal];
    done.titleLabel.font = [UIFont systemFontOfSize:15.0 weight:UIFontWeightBold];
    done.backgroundColor = [UIColor colorWithRed:0.12 green:0.48 blue:0.82 alpha:1.0];
    done.layer.cornerRadius = 10.0;
    done.accessibilityLabel = @"Finish moving touch controls";
    [done addTarget:self action:@selector(finishLayoutEditing) forControlEvents:UIControlEventTouchUpInside];

    UIStackView *editorStack =
        [[UIStackView alloc] initWithArrangedSubviews:@[_editorHintLabel, _selectedSizeSlider, done]];
    editorStack.translatesAutoresizingMaskIntoConstraints = NO;
    editorStack.alignment = UIStackViewAlignmentCenter;
    editorStack.spacing = 12.0;
    [_editorBar addSubview:editorStack];
    [_editorHintLabel setContentCompressionResistancePriority:UILayoutPriorityDefaultLow
                                                     forAxis:UILayoutConstraintAxisHorizontal];
    [NSLayoutConstraint activateConstraints:@[
        [editorStack.leadingAnchor constraintEqualToAnchor:_editorBar.leadingAnchor constant:14.0],
        [editorStack.trailingAnchor constraintEqualToAnchor:_editorBar.trailingAnchor constant:-10.0],
        [editorStack.topAnchor constraintEqualToAnchor:_editorBar.topAnchor constant:8.0],
        [editorStack.bottomAnchor constraintEqualToAnchor:_editorBar.bottomAnchor constant:-8.0],
        [_selectedSizeSlider.widthAnchor constraintGreaterThanOrEqualToConstant:150.0],
        [done.widthAnchor constraintEqualToConstant:68.0],
        [done.heightAnchor constraintEqualToConstant:40.0],
    ]];
}

- (UISlider *)sliderFrom:(float)minimum to:(float)maximum value:(float)value label:(NSString *)label
                  action:(SEL)action {
    UISlider *slider = [UISlider new];
    slider.minimumValue = minimum;
    slider.maximumValue = maximum;
    slider.value = value;
    slider.accessibilityLabel = label;
    [slider addTarget:self action:action forControlEvents:UIControlEventValueChanged];
    return slider;
}

- (UISwitch *)switchOn:(BOOL)on label:(NSString *)label action:(SEL)action {
    UISwitch *control = [UISwitch new];
    control.on = on;
    control.accessibilityLabel = label;
    [control addTarget:self action:action forControlEvents:UIControlEventValueChanged];
    return control;
}

- (UIView *)settingsRowWithTitle:(NSString *)title control:(UIView *)control {
    UILabel *label = [UILabel new];
    label.text = title;
    label.textColor = UIColor.whiteColor;
    label.font = [UIFont systemFontOfSize:14.0 weight:UIFontWeightMedium];
    label.adjustsFontSizeToFitWidth = YES;
    label.minimumScaleFactor = 0.8;
    // Sliders take the row's free width; a switch keeps its own size at the
    // row's trailing edge, where its touch area is.
    BOOL fixedSize = [control isKindOfClass:UISwitch.class];
    [control setContentHuggingPriority:fixedSize ? UILayoutPriorityRequired : UILayoutPriorityDefaultLow
                               forAxis:UILayoutConstraintAxisHorizontal];
    [label setContentHuggingPriority:fixedSize ? UILayoutPriorityDefaultLow : UILayoutPriorityDefaultHigh
                             forAxis:UILayoutConstraintAxisHorizontal];
    UIStackView *row = [[UIStackView alloc] initWithArrangedSubviews:@[label, control]];
    row.spacing = 12.0;
    row.alignment = UIStackViewAlignmentCenter;
    return row;
}

- (void)syncSettingsPanel {
    TPSettings *settings = TPSettings.sharedSettings;
    _opacitySlider.value = settings.controlOpacity;
    _sizeSlider.value = settings.controlSizeScale;
    _floatingSwitch.on = settings.floatingMoveStick;
    _aimStickSwitch.on = settings.aimStick;
    _leftHandedSwitch.on = settings.leftHanded;
    _hideControlsSwitch.on = settings.hideTouchControlsWhenControllerConnected;
}

- (void)toggleSettingsPanel {
    if (_editingLayout)
        [self finishLayoutEditing];
    _settingsPanel.hidden = !_settingsPanel.hidden;
    if (!_settingsPanel.hidden) {
        [self syncSettingsPanel];
        [self bringSubviewToFront:_settingsPanel];
        [self bringSubviewToFront:_menuButton];
    }
}

- (void)closeSettingsPanel {
    _settingsPanel.hidden = YES;
    if (_editingLayout)
        [self finishLayoutEditing];
}

- (void)settingChanged {
    [self refreshMenu];
    [self setNeedsLayout];
}

- (void)opacityChanged:(UISlider *)slider {
    TPSettings.sharedSettings.controlOpacity = slider.value;
    [self setNeedsLayout];
}

- (void)sizeChanged:(UISlider *)slider {
    TPSettings.sharedSettings.controlSizeScale = slider.value;
    [self setNeedsLayout];
}

- (void)floatingChanged:(UISwitch *)control {
    TPSettings.sharedSettings.floatingMoveStick = control.on;
    [self settingChanged];
}

- (void)aimStickChanged:(UISwitch *)control {
    TPSettings.sharedSettings.aimStick = control.on;
    [self settingChanged];
}

- (void)hideChanged:(UISwitch *)control {
    TPSettings.sharedSettings.hideTouchControlsWhenControllerConnected = control.on;
    [self refreshMenu];
    [self applyControllerVisibility];
}

- (void)leftHandedChanged:(UISwitch *)control {
    TPSettings.sharedSettings.leftHanded = control.on;
    [self settingChanged];
}

- (void)editLayoutChanged:(UISwitch *)control {
    if (control.on)
        [self beginLayoutEditing];
    else
        [self endLayoutEditing];
}

- (void)finishLayoutEditing {
    _editLayoutSwitch.on = NO;
    [self endLayoutEditing];
}

- (void)confirmResetLayout {
    __weak TPGameOverlay *weakSelf = self;
    UIAlertController *alert = [UIAlertController
        alertControllerWithTitle:@"Reset Touch Control Layout?"
                         message:@"All control positions, sizes and the opacity on this kind of device return to their defaults."
                  preferredStyle:UIAlertControllerStyleAlert];
    [alert addAction:[UIAlertAction actionWithTitle:@"Cancel" style:UIAlertActionStyleCancel handler:nil]];
    [alert addAction:[UIAlertAction actionWithTitle:@"Reset" style:UIAlertActionStyleDestructive
                                            handler:^(UIAlertAction *action) {
        (void)action;
        [TPSettings.sharedSettings resetLayout];
        [weakSelf syncSettingsPanel];
        [weakSelf setNeedsLayout];
    }]];
    [self.window.rootViewController presentViewController:alert animated:YES completion:nil];
}

#pragma mark - Layout editing (drag + persist)

- (void)addEditGesturesToControl:(UIView *)control {
    UIPanGestureRecognizer *drag = [[UIPanGestureRecognizer alloc] initWithTarget:self action:@selector(controlDragged:)];
    drag.enabled = NO;
    drag.delegate = self;
    [control addGestureRecognizer:drag];
    [_editGestures addObject:drag];
    UITapGestureRecognizer *tap = [[UITapGestureRecognizer alloc] initWithTarget:self action:@selector(controlSelected:)];
    tap.enabled = NO;
    [control addGestureRecognizer:tap];
    [_editGestures addObject:tap];
}

- (NSArray<UIView *> *)gameplayControls {
    NSMutableArray<UIView *> *controls = [NSMutableArray arrayWithArray:_buttons];
    [controls addObject:_moveStick];
    [controls addObject:_aimStick];
    return controls;
}

- (void)updateControlAppearance {
    CGFloat alpha = _editingLayout ? 1.0 : TPSettings.sharedSettings.controlOpacity;
    for (UIView *control in [self gameplayControls]) {
        BOOL hidden = (_touchControlsHidden && !_editingLayout) || ![self controlVisibleInContext:control];
        control.hidden = hidden;
        control.userInteractionEnabled = !hidden;
        control.alpha = hidden ? 0.0 : alpha;
        if (![control isKindOfClass:TPGameButton.class])
            continue;
        UIColor *border = [UIColor colorWithWhite:1.0 alpha:0.36];
        CGFloat borderWidth = 2.0;
        if (_editingLayout) {
            border = control == _selectedControl ? [UIColor colorWithRed:0.20 green:0.78 blue:1.0 alpha:1.0]
                                                 : [UIColor colorWithRed:1.0 green:0.78 blue:0.20 alpha:0.95];
            borderWidth = control == _selectedControl ? 4.0 : 3.0;
        }
        control.layer.borderColor = border.CGColor;
        control.layer.borderWidth = borderWidth;
    }
}

- (void)beginLayoutEditing {
    [self clearTouchInput];
    _editingLayout = YES;
    _settingsPanel.hidden = YES;
    _editorBar.hidden = NO;
    _selectedControl = nil;
    _selectedSizeSlider.enabled = NO;
    _selectedSizeSlider.value = 1.0;
    _editorHintLabel.text = @"Drag controls • tap one to resize";
    for (UIGestureRecognizer *gesture in _editGestures)
        gesture.enabled = YES;
    [self setNeedsLayout];
}

- (void)endLayoutEditing {
    [self clearTouchInput];
    _editingLayout = NO;
    _editorBar.hidden = YES;
    for (UIGestureRecognizer *gesture in _editGestures)
        gesture.enabled = NO;
    _selectedControl = nil;
    _selectedSizeSlider.enabled = NO;
    [self applyControllerVisibility];
    [self setNeedsLayout];
}

- (void)controlDragged:(UIPanGestureRecognizer *)drag {
    if (!_editingLayout || drag.view == nil)
        return;
    UIView *control = drag.view;
    if (drag.state == UIGestureRecognizerStateBegan)
        [self selectControlForEditing:control];
    CGPoint translation = [drag translationInView:self];
    control.center = [self clampedCenter:CGPointMake(control.center.x + translation.x, control.center.y + translation.y)
                              forControl:control];
    [drag setTranslation:CGPointZero inView:self];
    if (drag.state != UIGestureRecognizerStateEnded && drag.state != UIGestureRecognizerStateCancelled)
        return;
    CGRect safe = TPSafeArea(self);
    if (safe.size.width <= 0.0 || safe.size.height <= 0.0)
        return;
    // Saved as the right-handed position: the left-handed layout mirrors it.
    CGFloat x = control.center.x;
    if (TPSettings.sharedSettings.leftHanded)
        x = CGRectGetMinX(safe) + CGRectGetMaxX(safe) - x;
    CGPoint normalized = CGPointMake((x - CGRectGetMinX(safe)) / safe.size.width,
                                     (control.center.y - CGRectGetMinY(safe)) / safe.size.height);
    [TPSettings.sharedSettings setSavedCenter:normalized forControl:control.accessibilityIdentifier];
}

- (void)controlSelected:(UITapGestureRecognizer *)tap {
    if (tap.state == UIGestureRecognizerStateEnded)
        [self selectControlForEditing:tap.view];
}

- (void)selectControlForEditing:(UIView *)control {
    if (!_editingLayout || control.accessibilityIdentifier.length == 0)
        return;
    _selectedControl = control;
    _selectedSizeSlider.value = [TPSettings.sharedSettings sizeScaleForControl:control.accessibilityIdentifier];
    _selectedSizeSlider.enabled = YES;
    _editorHintLabel.text = [NSString stringWithFormat:@"%@ size", control.accessibilityLabel];
    [self updateControlAppearance];
}

- (void)selectedSizeChanged:(UISlider *)slider {
    NSString *identifier = _selectedControl.accessibilityIdentifier;
    if (!_editingLayout || identifier.length == 0)
        return;
    [TPSettings.sharedSettings setSizeScale:slider.value forControl:identifier];
    [self setNeedsLayout];
}

#pragma mark - Controllers

- (void)applyControllerVisibility {
    BOOL controllerConnected = NO;
#if !TARGET_OS_SIMULATOR
    // Only real hardware hides the touch controls: the Simulator can report a
    // virtual controller that would hide them during testing.
    for (GCController *controller in GCController.controllers) {
        if (controller.extendedGamepad != nil) {
            controllerConnected = YES;
            break;
        }
    }
#endif
    BOOL hide = !_editingLayout && controllerConnected &&
                TPSettings.sharedSettings.hideTouchControlsWhenControllerConnected;
    if (controllerConnected)
        [self clearTouchInput];
    _touchControlsHidden = hide;
    [UIView animateWithDuration:0.25 animations:^{
        [self updateControlAppearance];
    }];
}

- (void)refreshControllerVisibility {
    [self applyControllerVisibility];
}

- (void)observeControllerConnection {
    [NSNotificationCenter.defaultCenter addObserver:self selector:@selector(applyControllerVisibility)
                                               name:GCControllerDidConnectNotification object:nil];
    [NSNotificationCenter.defaultCenter addObserver:self selector:@selector(applyControllerVisibility)
                                               name:GCControllerDidDisconnectNotification object:nil];
    [self applyControllerVisibility];
}

@end
