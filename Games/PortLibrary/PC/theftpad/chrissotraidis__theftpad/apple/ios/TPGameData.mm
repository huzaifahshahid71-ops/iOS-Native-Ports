#import "TPGameData.h"

#include "install.hpp"

#include <unistd.h>

#include <system_error>
#include <thread>

namespace fs = std::filesystem;

static fs::path TPPath(NSURL *url) {
    return setup::PathFromUtf8(url.fileSystemRepresentation);
}

@implementation TPGameData

+ (NSURL *)gameFolderURL {
    NSURL *support = [NSFileManager.defaultManager URLsForDirectory:NSApplicationSupportDirectory
                                                          inDomains:NSUserDomainMask].firstObject;
    NSURL *folder = [support URLByAppendingPathComponent:@"TheftPad/GTA2" isDirectory:YES];
    [NSFileManager.defaultManager createDirectoryAtURL:folder withIntermediateDirectories:YES attributes:nil error:nil];
    // The game data can be imported again; iCloud and computer backups skip it.
    [folder setResourceValue:@YES forKey:NSURLIsExcludedFromBackupKey error:nil];
    return folder;
}

+ (NSURL *)documentsURL {
    return [NSFileManager.defaultManager URLsForDirectory:NSDocumentDirectory inDomains:NSUserDomainMask].firstObject;
}

+ (NSURL *)importFolderURL {
    NSURL *folder = [[self documentsURL] URLByAppendingPathComponent:@"Import" isDirectory:YES];
    [NSFileManager.defaultManager createDirectoryAtURL:folder withIntermediateDirectories:YES attributes:nil error:nil];
    return folder;
}

+ (NSURL *)logFolderURL {
    NSURL *support = [NSFileManager.defaultManager URLsForDirectory:NSApplicationSupportDirectory
                                                          inDomains:NSUserDomainMask].firstObject;
    NSURL *folder = [support URLByAppendingPathComponent:@"TheftPad/Logs" isDirectory:YES];
    [NSFileManager.defaultManager createDirectoryAtURL:folder withIntermediateDirectories:YES attributes:nil error:nil];
    return folder;
}

+ (BOOL)isInstalled {
    const setup::DataCheck check = setup::CheckGameData(TPPath(self.gameFolderURL));
    BOOL language = NO;
    for (const auto &entry : check.mLanguages)
        language = language || entry.second;
    return check.mMissing.empty() && language;
}

+ (NSString *)installedSummary {
    const setup::DataCheck check = setup::CheckGameData(TPPath(self.gameFolderURL));
    NSMutableArray<NSString *> *languages = [NSMutableArray array];
    for (const auto &entry : check.mLanguages) {
        if (entry.second)
            [languages addObject:@(entry.first)];
    }
    if (!check.mMissing.empty())
        return [NSString stringWithFormat:@"Game data incomplete: %lu essential files missing.",
                (unsigned long)check.mMissing.size()];
    return [NSString stringWithFormat:@"Music and radio: %d of %d tracks. Intro movie: %@. Languages: %@.",
            check.mMusicFound, check.mMusicTotal, check.mMovie ? @"yes" : @"no",
            languages.count ? [languages componentsJoinedByString:@", "] : @"none"];
}

+ (NSURL *)importCandidate {
    NSArray<NSURL *> *items = [NSFileManager.defaultManager contentsOfDirectoryAtURL:self.importFolderURL
                                                          includingPropertiesForKeys:nil
                                                                             options:NSDirectoryEnumerationSkipsHiddenFiles
                                                                               error:nil];
    return [items sortedArrayUsingComparator:^NSComparisonResult(NSURL *a, NSURL *b) {
        return [a.lastPathComponent localizedStandardCompare:b.lastPathComponent];
    }].firstObject;
}

+ (void)importFromURL:(NSURL *)source
             progress:(void (^)(double, NSString *))progressHandler
           completion:(void (^)(NSString *))completion {
    BOOL scoped = [source startAccessingSecurityScopedResource];
    auto progress = std::make_shared<setup::Progress>();
    NSTimer *timer = [NSTimer scheduledTimerWithTimeInterval:0.1 repeats:YES block:^(NSTimer *t) {
        (void)t;
        uint64_t total = progress->mTotal.load();
        double fraction = total ? (double)progress->mDone.load() / (double)total : 0.0;
        progressHandler(fraction, @(progress->Status().c_str()));
    }];
    fs::path from = TPPath(source);
    fs::path gameFolder = TPPath(self.gameFolderURL);
    std::thread([=]() {
        // reG2's installer works in the current folder, the game folder: the
        // game itself runs from it too (GTA2_DIR).
        std::error_code ec;
        fs::current_path(gameFolder, ec);
        setup::InstallResult result;
        if (ec)
            result.mError = "Cannot enter the game folder: " + ec.message();
        else
            result = setup::Install(from, *progress);
        std::string error = result.mOk ? "" : (result.mError.empty() ? "The import failed." : result.mError);
        dispatch_async(dispatch_get_main_queue(), ^{
            [timer invalidate];
            if (scoped)
                [source stopAccessingSecurityScopedResource];
            completion(error.empty() ? nil : @(error.c_str()));
        });
    }).detach();
}

+ (BOOL)removeGameData:(NSString **)error {
    std::error_code ec;
    fs::remove_all(TPPath(self.gameFolderURL) / "data", ec);
    if (ec && error != nil)
        *error = @(ec.message().c_str());
    return !ec;
}

+ (NSURL *)backUpSaves:(NSString **)error {
    NSURL *player = [self.gameFolderURL URLByAppendingPathComponent:@"player" isDirectory:YES];
    if (![NSFileManager.defaultManager fileExistsAtPath:player.path]) {
        if (error != nil)
            *error = @"There are no saves yet.";
        return nil;
    }
    NSDateFormatter *formatter = [NSDateFormatter new];
    formatter.dateFormat = @"yyyy-MM-dd HH.mm.ss";
    NSURL *backups = [[self documentsURL] URLByAppendingPathComponent:@"Save Backups" isDirectory:YES];
    NSURL *destination = [backups URLByAppendingPathComponent:[formatter stringFromDate:NSDate.date] isDirectory:YES];
    [NSFileManager.defaultManager createDirectoryAtURL:backups withIntermediateDirectories:YES attributes:nil error:nil];
    NSError *copyError = nil;
    if (![NSFileManager.defaultManager copyItemAtURL:player toURL:destination error:&copyError]) {
        if (error != nil)
            *error = copyError.localizedDescription;
        return nil;
    }
    NSURL *settings = [self.gameFolderURL URLByAppendingPathComponent:@"gta2_registry.ini"];
    [NSFileManager.defaultManager copyItemAtURL:settings
                                          toURL:[destination URLByAppendingPathComponent:@"gta2_registry.ini"]
                                          error:nil];
    return destination;
}

@end
