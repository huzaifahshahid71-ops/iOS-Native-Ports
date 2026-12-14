/* The universal iOS app's executable (port/ios/ios.cmake, TTYD_IOS_UNIVERSAL): the game is compiled once per
 * version (the decomp), so the app carries three frameworks, Frameworks/ttyd_<jp|us|eu>.framework, each the whole
 * game with SDL. This loads the one the player plays and runs it; one per process (an app can't hold two SDLs).
 *
 * Which one: Library/Application Support/PaperCut/region.txt, written by the launcher's Play of another version's
 * disc (portIosStartVersion, ios_app.m: the app closes and the player opens it again); without it the US
 * release's, whose launcher sends any other disc to its own framework. next_start.txt there: that Play's disc and
 * environment (a Continue's save warp), given to this start only (taken once; one older than a day is dropped).
 * Code is only ever loaded from the app's own signed bundle. */
#import <Foundation/Foundation.h>
#include <dlfcn.h>
#include <stdio.h>
#include <stdlib.h>

static NSString* supportDir(void) {
    NSArray<NSString*>* dirs =
        NSSearchPathForDirectoriesInDomains(NSApplicationSupportDirectory, NSUserDomainMask, YES);
    return [dirs.firstObject stringByAppendingPathComponent:@"PaperCut"];
}

static NSString* frameworkBinary(NSString* version) {
    NSString* name = [@"ttyd_" stringByAppendingString:version];
    NSString* path = [[[NSBundle mainBundle].privateFrameworksPath
        stringByAppendingPathComponent:[name stringByAppendingString:@".framework"]] stringByAppendingPathComponent:name];
    /* (a file test only: the sandbox's access(X_OK) answers no for the app's own frameworks) */
    return [[NSFileManager defaultManager] fileExistsAtPath:path] ? path : nil;
}

int main(int argc, char* argv[]) {
    typedef int (*Entry)(int, char**);
    @autoreleasepool {
        NSString* dir = supportDir();
        NSString* want = [[NSString stringWithContentsOfFile:[dir stringByAppendingPathComponent:@"region.txt"]
                                                    encoding:NSUTF8StringEncoding
                                                       error:nil]
            stringByTrimmingCharactersInSet:[NSCharacterSet whitespaceAndNewlineCharacterSet]];
        NSString* version = nil;
        for (NSString* v in @[ want ?: @"", @"us", @"jp", @"eu" ]) {
            if (v.length > 0 && frameworkBinary(v) != nil) {
                version = v;
                break;
            }
        }
        if (version == nil) {
            fprintf(stderr, "Paper Cut: no game framework in the app (looked in %s)\n",
                    [NSBundle mainBundle].privateFrameworksPath.fileSystemRepresentation);
            return 1;
        }
        /* the next start's disc and environment (taken once) */
        NSMutableArray<NSString*>* args = [NSMutableArray array];
        NSString* nextPath = [dir stringByAppendingPathComponent:@"next_start.txt"];
        NSDictionary* attrs = [[NSFileManager defaultManager] attributesOfItemAtPath:nextPath error:nil];
        NSString* next = [NSString stringWithContentsOfFile:nextPath encoding:NSUTF8StringEncoding error:nil];
        [[NSFileManager defaultManager] removeItemAtPath:nextPath error:nil];
        if (next != nil && attrs != nil && -[attrs.fileModificationDate timeIntervalSinceNow] < 86400) {
            for (NSString* line in [next componentsSeparatedByString:@"\n"]) {
                if ([line hasPrefix:@"A"]) {
                    [args addObject:[line substringFromIndex:1]];
                } else if ([line hasPrefix:@"E"]) {
                    NSRange eq = [line rangeOfString:@"="];
                    if (eq.location != NSNotFound && eq.location > 1) {
                        setenv([[line substringWithRange:NSMakeRange(1, eq.location - 1)] UTF8String],
                               [[line substringFromIndex:eq.location + 1] UTF8String], 1);
                    }
                }
            }
        }
        NSString* binary = frameworkBinary(version);
        void* game = dlopen(binary.fileSystemRepresentation, RTLD_NOW | RTLD_LOCAL);
        Entry entry = game != NULL ? (Entry)dlsym(game, "ttyd_ios_entry") : NULL;
        if (entry == NULL) {
            fprintf(stderr, "Paper Cut: %s didn't load: %s\n", binary.fileSystemRepresentation, dlerror());
            return 1;
        }
        printf("[ios] the game's framework: ttyd_%s (%lu argument(s) for this start)\n", version.UTF8String,
               (unsigned long)args.count);
        int count = argc + (int)args.count;
        char** all = calloc((size_t)count + 1, sizeof(char*));
        for (int i = 0; i < argc; i++) {
            all[i] = argv[i];
        }
        for (NSUInteger i = 0; i < args.count; i++) {
            all[argc + (int)i] = strdup(args[i].UTF8String);
        }
        setenv("TTYD_IOS_GAME_VERSION", version.UTF8String, 1);
        return entry(count, all);
    }
}
