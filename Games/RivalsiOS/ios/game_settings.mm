#import "background_shaders.h"
#import "game_settings.h"

#include "../renderer_options.h"

#include <algorithm>
#include <span>
#include <string_view>

#include <rex/chrono.h>
#include <rex/settings_registry.h>

namespace {
struct Choice {
  const char* title;
  const char* value;
};

struct GraphicsOption {
  const char* title;
  const char* setting;
  const char* pairedSetting;
  std::span<const Choice> choices;
  bool restart;
};

constexpr Choice kResolution[] = {{"1×", "1"}, {"2×", "2"}};
constexpr Choice kAntialiasing[] = {{"Off", "none"}, {"FXAA", "fxaa"}};
constexpr Choice kFrameRate[] = {{"Unlimited", "0"}, {"30 FPS", "30"}, {"60 FPS", "60"}};
constexpr Choice kReadback[] = {{"Off", "none"}, {"Fast", "fast"}, {"Full", "full"}};
constexpr Choice kTextureCompatibility[] = {{"Off", "false"}, {"On", "true"}};
constexpr Choice kTextureFiltering[] = {{"Game", "-1"}, {"Off", "0"}, {"2×", "2"}, {"4×", "3"}};
constexpr Choice kCommandBatching[] = {{"Off", "true"}, {"On", "false"}};
constexpr Choice kDisplayDensity[] = {{"Reduced", "false"}, {"Native", "true"}};
constexpr Choice kGammaTarget[] = {{"sRGB", "false"}, {"16-bit", "true"}};
constexpr GraphicsOption kGraphicsOptions[] = {
    {"Frame Rate Limit", "gpu.frame_limit", nullptr, kFrameRate, false},
    {"GPU Readback", "gpu.xenos.readback_resolve", nullptr, kReadback, false},
    {"Texture Fetch Compatibility", "gpu.xenos.allow_invalid_fetch_constants", nullptr,
     kTextureCompatibility, false},
    {"Anisotropic Filtering", "gpu.anisotropic_override", nullptr, kTextureFiltering, false},
    {"GPU Command Batching", "gpu.vulkan.submit_on_primary_buffer_end", nullptr, kCommandBatching, false},
    {"Display Output (Next Launch)", "ui.sdl.high_pixel_density", nullptr, kDisplayDensity, true},
    {"Gamma Target (Next Launch)", "gpu.xenos.gamma_render_target_as_unorm16", nullptr, kGammaTarget, true},
    {"Render Resolution (Next Launch)", "gpu.resolution_scale_x", "gpu.resolution_scale_y",
     kResolution, true},
    {"Antialiasing (Next Launch)", "gpu.xenos.swap_post_effect", nullptr, kAntialiasing, true},
};

NSString* SettingKey(const GraphicsOption& option) {
  return [@"ReXGlue." stringByAppendingString:[NSString stringWithUTF8String:option.setting]];
}

const Choice* SavedChoice(const GraphicsOption& option) {
  NSString* stored = [NSUserDefaults.standardUserDefaults stringForKey:SettingKey(option)];
  if (!stored) {
    return nullptr;
  }
  const std::string_view value(stored.UTF8String);
  const auto match = std::ranges::find_if(option.choices,
      [value](const Choice& choice) { return choice.value == value; });
  return match == option.choices.end() ? nullptr : &*match;
}

UILabel* Label(NSString* title) {
  UILabel* label = [UILabel new];
  label.text = title;
  label.font = [UIFont preferredFontForTextStyle:UIFontTextStyleSubheadline];
  label.numberOfLines = 0;
  return label;
}

UIStackView* OptionRow(NSString* title, UISegmentedControl* control) {
  control.accessibilityLabel = title;
  UIStackView* row = [[UIStackView alloc] initWithArrangedSubviews:@[Label(title), control]];
  row.axis = UILayoutConstraintAxisVertical;
  row.spacing = 5;
  return row;
}

NSInteger SelectedChoice(const GraphicsOption& option, std::string_view value) {
  const auto selected = std::ranges::find_if(option.choices,
      [value](const Choice& choice) { return value == choice.value; });
  return selected == option.choices.end() ? UISegmentedControlNoSegment
                                          : selected - option.choices.begin();
}

void AddGraphicsOptions(UIStackView* content) {
  auto& settings = rex::GetSettingsRegistry();
  for (const GraphicsOption& option : kGraphicsOptions) {
    const auto setting = settings.Find(option.setting);
    if (!setting) {
      continue;
    }
    NSMutableArray<NSString*>* titles = [NSMutableArray array];
    for (const Choice& choice : option.choices) {
      [titles addObject:[NSString stringWithUTF8String:choice.title]];
    }
    UISegmentedControl* control = [[UISegmentedControl alloc] initWithItems:titles];
    const Choice* saved = option.restart ? SavedChoice(option) : nullptr;
    control.selectedSegmentIndex = SelectedChoice(option, saved ? saved->value : (*setting)->GetText());
    [control addAction:[UIAction actionWithHandler:^(UIAction* action) {
      UISegmentedControl* sender = (UISegmentedControl*)action.sender;
      const NSInteger index = sender.selectedSegmentIndex;
      if (index < 0 || static_cast<size_t>(index) >= option.choices.size()) {
        return;
      }
      const Choice& choice = option.choices[index];
      auto& registry = rex::GetSettingsRegistry();
      if (option.restart || registry.SetText(option.setting, choice.value)) {
        [NSUserDefaults.standardUserDefaults setObject:[NSString stringWithUTF8String:choice.value]
                                               forKey:SettingKey(option)];
      } else if (const auto current = registry.Find(option.setting)) {
        sender.selectedSegmentIndex = SelectedChoice(option, (*current)->GetText());
      }
    }] forControlEvents:UIControlEventValueChanged];
    [content addArrangedSubview:OptionRow([NSString stringWithUTF8String:option.title], control)];
  }
}

void AddSpeedOption(UIStackView* content) {
  UISegmentedControl* control = [[UISegmentedControl alloc] initWithItems:@[@"Half", @"Normal", @"Double"]];
  constexpr double speeds[] = {0.5, 1.0, 2.0};
  const double current = rex::Clock::GetGuestTimeScalar();
  const auto selected = std::ranges::find(speeds, current);
  control.selectedSegmentIndex = selected == std::end(speeds) ? UISegmentedControlNoSegment : selected - speeds;
  const auto scaling = rex::GetSettingsRegistry().Find("clock.no_scaling");
  control.enabled = scaling && (*scaling)->GetText() == "false";
  [control addAction:[UIAction actionWithHandler:^(UIAction* action) {
    const auto index = ((UISegmentedControl*)action.sender).selectedSegmentIndex;
    if (index != UISegmentedControlNoSegment) {
      rex::Clock::SetGuestTimeScalar(speeds[index]);
    }
  }] forControlEvents:UIControlEventValueChanged];
  [content addArrangedSubview:OptionRow(@"Game Speed", control)];
}
}  // namespace

void AppendGraphicsPreferences(std::vector<std::string>& arguments) {
  for (const GraphicsOption& option : kGraphicsOptions) {
    if (const Choice* choice = SavedChoice(option)) {
      arguments.emplace_back(std::string("--") + option.setting + "=" + choice->value);
      if (option.pairedSetting) {
        arguments.emplace_back(std::string("--") + option.pairedSetting + "=" + choice->value);
      }
    }
  }
}

UIView* RivalsSettingsPanel(BOOL showHUD, void (^setHUDVisible)(BOOL), dispatch_block_t dismiss) {
  UIView* backdrop = [UIView new];
  backdrop.overrideUserInterfaceStyle = UIUserInterfaceStyleDark;
  backdrop.backgroundColor = [UIColor colorWithWhite:0 alpha:0.46];
  backdrop.accessibilityViewIsModal = YES;

  UIView* card = [UIView new];
  card.backgroundColor = UIColor.systemBackgroundColor;
  card.layer.cornerRadius = 18;
  card.clipsToBounds = YES;
  card.translatesAutoresizingMaskIntoConstraints = NO;
  [backdrop addSubview:card];

  UILabel* heading = Label(@"Settings");
  heading.font = [UIFont preferredFontForTextStyle:UIFontTextStyleTitle2];
  heading.accessibilityTraits |= UIAccessibilityTraitHeader;
  UIButton* done = [UIButton buttonWithType:UIButtonTypeSystem primaryAction:
      [UIAction actionWithTitle:@"Done" image:nil identifier:nil handler:^(__kindof UIAction*) { dismiss(); }]];
  [done setContentHuggingPriority:UILayoutPriorityRequired forAxis:UILayoutConstraintAxisHorizontal];
  UIStackView* header = [[UIStackView alloc] initWithArrangedSubviews:@[heading, done]];
  header.alignment = UIStackViewAlignmentCenter;
  header.translatesAutoresizingMaskIntoConstraints = NO;
  [card addSubview:header];

  UIScrollView* scroll = [UIScrollView new];
  scroll.translatesAutoresizingMaskIntoConstraints = NO;
  [card addSubview:scroll];
  UIStackView* content = [UIStackView new];
  content.axis = UILayoutConstraintAxisVertical;
  content.spacing = 12;
  content.translatesAutoresizingMaskIntoConstraints = NO;
  [scroll addSubview:content];

  UISwitch* hud = [UISwitch new];
  hud.on = showHUD;
  hud.accessibilityLabel = @"Performance HUD";
  [hud addAction:[UIAction actionWithHandler:^(UIAction* action) {
    setHUDVisible(((UISwitch*)action.sender).isOn);
  }] forControlEvents:UIControlEventValueChanged];
  [hud setContentHuggingPriority:UILayoutPriorityRequired forAxis:UILayoutConstraintAxisHorizontal];
  UIStackView* hudRow = [[UIStackView alloc] initWithArrangedSubviews:@[Label(@"Performance HUD"), hud]];
  hudRow.alignment = UIStackViewAlignmentCenter;
  [content addArrangedSubview:hudRow];
  AddGraphicsOptions(content);
  AddSpeedOption(content);

  UISwitch* background = background_shaders::Control(rivals::kBackgroundByDefault);
  background.accessibilityLabel = @"Background shader compilation";
  [background setContentHuggingPriority:UILayoutPriorityRequired forAxis:UILayoutConstraintAxisHorizontal];
  UIStackView* backgroundRow = [[UIStackView alloc]
      initWithArrangedSubviews:@[Label(@"Background shader compilation"), background]];
  backgroundRow.alignment = UIStackViewAlignmentCenter;
  [content addArrangedSubview:backgroundRow];
  [content addArrangedSubview:background_shaders::Help()];

  UILayoutGuide* safe = backdrop.safeAreaLayoutGuide;
  NSLayoutConstraint* width = [card.widthAnchor constraintEqualToConstant:450];
  NSLayoutConstraint* height = [card.heightAnchor constraintEqualToConstant:425];
  width.priority = UILayoutPriorityDefaultHigh;
  height.priority = UILayoutPriorityDefaultHigh;
  [NSLayoutConstraint activateConstraints:@[
    width, height,
    [card.centerXAnchor constraintEqualToAnchor:safe.centerXAnchor],
    [card.centerYAnchor constraintEqualToAnchor:safe.centerYAnchor],
    [card.widthAnchor constraintLessThanOrEqualToAnchor:safe.widthAnchor constant:-24],
    [card.heightAnchor constraintLessThanOrEqualToAnchor:safe.heightAnchor constant:-16],
    [header.topAnchor constraintEqualToAnchor:card.topAnchor constant:5],
    [header.leadingAnchor constraintEqualToAnchor:card.leadingAnchor constant:16],
    [header.trailingAnchor constraintEqualToAnchor:card.trailingAnchor constant:-16],
    [done.heightAnchor constraintGreaterThanOrEqualToConstant:44],
    [done.widthAnchor constraintGreaterThanOrEqualToConstant:48],
    [scroll.topAnchor constraintEqualToAnchor:header.bottomAnchor constant:4],
    [scroll.leadingAnchor constraintEqualToAnchor:card.leadingAnchor],
    [scroll.trailingAnchor constraintEqualToAnchor:card.trailingAnchor],
    [scroll.bottomAnchor constraintEqualToAnchor:card.bottomAnchor],
    [content.topAnchor constraintEqualToAnchor:scroll.contentLayoutGuide.topAnchor constant:8],
    [content.bottomAnchor constraintEqualToAnchor:scroll.contentLayoutGuide.bottomAnchor constant:-16],
    [content.leadingAnchor constraintEqualToAnchor:scroll.contentLayoutGuide.leadingAnchor constant:16],
    [content.trailingAnchor constraintEqualToAnchor:scroll.contentLayoutGuide.trailingAnchor constant:-16],
    [content.widthAnchor constraintEqualToAnchor:scroll.frameLayoutGuide.widthAnchor constant:-32],
  ]];
  return backdrop;
}
