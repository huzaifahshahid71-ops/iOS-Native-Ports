#ifndef OPENBLOOD_INCLUDE_ENGINE_DRAWING_OLD_ZOLDDRAWARRAY_H
#define OPENBLOOD_INCLUDE_ENGINE_DRAWING_OLD_ZOLDDRAWARRAY_H

#include "openblood/engine_types.h"
#include "openblood/crt.h"

template <class T> class ZOldDrawArrayBase;

#ifndef OPENBLOOD_PLACEMENT_NEW
#define OPENBLOOD_PLACEMENT_NEW
inline void *operator new(size_t, void *pMemory) throw() { return pMemory; }
#endif

template <class T> T *znew_placement(void *pMemory) { return new (pMemory) T; }

struct ZArrayBlock {
    char _[4096];
};

class ZOldDrawArrayAllocator {
public:
    virtual void *Alloc(int32 lSize) = 0;
    virtual void Free(void *pMemory, int32 lSize) = 0;
};

template <class T> class ZOldDrawArrayBlocks;

template <class T> class ZOldDrawArrayBase {
public:
    ZOldDrawArrayBase() { m_lCount = 0; }
    virtual uint32 EntrySize() const = 0;
    uint32 Count() const { return m_lCount; }
    virtual T *Add() = 0;
    virtual void Remove(T *pEntry) = 0;
    virtual uint8 GetEntryArrayIndex(T *pEntry) = 0;
    virtual void Clear() = 0;
    virtual uint32 AllocatedSize() = 0;
    virtual uint32 CountNrBlocks() = 0;

protected:
    uint32 m_lCount; // 0x4
};

template <class TEntry, class TBase, class TBlock> class ZOldDrawArray : public ZOldDrawArrayBase<TBase> {
public:
    struct ZBlock {
        uint8 m_lCount; // 0x0
        uint8 m_lArrayIndex; // 0x1
        uint16 m_lFirstFreeEntry; // 0x2
        void *m_pAlloc; // 0x4
        ZBlock *m_pNext; // 0x8
        ZBlock *m_pPrev; // 0xc
    };

    template <class TStored, int iBlockSize> struct ZEntries : public ZBlock {
        using ZBlock::m_lCount;
        using ZBlock::m_lFirstFreeEntry;
        using ZBlock::m_pNext;
        using ZBlock::m_pPrev;

        TStored *GetEntries() { return reinterpret_cast<TStored *>(this + 1); }
        uint32 GetEntryIndex(TStored *pEntry) {
            return pEntry - reinterpret_cast<TStored *>(reinterpret_cast<char *>(this) + sizeof(ZBlock));
        }

        static uint16 &FreeLink(TStored *pEntry) { return *reinterpret_cast<uint16 *>(pEntry); }

        void Unlink() {
            m_pNext->m_pPrev = m_pPrev;
            m_pPrev->m_pNext = m_pNext;
        }

        void LinkBefore(ZEntries *pBlock) {
            ZBlock *pPrev = pBlock->m_pPrev;
            m_pNext = pBlock;
            m_pPrev = pPrev;
            pPrev->m_pNext = this;
            pBlock->m_pPrev = this;
        }

        void Reset(uint32 lNrEntries) {
            m_pNext = this;
            m_pPrev = this;
            m_lCount = 0;
            m_lFirstFreeEntry = 0;
            TStored *pEntry = GetEntries();
            uint32 lLastEntry = lNrEntries - 1;
            for (uint32 lEntry = 0; lEntry != lLastEntry;) {
                lEntry++;
                FreeLink(pEntry) = lEntry;
                pEntry++;
            }
            FreeLink(pEntry) = 0xffff;
        }

        void Remove(TStored *pEntry) {
            pEntry->~TStored();
            m_lCount--;
            FreeLink(pEntry) = m_lFirstFreeEntry;
            m_lFirstFreeEntry = GetEntryIndex(pEntry);
        }

        TStored *Add() {
            if (m_lFirstFreeEntry == 0xffff) {
                return 0;
            }
            TStored *pEntry = reinterpret_cast<TStored *>(reinterpret_cast<char *>(this) + m_lFirstFreeEntry * sizeof(TStored) + sizeof(ZBlock));
            m_lFirstFreeEntry = FreeLink(pEntry);
            znew_placement<TStored>(pEntry);
            m_lCount++;
            return pEntry;
        }
    };

    ZOldDrawArray(uint8 lArrayIndex, ZOldDrawArrayBlocks<TBlock> *pAllocator) {
        m_lArrayIndex = lArrayIndex;
        m_pAllocator = pAllocator;
        m_pFirstBlock = 0;
        ClearThis();
    }

    virtual uint32 EntrySize() const { return sizeof(TEntry); }

    virtual TBase *Add() {
        if (m_pFirstBlock) {
            ZEntries<TEntry, 4096> *pStart = m_pFirstBlock;
            do {
                if (m_pFirstBlock->m_lFirstFreeEntry != 0xffff) {
                    this->m_lCount++;
                    return m_pFirstBlock->Add();
                }
                m_pFirstBlock = static_cast<ZEntries<TEntry, 4096> *>(m_pFirstBlock->m_pNext);
            } while (pStart != m_pFirstBlock && m_pFirstBlock);
        }
        if (!AddBlock()) {
            return 0;
        }
        this->m_lCount++;
        return m_pFirstBlock->Add();
    }

    virtual void Remove(TBase *pEntry) {
        this->m_lCount--;
        ZEntries<TEntry, 4096> *pBlock = static_cast<ZEntries<TEntry, 4096> *>(GetBlock(pEntry));
        pBlock->Remove(static_cast<TEntry *>(pEntry));
        if (pBlock->m_lCount == 0) {
            if (m_pFirstBlock == pBlock) {
                m_pFirstBlock = (pBlock->m_pNext == pBlock) ? 0 : static_cast<ZEntries<TEntry, 4096> *>(pBlock->m_pNext);
            }
            pBlock->Unlink();
            FreeBlock(pBlock);
        } else if (pBlock != m_pFirstBlock) {
            pBlock->Unlink();
            ZBlock *pFirst = m_pFirstBlock;
            ZBlock *pLast = pFirst->m_pPrev;
            m_pFirstBlock = pBlock;
            pBlock->m_pPrev = pLast;
            pBlock->m_pNext = pFirst;
            pFirst->m_pPrev = pBlock;
            pLast->m_pNext = pBlock;
        }
    }

    virtual uint8 GetEntryArrayIndex(TBase *pEntry) { return GetBlock(pEntry)->m_lArrayIndex; }

    virtual void Clear() { ClearThis(); }

    virtual uint32 AllocatedSize() { return CountNrBlocks() << 12; }

    virtual uint32 CountNrBlocks() {
        uint8 lNrBlocks = 0;
        ZBlock *pFirst = m_pFirstBlock;
        for (ZBlock *pBlock = pFirst; pBlock;) {
            lNrBlocks++;
            pBlock = pBlock->m_pNext;
            if (pBlock == pFirst) {
                break;
            }
        }
        return lNrBlocks;
    }

    virtual uint32 GetNrEntriesPerBlock() const { return (4096 - sizeof(ZBlock)) / sizeof(TEntry); }

protected:
    bool AddBlock() {
        bool bAdded;
        ZEntries<TEntry, 4096> *pBlock = static_cast<ZEntries<TEntry, 4096> *>(AllocBlock());
        if (!pBlock) {
            bAdded = false;
        } else {
            pBlock->m_lArrayIndex = m_lArrayIndex;
            pBlock->Reset(GetNrEntriesPerBlock());
            if (m_pFirstBlock) {
                pBlock->LinkBefore(m_pFirstBlock);
            }
            m_pFirstBlock = pBlock;
            bAdded = true;
        }
        return bAdded;
    }

    virtual ZBlock *GetBlock(void *pEntry) const {
        return reinterpret_cast<ZBlock *>(reinterpret_cast<uintptr>(pEntry) & -4096);
    }

    virtual ZBlock *AllocBlock() { return reinterpret_cast<ZBlock *>(m_pAllocator->Add()); }

    virtual void FreeBlock(ZBlock *pBlock) { m_pAllocator->Remove(reinterpret_cast<TBlock *>(pBlock)); }

    void ClearThis();

    ZOldDrawArrayBlocks<TBlock> *m_pAllocator; // 0x8
    ZEntries<TEntry, 4096> *m_pFirstBlock; // 0xc
    uint8 m_lArrayIndex; // 0x10
    uint8 m_Pad[3];
};

template <class TEntry, class TBase, class TBlock> inline void ZOldDrawArray<TEntry, TBase, TBlock>::ClearThis() {
    ZEntries<TEntry, 4096> *pBlock = m_pFirstBlock;
    while (pBlock) {
        ZEntries<TEntry, 4096> *pFreed = pBlock;
        pBlock = static_cast<ZEntries<TEntry, 4096> *>(pBlock->m_pNext);
        FreeBlock(pFreed);
        if (pBlock == m_pFirstBlock) {
            break;
        }
    }
    this->m_lCount = 0;
    m_pFirstBlock = 0;
}

template <class T> class ZOldDrawArrayBlocks : public ZOldDrawArray<T, T, T> {
public:
    ZOldDrawArrayBlocks(ZOldDrawArrayAllocator *pGlobalAllocator, uint32 lNrBlocks) : ZOldDrawArray<T, T, T>(0, 0) {
        m_pGlobalAllocator = pGlobalAllocator;
        m_lGlobalBlocks = 0;
        m_lNrBlocks = lNrBlocks;
    }

    virtual uint32 GetNrEntriesPerBlock() const { return m_lNrBlocks; }
    uint32 GetBlockSize() const { return (m_lNrBlocks << 12) + sizeof(typename ZOldDrawArray<T, T, T>::ZBlock) + 4096; }

protected:
    typedef typename ZOldDrawArray<T, T, T>::ZBlock ZBlock;

    virtual ZBlock *GetBlock(void *pEntry) const {
        return static_cast<ZBlock *>(static_cast<ZBlock *>(pEntry)->m_pAlloc);
    }

    virtual ZBlock *AllocBlock() {
        void *pRaw = m_pGlobalAllocator->Alloc((m_lNrBlocks << 12) + sizeof(ZBlock) + 4096);
        if (!pRaw) {
            return 0;
        }
        ZBlock *pBlock = reinterpret_cast<ZBlock *>(((reinterpret_cast<uintptr>(pRaw) + sizeof(ZBlock) + 4095) & -4096) - sizeof(ZBlock));
        m_lGlobalBlocks++;
        char *pChunk = reinterpret_cast<char *>(pBlock + 1);
        this->m_lArrayIndex = m_lGlobalBlocks;
        pBlock->m_lArrayIndex = 0;
        pBlock->m_pAlloc = pRaw;
        for (uint32 lChunk = 0; lChunk != m_lNrBlocks; lChunk++) {
            reinterpret_cast<ZBlock *>(pChunk)->m_pAlloc = pBlock;
            pChunk += 4096;
        }
        return pBlock;
    }

    virtual void FreeBlock(ZBlock *pBlock) {
        m_lGlobalBlocks--;
        m_pGlobalAllocator->Free(pBlock->m_pAlloc, (m_lNrBlocks << 12) + sizeof(ZBlock) + 4096);
    }

    ZOldDrawArrayAllocator *m_pGlobalAllocator; // 0x14
    uint32 m_lGlobalBlocks; // 0x18
    uint32 m_lNrBlocks; // 0x1c
};

class ZOldDrawListPure {
public:
    uint32 Count() const { return m_lCount; }

protected:
    uint32 m_lCount; // 0x0
};

template <class T> class ZOldDrawListBase : public ZOldDrawListPure {
public:
    struct ZBlock {
        uint32 m_lCount; // 0x0
        void *m_pAlloc; // 0x4
        ZBlock *m_pNext; // 0x8
        ZBlock *m_pPrev; // 0xc
    };

    class iterator {
    public:
        iterator() {
            m_lCount = 0xffffffff;
            m_pCurrent = 0;
        }

        iterator &operator++();
        iterator operator++(int) {
            iterator it = *this;
            ++*this;
            return it;
        }
        bool operator!=(const iterator &Other) const { return m_pCurrent != Other.m_pCurrent; }
        operator T *() const { return m_pCurrent; }

        T *m_pCurrent; // 0x0
        uint32 m_lCount; // 0x4
        ZBlock *m_pBlock; // 0x8
    };

    virtual void Clear() = 0;
    virtual bool Add(const T &lValue) = 0;
    virtual iterator begin() const = 0;
    iterator end() const {
        iterator Dummy;
        return Dummy;
    }
    void erase(iterator &it) { Remove(it); }

protected:
    virtual void Remove(iterator &it) = 0;
};

template <class T> inline typename ZOldDrawListBase<T>::iterator &ZOldDrawListBase<T>::iterator::operator++() {
    if (m_lCount < m_pBlock->m_lCount) {
        m_lCount++;
        if (m_lCount == m_pBlock->m_lCount) {
            m_pBlock = m_pBlock->m_pNext;
            if (m_pBlock) {
                m_pCurrent = reinterpret_cast<T *>(m_pBlock + 1);
                m_lCount = 0;
            } else {
                m_pCurrent = 0;
            }
        } else {
            m_pCurrent++;
        }
    }
    return *this;
}

template <class T, class TBlock> class ZOldDrawList : public ZOldDrawListBase<T> {
public:
    typedef typename ZOldDrawListBase<T>::iterator iterator;
    typedef typename ZOldDrawListBase<T>::ZBlock ZBlock;

    ZOldDrawList(ZOldDrawArrayBlocks<TBlock> *pAllocator) {
        this->m_lCount = 0;
        m_pAllocator = pAllocator;
        m_pFirstBlock = 0;
        m_pLastBlock = 0;
    }

    virtual void Clear();
    virtual bool Add(const T &lValue) {
        bool bAdded;
        if (m_pLastBlock && m_pLastBlock->m_lCount != (sizeof(TBlock) - sizeof(ZBlock)) / sizeof(T)) {
            bAdded = true;
        } else {
            ZBlock *pNewBlock = reinterpret_cast<ZBlock *>(m_pAllocator->Add());
            if (!pNewBlock) {
                return false;
            }
            if (m_pLastBlock) {
                m_pLastBlock->m_pNext = pNewBlock;
            } else {
                m_pFirstBlock = pNewBlock;
            }
            pNewBlock->m_lCount = 0;
            pNewBlock->m_pPrev = m_pLastBlock;
            pNewBlock->m_pNext = 0;
            m_pLastBlock = pNewBlock;
            bAdded = true;
        }
        ZBlock *pBlock = m_pLastBlock;
        Entries(pBlock)[pBlock->m_lCount++] = lValue;
        this->m_lCount++;
        return bAdded;
    }
    virtual iterator begin() const;

protected:
    virtual void Remove(iterator &it);

private:
    T *Entries(ZBlock *pBlock) { return reinterpret_cast<T *>(pBlock + 1); }

    ZOldDrawArrayBlocks<TBlock> *m_pAllocator; // 0x8
    ZBlock *m_pFirstBlock; // 0xc
    ZBlock *m_pLastBlock; // 0x10
};

template <class T, class TBlock> inline void ZOldDrawList<T, TBlock>::Clear() {
    while (m_pFirstBlock) {
        ZBlock *pBlock = m_pFirstBlock;
        m_pFirstBlock = pBlock->m_pNext;
        m_pAllocator->Remove(reinterpret_cast<TBlock *>(pBlock));
    }
    m_pLastBlock = 0;
    this->m_lCount = 0;
}

template <class T, class TBlock> inline typename ZOldDrawList<T, TBlock>::iterator ZOldDrawList<T, TBlock>::begin() const {
    iterator it;
    ZBlock *pBlock = m_pFirstBlock;
    it.m_pBlock = pBlock;
    it.m_lCount = 0;
    if (pBlock && pBlock->m_lCount) {
        it.m_pCurrent = reinterpret_cast<T *>(pBlock + 1);
    } else {
        it.m_pCurrent = 0;
    }
    return it;
}

template <class T, class TBlock> void ZOldDrawList<T, TBlock>::Remove(iterator &it) {
    ZBlock *pLastBlock = m_pLastBlock;
    T *pEntry = it.m_pCurrent;
    uint32 lLastEntry = --pLastBlock->m_lCount;
    T *pLastEntry = reinterpret_cast<T *>(reinterpret_cast<char *>(pLastBlock) + lLastEntry * sizeof(T) + sizeof(ZBlock));
    if (pEntry == pLastEntry) {
        it.m_pBlock = 0;
        it.m_pCurrent = 0;
    } else {
        *pEntry = *pLastEntry;
    }
    if (m_pLastBlock->m_lCount == 0) {
        ZBlock *pEmptyBlock = m_pLastBlock;
        m_pLastBlock = pEmptyBlock->m_pPrev;
        m_pAllocator->Remove(reinterpret_cast<TBlock *>(pEmptyBlock));
        if (m_pLastBlock) {
            m_pLastBlock->m_pNext = 0;
        } else {
            m_pFirstBlock = 0;
        }
    }
    this->m_lCount--;
}

#endif
