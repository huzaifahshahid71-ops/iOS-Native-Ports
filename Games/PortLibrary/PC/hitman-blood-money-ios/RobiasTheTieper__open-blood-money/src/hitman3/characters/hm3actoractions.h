#ifndef OPENBLOOD_INCLUDE_HITMAN3_CHARACTERS_HM3ACTORACTIONS_H
#define OPENBLOOD_INCLUDE_HITMAN3_CHARACTERS_HM3ACTORACTIONS_H

#include "openblood/engine_types.h"
#include "engine/geomsextend/ziklnkobjactions.h"
#include "engine/zstdlib/zrunmatposanim.h"

class ZSaveGame;
class ISerializerStream;
class ZLoadGame;
class ZHM3Actor;
class ZGEOM;
class ZLNKOBJ;
class ZGROUP;
class ZItem;
namespace PF4 { class ZDynamicObstacle; }
class TAnimHeader;
class ZLNKWHANDS;
namespace Animation {
struct Header;
struct ActiveAnimation;
}

void SaveLnkActionActiveAnim(ISerializerStream &stream, const bool saving, ZLNKWHANDS *pActor, Animation::ActiveAnimation **pBoneAnim);

void ScriptSendCommand(ZGEOM *pGeom, ZMSG msg, void *pData);

enum ActorActionId {
    ACTORACTION_Punch = 0x20000009,
    ACTORACTION_Pushed = 0x2000000a,
    ACTORACTION_StrangleInElevator = 0x2000000c,
    ACTORACTION_Bite = 0x2000000d,
    ACTORACTION_WardenRemovesCIAAgent = 0x2000000e,
    ACTORACTION_RepairUtilBox = 0x2000000f,
    ACTORACTION_MoveChair = 0x20000010,
    ACTORACTION_AttackWithStunGun = 0x20000011
};

class ZHM3ActorPunch : public ZLnkAction {
public:
    virtual ~ZHM3ActorPunch();
    bool Execute();
    bool CallBack();
    ZHM3ActorPunch(ZHM3Actor *pActor, bool bIsRight, Animation::Header *pAnimPunch, int iCallBackFrame);
    ZHM3ActorPunch(ZHM3Actor *pActor);
    const char *Name() const;
    void Load(ZLoadGame &LoadGame);
    void Save(ZSaveGame &SaveGame);
    void Terminate();
    void LoadSave(ISerializerStream &stream, const bool saving);
    bool SupportsLoadSave() const;
    virtual void SendDamageMessage(ZGEOM *pGeom, uint32 iBodyPart);

private:
    void PlayPunchSound();
    Animation::Header *m_pAnimPunch;             // 0x08
    ZHM3Actor *m_pActor;                         // 0x0c
    bool m_bIsRight;                             // 0x10
    unsigned char unknown_011[0x3];
    int m_iCallBackFrame;                        // 0x14
};

class ZHM3ActorBite : public ZLnkAction {
public:
    virtual ~ZHM3ActorBite();
    bool Execute();
    bool CallBack();
    ZHM3ActorBite(ZLNKWHANDS *pActor, Animation::Header *pAnimBite, float *m, float *p, float fCallbackFrame, float fDamage);
    ZHM3ActorBite(ZLNKWHANDS *pActor);
    const char *Name() const;
    void Load(ZLoadGame &LoadGame);
    void Save(ZSaveGame &SaveGame);
    void LoadSave(ISerializerStream &stream, const bool saving);
    bool SupportsLoadSave() const;

    void SendDamageMessage(ZGEOM *pGeom, uint32 iBodyPart);

private:
    ZLNKWHANDS *m_pActor;                        // 0x08
    Animation::Header *m_pAnimBite;              // 0x0c
    float m_fDamage;                             // 0x10
    float m_fCallbackFrame;                      // 0x14
    V3 m_vPos;                                   // 0x18
    M33 m_mMat;                                  // 0x24
};

class ZHM3ActorActionPushed : public ZLnkAction {
public:
    enum EDirection {
        eFromLeft = 0,
        eFromRight = 1,
        eFromFront = 2,
        eFromBack = 3
    };

    virtual ~ZHM3ActorActionPushed();
    bool Execute();
    bool Update();
    void Terminate();
    ZHM3ActorActionPushed(ZHM3Actor *pActor, Animation::Header *pSpecialAnim);
    const char *Name() const;
    bool CallBack();
    void LoadSave(ISerializerStream &stream, const bool saving);
    bool SupportsLoadSave() const;
    void SetPushedFromHSMode(bool bPushedFromHSMode) { m_bPushedFromHSMode = bPushedFromHSMode; }

private:
    Animation::Header *SelectPushedAnimation(EDirection ePushedFrom, bool bFallFar) const;
    EDirection DeterminePushedFromDirection(ZLNKOBJ *pAttacker) const;
    bool IsGoingToFallFar(EDirection ePushedFrom);
    void SetupPushedOverRailAnimation(float *vRailPos, float *vRailNormal, EDirection ePushedFrom);
    void PlayTargetPushedSound();
    void CalcBoxMatPosSize(float *mBox, float *vBox, float *vBoxSize, float *p0, float *s0, float *p1, float *s1, float *vUp) const;
    bool IsCollidingWithBackground();
    bool IsCollidingWithBackground(float *m0, float *p0, float *s0);

    Animation::Header *m_pAnimPushed;            // 0x08
    bool m_bSpecialAnim;                         // 0x0c
    bool m_bUseMirroredAnim;                     // 0x0d
    bool m_bPushedFromHSMode;                    // 0x0e
    unsigned char unknown_00f[0x1];
    ZHM3Actor *m_pActor;                         // 0x10
    Animation::ActiveAnimation *m_pBoneAnim;     // 0x14
    int32 m_iNrOfFrames;                         // 0x18
    bool m_bUnconsciousOnExit;                   // 0x1c
    unsigned char unknown_01d[0x3];
    int32 m_AnimId;                              // 0x20
    EDirection m_ePushedFrom;                    // 0x24
    float m_fAssailantAngle;                     // 0x28
    bool m_bFallFar;                             // 0x2c
    bool m_bHitRail;                             // 0x2d
    bool m_bStopCheckingForCollision;            // 0x2e
    unsigned char unknown_02f[0x1];
    Animation::Header *m_pPushOverRailAnim;      // 0x30
    M33 m_mPushOverRailMat;                      // 0x34
    V3 m_vPushOverRailPos;                       // 0x58
    M33 m_mColiBoxMat;                           // 0x64
    V3 m_vColiBoxPos;                            // 0x88
    V3 m_vColiBoxSize;                           // 0x94
};

typedef char check_hm3actoractionpushed_size[(sizeof(void *) != 4 || (sizeof(ZHM3ActorActionPushed) == 0xa0)) ? 1 : -1];

class ZHM3ActorMoveChair : public ZLnkAction {
    friend class ZHM3Actor;
public:
    virtual ~ZHM3ActorMoveChair();
    bool Execute();
    ZHM3ActorMoveChair(ZHM3Actor *pActor);
    const char *Name() const;
    void Load(ZLoadGame &LoadGame);
    void Save(ZSaveGame &SaveGame);
    bool CallBack();
    bool Update();
    void LoadSave(ISerializerStream &stream, const bool saving);
    bool SupportsLoadSave() const;

private:
    ZHM3Actor *m_pActor;                         // 0x08
    Animation::Header *m_pAnim;                  // 0x0c
    ZGEOM *m_pChair;                             // 0x10
    bool m_bReset;                               // 0x14
    unsigned char unknown_015[0x3];
    V3 m_vChairResetPos;                         // 0x18
    V3 m_vPosOffset;                             // 0x24
};

class ZHM3ActorRepairUtilBox : public ZLnkAction {
    friend class ZHM3Actor;

public:
    virtual ~ZHM3ActorRepairUtilBox();
    bool Execute();
    bool Update();
    void Terminate();
    ZHM3ActorRepairUtilBox(ZHM3Actor *pActor);
    const char *Name() const;
    void Load(ZLoadGame &LoadGame);
    void Save(ZSaveGame &SaveGame);
    bool CallBack();
    bool SupportsLoadSave() const;
    void LoadSave(ISerializerStream &stream, const bool saving);

private:
    void ActivateSign();
    void CalcActorPosAndOrientation(float *m0, float *v0);
    void CheckSetLidOpeness();
    void ForceCloseLid();
    void ForceOpenLid();

    ZHM3Actor *m_pActor;                         // 0x08
    Animation::Header *m_pAnim;                  // 0x0c
    ZGEOM *m_pUtilBox;                           // 0x10
    Animation::ActiveAnimation *m_pBoneAnim;     // 0x14
    ZRunMatPosAnim m_MatPosAnim;                 // 0x18
    ZGEOM *m_pUtilBoxLid;                        // 0x34
    bool m_bAntennaBox;                          // 0x38
    unsigned char unknown_039[0x3];
    int32 m_nCounter;                            // 0x3c
    float m_fAnimTime;                           // 0x40
    float m_fOpenLidTime;                        // 0x44
    float m_fCloseLidTime;                       // 0x48
    bool m_bLidOpen;                             // 0x4c
    bool m_bEffectShot;                          // 0x4d
    unsigned char unknown_04e[0x2];
    int32 m_AnimId;                              // 0x50
};

typedef char check_hm3actorrepairutilbox_size[(sizeof(void *) != 4 || (sizeof(ZHM3ActorRepairUtilBox) == 0x54)) ? 1 : -1];

class ZHM3ActorStrangleInElevator : public ZLnkAction {
public:
    virtual ~ZHM3ActorStrangleInElevator();
    bool Execute();
    bool CallBack();
    bool Update();
    void Terminate();
    ZHM3ActorStrangleInElevator(ZHM3Actor *pActor);
    const char *Name() const;
    void Load(ZLoadGame &LoadGame);
    void Save(ZSaveGame &SaveGame);
    void LoadSave(ISerializerStream &stream, const bool saving);
    bool SupportsLoadSave() const;

    void CalcHeadCamera(float *vFrom, float *vTo);
    void CalcFeetCamera(float *vFrom, float *vTo);
    void UpdateFeetCamera(float *vFrom, float *vTo);
    void DropItemInElevator(ZItem *pItem, bool bRight);
    bool HolsterSmallItems(ZItem *pItem, bool bRight);
    void SetHatchGeom(ZGEOM *pHatch) { m_pHatch = pHatch; }

private:
    ZHM3Actor *m_pActor;                         // 0x08
    Animation::Header *m_pHeadAnim;              // 0x0c
    Animation::Header *m_pFeetAnim;              // 0x10
    int32 m_nCounter;                            // 0x14
    float m_fTimer;                              // 0x18
    V3 m_vFrom;                                  // 0x1c
    V3 m_vTo;                                    // 0x28
    V3 m_vLHItemPos;                             // 0x34
    V3 m_vRHItemPos;                             // 0x40
    M33 m_mLHItemMat;                            // 0x4c
    M33 m_mRHItemMat;                            // 0x70
    ZItem *m_pLHItem;                            // 0x94
    ZItem *m_pRHItem;                            // 0x98
    ZGROUP *m_pElevator;                         // 0x9c
    bool m_bItemsDropped;                        // 0xa0
    unsigned char unknown_0a1[0x3];
    ZGEOM *m_pHatch;                             // 0xa4
};

typedef char check_hm3actorstrangleinelevator_size[(sizeof(void *) != 4 || (sizeof(ZHM3ActorStrangleInElevator) == 0xa8)) ? 1 : -1];

class ZHM3ActorAttackWithStunGun : public ZLnkAction {
    friend class ZHM3Actor;

public:
    virtual ~ZHM3ActorAttackWithStunGun();
    bool Execute();
    bool CallBack();
    ZHM3ActorAttackWithStunGun(ZHM3Actor *pActor);
    const char *Name() const;
    void Terminate();
    void LoadSave(ISerializerStream &stream, const bool saving);
    bool SupportsLoadSave() const;
    virtual void SendDamageMessage(ZGEOM *pGeom, uint32 iBodyPart);

private:
    Animation::Header *m_pAnim;                  // 0x08
    ZHM3Actor *m_pActor;                         // 0x0c
    bool m_bHitHitman;                           // 0x10
    unsigned char unknown_011[0x3];
};

typedef char check_hm3actorattackwithstungun_size[(sizeof(void *) != 4 || (sizeof(ZHM3ActorAttackWithStunGun) == 0x14)) ? 1 : -1];

class ZHM3WardenRemovesCIAAgent : public ZLnkAction {
public:
    virtual ~ZHM3WardenRemovesCIAAgent();
    bool Execute();
    bool CallBack();
    bool Update();
    void Terminate();
    ZHM3WardenRemovesCIAAgent(ZHM3Actor *pCIA);
    const char *Name() const;
    void Load(ZLoadGame &LoadGame);
    void Save(ZSaveGame &SaveGame);
    void LoadSave(ISerializerStream &stream, const bool saving);
    void SetActionParams(ZHM3Actor *pWarden, ZGEOM *pBed, ZGEOM *pCDoor, ZGEOM *pElevDoor,
        ZGEOM *pCam1, ZGEOM *pCam2, PF4::ZDynamicObstacle *pObstacle);
    void SetActionAnims(Animation::Header *pWardenAnim1, Animation::Header *pWardenAnim2,
        Animation::Header *pCIAAnim1, Animation::Header *pCIAAnim2);
    void UpdateObstacle();
    bool SupportsLoadSave() const;

private:
    ZHM3Actor *m_pWarden;                        // 0x08
    ZHM3Actor *m_pCIA;                           // 0x0c
    ZGEOM *m_pBed;                               // 0x10
    ZGEOM *m_pCellDoor;                          // 0x14
    ZGEOM *m_pElevatorDoor;                      // 0x18
    ZGEOM *m_pEvCamPos1;                         // 0x1c
    ZGEOM *m_pEvCamPos2;                         // 0x20
    int32 m_nEvCamId;                            // 0x24
    PF4::ZDynamicObstacle *m_pObstacle;          // 0x28
    Animation::Header *m_pRemoveAgent1;          // 0x2c
    Animation::Header *m_pRemoveAgent2;          // 0x30
    Animation::Header *m_pCIAAnim1;              // 0x34
    Animation::Header *m_pCIAAnim2;              // 0x38
    V3 m_vPosWarden1;                            // 0x3c
    V3 m_vPosWarden2;                            // 0x48
    V3 m_vPosCIA1;                               // 0x54
    V3 m_vPosCIA2;                               // 0x60
    int32 m_nCounter;                            // 0x6c
};

#endif
