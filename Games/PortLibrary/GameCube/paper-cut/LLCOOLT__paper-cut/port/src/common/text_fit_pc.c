/* Tests: the port's text measured against its boxes (port/include/port/text_fit.h). */
#include "port/file_pc.h"
#include "port/text_fit.h"
#include "port/tr.h"
#include "manager/fontmgr.h"
#include "driver/msgdrv.h" /* _ismbblead, msgIconStr2ID */
#include "driver/icondrv.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static int sOn = -1;
static FILE* sFile;
static char sScreen[96] = "?";

#define SEEN 16384
static unsigned sSeen[SEEN]; /* hashes of the lines written (0: free) */

/* the translations seen: shown -> english, by the shown text's hash */
#define KEYS 8192
static struct {
    unsigned h;
    const char* shown;
    const char* english;
} sKeys[KEYS];

static unsigned hash(unsigned h, const char* s) {
    for (; s != NULL && *s != '\0'; s++) {
        h = (h ^ (unsigned char)*s) * 16777619u;
    }
    return h;
}

int portTextFitOn(void) {
    if (sOn < 0) {
        const char* path = getenv("TTYD_TEXT_FIT");
        sOn = path != NULL && path[0] != '\0';
        if (sOn) {
            sFile = portFopen(path, "ab");
            sOn = sFile != NULL;
            if (sOn) {
                printf("[fit] text fit log: %s\n", path);
            }
        }
    }
    return sOn;
}

void portTextFitScreen(const char* screen) {
    if (portTextFitOn() && screen != NULL) {
        snprintf(sScreen, sizeof(sScreen), "%s", screen);
    }
}

void portTextFitKey(const char* english, const char* shown) {
    unsigned h, i;
    if (!portTextFitOn() || english == NULL || shown == NULL) {
        return;
    }
    h = hash(2166136261u, shown) | 1u;
    for (i = 0; i < KEYS; i++) {
        const unsigned k = (h + i) & (KEYS - 1);
        if (sKeys[k].h == 0) {
            sKeys[k].h = h;
            sKeys[k].shown = shown;
            sKeys[k].english = english;
            return;
        }
        if (sKeys[k].h == h && strcmp(sKeys[k].shown, shown) == 0) {
            return;
        }
    }
}

/* the English text drawn's came from: the whole of it, else a translation its first line is in */
static const char* keyOf(const char* text) {
    const unsigned h = hash(2166136261u, text) | 1u;
    char first[25];
    size_t n = 0;
    unsigned i;
    for (i = 0; i < KEYS; i++) {
        const unsigned k = (h + i) & (KEYS - 1);
        if (sKeys[k].h == 0) {
            break;
        }
        if (sKeys[k].h == h && strcmp(sKeys[k].shown, text) == 0) {
            return sKeys[k].english;
        }
    }
    while (text[n] != '\0' && text[n] != '\n' && n < sizeof(first) - 1) {
        first[n] = text[n];
        n++;
    }
    first[n] = '\0';
    if (n < 4) {
        return "?";
    }
    for (i = 0; i < KEYS; i++) {
        if (sKeys[i].h != 0 && strstr(sKeys[i].shown, first) != NULL) {
            return sKeys[i].english;
        }
    }
    return "?";
}

static const char* langCode(void) {
#ifdef TTYD_BACKEND_AURORA
    static const char* const kCodes[] = {"en", "de", "fr", "es", "it", "ja", "pt-br", "ru", "pl", "nl", "zh-hans", "ko"};
    const int l = portTrLanguage();
    return l >= 0 && l < (int)(sizeof(kCodes) / sizeof(kCodes[0])) ? kCodes[l] : "pack";
#else
    return "en";
#endif
}

/* tabs and breaks shown as spaces and "|", so a line is a line */
static void put(const char* s) {
    for (; *s != '\0'; s++) {
        fputc(*s == '\t' ? ' ' : *s == '\n' ? '|' : *s, sFile);
    }
}

static void line(const char* kind, const char* where, const char* text, float width, float room) {
    unsigned h = hash(hash(hash(2166136261u, kind), where), text), i;
    h = hash(h, sScreen) | 1u;
    for (i = 0; i < SEEN; i++) {
        const unsigned k = (h + i) & (SEEN - 1);
        if (sSeen[k] == h) {
            return; /* written already */
        }
        if (sSeen[k] == 0) {
            sSeen[k] = h;
            break;
        }
    }
    fprintf(sFile, "%s\t%s\t%s\t", kind, langCode(), PORT_GAME_ID);
    put(sScreen);
    fprintf(sFile, "\t%s\t%.2f\t%.0f\t%.0f\t", where, width > 0.0f ? room / width : 0.0f, width, room);
    put(keyOf(text));
    fputc('\t', sFile);
    put(text);
    fputc('\n', sFile);
    fflush(sFile);
}

void portTextFit(const char* where, const char* text, float width, float room, int shrunk) {
    if (!portTextFitOn() || text == NULL || text[0] == '\0' || width <= room + 0.5f) {
        return;
    }
    if (shrunk && room / width >= 0.8f) {
        return; /* a little narrower: as meant */
    }
    line(shrunk ? "squeeze" : "over", where, text, width, room);
}

void portTextFitMsgIcon(const char* name, float scale, int ofsX, int ofsY, int advance) {
    static unsigned sDone[64];
    char tag[96];
    unsigned h, i;
    u16 w = 0, hgt = 0, rw = 0, rh = 0;
    float up, right;
    int ok;
    if (!portTextFitOn() || name == NULL ||
        (strncmp(name, "PAD_", 4) != 0 && strncmp(name, "BUTTON_", 7) != 0 && strncmp(name, "STICK", 5) != 0 &&
         strncmp(name, "ANM_PAD", 7) != 0 && strcmp(name, "AC_ON") != 0)) {
        return; /* (the buttons: a picture of anything else is placed as its text wants) */
    }
    snprintf(tag, sizeof(tag), "<icon %s %.2f %d %d %d>", name, scale, ofsX, ofsY, advance);
    h = hash(2166136261u, tag) | 1u;
    for (i = 0; i < 64 && sDone[i] != 0 && sDone[i] != h; i++) {
    }
    if (i >= 64 || sDone[i] == h) {
        return;
    }
    sDone[i] = h;
    iconGetWidthHight(&w, &hgt, msgIconStr2ID(name));
    iconGetWidthHight(&rw, &rh, msgIconStr2ID("PAD_X_ON"));
    if (rh == 0 || hgt == 0) {
        return;
    }
    /* (msgdrv.c: the picture's corner at the pen + half its width + x, its line's top - its height + y, y up) */
    up = ((float)ofsY - hgt * scale) - (35.0f - rh * 0.5f);
    right = (0.5f * w * scale + (float)ofsX) - (0.5f * rw * 0.5f - 20.0f);
    ok = up >= -12.0f && up <= 12.0f && right >= -12.0f && right <= 12.0f;
    printf("[fit] msg icon %s: %.0f up and %.0f right of the game's own bubble X: %s\n", tag, up, right,
           ok ? "inline" : "OFF ITS LINE");
    fflush(stdout);
    if (!ok) {
        line("icon", "msgdrv", tag, up < 0.0f ? -up : up, 12.0f);
    }
}

void portTextFitLines(const char* where, const char* text, int lines, int most) {
    if (!portTextFitOn() || text == NULL || lines <= most) {
        return;
    }
    line("lines", where, text, (float)lines, (float)most);
}

void portTextFitHelp(const char* tag, const char* text) {
    char one[256];
    if (!portTextFitOn() || tag == NULL || text == NULL ||
        (strncmp(tag, "pc_", 3) != 0 && strncmp(tag, "pixl_", 5) != 0)) {
        return; /* (the port's own notes: their tags are "pc_..."; the Pixls' moves "pixl_...") */
    }
    while (*text != '\0') {
        size_t n = 0;
        while (text[n] != '\0' && text[n] != '\n') {
            n++;
        }
        if (n > 0 && n < sizeof(one)) {
            memcpy(one, text, n);
            one[n] = '\0';
            /* the help box's text: from about 18 in to its arrows, of its 500. A wider line is rewrapped there
               (win_root.c portHelpLarge, port/large_text.h): only a word wider than the box can't fit */
            if ((float)FontGetMessageWidth(one) > 460.0f) {
                char* w = one;
                while (*w != '\0') {
                    char* e = w;
                    char keep;
                    int jp = 0; /* (Japanese breaks between any two letters) */
                    while (*e != '\0' && *e != ' ') {
                        jp |= _ismbblead((u8)*e) ? 1 : 0;
                        e++;
                    }
                    keep = *e;
                    *e = '\0';
                    if (!jp) {
                        portTextFit("help-box", w, (float)FontGetMessageWidth(w), 460.0f, 0);
                    }
                    *e = keep;
                    w = *e != '\0' ? e + 1 : e;
                }
            } else {
                portTextFit("help-box", one, (float)FontGetMessageWidth(one), 460.0f, 0);
            }
        }
        text += n;
        if (*text == '\n') {
            text++;
        }
    }
}

void portTextFitEnglish(const char* english, int translated) {
    if (portTextFitOn() && english != NULL && english[0] != '\0') {
        line("english", translated ? "font-lacks" : "untranslated", english, 0.0f, 0.0f);
    }
}
