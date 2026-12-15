#ifndef OPENBLOOD_INCLUDE_ENGINE_GEOMSBASE_ZGEOM_H
#define OPENBLOOD_INCLUDE_ENGINE_GEOMSBASE_ZGEOM_H

class CHUNKFILE;
class SGeomEventListBufferEntity;
class ZEventBase;
class ZBaseConRout;
class ZCameraSpace;
class IInputSerializerStream;
class IOutputSerializerStream;
class ZGEOMCLASSINFO;

#include "openblood/eglobaltreetype.h"
#include "openblood/engine_types.h"
#include "engine/zstdlib/zstring.h"

struct ZBaseGeom;
struct ExGeomData;

class SInputAction;

class SInputActionDefinition;
class ZCheckPointBuffer;
class ZCAMERA;
class ZDrawBuffer;
class ZBone;
class ZMatrix;
class ZLNKOBJ;
class COLI;
class ZGROUP;
class ZTreeGroup;
namespace Animation { class ActiveAnimation; }
#include "engine/serializerlib/rtp.h"
#include "engine/geomsbase/zpropertyinfo.h"

namespace RTP { struct ZPropertyInfo; }
#include "engine/geomsbase/zgeomvalidator.h"
#include "engine/geomsbase/zgeom_event_list.h"
#include "common/basic/zfactory.h"

enum EBoundingBox {
    BOUNDING_Static = 0,
    BOUNDING_Dynamic = 1,
    BOUNDING_DynamicAutoAssign = 2
};

enum EGeomControl {
    GEOMCTRL_Display = 0x1,
    GEOMCTRL_NoDisplayReason = 0x2,
    GEOMCTRL_DispBound = 0x4,
    GEOMCTRL_Select = 0x8,
    GEOMCTRL_Frozen = 0x10,
    GEOMCTRL_CustomDraw = 0x20,
    // Modes that keep an object on screen. Display only clears its own bit when
    // none of them is still set.
    GEOMCTRL_Shown = GEOMCTRL_NoDisplayReason | GEOMCTRL_DispBound | GEOMCTRL_Select
};

class ZGEOM : public RTP::cBase {
public:
    struct ZGeomCreator {};
    typedef ZProductDescription<ZGEOM, uint32, 16, ZGEOMCLASSINFO, ZGeomCreator> ProductDescription;

    static ZFactory<ZGEOM> &GetFactory();
    enum EStatus {
        STATUS_New = 0,
        STATUS_Init = 1,
        STATUS_Init2 = 2,
        STATUS_Loaded = 3,
        STATUS_PostInit = 4,
        STATUS_PostInit2 = 5,
        STATUS_OK = 5
    };
    typedef bool (ZGEOM::*ActiveAnimCB)(Animation::ActiveAnimation *, float, float, REF);
    virtual ~ZGEOM();
    virtual void LoadSave(ISerializerStream &stream, const bool saving);
    virtual void LoadObject(IInputSerializerStream &stream);
    virtual void SaveObject(IOutputSerializerStream &stream);
    virtual const ZPropertyInfo &GetProperties() const;
    virtual TypeID GetObjectId() const;
    virtual void GetObjectIdAndMask(TypeID &id, TypeID &mask) const;
    virtual ZGEOMCLASSINFO *GetOldClassInfo() const;
    virtual bool DoInit();
    virtual void CalcCenSize() = 0;
    virtual void PreSaveGame();
    virtual void CheckPointSave(ZCheckPointBuffer &CheckPointSave);
    virtual void CheckPointLoad(ZCheckPointBuffer &CheckPointLoad);
    virtual void Activate(bool bActive);
    virtual void MakeInactive();
    virtual void MakeActive();
    virtual eGlobalTreeType GetBoundTreeType();
    virtual int AnimCallBackToId(ActiveAnimCB cb);
    virtual ActiveAnimCB AnimCallBackFromId(int id);
    virtual void CameraMessages(bool bEnabled);
    virtual void CreateExData();
    virtual void FreeExData();
    virtual void CopyExData(const ZGEOM *Source);
    virtual CHUNKFILE *GetChunkData(int32 Name) const;
    virtual void RecurGetNext(const ZBaseGeom **ZGeom) const;
    virtual bool DisableParentBoundAdjust();
    virtual void ExpandBounds(float *mMat, float *vCen, float *vSize, ZBaseGeom *pBaseGeom);
    virtual void SetMat(const float *m0);
    virtual void SetPos(const float *p0);
    virtual void SetMatPos(const float *m0, const float *p0);
    virtual void SetWorldPosition(const float *v0);
    virtual void SetRootTM(const float *RTMat, const float *RTPos);
    virtual void Display(bool OnOff);
    virtual void Select(bool OnOff);
    virtual void Hide(bool OnOff);
    virtual void HideRecursive(bool OnOff);
    virtual void Freeze(bool OnOff);
    virtual void DispBound(bool OnOff);
    virtual void SetMoving(bool bMoving);
    virtual bool RequestCustomDraw();
    virtual bool HasOwnerDraw();
    virtual void OwnerDraw(ZBaseGeom *pOwner, uint32 BoneId, ZDrawBuffer *pDrawBuffer, ZCAMERA *pCamera, const float *m0, const float *p0, const void *pLightData);
    virtual void CorrectOwnerDrawMatrix(float *m0, float *p0, ZBaseGeom *pOwnerBaseGeom, uint32 lBoneId);
    virtual void CorrectOwnerDrawPartMatrix(ZMatrix *pMatrix, ZBaseGeom *pOwnerBaseGeom, ZBone *pBones) const;
    virtual bool WantDrawBufferControl();
    virtual void DrawUpdate();
    virtual bool DrawBufferViewUpdate(ZDrawBuffer *pDrawBuffer, ZCameraSpace *pCameraSpace);
    virtual bool DrawBufferViewUpdate(ZDrawBuffer *pDrawBuffer, ZBaseGeom *pOwnerBaseGeom, uint32 lBoneId);
    virtual bool WantViewPrimHideUnhideRequest() const;
    virtual bool WantViewPrimHide(uint8 lLODControl, bool bFirstPersonCamera) const;
    virtual bool WantViewPrimHideMirrors(uint8 lLODControl) const;
    virtual bool WantViewUseAllLOD() const;
    virtual unsigned char GetLODMaskOverride() const;
    virtual uint8 GetSortPriority();
    virtual void CopyEvents(const ZGEOM *Source);
    virtual ZEventBase *FindEvent(const char *pEventName) const;
    virtual void *GetEventData(char *pName);
    virtual ZBaseConRout *AddEvent(const char *event_name);
    virtual void AttachEvent(ZEventBase &event);
    virtual ZEventBase *EnableClassCall(uint32 Cases);
    virtual void DisableClassCall(uint32 Cases);
    virtual void SetClassTimerInterval(float fTimerInterval);
    virtual int32 CallEvents(int32 Type, void *Param1, int32 Param2, ZGEOM *pCaller);
    virtual void SendCommand(ZGEOM *pTarget, ZMSG Msg, void *pData);
    virtual void SendCommand(REF TargetRef, ZMSG Msg, void *pData);
    virtual void SendCommand(ZMSG Msg, void *pData, ZGEOM *pCaller);
    virtual void SendCommandRecursive(ZMSG msg, void *pData, ZGEOM *pCaller);
    virtual void SendCommandRecursive(REF rTarget, ZMSG msg, void *pData);
    virtual void FreeEvents();
    virtual void FreeEvent(ZEventBase *pFreeEvent);
    virtual void FreeEvent(const char *pEventName);
    virtual void RemoveEventFromList(ZEventBase *pRemoveEvent);
    virtual void RegisterInstance(uint32 lInstanceCount);
    virtual void ClassInit();
    virtual void ClassInit2();
    virtual void PostClassInit();
    virtual void PostClassInit2();
    virtual void ClassDisplay();
    virtual void ClassFrameUpdate();
    virtual void ClassTimeUpdate();
    virtual int32 ClassCommand(ZMSG Msg, void *pData);
    virtual void ClassPushPopScene(bool bPush);
    virtual bool ChkLineColi(COLI *ColiPtr, bool bWantInvisible);
    virtual bool CheckPointInside(const float *p0, float fDotDist) const;
    virtual bool CheckPointInsideBound(const float *p0);
    virtual bool CheckBoxInside(const float *m0, const float *p0, const float *s0);
    virtual V1 GetPointInsideDistance(const float *p0);
    virtual void Visible();
    virtual void Invisible();
    virtual void PushState();
    virtual void PopState();
    virtual bool DuplicateData(ZGEOM *pZGeom);
    virtual ZGEOM *Duplicate(ZGROUP *DestGroup, const char *DupName, bool Recursive);
    virtual ZGEOM *DuplicateInit(ZGROUP *, const float *, const float *, const char *, bool);
    virtual ZGEOM *DuplicateToResource(ZGROUP *DestGroup, uint32 lGeomResourceId, const char *DupName, bool Recursive);
    virtual ZGEOM *DuplicateToResourceInit(ZGROUP *DestGroup, uint32 lGeomResourceId, const float *m0, const float *p0, const char *DupName, bool Recursive);
    virtual void CopyData(const ZGEOM *Source);
    virtual void AddActionMap(SInputActionDefinition *pActionMap, char *pName);
    virtual void RemoveActionMap(char *pName);
    virtual bool CheckAction(int32 lActionNr, void *pFrom);
    virtual bool CheckAction(char *pName, void *pFrom);
    virtual bool CheckAction(SInputAction *pAction, void *pFrom);
    virtual int32 GetActionID(char *pActionName);
    virtual SInputAction *GetActionPtr(int32 lActionID);
    virtual SInputAction *GetActionPtr(char *pActionName);
    virtual const bool IsAttached() const;
    virtual void SetAttachedTo(ZLNKOBJ *pAttachedTo);
    virtual ZLNKOBJ *GetAttachedTo() const;
    virtual bool IsLinkBaseObj() const;
    virtual void OnCameraEnter();
    void GetPosition(V3 &p);
    void GetMatrix(M33 &p);
    void SetPosition(const V3 &p);
    void SetMatrix(const M33 &m);
    void SetPrim(const uint32 &p);
    void SetCen(const V1 t1, const V1 t2, const V1 t3);
    void SetCen(const float *p0);
    void SetRadius(const V1 t1);
    ZGROUP *GetOwner(bool bCheckWorldGroups) const;
    ZTreeGroup *GetTreeGroup() const;
    ZTreeGroup *GetDynamicTreeGroup() const;
    void SetName(const char *name);
    void SetMatSimple(const float *m0);
    void GetCen(float *p0) const;
    void GetPos(float *p0) const;
    void GetMat(float *m0) const;
    void GetMatPos(float *m0, float *p0) const;
    void MakeDynamic(bool bDynamic);
    void SetAutoRoomAssign(bool bAssign);
    void Zvmmul(float *v0) const;
    V1 GetPointBoundDistance(const float *p0);
    V1 GetDistanceToPos(const float *pos);
    V1 GetDistanceToObject(const ZGEOM *pGeom);
    void GetRootPoint(float *v0) const;
    float GetAngleToPos(float *other) const;
    void GetWorldPosition(float *v0) const;
    void GetLocalPoint(float *v0) const;
    void GetLocalMat(float *m0) const;
    void GetRootMat(float *m0) const;
    void GetRootVect(float *v0) const;
    void GetLocalMatPos(float *m0, float *p0) const;
    void GetRootMatPos(float *m0, float *p0) const;
    void GetLocalVect(float *v0) const;
    void GetRootTM(float *RTMat, float *RTPos) const;
    void GetBoundingBox(EBoundingBox &p);
    void SetBoundingBox(const EBoundingBox &p);
    void GetSize(float *s0) const;
    static TypeID m_Id;
    static TypeID m_Mask;
    static ZGEOMCLASSINFO &m_OldClassInfo;
    static ZPropertyInfo Info;
    static EStatus m_PreferedStatus;
    ZGEOM(const char *pName = 0, ZBaseGeom *pBaseGeom = 0);
    const char *Name() const;
    uint32 PrimHandle() const;
    ZGROUP *Parent() const;
    ZBaseGeom *BaseGeom() const;
    const float *Mat() const;
    const float *Pos() const;
    void SetInactive(const bool &p);
    void GetInactive(bool &p);
    void GetPrim(uint32 &p);
    void SetSize(const V1 t1, const V1 t2, const V1 t3);
    void SetSize(const float *s0);
    void Delete();
    static ZGEOM *AllocExtraGeomHelper(uint32 iExtraGeomBlockSize);
    V1 GetAngleToObject(REF rGeom) const;
    V1 GetAngleToObject(const ZGEOM *pGeom) const;
    V1 GetAngleToGeomDir(REF rGeom);
    V1 GetAngleToDir(float *vDir);
    bool ChkEvents() const;
    ZROOM *GetOwnerRoom() const;
    uint32 Control() const;
    uint32 GetGeomType() const;
    static ZGEOM *RefToPtr(const REF ref);
    REF GetRef() const;
    bool Active() const;
    bool IsHidden() const;
    void ChangeEventsActivity();
    void CopyEvent(ZEventBase &src_event);
    MYSTR CalcTotalName(bool bRoot) const;
    void CalcTotalNameRecur(MYSTR &sName, bool bRoot) const;
    // Display, Select and DispBound share one enable/disable rule: the flag is
    // raised together with GEOMCTRL_Display, and lowered again only when the
    // caller's lKeep modes are all clear. The original header inlined it at
    // every call site, so the attribute keeps that shape.
    inline __attribute__((always_inline)) void SetGeomFlag(unsigned short lFlag, unsigned short lKeep, bool bOnOff) {
        if (bOnOff) {
            if (!(m_lGeomControl & lFlag))
                m_lGeomControl |= lFlag | GEOMCTRL_Display;
            return;
        }
        if (!(m_lGeomControl & lFlag))
            return;
        if (m_lGeomControl & lKeep)
            return;
        m_lGeomControl &= ~lFlag;
    }

    ZBaseGeom *m_pBaseGeom;                        // 0x4
    ExGeomData *pExData;                           // 0x8
    unsigned short m_lGeomControl;                 // 0xc
    unsigned char m_Status;                        // 0xe
};

// Per-object extension block hanging off ZGEOM::pExData. The event list at
// offset 2 is a 4-byte packed record (ZGeomEventList); _lControl is read with
// an unsigned halfword load.
enum EExGeomControl {
    EXGEOM_WantCameraMsg = 0x1,
    EXGEOM_MovingObject = 0x2
};

struct ExGeomData {
    ExGeomData() : _lControl(0) {}
    unsigned short _lControl;                      // 0x0
    ZGeomEventList _Events;                        // 0x2
    unsigned char unknown_006[2];
    CHUNKFILE *_ExtraInitData;                     // 0x8
};

typedef char check_exgeomdata_size[(sizeof(void *) != 4 || (sizeof(ExGeomData) == 0xc)) ? 1 : -1];

// Type test against a geom class's recovered class id and mask. The original
// header inlined it at every call site; T only needs its declaration here
// because the template body is checked at the instantiation point.
template <class T>
inline bool IsGeomType(const ZGEOM *pGeom) {
    return (pGeom->GetObjectId() & T::m_Mask) == T::m_Id;
}

#include "engine/zstdlib/zbasegeom.h"

inline ZROOM *ZGEOM::GetOwnerRoom() const {
    return m_pBaseGeom->GetOwnerRoom();
}

inline uint32 ZGEOM::Control() const {
    return m_pBaseGeom->Control();
}

template <class T>
inline bool IsGeomType(const ZBaseGeom *pBaseGeom) {
    if (!pBaseGeom->m_pExtraGeom)
        return pBaseGeom->IsDerivedFromStdObj(T::m_Id);
    return IsGeomType<T>(pBaseGeom->m_pExtraGeom);
}

inline bool ZGEOM::Active() const {
    enum { InactiveControlShift = 10 };
    return ((static_cast<int32>(m_pBaseGeom->m_lControl) >> InactiveControlShift) ^ 1) & 1;
}

inline bool ZGEOM::IsHidden() const {
    return (m_lGeomControl ^ GEOMCTRL_Display) & GEOMCTRL_Display;
}

inline const char *ZGEOM::Name() const {
    const char *pName = m_pBaseGeom->m_Name;
    if (pName)
        return pName;
    return "<NONAME>";
}

inline uint32 ZGEOM::PrimHandle() const {
    return m_pBaseGeom->m_lPrim;
}

inline ZGROUP *ZGEOM::Parent() const {
    return m_pBaseGeom->ParentGroup();
}

inline ZBaseGeom *ZGEOM::BaseGeom() const {
    return m_pBaseGeom;
}

inline const float *ZGEOM::Mat() const {
    return m_pBaseGeom->Mat();
}

inline const float *ZGEOM::Pos() const {
    return m_pBaseGeom->Pos();
}

#if defined(OPENBLOOD_TARGET_PS2)
typedef char check_zgeom_size[(sizeof(ZGEOM) == 0x10) ? 1 : -1];
typedef char check_zgeom_align[(__alignof__(ZGEOM) == 4) ? 1 : -1];
typedef char check_zgeom_basegeom_offset[((unsigned int)&((ZGEOM *)0)->m_pBaseGeom == 0x4) ? 1 : -1];
typedef char check_zgeom_exdata_offset[((unsigned int)&((ZGEOM *)0)->pExData == 0x8) ? 1 : -1];
typedef char check_zgeom_control_offset[((unsigned int)&((ZGEOM *)0)->m_lGeomControl == 0xc) ? 1 : -1];
typedef char check_zgeom_status_offset[((unsigned int)&((ZGEOM *)0)->m_Status == 0xe) ? 1 : -1];
#endif

#endif
