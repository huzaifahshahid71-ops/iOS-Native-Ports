#import "mobile/filepicker.h"
#import <UIKit/UIKit.h>
#import <UniformTypeIdentifiers/UniformTypeIdentifiers.h>

@interface OBGameFilePicker : NSObject <UIDocumentPickerDelegate>
@property(nonatomic, assign) SDL_DialogFileCallback callback;
@property(nonatomic, assign) BOOL folder;
@end

static OBGameFilePicker *s_picker;

@implementation OBGameFilePicker

- (void)documentPicker:(UIDocumentPickerViewController *)controller didPickDocumentsAtURLs:(NSArray<NSURL *> *)urls
{
    NSURL *file = urls.firstObject;
    if (!file) {
        self.callback(NULL, NULL, -1);
        s_picker = nil;
        return;
    }
    if (self.folder) {
        BOOL access = [file startAccessingSecurityScopedResource];
        NSError *error = nil;
        NSData *bookmark = access ? [file bookmarkDataWithOptions:NSURLBookmarkCreationMinimalBookmark includingResourceValuesForKeys:@[NSURLNameKey] relativeToURL:nil error:&error] : nil;
        if (access) [file stopAccessingSecurityScopedResource];
        if (bookmark) {
            NSString *token = [@IOS_SHARED_FOLDER_PREFIX stringByAppendingString:NSUUID.UUID.UUIDString];
            [NSUserDefaults.standardUserDefaults setObject:bookmark forKey:token];
            const char *paths[] = {token.UTF8String, NULL};
            self.callback(NULL, paths, 0);
        } else {
            SDL_ShowSimpleMessageBox(SDL_MESSAGEBOX_ERROR, "Shared save folder",
                error.localizedDescription.UTF8String ?: "Files did not grant access to this folder.", NULL);
            self.callback(NULL, NULL, -1);
        }
        s_picker = nil;
        return;
    }
    NSFileManager *files = NSFileManager.defaultManager;
    NSURL *documents = [files URLsForDirectory:NSDocumentDirectory inDomains:NSUserDomainMask].firstObject;
    NSString *uuid = NSUUID.UUID.UUIDString;
    NSString *name = file.lastPathComponent;
    NSURL *imports = [documents URLByAppendingPathComponent:@"Imports" isDirectory:YES];
    NSURL *directory = [imports URLByAppendingPathComponent:uuid isDirectory:YES];
    NSURL *destination = [directory URLByAppendingPathComponent:name isDirectory:NO];
    NSError *error = nil;
    if ([files createDirectoryAtURL:directory withIntermediateDirectories:YES attributes:nil error:&error] &&
        [files moveItemAtURL:file
                       toURL:destination
                       error:&error]) {
        NSString *relative = [NSString stringWithFormat:@"Imports/%@/%@", uuid, name];
        const char *paths[] = { relative.fileSystemRepresentation, NULL };
        self.callback(NULL, paths, 0);
    } else {
        [files removeItemAtURL:directory error:nil];
        SDL_Log("file import: %s", error.localizedDescription.UTF8String ?: "unknown error");
        self.callback(NULL, NULL, -1);
    }
    s_picker = nil;
}

- (void)documentPickerWasCancelled:(UIDocumentPickerViewController *)controller
{
    const char *paths[] = { NULL };
    self.callback(NULL, paths, -1);
    s_picker = nil;
}

@end

static void ShowPicker(SDL_Window *pWindow, SDL_DialogFileCallback pCallback, BOOL folder)
{
    UIWindow *window = (__bridge UIWindow *)SDL_GetPointerProperty(SDL_GetWindowProperties(pWindow), SDL_PROP_WINDOW_UIKIT_WINDOW_POINTER, NULL);
    UIViewController *presenter = window.rootViewController;
    if (!presenter) {
        pCallback(NULL, NULL, -1);
        return;
    }
    UIDocumentPickerViewController *dialog = [[UIDocumentPickerViewController alloc] initForOpeningContentTypes:@[ folder ? UTTypeFolder : UTTypeZIP ] asCopy:!folder];
    s_picker = [[OBGameFilePicker alloc] init];
    s_picker.folder = folder;
    s_picker.callback = pCallback;
    dialog.delegate = s_picker;
    [presenter presentViewController:dialog animated:YES completion:nil];
}

void ShowIosGameFile(SDL_Window *window, SDL_DialogFileCallback callback)
{
    ShowPicker(window, callback, NO);
}

void ShowIosSaveFolder(SDL_Window *window, SDL_DialogFileCallback callback)
{
    ShowPicker(window, callback, YES);
}
