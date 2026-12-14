#ifndef OPENBLOOD_INCLUDE_ENGINE_DRAWING_OLD__PS2_ZPS2SETUP_H
#define OPENBLOOD_INCLUDE_ENGINE_DRAWING_OLD__PS2_ZPS2SETUP_H

#include "openblood/engine_types.h"

struct ZPS2SetupLayoutCheck;
class ZDMAChain;
class ZVifChain1;
class ZOldViewPS2;

// GS DISPLAY2 register image: the screen origin in DX/DY and the display
// area size in DW/DH. ZPS2Setup keeps a copy so the offset update can be
// merged into the values that are already programmed in the GS.
typedef struct { // 0x8
    /* 0x0:0 */ unsigned int DX : 12;
    /* 0x1:4 */ unsigned int DY : 11;
    /* 0x2:7 */ unsigned int MAGH : 4;
    /* 0x3:3 */ unsigned int MAGV : 2;
    /* 0x3:5 */ unsigned int p0 : 3;
    /* 0x4:0 */ unsigned int DW : 12;
    /* 0x5:4 */ unsigned int DH : 11;
    /* 0x6:7 */ unsigned int p1 : 9;
} tGS_DISPLAY2;

typedef char check_tgs_display2_size[(sizeof(tGS_DISPLAY2) == 0x8) ? 1 : -1];

enum GSPixelFormat {
    GS_PSMCT32 = 0x00,
    GS_PSMCT24 = 0x01,
    GS_PSMCT16 = 0x02,
    GS_PSMCT16S = 0x0a,
    GS_PSMZ32 = 0x30,
    GS_PSMZ24 = 0x31,
    GS_PSMZ16 = 0x32,
    GS_PSMZ16S = 0x3a
};

class ZPS2Setup {
    friend struct ZPS2SetupLayoutCheck;
    friend class ZOldViewPS2;
    friend class ZOldDrawPS2;
    friend class Z2DFunctions;
    friend class ZRenderPS2;

public:
    ZPS2Setup();
    enum Mode {
        UNDEF = 0,
        PAL = 1,
        NTSC = 2,
        DTV480p = 3
    };

    bool SetupScreen(Mode mode);
    void ClearDisplay(uint32 lColor);
    void ClearDraw(uint32 lColor);
    void ClearBuffer(uint32 lColor, uint32 lBufferStart, uint32 lStartX, uint32 lStartY, uint32 lEndX, uint32 lEndY, uint32 lBufferX, uint32 lBufferY, uint32 lBufferDepth, uint32 lMask);
    uint32 GetDisplayBufferX() const { return m_lDisplayBufferX; }
    uint32 GetDisplayBufferY() const { return m_lDisplayBufferY; }
    // The draw and temp buffers are laid out in GS pages of 64x32 pixels; the
    // callers convert between page indices and VRAM word addresses with these.
    uint32 GetTempBufferStart() const { return m_lTempBufferStart; }
    uint32 GetDrawBufferX() const { return m_lDrawBufferX; }
    uint32 GetDrawBufferY() const { return m_lDrawBufferY; }
    uint32 GetDrawBufferDepth() const { return m_lDrawBufferDepth; }
    uint32 GetDisplayBufferDepth() const { return m_lDisplayBufferDepth; }
    uint32 GetDisplayBufferStart() const { return m_lDisplayBufferStart; }
    uint32 GetDisplayBufferPage() const { return m_lDisplayBufferStart >> 11; }
    uint32 GetDrawBufferStart() const { return m_lDrawBufferStart; }
    uint32 GetDrawBufferPage() const { return m_lDrawBufferStart >> 11; }
    uint32 GetTempBufferPage() const { return m_lTempBufferStart >> 11; }
    uint32 GetZBufferPage() const { return m_lDrawZBufferStart >> 11; }
    uint32 GetZBufferStart() const { return m_lDrawZBufferStart; }
    uint32 GetTextureStart() const { return m_lTextureStart; }
    uint32 GetTexturePage() const { return m_lTextureStart >> 11; }
    uint64 GetDrawFrameReg(uint64 lMask) const {
        return lMask | ((static_cast<uint64>(m_lDrawBufferX >> 6) << 16) | (static_cast<uint64>(CalcDepthMode(m_lDrawBufferDepth)) << 24)) | static_cast<uint64>(GetDrawBufferPage());
    }
    void GetDisplayOffset(int32 &dx, int32 &dy);
    void SetDisplayOffset(int32 dx, int32 dy);
    void UpdateDisplayOffset();
    bool SetDrawResolution(uint32 lDrawBufferX, uint32 lDrawBufferY, uint32 lDrawBufferDepth);
    void SetDisplayResolution(uint32 lDisplayBufferX, uint32 lDisplayBufferY, uint32 lDisplayBufferDepth);
    void Init();
    bool EnableFieldAliasing(bool bEnable);
    bool EnableDither(bool bEnable);
    void CopyDrawToDisplay(ZVifChain1 *pChain);
    void CopyDisplayRegionToBuffer(uint32 lBuffer, uint32 lStartX, uint32 lStartY, uint32 lEndX, uint32 lEndY, uint32 lMask);
    void CopyBufferToDisplayRegion(uint32 lBuffer, uint32 lStartX, uint32 lStartY, uint32 lEndX, uint32 lEndY, uint32 lMask);
    void AddDisplayFrameBufferRegs(ZDMAChain *pChain, uint32 lMask) const;
    void AddFrameBufferRegs(ZDMAChain *pChain, uint32 lBufferStart, uint32 lBufferSizeX, uint32 lBufferSizeY, uint32 lDepth, uint32 lMask) const;
    static int32 m_GSDisplayDX;
    static int32 m_GSDisplayDY;
    virtual ~ZPS2Setup();
    uint32 GetLargestAllowedTexture() const;
    uint32 CalcDepthMode(uint32 lBufferDepth) const;
    uint32 CalcZDepthMode() const;
    // The GS ZBUF register takes the Z-buffer base as a 2 KB VRAM block
    // address (the texture end) with the current depth mode above it.
    uint32 GetZBufferReg() const {
        return (m_lDrawZBufferStart >> 11) | (CalcZDepthMode() << 24);
    }
    ee_ulong GetGifRegZBufferDisable() const {
        return static_cast<ee_ulong>(GetZBufferReg()) | (static_cast<ee_ulong>(1) << 32);
    }
    ee_ulong GetGifRegZBufferEnable() const {
        return GetZBufferReg();
    }
    float GetZBufferMax() const;
    void SetZBufferDepth(uint32 lZBufferDepth);
    void CalcMemBuffers();
    void CalcGifTags();

    // End of the texture area in 32-bit VRAM words. The draw Z-buffer is
    // allocated directly after the textures, so this address is also the
    // Z-buffer base used by the clear and copy paths.
    uint32 GetTextureEnd() const;

    // Near bound of the Z-buffer range. The original returns a zero bound.
    float GetZBufferMin() const;

private:
    ee_ulong m_GifTagRegsSolidSprite[2];            // 0x08
    ee_ulong m_GifTagRegsSolidSpriteNoEop[2];       // 0x18
    ee_ulong m_GifTagRegsSolidSpriteAlpha[2];       // 0x28
    ee_ulong m_GifTagRegsTextureSprite[2];          // 0x38
    ee_ulong m_GifTagRegsTextureSpriteAlpha[2];     // 0x48
    ee_ulong m_GifTagRegsSprite[2];                 // 0x58
    ee_ulong m_GifTagRegsSpriteAlpha[2];            // 0x68
    ee_ulong m_GifTagStrip[2];                      // 0x78
    ee_ulong m_GifTagStripAlpha[2];                 // 0x88
    ee_ulong m_GifTagStripParticle[2];              // 0x98
    ee_ulong m_GifTagStripParticleAlpha[2];         // 0xa8
    bool m_bZBufferEnabled;                              // 0xb8

protected:
    uint32 m_lTextureStart;                              // 0xbc
    uint32 m_lTempBufferStart;                           // 0xc0
    uint32 m_lDrawBufferStart;                           // 0xc4
    uint32 m_lDrawBufferX;                               // 0xc8
    uint32 m_lDrawBufferY;                               // 0xcc
    uint32 m_lDrawBufferDepth;                           // 0xd0
    uint32 m_lDisplayBufferStart;                        // 0xd4
    uint32 m_lDisplayBufferX;                            // 0xd8
    uint32 m_lDisplayBufferY;                            // 0xdc
    uint32 m_lDisplayBufferDepth;                        // 0xe0
    uint32 m_lDrawZBufferDepth;                          // 0xe4
    uint32 m_lDrawZBufferStart;                                // 0xe8

private:
    bool m_bInitOk;                                      // 0xec
    bool m_bDrawChanged;                                 // 0xed
    bool m_bDisplayChanged;                              // 0xee
    bool m_bDitherEnabled;                               // 0xef
    bool m_bFieldAliasing;                               // 0xf0
    bool m_bFieldBlur;                                   // 0xf1
    uint32 m_lLockCount;                                 // 0xf4
    ee_ulong m_GSDisplay;                           // 0xf8
};

#if !defined(__wasm__)
typedef char check_zps2setup_size[(sizeof(ZPS2Setup) == 0x100) ? 1 : -1];
#endif
#if !defined(__wasm__)
typedef char check_zps2setup_align[(__alignof__(ZPS2Setup) == 8) ? 1 : -1];
#endif

#define OPENBLOOD_MEMBER_OFFSET(type, member) ((unsigned int)&(((type *)0)->member))

#if defined(OPENBLOOD_TARGET_PS2)
struct ZPS2SetupLayoutCheck {
    typedef char check_zps2setup_zbuffer_enabled_offset[(OPENBLOOD_MEMBER_OFFSET(ZPS2Setup, m_bZBufferEnabled) == 0xb8) ? 1 : -1];
    typedef char check_zps2setup_texture_start_offset[(OPENBLOOD_MEMBER_OFFSET(ZPS2Setup, m_lTextureStart) == 0xbc) ? 1 : -1];
    typedef char check_zps2setup_draw_buffer_start_offset[(OPENBLOOD_MEMBER_OFFSET(ZPS2Setup, m_lDrawBufferStart) == 0xc4) ? 1 : -1];
    typedef char check_zps2setup_display_buffer_start_offset[(OPENBLOOD_MEMBER_OFFSET(ZPS2Setup, m_lDisplayBufferStart) == 0xd4) ? 1 : -1];
    typedef char check_zps2setup_zbuffer_depth_offset[(OPENBLOOD_MEMBER_OFFSET(ZPS2Setup, m_lDrawZBufferDepth) == 0xe4) ? 1 : -1];
    typedef char check_zps2setup_texture_end_offset[(OPENBLOOD_MEMBER_OFFSET(ZPS2Setup, m_lDrawZBufferStart) == 0xe8) ? 1 : -1];
};
#endif

#endif
