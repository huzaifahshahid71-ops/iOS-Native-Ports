/* Tests: settings page buttons pressed by a script (port/include/port/ui_click.h). */
#include "port/ui_click.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define UI_CLICK_MAX 32

static char sQueue[UI_CLICK_MAX][192];
static int sHead, sTail, sLoaded;
static char sValue[192];

static void push(const char* item, size_t len) {
    while (len > 0 && (item[0] == ' ' || item[0] == '\t')) {
        item++;
        len--;
    }
    while (len > 0 && (item[len - 1] == ' ' || item[len - 1] == '\t' || item[len - 1] == '\r' ||
                       item[len - 1] == '\n')) {
        len--;
    }
    if (len == 0 || sTail - sHead >= UI_CLICK_MAX) {
        return;
    }
    if (len >= sizeof(sQueue[0])) {
        len = sizeof(sQueue[0]) - 1;
    }
    memcpy(sQueue[sTail % UI_CLICK_MAX], item, len);
    sQueue[sTail % UI_CLICK_MAX][len] = '\0';
    sTail++;
}

static void load(void) {
    const char* env;
    if (sLoaded) {
        return;
    }
    sLoaded = 1;
    env = getenv("TTYD_UI_CLICK");
    while (env != NULL && env[0] != '\0') {
        const char* bar = strchr(env, '|');
        push(env, bar != NULL ? (size_t)(bar - env) : strlen(env));
        env = bar != NULL ? bar + 1 : NULL;
    }
}

void portUiClickQueue(const char* item) {
    load();
    if (item != NULL) {
        push(item, strlen(item));
        printf("[ui] queued: %s\n", sQueue[(sTail - 1) % UI_CLICK_MAX]);
        fflush(stdout);
    }
}

int portUiClickPending(void) {
    load();
    return sTail - sHead;
}

static int sWheel; /* notches the settings page hasn't taken (the game's thread queues, the page's takes) */

void portUiWheelQueue(int notches) {
    __atomic_add_fetch(&sWheel, notches, __ATOMIC_SEQ_CST);
}

int portUiWheelTake(void) {
    return __atomic_exchange_n(&sWheel, 0, __ATOMIC_SEQ_CST);
}

const char* portUiClickValue(void) { return sValue; }

/* a label's part after its "###" names the queued click: as a whole, its English text (up to its "##") or its id
   (after its last "##") */
static int sameName(const char* ids, const char* head, size_t nameLen) {
    const char* at = strstr(ids, "##");
    const char* last = ids;
    const char* p;
    if (strlen(ids) == nameLen && strncmp(ids, head, nameLen) == 0) {
        return 1;
    }
    if (at == NULL) {
        return 0;
    }
    if ((size_t)(at - ids) == nameLen && strncmp(ids, head, nameLen) == 0) {
        return 1;
    }
    for (p = at; p != NULL; p = strstr(p + 2, "##")) {
        last = p + 2;
    }
    while (*last == '#') {
        last++;
    }
    return strlen(last) == nameLen && strncmp(last, head, nameLen) == 0;
}

int portUiClickTake(const char* label) {
    const char *head, *eq, *ids;
    size_t nameLen, shownLen;
    load();
    if (sHead == sTail || label == NULL) {
        return 0;
    }
    head = sQueue[sHead % UI_CLICK_MAX];
    eq = strchr(head, '=');
    nameLen = eq != NULL ? (size_t)(eq - head) : strlen(head);
    ids = strstr(label, "##");
    shownLen = ids != NULL ? (size_t)(ids - label) : strlen(label);
    while (ids != NULL && *ids == '#') {
        ids++; /* (portTrLabel's "###": the English label, "Watch##turnreplay" or "Watch"; or a label's own id) */
    }
    if (!((ids != NULL && sameName(ids, head, nameLen)) || (shownLen == nameLen && strncmp(label, head, nameLen) == 0))) {
        return 0;
    }
    snprintf(sValue, sizeof(sValue), "%s", eq != NULL ? eq + 1 : "");
    printf("[ui] click %s (%.*s)\n", head, (int)shownLen, label);
    fflush(stdout);
    sHead++;
    return 1;
}
