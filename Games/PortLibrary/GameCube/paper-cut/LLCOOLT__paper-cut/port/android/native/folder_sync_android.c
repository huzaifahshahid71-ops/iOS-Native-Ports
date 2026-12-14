/* Save sync through a folder on Android (port/include/port/cloud.h; Windows and Linux: port/src/aurora/
 * folder_sync_aurora.c, Apple: iCloud Drive). Experimental.
 *
 * The player picks a folder with Android's own folder picker (one a sync app keeps the same across devices: Google
 * Drive, Dropbox, OneDrive, a Syncthing folder), its read and write access kept across restarts
 * (TtydActivity.pickSyncTree). The memory card's files are kept the same as in it, laid out as on a computer
 * (<folder>/<region>/Card A/<name>.gci), so a PC syncing the same folder plays the same saves.
 *
 * Android's folders are documents, not files: a copy can't keep its source's modification time, so which copy is
 * newer is told from what each was when the two last matched, kept in <user>/sync_folder_state.txt (a file's name,
 * the folder copy's modified time then, and both copies' contents' hash then). And no save is ever written over
 * without the player saying so:
 *  - at the start (before the card is mounted): a save only the folder has comes in; one that changed only in the
 *    folder since they matched, or changed on both sides (two devices played), or never matched, is asked about
 *    in Android's own dialog (SDL_ShowMessageBox: the controller, the keys, touch and the mouse all answer it):
 *    the folder's copy, or this device's. The copy not chosen is kept in <user>/Backups/<region> first (where the
 *    Saves tab restores from), the folder's too;
 *  - after each save: this device's copy goes to the folder only when the folder's hasn't changed since they last
 *    matched. When another device saved there meanwhile, nothing is written: the status line says so, and the next
 *    start asks which to keep.
 * The folder's address is kept in <user>/sync_folder.txt. */
#ifdef __ANDROID__
#include <SDL3/SDL.h>
#include <jni.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include "port/cloud.h"
#include "port/file_write.h"
#include "port/settings.h"
#include "port/tr.h"

#define STATE_MAX 16
#define LIST_MAX 32

static char sTree[1024]; /* the tree URI, "" none */
static char sName[256];  /* its name as shown */
static int sRead;
static char sStatus[1024];

typedef struct Entry {
    char key[160];         /* "<region>/<name>" */
    long long remoteMs;    /* the folder copy's modified time when they last matched (0: its provider has none) */
    unsigned long long hash; /* both copies' contents then */
} Entry;
static Entry sState[STATE_MAX];
static int sStateCount, sStateRead;

typedef struct Remote {
    char name[128];
    char uri[1024];
    long long ms;
} Remote;

/* --- TtydActivity's static methods --- */

static JNIEnv* env(jclass* cls) {
    JNIEnv* e = (JNIEnv*)SDL_GetAndroidJNIEnv();
    jobject activity = (jobject)SDL_GetAndroidActivity();
    if (e == NULL || activity == NULL) {
        return NULL;
    }
    *cls = (*e)->GetObjectClass(e, activity);
    (*e)->DeleteLocalRef(e, activity);
    return e;
}

/* a String result as a malloc'd copy (NULL none) */
static char* takeString(JNIEnv* e, jstring s) {
    char* copy = NULL;
    if (s != NULL) {
        const char* utf = (*e)->GetStringUTFChars(e, s, NULL);
        if (utf != NULL) {
            copy = strdup(utf);
            (*e)->ReleaseStringUTFChars(e, s, utf);
        }
        (*e)->DeleteLocalRef(e, s);
    }
    return copy;
}

/* method(a, b, c, d) with up to four String arguments (NULL: fewer); kind 'S' a String back, 'I' an int, 'J' a long */
static long long call(const char* name, const char* sig, char kind, const char* const* args, int n, char** text) {
    jclass cls = NULL;
    JNIEnv* e = env(&cls);
    jmethodID m;
    jstring a[4] = {NULL, NULL, NULL, NULL};
    long long r = -1;
    int i;
    if (text != NULL) {
        *text = NULL;
    }
    if (e == NULL) {
        return -1;
    }
    m = (*e)->GetStaticMethodID(e, cls, name, sig);
    if (m != NULL && !(*e)->ExceptionCheck(e)) {
        int ok = 1;
        for (i = 0; i < n; i++) {
            a[i] = (*e)->NewStringUTF(e, args[i]);
            if (a[i] == NULL || (*e)->ExceptionCheck(e)) {
                ok = 0;
                break;
            }
        }
        if (ok) {
            if (kind == 'S') {
                jstring s = (jstring)(n == 0 ? (*e)->CallStaticObjectMethod(e, cls, m)
                                      : n == 1 ? (*e)->CallStaticObjectMethod(e, cls, m, a[0])
                                               : (*e)->CallStaticObjectMethod(e, cls, m, a[0], a[1]));
                if (!(*e)->ExceptionCheck(e) && text != NULL) {
                    *text = takeString(e, s);
                    r = *text != NULL ? 0 : -1;
                }
            } else if (kind == 'I') {
                r = n == 0 ? (*e)->CallStaticIntMethod(e, cls, m) : (*e)->CallStaticIntMethod(e, cls, m, a[0], a[1]);
            } else {
                r = (*e)->CallStaticLongMethod(e, cls, m, a[0], a[1], a[2], a[3]);
            }
        }
        for (i = 0; i < n; i++) {
            if (a[i] != NULL) {
                (*e)->DeleteLocalRef(e, a[i]);
            }
        }
    }
    if ((*e)->ExceptionCheck(e)) {
        (*e)->ExceptionClear(e);
        r = -1;
    }
    (*e)->DeleteLocalRef(e, cls);
    return r;
}

/* --- the folder --- */

static void path(char* out, size_t size, const char* a, const char* b) {
    snprintf(out, size, "%s/%s", a, b);
}

/* the folder's name as the picker showed it: the tree URI's last part, decoded ("primary:Sync/TTYD") */
static void nameOf(const char* tree) {
    const char* at = strstr(tree, "/tree/");
    size_t n = 0;
    at = at != NULL ? at + 6 : tree;
    while (*at != '\0' && *at != '/' && n + 1 < sizeof(sName)) {
        if (at[0] == '%' && at[1] != '\0' && at[2] != '\0') {
            char hex[3] = {at[1], at[2], 0};
            sName[n++] = (char)strtol(hex, NULL, 16);
            at += 3;
        } else {
            sName[n++] = *at++;
        }
    }
    sName[n] = '\0';
}

static void saveFolder(void) {
    const char* user = portSettingsUserPath();
    char file[1200];
    if (user == NULL || user[0] == '\0') {
        return;
    }
    path(file, sizeof(file), user, "sync_folder.txt");
    portFileWriteAllSdl(file, sTree, strlen(sTree));
}

static void readFolder(void) {
    const char* user = portSettingsUserPath();
    char file[1200];
    char* picked = NULL;
    size_t size = 0;
    char* text;
    if (sRead) {
        /* a pick answered since: taken (once) */
        call("pickedSyncTree", "()Ljava/lang/String;", 'S', NULL, 0, &picked);
        if (picked != NULL) {
            if (picked[0] != '\0') {
                snprintf(sTree, sizeof(sTree), "%s", picked);
                nameOf(sTree);
                saveFolder();
                snprintf(sStatus, sizeof(sStatus), "%s", portTr("The sync folder is set: saves go there as you play."));
                free(picked);
                portSettingsCloudPush(0); /* what only this device has, there now */
                return;
            }
            free(picked);
        }
        return;
    }
    if (user == NULL || user[0] == '\0') {
        return;
    }
    sRead = 1;
    path(file, sizeof(file), user, "sync_folder.txt");
    text = SDL_LoadFile(file, &size);
    if (text != NULL) {
        const size_t n = strcspn(text, "\r\n");
        snprintf(sTree, sizeof(sTree), "%.*s", (int)(n < sizeof(sTree) ? n : sizeof(sTree) - 1), text);
        SDL_free(text);
        nameOf(sTree);
    }
}

int portCloudAvailable(void) {
    readFolder();
    return strncmp(sTree, "content://", 10) == 0;
}

const char* portCloudFolderName(void) {
    readFolder();
    return sTree[0] != '\0' ? sName : "";
}

const char* portCloudStatus(void) {
    readFolder();
    return sStatus;
}

int portCloudPickFolder(void) {
    readFolder();
    return call("pickSyncTree", "()I", 'I', NULL, 0, NULL) == 1;
}

void portCloudForget(void) {
    sTree[0] = '\0';
    sName[0] = '\0';
    saveFolder();
    sStatus[0] = '\0';
}

void portCloudFlush(void) {
    /* (each copy is made at once) */
}

/* --- what the copies were when they last matched --- */

static void statePath(char* out, size_t size) {
    path(out, size, portSettingsUserPath(), "sync_folder_state.txt");
}

static void stateRead(void) {
    char file[1200], *text, *line;
    size_t size = 0;
    if (sStateRead) {
        return;
    }
    sStateRead = 1;
    statePath(file, sizeof(file));
    text = SDL_LoadFile(file, &size);
    for (line = text; line != NULL && *line != '\0' && sStateCount < STATE_MAX;) {
        char* end = strchr(line, '\n');
        Entry* s = &sState[sStateCount];
        if (end != NULL) {
            *end = '\0';
        }
        if (sscanf(line, "%159[^\t]\t%lld\t%llx", s->key, &s->remoteMs, &s->hash) == 3) {
            sStateCount++;
        }
        line = end != NULL ? end + 1 : NULL;
    }
    SDL_free(text);
}

static void stateWrite(void) {
    char file[1200], text[STATE_MAX * 200];
    size_t n = 0;
    int i;
    statePath(file, sizeof(file));
    text[0] = '\0';
    for (i = 0; i < sStateCount && n < sizeof(text); i++) {
        n += (size_t)snprintf(text + n, sizeof(text) - n, "%s\t%lld\t%llx\n", sState[i].key, sState[i].remoteMs,
                              sState[i].hash);
    }
    portFileWriteAllSdl(file, text, n < sizeof(text) ? n : sizeof(text) - 1);
}

static Entry* stateOf(const char* key, int make) {
    int i;
    for (i = 0; i < sStateCount; i++) {
        if (strcmp(sState[i].key, key) == 0) {
            return &sState[i];
        }
    }
    if (!make || sStateCount == STATE_MAX) {
        return NULL;
    }
    memset(&sState[sStateCount], 0, sizeof(Entry));
    snprintf(sState[sStateCount].key, sizeof(sState[sStateCount].key), "%s", key);
    return &sState[sStateCount++];
}

/* a file's contents' hash (FNV-1a), 0 when it can't be read */
static unsigned long long hashOf(const char* file) {
    size_t size = 0, i;
    unsigned char* data = SDL_LoadFile(file, &size);
    unsigned long long h = 0xcbf29ce484222325ull;
    if (data == NULL) {
        return 0;
    }
    for (i = 0; i < size; i++) {
        h = (h ^ data[i]) * 0x100000001b3ull;
    }
    SDL_free(data);
    return h != 0 ? h : 1;
}

static int exists(const char* file) {
    SDL_PathInfo info;
    return SDL_GetPathInfo(file, &info) && info.type == SDL_PATHTYPE_FILE;
}

/* --- copies --- */

static int listFolder(const char* region, Remote* out, int max) {
    char dir[64], *text = NULL, *line;
    const char* args[2];
    int n = 0;
    snprintf(dir, sizeof(dir), "%s/Card A", region);
    args[0] = sTree;
    args[1] = dir;
    if (call("syncList", "(Ljava/lang/String;Ljava/lang/String;)Ljava/lang/String;", 'S', args, 2, &text) != 0 ||
        text == NULL) {
        return -1;
    }
    for (line = text; *line != '\0' && n < max;) {
        char* end = strchr(line, '\n');
        long long size = 0;
        if (end != NULL) {
            *end = '\0';
        }
        if (sscanf(line, "%127[^\t]\t%1023[^\t]\t%lld\t%lld", out[n].name, out[n].uri, &out[n].ms, &size) == 4) {
            const size_t len = strlen(out[n].name);
            if (len > 4 && SDL_strcasecmp(out[n].name + len - 4, ".gci") == 0) {
                n++;
            }
        }
        if (end == NULL) {
            break;
        }
        line = end + 1;
    }
    free(text);
    return n;
}

static int readRemote(const Remote* r, const char* to) {
    const char* args[2] = {r->uri, to};
    return call("syncRead", "(Ljava/lang/String;Ljava/lang/String;)I", 'I', args, 2, NULL) == 1;
}

/* the local file written to the folder: its new modified time (0 unknown), -1 failed */
static long long writeRemote(const char* region, const char* name, const char* from) {
    char dir[64];
    const char* args[4];
    snprintf(dir, sizeof(dir), "%s/Card A", region);
    args[0] = sTree;
    args[1] = dir;
    args[2] = name;
    args[3] = from;
    return call("syncWrite", "(Ljava/lang/String;Ljava/lang/String;Ljava/lang/String;Ljava/lang/String;)J", 'J', args,
                4, NULL);
}

/* a copy about to be replaced, kept as <user>/Backups/<region>/<name minus .gci> <what> <date>.gci */
static void backupPath(char* out, size_t size, const char* userPath, const char* region, const char* name,
                       const char* what) {
    char dir[1200], stem[256], date[32];
    const time_t now = time(NULL);
    const size_t n = strlen(name);
    snprintf(stem, sizeof(stem), "%.*s", (int)(n > 4 ? n - 4 : n), name);
    strftime(date, sizeof(date), "%Y-%m-%d %H.%M.%S", localtime(&now));
    snprintf(dir, sizeof(dir), "%s/Backups/%s", userPath, region);
    SDL_CreateDirectory(dir);
    snprintf(out, size, "%s/%s%s %s.gci", dir, stem, what, date);
}

/* the player's choice for a file both sides have, differing: 1 the folder's, 0 this device's */
static int ask(const char* region, int both) {
    char text[700];
    int button = 1;
    const SDL_MessageBoxButtonData buttons[2] = {
        {SDL_MESSAGEBOX_BUTTON_RETURNKEY_DEFAULT, 1, portTr("Use the folder's")},
        {SDL_MESSAGEBOX_BUTTON_ESCAPEKEY_DEFAULT, 0, portTr("Keep this device's")},
    };
    SDL_MessageBoxData box;
    snprintf(text, sizeof(text),
             both ? portTr("Both this device and the sync folder changed your saves (%s) since they last matched. "
                           "Which copy should both keep? The other is kept in Backups first.")
                  : portTr("The sync folder has a newer copy of your saves (%s), from another device. Use it here? "
                           "This device's copy is kept in Backups first."),
             region);
    memset(&box, 0, sizeof(box));
    box.flags = SDL_MESSAGEBOX_INFORMATION;
    box.title = portTr("Sync folder");
    box.message = text;
    box.numbuttons = 2;
    box.buttons = buttons;
    if (!SDL_ShowMessageBox(&box, &button)) {
        printf("[sync] the question couldn't show (%s): nothing changed\n", SDL_GetError());
        return -1;
    }
    printf("[sync] %s: %s\n", region, button == 1 ? "the folder's copy chosen" : "this device's copy chosen");
    return button;
}

int portCloudSync(const char* userPath, const char* region, int pull) {
    char local[1200];
    Remote remote[LIST_MAX];
    int count, copied = 0, waiting = 0, i;
    if (!portCloudAvailable()) {
        return 0;
    }
    stateRead();
    snprintf(local, sizeof(local), "%s/%s/Card A", userPath, region);
    SDL_CreateDirectory(local);
    count = listFolder(region, remote, LIST_MAX);
    if (count < 0) {
        snprintf(sStatus, sizeof(sStatus), "%s",
                 portTr("The sync folder can't be reached: choose it again (Settings, Saves)."));
        return 0;
    }
    if (pull) {
        for (i = 0; i < count; i++) {
            const Remote* r = &remote[i];
            char mine[1500], temp[1500], key[160];
            unsigned long long mineHash, theirs;
            Entry* s;
            int choice;
            path(mine, sizeof(mine), local, r->name);
            snprintf(temp, sizeof(temp), "%s.from_folder", mine);
            snprintf(key, sizeof(key), "%s/%s", region, r->name);
            s = stateOf(key, 0);
            if (s != NULL && r->ms != 0 && s->remoteMs != 0 && r->ms == s->remoteMs && exists(mine)) {
                continue; /* (the folder's is as it was: anything new here goes there after the next save) */
            }
            if (!readRemote(r, temp)) {
                continue;
            }
            theirs = hashOf(temp);
            mineHash = exists(mine) ? hashOf(mine) : 0;
            if (mineHash == theirs || (s != NULL && theirs == s->hash)) {
                SDL_RemovePath(temp); /* (the same, or the folder's unchanged since: nothing to bring) */
                if ((s = stateOf(key, 1)) != NULL && mineHash == theirs) {
                    s->remoteMs = r->ms;
                    s->hash = theirs;
                }
                continue;
            }
            if (mineHash == 0) {
                choice = 1; /* (only the folder has it: nothing here is replaced) */
            } else {
                choice = ask(region, s == NULL || mineHash != s->hash);
            }
            if (choice < 0) {
                SDL_RemovePath(temp);
                continue;
            }
            if (choice == 1) {
                char keep[1500];
                if (mineHash != 0) {
                    backupPath(keep, sizeof(keep), userPath, region, r->name, "");
                    /* (whole or not at all, and the same bytes as the save: without that backup the save here is
                       never replaced) */
                    if (!portFileCopyWholeSdl(mine, keep) || hashOf(keep) != mineHash) {
                        SDL_RemovePath(keep);
                        SDL_RemovePath(temp);
                        continue;
                    }
                }
                if (SDL_RenamePath(temp, mine)) {
                    copied++;
                }
                if ((s = stateOf(key, 1)) != NULL) {
                    s->remoteMs = r->ms;
                    s->hash = theirs;
                }
            } else {
                /* this device's copy for both: the folder's kept here first, then written over */
                char keep[1500];
                long long ms;
                backupPath(keep, sizeof(keep), userPath, region, r->name, " (sync folder)");
                if (!SDL_RenamePath(temp, keep)) {
                    SDL_RemovePath(temp); /* (the folder's copy not kept here: it isn't written over) */
                    continue;
                }
                ms = writeRemote(region, r->name, mine);
                if (ms >= 0 && (s = stateOf(key, 1)) != NULL) {
                    s->remoteMs = ms;
                    s->hash = mineHash;
                }
            }
        }
        if (copied) {
            snprintf(sStatus, sizeof(sStatus), portTr("%d save file(s) brought from the sync folder"), copied);
        } else {
            snprintf(sStatus, sizeof(sStatus), "%s", portTr("Saves are the same as in the sync folder"));
        }
    } else {
        char** names;
        int n = 0, k;
        names = SDL_GlobDirectory(local, "*.gci", 0, &n);
        for (k = 0; names != NULL && k < n; k++) {
            char mine[1500], key[160];
            const Remote* r = NULL;
            unsigned long long mineHash;
            Entry* s;
            long long ms;
            path(mine, sizeof(mine), local, names[k]);
            snprintf(key, sizeof(key), "%s/%s", region, names[k]);
            for (i = 0; i < count; i++) {
                if (strcmp(remote[i].name, names[k]) == 0) {
                    r = &remote[i];
                }
            }
            mineHash = hashOf(mine);
            s = stateOf(key, 0);
            if (s != NULL && s->hash == mineHash && r != NULL) {
                continue; /* (nothing new here) */
            }
            if (r != NULL) {
                /* the folder's changed since they matched (another device saved there): never written over */
                int changed;
                if (s == NULL) {
                    changed = 1; /* (never matched: the next start asks) */
                } else if (r->ms != 0 && s->remoteMs != 0) {
                    changed = r->ms != s->remoteMs;
                } else {
                    char temp[1500];
                    snprintf(temp, sizeof(temp), "%s.from_folder", mine);
                    changed = !readRemote(r, temp) || hashOf(temp) != s->hash;
                    SDL_RemovePath(temp);
                }
                if (changed) {
                    waiting++;
                    continue;
                }
            }
            ms = writeRemote(region, names[k], mine);
            if (ms >= 0 && (s = stateOf(key, 1)) != NULL) {
                s->remoteMs = ms;
                s->hash = mineHash;
                copied++;
            }
        }
        SDL_free(names);
        if (waiting) {
            snprintf(sStatus, sizeof(sStatus), "%s",
                     portTr("The sync folder has a newer save from another device: this one waits. Start the game "
                            "again to choose which to keep."));
        } else if (copied) {
            snprintf(sStatus, sizeof(sStatus), portTr("%d save file(s) copied to the sync folder"), copied);
        }
    }
    stateWrite();
    printf("[sync] %s %s: %d copied, %d waiting\n", region, pull ? "from the folder" : "to the folder", copied, waiting);
    fflush(stdout);
    return copied;
}
#endif
