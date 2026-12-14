#ifndef OPENBLOOD_INCLUDE_ENGINE_ZSTDLIB_REFTAB_H
#define OPENBLOOD_INCLUDE_ENGINE_ZSTDLIB_REFTAB_H

#include "openblood/engine_types.h"

struct TabBlk {
    TabBlk *_Prev;  // 0x0
    TabBlk *_Next;  // 0x4
    int32 _Cou;     // 0x8
    int32 _Pad;     // 0xc
};

typedef char check_tabblk_size[(sizeof(void *) != 4 || (sizeof(TabBlk) == 0x10)) ? 1 : -1];
typedef char check_tabblk_align[(sizeof(void *) != 4 || (__alignof__(TabBlk) == 4)) ? 1 : -1];

struct RefRun;

enum {
    REFTAB_RefsPrBlkMask = 0x7fffffff
};

// Reference table base class. The debug record gives a 0x1c-byte object, and
// the constructor at 0x00117264 writes every field at the offsets below. The
// virtual methods follow the 36 slots of the REFTAB vtable at 0x0054fc70.
struct REFTAB {
    REFTAB(int32 pPoolSize = 0, int32 pUserData = 0);
    virtual ~REFTAB();
    virtual REF *Add(REF Ref);
    virtual REF *AddUnique(REF Ref);
    virtual void Clear();
    virtual void ClearThis();
    virtual int32 Count() const;
    virtual uint32 Size() const;
    virtual int32 GetEleSize() const;
    virtual uint32 PoolSize();
    virtual void DelRefPtr(REF *RefPtr);
    virtual bool Exists(REF RemRef) const;
    virtual bool Exists(REF *RemRef) const;
    virtual REF *Find(REF RemRef);
    virtual REF GetRefNr(int32 lRefNo) const;
    virtual REF *GetRefPtrNr(int32 lRefNo) const;
    virtual uint32 GetIndex(REF InputRef) const;
    virtual void Remove(REF RemRef);
    virtual bool RemoveIfExists(REF RemRef);
    virtual void RunDelRef(RefRun *RRun);
    virtual void RunInitNxtRef(RefRun *RRun);
    virtual void RunInitNxtRef(RefRun *RRun) const;
    virtual void RunInitPrevRef(RefRun *RRun);
    virtual void RunInitPrevRef(RefRun *RRun) const;
    virtual REF RunNxtRef(RefRun *RRun);
    virtual REF RunNxtRef(RefRun *RRun) const;
    virtual REF *RunNxtRefPtr(RefRun *RRun);
    virtual const REF *RunNxtRefPtr(RefRun *RRun) const;
    virtual REF RunPrevRef(RefRun *RRun);
    virtual REF RunPrevRef(RefRun *RRun) const;
    virtual REF *RunPrevRefPtr(RefRun *RRun);
    virtual const REF *RunPrevRefPtr(RefRun *RRun) const;
    virtual REF operator[](int32 iIndex) const;

protected:
    virtual REF *RunToRefPtr(RefRun *RRun);
    virtual void DeleteBlock(TabBlk *pTabBlk);
    virtual TabBlk *NewBlock();

public:
    TabBlk *TabFirstPtr;             // 0x04
    TabBlk *TabBlockPtr;             // 0x08
    int32 m_lRefsPrBlk;              // 0x0c
    int32 BlkSize;                   // 0x10
    int32 EleCount;                  // 0x14
    int32 EleSize;                   // 0x18
};

#if defined(OPENBLOOD_TARGET_PS2)
typedef char check_reftab_size[(sizeof(REFTAB) == 0x1c) ? 1 : -1];
typedef char check_reftab_align[(__alignof__(REFTAB) == 4) ? 1 : -1];
typedef char check_reftab_refs_per_block_offset[(((char *)&((REFTAB *)0)->m_lRefsPrBlk - (char *)0) == 0x0c) ? 1 : -1];
typedef char check_reftab_ele_count_offset[(((char *)&((REFTAB *)0)->EleCount - (char *)0) == 0x14) ? 1 : -1];
typedef char check_reftab_ele_size_offset[(((char *)&((REFTAB *)0)->EleSize - (char *)0) == 0x18) ? 1 : -1];
#endif

// Reference table with its first block stored inside the object. The STABS
// record gives a 0xac-byte object: the 0x1c-byte REFTAB base followed by the
// inline block m_FirstTab. The constructor at 0x00117d50 initializes the base
// with 32 references per block.
struct REFTAB32 : REFTAB {
    REFTAB32();
    virtual ~REFTAB32();

protected:
    virtual void DeleteBlock(TabBlk *pTabBlk);
    virtual TabBlk *NewBlock();

    char m_FirstTab[sizeof(TabBlk) + 0x20 * sizeof(REF)];
};

typedef char check_reftab32_size[(sizeof(void *) != 4 || (sizeof(REFTAB32) == 0xac)) ? 1 : -1];
typedef char check_reftab32_align[(sizeof(void *) != 4 || (__alignof__(REFTAB32) == 4)) ? 1 : -1];

// Static reference table. The constructor at 0x00117e90 allocates a 0x1c-byte
// REFTAB (the recycled-block free stack) and stores it at 0x1c; the destructor
// at 0x00117ef8 deletes that object through its vtable. The recovered free
// stack is a REFTAB pointer, which fixes the object at 0x20 bytes.
struct STATICREFTABChecks;

struct STATICREFTAB : REFTAB {
    friend struct STATICREFTABChecks;

    STATICREFTAB(int32 RefsPrBlk, int32 Exsize);
    virtual ~STATICREFTAB();

    REF *Add(REF Ref);
    REF *AddUnique(REF Ref);
    void Clear();
    void ClearThis();
    int32 Count() const;
    void DelRefPtr(REF *pRef);
    REF *Find(REF Ref);
    void Remove(REF Ref);
    bool RemoveIfExists(REF Ref);
    void RunDelRef(RefRun *RRun);
    void RunInitNxtRef(RefRun *RRun);
    void RunInitNxtRef(RefRun *RRun) const;
    void RunInitPrevRef(RefRun *RRun);
    void RunInitPrevRef(RefRun *RRun) const;
    REF RunNxtRef(RefRun *RRun);
    REF RunNxtRef(RefRun *RRun) const;
    REF *RunNxtRefPtr(RefRun *RRun);
    const REF *RunNxtRefPtr(RefRun *RRun) const;
    REF RunPrevRef(RefRun *RRun);
    REF RunPrevRef(RefRun *RRun) const;
    REF *RunPrevRefPtr(RefRun *RRun);
    const REF *RunPrevRefPtr(RefRun *RRun) const;
    virtual bool Exists(REF Ref);
    virtual REF GetRefNr(int32 lRefNo);
    virtual REF *GetRefPtrNr(int32 lRefNo);

protected:
    REFTAB *m_pFreeStack;  // 0x1c
};

typedef char check_staticreftab_size[(sizeof(void *) != 4 || (sizeof(STATICREFTAB) == 0x20)) ? 1 : -1];
typedef char check_staticreftab_align[(sizeof(void *) != 4 || (__alignof__(STATICREFTAB) == 4)) ? 1 : -1];

// Compile-time ABI check for the protected free-stack pointer.
#if defined(OPENBLOOD_TARGET_PS2)
struct STATICREFTABChecks {
    typedef char check_staticreftab_free_stack_offset[(((char *)&((STATICREFTAB *)0)->m_pFreeStack - (char *)0) == 0x1c) ? 1 : -1];
};
#endif

// Doubly linked node header used by the linked reference tables. The
// LINKREFTAB constructor at 0x0011839c clears the head, tail and free-stack
// pointers without allocating a node, so the node type is only a pair of links.
struct PrevNext {
    PrevNext *Prev;  // 0x0
    PrevNext *Next;  // 0x4
};

// Iteration cursor handed to the Run* methods. REFTAB fills all three fields
// in RunInitNxtRef (0x001178dc), while the linked-table initializer below
// clears the cursor and seeds the run count with one. RunNxtRefPtr (0x00118b28)
// reads _RunPtr and falls back to LINKREFTAB::First when it is null.
struct RefRun {
    TabBlk *_RunPtr;  // 0x0 current block, null before the first step
    int32 _RunCou;    // 0x4 run count
    int32 _RunDir;    // 0x8 direction, 1 forward and -1 backward
};

typedef char check_refrun_size[(sizeof(void *) != 4 || (sizeof(RefRun) == 0x0c)) ? 1 : -1];
typedef char check_refrun_align[(sizeof(void *) != 4 || (__alignof__(RefRun) == 4)) ? 1 : -1];

struct RefRunChecks {
    typedef char check_refrun_run_ptr_offset[(((char *)&((RefRun *)0)->_RunPtr - (char *)0) == 0x00) ? 1 : -1];
#if defined(OPENBLOOD_TARGET_PS2)
    typedef char check_refrun_run_cou_offset[(((char *)&((RefRun *)0)->_RunCou - (char *)0) == 0x04) ? 1 : -1];
    typedef char check_refrun_run_dir_offset[(((char *)&((RefRun *)0)->_RunDir - (char *)0) == 0x08) ? 1 : -1];
#endif
};

// Fixed trailer at the end of every LINKSORTREFTAB element. The element body
// in front of it has a runtime length, so the trailer is addressed from the
// element end. It holds the sort key followed by the two link words: AddSort
// (0x00118f2c) writes fSort and LINKREFTAB::Add (0x001187fc) fills Links,
// while GetSort reads the key back. The three-word trailer starts at word
// EleSize - 3 of the element.
struct LinkSortTail {
    float fSort;     // element end - 0x0c
    PrevNext Links;  // element end - 0x08
};

typedef char check_linksorttail_size[(sizeof(void *) != 4 || (sizeof(LinkSortTail) == 0x0c)) ? 1 : -1];
typedef char check_linksorttail_align[(sizeof(void *) != 4 || (__alignof__(LinkSortTail) == 4)) ? 1 : -1];

struct LinkSortTailChecks {
    typedef char check_linksorttail_sort_offset[(((char *)&((LinkSortTail *)0)->fSort - (char *)0) == 0x00) ? 1 : -1];
#if defined(OPENBLOOD_TARGET_PS2)
    typedef char check_linksorttail_links_offset[(((char *)&((LinkSortTail *)0)->Links - (char *)0) == 0x04) ? 1 : -1];
#endif
};

struct STRREFTAB : REFTAB {
    STRREFTAB(int32 RefsPrBlk, int32 Exsize);
    virtual ~STRREFTAB();
    virtual void Clear();
    virtual void ClearThis();
    virtual void RunDelRef(RefRun *RRun);
    virtual REF *FindStr(const char *Str);
    virtual REF *AddStr(const char *Str);
    virtual REF *AddAlways(const char *Str);
    virtual void RemoveStr(const char *Str);
    virtual bool Exists(const char *Str);
    virtual void Sort();

protected:
    bool m_bCaseSensitive;  // 0x1c
    unsigned char unknown_01d[3];
};

typedef char check_strreftab_size[(sizeof(void *) != 4 || (sizeof(STRREFTAB) == 0x20)) ? 1 : -1];
typedef char check_strreftab_align[(sizeof(void *) != 4 || (__alignof__(STRREFTAB) == 4)) ? 1 : -1];

// Linked reference table. The element records carry their own PrevNext links;
// this object keeps the first and last record plus a REFTAB free stack. The
// object is 0x28 bytes, matching the three pointers the constructors at
// 0x0011839c and 0x001183dc clear after the 0x1c-byte REFTAB base.
struct LINKREFTABChecks;

struct LINKREFTAB : REFTAB {
public:
    LINKREFTAB(int32 RefsPrBlk, int32 Exsize);
    virtual ~LINKREFTAB();
    REF *Add(REF Ref);
    void Clear();
    void ClearThis();
    int32 Count() const;
    void DelRefPtr(REF *RefPtr);
    void RunDelRef(RefRun *RRun);
    void RunInitNxtRef(RefRun *RRun);
    void RunInitNxtRef(RefRun *RRun) const;
    void RunInitPrevRef(RefRun *RRun);
    void RunInitPrevRef(RefRun *RRun) const;
    REF *RunNxtRefPtr(RefRun *RRun);
    const REF *RunNxtRefPtr(RefRun *RRun) const;
    REF *RunPrevRefPtr(RefRun *RRun);
    const REF *RunPrevRefPtr(RefRun *RRun) const;

protected:
    REF *RunToRefPtr(RefRun *RRun);
    virtual void RemoveFreeStack();
    virtual void CreateFreeStack();

public:
    virtual REF *AddStart(REF Ref);
    virtual REF *AddEnd(REF Ref);
    virtual REF *InsertBefore(REF *pBeforeRef, REF Ref);
    virtual REF *GetPrevRefPtr(REF *pRef);
    virtual REF *GetNextRefPtr(REF *pRef);
    virtual REF *GetRefPtrNr(int32 lRefNo);
    virtual REF GetRefNr(int32 lRefNo);

protected:
    friend struct LINKREFTABChecks;

    PrevNext *First;    // 0x1c
    PrevNext *Last;     // 0x20
    REFTAB *FreeStack;  // 0x24
};

typedef char check_linkreftab_size[(sizeof(void *) != 4 || (sizeof(LINKREFTAB) == 0x28)) ? 1 : -1];
typedef char check_linkreftab_align[(sizeof(void *) != 4 || (__alignof__(LINKREFTAB) == 4)) ? 1 : -1];

#if defined(OPENBLOOD_TARGET_PS2)
struct LINKREFTABChecks {
    typedef char check_linkreftab_first_offset[(((char *)&((LINKREFTAB *)0)->First - (char *)0) == 0x1c) ? 1 : -1];
    typedef char check_linkreftab_last_offset[(((char *)&((LINKREFTAB *)0)->Last - (char *)0) == 0x20) ? 1 : -1];
    typedef char check_linkreftab_free_stack_offset[(((char *)&((LINKREFTAB *)0)->FreeStack - (char *)0) == 0x24) ? 1 : -1];
};
#endif

// Linked table kept in sort order. The constructor at 0x00118dd4 clears the
// extra cursor at 0x28, which AddSort (0x00118f2c) uses as the element it
// inserted last; ClearThis restores that cursor to the empty state.
struct LINKSORTREFTABChecks;

struct LINKSORTREFTAB : LINKREFTAB {
public:
    LINKSORTREFTAB(int32 RefsPrBlk = 32, int32 Exsize = 0);
    virtual ~LINKSORTREFTAB();
    void DelRefPtr(REF *RefPtr);
    void RunDelRef(RefRun *RRun);
    void Clear();
    void ClearThis();
    virtual REF *AddSort(REF Ref, float fSortNr, int32 lBeforeAfter);
    virtual float GetSort(REF *pRef);
    virtual void SetSortNr(REF *pRef, float fSortNr);

protected:
    friend struct LINKSORTREFTABChecks;

    REF *m_pLastAddSort;  // 0x28
};

typedef char check_linksortreftab_size[(sizeof(void *) != 4 || (sizeof(LINKSORTREFTAB) == 0x2c)) ? 1 : -1];
typedef char check_linksortreftab_align[(sizeof(void *) != 4 || (__alignof__(LINKSORTREFTAB) == 4)) ? 1 : -1];

#if defined(OPENBLOOD_TARGET_PS2)
struct LINKSORTREFTABChecks {
    typedef char check_linksortreftab_last_add_sort_offset[(((char *)&((LINKSORTREFTAB *)0)->m_pLastAddSort - (char *)0) == 0x28) ? 1 : -1];
};
#endif

// Allocator of reference values. The virtual methods follow the 12 slots of
// the ALLOCREF vtable at 0x0054f8b0.
class ALLOCREF {
public:
    ALLOCREF(uint32 lRefShift, uint32 lNrActiveRefs);
    virtual ~ALLOCREF();
    virtual REF NewRef();
    virtual uint32 GetActiveRefs(REFTAB *prtActiveRefs);
    virtual uint32 GetNrActiveRefs();
    virtual bool FreeRef(REF Ref);
    virtual bool CheckRefActive(REF Ref) const;
    virtual void PrintRef(REF Ref);
    virtual REFTAB *GetRefStack();
    virtual unsigned int *GetUsedRefs();
    virtual void SetRefStack(REFTAB *pRefStack);
    virtual void SetUsedRefs(uint32 *pUsedRefs, uint32 lNrUsedRefs);

    unsigned int *m_pUsedRefs;       // 0x4 active-ref mask array, size lNrActiveRefs
    REFTAB *m_pRefStack;             // 0x8
    unsigned int m_lActRefNr;        // 0xc
    unsigned int m_lRefAnd;          // 0x10
    unsigned int m_lRefShift;        // 0x14
    bool m_bCheckLock;               // 0x18
    unsigned char unknown_019[3];
};

typedef char check_allocref_size[(sizeof(void *) != 4 || (sizeof(ALLOCREF) == 0x1c)) ? 1 : -1];

// Allocator for small numeric indexes. The debug records name the fields and
// the constructor at 0x00119cdc writes them: the vtable pointer at 0x0, a
// `new uint32[1 << lNrIndexBits]` array at 0x4, the resulting slot count at
// 0x8, the free-list head at 0xc and the live-entry count at 0x10. Clean fills
// every array word with the next slot number, New increments the live count for
// each handed-out index and Free decrements it, so Count reports 0x10.
// The virtual destructor occupies the two slots of the vtable at 0x0054f8e8.
struct ZAllocIndexLayoutCheck;

class ZAllocIndex {
public:
    ZAllocIndex(uint32 lNrIndexBits = 12);
    virtual ~ZAllocIndex();
    void Clean();
    uint32 Count();
    uint32 New();
    void Free(uint32 lIndex);

private:
    friend struct ZAllocIndexLayoutCheck;

    uint32 *m_pArray;                // 0x04 one word per index slot
    uint32 m_lNrElements;            // 0x08 slot count, 1 << lNrIndexBits
    uint32 m_lFirstFreeIndex;        // 0x0c free-list head, 0xffffffff when empty
    uint32 m_lActiveCount;           // 0x10 number of handed-out indexes
};

typedef char check_zallocindex_size[(sizeof(void *) != 4 || (sizeof(ZAllocIndex) == 0x14)) ? 1 : -1];
typedef char check_zallocindex_align[(sizeof(void *) != 4 || (__alignof__(ZAllocIndex) == 4)) ? 1 : -1];

#if defined(OPENBLOOD_TARGET_PS2)
struct ZAllocIndexLayoutCheck {
    typedef char check_zallocindex_array_offset[((unsigned int)&(((ZAllocIndex *)0)->m_pArray) == 0x04) ? 1 : -1];
    typedef char check_zallocindex_nr_elements_offset[((unsigned int)&(((ZAllocIndex *)0)->m_lNrElements) == 0x08) ? 1 : -1];
    typedef char check_zallocindex_first_free_index_offset[((unsigned int)&(((ZAllocIndex *)0)->m_lFirstFreeIndex) == 0x0c) ? 1 : -1];
    typedef char check_zallocindex_active_count_offset[((unsigned int)&(((ZAllocIndex *)0)->m_lActiveCount) == 0x10) ? 1 : -1];
};
#endif

#endif
