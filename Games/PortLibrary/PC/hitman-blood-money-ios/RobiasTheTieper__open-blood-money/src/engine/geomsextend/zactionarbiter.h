#ifndef OPENBLOOD_INCLUDE_ENGINE_GEOMSEXTEND_ZACTIONARBITER_H
#define OPENBLOOD_INCLUDE_ENGINE_GEOMSEXTEND_ZACTIONARBITER_H

#include "openblood/engine_types.h"
#include "engine/geomsbase/zpropertyinfo.h"

namespace RTP { struct ZPropertyInfo; }
#include "engine/geomsbase/zgeomvalidator.h"

class ZGEOMCLASSINFO;
struct ZBaseGeom;
#include "engine/geomsbase/zlist.h"
#include "engine/zstdlib/zstring.h"
#include "engine/zstdlib/reftab.h"
#include "engine/geomsbase/zsndobj.h"

namespace PF4 {
class ZInterface;
}

class ZActionArbiter : public ZLIST {
public:
    struct SMessageInfo {
        float time;
        int32 type;
        float x;
        float y;
        float z;
    };

    struct SMS {
        MYSTR msg;
        int32 type;
        float x;
        float y;
        float z;
    };

    struct SActionInfo {
        int32 status;                                // 0x00
        int32 reactEvent;                            // 0x04
        float x;                                     // 0x08
        float y;                                     // 0x0c
        float z;                                     // 0x10
    };

    struct STgtInfo {
        int32 m_iBroadCastTargetRef;
        char *m_sBroadCastTargetDress;
    };

    ZActionArbiter(const char *Name, ZBaseGeom *pBaseGeom);
    virtual ~ZActionArbiter();
    virtual const ZPropertyInfo &GetProperties() const;
    virtual TypeID GetObjectId() const;
    virtual void GetObjectIdAndMask(TypeID &id, TypeID &mask) const;
    virtual ZGEOMCLASSINFO *GetOldClassInfo() const;
    virtual void ClassInit();
    virtual void ClassInit2();
    virtual void ClassFrameUpdate();
    virtual void AddGeom(REF rGeom);
    virtual void RemoveGeom(REF rGeom);
    virtual void ClassEnd();
    virtual void ReportDisplayWarning(void *pArg);
    virtual void Script_ReportDisplayInfo(void *pArg);
    virtual void Script_EnableWarnDisplay(int32 enable);
    virtual void Script_EnableInfoDisplay(int32 enable);
    virtual int32 ApproachCrimeScene(void *pArg);
    virtual void Reset();
    virtual void ResetSingle(int32 rObject);
    virtual void QueryAttackTarget(int32 refQuery);
    virtual void AttackingTarget(void *pArg);
    virtual void BroadcastTarget(void *pArg);
    virtual void BroadcastTargetMsg(void *pArg);
    virtual void BroadcastMessage(REF rThis, const char *szMessage);
    virtual void BroadcastMessagePos(REF rThis, const char *szMessage, float *vAlertPosition);
    virtual void BroadcastMessageRef(REF rThis, const char *szMessage, REF rMessageRef);
    virtual void BroadcastMessageClosestN(REF rThis, const char *szMessage, int32 iNumberOfPersons);
    virtual void SetSharedRef(REF rShared);
    virtual REF GetSharedRef();
    bool ActorAlive(ZGEOM *pGeom);
    bool QueueMessage(SMessageInfo &mi);
    REF GetClosestMemberFromDistance(REF rSource, float *fCurrentMinDist);
    static ZGEOMCLASSINFO &m_OldClassInfo;
    static TypeID m_Id;
    static TypeID m_Mask;
    static ZPropertyInfo Info;

    SMessageInfo *m_psMessages;                  // 0x14
    int32 m_iMsgIdx;                             // 0x18
    int32 m_iMsgMaxIdx;                          // 0x1c
    REFTAB m_rtActionInfos;                      // 0x20
    PF4::ZInterface *m_pPathFinder4;                  // 0x3c
    ZMSG m_msgDisplayWarning;                    // 0x40
    ZMSG m_msgDisplayInfo;                       // 0x42
    int32 m_iMaxActiveInGridCell;                // 0x44
    float m_fGridSize;                           // 0x48
    float m_fMessageInterval;                    // 0x4c
    float m_fWarnRange;                          // 0x50
    AUDIOREF m_rBroadCastReportSnd;              // 0x54
    float m_fBroadCastTime;                      // 0x58
    float m_fBroadCastDelay;                     // 0x5c
    int32 m_iBroadCastReporterRef;               // 0x60
    float m_fBroadCastSMSTime;                   // 0x64
    char *m_strBroadCastCustomMsg;               // 0x68
    SMS m_sSMS;                                  // 0x6c
    STgtInfo m_sTgtInfo;                         // 0xfc
    bool m_bEnableWarnDisplay;                   // 0x104
    bool m_bEnableInfoDisplay;                   // 0x105
    unsigned char unknown_106[0x108 - 0x106];
    REF m_rSharedRef;                            // 0x108
};

typedef char check_sactioninfo_size[(sizeof(ZActionArbiter::SActionInfo) == 0x14) ? 1 : -1];
#if defined(OPENBLOOD_TARGET_PS2)
typedef char check_zactionarbiter_size[(sizeof(ZActionArbiter) == 0x10c) ? 1 : -1];
typedef char check_zactionarbiter_align[(__alignof__(ZActionArbiter) == 4) ? 1 : -1];
typedef char check_zactionarbiter_shared_ref_offset[(sizeof(ZActionArbiter) - sizeof(REF) == 0x108) ? 1 : -1];
typedef char check_zactionarbiter_warn_display_offset[((unsigned int)&((ZActionArbiter *)0)->m_bEnableWarnDisplay == 0x104) ? 1 : -1];
typedef char check_zactionarbiter_info_display_offset[((unsigned int)&((ZActionArbiter *)0)->m_bEnableInfoDisplay == 0x105) ? 1 : -1];
#endif

#endif
