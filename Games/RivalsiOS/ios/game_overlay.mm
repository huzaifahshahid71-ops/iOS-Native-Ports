#import "game_overlay.h"
#import "game_settings.h"

#include <algorithm>
#include <chrono>
#include <cmath>
#include <mach/mach.h>
#include <sys/resource.h>

#include <SDL3/SDL.h>
#include <rex/gpu/graphics_system.h>
#include <rex/settings_registry.h>

#include <dlfcn.h>

extern "C" uint64_t ReXGpuBusyNanoseconds();

namespace {
using Clock = std::chrono::steady_clock;
using namespace std::chrono_literals;

constexpr NSInteger kLeftTrigger = SDL_GAMEPAD_BUTTON_COUNT;
constexpr NSInteger kRightTrigger = SDL_GAMEPAD_BUTTON_COUNT + 1;
constexpr NSInteger kSteering = SDL_GAMEPAD_BUTTON_COUNT + 2;
constexpr auto kLetterboxSetting = "gpu.xenos.present_letterbox";

// A function of the direct Metal driver, or null when the app runs on Vulkan. The driver is a
// module the runtime loads, so its functions are found by name.
template <typename Function>
Function MetalFunction(const char* name) {
  static void* const driver = [] {
    NSString* path = [NSBundle.mainBundle.privateFrameworksPath
        stringByAppendingPathComponent:@"librexgpu-xenos-metal.dylib"];
    // Only a handle to the copy the runtime already loaded.
    return dlopen(path.fileSystemRepresentation, RTLD_NOLOAD | RTLD_LAZY);
  }();
  return driver ? reinterpret_cast<Function>(dlsym(driver, name)) : nullptr;
}
NSString* const kFillDisplayPreference = @"FillDisplay";
NSString* const kTouchLayoutPreference = @"RacingTouchLayout";
NSString* const kHideStatsPreference = @"HidePerformanceHUD";

CGPoint KeepControlInside(CGPoint center, CGSize size, CGRect area) {
  const CGFloat halfWidth = std::min(size.width, CGRectGetWidth(area)) / 2;
  const CGFloat halfHeight = std::min(size.height, CGRectGetHeight(area)) / 2;
  return CGPointMake(
      std::clamp(center.x, CGRectGetMinX(area) + halfWidth, CGRectGetMaxX(area) - halfWidth),
      std::clamp(center.y, CGRectGetMinY(area) + halfHeight, CGRectGetMaxY(area) - halfHeight));
}

double CpuSeconds() {
  rusage usage{};
  if (getrusage(RUSAGE_SELF, &usage) != 0) {
    return -1.0;
  }
  return usage.ru_utime.tv_sec + usage.ru_stime.tv_sec +
         (usage.ru_utime.tv_usec + usage.ru_stime.tv_usec) / 1'000'000.0;
}

double MemoryMiB() {
  task_vm_info_data_t info{};
  mach_msg_type_number_t count = TASK_VM_INFO_COUNT;
  if (task_info(mach_task_self(), TASK_VM_INFO, reinterpret_cast<task_info_t>(&info), &count) !=
          KERN_SUCCESS || count < TASK_VM_INFO_REV1_COUNT) {
    return -1.0;
  }
  return static_cast<double>(info.phys_footprint) / (1024 * 1024);
}

NSString* Percentage(double value) {
  return value < 0 ? @"—" : [NSString stringWithFormat:@"%.0f%%", std::clamp(value, 0.0, 100.0)];
}

NSString* ThermalLabel(NSProcessInfoThermalState state) {
  switch (state) {
    case NSProcessInfoThermalStateNominal:
      return @"Normal";
    case NSProcessInfoThermalStateFair:
      return @"Warm";
    case NSProcessInfoThermalStateSerious:
      return @"Hot";
    case NSProcessInfoThermalStateCritical:
      return @"Critical";
  }
  return @"—";
}
}  // namespace

@interface RivalsSteeringControl : UIView
@property(nonatomic, copy) void (^movement)(CGFloat);
@property(nonatomic) BOOL editingLayout;
- (void)reset;
@end

@implementation RivalsSteeringControl {
  __weak UITouch* _finger;
  UILabel* _leftArrow;
  UILabel* _rightArrow;
  UIImageView* _wheel;
  CGFloat _steering;
}

- (instancetype)initWithFrame:(CGRect)frame {
  if ((self = [super initWithFrame:frame])) {
    self.backgroundColor = [UIColor colorWithWhite:0.06 alpha:0.34];
    self.layer.borderColor = [UIColor colorWithWhite:1 alpha:0.20].CGColor;
    self.layer.borderWidth = 1;
    _leftArrow = [UILabel new];
    _rightArrow = [UILabel new];
    _leftArrow.text = @"‹";
    _rightArrow.text = @"›";
    for (UILabel* arrow in @[_leftArrow, _rightArrow]) {
      arrow.textAlignment = NSTextAlignmentCenter;
      arrow.font = [UIFont systemFontOfSize:27 weight:UIFontWeightMedium];
      arrow.textColor = [UIColor colorWithWhite:1 alpha:0.7];
      [self addSubview:arrow];
    }
    _wheel = [[UIImageView alloc] initWithImage:[UIImage systemImageNamed:@"steeringwheel"]];
    _wheel.tintColor = UIColor.whiteColor;
    _wheel.contentMode = UIViewContentModeScaleAspectFit;
    [self addSubview:_wheel];
    self.isAccessibilityElement = YES;
    self.accessibilityLabel = @"Steering";
  }
  return self;
}

- (void)layoutSubviews {
  [super layoutSubviews];
  const CGFloat width = CGRectGetWidth(self.bounds);
  const CGFloat height = CGRectGetHeight(self.bounds);
  self.layer.cornerRadius = 18;
  _leftArrow.frame = CGRectMake(0, 0, 32, height);
  _rightArrow.frame = CGRectMake(width - 32, 0, 32, height);
  _wheel.bounds = CGRectMake(0, 0, 29, 29);
  _wheel.center = CGPointMake(width * 0.5 + _steering * width * 0.23, height * 0.5);
  _wheel.transform = CGAffineTransformMakeRotation(_steering * 0.65);
}

- (void)moveFinger:(UITouch*)touch {
  const CGFloat x = [touch locationInView:self].x;
  const CGFloat travel = std::max<CGFloat>(1, CGRectGetWidth(self.bounds) * 0.38);
  _steering = std::clamp((x - CGRectGetMidX(self.bounds)) / travel, -1.0, 1.0);
  self.movement(_steering);
  [self setNeedsLayout];
}

- (void)touchesBegan:(NSSet<UITouch*>*)touches withEvent:(UIEvent*)event {
  if (!self.editingLayout && !_finger) {
    _finger = touches.anyObject;
    [self moveFinger:_finger];
  }
}

- (void)touchesMoved:(NSSet<UITouch*>*)touches withEvent:(UIEvent*)event {
  if (_finger && [touches containsObject:_finger]) {
    [self moveFinger:_finger];
  }
}

- (void)touchesEnded:(NSSet<UITouch*>*)touches withEvent:(UIEvent*)event {
  if (_finger && [touches containsObject:_finger]) {
    [self reset];
  }
}

- (void)touchesCancelled:(NSSet<UITouch*>*)touches withEvent:(UIEvent*)event {
  [self touchesEnded:touches withEvent:event];
}

- (void)reset {
  _finger = nil;
  _steering = 0;
  self.movement(0);
  [self setNeedsLayout];
}
@end

@implementation RivalsGameOverlay {
  rex::gpu::IGraphicsSystem* _graphics;
  SDL_Joystick* _stick;
  SDL_JoystickID _virtualID;
  UIView* _controls;
  UILabel* _stats;
  UISegmentedControl* _displayMode;
  UILabel* _shaderBanner;
  Clock::time_point _lastShaderWork;
  UIButton* _layoutButton;
  UIButton* _resetButton;
  UIButton* _settingsButton;
  UIView* _settingsPanel;
  UIPanGestureRecognizer* _layoutDrag;
  UIView* _draggedControl;
  BOOL _editingLayout;
  NSMutableDictionary<NSString*, NSArray<NSNumber*>*>* _savedPositions;
  RivalsSteeringControl* _steering;
  NSMutableDictionary<NSNumber*, UIButton*>* _buttons;
  Clock::time_point _lastGamepadCheck;
  Clock::time_point _lastSample;
  double _lastCpu;
  uint64_t _lastGpu;
}

- (instancetype)initWithGraphics:(rex::gpu::IGraphicsSystem&)graphics {
  if ((self = [super initWithFrame:CGRectZero])) {
    _graphics = &graphics;
    __weak RivalsGameOverlay* weakOverlay = self;
    self.autoresizingMask = UIViewAutoresizingFlexibleWidth | UIViewAutoresizingFlexibleHeight;
    self.backgroundColor = UIColor.clearColor;

    _stats = [UILabel new];
    _stats.backgroundColor = [UIColor colorWithWhite:0.045 alpha:0.60];
    _stats.textColor = [UIColor colorWithWhite:0.98 alpha:0.96];
    _stats.textAlignment = NSTextAlignmentCenter;
    _stats.numberOfLines = 5;
    _stats.font = [UIFont monospacedSystemFontOfSize:12 weight:UIFontWeightMedium];
    _stats.layer.cornerRadius = 9;
    _stats.clipsToBounds = YES;
    _stats.hidden = [NSUserDefaults.standardUserDefaults boolForKey:kHideStatsPreference];
    _shaderBanner = [UILabel new];
    _shaderBanner.backgroundColor = [UIColor colorWithWhite:0.045 alpha:0.60];
    _shaderBanner.textColor = [UIColor colorWithWhite:0.98 alpha:0.96];
    _shaderBanner.textAlignment = NSTextAlignmentCenter;
    _shaderBanner.font = [UIFont monospacedSystemFontOfSize:12 weight:UIFontWeightMedium];
    _shaderBanner.layer.cornerRadius = 9;
    _shaderBanner.clipsToBounds = YES;
    _shaderBanner.userInteractionEnabled = NO;
    _shaderBanner.hidden = YES;
    [self addSubview:_shaderBanner];
    [self addSubview:_stats];

    _controls = [UIView new];
    [self addSubview:_controls];

    _displayMode = [[UISegmentedControl alloc] initWithItems:@[@"Fit", @"Fill"]];
    _displayMode.accessibilityLabel = @"Display mode";
    _displayMode.overrideUserInterfaceStyle = UIUserInterfaceStyleDark;
    _displayMode.backgroundColor = [UIColor colorWithWhite:0.045 alpha:0.60];
    _displayMode.selectedSegmentTintColor = [UIColor colorWithWhite:0.38 alpha:0.75];
    [_displayMode addTarget:self action:@selector(changeDisplayMode:)
           forControlEvents:UIControlEventValueChanged];
    [self addSubview:_displayMode];

    NSUserDefaults* preferences = NSUserDefaults.standardUserDefaults;
    _savedPositions = [[preferences dictionaryForKey:kTouchLayoutPreference] mutableCopy]
        ?: [NSMutableDictionary new];
    if ([preferences objectForKey:kFillDisplayPreference]) {
      [self setFillDisplay:[preferences boolForKey:kFillDisplayPreference]];
    }
    [self updateDisplayMode];

    _buttons = [NSMutableDictionary new];
    [self addFaceButton:@"A" label:@"Boost" action:SDL_GAMEPAD_BUTTON_SOUTH color:UIColor.systemGreenColor];
    [self addFaceButton:@"B" label:@"Tech 2" action:SDL_GAMEPAD_BUTTON_EAST color:UIColor.systemRedColor];
    [self addFaceButton:@"X" label:@"E-Brake" action:SDL_GAMEPAD_BUTTON_WEST color:UIColor.systemBlueColor];
    [self addFaceButton:@"Y" label:@"Tech 1" action:SDL_GAMEPAD_BUTTON_NORTH color:UIColor.systemYellowColor];
    [self addButton:@"↑" action:SDL_GAMEPAD_BUTTON_DPAD_UP color:nil];
    [self addButton:@"↓" action:SDL_GAMEPAD_BUTTON_DPAD_DOWN color:nil];
    [self addButton:@"←" action:SDL_GAMEPAD_BUTTON_DPAD_LEFT color:nil];
    [self addButton:@"→" action:SDL_GAMEPAD_BUTTON_DPAD_RIGHT color:nil];
    [self addButton:@"LB" action:SDL_GAMEPAD_BUTTON_LEFT_SHOULDER color:nil];
    [self addButton:@"RB" action:SDL_GAMEPAD_BUTTON_RIGHT_SHOULDER color:nil];
    [self addButton:@"LT Brake" action:kLeftTrigger color:UIColor.systemOrangeColor];
    [self addButton:@"RT Gas" action:kRightTrigger color:UIColor.systemTealColor];
    [self addButton:@"Horn" action:SDL_GAMEPAD_BUTTON_RIGHT_STICK color:nil];
    UIButton* start = [self addButton:@"Start" action:SDL_GAMEPAD_BUTTON_START color:nil];
    start.accessibilityLabel = @"Start or pause";

    _steering = [RivalsSteeringControl new];
    _steering.tag = kSteering;
    _steering.movement = ^(CGFloat value) { [weakOverlay setSteering:value]; };
    [_controls addSubview:_steering];
    _layoutDrag = [[UIPanGestureRecognizer alloc] initWithTarget:self action:@selector(dragControl:)];
    _layoutDrag.maximumNumberOfTouches = 1;
    _layoutDrag.enabled = NO;
    [_controls addGestureRecognizer:_layoutDrag];

    _layoutButton = [self toolbarButton:@"Layout" action:@selector(toggleLayoutEditor)];
    _resetButton = [self toolbarButton:@"Reset" action:@selector(resetLayout)];
    _resetButton.hidden = YES;
    _settingsButton = [self toolbarButton:nil action:@selector(openSettings)];
    _settingsButton.accessibilityLabel = @"Settings";
    _settingsButton.tintColor = UIColor.whiteColor;
    [_settingsButton setImage:[UIImage systemImageNamed:@"gearshape"] forState:UIControlStateNormal];
    [[NSNotificationCenter defaultCenter] addObserver:self selector:@selector(clearControls)
                                                name:UIApplicationWillResignActiveNotification object:nil];
    _lastCpu = -1.0;
    [self refresh];
  }
  return self;
}

- (UIButton*)addButton:(NSString*)title action:(NSInteger)action color:(UIColor*)color {
  UIButton* button = [UIButton buttonWithType:UIButtonTypeCustom];
  button.tag = action;
  button.accessibilityLabel = title;
  [button setTitle:title forState:UIControlStateNormal];
  [button setTitleColor:color ?: UIColor.whiteColor forState:UIControlStateNormal];
  button.titleLabel.font = [UIFont systemFontOfSize:15 weight:UIFontWeightSemibold];
  button.backgroundColor = [UIColor colorWithWhite:0.06 alpha:0.42];
  button.layer.borderColor = [UIColor colorWithWhite:1 alpha:0.20].CGColor;
  button.layer.borderWidth = 1;
  button.clipsToBounds = YES;
  [button addTarget:self action:@selector(pressed:) forControlEvents:UIControlEventTouchDown];
  [button addTarget:self action:@selector(released:)
      forControlEvents:UIControlEventTouchUpInside | UIControlEventTouchUpOutside | UIControlEventTouchCancel];
  _buttons[@(action)] = button;
  [_controls addSubview:button];
  return button;
}

- (void)addFaceButton:(NSString*)letter label:(NSString*)label action:(NSInteger)action
                color:(UIColor*)color {
  UIButton* button = [self addButton:nil action:action color:nil];
  button.accessibilityLabel = [NSString stringWithFormat:@"%@, %@", letter, label];
  button.titleLabel.numberOfLines = 2;
  button.titleLabel.textAlignment = NSTextAlignmentCenter;
  NSMutableAttributedString* title = [[NSMutableAttributedString alloc] initWithString:letter
      attributes:@{NSFontAttributeName: [UIFont systemFontOfSize:17 weight:UIFontWeightBold],
                   NSForegroundColorAttributeName: color}];
  [title appendAttributedString:[[NSAttributedString alloc] initWithString:[@"\n" stringByAppendingString:label]
      attributes:@{NSFontAttributeName: [UIFont systemFontOfSize:11 weight:UIFontWeightMedium],
                   NSForegroundColorAttributeName: UIColor.whiteColor}]];
  [button setAttributedTitle:title forState:UIControlStateNormal];
}

- (UIButton*)toolbarButton:(NSString*)title action:(SEL)action {
  UIButton* button = [UIButton buttonWithType:UIButtonTypeCustom];
  [button setTitle:title forState:UIControlStateNormal];
  [button setTitleColor:UIColor.whiteColor forState:UIControlStateNormal];
  button.titleLabel.font = [UIFont systemFontOfSize:14 weight:UIFontWeightSemibold];
  button.backgroundColor = [UIColor colorWithWhite:0.045 alpha:0.60];
  button.layer.cornerRadius = 9;
  if (action) {
    [button addTarget:self action:action forControlEvents:UIControlEventTouchUpInside];
  }
  [self addSubview:button];
  return button;
}

- (void)openSettings {
  if (_settingsPanel) {
    return;
  }
  [self clearControls];
  SDL_UpdateJoysticks();
  __weak RivalsGameOverlay* weakOverlay = self;
  _settingsPanel = RivalsSettingsPanel(!_stats.hidden, ^(BOOL showHUD) {
    RivalsGameOverlay* overlay = weakOverlay;
    if (overlay) {
      overlay->_stats.hidden = !showHUD;
      [NSUserDefaults.standardUserDefaults setBool:!showHUD forKey:kHideStatsPreference];
    }
  }, ^{ [weakOverlay closeSettings]; });
  _settingsPanel.frame = self.bounds;
  _settingsPanel.autoresizingMask = UIViewAutoresizingFlexibleWidth | UIViewAutoresizingFlexibleHeight;
  [self addSubview:_settingsPanel];
  UIAccessibilityPostNotification(UIAccessibilityScreenChangedNotification, _settingsPanel);
}

- (void)closeSettings {
  [_settingsPanel removeFromSuperview];
  _settingsPanel = nil;
  UIAccessibilityPostNotification(UIAccessibilityScreenChangedNotification, _settingsButton);
}

- (UIView*)hitTest:(CGPoint)point withEvent:(UIEvent*)event {
  UIView* result = [super hitTest:point withEvent:event];
  if (_editingLayout && [result isDescendantOfView:_controls]) {
    return _controls;
  }
  return result == self || result == _controls ? nil : result;
}

- (void)layoutSubviews {
  [super layoutSubviews];
  _controls.frame = self.bounds;
  const CGRect safe = UIEdgeInsetsInsetRect(self.bounds, self.safeAreaInsets);
  const CGFloat edge = std::clamp(CGRectGetWidth(safe) * 0.032, 12.0, 34.0);
  const CGFloat bottomInset = std::clamp(CGRectGetHeight(safe) * 0.04, 10.0, 26.0);
  const CGFloat left = CGRectGetMinX(safe) + edge;
  const CGFloat right = CGRectGetMaxX(safe) - edge;
  const CGFloat top = CGRectGetMinY(safe) + 8;
  const CGFloat bottom = CGRectGetMaxY(safe) - bottomInset;
  const CGFloat center = CGRectGetMidX(safe);
  const CGFloat scale = std::clamp(CGRectGetHeight(safe) / 380.0, 0.82, 1.13);
  const CGFloat steerWidth = 172 * scale;
  const CGFloat steerHeight = 70 * scale;
  const CGFloat key = std::max(44.0, 48 * scale);
  const CGFloat step = key + 5;
  const CGFloat gap = 8 * scale;
  const CGFloat toolbarRight = CGRectGetMaxX(safe) - 8;
  const CGFloat displayX = toolbarRight - 164;
  _stats.frame = CGRectMake(CGRectGetMinX(safe) + 8, top, 114, 88);
  _shaderBanner.frame = CGRectMake(CGRectGetMidX(safe) - 100, top, 200, 26);
  _displayMode.frame = CGRectMake(displayX, top, 112, 44);
  _settingsButton.frame = CGRectMake(toolbarRight - 44, top, 44, 44);
  _layoutButton.frame = CGRectMake(_editingLayout ? toolbarRight - 72 : displayX - 80, top, 72, 44);
  _resetButton.frame = CGRectMake(CGRectGetMinX(_layoutButton.frame) - 80, top, 72, 44);
  _steering.frame = CGRectMake(left, bottom - steerHeight, steerWidth, steerHeight);

  void (^place)(NSInteger, CGFloat, CGFloat, CGFloat, CGFloat) =
      ^(NSInteger action, CGFloat x, CGFloat y, CGFloat width, CGFloat height) {
        UIButton* b = self->_buttons[@(action)];
        b.frame = CGRectMake(x - width / 2, y - height / 2, width, height);
        b.layer.cornerRadius = 12;
      };
  const CGFloat buttonY = bottom - steerHeight - gap - step - key / 2;
  const CGFloat dpadX = left + steerWidth / 2;
  place(SDL_GAMEPAD_BUTTON_DPAD_UP, dpadX, buttonY - step, key, key);
  place(SDL_GAMEPAD_BUTTON_DPAD_DOWN, dpadX, buttonY + step, key, key);
  place(SDL_GAMEPAD_BUTTON_DPAD_LEFT, dpadX - step, buttonY, key, key);
  place(SDL_GAMEPAD_BUTTON_DPAD_RIGHT, dpadX + step, buttonY, key, key);

  const CGFloat gasWidth = 94 * scale;
  const CGFloat brakeWidth = 76 * scale;
  const CGFloat pedalHeight = 82 * scale;
  const CGFloat gasX = right - gasWidth / 2;
  const CGFloat brakeX = right - gasWidth - gap - brakeWidth / 2;
  const CGFloat pedalY = bottom - pedalHeight / 2;
  const CGFloat faceY = bottom - pedalHeight - gap - key / 2;
  place(kLeftTrigger, brakeX, pedalY, brakeWidth, pedalHeight);
  place(kRightTrigger, gasX, pedalY, gasWidth, pedalHeight);
  place(SDL_GAMEPAD_BUTTON_WEST, brakeX, faceY, brakeWidth, key);
  place(SDL_GAMEPAD_BUTTON_SOUTH, gasX, faceY, gasWidth, key);
  place(SDL_GAMEPAD_BUTTON_NORTH, brakeX, faceY - step, brakeWidth, key);
  place(SDL_GAMEPAD_BUTTON_EAST, gasX, faceY - step, gasWidth, key);

  const CGFloat utilityWidth = 68;
  const CGFloat utilityX = (utilityWidth + gap) / 2;
  const CGFloat utilityY = bottom - key / 2;
  place(SDL_GAMEPAD_BUTTON_RIGHT_STICK, center - utilityX, utilityY, utilityWidth, key);
  place(SDL_GAMEPAD_BUTTON_START, center + utilityX, utilityY, utilityWidth, key);
  place(SDL_GAMEPAD_BUTTON_LEFT_SHOULDER, center - utilityX, utilityY - step, utilityWidth, key);
  place(SDL_GAMEPAD_BUTTON_RIGHT_SHOULDER, center + utilityX, utilityY - step, utilityWidth, key);

  const CGRect area = [self controlLayoutArea];
  if (CGRectIsEmpty(area)) {
    return;
  }
  for (UIView* control in _controls.subviews) {
    NSArray<NSNumber*>* position = _savedPositions[[self layoutKey:control]];
    if (position.count != 2) {
      continue;
    }
    const auto x = position[0].doubleValue;
    const auto y = position[1].doubleValue;
    if (std::isfinite(x) && std::isfinite(y)) {
      const CGPoint center = CGPointMake(CGRectGetMinX(area) + x * CGRectGetWidth(area),
                                         CGRectGetMinY(area) + y * CGRectGetHeight(area));
      control.center = KeepControlInside(center, control.bounds.size, area);
    }
  }
}

- (CGRect)controlLayoutArea {
  return UIEdgeInsetsInsetRect(self.bounds,
      UIEdgeInsets{self.safeAreaInsets.top + 56, self.safeAreaInsets.left + 8,
                   self.safeAreaInsets.bottom + 8, self.safeAreaInsets.right + 8});
}

- (NSString*)layoutKey:(UIView*)control {
  return [NSString stringWithFormat:@"%ld", static_cast<long>(control.tag)];
}

- (void)setEditingLayout:(BOOL)editing {
  [self clearControls];
  SDL_UpdateJoysticks();
  _editingLayout = editing;
  _steering.editingLayout = editing;
  _layoutDrag.enabled = editing;
  _draggedControl = nil;
  for (UIView* control in _controls.subviews) {
    control.layer.borderWidth = editing ? 2 : 1;
  }
  [_layoutButton setTitle:editing ? @"Done" : @"Layout" forState:UIControlStateNormal];
  _resetButton.hidden = !editing;
  _displayMode.hidden = editing;
  _settingsButton.hidden = editing;
  [self setNeedsLayout];
}

- (void)toggleLayoutEditor {
  [self setEditingLayout:!_editingLayout];
}

- (void)resetLayout {
  [_savedPositions removeAllObjects];
  [NSUserDefaults.standardUserDefaults removeObjectForKey:kTouchLayoutPreference];
  [self setNeedsLayout];
}

- (void)dragControl:(UIPanGestureRecognizer*)drag {
  if (!_editingLayout) {
    return;
  }
  const CGRect area = [self controlLayoutArea];
  if (CGRectIsEmpty(area)) {
    return;
  }
  const auto state = drag.state;
  if (state == UIGestureRecognizerStateCancelled) {
    _draggedControl = nil;
    [self setNeedsLayout];
    return;
  }
  const CGPoint movement = [drag translationInView:_controls];
  if (state == UIGestureRecognizerStateBegan) {
    const CGPoint current = [drag locationInView:_controls];
    const CGPoint start = CGPointMake(current.x - movement.x, current.y - movement.y);
    for (UIView* control in _controls.subviews.reverseObjectEnumerator) {
      if (CGRectContainsPoint(control.frame, start)) {
        _draggedControl = control;
        [_controls bringSubviewToFront:control];
        break;
      }
    }
  }
  UIView* control = _draggedControl;
  if (!control) {
    return;
  }
  const CGPoint position = CGPointMake(control.center.x + movement.x, control.center.y + movement.y);
  control.center = KeepControlInside(position, control.bounds.size, area);
  [drag setTranslation:CGPointZero inView:_controls];
  if (state == UIGestureRecognizerStateEnded) {
    const double x = (control.center.x - CGRectGetMinX(area)) / CGRectGetWidth(area);
    const double y = (control.center.y - CGRectGetMinY(area)) / CGRectGetHeight(area);
    _savedPositions[[self layoutKey:control]] = @[@(x), @(y)];
    [NSUserDefaults.standardUserDefaults setObject:_savedPositions forKey:kTouchLayoutPreference];
    _draggedControl = nil;
  }
}

- (BOOL)setFillDisplay:(BOOL)fill {
  if (const auto setFill = MetalFunction<bool (*)(bool)>("RexMetalSetFillDisplay")) {
    return setFill(fill);
  }
  auto& settings = rex::GetSettingsRegistry();
  if (!settings.SetText(kLetterboxSetting, fill ? "false" : "true")) {
    return NO;
  }
  const auto setting = settings.Find(kLetterboxSetting);
  return setting && (*setting)->GetText() == (fill ? "false" : "true");
}

// Shown while the renderer compiles shaders, and a moment longer so that it does not flicker
// between bursts.
- (void)updateShaderBanner:(Clock::time_point)now {
  const auto backlog = MetalFunction<uint64_t (*)()>("RexMetalShaderBacklog");
  const uint64_t waiting = backlog ? backlog() : 0;
  if (waiting) {
    _lastShaderWork = now;
    _shaderBanner.text = [NSString stringWithFormat:@"Building shaders · %llu", waiting];
    _shaderBanner.hidden = NO;
  } else if (!_shaderBanner.hidden && now - _lastShaderWork > 700ms) {
    _shaderBanner.hidden = YES;
  }
}

- (void)updateDisplayMode {
  if (const auto getFill = MetalFunction<bool (*)()>("RexMetalGetFillDisplay")) {
    _displayMode.enabled = YES;
    _displayMode.selectedSegmentIndex = getFill() ? 1 : 0;
    return;
  }
  const auto setting = rex::GetSettingsRegistry().Find(kLetterboxSetting);
  _displayMode.enabled = setting.has_value();
  _displayMode.selectedSegmentIndex = setting && (*setting)->GetText() == "false" ? 1 : 0;
}

- (void)changeDisplayMode:(UISegmentedControl*)control {
  const BOOL fill = control.selectedSegmentIndex == 1;
  if ([self setFillDisplay:fill]) {
    [NSUserDefaults.standardUserDefaults setBool:fill forKey:kFillDisplayPreference];
  }
  [self updateDisplayMode];
}

- (void)setSteering:(CGFloat)value {
  if (!_stick) {
    return;
  }
  SDL_SetJoystickVirtualAxis(_stick, SDL_GAMEPAD_AXIS_LEFTX,
                            static_cast<Sint16>(value * SDL_JOYSTICK_AXIS_MAX));
}

- (void)setAction:(NSInteger)action pressed:(BOOL)pressed {
  if (!_stick) {
    return;
  }
  if (action == kLeftTrigger || action == kRightTrigger) {
    const auto axis = action == kLeftTrigger ? SDL_GAMEPAD_AXIS_LEFT_TRIGGER : SDL_GAMEPAD_AXIS_RIGHT_TRIGGER;
    SDL_SetJoystickVirtualAxis(_stick, axis, pressed ? SDL_JOYSTICK_AXIS_MAX : SDL_JOYSTICK_AXIS_MIN);
  } else {
    SDL_SetJoystickVirtualButton(_stick, static_cast<int>(action), pressed);
  }
}

- (void)pressed:(UIButton*)button {
  if (_editingLayout) {
    return;
  }
  button.backgroundColor = [UIColor colorWithWhite:0.44 alpha:0.72];
  [self setAction:button.tag pressed:YES];
}

- (void)released:(UIButton*)button {
  button.backgroundColor = [UIColor colorWithWhite:0.06 alpha:0.42];
  [self setAction:button.tag pressed:NO];
}

- (void)clearControls {
  [_steering reset];
  for (UIButton* button in _buttons.allValues) {
    [self released:button];
  }
}

- (void)connectTouchGamepad {
  SDL_VirtualJoystickDesc description;
  SDL_INIT_INTERFACE(&description);
  description.type = SDL_JOYSTICK_TYPE_GAMEPAD;
  description.naxes = SDL_GAMEPAD_AXIS_COUNT;
  description.nbuttons = SDL_GAMEPAD_BUTTON_COUNT;
  description.name = "NFS Rivals Touch Gamepad";
  _virtualID = SDL_AttachVirtualJoystick(&description);
  if (_virtualID) {
    _stick = SDL_OpenJoystick(_virtualID);
  }
  if (!_stick) {
    NSLog(@"Could not open the touch gamepad: %s", SDL_GetError());
    [self disconnectTouchGamepad];
    return;
  }
  [self clearControls];
  SDL_UpdateJoysticks();
  NSLog(@"NFS Rivals touch gamepad connected");
}

- (void)disconnectTouchGamepad {
  [self clearControls];
  if (_stick) {
    SDL_CloseJoystick(_stick);
    _stick = nullptr;
  }
  if (_virtualID) {
    SDL_DetachVirtualJoystick(_virtualID);
    _virtualID = 0;
  }
}

- (void)updateTouchGamepad {
  int count = 0;
  SDL_JoystickID* gamepads = SDL_GetGamepads(&count);
  if (!gamepads) {
    _controls.hidden = !_stick;
    _layoutButton.hidden = _controls.hidden;
    return;
  }
  bool physical = false;
  for (int i = 0; i < count; ++i) {
    if (!SDL_IsJoystickVirtual(gamepads[i])) {
      physical = true;
      break;
    }
  }
  SDL_free(gamepads);
  if (physical && _stick) {
    if (_editingLayout) {
      [self setEditingLayout:NO];
    }
    [self disconnectTouchGamepad];
  } else if (!physical && !_stick) {
    [self connectTouchGamepad];
  }
  _controls.hidden = physical || !_stick;
  _layoutButton.hidden = _controls.hidden;
}

- (void)refresh {
  const auto now = Clock::now();
  if (now - _lastGamepadCheck >= 100ms) {
    [self updateTouchGamepad];
    [self updateShaderBanner:now];
    _lastGamepadCheck = now;
  }
  if (now - _lastSample < 500ms) {
    return;
  }
  const double cpu = CpuSeconds();
  const auto metalBusy = MetalFunction<uint64_t (*)()>("RexMetalGpuBusyNanoseconds");
  const uint64_t gpu = metalBusy ? metalBusy() : ReXGpuBusyNanoseconds();
  const double seconds = std::chrono::duration<double>(now - _lastSample).count();
  NSProcessInfo* process = NSProcessInfo.processInfo;
  const auto cores = std::max<NSUInteger>(1, process.activeProcessorCount);
  const double cpuPercent = _lastCpu < 0 || cpu < _lastCpu ? -1 : (cpu - _lastCpu) * 100 / (seconds * cores);
  const double gpuPercent = _lastGpu == 0 || gpu < _lastGpu ? -1 : (gpu - _lastGpu) / (seconds * 1e7);
  const double memory = MemoryMiB();
  const auto frame = _graphics->GetFrameStats();
  NSString* ram = memory < 0 ? @"—" : [NSString stringWithFormat:@"%.2f GB", memory / 1024];
  _stats.text = [NSString stringWithFormat:@"FPS %5.1f\nCPU %@\nGPU %@\nRAM %@\nHEAT %@", frame.fps,
                  Percentage(cpuPercent), Percentage(gpuPercent), ram, ThermalLabel(process.thermalState)];
  _lastSample = now;
  _lastCpu = cpu;
  _lastGpu = gpu;
}

- (void)disconnect {
  [[NSNotificationCenter defaultCenter] removeObserver:self];
  [self disconnectTouchGamepad];
  [self removeFromSuperview];
}
@end
