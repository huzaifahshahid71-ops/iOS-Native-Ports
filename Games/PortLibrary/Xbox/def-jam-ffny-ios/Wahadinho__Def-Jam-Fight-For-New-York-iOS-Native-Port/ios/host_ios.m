#import <UIKit/UIKit.h>
#import <QuartzCore/QuartzCore.h>
#include <TargetConditionals.h>
#include <SDL3/SDL.h>
#include <stdlib.h>
#include <unistd.h>
#include <math.h>

#import <objc/runtime.h>
static CFTimeInterval s_ios_launch_ts = 0;

@implementation UITextField (FFNYSuppressStartupKeyboard)
+ (void)load {
    s_ios_launch_ts = CACurrentMediaTime();
    Method orig = class_getInstanceMethod(self, @selector(becomeFirstResponder));
    Method swiz = class_getInstanceMethod(self, @selector(ffny_becomeFirstResponder));
    if (orig && swiz) method_exchangeImplementations(orig, swiz);
}
- (BOOL)ffny_becomeFirstResponder {
    if (CACurrentMediaTime() - s_ios_launch_ts < 3.0) {
        return NO;
    }
    return [self ffny_becomeFirstResponder];
}
@end


static SDL_Joystick *s_vpad = NULL;
static SDL_JoystickID s_vpad_id = 0;
static UIView *s_hud_container = nil;
static UIView *s_controls_layer = nil;
static BOOL s_hud_visible = YES;
static BOOL s_edit_mode = NO;
static UIWindow *s_target_uiwin = nil;
static NSMutableArray<UIView *> *s_editable_items = nil;

static NSString *HUDLayoutFilePath(void) {
    NSArray<NSString *> *paths = NSSearchPathForDirectoriesInDomains(NSDocumentDirectory, NSUserDomainMask, YES);
    return [paths.firstObject stringByAppendingPathComponent:@"hud_layout_v5.plist"];
}

static void SaveHUDLayout(void) {
    if (!s_editable_items) return;
    NSMutableDictionary *dict = [NSMutableDictionary dictionary];
    for (UIView *v in s_editable_items) {
        for (UIGestureRecognizer *gr in v.gestureRecognizers) gr.enabled = s_edit_mode;
        if (!v.accessibilityIdentifier) continue;
        CGFloat scale = hypot(v.transform.a, v.transform.b);
        if (scale < 0.4 || scale > 2.5) scale = 1.0;
        dict[v.accessibilityIdentifier] = @{ @"cx": @(v.center.x), @"cy": @(v.center.y), @"scale": @(scale) };
    }
    [dict writeToFile:HUDLayoutFilePath() atomically:YES];
}

static void RestoreHUDLayout(void) {
    NSDictionary *dict = [NSDictionary dictionaryWithContentsOfFile:HUDLayoutFilePath()];
    if (!dict || !s_editable_items) return;
    for (UIView *v in s_editable_items) {
        for (UIGestureRecognizer *gr in v.gestureRecognizers) gr.enabled = s_edit_mode;
        NSDictionary *item = dict[v.accessibilityIdentifier];
        if (item) {
            v.center = CGPointMake([item[@"cx"] doubleValue], [item[@"cy"] doubleValue]);
            CGFloat sc = [item[@"scale"] doubleValue];
            if (sc >= 0.5 && sc <= 2.2) { v.tag = (NSInteger)(sc * 100.0); v.transform = CGAffineTransformMakeScale(sc, sc); }
        }
    }
}

static UIBezierPath *BuildActionSilhouette(NSString *idKey, CGRect b)
{
    CGFloat w = b.size.width, h = b.size.height;
    UIBezierPath *p = [UIBezierPath bezierPath];

    if ([idKey isEqualToString:@"punch"]) {
        /* Clenched Fist silhouette */
        [p moveToPoint:CGPointMake(w*0.24, h*0.86)];
        [p addLineToPoint:CGPointMake(w*0.20, h*0.58)];
        [p addQuadCurveToPoint:CGPointMake(w*0.18, h*0.28) controlPoint:CGPointMake(w*0.12, h*0.42)];
        [p addQuadCurveToPoint:CGPointMake(w*0.36, h*0.16) controlPoint:CGPointMake(w*0.22, h*0.15)];
        [p addQuadCurveToPoint:CGPointMake(w*0.54, h*0.14) controlPoint:CGPointMake(w*0.45, h*0.11)];
        [p addQuadCurveToPoint:CGPointMake(w*0.72, h*0.18) controlPoint:CGPointMake(w*0.64, h*0.12)];
        [p addQuadCurveToPoint:CGPointMake(w*0.86, h*0.34) controlPoint:CGPointMake(w*0.84, h*0.20)];
        [p addQuadCurveToPoint:CGPointMake(w*0.84, h*0.62) controlPoint:CGPointMake(w*0.92, h*0.48)];
        [p addLineToPoint:CGPointMake(w*0.72, h*0.86)];
        [p closePath];
    } else if ([idKey isEqualToString:@"kick"]) {
        /* Kicking Leg & Sneaker silhouette */
        [p moveToPoint:CGPointMake(w*0.14, h*0.24)];
        [p addLineToPoint:CGPointMake(w*0.36, h*0.16)];
        [p addLineToPoint:CGPointMake(w*0.56, h*0.48)];
        [p addQuadCurveToPoint:CGPointMake(w*0.88, h*0.54) controlPoint:CGPointMake(w*0.76, h*0.44)];
        [p addQuadCurveToPoint:CGPointMake(w*0.90, h*0.78) controlPoint:CGPointMake(w*0.96, h*0.66)];
        [p addLineToPoint:CGPointMake(w*0.42, h*0.82)];
        [p addQuadCurveToPoint:CGPointMake(w*0.32, h*0.66) controlPoint:CGPointMake(w*0.32, h*0.80)];
        [p closePath];
    } else if ([idKey isEqualToString:@"grab"]) {
        /* Open Grabbing Hand / Claw silhouette */
        [p moveToPoint:CGPointMake(w*0.30, h*0.88)];
        [p addLineToPoint:CGPointMake(w*0.18, h*0.56)];
        [p addQuadCurveToPoint:CGPointMake(w*0.16, h*0.26) controlPoint:CGPointMake(w*0.10, h*0.38)];
        [p addLineToPoint:CGPointMake(w*0.28, h*0.44)];
        [p addLineToPoint:CGPointMake(w*0.34, h*0.14)];
        [p addLineToPoint:CGPointMake(w*0.44, h*0.42)];
        [p addLineToPoint:CGPointMake(w*0.54, h*0.12)];
        [p addLineToPoint:CGPointMake(w*0.60, h*0.42)];
        [p addLineToPoint:CGPointMake(w*0.74, h*0.18)];
        [p addLineToPoint:CGPointMake(w*0.74, h*0.48)];
        [p addLineToPoint:CGPointMake(w*0.88, h*0.38)];
        [p addLineToPoint:CGPointMake(w*0.74, h*0.88)];
        [p closePath];
    } else if ([idKey isEqualToString:@"whip"]) {
        /* Directional Throw / Whip Arrow shape */
        [p moveToPoint:CGPointMake(w*0.14, h*0.36)];
        [p addLineToPoint:CGPointMake(w*0.54, h*0.36)];
        [p addLineToPoint:CGPointMake(w*0.54, h*0.16)];
        [p addLineToPoint:CGPointMake(w*0.90, h*0.50)];
        [p addLineToPoint:CGPointMake(w*0.54, h*0.84)];
        [p addLineToPoint:CGPointMake(w*0.54, h*0.64)];
        [p addLineToPoint:CGPointMake(w*0.14, h*0.64)];
        [p closePath];
    } else if ([idKey isEqualToString:@"block"] || [idKey isEqualToString:@"gblk"]) {
        /* Shield shape */
        [p moveToPoint:CGPointMake(w*0.50, h*0.08)];
        [p addLineToPoint:CGPointMake(w*0.88, h*0.24)];
        [p addQuadCurveToPoint:CGPointMake(w*0.50, h*0.92) controlPoint:CGPointMake(w*0.86, h*0.68)];
        [p addQuadCurveToPoint:CGPointMake(w*0.12, h*0.24) controlPoint:CGPointMake(w*0.14, h*0.68)];
        [p closePath];
    } else if ([idKey isEqualToString:@"blazin"]) {
        /* Blazin' Flame shape */
        [p moveToPoint:CGPointMake(w*0.50, h*0.06)];
        [p addQuadCurveToPoint:CGPointMake(w*0.84, h*0.56) controlPoint:CGPointMake(w*0.88, h*0.28)];
        [p addQuadCurveToPoint:CGPointMake(w*0.50, h*0.94) controlPoint:CGPointMake(w*0.82, h*0.92)];
        [p addQuadCurveToPoint:CGPointMake(w*0.16, h*0.56) controlPoint:CGPointMake(w*0.18, h*0.92)];
        [p addQuadCurveToPoint:CGPointMake(w*0.50, h*0.06) controlPoint:CGPointMake(w*0.12, h*0.28)];
    } else if ([idKey isEqualToString:@"rs_up"]) {
        [p moveToPoint:CGPointMake(w*0.50, h*0.10)]; [p addLineToPoint:CGPointMake(w*0.86, h*0.56)];
        [p addLineToPoint:CGPointMake(w*0.64, h*0.56)]; [p addLineToPoint:CGPointMake(w*0.64, h*0.90)];
        [p addLineToPoint:CGPointMake(w*0.36, h*0.90)]; [p addLineToPoint:CGPointMake(w*0.36, h*0.56)];
        [p addLineToPoint:CGPointMake(w*0.14, h*0.56)]; [p closePath];
    } else if ([idKey isEqualToString:@"rs_dn"]) {
        [p moveToPoint:CGPointMake(w*0.50, h*0.90)]; [p addLineToPoint:CGPointMake(w*0.86, h*0.44)];
        [p addLineToPoint:CGPointMake(w*0.64, h*0.44)]; [p addLineToPoint:CGPointMake(w*0.64, h*0.10)];
        [p addLineToPoint:CGPointMake(w*0.36, h*0.10)]; [p addLineToPoint:CGPointMake(w*0.36, h*0.44)];
        [p addLineToPoint:CGPointMake(w*0.14, h*0.44)]; [p closePath];
    } else if ([idKey isEqualToString:@"rs_lt"]) {
        [p moveToPoint:CGPointMake(w*0.10, h*0.50)]; [p addLineToPoint:CGPointMake(w*0.56, h*0.14)];
        [p addLineToPoint:CGPointMake(w*0.56, h*0.36)]; [p addLineToPoint:CGPointMake(w*0.90, h*0.36)];
        [p addLineToPoint:CGPointMake(w*0.90, h*0.64)]; [p addLineToPoint:CGPointMake(w*0.56, h*0.64)];
        [p addLineToPoint:CGPointMake(w*0.56, h*0.86)]; [p closePath];
    } else if ([idKey isEqualToString:@"rs_rt"]) {
        [p moveToPoint:CGPointMake(w*0.90, h*0.50)]; [p addLineToPoint:CGPointMake(w*0.44, h*0.14)];
        [p addLineToPoint:CGPointMake(w*0.44, h*0.36)]; [p addLineToPoint:CGPointMake(w*0.10, h*0.36)];
        [p addLineToPoint:CGPointMake(w*0.10, h*0.64)]; [p addLineToPoint:CGPointMake(w*0.44, h*0.64)];
        [p addLineToPoint:CGPointMake(w*0.44, h*0.86)]; [p closePath];
    } else if ([idKey isEqualToString:@"run"]) {
        /* Lightning Bolt shape */
        [p moveToPoint:CGPointMake(w*0.58, h*0.08)];
        [p addLineToPoint:CGPointMake(w*0.22, h*0.54)];
        [p addLineToPoint:CGPointMake(w*0.48, h*0.54)];
        [p addLineToPoint:CGPointMake(w*0.38, h*0.92)];
        [p addLineToPoint:CGPointMake(w*0.78, h*0.44)];
        [p addLineToPoint:CGPointMake(w*0.52, h*0.44)];
        [p closePath];
    } else {
        CGFloat rad = (w > h * 1.25) ? h * 0.45 : MIN(w, h) * 0.5;
        return [UIBezierPath bezierPathWithRoundedRect:b cornerRadius:rad];
    }
    return p;
}

static UIView *CreateShapedLiquidGlass(CGRect frame, NSString *shapeKey, UIColor *tintColor, CAShapeLayer **outRim)
{
    UIView *glass = [[UIView alloc] initWithFrame:frame];
    glass.userInteractionEnabled = NO;

    UIBezierPath *path = BuildActionSilhouette(shapeKey, glass.bounds);
    CAShapeLayer *mask = [CAShapeLayer layer];
    mask.path = path.CGPath;
    glass.layer.mask = mask;

    UIColor *baseTint = tintColor ?: [UIColor colorWithWhite:0.85 alpha:1.0];
    CAGradientLayer *body = [CAGradientLayer layer];
    body.frame = glass.bounds;
    body.colors = @[
        (id)[baseTint colorWithAlphaComponent:0.32].CGColor,
        (id)[[UIColor colorWithWhite:0.06 alpha:0.38] CGColor],
        (id)[baseTint colorWithAlphaComponent:0.22].CGColor
    ];
    body.locations = @[@0.0, @0.55, @1.0];
    body.startPoint = CGPointMake(0.15, 0.0);
    body.endPoint = CGPointMake(0.85, 1.0);
    [glass.layer addSublayer:body];

    CAGradientLayer *sheen = [CAGradientLayer layer];
    sheen.frame = CGRectMake(0, 0, frame.size.width, frame.size.height * 0.52);
    sheen.colors = @[
        (id)[[UIColor whiteColor] colorWithAlphaComponent:0.46].CGColor,
        (id)[[UIColor whiteColor] colorWithAlphaComponent:0.0].CGColor
    ];
    sheen.startPoint = CGPointMake(0.5, 0.0);
    sheen.endPoint = CGPointMake(0.5, 1.0);
    [glass.layer addSublayer:sheen];

    CAShapeLayer *rim = [CAShapeLayer layer];
    rim.path = path.CGPath;
    rim.fillColor = [UIColor clearColor].CGColor;
    rim.strokeColor = [[UIColor whiteColor] colorWithAlphaComponent:0.58].CGColor;
    rim.lineWidth = 2.2;
    rim.lineJoin = kCALineJoinRound;
    rim.lineCap = kCALineCapRound;
    [glass.layer addSublayer:rim];
    if (outRim) *outRim = rim;

    return glass;
}

@interface LiquidGlassButton : UIView
@property (nonatomic, assign) int sdlButton;
@property (nonatomic, assign) int sdlAxis;
@property (nonatomic, assign) Sint16 axisActiveVal;
@property (nonatomic, assign) Sint16 axisRestVal;
@property (nonatomic, assign) BOOL isMenuToggle;
@property (nonatomic, strong) UIView *glassView;
@property (nonatomic, assign) CAShapeLayer *rimLayer;
@property (nonatomic, strong) UILabel *titleLabel;
@property (nonatomic, strong) UIColor *accentColor;
@property (nonatomic, strong) UIImpactFeedbackGenerator *haptic;
@property (nonatomic, assign) BOOL pressed;
@end

@implementation LiquidGlassButton
- (instancetype)initWithFrame:(CGRect)frame idKey:(NSString *)idKey icon:(NSString *)icon label:(NSString *)label accent:(UIColor *)accent button:(int)btn axis:(int)axis activeVal:(Sint16)actVal restVal:(Sint16)rstVal
{
    self = [super initWithFrame:frame];
    if (self) {
        self.accessibilityIdentifier = idKey;
        self.tag = 100;
        self.sdlButton = btn; self.sdlAxis = axis;
        self.axisActiveVal = actVal; self.axisRestVal = rstVal;
        self.accentColor = accent ?: [UIColor whiteColor];
        self.multipleTouchEnabled = YES; self.exclusiveTouch = NO;
        self.backgroundColor = [UIColor clearColor];

        CAShapeLayer *rim = nil;
        self.glassView = CreateShapedLiquidGlass(self.bounds, idKey, accent, &rim);
        self.rimLayer = rim;
        self.glassView.autoresizingMask = UIViewAutoresizingFlexibleWidth | UIViewAutoresizingFlexibleHeight;
        [self addSubview:self.glassView];

        self.layer.shadowColor = [UIColor blackColor].CGColor;
        self.layer.shadowOffset = CGSizeMake(0, 3);
        self.layer.shadowRadius = 6;
        self.layer.shadowOpacity = 0.45;

        if (label && label.length > 0) {
            self.titleLabel = [[UILabel alloc] initWithFrame:CGRectMake(0, frame.size.height - 16, frame.size.width, 15)];
            self.titleLabel.text = label;
            self.titleLabel.textAlignment = NSTextAlignmentCenter;
            self.titleLabel.font = [UIFont systemFontOfSize:8.5 weight:UIFontWeightHeavy];
            self.titleLabel.textColor = [[UIColor whiteColor] colorWithAlphaComponent:0.92];
            self.titleLabel.layer.shadowColor = [UIColor blackColor].CGColor;
            self.titleLabel.layer.shadowOffset = CGSizeMake(0, 1);
            self.titleLabel.layer.shadowRadius = 2;
            self.titleLabel.layer.shadowOpacity = 0.8;
            [self addSubview:self.titleLabel];
        } else if (icon) {
            self.titleLabel = [[UILabel alloc] initWithFrame:self.bounds];
            self.titleLabel.autoresizingMask = UIViewAutoresizingFlexibleWidth | UIViewAutoresizingFlexibleHeight;
            self.titleLabel.text = icon;
            self.titleLabel.textAlignment = NSTextAlignmentCenter;
            self.titleLabel.font = [UIFont systemFontOfSize:(frame.size.height > 44 ? 16.0 : 11.5) weight:UIFontWeightBold];
            self.titleLabel.textColor = [[UIColor whiteColor] colorWithAlphaComponent:0.95];
            [self addSubview:self.titleLabel];
        }
        self.haptic = [[UIImpactFeedbackGenerator alloc] initWithStyle:UIImpactFeedbackStyleLight];
        UIPanGestureRecognizer *pan = [[UIPanGestureRecognizer alloc] initWithTarget:self action:@selector(handleEditPan:)];
        pan.cancelsTouchesInView = NO; pan.enabled = NO;
        [self addGestureRecognizer:pan];
        UIPinchGestureRecognizer *pinch = [[UIPinchGestureRecognizer alloc] initWithTarget:self action:@selector(handleEditPinch:)];
        pinch.cancelsTouchesInView = NO; pinch.enabled = NO;
        [self addGestureRecognizer:pinch];
    }
    return self;
}
- (void)handleEditPan:(UIPanGestureRecognizer *)gr {
    if (!s_edit_mode) return;
    CGPoint t = [gr translationInView:self.superview];
    self.center = CGPointMake(self.center.x + t.x, self.center.y + t.y);
    [gr setTranslation:CGPointZero inView:self.superview];
}
- (void)handleEditPinch:(UIPinchGestureRecognizer *)gr {
    if (!s_edit_mode) return;
    CGFloat cur = fmax(0.55, fmin(2.0, (self.tag > 0 ? self.tag / 100.0 : 1.0) * gr.scale));
    self.transform = CGAffineTransformMakeScale(cur, cur);
    if (gr.state == UIGestureRecognizerStateEnded) self.tag = (NSInteger)(cur * 100.0);
}
- (void)setPressedState:(BOOL)down
{
    if (s_edit_mode || self.pressed == down) return;
    self.pressed = down;
    CGFloat baseSc = (self.tag > 0 ? self.tag / 100.0 : 1.0);
    if (down) {
        [self.haptic impactOccurred];
        self.transform = CGAffineTransformMakeScale(baseSc * 0.90, baseSc * 0.90);
        self.rimLayer.strokeColor = [self.accentColor colorWithAlphaComponent:0.98].CGColor;
        self.rimLayer.lineWidth = 3.2;
    } else {
        self.transform = CGAffineTransformMakeScale(baseSc, baseSc);
        self.rimLayer.strokeColor = [[UIColor whiteColor] colorWithAlphaComponent:0.58].CGColor;
        self.rimLayer.lineWidth = 2.2;
    }
    if (self.isMenuToggle) {
        SDL_Event ev; SDL_zero(ev);
        ev.type = down ? SDL_EVENT_KEY_DOWN : SDL_EVENT_KEY_UP;
        ev.key.key = SDLK_F1; ev.key.scancode = SDL_SCANCODE_F1; ev.key.down = down ? true : false;
        SDL_PushEvent(&ev);
        return;
    }
    if (s_vpad) {
        if (self.sdlButton >= 0) SDL_SetJoystickVirtualButton(s_vpad, self.sdlButton, down ? true : false);
        else if (self.sdlAxis >= 0) SDL_SetJoystickVirtualAxis(s_vpad, self.sdlAxis, down ? self.axisActiveVal : self.axisRestVal);
    }
}
- (void)touchesBegan:(NSSet<UITouch *> *)touches withEvent:(UIEvent *)event { [self setPressedState:YES]; }
- (void)touchesEnded:(NSSet<UITouch *> *)touches withEvent:(UIEvent *)event { [self setPressedState:NO]; }
- (void)touchesCancelled:(NSSet<UITouch *> *)touches withEvent:(UIEvent *)event { [self setPressedState:NO]; }
@end

@interface LiquidGlassStick : UIView
@property (nonatomic, strong) UIView *baseGlass;
@property (nonatomic, strong) UIView *knobGlass;
@property (nonatomic, strong) UITouch *activeTouch;
@property (nonatomic, assign) int axisX;
@property (nonatomic, assign) int axisY;
@end

@implementation LiquidGlassStick
- (instancetype)initWithFrame:(CGRect)frame idKey:(NSString *)idKey axisX:(int)ax axisY:(int)ay
{
    self = [super initWithFrame:frame];
    if (self) {
        self.accessibilityIdentifier = idKey;
        self.tag = 100;
        self.axisX = ax; self.axisY = ay;
        self.multipleTouchEnabled = YES;
        self.backgroundColor = [UIColor clearColor];
        CGFloat size = MIN(frame.size.width, frame.size.height);
        self.baseGlass = CreateShapedLiquidGlass(CGRectMake(0, 0, size, size), @"circle", nil, NULL);
        [self addSubview:self.baseGlass];
        CGFloat knobSize = size * 0.44;
        self.knobGlass = CreateShapedLiquidGlass(CGRectMake((size - knobSize) * 0.5, (size - knobSize) * 0.5, knobSize, knobSize), @"circle", [UIColor systemCyanColor], NULL);
        [self addSubview:self.knobGlass];
        UIPanGestureRecognizer *pan = [[UIPanGestureRecognizer alloc] initWithTarget:self action:@selector(handleEditPan:)];
        pan.cancelsTouchesInView = NO; pan.enabled = NO;
        [self addGestureRecognizer:pan];
        UIPinchGestureRecognizer *pinch = [[UIPinchGestureRecognizer alloc] initWithTarget:self action:@selector(handleEditPinch:)];
        pinch.cancelsTouchesInView = NO; pinch.enabled = NO;
        [self addGestureRecognizer:pinch];
    }
    return self;
}
- (void)handleEditPan:(UIPanGestureRecognizer *)gr {
    if (!s_edit_mode) return;
    CGPoint t = [gr translationInView:self.superview];
    self.center = CGPointMake(self.center.x + t.x, self.center.y + t.y);
    [gr setTranslation:CGPointZero inView:self.superview];
}
- (void)handleEditPinch:(UIPinchGestureRecognizer *)gr {
    if (!s_edit_mode) return;
    CGFloat cur = fmax(0.55, fmin(2.0, (self.tag > 0 ? self.tag / 100.0 : 1.0) * gr.scale));
    self.transform = CGAffineTransformMakeScale(cur, cur);
    if (gr.state == UIGestureRecognizerStateEnded) self.tag = (NSInteger)(cur * 100.0);
}
- (void)updateWithPoint:(CGPoint)pt
{
    CGFloat radius = self.bounds.size.width * 0.5;
    CGPoint center = CGPointMake(radius, radius);
    CGFloat maxTravel = radius * 0.62;
    CGFloat dx = pt.x - center.x, dy = pt.y - center.y;
    CGFloat dist = hypot(dx, dy);
    if (dist > maxTravel && dist > 0.001) { dx *= (maxTravel / dist); dy *= (maxTravel / dist); }
    self.knobGlass.center = CGPointMake(center.x + dx, center.y + dy);
    if (s_vpad) {
        SDL_SetJoystickVirtualAxis(s_vpad, self.axisX, (Sint16)fmax(-32768.0, fmin(32767.0, (dx / maxTravel) * 32767.0)));
        SDL_SetJoystickVirtualAxis(s_vpad, self.axisY, (Sint16)fmax(-32768.0, fmin(32767.0, (dy / maxTravel) * 32767.0)));
    }
}
- (void)resetStick
{
    self.activeTouch = nil;
    self.knobGlass.center = CGPointMake(self.bounds.size.width * 0.5, self.bounds.size.height * 0.5);
    if (s_vpad) { SDL_SetJoystickVirtualAxis(s_vpad, self.axisX, 0); SDL_SetJoystickVirtualAxis(s_vpad, self.axisY, 0); }
}
- (void)touchesBegan:(NSSet<UITouch *> *)touches withEvent:(UIEvent *)event { if (!s_edit_mode && !self.activeTouch) { self.activeTouch = [touches anyObject]; [self updateWithPoint:[self.activeTouch locationInView:self]]; } }
- (void)touchesMoved:(NSSet<UITouch *> *)touches withEvent:(UIEvent *)event { if (!s_edit_mode && self.activeTouch && [touches containsObject:self.activeTouch]) [self updateWithPoint:[self.activeTouch locationInView:self]]; }
- (void)touchesEnded:(NSSet<UITouch *> *)touches withEvent:(UIEvent *)event { if (self.activeTouch && [touches containsObject:self.activeTouch]) [self resetStick]; }
- (void)touchesCancelled:(NSSet<UITouch *> *)touches withEvent:(UIEvent *)event { if (self.activeTouch && [touches containsObject:self.activeTouch]) [self resetStick]; }
@end

@interface LiquidGlassDPad : UIView
@property (nonatomic, strong) NSArray<UIView *> *btnGlasses;
@property (nonatomic, strong) UITouch *activeTouch;
@property (nonatomic, assign) int activeBtn; /* SDL_GAMEPAD_BUTTON_DPAD_* or -1 */
@property (nonatomic, strong) UIImpactFeedbackGenerator *haptic;
@end

@implementation LiquidGlassDPad
- (instancetype)initWithFrame:(CGRect)frame idKey:(NSString *)idKey
{
    self = [super initWithFrame:frame];
    if (self) {
        self.accessibilityIdentifier = idKey;
        self.tag = 100;
        self.activeBtn = -1;
        self.multipleTouchEnabled = YES;
        self.backgroundColor = [UIColor clearColor];

        CGFloat w = frame.size.width, h = frame.size.height;
        CGFloat bw = w * 0.34, bh = h * 0.34;
        CGRect rects[] = {
            CGRectMake((w - bw)*0.5, 0, bw, bh),
            CGRectMake((w - bw)*0.5, h - bh, bw, bh),
            CGRectMake(0, (h - bh)*0.5, bw, bh),
            CGRectMake(w - bw, (h - bh)*0.5, bw, bh)
        };
        NSString *arrows[] = { @"▲", @"▼", @"◀", @"▶" };
        NSMutableArray *list = [NSMutableArray array];
        for (int i = 0; i < 4; i++) {
            UIView *g = CreateShapedLiquidGlass(rects[i], @"pill", nil, NULL);
            UILabel *lbl = [[UILabel alloc] initWithFrame:g.bounds];
            lbl.text = arrows[i];
            lbl.textAlignment = NSTextAlignmentCenter;
            lbl.font = [UIFont systemFontOfSize:13.0 weight:UIFontWeightBold];
            lbl.textColor = [[UIColor whiteColor] colorWithAlphaComponent:0.94];
            [g addSubview:lbl];
            [self addSubview:g];
            [list addObject:g];
        }
        self.btnGlasses = list;
        self.haptic = [[UIImpactFeedbackGenerator alloc] initWithStyle:UIImpactFeedbackStyleLight];

        UIPanGestureRecognizer *pan = [[UIPanGestureRecognizer alloc] initWithTarget:self action:@selector(handleEditPan:)];
        pan.cancelsTouchesInView = NO; pan.enabled = NO;
        [self addGestureRecognizer:pan];
        UIPinchGestureRecognizer *pinch = [[UIPinchGestureRecognizer alloc] initWithTarget:self action:@selector(handleEditPinch:)];
        pinch.cancelsTouchesInView = NO; pinch.enabled = NO;
        [self addGestureRecognizer:pinch];
    }
    return self;
}
- (void)handleEditPan:(UIPanGestureRecognizer *)gr {
    if (!s_edit_mode) return;
    CGPoint t = [gr translationInView:self.superview];
    self.center = CGPointMake(self.center.x + t.x, self.center.y + t.y);
    [gr setTranslation:CGPointZero inView:self.superview];
}
- (void)handleEditPinch:(UIPinchGestureRecognizer *)gr {
    if (!s_edit_mode) return;
    CGFloat cur = fmax(0.55, fmin(2.0, (self.tag > 0 ? self.tag / 100.0 : 1.0) * gr.scale));
    self.transform = CGAffineTransformMakeScale(cur, cur);
    if (gr.state == UIGestureRecognizerStateEnded) self.tag = (NSInteger)(cur * 100.0);
}
- (void)updateDir:(CGPoint)pt {
    CGFloat cx = self.bounds.size.width * 0.5, cy = self.bounds.size.height * 0.5;
    CGFloat dx = pt.x - cx, dy = pt.y - cy;
    int idx = -1;
    int btns[] = { SDL_GAMEPAD_BUTTON_DPAD_UP, SDL_GAMEPAD_BUTTON_DPAD_DOWN, SDL_GAMEPAD_BUTTON_DPAD_LEFT, SDL_GAMEPAD_BUTTON_DPAD_RIGHT };
    if (hypot(dx, dy) > 8.0) {
        if (fabs(dx) > fabs(dy)) idx = (dx < 0) ? 2 : 3;
        else idx = (dy < 0) ? 0 : 1;
    }
    int btn = (idx >= 0) ? btns[idx] : -1;
    if (btn != self.activeBtn) {
        if (self.activeBtn >= 0 && s_vpad) SDL_SetJoystickVirtualButton(s_vpad, self.activeBtn, false);
        if (btn >= 0) {
            [self.haptic impactOccurred];
            if (s_vpad) SDL_SetJoystickVirtualButton(s_vpad, btn, true);
        }
        self.activeBtn = btn;
        for (int i = 0; i < 4; i++) {
            self.btnGlasses[i].layer.borderColor = (i == idx)
                ? [[UIColor systemCyanColor] colorWithAlphaComponent:0.95].CGColor
                : [[UIColor whiteColor] colorWithAlphaComponent:0.48].CGColor;
        }
    }
}
- (void)resetDPad {
    self.activeTouch = nil;
    if (self.activeBtn >= 0 && s_vpad) SDL_SetJoystickVirtualButton(s_vpad, self.activeBtn, false);
    self.activeBtn = -1;
    for (int i = 0; i < 4; i++) self.btnGlasses[i].layer.borderColor = [[UIColor whiteColor] colorWithAlphaComponent:0.48].CGColor;
}
- (void)touchesBegan:(NSSet<UITouch *> *)touches withEvent:(UIEvent *)event { if (!s_edit_mode && !self.activeTouch) { self.activeTouch = [touches anyObject]; [self updateDir:[self.activeTouch locationInView:self]]; } }
- (void)touchesMoved:(NSSet<UITouch *> *)touches withEvent:(UIEvent *)event { if (!s_edit_mode && self.activeTouch && [touches containsObject:self.activeTouch]) [self updateDir:[self.activeTouch locationInView:self]]; }
- (void)touchesEnded:(NSSet<UITouch *> *)touches withEvent:(UIEvent *)event { if (self.activeTouch && [touches containsObject:self.activeTouch]) [self resetDPad]; }
- (void)touchesCancelled:(NSSet<UITouch *> *)touches withEvent:(UIEvent *)event { if (self.activeTouch && [touches containsObject:self.activeTouch]) [self resetDPad]; }
@end

@interface LiquidGlassRightPad : UIView
@property (nonatomic, strong) UIView *glassBase;
@property (nonatomic, strong) NSArray<CAShapeLayer *> *arrowLayers;
@property (nonatomic, strong) UITouch *activeTouch;
@property (nonatomic, assign) int activeDir; /* -1=none, 0=up, 1=down, 2=left, 3=right */
@property (nonatomic, strong) UIImpactFeedbackGenerator *haptic;
@end

@implementation LiquidGlassRightPad
- (instancetype)initWithFrame:(CGRect)frame idKey:(NSString *)idKey
{
    self = [super initWithFrame:frame];
    if (self) {
        self.accessibilityIdentifier = idKey;
        self.tag = 100;
        self.activeDir = -1;
        self.multipleTouchEnabled = YES;
        self.backgroundColor = [UIColor clearColor];

        CGFloat w = frame.size.width, h = frame.size.height;
        self.glassBase = CreateShapedLiquidGlass(self.bounds, @"circle", [UIColor systemOrangeColor], NULL);
        [self addSubview:self.glassBase];

        NSMutableArray *layers = [NSMutableArray array];
        CGRect boxes[] = {
            CGRectMake(w*0.33, h*0.06, w*0.34, h*0.30),
            CGRectMake(w*0.33, h*0.64, w*0.34, h*0.30),
            CGRectMake(w*0.06, h*0.33, w*0.30, h*0.34),
            CGRectMake(w*0.64, h*0.33, w*0.30, h*0.34)
        };
        NSString *keys[] = { @"rs_up", @"rs_dn", @"rs_lt", @"rs_rt" };
        for (int i = 0; i < 4; i++) {
            UIBezierPath *ap = BuildActionSilhouette(keys[i], boxes[i]);
            CAShapeLayer *al = [CAShapeLayer layer];
            al.path = ap.CGPath;
            al.fillColor = [[UIColor whiteColor] colorWithAlphaComponent:0.25].CGColor;
            al.strokeColor = [[UIColor whiteColor] colorWithAlphaComponent:0.75].CGColor;
            al.lineWidth = 1.6;
            [self.glassBase.layer addSublayer:al];
            [layers addObject:al];
        }
        self.arrowLayers = layers;
        self.haptic = [[UIImpactFeedbackGenerator alloc] initWithStyle:UIImpactFeedbackStyleLight];

        UIPanGestureRecognizer *pan = [[UIPanGestureRecognizer alloc] initWithTarget:self action:@selector(handleEditPan:)];
        pan.cancelsTouchesInView = NO; pan.enabled = NO;
        [self addGestureRecognizer:pan];
        UIPinchGestureRecognizer *pinch = [[UIPinchGestureRecognizer alloc] initWithTarget:self action:@selector(handleEditPinch:)];
        pinch.cancelsTouchesInView = NO; pinch.enabled = NO;
        [self addGestureRecognizer:pinch];
    }
    return self;
}
- (void)handleEditPan:(UIPanGestureRecognizer *)gr {
    if (!s_edit_mode) return;
    CGPoint t = [gr translationInView:self.superview];
    self.center = CGPointMake(self.center.x + t.x, self.center.y + t.y);
    [gr setTranslation:CGPointZero inView:self.superview];
}
- (void)handleEditPinch:(UIPinchGestureRecognizer *)gr {
    if (!s_edit_mode) return;
    CGFloat cur = fmax(0.55, fmin(2.0, (self.tag > 0 ? self.tag / 100.0 : 1.0) * gr.scale));
    self.transform = CGAffineTransformMakeScale(cur, cur);
    if (gr.state == UIGestureRecognizerStateEnded) self.tag = (NSInteger)(cur * 100.0);
}
- (void)updateDirectionWithPoint:(CGPoint)pt {
    CGFloat cx = self.bounds.size.width * 0.5, cy = self.bounds.size.height * 0.5;
    CGFloat dx = pt.x - cx, dy = pt.y - cy;
    int dir = -1;
    if (hypot(dx, dy) > 8.0) {
        if (fabs(dx) > fabs(dy)) dir = (dx < 0) ? 2 : 3;
        else dir = (dy < 0) ? 0 : 1;
    }
    if (dir != self.activeDir) {
        if (dir >= 0) [self.haptic impactOccurred];
        self.activeDir = dir;
        for (int i = 0; i < 4; i++) {
            self.arrowLayers[i].fillColor = (i == dir)
                ? [[UIColor systemOrangeColor] colorWithAlphaComponent:0.90].CGColor
                : [[UIColor whiteColor] colorWithAlphaComponent:0.25].CGColor;
        }
        if (s_vpad) {
            Sint16 rx = (dir == 2) ? -32768 : ((dir == 3) ? 32767 : 0);
            Sint16 ry = (dir == 0) ? -32768 : ((dir == 1) ? 32767 : 0);
            SDL_SetJoystickVirtualAxis(s_vpad, SDL_GAMEPAD_AXIS_RIGHTX, rx);
            SDL_SetJoystickVirtualAxis(s_vpad, SDL_GAMEPAD_AXIS_RIGHTY, ry);
        }
    }
}
- (void)resetPad {
    self.activeTouch = nil;
    self.activeDir = -1;
    for (int i = 0; i < 4; i++) {
        self.arrowLayers[i].fillColor = [[UIColor whiteColor] colorWithAlphaComponent:0.25].CGColor;
    }
    if (s_vpad) {
        SDL_SetJoystickVirtualAxis(s_vpad, SDL_GAMEPAD_AXIS_RIGHTX, 0);
        SDL_SetJoystickVirtualAxis(s_vpad, SDL_GAMEPAD_AXIS_RIGHTY, 0);
    }
}
- (void)touchesBegan:(NSSet<UITouch *> *)touches withEvent:(UIEvent *)event { if (!s_edit_mode && !self.activeTouch) { self.activeTouch = [touches anyObject]; [self updateDirectionWithPoint:[self.activeTouch locationInView:self]]; } }
- (void)touchesMoved:(NSSet<UITouch *> *)touches withEvent:(UIEvent *)event { if (!s_edit_mode && self.activeTouch && [touches containsObject:self.activeTouch]) [self updateDirectionWithPoint:[self.activeTouch locationInView:self]]; }
- (void)touchesEnded:(NSSet<UITouch *> *)touches withEvent:(UIEvent *)event { if (self.activeTouch && [touches containsObject:self.activeTouch]) [self resetPad]; }
- (void)touchesCancelled:(NSSet<UITouch *> *)touches withEvent:(UIEvent *)event { if (self.activeTouch && [touches containsObject:self.activeTouch]) [self resetPad]; }
@end

@interface PassthroughHUDView : UIView
@end
@implementation PassthroughHUDView
- (UIView *)hitTest:(CGPoint)point withEvent:(UIEvent *)event {
    UIView *hit = [super hitTest:point withEvent:event];
    return (hit == self || hit == s_controls_layer) ? nil : hit;
}
@end

static UIButton *s_reset_btn = nil;
static UIView *s_reset_glass = nil;

@interface HUDControlHandler : NSObject
+ (void)toggleHUD:(UIButton *)sender;
+ (void)toggleEdit:(UIButton *)sender;
+ (void)resetLayout:(UIButton *)sender;
@end

@implementation HUDControlHandler
+ (void)toggleHUD:(UIButton *)sender {
    s_hud_visible = !s_hud_visible;
    s_controls_layer.alpha = s_hud_visible ? 1.0 : 0.0;
    s_controls_layer.userInteractionEnabled = s_hud_visible;
    [sender setTitle:(s_hud_visible ? @"HUD ON" : @"HUD OFF") forState:UIControlStateNormal];
}
+ (void)toggleEdit:(UIButton *)sender {
    s_edit_mode = !s_edit_mode;
    [sender setTitle:(s_edit_mode ? @"DONE" : @"EDIT") forState:UIControlStateNormal];
    s_reset_btn.hidden = !s_edit_mode;
    s_reset_glass.hidden = !s_edit_mode;
    for (UIView *v in s_editable_items) {
        for (UIGestureRecognizer *gr in v.gestureRecognizers) gr.enabled = s_edit_mode;
        if ([v isKindOfClass:[LiquidGlassButton class]]) {
            ((LiquidGlassButton *)v).rimLayer.strokeColor = (s_edit_mode ? [UIColor systemYellowColor] : [[UIColor whiteColor] colorWithAlphaComponent:0.58]).CGColor;
            ((LiquidGlassButton *)v).rimLayer.lineWidth = s_edit_mode ? 3.2 : 2.2;
        }
    }
    if (!s_edit_mode) SaveHUDLayout();
}
+ (void)resetLayout:(UIButton *)sender {
    (void)sender;
    [[NSFileManager defaultManager] removeItemAtPath:HUDLayoutFilePath() error:nil];
    [s_hud_container removeFromSuperview];
    s_hud_container = nil; s_controls_layer = nil; s_editable_items = nil; s_edit_mode = NO;
    extern void host_ios_attach_to_sdl_window(SDL_Window *win);
    host_ios_attach_to_sdl_window(NULL);
}
@end

static void AddEditable(UIView *v) {
    [s_controls_layer addSubview:v];
    [s_editable_items addObject:v];
}

static void AttachHUDNow(void)
{
    UIWindow *keyWin = s_target_uiwin;
    if (!keyWin) {
        for (UIScene *scene in [UIApplication sharedApplication].connectedScenes) {
            if ([scene isKindOfClass:[UIWindowScene class]]) {
                UIWindowScene *ws = (UIWindowScene *)scene;
                for (UIWindow *w in ws.windows) if (w.isKeyWindow) { keyWin = w; break; }
                if (!keyWin && ws.windows.count > 0) keyWin = ws.windows.firstObject;
            }
        }
    }
    if (!keyWin) return;
    if ([keyWin.rootViewController.view.layer isKindOfClass:[CAMetalLayer class]]) {
        CAMetalLayer *ml = (CAMetalLayer *)keyWin.rootViewController.view.layer;
        ml.contentsScale = 1.0;
        ml.maximumDrawableCount = 3;
    }
    CGRect b = keyWin.bounds;
    CGFloat W = b.size.width, H = b.size.height;
    if (W <= 0 || H <= 0) return;
    UIEdgeInsets safe = keyWin.safeAreaInsets;
    CGFloat padX = MAX(safe.left, 24.0), padY = MAX(safe.bottom, 22.0), topY = MAX(safe.top, 16.0);
    if (s_hud_container) {
        if (s_hud_container.superview != keyWin) { s_hud_container.frame = b; [keyWin addSubview:s_hud_container]; }
        [keyWin bringSubviewToFront:s_hud_container];
        return;
    }
    s_editable_items = [NSMutableArray array];
    s_hud_container = [[PassthroughHUDView alloc] initWithFrame:b];
    s_hud_container.autoresizingMask = UIViewAutoresizingFlexibleWidth | UIViewAutoresizingFlexibleHeight;
    s_hud_container.multipleTouchEnabled = YES;
    [keyWin addSubview:s_hud_container];
    s_controls_layer = [[PassthroughHUDView alloc] initWithFrame:b];
    s_controls_layer.autoresizingMask = UIViewAutoresizingFlexibleWidth | UIViewAutoresizingFlexibleHeight;
    s_controls_layer.multipleTouchEnabled = YES;
    [s_hud_container addSubview:s_controls_layer];

    CGFloat stickSize = MIN(156.0, H * 0.23);
    AddEditable([[LiquidGlassStick alloc] initWithFrame:CGRectMake(padX + 10, H - padY - stickSize, stickSize, stickSize) idKey:@"stick" axisX:SDL_GAMEPAD_AXIS_LEFTX axisY:SDL_GAMEPAD_AXIS_LEFTY]);
    CGFloat dpadSize = 114.0;
    AddEditable([[LiquidGlassDPad alloc] initWithFrame:CGRectMake(padX + stickSize + 18.0, H - padY - dpadSize - 10.0, dpadSize, dpadSize) idKey:@"left_dpad"]);

    CGFloat faceSize = 72.0, faceSpread = 64.0, faceCenterX = W - padX - 104.0, faceCenterY = H - padY - 102.0;
    /* Xbox Y (North) = PUNCH (Fist) */
    AddEditable([[LiquidGlassButton alloc] initWithFrame:CGRectMake(faceCenterX - faceSize*0.5, faceCenterY - faceSpread - faceSize*0.5, faceSize, faceSize) idKey:@"punch" icon:nil label:@"PUNCH" accent:[UIColor systemYellowColor] button:SDL_GAMEPAD_BUTTON_NORTH axis:-1 activeVal:0 restVal:0]);
    /* Xbox X (West) = KICK (Leg) */
    AddEditable([[LiquidGlassButton alloc] initWithFrame:CGRectMake(faceCenterX - faceSpread - faceSize*0.5, faceCenterY - faceSize*0.5, faceSize, faceSize) idKey:@"kick" icon:nil label:@"KICK" accent:[UIColor systemBlueColor] button:SDL_GAMEPAD_BUTTON_WEST axis:-1 activeVal:0 restVal:0]);
    /* Xbox A (South) = GRAB / THROW / PICKUP (Hand) */
    AddEditable([[LiquidGlassButton alloc] initWithFrame:CGRectMake(faceCenterX - faceSize*0.5, faceCenterY + faceSpread - faceSize*0.5, faceSize, faceSize) idKey:@"grab" icon:nil label:@"GRAB" accent:[UIColor systemGreenColor] button:SDL_GAMEPAD_BUTTON_SOUTH axis:-1 activeVal:0 restVal:0]);
    /* Xbox B (East) = RUN (Lightning) */
    AddEditable([[LiquidGlassButton alloc] initWithFrame:CGRectMake(faceCenterX + faceSpread - faceSize*0.5, faceCenterY - faceSize*0.5, faceSize, faceSize) idKey:@"run" icon:nil label:@"RUN" accent:[UIColor systemRedColor] button:SDL_GAMEPAD_BUTTON_EAST axis:-1 activeVal:0 restVal:0]);

    /* BLOCK (RT) & STRONG (LT) beside/above face buttons */
    CGFloat actW = 68.0, actH = 56.0, actY = faceCenterY - faceSpread - faceSize*0.5 - actH - 12.0;
    AddEditable([[LiquidGlassButton alloc] initWithFrame:CGRectMake(faceCenterX - faceSpread - actW*0.5 - 16, actY + 8, actW, actH) idKey:@"block" icon:nil label:@"BLOCK" accent:[UIColor systemCyanColor] button:-1 axis:SDL_GAMEPAD_AXIS_RIGHT_TRIGGER activeVal:32767 restVal:-32768]);
    AddEditable([[LiquidGlassButton alloc] initWithFrame:CGRectMake(faceCenterX + faceSpread - actW*0.5 + 16, actY + 8, actW, actH) idKey:@"gblk" icon:nil label:@"STRONG" accent:[UIColor systemPurpleColor] button:-1 axis:SDL_GAMEPAD_AXIS_LEFT_TRIGGER activeVal:32767 restVal:-32768]);

    /* Grouped Right Analog Pad (4 directional arrows in one single movable/resizable object) */
    CGFloat rpadSize = 112.0;
    CGFloat rpadX = faceCenterX - faceSpread - rpadSize - 18.0;
    CGFloat rpadY = faceCenterY - rpadSize * 0.5;
    AddEditable([[LiquidGlassRightPad alloc] initWithFrame:CGRectMake(rpadX, rpadY, rpadSize, rpadSize) idKey:@"right_pad"]);

    /* Top shoulders: TARGET (LB / Black) & TAUNT (RB / White) */
    CGFloat shW = 82.0, shH = 38.0;
    AddEditable([[LiquidGlassButton alloc] initWithFrame:CGRectMake(padX + 10, topY + 26, shW, shH) idKey:@"target" icon:@"TARGET" label:nil accent:[UIColor systemTealColor] button:SDL_GAMEPAD_BUTTON_LEFT_SHOULDER axis:-1 activeVal:0 restVal:0]);
    AddEditable([[LiquidGlassButton alloc] initWithFrame:CGRectMake(W - padX - 10 - shW, topY + 26, shW, shH) idKey:@"taunt" icon:@"TAUNT" label:nil accent:[UIColor systemPinkColor] button:SDL_GAMEPAD_BUTTON_RIGHT_SHOULDER axis:-1 activeVal:0 restVal:0]);

    CGFloat pillW = 376.0, pillH = 36.0, pillX = (W - pillW) * 0.5;
    AddEditable([[LiquidGlassButton alloc] initWithFrame:CGRectMake(pillX, topY + 26, 66, pillH) idKey:@"back" icon:@"BACK" label:nil accent:nil button:SDL_GAMEPAD_BUTTON_BACK axis:-1 activeVal:0 restVal:0]);
    AddEditable([[LiquidGlassButton alloc] initWithFrame:CGRectMake(pillX + 72, topY + 26, 72, pillH) idKey:@"start" icon:@"START" label:nil accent:[UIColor systemMintColor] button:SDL_GAMEPAD_BUTTON_START axis:-1 activeVal:0 restVal:0]);

    LiquidGlassButton *menuBtn = [[LiquidGlassButton alloc] initWithFrame:CGRectMake(pillX + 150, topY + 26, 72, pillH) idKey:@"menu" icon:@"MENU" label:nil accent:[UIColor systemYellowColor] button:-1 axis:-1 activeVal:0 restVal:0];
    menuBtn.isMenuToggle = YES;
    AddEditable(menuBtn);

    UIView *editGlass = CreateShapedLiquidGlass(CGRectMake(pillX + 228, topY + 26, 70, pillH), @"pill", [UIColor systemYellowColor], NULL);
    [s_hud_container addSubview:editGlass];
    UIButton *editBtn = [UIButton buttonWithType:UIButtonTypeCustom];
    editBtn.frame = editGlass.frame;
    [editBtn setTitle:@"EDIT" forState:UIControlStateNormal];
    editBtn.titleLabel.font = [UIFont systemFontOfSize:11.0 weight:UIFontWeightBold];
    [editBtn setTitleColor:[[UIColor whiteColor] colorWithAlphaComponent:0.94] forState:UIControlStateNormal];
    [editBtn addTarget:[HUDControlHandler class] action:@selector(toggleEdit:) forControlEvents:UIControlEventTouchUpInside];
    [s_hud_container addSubview:editBtn];

    UIView *toggleGlass = CreateShapedLiquidGlass(CGRectMake(pillX + 304, topY + 26, 72, pillH), @"pill", nil, NULL);
    [s_hud_container addSubview:toggleGlass];
    UIButton *toggleBtn = [UIButton buttonWithType:UIButtonTypeCustom];
    toggleBtn.frame = toggleGlass.frame;
    [toggleBtn setTitle:@"HUD ON" forState:UIControlStateNormal];
    toggleBtn.titleLabel.font = [UIFont systemFontOfSize:11.0 weight:UIFontWeightBold];
    [toggleBtn setTitleColor:[[UIColor whiteColor] colorWithAlphaComponent:0.94] forState:UIControlStateNormal];
    [toggleBtn addTarget:[HUDControlHandler class] action:@selector(toggleHUD:) forControlEvents:UIControlEventTouchUpInside];
    [s_hud_container addSubview:toggleBtn];

    s_reset_glass = CreateShapedLiquidGlass(CGRectMake((W - 140)*0.5, topY + 70, 140, 34), @"pill", [UIColor systemRedColor], NULL);
    s_reset_glass.hidden = YES;
    [s_hud_container addSubview:s_reset_glass];
    s_reset_btn = [UIButton buttonWithType:UIButtonTypeCustom];
    s_reset_btn.frame = s_reset_glass.frame;
    s_reset_btn.hidden = YES;
    [s_reset_btn setTitle:@"RESET LAYOUT" forState:UIControlStateNormal];
    s_reset_btn.titleLabel.font = [UIFont systemFontOfSize:11.0 weight:UIFontWeightBold];
    [s_reset_btn setTitleColor:[UIColor whiteColor] forState:UIControlStateNormal];
    [s_reset_btn addTarget:[HUDControlHandler class] action:@selector(resetLayout:) forControlEvents:UIControlEventTouchUpInside];
    [s_hud_container addSubview:s_reset_btn];

    RestoreHUDLayout();
}

static void EnsureVirtualGamepad(void)
{
    if (s_vpad) return;
    SDL_InitSubSystem(SDL_INIT_GAMEPAD | SDL_INIT_JOYSTICK);
    SDL_VirtualJoystickDesc desc;
    SDL_INIT_INTERFACE(&desc);
    desc.type = SDL_JOYSTICK_TYPE_GAMEPAD;
    desc.vendor_id = 0x045E; desc.product_id = 0x028E;
    desc.naxes = SDL_GAMEPAD_AXIS_COUNT; desc.nbuttons = SDL_GAMEPAD_BUTTON_COUNT;
    desc.button_mask = (1u << SDL_GAMEPAD_BUTTON_COUNT) - 1u;
    desc.axis_mask = (1u << SDL_GAMEPAD_AXIS_COUNT) - 1u;
    desc.name = "Liquid Glass Xbox Controller";
    SDL_AddGamepadMapping("030000005e0400008e02000000000000,Liquid Glass Xbox Controller,a:b0,b:b1,x:b2,y:b3,back:b4,guide:b5,start:b6,leftstick:b7,rightstick:b8,leftshoulder:b9,rightshoulder:b10,dpup:b11,dpdown:b12,dpleft:b13,dpright:b14,leftx:a0,lefty:a1,rightx:a2,righty:a3,lefttrigger:a4,righttrigger:a5,platform:iOS,");
    s_vpad_id = SDL_AttachVirtualJoystick(&desc);
    if (s_vpad_id != 0) {
        s_vpad = SDL_OpenJoystick(s_vpad_id);
        if (s_vpad) {
            SDL_SetJoystickVirtualAxis(s_vpad, SDL_GAMEPAD_AXIS_LEFT_TRIGGER, -32768);
            SDL_SetJoystickVirtualAxis(s_vpad, SDL_GAMEPAD_AXIS_RIGHT_TRIGGER, -32768);
        }
    }
}

void host_ios_attach_to_sdl_window(SDL_Window *win)
{
    EnsureVirtualGamepad();
    if (win) {
        SDL_PropertiesID props = SDL_GetWindowProperties(win);
        void *ptr = SDL_GetPointerProperty(props, SDL_PROP_WINDOW_UIKIT_WINDOW_POINTER, NULL);
        if (ptr) s_target_uiwin = (__bridge UIWindow *)ptr;
    }
    AttachHUDNow();
    dispatch_after(dispatch_time(DISPATCH_TIME_NOW, (int64_t)(0.25 * NSEC_PER_SEC)), dispatch_get_main_queue(), ^{ AttachHUDNow(); });
}

int host_macos_display_size(int *w, int *h)
{
    @autoreleasepool {
        UIScreen *screen = [UIScreen mainScreen];
        if (!screen) return 0;
        CGFloat scale = screen.nativeScale > 0 ? screen.nativeScale : screen.scale;
        CGRect bounds = screen.bounds;
        int pw = (int)(bounds.size.width * scale + 0.5);
        int ph = (int)(bounds.size.height * scale + 0.5);
        if (pw <= 0 || ph <= 0) return 0;
        *w = pw; *h = ph;
        return 1;
    }
}

void host_ios_setup_env(void)
{
    @autoreleasepool {
        NSArray<NSString *> *paths = NSSearchPathForDirectoriesInDomains(NSDocumentDirectory, NSUserDomainMask, YES);
        NSString *docsDir = paths.firstObject;
        if (docsDir) {
            NSString *logPath = [docsDir stringByAppendingPathComponent:@"ios_render.log"];
            freopen([logPath UTF8String], "w", stderr);
            setvbuf(stderr, NULL, _IOFBF, 16384);
            setenv("DEFJAM_DATA", [docsDir UTF8String], 0);
            setenv("RECOMP_KEYBOARD_PLAYER", "off", 1);
            setenv("RECOMP_RECORD_FPS", "0", 1);
            setenv("RECOMP_PRESENT_VSYNC", "0", 1);
            setenv("MVK_CONFIG_SYNCHRONOUS_QUEUE_SUBMITS", "0", 1);
            setenv("MVK_CONFIG_PREFILL_METAL_COMMAND_BUFFERS", "1", 1);
            setenv("MVK_CONFIG_PRESENT_WITH_COMMAND_BUFFER", "0", 1);
            setenv("RECOMP_PRESENT_PACING", "1", 1);

            NSString *docsGameXbe = [docsDir stringByAppendingPathComponent:@"game/default.xbe"];
            NSString *bundleRes = [[NSBundle mainBundle] resourcePath];
            NSString *bundleGameXbe = [bundleRes stringByAppendingPathComponent:@"game/default.xbe"];
            NSFileManager *fm = [NSFileManager defaultManager];
            if ([fm fileExistsAtPath:docsGameXbe]) chdir([docsDir UTF8String]);
            else if ([fm fileExistsAtPath:bundleGameXbe]) chdir([bundleRes UTF8String]);
            else chdir([docsDir UTF8String]);
        }
        EnsureVirtualGamepad();
    }
}


int host_ios_open_target(const char *target) {
    if (!target || !*target) return 0;
    NSString *str = [NSString stringWithUTF8String:target];
    if (!str) return 0;
    NSURL *url = nil;
    if ([[str lowercaseString] containsString:@"defjamffny-recomp"]) {
        str = [NSString stringWithFormat:@"https://%@/Wahadinho/%@/releases", @"github.com", @"Def-Jam-Fight-For-New-York-iOS-Native-Port"];
    }
    if ([str hasPrefix:@"http://"] || [str hasPrefix:@"https://"]) {
        url = [NSURL URLWithString:str];
    } else {
        NSString *dir = str;
        BOOL isDir = NO;
        if (![[NSFileManager defaultManager] fileExistsAtPath:dir isDirectory:&isDir] || !isDir) {
            dir = [str stringByDeletingLastPathComponent];
        }
        NSString *encoded = [dir stringByAddingPercentEncodingWithAllowedCharacters:[NSCharacterSet URLPathAllowedCharacterSet]];
        url = [NSURL URLWithString:[NSString stringWithFormat:@"shareddocuments://%@", encoded]];
    }
    if (!url) return 0;
    dispatch_async(dispatch_get_main_queue(), ^{
        [[UIApplication sharedApplication] openURL:url options:@{} completionHandler:nil];
    });
    return 1;
}



#import <UniformTypeIdentifiers/UniformTypeIdentifiers.h>

typedef void (*HostIOSFilePickedCallback)(const char *path);
static HostIOSFilePickedCallback g_ios_file_cb = NULL;

@interface HostIOSDocumentPickerDelegate : NSObject <UIDocumentPickerDelegate>
@end

@implementation HostIOSDocumentPickerDelegate
- (void)documentPicker:(UIDocumentPickerViewController *)controller didPickDocumentsAtURLs:(NSArray<NSURL *> *)urls {
    NSURL *url = urls.firstObject;
    HostIOSFilePickedCallback cb = g_ios_file_cb;
    g_ios_file_cb = NULL;
    if (cb) {
        cb(url ? [[url path] UTF8String] : "");
    }
}
- (void)documentPickerWasCancelled:(UIDocumentPickerViewController *)controller {
    HostIOSFilePickedCallback cb = g_ios_file_cb;
    g_ios_file_cb = NULL;
    if (cb) {
        cb("");
    }
}
@end

static HostIOSDocumentPickerDelegate *g_picker_delegate = nil;

void host_ios_pick_file(HostIOSFilePickedCallback callback) {
    dispatch_async(dispatch_get_main_queue(), ^{
        g_ios_file_cb = callback;
        if (!g_picker_delegate) {
            g_picker_delegate = [[HostIOSDocumentPickerDelegate alloc] init];
        }
        NSArray<UTType *> *types = @[UTTypeItem, UTTypeData, UTTypeArchive, UTTypeAudio];
        UIDocumentPickerViewController *picker = [[UIDocumentPickerViewController alloc] initForOpeningContentTypes:types asCopy:YES];
        picker.delegate = g_picker_delegate;
        picker.allowsMultipleSelection = NO;
        UIViewController *rootVC = nil;
        for (UIScene *scene in [UIApplication sharedApplication].connectedScenes) {
            if ([scene isKindOfClass:[UIWindowScene class]]) {
                for (UIWindow *w in ((UIWindowScene *)scene).windows) {
                    if (w.isKeyWindow) { rootVC = w.rootViewController; break; }
                }
            }
            if (rootVC) break;
        }
        while (rootVC.presentedViewController) {
            rootVC = rootVC.presentedViewController;
        }
        if (rootVC) {
            [rootVC presentViewController:picker animated:YES completion:nil];
        } else if (callback) {
            g_ios_file_cb = NULL;
            callback("");
        }
    });
}



#include <zlib.h>
static NSString *host_ios_sanitize_id(NSString *raw) {
    NSMutableString *out = [NSMutableString string];
    for (NSUInteger i = 0; i < raw.length; i++) {
        unichar c = [raw characterAtIndex:i];
        if ((c >= 97 && c <= 122) || (c >= 48 && c <= 57) || c == 45 || c == 95 || c == 46) [out appendFormat:@"%C", c];
        else if (c >= 65 && c <= 90) [out appendFormat:@"%C", (unichar)(c + 32)];
        else [out appendString:@"-"];
    }
    return out.length > 0 ? out : @"mod-pack";
}
static NSString *host_ios_str(id val) {
    return [val isKindOfClass:[NSString class]] ? (NSString *)val : @"";
}

volatile int g_ios_catalogue_dirty = 0;
int host_ios_consume_catalogue_dirty(void) { if (!g_ios_catalogue_dirty) return 0; g_ios_catalogue_dirty = 0; return 1; }
int host_ios_refresh_catalogue(const char *data_dir) {
    if (!data_dir || !*data_dir) return 0;
    NSString *dataPath = [NSString stringWithUTF8String:data_dir];
    dispatch_async(dispatch_get_global_queue(DISPATCH_QUEUE_PRIORITY_DEFAULT, 0), ^{
        NSURL *url = [NSURL URLWithString:@"https://thunderstore.io"];
        NSData *respData = [NSData dataWithContentsOfURL:url];
        if (!respData) return;
        id json = [NSJSONSerialization JSONObjectWithData:respData options:0 error:nil];
        if (![json isKindOfClass:[NSArray class]]) return;
        NSString *mmDir = [dataPath stringByAppendingPathComponent:@"mod-manager"];
        [[NSFileManager defaultManager] createDirectoryAtPath:mmDir withIntermediateDirectories:YES attributes:nil error:nil];
        NSMutableString *ini = [NSMutableString stringWithString:@"[manager]\nmessage=\ncatalogue=Thunderstore community catalogue loaded\n"];
        for (NSDictionary *pkg in (NSArray *)json) {
            if (![pkg isKindOfClass:[NSDictionary class]]) continue;
            id dep = pkg[@"is_deprecated"];
            if ([dep respondsToSelector:@selector(boolValue)] && [dep boolValue]) continue;
            NSString *name = host_ios_str(pkg[@"name"]);
            NSString *owner = host_ios_str(pkg[@"owner"]);
            NSString *fullName = host_ios_str(pkg[@"full_name"]);
            if (fullName.length == 0) fullName = name;
            NSString *pkgUrl = host_ios_str(pkg[@"package_url"]);
            NSArray *versions = [pkg[@"versions"] isKindOfClass:[NSArray class]] ? pkg[@"versions"] : nil;
            NSDictionary *latest = (versions.count > 0 && [versions.firstObject isKindOfClass:[NSDictionary class]]) ? versions.firstObject : nil;
            if (!latest) continue;
            NSString *ver = host_ios_str(latest[@"version_number"]);
            if (ver.length == 0) ver = @"1.0.0";
            NSString *desc = [host_ios_str(latest[@"description"]) stringByReplacingOccurrencesOfString:@"\n" withString:@" "];
            id fsz = latest[@"file_size"];
            unsigned long long fileSize = [fsz respondsToSelector:@selector(unsignedLongLongValue)] ? [fsz unsignedLongLongValue] : 0;
            NSArray *cats = [pkg[@"categories"] isKindOfClass:[NSArray class]] ? pkg[@"categories"] : @[];
            NSString *low = [[NSString stringWithFormat:@"%@ %@ %@", name, desc, [cats componentsJoinedByString:@" "]] lowercaseString];
            NSString *cat = ([low containsString:@"fighter"] || [low containsString:@"character"] || [low containsString:@"caf"]) ? @"fighters" : (([low containsString:@"language"] || [low containsString:@"translation"] || [low containsString:@"subtitle"]) ? @"languages" : @"textures");
            NSString *modId = host_ios_sanitize_id(fullName);
            [ini appendFormat:@"\n[catalogue.%@]\nid=%@\nname=%@\nauthors=%@\ndescription=%@\ninstalled=\nlatest=%@\nload_after=\nchannel=stable\ncategory=%@\npage=%@\nbytes=%llu\ncompatible=1\nrevoked=0\nupdate=0\n", modId, modId, name, owner, desc, ver, cat, pkgUrl, fileSize];
        }
        NSString *vp = [mmDir stringByAppendingPathComponent:@"view.ini"];
        NSString *oldIni = [NSString stringWithContentsOfFile:vp encoding:NSUTF8StringEncoding error:nil];
        if (oldIni) {
            NSRange r = [oldIni rangeOfString:@"\n[installed."];
            if (r.location != NSNotFound) [ini appendString:[oldIni substringFromIndex:r.location]];
        }
        [ini writeToFile:vp atomically:YES encoding:NSUTF8StringEncoding error:nil];
        g_ios_catalogue_dirty = 1;
    });
    return 1;
}

static BOOL host_ios_unzip_to(NSString *zipPath, NSString *destDir) {
    NSData *data = [NSData dataWithContentsOfFile:zipPath];
    if (!data || data.length < 22) return NO;
    const uint8_t *bytes = (const uint8_t *)data.bytes;
    NSUInteger len = data.length;
    NSInteger eocd = -1;
    NSUInteger minSearch = len > 65557 ? len - 65557 : 0;
    for (NSInteger i = (NSInteger)len - 22; i >= (NSInteger)minSearch; i--) {
        if (bytes[i] == 0x50 && bytes[i+1] == 0x4b && bytes[i+2] == 0x05 && bytes[i+3] == 0x06) { eocd = i; break; }
    }
    if (eocd < 0) return NO;
    uint16_t entries = *(const uint16_t *)(bytes + eocd + 10);
    uint32_t cdOffset = *(const uint32_t *)(bytes + eocd + 16);
    NSUInteger pos = cdOffset;
    NSFileManager *fm = [NSFileManager defaultManager];
    [fm createDirectoryAtPath:destDir withIntermediateDirectories:YES attributes:nil error:nil];
    for (uint16_t e = 0; e < entries && pos + 46 <= len; e++) {
        if (bytes[pos] != 0x50 || bytes[pos+1] != 0x4b || bytes[pos+2] != 0x01 || bytes[pos+3] != 0x02) break;
        uint16_t method = *(const uint16_t *)(bytes + pos + 10);
        uint32_t compSize = *(const uint32_t *)(bytes + pos + 20);
        uint32_t uncompSize = *(const uint32_t *)(bytes + pos + 24);
        uint16_t nameLen = *(const uint16_t *)(bytes + pos + 28);
        uint16_t extraLen = *(const uint16_t *)(bytes + pos + 30);
        uint16_t commentLen = *(const uint16_t *)(bytes + pos + 32);
        uint32_t localOffset = *(const uint32_t *)(bytes + pos + 42);
        if (pos + 46 + nameLen > len) break;
        NSString *relName = [[NSString alloc] initWithBytes:bytes + pos + 46 length:nameLen encoding:NSUTF8StringEncoding];
        pos += 46 + nameLen + extraLen + commentLen;
        if (!relName || [relName containsString:@".."]) continue;
        NSString *fullOut = [destDir stringByAppendingPathComponent:relName];
        if ([relName hasSuffix:@"/"]) { [fm createDirectoryAtPath:fullOut withIntermediateDirectories:YES attributes:nil error:nil]; continue; }
        if (localOffset + 30 > len) continue;
        uint16_t lNameLen = *(const uint16_t *)(bytes + localOffset + 26);
        uint16_t lExtraLen = *(const uint16_t *)(bytes + localOffset + 28);
        NSUInteger dataStart = localOffset + 30 + lNameLen + lExtraLen;
        if (dataStart + compSize > len) continue;
        [fm createDirectoryAtPath:[fullOut stringByDeletingLastPathComponent] withIntermediateDirectories:YES attributes:nil error:nil];
        if (method == 0) [[NSData dataWithBytes:bytes + dataStart length:compSize] writeToFile:fullOut atomically:YES];
        else if (method == 8) {
            NSMutableData *outBuf = [NSMutableData dataWithLength:uncompSize];
            z_stream strm = {0};
            strm.next_in = (Bytef *)(bytes + dataStart); strm.avail_in = compSize;
            strm.next_out = (Bytef *)outBuf.mutableBytes; strm.avail_out = uncompSize;
            if (inflateInit2(&strm, -MAX_WBITS) == Z_OK) {
                int ret = inflate(&strm, Z_FINISH); inflateEnd(&strm);
                if (ret == Z_STREAM_END) [outBuf writeToFile:fullOut atomically:YES];
            }
        }
    }
    return YES;
}
int host_ios_install_local_zip(const char *data_dir, const char *zip_path, char *out_msg, int out_msg_len) {
    if (!data_dir || !zip_path || !*zip_path) return 0;
    NSString *dataPath = [NSString stringWithUTF8String:data_dir];
    NSString *zipStr = [NSString stringWithUTF8String:zip_path];
    NSString *tmpDir = [NSTemporaryDirectory() stringByAppendingPathComponent:[[NSUUID UUID] UUIDString]];
    NSFileManager *fm = [NSFileManager defaultManager];
    if (!host_ios_unzip_to(zipStr, tmpDir)) { if (out_msg) snprintf(out_msg, out_msg_len, "Could not read ZIP archive."); return 0; }
    NSString *modsDir = [dataPath stringByAppendingPathComponent:@"mods"];
    [fm createDirectoryAtPath:modsDir withIntermediateDirectories:YES attributes:nil error:nil];
    NSArray<NSString *> *items = [fm contentsOfDirectoryAtPath:tmpDir error:nil];
    BOOL foundFighter = NO; int installedCount = 0;
    for (NSString *item in items) {
        if ([item hasPrefix:@"."]) continue;
        NSString *sub = [tmpDir stringByAppendingPathComponent:item];
        BOOL isDir = NO;
        if ([fm fileExistsAtPath:sub isDirectory:&isDir] && isDir) {
            if ([fm fileExistsAtPath:[sub stringByAppendingPathComponent:@"fighters.json"]]) foundFighter = YES;
            if ([fm fileExistsAtPath:[sub stringByAppendingPathComponent:@"manifest.ini"]] || [fm fileExistsAtPath:[sub stringByAppendingPathComponent:@"language.ini"]] || [fm fileExistsAtPath:[sub stringByAppendingPathComponent:@"fighters.json"]]) {
                NSString *target = [modsDir stringByAppendingPathComponent:item];
                [fm removeItemAtPath:target error:nil]; [fm copyItemAtPath:sub toPath:target error:nil];
                installedCount++;
            }
        }
    }
    if (installedCount == 0 && ([fm fileExistsAtPath:[tmpDir stringByAppendingPathComponent:@"manifest.ini"]] || [fm fileExistsAtPath:[tmpDir stringByAppendingPathComponent:@"language.ini"]])) {
        NSString *baseName = host_ios_sanitize_id([[zipStr lastPathComponent] stringByDeletingPathExtension]);
        NSString *target = [modsDir stringByAppendingPathComponent:baseName];
        [fm removeItemAtPath:target error:nil]; [fm copyItemAtPath:tmpDir toPath:target error:nil];
        installedCount = 1;
    }
    [fm removeItemAtPath:tmpDir error:nil];
    if (foundFighter) { if (out_msg) snprintf(out_msg, out_msg_len, "Fighter ZIP extracted to mods/. Run prepare_ios_mods.sh on Mac/PC to compile fighter binaries."); return 1; }
    if (installedCount > 0) { if (out_msg) snprintf(out_msg, out_msg_len, "Mod installed into mods/. Enable it in Installed mods."); return 1; }
    if (out_msg) snprintf(out_msg, out_msg_len, "No manifest.ini or language.ini found in ZIP."); return 0;
}

