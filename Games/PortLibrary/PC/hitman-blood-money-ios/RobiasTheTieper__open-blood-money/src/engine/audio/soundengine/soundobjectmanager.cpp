#include "engine/audio/soundengine/sound.h"
#include "engine/audio/soundobject_controllers.h"
#include "engine/fysix/fysix_vector.h"
#include "engine/geomsextend/zfactoryproducer.h"
#include "engine/globals/globals.h"
#include "engine/serializerlib/serializerstream.h"
#include "engine/system/sysinterface.h"
#include "engine/zstdlib/zmath.h"
#include "openblood/crt.h"

static int g_numControllers = 0;

// 0x00163ba8: ZSoundObjectManager::ZSoundObjectManager (24 bytes)
ZSoundObjectManager::ZSoundObjectManager() {
    m_pAllocRef = 0;
    m_pConvRefs = 0;
    m_pObjects = 0;
    m_lNextFree = 0;
    m_lNumObjects = 0;
}

// 0x00163bc0: ZSoundObjectManager::~ZSoundObjectManager (8 bytes)
ZSoundObjectManager::~ZSoundObjectManager() {
}

// 0x00163bc8: ZSoundObjectManager::CorrectDelayValue (108 bytes)
void ZSoundObjectManager::CorrectDelayValue(float fPauseTime) {
    if (!m_pObjects)
        return;
    for (int32 a = 0; a < 512; a++) {
        if (m_pObjects[a].m_lKey == 0)
            continue;
        if (m_pObjects[a].m_fDelay == 0.0f)
            continue;
        if (!(m_pObjects[a].SoundCon & SOUNDCON_Paused))
            continue;
        m_pObjects[a].m_fDelay += fPauseTime;
    }
}

// 0x00163c34: ZSoundObjectManager::Initialize (240 bytes)
void ZSoundObjectManager::Initialize() {
    Reset();
    if (!m_pObjects)
        m_pObjects = reinterpret_cast<ZSoundObject *>(new char[512 * sizeof(ZSoundObject)]);
    int32 a;
    for (a = 0; a < 511; a++) {
        m_FreeMemTab[a] = a + 1;
        znew_placement<ZSoundObject>(&m_pObjects[a]);
        m_pObjects[a].m_lKey = 0;
        m_pObjects[a].m_pControllers = new SoundObject::ZControllers;
        g_numControllers++;
    }
    m_FreeMemTab[a] = -1;
    m_pObjects[a].m_lKey = 0;
    CheckAndInitRefs();
}

// 0x00163d24: ZSoundObjectManager::Destroy (228 bytes)
void ZSoundObjectManager::Destroy() {
    if (m_pObjects) {
        for (int32 a = 0; a < 511; a++) {
            ZSoundObject *pObject = &m_pObjects[a];
            SoundObject::ZControllers *pControllers = pObject->m_pControllers;
            if (pControllers) {
                pControllers->~ZControllers();
                ::operator delete(pControllers);
            }
            g_numControllers--;
            pObject->m_pControllers = 0;
            if (pObject->m_lKey)
                pObject->~ZSoundObject();
        }
        ::operator delete(m_pObjects);
        m_pObjects = 0;
    }
    delete m_pAllocRef;
    m_pAllocRef = 0;
    delete m_pConvRefs;
    m_pConvRefs = 0;
}

// 0x00163e08: ZSoundObjectManager::Save (552 bytes)
void ZSoundObjectManager::Save(IOutputSerializerStream &stream) {
    int32 lNumAlloc = 0;
    uint32 TempConvRefs[512];
    int32 a = 0;
    stream.Exchange("ObjectCount", m_lNumObjects);
    memset(TempConvRefs, 0, sizeof(TempConvRefs));
    for (; a < 512; a++) {
        SREF lKey = m_pObjects[a].m_lKey;
        if (lKey != 0)
            TempConvRefs[lKey & m_pAllocRef->m_lRefAnd] = lNumAlloc++;
    }
    stream.Exchange(ZToken::Void, m_pAllocRef->m_lActRefNr);
    stream.Exchange(ZToken::Void, m_pAllocRef->m_lRefAnd);
    stream.Exchange(ZToken::Void, m_pAllocRef->m_lRefShift);
    stream.ExchangeArray(ZToken::Void, m_pAllocRef->m_pRefStack, 1);
    stream.ExchangeRaw(ZToken::Void, m_pAllocRef->m_pUsedRefs, (m_pAllocRef->m_lRefAnd << 2) + 4);
    stream.ExchangeRaw(ZToken::Void, TempConvRefs, (m_pAllocRef->m_lRefAnd << 2) + 4);
    for (a = 0; a < 512; a++) {
        if (m_pObjects[a].m_lKey == 0)
            continue;
        ZSoundObject &object = m_pObjects[a];
        object.Exchange(stream);
        g_pSysInterface->m_pSoundDll->m_AllocRef.SaveRefChain(stream, object.m_lChainIdxCanPlayIn);
        g_pSysInterface->m_pSoundDll->m_AllocRef.SaveRefChain(stream, object.m_lChainIdxDontPlayIn);
        g_pSysInterface->m_pSoundDll->m_AllocRef.SaveRefChain(stream, object.m_lChainIdxNotifyTab);
        g_pSysInterface->m_pSoundDll->m_AllocRef.SaveRefChain(stream, object.m_lChainIdxNotifyStarted);
        g_pSysInterface->m_pSoundDll->m_AllocRef.SaveRefChain(stream, object.m_lChainIdxSlaves);
        g_pSysInterface->m_pSoundDll->m_AllocRef.SaveRefChain(stream, object.m_lChainIdxGroup);
    }
}

// 0x00164030: ZSoundObjectManager::Load (492 bytes)
void ZSoundObjectManager::Load(IInputSerializerStream &stream) {
    Destroy();
    Initialize();
    stream.Exchange("ObjectCount", m_lNumObjects);
    stream.Exchange(ZToken::Void, m_pAllocRef->m_lActRefNr);
    stream.Exchange(ZToken::Void, m_pAllocRef->m_lRefAnd);
    stream.Exchange(ZToken::Void, m_pAllocRef->m_lRefShift);
    stream.ExchangeArray(ZToken::Void, m_pAllocRef->m_pRefStack, 1);
    stream.ExchangeRaw(ZToken::Void, m_pAllocRef->m_pUsedRefs, (m_pAllocRef->m_lRefAnd << 2) + 4);
    stream.ExchangeRaw(ZToken::Void, m_pConvRefs, (m_pAllocRef->m_lRefAnd << 2) + 4);
    int32 a;
    for (a = 0; a < m_lNumObjects; a++) {
        ZSoundObject &currentSoundObject = m_pObjects[a];
        currentSoundObject.Initalize();
        currentSoundObject.Exchange(stream);
        currentSoundObject.m_lChainIdxCanPlayIn = g_pSysInterface->m_pSoundDll->m_AllocRef.LoadRefChain(stream);
        currentSoundObject.m_lChainIdxDontPlayIn = g_pSysInterface->m_pSoundDll->m_AllocRef.LoadRefChain(stream);
        currentSoundObject.m_lChainIdxNotifyTab = g_pSysInterface->m_pSoundDll->m_AllocRef.LoadRefChain(stream);
        currentSoundObject.m_lChainIdxNotifyStarted = g_pSysInterface->m_pSoundDll->m_AllocRef.LoadRefChain(stream);
        currentSoundObject.m_lChainIdxSlaves = g_pSysInterface->m_pSoundDll->m_AllocRef.LoadRefChain(stream);
        currentSoundObject.m_lChainIdxGroup = g_pSysInterface->m_pSoundDll->m_AllocRef.LoadRefChain(stream);
    }
    m_lNextFree = a;
}

// 0x0016421c: ZSoundObjectManager::PopScene (48 bytes)
void ZSoundObjectManager::PopScene() {
    Destroy();
    CheckAndRemoveRefs();
    Reset();
}

// 0x0016424c: ZSoundObjectManager::Reset (12 bytes)
void ZSoundObjectManager::Reset() {
    m_lNextFree = 0;
    m_lNumObjects = 0;
}

// 0x00164258: ZSoundObjectManager::ConvRefToPtr (144 bytes)
ZSoundObject *ZSoundObjectManager::ConvRefToPtr(SREF Ref) const {
    ZSoundObject *pObject;
    if (m_pAllocRef == 0 || Ref == 0)
        pObject = 0;
    else if (!m_pAllocRef->CheckRefActive(Ref))
        pObject = 0;
    else {
        int32 lEntry = m_pConvRefs[Ref & m_pAllocRef->m_lRefAnd];
        if (lEntry == -1)
            pObject = 0;
        else
            pObject = &m_pObjects[lEntry];
    }
    return pObject;
}

// 0x001642e8: ZSoundObjectManager::AllocateObject (272 bytes)
SREF ZSoundObjectManager::AllocateObject() {
    if (m_lNumObjects >= 511)
        return 0;
    int32 lEntry = m_lNextFree;
    znew_placement<ZSoundObject>(&m_pObjects[lEntry]);
    m_lNextFree = m_FreeMemTab[m_lNextFree];
    REF rRef = m_pAllocRef->NewRef();
    m_pConvRefs[rRef & m_pAllocRef->m_lRefAnd] = lEntry;
    m_pObjects[lEntry].m_lKey = rRef;
    m_pObjects[lEntry].Initalize();
    m_pObjects[lEntry].m_lChainIdxCanPlayIn = 0;
    m_pObjects[lEntry].m_lChainIdxDontPlayIn = 0;
    m_pObjects[lEntry].m_lChainIdxNotifyTab = 0;
    m_pObjects[lEntry].m_lChainIdxNotifyStarted = 0;
    m_pObjects[lEntry].m_rGeomRef = 0;
    zmath::vset(m_pObjects[lEntry].m_vLocalOrient, 0.0f, 0.0f, 1.0f);
    zmath::vset(m_pObjects[lEntry].m_vOrientation, 0.0f, 0.0f, 1.0f);
    m_lNumObjects++;
    return rRef;
}

// 0x001643f8: ZSoundObjectManager::FreeObject (176 bytes)
void ZSoundObjectManager::FreeObject(SREF lKey) {
    if (lKey == 0)
        return;
    if (!m_pAllocRef->FreeRef(lKey))
        return;
    int32 lEntry = m_pConvRefs[lKey & m_pAllocRef->m_lRefAnd];
    m_FreeMemTab[lEntry] = m_lNextFree;
    m_pObjects[lEntry].m_lKey = 0;
    m_lNextFree = lEntry;
    m_pConvRefs[lKey & m_pAllocRef->m_lRefAnd] = -1;
    m_lNumObjects--;
}

// 0x001644a8: ZSoundObjectManager::CheckAndInitRefs (132 bytes)
void ZSoundObjectManager::CheckAndInitRefs() {
    CheckAndRemoveRefs();
    m_pAllocRef = new ALLOCREF(9, 512);
    m_pConvRefs = new int32[m_pAllocRef->m_lRefAnd + 1];
    memset(m_pConvRefs, 0, (m_pAllocRef->m_lRefAnd + 1) * sizeof(int32));
    m_pAllocRef->m_bCheckLock = false;
}

// 0x0016452c: ZSoundObjectManager::CheckAndRemoveRefs (76 bytes)
void ZSoundObjectManager::CheckAndRemoveRefs() {
    if (m_pAllocRef) {
        delete m_pAllocRef;
        delete m_pConvRefs;
        m_pAllocRef = 0;
        m_pConvRefs = 0;
    }
}

// 0x00164578: ZRefAlloc::ZRefAlloc (20 bytes)
ZRefAlloc::ZRefAlloc() {
    Initialize();
}

// 0x0016458c: ZRefAlloc::Initialize (68 bytes)
void ZRefAlloc::Initialize() {
    m_lNumLinks = 0;
    m_lNextFree = 1;
    int32 lLink = 1;
    int32 lNext;
    do {
        lNext = lLink + 1;
        m_Links[lLink].m_lNext = lNext | 0x80000000;
        lLink = lNext;
    } while (lNext < 2247);
    m_Links[lLink].m_lNext = 0;
}

// 0x001645d0: ZRefAlloc::AllocRef (60 bytes)
uint32 ZRefAlloc::AllocRef() {
    uint32 lRef = m_lNextFree;
    SRefLink *pLink = &m_Links[lRef];
    int32 lNumLinks = m_lNumLinks + 1;
    uint32 lNextFree = pLink->m_lNext & 0x7fffffff;
    m_lNumLinks = lNumLinks;
    m_lNextFree = lNextFree;
    pLink->m_lNext = 0xfffffffe;
    return lRef;
}

// 0x0016460c: ZRefAlloc::FreeRef (44 bytes)
void ZRefAlloc::FreeRef(uint32 lRef) {
    SRefLink &link = m_Links[lRef];
    link.m_lNext = m_lNextFree | 0x80000000;
    m_lNextFree = lRef;
    m_lNumLinks--;
}

// 0x00164638: ZRefAlloc::AddToChain (132 bytes)
uint32 ZRefAlloc::AddToChain(uint32 lChainEntry, REF rValue) {
    uint32 lNewEntry = AllocRef();
    SRefLink *pNewLink = &m_Links[lNewEntry];
    pNewLink->m_rRef = rValue;
    if (lChainEntry == 0x80000000 || lChainEntry == 0) {
        pNewLink->m_lNext = 0x80000000;
        return lNewEntry;
    }
    SRefLink *pLink = &m_Links[lChainEntry];
    pNewLink->m_lNext = pLink->m_lNext;
    pLink->m_lNext = lNewEntry;
    return lChainEntry;
}

// 0x001646bc: ZRefAlloc::FreeChain (100 bytes)
void ZRefAlloc::FreeChain(uint32 lRefChainIdx) {
    if (m_lNumLinks != 0) {
        while (lRefChainIdx != 0x80000000 && lRefChainIdx != 0) {
            uint32 lPrev = lRefChainIdx;
            SRefLink *pLink = &m_Links[lRefChainIdx];
            lRefChainIdx = pLink->m_lNext;
            FreeRef(lPrev);
        }
    }
}

// 0x00164720: ZRefAlloc::GetChainLength (104 bytes)
int32 ZRefAlloc::GetChainLength(uint32 lChainIdx) {
    int32 lLength = 0;
    SRefLink *pLink = GetLink(lChainIdx);
    while (pLink) {
        pLink = GetLink(pLink->m_lNext);
        lLength++;
    }
    return lLength;
}

// 0x00164788: ZRefAlloc::SaveRefChain (192 bytes)
void ZRefAlloc::SaveRefChain(IOutputSerializerStream &_stream, uint32 lChainIndex) {
    int32 lCnt = GetChainLength(lChainIndex);
    _stream.Exchange(ZToken::Void, lCnt);
    SRefLink *p = GetLink(lChainIndex);
    while (p) {
        _stream.Exchange(ZToken::Void, p->m_rRef);
        p = GetLink(p->m_lNext);
    }
}

// 0x00164848: ZRefAlloc::LoadRefChain (148 bytes)
uint32 ZRefAlloc::LoadRefChain(IInputSerializerStream &_stream) {
    int32 lCount;
    int32 lChainIdx = 0;
    _stream.Exchange(ZToken::Void, lCount);
    while (lCount != 0) {
        int32 lValue = 0;
        _stream.Exchange(ZToken::Void, lValue);
        lChainIdx = AddToChain(lChainIdx, lValue);
        lCount--;
    }
    return lChainIdx;
}

// 0x0043e66c: znew_placement<ZSoundObject> (40 bytes)
template ZSoundObject *znew_placement<ZSoundObject>(void *p);
