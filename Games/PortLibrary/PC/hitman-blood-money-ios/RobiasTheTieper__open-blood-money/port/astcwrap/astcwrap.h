#ifndef OPENBLOOD_PORT_ASTCWRAP_ASTCWRAP_H
#define OPENBLOOD_PORT_ASTCWRAP_ASTCWRAP_H

// A C interface to ARM's ASTC encoder for the texture cache
// (texturecachesdl.cpp). astcenc.h needs the C++ standard library, which the
// port's platform code is built without (-nostdinc++), so this file's .cpp is
// built with the encoder (openblood_astcenc in port/CMakeLists.txt).
// ASTC 4 x 4, LDR, RGBA8 in and out, one thread per coder.

#include <stddef.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

struct SAstcCoder;

// A coder that compresses (and decompresses), or only decompresses; 0 if it
// could not be made.
struct SAstcCoder *AstcCoderCreate(int bDecompressOnly);
void AstcCoderFree(struct SAstcCoder *pCoder);
// Compresses a lWidth x lHeight RGBA8 image into pOut (lOutSize bytes: 16 for
// each 4 x 4 block). Nonzero on success.
int AstcCompress(struct SAstcCoder *pCoder, const uint8_t *pPixels, uint32_t lWidth, uint32_t lHeight, uint8_t *pOut, size_t lOutSize);
// Makes a Compress on another thread return early (it then fails).
void AstcCancel(struct SAstcCoder *pCoder);
// Decompresses lSize bytes of blocks into a lWidth x lHeight RGBA8 image.
int AstcDecompress(struct SAstcCoder *pCoder, const uint8_t *pData, size_t lSize, uint32_t lWidth, uint32_t lHeight, uint8_t *pPixels);

#ifdef __cplusplus
}
#endif

#endif
