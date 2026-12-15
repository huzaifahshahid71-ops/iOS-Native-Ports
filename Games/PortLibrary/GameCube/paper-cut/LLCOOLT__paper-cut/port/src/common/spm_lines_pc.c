/* The Pixls' own words from the linked Super Paper Mario disc (port/include/port/spm_lines.h). Only message keys
 * are here; the text is read from the player's disc at run time. */
#include "port/spm_lines.h"

#include "port/spm.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define FILES 10
#define MAX_FILE (4u << 20)

static const char* const kFiles[FILES] = {"global", "machi", "stg1", "stg2", "stg3",
                                          "stg4",   "stg5",  "stg6", "stg7", "stg8"};
static const char* const kDirs[6][3] = {{"JP", "JA", NULL}, {"US", "UK", "EN"}, {"GE", "DE", NULL},
                                        {"FR", NULL, NULL}, {"SP", "ES", NULL}, {"IT", NULL, NULL}};

/* PIXL_* order (pixl.h): its kind in the disc's keys (in_fairy_<kind>), and its story lines */
static const char* const kKind[14] = {NULL,     NULL,  "throw", "bomb",   "slit", "hip",     "move",
                                      "turn",   "hammer", "mini", "counter", "dush", "sound", NULL};

static const char* const kThoreau[] = {"stg1_2_053", "stg1_2_053_01", "stg1_2_055", "stg1_2_055_02", "stg1_2_057",
                                       "stg1_2_058", "stg1_2_058_01", NULL};
static const char* const kBoomer[] = {"stg2_1_003", "stg2_1_004", "stg2_1_004_1", "stg2_1_004_2", "stg2_1_005",
                                      "stg2_1_007", "stg2_1_009", "stg2_1_011",   "stg2_1_013",   "stg2_1_015",
                                      "stg2_1_017", "stg2_1_019", "stg2_1_021",   "stg2_1_023",   NULL};
static const char* const kSlim[] = {"stg2_3_084_3_1", "stg2_3_084_3_2", "stg2_3_084_3_2_1", "stg2_3_084_4",
                                    "stg2_3_084_4_1", "stg2_3_084_5",   "stg2_3_084_6",     "stg2_3_084_8", NULL};
static const char* const kThudley[] = {"stg3_2_004", "stg3_2_005", "stg3_2_006", "stg3_2_007", "stg3_2_008",
                                       "stg3_2_009", "stg3_2_010", "stg3_2_011", "stg3_2_012", "stg3_2_013",
                                       "stg3_2_014", "stg3_2_016", NULL};
static const char* const kCarrie[] = {"stg3_4_073_0", "stg3_4_073_2", "stg3_4_073_3",  "stg3_4_073_5",
                                      "stg3_4_073_7", "stg3_4_073_9", "stg3_4_073_10", "stg3_4_073_12", NULL};
static const char* const kFleep[] = {"stg4_2_013", "stg4_2_015", "stg4_2_026", "stg4_2_027",
                                     "stg4_2_028", "stg4_2_030", "stg4_2_030_1", NULL};
static const char* const kCudge[] = {"stg5_2_043", "stg5_2_044", "stg5_2_046", "stg5_2_047", "stg5_2_048",
                                     "stg5_2_049", "stg5_2_050", "stg5_2_051", "stg5_2_053", NULL};
static const char* const kDottie[] = {"stg5_4_020",      "stg5_4_022", "stg5_4_024", "stg5_4_026",
                                      "stg5_4_028_0_01", "stg5_4_028_0_03", "stg5_4_028_0_05", "stg5_4_029",
                                      "stg5_4_030",      "stg5_4_032", NULL};
static const char* const kBarry[] = {"stg3_1_007",   "stg3_1_008",      "stg3_1_009",   "stg3_1_010",
                                     "stg3_1_011",   "stg3_1_012",      "stg3_1_012_1", "stg3_1_013",
                                     "stg3_1_014",   "stg3_1_015",      "stg3_1_015_1", "stg3_1_016",
                                     "stg3_1_017",   "stg3_1_018",      "stg3_1_019",   "stg3_1_020",
                                     "stg3_1_020_1", "stg3_1_020_1_01", "stg3_1_020_2", "stg3_1_020_3",
                                     "stg3_1_020_5", NULL};
static const char* const kDashell[] = {"mac_dungeon_008", "mac_dungeon_009", "mac_dungeon_010",
                                       "mac_dungeon_011", "mac_dungeon_012", "mac_dungeon_014", NULL};
static const char* const kPiccolo[] = {"mac_ura_09_000", "mac_ura_09_001", "mac_ura_09_002", "mac_ura_09_004",
                                       "mac_ura_09_006", NULL};
static const char* const* const kSpeech[14] = {NULL,   NULL,   kThoreau, kBoomer, kSlim,    kThudley, kCarrie,
                                               kFleep, kCudge, kDottie,  kBarry,  kDashell, kPiccolo, NULL};

static struct {
    char source[1100];
    int language;
    char* text[FILES];
    size_t size[FILES];
    signed char tried[FILES];
} sMsg;

static int sLastQuip[14] = {-1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1};

void portSpmLinesReset(void) {
    int i;
    for (i = 0; i < FILES; i++) {
        free(sMsg.text[i]);
    }
    memset(&sMsg, 0, sizeof(sMsg));
}

static char* loadFile(int f, int language, size_t* size) {
    char path[64];
    char* t = NULL;
    int i, n;
    for (i = 0; i < 3 && t == NULL && kDirs[language][i] != NULL; i++) {
        snprintf(path, sizeof(path), "/msg/%s/%s.txt", kDirs[language][i], kFiles[f]);
        t = (char*)portSpmLoad(path, MAX_FILE, size);
    }
    /* else the first language the disc has */
    n = portSpmFileCount();
    for (i = 0; i < n && t == NULL; i++) {
        const char* p = portSpmFilePath(i);
        const size_t len = strlen(p), want = strlen(kFiles[f]) + 5; /* "/<file>.txt" */
        if (strncmp(p, "/msg/", 5) == 0 && len > 5 + want && p[len - want] == '/' &&
            strncmp(p + len - want + 1, kFiles[f], want - 5) == 0 && strcmp(p + len - 4, ".txt") == 0) {
            t = (char*)portSpmLoad(p, MAX_FILE, size);
        }
    }
    return t;
}

static void ensure(int language) {
    if (strcmp(sMsg.source, portSpmSource()) != 0 || language != sMsg.language) {
        portSpmLinesReset();
        snprintf(sMsg.source, sizeof(sMsg.source), "%s", portSpmSource());
        sMsg.language = language;
    }
}

/* the file a key is in, by its name (others: global, then the rest) */
static int fileOf(const char* key) {
    if (strncmp(key, "stg", 3) == 0 && key[3] >= '1' && key[3] <= '8' && key[4] == '_') {
        return 2 + (key[3] - '1');
    }
    if (strncmp(key, "mac_", 4) == 0) {
        return 1;
    }
    return 0;
}

static const char* findIn(int f, const char* key) {
    size_t at = 0;
    const char* t;
    if (!sMsg.tried[f]) {
        sMsg.tried[f] = 1;
        sMsg.text[f] = loadFile(f, sMsg.language, &sMsg.size[f]);
    }
    t = sMsg.text[f];
    while (t != NULL && at < sMsg.size[f]) {
        const char* k = t + at;
        const char* v;
        size_t kl = 0, vl = 0;
        while (at + kl < sMsg.size[f] && k[kl] != '\0') {
            kl++;
        }
        if (at + kl + 1 >= sMsg.size[f]) {
            break;
        }
        v = k + kl + 1;
        while (at + kl + 1 + vl < sMsg.size[f] && v[vl] != '\0') {
            vl++;
        }
        if (at + kl + 1 + vl >= sMsg.size[f]) {
            break;
        }
        if (strcmp(k, key) == 0) {
            return v;
        }
        at += kl + 1 + vl + 1;
    }
    return NULL;
}

static const char* lookup(const char* key, int language) {
    const char* v;
    int f, first;
    if (key == NULL || !portSpmLinked()) {
        return NULL;
    }
    if (language < 0 || language >= 6) {
        language = 1;
    }
    ensure(language);
    first = fileOf(key);
    if ((v = findIn(first, key)) != NULL) {
        return v;
    }
    for (f = 0; f < FILES; f++) {
        if (f != first && (v = findIn(f, key)) != NULL) {
            return v;
        }
    }
    return NULL;
}

/* SPM's own window/menu tags, which TTYD's message window doesn't have */
static int spmOnlyTag(const char* tag, size_t len) {
    static const char* const kTags[] = {"fairy", "fairy2", "system", "keyyon", "dkey", "select", "icon", NULL};
    int i;
    size_t n = 0;
    while (n < len && tag[n] != ' ' && tag[n] != '>') {
        n++;
    }
    if (n > 0 && tag[0] == '/') {
        tag++;
        n--;
    }
    for (i = 0; kTags[i] != NULL; i++) {
        if (strlen(kTags[i]) == n && strncmp(tag, kTags[i], n) == 0) {
            return 1;
        }
    }
    return 0;
}

static int render(const char* v, int mode, char* out, unsigned outSize) {
    unsigned o = 0;
    const char* p = v;
    if (v == NULL || out == NULL || outSize == 0) {
        return 0;
    }
    while (*p != '\0' && o + 1 < outSize) {
        if (*p == '<' && mode != PORT_SPM_TEXT_RAW) {
            const char* e = strchr(p, '>');
            if (e != NULL) {
                const size_t len = (size_t)(e - p - 1);
                int keep = mode == PORT_SPM_TEXT_GAME && !spmOnlyTag(p + 1, len);
                if (mode == PORT_SPM_TEXT_PLAIN && len == 1 && p[1] == 'p' && o > 0 && o + 1 < outSize &&
                    out[o - 1] == '\n') {
                    out[o++] = '\n'; /* (a page: a blank line) */
                }
                if (keep) {
                    while (p <= e && o + 1 < outSize) {
                        out[o++] = *p++;
                    }
                } else {
                    p = e + 1;
                    if (*p == '\n' && (o == 0 || out[o - 1] == '\n')) {
                        p++; /* (a tag alone on its line leaves no empty line) */
                    }
                }
                continue;
            }
        }
        out[o++] = *p++;
    }
    while (mode == PORT_SPM_TEXT_PLAIN && o > 0 && (out[o - 1] == '\n' || out[o - 1] == ' ')) {
        o--;
    }
    out[o] = '\0';
    return 1;
}

int portSpmMsg(const char* key, int language, int mode, char* out, unsigned outSize) {
    return render(lookup(key, language), mode, out, outSize);
}

static int count(const char* const* list) {
    int n = 0;
    while (list != NULL && list[n] != NULL) {
        n++;
    }
    return n;
}

static const char* keyOf(int which, int kind, int i, char* buf, unsigned size) {
    if (which < 1 || which > 13) {
        return NULL;
    }
    if (kind == PORT_SPM_LINE_SPEECH) {
        return i >= 0 && i < count(kSpeech[which]) ? kSpeech[which][i] : NULL;
    }
    if (i != 0) {
        return NULL;
    }
    if (kKind[which] == NULL) { /* Tippi (and Tiptron, her replica): the name only, from the enemy list's */
        return NULL;
    }
    snprintf(buf, size, "%s_fairy_%s",
             kind == PORT_SPM_LINE_NAME ? "in" : kind == PORT_SPM_LINE_HELP ? "msg" : "anna", kKind[which]);
    return buf;
}

int portSpmPixlLineCount(int which, int kind, int language) {
    char buf[48];
    int i, n = 0;
    if (!portSpmLinked()) {
        return 0;
    }
    if (kind == PORT_SPM_LINE_SPEECH) {
        return which >= 1 && which <= 13 ? count(kSpeech[which]) : 0;
    }
    for (i = 0; i < 1; i++) {
        const char* k = keyOf(which, kind, i, buf, sizeof(buf));
        n += k != NULL && lookup(k, language) != NULL;
    }
    return n;
}

int portSpmPixlLine(int which, int kind, int i, int language, int mode, char* out, unsigned outSize,
                    const char** keyOut) {
    static char sKey[48];
    const char* k = keyOf(which, kind, i, sKey, sizeof(sKey));
    if (keyOut != NULL) {
        *keyOut = k;
    }
    return k != NULL && render(lookup(k, language), mode, out, outSize);
}

int portSpmPixlQuip(int which, int language, int mode, char* out, unsigned outSize) {
    int n, i;
    if (which < 1 || which > 13 || (n = count(kSpeech[which])) == 0) {
        return 0;
    }
    i = rand() % n;
    if (n > 1 && i == sLastQuip[which]) {
        i = (i + 1) % n;
    }
    sLastQuip[which] = i;
    return render(lookup(kSpeech[which][i], language), mode, out, outSize);
}

int portSpmTippiTattle(const char* enemyName, int language, int mode, char* out, unsigned outSize) {
    size_t at = 0;
    const char* t;
    if (enemyName == NULL || enemyName[0] == ' ' || lookup("ename_000", language) == NULL) {
        return 0; /* (lookup reads global.txt: SPM's enemy names, ename_NNN, are there) */
    }
    /* one pass over global.txt for an ename_NNN of that name, then its anna_ehelp_NNN */
    t = sMsg.text[0];
    while (t != NULL && at < sMsg.size[0]) {
        const char* k = t + at;
        const char* v;
        size_t kl = strnlen(k, sMsg.size[0] - at), vl;
        if (at + kl + 1 >= sMsg.size[0]) {
            break;
        }
        v = k + kl + 1;
        vl = strnlen(v, sMsg.size[0] - at - kl - 1);
        if (at + kl + 1 + vl >= sMsg.size[0]) {
            break;
        }
        if (strncmp(k, "ename_", 6) == 0 && kl < 20 && strcmp(v, enemyName) == 0) {
            char key[32];
            snprintf(key, sizeof(key), "anna_ehelp_%s", k + 6);
            if (render(lookup(key, language), mode, out, outSize)) {
                return 1;
            }
        }
        at += kl + 1 + vl + 1;
    }
    return 0;
}
