#ifndef OPENBLOOD_INCLUDE_ENGINE_DRAWING_OLD_ZDRAWSORTLIST_H
#define OPENBLOOD_INCLUDE_ENGINE_DRAWING_OLD_ZDRAWSORTLIST_H

#include "openblood/engine_types.h"
#include "engine/drawing/old/zoldviewentry.h"
#include "engine/system/debugbreak.h"
#include "openblood/crt.h"

struct ZOldDrawInfo;
class ZOldViewBase;

int CompareEnters(const void *pEntry1, const void *pEntry2);

class ZOldDrawSortListBase {
public:
    ZOldDrawSortListBase() { m_lNrDrawEntries = 0; }
    virtual ZSortEntry *Entries() = 0;
    virtual ZSortEntry *EntriesEnd() = 0;
    virtual uint32 GetSize() const = 0;
    uint32 Count() const { return m_lNrDrawEntries; }
    void Clear() { m_lNrDrawEntries = 0; }
    void GetDrawInfo(ZOldDrawInfo *pDrawInfo);
    void UpdatePrimInstanceEnters(ZSortEntry *pEnterEntries, uint32 lNrEnterEntries, ZOldViewBase *pViewBase);

protected:
    uint32 m_lNrDrawEntries; // 0x4
};

template <int N> class ZOldDrawSortList : public ZOldDrawSortListBase {
public:
    ZOldDrawSortList() { memset(m_DrawEntries, 0, sizeof(m_DrawEntries)); }
    virtual ZSortEntry *Entries() { return m_DrawEntries; }
    virtual ZSortEntry *EntriesEnd() { return m_DrawEntries + m_lNrDrawEntries; }
    virtual uint32 GetSize() const { return N; }
    void Reset() {
        m_lNrDrawEntries = 0;
        memset(m_DrawEntries, 0, sizeof(m_DrawEntries));
    }
    void Validate() const {
        uint32 lLastValue = 0;
        for (uint32 i = 0; i != m_lNrDrawEntries; i++) {
            if (m_DrawEntries[i].m_lValue < lLastValue) {
                ZDebugBreak();
            }
            lLastValue = m_DrawEntries[i].m_lValue;
        }
    }
    ZSortEntry *Add() { return &m_DrawEntries[m_lNrDrawEntries++]; }

protected:
    ZSortEntry m_DrawEntries[N] __attribute__((aligned(16))); // 0x10
};

template <int N> struct ZSortEntryList {
    ZSortEntryList() { m_lNrEntries = 0; }
    uint32 Count() const { return m_lNrEntries; }
    ZSortEntry *Add() { return &m_Entries[m_lNrEntries++]; }

    uint32 m_lNrEntries; // 0x0
    ZSortEntry m_Entries[N] __attribute__((aligned(16))); // 0x10
};

struct ZSortEntryControler {
    ZSortEntryList<4096> m_Main; // 0x0
    ZSortEntryList<256> m_1stPersonEndLayer; // 0x8010
    ZSortEntryList<768> m_Bloom; // 0x8820
    ZSortEntryList<256> m_ZBlur; // 0xa030
};

typedef char check_zolddrawsortlist4096_size[(sizeof(void *) != 4 || (sizeof(ZOldDrawSortList<4096>) == 0x8010)) ? 1 : -1];
typedef char check_zsortentrycontroler_size[(sizeof(void *) != 4 || (sizeof(ZSortEntryControler) == 0xa840)) ? 1 : -1];

#endif
