#include "openblood/zfactoryproducerpure.h"
#include "engine/geomsbase/zgeom.h"
#include "engine/serializerlib/serializerstream.h"
#include "engine/enginedata/geombuffer.h"
#include "engine/zstdlib/zbasegeom.h"
#include "engine/geomsbase/baseevent.h"
#include "engine/enginedata/enginedatabase.h"
#include "engine/geomsbase/zgroup.h"
#include "engine/geomsbase/zroom.h"
#include "engine/globals/classinfo.h"
#include "engine/zstdlib/chunk.h"
#include "engine/zstdlib/zmath.h"
#include "engine/system/abs.h"
#include "engine/system/sysinterface.h"
#include "engine/globals/globals.h"
#include "engine/system/_ps2/dot.h"
#include "openblood/crt.h"

TypeID ZGEOM::m_Id = 0;
ZGEOM::EStatus ZGEOM::m_PreferedStatus = ZGEOM::STATUS_New;
ZBaseGeom *g_pBaseGeom = 0;
const char *g_pGeomName = 0;

TypeID ZGEOM::m_Mask = 0;
ZFactoryProducerPure<ZGEOM> ZGEOM_Producer(0,
    ZGEOMCLASSINFO("ZGEOM", sizeof(ZGEOM), 0, 0, 0, 0,
        ZGeomValidator<ZGEOM>::SetTypeIDAndMask, &ZGEOM::m_Id, &ZGEOM::m_Mask));
ZGEOMCLASSINFO &ZGEOM::m_OldClassInfo = ZGEOM_Producer.m_Data;

template <>
void ISerializerStream::Exchange<ZEventBase>(ZToken token, ZEventBase &data);

// 0x0017a564: ZGEOM::GetPosition (36 bytes)
void ZGEOM::GetPosition(V3 &p) {
    const float *pos = m_pBaseGeom->m_vPos;
    float x = pos[0];
    float y = pos[1];
    float z = pos[2];
    p[0] = x;
    p[1] = y;
    p[2] = z;
}

// 0x0017a588: ZGEOM::GetMatrix (32 bytes)
void ZGEOM::GetMatrix(M33 &p) {
    mcpy(p, m_pBaseGeom->m_mMat);
}

// 0x0017a5a8: ZGEOM::GetInactive (8 bytes)
void ZGEOM::GetInactive(bool &p) {}

// 0x0017a5b0: ZGEOM::GetBoundingBox (8 bytes)
void ZGEOM::GetBoundingBox(EBoundingBox &p) {}

// 0x0017a5b8: ZGEOM::GetPrim (8 bytes)
void ZGEOM::GetPrim(uint32 &p) {}

// 0x0017a5c0: ZGEOM::SetPosition (24 bytes)
void ZGEOM::SetPosition(const V3 &p) {
    m_pBaseGeom->SetPos(p);
}

// 0x0017a5d8: ZGEOM::SetMatrix (24 bytes)
void ZGEOM::SetMatrix(const M33 &m) {
    m_pBaseGeom->SetMat(m);
}

// 0x0017a5f0: ZGEOM::SetInactive (8 bytes)
void ZGEOM::SetInactive(const bool &p) {}

// 0x0017a5f8: ZGEOM::SetBoundingBox (8 bytes)
void ZGEOM::SetBoundingBox(const EBoundingBox &p) {}

// 0x0017a600: ZGEOM::SetPrim (28 bytes)
void ZGEOM::SetPrim(const uint32 &p) {
    m_pBaseGeom->SetPrim(p);
}

// 0x0017a61c: ZGEOM::GetRef (32 bytes)
REF ZGEOM::GetRef() const {
    return ZGeomBuffer::m_Instance->GeomPtrToRef(this);
}

// 0x0017a63c: ZGEOM::RefToPtr (32 bytes)
ZGEOM *ZGEOM::RefToPtr(const REF ref) {
    return ZGeomBuffer::m_Instance->GeomRefToPtr(ref);
}

// 0x0017a65c: ZGEOM::RequestCustomDraw (16 bytes)
bool ZGEOM::RequestCustomDraw() {
    return (m_lGeomControl & GEOMCTRL_CustomDraw) != 0;
}

// 0x0017a66c: ZGEOM::Activate (636 bytes)
void ZGEOM::Activate(bool bActive) {
    if (bActive && ChkEvents()) {
        const uint32 n_events = pExData->_Events.Count();
        REF events[n_events];
        REF *p_events = events;
        if (&pExData->_Events) {
            ZGeomEventListBuffers::ValueRun RRun;
            pExData->_Events.InitValueRun(RRun);
            REF Ref = pExData->_Events.GetValueFromValueRun(RRun);
            while (RRun.m_bFin != true) {
                *p_events++ = Ref;
                pExData->_Events.NextValueRun(RRun);
                RRun.m_bRunRemove = false;
                Ref = pExData->_Events.GetValueFromValueRun(RRun);
            }
        }
        for (uint32 i = 0; i < n_events; i++) {
            ZEventBase *pEvent = ZEventBuffer::Instance().ConvEventRefToPtr(events[i]);
            if (pEvent)
                ZEventBase::DoInit(pEvent);
        }
    }
    ChangeEventsActivity();
}

// 0x0017a8e8: ZGEOM::MakeInactive (24 bytes)
void ZGEOM::MakeInactive() {
    m_pBaseGeom->MakeInactive();
}

// 0x0017a900: ZGEOM::MakeActive (24 bytes)
void ZGEOM::MakeActive() {
    m_pBaseGeom->MakeActive();
}

// 0x0017a918: ZGEOM::ChangeEventsActivity (660 bytes)
void ZGEOM::ChangeEventsActivity() {
    if (!ChkEvents())
        return;
    if (&pExData->_Events) {
        ZGeomEventListBuffers::ValueRun RRun;
        pExData->_Events.InitValueRun(RRun);
        REF Ref = pExData->_Events.GetValueFromValueRun(RRun);
        while (RRun.m_bFin != true) {
            ZEventBase *pEvent = ZEventBuffer::Instance().ConvEventRefToPtr(Ref);
            if (!pEvent)
                pExData->_Events.RunRemoveEvent(RRun);
            else
                pEvent->ChangeEventActivity();
            pExData->_Events.NextValueRun(RRun);
            RRun.m_bRunRemove = false;
            Ref = pExData->_Events.GetValueFromValueRun(RRun);
        }
    }
}

// 0x0017abac: ZGEOM::CameraMessages (112 bytes)
void ZGEOM::CameraMessages(bool bEnabled) {
    if (bEnabled) {
        if (!pExData)
            CreateExData();
        pExData->_lControl |= EXGEOM_WantCameraMsg;
    } else if (pExData) {
        pExData->_lControl &= ~EXGEOM_WantCameraMsg;
    }
}

// 0x0017ac1c: ZGEOM::RecurGetNext (8 bytes)
void ZGEOM::RecurGetNext(const ZBaseGeom **ZGeom) const {
    *ZGeom = 0;
}

// 0x0017ac24: ZGEOM::ZGEOM (64 bytes)
ZGEOM::ZGEOM(const char *pName, ZBaseGeom *pBaseGeom) {
    pBaseGeom->m_pExtraGeom = this;
    m_pBaseGeom = pBaseGeom;
    SetName(pName);
    pExData = 0;
    m_lGeomControl = 0;
}

// 0x0017ac64: ZGEOM::~ZGEOM (184 bytes)
ZGEOM::~ZGEOM() {
    if (m_pBaseGeom->m_lControl & BASEGEOM_Dynamic) {
        m_pBaseGeom->DetachFromDynamicContainer(0);
        m_pBaseGeom->FreeRoomList();
    }
    ZGEOM::FreeEvents();
    ZGEOM::FreeExData();
    if (!(m_pBaseGeom->m_lControl & BASEGEOM_Destroyed)) {
        m_pBaseGeom->SetControl(BASEGEOM_Destroyed, 0);
        delete m_pBaseGeom;
    }
}

// 0x0017ae90: ZGEOM::DoInit (236 bytes)
bool ZGEOM::DoInit() {
    REF ref = GetRef();
    while (m_Status < m_PreferedStatus) {
        EStatus next = static_cast<EStatus>(m_Status + 1);
        switch (next) {
        case STATUS_Init:
            ClassInit();
            break;
        case STATUS_Init2:
            ClassInit2();
            break;
        case STATUS_PostInit:
            PostClassInit();
            break;
        case STATUS_PostInit2:
            PostClassInit2();
            break;
        }
        if (!RefToPtr(ref))
            return false;
        m_Status = next;
    }
    return true;
}

// 0x0017af7c: ZGEOM::Delete (104 bytes)
void ZGEOM::Delete() {
    if (this) {
        ZGROUP *pParent = m_pBaseGeom->ParentGroup();
        if (pParent) {
            pParent->DetachGeom(m_pBaseGeom, false);
        }
        ZGeomBuffer::m_Instance->FreeGeom(this);
        this->~ZGEOM();
    }
}

// 0x0017afe4: ZGEOM::SetCen (24 bytes)
void ZGEOM::SetCen(const V1 t1, const V1 t2, const V1 t3) {
    m_pBaseGeom->SetCen(t1, t2, t3);
}

// 0x0017affc: ZGEOM::SetRadius (24 bytes)
void ZGEOM::SetRadius(const V1 t1) {
    m_pBaseGeom->SetRadius(t1);
}

// 0x0017b014: ZGEOM::SetCen (24 bytes)
void ZGEOM::SetCen(const float *p0) {
    m_pBaseGeom->SetCen(p0);
}

// 0x0017b02c: ZGEOM::SetSize (40 bytes)
void ZGEOM::SetSize(const V1 t1, const V1 t2, const V1 t3) {
    V3 size = { t1, t2, t3 };
    SetSize(size);
}

// 0x0017b054: ZGEOM::SetSize (24 bytes)
void ZGEOM::SetSize(const float *s0) {
    m_pBaseGeom->SetSize(s0);
}

// 0x0017b06c: ZGEOM::GetGeomType (40 bytes)
uint32 ZGEOM::GetGeomType() const {
    return GetOldClassInfo()->Type();
}

// 0x0017b094: ZGEOM::GetOwner (28 bytes)
ZGROUP *ZGEOM::GetOwner(bool bCheckWorldGroups) const {
    return m_pBaseGeom->GetOwner(bCheckWorldGroups);
}

// 0x0017b0b0: ZGEOM::GetTreeGroup (24 bytes)
ZTreeGroup *ZGEOM::GetTreeGroup() const {
    return m_pBaseGeom->GetTreeGroup();
}

// 0x0017b0c8: ZGEOM::GetDynamicTreeGroup (24 bytes)
ZTreeGroup *ZGEOM::GetDynamicTreeGroup() const {
    return m_pBaseGeom->GetDynamicTreeGroup();
}

// 0x0017b0e0: ZGEOM::SetName (24 bytes)
void ZGEOM::SetName(const char *name) {
    m_pBaseGeom->SetName(name);
}

// 0x0017b0f8: ZGEOM::SetMatSimple (24 bytes)
void ZGEOM::SetMatSimple(const float *m0) {
    m_pBaseGeom->SetMatSimple(m0);
}

// 0x0017b110: ZGEOM::GetSize (24 bytes)
void ZGEOM::GetSize(float *s0) const {
    m_pBaseGeom->GetSize(s0);
}

// 0x0017b128: ZGEOM::GetCen (24 bytes)
void ZGEOM::GetCen(float *p0) const {
    m_pBaseGeom->GetCen(p0);
}

// 0x0017b140: ZGEOM::GetPos (24 bytes)
void ZGEOM::GetPos(float *p0) const {
    m_pBaseGeom->GetPos(p0);
}

// 0x0017b158: ZGEOM::GetMat (24 bytes)
void ZGEOM::GetMat(float *m0) const {
    m_pBaseGeom->GetMat(m0);
}

// 0x0017b170: ZGEOM::GetMatPos (24 bytes)
void ZGEOM::GetMatPos(float *m0, float *p0) const {
    m_pBaseGeom->GetMatPos(m0, p0);
}

// 0x0017b188: ZGEOM::MakeDynamic (28 bytes)
void ZGEOM::MakeDynamic(bool bDynamic) {
    m_pBaseGeom->MakeDynamic(bDynamic);
}

// 0x0017b1a4: ZGEOM::SetAutoRoomAssign (28 bytes)
void ZGEOM::SetAutoRoomAssign(bool bAssign) {
    m_pBaseGeom->SetAutoRoomAssign(bAssign);
}

// 0x0017b1c0: ZGEOM::ChkEvents (28 bytes)
// The scene object delegates the event query to the geometry it wraps.
bool ZGEOM::ChkEvents() const {
    return m_pBaseGeom->ChkEvents();
}

// 0x0017b1dc: ZGEOM::Zvmmul (24 bytes)
void ZGEOM::Zvmmul(float *v0) const {
    m_pBaseGeom->Zvmmul(v0);
}

// 0x0017b1f4: ZGEOM::SaveObject (1304 bytes)
void ZGEOM::SaveObject(IOutputSerializerStream &stream) {
    RTP::cBase::SaveObject(stream);
    bool bSavedGame = stream.IsSavedGame();
    if (!bSavedGame)
        return;
    m_pBaseGeom->LoadSave(stream, true);
    stream.Exchange("Control", m_pBaseGeom->m_lControl);
    if (m_pBaseGeom->m_lControl & BASEGEOM_HasDynamicParent)
        stream.Exchange("DynamicParentNr", m_pBaseGeom->m_iRoomListNr);
    uint32 extra_data_offset;
    if (pExData && pExData->_ExtraInitData) {
        extra_data_offset = reinterpret_cast<uintptr>(pExData->_ExtraInitData)
            - reinterpret_cast<uintptr>(g_pEngineData->GetStaticBuffer()) + 1;
    } else {
        extra_data_offset = 0;
    }
    stream.Exchange("ExtraInitData", extra_data_offset);
    uint32 nr_of_events = 0;
    if (pExData && pExData->_Events.Count() && &pExData->_Events) {
        ZGeomEventListBuffers::ValueRun RRun;
        pExData->_Events.InitValueRun(RRun);
        REF Ref = pExData->_Events.GetValueFromValueRun(RRun);
        while (RRun.m_bFin != true) {
            if (ZEventBuffer::Instance().ConvEventRefToPtr(Ref))
                nr_of_events++;
            pExData->_Events.NextValueRun(RRun);
            RRun.m_bRunRemove = false;
            Ref = pExData->_Events.GetValueFromValueRun(RRun);
        }
    }
    stream.ExchangeContainer("Events", nr_of_events);
    if (nr_of_events) {
        REF refs[nr_of_events];
        REF *t = refs;
        if (&pExData->_Events) {
            ZGeomEventListBuffers::ValueRun RRun;
            pExData->_Events.InitValueRun(RRun);
            REF Ref = pExData->_Events.GetValueFromValueRun(RRun);
            while (RRun.m_bFin != true) {
                if (ZEventBuffer::Instance().ConvEventRefToPtr(Ref))
                    *t++ = Ref;
                pExData->_Events.NextValueRun(RRun);
                RRun.m_bRunRemove = false;
                Ref = pExData->_Events.GetValueFromValueRun(RRun);
            }
        }
        stream.ExchangeArray("EventREFs", refs, nr_of_events);
        for (uint32 i = 0; i < nr_of_events; i++) {
            ZEventBase *pEvent = ZEventBuffer::Instance().ConvEventRefToPtr(refs[i]);
            stream.Exchange(ZToken::Void, *pEvent);
        }
    }
}

// 0x0017b70c: ZGEOM::LoadObject (1396 bytes)
void ZGEOM::LoadObject(IInputSerializerStream &stream) {
    RTP::cBase::LoadObject(stream);
    bool bSavedGame = stream.IsSavedGame();
    if (!bSavedGame)
        return;
    m_pBaseGeom->LoadSave(stream, false);
    uint32 Control;
    stream.Exchange("Control", Control);
    Control &= ~(BASEGEOM_InMovedList | 0x400000);
    m_pBaseGeom->SetControl(Control & ~m_pBaseGeom->m_lControl, m_pBaseGeom->m_lControl & ~Control);
    if (m_pBaseGeom->m_lControl & BASEGEOM_HasDynamicParent)
        stream.Exchange("DynamicParentNr", m_pBaseGeom->m_iRoomListNr);
    uint32 extra_data_offset;
    stream.Exchange("ExtraInitData", extra_data_offset);
    if (extra_data_offset) {
        CreateExData();
        pExData->_ExtraInitData = reinterpret_cast<CHUNKFILE *>(
            reinterpret_cast<uintptr>(g_pEngineData->GetStaticBuffer()) + extra_data_offset - 1);
    } else if (pExData) {
        pExData->_ExtraInitData = 0;
    }
    uint32 nr_of_events;
    stream.ExchangeContainer("Events", nr_of_events);
    if (nr_of_events) {
        if (!pExData) {
            CreateExData();
        } else {
            if (&pExData->_Events) {
                ZGeomEventListBuffers::ValueRun RRun;
                pExData->_Events.InitValueRun(RRun);
                REF Ref = pExData->_Events.GetValueFromValueRun(RRun);
                while (RRun.m_bFin != true) {
                    ZEventBase *pEvent = ZEventBuffer::Instance().ConvEventRefToPtr(Ref);
                    if (pEvent)
                        pEvent->m_pBaseGeom = 0;
                    pExData->_Events.NextValueRun(RRun);
                    RRun.m_bRunRemove = false;
                    Ref = pExData->_Events.GetValueFromValueRun(RRun);
                }
            }
            pExData->_Events.Clear();
        }
        REF refs[nr_of_events];
        stream.ExchangeArray("EventREFs", refs, nr_of_events);
        for (uint32 c = 0; c < nr_of_events; c++) {
            ZEventBase *event = ZEventBuffer::Instance().ConvEventRefToPtr(refs[c]);
            if (!event) {
                printf("*** Something wrong with event loading on %s (%d events, index: %d) ***\n",
                    Name(), nr_of_events, c);
                for (uint32 i = 0; i < nr_of_events; i++) {
                    ZEventBase *pEvent = ZEventBuffer::Instance().ConvEventRefToPtr(refs[i]);
                    REF ref = refs[i];
                    printf("Event index: %d ref: %d ptr: %p\n", i, ref, pEvent);
                    if (pEvent) {
                        const char *event_name = pEvent->EventName();
                        if (event_name)
                            printf("    type: %s\n", event_name);
                        else
                            printf("    type: ClassCallEvent\n");
                    }
                }
                ZDebugBreak();
            }
            const char *event_name = event->EventName();
            AttachEvent(*event);
            if (!(event = ZEventBase::DoInit(event))) {
                if (event_name)
                    printf("%s event initialization has failed on geom %s\n", event_name, Name());
                else
                    printf("Class call event initialization has failed on geom %s\n", Name());
                ZDebugBreak();
            }
            stream.Exchange(ZToken::Void, *event);
        }
        ChangeEventsActivity();
    } else if (pExData) {
        pExData->_Events.Clear();
    }
    if ((m_pBaseGeom->m_lControl & (BASEGEOM_HasDynamicParent | BASEGEOM_Dynamic)) && m_pBaseGeom->m_uListID)
        m_pBaseGeom->SetControl(BASEGEOM_UpdateLight, 0);
}

// 0x0017bc80: ZGEOM::LoadSave (76 bytes)
void ZGEOM::LoadSave(ISerializerStream &stream, const bool saving) {
    DoInit();
    stream.Exchange("GeomControl", m_lGeomControl);
}

// 0x0017bccc: ZGEOM::PreSaveGame (432 bytes)
void ZGEOM::PreSaveGame() {
    if (!pExData || !pExData->_Events.ChkEvents())
        return;
    if (&pExData->_Events) {
        ZGeomEventListBuffers::ValueRun RRun;
        pExData->_Events.InitValueRun(RRun);
        REF ref = pExData->_Events.GetValueFromValueRun(RRun);
        while (RRun.m_bFin != true) {
            ZEventBase *pEvent = ZEventBuffer::Instance().ConvEventRefToPtr(ref);
            pEvent->PreSaveGame();
            pExData->_Events.NextValueRun(RRun);
            RRun.m_bRunRemove = false;
            ref = pExData->_Events.GetValueFromValueRun(RRun);
        }
    }
}

// 0x0017be7c: ZGEOM::GetChunkData (56 bytes)
CHUNKFILE *ZGEOM::GetChunkData(int32 Name) const {
    if (pExData && pExData->_ExtraInitData)
        return pExData->_ExtraInitData->FindChild(Name);
    return 0;
}

// 0x0017beb4: ZGEOM::CreateExData (84 bytes)
void ZGEOM::CreateExData() {
    if (!pExData) {
        pExData = new ExGeomData;
        pExData->_ExtraInitData = 0;
    }
}

// 0x0017bf08: ZGEOM::FreeExData (184 bytes)
void ZGEOM::FreeExData() {
    if (pExData) {
        FreeEvents();
        ExGeomData *pData = pExData;
        CHUNKFILE *pExtraInitData = pData->_ExtraInitData;
        if (pExtraInitData && !g_pEngineData->IsInStaticBuffer(pExtraInitData))
            ::operator delete(pData->_ExtraInitData);
        if (pExData)
            delete pExData;
        pExData = 0;
    }
}

// 0x0017bfc0: ZGEOM::CopyExData (296 bytes)
void ZGEOM::CopyExData(const ZGEOM *Source) {
    FreeExData();
    if (Source->pExData) {
        CreateExData();
        pExData->_ExtraInitData = Source->pExData->_ExtraInitData;
        if (pExData->_ExtraInitData) {
            if (!g_pEngineData->IsInStaticBuffer(pExData->_ExtraInitData)) {
                uint32 lSize = Source->pExData->_ExtraInitData->GetSize();
                pExData->_ExtraInitData = reinterpret_cast<CHUNKFILE *>(new char[lSize]);
                memcpy(pExData->_ExtraInitData, Source->pExData, lSize);
            }
        }
        CopyEvents(Source);
    }
}

// 0x0017c0e8: ZGEOM::CalcTotalNameRecur (204 bytes)
void ZGEOM::CalcTotalNameRecur(MYSTR &sName, bool bRoot) const {
    ZBaseGeom *pParent = m_pBaseGeom->m_pParent;
    if (pParent && (bRoot || pParent->m_pExtraGeom != g_pEngineData->m_pRoot)) {
        pParent->m_pExtraGeom->CalcTotalNameRecur(sName, bRoot);
        sName += "\\";
    }
    sName += Name();
}

// 0x0017c1b4: ZGEOM::CalcTotalName (104 bytes)
MYSTR ZGEOM::CalcTotalName(bool bRoot) const {
    MYSTR sName;
    CalcTotalNameRecur(sName, bRoot);
    return sName;
}

// 0x0017c21c: ZGEOM::ChkLineColi (8 bytes)
bool ZGEOM::ChkLineColi(COLI *ColiPtr, bool bWantInvisible) {
    return false;
}

// 0x0017c224: ZGEOM::AnimCallBackToId (16 bytes)
int ZGEOM::AnimCallBackToId(ActiveAnimCB cb) {
    return -1;
}

// 0x0017c234: ZGEOM::AnimCallBackFromId (80 bytes)
ZGEOM::ActiveAnimCB ZGEOM::AnimCallBackFromId(int id) {
    if (id == -1)
        return ActiveAnimCB();
    return ActiveAnimCB();
}

// 0x0017c284: ZGEOM::DisableParentBoundAdjust (8 bytes)
bool ZGEOM::DisableParentBoundAdjust() {
    return false;
}

// 0x0017c28c: ZGEOM::ExpandBounds (480 bytes)
void ZGEOM::ExpandBounds(float *mMat, float *vCen, float *vSize, ZBaseGeom *pBaseGeom) {
    if (ChkEvents()) {
        if (&pExData->_Events) {
            ZGeomEventListBuffers::ValueRun RRun;
            pExData->_Events.InitValueRun(RRun);
            REF Ref = pExData->_Events.GetValueFromValueRun(RRun);
            while (RRun.m_bFin != true) {
                ZEventBase *pEvent = ZEventBuffer::Instance().ConvEventRefToPtr(Ref);
                pEvent->ExpandBounds(mMat, vCen, vSize, pBaseGeom);
                pExData->_Events.NextValueRun(RRun);
                RRun.m_bRunRemove = false;
                Ref = pExData->_Events.GetValueFromValueRun(RRun);
            }
        }
    }
}

// 0x0017c46c: ZGEOM::CopyData (36 bytes)
void ZGEOM::CopyData(const ZGEOM *Source) {
    CopyExData(Source);
}

// 0x0017c490: ZGEOM::DuplicateData (264 bytes)
bool ZGEOM::DuplicateData(ZGEOM *pZGeom) {
    if (pZGeom->GetOldClassInfo()->IsDerivedFrom(GetOldClassInfo()) || GetOldClassInfo()->IsDerivedFrom(pZGeom->GetOldClassInfo())) {
        pZGeom->BaseGeom()->CopyData(BaseGeom());
        return true;
    }
    return false;
}

// 0x0017c598: ZGEOM::Duplicate (204 bytes)
ZGEOM *ZGEOM::Duplicate(ZGROUP *DestGroup, const char *DupName, bool Recursive) {
    ZGEOM *pZGeom = 0;
    if (!Parent())
        return pZGeom;
    if (!DupName)
        DupName = Name();
    pZGeom = DestGroup->CreateGeom(DupName, GetOldClassInfo()->Type(), true);
    if (!DuplicateData(pZGeom)) {
        pZGeom->Delete();
        return 0;
    }
    return pZGeom;
}

// 0x0017c664: ZGEOM::DuplicateInit (148 bytes)
ZGEOM *ZGEOM::DuplicateInit(ZGROUP *DestGroup, const float *m0, const float *p0, const char *DupName, bool Recursive) {
    ZGEOM *pDuplicate = Duplicate(DestGroup, DupName, Recursive);
    if (!pDuplicate)
        return 0;
    if (m0 && p0)
        pDuplicate->SetMatPos(m0, p0);
    if (!pDuplicate->DoInit())
        pDuplicate = 0;
    return pDuplicate;
}

// 0x0017c6f8: ZGEOM::DuplicateToResource (284 bytes)
ZGEOM *ZGEOM::DuplicateToResource(ZGROUP *DestGroup, uint32 lGeomResourceId, const char *DupName, bool Recursive) {
    if (g_pEngineData->ResourcesDisabled())
        return Duplicate(DestGroup, DupName, Recursive);
    ZGEOM *pZGeom = 0;
    if (!Parent())
        return pZGeom;
    if (!DupName)
        DupName = Name();
    pZGeom = DestGroup->CreateResourceGeom(DupName, lGeomResourceId, GetOldClassInfo()->Type(), true);
    if (pZGeom && !DuplicateData(pZGeom)) {
        pZGeom->Delete();
        return 0;
    }
    return pZGeom;
}

// 0x0017c814: ZGEOM::DuplicateToResourceInit (248 bytes)
ZGEOM *ZGEOM::DuplicateToResourceInit(ZGROUP *DestGroup, uint32 lGeomResourceId, const float *m0, const float *p0, const char *DupName, bool Recursive) {
    if (g_pEngineData->ResourcesDisabled())
        return DuplicateInit(DestGroup, m0, p0, DupName, Recursive);
    ZGEOM *pZGeom = DuplicateToResource(DestGroup, lGeomResourceId, DupName, Recursive);
    if (m0 && p0)
        pZGeom->SetMatPos(m0, p0);
    if (!pZGeom->DoInit())
        pZGeom = 0;
    return pZGeom;
}

// 0x0017c90c: ZGEOM::CheckPointInside (32 bytes)
bool ZGEOM::CheckPointInside(const float *p0, float fDotDist) const {
    m_pBaseGeom->CheckPointInside(p0, fDotDist);
    return false;
}

// 0x0017c92c: ZGEOM::CheckBoxInside (8 bytes)
bool ZGEOM::CheckBoxInside(const float *m0, const float *p0, const float *s0) {
    return false;
}

// 0x0017c934: ZGEOM::GetPointInsideDistance (12 bytes)
V1 ZGEOM::GetPointInsideDistance(const float *p0) {
    return 1e38f;
}

// 0x0017c940: ZGEOM::GetPointBoundDistance (136 bytes)
V1 ZGEOM::GetPointBoundDistance(const float *p0) {
    V3 v0;
    V1 fDistZ;
    V1 fDistX = ZAbs(v0[0] = p0[0] - m_pBaseGeom->Cen()[0]);
    V1 fDistY = ZAbs(v0[1] = p0[1] - m_pBaseGeom->Cen()[1]);
    fDistZ = ZAbs(v0[2] = p0[2] - m_pBaseGeom->Cen()[2]);
    fDistX -= m_pBaseGeom->Size()[0];
    fDistY -= m_pBaseGeom->Size()[1];
    fDistZ -= m_pBaseGeom->Size()[2];
    if (fDistX > fDistY) {
        if (fDistX > fDistZ) {
            return fDistX;
        }
    } else {
        if (fDistY > fDistZ) {
            return fDistY;
        }
    }
    return fDistZ;
}

// 0x0017c9c8: ZGEOM::CheckPointInsideBound (92 bytes)
bool ZGEOM::CheckPointInsideBound(const float *p0) {
    if (ZAbs(p0[0]) > m_pBaseGeom->Size()[0] || ZAbs(p0[1]) > m_pBaseGeom->Size()[1]
        || ZAbs(p0[2]) > m_pBaseGeom->Size()[2])
        return false;
    return true;
}

// 0x0017ca24: ZGEOM::Visible (8 bytes)
// The original body only returns. The mangled symbol is non-const despite the
// debug record's const this pointer.
void ZGEOM::Visible() {
}

// 0x0017ca2c: ZGEOM::Invisible (8 bytes)
// The original body only returns. The mangled symbol is non-const despite the
// debug record's const this pointer.
void ZGEOM::Invisible() {
}

// 0x0017ca34: ZGEOM::GetRootPoint (24 bytes)
void ZGEOM::GetRootPoint(float *v0) const {
    m_pBaseGeom->GetRootPoint(v0);
}

// 0x0017ca4c: ZGEOM::GetWorldPosition (40 bytes)
void ZGEOM::GetWorldPosition(float *v0) const {
    vreset(v0);
    m_pBaseGeom->GetRootPoint(v0);
}

// 0x0017ca74: ZGEOM::SetWorldPosition (24 bytes)
void ZGEOM::SetWorldPosition(const float *v0) {
    m_pBaseGeom->SetRootPos(v0);
}

// 0x0017ca8c: ZGEOM::GetLocalPoint (24 bytes)
void ZGEOM::GetLocalPoint(float *v0) const {
    m_pBaseGeom->GetLocalPoint(v0);
}

// 0x0017caa4: ZGEOM::GetLocalMat (24 bytes)
void ZGEOM::GetLocalMat(float *m0) const {
    m_pBaseGeom->GetLocalMat(m0);
}

// 0x0017cabc: ZGEOM::GetRootMat (24 bytes)
void ZGEOM::GetRootMat(float *m0) const {
    m_pBaseGeom->GetRootMat(m0);
}

// 0x0017cad4: ZGEOM::GetRootVect (24 bytes)
void ZGEOM::GetRootVect(float *v0) const {
    m_pBaseGeom->GetRootVect(v0);
}

// 0x0017caec: ZGEOM::GetLocalMatPos (24 bytes)
void ZGEOM::GetLocalMatPos(float *m0, float *p0) const {
    m_pBaseGeom->GetLocalMatPos(m0, p0);
}

// 0x0017cb04: ZGEOM::GetRootMatPos (24 bytes)
void ZGEOM::GetRootMatPos(float *m0, float *p0) const {
    m_pBaseGeom->GetRootMatPos(m0, p0);
}

// 0x0017cb1c: ZGEOM::GetLocalVect (24 bytes)
void ZGEOM::GetLocalVect(float *v0) const {
    m_pBaseGeom->GetLocalVect(v0);
}

// 0x0017cb34: ZGEOM::GetRootTM (24 bytes)
void ZGEOM::GetRootTM(float *RTMat, float *RTPos) const {
    m_pBaseGeom->GetRootTM(RTMat, RTPos);
}

// 0x0017cb4c: ZGEOM::SetRootTM (24 bytes)
void ZGEOM::SetRootTM(const float *RTMat, const float *RTPos) {
    m_pBaseGeom->SetRootTM(RTMat, RTPos);
}

// 0x0017cb64: ZGEOM::SetMat (24 bytes)
void ZGEOM::SetMat(const float *m0) {
    m_pBaseGeom->SetMat(m0);
}

// 0x0017cb7c: ZGEOM::SetPos (24 bytes)
void ZGEOM::SetPos(const float *p0) {
    m_pBaseGeom->SetPos(p0);
}

// 0x0017cb94: ZGEOM::SetMatPos (24 bytes)
void ZGEOM::SetMatPos(const float *m0, const float *p0) {
    m_pBaseGeom->SetMatPos(m0, p0);
}

// 0x0017cbac: ZGEOM::Hide (28 bytes)
void ZGEOM::Hide(bool OnOff) {
    m_pBaseGeom->Hide(OnOff);
}

// 0x0017cbc8: ZGEOM::HideRecursive (28 bytes)
void ZGEOM::HideRecursive(bool OnOff) {
    m_pBaseGeom->HideRecursive(OnOff);
}

// 0x0017cbe4: ZGEOM::Freeze (32 bytes)
void ZGEOM::Freeze(bool OnOff) {
    if (OnOff)
        m_lGeomControl |= GEOMCTRL_Frozen;
    else
        m_lGeomControl &= ~GEOMCTRL_Frozen;
}

// 0x0017cc04: ZGEOM::Display (88 bytes)
void ZGEOM::Display(bool OnOff) {
    if (OnOff) {
        SetGeomFlag(GEOMCTRL_Display, GEOMCTRL_Shown, OnOff);
        return;
    }
    int lControl = m_lGeomControl;
    if ((lControl ^ GEOMCTRL_Display) & GEOMCTRL_Display)
        return;
    if (lControl & GEOMCTRL_Shown)
        return;
    m_lGeomControl &= ~GEOMCTRL_Display;
}

// 0x0017cc5c: ZGEOM::Select (72 bytes)
void ZGEOM::Select(bool OnOff) {
    SetGeomFlag(GEOMCTRL_Select, 0, OnOff);
}

// 0x0017cca4: ZGEOM::DispBound (72 bytes)
void ZGEOM::DispBound(bool OnOff) {
    SetGeomFlag(GEOMCTRL_DispBound, 0, OnOff);
}

// 0x0017ccec: ZGEOM::SetMoving (100 bytes)
void ZGEOM::SetMoving(bool bMoving) {
    if (bMoving) {
        CreateExData();
        pExData->_lControl |= EXGEOM_MovingObject;
    } else if (pExData) {
        pExData->_lControl &= ~EXGEOM_MovingObject;
    }
}

// 0x0017cd50: ZGEOM::GetLODMaskOverride (8 bytes)
unsigned char ZGEOM::GetLODMaskOverride() const {
    return 0;
}

// 0x0017cd58: ZGEOM::CopyEvents (712 bytes)
void ZGEOM::CopyEvents(const ZGEOM *Source) {
    FreeEvents();
    if (!Source->ChkEvents())
        return;
    CreateExData();
    if (!&Source->pExData->_Events)
        return;
    ZGeomEventListBuffers::ValueRun RRun;
    Source->pExData->_Events.InitValueRun(RRun);
    REF Ref = Source->pExData->_Events.GetValueFromValueRun(RRun);
    while (RRun.m_bFin != true) {
        ZEventBase *pSourceEvent = ZEventBuffer::Instance().ConvEventRefToPtr(Ref);
        if (!pSourceEvent)
            Source->pExData->_Events.RunRemoveEvent(RRun);
        else
            CopyEvent(*pSourceEvent);
        Source->pExData->_Events.NextValueRun(RRun);
        RRun.m_bRunRemove = false;
        Ref = Source->pExData->_Events.GetValueFromValueRun(RRun);
    }
}

// 0x0017d020: ZGEOM::AddEvent (252 bytes)
ZBaseConRout *ZGEOM::AddEvent(const char *event_name) {
    ZFactory<ZBaseConRout> &factory = ZBaseConRout::GetFactory();
    ZFactory<ZBaseConRout>::ProducerData *p = factory.Find(event_name);
    ZBaseConRout *pEvent = 0;
    if (p)
        pEvent = p->m_pCreator(*p);
    if (!pEvent)
        return 0;
    AttachEvent(*pEvent);
    // The factory only ever creates ZBaseConRout instances, so the result of
    // DoInit is known to be one again.
    return static_cast<ZBaseConRout *>(ZEventBase::DoInit(pEvent));
}

// 0x0017d11c: ZGEOM::CopyEvent (200 bytes)
void ZGEOM::CopyEvent(ZEventBase &src_event) {
    if (src_event.m_ClassCall) {
        EnableClassCall(src_event.m_lRoutCases);
        return;
    }
    ZBaseConRout *pSrcRout = static_cast<ZBaseConRout *>(&src_event);
    ZFactory<ZBaseConRout> &factory = ZBaseConRout::GetFactory();
    ZFactory<ZBaseConRout>::ProducerData *p = factory.Find(pSrcRout->m_pRoutClassInfo->m_szClassInfoName);
    ZBaseConRout *pEvent;
    if (p)
        pEvent = p->m_pCreator(*p);
    else
        pEvent = 0;
    AttachEvent(*pEvent);
    pEvent->CopyData(&src_event);
    ZEventBase::DoInit(pEvent);
}

// 0x0017d1e4: ZGEOM::AttachEvent (80 bytes)
void ZGEOM::AttachEvent(ZEventBase &event) {
    event.m_pBaseGeom = this;
    CreateExData();
    pExData->_Events.Add(event.m_Ref);
    event.ChangeEventActivity();
}

// 0x0017d234: ZGEOM::EnableClassCall (760 bytes)
ZEventBase *ZGEOM::EnableClassCall(uint32 Cases) {
    CreateExData();
    ZEventBase *pEvent = 0;
    Cases &= ZEventBase::ROUTCASE_TimeUpdate | ZEventBase::ROUTCASE_FrameUpdate | ZEventBase::ROUTCASE_FrameUpdateWhenPaused | ZEventBase::ROUTCASE_ScheduleUpdate;
    if (pExData->_Events.ChkEvents()) {
        if (&pExData->_Events) {
            ZGeomEventListBuffers::ValueRun RRun;
            pExData->_Events.InitValueRun(RRun);
            REF Ref = pExData->_Events.GetValueFromValueRun(RRun);
            while (RRun.m_bFin != true) {
                ZEventBase *pEvent2 = ZEventBuffer::Instance().ConvEventRefToPtr(Ref);
                if (!pEvent2)
                    pExData->_Events.RunRemoveEvent(RRun);
                else if (pEvent2->m_ClassCall) {
                    pEvent = pEvent2;
                    break;
                }
                pExData->_Events.NextValueRun(RRun);
                RRun.m_bRunRemove = false;
                Ref = pExData->_Events.GetValueFromValueRun(RRun);
            }
        }
    }
    if (!pEvent) {
        pEvent = g_pEngineData->AllocGeomCallEvent(this);
        REF Ref = pEvent->m_Ref;
        pEvent->m_lRoutCases = Cases;
        pExData->_Events.Add(Ref);
        pEvent->m_pBaseGeom = this;
    } else {
        pEvent->m_fTimePassed = g_pSysInterface->FrameTime;
        pEvent->m_lRoutCases |= Cases;
    }
    pEvent->ChangeEventActivity();
    return pEvent;
}

// 0x0017d52c: ZGEOM::DisableClassCall (604 bytes)
void ZGEOM::DisableClassCall(uint32 Cases) {
    char szDebugText[128];
    if (!pExData)
        return;
    Cases &= ZEventBase::ROUTCASE_TimeUpdate | ZEventBase::ROUTCASE_FrameUpdate | ZEventBase::ROUTCASE_ScheduleUpdate;
    if (!pExData->_Events.ChkEvents())
        return;
    REFTAB32 Events;
    if (&pExData->_Events) {
        ZGeomEventListBuffers::ValueRun RRun;
        pExData->_Events.InitValueRun(RRun);
        REF Ref = pExData->_Events.GetValueFromValueRun(RRun);
        while (RRun.m_bFin != true) {
            Events.Add(Ref);
            pExData->_Events.NextValueRun(RRun);
            RRun.m_bRunRemove = false;
            Ref = pExData->_Events.GetValueFromValueRun(RRun);
        }
    }
    RefRun RRun;
    Events.RunInitNxtRef(&RRun);
    REF Ref = Events.RunNxtRef(&RRun);
    while (RRun._RunPtr) {
        ZEventBase *pEvent = ZEventBuffer::Instance().ConvEventRefToPtr(Ref);
        if (pEvent && pEvent->m_ClassCall && (pEvent->m_lRoutCases & Cases)) {
            pEvent->m_lRoutCases &= ~Cases;
            pEvent->ChangeEventActivity();
            pEvent->Delete();
        }
        Ref = Events.RunNxtRef(&RRun);
    }
}

// 0x0017d788: ZGEOM::SetClassTimerInterval (468 bytes)
void ZGEOM::SetClassTimerInterval(float fTimerInterval) {
    ZEventBase *pClassTimerEvent = 0;
    if (ChkEvents()) {
        if (&pExData->_Events) {
            ZGeomEventListBuffers::ValueRun RRun;
            pExData->_Events.InitValueRun(RRun);
            REF Ref = pExData->_Events.GetValueFromValueRun(RRun);
            while (RRun.m_bFin != true) {
                char szDebugText[128];
                ZEventBase *pEvent = ZEventBuffer::Instance().ConvEventRefToPtr(Ref);
                if (pEvent && pEvent->m_ClassCall && (pEvent->m_lRoutCases & ZEventBase::ROUTCASE_TimeUpdate)) {
                    pClassTimerEvent = pEvent;
                    break;
                }
                pExData->_Events.NextValueRun(RRun);
                RRun.m_bRunRemove = false;
                Ref = pExData->_Events.GetValueFromValueRun(RRun);
            }
        }
    }
    if (pClassTimerEvent)
        pClassTimerEvent->m_TimerInterval = fTimerInterval;
}

// 0x0017d95c: ZGEOM::FindEvent (508 bytes)
ZEventBase *ZGEOM::FindEvent(const char *pEventName) const {
    if (!ChkEvents())
        return 0;
    if (!&pExData->_Events)
        return 0;
    ZGeomEventListBuffers::ValueRun RRun;
    pExData->_Events.InitValueRun(RRun);
    REF Ref = pExData->_Events.GetValueFromValueRun(RRun);
    while (RRun.m_bFin != true) {
        ZEventBase *pEvent = ZEventBuffer::Instance().ConvEventRefToPtr(Ref);
        if (pEvent && pEvent->EventName() && !striwcmp(pEvent->EventName(), pEventName))
            return pEvent;
        pExData->_Events.NextValueRun(RRun);
        RRun.m_bRunRemove = false;
        Ref = pExData->_Events.GetValueFromValueRun(RRun);
    }
    return 0;
}

// 0x0017db58: ZGEOM::GetEventData (36 bytes)
void *ZGEOM::GetEventData(char *pName) {
    return FindEvent(pName);
}

// 0x0017db7c: ZGEOM::RemoveEventFromList (700 bytes)
void ZGEOM::RemoveEventFromList(ZEventBase *pRemoveEvent) {
    if (!ChkEvents())
        return;
    if (&pExData->_Events) {
        ZGeomEventListBuffers::ValueRun RRun;
        pExData->_Events.InitValueRun(RRun);
        REF Ref = pExData->_Events.GetValueFromValueRun(RRun);
        while (RRun.m_bFin != true) {
            if (ZEventBuffer::Instance().ConvEventRefToPtr(Ref) == pRemoveEvent)
                pExData->_Events.RunRemoveEvent(RRun);
            pExData->_Events.NextValueRun(RRun);
            RRun.m_bRunRemove = false;
            Ref = pExData->_Events.GetValueFromValueRun(RRun);
        }
    }
    if (!pExData->_Events.Count())
        FreeEvents();
}

// 0x0017de38: ZGEOM::FreeEvent (460 bytes)
void ZGEOM::FreeEvent(ZEventBase *pFreeEvent) {
    if (!ChkEvents())
        return;
    if (&pExData->_Events) {
        ZGeomEventListBuffers::ValueRun RRun;
        pExData->_Events.InitValueRun(RRun);
        REF Ref = pExData->_Events.GetValueFromValueRun(RRun);
        while (RRun.m_bFin != true) {
            ZEventBase *pEvent = ZEventBuffer::Instance().ConvEventRefToPtr(Ref);
            if (pEvent == pFreeEvent) {
                pEvent->Delete();
                break;
            }
            pExData->_Events.NextValueRun(RRun);
            RRun.m_bRunRemove = false;
            Ref = pExData->_Events.GetValueFromValueRun(RRun);
        }
    }
    if (!pExData->_Events.Count())
        FreeEvents();
}

// 0x0017e004: ZGEOM::FreeEvent (72 bytes)
void ZGEOM::FreeEvent(const char *pEventName) {
    ZEventBase *pEvent = FindEvent(pEventName);
    if (pEvent)
        FreeEvent(pEvent);
}

// 0x0017e04c: ZGEOM::CallEvents (992 bytes)
int32 ZGEOM::CallEvents(int32 Type, void *Param1, int32 Param2, ZGEOM *pCaller) {
    if (!ChkEvents())
        return 1;
    REFTAB32 Events;
    if (&pExData->_Events) {
        ZGeomEventListBuffers::ValueRun RRun;
        pExData->_Events.InitValueRun(RRun);
        REF Ref = pExData->_Events.GetValueFromValueRun(RRun);
        while (RRun.m_bFin != true) {
            if (!ZEventBuffer::Instance().ConvEventRefToPtr(Ref))
                pExData->_Events.RunRemoveEvent(RRun);
            else
                Events.Add(Ref);
            pExData->_Events.NextValueRun(RRun);
            RRun.m_bRunRemove = false;
            Ref = pExData->_Events.GetValueFromValueRun(RRun);
        }
    }
    {
        RefRun Run;
        Events.RunInitNxtRef(&Run);
        REF Ref = Events.RunNxtRef(&Run);
        while (Run._RunPtr) {
            ZEventBase *pEvent = ZEventBuffer::Instance().ConvEventRefToPtr(Ref);
            if (pEvent && !pEvent->m_ClassCall
                && ((pEvent->m_lRoutCases & Type) || Type == ZEventBase::ROUTCASE_Command)) {
                bool bRemoved = pEvent->m_Status >= ZEventBase::STATUS_Remove;
                if (!bRemoved && pEvent->IsRunning()) {
                    REF Ref = GetRef();
                    pEvent->DoEvent(Type, Param2, Param1);
                    if (!ZGeomBuffer::m_Instance->GeomRefToBasePtr(Ref))
                        return 0;
                    bool bDestroyed = pEvent->m_Status > ZEventBase::STATUS_PostInit2;
                    if (bDestroyed)
                        pEvent->Delete();
                }
            }
            Ref = Events.RunNxtRef(&Run);
        }
    }
    return 1;
}

// 0x0017e42c: ZGEOM::FreeEvents (156 bytes)
void ZGEOM::FreeEvents() {
    if (ChkEvents() && pExData->_Events.ChkEvents()) {
        while (pExData && pExData->_Events.Count()) {
            REF rEvent = pExData->_Events.GetValueNr(0);
            ZEventBase *pEvent = ZEventBuffer::Instance().ConvEventRefToPtr(rEvent);
            if (pEvent) {
                pEvent->Delete();
            } else {
                ZDebugBreak();
            }
        }
    }
}

// 0x0017e4c8: ZGEOM::SendCommand (124 bytes)
void ZGEOM::SendCommand(ZGEOM *pTarget, ZMSG Msg, void *pData) {
    pTarget->ClassCommand(Msg, pData);
    pTarget->CallEvents(ZEventBase::ROUTCASE_Command, pData, Msg, this);
}

// 0x0017e544: ZGEOM::SendCommand (100 bytes)
void ZGEOM::SendCommand(REF TargetRef, ZMSG Msg, void *pData) {
    ZGEOM *pTo = RefToPtr(TargetRef);
    if (pTo)
        SendCommand(pTo, Msg, pData);
}

// 0x0017e5a8: ZGEOM::SendCommand (116 bytes)
void ZGEOM::SendCommand(ZMSG Msg, void *pData, ZGEOM *pCaller) {
    ClassCommand(Msg, pData);
    CallEvents(ZEventBase::ROUTCASE_Command, pData, Msg, pCaller);
}

// 0x0017e61c: ZGEOM::SendCommandRecursive (36 bytes)
void ZGEOM::SendCommandRecursive(ZMSG msg, void *pData, ZGEOM *pCaller) {
    SendCommand(msg, pData, pCaller);
}

// 0x0017e640: ZGEOM::SendCommandRecursive (100 bytes)
void ZGEOM::SendCommandRecursive(REF rTarget, ZMSG msg, void *pData) {
    ZGEOM *pTo = RefToPtr(rTarget);
    if (pTo)
        pTo->SendCommandRecursive(msg, pData, this);
}

// 0x0017e6a4: ZGEOM::ClassInit (8 bytes)
void ZGEOM::ClassInit() {
}

// 0x0017e6ac: ZGEOM::ClassInit2 (8 bytes)
void ZGEOM::ClassInit2() {
}

// 0x0017e6b4: ZGEOM::PostClassInit (8 bytes)
void ZGEOM::PostClassInit() {
}

// 0x0017e6bc: ZGEOM::PostClassInit2 (8 bytes)
void ZGEOM::PostClassInit2() {
}

// 0x0017e6c4: ZGEOM::ClassFrameUpdate (8 bytes)
void ZGEOM::ClassFrameUpdate() {
}

// 0x0017e6cc: ZGEOM::ClassTimeUpdate (8 bytes)
void ZGEOM::ClassTimeUpdate() {
}

// 0x0017e6d4: ZGEOM::ClassPushPopScene (8 bytes)
void ZGEOM::ClassPushPopScene(bool bPush) {}

// 0x0017e6dc: ZGEOM::ClassCommand (8 bytes)
int32 ZGEOM::ClassCommand(ZMSG Msg, void *pData) { return 0; }

// 0x0017e6e4: ZGEOM::ClassDisplay (8 bytes)
void ZGEOM::ClassDisplay() {
}

// 0x0017e6ec: ZGEOM::AddActionMap (8 bytes)
void ZGEOM::AddActionMap(SInputActionDefinition *pActionMap, char *pName) {}

// 0x0017e6f4: ZGEOM::RemoveActionMap (8 bytes)
void ZGEOM::RemoveActionMap(char *pName) {}

// 0x0017e6fc: ZGEOM::CheckAction (8 bytes)
bool ZGEOM::CheckAction(int32 lActionNr, void *pFrom) { return false; }

// 0x0017e704: ZGEOM::CheckAction (8 bytes)
bool ZGEOM::CheckAction(char *pName, void *pFrom) { return false; }

// 0x0017e70c: ZGEOM::CheckAction (8 bytes)
bool ZGEOM::CheckAction(SInputAction *pAction, void *pFrom) {
    return false;
}

// 0x0017e714: ZGEOM::GetActionID (8 bytes)
int32 ZGEOM::GetActionID(char *pActionName) { return -1; }

// 0x0017e71c: ZGEOM::GetActionPtr (8 bytes)
SInputAction *ZGEOM::GetActionPtr(int32 lActionID) { return 0; }

// 0x0017e724: ZGEOM::GetActionPtr (8 bytes)
SInputAction *ZGEOM::GetActionPtr(char *pActionName) { return 0; }

// 0x0017e72c: ZGEOM::GetAngleToObject (72 bytes)
V1 ZGEOM::GetAngleToObject(REF rGeom) const {
    const ZGEOM *pGeom = RefToPtr(rGeom);
    if (pGeom == 0) {
        return 0.0f;
    }
    return GetAngleToObject(pGeom);
}

static inline float CrossY(const float *v0, const float *v1) {
    return v0[0] * v1[2] - v0[2] * v1[0];
}

// 0x0017e774: ZGEOM::GetAngleToObject (424 bytes)
V1 ZGEOM::GetAngleToObject(const ZGEOM *pGeom) const {
    V3 self;
    V3 other;
    M33 mat;
    float sign;
    v3copy(self, m_pBaseGeom->m_vCen);
    GetRootPoint(self);
    v3copy(other, pGeom->m_pBaseGeom->m_vCen);
    pGeom->m_pBaseGeom->GetRootPoint(other);
    other[0] -= self[0];
    other[1] = 0.0f;
    other[2] -= self[2];
    vnorm(other);
    GetRootTM(mat, self);
    v3copy(self, mat);
    vneg(self);
    sign = 1.0f;
    if (ZDot(&mat[6], other) > 0.0f)
        sign = -1.0f;
    return RadToDeg(safe_acos(ZDot(self, other)) * sign);
}

// 0x0017e91c: ZGEOM::GetAngleToPos (372 bytes)
V1 ZGEOM::GetAngleToPos(float *other) const {
    V3 self;
    M33 mat;
    float sign;
    v3copy(self, m_pBaseGeom->m_vCen);
    GetRootPoint(self);
    other[0] -= self[0];
    other[1] = 0.0f;
    other[2] -= self[2];
    vnorm(other);
    GetRootTM(mat, self);
    v3copy(self, mat);
    vneg(self);
    sign = 1.0f;
    if (ZDot(&mat[6], other) > 0.0f)
        sign = -1.0f;
    return RadToDeg(safe_acos(ZDot(self, other)) * sign);
}

// 0x0017ea90: ZGEOM::GetDistanceToPos (84 bytes)
V1 ZGEOM::GetDistanceToPos(const float *pos) {
    V3 local;
    v3copy(local, pos);
    GetLocalPoint(local);
    return vdist(local, m_pBaseGeom->m_vCen);
}

// 0x0017eae4: ZGEOM::GetDistanceToObject (104 bytes)
V1 ZGEOM::GetDistanceToObject(const ZGEOM *pGeom) {
    const float *cen = pGeom->m_pBaseGeom->m_vCen;
    float x = cen[0];
    float y = cen[1];
    float z = cen[2];
    V3 local;
    local[0] = x;
    local[1] = y;
    local[2] = z;
    pGeom->GetRootPoint(local);
    GetLocalPoint(local);
    return vdist(local, m_pBaseGeom->m_vCen);
}

// 0x0017eb4c: ZGEOM::GetAngleToDir (208 bytes)
V1 ZGEOM::GetAngleToDir(float *vDir) {
    M33 m;
    V3 pos;
    float fAlpha;
    float fSign;
    GetRootTM(m, pos);
    fAlpha = safe_acos(ZDot(m, vDir));
    fSign = -CrossY(m, vDir);
    if (fSign < 0.0f)
        fAlpha = -fAlpha;
    return RadToDeg(fAlpha);
}

// 0x0017ec1c: ZGEOM::GetAngleToGeomDir (424 bytes)
V1 ZGEOM::GetAngleToGeomDir(REF rGeom) {
    ZGEOM *pGeom = RefToPtr(rGeom);
    if (!pGeom)
        return 0.0f;
    V3 vDir;
    V3 vThisDir;
    V3 vGeomDir;
    V3 vThisPos;
    V3 vGeomPos;
    M33 mThisMat;
    M33 mGeomMat;
    float fAlpha;
    float fSign;
    float fCross;
    mreset(mThisMat);
    mreset(mGeomMat);
    vreset(vThisPos);
    vreset(vGeomPos);
    zmath::vset(vDir, 0.0f, 0.0f, -1.0f);
    GetRootTM(mThisMat, vThisPos);
    pGeom->GetRootTM(mGeomMat, vGeomPos);
    vmmul(vThisDir, vDir, mThisMat);
    vmmul(vGeomDir, vDir, mGeomMat);
    vnorm(vThisDir);
    vnorm(vGeomDir);
    fAlpha = safe_acos(ZDot(vThisDir, vGeomDir));
    fCross = vThisDir[0] * vGeomDir[2] - vGeomDir[0] * vThisDir[2];
    fSign = -fCross;
    if (fSign < 0.0f)
        fAlpha = -fAlpha;
    return RadToDeg(fAlpha);
}

// 0x0017edc4: ZGEOM::GetBoundTreeType (8 bytes)
// A ZGEOM of its own keeps no global bound tree; the group, light and
// tree-group subclasses override this query. The mangled symbol is the
// non-const form despite the debug signature's const this.
eGlobalTreeType ZGEOM::GetBoundTreeType() {
    return GT_None;
}

// 0x0017edcc: ZGEOM::AllocExtraGeomHelper (36 bytes)
ZGEOM *ZGEOM::AllocExtraGeomHelper(uint32 iExtraGeomBlockSize) {
    return g_pEngineData->m_pGeomBuffer->AllocExtraGeom(iExtraGeomBlockSize);
}

// 0x0017edf0: ZGEOM::GetFactory (64 bytes)
ZFactory<ZGEOM> &ZGEOM::GetFactory() {
    static ZFactory<ZGEOM> instance;
    return instance;
}

// 0x0017ee30: __static_initialization_and_destruction_0 (308 bytes)

// 0x0017ef64: __tcf_2 (8 bytes)

// 0x0017ef6c: global constructors keyed to ZGEOM::m_Id (28 bytes)

// 0x0017ef88: global destructors keyed to ZGEOM::m_Id (28 bytes)

// 0x00440388: ISerializerStream::Exchange<ZEventBase> (100 bytes)
template <>
void ISerializerStream::Exchange<ZEventBase>(ZToken token, ZEventBase &data) {
    ExchangeHeader(token, PT_Object);
    ExchangeData(data);
    ExchangeFooter(PT_Object);
}

// 0x004403ec: ZGeomEventListBuffers::NextValueRun (124 bytes)

// 0x00440468: ZGEOM::GetProperties (12 bytes)
const ZPropertyInfo &ZGEOM::GetProperties() const {
    return Info;
}

// 0x00440474: ZGEOM::GetObjectId (12 bytes)
TypeID ZGEOM::GetObjectId() const {
    return m_Id;
}

// 0x00440480: ZGEOM::GetObjectIdAndMask (28 bytes)
void ZGEOM::GetObjectIdAndMask(TypeID &id, TypeID &mask) const {
    id = m_Id;
    mask = m_Mask;
}

// 0x0044049c: ZGEOM::GetOldClassInfo (12 bytes)
ZGEOMCLASSINFO *ZGEOM::GetOldClassInfo() const {
    return &m_OldClassInfo;
}

// 0x004404a8: ZFactory<ZBaseConRout>::Find (160 bytes)
template ZFactory<ZBaseConRout>::ProducerData *ZFactory<ZBaseConRout>::Find(const char *);

// 0x00440548: ZGeomValidator<ZGEOM>::SetTypeIDAndMask (20 bytes)
template void ZGeomValidator<ZGEOM>::SetTypeIDAndMask(TypeID, TypeID);

// 0x0044055c: ZFactoryProducerPure<ZGEOM>::Create (8 bytes)
template ZGEOM *ZFactoryProducerPure<ZGEOM>::Create(ZGEOMCLASSINFO &);

