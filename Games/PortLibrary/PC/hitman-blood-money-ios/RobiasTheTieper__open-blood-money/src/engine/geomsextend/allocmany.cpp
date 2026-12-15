#include "engine/geomsextend/allocmany.h"
#include "engine/system/debugbreak.h"
#include "engine/geomsextend/zfactoryproducer.h"
#include "engine/zstdlib/zbasegeom.h"
#include "engine/serializerlib/serializerstream.h"
#include "engine/system/sysinterface.h"
#include "engine/geomsbase/zparticleemitter.h"
#include "openblood/crt.h"

TypeID ZAllocMany::m_Id = 0;
TypeID ZAllocMany::m_Mask = 0;
ZFactoryProducer<ZAllocMany> ZAllocMany_Producer(0x1000ca,
    ZGEOMCLASSINFO("ZAllocMany", sizeof(ZAllocMany), 0, 0x1000ca, 0, "ZGROUP",
        ZGeomValidator<ZAllocMany>::SetTypeIDAndMask, &ZAllocMany::m_Id, &ZAllocMany::m_Mask));
ZGEOMCLASSINFO &ZAllocMany::m_OldClassInfo = ZAllocMany_Producer.m_Data;
ZROUTCLASSINFO ZGEOM_TimeOutDelete_ClassInfo("ZGEOM_TimeOutDelete", sizeof(CTimeOutDelete), 0, "TimeOutDelete", "ZGEOM", 100,
    ZEventBase::ROUTCASE_Command, 0);
ZFactoryProducer<CTimeOutDelete> CTimeOutDelete_Producer("ZGEOM_TimeOutDelete", ZGEOM_TimeOutDelete_ClassInfo);
ZFactoryProducer<CTimeOutDelete> CTimeOutDelete_Producer2("TimeOutDelete", ZGEOM_TimeOutDelete_ClassInfo);

// 0x0019b5c0: ZAllocMany::ZAllocMany (80 bytes)
ZAllocMany::ZAllocMany(const char *szName, ZBaseGeom *pBaseGeom) : ZGROUP(szName, pBaseGeom) {
    m_iNumObjects = 0;
    m_iNumFree = 0;
    m_iFreeIndex = 0;
    m_pOriginal = 0;
    m_bClone = false;
    m_bInitClones = true;
    m_pFreeObjects = 0;
}

// 0x0019b610: ZAllocMany::ZAllocMany (80 bytes)

// 0x0019b660: ZAllocMany::Activate (192 bytes)
void ZAllocMany::Activate(bool b) {
    ZGROUP::Activate(b);
    if (m_pFreeObjects) {
        if (b) {
            for (int i = 0; i < m_iNumObjects; i++) {
                m_pFreeObjects[i]->MakeActive();
            }
        } else {
            for (int i = 0; i < m_iNumObjects; i++) {
                m_pFreeObjects[i]->MakeInactive();
            }
        }
    }
}

// 0x0019b720: ZAllocMany::~ZAllocMany (72 bytes)
ZAllocMany::~ZAllocMany() {
    if (m_pFreeObjects) {
        delete m_pFreeObjects;
    }
}

// 0x0019b768: ZAllocMany::~ZAllocMany (72 bytes)

// 0x0019b7b0: ZAllocMany::~ZAllocMany (76 bytes)

// 0x0019b7fc: ZAllocMany::CopyData (100 bytes)
void ZAllocMany::CopyData(const ZGEOM *pSrc) {
    ZGROUP::CopyData(pSrc);
    if ((pSrc->GetObjectId() & m_Mask) == m_Id) {
        m_iNumObjects = static_cast<const ZAllocMany *>(pSrc)->m_iNumObjects;
    }
}

// 0x0019b860: ZAllocMany::ClassInit (20 bytes)
void ZAllocMany::ClassInit() {
    ZGROUP::ClassInit();
}

// 0x0019b874: ZAllocMany::ClassInit2 (384 bytes)
void ZAllocMany::ClassInit2() {
    ZGEOM::ClassInit2();
    if (strcasecmp(GetOldClassInfo()->m_szClassInfoName, "ZCigs") == 0) {
        for (ZBaseGeom *pBaseGeom = m_pBaseGeom; pBaseGeom; RecurGetNext(const_cast<const ZBaseGeom **>(&pBaseGeom))) {
            if (IsGeomType<ZParticleEmitter>(pBaseGeom->m_pExtraGeom)) {
                static_cast<ZParticleEmitter *>(pBaseGeom->m_pExtraGeom)->m_bAutoStart = false;
            } else if (strcasecmp(pBaseGeom->m_pExtraGeom->GetOldClassInfo()->m_szClassInfoName, "ZCigs") != 0) {
                pBaseGeom->Hide(true);
            }
        }
    }
    if (m_bClone) {
        if (strcasecmp(GetOldClassInfo()->m_szClassInfoName, "ZCigs") != 0) {
            MakeInactive();
        }
        for (ZBaseGeom *pBaseGeom = m_pBaseGeom; pBaseGeom; RecurGetNext(const_cast<const ZBaseGeom **>(&pBaseGeom))) {
            pBaseGeom->MakeInactive();
        }
    } else {
        m_pFreeObjects = new ZAllocMany *[m_iNumObjects];
    }
}

// 0x0019b9f4: ZAllocMany::PostClassInit (168 bytes)
void ZAllocMany::PostClassInit() {
    ZGEOM::PostClassInit();
    if (m_iNumObjects != 0 && !m_bClone && m_bInitClones) {
        m_iNumFree = m_iNumObjects;
        ZGROUP *pCloneGroup = static_cast<ZGROUP *>(RefToPtr(m_rCloneGroup));
        if (pCloneGroup) {
            int32 i = 0;
            for (ZBaseGeom *pGeom = pCloneGroup->m_pGroupFirst; pGeom; pGeom = pGeom->Next()) {
                ZAllocMany *pClone = static_cast<ZAllocMany *>(pGeom->m_pExtraGeom);
                pClone->m_pOriginal = this;
                m_pFreeObjects[i] = pClone;
                i++;
            }
        }
        m_bInitClones = false;
    }
}

// 0x0019ba9c: ZAllocMany::PostLoad (180 bytes)
bool ZAllocMany::PostLoad(ISerializerStream &stream) {
    if (stream.IsSavedGame() && !m_bClone) {
        for (int i = 0; i < m_iNumObjects; i++) {
            uint32 rFree;
            stream.Exchange("FreeRef", rFree);
            m_pFreeObjects[i] = static_cast<ZAllocMany *>(RefToPtr(rFree));
        }
    }
    return true;
}

// 0x0019bb50: ZAllocMany::PostSave (172 bytes)
void ZAllocMany::PostSave(ISerializerStream &stream) {
    if (stream.IsSavedGame() && !m_bClone) {
        for (int i = 0; i < m_iNumObjects; i++) {
            uint32 rFree = m_pFreeObjects[i]->GetRef();
            stream.Exchange("FreeRef", rFree);
        }
    }
}

// 0x0019bbfc: ZAllocMany::AllocOne (96 bytes)
ZAllocMany *ZAllocMany::AllocOne(ZGROUP *pParent, bool AllocCyclic) {
    if (!AllocCyclic && m_iNumFree == 0) {
        return 0;
    }
    m_iNumFree--;
    ZAllocMany *pFreeObject = m_pFreeObjects[m_iFreeIndex++];
    if (AllocCyclic && m_iFreeIndex == m_iNumObjects) {
        m_iFreeIndex = 0;
    }
    return pFreeObject;
}

// 0x0019bc5c: ZAllocMany::FreeOne (212 bytes)
void ZAllocMany::FreeOne(ZAllocMany *pGeom, bool ReorderArray) {
    m_iNumFree++;
    if (ReorderArray) {
        m_iFreeIndex--;
        for (int i = 0; i < m_iNumObjects; i++) {
            if (pGeom == m_pFreeObjects[i] && m_iFreeIndex != i) {
                memmove(&m_pFreeObjects[i], &m_pFreeObjects[i + 1], (m_iNumObjects - i - 1) * sizeof(ZAllocMany *));
                m_pFreeObjects[m_iNumObjects - 1] = pGeom;
                break;
            }
        }
    }
}

// 0x0019bd30: ZAllocMany::Duplicate (144 bytes)
ZGEOM *ZAllocMany::Duplicate(ZGROUP *pDestGroup, const char *szName, bool Recursive) {
    ZAllocMany *pObject = AllocOne(pDestGroup, true);
    if (pObject) {
        pObject->MakeActiveRecursive();
        pObject->SendCommandRecursive(m_msgActivate, 0, 0);
        pDestGroup->AttachGeom(pObject, true);
    }
    return pObject;
}

// 0x0019bdc0: ZAllocMany::DuplicateInit (192 bytes)
ZGEOM *ZAllocMany::DuplicateInit(ZGROUP *pDestGroup, const float *m0, const float *p0, const char *DupName, bool Recursive) {
    ZAllocMany *pObject = AllocOne(pDestGroup, true);
    if (pObject) {
        pDestGroup->AttachGeom(pObject, true);
        pObject->SetMatPos(m0, p0);
        pObject->MakeActiveRecursive();
        pObject->SendCommandRecursive(m_msgActivate, 0, 0);
    }
    return pObject;
}

// 0x0019be80: ZAllocMany::DuplicateInitAsOriginal (180 bytes)
ZGEOM *ZAllocMany::DuplicateInitAsOriginal(ZGROUP *pDestGroup, const float *m0, const float *p0, const char *DupName, bool Recursive) {
    ZAllocMany *pClone = static_cast<ZAllocMany *>(DuplicateInit(pDestGroup, m0, p0, DupName, Recursive));
    if (pClone) {
        ZBaseGeom *pSrcGeom = pClone->m_pOriginal->m_pBaseGeom;
        M33 mat;
        V3 pos;
        for (ZBaseGeom *pDstGeom = pClone->m_pBaseGeom; pDstGeom; pClone->RecurGetNext(const_cast<const ZBaseGeom **>(&pDstGeom))) {
            pSrcGeom->GetMatPos(mat, pos);
            pDstGeom->SetMatPos(mat, pos);
            pClone->m_pOriginal->RecurGetNext(const_cast<const ZBaseGeom **>(&pSrcGeom));
        }
    }
    return pClone;
}

// 0x0019bf34: ZAllocMany::Free (48 bytes)
void ZAllocMany::Free(bool ReorderArray) {
    if (!m_bClone) {
        ZDebugBreak();
    }
    m_pOriginal->FreeOne(this, ReorderArray);
}

// 0x0019bf64: CTimeOutDelete::Init (68 bytes)
void CTimeOutDelete::Init() {
    if (m_bAutoStart) {
        bool bActive = (m_pBaseGeom->m_pBaseGeom->m_lControl & BASEGEOM_Inactive) == 0;
        if (bActive) {
            StartCountdown();
        }
    }
}

// 0x0019bfa8: CTimeOutDelete::StartCountdown (100 bytes)
void CTimeOutDelete::StartCountdown() {
    m_fEndTime = g_pSysInterface->FrameTime + m_fTimeOut;
    ActivateFrameUpdate(false);
}

// 0x0019c00c: CTimeOutDelete::FrameUpdate (192 bytes)
void CTimeOutDelete::FrameUpdate() {
    bool bTimedOut = !(g_pSysInterface->FrameTime < m_fEndTime);
    if (bTimedOut) {
        if (m_eOperation != TO_DEACTIVATE) {
            if (m_eOperation == TO_DELETE) {
                m_pBaseGeom->Delete();
            }
        } else {
            DeactivateFrameUpdate();
            m_pBaseGeom->MakeInactive();
            if (IsGeomType<ZAllocMany>(m_pBaseGeom)) {
                static_cast<ZAllocMany *>(m_pBaseGeom)->Free(false);
            }
        }
    }
}

// 0x0019c0cc: CTimeOutDelete::Command (48 bytes)
int32 CTimeOutDelete::Command(ZMSG Msg, void *pData) {
    if (m_msgActivate == Msg) {
        StartCountdown();
    }
    return 0;
}

// 0x0019c0fc: CTimeOutDelete::PostLoad (112 bytes)
bool CTimeOutDelete::PostLoad(ISerializerStream &stream) {
    bool bResult = ZEventBase::PostLoad(stream);
    if (stream.IsSavedGame()) {
        Reset();
    }
    return bResult;
}

// 0x0019c16c: __static_initialization_and_destruction_0 (936 bytes)

// 0x0019c514: global constructors keyed to ZAllocMany::m_Id (28 bytes)

// 0x0019c530: global destructors keyed to ZAllocMany::m_Id (28 bytes)

// 0x00442a44: CTimeOutDelete::~CTimeOutDelete (36 bytes)
CTimeOutDelete::~CTimeOutDelete() {}

// 0x00442a68: CTimeOutDelete::~CTimeOutDelete (64 bytes)

// 0x00442aa8: ZAllocMany::GetProperties (12 bytes)
const ZPropertyInfo &ZAllocMany::GetProperties() const {
    return Info;
}

// 0x00442ab4: ZAllocMany::GetObjectId (12 bytes)
TypeID ZAllocMany::GetObjectId() const {
    return m_Id;
}

// 0x00442ac0: ZAllocMany::GetObjectIdAndMask (28 bytes)
void ZAllocMany::GetObjectIdAndMask(TypeID &id, TypeID &mask) const {
    id = m_Id;
    mask = m_Mask;
}

// 0x00442adc: ZAllocMany::GetOldClassInfo (12 bytes)
ZGEOMCLASSINFO *ZAllocMany::GetOldClassInfo() const {
    return &m_OldClassInfo;
}

// 0x00442ae8: CTimeOutDelete::GetProperties (12 bytes)
const ZPropertyInfo &CTimeOutDelete::GetProperties() const {
    return Info;
}

// 0x00442af4: CTimeOutDelete::GetEventPriority (8 bytes)
EEventPriority CTimeOutDelete::GetEventPriority() const {
    return PRIORITY_VeryHigh;
}

// 0x00442afc: ZGeomValidator<ZAllocMany>::SetTypeIDAndMask (20 bytes)
template void ZGeomValidator<ZAllocMany>::SetTypeIDAndMask(TypeID, TypeID);

// 0x00442b10: ZFactoryProducer<ZAllocMany>::Create (72 bytes)
template ZGEOM *ZFactoryProducer<ZAllocMany>::Create(ZGEOMCLASSINFO &);

// 0x00442b58: ZFactoryProducer<CTimeOutDelete>::Create (104 bytes)
template ZBaseConRout *ZFactoryProducer<CTimeOutDelete>::Create(ZROUTCLASSINFO &);

// 0x00442bc0: znew_placement<ZAllocMany, char const*, ZBaseGeom*> (48 bytes)
template ZAllocMany *znew_placement<ZAllocMany, const char *, ZBaseGeom *>(void *, const char *, ZBaseGeom *);

