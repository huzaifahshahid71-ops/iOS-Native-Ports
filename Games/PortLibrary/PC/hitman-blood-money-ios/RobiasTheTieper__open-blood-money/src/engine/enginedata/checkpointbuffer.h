#ifndef OPENBLOOD_INCLUDE_ENGINE_ENGINEDATA_CHECKPOINTBUFFER_H
#define OPENBLOOD_INCLUDE_ENGINE_ENGINEDATA_CHECKPOINTBUFFER_H

#include "openblood/engine_types.h"

class ZGEOM;

class ZCheckPointBuffer {
public:
    enum EDebugInfo {
        DI_FLOAT = 0,
        DI_INT32 = 1,
        DI_BOOL = 2,
        DI_V3 = 3,
        DI_M33 = 4,
        DI_M33_AS_QUAT = 5,
        DI_PACKED_M33_XZ_PLANE = 6,
        DI_GEOM_POINTER = 7,
        DI_END_ENTRY = 8
    };

    ZCheckPointBuffer &operator>>(float &f);
    ZCheckPointBuffer &operator>>(bool &b);
    ZCheckPointBuffer &operator>>(int32 &i);
    ZCheckPointBuffer &operator>>(V3 &v3);
    ZCheckPointBuffer &operator>>(M33 &m33);
    void GetMatAsQuat(M33 &m33);
    void GetCompressedMatXZ(M33 &m33);
    int32 GetUncompressedDataSize() const;
    bool Missmatch();

private:
    bool GetDataFromBuffer(void *pData, unsigned int iSize);
    bool CheckDebugInfo(EDebugInfo eDebugInfo);

    char *m_pBuffer; // 0x0
    unsigned int m_iSize; // 0x4
    char *m_pcCurrentSaveBool; // 0x8
    char *m_pcCurrentLoadBool; // 0xc
    char *m_pcCurrentSaveIntSize; // 0x10
    char *m_pcCurrentLoadIntSize; // 0x14
    unsigned int m_iBoolSaveIndex; // 0x18
    unsigned int m_iBoolLoadIndex; // 0x1c
    unsigned int m_iCurrentIntSizeSaveIndex; // 0x20
    unsigned int m_iCurrentIntSizeLoadIndex; // 0x24
    unsigned int m_iCurrentSaveIndex; // 0x28
    unsigned int m_iCurrentLoadIndex; // 0x2c
    unsigned int m_iCurrentSaveTypeIndex; // 0x30
    unsigned int m_iCurrentLoadTypeIndex; // 0x34
    char *m_pTypeBuffer; // 0x38
    bool m_bError; // 0x3c
};

typedef char check_zcheckpointbuffer_size[(sizeof(void *) != 4 || (sizeof(ZCheckPointBuffer) == 0x40)) ? 1 : -1];

#endif
