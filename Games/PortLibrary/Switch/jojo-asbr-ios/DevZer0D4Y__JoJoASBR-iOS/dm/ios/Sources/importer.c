// The game import (importer.h): finds the program NCA in the player's NSP / NSZ / XCI / XCZ, decrypts it with their
// prod.keys, and writes its ExeFS and RomFS files. The same steps as the Mac extraction (dm/tools/nx_extract), plus the encrypted
// containers: an NCA's sections are AES-CTR (the key from the ticket's title key, or the NCA's key area); an NCZ keeps
// them decrypted, zstd-compressed as one stream (or as blocks, NCZBLOCK). An update's RomFS is a patch of the base game's (BKTR: a
// relocation table says which stretches of it come from which of the two). Everything streams: nothing the size of the
// game is held or written twice. Key values are never logged.
#include "importer.h"

#include <CommonCrypto/CommonCryptor.h>
#include <ctype.h>
#include <errno.h>
#include <fcntl.h>
#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/mount.h>
#include <sys/stat.h>
#include <unistd.h>

#include "../../third_party/zstd/zstd.h"   // dm/third_party/zstd: the decoder only

#define NCZ_HEADER 0x4000
#define CHUNK (4u << 20)

static bool fail(ImportJob *job, const char *fmt, ...) {
    va_list ap;
    va_start(ap, fmt);
    vsnprintf(job->error, sizeof job->error, fmt, ap);
    va_end(ap);
    fprintf(stderr, "[import] %s\n", job->error);
    return false;
}

static uint32_t rd32(const uint8_t *p) { return p[0] | p[1] << 8 | p[2] << 16 | (uint32_t)p[3] << 24; }
static uint64_t rd64(const uint8_t *p) { return rd32(p) | (uint64_t)rd32(p + 4) << 32; }

static bool read_at(int fd, uint64_t off, void *buf, size_t n) {
    uint8_t *b = buf;
    while (n) {
        ssize_t got = pread(fd, b, n, (off_t)off);
        if (got <= 0) return false;
        b += got, off += (uint64_t)got, n -= (size_t)got;
    }
    return true;
}

bool import_is_game_file(const char *name) {
    const char *dot = strrchr(name, '.');
    if (!dot || name[0] == '.') return false;
    return !strcasecmp(dot, ".nsp") || !strcasecmp(dot, ".nsz") || !strcasecmp(dot, ".xci") || !strcasecmp(dot, ".xcz");
}

// ------------------------------------------------------------------ keys
typedef struct { char *text; } Keys;

static bool keys_load(Keys *k, const char *path) {
    FILE *f = fopen(path, "rb");
    if (!f) return false;
    fseek(f, 0, SEEK_END);
    long n = ftell(f);
    fseek(f, 0, SEEK_SET);
    k->text = calloc(1, (size_t)(n > 0 ? n : 0) + 1);
    bool ok = n > 0 && fread(k->text, 1, (size_t)n, f) == (size_t)n;
    fclose(f);
    return ok;
}

static int hexval(int c) { return isdigit(c) ? c - '0' : isxdigit(c) ? (tolower(c) - 'a' + 10) : -1; }

// "name = hex" lines (prod.keys, title.keys); names compare without case
static bool keys_get(const char *text, const char *name, uint8_t *out, size_t size) {
    size_t nl = strlen(name);
    for (const char *p = text; p && *p;) {
        while (*p == ' ' || *p == '\t' || *p == '\r' || *p == '\n') p++;
        if (!strncasecmp(p, name, nl)) {
            const char *q = p + nl;
            while (*q == ' ' || *q == '\t') q++;
            if (*q == '=') {
                q++;
                while (*q == ' ' || *q == '\t') q++;
                size_t i = 0;
                for (; i < size && hexval(q[2 * i]) >= 0 && hexval(q[2 * i + 1]) >= 0; i++)
                    out[i] = (uint8_t)(hexval(q[2 * i]) << 4 | hexval(q[2 * i + 1]));
                if (i == size) return true;
            }
        }
        p = strchr(p, '\n');
    }
    return false;
}

// ------------------------------------------------------------------ AES
static void aes_ecb(bool enc, const uint8_t *key, const void *in, void *out, size_t n) {
    size_t moved;
    CCCrypt(enc ? kCCEncrypt : kCCDecrypt, kCCAlgorithmAES, kCCOptionECBMode, key, 16, NULL, in, n, out, n, &moved);
}

// Nintendo's AES-XTS: the tweak is the sector number, big-endian; key = data key | tweak key
static void xts_decrypt(const uint8_t key[32], uint8_t *buf, size_t size, uint64_t first_sector) {
    for (size_t s = 0; s < size / 0x200; s++) {
        uint8_t t[16] = {0};
        uint64_t sec = first_sector + s;
        for (int i = 0; i < 8; i++) t[15 - i] = (uint8_t)(sec >> (8 * i));
        aes_ecb(true, key + 16, t, t, 16);
        uint8_t *b = buf + s * 0x200;
        for (int j = 0; j < 0x200; j += 16) {
            uint8_t x[16];
            for (int i = 0; i < 16; i++) x[i] = b[j + i] ^ t[i];
            aes_ecb(false, key, x, x, 16);
            for (int i = 0; i < 16; i++) b[j + i] = x[i] ^ t[i];
            int carry = t[15] >> 7;
            for (int i = 15; i > 0; i--) t[i] = (uint8_t)(t[i] << 1 | t[i - 1] >> 7);
            t[0] = (uint8_t)(t[0] << 1) ^ (carry ? 0x87 : 0);
        }
    }
}

// ------------------------------------------------------------------ containers: PFS0 (NSP, NSZ), HFS0 (XCI, XCZ)
typedef struct { char name[256]; uint64_t off, size; } Entry;

static int fs0_list(int fd, uint64_t base, const char *magic, int entry_size, Entry **out) {
    uint8_t h[16];
    if (!read_at(fd, base, h, 16) || memcmp(h, magic, 4)) return -1;
    uint32_t n = rd32(h + 4), st = rd32(h + 8);
    if (n > 4096 || st > (1u << 20)) return -1;
    size_t tsz = (size_t)n * entry_size + st;
    uint8_t *t = malloc(tsz + 1);
    if (!read_at(fd, base + 16, t, tsz)) { free(t); return -1; }
    t[tsz] = 0;
    uint64_t data = base + 16 + tsz;
    Entry *e = calloc(n ? n : 1, sizeof *e);
    for (uint32_t i = 0; i < n; i++) {
        const uint8_t *r = t + (size_t)i * entry_size;
        uint32_t so = rd32(r + 16);
        snprintf(e[i].name, sizeof e[i].name, "%s", so < st ? (char *)t + (size_t)n * entry_size + so : "");
        e[i].off = data + rd64(r), e[i].size = rd64(r + 8);
    }
    free(t);
    *out = e;
    return (int)n;
}

// the files of the container that hold content: an NSP's / NSZ's PFS0, or an XCI's / XCZ's secure partition
static int container_list(int fd, Entry **out) {
    uint8_t m[4];
    if (read_at(fd, 0, m, 4) && !memcmp(m, "PFS0", 4)) return fs0_list(fd, 0, "PFS0", 0x18, out);
    for (uint64_t start = 0; start <= 0x1000; start += 0x1000) {  // (some dumps keep the card's 0x1000-byte key area first)
        uint8_t h[0x200];
        if (!read_at(fd, start, h, sizeof h) || memcmp(h + 0x100, "HEAD", 4)) continue;
        Entry *root;
        int n = fs0_list(fd, start + rd64(h + 0x130), "HFS0", 0x40, &root);
        for (int i = 0; i < n; i++)
            if (!strcmp(root[i].name, "secure")) {
                uint64_t at = root[i].off;
                free(root);
                return fs0_list(fd, at, "HFS0", 0x40, out);
            }
        free(n >= 0 ? root : NULL);
        return -1;
    }
    return -1;
}

static bool ends_with(const char *s, const char *suffix) {
    size_t a = strlen(s), b = strlen(suffix);
    return a >= b && !strcasecmp(s + a - b, suffix);
}

// ------------------------------------------------------------------ the NCA's plaintext, by NCA offset
enum { SRC_CTR, SRC_ZSTD, SRC_BLOCKS };

struct CtrEx { uint64_t off; uint32_t gen; };  // from this NCA offset on

typedef struct {
    int kind, fd;
    uint64_t nca;  // where the NCA starts in the file
    uint64_t pos;  // the NCA offset the next read returns
    // SRC_CTR
    uint8_t key[16];
    struct { uint64_t start, end; int enc; uint8_t ctr[8]; } sec[4];
    struct CtrEx *ex;   // an update's RomFS section (enc 4): the counter's generation by stretch (owned by the Src)
    uint32_t nex;
    uint8_t *tmp;
    // SRC_ZSTD / SRC_BLOCKS: decompressed bytes in out[out_off, out_len) are at pos
    uint8_t *in, *out;
    size_t in_len, in_off, out_len, out_off, out_cap;
    uint64_t file_off;  // the next compressed byte to read
    ZSTD_DStream *zs;
    uint32_t *bsize, nblocks, next_block, block_exp;
    uint64_t dec_size;
} Plain;

static void plain_free(Plain *p) {
    free(p->tmp), free(p->in), free(p->out), free(p->bsize);
    if (p->zs) ZSTD_freeDStream(p->zs);
    memset(p, 0, sizeof *p);
}

// SRC_ZSTD / SRC_BLOCKS: the next decompressed bytes into out; false at the end or on a broken stream
static bool fill(Plain *p) {
    p->out_off = p->out_len = 0;
    if (p->kind == SRC_BLOCKS) {
        if (p->next_block >= p->nblocks) return false;
        uint64_t bs = 1ull << p->block_exp, done = (uint64_t)p->next_block * bs;
        size_t dsize = (size_t)(p->dec_size - done < bs ? p->dec_size - done : bs), csize = p->bsize[p->next_block++];
        if (csize > p->out_cap) return false;
        if (!read_at(p->fd, p->file_off, csize < dsize ? p->in : p->out, csize)) return false;
        p->file_off += csize;
        if (csize < dsize) {  // (a block that didn't shrink is stored as it is)
            size_t r = ZSTD_decompress(p->out, dsize, p->in, csize);
            if (ZSTD_isError(r) || r != dsize) return false;
        }
        p->out_len = dsize;
        return true;
    }
    while (!p->out_len) {
        if (p->in_off == p->in_len) {
            ssize_t got = pread(p->fd, p->in, CHUNK, (off_t)p->file_off);
            if (got <= 0) return false;
            p->file_off += (uint64_t)got, p->in_len = (size_t)got, p->in_off = 0;
        }
        ZSTD_inBuffer ib = {p->in, p->in_len, p->in_off};
        ZSTD_outBuffer ob = {p->out, p->out_cap, 0};
        size_t r = ZSTD_decompressStream(p->zs, &ob, &ib);
        if (ZSTD_isError(r)) return false;
        p->in_off = ib.pos, p->out_len = ob.pos;
    }
    return true;
}

static bool plain_read(Plain *p, void *buf, size_t n) {
    uint8_t *b = buf;
    if (p->kind == SRC_CTR) {
        while (n) {
            int s = -1;
            for (int i = 0; i < 4; i++)
                if (p->sec[i].end && p->pos >= p->sec[i].start && p->pos < p->sec[i].end) s = i;
            uint64_t aligned = p->pos & ~15ull, skip = p->pos - aligned, lim = s >= 0 ? p->sec[s].end : p->pos + n;
            size_t take = (size_t)(n < CHUNK - 16 ? n : CHUNK - 16);
            if (take > lim - p->pos) take = (size_t)(lim - p->pos);
            const struct CtrEx *ex = NULL;
            if (s >= 0 && p->sec[s].enc == 4)
                for (uint32_t i = 0; i < p->nex && p->ex[i].off <= p->pos; i++) ex = &p->ex[i];
            if (s >= 0 && p->sec[s].enc == 4) {  // up to the next stretch
                uint64_t next = ex ? (ex + 1 < p->ex + p->nex ? ex[1].off : lim) : p->nex ? p->ex[0].off : lim;
                if (next > p->pos && take > next - p->pos) take = (size_t)(next - p->pos);
            }
            size_t span = (size_t)((skip + take + 15) & ~15ull);
            if (!read_at(p->fd, p->nca + aligned, p->tmp, span)) return false;
            if (s >= 0 && (p->sec[s].enc == 3 || p->sec[s].enc == 4)) {
                uint8_t iv[16];
                for (int j = 0; j < 8; j++) iv[j] = p->sec[s].ctr[7 - j];
                if (ex) for (int j = 0; j < 4; j++) iv[7 - j] = (uint8_t)(ex->gen >> (8 * j));
                for (int j = 0; j < 8; j++) iv[15 - j] = (uint8_t)((aligned >> 4) >> (8 * j));
                CCCryptorRef c;
                size_t moved;
                if (CCCryptorCreateWithMode(kCCDecrypt, kCCModeCTR, kCCAlgorithmAES, ccNoPadding, iv, p->key, 16, NULL, 0,
                                            0, kCCModeOptionCTR_BE, &c) != kCCSuccess)
                    return false;
                CCCryptorUpdate(c, p->tmp, span, p->tmp, span, &moved);
                CCCryptorRelease(c);
            } else if (s >= 0 && p->sec[s].enc != 1 && p->sec[s].enc != 0) {
                return false;  // (XTS sections: not in a program NCA)
            }
            memcpy(b, p->tmp + skip, take);
            b += take, n -= take, p->pos += take;
        }
        return true;
    }
    while (n) {
        if (p->out_off == p->out_len && !fill(p)) return false;
        size_t take = p->out_len - p->out_off < n ? p->out_len - p->out_off : n;
        if (b) memcpy(b, p->out + p->out_off, take), b += take;
        p->out_off += take, p->pos += take, n -= take;
    }
    return true;
}

static bool plain_skip_to(Plain *p, uint64_t off, ImportJob *job) {
    if (p->kind == SRC_CTR) { p->pos = off; return true; }
    if (off < p->pos) return false;  // (a stream only goes forward)
    while (p->pos < off) {
        if (job->cancel) return false;
        uint64_t left = off - p->pos;
        if (!plain_read(p, NULL, (size_t)(left < CHUNK ? left : CHUNK))) return false;
    }
    return true;
}

// an NCZ's plaintext from its stream: the one zstd stream, or NCZBLOCK blocks
static bool plain_open_ncz(Plain *p, int fd, uint64_t nca, ImportJob *job) {
    memset(p, 0, sizeof *p);
    p->fd = fd, p->nca = nca, p->pos = NCZ_HEADER;
    uint8_t h[16];
    if (!read_at(fd, nca + NCZ_HEADER, h, 16) || memcmp(h, "NCZSECTN", 8)) return fail(job, "The NSZ's NCZ is damaged (no section table).");
    uint64_t start = nca + NCZ_HEADER + 16 + 64 * rd64(h + 8);
    uint8_t b[24];
    if (!read_at(fd, start, b, 24)) return fail(job, "The NSZ ends early: it may not have finished copying.");
    if (!memcmp(b, "NCZBLOCK", 8)) {
        p->kind = SRC_BLOCKS;
        p->block_exp = b[11], p->nblocks = rd32(b + 12), p->dec_size = rd64(b + 16);
        if (p->block_exp < 12 || p->block_exp > 28) return fail(job, "The NCZ's block size isn't valid.");
        p->bsize = malloc((size_t)p->nblocks * 4 + 4);
        if (!read_at(fd, start + 24, p->bsize, (size_t)p->nblocks * 4)) return fail(job, "The NSZ ends early.");
        for (uint32_t i = 0; i < p->nblocks; i++) p->bsize[i] = rd32((uint8_t *)&p->bsize[i]);
        p->file_off = start + 24 + (uint64_t)p->nblocks * 4;
        p->out_cap = (size_t)1 << p->block_exp;
        p->in = malloc(p->out_cap), p->out = malloc(p->out_cap);
        return true;
    }
    p->kind = SRC_ZSTD;
    p->file_off = start;
    p->zs = ZSTD_createDStream();
    ZSTD_initDStream(p->zs);
    p->out_cap = CHUNK;
    p->in = malloc(CHUNK), p->out = malloc(CHUNK);
    return true;
}

// ------------------------------------------------------------------ a program NCA: the base game's or an update's
typedef struct { uint8_t h[0xC00]; uint64_t off, size; bool ncz; } Nca;

typedef struct {
    int fd;             // the container
    Entry *ents;
    int n;
    Nca nca;
    uint8_t key[16];    // the sections' key (an NCA; an NCZ is already decrypted)
    uint64_t sec[4], sec_end[4];  // the sections in the NCA
    int exefs, romfs;   // which of them, -1: none
    struct CtrEx *ex;   // an update's RomFS section: the counters
    uint32_t nex;
    Plain r;            // the reader, kept while reads only go forward
    bool open;
    struct Folder *folder;  // instead: the base game imported earlier, its RomFS section put together from its files
} Src;

static bool folder_read(struct Folder *f, uint64_t off, uint8_t *buf, size_t n, ImportJob *job);
static const uint8_t *fs_header(const Src *s, int i) { return s->nca.h + 0x400 + i * 0x200; }
static bool is_patch(const Nca *c) {
    for (int i = 0; i < 4; i++)
        if (rd32(c->h + 0x244 + i * 0x10) && c->h[0x400 + i * 0x200 + 4] == 4) return true;
    return false;
}

static bool mkdirs(char *path) {  // the folders of path (its last part is the file)
    for (char *s = path + 1; (s = strchr(s, '/')); s++) {
        *s = 0;
        int r = mkdir(path, 0755);
        *s = '/';
        if (r && errno != EEXIST) return false;
    }
    return true;
}

static bool bad_read(ImportJob *job) {
    return job->cancel ? fail(job, "Import cancelled.") : fail(job, "Couldn't read the game's data: the file may be damaged or incomplete.");
}

static void src_close_reader(Src *s) {
    if (s->open) plain_free(&s->r);
    s->open = false;
}

static void ctr_open(const Src *s, Plain *r) {
    memset(r, 0, sizeof *r);
    r->kind = SRC_CTR, r->fd = s->fd, r->nca = s->nca.off, r->tmp = malloc(CHUNK);
    memcpy(r->key, s->key, 16);
    for (int i = 0; i < 4; i++) {
        r->sec[i].start = s->sec[i], r->sec[i].end = s->sec_end[i], r->sec[i].enc = fs_header(s, i)[4];
        memcpy(r->sec[i].ctr, fs_header(s, i) + 0x140, 8);
    }
}

// moves the reader to an NCA offset (a compressed stream that is already past it starts again)
static bool src_seek(Src *s, uint64_t off, ImportJob *job) {
    if (s->open && s->nca.ncz && off < s->r.pos) src_close_reader(s);
    if (!s->open) {
        if (s->nca.ncz) {
            if (!plain_open_ncz(&s->r, s->fd, s->nca.off, job)) { plain_free(&s->r); return false; }
        } else ctr_open(s, &s->r);
        s->open = true;
    }
    s->r.ex = s->ex, s->r.nex = s->nex;
    return plain_skip_to(&s->r, off, job);
}

static bool src_read(Src *s, uint64_t off, void *buf, size_t n, ImportJob *job) {
    if (s->folder) return folder_read(s->folder, off, buf, n, job);
    return (src_seek(s, off, job) && plain_read(&s->r, buf, n)) || (job->error[0] ? false : bad_read(job));
}

static void src_free(Src *s) {
    src_close_reader(s);
    free(s->ex);
    memset(s, 0, sizeof *s);
}

// the key of an NCA's sections, from its ticket's title key or its key area
static bool src_key(Src *s, const Keys *keys, const char *keys_path, ImportJob *job) {
    const uint8_t *h = s->nca.h;
    int gen = h[0x206] > h[0x220] ? h[0x206] : h[0x220];
    if (gen) gen--;
    static const uint8_t zero[16];
    char name[64];
    if (!memcmp(h + 0x230, zero, 16)) {
        static const char *kinds[] = {"application", "ocean", "system"};
        uint8_t kak[16], area[64];
        snprintf(name, sizeof name, "key_area_key_%s_%02x", kinds[h[0x207] < 3 ? h[0x207] : 0], gen);
        if (!keys_get(keys->text, name, kak, 16)) return fail(job, "Your prod.keys has no %s: the game needs newer keys (dump them again).", name);
        aes_ecb(false, kak, h + 0x300, area, 64);
        memcpy(s->key, area + 0x20, 16);
        return true;
    }
    // title key crypto: the ticket in the container (or title.keys next to prod.keys) has the title key
    char rid[33];
    for (int j = 0; j < 16; j++) snprintf(rid + 2 * j, 3, "%02x", h[0x230 + j]);
    uint8_t tk[16];
    bool have = false;
    for (int i = 0; i < s->n && !have; i++) {
        if (!ends_with(s->ents[i].name, ".tik") || strncasecmp(s->ents[i].name, rid, 32)) continue;
        uint8_t t[0x2C0];
        if (s->ents[i].size < sizeof t || !read_at(s->fd, s->ents[i].off, t, sizeof t)) continue;
        uint32_t sig = rd32(t);
        uint32_t body = sig == 0x10000 || sig == 0x10003 ? 0x240 : sig == 0x10001 || sig == 0x10004 ? 0x140
                      : sig == 0x10002 || sig == 0x10005 ? 0x80 : 0;
        if (!body || body + 0x142 > sizeof t) continue;
        if (t[body + 0x141] != 0) return fail(job, "This dump has a personalized ticket: dump the game again with its ticket made common (nxdumptool).");
        memcpy(tk, t + body + 0x40, 16);
        have = true;
    }
    if (!have) {
        char tkpath[1100];
        snprintf(tkpath, sizeof tkpath, "%s", keys_path);
        char *slash = strrchr(tkpath, '/');
        snprintf(slash ? slash + 1 : tkpath, sizeof tkpath - (slash ? (size_t)(slash + 1 - tkpath) : 0), "title.keys");
        Keys tks = {0};
        if (keys_load(&tks, tkpath)) have = keys_get(tks.text, rid, tk, 16);
        free(tks.text);
    }
    if (!have) return fail(job, "This dump has no ticket for the game: dump it again with its ticket, or add title.keys next to prod.keys.");
    uint8_t kek[16];
    snprintf(name, sizeof name, "titlekek_%02x", gen);
    if (!keys_get(keys->text, name, kek, 16)) return fail(job, "Your prod.keys has no %s: the game needs newer keys (dump them again).", name);
    aes_ecb(false, kek, tk, s->key, 16);
    return true;
}

static bool src_setup(Src *s, bool dlc, const Keys *keys, const char *keys_path, ImportJob *job) {
    s->exefs = s->romfs = -1;
    for (int i = 0; i < 4; i++) {
        uint32_t start = rd32(s->nca.h + 0x240 + i * 0x10), end = rd32(s->nca.h + 0x244 + i * 0x10);
        if (!end) continue;
        const uint8_t *fsh = fs_header(s, i);
        s->sec[i] = (uint64_t)start * 0x200, s->sec_end[i] = (uint64_t)end * 0x200;
        if (!dlc && fsh[2] == 1 && i == 0 && fsh[3] == 2) s->exefs = i;  // (PFS0; a later one is the logo)
        else if (fsh[2] == 0 && fsh[3] == 3) s->romfs = i;       // (RomFS with IVFC hashes)
        static const uint8_t zero[0x30];
        if (s->romfs == i && memcmp(fsh + 0x148, zero, 0x30)) return fail(job, "This dump's format isn't supported (a sparse game section).");
        if (s->romfs == i && rd64(fsh + 0x180)) return fail(job, "This dump's format isn't supported (a compressed game section).");
    }
    if ((!dlc && s->exefs < 0) || s->romfs < 0) return fail(job, dlc ? "That DLC's format isn't supported." : "The game's code or data is missing from that file.");
    // every official package's sections start at 0x4000 or later; a home-made DLC "unlocker" does not keep to that
    if (dlc) for (int i = 0; i < 4; i++) if (s->sec_end[i] && s->sec[i] < NCZ_HEADER) return fail(job, "That DLC isn't an official package: choose the DLC you bought, dumped from your console.");
    return s->nca.ncz || src_key(s, keys, keys_path, job);
}

// ------------------------------------------------------------------ ExeFS
static bool exefs_extract(Src *s, const char *dir, ImportJob *job) {
    uint64_t at = s->sec[s->exefs] + rd64(fs_header(s, s->exefs) + 0x40);
    uint8_t h[16];
    if (!src_read(s, at, h, 16, job)) return false;
    if (memcmp(h, "PFS0", 4))
        return fail(job, s->nca.ncz ? "The game's code didn't read: the NSZ may be damaged."
                                    : "The game didn't decrypt: your prod.keys doesn't match this dump (or the ticket is wrong).");
    uint32_t cnt = rd32(h + 4), st = rd32(h + 8);
    if (cnt > 64 || st > 0x10000) return fail(job, "The game's code section isn't valid.");
    size_t tsz = (size_t)cnt * 0x18 + st;
    uint8_t *t = malloc(tsz + 1);
    if (!src_read(s, at + 16, t, tsz, job)) { free(t); return false; }
    t[tsz] = 0;
    Entry fe[64];
    for (uint32_t i = 0; i < cnt; i++) {
        uint32_t so = rd32(t + i * 0x18 + 16);
        snprintf(fe[i].name, sizeof fe[i].name, "%s", so < st ? (char *)t + cnt * 0x18 + so : "?");
        fe[i].off = at + 16 + tsz + rd64(t + i * 0x18), fe[i].size = rd64(t + i * 0x18 + 8);
    }
    free(t);
    for (uint32_t i = 1; i < cnt; i++)
        for (uint32_t j = i; j > 0 && fe[j].off < fe[j - 1].off; j--) { Entry x = fe[j]; fe[j] = fe[j - 1], fe[j - 1] = x; }
    uint8_t *buf = malloc(CHUNK);
    bool ok = true;
    for (uint32_t i = 0; i < cnt && ok; i++) {
        if (strchr(fe[i].name, '/') || !fe[i].name[0] || fe[i].name[0] == '.') continue;
        char dst[2100];
        snprintf(dst, sizeof dst, "%s/%s", dir, fe[i].name);
        FILE *w = mkdirs(dst) ? fopen(dst, "wb") : NULL;
        if (!w) { ok = fail(job, "Couldn't write %s (%s).", fe[i].name, strerror(errno)); break; }
        for (uint64_t o = 0; o < fe[i].size && ok;) {
            size_t take = (size_t)(fe[i].size - o < CHUNK ? fe[i].size - o : CHUNK);
            ok = src_read(s, fe[i].off + o, buf, take, job);
            if (ok && fwrite(buf, 1, take, w) != take) ok = fail(job, "Not enough free space on the device.");
            o += take;
        }
        if (fclose(w) && ok) ok = fail(job, "Not enough free space on the device.");
        fprintf(stderr, "[import] exefs/%s %llu\n", fe[i].name, (unsigned long long)fe[i].size);
    }
    free(buf);
    return ok;
}

// ------------------------------------------------------------------ the RomFS section, put together from the base game and its update
typedef struct { uint64_t virt, phys; bool patch; } Seg;  // from this offset of the section: at phys of the base's section, or of the update's
typedef struct { uint64_t src, len, dst; uint32_t file; } Piece;  // a stretch of a source NCA, and where it goes

typedef struct {
    Src *src[2];        // base game, update (NULL: none)
    Seg *seg;
    uint32_t nseg;
    uint64_t size;      // of the section
} Rom;

// a BKTR table: 0x4000-byte blocks, the first naming the others, each other holding entries. Returns its entries (esize bytes each) and their number
static uint8_t *bktr_entries(const uint8_t *t, uint64_t size, uint32_t esize, uint32_t *count, uint64_t *end) {
    if (size < 0x8000) return NULL;
    uint32_t blocks = rd32(t + 4), n = 0;
    *end = rd64(t + 8);
    if (!blocks || 0x4000ull * (blocks + 1ull) > size) return NULL;
    uint8_t *out = malloc((size_t)blocks * 0x4000);
    for (uint32_t b = 0; b < blocks; b++) {
        const uint8_t *k = t + 0x4000ull * (b + 1);
        uint32_t c = rd32(k + 4);
        if ((uint64_t)c * esize > 0x3FF0) { free(out); return NULL; }
        memcpy(out + (size_t)n * esize, k + 16, (size_t)c * esize);
        n += c;
    }
    *count = n;
    return out;
}

// the update's tables: where its counters change (a plain NCA) and what comes from where
static bool rom_tables(Rom *m, ImportJob *job) {
    Src *u = m->src[1];
    if (!u) {
        m->seg = calloc(1, sizeof *m->seg), m->nseg = 1;
        m->size = m->src[0]->sec_end[m->src[0]->romfs] - m->src[0]->sec[m->src[0]->romfs];
        return true;
    }
    const uint8_t *f = fs_header(u, u->romfs);
    uint64_t ioff = rd64(f + 0x100), isize = rd64(f + 0x108), coff = rd64(f + 0x120), csize = rd64(f + 0x128), end;
    if (memcmp(f + 0x110, "BKTR", 4) || memcmp(f + 0x130, "BKTR", 4) || isize > (64u << 20) || csize > (64u << 20))
        return fail(job, "The update's format isn't supported.");
    uint32_t n = 0;
    uint8_t *it = malloc((size_t)isize + 1), *ct = malloc((size_t)csize + 1), *e = NULL;
    bool ok = false;
    // (an NCZ stream goes forward: the table that comes first is read first)
    for (int k = 0; k < 2; k++) {
        bool ind = (k == 0) == (ioff < coff);
        if (!src_read(u, u->sec[u->romfs] + (ind ? ioff : coff), ind ? it : ct, (size_t)(ind ? isize : csize), job)) goto out;
    }
    if (!u->nca.ncz) {
        e = bktr_entries(ct, csize, 0x10, &n, &end);
        if (!e || !n) { fail(job, "The update didn't decrypt: your prod.keys doesn't match it (or its ticket is wrong)."); goto out; }
        // the tables themselves keep the header's counter: the last entry puts it back
        u->ex = calloc(n + 1, sizeof *u->ex);
        for (uint32_t i = 0; i < n; i++) u->ex[i].off = u->sec[u->romfs] + rd64(e + i * 0x10), u->ex[i].gen = rd32(e + i * 0x10 + 12);
        u->ex[n].off = u->sec[u->romfs] + (ioff < coff ? ioff : coff), u->ex[n].gen = rd32(f + 0x140);
        u->nex = n + 1;
        free(e), e = NULL;
    }
    e = bktr_entries(it, isize, 0x14, &n, &end);
    if (!e || !n) { fail(job, "The update's data table isn't valid (wrong keys, or a damaged file)."); goto out; }
    m->seg = calloc(n, sizeof *m->seg), m->nseg = n, m->size = end;
    for (uint32_t i = 0; i < n; i++) {
        m->seg[i] = (Seg){rd64(e + i * 0x14), rd64(e + i * 0x14 + 8), rd32(e + i * 0x14 + 16) != 0};
        if (i ? m->seg[i].virt <= m->seg[i - 1].virt : m->seg[i].virt != 0) { fail(job, "The update's data table isn't valid."); goto out; }
    }
    fprintf(stderr, "[import] update: %u stretches, %llu bytes\n", n, (unsigned long long)end);
    ok = true;
out:
    free(it), free(ct), free(e);
    return ok;
}

typedef struct { Piece *p; size_t n, cap; } Pieces;

// the pieces that make up `len` bytes of the section at `off`, added to the base's and the update's lists
static bool rom_split(const Rom *m, uint64_t off, uint64_t len, uint64_t dst, uint32_t file, Pieces out[2], ImportJob *job) {
    if (off > m->size || len > m->size - off) return fail(job, "The game's file list isn't valid (is the update for this base game?).");
    uint32_t lo = 0, hi = m->nseg;
    while (hi - lo > 1) { uint32_t mid = (lo + hi) / 2; if (m->seg[mid].virt <= off) lo = mid; else hi = mid; }
    for (; len; lo++) {
        uint64_t end = lo + 1 < m->nseg ? m->seg[lo + 1].virt : m->size, take = end - off < len ? end - off : len;
        int w = m->seg[lo].patch ? 1 : 0;
        const Src *s = m->src[w];
        Pieces *q = &out[w];
        uint64_t at = s->sec[s->romfs] + m->seg[lo].phys + (off - m->seg[lo].virt);
        if (at + take > s->sec_end[s->romfs]) return fail(job, "The update doesn't belong to this base game.");
        if (q->n == q->cap) q->p = realloc(q->p, (q->cap = q->cap ? q->cap * 2 : 256) * sizeof *q->p);
        q->p[q->n++] = (Piece){at, take, dst, file};
        off += take, dst += take, len -= take;
    }
    return true;
}

static int piece_cmp(const void *a, const void *b) {
    uint64_t x = ((const Piece *)a)->src, y = ((const Piece *)b)->src;
    return x < y ? -1 : x > y;
}

typedef bool (*PutFn)(void *ctx, const Piece *p, uint64_t dst, const uint8_t *data, size_t n, ImportJob *job);

// reads the pieces from their source in the order they lie there, once, and hands each to put (stretches may overlap)
static bool gather(Src *s, Pieces *q, PutFn put, void *ctx, ImportJob *job) {
    if (!q->n) return true;
    qsort(q->p, q->n, sizeof *q->p, piece_cmp);
    uint8_t *buf = malloc(CHUNK);
    uint64_t pos = q->p[0].src;
    bool ok = true;
    for (size_t first = 0; ok;) {
        while (first < q->n && q->p[first].src + q->p[first].len <= pos) first++;
        if (first == q->n) break;
        if (q->p[first].src > pos) pos = q->p[first].src;
        uint64_t end = pos;
        for (size_t j = first; j < q->n && q->p[j].src < pos + CHUNK; j++)
            if (q->p[j].src + q->p[j].len > end) end = q->p[j].src + q->p[j].len;
        if (end > pos + CHUNK) end = pos + CHUNK;
        if (job->cancel) { ok = fail(job, "Import cancelled."); break; }
        if (!src_read(s, pos, buf, (size_t)(end - pos), job)) { ok = false; break; }
        for (size_t j = first; j < q->n && q->p[j].src < end && ok; j++) {
            const Piece *p = &q->p[j];
            uint64_t a = p->src > pos ? p->src : pos, b = p->src + p->len < end ? p->src + p->len : end;
            if (a < b) ok = put(ctx, p, p->dst + (a - p->src), buf + (a - pos), (size_t)(b - a), job);
        }
        pos = end;
    }
    free(buf);
    return ok;
}

static bool put_mem(void *ctx, const Piece *p, uint64_t dst, const uint8_t *data, size_t n, ImportJob *job) {
    (void)p, (void)job;
    memcpy((uint8_t *)ctx + dst, data, n);
    return true;
}

static bool rom_read(Rom *m, uint64_t off, void *buf, size_t n, ImportJob *job) {
    Pieces q[2] = {0};
    bool ok = rom_split(m, off, n, 0, 0, q, job);
    for (int w = 0; w < 2 && ok; w++) ok = gather(m->src[w], &q[w], put_mem, buf, job);
    free(q[0].p), free(q[1].p);
    return ok;
}

// ------------------------------------------------------------------ RomFS
typedef struct { char *path; uint64_t off, size; } RFile;

typedef struct { const uint8_t *dirs, *files; uint64_t dsz, fsz, data_off; RFile *out; size_t n, cap; bool bad; } Walk;

static void walk(Walk *w, uint32_t d, const char *path, int depth) {
    if (w->bad || depth > 64 || (uint64_t)d + 0x18 > w->dsz) { w->bad = true; return; }
    const uint8_t *e = w->dirs + d;
    for (uint32_t f = rd32(e + 12); f != 0xFFFFFFFF;) {
        if ((uint64_t)f + 0x20 > w->fsz) { w->bad = true; return; }
        const uint8_t *fe = w->files + f;
        uint32_t nl = rd32(fe + 0x1C);
        if ((uint64_t)f + 0x20 + nl > w->fsz) { w->bad = true; return; }
        if (w->n == w->cap) w->out = realloc(w->out, (w->cap = w->cap ? w->cap * 2 : 1024) * sizeof *w->out);
        size_t pl = strlen(path);
        char *p = malloc(pl + nl + 1);
        memcpy(p, path, pl), memcpy(p + pl, fe + 0x20, nl), p[pl + nl] = 0;
        if (strstr(p, "..") || w->n > 4000000) { free(p); w->bad = true; return; }
        w->out[w->n++] = (RFile){p, w->data_off + rd64(fe + 8), rd64(fe + 16)};
        f = rd32(fe + 4);
    }
    for (uint32_t c = rd32(e + 8); c != 0xFFFFFFFF;) {
        if ((uint64_t)c + 0x18 > w->dsz) { w->bad = true; return; }
        const uint8_t *ce = w->dirs + c;
        uint32_t nl = rd32(ce + 0x14);
        if ((uint64_t)c + 0x18 + nl > w->dsz || nl > 512) { w->bad = true; return; }
        char sub[2048];
        snprintf(sub, sizeof sub, "%s%.*s/", path, (int)nl, (const char *)ce + 0x18);
        walk(w, c, sub, depth + 1);
        c = rd32(ce + 4);
    }
}

// the RomFS's files from its header and tables; `base`: where the RomFS starts in the section (the last level of its hash tree)
// keep: NULL, or a file that gets the header and the tables (Folder)
static bool romfs_list(Rom *m, uint64_t base, bool may_be_empty, const char *keep, Walk *w, ImportJob *job) {
    uint8_t head[0x50];
    if (!rom_read(m, base, head, sizeof head, job)) return false;
    uint64_t dt_off = rd64(head + 0x18), dt_sz = rd64(head + 0x20), ft_off = rd64(head + 0x38), ft_sz = rd64(head + 0x40),
             data_off = rd64(head + 0x48);
    uint64_t lo = dt_off < ft_off ? dt_off : ft_off, hi = dt_off + dt_sz > ft_off + ft_sz ? dt_off + dt_sz : ft_off + ft_sz;
    if (rd64(head) != 0x50 || lo < 0x50 || hi <= lo || hi - lo > (256u << 20)) return fail(job, "The game's RomFS isn't valid (wrong keys, or an update for another base game?).");
    uint8_t *tbl = malloc((size_t)(hi - lo));
    if (!rom_read(m, base + lo, tbl, (size_t)(hi - lo), job)) { free(tbl); return false; }
    *w = (Walk){tbl + (dt_off - lo), tbl + (ft_off - lo), dt_sz, ft_sz, base + data_off};
    walk(w, 0, "", 0);
    if (keep) {
        uint64_t h[4] = {0x315F4D5245534142ull, base, lo, hi - lo};
        FILE *k = fopen(keep, "wb");
        bool ok = k && fwrite(h, sizeof h, 1, k) == 1 && fwrite(head, sizeof head, 1, k) == 1 && fwrite(tbl, (size_t)(hi - lo), 1, k) == 1;
        if (k && fclose(k)) ok = false;
        if (!ok) { free(tbl); return fail(job, "Not enough free space on the device."); }
    }
    free(tbl);
    w->dirs = w->files = NULL;
    if (w->bad || (!w->n && !may_be_empty)) return fail(job, "The game's file list isn't valid.");
    return true;
}

static void walk_free(Walk *w) {
    for (size_t i = 0; i < w->n; i++) free(w->out[i].path);
    free(w->out);
    memset(w, 0, sizeof *w);
}

// ---- the base game imported earlier, as its RomFS section: the files where their table puts them, the header and the tables (romfs.base), zeros between
struct Folder { const char *dir; uint64_t base, lo, len; uint8_t *meta; Walk w; int fd; size_t open; };

static int rfile_cmp(const void *a, const void *b) {
    const RFile *x = a, *y = b;
    return x->off != y->off ? (x->off < y->off ? -1 : 1) : x->size < y->size ? -1 : x->size > y->size;
}

static void folder_free(struct Folder *f) {
    if (f->fd >= 0) close(f->fd);
    free(f->meta);
    walk_free(&f->w);
    f->meta = NULL, f->fd = -1;
}

static bool folder_open(struct Folder *f, const char *dir, const char *meta, ImportJob *job) {
    memset(f, 0, sizeof *f);
    f->fd = -1, f->dir = dir;
    uint64_t h[4];
    FILE *k = fopen(meta, "rb");
    bool ok = k && fread(h, sizeof h, 1, k) == 1 && h[0] == 0x315F4D5245534142ull && h[3] <= (256u << 20);
    if (ok) {
        f->base = h[1], f->lo = h[2], f->len = h[3];
        f->meta = malloc(0x50 + (size_t)f->len);
        ok = fread(f->meta, 0x50 + (size_t)f->len, 1, k) == 1;
    }
    if (k) fclose(k);
    if (ok) {
        const uint8_t *q = f->meta;
        uint64_t d = rd64(q + 0x18), ds = rd64(q + 0x20), e = rd64(q + 0x38), es = rd64(q + 0x40), end = f->lo + f->len;
        ok = d >= f->lo && e >= f->lo && d <= end && e <= end && ds <= end - d && es <= end - e;
        if (ok) {
            f->w = (Walk){.dirs = q + 0x50 + (d - f->lo), .files = q + 0x50 + (e - f->lo), .dsz = ds, .fsz = es, .data_off = f->base + rd64(q + 0x48)};
            walk(&f->w, 0, "", 0);
            ok = !f->w.bad && f->w.n;
        }
    }
    if (!ok) return fail(job, "The imported base game can't take the update: choose the base game and the update together.");
    qsort(f->w.out, f->w.n, sizeof *f->w.out, rfile_cmp);
    for (size_t i = 0; i < f->w.n; i++) {  // all there, at their sizes
        char path[2048];
        struct stat st;
        snprintf(path, sizeof path, "%s/%s", dir, f->w.out[i].path);
        if (stat(path, &st) || (uint64_t)st.st_size != f->w.out[i].size) return fail(job, "The imported base game has changed (%s): choose the base game and the update together.", f->w.out[i].path);
    }
    return true;
}

static void overlay(uint64_t off, uint8_t *buf, size_t n, uint64_t at, const uint8_t *src, uint64_t len) {
    uint64_t a = at > off ? at : off, b = at + len < off + n ? at + len : off + n;
    if (a < b) memcpy(buf + (a - off), src + (a - at), (size_t)(b - a));
}

static bool folder_read(struct Folder *f, uint64_t off, uint8_t *buf, size_t n, ImportJob *job) {
    memset(buf, 0, n);
    overlay(off, buf, n, f->base, f->meta, 0x50);
    overlay(off, buf, n, f->base + f->lo, f->meta + 0x50, f->len);
    size_t lo = 0, hi = f->w.n;
    while (lo < hi) { size_t mid = (lo + hi) / 2; if (f->w.out[mid].off + f->w.out[mid].size <= off) lo = mid + 1; else hi = mid; }
    for (size_t i = lo; i < f->w.n && f->w.out[i].off < off + n; i++) {
        const RFile *r = &f->w.out[i];
        uint64_t a = r->off > off ? r->off : off, b = r->off + r->size < off + n ? r->off + r->size : off + n;
        if (a >= b) continue;
        if (f->fd < 0 || f->open != i) {
            char path[2048];
            if (f->fd >= 0) close(f->fd);
            snprintf(path, sizeof path, "%s/%s", f->dir, r->path);
            f->fd = open(path, O_RDONLY), f->open = i;
        }
        if (f->fd < 0 || !read_at(f->fd, a - r->off, buf + (a - off), (size_t)(b - a))) return bad_read(job);
    }
    return true;
}

typedef struct { const Walk *w; const char *out_dir; int fd; uint32_t file; } FileOut;

static bool put_file(void *ctx, const Piece *p, uint64_t dst, const uint8_t *data, size_t n, ImportJob *job) {
    FileOut *o = ctx;
    const char *name = o->w->out[p->file].path;
    if (o->fd < 0 || o->file != p->file) {
        char path[2048];
        if (o->fd >= 0) close(o->fd);
        snprintf(path, sizeof path, "%s/%s", o->out_dir, name);
        o->fd = open(path, O_WRONLY);
        o->file = p->file;
        if (o->fd < 0) return fail(job, "Couldn't write %s (%s).", name, strerror(errno));
    }
    for (size_t k = 0; k < n;) {
        ssize_t put = pwrite(o->fd, data + k, n - k, (off_t)(dst + k));
        if (put <= 0) return fail(job, errno == ENOSPC ? "Not enough free space on the device." : "Couldn't write %s (%s).", name, strerror(errno));
        k += (size_t)put;
    }
    job->done += (int64_t)n;
    return true;
}

static bool romfs_extract(Rom *m, const Walk *w, const char *out_dir, ImportJob *job) {  // out_dir: the folder the files go in
    mkdir(out_dir, 0755);
    uint64_t total = 0;
    for (size_t i = 0; i < w->n; i++) total += w->out[i].size;
    fprintf(stderr, "[import] romfs: %zu files, %llu bytes\n", w->n, (unsigned long long)total);
    struct statfs sf;
    if (!statfs(out_dir, &sf) && (uint64_t)sf.f_bavail * sf.f_bsize < total + (64u << 20))
        return fail(job, "Not enough free space: the game needs %.1f GB, the device has %.1f GB free.",
                    (double)(total + (64u << 20)) / 1e9, (double)((uint64_t)sf.f_bavail * sf.f_bsize) / 1e9);
    job->phase = "Unpacking the game data";
    job->done = 0, job->total = (int64_t)total;
    Pieces q[2] = {0};
    FileOut o = {w, out_dir, -1, 0};
    bool ok = true;
    for (size_t i = 0; i < w->n && ok; i++) {  // every file at its size first; its stretches are written in as they come
        char path[2048];
        snprintf(path, sizeof path, "%s/%s", out_dir, w->out[i].path);
        int fd = mkdirs(path) ? open(path, O_WRONLY | O_CREAT | O_TRUNC, 0644) : -1;
        if (fd < 0 || ftruncate(fd, (off_t)w->out[i].size)) ok = fail(job, "Couldn't write %s (%s).", w->out[i].path, strerror(errno));
        if (fd >= 0) close(fd);
        if (ok && w->out[i].size) ok = rom_split(m, w->out[i].off, w->out[i].size, 0, (uint32_t)i, q, job);
        if (job->cancel && ok) ok = fail(job, "Import cancelled.");
    }
    for (int k = 0; k < 2 && ok; k++) ok = gather(m->src[k], &q[k], put_file, &o, job);
    if (o.fd >= 0 && close(o.fd) && ok) ok = fail(job, "Not enough free space on the device.");
    free(q[0].p), free(q[1].p);
    return ok;
}

// ------------------------------------------------------------------ the import
bool import_game(const char *const *paths, int npaths, const char *keys_path, const char *out_dir, ImportJob *job) {
    enum { MAXF = 64, MAXD = 256 };
    job->has_update = job->did_game = false, job->dlc = 0;
    job->error[0] = 0;
    job->phase = "Opening the game file";
    job->done = job->total = 0;
    Keys keys = {0};
    if (!keys_path || !keys_load(&keys, keys_path)) { free(keys.text); return fail(job, "prod.keys not found: add your console's prod.keys too."); }
    uint8_t header_key[32];
    bool ok = false, any_nca = false, decrypted = false;
    uint64_t other_tid = 0;
    int fds[MAXF], nent[MAXF] = {0}, nf = 0;
    Entry *ents[MAXF] = {0};
    Src base = {0}, upd = {0}, *dlc = calloc(MAXD, sizeof *dlc);
    int dlc_index[MAXD], nd = 0;
    struct Folder folder = {.fd = -1};
    Rom rom = {0};
    Walk files = {0};
    if (!keys_get(keys.text, "header_key", header_key, 32)) { fail(job, "Your prod.keys has no header_key: dump the keys again with Lockpick."); goto out; }

    // the program NCAs of this title in the files picked: the base game's, and its update's
    for (int k = 0; k < npaths && nf < MAXF; k++) {
        int fd = open(paths[k], O_RDONLY);
        if (fd < 0) { fail(job, "Couldn't open the game file (%s). If it's in iCloud, download it first.", strerror(errno)); goto out; }
        int f = nf++;
        fds[f] = fd;
        nent[f] = container_list(fd, &ents[f]);
        if (nent[f] <= 0) { fail(job, "That isn't an NSP, NSZ, XCI or XCZ, or it's damaged."); goto out; }
        for (int i = 0; i < nent[f]; i++) {
            bool ncz = ends_with(ents[f][i].name, ".ncz");
            if (!ncz && !ends_with(ents[f][i].name, ".nca")) continue;
            any_nca = true;
            Nca c = {.off = ents[f][i].off, .size = ents[f][i].size, .ncz = ncz};
            if (c.size < 0x4000 || !read_at(fd, c.off, c.h, sizeof c.h)) continue;
            xts_decrypt(header_key, c.h, sizeof c.h, 0);
            if (memcmp(c.h + 0x200, "NCA3", 4)) continue;
            decrypted = true;
            uint64_t tid = rd64(c.h + 0x210);
            if ((c.h[0x205] == 4 || c.h[0x205] == 5) && tid > job->title_id + 0x1000 && tid <= job->title_id + 0x1000 + 2000) {  // a DLC's data
                int index = (int)(tid - job->title_id - 0x1000), k2 = 0;
                while (k2 < nd && dlc_index[k2] != index) k2++;
                if (k2 == nd && nd < MAXD) { dlc[nd].fd = fd, dlc[nd].ents = ents[f], dlc[nd].n = nent[f], dlc[nd].nca = c; dlc_index[nd++] = index; }
                continue;
            }
            if (c.h[0x205] != 0) { if (c.h[0x205] >= 4) other_tid = tid; continue; }  // (0: program)
            if ((tid & ~0x800ull) != job->title_id) { other_tid = tid; continue; }
            Src *s = is_patch(&c) ? &upd : &base;
            if (s->nca.size) continue;
            s->fd = fd, s->ents = ents[f], s->n = nent[f], s->nca = c;
        }
    }
    bool onto = !base.nca.size && upd.nca.size && job->base_romfs && job->base_meta && !access(job->base_meta, R_OK);  // the update onto the base game imported earlier
    if (!base.nca.size && !onto && (upd.nca.size || !nd)) {
        if (!any_nca) fail(job, "No game content in that file.");
        else if (!decrypted) fail(job, "The game didn't decrypt: header_key in your prod.keys doesn't match.");
        else if (upd.nca.size) fail(job, "That's only the update. Import the base game first, or choose both together.");
        else if (other_tid) fail(job, "That isn't %s (title %016llX; this app runs %016llX).", job->game_name ? job->game_name : "this game", (unsigned long long)other_tid, (unsigned long long)job->title_id);
        else fail(job, "No game in that file.");
        goto out;
    }
    for (int i = 0; i < nd; i++) if (!src_setup(&dlc[i], true, &keys, keys_path, job)) goto out;
    mkdir(out_dir, 0755);
    char path[2048];
    for (int i = 0; i < nd; i++) {
        Src *s = &dlc[i];
        Rom r = {.src = {s, NULL}};
        snprintf(path, sizeof path, "%s/aoc", out_dir);
        mkdir(path, 0755);
        snprintf(path, sizeof path, "%s/aoc/%d", out_dir, dlc_index[i]);
        job->phase = "Reading the DLC";
        bool good = rom_tables(&r, job) && romfs_list(&r, rd64(fs_header(s, s->romfs) + 0x8 + 0x10 + 5 * 0x18), true, NULL, &files, job) && romfs_extract(&r, &files, path, job);
        walk_free(&files);
        free(r.seg);
        src_close_reader(s);
        if (!good) goto out;
        job->dlc++;
        fprintf(stderr, "[import] DLC %d\n", dlc_index[i]);
    }
    if (!base.nca.size && !onto) { job->phase = "Done"; ok = true; goto out; }  // DLC only
    if (onto) {
        if (!folder_open(&folder, job->base_romfs, job->base_meta, job)) goto out;
        base.folder = &folder, base.romfs = 0, base.sec_end[0] = UINT64_MAX / 2;
    } else if (!src_setup(&base, false, &keys, keys_path, job)) goto out;
    if (upd.nca.size && !src_setup(&upd, false, &keys, keys_path, job)) goto out;
    rom.src[0] = &base, rom.src[1] = upd.nca.size ? &upd : NULL;
    Src *top = rom.src[1] ? &upd : &base;
    job->has_update = rom.src[1] != NULL;
    fprintf(stderr, "[import] base game%s%s%s\n", base.nca.ncz ? " (NCZ)" : "", rom.src[1] ? " and update" : "", rom.src[1] && upd.nca.ncz ? " (NCZ)" : "");

    // the code (an update's replaces the base game's), its build checked before the long part
    snprintf(path, sizeof path, "%s/exefs", out_dir);
    job->phase = "Reading the game";
    if (!exefs_extract(top, path, job)) goto out;
    if (job->check_exefs && !job->check_exefs(path, job->error, sizeof job->error)) {
        fprintf(stderr, "[import] %s\n", job->error);
        goto out;
    }
    // the data: the file list, then the files
    snprintf(path, sizeof path, "%s/romfs.base", out_dir);
    if (!rom_tables(&rom, job)) goto out;
    if (!romfs_list(&rom, rd64(fs_header(top, top->romfs) + 0x8 + 0x10 + 5 * 0x18), false, rom.src[1] ? NULL : path, &files, job)) goto out;
    snprintf(path, sizeof path, "%s/romfs", out_dir);
    if (!romfs_extract(&rom, &files, path, job)) goto out;
    job->did_game = true;
    job->phase = "Done";
    ok = true;
out:
    walk_free(&files);
    free(rom.seg);
    src_free(&base), src_free(&upd);
    for (int i = 0; i < nd; i++) src_free(&dlc[i]);
    free(dlc);
    folder_free(&folder);
    for (int f = 0; f < nf; f++) { close(fds[f]); if (nent[f] > 0) free(ents[f]); }
    free(keys.text);
    return ok;
}
