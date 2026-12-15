#include "engine/zstdlib/fastlookup.h"
#include "engine/zstdlib/binarytrees.h"
#include "engine/zstdlib/reftab.h"
#include "engine/zstdlib/zstring.h"
#include "openblood/crt.h"

// 0x001129d4: CFastLookup2::CFastLookup2 (92 bytes)
CFastLookup2::CFastLookup2(int32 lReftabSize) {
    m_pChkSumTree = new ZValTree(lReftabSize);
    m_bStatic = false;
    m_bRuntime = false;
}

// 0x00112a30: CFastLookup2::~CFastLookup2 (76 bytes)
CFastLookup2::~CFastLookup2() {
    Clear();
    delete m_pChkSumTree;
}

// 0x00112a7c: CFastLookup2::Clear (216 bytes)
void CFastLookup2::Clear() {
    SValNode *pNode;
    while ((pNode = static_cast<SValNode *>(m_pChkSumTree->GetRoot())) != 0) {
        LINKREFTAB *pList = reinterpret_cast<LINKREFTAB *>(pNode->m_lVal);
        if (!m_bStatic) {
            if (pList) {
                RefRun RRun;
                pList->RunInitNxtRef(&RRun);
                REF *pRef = pList->RunNxtRefPtr(&RRun);
                while (pRef) {
                    delete reinterpret_cast<void *>(*pRef);
                    pRef = pList->RunNxtRefPtr(&RRun);
                }
            }
        }
        delete pList;
        m_pChkSumTree->Delete(pNode);
    }
    m_bStatic = false;
    m_bRuntime = false;
}

// 0x00112b54: CFastLookup2::Reset (20 bytes)
void CFastLookup2::Reset() {
    Clear();
}

// 0x00112b68: CFastLookup2::Set (144 bytes)
void CFastLookup2::Set(const char *pLookup, uintptr lVal) {
    char *pName = new char[strlen(pLookup) + 1];
    strcpy(pName, pLookup);
    uint32 lLookupLen = strlen(pName);
    SFastLink *pFastLink = PrepareFastLink(pName, lLookupLen);
    m_bRuntime = true;
    pFastLink->m_lLookupLen = lLookupLen;
    pFastLink->m_pLookup = pName;
    pFastLink->m_lVal = lVal;
}

// 0x00112bf8: CFastLookup2::SetLowerCase (124 bytes)
void CFastLookup2::SetLowerCase(const char *pLookup, uintptr lVal) {
    MYSTR str = pLookup;
    str.ToLower();
    Set(str, lVal);
}

// 0x00112c74: CFastLookup2::Remove (276 bytes)
void CFastLookup2::Remove(const char *pLookup, int32 lLookupLen) {
    if (lLookupLen == 0)
        lLookupLen = strlen(pLookup);
    int32 lChkSum = CalcChkSum(pLookup, lLookupLen);
    SValNode *pValNode = static_cast<SValNode *>(m_pChkSumTree->Search(lChkSum, 0));
    if (pValNode) {
        LINKREFTAB *pList = reinterpret_cast<LINKREFTAB *>(pValNode->m_lVal);
        if (pList) {
            SFastLink *pFastLink = FindFastLink(pList, pLookup, lLookupLen);
            if (pFastLink) {
                if (!m_bStatic)
                    delete pFastLink->m_pLookup;
                pList->DelRefPtr(reinterpret_cast<REF *>(pFastLink));
                if (pList->Count() == 0) {
                    delete pList;
                    m_pChkSumTree->Delete(pValNode);
                }
            }
        }
    }
}

// 0x00112d88: CFastLookup2::RemoveLowerCase (148 bytes)
void CFastLookup2::RemoveLowerCase(const char *pLookup) {
    uint32 lLookupLen = strlen(pLookup);
    MYSTR sName = pLookup;
    sName.ToLower();
    Remove(sName, lLookupLen);
}

// 0x00112e1c: CFastLookup2::GetLowerCase (116 bytes)
uintptr CFastLookup2::GetLowerCase(const char *pLookup) {
    MYSTR str = pLookup;
    str.ToLower();
    return Get(str);
}

// 0x00112e90: CFastLookup2::Get (152 bytes)
uintptr CFastLookup2::Get(const char *pLookup) const {
    uint32 lLookupLen = strlen(pLookup);
    int32 lChkSum = CalcChkSum(pLookup, lLookupLen);
    LINKREFTAB *pList = reinterpret_cast<LINKREFTAB *>(m_pChkSumTree->GetKeyVal(lChkSum));
    if (pList) {
        SFastLink *pFastLink = FindFastLink(pList, pLookup, lLookupLen);
        if (pFastLink)
            return pFastLink->m_lVal;
    }
    return 0;
}

// 0x004399c0: CFastLookup2::CalcChkSum (144 bytes)
int32 CFastLookup2::CalcChkSum(const char *pLookup, int32 lLookupLen) const {
    // The checksum is meant to wrap; the EE adds with addu, while a signed
    // overflow in C is undefined and lets the host compiler assume it cannot
    // happen. The 32-bit unsigned type produces the same EE instructions.
    uint32 lChkSum = static_cast<uint32>(lLookupLen);
    int32 l;
    uint32 a;
    int32 lCount = lLookupLen >> 2;
    const unsigned char *pBytes = reinterpret_cast<const unsigned char *>(pLookup);
    for (l = 0; l != lCount; l++) {
        a = (pBytes[l * 4 + 3] << 24) | (pBytes[l * 4 + 2] << 16) | (pBytes[l * 4 + 1] << 8) | pBytes[l * 4 + 0];
        lChkSum += a;
    }
    for (l = lLookupLen & ~3; l != lLookupLen; l++)
        lChkSum += pLookup[l];
    return lChkSum;
}

// 0x00439a50: CFastLookup2::FindFastLink (172 bytes)
SFastLink *CFastLookup2::FindFastLink(LINKREFTAB *pList, const char *pLookup, int32 lLookupLen) const {
    SFastLink *pFastLink = 0;
    if (pList) {
        RefRun RRun;
        pList->RunInitNxtRef(&RRun);
        REF *pRef = pList->RunNxtRefPtr(&RRun);
        while (pRef) {
            SFastLink *pLink = reinterpret_cast<SFastLink *>(pRef);
            if (pLink->m_lLookupLen == lLookupLen && memcmp(pLink->m_pLookup, pLookup, lLookupLen) == 0) {
                pFastLink = pLink;
                break;
            }
            pRef = pList->RunNxtRefPtr(&RRun);
        }
    }
    return pFastLink;
}

// 0x00439afc: CFastLookup2::PrepareFastLink (272 bytes)
SFastLink *CFastLookup2::PrepareFastLink(const char *pLookup, int32 lLookupLen) {
    SFastLink *pFastLink = 0;
    int32 lChkSum = CalcChkSum(pLookup, lLookupLen);
    LINKREFTAB *pList = reinterpret_cast<LINKREFTAB *>(m_pChkSumTree->GetKeyVal(lChkSum));
    if (pList == 0) {
        pList = new LINKREFTAB(4, 2);
        m_pChkSumTree->InsertKey(lChkSum, reinterpret_cast<intptr>(pList));
    } else {
        pFastLink = FindFastLink(pList, pLookup, lLookupLen);
    }
    if (pFastLink == 0) {
        pFastLink = reinterpret_cast<SFastLink *>(pList->Add(0) - 1);
    } else {
        if (!m_bStatic)
            delete pFastLink->m_pLookup;
        pFastLink->m_pLookup = 0;
    }
    return pFastLink;
}

