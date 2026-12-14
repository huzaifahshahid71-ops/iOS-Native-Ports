// The Files picker grants access to a directory on each device. Keep only its
// bookmark in preferences. Profiles and their numbered slots use the normal OBM format.
#import "mobile/filepicker.h"
#import <Foundation/Foundation.h>

bool IosSharedPath(const char *path)
{
    return path && SDL_strncmp(path, IOS_SHARED_FOLDER_PREFIX, sizeof(IOS_SHARED_FOLDER_PREFIX) - 1) == 0;
}

void IosSaveFolderLabel(const char *token, char *label, size_t capacity)
{
    NSString *name = nil;
    if (IosSharedPath(token)) {
        NSData *bookmark = [NSUserDefaults.standardUserDefaults dataForKey:[NSString stringWithUTF8String:token]];
        if (bookmark)
            name = [NSURL resourceValuesForKeys:@[NSURLNameKey] fromBookmarkData:bookmark][NSURLNameKey];
    }
    SDL_strlcpy(label, name.UTF8String ?: (IosSharedPath(token) ? "SELECTED" : "CHOOSE"), capacity);
}

static BOOL missingFile(NSError *error)
{
    return [error.domain isEqualToString:NSCocoaErrorDomain] &&
        (error.code == NSFileNoSuchFileError || error.code == NSFileReadNoSuchFileError);
}

// Resolving the bookmark each time also follows a folder the player has moved.
static BOOL accessFolder(const char *path, BOOL (^operation)(NSURL *root, NSURL *url))
{
    if (!IosSharedPath(path)) return NO;
    NSString *logical = [NSString stringWithUTF8String:path];
    NSArray<NSString *> *parts = logical.pathComponents;
    if (parts.count < 2 || [parts containsObject:@".."] || [parts containsObject:@"."]) return NO;
    NSString *key = [@IOS_SHARED_FOLDER_PREFIX stringByAppendingString:parts[1]];
    NSData *bookmark = [NSUserDefaults.standardUserDefaults dataForKey:key];
    BOOL stale = NO;
    NSError *error = nil;
    NSURL *root = bookmark ? [NSURL URLByResolvingBookmarkData:bookmark options:NSURLBookmarkResolutionWithoutUI
        relativeToURL:nil bookmarkDataIsStale:&stale error:&error] : nil;
    if (![root startAccessingSecurityScopedResource]) {
        SDL_Log("Shared save folder unavailable. Select it again in Settings > Files.");
        return NO;
    }
    if (stale) {
        NSData *fresh = [root bookmarkDataWithOptions:NSURLBookmarkCreationMinimalBookmark includingResourceValuesForKeys:@[NSURLNameKey] relativeToURL:nil error:NULL];
        if (fresh) [NSUserDefaults.standardUserDefaults setObject:fresh forKey:key];
    }
    NSURL *url = root;
    for (NSUInteger i = 2; i < parts.count; ++i)
        url = [url URLByAppendingPathComponent:parts[i]];
    BOOL ok = operation(root, url);
    [root stopAccessingSecurityScopedResource];
    return ok;
}

// A not-yet-downloaded ubiquitous file can appear under its placeholder
// name. Treat that as unavailable, including during the final write check.
static BOOL awaitingDownload(NSURL *file)
{
    NSString *name = [NSString stringWithFormat:@".%@.icloud", file.lastPathComponent];
    NSURL *placeholder = [file.URLByDeletingLastPathComponent URLByAppendingPathComponent:name];
    if (![NSFileManager.defaultManager fileExistsAtPath:placeholder.path]) return NO;
    [NSFileManager.defaultManager startDownloadingUbiquitousItemAtURL:file error:NULL];
    return YES;
}

// One synchronous read-modify-write transaction at a time in the game's
// save system. Retain its starting bytes to detect a competing device's save.
static NSString *updatePath;
static NSData *updateBase;

char *IosReadProfile(const char *path, size_t limit, size_t *size, bool *missing, bool forUpdate)
{
    if (missing) *missing = false;
    if (forUpdate) {
        updatePath = nil;
        updateBase = nil;
    }
    __block NSData *contents = nil;
    __block BOOL absent = NO;
    BOOL ok = accessFolder(path, ^BOOL(NSURL *root, NSURL *url) {
        NSError *coordError = nil;
        __block NSError *readError = nil;
        NSFileCoordinator *coord = [[NSFileCoordinator alloc] initWithFilePresenter:nil];
        [coord coordinateReadingItemAtURL:url options:0 error:&coordError byAccessor:^(NSURL *file) {
            NSNumber *length = nil;
            if ([file getResourceValue:&length forKey:NSURLFileSizeKey error:&readError] && length.unsignedLongLongValue <= limit)
                contents = [NSData dataWithContentsOfURL:file options:0 error:&readError];
        }];
        absent = missingFile(coordError ?: readError) && !awaitingDownload(url);
        return contents != nil || absent;
    });
    if (!ok) return NULL;
    if (forUpdate) {
        updatePath = [NSString stringWithUTF8String:path];
        updateBase = contents;
    }
    if (missing) *missing = absent;
    if (!contents || contents.length > limit) return NULL;
    char *result = SDL_malloc(contents.length + 1);
    if (result) {
        [contents getBytes:result length:contents.length];
        result[contents.length] = 0;
        *size = contents.length;
    }
    return result;
}

bool IosWriteProfile(const char *path, const char *bytes, size_t size, bool backup)
{
    if (![updatePath isEqualToString:[NSString stringWithUTF8String:path]]) return false;
    NSData *base = updateBase;
    updateBase = nil;
    updatePath = nil;
    return accessFolder(path, ^BOOL(NSURL *root, NSURL *url) {
        NSFileManager *files = NSFileManager.defaultManager;
        NSFileCoordinator *coord = [[NSFileCoordinator alloc] initWithFilePresenter:nil];
        NSError *error = nil;
        NSURL *parent = url.URLByDeletingLastPathComponent;
        __block BOOL ok = NO;
        // The gamemode subdirectory may not exist on this device yet.
        if (![parent isEqual:root] && ![files fileExistsAtPath:parent.path]) {
            [coord coordinateWritingItemAtURL:root options:NSFileCoordinatorWritingForMerging error:&error byAccessor:^(NSURL *dir) {
                NSString *relative = [parent.path substringFromIndex:root.path.length];
                ok = [files createDirectoryAtURL:[dir URLByAppendingPathComponent:relative]
                    withIntermediateDirectories:YES attributes:nil error:NULL];
            }];
            if (!ok || error) return NO;
        }
        ok = NO;
        // Coordinate the actual document with Files and the iCloud provider.
        [coord coordinateWritingItemAtURL:url options:NSFileCoordinatorWritingForReplacing error:&error byAccessor:^(NSURL *file) {
            if ([NSFileVersion unresolvedConflictVersionsOfItemAtURL:file].count || awaitingDownload(file)) return;
            NSError *err = nil;
            NSData *current = [NSData dataWithContentsOfURL:file options:0 error:&err];
            if (current ? ![current isEqualToData:base] : (base || !missingFile(err))) {
                SDL_Log("Shared profile changed or is unavailable; save declined.");
                return;
            }
            if (backup && current && ![current writeToURL:[file URLByAppendingPathExtension:@"bak"] atomically:YES]) return;
            NSData *data = [NSData dataWithBytesNoCopy:(void *)bytes length:size freeWhenDone:NO];
            ok = [data writeToURL:file options:NSDataWritingAtomic error:&err];
        }];
        return ok && !error;
    });
}

bool IosDeleteProfile(const char *path)
{
    return accessFolder(path, ^BOOL(NSURL *root, NSURL *url) {
        NSFileCoordinator *coord = [[NSFileCoordinator alloc] initWithFilePresenter:nil];
        __block BOOL ok = NO;
        NSError *error = nil;
        [coord coordinateWritingItemAtURL:url.URLByDeletingLastPathComponent options:NSFileCoordinatorWritingForMerging error:&error byAccessor:^(NSURL *dir) {
            NSURL *file = [dir URLByAppendingPathComponent:url.lastPathComponent];
            NSError *err = nil;
            NSFileManager *files = NSFileManager.defaultManager;
            if (![files removeItemAtURL:[file URLByAppendingPathExtension:@"bak"] error:&err] && !missingFile(err)) return;
            ok = [files removeItemAtURL:file error:&err] || missingFile(err);
        }];
        return ok && !error;
    });
}

void IosListProfiles(const char *path, SDL_EnumerateDirectoryCallback callback, void *context)
{
    accessFolder(path, ^BOOL(NSURL *root, NSURL *url) {
        NSFileCoordinator *coord = [[NSFileCoordinator alloc] initWithFilePresenter:nil];
        NSError *error = nil;
        [coord coordinateReadingItemAtURL:url options:0 error:&error byAccessor:^(NSURL *dir) {
            NSMutableSet<NSString *> *seen = [NSMutableSet set];
            NSArray<NSURL *> *items = [NSFileManager.defaultManager contentsOfDirectoryAtURL:dir includingPropertiesForKeys:nil options:0 error:NULL];
            for (NSURL *item in items) {
                NSString *name = item.lastPathComponent;
                if ([name hasPrefix:@"."] && [name hasSuffix:@".icloud"])
                    name = [[name substringFromIndex:1] stringByDeletingPathExtension];
                if ([seen containsObject:name]) continue;
                [seen addObject:name];
                if (callback(context, path, name.UTF8String) != SDL_ENUM_CONTINUE) break;
            }
        }];
        return !error;
    });
}
