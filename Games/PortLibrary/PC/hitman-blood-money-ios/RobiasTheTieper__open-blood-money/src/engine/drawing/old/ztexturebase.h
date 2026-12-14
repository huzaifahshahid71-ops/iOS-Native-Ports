#ifndef OPENBLOOD_INCLUDE_ENGINE_DRAWING_OLD_ZTEXTUREBASE_H
#define OPENBLOOD_INCLUDE_ENGINE_DRAWING_OLD_ZTEXTUREBASE_H

#include "openblood/engine_types.h"
#include "engine/zstdlib/zstring.h"

enum ZPFORMAT {
    ZPF1555 = 0,
    ZPF4444 = 1,
    ZPF0888 = 2,
    ZPF8888 = 3,
    ZPFABGR = 4,
    ZPFP256 = 5,
    ZPFP16 = 6,
    ZPF_FORCE_LONG = 2147483647
};

struct ZTextureBase {
    uint32 *AnimData() { return m_pAnimData; }

    MYSTR GetName() const { return MYSTR(m_szName); }

    const char *Name() const { return m_szName; }

    uint32 GetDataSize() const { return m_dwDataSize; }

protected:
    uint16 m_usSize[2];        // 0x00
    float m_fOffset[2];        // 0x04
    float m_fMoveSpeed[2];     // 0x0c
    char m_szName[24];         // 0x14
    void *m_pUserData;         // 0x2c
    uint32 *m_pAnimData;       // 0x30
    ZPFORMAT m_Format;         // 0x34
    uint32 m_dwDataSize;       // 0x38
    float m_fScaleFactor;      // 0x3c

public:
    uint16 m_lTextureId;       // 0x40
    uint16 m_lDrawEntryId;     // 0x42

    void *GetUserData() { return m_pUserData; }

    void SetUserData(void *pUserData) { m_pUserData = pUserData; }

    uint32 GetTextureId() { return m_lTextureId; }

    uint32 GetSizeX() { return m_usSize[0]; }

    uint32 GetSizeY() { return m_usSize[1]; }

    void SetAnimData(uint32 *pAnimData) { m_pAnimData = pAnimData; }

    float GetMoveSpeedX() { return m_fMoveSpeed[0]; }
    float GetMoveSpeedY() { return m_fMoveSpeed[1]; }

    float GetOffsetX() const;
    float GetOffsetY() const;

    void SetMoveSpeedX(float fSpeed) { m_fMoveSpeed[0] = fSpeed; }
    void SetMoveSpeedY(float fSpeed) { m_fMoveSpeed[1] = fSpeed; }

    void SetOffsetX(float x) { m_fOffset[0] = x; }
    void SetOffsetY(float y) { m_fOffset[1] = y; }
};

#endif
