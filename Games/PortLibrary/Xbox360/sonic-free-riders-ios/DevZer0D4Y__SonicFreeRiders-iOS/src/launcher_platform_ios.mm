// The launcher's platform side on iOS. The launcher and the game share one
// app: start_game puts the player's settings in the environment, and once the
// launcher has closed its window run_game loads the game library
// (FreeRidersGame.dylib) and calls it. The runtime reads its settings while
// that library loads, so every run gets them fresh, as Android's game process
// does. Files are picked with the system's document picker, which hands out
// security-scoped URLs that stay open while the launcher runs.
#include "launcher_platform.h"
#include "imgui.h"
#include <SDL.h>
#include <SDL_syswm.h>
#include <dlfcn.h>
#include <fcntl.h>
#include <unistd.h>
#include <algorithm>
#include <cerrno>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <fstream>
#include <string>
#include <vector>

#import <Foundation/Foundation.h>
#import <QuartzCore/QuartzCore.h>
#import <UIKit/UIKit.h>
#import <UniformTypeIdentifiers/UniformTypeIdentifiers.h>

// Keeps the documents the player picked readable while the launcher runs.
static NSMutableArray<NSURL*>* scoped_urls;

@interface SFRDocumentPickerDelegate : NSObject <UIDocumentPickerDelegate>
@property(nonatomic) BOOL finished;
@property(nonatomic, strong) NSURL* picked;
@end

@implementation SFRDocumentPickerDelegate
- (void)documentPicker:(UIDocumentPickerViewController*)controller didPickDocumentsAtURLs:(NSArray<NSURL*>*)urls {
    self.picked = urls.firstObject;
    self.finished = YES;
}
- (void)documentPickerWasCancelled:(UIDocumentPickerViewController*)controller {
    self.finished = YES;
}
@end

namespace sfr::launcher {
namespace fs = std::filesystem;
namespace {
std::string utf8(const fs::path& path) {
    const auto text = path.u8string();
    return std::string(text.begin(), text.end());
}

fs::path documents_directory() {
    @autoreleasepool {
        NSURL* documents = [[NSFileManager defaultManager] URLsForDirectory:NSDocumentDirectory
                                                                  inDomains:NSUserDomainMask].firstObject;
        return documents ? fs::path(documents.fileSystemRepresentation) : fs::current_path();
    }
}

fs::path bundle_resources() {
    @autoreleasepool {
        return fs::path([NSBundle mainBundle].resourcePath.fileSystemRepresentation);
    }
}

UIViewController* presenting_controller() {
    UIWindow* key = nil;
    for (UIScene* scene in UIApplication.sharedApplication.connectedScenes) {
        if (![scene isKindOfClass:[UIWindowScene class]]) continue;
        for (UIWindow* window in ((UIWindowScene*)scene).windows) {
            if (window.isKeyWindow) { key = window; break; }
            if (!key && !window.hidden) key = window;
        }
        if (key) break;
    }
    UIViewController* controller = key.rootViewController;
    while (controller.presentedViewController) controller = controller.presentedViewController;
    return controller;
}

// The game, once the launcher has made way for it (run_game).
struct PendingGame {
    bool requested = false;
    fs::path directory;
    std::vector<std::string> arguments;
};
PendingGame pending;

UIWindow* uikit_window(void* sdl_window) {
    SDL_SysWMinfo info{};
    SDL_VERSION(&info.version);
    if (!sdl_window || !SDL_GetWindowWMInfo(static_cast<SDL_Window*>(sdl_window), &info)) return nil;
    return info.info.uikit.window;
}

class InProcessGame final : public GameProcess {
public:
    // The game takes over the app; the launcher never waits for it.
    std::optional<uint32_t> exit_code() override { return std::nullopt; }
};
}

fs::path launcher_directory() { return documents_directory(); }

bool can_pick_folders() { return true; }

std::optional<fs::path> pick_path(const fs::path& start, bool folders, FileFilter filter) {
    struct ReleaseKeys {
        ~ReleaseKeys() { ImGui::GetIO().ClearInputKeys(); }
    } release_keys;
    (void)filter;  // disc images and models have no common type; any file can be picked
    @autoreleasepool {
        UIViewController* presenter = presenting_controller();
        if (!presenter) return std::nullopt;
        UIDocumentPickerViewController* picker =
            [[UIDocumentPickerViewController alloc] initForOpeningContentTypes:@[folders ? UTTypeFolder : UTTypeItem]
                                                                        asCopy:NO];
        picker.allowsMultipleSelection = NO;
        std::error_code error;
        const fs::path begin = fs::is_directory(start, error) ? start : start.parent_path();
        if (!begin.empty())
            picker.directoryURL = [NSURL fileURLWithFileSystemRepresentation:begin.c_str() isDirectory:YES relativeToURL:nil];
        SFRDocumentPickerDelegate* delegate = [SFRDocumentPickerDelegate new];
        picker.delegate = delegate;
        [presenter presentViewController:picker animated:YES completion:nil];
        // The launcher runs on the main thread: keep the run loop going (and
        // with it the picker) until the player has chosen.
        while (!delegate.finished) CFRunLoopRunInMode(kCFRunLoopDefaultMode, 0.02, true);
        NSURL* url = delegate.picked;
        if (!url) return std::nullopt;
        if ([url startAccessingSecurityScopedResource]) {
            if (!scoped_urls) scoped_urls = [NSMutableArray new];
            [scoped_urls addObject:url];
        }
        return fs::path(url.fileSystemRepresentation);
    }
}

std::string source_name(const fs::path& source) { return utf8(source.filename()); }

bool copy_picked_file(const fs::path& from, const fs::path& to) {
    const int input = open(from.c_str(), O_RDONLY | O_CLOEXEC);
    if (input < 0) return false;
    const fs::path partial = fs::path(to).concat(".partial");
    std::ofstream out(partial, std::ios::binary | std::ios::trunc);
    std::vector<char> buffer(1 << 20);
    bool ok = bool(out);
    for (ssize_t got; ok && (got = read(input, buffer.data(), buffer.size())) != 0;) {
        if (got < 0) { if (errno == EINTR) continue; ok = false; break; }
        ok = bool(out.write(buffer.data(), got));
    }
    close(input);
    ok = ok && bool(out.flush());
    out.close();
    std::error_code error;
    if (ok) fs::rename(partial, to, error);
    if (!ok || error) fs::remove(partial, error);
    return ok && !error;
}

fs::path game_program(const fs::path&) { return {}; }

fs::path bundled_shader_pack() {
    std::error_code error;
    const fs::path pack = bundle_resources() / "shaders.pack";
    return fs::is_regular_file(pack, error) ? pack : fs::path();
}

bool quit_with_game() { return true; }

std::unique_ptr<GameProcess> start_game(const LauncherSettings& settings, const fs::path& directory, const fs::path& log) {
    (void)log;  // the game writes game.log itself (ios_main.cpp)
    const auto environment = game_environment(settings, directory);
    {
        // As the Android launcher leaves it: what the last start used.
        std::ofstream env(directory / "settings.env", std::ios::binary | std::ios::trunc);
        env << "# Written by the launcher at each start.\n";
        for (const auto& [name, value] : environment) env << name << '=' << value << '\n';
    }
    for (const auto& [name, value] : environment) {
        if (value.empty()) unsetenv(name.c_str());
        else setenv(name.c_str(), value.c_str(), 1);
    }
    // Test options without a new build: NAME=VALUE lines in Documents/extra.env
    // (# starts a comment) are set after the launcher's own, so they win.
    if (std::ifstream extra(directory / "extra.env"); extra) {
        for (std::string line; std::getline(extra, line);) {
            if (!line.empty() && line.back() == '\r') line.pop_back();
            const size_t equals = line.find('=');
            if (line.empty() || line[0] == '#' || equals == std::string::npos || equals == 0) continue;
            setenv(line.substr(0, equals).c_str(), line.substr(equals + 1).c_str(), 1);
        }
    }
    setenv("SFR_SAVE_DIRECTORY", utf8(directory / "save").c_str(), 1);
    // A shaders.pack the player copied into Documents wins over the app's own.
    std::error_code error;
    const fs::path pack = fs::is_regular_file(directory / "shaders.pack", error) ? directory / "shaders.pack"
                                                                                : bundle_resources() / "shaders.pack";
    setenv("SFR_SHADER_PACK", utf8(pack).c_str(), 1);
    pending.requested = true;
    pending.directory = directory;
    pending.arguments = {"FreeRiders"};
    for (const auto& argument : game_arguments(settings)) pending.arguments.push_back(utf8(fs::path(argument)));
    return std::make_unique<InProcessGame>();
}

bool game_requested() { return pending.requested; }

int run_game() {
    std::error_code error;
    fs::current_path(pending.directory, error);
    const fs::path library = fs::path([NSBundle mainBundle].privateFrameworksPath.fileSystemRepresentation) /
                             "FreeRidersGame.dylib";
    void* handle = dlopen(library.c_str(), RTLD_NOW | RTLD_LOCAL);
    using Entry = int (*)(int, char**);
    Entry entry = handle ? reinterpret_cast<Entry>(dlsym(handle, "sfr_ios_game_entry")) : nullptr;
    if (!entry) {
        const char* reason = handle ? "the game library has no entry point" : dlerror();
        if (FILE* log = std::fopen("game.log", "w")) {
            std::fprintf(log, "STOP game-library %s\n", reason ? reason : "cannot be loaded");
            std::fclose(log);
        }
        SDL_ShowSimpleMessageBox(SDL_MESSAGEBOX_ERROR, "Free Riders Recompiled",
                                 reason ? reason : "The game library cannot be loaded.", nullptr);
        return 1;
    }
    std::vector<char*> argv;
    for (auto& argument : pending.arguments) argv.push_back(argument.data());
    argv.push_back(nullptr);
    return entry(int(argv.size() - 1), argv.data());
}

bool can_open_log() { return false; }
void open_log(const fs::path&) {}

void open_url(const char* url) { SDL_OpenURL(url); }

void handle_event(const void*) {}

FontFiles font_files() {
    // Roboto travels with the app (Apache License 2.0); the system's Chinese
    // faces are TrueType collections ImGui can read.
    const fs::path fonts = bundle_resources() / "fonts";
    const std::vector<fs::path> chinese{"/System/Library/Fonts/LanguageSupport/PingFang.ttc",
                                        "/System/Library/Fonts/Core/PingFang.ttc",
                                        "/System/Library/Fonts/CoreAddition/PingFang.ttc"};
    return {{fonts / "Roboto-Regular.ttf"},
            {fonts / "Roboto-Medium.ttf", fonts / "Roboto-Regular.ttf"},
            {fonts / "Roboto-BlackItalic.ttf", fonts / "Roboto-Medium.ttf"},
            chinese, chinese};
}

int ui_language() {
    int language = 0;
    if (SDL_Locale* locales = SDL_GetPreferredLocales()) {
        if (locales[0].language && std::string(locales[0].language) == "zh") language = 1;
        SDL_free(locales);
    }
    return language;
}

void prepare_window(void* sdl_window) {
    // Shown at once: the launcher's loop never lets the run loop idle, which
    // is when UIKit would commit the new window on its own.
    if (UIWindow* window = uikit_window(sdl_window)) [window layoutIfNeeded];
    [CATransaction flush];
}

void safe_area(void* sdl_window, int insets[4]) {
    UIWindow* window = uikit_window(sdl_window);
    if (!window) return;
    const UIEdgeInsets edges = window.safeAreaInsets;
    insets[0] = int(std::lround(edges.left));
    insets[1] = int(std::lround(edges.top));
    insets[2] = int(std::lround(edges.right));
    insets[3] = int(std::lround(edges.bottom));
}

void view_points(void* sdl_window, int& width, int& height) {
    UIWindow* window = uikit_window(sdl_window);
    if (!window) return;
    const CGSize size = window.bounds.size;
    width = int(std::lround(std::max(size.width, size.height)));
    height = int(std::lround(std::min(size.width, size.height)));
}

void screen_pixels(uint32_t& width, uint32_t& height) {
    const CGRect bounds = UIScreen.mainScreen.nativeBounds;  // portrait pixels
    width = uint32_t(std::max(bounds.size.width, bounds.size.height));
    height = uint32_t(std::min(bounds.size.width, bounds.size.height));
}
}
