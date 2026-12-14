/* The port's own Switch Opus reader (port/src/common/nx_opus_pc.c) playing a loop as music_pc.c's sourceFrame does
 * (blocks of 1024 frames, the last one cut at the loop end, then a seek to the loop start), for
 * tools/port/remake_music_check.py --port-seam: it writes raw s16 stereo to stdout.
 *   remake_music_seam seam <file> <loopStart> <loopEnd> <framesBefore> <framesAfter>
 *   remake_music_seam full <file>
 * Build (Windows, a VS developer prompt; elsewhere the same with cc): clang -O2 -w -DOPUS_BUILD -DUSE_ALLOCA
 *   -Iport/include -Ilibs/opus_rfc6716/include -Ilibs/opus_rfc6716/celt -Ilibs/opus_rfc6716/silk
 *   libs/opus_rfc6716/celt/*.c libs/opus_rfc6716/silk/*.c libs/opus_rfc6716/src/opus.c
 *   libs/opus_rfc6716/src/opus_decoder.c port/src/common/nx_opus_pc.c tools/port/remake_music_seam.c -o <scratch>/seam
 * (into a scratch folder: never a build folder of the game's) */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <fcntl.h>
#ifdef _WIN32
#include <io.h>
#endif
#include "port/nx_opus.h"
#define BLOCK 1024
int main(int argc, char** argv) {
    NxOpusInfo oi; char why[128]; NxOpus* o; short buf[BLOCK * 2]; unsigned pos = 0, ls, le, before, after, out = 0, start;
#ifdef _WIN32
    _setmode(_fileno(stdout), _O_BINARY);
#endif
    o = portNxOpusOpen(fopen(argv[2], "rb"), &oi, why, sizeof why);
    if (!o) { fprintf(stderr, "open: %s\n", why); return 1; }
    if (strcmp(argv[1], "full") == 0) { int n; while ((n = portNxOpusRead(o, buf, BLOCK)) > 0) fwrite(buf, 4, n, stdout); return 0; }
    ls = atoi(argv[3]); le = atoi(argv[4]); before = atoi(argv[5]); after = atoi(argv[6]);
    start = le - before;
    /* play from 0 as the game does (blocks bounded to the loop end), writing from start */
    for (;;) {
        int want = le - pos < BLOCK ? (int)(le - pos) : BLOCK, n;
        n = want > 0 ? portNxOpusRead(o, buf, want) : 0;
        if (n <= 0) break;
        if (pos + n > start) { unsigned from = pos >= start ? 0 : start - pos; fwrite(buf + from * 2, 4, n - from, stdout); out += n - from; }
        pos += n;
    }
    if (!portNxOpusSeek(o, ls)) { fprintf(stderr, "seek failed\n"); return 1; }
    while (out < before + after) {
        int n = portNxOpusRead(o, buf, BLOCK);
        if (n <= 0) break;
        if (out + n > before + after) n = before + after - out;
        fwrite(buf, 4, n, stdout); out += n;
    }
    fprintf(stderr, "length %u, ended at %u\n", oi.length, pos);
    portNxOpusClose(o);
    return 0;
}
