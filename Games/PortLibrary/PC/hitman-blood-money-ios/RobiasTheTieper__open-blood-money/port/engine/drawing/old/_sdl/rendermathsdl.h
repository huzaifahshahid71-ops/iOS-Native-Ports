#ifndef OPENBLOOD_PORT_ENGINE_DRAWING_OLD__SDL_RENDERMATHSDL_H
#define OPENBLOOD_PORT_ENGINE_DRAWING_OLD__SDL_RENDERMATHSDL_H

// The small vector, matrix and colour helpers the renderer's port files share
// (float[3] vectors, row-vector 4 x 4 matrices as float[16]).

#include "openblood/engine_types.h"
#include <SDL3/SDL_stdinc.h>

static inline float RenderDot3(const float *a, const float *b)
{
    return a[0] * b[0] + a[1] * b[1] + a[2] * b[2];
}

static inline void RenderCross3(float *pOut, const float *a, const float *b)
{
    pOut[0] = a[1] * b[2] - a[2] * b[1];
    pOut[1] = a[2] * b[0] - a[0] * b[2];
    pOut[2] = a[0] * b[1] - a[1] * b[0];
}

// Scales v to unit length. False, leaving v as it was, when its length is 0
// (or not a number).
static inline bool RenderNormalize3(float *v)
{
    const float fLength = SDL_sqrtf(RenderDot3(v, v));
    if (!(fLength > 0.0f))
        return false;
    for (uint32 c = 0; c != 3; c++)
        v[c] /= fLength;
    return true;
}

// Row-vector 4 x 4 inverse by Gauss-Jordan elimination, in double precision:
// root coordinates run to a few thousand units and the shadow test needs
// better than one. False, leaving pOut as it was, for a singular matrix.
static inline bool RenderInvert44(float *pOut, const float *pIn)
{
    double A[4][8];
    for (uint32 r = 0; r != 4; r++) {
        for (uint32 c = 0; c != 4; c++) {
            A[r][c] = pIn[r * 4 + c];
            A[r][c + 4] = r == c ? 1.0 : 0.0;
        }
    }
    for (uint32 c = 0; c != 4; c++) {
        uint32 lPivot = c;
        for (uint32 r = c + 1; r != 4; r++) {
            if (SDL_fabs(A[r][c]) > SDL_fabs(A[lPivot][c]))
                lPivot = r;
        }
        if (SDL_fabs(A[lPivot][c]) < 1e-30)
            return false;
        for (uint32 k = 0; k != 8; k++) {
            double t = A[c][k];
            A[c][k] = A[lPivot][k];
            A[lPivot][k] = t;
        }
        double fScale = 1.0 / A[c][c];
        for (uint32 k = 0; k != 8; k++)
            A[c][k] *= fScale;
        for (uint32 r = 0; r != 4; r++) {
            if (r == c)
                continue;
            double fFactor = A[r][c];
            for (uint32 k = 0; k != 8; k++)
                A[r][k] -= fFactor * A[c][k];
        }
    }
    for (uint32 r = 0; r != 4; r++) {
        for (uint32 c = 0; c != 4; c++)
            pOut[r * 4 + c] = static_cast<float>(A[r][c + 4]);
    }
    return true;
}

// A colour channel (0 to 255) rounded and clamped to a byte.
static inline uint8 RenderColorByte(float fValue)
{
    const float fByte = fValue + 0.5f;
    return static_cast<uint8>(fByte < 0.0f ? 0.0f : (fByte > 255.0f ? 255.0f : fByte));
}

// A 0xRRGGBB colour (the top byte ignored) as three floats from 0 to 1.
static inline void RenderUnpackRGB(float *pOut, uint32 lColor)
{
    pOut[0] = static_cast<float>(lColor >> 16 & 0xff) / 255.0f;
    pOut[1] = static_cast<float>(lColor >> 8 & 0xff) / 255.0f;
    pOut[2] = static_cast<float>(lColor & 0xff) / 255.0f;
}

#endif
