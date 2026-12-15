#include "engine/drawing/old/zdrawsortlist.h"
#include "engine/drawing/old/zoldviewbase.h"
#include "openblood/crt.h"

// 0x00278bd4: CompareEnters (28 bytes)
int CompareEnters(const void *pEntry1, const void *pEntry2) {
    const ZSortEntry *pFirst = static_cast<const ZSortEntry *>(pEntry1);
    const ZSortEntry *pSecond = static_cast<const ZSortEntry *>(pEntry2);
    uint32 lFirst = pFirst->m_lValue;
    uint32 lSecond = pSecond->m_lValue;
    if (lSecond < lFirst)
        return 1;
    return -1;
}

// 0x00278bf0: ZOldDrawSortListBase::GetDrawInfo (196 bytes)
void ZOldDrawSortListBase::GetDrawInfo(ZOldDrawInfo *pDrawInfo) {
    ZSortEntry *pDrawEntry = Entries();
    uint32 lLastSubListId = 0xffffffff;
    for (uint32 a = 0; a != m_lNrDrawEntries; a++) {
        ZPrimInstViewEntry *pPrimInstViewEntry = pDrawEntry->m_pPrimInstViewEntry;
        if (pPrimInstViewEntry) {
            if (lLastSubListId != pDrawEntry->SubListId()) {
                lLastSubListId = pDrawEntry->SubListId();
                if (lLastSubListId != ZSortEntry::SUBLIST_NONE) {
                    pDrawInfo->m_lNrSubList++;
                }
            }
            pDrawInfo->m_lNrPrimitives++;
            pPrimInstViewEntry->GetDrawInfo(pDrawEntry, pDrawInfo);
        }
        pDrawEntry++;
    }
}
// 0x00278cb4: ZOldDrawSortListBase::UpdatePrimInstanceEnters (616 bytes)
void ZOldDrawSortListBase::UpdatePrimInstanceEnters(ZSortEntry *pEnterEntries, uint32 lNrEnterEntries, ZOldViewBase *pViewBase) {
    ZSortEntry *pDrawEntriesStart = Entries();
    ZSortEntry *pDrawEntry = pDrawEntriesStart;
    uint32 a;
    ZSortEntry *pWriteEntries = pDrawEntriesStart;
    ZSortEntry *pCurrentEnterEntries;
    uint32 lNrDrawEntries;
    for (a = 0; a != m_lNrDrawEntries; a++) {
        ZPrimInstViewEntry *pPrimInstViewEntry = pDrawEntry->m_pPrimInstViewEntry;
        if (pPrimInstViewEntry->IsActive()) {
            uint32 lSubListIdMask = 1 << pDrawEntry->SubListId();
            if (pPrimInstViewEntry->m_lActiveIdLists & lSubListIdMask) {
                if (pPrimInstViewEntry->m_lControl & ZOldDrawResource::CONTROL_ANIMATED_TEXTURE) {
                    pPrimInstViewEntry->m_lActiveIdLists &= ~lSubListIdMask;
                    pViewBase->GetEnterEntry(&pEnterEntries[lNrEnterEntries], pPrimInstViewEntry, pDrawEntry->SubListId());
                    lNrEnterEntries++;
                } else {
                    *pWriteEntries = *pDrawEntry;
                    pWriteEntries++;
                }
            }
        }
        pDrawEntry++;
    }
    m_lNrDrawEntries = pWriteEntries - pDrawEntriesStart;
    pCurrentEnterEntries = pEnterEntries;
    pWriteEntries = pEnterEntries;
    for (a = 0; a != lNrEnterEntries; a++) {
        ZPrimInstViewEntry *pPrimInstViewEntry = pCurrentEnterEntries->m_pPrimInstViewEntry;
        if ((pPrimInstViewEntry->m_lActiveIdLists >> pCurrentEnterEntries->SubListId()) & 1) {
            *pWriteEntries = *pCurrentEnterEntries;
            pWriteEntries++;
        }
        pCurrentEnterEntries++;
    }
    lNrEnterEntries = pWriteEntries - pEnterEntries;
    if (lNrEnterEntries) {
        qsort(pEnterEntries, lNrEnterEntries, sizeof(ZSortEntry), CompareEnters);
        pCurrentEnterEntries = pEnterEntries + lNrEnterEntries - 1;
        pDrawEntry = pDrawEntriesStart + m_lNrDrawEntries - 1;
        lNrDrawEntries = m_lNrDrawEntries;
        pWriteEntries = pDrawEntry + lNrEnterEntries;
        m_lNrDrawEntries = lNrDrawEntries + lNrEnterEntries;
        if (lNrDrawEntries) {
            for (;;) {
                if (pCurrentEnterEntries->m_lValue > pDrawEntry->m_lValue) {
                    *pWriteEntries = *pCurrentEnterEntries;
                    pCurrentEnterEntries--;
                    if (--lNrEnterEntries == 0) {
                        break;
                    }
                } else {
                    *pWriteEntries = *pDrawEntry;
                    pDrawEntry--;
                    if (--lNrDrawEntries == 0) {
                        break;
                    }
                }
                pWriteEntries--;
            }
        }
        pCurrentEnterEntries = pEnterEntries;
        pWriteEntries = pDrawEntriesStart;
        for (a = 0; a != lNrEnterEntries; a++) {
            *pWriteEntries = *pCurrentEnterEntries;
            pCurrentEnterEntries++;
            pWriteEntries++;
        }
    }
}

