/* Unit test of a temp file renamed over a player's file only when it was written whole (port/file_pc.h's
 * portCloseWritten, as letters_pc.c, online_social_pc.c, album_aurora.c and the others use it), and of
 * port/file_write.h's portFileWriteOpen / portFileWriteClose (what modes.cpp, notes.cpp, boot_fail_aurora.c's
 * settings.txt, the remake caches and the other files once rewritten in place use now). Builds on its own:
 *   cc -Iport/include tools/port/file_replace_test.c port/src/common/file_pc.c port/src/common/file_write_pc.c -o t
 * (the SDL side, file_util.h's portfile::writeAll and copyWhole and file_write_aurora.c's: file_replace_sdl_test.cpp)
 *   ./t <empty scratch folder> [a folder on a small volume, to be filled]
 * The forced failure: a write to a stream that can't be written (its error flag set, as a full disk sets it). With a
 * second folder on a small volume (a 2 MB disk image), the real thing: writes until the disk is full, where fwrite
 * still "succeeds" into the buffer and only the flush or the close fails. Either way the old file must stay as it
 * was and the temp file must be gone. */
#include "port/file_pc.h"
#include "port/file_write.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#ifdef _WIN32
#include <direct.h>
#define removeDir(p) _rmdir(p)
#else
#include <unistd.h>
#define removeDir(p) rmdir(p)
#endif

static int sFailed = 0;
#define CHECK(c, what)                                                                                                \
    do {                                                                                                              \
        if (!(c)) {                                                                                                   \
            printf("  FAIL: %s\n", what);                                                                             \
            sFailed++;                                                                                                \
        } else {                                                                                                      \
            printf("  ok: %s\n", what);                                                                               \
        }                                                                                                             \
    } while (0)

static void put(const char* path, const char* text) {
    FILE* f = portFopen(path, "wb");
    if (f != NULL) {
        fputs(text, f);
        fclose(f);
    }
}

static int same(const char* path, const char* text) {
    char buf[256];
    size_t n;
    FILE* f = portFopen(path, "rb");
    if (f == NULL) {
        return 0;
    }
    n = fread(buf, 1, sizeof(buf) - 1, f);
    fclose(f);
    buf[n] = '\0';
    return strcmp(buf, text) == 0;
}

/* the call sites' shape (letters_pc.c's saveLetters): written to tmp, renamed over path only when whole */
static int replaceWith(FILE* f, const char* tmp, const char* path) {
    if (!portCloseWritten(f)) {
        portRemove(tmp);
        return 0;
    }
    return portRename(tmp, path) == 0;
}

int main(int argc, char** argv) {
    char path[1024], tmp[1040];
    FILE* f;
    if (argc < 2) {
        printf("usage: %s <empty scratch folder> [folder on a small volume]\n", argv[0]);
        return 2;
    }
    snprintf(path, sizeof(path), "%s/letters.txt", argv[1]);
    snprintf(tmp, sizeof(tmp), "%s.new", path);

    printf("written whole: placed\n");
    put(path, "old letters\n");
    f = portFopen(tmp, "wb");
    fprintf(f, "new letters\n");
    CHECK(replaceWith(f, tmp, path), "placed");
    CHECK(same(path, "new letters\n"), "the new file in place");
    CHECK(portPathKind(tmp) == 0, "no temp file left");

    printf("a write that failed (the error flag set): the old file stays\n");
    put(path, "old letters\n");
    put(tmp, "");
    f = portFopen(tmp, "rb"); /* (a stream that can't be written: every write fails and sets the error flag) */
    fprintf(f, "new letters\n");
    CHECK(ferror(f) != 0, "the write failed");
    CHECK(!replaceWith(f, tmp, path), "not placed");
    CHECK(same(path, "old letters\n"), "the old file as it was");
    CHECK(portPathKind(tmp) == 0, "the temp file removed");

    printf("no stream: nothing placed\n");
    CHECK(portCloseWritten(NULL) == 0, "NULL refused");

    /* port/file_write.h: <path>.tmp written, renamed over path once whole (the in-place writes' replacement) */
    snprintf(tmp, sizeof(tmp), "%s.tmp", path);
    printf("portFileWriteOpen / portFileWriteClose, written whole: placed\n");
    put(path, "old bests\n");
    f = portFileWriteOpen(path, "wb");
    CHECK(f != NULL, "the .tmp opened");
    CHECK(same(path, "old bests\n"), "the old file untouched while the new one is written");
    fprintf(f, "new bests\n");
    CHECK(portFileWriteClose(f, path) == 1, "placed");
    CHECK(same(path, "new bests\n"), "the new file in place");
    CHECK(portPathKind(tmp) == 0, "no .tmp left");

    printf("portFileWriteClose after a failed write (the error flag set): the old file stays\n");
    put(path, "old bests\n");
    f = portFileWriteOpen(path, "wb");
    fclose(f);
    f = portFopen(tmp, "rb"); /* (the same .tmp, but a stream every write fails on, as a full disk fails it) */
    fprintf(f, "new bests\n");
    CHECK(ferror(f) != 0, "the write failed");
    CHECK(portFileWriteClose(f, path) == 0, "not placed");
    CHECK(same(path, "old bests\n"), "the old file as it was");
    CHECK(portPathKind(tmp) == 0, "the .tmp removed");

    printf("portFileWriteOpen where the .tmp can't be made: nothing written, the old file stays\n");
    put(path, "old bests\n");
    portMkdir(tmp); /* (a folder in the .tmp's place: the open fails) */
    f = portFileWriteOpen(path, "wb");
    CHECK(f == NULL, "not opened");
    CHECK(same(path, "old bests\n"), "the old file as it was");
    removeDir(tmp);
    CHECK(portFileWriteClose(NULL, path) == 0, "NULL refused");

    printf("the old pattern (the real file opened, closed as a .tmp: written in place, player_trouble_pc.c's rated "
           "list before): the close says so\n");
    put(path, "old bests\n");
    f = portFopen(path, "w");
    fprintf(f, "new bests\n");
    CHECK(portFileWriteClose(f, path) == 0, "reported as not placed (there was no .tmp)");

    printf("portFileWriteAll: whole, and refused onto a .tmp that can't be made\n");
    put(path, "old bests\n");
    CHECK(portFileWriteAll(path, "new bests\n", 10) == 1 && same(path, "new bests\n"), "placed");
    put(path, "old bests\n");
    portMkdir(tmp);
    CHECK(portFileWriteAll(path, "new bests\n", 10) == 0 && same(path, "old bests\n"), "not placed, old file kept");
    removeDir(tmp);

#ifndef _WIN32
    /* Linux: the .tmp a link to /dev/full, where every write "succeeds" into the buffer and the flush fails with
       ENOSPC, as a full disk does: the real thing without a small volume */
    if (portPathKind("/dev/full") != 0) {
        printf("a full disk (the .tmp a link to /dev/full): the old file stays\n");
        put(path, "old bests\n");
        portRemove(tmp);
        CHECK(symlink("/dev/full", tmp) == 0, "the .tmp linked to /dev/full");
        f = portFileWriteOpen(path, "wb");
        CHECK(f != NULL, "the .tmp opened");
        if (f != NULL) {
            CHECK(fprintf(f, "new bests\n") > 0, "the write \"succeeded\" into the buffer");
            CHECK(portFileWriteClose(f, path) == 0, "not placed");
        }
        CHECK(same(path, "old bests\n"), "the old file as it was");
        CHECK(portPathKind(tmp) == 0, "the .tmp removed");
    }
#endif

    if (argc >= 3) {
        /* a full disk for real: the old file on the small volume, the temp file filling it */
        static char block[64 * 1024];
        size_t i, wrote = 0;
        printf("a full disk: the old file stays\n");
        snprintf(path, sizeof(path), "%s/letters.txt", argv[2]);
        snprintf(tmp, sizeof(tmp), "%s.new", path);
        put(path, "old letters\n");
        CHECK(same(path, "old letters\n"), "the old file written on the small volume");
        memset(block, 'x', sizeof(block));
        f = portFopen(tmp, "wb");
        CHECK(f != NULL, "the temp file opened");
        for (i = 0; f != NULL && i < 256; i++) { /* 16 MB onto a 2 MB volume */
            wrote += fwrite(block, 1, sizeof(block), f);
        }
        printf("  (fwrite took %zu bytes before the close)\n", wrote);
        CHECK(f != NULL && !replaceWith(f, tmp, path), "not placed");
        CHECK(same(path, "old letters\n"), "the old file as it was");
        CHECK(portPathKind(tmp) == 0, "the temp file removed");

        printf("a full disk through portFileWriteOpen / portFileWriteClose: the old file stays\n");
        snprintf(tmp, sizeof(tmp), "%s.tmp", path);
        f = portFileWriteOpen(path, "wb");
        CHECK(f != NULL, "the .tmp opened");
        for (i = 0; f != NULL && i < 256; i++) {
            fwrite(block, 1, sizeof(block), f);
        }
        CHECK(f != NULL && portFileWriteClose(f, path) == 0, "not placed");
        CHECK(same(path, "old letters\n"), "the old file as it was");
        CHECK(portPathKind(tmp) == 0, "the .tmp removed");
    }

    if (sFailed == 0) {
        printf("ALL PASSED\n");
    } else {
        printf("%d FAILED\n", sFailed);
    }
    return sFailed == 0 ? 0 : 1;
}
