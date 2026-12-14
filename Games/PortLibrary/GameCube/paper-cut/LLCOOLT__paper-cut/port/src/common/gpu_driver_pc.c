/* A GPU driver of the player's own: the package's meta.json, the state file and the start's decision
 * (port/include/port/gpu_driver.h). Plain C, no SDL or Android: tests/port/gpu_driver_test.c. */
#include "port/gpu_driver.h"

#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static void copyText(char* out, size_t size, const char* text, size_t len) {
    if (size == 0) {
        return;
    }
    if (len >= size) {
        len = size - 1;
    }
    memcpy(out, text, len);
    out[len] = '\0';
}

static void say(char* why, size_t size, const char* text) {
    if (why != NULL && size > 0) {
        copyText(why, size, text, strlen(text));
    }
}

/* --- meta.json: the top level's strings and numbers (nested objects and arrays are skipped) --- */

static const char* skipSpace(const char* p, const char* end) {
    while (p < end && (*p == ' ' || *p == '\t' || *p == '\r' || *p == '\n')) {
        p++;
    }
    return p;
}

/* a JSON string at p (its opening quote) into out (UTF-8 kept; \uXXXX below 0x80 as itself, others as '?'):
 * past its closing quote, or NULL */
static const char* readString(const char* p, const char* end, char* out, size_t size) {
    size_t n = 0;
    if (p >= end || *p != '"') {
        return NULL;
    }
    p++;
    while (p < end && *p != '"') {
        char c = *p++;
        if ((unsigned char)c < 0x20) {
            return NULL;
        }
        if (c == '\\') {
            if (p >= end) {
                return NULL;
            }
            c = *p++;
            switch (c) {
            case 'n': c = '\n'; break;
            case 't': c = '\t'; break;
            case 'r': c = '\r'; break;
            case 'b': c = '\b'; break;
            case 'f': c = '\f'; break;
            case 'u': {
                unsigned v = 0;
                int k;
                if (end - p < 4) {
                    return NULL;
                }
                for (k = 0; k < 4; k++) {
                    const char h = p[k];
                    v <<= 4;
                    if (h >= '0' && h <= '9') {
                        v |= (unsigned)(h - '0');
                    } else if (h >= 'a' && h <= 'f') {
                        v |= (unsigned)(h - 'a' + 10);
                    } else if (h >= 'A' && h <= 'F') {
                        v |= (unsigned)(h - 'A' + 10);
                    } else {
                        return NULL;
                    }
                }
                p += 4;
                c = v >= 0x20 && v < 0x80 ? (char)v : '?';
                break;
            }
            default: break; /* \" \\ \/ as themselves */
            }
        }
        if (out != NULL && n + 1 < size) {
            out[n++] = c;
        }
    }
    if (p >= end) {
        return NULL;
    }
    if (out != NULL && size > 0) {
        out[n] = '\0';
    }
    return p + 1;
}

/* past one JSON value at p (string, number, literal, object or array), or NULL */
static const char* skipValue(const char* p, const char* end) {
    p = skipSpace(p, end);
    if (p >= end) {
        return NULL;
    }
    if (*p == '"') {
        return readString(p, end, NULL, 0);
    }
    if (*p == '{' || *p == '[') {
        int depth = 0;
        while (p < end) {
            if (*p == '"') {
                p = readString(p, end, NULL, 0);
                if (p == NULL) {
                    return NULL;
                }
                continue;
            }
            if (*p == '{' || *p == '[') {
                depth++;
            } else if (*p == '}' || *p == ']') {
                if (--depth == 0) {
                    return p + 1;
                }
            }
            p++;
        }
        return NULL;
    }
    while (p < end && *p != ',' && *p != '}' && *p != ']' && *p != ' ' && *p != '\t' && *p != '\r' && *p != '\n') {
        p++;
    }
    return p;
}

int portGpuDriverLibraryNameOk(const char* name) {
    size_t n, i;
    if (name == NULL) {
        return 0;
    }
    n = strlen(name);
    if (n < 4 || n > 120 || strcmp(name + n - 3, ".so") != 0 || name[0] == '.') {
        return 0;
    }
    for (i = 0; i < n; i++) {
        const unsigned char c = (unsigned char)name[i];
        if (c < 0x20 || c == 0x7f || c == '/' || c == '\\' || c == ':') {
            return 0;
        }
    }
    return strstr(name, "..") == NULL;
}

int portGpuDriverParseMeta(const char* json, size_t len, PortGpuDriverMeta* out, char* why, size_t whySize) {
    const char* p = json;
    const char* end = json + len;
    char packageVersion[64] = "";
    memset(out, 0, sizeof(*out));
    if (json == NULL) {
        say(why, whySize, "The package has no meta.json.");
        return 0;
    }
    if (len >= 3 && (unsigned char)p[0] == 0xef && (unsigned char)p[1] == 0xbb && (unsigned char)p[2] == 0xbf) {
        p += 3; /* a UTF-8 byte order mark */
    }
    p = skipSpace(p, end);
    if (p >= end || *p != '{') {
        say(why, whySize, "The package's meta.json can't be read.");
        return 0;
    }
    p++;
    for (;;) {
        char key[32];
        p = skipSpace(p, end);
        if (p < end && *p == '}') {
            break;
        }
        p = readString(p, end, key, sizeof(key));
        if (p == NULL) {
            say(why, whySize, "The package's meta.json can't be read.");
            return 0;
        }
        p = skipSpace(p, end);
        if (p >= end || *p != ':') {
            say(why, whySize, "The package's meta.json can't be read.");
            return 0;
        }
        p = skipSpace(p + 1, end);
        {
            char* field = NULL;
            size_t size = 0;
            if (strcmp(key, "name") == 0) {
                field = out->name, size = sizeof(out->name);
            } else if (strcmp(key, "driverVersion") == 0) {
                field = out->version, size = sizeof(out->version);
            } else if (strcmp(key, "packageVersion") == 0) {
                field = packageVersion, size = sizeof(packageVersion);
            } else if (strcmp(key, "vendor") == 0) {
                field = out->vendor, size = sizeof(out->vendor);
            } else if (strcmp(key, "author") == 0) {
                field = out->author, size = sizeof(out->author);
            } else if (strcmp(key, "description") == 0) {
                field = out->description, size = sizeof(out->description);
            } else if (strcmp(key, "libraryName") == 0) {
                field = out->library, size = sizeof(out->library);
            }
            if (field != NULL && p < end && *p == '"') {
                p = readString(p, end, field, size);
            } else if (field != NULL && p < end && (isdigit((unsigned char)*p) || *p == '-')) {
                /* a number where text was expected (packageVersion: 1): kept as its text */
                const char* q = skipValue(p, end);
                if (q == NULL) {
                    say(why, whySize, "The package's meta.json can't be read.");
                    return 0;
                }
                copyText(field, size, p, (size_t)(q - p));
                p = q;
            } else if (strcmp(key, "minApi") == 0 && p < end && isdigit((unsigned char)*p)) {
                out->minApi = atoi(p);
                p = skipValue(p, end);
            } else {
                p = skipValue(p, end);
            }
            if (p == NULL) {
                say(why, whySize, "The package's meta.json can't be read.");
                return 0;
            }
        }
        p = skipSpace(p, end);
        if (p < end && *p == ',') {
            p++;
            continue;
        }
        if (p < end && *p == '}') {
            break;
        }
        say(why, whySize, "The package's meta.json can't be read.");
        return 0;
    }
    if (out->version[0] == '\0') {
        copyText(out->version, sizeof(out->version), packageVersion, strlen(packageVersion));
    }
    if (out->name[0] == '\0') {
        say(why, whySize, "The package's meta.json has no name: it isn't a driver package.");
        return 0;
    }
    if (out->library[0] == '\0') {
        say(why, whySize, "The package's meta.json names no driver library (libraryName).");
        return 0;
    }
    if (!portGpuDriverLibraryNameOk(out->library)) {
        say(why, whySize, "The package's driver library must be a plain .so file name.");
        return 0;
    }
    return 1;
}

void portGpuDriverSlug(const PortGpuDriverMeta* meta, char* out, size_t size) {
    size_t n = 0;
    int dash = 0;
    const char* parts[2];
    int k;
    if (size == 0) {
        return;
    }
    parts[0] = meta->name;
    parts[1] = meta->version;
    for (k = 0; k < 2; k++) {
        const char* s = parts[k];
        if (k == 1 && s[0] != '\0' && n > 0) {
            dash = 1;
        }
        for (; *s != '\0'; s++) {
            const unsigned char c = (unsigned char)*s;
            if (isalnum(c) && c < 0x80) {
                if (dash && n > 0 && n + 1 < size) {
                    out[n++] = '-';
                }
                dash = 0;
                if (n + 1 < size) {
                    out[n++] = (char)tolower(c);
                }
            } else {
                dash = 1;
            }
        }
    }
    if (n == 0) {
        copyText(out, size, "driver", 6);
        return;
    }
    while (n > 0 && out[n - 1] == '-') {
        n--;
    }
    out[n] = '\0';
}

void portGpuDriverLabel(const PortGpuDriverMeta* meta, char* out, size_t size) {
    if (meta->version[0] != '\0') {
        snprintf(out, size, "%s (%s)", meta->name, meta->version);
    } else {
        snprintf(out, size, "%s", meta->name);
    }
}

/* --- state.txt --- */

void portGpuDriverStateInit(PortGpuDriverState* st) {
    memset(st, 0, sizeof(*st));
}

static int idOk(const char* id) {
    /* a package folder's name (portGpuDriverSlug's, maybe with "-2"): nothing that leaves the folder */
    size_t i, n = strlen(id);
    if (n == 0 || n >= 96) {
        return 0;
    }
    for (i = 0; i < n; i++) {
        const unsigned char c = (unsigned char)id[i];
        if (!(isalnum(c) && c < 0x80) && c != '-') {
            return 0;
        }
    }
    return 1;
}

void portGpuDriverStateParse(const char* text, PortGpuDriverState* st) {
    const char* p = text;
    portGpuDriverStateInit(st);
    while (p != NULL && *p != '\0') {
        const char* eol = strchr(p, '\n');
        size_t len = eol != NULL ? (size_t)(eol - p) : strlen(p);
        char line[160];
        copyText(line, sizeof(line), p, len);
        line[strcspn(line, "\r")] = '\0';
        if (strncmp(line, "selected=", 9) == 0 && idOk(line + 9)) {
            copyText(st->selected, sizeof(st->selected), line + 9, strlen(line + 9));
        } else if (strncmp(line, "starting=", 9) == 0 && idOk(line + 9)) {
            copyText(st->starting, sizeof(st->starting), line + 9, strlen(line + 9));
        } else if (strncmp(line, "failed=", 7) == 0 && idOk(line + 7)) {
            portGpuDriverStateMarkFailed(st, line + 7);
        }
        p = eol != NULL ? eol + 1 : NULL;
    }
}

size_t portGpuDriverStateWrite(const PortGpuDriverState* st, char* out, size_t size) {
    size_t n = 0;
    int k, w;
    w = snprintf(out, size,
                 "# Paper Cut's GPU driver (Settings > Graphics > GPU driver). Deleting this file goes back to the\n"
                 "# system driver.\n");
    if (w < 0 || (size_t)w >= size) {
        return 0;
    }
    n = (size_t)w;
    if (st->selected[0] != '\0') {
        w = snprintf(out + n, size - n, "selected=%s\n", st->selected);
        if (w < 0 || (size_t)w >= size - n) {
            return 0;
        }
        n += (size_t)w;
    }
    for (k = 0; k < st->failedCount; k++) {
        w = snprintf(out + n, size - n, "failed=%s\n", st->failed[k]);
        if (w < 0 || (size_t)w >= size - n) {
            return 0;
        }
        n += (size_t)w;
    }
    if (st->starting[0] != '\0') {
        w = snprintf(out + n, size - n, "starting=%s\n", st->starting);
        if (w < 0 || (size_t)w >= size - n) {
            return 0;
        }
        n += (size_t)w;
    }
    return n;
}

int portGpuDriverStateFailed(const PortGpuDriverState* st, const char* id) {
    int k;
    for (k = 0; k < st->failedCount; k++) {
        if (strcmp(st->failed[k], id) == 0) {
            return 1;
        }
    }
    return 0;
}

void portGpuDriverStateMarkFailed(PortGpuDriverState* st, const char* id) {
    if (id[0] == '\0' || portGpuDriverStateFailed(st, id)) {
        return;
    }
    if (st->failedCount == PORT_GPU_DRIVER_MAX_FAILED) { /* the oldest goes */
        memmove(st->failed[0], st->failed[1], sizeof(st->failed[0]) * (PORT_GPU_DRIVER_MAX_FAILED - 1));
        st->failedCount--;
    }
    copyText(st->failed[st->failedCount], sizeof(st->failed[0]), id, strlen(id));
    st->failedCount++;
}

static void unfail(PortGpuDriverState* st, const char* id) {
    int k;
    for (k = 0; k < st->failedCount; k++) {
        if (strcmp(st->failed[k], id) == 0) {
            memmove(st->failed[k], st->failed[k + 1], sizeof(st->failed[0]) * (size_t)(st->failedCount - k - 1));
            st->failedCount--;
            return;
        }
    }
}

void portGpuDriverStateSelect(PortGpuDriverState* st, const char* id) {
    copyText(st->selected, sizeof(st->selected), id, strlen(id));
    unfail(st, id);
}

void portGpuDriverStateForget(PortGpuDriverState* st, const char* id) {
    if (strcmp(st->selected, id) == 0) {
        st->selected[0] = '\0';
    }
    if (strcmp(st->starting, id) == 0) {
        st->starting[0] = '\0';
    }
    unfail(st, id);
}

int portGpuDriverDecide(PortGpuDriverState* st, const PortGpuDriverGates* g, char* crashed, size_t crashedSize,
                        int* reason) {
    int why = PORT_GPU_DRIVER_WHY_PICKED;
    if (crashed != NULL && crashedSize > 0) {
        crashed[0] = '\0';
    }
    if (st->starting[0] != '\0') {
        /* the last run ended while this one started (a crash in the driver, or a hang the player ended) */
        portGpuDriverStateMarkFailed(st, st->starting);
        if (crashed != NULL) {
            copyText(crashed, crashedSize, st->starting, strlen(st->starting));
        }
        st->starting[0] = '\0';
    }
    if (st->selected[0] == '\0') {
        why = PORT_GPU_DRIVER_WHY_PICKED;
    } else if (!g->labOn) {
        why = PORT_GPU_DRIVER_WHY_LAB_OFF;
    } else if (portGpuDriverStateFailed(st, st->selected)) {
        why = PORT_GPU_DRIVER_WHY_FAILED_BEFORE;
    } else if (!g->adreno) {
        why = PORT_GPU_DRIVER_WHY_NOT_ADRENO;
    } else if (!g->vulkan) {
        why = PORT_GPU_DRIVER_WHY_NOT_VULKAN;
    } else if (g->safe) {
        why = PORT_GPU_DRIVER_WHY_SAFE;
    } else if (!g->packagePresent) {
        why = PORT_GPU_DRIVER_WHY_MISSING;
    } else {
        if (reason != NULL) {
            *reason = PORT_GPU_DRIVER_WHY_PICKED;
        }
        copyText(st->starting, sizeof(st->starting), st->selected, strlen(st->selected));
        return PORT_GPU_DRIVER_USE_CUSTOM;
    }
    if (reason != NULL) {
        *reason = why;
    }
    return PORT_GPU_DRIVER_USE_SYSTEM;
}

void portGpuDriverStartFailed(PortGpuDriverState* st) {
    if (st->starting[0] != '\0') {
        portGpuDriverStateMarkFailed(st, st->starting);
    } else if (st->selected[0] != '\0') {
        portGpuDriverStateMarkFailed(st, st->selected);
    }
    st->starting[0] = '\0';
}

void portGpuDriverStartDone(PortGpuDriverState* st) {
    st->starting[0] = '\0';
}

/* --- Get drivers...: the projects listed and what may be downloaded from them --- */

/* Community Turnip builds: K11MCH1's (the most widely used) and MrPurple666's. (whitebelyash's freedreno_turnip-CI is now AdrenoToolsDrivers, which its own
 * description calls highly unstable: left out.) */
static const char* const kRepos[PORT_GPU_DRIVER_REPO_COUNT] = {
    "K11MCH1/AdrenoToolsDrivers",
    "MrPurple666/purple-turnip",
};

const char* portGpuDriverRepo(int i) {
    return i >= 0 && i < PORT_GPU_DRIVER_REPO_COUNT ? kRepos[i] : NULL;
}

int portGpuDriverRepoAllowed(const char* repo) {
    int i;
    for (i = 0; repo != NULL && i < PORT_GPU_DRIVER_REPO_COUNT; i++) {
        if (strcmp(repo, kRepos[i]) == 0) {
            return 1;
        }
    }
    return 0;
}

static int containsNoCase(const char* text, const char* word) {
    const size_t n = strlen(word);
    for (; *text != '\0'; text++) {
        size_t i = 0;
        while (i < n && text[i] != '\0' && tolower((unsigned char)text[i]) == word[i]) {
            i++;
        }
        if (i == n) {
            return 1;
        }
    }
    return 0;
}

int portGpuDriverOfferOk(const char* repo, const char* assetName, const char* url, unsigned long long size) {
    char prefix[160];
    size_t n, i;
    if (!portGpuDriverRepoAllowed(repo) || assetName == NULL || url == NULL || size == 0 ||
        size > PORT_GPU_DRIVER_MAX_DOWNLOAD) {
        return 0;
    }
    n = strlen(assetName);
    if (n < 5 || n > 120 || assetName[0] == '.' || strstr(assetName, "..") != NULL ||
        (strcmp(assetName + n - 4, ".zip") != 0 && strcmp(assetName + n - 4, ".ZIP") != 0) ||
        !containsNoCase(assetName, "turnip")) {
        return 0;
    }
    for (i = 0; i < n; i++) {
        const unsigned char c = (unsigned char)assetName[i];
        if (c < 0x20 || c == 0x7f || c == '/' || c == '\\' || c == ':') {
            return 0;
        }
    }
    snprintf(prefix, sizeof(prefix), "https://github.com/%s/releases/download/", repo);
    if (strncmp(url, prefix, strlen(prefix)) != 0 || strlen(url) > 400 || strstr(url, "..") != NULL) {
        return 0;
    }
    for (i = 0; url[i] != '\0'; i++) {
        const unsigned char c = (unsigned char)url[i];
        if (c <= 0x20 || c >= 0x7f || c == '"' || c == '\'' || c == '\\' || c == '`') {
            return 0;
        }
    }
    return 1;
}
