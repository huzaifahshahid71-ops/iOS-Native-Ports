/* anim_recipe_test MODEL RECIPE NAME OUT: the disc's model file MODEL with recipe RECIPE's animations (Play as's,
 * as the game makes them at startup: port/src/common/anim_recipe_pc.c), named NAME, written to OUT.
 * tests/port/anim_recipe_check.py runs it against tools/port/anim_recipe.py make_pick (byte for byte), and
 * checks the result with the game's own check (anim_check_pc.c, strict for the recipe's). */
#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "port/anim_check.h"
#include "port/anim_recipe.h"

#include "anim_recipes/c_pkr_proof.inc"
#include "../../port/src/common/luigi_patty_recipe.inc"

static const struct {
    const char* name;
    const PortRecipe* recipe;
} kRecipes[] = {
    {"proof", &kPkrProofRecipe},
    {"patty", &kLuigiPattyRecipe}, /* (from_model c_hannya: read beside MODEL) */
};

/* a recipe's from_model: the file of that name beside MODEL (anim_recipe_check.py writes it there) */
static char sDir[1024];

static uint8_t* loadBeside(const char* model, uint32_t* size) {
    char path[1200];
    FILE* f;
    long n;
    uint8_t* d;
    snprintf(path, sizeof(path), "%s%s", sDir, model);
    if ((f = fopen(path, "rb")) == NULL) {
        return NULL;
    }
    fseek(f, 0, SEEK_END);
    n = ftell(f);
    fseek(f, 0, SEEK_SET);
    d = malloc((size_t)n + 1);
    if (d == NULL || fread(d, 1, (size_t)n, f) != (size_t)n) {
        fclose(f);
        free(d);
        return NULL;
    }
    fclose(f);
    *size = (uint32_t)n;
    return d;
}

static int recipeAnim(const char* name, void* user) {
    return portAnimRecipeHas((const PortRecipe*)user, name);
}

int main(int argc, char** argv) {
    FILE* f;
    long n;
    unsigned char* data;
    uint8_t* out;
    uint32_t outSize;
    char why[256];
    size_t k;
    const PortRecipe* r = NULL;
    if (argc != 5) {
        fprintf(stderr, "usage: anim_recipe_test MODEL RECIPE NAME OUT\n");
        return 2;
    }
    for (k = 0; k < sizeof(kRecipes) / sizeof(kRecipes[0]); k++) {
        if (!strcmp(kRecipes[k].name, argv[2])) {
            r = kRecipes[k].recipe;
        }
    }
    if (r == NULL || (f = fopen(argv[1], "rb")) == NULL) {
        fprintf(stderr, "no recipe %s, or no %s\n", argv[2], argv[1]);
        return 2;
    }
    fseek(f, 0, SEEK_END);
    n = ftell(f);
    fseek(f, 0, SEEK_SET);
    data = malloc((size_t)n + 1);
    if (data == NULL || fread(data, 1, (size_t)n, f) != (size_t)n) {
        return 2;
    }
    fclose(f);
    {
        const char* slash = strrchr(argv[1], '/');
        const char* back = strrchr(argv[1], '\\');
        size_t len = 0;
        if (back != NULL && (slash == NULL || back > slash)) {
            slash = back;
        }
        if (slash != NULL) {
            len = (size_t)(slash - argv[1]) + 1;
        }
        if (len >= sizeof(sDir)) {
            return 2;
        }
        memcpy(sDir, argv[1], len);
        sDir[len] = 0;
        portAnimRecipeSetLoader(loadBeside);
    }
    if (!portAnimRecipeMake(data, (uint32_t)n, r, argv[3], &out, &outSize, why, sizeof(why))) {
        printf("FAIL %s\n", why);
        return 1;
    }
    if (!portAnimCheckModel(out, outSize, recipeAnim, (void*)r, why, sizeof(why))) {
        printf("CHECK %s\n", why);
        return 1;
    }
    f = fopen(argv[4], "wb");
    if (f == NULL || fwrite(out, 1, outSize, f) != outSize) {
        return 2;
    }
    fclose(f);
    printf("OK %u\n", (unsigned)outSize);
    free(out);
    free(data);
    return 0;
}
