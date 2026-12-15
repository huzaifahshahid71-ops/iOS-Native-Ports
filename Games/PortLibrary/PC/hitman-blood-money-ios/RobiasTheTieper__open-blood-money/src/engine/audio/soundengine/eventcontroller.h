#ifndef OPENBLOOD_INCLUDE_ENGINE_AUDIO_SOUNDENGINE_EVENTCONTROLLER_H
#define OPENBLOOD_INCLUDE_ENGINE_AUDIO_SOUNDENGINE_EVENTCONTROLLER_H

#include "openblood/engine_types.h"
#include "engine/zstdlib/zmessage.h"
struct CEVENTINFO {
    V3 m_pPos;
    int32 m_dwEvent;
    V1 m_fDistance;
    REF m_rOwner;
    int32 m_dwType;
    REF m_rEmitter;
};

typedef char check_ceventinfo_size[(sizeof(void *) != 4 || (sizeof(CEVENTINFO) == 32)) ? 1 : -1];
#if defined(OPENBLOOD_TARGET_PS2)
typedef char check_ceventinfo_event_offset[(((unsigned int)&((CEVENTINFO *)0)->m_dwEvent) == 12) ? 1 : -1];
#endif

// Sound event record. The layout is fixed by ZDllSound::AddEvent, which fills
// every field through a CEVENT pointer, and by CEVENTCONTROLLER::NotifyReceivers,
// which reads m_fTime at 0x24. A REFTAB stores one REF word in front of the
// record, so m_dwEvent shares its slot with the table's reference value.
struct CEVENT {
    int32 m_dwEvent;      // 0x00
    REF m_rSender;        // 0x04
    REF m_rSender2;       // 0x08
    V3 m_Pos;             // 0x0c
    REF m_rGroup;         // 0x18
    float m_fDistance;    // 0x1c
    float m_fEventDist;   // 0x20
    TIMETYPE m_fTime;     // 0x24
    uint32 m_lPriority;   // 0x28
    uint32 m_lFlags;      // 0x2c
};

typedef char check_cevent_size[(sizeof(void *) != 4 || (sizeof(CEVENT) == 0x30)) ? 1 : -1];
#if defined(OPENBLOOD_TARGET_PS2)
typedef char check_cevent_time_offset[(((unsigned int)&((CEVENT *)0)->m_fTime) == 0x24) ? 1 : -1];
#endif

class ZGEOM;
class ZROOM;
class IInputSerializerStream;
class IOutputSerializerStream;
struct REFTAB;
struct LINKREFTAB;

// Tag stored in SActor::lType. Entries with SACTORTYPE_ACTOR hold a ZActor in
// pActor; any other geometry is tagged SACTORTYPE_GEOM.
enum ESActorType {
    SACTORTYPE_ACTOR = 1,
    SACTORTYPE_GEOM = 2
};

struct SActor {
    int32 lType;
    ZGEOM *pActor;
    TIMETYPE vLastCheckTime;
    SActor *m_pNext;
    SActor *m_pPrev;
};

typedef char check_sactor_size[(sizeof(void *) != 4 || (sizeof(SActor) == 20)) ? 1 : -1];
#if defined(OPENBLOOD_TARGET_PS2)
typedef char check_sactor_actor_offset[(((unsigned int)&((SActor *)0)->pActor) == 4) ? 1 : -1];
typedef char check_sactor_time_offset[(((unsigned int)&((SActor *)0)->vLastCheckTime) == 8) ? 1 : -1];
typedef char check_sactor_next_offset[(((unsigned int)&((SActor *)0)->m_pNext) == 12) ? 1 : -1];
typedef char check_sactor_prev_offset[(((unsigned int)&((SActor *)0)->m_pPrev) == 16) ? 1 : -1];
#endif

class CEVENTCONTROLLER {
public:
    friend class ZDllSound;
    CEVENTCONTROLLER();
    ~CEVENTCONTROLLER();
    void FrameInit();
    void AddActor(ZGEOM *pActor);
    void RemoveActor(ZGEOM *pActor);
    void NotifyReceivers();
    bool NotifyActors(SActor *pA);
    void TraceSound(ZROOM *pCurrentRoom, REFTAB *pSourceTab, REFTAB *pNotifyTab,
        float *vListenerPos, REFTAB *pRoomList);
    void Save(IOutputSerializerStream &stream);
    void Load(IInputSerializerStream &stream);
protected:
    SActor *FindActor(ZGEOM *pActor);
    CEVENT *AddEvent();
    TIMETYPE GetOldestNotifyTime();
    SActor *GetNextActor(SActor *pActor, bool bOnScreen);
    REFTAB *m_prtEventList;
    LINKREFTAB *m_prtActorList;
    static ZMessageResolver m_msgEvent;
    int32 m_lUpdateCount;
    SActor *m_pActors;
    SActor *m_pNextOnScreen;
    SActor *m_pNextOffScreen;
};

typedef char check_ceventcontroller_size[(sizeof(void *) != 4 || (sizeof(CEVENTCONTROLLER) == 24)) ? 1 : -1];

#endif
