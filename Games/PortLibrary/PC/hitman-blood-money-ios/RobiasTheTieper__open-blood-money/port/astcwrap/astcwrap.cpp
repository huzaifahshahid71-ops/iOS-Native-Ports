#include "astcwrap.h"
#include <astcenc.h>
#include <new>

struct SAstcCoder {
    astcenc_context *pContext;
};

static const astcenc_swizzle s_Swizzle = { ASTCENC_SWZ_R, ASTCENC_SWZ_G, ASTCENC_SWZ_B, ASTCENC_SWZ_A };

SAstcCoder *AstcCoderCreate(int bDecompressOnly)
{
    astcenc_config Config;
    if (astcenc_config_init(ASTCENC_PRF_LDR, 4, 4, 1, ASTCENC_PRE_FAST, bDecompressOnly ? ASTCENC_FLG_DECOMPRESS_ONLY : 0, &Config) !=
        ASTCENC_SUCCESS)
        return 0;
    SAstcCoder *pCoder = new (std::nothrow) SAstcCoder;
    if (!pCoder)
        return 0;
    if (astcenc_context_alloc(&Config, 1, &pCoder->pContext, 0) != ASTCENC_SUCCESS) {
        delete pCoder;
        return 0;
    }
    return pCoder;
}

void AstcCoderFree(SAstcCoder *pCoder)
{
    if (!pCoder)
        return;
    astcenc_context_free(pCoder->pContext);
    delete pCoder;
}

static astcenc_image Image(uint32_t lWidth, uint32_t lHeight, void **ppSlice)
{
    astcenc_image Out;
    Out.dim_x = lWidth;
    Out.dim_y = lHeight;
    Out.dim_z = 1;
    Out.data_type = ASTCENC_TYPE_U8;
    Out.data = ppSlice;
    return Out;
}

int AstcCompress(SAstcCoder *pCoder, const uint8_t *pPixels, uint32_t lWidth, uint32_t lHeight, uint8_t *pOut, size_t lOutSize)
{
    void *pSlice = const_cast<uint8_t *>(pPixels);
    astcenc_image In = Image(lWidth, lHeight, &pSlice);
    const astcenc_error Error = astcenc_compress_image(pCoder->pContext, &In, &s_Swizzle, pOut, lOutSize, 0);
    astcenc_compress_reset(pCoder->pContext);
    return Error == ASTCENC_SUCCESS;
}

void AstcCancel(SAstcCoder *pCoder)
{
    if (pCoder)
        astcenc_compress_cancel(pCoder->pContext);
}

int AstcDecompress(SAstcCoder *pCoder, const uint8_t *pData, size_t lSize, uint32_t lWidth, uint32_t lHeight, uint8_t *pPixels)
{
    void *pSlice = pPixels;
    astcenc_image Out = Image(lWidth, lHeight, &pSlice);
    const astcenc_error Error = astcenc_decompress_image(pCoder->pContext, pData, lSize, &Out, &s_Swizzle, 0);
    astcenc_decompress_reset(pCoder->pContext);
    return Error == ASTCENC_SUCCESS;
}
