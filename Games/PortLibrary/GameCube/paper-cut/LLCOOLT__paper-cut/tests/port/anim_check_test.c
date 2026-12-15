/* anim_check_test [--strict] FILE...: port/src/common/anim_check_pc.c's
 * verdict on each model file, one line each ("<file>: ok" or "<file>: <why>"),
 * for tests/port/anim_check_check.py, which makes the files (good models and
 * broken ones, no disc data; or every model of a disc) and compares the
 * verdicts with tools/port/ttyd_anim.py check_model. Exit 0 when every file
 * was read. */
#include "port/anim_check.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static int allStrict(const char* name, void* user) {
    (void)name;
    (void)user;
    return 1;
}

int main(int argc, char** argv) {
    int i, strict = 0, bad = 0;
    for (i = 1; i < argc; i++) {
        FILE* f;
        long n;
        unsigned char* data;
        char why[256];
        if (!strcmp(argv[i], "--strict")) {
            strict = 1;
            continue;
        }
        f = fopen(argv[i], "rb");
        if (f == NULL || fseek(f, 0, SEEK_END) != 0 || (n = ftell(f)) < 0 || fseek(f, 0, SEEK_SET) != 0) {
            fprintf(stderr, "%s: can't read it\n", argv[i]);
            if (f != NULL) {
                fclose(f);
            }
            bad = 1;
            continue;
        }
        data = malloc((size_t)n + 1);
        if (data == NULL || fread(data, 1, (size_t)n, f) != (size_t)n) {
            fprintf(stderr, "%s: can't read it\n", argv[i]);
            free(data);
            fclose(f);
            bad = 1;
            continue;
        }
        fclose(f);
        if (portAnimCheckModel(data, (unsigned int)n, strict ? allStrict : NULL, NULL, why, sizeof(why))) {
            printf("%s: ok\n", argv[i]);
        } else {
            printf("%s: %s\n", argv[i], why);
        }
        free(data);
    }
    return bad;
}
