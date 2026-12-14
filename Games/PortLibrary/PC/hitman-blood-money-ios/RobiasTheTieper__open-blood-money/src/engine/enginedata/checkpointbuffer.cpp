#include "engine/enginedata/checkpointbuffer.h"
#include "engine/zstdlib/zmath.h"
#include "openblood/crt.h"

// 0x0013fd68: ZCheckPointBuffer::operator>> (80 bytes)
ZCheckPointBuffer &ZCheckPointBuffer::operator>>(float &f) {
    if (CheckDebugInfo(DI_FLOAT)) {
        GetDataFromBuffer(&f, sizeof(f));
    }
    return *this;
}

// 0x0013fdb8: ZCheckPointBuffer::operator>> (172 bytes)
ZCheckPointBuffer &ZCheckPointBuffer::operator>>(bool &b) {
    if (CheckDebugInfo(DI_BOOL)) {
        if (m_pcCurrentLoadBool == 0) {
            if (m_iCurrentLoadIndex >= m_iCurrentSaveIndex) {
                return *this;
            }
            m_pcCurrentLoadBool = m_pBuffer + m_iCurrentLoadIndex++;
            m_iBoolLoadIndex = 0;
        }
        b = (*m_pcCurrentLoadBool >> m_iBoolLoadIndex) & 1;
        m_iBoolLoadIndex++;
        if (m_iBoolLoadIndex == 8) {
            m_pcCurrentLoadBool = 0;
        }
        m_iCurrentLoadTypeIndex++;
    }
    return *this;
}

// 0x0013fe64: ZCheckPointBuffer::operator>> (260 bytes)
ZCheckPointBuffer &ZCheckPointBuffer::operator>>(int32 &i) {
    if (CheckDebugInfo(DI_INT32)) {
        if (m_pcCurrentLoadIntSize == 0) {
            if (m_iCurrentLoadIndex >= m_iCurrentSaveIndex) {
                return *this;
            }
            m_pcCurrentLoadIntSize = m_pBuffer + m_iCurrentLoadIndex++;
            m_iCurrentIntSizeLoadIndex = 0;
        }
        int32 iNumOfBytesNeeded = (*m_pcCurrentLoadIntSize >> m_iCurrentIntSizeLoadIndex) & 3;
        bool bPacked = true;
        if (iNumOfBytesNeeded == 0) {
            iNumOfBytesNeeded = 4;
            bPacked = false;
        }
        i = 0;
        GetDataFromBuffer(&i, iNumOfBytesNeeded);
        if (bPacked && (i & (0x80 << (iNumOfBytesNeeded * 8 - 8)))) {
            i |= -1 << (iNumOfBytesNeeded * 8);
        }
        m_iCurrentIntSizeLoadIndex += 2;
        if (m_iCurrentIntSizeLoadIndex == 8) {
            m_pcCurrentLoadIntSize = 0;
        }
    }
    return *this;
}

// 0x0013ff68: ZCheckPointBuffer::operator>> (80 bytes)
ZCheckPointBuffer &ZCheckPointBuffer::operator>>(V3 &v3) {
    if (CheckDebugInfo(DI_V3)) {
        GetDataFromBuffer(v3, sizeof(V3));
    }
    return *this;
}

// 0x0013ffb8: ZCheckPointBuffer::operator>> (80 bytes)
ZCheckPointBuffer &ZCheckPointBuffer::operator>>(M33 &m33) {
    if (CheckDebugInfo(DI_M33)) {
        GetDataFromBuffer(m33, sizeof(M33));
    }
    return *this;
}

// 0x00140008: ZCheckPointBuffer::GetCompressedMatXZ (152 bytes)
void ZCheckPointBuffer::GetCompressedMatXZ(M33 &m33) {
    if (CheckDebugInfo(DI_PACKED_M33_XZ_PLANE)) {
        unsigned char packedAngle = 0;
        GetDataFromBuffer(&packedAngle, sizeof(packedAngle));
        V3 axis = { 0.0f, -1.0f, 0.0f };
        const float radiansPerStep = 0.01231997f;
        LoadRotationAxisAngle(m33, axis, (packedAngle << 1) * radiansPerStep);
    }
}

// 0x001400a0: ZCheckPointBuffer::GetMatAsQuat (88 bytes)
void ZCheckPointBuffer::GetMatAsQuat(M33 &m33) {
    float quat[4];
    if (CheckDebugInfo(DI_M33_AS_QUAT)) {
        GetDataFromBuffer(quat, sizeof(quat));
        quattomat(m33, quat);
    }
}

// 0x001400f8: ZCheckPointBuffer::GetDataFromBuffer (116 bytes)
bool ZCheckPointBuffer::GetDataFromBuffer(void *pData, unsigned int iSize) {
    if (m_iCurrentLoadIndex + iSize <= m_iCurrentSaveIndex) {
        memcpy(pData, m_pBuffer + m_iCurrentLoadIndex, iSize);
        m_iCurrentLoadIndex += iSize;
        m_iCurrentLoadTypeIndex++;
        return true;
    }
    return false;
}

// 0x0014016c: ZCheckPointBuffer::CheckDebugInfo (72 bytes)
bool ZCheckPointBuffer::CheckDebugInfo(EDebugInfo eDebugInfo) {
    if (m_pTypeBuffer) {
        m_bError = m_pTypeBuffer[m_iCurrentLoadTypeIndex] != eDebugInfo || m_bError;
        return !m_bError;
    }
    return true;
}

// 0x001401b4: ZCheckPointBuffer::Missmatch (308 bytes)
bool ZCheckPointBuffer::Missmatch() {
    bool b;
    float f;
    int32 i;
    V3 v3;
    M33 m33;

    if (m_pTypeBuffer == 0) {
        return false;
    }

    bool bError = m_bError;
    m_bError = false;

    while (m_pTypeBuffer[m_iCurrentLoadTypeIndex] != DI_END_ENTRY && m_iCurrentLoadTypeIndex < m_iCurrentSaveTypeIndex) {
        switch (static_cast<unsigned char>(m_pTypeBuffer[m_iCurrentLoadTypeIndex])) {
        case DI_BOOL:
            *this >> b;
            break;
        case DI_FLOAT:
            *this >> f;
            break;
        case DI_INT32:
            *this >> i;
            break;
        case DI_V3:
            *this >> v3;
            break;
        case DI_M33:
            *this >> m33;
            break;
        case DI_M33_AS_QUAT:
            GetMatAsQuat(m33);
            break;
        case DI_PACKED_M33_XZ_PLANE:
            GetCompressedMatXZ(m33);
            break;
        }
    }

    m_iCurrentLoadTypeIndex++;
    return bError;
}

// 0x001402e8: ZCheckPointBuffer::GetUncompressedDataSize (120 bytes)
int32 ZCheckPointBuffer::GetUncompressedDataSize() const {
    int32 size = 0;
    if (m_pTypeBuffer) {
        for (unsigned int index = 0; index < m_iCurrentSaveIndex; ++index) {
            switch (static_cast<unsigned char>(m_pTypeBuffer[index])) {
            case DI_BOOL:
                ++size;
                break;
            case DI_V3:
                size += 12;
                break;
            case DI_M33:
            case DI_M33_AS_QUAT:
            case DI_PACKED_M33_XZ_PLANE:
                size += 36;
                break;
            case DI_FLOAT:
            case DI_INT32:
            case DI_GEOM_POINTER:
                size += 4;
                break;
            }
        }
    }
    return size;
}

