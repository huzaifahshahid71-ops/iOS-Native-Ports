/* A save file's own record, never lost (port/include/port/record_file.h). */
#include "port/record_file.h"
#include "port/file_pc.h"
#include "port/file_write.h"
#include <stdlib.h>
#include <string.h>

#define RECORD_CAP (1L << 20) /* (the records are a few KB) */

enum { R_NONE, R_WHOLE, R_DAMAGED };

static long fileSize(const char* path) {
    FILE* f = portFopen(path, "rb");
    long n;
    if (f == NULL) {
        return -1;
    }
    fseek(f, 0, SEEK_END);
    n = ftell(f);
    fclose(f);
    return n;
}

/* the record at path: none, whole (its name into name), or damaged (empty, cut short, no name line) */
static int check(const char* path, char* name, size_t cap) {
    FILE* f = portFopen(path, "rb");
    char* data;
    long n;
    int named = 0, state;
    if (name != NULL && cap > 0) {
        name[0] = '\0';
    }
    if (f == NULL) {
        return R_NONE;
    }
    fseek(f, 0, SEEK_END);
    n = ftell(f);
    fseek(f, 0, SEEK_SET);
    if (n <= 0 || n > RECORD_CAP || (data = malloc((size_t)n + 1)) == NULL) {
        fclose(f);
        return R_DAMAGED;
    }
    if (fread(data, 1, (size_t)n, f) != (size_t)n) {
        fclose(f);
        free(data);
        return R_DAMAGED;
    }
    fclose(f);
    data[n] = '\0';
    {
        const char* line = data;
        while (line != NULL && *line != '\0') {
            const char* end = strchr(line, '\n');
            if (strncmp(line, "name=", 5) == 0) {
                size_t len = end != NULL ? (size_t)(end - line - 5) : strlen(line + 5);
                if (len > 0 && line[5 + len - 1] == '\r') {
                    len--;
                }
                named = 1;
                if (name != NULL && cap > 0) {
                    if (len >= cap) {
                        len = cap - 1;
                    }
                    memcpy(name, line + 5, len);
                    name[len] = '\0';
                }
                break;
            }
            line = end != NULL ? end + 1 : NULL;
        }
    }
    state = named && data[n - 1] == '\n' ? R_WHOLE : R_DAMAGED; /* (every line is written with its end) */
    free(data);
    return state;
}

void portRecordBackupPath(const char* path, char* out, size_t cap) {
    snprintf(out, cap, "%s.prev", path);
}

FILE* portRecordOpen(const char* path, const char* name, const char* what, char* otherName, size_t otherCap) {
    char found[64], prev[1100];
    const char* use = path;
    int state;
    if (otherName != NULL && otherCap > 0) {
        otherName[0] = '\0';
    }
    if (path == NULL || path[0] == '\0') {
        return NULL;
    }
    state = check(path, found, sizeof(found));
    if (state != R_WHOLE) {
        portRecordBackupPath(path, prev, sizeof(prev));
        if (state == R_DAMAGED) {
            char aside[1100];
            snprintf(aside, sizeof(aside), "%s.damaged", path);
            portRename(path, aside);
            printf("[record] %s %s was damaged (empty, cut short or unnamed): kept as %s\n", what, path, aside);
        }
        if (check(prev, found, sizeof(found)) != R_WHOLE) {
            fflush(stdout);
            return NULL;
        }
        printf("[record] %s %s recovered from its backup\n", what, path);
        fflush(stdout);
        use = prev;
    }
    if (name != NULL && strcmp(found, name) != 0 && strcmp(found, "*") != 0) {
        /* (a new game begun in the slot sets the old record aside first: this is the file's, under another name
           (a save put in the slot, a renamed file): kept, never started over) */
        printf("[record] %s %s was \"%s\"'s: kept, now \"%s\"'s\n", what, path, found, name);
        fflush(stdout);
        if (otherName != NULL && otherCap > 0) {
            snprintf(otherName, otherCap, "%s", found);
        }
    }
    return portFopen(use, "r");
}

int portRecordWriteClose(FILE* f, const char* path, int quick) {
    char prev[1100];
    FILE *in, *out;
    char buf[4096];
    size_t n;
    int ok;
    if (!(quick ? portFileWriteCloseQuick(f, path) : portFileWriteClose(f, path))) {
        return 0; /* (the backup left as it was: the last whole record) */
    }
    portRecordBackupPath(path, prev, sizeof(prev));
    if ((in = portFopen(path, "rb")) == NULL) {
        return 1;
    }
    if ((out = portFileWriteOpen(prev, "wb")) != NULL) {
        ok = 1;
        while ((n = fread(buf, 1, sizeof(buf), in)) > 0) {
            ok &= fwrite(buf, 1, n, out) == n;
        }
        if (ok) {
            if (quick) {
                portFileWriteCloseQuick(out, prev);
            } else {
                portFileWriteClose(out, prev);
            }
        } else {
            fclose(out);
        }
    }
    fclose(in);
    return 1;
}

void portRecordSetAside(const char* path, const char* what) {
    char old[1100], prev[1100];
    long size, oldSize;
    if (path == NULL || path[0] == '\0') {
        return;
    }
    portRecordBackupPath(path, prev, sizeof(prev));
    size = fileSize(path);
    if (size < 0) {
        size = fileSize(prev); /* (the record gone: its backup is the one set aside) */
        if (size < 0) {
            return;
        }
        portRename(prev, path);
    }
    snprintf(old, sizeof(old), "%s.old", path);
    oldSize = fileSize(old);
    if (oldSize > size) {
        portRemove(path); /* (a bigger one set aside already: the old game's, kept over a new game's start) */
        printf("[record] %s %s: a new game; the one set aside before kept\n", what, path);
    } else {
        portRename(path, old);
        printf("[record] %s %s: a new game; the old one set aside as %s\n", what, path, old);
    }
    portRemove(prev);
    fflush(stdout);
}
