#ifndef OPENBLOOD_INCLUDE_ENGINE_ZSTDLIB_FASTLOOKUP_H
#define OPENBLOOD_INCLUDE_ENGINE_ZSTDLIB_FASTLOOKUP_H

#include "openblood/engine_types.h"

class ZValTree;
struct LINKREFTAB;

struct SFastLink {
    void *m_pLookup;
    int32 m_lLookupLen;
    uintptr m_lVal;
};

class CFastLookup2 {
public:
    explicit CFastLookup2(int32 lReftabSize);
    ~CFastLookup2();
    void Reset();
    void Set(const char *pLookup, uintptr lVal);
    void SetLowerCase(const char *pLookup, uintptr lVal);
    void Remove(const char *pLookup, int32 lLookupLen);
    void RemoveLowerCase(const char *pLookup);
    uintptr Get(const char *pLookup) const;
    uintptr GetLowerCase(const char *pLookup);

protected:
    SFastLink *FindFastLink(LINKREFTAB *pList, const char *pLookup, int32 lLookupLen) const;
    SFastLink *PrepareFastLink(const char *pLookup, int32 lLookupLen);
    int32 CalcChkSum(const char *pLookup, int32 lLookupLen) const;
    void Clear();

    ZValTree *m_pChkSumTree; // 0x00
    bool m_bStatic;          // 0x04
    bool m_bRuntime;         // 0x05
};

#endif
