// Importing the game files on the device (GameImport.h): the player picks their own dump (NSP / NSZ / XCI / XCZ) and prod.keys in the Files picker, importer.c decrypts the
// program NCA of this app's title and writes its RomFS into Documents/.import, its ExeFS is checked against the build this app was made for (the rewriter table's BUILD_ID), and
// the RomFS then replaces Documents/romfs. main.m looks for the game files again (front_ios_boot_retry), so Play works without restarting the app. Key values are never logged.
#import <UIKit/UIKit.h>
#include <stdatomic.h>
#include <stdio.h>
#include <string.h>
#include "game_profile.h"
#include "importer.h"
#import "GameImport.h"

int front_ios_boot_ok(void);
int front_ios_boot_retry(void);   // main.m: locate the game files again after an import

static ImportJob g_job;
static _Atomic int g_state;   // 0 idle, 1 running, 2 done, 3 failed
static NSString *g_error;

static NSString *docs(void) { return NSSearchPathForDirectoriesInDomains(NSDocumentDirectory, NSUserDomainMask, YES)[0]; }
static NSString *keys_dir(void) {   // Library/Application Support/keys: a picked prod.keys, kept for later imports and not shown in Files
    NSString *d = [NSSearchPathForDirectoriesInDomains(NSApplicationSupportDirectory, NSUserDomainMask, YES)[0] stringByAppendingPathComponent:@"keys"];
    [NSFileManager.defaultManager createDirectoryAtPath:d withIntermediateDirectories:YES attributes:nil error:nil];
    return d;
}

BOOL dm_game_files_ready(void) { return front_ios_boot_ok() != 0 && !dm_import_restart(); }
BOOL dm_import_available(void) {
#if defined(DM_GAME_MULTI)
    return NO;
#else
    return YES;
#endif
}

// prod.keys: the kept one, else one in Documents (prod.keys, keys.txt, any *.keys but title.keys)
static NSString *find_keys(void) {
    NSFileManager *fm = NSFileManager.defaultManager;
    NSString *kept = [keys_dir() stringByAppendingPathComponent:@"prod.keys"];
    if ([fm fileExistsAtPath:kept]) return kept;
    for (NSString *n in @[@"prod.keys", @"keys.txt"]) { NSString *p = [docs() stringByAppendingPathComponent:n]; if ([fm fileExistsAtPath:p]) return p; }
    for (NSString *f in [fm contentsOfDirectoryAtPath:docs() error:nil])
        if ([f.pathExtension.lowercaseString isEqualToString:@"keys"] && [f.lowercaseString hasPrefix:@"title"] == NO) return [docs() stringByAppendingPathComponent:f];
    return nil;
}
BOOL dm_import_have_keys(void) { return find_keys() != nil; }
NSArray<NSURL *> *dm_import_found_dumps(void) {
    NSMutableArray<NSURL *> *a = [NSMutableArray array];
    for (NSString *f in [NSFileManager.defaultManager contentsOfDirectoryAtPath:docs() error:nil])
        if (import_is_game_file(f.fileSystemRepresentation)) [a addObject:[NSURL fileURLWithPath:[docs() stringByAppendingPathComponent:f]]];
    return a;
}
// The code versions in this app: the main one's tables in dm, the others' in dm/<tag> (build_ipa.sh DM_VERSIONS_TSV; main.m runs the one that matches Documents/romfs.build)
static NSString *build_id(NSString *dir) {   // "# BUILD_ID <32 hex>" in the rewriter table of main (patch_nso.py), the first 16 bytes of the NSO's build ID
    NSString *t = [NSString stringWithContentsOfFile:[dir stringByAppendingPathComponent:@"main.fixups.tsv"] encoding:NSUTF8StringEncoding error:nil];
    for (NSString *ln in [t componentsSeparatedByString:@"\n"]) {
        if (![ln hasPrefix:@"# BUILD_ID\t"]) continue;
        NSString *v = [[ln substringFromIndex:11] stringByTrimmingCharactersInSet:NSCharacterSet.whitespaceCharacterSet].lowercaseString;
        return v.length >= 32 ? [v substringToIndex:32] : nil;
    }
    return nil;
}
NSString *dm_version_tag(NSString *build) {   // the tag whose code has this build ID; @"" the main one's, nil none
    NSString *dm = [NSBundle.mainBundle.resourcePath stringByAppendingPathComponent:@"dm"], *list;
    if ([build_id(dm) isEqualToString:build]) return @"";
    list = [NSString stringWithContentsOfFile:[dm stringByAppendingPathComponent:@"versions.txt"] encoding:NSUTF8StringEncoding error:nil];
    for (NSString *tag in [list componentsSeparatedByCharactersInSet:NSCharacterSet.whitespaceAndNewlineCharacterSet])
        if (tag.length && [build_id([dm stringByAppendingPathComponent:tag]) isEqualToString:build]) return tag;
    return nil;
}
static NSString *exefs_build(NSString *dir) {   // the build ID of an imported ExeFS's main
    NSFileHandle *f = [NSFileHandle fileHandleForReadingAtPath:[dir stringByAppendingPathComponent:@"main"]];
    NSData *d = [f readDataUpToLength:0x60 error:nil]; [f closeFile];
    if (d.length < 0x60 || memcmp(d.bytes, "NSO0", 4)) return nil;
    NSMutableString *s = [NSMutableString string];
    for (int i = 0; i < 16; i++) [s appendFormat:@"%02x", ((const uint8_t *)d.bytes)[0x40 + i]];
    return s;
}
static BOOL g_restart;   // the game files changed after the host had loaded for the old ones: only a new start of the app runs the new ones
BOOL dm_import_restart(void) { return g_restart; }
int dm_dlc_count(void) {
    int n = 0;
    for (NSString *f in [NSFileManager.defaultManager contentsOfDirectoryAtPath:[docs() stringByAppendingPathComponent:@"aoc"] error:nil]) n += f.intValue > 0;
    return n;
}
// The version this app was made for, when that takes an update: Info.plist DMNeedsUpdate (build_ipa.sh: the packed version is not v0), e.g. "2.3.3"
static NSString *needs_update(void) {
    NSString *v = [NSBundle.mainBundle objectForInfoDictionaryKey:@"DMNeedsUpdate"];
    return [v isKindOfClass:NSString.class] && v.length ? v : nil;
}
NSString *dm_import_hint(void) {
    NSString *u = needs_update();
    if (!u) return @"Choose your own dump of the game and your console's prod.keys (.nsp, .nsz, .xci or .xcz). Updates and DLC can come along, or be added later.";
    return u ? [NSString stringWithFormat:@"Choose your own dump of the game, its %@ update and your console's prod.keys, all in one pick (.nsp, .nsz, .xci or .xcz).", u]
             : @"Choose your own dump of the game (.nsp, .nsz, .xci or .xcz) and your console's prod.keys, both in one pick.";
}

static bool check_exefs(const char *dir, char *why, size_t n) {
    if (!build_id([NSBundle.mainBundle.resourcePath stringByAppendingPathComponent:@"dm"])) return true;   // a bundle without the table: nothing to compare (the host checks the modules it loads)
    NSString *got = exefs_build(@(dir));
    if (!got) { snprintf(why, n, "The game's code in that dump didn't read."); return false; }
    if (dm_version_tag(got)) return true;
    NSString *u = needs_update();
    if (u && !g_job.has_update) snprintf(why, n, "This app runs version %s of the game: choose its %s update together with the base game.", u.UTF8String, u.UTF8String);
    else snprintf(why, n, "That is a version or region of the game this app doesn't have the code of (build %.16s…).", got.UTF8String);
    return false;
}

static BOOL copy_pick(NSURL *u, NSString *dst, NSString **error) {   // a picked keys file into the private folder (the picker's access ends with the pick)
    BOOL scoped = [u startAccessingSecurityScopedResource];
    NSData *d = [NSData dataWithContentsOfURL:u];
    if (scoped) [u stopAccessingSecurityScopedResource];
    if (!d.length) { if (error) *error = [NSString stringWithFormat:@"Couldn't read %@. If it's in iCloud, download it first.", u.lastPathComponent]; return NO; }
    return [d writeToFile:dst atomically:YES];
}

BOOL dm_import_start(NSArray<NSURL *> *games, NSURL *keys, NSURL *titleKeys, NSString **error) {
    if (!dm_import_available()) { if (error) *error = @"This app keeps its game files inside it."; return NO; }
    int idle = 0; if (!atomic_compare_exchange_strong(&g_state, &idle, 1)) {
        int s = atomic_load(&g_state);
        if (s == 1) { if (error) *error = @"An import is already running."; return NO; }
        atomic_store(&g_state, 1);
    }
    if (keys && !copy_pick(keys, [keys_dir() stringByAppendingPathComponent:@"prod.keys"], error)) { atomic_store(&g_state, 0); return NO; }
    if (titleKeys) copy_pick(titleKeys, [keys_dir() stringByAppendingPathComponent:@"title.keys"], nil);
    NSString *kp = find_keys();
    if (!kp) { atomic_store(&g_state, 0); if (error) *error = @"prod.keys is needed too: pick it together with the game (Select both files), or put it in this app's folder in Files."; return NO; }
    if (titleKeys == nil && [kp hasPrefix:docs()]) {   // title.keys beside prod.keys in Documents: importer.c looks next to the keys file
        NSString *tk = [docs() stringByAppendingPathComponent:@"title.keys"];
        if ([NSFileManager.defaultManager fileExistsAtPath:tk]) [NSFileManager.defaultManager copyItemAtPath:tk toPath:[keys_dir() stringByAppendingPathComponent:@"title.keys"] error:nil];
    }
    memset(&g_job, 0, sizeof g_job);
    g_job.base_romfs = strdup([docs() stringByAppendingPathComponent:@"romfs"].fileSystemRepresentation);   // an update picked alone goes onto these
    g_job.base_meta = strdup([docs() stringByAppendingPathComponent:@"romfs.base"].fileSystemRepresentation);
#if defined(DM_GAME_PROGRAM_ID)
    g_job.title_id = DM_GAME_PROGRAM_ID;
#endif
#if defined(DM_GAME_NAME)
    g_job.game_name = DM_GAME_NAME;
#endif
    g_job.check_exefs = check_exefs;
    g_error = nil;
    NSString *keyPath = kp;
    for (NSURL *u in games) fprintf(stderr, "[import] file: %s\n", u.lastPathComponent.UTF8String);
    fprintf(stderr, "[import] start: %d file(s), keys %s\n", (int)games.count, [kp hasPrefix:docs()] ? "from Documents" : "kept from an earlier pick");
    UIApplication.sharedApplication.idleTimerDisabled = YES;   // the screen stays on: iOS suspends an app in the background, which would stop the import
    __block UIBackgroundTaskIdentifier bg = [UIApplication.sharedApplication beginBackgroundTaskWithName:@"Import game files" expirationHandler:^{
        [UIApplication.sharedApplication endBackgroundTask:bg]; bg = UIBackgroundTaskInvalid;
    }];
    dispatch_async(dispatch_get_global_queue(QOS_CLASS_USER_INITIATED, 0), ^{
        NSFileManager *fm = [NSFileManager new];
        NSString *out = [docs() stringByAppendingPathComponent:@".import"], *romfs = [docs() stringByAppendingPathComponent:@"romfs"];
        [fm removeItemAtPath:out error:nil];
        NSMutableArray<NSURL *> *scoped = [NSMutableArray array];
        const char *paths[64]; int np = 0;
        for (NSURL *u in games) {
            if ([u startAccessingSecurityScopedResource]) [scoped addObject:u];
            if (np < 64) paths[np++] = strdup(u.fileSystemRepresentation);
        }
        bool ok = import_game(paths, np, keyPath.fileSystemRepresentation, out.fileSystemRepresentation, &g_job);
        for (int i = 0; i < np; i++) free((void *)paths[i]);
        for (NSURL *u in scoped) [u stopAccessingSecurityScopedResource];
        __block NSString *err = ok ? nil : @(g_job.error[0] ? g_job.error : "The import failed.");
        if (ok && g_job.dlc) {   // each add-on into Documents/aoc/<index>, over an earlier copy of it
            NSString *from = [out stringByAppendingPathComponent:@"aoc"], *to = [docs() stringByAppendingPathComponent:@"aoc"];
            [fm createDirectoryAtPath:to withIntermediateDirectories:YES attributes:nil error:nil];
            for (NSString *n in [fm contentsOfDirectoryAtPath:from error:nil]) {
                NSString *dst = [to stringByAppendingPathComponent:n];
                [fm removeItemAtPath:dst error:nil];
                if (![fm moveItemAtPath:[from stringByAppendingPathComponent:n] toPath:dst error:nil]) err = @"The DLC couldn't be put in place.";
            }
            [[NSURL fileURLWithPath:to] setResourceValue:@YES forKey:NSURLIsExcludedFromBackupKey error:nil];
            setenv("DM_AOC_DIR", to.fileSystemRepresentation, 1);   // (main.m looks for it at launch; the game reads it when it starts)
        }
        if (ok && !err && g_job.did_game) {   // the new files replace the old ones: those are moved aside at once and deleted after (many files)
            g_job.phase = "Putting the game files in place";
            NSString *old = [NSTemporaryDirectory() stringByAppendingPathComponent:[@"romfs-old-" stringByAppendingString:NSUUID.UUID.UUIDString]];
            if ([fm fileExistsAtPath:romfs] && ![fm moveItemAtPath:romfs toPath:old error:nil]) err = @"The old game files couldn't be moved aside.";
            NSError *e = nil;
            if (!err && ![fm moveItemAtPath:[out stringByAppendingPathComponent:@"romfs"] toPath:romfs error:&e]) err = [NSString stringWithFormat:@"The game files couldn't be put in place (%@).", e.localizedDescription];
            NSURL *u = [NSURL fileURLWithPath:romfs]; [u setResourceValue:@YES forKey:NSURLIsExcludedFromBackupKey error:nil];   // many GB: not in device backups (as main.m does)
            if (!err) {   // which version they are (main.m picks its code by it), and what a later update needs
                NSString *meta = [docs() stringByAppendingPathComponent:@"romfs.base"], *newMeta = [out stringByAppendingPathComponent:@"romfs.base"];
                [exefs_build([out stringByAppendingPathComponent:@"exefs"]) writeToFile:[docs() stringByAppendingPathComponent:@"romfs.build"] atomically:YES encoding:NSUTF8StringEncoding error:nil];
                [fm removeItemAtPath:meta error:nil];
                if ([fm fileExistsAtPath:newMeta]) [fm moveItemAtPath:newMeta toPath:meta error:nil];
            }
            [fm removeItemAtPath:old error:nil];
        }
        free((void *)g_job.base_romfs); free((void *)g_job.base_meta);
        g_job.base_romfs = g_job.base_meta = NULL;
        [fm removeItemAtPath:out error:nil];   // the ExeFS (only checked) and anything a failed import left
        fprintf(stderr, "[import] %s\n", err ? err.UTF8String : "done: game files in Documents/romfs");
        dispatch_async(dispatch_get_main_queue(), ^{
            if (!err && g_job.did_game && front_ios_boot_ok()) g_restart = YES;   // the host has already loaded the old version's code
            else if (!err && g_job.did_game && !front_ios_boot_retry()) err = @"The game files were imported, but the game doesn't find them. Close the app and open it again.";
            g_error = err;
            atomic_store(&g_state, err ? 3 : 2);
            UIApplication.sharedApplication.idleTimerDisabled = NO;
            if (bg != UIBackgroundTaskInvalid) { [UIApplication.sharedApplication endBackgroundTask:bg]; bg = UIBackgroundTaskInvalid; }
        });
    });
    return YES;
}

int dm_import_state(double *fraction, NSString **phase, NSString **error) {
    int s = atomic_load(&g_state);
    int64_t done = g_job.done, total = g_job.total;
    if (fraction) *fraction = total > 0 ? MIN(1.0, MAX(0.0, (double)done / (double)total)) : 0;
    if (phase) { const char *p = (const char *)g_job.phase; *phase = p ? @(p) : nil; }
    if (error) *error = g_error;
    return s;
}
void dm_import_cancel(void) { if (atomic_load(&g_state) == 1) g_job.cancel = true; }

