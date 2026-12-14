#include "engine/geomsbase/zgeom_event_list.h"
#include "engine/system/debugbreak.h"

ZGeomEventListBuffers *ZGeomEventList::m_pGeomEventListBuffers = 0;

// 0x0017efa4: SGeomEvent_Direct_Id::SetVal (48 bytes)
void SGeomEvent_Direct_Id::SetVal(uint32 iValue) {
    if (iValue & 0xff000000)
        ZDebugBreak();
    m_iDirect_Value[0] = iValue;
    m_iDirect_Value[1] = iValue >> 8;
    m_iDirect_Value[2] = (iValue >> 16) % 0x100;
}

// 0x0017efd4: SGeomEvent_Direct_Id::GetVal (32 bytes)
uint32 SGeomEvent_Direct_Id::GetVal() {
    return m_iDirect_Value[0] | (m_iDirect_Value[1] << 8) | (m_iDirect_Value[2] << 16);
}

// 0x0017eff4: ZGeomEventListBuffers::Set_Value (72 bytes)
void ZGeomEventListBuffers::Set_Value(SGeomEventListBufferEntity_Id Entity_Id, uint32 iValue) {
    Get_Buffer_Entity(Entity_Id)->m_GeomEventListBufferEntity_Used.m_iValue.SetVal(iValue);
}

// 0x0017f03c: ZGeomEventListBuffers::Get_Value (56 bytes)
uint32 ZGeomEventListBuffers::Get_Value(SGeomEventListBufferEntity_Id Entity_Id) {
    return Get_Buffer_Entity(Entity_Id)->m_GeomEventListBufferEntity_Used.m_iValue.GetVal();
}

// 0x0017f074: ZGeomEventListBuffers::Get_List_Size (108 bytes)
uint32 ZGeomEventListBuffers::Get_List_Size(SGeomEventListBufferEntity_Id First_Entity_Id) {
    uint32 iSize = 0;
    SGeomEventListBufferEntity *pEntity = Get_Buffer_Entity(First_Entity_Id);
    while (pEntity != 0) {
        iSize++;
        pEntity = Get_Buffer_Entity(pEntity->m_GeomEventListBufferEntity_Used.m_Next_In_List);
    }
    return iSize;
}

// 0x0017f0e0: ZGeomEventListBuffers::Exists (144 bytes)
bool ZGeomEventListBuffers::Exists(SGeomEventListBufferEntity_Id First_Entity_Id, uint32 iValue) {
    SGeomEventListBufferEntity *Entity = Get_Buffer_Entity(First_Entity_Id);
    while (Entity != 0) {
        if (Entity->m_GeomEventListBufferEntity_Used.m_iValue.GetVal() == iValue)
            return true;
        Entity = Get_Buffer_Entity(Entity->m_GeomEventListBufferEntity_Used.m_Next_In_List);
    }
    return false;
}

// 0x0017f170: ZGeomEventListBuffers::Get_Value_Nr (176 bytes)
uint32 ZGeomEventListBuffers::Get_Value_Nr(SGeomEventListBufferEntity_Id First_Entity_Id, uint32 iValue_Nr) {
    uint32 iCount = Get_List_Size(First_Entity_Id);
    if (iValue_Nr >= iCount)
        return 0;
    SGeomEventListBufferEntity *Entity = Get_Buffer_Entity(First_Entity_Id);
    while (Entity != 0 && iValue_Nr != 0)
        Entity = Get_Buffer_Entity(Entity->m_GeomEventListBufferEntity_Used.m_Next_In_List);
    if (Entity != 0)
        return Entity->m_GeomEventListBufferEntity_Used.m_iValue.GetVal();
    return 0;
}

// 0x0017f220: ZGeomEventListBuffers::Get_Buffer_Entity (80 bytes)
ZGeomEventListBuffers::SGeomEventListBufferEntity *ZGeomEventListBuffers::Get_Buffer_Entity(SGeomEventListBufferEntity_Id Entity_Id) {
    if (Entity_Id.m_iEntity_Id == ZGeomEventListBuffer::NO_ENTITY_ID)
        return 0;
    return Get_Buffer_From_Id(Entity_Id.m_iBuffer_Id)->Get_Buffer_Entity(Entity_Id);
}

// 0x0017f270: ZGeomEventListBuffers::ZGeomEventListBuffer::Get_Buffer_Entity (40 bytes)
ZGeomEventListBuffers::SGeomEventListBufferEntity *ZGeomEventListBuffers::ZGeomEventListBuffer::Get_Buffer_Entity(SGeomEventListBufferEntity_Id Entity_Id) {
    return &m_Buffer_Entities[Entity_Id.m_iEntity_Id];
}

// 0x0017f298: ZGeomEventListBuffers::Link_Entity_At_End (144 bytes)
void ZGeomEventListBuffers::Link_Entity_At_End(SGeomEventListBufferEntity_Id Link_After, SGeomEventListBufferEntity_Id Entity_Id) {
    SGeomEventListBufferEntity_Used *pLink_After = &Get_Buffer_Entity(Link_After)->m_GeomEventListBufferEntity_Used;
    uint32 iNext_Buffer_Id;
    uint32 iNext_Entity_Nr;
    iNext_Buffer_Id = pLink_After->m_Next_In_List.m_iBuffer_Id;
    iNext_Entity_Nr = pLink_After->m_Next_In_List.m_iEntity_Id;
    while (iNext_Entity_Nr != ZGeomEventListBuffer::NO_ENTITY_ID) {
        ZGeomEventListBuffer *pGeomEventListBuffer = Get_Buffer_From_Id(iNext_Buffer_Id);
        pLink_After = &pGeomEventListBuffer->m_Buffer_Entities[iNext_Entity_Nr].m_GeomEventListBufferEntity_Used;
        iNext_Buffer_Id = pLink_After->m_Next_In_List.m_iBuffer_Id;
        iNext_Entity_Nr = pLink_After->m_Next_In_List.m_iEntity_Id;
    }
    pLink_After->m_Next_In_List = Entity_Id;
}

// 0x0017f328: ZGeomEventListBuffers::ZGeomEventListBuffer::Alloc_Entity (96 bytes)
uint8 ZGeomEventListBuffers::ZGeomEventListBuffer::Alloc_Entity() {
    uint8 Entity_Nr = m_iFirst_Free_Entity;
    if (Entity_Nr == NO_ENTITY_ID)
        ZDebugBreak();
    SGeomEventListBufferEntity *pEntity = &m_Buffer_Entities[Entity_Nr];
    m_iFirst_Free_Entity = pEntity->m_GeomEventListBufferEntity_Free.m_iNext_Free;
    pEntity->m_GeomEventListBufferEntity_Used.m_Next_In_List.m_iBuffer_Id = 0;
    pEntity->m_GeomEventListBufferEntity_Used.m_Next_In_List.m_iEntity_Id = NO_ENTITY_ID;
    if (m_iFirst_Free_Entity != NO_ENTITY_ID) {
        SGeomEventListBufferEntity *pNext = &m_Buffer_Entities[m_iFirst_Free_Entity];
        pNext->m_GeomEventListBufferEntity_Free.m_iPrev_Free = NO_ENTITY_ID;
    }
    m_iNr_Free_Entities--;
    return Entity_Nr;
}

// 0x0017f388: ZGeomEventListBuffers::ZGeomEventListBuffer::Free_Entity (92 bytes)
bool ZGeomEventListBuffers::ZGeomEventListBuffer::Free_Entity(uint8 Entity_Nr) {
    SGeomEventListBufferEntity *pEntity = &m_Buffer_Entities[Entity_Nr];
    pEntity->m_GeomEventListBufferEntity_Free.m_iNext_Free = m_iFirst_Free_Entity;
    pEntity->m_GeomEventListBufferEntity_Free.m_iPrev_Free = NO_ENTITY_ID;
    if (m_iFirst_Free_Entity != NO_ENTITY_ID) {
        SGeomEventListBufferEntity *pFirstFree = &m_Buffer_Entities[m_iFirst_Free_Entity];
        pFirstFree->m_GeomEventListBufferEntity_Free.m_iPrev_Free = Entity_Nr;
    }
    m_iFirst_Free_Entity = Entity_Nr;
    m_iNr_Free_Entities++;
    return m_iNr_Free_Entities == MAX_NR_ENTITIES;
}

// 0x0017f3e4: ZGeomEventListBuffers::Alloc_Entity (96 bytes)
ZGeomEventListBuffers::SGeomEventListBufferEntity_Id ZGeomEventListBuffers::Alloc_Entity() {
    SGeomEventListBufferEntity_Id Entity_Id;
    Entity_Id.m_iBuffer_Id = Get_Buffer_With_Space();
    Entity_Id.m_iEntity_Id = m_GeomEventListBuffers[Entity_Id.m_iBuffer_Id]->Alloc_Entity();
    return Entity_Id;
}

// 0x0017f444: ZGeomEventListBuffers::Free_Entity (92 bytes)
void ZGeomEventListBuffers::Free_Entity(SGeomEventListBufferEntity_Id Entity_Id) {
    ZGeomEventListBuffer *pBuffer = m_GeomEventListBuffers[Entity_Id.m_iBuffer_Id];
    if (pBuffer->Free_Entity(Entity_Id.m_iEntity_Id))
        Free_Buffer(pBuffer);
}

// 0x0017f4a0: ZGeomEventListBuffers::Get_Buffer_With_Space (144 bytes)
uint8 ZGeomEventListBuffers::Get_Buffer_With_Space() {
    ZGeomEventListBuffer *pBuffer = m_GeomEventListBuffers[m_iLast_Added_To_Buffer_Id];
    if (pBuffer != 0 && pBuffer->m_iFirst_Free_Entity != ZGeomEventListBuffer::NO_ENTITY_ID)
        return m_iLast_Added_To_Buffer_Id;
    for (uint32 iBuffer_Id = 0; iBuffer_Id != MAX_NR_BUFFERS; iBuffer_Id++) {
        pBuffer = m_GeomEventListBuffers[iBuffer_Id];
        if (pBuffer != 0 && pBuffer->m_iFirst_Free_Entity != ZGeomEventListBuffer::NO_ENTITY_ID) {
            m_iLast_Added_To_Buffer_Id = iBuffer_Id;
            return m_iLast_Added_To_Buffer_Id;
        }
    }
    m_iLast_Added_To_Buffer_Id = Alloc_Buffer()->m_iBuffer_Id;
    return m_iLast_Added_To_Buffer_Id;
}

// 0x0017f530: ZGeomEventListBuffers::Alloc_Value (132 bytes)
ZGeomEventListBuffers::SGeomEventListBufferEntity_Id ZGeomEventListBuffers::Alloc_Value(uint32 iValue) {
    SGeomEventListBufferEntity_Id Entity = Alloc_Entity();
    Set_Value(Entity, iValue);
    return Entity;
}

// 0x0017f5b4: ZGeomEventListBuffers::Alloc_Link_Value (144 bytes)
ZGeomEventListBuffers::SGeomEventListBufferEntity_Id ZGeomEventListBuffers::Alloc_Link_Value(SGeomEventListBufferEntity_Id First_Entity_Id, uint32 iValue) {
    SGeomEventListBufferEntity_Id Entity = Alloc_Value(iValue);
    Link_Entity_At_End(First_Entity_Id, Entity);
    return Entity;
}

// 0x0017f644: ZGeomEventListBuffers::Free_Value (324 bytes)
ZGeomEventListBuffers::SGeomEventListBufferEntity_Id ZGeomEventListBuffers::Free_Value(SGeomEventListBufferEntity_Id First_Entity_Id, uint32 iValue) {
    SGeomEventListBufferEntity *Last_Entity = 0;
    SGeomEventListBufferEntity *Entity;
    SGeomEventListBufferEntity *First_Entity;
    First_Entity = Entity = Get_Buffer_Entity(First_Entity_Id);
    SGeomEventListBufferEntity_Id Entity_Id = First_Entity_Id;
    while (Entity != 0) {
        if (Entity->m_GeomEventListBufferEntity_Used.m_iValue.GetVal() == iValue) {
            if (Entity == First_Entity)
                First_Entity_Id = Entity->m_GeomEventListBufferEntity_Used.m_Next_In_List;
            else
                Last_Entity->m_GeomEventListBufferEntity_Used.m_Next_In_List = Entity->m_GeomEventListBufferEntity_Used.m_Next_In_List;
            Free_Entity(Entity_Id);
            return First_Entity_Id;
        }
        Last_Entity = Entity;
        Entity_Id = Entity->m_GeomEventListBufferEntity_Used.m_Next_In_List;
        Entity = Get_Buffer_Entity(Entity_Id);
    }
    First_Entity_Id.m_iBuffer_Id = 0;
    First_Entity_Id.m_iEntity_Id = ZGeomEventListBuffer::NO_ENTITY_ID;
    return First_Entity_Id;
}

// 0x0017f788: ZGeomEventListBuffers::Free_All (176 bytes)
void ZGeomEventListBuffers::Free_All(SGeomEventListBufferEntity_Id First_Entity_Id) {
    SGeomEventListBufferEntity *pEntity = Get_Buffer_Entity(First_Entity_Id);
    SGeomEventListBufferEntity_Id Entity_Id = First_Entity_Id;
    while (pEntity != 0) {
        SGeomEventListBufferEntity_Id Next = pEntity->m_GeomEventListBufferEntity_Used.m_Next_In_List;
        Free_Entity(Entity_Id);
        Entity_Id = Next;
        pEntity = Get_Buffer_Entity(Entity_Id);
    }
}

// 0x0017f838: ZGeomEventListBuffers::ZGeomEventListBuffers (48 bytes)
ZGeomEventListBuffers::ZGeomEventListBuffers() {
    for (uint32 i = 0; i != MAX_NR_BUFFERS; i++) {
        m_GeomEventListBuffers[i] = 0;
        m_Free_Buffer_Ids[i] = i;
    }
    m_iNr_Free_Buffer_Ids = MAX_NR_BUFFERS;
    m_iLast_Added_To_Buffer_Id = 0;
}

// 0x0017f868: ZGeomEventListBuffers::~ZGeomEventListBuffers (8 bytes)
ZGeomEventListBuffers::~ZGeomEventListBuffers() {}

// 0x0017f870: ZGeomEventListBuffers::Alloc_Buffer (148 bytes)
ZGeomEventListBuffers::ZGeomEventListBuffer *ZGeomEventListBuffers::Alloc_Buffer() {
    ZGeomEventListBuffer *pBuffer = new ZGeomEventListBuffer;
    pBuffer->m_iBuffer_Id = New_Buffer_Id();
    for (uint8 iEntity = 0; iEntity != ZGeomEventListBuffer::NO_ENTITY_ID; iEntity++) {
        pBuffer->m_Buffer_Entities[iEntity].m_GeomEventListBufferEntity_Free.m_iPrev_Free = iEntity - 1;
        pBuffer->m_Buffer_Entities[iEntity].m_GeomEventListBufferEntity_Free.m_iNext_Free = iEntity + 1;
    }
    pBuffer->m_Buffer_Entities[0].m_GeomEventListBufferEntity_Free.m_iPrev_Free = ZGeomEventListBuffer::NO_ENTITY_ID;
    pBuffer->m_Buffer_Entities[ZGeomEventListBuffer::MAX_NR_ENTITIES - 1].m_GeomEventListBufferEntity_Free.m_iNext_Free = ZGeomEventListBuffer::NO_ENTITY_ID;
    pBuffer->m_iNr_Free_Entities = ZGeomEventListBuffer::MAX_NR_ENTITIES;
    pBuffer->m_iFirst_Free_Entity = 0;
    m_GeomEventListBuffers[pBuffer->m_iBuffer_Id] = pBuffer;
    return pBuffer;
}

// 0x0017f904: ZGeomEventListBuffers::Free_Buffer (60 bytes)
void ZGeomEventListBuffers::Free_Buffer(ZGeomEventListBuffer *pBuffer) {
    m_GeomEventListBuffers[pBuffer->m_iBuffer_Id] = 0;
    Free_Buffer_Id(pBuffer->m_iBuffer_Id);
    delete pBuffer;
}

// 0x0017f940: ZGeomEventListBuffers::New_Buffer_Id (44 bytes)
uint8 ZGeomEventListBuffers::New_Buffer_Id() {
    if (m_iNr_Free_Buffer_Ids == 0)
        ZDebugBreak();
    m_iNr_Free_Buffer_Ids--;
    return m_Free_Buffer_Ids[m_iNr_Free_Buffer_Ids];
}

// 0x0017f96c: ZGeomEventListBuffers::Free_Buffer_Id (32 bytes)
void ZGeomEventListBuffers::Free_Buffer_Id(uint8 iBuffer_Id) {
    m_Free_Buffer_Ids[m_iNr_Free_Buffer_Ids] = iBuffer_Id;
    m_iNr_Free_Buffer_Ids++;
}

// 0x0017f98c: ZGeomEventList::ZGeomEventList (36 bytes)
ZGeomEventList::ZGeomEventList() {
    m_bListEntityOffset_Or_DirectOffset = No_Value;
    m_iControl_Routine_Direct_Id.SetVal(0);
}

// 0x0017f9b0: ZGeomEventList::~ZGeomEventList (8 bytes)
ZGeomEventList::~ZGeomEventList() {}

// 0x0017f9b8: ZGeomEventList::Add (252 bytes)
void ZGeomEventList::Add(uint32 iValue) {
    if (Exists(iValue))
        return;
    if (m_bListEntityOffset_Or_DirectOffset == No_Value) {
        m_iControl_Routine_Direct_Id.SetVal(iValue);
        m_bListEntityOffset_Or_DirectOffset = Direct_Value;
    } else if (m_bListEntityOffset_Or_DirectOffset == Direct_Value) {
        m_Control_Routine_List_Entity_Id = m_pGeomEventListBuffers->Alloc_Value(m_iControl_Routine_Direct_Id.GetVal());
        m_pGeomEventListBuffers->Alloc_Link_Value(m_Control_Routine_List_Entity_Id, iValue);
        m_bListEntityOffset_Or_DirectOffset = List_Entity_Offset;
    } else if (m_bListEntityOffset_Or_DirectOffset == List_Entity_Offset) {
        m_pGeomEventListBuffers->Alloc_Link_Value(m_Control_Routine_List_Entity_Id, iValue);
    }
}

// 0x0017fab4: ZGeomEventList::Remove (324 bytes)
void ZGeomEventList::Remove(uint32 iValue) {
    if (m_bListEntityOffset_Or_DirectOffset == No_Value)
        return;
    if (m_bListEntityOffset_Or_DirectOffset == Direct_Value) {
        if (iValue == m_iControl_Routine_Direct_Id.GetVal()) {
            m_iControl_Routine_Direct_Id.SetVal(0);
            m_bListEntityOffset_Or_DirectOffset = No_Value;
        }
    } else if (m_bListEntityOffset_Or_DirectOffset == List_Entity_Offset) {
        m_Control_Routine_List_Entity_Id = m_pGeomEventListBuffers->Free_Value(m_Control_Routine_List_Entity_Id, iValue);
        if (Count() == 1) {
            uint32 iRemaining = m_pGeomEventListBuffers->Get_Value(m_Control_Routine_List_Entity_Id);
            m_Control_Routine_List_Entity_Id = m_pGeomEventListBuffers->Free_Value(m_Control_Routine_List_Entity_Id, iRemaining);
            m_iControl_Routine_Direct_Id.SetVal(iRemaining);
            m_bListEntityOffset_Or_DirectOffset = Direct_Value;
        }
    }
}

// 0x0017fbf8: ZGeomEventList::GetValueNr (116 bytes)
uint32 ZGeomEventList::GetValueNr(uint32 iValue_Nr) {
    if (m_bListEntityOffset_Or_DirectOffset == No_Value)
        return 0;
    if (m_bListEntityOffset_Or_DirectOffset == Direct_Value) {
        if (iValue_Nr == 0)
            return m_iControl_Routine_Direct_Id.GetVal();
        return 0;
    }
    if (m_bListEntityOffset_Or_DirectOffset == List_Entity_Offset)
        return m_pGeomEventListBuffers->Get_Value_Nr(m_Control_Routine_List_Entity_Id, iValue_Nr);
    return 0;
}

// 0x0017fc6c: ZGeomEventList::Clear (96 bytes)
void ZGeomEventList::Clear() {
    if (m_bListEntityOffset_Or_DirectOffset == List_Entity_Offset)
        m_pGeomEventListBuffers->Free_All(m_Control_Routine_List_Entity_Id);
    m_iControl_Routine_Direct_Id.SetVal(0);
    m_bListEntityOffset_Or_DirectOffset = No_Value;
}

// 0x0017fccc: ZGeomEventList::ChkEvents (16 bytes)
bool ZGeomEventList::ChkEvents() {
    return m_bListEntityOffset_Or_DirectOffset != No_Value;
}

// 0x0017fcdc: ZGeomEventList::Count (80 bytes)
uint32 ZGeomEventList::Count() {
    if (m_bListEntityOffset_Or_DirectOffset == No_Value)
        return 0;
    if (m_bListEntityOffset_Or_DirectOffset == Direct_Value)
        return 1;
    return m_pGeomEventListBuffers->Get_List_Size(m_Control_Routine_List_Entity_Id);
}

// 0x0017fd2c: ZGeomEventList::Exists (116 bytes)
bool ZGeomEventList::Exists(uint32 iValue) {
    if (m_bListEntityOffset_Or_DirectOffset == No_Value)
        return false;
    if (m_bListEntityOffset_Or_DirectOffset == Direct_Value)
        return m_iControl_Routine_Direct_Id.GetVal() == iValue;
    return m_pGeomEventListBuffers->Exists(m_Control_Routine_List_Entity_Id, iValue);
}

// 0x0017fda0: ZGeomEventList::Create_Geom_Event_Buffer_Lists (56 bytes)
void ZGeomEventList::Create_Geom_Event_Buffer_Lists() {
    m_pGeomEventListBuffers = new ZGeomEventListBuffers;
}

// 0x0017fdd8: ZGeomEventList::Destroy_Geom_Event_Buffer_Lists (72 bytes)
void ZGeomEventList::Destroy_Geom_Event_Buffer_Lists() {
    delete m_pGeomEventListBuffers;
    m_pGeomEventListBuffers = 0;
}
