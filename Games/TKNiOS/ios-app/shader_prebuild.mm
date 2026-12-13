#import "shader_prebuild.h"

#include <dlfcn.h>

#include <cstdint>

namespace {

UILabel* g_count = nil;
UIProgressView* g_bar = nil;

NSString* ShareableShaderFolder() {
  NSString* caches =
      NSSearchPathForDirectoriesInDomains(NSCachesDirectory, NSUserDomainMask, YES).firstObject;
  return [caches stringByAppendingPathComponent:@"rexgpu-xenos-metal/shaders/shareable"];
}

unsigned long long FileSize(NSString* path) {
  NSDictionary* attributes = [NSFileManager.defaultManager attributesOfItemAtPath:path error:nil];
  return attributes ? attributes.fileSize : 0;
}

// Called by the driver from the thread launching the title, which is the main thread here: it
// updates the screen and lets the run loop draw it before the driver checks again.
void ShowProgress(uint64_t done, uint64_t total) {
  void (^update)(void) = ^{
    g_bar.progress = total ? static_cast<float>(done) / static_cast<float>(total) : 0.0f;
    g_count.text = total ? [NSString stringWithFormat:@"%llu of %llu",
                                                      static_cast<unsigned long long>(done),
                                                      static_cast<unsigned long long>(total)]
                         : @"Reading the shader store";
  };
  if (NSThread.isMainThread) {
    update();
    [NSRunLoop.currentRunLoop runMode:NSDefaultRunLoopMode
                           beforeDate:[NSDate dateWithTimeIntervalSinceNow:0.03]];
  } else {
    dispatch_async(dispatch_get_main_queue(), update);
  }
}

}  // namespace

void SeedShaderStore() {
  NSString* bundled = [NSBundle.mainBundle.resourcePath stringByAppendingPathComponent:@"ShaderStore"];
  NSArray<NSString*>* files = [NSFileManager.defaultManager contentsOfDirectoryAtPath:bundled
                                                                                error:nil];
  if (files.count == 0) {
    return;
  }
  NSString* folder = ShareableShaderFolder();
  [NSFileManager.defaultManager createDirectoryAtPath:folder
                          withIntermediateDirectories:YES
                                           attributes:nil
                                                error:nil];
  for (NSString* name in files) {
    NSString* source = [bundled stringByAppendingPathComponent:name];
    NSString* target = [folder stringByAppendingPathComponent:name];
    // The renderer adds every new shader it meets to these files, so a larger file on the phone
    // already holds what the bundled one does.
    if (FileSize(target) >= FileSize(source)) {
      continue;
    }
    [NSFileManager.defaultManager removeItemAtPath:target error:nil];
    NSError* error = nil;
    if ([NSFileManager.defaultManager copyItemAtPath:source toPath:target error:&error]) {
      NSLog(@"Shader store: seeded %@ (%llu bytes)", name, FileSize(target));
    } else {
      NSLog(@"Shader store: could not seed %@: %@", name, error);
    }
  }
}

UIView* BeginShaderPrebuild(UIWindow* window) {
  NSString* path = [NSBundle.mainBundle.privateFrameworksPath
      stringByAppendingPathComponent:@"librexgpu-xenos-metal.dylib"];
  void* driver = dlopen(path.fileSystemRepresentation, RTLD_NOLOAD | RTLD_LAZY);
  using SetPrebuild = void (*)(bool, void (*)(uint64_t, uint64_t));
  const auto setPrebuild =
      driver ? reinterpret_cast<SetPrebuild>(dlsym(driver, "RexMetalSetShaderPrebuild")) : nullptr;
  if (!setPrebuild || !window) {
    return nil;
  }

  UIView* screen = [[UIView alloc] initWithFrame:window.bounds];
  screen.autoresizingMask = UIViewAutoresizingFlexibleWidth | UIViewAutoresizingFlexibleHeight;
  screen.backgroundColor = UIColor.blackColor;

  UILabel* title = [[UILabel alloc] init];
  title.text = @"Building shaders";
  title.font = [UIFont systemFontOfSize:24 weight:UIFontWeightSemibold];
  title.textColor = UIColor.whiteColor;

  UILabel* note = [[UILabel alloc] init];
  note.text = @"Tekken 6 builds all of its graphics shaders before the game starts, so it does not "
              @"stutter on them while you play. The first launch takes longest.";
  note.font = [UIFont systemFontOfSize:14];
  note.textColor = [UIColor colorWithWhite:0.75 alpha:1];
  note.numberOfLines = 0;
  note.textAlignment = NSTextAlignmentCenter;

  g_bar = [[UIProgressView alloc] initWithProgressViewStyle:UIProgressViewStyleDefault];
  g_bar.progressTintColor = UIColor.systemOrangeColor;

  g_count = [[UILabel alloc] init];
  g_count.text = @"Reading the shader store";
  g_count.font = [UIFont monospacedDigitSystemFontOfSize:14 weight:UIFontWeightRegular];
  g_count.textColor = [UIColor colorWithWhite:0.75 alpha:1];

  UIStackView* stack = [[UIStackView alloc] initWithArrangedSubviews:@[ title, note, g_bar, g_count ]];
  stack.axis = UILayoutConstraintAxisVertical;
  stack.alignment = UIStackViewAlignmentCenter;
  stack.spacing = 14;
  stack.translatesAutoresizingMaskIntoConstraints = NO;
  [screen addSubview:stack];
  [NSLayoutConstraint activateConstraints:@[
    [stack.centerXAnchor constraintEqualToAnchor:screen.centerXAnchor],
    [stack.centerYAnchor constraintEqualToAnchor:screen.centerYAnchor],
    [stack.widthAnchor constraintEqualToConstant:420],
    [note.widthAnchor constraintEqualToAnchor:stack.widthAnchor],
    [g_bar.widthAnchor constraintEqualToAnchor:stack.widthAnchor],
  ]];
  [window addSubview:screen];
  UIApplication.sharedApplication.idleTimerDisabled = YES;

  setPrebuild(true, &ShowProgress);
  ShowProgress(0, 0);
  return screen;
}

void EndShaderPrebuild(UIView* screen) {
  [screen removeFromSuperview];
  g_bar = nil;
  g_count = nil;
}
