#import <UIKit/UIKit.h>
#import <UniformTypeIdentifiers/UniformTypeIdentifiers.h>
#import <QuartzCore/QuartzCore.h>
#include <stdlib.h>
#include <string.h>
#include <stdio.h>
#include <math.h>
#include <zlib.h>

#import "ios_launcher.h"

#ifndef REBLOOM_VERSION
#define REBLOOM_VERSION "0.4"
#endif

static UIColor *RGB(int hex) {
    return [UIColor colorWithRed:((hex >> 16) & 255) / 255.0
                           green:((hex >> 8) & 255) / 255.0
                            blue:(hex & 255) / 255.0 alpha:1.0];
}
static NSString *Docs(void) {
    return NSSearchPathForDirectoriesInDomains(NSDocumentDirectory, NSUserDomainMask, YES).firstObject;
}
static NSString *DiscsDir(void) { return [Docs() stringByAppendingPathComponent:@"discs"]; }
static NSString *GameData(void) { return [Docs() stringByAppendingPathComponent:@"game-data"]; }
static NSString *IniPath(void) { return [Docs() stringByAppendingPathComponent:@"rebloom.ini"]; }
static NSString *ShaderPath(void) {
    return [NSBundle.mainBundle.bundlePath stringByAppendingPathComponent:@"game/blit-dedither.wgsl"];
}
static BOOL Exists(NSString *p) { return p && [NSFileManager.defaultManager fileExistsAtPath:p]; }

static NSMutableDictionary *g_settings;
static NSMutableArray<NSString *> *g_arguments;
static char **g_argv;
static int g_argc;

static void LoadSettings(void) {
    g_settings = [NSMutableDictionary dictionary];
    NSString *raw = [NSString stringWithContentsOfFile:IniPath() encoding:NSUTF8StringEncoding error:nil];
    for (NSString *line in [raw componentsSeparatedByCharactersInSet:NSCharacterSet.newlineCharacterSet]) {
        NSRange r = [line rangeOfString:@"="];
        if (r.location == NSNotFound || [line hasPrefix:@"#"] || [line hasPrefix:@";"]) continue;
        NSString *k = [[line substringToIndex:r.location] stringByTrimmingCharactersInSet:NSCharacterSet.whitespaceCharacterSet];
        NSString *v = [[line substringFromIndex:r.location + 1] stringByTrimmingCharactersInSet:NSCharacterSet.whitespaceCharacterSet];
        if (k.length) g_settings[k] = v;
    }
}
static NSString *Get(NSString *key, NSString *fallback) {
    NSString *v = g_settings[key];
    return v.length ? v : fallback;
}
static void SaveSettings(void) {
    NSMutableString *out = [NSMutableString stringWithString:@"; Sakura Wars V launcher settings\n"];
    for (NSString *k in g_settings) [out appendFormat:@"%@=%@\n", k, g_settings[k]];
    [out writeToFile:IniPath() atomically:YES encoding:NSUTF8StringEncoding error:nil];
}
static void Set(NSString *key, NSString *value) {
    g_settings[key] = value;
    SaveSettings();
}

// ---------------- texture packs ----------------
//
// A pack is a folder holding textures_index.tsv plus the PNGs it names. The launcher installs a .zip
// into Documents/textures, puts the manifest at the pack root, and remembers only the folder name, so
// moving the app's folder keeps packs working. The runtime wants the folder with the manifest in it.

static NSString *const kPackManifest = @"textures_index.tsv";
static NSString *const kPackNoManifest =
    @"That .zip has no textures_index.tsv, so the game would ignore it.\n\n"
    @"A texture pack is the manifest plus the PNGs it names. A folder of loose PNGs is not a pack, "
    @"and no pack ships with Rebloom.";

static NSString *TexturesDir(void) { return [GameData() stringByAppendingPathComponent:@"textures"]; }

static BOOL IsDir(NSString *p) {
    BOOL dir = NO;
    return p && [NSFileManager.defaultManager fileExistsAtPath:p isDirectory:&dir] && dir;
}

// The folder holding textures_index.tsv, or nil.
static NSString *ManifestRoot(NSString *dir) {
    if (!IsDir(dir)) return nil;
    for (NSString *sub in @[@"", @"assets_unpacked", @"mods"]) {
        NSString *candidate = sub.length ? [dir stringByAppendingPathComponent:sub] : dir;
        if (Exists([candidate stringByAppendingPathComponent:kPackManifest])) return candidate;
    }
    NSArray<NSString *> *children = [NSFileManager.defaultManager contentsOfDirectoryAtPath:dir error:nil];
    for (NSString *child in [children sortedArrayUsingSelector:@selector(compare:)]) {
        NSString *sub = [dir stringByAppendingPathComponent:child];
        if (IsDir(sub) && Exists([sub stringByAppendingPathComponent:kPackManifest])) return sub;
    }
    return nil;
}

static NSString *ActivePack(void) {
    NSString *value = Get(@"textures", @"");
    if (!value.length) return nil;
    return ManifestRoot([TexturesDir() stringByAppendingPathComponent:value]);
}

// How many .dds files sit directly in a folder. Mirrors the Windows, Linux and Android launchers.
static int CountDds(NSString *dir) {
    if (!IsDir(dir)) return 0;
    NSArray<NSString *> *items = [NSFileManager.defaultManager contentsOfDirectoryAtPath:dir error:nil];
    int n = 0;
    for (NSString *item in items)
        if ([item.pathExtension.lowercaseString isEqualToString:@"dds"]) n++;
    return n;
}

// A folder of PCSX2 .dds replacements, or nil. Checks the folder itself, the usual PCSX2 layout,
// one level down and sub/replacements - the shape an archive unpacks to.
static NSString *Pcsx2Root(NSString *dir) {
    if (!IsDir(dir)) return nil;
    for (NSString *sub in @[@"", @"replacements", @"textures/replacements", @"textures"]) {
        NSString *candidate = sub.length ? [dir stringByAppendingPathComponent:sub] : dir;
        if (CountDds(candidate) > 0) return candidate;
    }
    NSArray<NSString *> *children = [NSFileManager.defaultManager contentsOfDirectoryAtPath:dir error:nil];
    for (NSString *child in [children sortedArrayUsingSelector:@selector(compare:)]) {
        NSString *sub = [dir stringByAppendingPathComponent:child];
        if (!IsDir(sub)) continue;
        if (CountDds(sub) > 0) return sub;
        NSString *nested = [sub stringByAppendingPathComponent:@"replacements"];
        if (CountDds(nested) > 0) return nested;
    }
    return nil;
}

// The selected PCSX2 pack folder, or nil. Manifest packs are handled by ActivePack().
static NSString *ActiveDdsPack(void) {
    NSString *value = Get(@"textures", @"");
    if (!value.length) return nil;
    return Pcsx2Root([TexturesDir() stringByAppendingPathComponent:value]);
}

// Manifest lines whose PNG is really there. -1 when there is no manifest at all.
static int PackTextureCount(NSString *root) {
    if (!root) return -1;
    NSString *raw = [NSString stringWithContentsOfFile:[root stringByAppendingPathComponent:kPackManifest]
                                              encoding:NSUTF8StringEncoding error:nil];
    if (!raw) return 0;
    int count = 0;
    for (NSString *line0 in [raw componentsSeparatedByCharactersInSet:NSCharacterSet.newlineCharacterSet]) {
        NSString *line = [line0 stringByTrimmingCharactersInSet:NSCharacterSet.whitespaceCharacterSet];
        if (!line.length || [line hasPrefix:@"#"]) continue;
        NSArray<NSString *> *fields = [line componentsSeparatedByString:@"\t"];
        if (fields.count < 6) continue;
        NSString *rel = [fields[5] stringByTrimmingCharactersInSet:NSCharacterSet.whitespaceCharacterSet];
        if (Exists([root stringByAppendingPathComponent:rel])) ++count;
    }
    return count;
}

static NSString *SafePackName(NSString *name) {
    NSCharacterSet *blocked = [NSCharacterSet characterSetWithCharactersInString:@"\\/:*?\"<>|"];
    NSMutableString *clean = [NSMutableString string];
    for (NSUInteger i = 0; i < name.length; ++i) {
        unichar c = [name characterAtIndex:i];
        unichar out = [blocked characterIsMember:c] ? (unichar)' ' : c;
        [clean appendString:[NSString stringWithCharacters:&out length:1]];
    }
    NSString *text = [clean stringByTrimmingCharactersInSet:NSCharacterSet.whitespaceCharacterSet];
    while ([text hasSuffix:@"."]) text = [[text substringToIndex:text.length - 1] stringByTrimmingCharactersInSet:NSCharacterSet.whitespaceCharacterSet];
    if (text.length > 60) text = [[text substringToIndex:60] stringByTrimmingCharactersInSet:NSCharacterSet.whitespaceCharacterSet];
    return text.length ? text : @"texture pack";
}

// Little-endian readers over a byte buffer.
static uint16_t LE16(const uint8_t *p) { return (uint16_t)(p[0] | (p[1] << 8)); }
static uint32_t LE32(const uint8_t *p) {
    return (uint32_t)p[0] | ((uint32_t)p[1] << 8) | ((uint32_t)p[2] << 16) | ((uint32_t)p[3] << 24);
}

// Inflates one ZIP entry into `out`. ZIP method 8 is a raw deflate stream (RFC 1951), not the
// zlib-wrapped one uncompress() expects, so inflate is told to skip the header (-15).
static BOOL UnpackEntry(const uint8_t *data, NSUInteger length, uint16_t method,
                        uint32_t packed, uint32_t unpacked, NSMutableData *out) {
    if (packed > length) return NO;
    if (method == 0) {
        [out appendBytes:data length:packed];
        return YES;
    }
    if (method != 8) return NO;
    z_stream stream;
    memset(&stream, 0, sizeof stream);
    if (inflateInit2(&stream, -15) != Z_OK) return NO;
    stream.next_in = (Bytef *)data;
    stream.avail_in = packed;
    // `unpacked` is right for anything a normal zip writer produced; a zip that streamed the entry can
    // leave it 0, so the buffer grows until inflate is satisfied.
    NSUInteger room = unpacked ? (NSUInteger)unpacked + 64 : (NSUInteger)packed * 4 + 4096;
    BOOL ok = NO;
    for (int attempt = 0; attempt < 6; ++attempt) {
        NSMutableData *grown = [NSMutableData dataWithLength:room];
        if (attempt > 0) inflateReset(&stream);   // start the stream over in the bigger buffer
        stream.next_out = (Bytef *)grown.mutableBytes;
        stream.avail_out = (uInt)room;
        stream.next_in = (Bytef *)data;
        stream.avail_in = packed;
        int zr = inflate(&stream, Z_FINISH);
        if (zr == Z_STREAM_END) {
            [out appendBytes:grown.bytes length:(NSUInteger)stream.total_out];
            ok = YES;
            break;
        }
        if (zr != Z_BUF_ERROR && zr != Z_OK) break;
        room *= 4;
        if (room > ((NSUInteger)512 << 20)) break;   // an entry this large is a bad archive
    }
    inflateEnd(&stream);
    return ok;
}

// Extracts a .zip into `target`. Never writes outside it. Returns nil on success, else why.
static NSString *UnzipInto(NSData *zip, NSString *target) {
    const uint8_t *base = zip.bytes;
    NSUInteger length = zip.length;
    if (length < 22) return @"That .zip is empty or truncated.";
    // The end-of-central-directory record sits in the last 64 KiB, after an optional comment.
    NSUInteger floor = length > 65557 ? length - 65557 : 0;
    NSInteger eocd = -1;
    for (NSInteger i = (NSInteger)length - 22; i >= (NSInteger)floor; --i)
        if (LE32(base + i) == 0x06054b50u) { eocd = i; break; }
    if (eocd < 0) return @"That .zip is not readable (no central directory).";

    uint16_t entries = LE16(base + eocd + 10);
    uint32_t directory = LE32(base + eocd + 16);
    if (directory >= length) return @"That .zip is not readable (bad central directory).";

    NSFileManager *fm = NSFileManager.defaultManager;
    NSString *root = [target stringByAppendingString:@"/"];
    NSUInteger at = directory;
    for (uint16_t n = 0; n < entries; ++n) {
        if (at + 46 > length || LE32(base + at) != 0x02014b50u) return @"That .zip is not readable (bad entry).";
        uint16_t method = LE16(base + at + 10);
        uint32_t packed = LE32(base + at + 20);
        uint32_t unpacked = LE32(base + at + 24);
        uint16_t nameLen = LE16(base + at + 28);
        uint16_t extraLen = LE16(base + at + 30);
        uint16_t commentLen = LE16(base + at + 32);
        uint32_t local = LE32(base + at + 42);
        if (at + 46 + nameLen > length) return @"That .zip is not readable (bad name).";
        NSString *name = [[NSString alloc] initWithBytes:base + at + 46 length:nameLen encoding:NSUTF8StringEncoding];
        at += 46u + nameLen + extraLen + commentLen;
        if (!name.length || [name hasSuffix:@"/"]) continue;
        if ([name hasPrefix:@"/"] || [name containsString:@"\\"]) continue;   // never escape the pack
        BOOL escapes = NO;
        for (NSString *part in [name componentsSeparatedByString:@"/"])
            if ([part isEqualToString:@".."]) { escapes = YES; break; }
        if (escapes) continue;

        if (local + 30 > length || LE32(base + local) != 0x04034b50u) continue;
        uint16_t localName = LE16(base + local + 26);
        uint16_t localExtra = LE16(base + local + 28);
        NSUInteger start = local + 30u + localName + localExtra;
        if (start + packed > length) continue;

        NSMutableData *content = [NSMutableData data];
        if (!UnpackEntry(base + start, length - start, method, packed, unpacked, content)) continue;
        NSString *path = [target stringByAppendingPathComponent:name];
        if (![path hasPrefix:root]) continue;
        [fm createDirectoryAtPath:path.stringByDeletingLastPathComponent withIntermediateDirectories:YES attributes:nil error:nil];
        [content writeToFile:path atomically:NO];
    }
    return nil;
}

static void RemoveTree(NSString *path) {
    [NSFileManager.defaultManager removeItemAtPath:path error:nil];
}

// Installs a .zip at `url` into Documents/textures. Returns the pack folder, or nil with *why set.
static NSString *InstallPack(NSURL *url, NSString **why) {
    *why = @"";
    NSString *name = url.lastPathComponent;
    BOOL scoped = [url startAccessingSecurityScopedResource];
    NSData *zip = [NSData dataWithContentsOfURL:url];
    if (scoped) [url stopAccessingSecurityScopedResource];
    if (!zip.length) {
        *why = @"That file could not be read.";
        return nil;
    }
    NSFileManager *fm = NSFileManager.defaultManager;
    NSString *packs = TexturesDir();
    [fm createDirectoryAtPath:packs withIntermediateDirectories:YES attributes:nil error:nil];
    NSString *staging = [packs stringByAppendingPathComponent:
        [NSString stringWithFormat:@".incoming-%08x", arc4random()]];
    RemoveTree(staging);
    [fm createDirectoryAtPath:staging withIntermediateDirectories:YES attributes:nil error:nil];

    NSString *problem = UnzipInto(zip, staging);
    NSString *manifest = ManifestRoot(staging);
    if (problem || !manifest) {
        // Not a manifest pack: accept a PCSX2 .dds pack and flatten it, so the .dds files sit at the
        // pack root where the runtime and the chooser both look.
        NSString *ddsRoot = problem ? nil : Pcsx2Root(staging);
        if (!ddsRoot) {
            RemoveTree(staging);
            *why = problem.length ? problem : kPackNoManifest;
            return nil;
        }
        NSString *flat = [packs stringByAppendingPathComponent:
            [NSString stringWithFormat:@".flat-%08x", arc4random()]];
        RemoveTree(flat);
        [fm createDirectoryAtPath:flat withIntermediateDirectories:YES attributes:nil error:nil];
        NSArray<NSString *> *items = [fm contentsOfDirectoryAtPath:ddsRoot error:nil];
        for (NSString *item in items) {
            NSString *from = [ddsRoot stringByAppendingPathComponent:item];
            BOOL dir = NO;
            if ([fm fileExistsAtPath:from isDirectory:&dir] && !dir)
                [fm copyItemAtPath:from toPath:[flat stringByAppendingPathComponent:item] error:nil];
        }
        RemoveTree(staging);
        staging = flat;
    } else if (![manifest isEqualToString:staging]) {
        NSString *flat = [packs stringByAppendingPathComponent:
            [NSString stringWithFormat:@".flat-%08x", arc4random()]];
        RemoveTree(flat);
        [fm copyItemAtPath:manifest toPath:flat error:nil];
        RemoveTree(staging);
        staging = flat;
    }
    NSString *base = SafePackName(name.stringByDeletingPathExtension.length ? name.stringByDeletingPathExtension : name);
    NSString *target = [packs stringByAppendingPathComponent:base];
    int n = 2;
    while (Exists(target)) target = [packs stringByAppendingPathComponent:
        [NSString stringWithFormat:@"%@ (%d)", base, n++]];
    if (![fm moveItemAtPath:staging toPath:target error:nil]) {
        RemoveTree(staging);
        *why = @"The pack could not be stored. Check free space and try again.";
        return nil;
    }
    if (!ManifestRoot(target)) {
        RemoveTree(target);
        *why = kPackNoManifest;
        return nil;
    }
    return target;
}

static NSString *NameLanguage(NSString *path) {
    NSString *n = path.lastPathComponent.lowercaseString;
    if ([n containsString:@"disc 2"] || [n containsString:@"disc2"] || [n containsString:@"japanese"]) return @"jp";
    if ([n containsString:@"disc 1"] || [n containsString:@"disc1"] || [n containsString:@"english"]) return @"en";
    return @"";
}
static NSString *SerialLanguage(NSString *path) {
    NSFileHandle *fh = [NSFileHandle fileHandleForReadingAtPath:path];
    if (!fh) return @"";
    NSData *head = [fh readDataOfLength:4 << 20];
    [fh closeFile];
    if (!head) return @"";
    NSString *text = [[NSString alloc] initWithData:head encoding:NSISOLatin1StringEncoding];
    if ([text containsString:@"SLUS_219.27"]) return @"en";
    if ([text containsString:@"SLUS_219.30"]) return @"jp";
    return @"";
}
static NSString *DiscFor(NSString *lang) {
    NSArray<NSString *> *names = [NSFileManager.defaultManager contentsOfDirectoryAtPath:DiscsDir() error:nil];
    NSMutableArray<NSString *> *isos = [NSMutableArray array];
    for (NSString *n in names) if ([n.pathExtension.lowercaseString isEqual:@"iso"]) [isos addObject:n];
    [isos sortUsingSelector:@selector(localizedCaseInsensitiveCompare:)];
    NSArray<NSString *> *prefer = [lang isEqual:@"jp"] ? @[@"disc 2", @"disc2", @"japanese"] : @[@"disc 1", @"disc1", @"english"];
    for (NSString *want in prefer)
        for (NSString *iso in isos)
            if ([iso.lowercaseString containsString:want]) return [DiscsDir() stringByAppendingPathComponent:iso];
    if (isos.count == 1 && NameLanguage(isos[0]).length == 0) return [DiscsDir() stringByAppendingPathComponent:isos[0]];
    NSString *stored = Get([lang isEqual:@"jp"] ? @"disc_jp" : @"disc_en", @"");
    if (stored.length && Exists(stored)) return stored;
    return nil;
}
static NSString *Language(void) { return Get(@"language", @"en"); }
static unsigned long long FreeBytes(NSString *path) {
    NSNumber *n = nil;
    [[NSURL fileURLWithPath:path] getResourceValue:&n forKey:NSURLVolumeAvailableCapacityForImportantUsageKey error:nil];
    return n.unsignedLongLongValue;
}
static NSString *LookName(NSString *value) {
    NSArray *names = @[@"Crisp", @"Crisp + edges", @"Soft", @"Soft + edges", @"Sharp", @"Sharp + edges"];
    NSInteger i = value.integerValue;
    return (i >= 0 && i < (NSInteger)names.count) ? names[i] : names[1];
}
static NSString *NextLook(NSString *value) {
    NSInteger i = (value.integerValue + 1) % 6;
    return [NSString stringWithFormat:@"%ld", (long)i];
}
static NSString *ScaleName(NSString *value) {
    if ([value isEqual:@"1"]) return @"1x (native)";
    if ([value isEqual:@"3"]) return @"3x";
    if ([value isEqual:@"2"]) return @"2x";
    return @"3x";
}
static NSString *NextScale(NSString *value) {
    if ([value isEqual:@"2"]) return @"3";
    if ([value isEqual:@"3"] || value.length == 0) return @"1";
    return @"2";
}
static NSString *AspectName(NSString *value) {
    if ([value isEqual:@"4:3"]) return @"4:3 (original)";
    if ([value isEqual:@"fill"] || [value isEqual:@"stretch"]) return @"Fill (stretch)";
    return @"16:9 (fit)";
}
static CGFloat OpacityValue(NSString *value) {
    CGFloat v = value.length ? value.doubleValue : 0.7;
    return MAX(0.2, MIN(1.0, v));
}
static NSString *ColorName(NSString *hex) {
    NSDictionary *names = @{@"#F5A9C1": @"Sakura", @"#E8C46A": @"Gold", @"#7CC7FF": @"Sky",
                            @"#FF8FA3": @"Rose", @"#8FE3C0": @"Mint", @"#F2ECE4": @"White"};
    return names[hex.uppercaseString] ?: hex;
}
static NSString *NextColor(NSString *hex) {
    NSArray *colors = @[@"#F5A9C1", @"#E8C46A", @"#7CC7FF", @"#FF8FA3", @"#8FE3C0", @"#F2ECE4"];
    NSUInteger i = [colors indexOfObject:hex.uppercaseString];
    return colors[(i == NSNotFound ? 0 : i + 1) % colors.count];
}
static NSString *NextOpacity(NSString *value) {
    NSArray *values = @[@"0.35", @"0.45", @"0.55", @"0.7", @"0.85", @"1"];
    NSUInteger i = [values indexOfObject:value];
    return values[(i == NSNotFound ? 3 : i + 1) % values.count];
}

// Subtitle and dialogue options mirror the desktop Subtitles page. The values are the
// same tokens the runtime reads from PS2_SUBTITLE_* and PS2_DIALOGUE_*.
static NSString *SubtitleWeightName(NSString *v) {
    if ([v isEqual:@"thin"]) return @"Thin";
    if ([v isEqual:@"strong"]) return @"Strong";
    return @"Small";
}
static NSString *NextSubtitleWeight(NSString *v) {
    NSArray *values = @[@"thin", @"small", @"strong"];
    NSUInteger i = [values indexOfObject:v];
    return values[(i == NSNotFound ? 1 : i + 1) % values.count];
}
static NSString *NextDialogueWeight(NSString *v) {
    NSArray *values = @[@"thin", @"small", @"strong"];
    NSUInteger i = [values indexOfObject:v];
    return values[(i == NSNotFound ? 0 : i + 1) % values.count];
}
static NSString *SubtitleColorName(NSString *v) {
    NSDictionary *names = @{@"FFFFFF": @"White", @"FFF4DC": @"Warm white",
                            @"FFE066": @"Yellow", @"A8EBFF": @"Cyan"};
    return names[v.uppercaseString] ?: v;
}
static NSString *NextSubtitleColor(NSString *v) {
    NSArray *values = @[@"FFFFFF", @"FFF4DC", @"FFE066", @"A8EBFF"];
    NSUInteger i = [values indexOfObject:v.uppercaseString];
    return values[(i == NSNotFound ? 0 : i + 1) % values.count];
}
static NSString *NextSubtitleOutlineColor(NSString *v) {
    NSArray *values = @[@"000000", @"101C38", @"381020"];
    NSUInteger i = [values indexOfObject:v.uppercaseString];
    return values[(i == NSNotFound ? 0 : i + 1) % values.count];
}
// Dialogue text color has a wider palette (it defaults to black, the game's own ink).
static NSString *NextDialogueColor(NSString *v) {
    NSArray *values = @[@"000000", @"FFFFFF", @"FFF4DC", @"FFE066", @"A8EBFF"];
    NSUInteger i = [values indexOfObject:v.uppercaseString];
    return values[(i == NSNotFound ? 0 : i + 1) % values.count];
}
static NSString *NextDialogueOutlineColor(NSString *v) {
    NSArray *values = @[@"FFF4DC", @"000000", @"101C38", @"381020"];
    NSUInteger i = [values indexOfObject:v.uppercaseString];
    return values[(i == NSNotFound ? 0 : i + 1) % values.count];
}
static NSString *DialogueStyleName(NSString *v) {
    return [v isEqual:@"custom"] ? @"Custom" : @"Original";
}
static NSString *NextDialogueStyle(NSString *v) {
    return [v isEqual:@"custom"] ? @"original" : @"custom";
}
// The subtitle font folder: bundled in the app under game/subtitles/font.
static NSString *SubtitleFontDir(void) {
    return [NSBundle.mainBundle.bundlePath stringByAppendingPathComponent:@"game/subtitles/font"];
}
// The gentle present shader, shipped beside blit-dedither.wgsl.
static NSString *GentleShaderPath(void) {
    return [NSBundle.mainBundle.bundlePath stringByAppendingPathComponent:@"game/blit-subtitles-gentle.wgsl"];
}

@interface RebloomLauncher : UIViewController <UIDocumentPickerDelegate>
@property(nonatomic, strong) UIStackView *rail;
@property(nonatomic, strong) NSLayoutConstraint *railWidthConstraint;
@property(nonatomic, strong) UIStackView *navStack;
@property(nonatomic, copy) NSString *page;
@property(nonatomic, strong) UILabel *heading;
@property(nonatomic, strong) UILabel *subheading;
@property(nonatomic, strong) UIScrollView *scroll;
@property(nonatomic, strong) UIStackView *stack;
@property(nonatomic, strong) UILabel *status;
@property(nonatomic, strong) UIStackView *headerStack;
@property(nonatomic, strong) UIImageView *heroView;
@property(nonatomic, strong) NSLayoutConstraint *heroHeight;
@property(nonatomic, strong) NSLayoutConstraint *scrollTop;
@property(nonatomic, strong) NSLayoutConstraint *stackTopPlain;
@property(nonatomic, strong) NSLayoutConstraint *stackTopHero;
@property(nonatomic, strong) UILabel *discLabel;
@property(nonatomic, strong) UILabel *discDetail;
@property(nonatomic, strong) UIButton *play;
@property(nonatomic, strong) UIButton *dedither;
@property(nonatomic, strong) UIButton *look;
@property(nonatomic, strong) UIButton *aspect;
@property(nonatomic, strong) UIButton *deinterlace;
@property(nonatomic, strong) UIButton *scale;
@property(nonatomic, strong) UIButton *touch;
@property(nonatomic, strong) UIButton *tapAdvance;
@property(nonatomic, strong) UIButton *touchColor;
@property(nonatomic, strong) UIButton *touchOpacity;
@property(nonatomic, strong) UIButton *haptics;
@property(nonatomic, strong) UIButton *stickHaptics;
@property(nonatomic, strong) UIButton *subtitleOutline;
@property(nonatomic, strong) UIButton *subtitleColor;
@property(nonatomic, strong) UIButton *subtitleOutlineColor;
@property(nonatomic, strong) UIButton *dialogueStyle;
@property(nonatomic, strong) UIButton *dialogueColor;
@property(nonatomic, strong) UIButton *dialogueOutlineColor;
@property(nonatomic, strong) UIButton *dialogueOutline;
@property(nonatomic, strong) UISegmentedControl *language;
@property(nonatomic, strong) UIProgressView *progress;
@property(nonatomic, strong) NSURL *pendingISO;
@property(nonatomic, strong) NSURL *pendingPack;
@property(nonatomic, copy) NSArray<NSString *> *otherPacks;
@property(nonatomic) BOOL done;
@property(nonatomic) BOOL started;
@property(nonatomic) BOOL busy;
- (void)acceptISO:(NSURL *)url;
- (void)acceptPack:(NSURL *)url;
- (void)packChosen:(UIButton *)sender;
- (void)dumpTextures;
- (void)startDump;
@end

static __weak RebloomLauncher *g_active;
static NSURL *g_pendingURL;
static NSArray<NSString *> *g_pages;

void ios_launcher_receive_url(void *nsurl) {
    NSURL *url = (__bridge NSURL *)nsurl;
    if (!url || ![url.pathExtension.lowercaseString isEqual:@"iso"]) return;
    g_pendingURL = url;
    dispatch_async(dispatch_get_main_queue(), ^{
        if (g_active) [g_active acceptISO:url];
    });
}

@implementation RebloomLauncher

- (UIInterfaceOrientationMask)supportedInterfaceOrientations { return UIInterfaceOrientationMaskLandscape; }
- (BOOL)prefersStatusBarHidden { return YES; }

- (UILabel *)label:(NSString *)text size:(CGFloat)size bold:(BOOL)bold color:(UIColor *)color {
    UILabel *l = [UILabel new];
    CGFloat shown = size;
    if (size <= 10.0) shown = size + 1.5;
    else if (size <= 13.0) shown = size + 1.0;
    UIFont *font = [UIFont systemFontOfSize:shown weight:bold ? UIFontWeightSemibold : UIFontWeightRegular];
    l.font = font;
    l.textColor = color;
    l.numberOfLines = 0;
    if ([text containsString:@"\n"]) {
        NSMutableParagraphStyle *para = [NSMutableParagraphStyle new];
        para.lineSpacing = 2;
        l.attributedText = [[NSAttributedString alloc] initWithString:text attributes:@{
            NSFontAttributeName: font, NSForegroundColorAttributeName: color, NSParagraphStyleAttributeName: para}];
    } else {
        l.text = text;
    }
    return l;
}

- (UIButton *)button:(NSString *)title action:(SEL)action primary:(BOOL)primary {
    UIButton *b = [UIButton buttonWithType:UIButtonTypeSystem];
    b.backgroundColor = RGB(primary ? 0xC94F6D : 0x2B1423);
    b.layer.cornerRadius = 9;
    b.layer.borderColor = RGB(0x5B2B41).CGColor;
    b.layer.borderWidth = primary ? 0 : 1;
    [b setTitle:title forState:UIControlStateNormal];
    [b setTitleColor:RGB(0xFFF4EF) forState:UIControlStateNormal];
    b.titleLabel.font = [UIFont systemFontOfSize:15 weight:UIFontWeightSemibold];
    b.contentEdgeInsets = UIEdgeInsetsMake(10, 14, 10, 14);
    [b addTarget:self action:action forControlEvents:UIControlEventTouchUpInside];
    [b.heightAnchor constraintGreaterThanOrEqualToConstant:48].active = YES;
    return b;
}

- (UIView *)card {
    UIView *v = [UIView new];
    v.backgroundColor = RGB(0x2B1423);
    v.layer.cornerRadius = 12;
    v.layer.borderColor = RGB(0x5B2B41).CGColor;
    v.layer.borderWidth = 1;
    return v;
}

- (UIStackView *)cardStack:(UIView *)card spacing:(CGFloat)spacing {
    UIStackView *s = [[UIStackView alloc] init];
    s.axis = UILayoutConstraintAxisVertical;
    s.spacing = spacing;
    s.translatesAutoresizingMaskIntoConstraints = NO;
    [card addSubview:s];
    [NSLayoutConstraint activateConstraints:@[
        [s.topAnchor constraintEqualToAnchor:card.topAnchor constant:18],
        [s.leadingAnchor constraintEqualToAnchor:card.leadingAnchor constant:18],
        [s.trailingAnchor constraintEqualToAnchor:card.trailingAnchor constant:-18],
        [s.bottomAnchor constraintEqualToAnchor:card.bottomAnchor constant:-18]
    ]];
    return s;
}

- (UIStackView *)row:(NSString *)title value:(UIButton *)value {
    UIStackView *row = [[UIStackView alloc] initWithArrangedSubviews:@[
        [self label:title size:14 bold:NO color:RGB(0xFFF4EF)],
        [UIView new],
        value
    ]];
    row.axis = UILayoutConstraintAxisHorizontal;
    row.alignment = UIStackViewAlignmentCenter;
    row.spacing = 10;
    return row;
}

- (UIButton *)navButton:(NSString *)title {
    UIButton *b = [UIButton buttonWithType:UIButtonTypeSystem];
    b.contentHorizontalAlignment = UIControlContentHorizontalAlignmentLeft;
    b.contentEdgeInsets = UIEdgeInsetsMake(0, 10, 0, 10);
    b.layer.cornerRadius = 8;
    [b setTitle:title forState:UIControlStateNormal];
    b.titleLabel.font = [UIFont systemFontOfSize:16 weight:UIFontWeightSemibold];
    [b addTarget:self action:@selector(nav:) forControlEvents:UIControlEventTouchUpInside];
    [b.heightAnchor constraintEqualToConstant:41].active = YES;
    return b;
}

- (void)viewDidLoad {
    [super viewDidLoad];
    self.view.backgroundColor = RGB(0x180B14);
    LoadSettings();
    g_active = self;
    g_pages = @[@"Play", @"Install", @"Settings", @"Support", @"About"];
    self.page = @"Play";
    [NSFileManager.defaultManager createDirectoryAtPath:DiscsDir() withIntermediateDirectories:YES attributes:nil error:nil];
    [NSFileManager.defaultManager createDirectoryAtPath:GameData() withIntermediateDirectories:YES attributes:nil error:nil];

    UIView *rail = [UIView new];
    rail.backgroundColor = RGB(0x10070E);
    rail.translatesAutoresizingMaskIntoConstraints = NO;
    [self.view addSubview:rail];
    UILayoutGuide *safe = self.view.safeAreaLayoutGuide;
    self.railWidthConstraint = [rail.widthAnchor constraintEqualToConstant:126];
    [NSLayoutConstraint activateConstraints:@[
        [rail.leadingAnchor constraintEqualToAnchor:safe.leadingAnchor],
        [rail.topAnchor constraintEqualToAnchor:self.view.topAnchor],
        [rail.bottomAnchor constraintEqualToAnchor:self.view.bottomAnchor],
        self.railWidthConstraint,
    ]];

    UIStackView *railStack = [[UIStackView alloc] init];
    railStack.axis = UILayoutConstraintAxisVertical;
    railStack.spacing = 4;
    railStack.translatesAutoresizingMaskIntoConstraints = NO;
    [rail addSubview:railStack];
    [NSLayoutConstraint activateConstraints:@[
        [railStack.topAnchor constraintEqualToAnchor:safe.topAnchor constant:16],
        [railStack.leadingAnchor constraintEqualToAnchor:rail.leadingAnchor constant:9],
        [railStack.trailingAnchor constraintEqualToAnchor:rail.trailingAnchor constant:-9],
        [railStack.bottomAnchor constraintEqualToAnchor:safe.bottomAnchor constant:-8],
    ]];

    UIImage *railLogo = [UIImage imageNamed:@"rail-logo"];
    if (railLogo) {
        UIImageView *logo = [[UIImageView alloc] initWithImage:railLogo];
        logo.contentMode = UIViewContentModeScaleAspectFit;
        [logo.heightAnchor constraintEqualToConstant:42].active = YES;
        [railStack addArrangedSubview:logo];
    } else {
        [railStack addArrangedSubview:[self label:@"REBLOOM" size:20 bold:YES color:RGB(0xF5A9C1)]];
        [railStack addArrangedSubview:[self label:@"SAKURA WARS V" size:7 bold:YES color:RGB(0xE3BDCD)]];
    }
    UIView *gap = [UIView new];
    [gap.heightAnchor constraintEqualToConstant:8].active = YES;
    [railStack addArrangedSubview:gap];

    self.navStack = [UIStackView new];
    self.navStack.axis = UILayoutConstraintAxisVertical;
    self.navStack.spacing = 0;
    [self.navStack setContentHuggingPriority:1 forAxis:UILayoutConstraintAxisVertical];
    for (NSUInteger i = 0; i < g_pages.count; i++) {
        if (i == 3) {
            UIView *spacer = [UIView new];
            [spacer setContentHuggingPriority:1 forAxis:UILayoutConstraintAxisVertical];
            [self.navStack addArrangedSubview:spacer];
        }
        UIButton *button = [self navButton:g_pages[i]];
        [self.navStack addArrangedSubview:button];
        [self.navStack setCustomSpacing:(i == 2 ? 0 : 8) afterView:button];
    }
    [railStack addArrangedSubview:self.navStack];

    UIView *pane = [UIView new];
    pane.translatesAutoresizingMaskIntoConstraints = NO;
    [self.view addSubview:pane];
    [NSLayoutConstraint activateConstraints:@[
        [pane.leadingAnchor constraintEqualToAnchor:rail.trailingAnchor],
        [pane.trailingAnchor constraintEqualToAnchor:safe.trailingAnchor],
        [pane.topAnchor constraintEqualToAnchor:safe.topAnchor],
        [pane.bottomAnchor constraintEqualToAnchor:safe.bottomAnchor],
    ]];

    self.heading = [self label:@"" size:26 bold:YES color:RGB(0xFFF4EF)];
    self.subheading = [self label:@"" size:11 bold:NO color:RGB(0xE3BDCD)];
    self.headerStack = [[UIStackView alloc] initWithArrangedSubviews:@[self.heading, self.subheading]];
    self.headerStack.axis = UILayoutConstraintAxisVertical;
    self.headerStack.spacing = 3;
    self.headerStack.translatesAutoresizingMaskIntoConstraints = NO;
    [pane addSubview:self.headerStack];

    self.scroll = [UIScrollView new];
    self.scroll.alwaysBounceVertical = YES;
    self.scroll.translatesAutoresizingMaskIntoConstraints = NO;
    [pane addSubview:self.scroll];
    self.status = [self label:@"" size:11 bold:NO color:RGB(0xE3BDCD)];
    self.status.backgroundColor = RGB(0x200D1A);
    self.status.translatesAutoresizingMaskIntoConstraints = NO;
    [pane addSubview:self.status];

    self.scrollTop = [self.scroll.topAnchor constraintEqualToAnchor:self.headerStack.bottomAnchor];
    [NSLayoutConstraint activateConstraints:@[
        [self.headerStack.topAnchor constraintEqualToAnchor:pane.topAnchor],
        [self.headerStack.leadingAnchor constraintEqualToAnchor:pane.leadingAnchor constant:22],
        [self.headerStack.trailingAnchor constraintEqualToAnchor:pane.trailingAnchor constant:-22],
        self.scrollTop,
        [self.scroll.leadingAnchor constraintEqualToAnchor:pane.leadingAnchor],
        [self.scroll.trailingAnchor constraintEqualToAnchor:pane.trailingAnchor],
        [self.scroll.bottomAnchor constraintEqualToAnchor:self.status.topAnchor constant:-8],
        [self.status.leadingAnchor constraintEqualToAnchor:pane.leadingAnchor],
        [self.status.trailingAnchor constraintEqualToAnchor:pane.trailingAnchor],
        [self.status.bottomAnchor constraintEqualToAnchor:pane.bottomAnchor],
        [self.status.heightAnchor constraintEqualToConstant:28],
    ]];

    // The Play hero is edge to edge in the pane, above the text, like ReDUB's Game page.
    self.heroView = [[UIImageView alloc] initWithImage:[UIImage imageWithContentsOfFile:
        [NSBundle.mainBundle pathForResource:@"hero" ofType:@"jpg"]]];
    self.heroView.contentMode = UIViewContentModeScaleAspectFill;
    self.heroView.clipsToBounds = YES;
    self.heroView.hidden = YES;
    self.heroView.translatesAutoresizingMaskIntoConstraints = NO;
    [self.scroll addSubview:self.heroView];
    self.heroHeight = [self.heroView.heightAnchor constraintEqualToConstant:240];
    [NSLayoutConstraint activateConstraints:@[
        self.heroHeight,
        [self.heroView.leadingAnchor constraintEqualToAnchor:self.scroll.frameLayoutGuide.leadingAnchor],
        [self.heroView.trailingAnchor constraintEqualToAnchor:self.scroll.frameLayoutGuide.trailingAnchor],
        [self.heroView.topAnchor constraintEqualToAnchor:self.scroll.contentLayoutGuide.topAnchor],
    ]];

    self.stack = [UIStackView new];
    self.stack.axis = UILayoutConstraintAxisVertical;
    self.stack.spacing = 14;
    self.stack.translatesAutoresizingMaskIntoConstraints = NO;
    [self.scroll addSubview:self.stack];
    self.stackTopPlain = [self.stack.topAnchor constraintEqualToAnchor:self.scroll.contentLayoutGuide.topAnchor];
    self.stackTopHero = [self.stack.topAnchor constraintEqualToAnchor:self.heroView.bottomAnchor constant:12];
    self.stackTopPlain.active = YES;
    [NSLayoutConstraint activateConstraints:@[
        [self.stack.leadingAnchor constraintEqualToAnchor:self.scroll.contentLayoutGuide.leadingAnchor constant:22],
        [self.stack.trailingAnchor constraintEqualToAnchor:self.scroll.contentLayoutGuide.trailingAnchor constant:-22],
        [self.stack.bottomAnchor constraintEqualToAnchor:self.scroll.contentLayoutGuide.bottomAnchor constant:-8],
        [self.stack.widthAnchor constraintEqualToAnchor:self.scroll.frameLayoutGuide.widthAnchor constant:-44],
    ]];

    [self render];
    if (g_pendingURL) [self acceptISO:g_pendingURL];
}

- (void)nav:(UIButton *)sender {
    if (self.busy) return;
    self.page = sender.currentTitle;
    [self render];
}

- (void)viewDidLayoutSubviews {
    [super viewDidLayoutSubviews];
    CGFloat rail = self.view.bounds.size.width < 800 ? 126 : 160;
    if (self.railWidthConstraint.constant != rail) self.railWidthConstraint.constant = rail;
    CGFloat width = self.scroll.bounds.size.width;
    if (width > 1) {
        CGFloat hero = MAX(120, width / 3.0);
        if (fabs(self.heroHeight.constant - hero) > 0.5) self.heroHeight.constant = hero;
    }
}

- (void)render {
    for (UIView *v in [self.stack.arrangedSubviews copy]) {
        [self.stack removeArrangedSubview:v];
        [v removeFromSuperview];
    }
    self.discLabel = nil;
    self.discDetail = nil;
    self.play = nil;
    self.dedither = nil;
    self.look = nil;
    self.aspect = nil;
    self.deinterlace = nil;
    self.scale = nil;
    self.touch = nil;
    self.tapAdvance = nil;
    self.touchColor = nil;
    self.touchOpacity = nil;
    self.haptics = nil;
    self.stickHaptics = nil;
    self.language = nil;
    self.progress = nil;

    for (UIView *view in self.navStack.arrangedSubviews) {
        if (![view isKindOfClass:UIButton.class]) continue;  // the flexible spacer is not a nav button
        UIButton *b = (UIButton *)view;
        BOOL on = [b.currentTitle isEqual:self.page];
        b.backgroundColor = on ? RGB(0xC94F6D) : RGB(0x2B1423);
        b.layer.borderWidth = on ? 0 : 1;
        b.layer.borderColor = RGB(0x5B2B41).CGColor;
        [b setTitleColor:on ? RGB(0xFFF4EF) : RGB(0xE3BDCD) forState:UIControlStateNormal];
    }

    BOOL play = [self.page isEqual:@"Play"];
    self.heading.hidden = play;
    self.subheading.hidden = play;
    self.heroView.hidden = !play;
    self.stackTopPlain.active = !play;
    self.stackTopHero.active = play;
    self.scrollTop.constant = play ? 0 : 12;

    if ([self.page isEqual:@"Play"]) [self pagePlay];
    else if ([self.page isEqual:@"Install"]) [self pageInstall];
    else if ([self.page isEqual:@"Settings"]) [self pageSettings];
    else if ([self.page isEqual:@"Support"]) [self pageSupport];
    else [self pageAbout];
    [self refresh];
}

- (void)head:(NSString *)title subtitle:(NSString *)subtitle {
    self.heading.text = title;
    self.subheading.text = subtitle;
}

- (void)pagePlay {
    NSString *disc = DiscFor(Language());
    BOOL has = disc != nil;
    [self.stack addArrangedSubview:[self label:has ? @"READY  /  iOS ARM64" : @"NO DISC  /  iOS ARM64"
        size:10 bold:YES color:RGB(0xF5A9C1)]];
    [self.stack addArrangedSubview:[self label:@"Sakura Wars V: So Long, My Love"
        size:24 bold:YES color:RGB(0xFFF4EF)]];
    self.discDetail = [self label:@"" size:14 bold:NO color:RGB(0xE3BDCD)];
    [self.stack addArrangedSubview:self.discDetail];

    self.play = [self button:@"Play" action:@selector(playPressed) primary:YES];
    UIStackView *actions = [[UIStackView alloc] initWithArrangedSubviews:@[
        self.play, [self button:@"Import disc..." action:@selector(chooseDisc) primary:NO]
    ]];
    actions.axis = UILayoutConstraintAxisHorizontal;
    actions.spacing = 10;
    actions.distribution = UIStackViewDistributionFillEqually;
    [self.stack addArrangedSubview:actions];

    self.discLabel = [self label:@"" size:11 bold:NO color:RGB(0xE3BDCD)];
    [self.stack addArrangedSubview:self.discLabel];

    self.progress = [[UIProgressView alloc] initWithProgressViewStyle:UIProgressViewStyleDefault];
    self.progress.hidden = YES;
    [self.stack addArrangedSubview:self.progress];

    UIView *voiceCard = [self card];
    UIStackView *voice = [self cardStack:voiceCard spacing:8];
    [voice addArrangedSubview:[self label:@"VOICE LANGUAGE" size:10 bold:YES color:RGB(0xF5A9C1)]];
    self.language = [[UISegmentedControl alloc] initWithItems:@[@"English (Disc 1)", @"Japanese (Disc 2)"]];
    self.language.selectedSegmentIndex = [Language() isEqual:@"jp"] ? 1 : 0;
    [self.language addTarget:self action:@selector(languageChanged) forControlEvents:UIControlEventValueChanged];
    [voice addArrangedSubview:self.language];
    [voice addArrangedSubview:[self label:@"Japanese voices require importing Disc 2. Import both discs to switch freely."
                                     size:12 bold:NO color:RGB(0xE3BDCD)]];
    [self.stack addArrangedSubview:voiceCard];

    UIView *touchCard = [self card];
    UIStackView *touchStack = [self cardStack:touchCard spacing:6];
    [touchStack addArrangedSubview:[self label:@"TOUCH AND CONTROLLERS" size:10 bold:YES color:RGB(0xF5A9C1)]];
    [touchStack addArrangedSubview:[self label:([Get(@"touch", @"1") isEqual:@"1"]
        ? @"The on-screen pad is shown during play. Settings -> Controls changes it."
        : @"The on-screen pad is off. Settings -> Controls turns it on.")
        size:13 bold:NO color:RGB(0xFFF4EF)]];
    [touchStack addArrangedSubview:[self label:@"A Bluetooth controller works at the same time: pair it in iOS Settings > Bluetooth."
        size:11 bold:NO color:RGB(0xE3BDCD)]];
    [self.stack addArrangedSubview:touchCard];
}

- (void)pageInstall {
    [self head:@"Install" subtitle:@"Import a copy of your own disc. The ISO is copied into app storage."];
    UIView *one = [self card];
    UIStackView *s1 = [self cardStack:one spacing:8];
    [s1 addArrangedSubview:[self label:@"DISC 1 (ENGLISH)" size:9 bold:YES color:RGB(0xE3BDCD)]];
    [s1 addArrangedSubview:[self label:@"Choose a plain .iso. The launcher copies it into discs/ and checks the serial. "
        "The file you imported from can be deleted afterwards." size:12 bold:NO color:RGB(0xFFF4EF)]];
    [s1 addArrangedSubview:[self button:@"Import disc..." action:@selector(chooseDisc) primary:YES]];
    [self.stack addArrangedSubview:one];

    UIView *two = [self card];
    UIStackView *s2 = [self cardStack:two spacing:8];
    [s2 addArrangedSubview:[self label:@"DISC 2 (JAPANESE)" size:9 bold:YES color:RGB(0xE3BDCD)]];
    [s2 addArrangedSubview:[self label:@"Import Disc 2 as well for Japanese voices. The voice switch is on the Play page."
        size:12 bold:NO color:RGB(0xFFF4EF)]];
    [s2 addArrangedSubview:[self button:@"Import Disc 2..." action:@selector(chooseDisc) primary:NO]];
    [self.stack addArrangedSubview:two];

    UIView *three = [self card];
    UIStackView *s3 = [self cardStack:three spacing:6];
    [s3 addArrangedSubview:[self label:@"STORAGE" size:9 bold:YES color:RGB(0xE3BDCD)]];
    [s3 addArrangedSubview:[self label:[NSString stringWithFormat:@"Free space: %.1f GB\nFolder: %@",
        FreeBytes(DiscsDir()) / 1e9, DiscsDir()] size:10 bold:NO color:RGB(0xE3BDCD)]];
    [self.stack addArrangedSubview:three];
}

- (void)pageSettings {
    [self head:@"Settings" subtitle:@"Changes apply on the next game launch."];    UIView *display = [self card];
    UIStackView *d = [self cardStack:display spacing:10];
    [d addArrangedSubview:[self label:@"DISPLAY" size:10 bold:YES color:RGB(0xF5A9C1)]];
    self.aspect = [self button:@"" action:@selector(toggleAspect) primary:NO];
    self.scale = [self button:@"" action:@selector(cycleScale) primary:NO];
    [d addArrangedSubview:[self row:@"Aspect" value:self.aspect]];
    [d addArrangedSubview:[self row:@"Internal resolution" value:self.scale]];
    [self.stack addArrangedSubview:display];

    UIView *graphics = [self card];
    UIStackView *g = [self cardStack:graphics spacing:10];
    [g addArrangedSubview:[self label:@"GRAPHICS" size:10 bold:YES color:RGB(0xF5A9C1)]];
    self.look = [self button:@"" action:@selector(cycleLook) primary:NO];
    self.deinterlace = [self button:@"" action:@selector(toggleDeinterlace) primary:NO];
    [g addArrangedSubview:[self row:@"Picture look" value:self.look]];
    [g addArrangedSubview:[self row:@"Deinterlace" value:self.deinterlace]];
    [self.stack addArrangedSubview:graphics];

    UIView *controls = [self card];
    UIStackView *c = [self cardStack:controls spacing:8];
    [c addArrangedSubview:[self label:@"CONTROLS" size:10 bold:YES color:RGB(0xF5A9C1)]];
    self.touch = [self button:@"" action:@selector(toggleTouch) primary:NO];
    [c addArrangedSubview:[self row:@"On-screen controls" value:self.touch]];
    self.touchColor = [self button:@"" action:@selector(cycleTouchColor) primary:NO];
    [c addArrangedSubview:[self row:@"Touch color" value:self.touchColor]];
    self.touchOpacity = [self button:@"" action:@selector(cycleTouchOpacity) primary:NO];
    [c addArrangedSubview:[self row:@"Touch opacity" value:self.touchOpacity]];
    self.haptics = [self button:@"" action:@selector(toggleHaptics) primary:NO];
    [c addArrangedSubview:[self row:@"Button haptics" value:self.haptics]];
    self.stickHaptics = [self button:@"" action:@selector(toggleStickHaptics) primary:NO];
    [c addArrangedSubview:[self row:@"Stick haptics" value:self.stickHaptics]];
    self.tapAdvance = [self button:@"" action:@selector(toggleTapAdvance) primary:NO];
    [c addArrangedSubview:[self row:@"Tap to advance" value:self.tapAdvance]];
    [c addArrangedSubview:[self label:@"Touch color and opacity apply at the next launch. Stick haptics click when the analog leaves the centre and reaches the outer ring. "
        "Keyboard and gamepad bindings live in game-data/keys.ini and gamepad.ini. "
        "A Bluetooth controller uses the standard mapping and works beside the touch pad." size:10 bold:NO color:RGB(0xE3BDCD)]];
    [self.stack addArrangedSubview:controls];

    UIView *subtitles = [self card];
    UIStackView *subs = [self cardStack:subtitles spacing:8];
    [subs addArrangedSubview:[self label:@"SUBTITLES" size:10 bold:YES color:RGB(0xF5A9C1)]];
    self.subtitleOutline = [self button:@"" action:@selector(cycleSubtitleOutline) primary:NO];
    [subs addArrangedSubview:[self row:@"Movie outline" value:self.subtitleOutline]];
    self.subtitleColor = [self button:@"" action:@selector(cycleSubtitleColor) primary:NO];
    [subs addArrangedSubview:[self row:@"Movie text color" value:self.subtitleColor]];
    self.subtitleOutlineColor = [self button:@"" action:@selector(cycleSubtitleOutlineColor) primary:NO];
    [subs addArrangedSubview:[self row:@"Movie outline color" value:self.subtitleOutlineColor]];
    self.dialogueStyle = [self button:@"" action:@selector(cycleDialogueStyle) primary:NO];
    [subs addArrangedSubview:[self row:@"Dialogue appearance" value:self.dialogueStyle]];
    self.dialogueColor = [self button:@"" action:@selector(cycleDialogueColor) primary:NO];
    [subs addArrangedSubview:[self row:@"Dialogue text color" value:self.dialogueColor]];
    self.dialogueOutlineColor = [self button:@"" action:@selector(cycleDialogueOutlineColor) primary:NO];
    [subs addArrangedSubview:[self row:@"Dialogue outline color" value:self.dialogueOutlineColor]];
    self.dialogueOutline = [self button:@"" action:@selector(cycleDialogueOutline) primary:NO];
    [subs addArrangedSubview:[self row:@"Dialogue outline" value:self.dialogueOutline]];
    [subs addArrangedSubview:[self label:@"Movies use clean subtitles. Dialogue keeps its original appearance unless Custom is selected. Restart the game after changes."
        size:10 bold:NO color:RGB(0xE3BDCD)]];
    [self.stack addArrangedSubview:subtitles];

    UIView *advanced = [self card];
    UIStackView *a = [self cardStack:advanced spacing:8];
    [a addArrangedSubview:[self label:@"ADVANCED" size:10 bold:YES color:RGB(0xF5A9C1)]];
    self.dedither = [self button:@"" action:@selector(toggleDedither) primary:NO];
    [a addArrangedSubview:[self row:@"De-dither" value:self.dedither]];
    [a addArrangedSubview:[self button:@"Clear game cache" action:@selector(clearCache) primary:NO]];
    [a addArrangedSubview:[self label:@"Removes logs, states and translated-code caches. Memory cards are kept."
        size:10 bold:NO color:RGB(0xE3BDCD)]];
    [self.stack addArrangedSubview:advanced];

    UIView *packs = [self card];
    UIStackView *p = [self cardStack:packs spacing:8];
    [p addArrangedSubview:[self label:@"TEXTURE PACK" size:10 bold:YES color:RGB(0xF5A9C1)]];
    NSString *active = ActivePack();
    int count = PackTextureCount(active);
    NSString *dds = active ? nil : ActiveDdsPack();
    NSString *note;
    if (!active && dds) {
        note = [NSString stringWithFormat:@"%d PCSX2 replacement textures ready.\n%@", CountDds(dds), dds];
    } else if (!active) {
        note = Get(@"textures", @"").length
            ? @"Selected, but not usable: this folder has no .dds files and no textures_index.tsv, "
              @"so the game would run with no pack."
            : @"No pack installed. A pack is a .zip that contains textures_index.tsv, or a folder of "
              @"PCSX2 .dds textures. Loose PNGs are ignored, and no pack ships with Rebloom.";
    } else if (count <= 0) {
        note = @"That pack's textures_index.tsv lists no PNG that is there. Install it again, or turn it off.";
    } else {
        note = [NSString stringWithFormat:@"%d replacement textures ready.\n%@", count, active];
    }
    BOOL usable = (active && count > 0) || (dds != nil);
    [p addArrangedSubview:[self label:note size:11 bold:NO color:usable ? RGB(0xFFF4EF) : RGB(0xE3BDCD)]];
    [p addArrangedSubview:[self button:@"Install .zip..." action:@selector(choosePack) primary:YES]];
    [p addArrangedSubview:[self button:@"Game's own (none)" action:@selector(clearPack) primary:NO]];
    // With more than one pack installed, offer the switch without going through the picker again.
    NSString *packsRoot = TexturesDir();
    NSString *current = Get(@"textures", @"");
    NSArray<NSString *> *entries = [[NSFileManager.defaultManager contentsOfDirectoryAtPath:packsRoot error:nil]
        sortedArrayUsingSelector:@selector(compare:)];
    NSMutableArray<NSString *> *others = [NSMutableArray array];
    for (NSString *entry in entries) {
        if ([entry hasPrefix:@"."]) continue;
        NSString *path = [packsRoot stringByAppendingPathComponent:entry];
        if (!IsDir(path) || (!ManifestRoot(path) && !Pcsx2Root(path))) continue;
        if ([entry isEqualToString:current]) continue;
        [others addObject:entry];
    }
    self.otherPacks = others;
    for (NSUInteger i = 0; i < others.count; ++i) {
        UIButton *b = [self button:others[i] action:@selector(packChosen:) primary:NO];
        b.tag = (NSInteger)i;
        [p addArrangedSubview:b];
    }
    if (active) [p addArrangedSubview:[self button:@"Remove pack" action:@selector(removePack) primary:NO]];
    [p addArrangedSubview:[self button:@"Make a pack..." action:@selector(dumpTextures) primary:NO]];
    [p addArrangedSubview:[self label:@"Make a pack plays the game once and writes every texture it sees into "
        @"game-data/texture-dump, which you can then edit and install. Extracted textures are the game's art."
        size:10 bold:NO color:RGB(0xE3BDCD)]];
    [self.stack addArrangedSubview:packs];
}

- (void)packChosen:(UIButton *)sender {
    NSInteger at = sender.tag;
    if (at < 0 || at >= (NSInteger)self.otherPacks.count) return;
    Set(@"textures", self.otherPacks[(NSUInteger)at]);
    [self render];
}

// Starts the game with the dump on. The dump is written while the game runs, so nothing has to survive
// the game being closed.
- (void)dumpTextures {
    NSString *disc = DiscFor(Language());
    if (!disc) { [self alert:@"Import a disc first: the dump is made by playing the game."]; return; }
    NSString *folder = [GameData() stringByAppendingPathComponent:@"texture-dump"];
    NSFileManager *fm = NSFileManager.defaultManager;
    [fm createDirectoryAtPath:[folder stringByAppendingPathComponent:@"tex"]
  withIntermediateDirectories:YES attributes:nil error:nil];
    NSArray *existing = [fm contentsOfDirectoryAtPath:[folder stringByAppendingPathComponent:@"tex"] error:nil];
    if (existing.count > 0) {
        UIAlertController *a = [UIAlertController alertControllerWithTitle:@"Make a texture pack"
            message:[NSString stringWithFormat:@"There is already a dump in\n%@\n\nAdd to it? Existing PNGs are kept.", folder]
            preferredStyle:UIAlertControllerStyleAlert];
        [a addAction:[UIAlertAction actionWithTitle:@"Cancel" style:UIAlertActionStyleCancel handler:nil]];
        [a addAction:[UIAlertAction actionWithTitle:@"Add to it" style:UIAlertActionStyleDefault
                                              handler:^(UIAlertAction *action) { [self startDump]; }]];
        [self presentViewController:a animated:YES completion:nil];
        return;
    }
    [self startDump];
}

- (void)startDump {
    NSString *disc = DiscFor(Language());
    if (!disc) return;
    NSString *data = GameData();
    [NSFileManager.defaultManager createDirectoryAtPath:data withIntermediateDirectories:YES attributes:nil error:nil];
    NSString *memcard = [data stringByAppendingPathComponent:([Language() isEqual:@"jp"] ? @"play-japanese.ps2" : @"play-english.ps2")];
    g_arguments = [NSMutableArray arrayWithObjects:
        @"SakuraWarsV", @"--disc", disc, @"--game-dir", data, @"--memcard", memcard, @"--window", nil];

    setenv("PS2_LOOK", Get(@"look", @"1").UTF8String, 1);
    setenv("PS2_ASPECT", Get(@"aspect", @"16:9").UTF8String, 1);
    setenv("PS2_PRESENT_MODE", "fifo", 1);
    setenv("PS2_WINDOW_TITLE", "Sakura Wars V: So Long, My Love - Rebloom", 1);
    setenv("REBLOOM_TOUCH", [Get(@"touch", @"1") isEqual:@"1"] ? "1" : "0", 1);
    setenv("REBLOOM_TAP", [Get(@"tap_advance", @"1") isEqual:@"1"] ? "1" : "0", 1);
    setenv("REBLOOM_TOUCH_HAPTICS", [Get(@"haptics", @"1") isEqual:@"1"] ? "1" : "0", 1);
    setenv("REBLOOM_TOUCH_STICK_HAPTICS", [Get(@"stick_haptics", @"1") isEqual:@"1"] ? "1" : "0", 1);
    setenv("REBLOOM_TOUCH_COLOR", Get(@"touch_color", @"#F5A9C1").UTF8String, 1);
    setenv("REBLOOM_TOUCH_OPACITY", Get(@"touch_opacity", @"0.7").UTF8String, 1);
    NSString *db = [NSBundle.mainBundle pathForResource:@"gamecontrollerdb" ofType:@"txt"];
    if (db.length) setenv("SDL_GAMECONTROLLERCONFIG_FILE", db.fileSystemRepresentation, 1);
    if ([Get(@"deinterlace", @"off") isEqual:@"off"]) setenv("PS2_NO_DEINTERLACE", "1", 1);
    NSString *scale = Get(@"scale", @"1");
    if (scale.length) setenv("PS2_SCALE", scale.UTF8String, 1);
    if ([Get(@"dedither", @"0") isEqual:@"1"] && Exists(ShaderPath()))
        setenv("PS2_BLIT_SHADER", ShaderPath().fileSystemRepresentation, 1);
    else if (Exists(GentleShaderPath()))
        setenv("PS2_BLIT_SHADER", GentleShaderPath().fileSystemRepresentation, 1);
    // The dump wins over any installed pack: a pack must not be dumped over itself.
    unsetenv("PS2_TEX_OVERRIDE_DIR");
    unsetenv("PS2_TEX_OVERRIDE_ALL");
    setenv("PS2_DUMP_TEXTURES",
           [GameData() stringByAppendingPathComponent:@"texture-dump"].fileSystemRepresentation, 1);
    [UIApplication sharedApplication].idleTimerDisabled = YES;
    self.started = YES;
    self.done = YES;
}

- (void)pageSupport {
    [self head:@"Support" subtitle:@"What the launcher did, and where things are. Nothing is uploaded."];
    UIView *diag = [self card];
    UIStackView *d = [self cardStack:diag spacing:8];
    [d addArrangedSubview:[self label:@"DIAGNOSTICS" size:9 bold:YES color:RGB(0xE3BDCD)]];
    NSString *disc = DiscFor(Language());
    [d addArrangedSubview:[self label:[NSString stringWithFormat:
        @"Rebloom %s / iOS arm64\ndisc: %@\nlanguage: %@\ntouch: %@\nfolder: %@",
        REBLOOM_VERSION, disc ? disc.lastPathComponent : @"none", [Language() isEqual:@"jp"] ? @"Japanese" : @"English",
        [Get(@"touch", @"1") isEqual:@"1"] ? @"on" : @"off", GameData()]
        size:11 bold:NO color:RGB(0xFFF4EF)]];
    [d addArrangedSubview:[self button:@"Share diagnostics" action:@selector(shareDiagnostics) primary:NO]];
    [self.stack addArrangedSubview:diag];

    UIView *pad = [self card];
    UIStackView *p = [self cardStack:pad spacing:6];
    [p addArrangedSubview:[self label:@"CONTROLLERS" size:9 bold:YES color:RGB(0xE3BDCD)]];
    [p addArrangedSubview:[self label:@"Pair a Bluetooth controller in iOS Settings > Bluetooth before or during play. "
        "The game opens it automatically. Settings -> Controls turns the on-screen pad on or off."
        size:11 bold:NO color:RGB(0xFFF4EF)]];
    [self.stack addArrangedSubview:pad];
}

- (void)pageAbout {
    [self head:@"About" subtitle:[NSString stringWithFormat:@"Rebloom %s", REBLOOM_VERSION]];
    UIView *card = [self card];
    UIStackView *s = [self cardStack:card spacing:10];
    [s addArrangedSubview:[self label:@"Sakura Wars V: So Long, My Love - Rebloom" size:15 bold:YES color:RGB(0xFFF4EF)]];
    [s addArrangedSubview:[self label:@"A native iOS build made by static recompilation. No emulator, no BIOS; "
        "the game's own code is translated ahead of time.\n\n"
        "This package contains the port only. You need your own discs; no game data is included or uploaded.\n\n"
        "Rebloom is a fan project. Sakura Wars is a trademark of SEGA. Launcher design follows the ReDUB launcher's model."
        size:11 bold:NO color:RGB(0xE3BDCD)]];
    [self.stack addArrangedSubview:card];

    UIView *version = [self card];
    UIStackView *v = [self cardStack:version spacing:4];
    [v addArrangedSubview:[self label:@"VERSION" size:9 bold:YES color:RGB(0xE3BDCD)]];
    [v addArrangedSubview:[self label:@REBLOOM_VERSION size:14 bold:YES color:RGB(0xF5A9C1)]];
    [self.stack addArrangedSubview:version];
}

- (void)refresh {
    NSString *disc = DiscFor(Language());
    self.discLabel.text = disc ? disc.lastPathComponent : @"No disc imported yet";
    self.discDetail.text = disc
        ? ([Language() isEqual:@"jp"] ? @"Japanese voices (Disc 2)" : @"English voices (Disc 1)")
        : @"Import your own Disc 1 ISO to begin.";
    self.play.enabled = disc != nil;
    self.play.alpha = disc ? 1.0 : 0.45;
    [self.play setTitle:(disc ? @"Play" : @"Import") forState:UIControlStateNormal];
    [self.dedither setTitle:([Get(@"dedither", @"0") isEqual:@"1"] ? @"On (temporal)" : @"Off") forState:UIControlStateNormal];
    [self.look setTitle:LookName(Get(@"look", @"1")) forState:UIControlStateNormal];
    [self.aspect setTitle:AspectName(Get(@"aspect", @"16:9")) forState:UIControlStateNormal];
    [self.deinterlace setTitle:([Get(@"deinterlace", @"off") isEqual:@"off"] ? @"Off (sharp)" : @"Blend") forState:UIControlStateNormal];
    [self.scale setTitle:ScaleName(Get(@"scale", @"1")) forState:UIControlStateNormal];
    [self.touch setTitle:([Get(@"touch", @"1") isEqual:@"1"] ? @"On" : @"Off") forState:UIControlStateNormal];
    [self.touchColor setTitle:ColorName(Get(@"touch_color", @"#F5A9C1")) forState:UIControlStateNormal];
    [self.touchOpacity setTitle:[NSString stringWithFormat:@"%d%%", (int)lround(OpacityValue(Get(@"touch_opacity", @"0.7")) * 100)] forState:UIControlStateNormal];
    [self.haptics setTitle:([Get(@"haptics", @"1") isEqual:@"1"] ? @"On" : @"Off") forState:UIControlStateNormal];
    [self.stickHaptics setTitle:([Get(@"stick_haptics", @"1") isEqual:@"1"] ? @"On" : @"Off") forState:UIControlStateNormal];
    [self.tapAdvance setTitle:([Get(@"tap_advance", @"1") isEqual:@"1"] ? @"On (tap the screen)" : @"Off") forState:UIControlStateNormal];
    [self.subtitleOutline setTitle:SubtitleWeightName(Get(@"subtitle_outline", @"small")) forState:UIControlStateNormal];
    [self.subtitleColor setTitle:SubtitleColorName(Get(@"subtitle_color", @"FFFFFF")) forState:UIControlStateNormal];
    [self.subtitleOutlineColor setTitle:SubtitleColorName(Get(@"subtitle_outline_color", @"000000")) forState:UIControlStateNormal];
    [self.dialogueStyle setTitle:DialogueStyleName(Get(@"dialogue_style", @"original")) forState:UIControlStateNormal];
    [self.dialogueColor setTitle:SubtitleColorName(Get(@"dialogue_color", @"000000")) forState:UIControlStateNormal];
    [self.dialogueOutlineColor setTitle:SubtitleColorName(Get(@"dialogue_outline_color", @"FFF4DC")) forState:UIControlStateNormal];
    [self.dialogueOutline setTitle:SubtitleWeightName(Get(@"dialogue_outline", @"thin")) forState:UIControlStateNormal];
    if (!self.busy) {
        self.status.text = [NSString stringWithFormat:@"  %@  /  %@  /  %@  /  %@x  /  touch %@  /  Rebloom %s",
            disc ? @"Ready" : @"No disc", [Language() isEqual:@"jp"] ? @"Japanese voices" : @"English voices",
            Get(@"aspect", @"16:9"), Get(@"scale", @"1"),
            [Get(@"touch", @"1") isEqual:@"1"] ? @"on" : @"off", REBLOOM_VERSION];
    }
}

- (void)languageChanged {
    Set(@"language", self.language.selectedSegmentIndex == 1 ? @"jp" : @"en");
    [self refresh];
}
- (void)toggleDedither {
    Set(@"dedither", [Get(@"dedither", @"0") isEqual:@"1"] ? @"0" : @"1");
    [self refresh];
}
- (void)cycleLook {
    Set(@"look", NextLook(Get(@"look", @"1")));
    [self refresh];
}
- (void)toggleAspect {
    NSString *now = Get(@"aspect", @"16:9");
    Set(@"aspect", [now isEqual:@"16:9"] ? @"4:3" : [now isEqual:@"4:3"] ? @"fill" : @"16:9");
    [self refresh];
}
- (void)toggleDeinterlace {
    Set(@"deinterlace", [Get(@"deinterlace", @"off") isEqual:@"off"] ? @"blend" : @"off");
    [self refresh];
}
- (void)cycleScale {
    Set(@"scale", NextScale(Get(@"scale", @"1")));
    [self refresh];
}
- (void)toggleTouch {
    Set(@"touch", [Get(@"touch", @"1") isEqual:@"1"] ? @"0" : @"1");
    [self render];
}
- (void)toggleTapAdvance {
    Set(@"tap_advance", [Get(@"tap_advance", @"1") isEqual:@"1"] ? @"0" : @"1");
    [self refresh];
}
- (void)cycleTouchColor {
    Set(@"touch_color", NextColor(Get(@"touch_color", @"#F5A9C1")));
    [self refresh];
}
- (void)cycleTouchOpacity {
    Set(@"touch_opacity", NextOpacity(Get(@"touch_opacity", @"0.7")));
    [self refresh];
}
- (void)cycleSubtitleOutline {
    Set(@"subtitle_outline", NextSubtitleWeight(Get(@"subtitle_outline", @"small")));
    [self refresh];
}
- (void)cycleSubtitleColor {
    Set(@"subtitle_color", NextSubtitleColor(Get(@"subtitle_color", @"FFFFFF")));
    [self refresh];
}
- (void)cycleSubtitleOutlineColor {
    Set(@"subtitle_outline_color", NextSubtitleOutlineColor(Get(@"subtitle_outline_color", @"000000")));
    [self refresh];
}
- (void)cycleDialogueStyle {
    Set(@"dialogue_style", NextDialogueStyle(Get(@"dialogue_style", @"original")));
    [self refresh];
}
- (void)cycleDialogueColor {
    Set(@"dialogue_color", NextDialogueColor(Get(@"dialogue_color", @"000000")));
    [self refresh];
}
- (void)cycleDialogueOutlineColor {
    Set(@"dialogue_outline_color", NextDialogueOutlineColor(Get(@"dialogue_outline_color", @"FFF4DC")));
    [self refresh];
}
- (void)cycleDialogueOutline {
    Set(@"dialogue_outline", NextDialogueWeight(Get(@"dialogue_outline", @"thin")));
    [self refresh];
}
- (void)toggleHaptics {
    Set(@"haptics", [Get(@"haptics", @"1") isEqual:@"1"] ? @"0" : @"1");
    [self refresh];
}
- (void)toggleStickHaptics {
    Set(@"stick_haptics", [Get(@"stick_haptics", @"1") isEqual:@"1"] ? @"0" : @"1");
    [self refresh];
}

- (void)alert:(NSString *)message {
    UIAlertController *a = [UIAlertController alertControllerWithTitle:@"Rebloom" message:message preferredStyle:UIAlertControllerStyleAlert];
    [a addAction:[UIAlertAction actionWithTitle:@"OK" style:UIAlertActionStyleDefault handler:nil]];
    [self presentViewController:a animated:YES completion:nil];
}

- (void)chooseDisc {
    UTType *type = [UTType typeWithFilenameExtension:@"iso"] ?: UTTypeData;
    UIDocumentPickerViewController *picker = [[UIDocumentPickerViewController alloc] initForOpeningContentTypes:@[type] asCopy:YES];
    picker.delegate = self;
    picker.allowsMultipleSelection = NO;
    [self presentViewController:picker animated:YES completion:nil];
}
- (void)choosePack {
    UTType *type = [UTType typeWithFilenameExtension:@"zip"] ?: UTTypeData;
    UIDocumentPickerViewController *picker = [[UIDocumentPickerViewController alloc] initForOpeningContentTypes:@[type] asCopy:YES];
    picker.delegate = self;
    picker.allowsMultipleSelection = NO;
    [self presentViewController:picker animated:YES completion:nil];
}
- (void)documentPicker:(UIDocumentPickerViewController *)controller didPickDocumentsAtURLs:(NSArray<NSURL *> *)urls {
    NSURL *url = urls.firstObject;
    if ([url.pathExtension.lowercaseString isEqual:@"zip"]) [self acceptPack:url];
    else [self acceptISO:url];
}
- (void)acceptPack:(NSURL *)url {
    if (!url || ![url.pathExtension.lowercaseString isEqual:@"zip"]) {
        [self alert:@"Choose a texture pack .zip."];
        return;
    }
    if (self.busy) return;
    self.busy = YES;
    self.status.text = [NSString stringWithFormat:@"Installing %@...", url.lastPathComponent];
    dispatch_async(dispatch_get_global_queue(QOS_CLASS_USER_INITIATED, 0), ^{
        @autoreleasepool {
            NSString *why = @"";
            NSString *installed = InstallPack(url, &why);
            dispatch_async(dispatch_get_main_queue(), ^{
                self.busy = NO;
                if (installed) {
                    Set(@"textures", installed.lastPathComponent);
                    self.status.text = [NSString stringWithFormat:@"Installed %@", installed.lastPathComponent];
                } else {
                    [self alert:why.length ? why : @"That pack could not be read."];
                }
                [self render];
            });
        }
    });
}
- (void)clearPack {
    Set(@"textures", @"");
    [self render];
}
- (void)removePack {
    NSString *active = ActivePack();
    if (!active) return;
    UIAlertController *a = [UIAlertController alertControllerWithTitle:@"Texture pack"
        message:[NSString stringWithFormat:@"Remove \"%@\"?\n\n%@", Get(@"textures", @""), active]
        preferredStyle:UIAlertControllerStyleAlert];
    [a addAction:[UIAlertAction actionWithTitle:@"Keep" style:UIAlertActionStyleCancel handler:nil]];
    [a addAction:[UIAlertAction actionWithTitle:@"Remove" style:UIAlertActionStyleDestructive handler:^(UIAlertAction *action) {
        Set(@"textures", @"");
        RemoveTree(active);
        [self render];
    }]];
    [self presentViewController:a animated:YES completion:nil];
}
- (void)acceptISO:(NSURL *)url {
    if (!url || ![url.pathExtension.lowercaseString isEqual:@"iso"]) {
        [self alert:@"Choose a plain .iso disc image."];
        return;
    }
    self.pendingISO = url;
    [self importDisc];
}
- (void)importDisc {
    if (self.busy || !self.pendingISO) return;
    NSURL *url = self.pendingISO;
    NSString *name = url.lastPathComponent;
    NSString *target = [DiscsDir() stringByAppendingPathComponent:name];
    BOOL scoped = [url startAccessingSecurityScopedResource];
    NSDictionary *attr = [NSFileManager.defaultManager attributesOfItemAtPath:url.path error:nil];
    unsigned long long total = [attr[NSFileSize] unsignedLongLongValue];
    if (total > 0 && FreeBytes(DiscsDir()) < total + (128ull << 20)) {
        if (scoped) [url stopAccessingSecurityScopedResource];
        [self alert:[NSString stringWithFormat:@"Not enough free space. Needed about %.1f GB.", (total + (128ull << 20)) / 1e9]];
        return;
    }
    self.busy = YES;
    self.progress.hidden = NO;
    self.progress.progress = 0;
    self.status.text = [NSString stringWithFormat:@"Importing %@...", name];
    dispatch_async(dispatch_get_global_queue(QOS_CLASS_USER_INITIATED, 0), ^{
        @autoreleasepool {
            NSFileManager *fm = NSFileManager.defaultManager;
            [fm createDirectoryAtPath:DiscsDir() withIntermediateDirectories:YES attributes:nil error:nil];
            NSString *part = [target stringByAppendingString:@".part"];
            [fm removeItemAtPath:part error:nil];
            [fm createFileAtPath:part contents:nil attributes:nil];
            NSFileHandle *in = [NSFileHandle fileHandleForReadingAtPath:url.path];
            NSFileHandle *out = [NSFileHandle fileHandleForWritingAtPath:part];
            unsigned long long done = 0;
            BOOL ok = in != nil && out != nil;
            while (ok) {
                @autoreleasepool {
                    NSData *chunk = [in readDataOfLength:1 << 20];
                    if (!chunk.length) break;
                    [out writeData:chunk];
                    done += chunk.length;
                    if (done / (16 << 20) != (done - chunk.length) / (16 << 20)) {
                        float p = total ? (float)((double)done / (double)total) : 0;
                        dispatch_async(dispatch_get_main_queue(), ^{ self.progress.progress = p; });
                    }
                }
            }
            [in closeFile];
            [out closeFile];
            ok = ok && done == total && total > 0;
            if (ok) {
                [fm removeItemAtPath:target error:nil];
                ok = [fm moveItemAtPath:part toPath:target error:nil];
            }
            if (!ok) [fm removeItemAtPath:part error:nil];
            if (scoped) [url stopAccessingSecurityScopedResource];
            NSString *lang = ok ? SerialLanguage(target) : @"";
            if (ok && !lang.length) lang = NameLanguage(name);
            if (ok && !lang.length) lang = Language();
            if (ok) {
                Set([lang isEqual:@"jp"] ? @"disc_jp" : @"disc_en", target);
                if (![lang isEqual:Language()]) Set(@"language", lang);
            }
            dispatch_async(dispatch_get_main_queue(), ^{
                self.busy = NO;
                self.progress.hidden = YES;
                self.pendingISO = nil;
                if (ok) {
                    self.status.text = [NSString stringWithFormat:@"Imported %@", name];
                } else {
                    [self alert:@"The disc image could not be copied. Check free space and try again."];
                }
                [self render];
            });
        }
    });
}

- (void)clearCache {
    NSFileManager *fm = NSFileManager.defaultManager;
    for (NSString *name in @[@"logs", @"states", @"vu1-live", @"ee-live", @"cache"]) {
        [fm removeItemAtPath:[GameData() stringByAppendingPathComponent:name] error:nil];
    }
    [self alert:@"Game cache cleared. Memory cards were kept."];
    [self render];
}

- (void)shareDiagnostics {
    NSString *disc = DiscFor(Language());
    NSString *text = [NSString stringWithFormat:@"Rebloom %s / iOS arm64\ndisc: %@\nlanguage: %@\ntouch: %@\nfolder: %@",
        REBLOOM_VERSION, disc ? disc : @"none", Language(), Get(@"touch", @"1"), GameData()];
    UIActivityViewController *share = [[UIActivityViewController alloc] initWithActivityItems:@[text] applicationActivities:nil];
    share.popoverPresentationController.sourceView = self.view;
    share.popoverPresentationController.sourceRect = CGRectMake(self.view.bounds.size.width / 2, self.view.bounds.size.height / 2, 1, 1);
    [self presentViewController:share animated:YES completion:nil];
}

- (void)playPressed {
    NSString *disc = DiscFor(Language());
    if (!disc) { [self chooseDisc]; return; }
    if (self.busy) return;
    NSString *data = GameData();
    [NSFileManager.defaultManager createDirectoryAtPath:data withIntermediateDirectories:YES attributes:nil error:nil];
    NSString *memcard = [data stringByAppendingPathComponent:([Language() isEqual:@"jp"] ? @"play-japanese.ps2" : @"play-english.ps2")];
    g_arguments = [NSMutableArray arrayWithObjects:
        @"SakuraWarsV", @"--disc", disc, @"--game-dir", data, @"--memcard", memcard, @"--window", nil];

    setenv("PS2_LOOK", Get(@"look", @"1").UTF8String, 1);
    setenv("PS2_ASPECT", Get(@"aspect", @"16:9").UTF8String, 1);
    setenv("PS2_PRESENT_MODE", "fifo", 1);
    setenv("PS2_WINDOW_TITLE", "Sakura Wars V: So Long, My Love - Rebloom", 1);
    setenv("REBLOOM_TOUCH", [Get(@"touch", @"1") isEqual:@"1"] ? "1" : "0", 1);
    setenv("REBLOOM_TAP", [Get(@"tap_advance", @"1") isEqual:@"1"] ? "1" : "0", 1);
    setenv("REBLOOM_TOUCH_HAPTICS", [Get(@"haptics", @"1") isEqual:@"1"] ? "1" : "0", 1);
    setenv("REBLOOM_TOUCH_STICK_HAPTICS", [Get(@"stick_haptics", @"1") isEqual:@"1"] ? "1" : "0", 1);
    setenv("REBLOOM_TOUCH_COLOR", Get(@"touch_color", @"#F5A9C1").UTF8String, 1);
    setenv("REBLOOM_TOUCH_OPACITY", Get(@"touch_opacity", @"0.7").UTF8String, 1);
    NSString *db = [NSBundle.mainBundle pathForResource:@"gamecontrollerdb" ofType:@"txt"];
    if (db.length) setenv("SDL_GAMECONTROLLERCONFIG_FILE", db.fileSystemRepresentation, 1);
    if ([Get(@"deinterlace", @"off") isEqual:@"off"]) setenv("PS2_NO_DEINTERLACE", "1", 1);
    NSString *scale = Get(@"scale", @"1");
    if (scale.length) setenv("PS2_SCALE", scale.UTF8String, 1);
    // Presentation shader: de-dither on uses the temporal shader, off (the default) uses the
    // gentle subtitle shader -- the same choice the desktop launcher makes.
    if ([Get(@"dedither", @"0") isEqual:@"1"] && Exists(ShaderPath())) {
        setenv("PS2_BLIT_SHADER", ShaderPath().fileSystemRepresentation, 1);
    } else if (Exists(GentleShaderPath())) {
        setenv("PS2_BLIT_SHADER", GentleShaderPath().fileSystemRepresentation, 1);
    } else {
        unsetenv("PS2_BLIT_SHADER");
    }
    // Clean subtitles and optional dialogue styling, identical to the desktop launcher.
    if (Exists(SubtitleFontDir())) setenv("PS2_SUBTITLE_PACK", SubtitleFontDir().fileSystemRepresentation, 1);
    NSString *subWeight = Get(@"subtitle_outline", @"small");
    setenv("PS2_SUBTITLE_OUTLINE",
           ([subWeight isEqual:@"thin"] || [subWeight isEqual:@"strong"]) ? subWeight.UTF8String : "small", 1);
    setenv("PS2_SUBTITLE_COLOR", Get(@"subtitle_color", @"FFFFFF").UTF8String, 1);
    setenv("PS2_SUBTITLE_OUTLINE_COLOR", Get(@"subtitle_outline_color", @"000000").UTF8String, 1);
    setenv("PS2_DIALOGUE_STYLE", [Get(@"dialogue_style", @"original") isEqual:@"custom"] ? "custom" : "original", 1);
    setenv("PS2_DIALOGUE_COLOR", Get(@"dialogue_color", @"000000").UTF8String, 1);
    setenv("PS2_DIALOGUE_OUTLINE_COLOR", Get(@"dialogue_outline_color", @"FFF4DC").UTF8String, 1);
    NSString *dialogueWeight = Get(@"dialogue_outline", @"thin");
    setenv("PS2_DIALOGUE_OUTLINE",
           ([dialogueWeight isEqual:@"strong"] || [dialogueWeight isEqual:@"small"]) ? dialogueWeight.UTF8String : "thin", 1);
    NSString *pack = ActivePack();
    if (pack.length) {
        setenv("PS2_TEX_OVERRIDE_DIR", pack.fileSystemRepresentation, 1);
        // Installed by the launcher, so every manifest entry applies even when the zip kept the
        // author's file timestamps.
        setenv("PS2_TEX_OVERRIDE_ALL", "1", 1);
    } else {
        // A PCSX2 .dds pack. Without this the game runs with no pack at all, which looked like
        // "the pack loaded but nothing changed".
        NSString *dds = ActiveDdsPack();
        if (dds.length) setenv("PS2_TEX_PACK", dds.fileSystemRepresentation, 1);
    }
    [UIApplication sharedApplication].idleTimerDisabled = YES;
    self.started = YES;
    self.done = YES;
}
@end

int ios_launcher_run(void) {
    @autoreleasepool {
        UIWindowScene *scene = nil;
        for (UIScene *candidate in UIApplication.sharedApplication.connectedScenes) {
            if (![candidate isKindOfClass:UIWindowScene.class]) continue;
            scene = (UIWindowScene *)candidate;
            if (candidate.activationState == UISceneActivationStateForegroundActive) break;
        }
        if (!scene) {
            fprintf(stderr, "[ios] no connected UIWindowScene for the launcher\n");
            return 0;
        }
        fprintf(stderr, "[ios] presenting Rebloom launcher\n");
        UIWindow *previous = scene.keyWindow;
        UIWindow *window = [[UIWindow alloc] initWithWindowScene:scene];
        window.windowLevel = UIWindowLevelNormal + 1;
        RebloomLauncher *vc = [RebloomLauncher new];
        window.rootViewController = vc;
        [window makeKeyAndVisible];
        while (!vc.done) {
            @autoreleasepool { [NSRunLoop.currentRunLoop runUntilDate:[NSDate dateWithTimeIntervalSinceNow:0.01]]; }
        }
        window.hidden = YES;
        window.rootViewController = nil;
        previous.hidden = YES;
        g_active = nil;
        if (!vc.started) return 0;

        if (g_argv) {
            for (int i = 0; i < g_argc; ++i) free(g_argv[i]);
            free(g_argv);
            g_argv = NULL;
            g_argc = 0;
        }
        g_argc = (int)g_arguments.count;
        g_argv = calloc((size_t)g_argc + 1, sizeof(char *));
        for (int i = 0; i < g_argc; ++i) g_argv[i] = strdup(g_arguments[i].UTF8String);
        fprintf(stderr, "[ios] launcher finished; starting the runner\n");
        return 1;
    }
}
int ios_launcher_argc(void) { return g_argc; }
char **ios_launcher_argv(void) { return g_argv; }
