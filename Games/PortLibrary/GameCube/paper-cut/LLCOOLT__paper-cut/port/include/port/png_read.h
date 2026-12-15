#ifndef PORT_PNG_READ_H
#define PORT_PNG_READ_H
/* A small PNG reader for the game's side on every backend (headless has no libpng or SDL image loading): 8-bit
 * truecolour with or without alpha, greyscale, and paletted (with tRNS), not interlaced. For the few small images
 * built in (port/src/common/png_read_pc.c). */
#include <stddef.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

/* The PNG's pixels as RGBA8 rows (*px malloc'd, w * h * 4 bytes): 1, or 0 if it isn't one this reads. */
int portPngRead(const void* data, size_t size, int* w, int* h, uint8_t** px);

#ifdef __cplusplus
}
#endif
#endif
