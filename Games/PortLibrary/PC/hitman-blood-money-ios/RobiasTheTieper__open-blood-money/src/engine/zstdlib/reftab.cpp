#include "engine/zstdlib/reftab.h"
#include "engine/globals/globals.h"
#include "engine/system/sysinterface.h"
#include "engine/system/debugbreak.h"
#include "engine/zstdlib/zstring.h"
#include "openblood/crt.h"

// 0x00117264: REFTAB::REFTAB (60 bytes)
REFTAB::REFTAB(int32 pPoolSize, int32 pUserData) {
    TabBlockPtr = 0;
    EleCount = 0;
    TabFirstPtr = 0;
    if (pPoolSize <= 0)
        pPoolSize = 1;
    m_lRefsPrBlk = pPoolSize;
    EleSize = pUserData + 1;
    BlkSize = EleSize * m_lRefsPrBlk;
}

// 0x001172dc: REFTAB::~REFTAB (36 bytes)
REFTAB::~REFTAB() {
    REFTAB::ClearThis();
}

// 0x00117358: REFTAB::Add (200 bytes)
REF *REFTAB::Add(REF Ref) {
    if (!TabFirstPtr || TabBlockPtr->_Cou == BlkSize) {
        TabBlk *newBlock = NewBlock();
        newBlock->_Next = 0;
        if (!TabFirstPtr) {
            TabFirstPtr = newBlock;
            newBlock->_Prev = 0;
            TabBlockPtr = TabFirstPtr;
        } else {
            TabBlockPtr->_Next = newBlock;
            newBlock->_Prev = TabBlockPtr;
            TabBlockPtr = newBlock;
        }
        TabBlockPtr->_Cou = 0;
    }
    TabBlk *block = TabBlockPtr;
    REF *slot = reinterpret_cast<REF *>(block + 1) + block->_Cou;
    *slot = Ref;
    block->_Cou += EleSize;
    EleCount++;
    return slot + 1;
}

// 0x00117420: REFTAB::AddUnique (96 bytes)
REF *REFTAB::AddUnique(REF Ref) {
    REF *existing = Find(Ref);
    if (existing)
        return existing + 1;
    return Add(Ref);
}

// 0x00117480: REFTAB::Clear (20 bytes)
void REFTAB::Clear() {
    REFTAB::ClearThis();
}

// 0x00117494: REFTAB::ClearThis (96 bytes)
void REFTAB::ClearThis() {
    TabBlk *next;
    for (TabBlk *block = TabFirstPtr; block; block = next) {
        next = block->_Next;
        DeleteBlock(block);
    }
    EleCount = 0;
    TabFirstPtr = 0;
}

// 0x001174f4: REFTAB::DeleteBlock (24 bytes)
void REFTAB::DeleteBlock(TabBlk *pTabBlk) {
    operator delete(pTabBlk);
}

// 0x0011750c: REFTAB::NewBlock (32 bytes)
TabBlk *REFTAB::NewBlock() {
    TabBlk *pBlock = static_cast<TabBlk *>(operator new(sizeof(TabBlk) + BlkSize * sizeof(REF)));
#if !defined(OPENBLOOD_TARGET_PS2)
    if (!pBlock) {
        fprintf(stderr, "reftab: block allocation failed for %p (%d refs)\n", static_cast<const void *>(this), static_cast<int>(BlkSize));
    }
#endif
    return pBlock;
}

// 0x0011752c: REFTAB::Count (8 bytes)
int32 REFTAB::Count() const {
    return EleCount;
}

// 0x00117534: REFTAB::Size (8 bytes)
uint32 REFTAB::Size() const {
    return EleSize;
}

// 0x0011753c: REFTAB::PoolSize (8 bytes)
uint32 REFTAB::PoolSize() {
    return m_lRefsPrBlk;
}

// 0x00117544: REFTAB::DelRefPtr (116 bytes)
void REFTAB::DelRefPtr(REF *RefPtr) {
    if (!this)
        return;
    RefRun run;
    RunInitNxtRef(&run);
    for (;;) {
        REF *ref = RunNxtRefPtr(&run);
        if (!ref)
            return;
        if (ref == RefPtr)
            break;
    }
    RunDelRef(&run);
}

// 0x001175b8: REFTAB::Exists (112 bytes)
bool REFTAB::Exists(REF RemRef) const {
    if (this) {
        RefRun run;
        RunInitNxtRef(&run);
        for (REF ref = RunNxtRef(&run); run._RunPtr; ref = RunNxtRef(&run)) {
            if (ref == RemRef)
                return true;
        }
    }
    return false;
}

// 0x00117628: REFTAB::Exists (112 bytes)
bool REFTAB::Exists(REF *RemRef) const {
    if (this) {
        RefRun run;
        RunInitNxtRef(&run);
        for (const REF *ref = RunNxtRefPtr(&run); ref; ref = RunNxtRefPtr(&run)) {
            if (ref == RemRef)
                return true;
        }
    }
    return false;
}

// 0x00117698: REFTAB::GetIndex (128 bytes)
uint32 REFTAB::GetIndex(REF InputRef) const {
    uint32 index = 0;
    if (this) {
        RefRun run;
        RunInitNxtRef(&run);
        for (REF ref = RunNxtRef(&run); run._RunPtr; ref = RunNxtRef(&run)) {
            if (ref == InputRef)
                return index;
            index++;
        }
    }
    return -1;
}

// 0x00117718: REFTAB::Find (112 bytes)
REF *REFTAB::Find(REF RemRef) {
    if (this) {
        RefRun run;
        RunInitNxtRef(&run);
        for (REF *ref = RunNxtRefPtr(&run); ref; ref = RunNxtRefPtr(&run)) {
            if (*ref == RemRef)
                return ref;
        }
    }
    return 0;
}

// 0x00117788: REFTAB::GetRefNr (88 bytes)
REF REFTAB::GetRefNr(int32 lRefNo) const {
    if (lRefNo >= EleCount) {
        return 0;
    }
    int32 refsPerBlock = m_lRefsPrBlk & REFTAB_RefsPrBlkMask;
    TabBlk *block = TabFirstPtr;
    while (lRefNo >= refsPerBlock) {
        block = block->_Next;
        lRefNo -= refsPerBlock;
    }
    return reinterpret_cast<REF *>(block + 1)[EleSize * lRefNo];
}

// 0x001177e0: REFTAB::GetRefPtrNr (84 bytes)
REF *REFTAB::GetRefPtrNr(int32 lRefNo) const {
    if (lRefNo >= EleCount) {
        return 0;
    }
    int32 refsPerBlock = m_lRefsPrBlk & REFTAB_RefsPrBlkMask;
    TabBlk *block = TabFirstPtr;
    while (lRefNo >= refsPerBlock) {
        block = block->_Next;
        lRefNo -= refsPerBlock;
    }
    return reinterpret_cast<REF *>(block + 1) + EleSize * lRefNo;
}

// 0x00117834: REFTAB::Remove (36 bytes)
void REFTAB::Remove(REF RemRef) {
    RemoveIfExists(RemRef);
}

// 0x00117858: REFTAB::RemoveIfExists (132 bytes)
bool REFTAB::RemoveIfExists(REF RemRef) {
    if (this) {
        RefRun run;
        RunInitNxtRef(&run);
        for (REF ref = RunNxtRef(&run); run._RunPtr; ref = RunNxtRef(&run)) {
            if (ref == RemRef) {
                RunDelRef(&run);
                return true;
            }
        }
    }
    return false;
}

// 0x001178dc: REFTAB::RunInitNxtRef (44 bytes)
void REFTAB::RunInitNxtRef(RefRun *RRun) {
    RRun->_RunCou = 0;
    RRun->_RunDir = 1;
    RRun->_RunPtr = TabFirstPtr;
    m_lRefsPrBlk &= REFTAB_RefsPrBlkMask;
}

// 0x00117908: REFTAB::RunInitNxtRef (24 bytes)
void REFTAB::RunInitNxtRef(RefRun *RRun) const {
    RRun->_RunPtr = TabFirstPtr;
    RRun->_RunDir = 1;
    RRun->_RunCou = 0;
}

// 0x00117920: REFTAB::RunInitPrevRef (60 bytes)
void REFTAB::RunInitPrevRef(RefRun *RRun) {
    RRun->_RunPtr = TabBlockPtr;
    RRun->_RunDir = -1;
    if (TabBlockPtr != 0) {
        RRun->_RunCou = TabBlockPtr->_Cou;
    } else {
        RRun->_RunCou = 0;
    }
    m_lRefsPrBlk &= REFTAB_RefsPrBlkMask;
}

// 0x0011795c: REFTAB::RunInitPrevRef (44 bytes)
void REFTAB::RunInitPrevRef(RefRun *RRun) const {
    RRun->_RunPtr = TabBlockPtr;
    RRun->_RunDir = -1;
    if (TabBlockPtr != 0) {
        RRun->_RunCou = TabBlockPtr->_Cou;
    }
}

// 0x00117988: REFTAB::RunNxtRef (52 bytes)
REF REFTAB::RunNxtRef(RefRun *RRun) {
    const REF *ref = RunNxtRefPtr(RRun);
    return ref ? *ref : 0;
}

// 0x001179bc: REFTAB::RunNxtRef (52 bytes)
REF REFTAB::RunNxtRef(RefRun *RRun) const {
    const REF *ref = RunNxtRefPtr(RRun);
    return ref ? *ref : 0;
}

// 0x001179f0: REFTAB::RunNxtRefPtr (116 bytes)
REF *REFTAB::RunNxtRefPtr(RefRun *RRun) {
    if (RRun->_RunCou == BlkSize) {
        RRun->_RunCou = 0;
        RRun->_RunPtr = RRun->_RunPtr->_Next;
    }
    TabBlk *block = RRun->_RunPtr;
    if (block == 0) {
        return 0;
    }
    int32 index = RRun->_RunCou;
    if (index == TabBlockPtr->_Cou && block->_Next == 0) {
        RRun->_RunPtr = 0;
        return 0;
    }
    RRun->_RunCou = index + EleSize;
    return reinterpret_cast<REF *>(block + 1) + index;
}

// 0x00117a64: REFTAB::RunNxtRefPtr (116 bytes)
const REF *REFTAB::RunNxtRefPtr(RefRun *RRun) const {
    if (RRun->_RunCou == BlkSize) {
        RRun->_RunCou = 0;
        RRun->_RunPtr = RRun->_RunPtr->_Next;
    }
    TabBlk *block = RRun->_RunPtr;
    if (block == 0) {
        return 0;
    }
    int32 index = RRun->_RunCou;
    if (index == TabBlockPtr->_Cou && block->_Next == 0) {
        RRun->_RunPtr = 0;
        return 0;
    }
    RRun->_RunCou = index + EleSize;
    return reinterpret_cast<REF *>(block + 1) + index;
}

// 0x00117ad8: REFTAB::RunPrevRef (52 bytes)
REF REFTAB::RunPrevRef(RefRun *RRun) {
    const REF *ref = RunPrevRefPtr(RRun);
    return ref ? *ref : 0;
}

// 0x00117b0c: REFTAB::RunPrevRef (52 bytes)
REF REFTAB::RunPrevRef(RefRun *RRun) const {
    const REF *ref = RunPrevRefPtr(RRun);
    return ref ? *ref : 0;
}

// 0x00117b40: REFTAB::RunPrevRefPtr (88 bytes)
REF *REFTAB::RunPrevRefPtr(RefRun *RRun) {
    TabBlk *block = RRun->_RunPtr;
    if (block == 0) {
        return 0;
    }
    RRun->_RunCou -= EleSize;
    if (RRun->_RunCou < 0) {
        TabBlk *previous = block->_Prev;
        RRun->_RunPtr = previous;
        if (previous == 0) {
            return 0;
        }
        RRun->_RunCou = BlkSize - EleSize;
    }
    return reinterpret_cast<REF *>(RRun->_RunPtr + 1) + RRun->_RunCou;
}

// 0x00117b98: REFTAB::RunPrevRefPtr (88 bytes)
const REF *REFTAB::RunPrevRefPtr(RefRun *RRun) const {
    TabBlk *block = RRun->_RunPtr;
    if (block == 0) {
        return 0;
    }
    RRun->_RunCou -= EleSize;
    if (RRun->_RunCou < 0) {
        TabBlk *previous = block->_Prev;
        RRun->_RunPtr = previous;
        if (previous == 0) {
            return 0;
        }
        RRun->_RunCou = BlkSize - EleSize;
    }
    return reinterpret_cast<REF *>(RRun->_RunPtr + 1) + RRun->_RunCou;
}

// 0x00117bf0: REFTAB::RunDelRef (328 bytes)
void REFTAB::RunDelRef(RefRun *RRun) {
    EleCount--;
    TabBlockPtr->_Cou -= EleSize;
    if (RRun->_RunDir > 0) {
        RRun->_RunCou -= EleSize;
        if (RRun->_RunCou < 0) {
            RRun->_RunCou = BlkSize - EleSize;
            RRun->_RunPtr = RRun->_RunPtr->_Prev;
        }
    }
    if (EleCount) {
        void *LastPtr = reinterpret_cast<REF *>(TabBlockPtr + 1) + TabBlockPtr->_Cou;
        void *CurPtr = reinterpret_cast<REF *>(RRun->_RunPtr + 1) + RRun->_RunCou;
#if defined(OPENBLOOD_TARGET_PS2)
        if (LastPtr != CurPtr)
            memcpy(CurPtr, LastPtr, EleSize << 2);
        else
            memset(CurPtr, 0x55, EleSize << 2);
#else
        // An entry is EleSize REF slots (Add, NewBlock); the original's byte
        // count assumes 4-byte REFs. With 8-byte REFs the last entry moved
        // into the hole lost the back half of its user data: a map icon kept
        // the deleted entry's iIconIndex (SIconInstance's sits past the first
        // 16 bytes), so people killed earlier showed as alive on the map again
        // once another icon was removed.
        if (LastPtr != CurPtr)
            memcpy(CurPtr, LastPtr, EleSize * sizeof(REF));
        else
            memset(CurPtr, 0x55, EleSize * sizeof(REF));
#endif
    }
    if (TabBlockPtr->_Cou == 0) {
        TabBlk *pBlock = TabBlockPtr;
        TabBlk *pPrev = TabBlockPtr->_Prev;
        TabBlockPtr = pPrev;
        if (pPrev) {
            if (pBlock == RRun->_RunPtr) {
                RRun->_RunPtr = pPrev;
                RRun->_RunCou = BlkSize;
            }
            TabBlockPtr->_Next = 0;
        } else {
            TabFirstPtr = 0;
            RRun->_RunPtr = 0;
            if (EleCount)
                ZDebugBreak();
        }
        DeleteBlock(pBlock);
    }
}

// 0x00117d38: REFTAB::RunToRefPtr (24 bytes)
REF *REFTAB::RunToRefPtr(RefRun *RRun) {
    return reinterpret_cast<REF *>(RRun->_RunPtr + 1) + RRun->_RunCou;
}

// 0x00117d50: REFTAB32::REFTAB32 (56 bytes)
REFTAB32::REFTAB32() : REFTAB(0x20, 0) {
}

// 0x00117d88: REFTAB32::~REFTAB32 (56 bytes)
REFTAB32::~REFTAB32() {
    ClearThis();
}

// 0x00117dfc: REFTAB32::DeleteBlock (48 bytes)
void REFTAB32::DeleteBlock(TabBlk *pTabBlk) {
    if (pTabBlk != reinterpret_cast<TabBlk *>(m_FirstTab)) {
        operator delete(pTabBlk);
    }
}

// 0x00117e2c: REFTAB32::NewBlock (100 bytes)
TabBlk *REFTAB32::NewBlock() {
    if (TabFirstPtr == 0) {
        return reinterpret_cast<TabBlk *>(m_FirstTab);
    }
    TabBlk *block = static_cast<TabBlk *>(operator new(sizeof(TabBlk) + BlkSize * sizeof(REF)));
    memset(block, 0x22, sizeof(TabBlk) + BlkSize * sizeof(REF));
    return block;
}

// 0x00117e90: STATICREFTAB::STATICREFTAB (104 bytes)
STATICREFTAB::STATICREFTAB(int32 RefsPrBlk, int32 Exsize) : REFTAB(RefsPrBlk, Exsize + 1) {
    m_pFreeStack = new REFTAB(m_lRefsPrBlk & REFTAB_RefsPrBlkMask, 0);
}

// 0x00117ef8: STATICREFTAB::~STATICREFTAB (80 bytes)
STATICREFTAB::~STATICREFTAB() {
    delete m_pFreeStack;
}

// 0x00117f9c: STATICREFTAB::Add (388 bytes)
REF *STATICREFTAB::Add(REF Ref) {
    REF Ref1;
    REF *pRef;
    RefRun RRun;
    TabBlk *pTab;
    EleCount++;
    if (m_pFreeStack->Count() == 0) {
        TabBlk *NewTabBlockPtr = NewBlock();
        NewTabBlockPtr->_Prev = 0;
        NewTabBlockPtr->_Next = TabFirstPtr;
        NewTabBlockPtr->_Cou = 0;
        if (TabFirstPtr)
            TabFirstPtr->_Prev = NewTabBlockPtr;
        TabFirstPtr = NewTabBlockPtr;
        REF *pRef = reinterpret_cast<REF *>(NewTabBlockPtr + 1);
        int32 lRefsPrBlk = m_lRefsPrBlk & REFTAB_RefsPrBlkMask;
        for (int32 i = 0; i != lRefsPrBlk; i++) {
            m_pFreeStack->Add(reinterpret_cast<REF>(pRef));
            pRef[EleSize - 1] = reinterpret_cast<REF>(NewTabBlockPtr);
            pRef += EleSize;
        }
    }
    if (m_pFreeStack) {
        m_pFreeStack->RunInitNxtRef(&RRun);
        Ref1 = m_pFreeStack->RunNxtRef(&RRun);
        while (RRun._RunPtr) {
            pRef = reinterpret_cast<REF *>(Ref1);
            m_pFreeStack->RunDelRef(&RRun);
            break;
        }
    }
    pTab = *reinterpret_cast<TabBlk **>(pRef + EleSize - 1);
    pTab->_Cou++;
    *pRef = Ref;
    return pRef + 1;
}

// 0x00118120: STATICREFTAB::AddUnique (12 bytes)
REF *STATICREFTAB::AddUnique(REF Ref) {
    ZDebugBreak();
    return 0;
}

// 0x0011812c: STATICREFTAB::Clear (40 bytes)
void STATICREFTAB::Clear() {
    STATICREFTAB::ClearThis();
    REFTAB::Clear();
}

// 0x00118154: STATICREFTAB::ClearThis (64 bytes)
void STATICREFTAB::ClearThis() {
    if (m_pFreeStack) {
        delete m_pFreeStack;
        m_pFreeStack = 0;
    }
}

// 0x00118194: STATICREFTAB::Count (8 bytes)
int32 STATICREFTAB::Count() const {
    return EleCount;
}

// 0x0011819c: STATICREFTAB::DelRefPtr (284 bytes)
void STATICREFTAB::DelRefPtr(REF *pRef) {
    EleCount--;
    TabBlk *pTab = reinterpret_cast<TabBlk *>(pRef[EleSize - 1]);
    if (!--pTab->_Cou) {
        if (pTab->_Prev)
            pTab->_Prev->_Next = pTab->_Next;
        else
            TabFirstPtr = pTab->_Next;
        if (pTab->_Next)
            pTab->_Next->_Prev = pTab->_Prev;
        if (m_pFreeStack) {
            RefRun RRun;
            m_pFreeStack->RunInitNxtRef(&RRun);
            for (REF Ref = m_pFreeStack->RunNxtRef(&RRun); RRun._RunPtr; Ref = m_pFreeStack->RunNxtRef(&RRun)) {
                if (reinterpret_cast<TabBlk *>(reinterpret_cast<REF *>(Ref)[EleSize - 1]) == pTab)
                    m_pFreeStack->RunDelRef(&RRun);
            }
        }
        DeleteBlock(pTab);
    } else {
        m_pFreeStack->Add(reinterpret_cast<REF>(pRef));
    }
}

// 0x001182b8: STATICREFTAB::Exists (12 bytes)
bool STATICREFTAB::Exists(REF Ref) {
    ZDebugBreak();
    return false;
}

// 0x001182c4: STATICREFTAB::Find (12 bytes)
REF *STATICREFTAB::Find(REF Ref) {
    ZDebugBreak();
    return 0;
}

// 0x001182d0: STATICREFTAB::GetRefNr (12 bytes)
REF STATICREFTAB::GetRefNr(int32 lRefNo) {
    ZDebugBreak();
    return 0;
}

// 0x001182dc: STATICREFTAB::GetRefPtrNr (12 bytes)
REF *STATICREFTAB::GetRefPtrNr(int32 lRefNo) {
    ZDebugBreak();
    return 0;
}

// 0x001182e8: STATICREFTAB::Remove (12 bytes)
void STATICREFTAB::Remove(REF Ref) {
    ZDebugBreak();
}

// 0x001182f4: STATICREFTAB::RemoveIfExists (12 bytes)
bool STATICREFTAB::RemoveIfExists(REF Ref) {
    ZDebugBreak();
    return false;
}

// 0x00118300: STATICREFTAB::RunDelRef (12 bytes)
void STATICREFTAB::RunDelRef(RefRun *RRun) {
    ZDebugBreak();
}

// 0x0011830c: STATICREFTAB::RunInitNxtRef (12 bytes)
void STATICREFTAB::RunInitNxtRef(RefRun *RRun) {
    ZDebugBreak();
}

// 0x00118318: STATICREFTAB::RunInitNxtRef (12 bytes)
void STATICREFTAB::RunInitNxtRef(RefRun *RRun) const {
    ZDebugBreak();
}

// 0x00118324: STATICREFTAB::RunInitPrevRef (12 bytes)
void STATICREFTAB::RunInitPrevRef(RefRun *RRun) {
    ZDebugBreak();
}

// 0x00118330: STATICREFTAB::RunInitPrevRef (12 bytes)
void STATICREFTAB::RunInitPrevRef(RefRun *RRun) const {
    ZDebugBreak();
}

// 0x0011833c: STATICREFTAB::RunNxtRef (12 bytes)
REF STATICREFTAB::RunNxtRef(RefRun *RRun) {
    ZDebugBreak();
    return 0;
}

// 0x00118348: STATICREFTAB::RunNxtRef (12 bytes)
REF STATICREFTAB::RunNxtRef(RefRun *RRun) const {
    ZDebugBreak();
    return 0;
}

// 0x00118354: STATICREFTAB::RunNxtRefPtr (12 bytes)
REF *STATICREFTAB::RunNxtRefPtr(RefRun *RRun) {
    ZDebugBreak();
    return 0;
}

// 0x00118360: STATICREFTAB::RunNxtRefPtr (12 bytes)
const REF *STATICREFTAB::RunNxtRefPtr(RefRun *RRun) const {
    ZDebugBreak();
    return 0;
}

// 0x0011836c: STATICREFTAB::RunPrevRef (12 bytes)
REF STATICREFTAB::RunPrevRef(RefRun *RRun) {
    ZDebugBreak();
    return 0;
}

// 0x00118378: STATICREFTAB::RunPrevRef (12 bytes)
REF STATICREFTAB::RunPrevRef(RefRun *RRun) const {
    ZDebugBreak();
    return 0;
}

// 0x00118384: STATICREFTAB::RunPrevRefPtr (12 bytes)
REF *STATICREFTAB::RunPrevRefPtr(RefRun *RRun) {
    ZDebugBreak();
    return 0;
}

// 0x00118390: STATICREFTAB::RunPrevRefPtr (12 bytes)
const REF *STATICREFTAB::RunPrevRefPtr(RefRun *RRun) const {
    ZDebugBreak();
    return 0;
}

// 0x0011839c: LINKREFTAB::LINKREFTAB (64 bytes)
LINKREFTAB::LINKREFTAB(int32 RefsPrBlk, int32 Exsize) : REFTAB(RefsPrBlk, Exsize + 2) {
    FreeStack = 0;
    First = 0;
    Last = 0;
}

// 0x0011841c: LINKREFTAB::~LINKREFTAB (80 bytes)
LINKREFTAB::~LINKREFTAB() {
    if (FreeStack)
        RemoveFreeStack();
    FreeStack = 0;
    First = 0;
    Last = 0;
}

// 0x00118510: LINKREFTAB::GetRefNr (116 bytes)
REF LINKREFTAB::GetRefNr(int32 lRefNo) {
    if (this) {
        RefRun run;
        RunInitNxtRef(&run);
        for (REF ref = RunNxtRef(&run); run._RunPtr; ref = RunNxtRef(&run)) {
            if (lRefNo-- == 0)
                return ref;
        }
    }
    return 0;
}

// 0x00118584: LINKREFTAB::GetRefPtrNr (112 bytes)
REF *LINKREFTAB::GetRefPtrNr(int32 lRefNo) {
    if (this) {
        RefRun run;
        RunInitNxtRef(&run);
        for (REF *ref = RunNxtRefPtr(&run); ref; ref = RunNxtRefPtr(&run)) {
            if (lRefNo-- == 0)
                return ref;
        }
    }
    return 0;
}

// 0x001185f4: LINKREFTAB::Count (76 bytes)
int32 LINKREFTAB::Count() const {
    if (!FreeStack)
        return EleCount;
    return EleCount - FreeStack->Count();
}

// 0x00118640: LINKREFTAB::Clear (40 bytes)
void LINKREFTAB::Clear() {
    LINKREFTAB::ClearThis();
    REFTAB::Clear();
}

// 0x00118668: LINKREFTAB::ClearThis (68 bytes)
void LINKREFTAB::ClearThis() {
    if (FreeStack)
        RemoveFreeStack();
    FreeStack = 0;
    First = 0;
    Last = 0;
}

// 0x001186ac: LINKREFTAB::InsertBefore (336 bytes)
REF *LINKREFTAB::InsertBefore(REF *pBeforeRef, REF Ref) {
    REF *pRef;
    if (FreeStack) {
        RefRun RRun;
        FreeStack->RunInitNxtRef(&RRun);
        REF FreeRef = FreeStack->RunNxtRef(&RRun);
        while (RRun._RunPtr) {
            pRef = reinterpret_cast<REF *>(reinterpret_cast<PrevNext *>(FreeRef) + 1) - EleSize;
            FreeStack->RunDelRef(&RRun);
            break;
        }
        *pRef = Ref;
        if (FreeStack->Count() == 0) {
            RemoveFreeStack();
            FreeStack = 0;
        }
    } else {
        pRef = REFTAB::Add(Ref) - 1;
    }
    PrevNext *PNPtr = reinterpret_cast<PrevNext *>(pRef + EleSize) - 1;
    PNPtr->Prev = 0;
    PNPtr->Next = 0;
    PrevNext *pBeforePN = reinterpret_cast<PrevNext *>(pBeforeRef + EleSize) - 1;
    if (pBeforePN) {
        PNPtr->Prev = pBeforePN->Prev;
        PNPtr->Next = pBeforePN;
        if (PNPtr->Prev)
            PNPtr->Prev->Next = PNPtr;
        else
            First = PNPtr;
        pBeforePN->Prev = PNPtr;
    } else {
        PNPtr->Prev = Last;
        PNPtr->Next = 0;
        if (Last)
            Last->Next = PNPtr;
        else
            First = PNPtr;
        Last = PNPtr;
    }
    return pRef + 1;
}

// 0x001187fc: LINKREFTAB::Add (272 bytes)
REF *LINKREFTAB::Add(REF Ref) {
    REF *pRef;
    if (FreeStack) {
        RefRun RRun;
        FreeStack->RunInitNxtRef(&RRun);
        REF free = FreeStack->RunNxtRef(&RRun);
        while (RRun._RunPtr) {
            pRef = reinterpret_cast<REF *>(reinterpret_cast<PrevNext *>(free) + 1) - EleSize;
            FreeStack->RunDelRef(&RRun);
            break;
        }
        *pRef = Ref;
        if (FreeStack->Count() == 0) {
            RemoveFreeStack();
            FreeStack = 0;
        }
    } else {
        pRef = REFTAB::Add(Ref) - 1;
    }
    PrevNext *links = reinterpret_cast<PrevNext *>(pRef + EleSize) - 1;
    links->Prev = 0;
    links->Next = 0;
    links->Prev = Last;
    if (Last)
        Last->Next = links;
    else
        First = links;
    Last = links;
    return pRef + 1;
}

// 0x0011890c: LINKREFTAB::RemoveFreeStack (48 bytes)
void LINKREFTAB::RemoveFreeStack() {
    delete FreeStack;
}

// 0x0011893c: LINKREFTAB::AddEnd (36 bytes)
REF *LINKREFTAB::AddEnd(REF Ref) {
    return Add(Ref);
}

// 0x00118960: LINKREFTAB::AddStart (272 bytes)
REF *LINKREFTAB::AddStart(REF Ref) {
    REF *pRef;
    if (FreeStack) {
        RefRun RRun;
        FreeStack->RunInitNxtRef(&RRun);
        REF free = FreeStack->RunNxtRef(&RRun);
        while (RRun._RunPtr) {
            pRef = reinterpret_cast<REF *>(reinterpret_cast<PrevNext *>(free) + 1) - EleSize;
            FreeStack->RunDelRef(&RRun);
            break;
        }
        *pRef = Ref;
        if (FreeStack->Count() == 0) {
            RemoveFreeStack();
            FreeStack = 0;
        }
    } else {
        pRef = REFTAB::Add(Ref) - 1;
    }
    PrevNext *PNPtr = reinterpret_cast<PrevNext *>(pRef + EleSize) - 1;
    PNPtr->Prev = 0;
    PNPtr->Next = 0;
    PNPtr->Next = First;
    PNPtr->Prev = 0;
    if (First)
        First->Prev = PNPtr;
    else
        Last = PNPtr;
    First = PNPtr;
    return pRef + 1;
}

// 0x00118a70: LINKREFTAB::GetPrevRefPtr (40 bytes)
REF *LINKREFTAB::GetPrevRefPtr(REF *pRef) {
    PrevNext *links = reinterpret_cast<PrevNext *>(pRef + EleSize) - 1;
    if (links->Prev == 0) {
        return 0;
    }
    return reinterpret_cast<REF *>(links->Prev + 1) - EleSize;
}

// 0x00118a98: LINKREFTAB::GetNextRefPtr (40 bytes)
REF *LINKREFTAB::GetNextRefPtr(REF *pRef) {
    PrevNext *links = reinterpret_cast<PrevNext *>(pRef + EleSize) - 1;
    if (links->Next == 0) {
        return 0;
    }
    return reinterpret_cast<REF *>(links->Next + 1) - EleSize;
}

// 0x00118ac0: LINKREFTAB::RunInitNxtRef (36 bytes)
void LINKREFTAB::RunInitNxtRef(RefRun *RRun) {
    RRun->_RunPtr = 0;
    RRun->_RunCou = 1;
    m_lRefsPrBlk &= REFTAB_RefsPrBlkMask;
}

// 0x00118ae4: LINKREFTAB::RunInitNxtRef (16 bytes)
void LINKREFTAB::RunInitNxtRef(RefRun *RRun) const {
    RRun->_RunPtr = 0;
    RRun->_RunCou = 1;
}

// 0x00118af4: LINKREFTAB::RunInitPrevRef (36 bytes)
void LINKREFTAB::RunInitPrevRef(RefRun *RRun) {
    RRun->_RunPtr = 0;
    RRun->_RunCou = -1;
    m_lRefsPrBlk &= REFTAB_RefsPrBlkMask;
}

// 0x00118b18: LINKREFTAB::RunInitPrevRef (16 bytes)
void LINKREFTAB::RunInitPrevRef(RefRun *RRun) const {
    RRun->_RunPtr = 0;
    RRun->_RunCou = -1;
}

// 0x00118b28: LINKREFTAB::RunNxtRefPtr (56 bytes)
REF *LINKREFTAB::RunNxtRefPtr(RefRun *RRun) {
    if (RRun->_RunPtr == 0) {
        RRun->_RunPtr = reinterpret_cast<TabBlk *>(First);
    } else {
        RRun->_RunPtr = RRun->_RunPtr->_Next;
    }
    if (RRun->_RunPtr == 0) {
        return 0;
    }
    return reinterpret_cast<REF *>(reinterpret_cast<PrevNext *>(RRun->_RunPtr) + 1) - EleSize;
}

// 0x00118b60: LINKREFTAB::RunNxtRefPtr (56 bytes)
const REF *LINKREFTAB::RunNxtRefPtr(RefRun *RRun) const {
    if (RRun->_RunPtr == 0) {
        RRun->_RunPtr = reinterpret_cast<TabBlk *>(First);
    } else {
        RRun->_RunPtr = RRun->_RunPtr->_Next;
    }
    if (RRun->_RunPtr == 0) {
        return 0;
    }
    return reinterpret_cast<REF *>(reinterpret_cast<PrevNext *>(RRun->_RunPtr) + 1) - EleSize;
}

// 0x00118b98: LINKREFTAB::RunPrevRefPtr (56 bytes)
REF *LINKREFTAB::RunPrevRefPtr(RefRun *RRun) {
    if (RRun->_RunPtr == 0) {
        RRun->_RunPtr = reinterpret_cast<TabBlk *>(Last);
    } else {
        RRun->_RunPtr = RRun->_RunPtr->_Prev;
    }
    if (RRun->_RunPtr == 0) {
        return 0;
    }
    return reinterpret_cast<REF *>(reinterpret_cast<PrevNext *>(RRun->_RunPtr) + 1) - EleSize;
}

// 0x00118bd0: LINKREFTAB::RunPrevRefPtr (56 bytes)
const REF *LINKREFTAB::RunPrevRefPtr(RefRun *RRun) const {
    if (RRun->_RunPtr == 0) {
        RRun->_RunPtr = reinterpret_cast<TabBlk *>(Last);
    } else {
        RRun->_RunPtr = RRun->_RunPtr->_Prev;
    }
    if (RRun->_RunPtr == 0) {
        return 0;
    }
    return reinterpret_cast<REF *>(reinterpret_cast<PrevNext *>(RRun->_RunPtr) + 1) - EleSize;
}

// 0x00118c08: LINKREFTAB::CreateFreeStack (72 bytes)
void LINKREFTAB::CreateFreeStack() {
    FreeStack = new REFTAB(8, 0);
}

// 0x00118c50: LINKREFTAB::DelRefPtr (164 bytes)
void LINKREFTAB::DelRefPtr(REF *RefPtr) {
    PrevNext *links = reinterpret_cast<PrevNext *>(RefPtr + EleSize) - 1;
    if (!FreeStack) {
        CreateFreeStack();
    }
#if defined(OPENBLOOD_TARGET_PS2)
    FreeStack->Add(reinterpret_cast<REF>(links));
#else
    // A full pool leaves CreateFreeStack with no stack; the entry is unlinked
    // and cannot be reused, which is how the original degrades too.
    if (FreeStack) {
        FreeStack->Add(reinterpret_cast<REF>(links));
    }
#endif
    if (links->Prev) {
        links->Prev->Next = links->Next;
    } else {
        First = links->Next;
    }
    if (links->Next) {
        links->Next->Prev = links->Prev;
    } else {
        Last = links->Prev;
    }
    links->Next = 0;
    links->Prev = 0;
}

// 0x00118cf4: LINKREFTAB::RunDelRef (188 bytes)
void LINKREFTAB::RunDelRef(RefRun *RRun) {
    PrevNext *links = reinterpret_cast<PrevNext *>(RRun->_RunPtr);
    if (!links) {
        ZDebugBreak();
    }
    if (!FreeStack) {
        CreateFreeStack();
    }
#if defined(OPENBLOOD_TARGET_PS2)
    FreeStack->Add(reinterpret_cast<REF>(links));
#else
    if (FreeStack) {
        FreeStack->Add(reinterpret_cast<REF>(links));
    }
#endif
    if (RRun->_RunCou > 0) {
        RRun->_RunPtr = reinterpret_cast<TabBlk *>(links->Prev);
    } else {
        RRun->_RunPtr = reinterpret_cast<TabBlk *>(links->Next);
    }
    if (links->Prev) {
        links->Prev->Next = links->Next;
    } else {
        First = links->Next;
    }
    if (links->Next) {
        links->Next->Prev = links->Prev;
    } else {
        Last = links->Prev;
    }
    links->Next = 0;
    links->Prev = 0;
}

// 0x00118db0: LINKREFTAB::RunToRefPtr (36 bytes)
REF *LINKREFTAB::RunToRefPtr(RefRun *RRun) {
    if (RRun->_RunPtr == 0) {
        return 0;
    }
    return reinterpret_cast<REF *>(reinterpret_cast<PrevNext *>(RRun->_RunPtr) + 1) - EleSize;
}

// 0x00118dd4: LINKSORTREFTAB::LINKSORTREFTAB (56 bytes)
LINKSORTREFTAB::LINKSORTREFTAB(int32 RefsPrBlk, int32 Exsize) : LINKREFTAB(RefsPrBlk, Exsize + 1) {
    m_pLastAddSort = 0;
}

// 0x00118e44: LINKSORTREFTAB::~LINKSORTREFTAB (36 bytes)
LINKSORTREFTAB::~LINKSORTREFTAB() {
}

// 0x00118ec0: LINKSORTREFTAB::DelRefPtr (32 bytes)
void LINKSORTREFTAB::DelRefPtr(REF *RefPtr) {
    if (m_pLastAddSort == RefPtr) {
        m_pLastAddSort = 0;
    }
    LINKREFTAB::DelRefPtr(RefPtr);
}

// 0x00118ee0: LINKSORTREFTAB::RunDelRef (76 bytes)
void LINKSORTREFTAB::RunDelRef(RefRun *RRun) {
    if (m_pLastAddSort == RunToRefPtr(RRun))
        m_pLastAddSort = 0;
    LINKREFTAB::RunDelRef(RRun);
}

// 0x00118f2c: LINKSORTREFTAB::AddSort (460 bytes)
REF *LINKSORTREFTAB::AddSort(REF Ref, float fSortNr, int32 lBeforeAfter) {
    REF *pRef = m_pLastAddSort;
    if (pRef) {
        while (fSortNr < reinterpret_cast<LinkSortTail *>(&pRef[EleSize - 3])->fSort
            && (pRef = GetPrevRefPtr(pRef)) != 0)
            ;
        if (lBeforeAfter == 1) {
            while (pRef && fSortNr <= reinterpret_cast<LinkSortTail *>(&pRef[EleSize - 3])->fSort)
                pRef = GetPrevRefPtr(pRef);
        }
        if (!pRef) {
            pRef = AddStart(Ref);
            reinterpret_cast<LinkSortTail *>(&pRef[EleSize - 4])->fSort = fSortNr;
            m_pLastAddSort = pRef - 1;
            return pRef;
        }
    } else if (First) {
        pRef = reinterpret_cast<REF *>(First + 1) - EleSize;
    }
    while (pRef && reinterpret_cast<LinkSortTail *>(&pRef[EleSize - 3])->fSort < fSortNr
        && (pRef = GetNextRefPtr(pRef)) != 0)
        ;
    if (lBeforeAfter == 2) {
        while (pRef && reinterpret_cast<LinkSortTail *>(&pRef[EleSize - 3])->fSort <= fSortNr)
            pRef = GetNextRefPtr(pRef);
    }
    if (!pRef)
        pRef = AddEnd(Ref);
    else
        pRef = InsertBefore(pRef, Ref);
    reinterpret_cast<LinkSortTail *>(&pRef[EleSize - 4])->fSort = fSortNr;
    m_pLastAddSort = pRef - 1;
    return pRef;
}

// 0x001190f8: LINKSORTREFTAB::GetSort (20 bytes)
float LINKSORTREFTAB::GetSort(REF *pRef) {
    return reinterpret_cast<LinkSortTail *>(
        &pRef[EleSize - sizeof(LinkSortTail) / sizeof(REF)])
        ->fSort;
}

// 0x0011910c: LINKSORTREFTAB::SetSortNr (108 bytes)
void LINKSORTREFTAB::SetSortNr(REF *pRef, float fSortNr) {
    REF *newRef = AddSort(*pRef, fSortNr, 0);
    memcpy(newRef - 1, pRef, (EleSize - 4) << 2);
    DelRefPtr(pRef);
}

// 0x00119178: LINKSORTREFTAB::Clear (40 bytes)
void LINKSORTREFTAB::Clear() {
    LINKSORTREFTAB::ClearThis();
    LINKREFTAB::Clear();
}

// 0x001191a0: LINKSORTREFTAB::ClearThis (8 bytes)
// Clearing the sort cursor leaves the element list itself to LINKREFTAB::Clear.
void LINKSORTREFTAB::ClearThis() {
    m_pLastAddSort = 0;
}

// 0x001191a8: STRREFTAB::STRREFTAB (52 bytes)
STRREFTAB::STRREFTAB(int32 RefsPrBlk, int32 Exsize) : REFTAB(RefsPrBlk, Exsize) {
    m_bCaseSensitive = false;
}

// 0x001191dc: STRREFTAB::~STRREFTAB (56 bytes)
STRREFTAB::~STRREFTAB() {
    ClearThis();
}

// 0x00119250: STRREFTAB::Clear (48 bytes)
void STRREFTAB::Clear() {
    ClearThis();
    REFTAB::Clear();
}

// 0x00119280: STRREFTAB::ClearThis (100 bytes)
void STRREFTAB::ClearThis() {
    if (this) {
        RefRun run;
        RunInitNxtRef(&run);
        for (REF ref = RunNxtRef(&run); run._RunPtr; ref = RunNxtRef(&run))
            operator delete(reinterpret_cast<void *>(ref));
    }
}

// 0x001192e4: STRREFTAB::AddAlways (92 bytes)
REF *STRREFTAB::AddAlways(const char *Str) {
    char *copy = new char[strlen(Str) + 1];
    strcpy(copy, Str);
    return REFTAB::Add(reinterpret_cast<REF>(copy));
}

// 0x00119340: STRREFTAB::AddStr (92 bytes)
REF *STRREFTAB::AddStr(const char *Str) {
    if (!Exists(Str))
        return AddAlways(Str);
    return 0;
}

// 0x0011939c: STRREFTAB::RemoveStr (156 bytes)
void STRREFTAB::RemoveStr(const char *Str) {
    if (this) {
        RefRun run;
        RunInitNxtRef(&run);
        for (REF ref = RunNxtRef(&run); run._RunPtr; ref = RunNxtRef(&run)) {
            int32 diff;
            if (m_bCaseSensitive)
                diff = strcmp(reinterpret_cast<const char *>(ref), Str);
            else
                diff = strcasecmp(reinterpret_cast<const char *>(ref), Str);
            if (!diff) {
                RunDelRef(&run);
                return;
            }
        }
    }
}

// 0x00119438: STRREFTAB::FindStr (156 bytes)
REF *STRREFTAB::FindStr(const char *Str) {
    if (this) {
        RefRun RRun;
        RunInitNxtRef(&RRun);
        for (REF *pRef = RunNxtRefPtr(&RRun); pRef; pRef = RunNxtRefPtr(&RRun)) {
            if (m_bCaseSensitive) {
                if (!strcmp(reinterpret_cast<const char *>(*pRef), Str))
                    return pRef;
            } else if (!strcasecmp(reinterpret_cast<const char *>(*pRef), Str)) {
                return pRef;
            }
        }
    }
    return 0;
}

// 0x001194d4: STRREFTAB::RunDelRef (136 bytes)
void STRREFTAB::RunDelRef(RefRun *RRun) {
    if (RRun->_RunDir > 0) {
        TabBlk *block = RRun->_RunPtr;
        int32 index = RRun->_RunCou - EleSize;
        if (index < 0) {
            index = BlkSize - EleSize;
            block = block->_Prev;
        }
        operator delete(reinterpret_cast<void *>(reinterpret_cast<REF *>(block + 1)[index]));
    } else {
        operator delete(reinterpret_cast<void *>(*RunToRefPtr(RRun)));
    }
    REFTAB::RunDelRef(RRun);
}

// 0x0011955c: STRREFTAB::Exists (152 bytes)
bool STRREFTAB::Exists(const char *Str) {
    if (this) {
        RefRun run;
        RunInitNxtRef(&run);
        for (REF ref = RunNxtRef(&run); run._RunPtr; ref = RunNxtRef(&run)) {
            int32 diff;
            if (m_bCaseSensitive)
                diff = strcmp(reinterpret_cast<const char *>(ref), Str);
            else
                diff = strcasecmp(reinterpret_cast<const char *>(ref), Str);
            if (!diff)
                return true;
        }
    }
    return false;
}

// 0x001195f4: STRREFTAB::Sort (304 bytes)
void STRREFTAB::Sort() {
    const char **pStringArray = new const char *[Count()];
    int32 lCount = 0;
    RefRun RRun;
    RunInitNxtRef(&RRun);
    for (REF rName = RunNxtRef(&RRun); RRun._RunPtr; rName = RunNxtRef(&RRun))
        pStringArray[lCount++] = reinterpret_cast<const char *>(rName);
    qsort(pStringArray, lCount, sizeof(const char *), QSortAlphaCompare);
    REFTAB::Clear();
    for (int32 i = 0; i != lCount; i++) {
        AddAlways(pStringArray[i]);
        operator delete(const_cast<char *>(pStringArray[i]));
    }
    operator delete(pStringArray);
}

// 0x00119724: ALLOCREF::ALLOCREF (168 bytes)
ALLOCREF::ALLOCREF(uint32 lRefShift, uint32 lNrActiveRefs) {
    m_lRefAnd = lNrActiveRefs - 1;
    m_lRefShift = lRefShift;
    m_pRefStack = new REFTAB(0x80, 0);
    m_pUsedRefs = new uint32[lNrActiveRefs];
    for (uint32 i = 0; i != lNrActiveRefs; i++)
        m_pUsedRefs[i] = 1 << m_lRefShift;
    m_lActRefNr = 0;
    m_bCheckLock = true;
}

// 0x001197cc: ALLOCREF::~ALLOCREF (84 bytes)
ALLOCREF::~ALLOCREF() {
    GetNrActiveRefs();
    operator delete(m_pUsedRefs);
    delete m_pRefStack;
}

// 0x00119878: ALLOCREF::GetRefStack (8 bytes)
REFTAB *ALLOCREF::GetRefStack() {
    return m_pRefStack;
}

// 0x00119880: ALLOCREF::GetUsedRefs (8 bytes)
unsigned int *ALLOCREF::GetUsedRefs() {
    return m_pUsedRefs;
}

// 0x00119888: ALLOCREF::SetRefStack (144 bytes)
void ALLOCREF::SetRefStack(REFTAB *pRefStack) {
    m_pRefStack->Clear();
    if (pRefStack) {
        RefRun run;
        pRefStack->RunInitNxtRef(&run);
        for (REF ref = pRefStack->RunNxtRef(&run); run._RunPtr; ref = pRefStack->RunNxtRef(&run))
            m_pRefStack->Add(ref);
    }
}

// 0x00119918: ALLOCREF::SetUsedRefs (28 bytes)
void ALLOCREF::SetUsedRefs(uint32 *pUsedRefs, uint32 lNrUsedRefs) {
    memcpy(m_pUsedRefs, pUsedRefs, lNrUsedRefs * sizeof(uint32));
}

// 0x00119934: ALLOCREF::PrintRef (8 bytes)
void ALLOCREF::PrintRef(REF Ref) {
}

// 0x0011993c: ALLOCREF::CheckRefActive (48 bytes)
bool ALLOCREF::CheckRefActive(REF Ref) const {
    REF mask = m_lRefAnd;
    REF stored = m_pUsedRefs[Ref & mask];
    return ((Ref ^ stored) & ~mask) == 0;
}

// 0x0011996c: ALLOCREF::GetNrActiveRefs (36 bytes)
uint32 ALLOCREF::GetNrActiveRefs() {
    return GetActiveRefs(0);
}

// 0x00119990: ALLOCREF::GetActiveRefs (340 bytes)
uint32 ALLOCREF::GetActiveRefs(REFTAB *prtActiveRefs) {
    if (!m_lActRefNr)
        return 0;
    char *pArray = static_cast<char *>(__builtin_alloca(m_lActRefNr));
    memset(pArray, 0, m_lActRefNr);
    if (m_pRefStack) {
        RefRun RRun;
        m_pRefStack->RunInitNxtRef(&RRun);
        for (REF Ref = m_pRefStack->RunNxtRef(&RRun); RRun._RunPtr; Ref = m_pRefStack->RunNxtRef(&RRun))
            pArray[(Ref & m_lRefAnd) - 1] = 1;
    }
    uint32 lNrActiveRefs = 0;
    for (uint32 i = 0; i != m_lActRefNr; i++) {
        if (!pArray[i]) {
            if (prtActiveRefs)
                prtActiveRefs->Add((m_pUsedRefs[i] & ~m_lRefAnd) + i);
            lNrActiveRefs++;
        }
    }
    return lNrActiveRefs;
}

// 0x00119ae4: ALLOCREF::NewRef (272 bytes)
REF ALLOCREF::NewRef() {
    if (m_bCheckLock) {
        if (g_pSysInterface->m_bRefsLocked)
            ZDebugBreak();
    }
    REF Ref;
    RefRun RRun;
    if (m_pRefStack) {
        m_pRefStack->RunInitNxtRef(&RRun);
        Ref = m_pRefStack->RunNxtRef(&RRun) - 1;
        while (RRun._RunPtr) {
            m_pRefStack->RunDelRef(&RRun);
            Ref |= m_pUsedRefs[Ref] & ~m_lRefAnd;
            if (Ref & ~m_lRefAnd)
                return Ref;
            Ref = m_pRefStack->RunNxtRef(&RRun) - 1;
        }
    }
    if (m_lActRefNr > m_lRefAnd)
        ZDebugBreak();
    Ref = m_lActRefNr | (1 << m_lRefShift);
    m_lActRefNr = m_lActRefNr + 1;
    return Ref;
}

// 0x00119bf4: ALLOCREF::FreeRef (232 bytes)
bool ALLOCREF::FreeRef(REF Ref) {
    if (m_bCheckLock) {
        if (g_pSysInterface->m_bRefsLocked)
            ZDebugBreak();
    }
    if ((Ref & ~m_lRefAnd) == 0)
        return false;
    if (!CheckRefActive(Ref)) {
        PrintRef(Ref);
        return false;
    }
    uint32 used = m_pUsedRefs[Ref & m_lRefAnd];
    m_pUsedRefs[Ref & m_lRefAnd] = ((used >> m_lRefShift) + 1) << m_lRefShift;
    m_pRefStack->Add((Ref & m_lRefAnd) + 1);
    return true;
}

// 0x00119cdc: ZAllocIndex::ZAllocIndex (72 bytes)
ZAllocIndex::ZAllocIndex(uint32 lNrIndexBits) {
    m_lNrElements = 1 << lNrIndexBits;
    m_pArray = new uint32[m_lNrElements];
    Clean();
}

// 0x00119d24: ZAllocIndex::~ZAllocIndex (44 bytes)
ZAllocIndex::~ZAllocIndex() {
    operator delete(m_pArray);
}

// 0x00119d88: ZAllocIndex::Clean (76 bytes)
void ZAllocIndex::Clean() {
    uint32 index = 0;
    m_lFirstFreeIndex = 0;
    m_lActiveCount = 0;
    while (index != m_lNrElements - 1) {
        m_pArray[index] = index + 1;
        index++;
    }
    m_pArray[index] = index;
}

// 0x00119dd4: ZAllocIndex::Count (8 bytes)
uint32 ZAllocIndex::Count() {
    return m_lActiveCount;
}

// 0x00119ddc: ZAllocIndex::New (120 bytes)
uint32 ZAllocIndex::New() {
    uint32 lIndex;
    do {
        lIndex = m_lFirstFreeIndex;
        m_lFirstFreeIndex = m_pArray[lIndex] & (m_lNrElements - 1);
        if (m_lFirstFreeIndex == lIndex) {
            m_lFirstFreeIndex = 0xffffffff;
        }
        m_pArray[lIndex] = ((m_pArray[lIndex] + m_lNrElements) & -m_lNrElements) | lIndex;
    } while ((m_pArray[lIndex] & -m_lNrElements) == 0);
    m_lActiveCount++;
    return m_pArray[lIndex] & (m_lNrElements - 1);
}

// 0x00119e54: ZAllocIndex::Free (92 bytes)
void ZAllocIndex::Free(uint32 lIndex) {
    lIndex &= m_lNrElements - 1;
    m_pArray[lIndex] &= -m_lNrElements;
    if (m_lFirstFreeIndex == 0xffffffff) {
        m_lFirstFreeIndex = lIndex;
    }
    m_pArray[lIndex] |= m_lFirstFreeIndex;
    m_lFirstFreeIndex = lIndex;
    m_lActiveCount--;
}

// 0x0043a0cc: REFTAB::GetEleSize (8 bytes)
int32 REFTAB::GetEleSize() const {
    return EleSize;
}

// 0x0043a0d4: REFTAB::operator[] (36 bytes)
REF REFTAB::operator[](int32 iIndex) const {
    return GetRefNr(iIndex);
}

