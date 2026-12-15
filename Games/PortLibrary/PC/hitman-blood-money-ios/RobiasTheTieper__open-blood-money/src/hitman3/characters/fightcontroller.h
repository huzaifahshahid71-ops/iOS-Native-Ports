#ifndef OPENBLOOD_INCLUDE_HITMAN3_CHARACTERS_FIGHTCONTROLLER_H
#define OPENBLOOD_INCLUDE_HITMAN3_CHARACTERS_FIGHTCONTROLLER_H

#include "openblood/engine_types.h"
#include "engine/geomsbase/baseevent.h"
#include "engine/geomsbase/cbaseevent.h"
#include "engine/geomsbase/zpropertyinfo.h"

class ZActorCommunication;
class ZGEOM;
class ZBoxPrimitive;
class ISerializerStream;

#include "hitman3/interfaces/attackstyle.h"

struct zmsg_fightcontroller_requestcoverfire {
    REF rRequester;
    REF rTarget;
};

typedef char check_coverfire_request_size[(sizeof(void *) != 4 || sizeof(zmsg_fightcontroller_requestcoverfire) == 0x8) ? 1 : -1];

class AttackerPosManager {
public:
    AttackerPosManager();
    void Reset();
    void SetTarget(ZGEOM *pTarget);
    int GetSliceIndex(ZGEOM *pGeom);
    void AddAttacker(ZGEOM *pAttacker);
    int GetBetterSlice(int indx);
    bool GetBetterAttackPos(REF rAttacker, float *pos);

private:
    int m_aSlices[12];   // 0x00
    float m_fDeltaSlice; // 0x30
    V3 m_vTargetPos;     // 0x34
};

class ZFightController : public CBaseEvent<ZBoxPrimitive> {
    friend struct cProperties;
public:
    ZFightController();
    virtual ~ZFightController();
    virtual void PostSave(ISerializerStream &stream);
    virtual bool PostLoad(ISerializerStream &stream);
    virtual void Init2();
    virtual void TimeUpdate();
    enum eStatus {
        ENGAGED = 0,
        HUNTING = 1,
        STANDBY = 2
    };

    struct sAttacker {
        REF rActor;         // 0x00
        char channel;       // 0x04
        eStatus status;     // 0x08
        eAttackStyle style; // 0x0c
        REF rTarget;        // 0x10
        REF rTargetDress;   // 0x14
    };

    const ZPropertyInfo &GetProperties() const;
    static ZPropertyInfo Info;
    void CopyData(ZEventBase *pSource);
    void Init();
    float GetTotalStrength(REF rTarget);
    float GetAttackerStrength(REF rTarget);
    eAttackStyle GetAttackStyle(float attackerRating);
    int CountActorsWithTargetAndDress(REF rTarget, REF rDress);
    bool QueryShouldAttack(REF rAttacker, REF rTarget);
    int IsActorInList(REF rActor);
    void RemoveActor(REF rActor);
    void SignOff(REF rAttacker);
    REF QueryTarget(REF rAttacker, int channel);
    void UpdateTargetInfo(REF rActor, REF rTarget, REF rDress);
    void UpdateAttackStyle(eAttackStyle style, REF rTarget);
    void NotifyAttackersBackupRequested();
    int AddActor(REF rActor, int channel, eStatus status, REF rTarget);
    int AttackingTarget(REF rAttacker, int channel, REF rTarget);
    eAttackStyle BalanceCombatStrength(REF rAttacker, int channel, REF rTarget);
    void RequestAssistance(REF rAttacker, REF rTarget, int channel, float fNeededForce);
    void HuntingTarget(REF rAttacker, int channel, REF rTarget);
    void Standby(REF rAttacker, int channel, REF rTarget);
    void RequestCoverFire(REF rActor, REF rTarget);
    void RequestNewPosition(REF rAttacker);
    int GetNrOfEngagedActors() const { return iNrOfEngagedActors; }
    bool IsCombatHappening() { return iNrOfEngagedActors > 0; }

    enum { CHANNEL_Any = -999 };

    enum EFightControllerMessage {
        MSG_ChangeAttackStyle = 0x94e,
        MSG_RequestCoverFire = 0x94f,
        MSG_ChangePosition = 0x950,
        MSG_BackupRequested = 0x951
    };

private:
    float m_fTensionCapTime;        // 0x30
    ZActorCommunication *pRadio;    // 0x34
    sAttacker m_aEngagedActors[50]; // 0x38
    int iNrOfEngagedActors;         // 0x4e8
    eAttackStyle m_eCurrentAttackStyle; // 0x4ec
    AttackerPosManager m_PosManager; // 0x4f0
    float m_fLastRequestAssistanceTime; // 0x530
};

#endif
