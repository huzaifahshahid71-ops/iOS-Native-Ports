#pragma once

#import <Foundation/Foundation.h>

NS_ASSUME_NONNULL_BEGIN

/* The owner's GTA2 data on this device. TheftPad keeps it in
 * Library/Application Support/TheftPad/GTA2 (reG2's GTA2_DIR): data/ from the
 * import, gta2_registry.ini and player/ (settings and saves) written by the
 * game. Import goes through reG2's own installer (port/setup/install.cpp),
 * which reads a GTA2 folder, its data folder, the CD, an .iso, a .zip or .7z
 * of an installed game, or the 2004 Rockstar Classics installer, copies into
 * a staging folder, checks it and only then replaces data/. Saves and
 * settings are never overwritten. */
@interface TPGameData : NSObject

@property(class, nonatomic, readonly) NSURL *gameFolderURL;
/* Files › TheftPad › Import: a GTA2 folder or file placed there with Files
 * or Finder. */
@property(class, nonatomic, readonly) NSURL *importFolderURL;
@property(class, nonatomic, readonly) NSURL *logFolderURL;

/* Every essential file and at least one language. */
+ (BOOL)isInstalled;
/* What the installed data holds: music, intro movie, languages. */
+ (NSString *)installedSummary;

/* The first folder or file in the Import folder, if any. */
+ (nullable NSURL *)importCandidate;

/* Installs from source on a background queue. progress and completion run on
 * the main queue; completion's error is nil on success. */
+ (void)importFromURL:(NSURL *)source
             progress:(void (^)(double fraction, NSString *status))progress
           completion:(void (^)(NSString *_Nullable error))completion;

/* Deletes data/ only; settings and saves stay. */
+ (BOOL)removeGameData:(NSString *_Nullable *_Nullable)error;

/* Copies player/ into Files › TheftPad › Save Backups › <date>. */
+ (nullable NSURL *)backUpSaves:(NSString *_Nullable *_Nullable)error;

@end

NS_ASSUME_NONNULL_END
