// iOS app glue (ios_app.h). Documents is shared with the Files app and
// Finder (Info.plist: UIFileSharingEnabled), so the player copies the game
// in the same layout as private/ on a PC:
//
//   Documents/default.xex   (default_patched.xex for a recompiled title update)
//   Documents/game/         the rest of the disc (maps/, ...)
//
// The runtime adds hdd/, shadercache/, settings.ini and h3recomp.log there.

#include "ios_app.h"

#include <SDL3/SDL.h>

#import <Foundation/Foundation.h>
#import <UIKit/UIKit.h>
#include <os/proc.h>

#include <cstdio>
#include <filesystem>
#include <unistd.h>

namespace h3::ios
{
    namespace
    {
        // stderr (every [subsystem] line the runtime prints) goes to
        // Documents/h3recomp.log; the previous run's log is kept beside it.
        void RedirectLog(const std::filesystem::path& documents)
        {
            std::filesystem::path log = documents / "h3recomp.log";
            std::error_code error;
            std::filesystem::rename(log, documents / "h3recomp.prev.log", error);
            if (FILE* file = freopen(log.c_str(), "w", stderr))
            {
                setvbuf(file, nullptr, _IOLBF, 0);
                // printf output too ([fps], [pacing], [cp] lines).
                dup2(fileno(stderr), fileno(stdout));
                setvbuf(stdout, nullptr, _IOLBF, 0);
            }
            fprintf(stderr, "[ios] %s, %zu MB available to the app\n",
                [[[NSProcessInfo processInfo] operatingSystemVersionString] UTF8String],
                size_t(os_proc_available_memory() >> 20));
        }
    }

    std::string PrepareDocuments()
    {
        NSURL* url = [[NSFileManager defaultManager] URLsForDirectory:NSDocumentDirectory inDomains:NSUserDomainMask].firstObject;
        std::filesystem::path documents = url.path.UTF8String;
        RedirectLog(documents);
        // Relative paths (frame captures and other debug dumps) land in
        // Documents, where they can be fetched; an app starts in a
        // read-only directory.
        std::error_code cwdError;
        std::filesystem::current_path(documents, cwdError);

        // A console game: landscape only, no screen dimming while playing.
        SDL_SetHint(SDL_HINT_ORIENTATIONS, "LandscapeLeft LandscapeRight");

        std::filesystem::path xex = documents / "default_patched.xex";
        if (!std::filesystem::exists(xex))
            xex = documents / "default.xex";
        if (!std::filesystem::exists(xex) || !std::filesystem::is_directory(documents / "game" / "maps"))
        {
            fprintf(stderr, "[ios] game files missing in %s\n", documents.c_str());
            SDL_ShowSimpleMessageBox(SDL_MESSAGEBOX_INFORMATION, "Halo 3",
                "Copy your own Halo 3 files into this app's folder (Files app or Finder):\n\n"
                "default.xex\ngame/  (the rest of the disc: maps/ and so on)\n\n"
                "Then open the app again.",
                nullptr);
            return {};
        }
        return xex.string();
    }

    void ShowToast(const std::string& text)
    {
        NSString* message = [NSString stringWithUTF8String:text.c_str()];
        dispatch_async(dispatch_get_main_queue(), ^{
            UIWindow* window = nil;
            for (UIScene* scene in UIApplication.sharedApplication.connectedScenes)
                if ([scene isKindOfClass:UIWindowScene.class])
                    for (UIWindow* candidate in ((UIWindowScene*)scene).windows)
                        if (candidate.isKeyWindow || !window)
                            window = candidate;
            UIView* host = window.rootViewController.view ?: window;
            if (!host)
                return;
            static __weak UILabel* previous = nil;
            [previous removeFromSuperview];
            UILabel* label = [[UILabel alloc] initWithFrame:CGRectZero];
            label.text = message;
            label.textColor = UIColor.whiteColor;
            label.font = [UIFont systemFontOfSize:16.0 weight:UIFontWeightSemibold];
            label.textAlignment = NSTextAlignmentCenter;
            label.backgroundColor = [UIColor colorWithWhite:0.0 alpha:0.7];
            label.layer.cornerRadius = 10.0;
            label.clipsToBounds = YES;
            label.userInteractionEnabled = NO;
            CGSize size = [label sizeThatFits:CGSizeMake(host.bounds.size.width - 40.0, 40.0)];
            label.frame = CGRectMake((host.bounds.size.width - size.width - 32.0) / 2.0, host.safeAreaInsets.top + 16.0,
                size.width + 32.0, size.height + 16.0);
            [host addSubview:label];
            previous = label;
            [UIView animateWithDuration:0.4
                delay:2.5
                options:UIViewAnimationOptionCurveEaseIn
                animations:^{ label.alpha = 0.0; }
                completion:^(BOOL) { [label removeFromSuperview]; }];
        });
    }
}
