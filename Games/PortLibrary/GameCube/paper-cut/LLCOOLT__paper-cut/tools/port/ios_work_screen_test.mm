// Simulator check of the start's data step screen (port/ios/ios_work_screen.m) with the real backup
// (port/settings/features/app_data_core.cpp): a user folder of ~300 MB made in the app's Documents, then the
// first start's backup run under the screen, as the game's start does (app_move.cpp). Prints "[test] ..." lines.
// Build: tools/port/ios_work_screen_test.sh on the Mac (xcrun clang for the simulator).
#import <UIKit/UIKit.h>
#include "port/app_data_core.h"
#include "port/ios_pc.h"
#include <chrono>
#include <unistd.h>
#include <cstdio>
#include <string>
#include <vector>

static appdata::Places places() {
  NSString* docs = NSSearchPathForDirectoriesInDomains(NSDocumentDirectory, NSUserDomainMask, YES).firstObject;
  appdata::Places p;
  p.user = std::string(docs.UTF8String) + "/Saves";
  p.backups = std::string(docs.UTF8String) + "/Backups";
  p.work = std::string(docs.UTF8String) + "/.papercut-move";
  p.staging = std::string(docs.UTF8String) + "/.papercut-move-staging";
  return p;
}

static std::string sNotice;
static void work(void*) {
  sNotice = appdata::atStart(places());
  usleep(5000000); // (the screen kept up a while longer, for the screenshots)
}
static int poll(char* line, int size) {
  std::string step;
  const int percent = appdata::progress(step);
  std::snprintf(line, size_t(size), "%s", step.c_str());
  return percent;
}

@interface TestDelegate : UIResponder <UIApplicationDelegate>
@property(strong, nonatomic) UIWindow* window;
@end

@implementation TestDelegate
- (BOOL)application:(UIApplication*)app didFinishLaunchingWithOptions:(NSDictionary*)options {
  dispatch_async(dispatch_get_main_queue(), ^{
    const appdata::Places p = places();
    NSFileManager* fm = [NSFileManager defaultManager];
    [fm createDirectoryAtPath:@(p.user.c_str()) withIntermediateDirectories:YES attributes:nil error:nil];
    if (![fm fileExistsAtPath:@((p.user + "/settings.txt").c_str())]) {
      [fm createDirectoryAtPath:@((p.user + "/USA/Card A").c_str()) withIntermediateDirectories:YES attributes:nil error:nil];
      [fm createDirectoryAtPath:@((p.user + "/textures").c_str()) withIntermediateDirectories:YES attributes:nil error:nil];
      NSString* lang = [NSProcessInfo processInfo].environment[@"TEST_MENU_LANGUAGE"] ?: @"0";
      [[NSString stringWithFormat:@"skip_intro=1\nvolume=80\nmenu_language=%@\n", lang] writeToFile:@((p.user + "/settings.txt").c_str()) atomically:YES encoding:NSUTF8StringEncoding error:nil];
      std::vector<char> gci(0x40 + 17 * 0x2000, 7);
      std::memcpy(gci.data(), "G8ME01", 6);
      [[NSData dataWithBytes:gci.data() length:gci.size()] writeToFile:@((p.user + "/USA/Card A/01-G8ME-mariost_save_file.gci").c_str()) atomically:YES];
      std::vector<char> big(10 << 20);
      for (size_t i = 0; i < big.size(); i++) big[i] = char(i * 131 + 17);
      for (int i = 0; i < 30; i++) { // 300 MB of a texture pack
        [[NSData dataWithBytes:big.data() length:big.size()] writeToFile:[NSString stringWithFormat:@"%s/textures/t%02d.png", p.user.c_str(), i] atomically:NO];
      }
    }
    std::printf("[test] needsWork %d\n", appdata::needsWork(p) ? 1 : 0);
    fflush(stdout);
    const auto t0 = std::chrono::steady_clock::now();
    portIosRunWithScreen(work, nullptr, poll, (p.user + "/settings.txt").c_str());
    const long ms = long(std::chrono::duration_cast<std::chrono::milliseconds>(std::chrono::steady_clock::now() - t0).count());
    std::printf("[test] done in %ld ms: %s\n[test] backups:\n%s[test] needsWork after %d\n", ms, sNotice.c_str(),
                appdata::listBackups(p).c_str(), appdata::needsWork(p) ? 1 : 0);
    fflush(stdout);
    UIViewController* vc = [[UIViewController alloc] init];
    vc.view.backgroundColor = [UIColor darkGrayColor];
    UILabel* l = [[UILabel alloc] initWithFrame:CGRectMake(20, 200, 360, 60)];
    l.text = @"(the game would start here)";
    l.textColor = [UIColor whiteColor];
    [vc.view addSubview:l];
    self.window.rootViewController = vc;
    [self.window makeKeyAndVisible];
  });
  self.window = [[UIWindow alloc] initWithFrame:[UIScreen mainScreen].bounds];
  self.window.rootViewController = [[UIViewController alloc] init];
  self.window.rootViewController.view.backgroundColor = [UIColor blueColor];
  [self.window makeKeyAndVisible];
  return YES;
}
@end

int main(int argc, char* argv[]) {
  @autoreleasepool {
    return UIApplicationMain(argc, argv, nil, NSStringFromClass([TestDelegate class]));
  }
}
