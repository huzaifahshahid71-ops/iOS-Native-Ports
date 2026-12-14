#include "engine/zstdlib/ccom.h"
#include "engine/system/debugbreak.h"
#include "openblood/crt.h"
#include "common/zstl/zstlstring.h"

CCOMTypeCast CCOMTypeTable[18] = {
    { { ' ', ' ', ' ', 'b' }, 1, CCOM_TYPE_BOOL, 4, 1 },
    { { ' ', ' ', ' ', 'c' }, 1, CCOM_TYPE_CHAR, 4, 2 },
    { { ' ', ' ', ' ', 'l' }, 1, CCOM_TYPE_INT32, 4, 4 },
    { { ' ', ' ', ' ', 'f' }, 1, CCOM_TYPE_FLOAT, 4, 8 },
    { { ' ', ' ', ' ', 'r' }, 1, CCOM_TYPE_REF, 4, 4 },
    { { ' ', ' ', ' ', 'p' }, 1, CCOM_TYPE_PTR, 4, 46 },
    { { ' ', ' ', '3', 'v' }, 2, CCOM_TYPE_V3, 12, 8 },
    { { ' ', '3', 'v', 'f' }, 3, CCOM_TYPE_FV3, 12, 8 },
    { { ' ', '3', '3', 'm' }, 3, CCOM_TYPE_M33, 36, 8 },
    { { '3', '3', 'm', 'f' }, 4, CCOM_TYPE_FM33, 36, 8 },
    { { ' ', 'r', 't', 's' }, 3, CCOM_TYPE_STRING, 0, 2 },
    { { ' ', 'k', 'l', 'b' }, 3, CCOM_TYPE_BLOCK, 0, 2 },
    { { 'e', 'l', 'i', 'f' }, 4, CCOM_TYPE_FILE, 0, 2 },
    { { 'a', 't', 'a', 'd' }, 4, CCOM_TYPE_DATA, 0, 4 },
    { { 'f', 'e', 'r', 'g' }, 4, CCOM_TYPE_GEOMREF, 4, 4 },
    { { 't', 'f', 'r', 'g' }, 4, CCOM_TYPE_GEOMREFTAB, 0, 4 },
    { { 'g', 's', 'm', 'z' }, 4, CCOM_TYPE_ZMSG, 2, 4 },
    { { 'f', 'e', 'r', 's' }, 4, CCOM_TYPE_AUDIOREF, 4, 4 }
};

// 0x0010f770: CSharedCom::CSharedCom (16 bytes)
CSharedCom::CSharedCom() {}

// 0x0010f780: CSharedCom::~CSharedCom (16 bytes)
CSharedCom::~CSharedCom() {}

// 0x0010f790: CSharedCom::~CSharedCom (16 bytes)

// 0x0010f7a0: CSharedCom::~CSharedCom (32 bytes)

// 0x0010f7c0: CSharedCom::SetVal (44 bytes)
void CSharedCom::SetVal(const char *pValName, const bool Val, CCOMType CCT) {
    const int32 value = Val;
    AddValOfType(pValName, CCOM_FORMAT_BOOL, CCT, reinterpret_cast<const char *>(&value), 0);
}

// 0x0010f7ec: CSharedCom::SetVal (48 bytes)
void CSharedCom::SetVal(const char *pValName, const char Val, CCOMType CCT) {
    AddValOfType(pValName, CCOM_FORMAT_CHAR, CCT, &Val, 0);
}

// 0x0010f81c: CSharedCom::SetVal (40 bytes)
void CSharedCom::SetVal(const char *pValName, const uint32 Val, CCOMType CCT) {
    AddValOfType(pValName, CCOM_FORMAT_int32, CCT, reinterpret_cast<const char *>(&Val), 0);
}

// 0x0010f844: CSharedCom::SetVal (40 bytes)
void CSharedCom::SetVal(const char *pValName, const int32 Val, CCOMType CCT) {
    AddValOfType(pValName, CCOM_FORMAT_int32, CCT, reinterpret_cast<const char *>(&Val), 0);
}

// 0x0010f86c: CSharedCom::SetVal (44 bytes)
void CSharedCom::SetVal(const char *pValName, const float Val, CCOMType CCT) {
    AddValOfType(pValName, CCOM_FORMAT_FLOAT, CCT, reinterpret_cast<const char *>(&Val), 0);
}

// 0x0010f898: CSharedCom::SetVal (44 bytes)
void CSharedCom::SetVal(const char *pValName, const bool Val) {
    AddVal(pValName, CCOM_FORMAT_BOOL, reinterpret_cast<const char *>(&Val), 0);
}

// 0x0010f8c4: CSharedCom::SetVal (48 bytes)
void CSharedCom::SetVal(const char *pValName, const char Val) {
    AddVal(pValName, CCOM_FORMAT_CHAR, &Val, 0);
}

// 0x0010f8f4: CSharedCom::SetVal (40 bytes)
void CSharedCom::SetVal(const char *pValName, const int32 Val) {
    AddVal(pValName, CCOM_FORMAT_int32, reinterpret_cast<const char *>(&Val), 0);
}

// 0x0010f91c: CSharedCom::SetVal (40 bytes)
void CSharedCom::SetVal(const char *pValName, const float Val) {
    AddVal(pValName, CCOM_FORMAT_FLOAT, reinterpret_cast<const char *>(&Val), 0);
}

// 0x0010f944: CSharedCom::SetVal (264 bytes)
void CSharedCom::SetVal(const char *pValName, REFTAB *pRefTab, CCOMType CCT) {
    int32 lCount = pRefTab->Count() + 1;
    int32 lSize = lCount * sizeof(REF);
    int32 *pData = static_cast<int32 *>(__builtin_alloca(lSize * sizeof(int32)));
    pData[0] = lSize;
    RefRun RRun;
    pRefTab->RunInitNxtRef(&RRun);
    REF Ref = pRefTab->RunNxtRef(&RRun);
    for (int32 i = 1; RRun._RunPtr; i++) {
        pData[i] = Ref;
        Ref = pRefTab->RunNxtRef(&RRun);
    }
    AddValOfType(pValName, CCOM_FORMAT_int32, CCT, reinterpret_cast<const char *>(pData), 0);
}

// 0x0010fa4c: CSharedCom::SetVal (32 bytes)
void CSharedCom::SetVal(const char *pValName, const char *Val, CCOMType CCT) {
    AddValOfType(pValName, CCOM_FORMAT_CHAR, CCT, Val, 0);
}

// 0x0010fa6c: CSharedCom::SetVal (32 bytes)
void CSharedCom::SetVal(const char *pValName, const int32 *Val, CCOMType CCT) {
    AddValOfType(pValName, CCOM_FORMAT_int32, CCT, reinterpret_cast<const char *>(Val), 0);
}

// 0x0010fa8c: CSharedCom::SetVal (32 bytes)
void CSharedCom::SetVal(const char *pValName, const char *Val) {
    AddVal(pValName, CCOM_FORMAT_CHAR, Val, 0);
}

// 0x0010faac: CSharedCom::SetVal (32 bytes)
void CSharedCom::SetVal(const char *pValName, const int32 *Val) {
    AddVal(pValName, CCOM_FORMAT_int32, reinterpret_cast<const char *>(Val), 0);
}

// 0x0010facc: CSharedCom::SetVal (32 bytes)
void CSharedCom::SetVal(const char *pValName, const float *Val) {
    AddVal(pValName, CCOM_FORMAT_FLOAT, reinterpret_cast<const char *>(Val), 0);
}

// 0x0010faec: CSharedCom::SetVal (36 bytes)
void CSharedCom::SetVal(const char *pValName, const char *Val, int32 lNrVals, CCOMType CCT) {
    AddValOfType(pValName, CCOM_FORMAT_CHAR, CCT, Val, lNrVals);
}

// 0x0010fb10: CSharedCom::SetVal (36 bytes)
void CSharedCom::SetVal(const char *pValName, const int32 *Val, int32 lNrVals, CCOMType CCT) {
    AddValOfType(pValName, CCOM_FORMAT_int32, CCT, reinterpret_cast<const char *>(Val), lNrVals * 4);
}

// 0x0010fb34: CSharedCom::SetVal (36 bytes)
void CSharedCom::SetVal(const char *pValName, const float *Val, int32 lNrVals, CCOMType CCT) {
    AddValOfType(pValName, CCOM_FORMAT_FLOAT, CCT, reinterpret_cast<const char *>(Val), lNrVals * 4);
}

// 0x0010fb58: CSharedCom::SetVal (32 bytes)
void CSharedCom::SetVal(const char *pValName, const char *Val, int32 lNrVals) {
    AddVal(pValName, CCOM_FORMAT_CHAR, Val, lNrVals);
}

// 0x0010fb78: CSharedCom::SetVal (36 bytes)
void CSharedCom::SetVal(const char *pValName, const int32 *Val, int32 lNrVals) {
    AddVal(pValName, CCOM_FORMAT_int32, reinterpret_cast<const char *>(Val), lNrVals * 4);
}

// 0x0010fb9c: CSharedCom::SetVal (36 bytes)
void CSharedCom::SetVal(const char *pValName, const float *Val, int32 lNrVals) {
    AddVal(pValName, CCOM_FORMAT_CHAR, reinterpret_cast<const char *>(Val), lNrVals * 4);
}

// 0x0010fbc0: CSharedCom::GetVal (68 bytes)
int32 CSharedCom::GetVal(const char *pValName, bool *Dst) const {
    int32 b0 = *Dst;
    int32 lLen = GetVal(reinterpret_cast<char *>(&b0), pValName, CCOM_FORMAT_BOOL);
    *Dst = b0 != 0;
    return lLen;
}

// 0x0010fc04: CSharedCom::GetVal (36 bytes)
int32 CSharedCom::GetVal(const char *pValName, char *Dst) const {
    return GetVal(static_cast<char *>(Dst), pValName, CCOM_FORMAT_CHAR);
}

// 0x0010fc28: CSharedCom::GetVal (36 bytes)
int32 CSharedCom::GetVal(const char *pValName, int32 *Dst) const {
    return GetVal(reinterpret_cast<char *>(Dst), pValName, CCOM_FORMAT_int32);
}

// 0x0010fc4c: CSharedCom::GetVal (36 bytes)
int32 CSharedCom::GetVal(const char *pValName, float *Dst) const {
    return GetVal(reinterpret_cast<char *>(Dst), pValName, CCOM_FORMAT_FLOAT);
}

// 0x0010fc70: CSharedCom::GetVal (36 bytes)
int32 CSharedCom::GetVal(const char *pValName, bool **Dst) const {
    return GetVal(reinterpret_cast<char *>(Dst), pValName, CCOM_FORMAT_BOOL);
}

// 0x0010fc94: CSharedCom::GetVal (36 bytes)
int32 CSharedCom::GetVal(const char *pValName, char **Dst) const {
    return GetVal(reinterpret_cast<char *>(Dst), pValName, CCOM_FORMAT_CHAR);
}

// 0x0010fcb8: CSharedCom::GetVal (36 bytes)
int32 CSharedCom::GetVal(const char *pValName, int32 **Dst) const {
    return GetVal(reinterpret_cast<char *>(Dst), pValName, CCOM_FORMAT_int32);
}

// 0x0010fcdc: CSharedCom::GetVal (36 bytes)
int32 CSharedCom::GetVal(const char *pValName, float **Dst) const {
    return GetVal(reinterpret_cast<char *>(Dst), pValName, CCOM_FORMAT_FLOAT);
}

// 0x0010fd00: CSharedCom::SetVal (28 bytes)
void CSharedCom::SetVal(const char *pValName, int32 lValNameLen, const char *Val, const int32 lLen) {
    AddValOfType(pValName, lValNameLen, CCOM_TYPE_BLOCK, lLen, Val);
}

// 0x0010fd1c: CSharedCom::GetVal (100 bytes)
int32 CSharedCom::GetVal(char *pDst, const char *pValName, const int32 lValNameLen) const {
    ComValueInfo *pVal = GetpVal(pValName, lValNameLen);
    if (!pVal) {
        return 0;
    }
    memcpy(pDst, pVal->Data(), pVal->lDataLen);
    return pVal->lDataLen;
}

// 0x0010fd80: CSharedCom::GetVal (36 bytes)
#if !defined(OPENBLOOD_HOST_TEST)
char *CSharedCom::GetVal(const char *pValName) const {
    return GetValPtr(pValName, CCOM_FORMAT_CHAR);
}
#endif

// 0x0010fda4: CSharedCom::GetValPtr (60 bytes)
char *CSharedCom::GetValPtr(const char *pValName, const CCOMFormat eFormat) const {
    ComValueInfo *pVal = GetpVal(pValName, 0);
    if (!pVal) {
        return 0;
    }
    return pVal->Data();
}

// 0x0010fde0: CSharedCom::GetVal (136 bytes)
int32 CSharedCom::GetVal(char *pDst, const char *pValName, const CCOMFormat eFormat) const {
    ComValueInfo *pVal = GetpVal(pValName, 0);
    if (!pVal) {
        return 0;
    }
    CCOMTypeCast *pType = pVal->lType;
    if (!(pType->eCComFormat & eFormat)) {
        ZDebugBreak();
    }
    memcpy(pDst, pVal->Data(), pVal->lDataLen);
    return pVal->lDataLen;
}

// 0x0010fe68: CSharedCom::AddValOfType (268 bytes)
void CSharedCom::AddValOfType(const char *pValName, const CCOMFormat eFormat, const CCOMType eCComType, const char *pVal, int32 lDataLen) {
    CCOMTypeCast *namedType = GetTypeCast(eCComType);
    if (!(namedType->eCComFormat & eFormat)) {
        ZDebugBreak();
    }
    const char *pVal1 = pVal;
    if (namedType->eCComType == CCOM_TYPE_PTR) {
        pVal1 = reinterpret_cast<const char *>(&pVal);
    }
    int32 lValNameLen = strlen(pValName) + 1;
    if (!lDataLen) {
        lDataLen = namedType->eLen;
        if (!lDataLen) {
            switch (namedType->eCComType) {
            case CCOM_TYPE_STRING:
            case CCOM_TYPE_FILE:
                lDataLen = strlen(pVal1) + 1;
                break;
            case CCOM_TYPE_DATA:
            case CCOM_TYPE_GEOMREFTAB:
                lDataLen = *reinterpret_cast<const int32 *>(pVal1);
                break;
            default:
                ZDebugBreak();
                break;
            }
        }
    }
    AddValOfType(pValName, lValNameLen, namedType->eCComType, lDataLen, pVal1);
}

// 0x0010ff74: CSharedCom::AddVal (264 bytes)
void CSharedCom::AddVal(const char *pValName, const CCOMFormat eFormat, const char *pVal, int32 lDataLen) {
    CCOMTypeCast *namedType = GetTypeCast(pValName);
    if (!(namedType->eCComFormat & eFormat)) {
        ZDebugBreak();
    }
    const char *pVal1 = pVal;
    if (namedType->eCComType == CCOM_TYPE_PTR) {
        pVal1 = reinterpret_cast<const char *>(&pVal);
    }
    int32 lValNameLen = strlen(pValName) + 1;
    if (!lDataLen) {
        lDataLen = namedType->eLen;
        if (!lDataLen) {
            switch (namedType->eCComType) {
            case CCOM_TYPE_STRING:
            case CCOM_TYPE_FILE:
                lDataLen = strlen(pVal1) + 1;
                break;
            case CCOM_TYPE_DATA:
            case CCOM_TYPE_GEOMREFTAB:
                lDataLen = *reinterpret_cast<const int32 *>(pVal1);
                break;
            default:
                ZDebugBreak();
                break;
            }
        }
    }
    AddValOfType(pValName, lValNameLen, namedType->eCComType, lDataLen, pVal1);
}

// 0x0011007c: CSharedCom::AddValOfType (124 bytes)
void CSharedCom::AddValOfType(const char *pValName, const int32 lValNameLen, const CCOMType CCTType, const int32 lDataLen, const char *pData) {
    AddValOfType(pValName, lValNameLen, GetTypeCast(CCTType), lDataLen, pData);
}

// 0x001100f8: CSharedCom::GetDataLen (52 bytes)
int32 CSharedCom::GetDataLen(const char *pValName) const {
    ComValueInfo *pVal = GetpVal(pValName, 0);
    if (!pVal) {
        return 0;
    }
    return pVal->lDataLen;
}

// 0x0011012c: CSharedCom::SameName (52 bytes)
bool CSharedCom::SameName(const char *pValName, const int32 lValNameLen, ComValueInfo *pVal) const {
    if (pVal->lNameLen != lValNameLen) {
        return false;
    }
    return memicmp(pValName, pVal->Name(), lValNameLen) == 0;
}

// 0x00110160: CSharedCom::GetTypeCast (228 bytes)
CCOMTypeCast *CSharedCom::GetTypeCast(const char *pValName) const {
    if (!pValName) {
        return 0;
    }
    int32 lNrTypes = 18;
    int32 lBestLen = 0;
    int32 lBestFit = -1;
    for (int32 a = 0; a != lNrTypes; a++) {
        int32 b = 0;
        for (; b != CCOMTypeTable[a].lTypeLen; b++) {
            if (pValName[b] != CCOMTypeTable[a].bLetters[3 - b]) {
                break;
            }
        }
        if (b == CCOMTypeTable[a].lTypeLen && lBestLen < b) {
            lBestLen = b;
            lBestFit = a;
        }
    }
    if (lBestFit != -1) {
        return &CCOMTypeTable[lBestFit];
    }
    return 0;
}

// 0x00110244: CSharedCom::GetTypeCast (64 bytes)
CCOMTypeCast *CSharedCom::GetTypeCast(const CCOMType eCComType) const {
    int32 lNrTypes = 18;
    for (int32 a = 0; a != lNrTypes; a++) {
        CCOMTypeCast *pTypeCast = &CCOMTypeTable[a];
        if (pTypeCast->eCComType == eCComType) {
            return pTypeCast;
        }
    }
    return 0;
}

// 0x00110284: CCom::CCom (88 bytes)
CCom::CCom() : m_OffsetAlloc(0, 0x4000, 16, m_OffsetAllocLinks) {
    m_pMemory = m_Memory;
}

// 0x001102dc: CCom::~CCom (72 bytes)
CCom::~CCom() {
    Clear();
}

// 0x00110324: CCom::~CCom (76 bytes)

// 0x00110370: CCom::Alloc (84 bytes)
void *CCom::Alloc(uint32 lSize) {
    lSize = (lSize + 7) & ~3;
    char *pBlock = m_pMemory + m_OffsetAlloc.Alloc(lSize, true);
    *reinterpret_cast<uint32 *>(pBlock) = lSize;
    return pBlock + sizeof(uint32);
}

// 0x001103c4: CCom::Free (44 bytes)
void CCom::Free(void *pMemory) {
    char *pBlock = static_cast<char *>(pMemory) - sizeof(uint32);
    m_OffsetAlloc.Free(pBlock - m_pMemory, *reinterpret_cast<uint32 *>(pBlock));
}

// 0x001103f0: CCom::Clear (64 bytes)
void CCom::Clear() {
    m_OffsetAlloc.Reset(0, 0x4000);
    m_ComDat.Clear();
    m_pMemory = m_Memory;
}

// 0x00110430: CCom::CopyAll (224 bytes)
void CCom::CopyAll(CCom *pCopyFrom) {
    REFTAB *pSourceComDat = &pCopyFrom->m_ComDat;
    if (pSourceComDat) {
        RefRun RRun;
        pSourceComDat->RunInitNxtRef(&RRun);
        REF Ref = pSourceComDat->RunNxtRef(&RRun);
        while (RRun._RunPtr) {
            ComValueInfo *pVal = reinterpret_cast<ComValueInfo *>(Ref);
            int32 totalsize = sizeof(ComValueInfo) + pVal->lNameLen + pVal->lDataLen;
            ComValueInfo *pNewInf = static_cast<ComValueInfo *>(Alloc(totalsize));
            memcpy(pNewInf, pVal, totalsize);
            m_ComDat.REFTAB::Add(reinterpret_cast<REF>(pNewInf));
            Ref = pSourceComDat->RunNxtRef(&RRun);
        }
    }
}

// 0x00110510: CCom::AddValOfType (196 bytes)
void CCom::AddValOfType(const char *pValName, const int32 lValNameLen, CCOMTypeCast *CCTCType, const int32 lDataLen, const char *pData) {
    RemoveVal(pValName, 0);
    ComValueInfo *pNewVal = static_cast<ComValueInfo *>(Alloc(sizeof(ComValueInfo) + lValNameLen + lDataLen));
    memcpy(pNewVal->Name(), pValName, lValNameLen);
    memcpy(reinterpret_cast<char *>(pNewVal + 1) + lValNameLen, pData, lDataLen);
    pNewVal->lType = CCTCType;
    pNewVal->lDataLen = lDataLen;
    pNewVal->lNameLen = lValNameLen;
    m_ComDat.Add(reinterpret_cast<REF>(pNewVal));
}

// 0x001105d4: CCom::RemoveVal (240 bytes)
bool CCom::RemoveVal(const char *pValName, int32 lValNameLen) {
    if (!lValNameLen) {
        lValNameLen = strlen(pValName) + 1;
    }
    if (&m_ComDat) {
        RefRun RRun;
        const_cast<REFTAB32 *>(&m_ComDat)->RunInitNxtRef(&RRun);
        REF Ref = const_cast<REFTAB32 *>(&m_ComDat)->RunNxtRef(&RRun);
        while (RRun._RunPtr) {
            if (SameName(pValName, lValNameLen, reinterpret_cast<ComValueInfo *>(Ref))) {
                Free(reinterpret_cast<ComValueInfo *>(Ref));
                const_cast<REFTAB32 *>(&m_ComDat)->RunDelRef(&RRun);
                return true;
            }
            Ref = const_cast<REFTAB32 *>(&m_ComDat)->RunNxtRef(&RRun);
        }
    }
    return false;
}

// 0x001106c4: CCom::Exists (200 bytes)
bool CCom::Exists(const char *pValName, int32 lValNameLen) const {
    if (!lValNameLen) {
        lValNameLen = strlen(pValName) + 1;
    }
    if (&m_ComDat) {
        RefRun RRun;
        const_cast<REFTAB32 *>(&m_ComDat)->RunInitNxtRef(&RRun);
        REF Ref = const_cast<REFTAB32 *>(&m_ComDat)->RunNxtRef(&RRun);
        while (RRun._RunPtr) {
            if (SameName(pValName, lValNameLen, reinterpret_cast<ComValueInfo *>(Ref))) {
                return true;
            }
            Ref = const_cast<REFTAB32 *>(&m_ComDat)->RunNxtRef(&RRun);
        }
    }
    return false;
}

// 0x0011078c: CCom::GetpVal (212 bytes)
ComValueInfo *CCom::GetpVal(const char *pValName, int32 lValNameLen) const {
    if (!lValNameLen) {
        lValNameLen = strlen(pValName) + 1;
    }
    if (&m_ComDat) {
        RefRun RRun;
        const_cast<REFTAB32 *>(&m_ComDat)->RunInitNxtRef(&RRun);
        REF Ref = const_cast<REFTAB32 *>(&m_ComDat)->RunNxtRef(&RRun);
        while (RRun._RunPtr) {
            if (SameName(pValName, lValNameLen, reinterpret_cast<ComValueInfo *>(Ref))) {
                return reinterpret_cast<ComValueInfo *>(Ref);
            }
            Ref = const_cast<REFTAB32 *>(&m_ComDat)->RunNxtRef(&RRun);
        }
    }
    return 0;
}

// 0x00110860: CGlobalCom::CGlobalCom (84 bytes)
CGlobalCom::CGlobalCom(void *pBuffer, int lBufferSize) {
    maxSize = lBufferSize;
    memory = static_cast<unsigned char *>(pBuffer);
    memoryWritePtr = 0;
}

// 0x001108b4: CGlobalCom::~CGlobalCom (36 bytes)
CGlobalCom::~CGlobalCom() {}

// 0x001108d8: CGlobalCom::~CGlobalCom (52 bytes)

// 0x0011090c: CGlobalCom::AddValOfType (168 bytes)
void CGlobalCom::AddValOfType(const char *pValName, const int32 lValNameLen, CCOMTypeCast *CCTCType, const int32 lDataLen, const char *pData) {
    char *buffer = static_cast<char *>(__builtin_alloca(sizeof(ComValueInfo) + lValNameLen + lDataLen));
    ComValueInfo *newVal = reinterpret_cast<ComValueInfo *>(buffer);
    memcpy(buffer + sizeof(ComValueInfo), pValName, lValNameLen);
    memcpy(buffer + sizeof(ComValueInfo) + lValNameLen, pData, lDataLen);
    newVal->lType = CCTCType;
    newVal->lDataLen = lDataLen;
    newVal->lNameLen = lValNameLen;
    Append(newVal);
}

// 0x001109b4: CGlobalCom::Append (248 bytes)
void CGlobalCom::Append(ComValueInfo *pNewVal) {
    uint32 sz = (pNewVal->lDataLen + pNewVal->lNameLen + sizeof(CGlobalComMemInfo) + sizeof(ComValueInfo) + 15) & ~15;
    CGlobalComMemInfo *gcmi = Find(pNewVal->Name(), pNewVal->lNameLen);
    bool alloc = false;
    if (gcmi) {
        if (gcmi->size != sz) {
            gcmi->used = false;
            alloc = true;
        }
    } else {
        alloc = true;
    }
    if (alloc) {
        if (maxSize < memoryWritePtr + sz) {
            Defrag();
            if (maxSize < memoryWritePtr + sz) {
                ZDebugBreak();
                return;
            }
        }
        gcmi = reinterpret_cast<CGlobalComMemInfo *>(memory + memoryWritePtr);
        memoryWritePtr += sz;
        gcmi->size = sz;
        gcmi->used = true;
    }
#if defined(OPENBLOOD_TARGET_PS2)
    memcpy(gcmi->Value(), pNewVal, sz - sizeof(CGlobalComMemInfo));
#else
    memcpy(gcmi->Value(), pNewVal, sizeof(ComValueInfo) + pNewVal->lNameLen + pNewVal->lDataLen);
#endif
}

// 0x00110aac: CGlobalCom::Defrag (144 bytes)
void CGlobalCom::Defrag() {
    uint32 readOffset = 0;
    uint32 writeOffset = 0;
    while (readOffset < memoryWritePtr) {
        CGlobalComMemInfo *source = reinterpret_cast<CGlobalComMemInfo *>(memory + readOffset);
        void *destination = memory + writeOffset;
        uint32 blockSize = source->size;
        readOffset += blockSize;
        if (source->used) {
            writeOffset += blockSize;
            if (readOffset != writeOffset) {
                memmove(destination, source, blockSize);
            }
        }
    }
    memoryWritePtr = writeOffset;
}

// 0x00110b3c: CGlobalCom::Find (172 bytes)
CGlobalComMemInfo *CGlobalCom::Find(const char *pValName, int32 lValNameLen) const {
    if (lValNameLen == 0) {
        lValNameLen = strlen(pValName) + 1;
    }
    uint32 offset = 0;
    while (offset < memoryWritePtr) {
        CGlobalComMemInfo *info = reinterpret_cast<CGlobalComMemInfo *>(memory + offset);
        offset += info->size;
        if (info->used && SameName(pValName, lValNameLen, info->Value())) {
            return info;
        }
    }
    return 0;
}

// 0x00110be8: CGlobalCom::EnumKeys (160 bytes)
bool CGlobalCom::EnumKeys(char *output, int maxlen, uint32 index) {
    uint32 ptr = 0;
    while (ptr < memoryWritePtr) {
        CGlobalComMemInfo *gcmi = reinterpret_cast<CGlobalComMemInfo *>(memory + ptr);
        ptr += gcmi->size;
        if (gcmi->used) {
            if (index == 0) {
                ComValueInfo *pVal = gcmi->Value();
                if (maxlen < pVal->lNameLen + 1) {
                    ZDebugBreak();
                }
                memcpy(output, pVal->Name(), pVal->lNameLen);
                output[pVal->lNameLen] = 0;
                return true;
            }
            index--;
        }
    }
    return false;
}

// 0x00110c88: CGlobalCom::GetpVal (40 bytes)
ComValueInfo *CGlobalCom::GetpVal(const char *pValName, int32 lValNameLen) const {
    CGlobalComMemInfo *info = Find(pValName, lValNameLen);
    if (!info) {
        return 0;
    }
    return info->Value();
}

// 0x00110cb0: CGlobalCom::RemoveVal (48 bytes)
bool CGlobalCom::RemoveVal(const char *pValName, int32 lValNameLen) {
    CGlobalComMemInfo *info = Find(pValName, lValNameLen);
    if (!info) {
        return false;
    }
    info->used = false;
    return true;
}

// 0x00110ce0: CGlobalCom::Exists (32 bytes)
bool CGlobalCom::Exists(const char *pValName, int32 lValNameLen) const {
    return Find(pValName, lValNameLen) != 0;
}

// 0x00110d00: CGlobalCom::Clear (8 bytes)
void CGlobalCom::Clear() {
    memoryWritePtr = 0;
}

// 0x00439988: CSharedCom::Get (24 bytes)
CComRead CSharedCom::Get(const char *szName) const {
    CComRead read(this, szName);
    return read;
}

// 0x004399a0: CSharedCom::operator[] (24 bytes)
CComRead CSharedCom::operator[](const char *szName) const {
    CComRead read(this, szName);
    return read;
}

