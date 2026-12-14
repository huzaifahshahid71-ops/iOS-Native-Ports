#ifndef OPENBLOOD_INCLUDE_ENGINE_AUDIO_SOUNDENGINE_SOUNDOBJECTMANAGER_H
#define OPENBLOOD_INCLUDE_ENGINE_AUDIO_SOUNDENGINE_SOUNDOBJECTMANAGER_H

#include "openblood/engine_types.h"

class IInputSerializerStream;
class IOutputSerializerStream;
class ZSoundObject;
struct ALLOCREF;

class ZSoundObjectManager {
public:
    ZSoundObjectManager();
    ~ZSoundObjectManager();
    void CorrectDelayValue(float fPauseTime);
    void Initialize();
    SREF AllocateObject();
    void FreeObject(SREF lKey);
    void Reset();
    void PopScene();
    void Destroy();
    void CheckAndRemoveRefs();
    void Save(IOutputSerializerStream &stream);
    void Load(IInputSerializerStream &stream);
    ZSoundObject *ConvRefToPtr(SREF Ref) const;

private:
    void CheckAndInitRefs();
    ALLOCREF *m_pAllocRef;             // 0x000
    int32 *m_pConvRefs;                // 0x004
    ZSoundObject *m_pObjects;          // 0x008
    int32 m_FreeMemTab[512];           // 0x00c
    int32 m_lNumObjects;               // 0x80c
    int32 m_lNextFree;                 // 0x810
};

struct SRefLink {
    REF m_rRef;                                  // 0x0
    uint32 m_lNext;                              // 0x4
};

class ZRefAlloc {
public:
    ZRefAlloc();
    void Initialize();
    uint32 AllocRef();
    void FreeRef(uint32 lRef);
    uint32 AddToChain(uint32 lChainEntry, REF rValue);
    void FreeChain(uint32 lRefChainIdx);
    int32 GetChainLength(uint32 lChainIdx);
    void SaveRefChain(IOutputSerializerStream &_stream, uint32 lChainIndex);
    uint32 LoadRefChain(IInputSerializerStream &_stream);
    bool IsEmpty() const { return m_lNumLinks == 0; }
    SRefLink *GetLink(uint32 lLink) {
        if (lLink == 0 || lLink == 0x80000000)
            return 0;
        return &m_Links[lLink];
    }

private:
    int32 m_lNumLinks;                           // 0x0
    int32 m_lNextFree;                           // 0x4
    SRefLink m_Links[2248];                      // 0x8
};

typedef char check_zrefalloc_size[(sizeof(void *) != 4 || (sizeof(ZRefAlloc) == 0x4648)) ? 1 : -1];

#endif
