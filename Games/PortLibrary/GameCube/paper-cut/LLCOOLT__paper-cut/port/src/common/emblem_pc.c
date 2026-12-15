/* A paper character's letter drawn the right way round when the character is seen mirrored (port/include/port/
 * emblem.h): Luigi's L. */
#include <stdlib.h>
#include <string.h>
#include "port/emblem.h"
#include "port/pm64.h"

/* the textures (by their name's last part) that are a letter */
static const char* const kEmblems[] = {"l.tga"};

/* the letter's middle in each texture met, by its texels' address (the disc's, or a recoloured copy's) */
#define CENTERS 16
static struct {
    const void* data;
    int width, height, format;
    float center;
} sCenter[CENTERS];
static int sCenters;

static int isEmblem(const char* name) {
    const char* base;
    size_t k, n;
    if (name == NULL) {
        return 0;
    }
    n = strnlen(name, 52);
    if (n == 0 || n >= 52) {
        return 0;
    }
    base = strrchr(name, '/');
    base = base != NULL ? base + 1 : name;
    for (k = 0; k < sizeof(kEmblems) / sizeof(kEmblems[0]); k++) {
        if (strcmp(base, kEmblems[k]) == 0) {
            return 1;
        }
    }
    return 0;
}

/* the middle of the texture's opaque columns (0..1); 0.5 if it can't be read */
static float centerOf(const void* data, int width, int height, int format) {
    unsigned char* rgba;
    int x, y, x0 = width, x1 = -1, k;
    float c = 0.5f;
    for (k = 0; k < sCenters; k++) {
        if (sCenter[k].data == data && sCenter[k].width == width && sCenter[k].height == height &&
            sCenter[k].format == format) {
            return sCenter[k].center;
        }
    }
    if (data != NULL && width > 0 && height > 0 && width <= 1024 && height <= 1024 &&
        (rgba = (unsigned char*)malloc((size_t)width * height * 4)) != NULL) {
        if (portPm64DecodeTexture(data, format, width, height, rgba)) {
            for (y = 0; y < height; y++) {
                for (x = 0; x < width; x++) {
                    if (rgba[((size_t)y * width + x) * 4 + 3] >= 128) {
                        x0 = x < x0 ? x : x0;
                        x1 = x > x1 ? x : x1;
                    }
                }
            }
            if (x1 >= x0) {
                c = (float)(x0 + x1 + 1) * 0.5f / (float)width;
            }
        }
        free(rgba);
    }
    k = sCenters < CENTERS ? sCenters++ : 0; /* (a few textures at most: the oldest given up when full) */
    sCenter[k].data = data;
    sCenter[k].width = width;
    sCenter[k].height = height;
    sCenter[k].format = format;
    sCenter[k].center = c;
    return c;
}

float portEmblemFlipCenter(const char* bindName, const void* data, int width, int height, int format,
                           const float (*modelView)[4]) {
    if (modelView == NULL || !isEmblem(bindName)) {
        return -1.0f;
    }
    /* the model's x and y axes as the eye sees them (view x model's first two rows): their turn's sign is the
     * picture's; a mirror (the z scale of -1) or a half turn about y (seen from behind) makes it negative */
    if (modelView[0][0] * modelView[1][1] - modelView[0][1] * modelView[1][0] >= 0.0f) {
        return -1.0f;
    }
    return centerOf(data, width, height, format);
}
