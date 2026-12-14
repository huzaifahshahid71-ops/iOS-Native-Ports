#ifndef OPENBLOOD_INCLUDE_HITMAN3_BACKGROUND_DOORS_H
#define OPENBLOOD_INCLUDE_HITMAN3_BACKGROUND_DOORS_H

#include "openblood/engine_types.h"

class IInputSerializerStream;
class IOutputSerializerStream;
class ZAction;
class ZItemTemplateWeapon;
class ZItemWeapon;
class ZProjectile;

#include "engine/geomsbase/baseevent.h"
#include "engine/geomsbase/cbaseevent.h"
class ZGEOM;
class ZGROUP;
#include "engine/geomsbase/zgeom.h"
#include "engine/geomsbase/zgroup.h"
#include "engine/zstdlib/zbasegeom.h"
#include "engine/enginedata/geombuffer.h"
#include "engine/zstdlib/reftab.h"
#include "engine/serializerlib/ext_zmsg.h"

struct zmsg_doorprotectopen {
    REF rBaseGeom;
    REF rOperator;
};

typedef char check_zmsg_doorprotectopen_size[(sizeof(void *) != 4 || sizeof(zmsg_doorprotectopen) == 0x8) ? 1 : -1];

struct SLinkedDoorBlockQuery {
    int32 iDir;
    REF rBlocker;
};

typedef char check_sblockingquery_size[(sizeof(void *) != 4 || (sizeof(SLinkedDoorBlockQuery) == 0x8)) ? 1 : -1];

struct SDoorProtect {
    REF rProtector;
};

typedef char check_sdoorprotect_size[(sizeof(void *) != 4 || (sizeof(SDoorProtect) == 0x4)) ? 1 : -1];

enum EInitialDoorState {
    IDS_CLOSED = 0,
    IDS_OPEN = 1,
    IDS_LOCKED = 2
};

enum ESoundState {
    SERIAL = 0,
    PARALLEL = 1,
    SSOPEN = 2,
    SSCLOSE = 3,
    SSDEFAULT = 4
};

enum EDoorType {
    DT_NORMAL = 0,
    DT_MATPOSANIM = 1,
    DT_VERTANIM = 2
};

enum EDoorState {
    DSOPEN = 0,
    DSCLOSED = 1,
    DSOPENING = 2,
    DSCLOSING = 3,
    DSCLOSEWAIT = 4,
    DSSWINGING = 5
};

enum EOpenDirection {
    AWAY = 0,
    TOWARDS = 1,
    _IN = 2,
    _OUT = 3
};

enum ELockPickable {
    IMPOSSIBLE = 0,
    HARD = 1,
    EASY = 2
};

enum EShotResponse {
    NOTHING = 0,
    OPEN = 1,
    UNLOCK = 2
};

enum EPenetrableBy {
    PNOTHING = 0,
    PALL = 1,
    PUPGRADEDAMMO = 2
};

struct SPeekKeyHoleRequest;
struct SDoorUserInfo;

class ZOpeningBase;
struct NearbyUser {
    int32 time;
    REF actor;
    unsigned int direction : 1;
    bool keepDoorOpen : 1;
    void Set(int32 time, REF rActor, unsigned int lDirection, bool bKeepDoorOpen) {
        this->time = time;
        actor = rActor;
        direction = lDirection;
        keepDoorOpen = bKeepDoorOpen;
    }
    void Reset() {
        time = 0;
        actor = 0;
        direction = 0;
        keepDoorOpen = 0;
    }
};

typedef char check_nearbyuser_size[(sizeof(void *) != 4 || (sizeof(NearbyUser) == 0xc)) ? 1 : -1];

class CDoorAnim {
protected:
    virtual float CheckMovement(const float *m0, const float *p0, float *m1, float *p1);
public:
    static ZMessageResolver m_msgMoveModify;
    virtual float GetAnimationTime() const = 0;
    virtual float CheckAnimate(float fStart, float fEnd) = 0;
    virtual void Animate(float fTime) = 0;
    CDoorAnim(ZBaseGeom *pBaseThis, ZBaseGeom *pColiObject);
protected:
    ZBaseGeom *m_pColiObject;
    ZBaseGeom *m_pBaseThis;
};

#if defined(OPENBLOOD_TARGET_PS2)
typedef char check_cdooranim_size[sizeof(CDoorAnim) == 0xc ? 1 : -1];
#endif

#include "engine/zstdlib/zrunmatposanim.h"
class CSwingDoorAnim : public CDoorAnim {
public:
    CSwingDoorAnim(ZBaseGeom *pBaseThis, ZBaseGeom *pColiObject, const float *vReferenceNormal);
    virtual float GetAnimationTime() const;
    virtual float CheckAnimate(float t0, float t1);
    virtual void Animate(float t);
private:
    void GetMatForTime(float *m0, float t);
    M33 m_mStartMat;
    bool m_bReversed;
};
class CMatPosDoorAnim : public CDoorAnim {
public:
    CMatPosDoorAnim(ZBaseGeom *pBaseThis, ZBaseGeom *pColiObject);
    virtual float GetAnimationTime() const;
    virtual float CheckAnimate(float t0, float t1);
    virtual void Animate(float t);
private:
    void GetMatPosForTime(float *m0, float *p0, float t);
    M33 m_mStart;
    V3 m_vStart;
    ZRunMatPosAnim m_Animation;
};

#if defined(OPENBLOOD_TARGET_PS2)
typedef char check_cswingdooranim_size[sizeof(CSwingDoorAnim) == 0x34 ? 1 : -1];
typedef char check_cmatposdooranim_size[sizeof(CMatPosDoorAnim) == 0x58 ? 1 : -1];
#endif

struct SDoorPart {
    REF rGeom;
    CDoorAnim *pAnimation;
};

// The "CanPenetrate" query is the projectile's own SHM3ProjectilePenetrate
// record (engine/eventsbase/zshotactivate.h): the weapon template and the
// projectile, the answer, how many times the shot has hit, and the weapon that
// fired it. CDoorBase::Command reads and writes that same record, so it must
// use the same type: natively the base class pads to a pointer boundary and a
// separately declared copy of the members would put nHitCount where the door
// expects pWeapon.

#if defined(OPENBLOOD_TARGET_PS2)
typedef char check_sdoorpart_size[sizeof(SDoorPart) == 8 ? 1 : -1];
#endif

// ZOpeningBase: 0x14 bytes, layout from analysis/recovered-types.h.
class ZOpeningBase {
public:
    ZOpeningBase();
    virtual void FindReferenceNormal();
    virtual void FindRootNormal() = 0;
    virtual void FindGates();
    virtual ZGEOM &GetBaseGeom() const = 0;
    virtual void AdjustOpenness(float fPct, float fInsulation);
    virtual ~ZOpeningBase();
    virtual void Init();
    virtual void Init2();

    static V3 m_vRefNormal[3];
    uint16 m_ExitIndices;            // 0x04
    bool m_bNotifyGate;              // 0x06
    uint8 m_nReferenceAxis;          // 0x07
    float m_vRootNormal[3];          // 0x08
};

// CDoorBase: 0x120 bytes. Lock state lives in the flag word at 0xcc.
class CDoorBase : public ZOpeningBase {
public:
    CDoorBase();
    virtual ~CDoorBase();
    virtual void Init();
    virtual void Init2();
    virtual void SetPercentOpen(float fPct);
    virtual ZEventBase *GetBaseEvent() const = 0;
    virtual void CreateAnimations(EDoorType eType) = 0;
    virtual void PostInit2();
    virtual void LoadObject(IInputSerializerStream &stream);
    virtual void SaveObject(IOutputSerializerStream &stream);
    void GetInitialState(EInitialDoorState &initial_state);
    void SetInitialState(const EInitialDoorState &initial_state);
    void End();
    void FrameUpdate();
    int32 Command(ZMSG Msg, void *pData);
    void UnPause();
    void Lock();
    void Unlock();
    bool CanOpen(ZGEOM *pOperator);
    bool CanLockUnlock(ZGEOM *pOperator);
    void ForceCloseDoorFast();
    bool IsItemInInventory(ZGEOM *pOperator, const char *pItemName, bool bUseItemTemplate);
    bool KeepDoorOpen();
    void DeleteAnimations();
    void OpenGates();
    void CloseGates();
    static ZBaseGeom *FindColiObject(ZBaseGeom *pBaseGeom);
    void AddDoorPart(EDoorType eDoorType, REF rPart);
    void CalcSizes();
    void CalcBox(float fPctOpen, float *c0, float *s0);
    void ExpandBounds(float *mMat, float *vCen, float *vSize, ZBaseGeom *pBaseGeom);
    static void VerifyCollision(ZBaseGeom *pBaseGeom);
    void Close();
    void Open(int32 lDirection);
    void AddProtector(REF rProtector);
    void RemoveProtector(REF rProtector);
    void OpenSound();
    void CloseSound();
    void OnOpened();
    void OnClosed();
    void SetPause(float fPauseTime);
    static ZMessageResolver s_msgDoorClosed;
    static ZMessageResolver s_msgRegisterNearbyUser;
    static ZMessageResolver s_msgUnregisterNearbyUser;
    static ZMessageResolver s_msgGetUserInFrontOfMe;
    static ZMessageResolver s_msgCanPenetrate;
    static ZMessageResolver s_msgForceFastClose;
    static ZMessageResolver s_msgSetAutoClose;
    static ZMessageResolver s_msgGetStatus;
    static ZMessageResolver s_msgUnProtect;
    static ZMessageResolver s_msgGetInventoryListPtr;
    static ZMessageResolver s_msgUnlockDoor;
    static ZMessageResolver s_msgPickLockDoorUnlocked;
    static ZMessageResolver s_msgOnSoundStopped;
    static ZMessageResolver s_msgRequestKeyholePos;
    static ZMessageResolver s_msgOpenBoxes;
    static ZMessageResolver s_msgSetLockability;
    static ZMessageResolver s_msgPicklockProgessReset;
    static ZMessageResolver s_msgPicklockStop;
    static ZMessageResolver s_msgPicklockStart;
    static ZMessageResolver s_msgProjectileHit;
    static ZMessageResolver s_msgOperateDoor;
    static ZMessageResolver s_msgRequestDoorInfo;
    static ZMessageResolver s_msgRegisterKeyCardReader;
    static ZMessageResolver s_msgPreventOpen;
    static ZMessageResolver s_msgSetIgnoreBlockingProperty;
    static ZMessageResolver s_msgSetLinkedDoor;
    static ZMessageResolver s_msgIsLinkedDoorBlocked;
    static ZMessageResolver s_msgGetLinkedDoorOpenPercentage;
    static ZMessageResolver s_msgCanHMUnlockDoor;
    static ZMessageResolver s_msgProtect;
    static ZMessageResolver s_msgLockDoor;
    static ZMessageResolver s_msgPickDoor;
    static ZMessageResolver s_msgPeekHole;
    SREF PlaySound(AUDIOREF rSound);
    void StopSound(REF rSound);
    ZBaseGeom *BlockingObject(int32 lDirection);
    bool CanClose(ZGEOM *pOperator);
    bool RequestOpen(ZGEOM *pOperator);
    bool RequestClose(ZGEOM *pOperator);
    bool RequestPickLock(ZGEOM *pOperator);
    void SetupVariableArcordingToHitman(ZGEOM *pOperator);
    void RegisterNearbyUser(ZGEOM *newActor, int direction, bool keepDoorOpen);
    void UnregisterNearbyUser(ZGEOM *existingUser);
    void CheckForNearbyUserTimeouts();
    void GetUserInFrontOfMe(ZGEOM *actor, SDoorUserInfo &info);
    void PeekKeyHole(SPeekKeyHoleRequest *pRequest);
    void GetKeyholePos(float *p0);
    bool IsLocked() const { return flags.m_bLocked; }

    ZAction *m_pAction;               // 0x14
    float m_fPercentOpen;             // 0x18
    float m_fOpenTime;
    float m_fNormalOpenTime;
    float m_fSlowOpenTime;
    float m_fPickLockProgress;
    float m_fPauseEnd;                // 0x2c
    ZRTString m_szKeyCard;
    uint32 m_iPathfinderDoorKeyMask;
    REFTAB *m_pProtectors;
    REFTAB m_DoorParts;
    AUDIOREF m_sndOpen;               // 0x58
    AUDIOREF m_sndOpened;             // 0x5c
    AUDIOREF m_sndClose;              // 0x60
    AUDIOREF m_sndClosed;             // 0x64
    AUDIOREF m_sndOpenLoop;           // 0x68
    AUDIOREF m_sndCloseLoop;          // 0x6c
    float m_fSoundInsulation;         // 0x70
    REF m_rFirstSound;                // 0x74
    REF m_rSecondSound;               // 0x78
    REF m_rThirdSound;                // 0x7c
    REF m_rKeyCardReader;             // 0x80
    REF m_rKeyCardReader2;            // 0x84
    REF m_rLinkedDoor;                // 0x88
    float m_vOpenPosCen[3];           // 0x8c
    float m_vOpenSize[3];             // 0x98
    float m_vOpenNegCen[3];           // 0xa4
    V3 m_vStartPos;                   // 0xb0 start position
    float m_qStartMat[4];             // 0xbc start rotation quaternion
    struct {
        bool m_bBeingLockpicked : 1;
        bool m_bHitmanOperator : 1;
        bool m_bAutoClose : 1;
        bool m_bLocked : 1;
        bool m_bKeyHole : 1;
        bool m_bHideAction : 1;
        bool m_bSyncSoundWithAnim : 1;
        bool m_bIgnoreBlockingObject : 1;
        bool m_bOpenedByShot : 1;
        bool m_bOpenSlow : 1;
        bool m_bHitmanSneaking : 1;
    } flags;                          // 0xcc
    EDoorState m_eDoorState;          // 0xd0
    ESoundState m_eSoundState;        // 0xd4
    EOpenDirection m_eOpenDirection;  // 0xd8
    ELockPickable m_eLockPickable;    // 0xdc
    EShotResponse m_eShotResponse;    // 0xe0
    EDoorType m_eDoorType;            // 0xe4
    ESoundState m_eStartSoundState;   // 0xe8
    ESoundState m_eStopSoundState;
    EPenetrableBy m_ePenetrableBy;    // 0xf0
    int8 m_lOpenedDirection;          // 0xf4
    unsigned char unknown_0f5[3];
    float m_fSwingStartTime;
    NearbyUser m_NearbyUser[3];      // 0xfc
};

#if defined(OPENBLOOD_TARGET_PS2)
typedef char check_cdoorbase_size[(sizeof(CDoorBase) == 0x120) ? 1 : -1];
typedef char check_cdoorbase_percentopen_offset[((unsigned int)&((CDoorBase *)0)->m_fPercentOpen == 0x18) ? 1 : -1];
typedef char check_cdoorbase_state_offset[((unsigned int)&((CDoorBase *)0)->m_eDoorState == 0xd0) ? 1 : -1];
#endif

class CDoor : public CBaseEvent<ZGEOM>, public CDoorBase {
public:
    virtual ~CDoor();
    const ZPropertyInfo &GetProperties() const;
    static ZPropertyInfo Info;
    virtual ZGEOM &GetBaseGeom() const;
    virtual ZEventBase *GetBaseEvent() const;
    virtual void CreateAnimations(EDoorType eType);
    virtual void FindRootNormal();
    void GetInitialState(EInitialDoorState &initial_state);
    void SetInitialState(const EInitialDoorState &initial_state);
    void Init();
    void Init2();
    void PostInit2();
    void End();
    int32 Command(ZMSG Msg, void *pData);
    void FrameUpdate();
    void LoadObject(IInputSerializerStream &stream);
    void SaveObject(IOutputSerializerStream &stream);
    void ExpandBounds(float *mMat, float *vCen, float *vSize, ZBaseGeom *pBaseGeom);
    void SetAutoClose(const bool &bValue);
    void GetAutoClose(bool &bValue);
    void SetHideAction(const bool &bValue);
    void GetHideAction(bool &bValue);
    void SetIgnoreBlockObj(const bool &bValue);
    void GetIgnoreBlockObj(bool &bValue);
    void SetSyncSound(const bool &bValue);
    void GetSyncSound(bool &bValue);
    void SetKeyHole(const bool &bValue);
    void GetKeyHole(bool &bValue);
};

typedef char check_cdoor_size[(sizeof(void *) != 4 || (sizeof(CDoor) == 0x150)) ? 1 : -1];

class CMultiDoor : public CBaseEvent<ZGROUP>, public CDoorBase {
public:
    virtual ~CMultiDoor();
    const ZPropertyInfo &GetProperties() const;
    static ZPropertyInfo Info;
    virtual ZGEOM &GetBaseGeom() const;
    virtual ZEventBase *GetBaseEvent() const;
    virtual void CreateAnimations(EDoorType eType);
    virtual void FindRootNormal();
    void GetInitialState(EInitialDoorState &initial_state);
    void SetInitialState(const EInitialDoorState &initial_state);
    void Init();
    void Init2();
    void PostInit2();
    void End();
    int32 Command(ZMSG Msg, void *pData);
    void FrameUpdate();
    void LoadObject(IInputSerializerStream &stream);
    void SaveObject(IOutputSerializerStream &stream);
    void ExpandBounds(float *mMat, float *vCen, float *vSize, ZBaseGeom *pBaseGeom);
    void SetAutoClose(const bool &bValue);
    void GetAutoClose(bool &bValue);
    void SetHideAction(const bool &bValue);
    void GetHideAction(bool &bValue);
    void SetIgnoreBlockObj(const bool &bValue);
    void GetIgnoreBlockObj(bool &bValue);
    void SetSyncSound(const bool &bValue);
    void GetSyncSound(bool &bValue);
    void SetKeyHole(const bool &bValue);
    void GetKeyHole(bool &bValue);
};

#if defined(OPENBLOOD_TARGET_PS2)
typedef char check_cmultidoor_size[(sizeof(CMultiDoor) == 0x150) ? 1 : -1];
typedef char check_cmultidoor_align[(__alignof__(CMultiDoor) == 4) ? 1 : -1];
typedef char check_cmultidoor_basegeom_offset[((unsigned int)&((CMultiDoor *)0)->m_pBaseGeom == 0x24) ? 1 : -1];
#endif

#include "engine/geomsbase/zpropertyinfo.h"

namespace RTP { struct ZPropertyInfo; }
class ZWindowNormal : public CBaseEvent<ZGEOM>, public ZOpeningBase {
public:
    virtual ~ZWindowNormal();
    virtual void PostInit2();
    const ZPropertyInfo &GetProperties() const;
    static ZPropertyInfo Info;
    virtual ZGEOM &GetBaseGeom() const;
    virtual void FindRootNormal();
    int32 Command(ZMSG Msg, void *pData);
    static ZMessageResolver m_msgAdjustOpenness;
    void RegisterMessages();
    void Init();
    void Init2();

    bool m_bClosed;  // 0x44
};

typedef char check_zwindownormal_size[(sizeof(void *) != 4 || (sizeof(ZWindowNormal) == 0x48)) ? 1 : -1];

#endif
