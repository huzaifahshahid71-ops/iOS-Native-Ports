#ifndef OPENBLOOD_INCLUDE_ENGINE_ENGINEDATA_LISTUSER_H
#define OPENBLOOD_INCLUDE_ENGINE_ENGINEDATA_LISTUSER_H

#include "engine/zstdlib/mempool.h"
class ZBaseGeom;

// One block of the dynamic member list. The three slots hold node references
// (the low three bits are flags); pNextBlock continues the chain.
struct SDynBlock {
    enum { NodeCount = 3 };

    union {
        struct {
            uintptr uNode1;             // 0x00
            uintptr uNode2;             // 0x04
            uintptr uNode3;             // 0x08
        };
        uintptr nodes[NodeCount];
    };
    SDynBlock *pNextBlock;      // 0x0c
};

typedef char check_sdynblock_size[(sizeof(SDynBlock) == SDynBlock::NodeCount * sizeof(uintptr) + sizeof(SDynBlock *)) ? 1 : -1];

struct CListUserLayoutCheck;

class CListUser : public CMemPool {
    friend struct CListUserLayoutCheck;

public:
    virtual void AnalyzeCatch(unsigned int uLengthCol, void *pCallerNode);
    virtual bool IsNodeInList(unsigned int uListID, void *pNode);
    virtual uintptr *UnfoldList(unsigned int *pListLength, unsigned int uListID);
    virtual uintptr *GetCatchBuffer(unsigned int *pMaxInput);
    virtual void DisconnectFromAllMembers(void *pCallerNode);
    virtual void NotifyAllMembers(void *pCallerNode);
    virtual bool DisconnectNodeFromNode(ZBaseGeom *pNode1, ZBaseGeom *pNode2);
    virtual void ConvertOffsetsToRefs(const unsigned int *pRemapTable);
    virtual unsigned int GetTotalBufferSize();
    virtual uintptr *GetFullBuffer();
    virtual unsigned int AddRuntimeMember(void *pNode);
    virtual void RemoveRuntimeMember(void *pNode);
    CListUser(void *pGenBuf);
    ~CListUser();
    unsigned int StaticBufferSize() const { return m_uSizeOfStaticBuf; }
    bool IsNodeInDynamicList(unsigned int uListID, void *pNode);
    bool IsNodeInStaticList(unsigned int uListID, void *pNode);
    bool DisconnectFromList(unsigned int uListID, void *pNode);
    unsigned int DisconnectFromDynamicList(unsigned int uListID, void *pNode);
    unsigned int DisconnectFromStaticList(unsigned int uListID, void *pNode);

private:
    void ClearHoleInStaticList(uintptr *pPtr);
    void ConvertInDynamicBuf(uintptr uDynAddr, const unsigned int *pRemapTable);
    void FixMember(uintptr *pWriteTo, uintptr uVal, const unsigned int *pRemapTable);
    unsigned int PriUnfoldList(uintptr *pGetMembers, unsigned int uListID);
    unsigned int QuickStaticDelete(unsigned int uListID, uintptr *pListPos, void *pNode, bool bIsFromTo);
    unsigned int TrackDownInStaticList(unsigned int uListID, void *pNode, bool bPermitDelete);
    unsigned int m_uSizeOfStaticBuf;              // 0x1c
    uintptr *m_pStaticBuf;                        // 0x20
    unsigned int m_uSizeOfDynamicBuf;             // 0x24
    SDynBlock *m_pDynamicBuf;                     // 0x28
    unsigned int m_uSizeOfRuntimeBuf;             // 0x2c
    CMemPool *m_pGetDynEntryPool;                 // 0x30
    unsigned int m_uMaxLength;                    // 0x34
    uintptr *m_pCollidedWith;                     // 0x38
    uintptr *m_pInternalListUnfold;               // 0x3c
    uintptr *m_pInternalOutBuf;                   // 0x40

    bool ConnectToList(unsigned int uListID, void *pNode);
    unsigned int ConnectBatchToList(unsigned int uListID, uintptr *pNodes, int iLength);
    unsigned int TrackDownInDynamicList(unsigned int uListID, void *pNode, bool bPermitDelete);
};

typedef char check_clistuser_size[(sizeof(void *) != 4 || (sizeof(CListUser) == 0x44)) ? 1 : -1];
typedef char check_clistuser_align[(sizeof(void *) != 4 || (__alignof__(CListUser) == 4)) ? 1 : -1];

// The pinned EE toolchain ships no <stddef.h>, so member offsets are checked
// with the standard null-object address idiom in compile-time array bounds.
// The check struct is a friend because the recovered fields are private.
#define OPENBLOOD_MEMBER_OFFSET(type, member) ((unsigned int)&(((type *)0)->member))
#if defined(OPENBLOOD_TARGET_PS2)
struct CListUserLayoutCheck {
    typedef char check_clistuser_max_length_offset[(OPENBLOOD_MEMBER_OFFSET(CListUser, m_uMaxLength) == 0x34) ? 1 : -1];
    typedef char check_clistuser_collided_with_offset[(OPENBLOOD_MEMBER_OFFSET(CListUser, m_pCollidedWith) == 0x38) ? 1 : -1];
};
#endif
#undef OPENBLOOD_MEMBER_OFFSET

#endif
