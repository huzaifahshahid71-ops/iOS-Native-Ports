#ifndef OPENBLOOD_INCLUDE_ENGINE_GEOMSBASE_ZGEOM_EVENT_LIST_H
#define OPENBLOOD_INCLUDE_ENGINE_GEOMSBASE_ZGEOM_EVENT_LIST_H

#include "openblood/engine_types.h"

struct SGeomEvent_Direct_Id {
private:
    uint8 m_iDirect_Value[3];

public:
    void SetVal(uint32 iValue);
    uint32 GetVal();
};

struct ZGeomEventListBuffers {
    struct SGeomEventListBufferEntity_Id {
        uint8 m_iBuffer_Id;
        uint8 m_iEntity_Id;
    };

    struct SGeomEventListBufferEntity_Used {
        SGeomEvent_Direct_Id m_iValue;
        SGeomEventListBufferEntity_Id m_Next_In_List;
    };

    struct SGeomEventListBufferEntity_Free {
        uint8 m_iPrev_Free;
        uint8 m_iNext_Free;
    };

    struct SGeomEventListBufferEntity {
        union {
            SGeomEventListBufferEntity_Used m_GeomEventListBufferEntity_Used;
            SGeomEventListBufferEntity_Free m_GeomEventListBufferEntity_Free;
        };
    };

    struct ZGeomEventListBuffer {
        static const uint32 MAX_NR_ENTITIES = 255;
        static const uint32 NO_ENTITY_ID = 255;
        uint8 m_iBuffer_Id;
        uint8 m_iFirst_Free_Entity;
        uint8 m_iNr_Free_Entities;
        SGeomEventListBufferEntity m_Buffer_Entities[255];

        uint8 Alloc_Entity();
        bool Free_Entity(uint8 Entity_Nr);
        SGeomEventListBufferEntity *Get_Buffer_Entity(SGeomEventListBufferEntity_Id Entity_Id);
    };

    struct ValueRun {
        SGeomEventListBufferEntity *m_pEntity;
        SGeomEventListBufferEntity_Id m_Entity_Id;
        bool m_bFin;
        bool m_bRunRemove;
    };

private:
    static const uint32 MAX_NR_BUFFERS = 256;
    uint8 m_Free_Buffer_Ids[256];
    uint16 m_iNr_Free_Buffer_Ids;
    uint16 m_iLast_Added_To_Buffer_Id;
    ZGeomEventListBuffer *m_GeomEventListBuffers[256];

public:
    ZGeomEventListBuffers();
    ~ZGeomEventListBuffers();
    ZGeomEventListBuffer *Alloc_Buffer();
    void Free_Buffer(ZGeomEventListBuffer *pBuffer);
    ZGeomEventListBuffer *Get_Buffer_From_Id(uint8 iBuffer_Id) {
        return m_GeomEventListBuffers[iBuffer_Id];
    }
    SGeomEventListBufferEntity_Id Alloc_Value(uint32 iValue);
    SGeomEventListBufferEntity_Id Alloc_Link_Value(SGeomEventListBufferEntity_Id First_Entity_Id, uint32 iValue);
    SGeomEventListBufferEntity_Id Free_Value(SGeomEventListBufferEntity_Id First_Entity_Id, uint32 iValue);
    void Set_Value(SGeomEventListBufferEntity_Id Entity_Id, uint32 iValue);
    uint32 Get_Value(SGeomEventListBufferEntity_Id Entity_Id);
    uint32 Get_List_Size(SGeomEventListBufferEntity_Id First_Entity_Id);
    bool Exists(SGeomEventListBufferEntity_Id First_Entity_Id, uint32 iValue);
    uint32 Get_Value_Nr(SGeomEventListBufferEntity_Id First_Entity_Id, uint32 iValue_Nr);
    void Free_All(SGeomEventListBufferEntity_Id First_Entity_Id);
    void InitValueRun(ValueRun &Run, SGeomEventListBufferEntity_Id First_Entity_Id);
    void NextValueRun(ValueRun &Run);
    uint32 GetValueFromValueRun(ValueRun &Run);
    void RunRemoveEvent(ValueRun &Run, SGeomEventListBufferEntity_Id &First_Entity_Id);
private:
    SGeomEventListBufferEntity_Id Alloc_Entity();
    void Free_Entity(SGeomEventListBufferEntity_Id Entity_Id);
    void Link_Entity_At_End(SGeomEventListBufferEntity_Id Link_After, SGeomEventListBufferEntity_Id Entity_Id);
    uint8 Get_Buffer_With_Space();
    SGeomEventListBufferEntity *Get_Buffer_Entity(SGeomEventListBufferEntity_Id Entity_Id);
    uint8 New_Buffer_Id();
    void Free_Buffer_Id(uint8 iBuffer_Id);
};

struct ZGeomEventList {
    enum Offset_Type {
        No_Value = 1,
        Direct_Value = 2,
        List_Entity_Offset = 3
    };

private:
    uint8 m_bListEntityOffset_Or_DirectOffset;
    union {
        ZGeomEventListBuffers::SGeomEventListBufferEntity_Id m_Control_Routine_List_Entity_Id;
        SGeomEvent_Direct_Id m_iControl_Routine_Direct_Id;
    };
    static ZGeomEventListBuffers *m_pGeomEventListBuffers;

public:
    ZGeomEventList();
    ~ZGeomEventList();
    void Add(uint32 iValue);
    void Remove(uint32 iValue);
    uint32 GetValueNr(uint32 iValue_Nr);
    void InitValueRun(ZGeomEventListBuffers::ValueRun &Run);
    void NextValueRun(ZGeomEventListBuffers::ValueRun &Run);
    uint32 GetValueFromValueRun(ZGeomEventListBuffers::ValueRun &Run);
    void RunRemoveEvent(ZGeomEventListBuffers::ValueRun &Run);
    void Clear();
    bool ChkEvents();
    uint32 Count();
    bool Exists(uint32 iValue);
    static void Create_Geom_Event_Buffer_Lists();
    static void Destroy_Geom_Event_Buffer_Lists();
};

inline void ZGeomEventListBuffers::InitValueRun(ValueRun &Run, SGeomEventListBufferEntity_Id First_Entity_Id) {
    Run.m_pEntity = Get_Buffer_Entity(First_Entity_Id);
    Run.m_Entity_Id = First_Entity_Id;
}

inline void ZGeomEventListBuffers::NextValueRun(ValueRun &Run) {
    SGeomEventListBufferEntity_Id Next = Run.m_pEntity->m_GeomEventListBufferEntity_Used.m_Next_In_List;
    if (Next.m_iEntity_Id == ZGeomEventListBuffer::NO_ENTITY_ID) {
        Run.m_pEntity = 0;
        Run.m_bFin = true;
    } else {
        Run.m_pEntity = Get_Buffer_Entity(Next);
        Run.m_Entity_Id = Next;
    }
}

inline uint32 ZGeomEventListBuffers::GetValueFromValueRun(ValueRun &Run) {
    return Run.m_pEntity->m_GeomEventListBufferEntity_Used.m_iValue.GetVal();
}

inline void ZGeomEventList::InitValueRun(ZGeomEventListBuffers::ValueRun &Run) {
    Run.m_pEntity = 0;
    Run.m_bFin = false;
    Run.m_bRunRemove = false;
    if (m_bListEntityOffset_Or_DirectOffset == List_Entity_Offset)
        m_pGeomEventListBuffers->InitValueRun(Run, m_Control_Routine_List_Entity_Id);
    else if (m_bListEntityOffset_Or_DirectOffset == No_Value)
        Run.m_bFin = true;
}

inline void ZGeomEventList::NextValueRun(ZGeomEventListBuffers::ValueRun &Run) {
    if (!Run.m_bRunRemove) {
        if (m_bListEntityOffset_Or_DirectOffset == List_Entity_Offset)
            m_pGeomEventListBuffers->NextValueRun(Run);
        else if (m_bListEntityOffset_Or_DirectOffset == Direct_Value)
            Run.m_bFin = true;
    }
}

inline uint32 ZGeomEventList::GetValueFromValueRun(ZGeomEventListBuffers::ValueRun &Run) {
    if (Run.m_bFin)
        return 0;
    if (m_bListEntityOffset_Or_DirectOffset == List_Entity_Offset)
        return m_pGeomEventListBuffers->GetValueFromValueRun(Run);
    return m_iControl_Routine_Direct_Id.GetVal();
}

inline void ZGeomEventList::RunRemoveEvent(ZGeomEventListBuffers::ValueRun &Run) {
    if (m_bListEntityOffset_Or_DirectOffset == Direct_Value) {
        m_iControl_Routine_Direct_Id.SetVal(0);
        m_bListEntityOffset_Or_DirectOffset = No_Value;
        Run.m_bFin = true;
    } else if (m_bListEntityOffset_Or_DirectOffset == List_Entity_Offset) {
        uint32 iValue = m_pGeomEventListBuffers->GetValueFromValueRun(Run);
        NextValueRun(Run);
        Remove(iValue);
    }
    Run.m_bRunRemove = true;
}

#endif
