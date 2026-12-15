#ifndef OPENBLOOD_INCLUDE_ENGINE_EVENTSBASE_CUTSEQUENCE_H
#define OPENBLOOD_INCLUDE_ENGINE_EVENTSBASE_CUTSEQUENCE_H

#include "openblood/engine_types.h"

class ZIKLNKOBJ;
class ZGEOM;
class ISerializerStream;
struct ZScheduledEvent;

#include "engine/geomsbase/cbaseevent.h"
class ZGROUP;
class ZLIST;

#include "engine/camera/basecamera.h"
#include "engine/geomsbase/zpropertyinfo.h"
#include "engine/zstdlib/zrtstring.h"
#include "engine/zstdlib/reftab.h"
#include "common/basic/dictionary.h"
#include "hitman3/hitman3/hm3properties.h"

struct ZCutSequenceListSequence : ZStructureBase {
    bool Start;
    bool Stop;
    static ZPropertyInfo Info;
};

typedef char check_cutsequencelistsequence_size[(sizeof(ZCutSequenceListSequence) == 2) ? 1 : -1];
#if defined(OPENBLOOD_TARGET_PS2)
typedef char check_cutsequencelistsequence_start[((unsigned int)&((ZCutSequenceListSequence *)0)->Start == 0) ? 1 : -1];
typedef char check_cutsequencelistsequence_stop[((unsigned int)&((ZCutSequenceListSequence *)0)->Stop == 1) ? 1 : -1];
#endif

struct SSequenceData {
    float fStart;
    float fEnd;
    bool bResetStateAfterCut;
};

typedef SSequenceData TSequenceData;

struct SSequenceInfo {
    const char *szName;
    bool bPosition;
    REF rPosition;
    REF rItem;
    const char *szAnimation;
    float fFrameStart;
    float fFrameEnd;
    bool bKeepPosAfterCut;
    bool bFrames;
    bool bDead;
    bool bHideObjsInHand;
    bool bAnimation;
    unsigned char unknown_021[0x3];
    REFTAB32 rPositions;
    char iAnimNr;
    float fAnimEnd;
    static char animname[64];

    char *GetAnimation(int nr) {
        const char *ptr = szAnimation;
        if (!ptr)
            return 0;
        while (nr != 0 && *ptr != 0) {
            if (*ptr++ == ',')
                --nr;
        }
        while (*ptr == ' ')
            ++ptr;
        if (!*ptr)
            return 0;
        int i = 0;
        while (*ptr != 0 && *ptr != ',' && i < 63) {
            animname[i] = *ptr;
            ++i;
            ++ptr;
        }
        if (i == 63)
            return 0;
        animname[i] = 0;
        return animname;
    }
};

typedef SSequenceInfo TSequenceInfo;

#if defined(OPENBLOOD_TARGET_PS2)
typedef char check_ssequenceinfo_size[(sizeof(SSequenceInfo) == 0xd8) ? 1 : -1];
typedef char check_ssequenceinfo_animation_offset[((unsigned int)&((SSequenceInfo *)0)->szAnimation == 0x10) ? 1 : -1];
typedef char check_ssequenceinfo_animnr_offset[((unsigned int)&((SSequenceInfo *)0)->iAnimNr == 0xd0) ? 1 : -1];
#endif

struct SSequenceInfoRequest {
    const char *szName;
    TSequenceInfo *pInfo;
};

class CCutSequence : public CBaseEvent<ZLIST> {
    friend struct cProperties;
public:
    CCutSequence();
    virtual ~CCutSequence();
    bool PostLoad(ISerializerStream &stream);
    void Init();
    const ZPropertyInfo &GetProperties() const;
    static ZPropertyInfo Info;
    EEventPriority GetEventPriority() const;
    void CopyData(ZEventBase *pSource);
    int32 Command(ZMSG Msg, void *pData);
private:
    TSequenceData m_SequenceData; // 0x30
    ZMSG m_msgRequestData; // 0x3c
    ZMSG m_msgPause; // 0x3e
    ZMSG m_msgUnpause; // 0x40
    unsigned char unknown_042[0x2];
    float m_SequenceData_fStart; // 0x44
    float m_SequenceData_fEnd; // 0x48
    bool m_SequenceData_bResetStateAfterCut; // 0x4c
    unsigned char unknown_04d[0x3];
};

typedef char check_cutsequence_size[(sizeof(void *) != 4 || (sizeof(CCutSequence) == 0x50)) ? 1 : -1];

// Record stored in CCutSequenceList::m_rtDuplicateList. The table is built
// with a five-REF element size: the duplicated geometry at 0x00 and the
// cut-sequence object the duplicate was made for at 0x0c. The records of
// m_rtPushStateList use 0x00 to 0x0c the same way. GetObjectRef (0x001d99e8)
// fills both and counts each use at 0x08, which DeactivateSequenceObjects
// (0x001db01c) counts down. 0x04 holds the sequence's bKeepPosAfterCut for a
// pushed state, which PopObject (0x001db1c8) tests, and is always 0 for a
// duplicate. 0x10 keeps whether a ZENVIRONMENT cut object was active before
// it was activated for the duplicate; RemoveDuplicatedObject (0x001db480)
// makes it inactive again when it was not.
struct SDuplicateObject {
    REF rGeom;                // 0x00
    REF bKeepPosAfterCut;     // 0x04
    REF lUseCount;            // 0x08
    REF rCutObject;           // 0x0c
    REF bCutObjectWasActive;  // 0x10
};

typedef char check_duplicateobject_size[(sizeof(void *) != 4 || (sizeof(SDuplicateObject) == 0x14)) ? 1 : -1];

class CCutSequenceEvent;

class CCutSequenceList : public CBaseEvent<ZLIST> {
    friend struct cProperties;
public:
    CCutSequenceList();
    virtual void RegisterInstance(uint32 lInstanceCount);
    virtual ~CCutSequenceList();
    void Init();
    virtual void Init2();
    virtual void FrameUpdate();
    virtual int32 Command(ZMSG Msg, void *pData);
    const ZPropertyInfo &GetProperties() const;
    static ZPropertyInfo Info;
    static const char *GetObjectName(const ZBaseGeom *pObject);
    void CopyData(ZEventBase *pSource);
    void End();
    void DeactivateCamera();
    void CleanUp();
    REF *FindDuplicateObject(REF rObject);
    REF SearchInHideList(const REF rCutGeom);
    REF GetRootGeom(const REF rCutGeom);
    REF GetObjectRef(const char *name, REFTAB *RefTab, TSequenceInfo *pSequenceInfo);
    void DeactivateSequenceObjects(ZLIST *pSequence, bool bResetState);
    void ActivateSecondaryAnimations(ZLIST *pList, float fTimeElapsed);
    void ActivateSequenceObjects(ZLIST *pList);
    void PopObject(REF *pRef);
    void RemoveDuplicatedObject(ZBaseGeom *pBaseGeom, bool bResetState);
    void CorrectLight(ZBaseGeom *pBaseGeom);
    void SetMoveMatPosAnims(bool bSetMoveMatPosAnims) { m_bMoveMatPosAnims = bSetMoveMatPosAnims; }
    void SetObjectTM(REF rObject, REF rPosObject);
    void SetObjectTM(REF rObject, float *m, float *p);
    ZIKLNKOBJ *GetIKLnkObj(ZGEOM *pGeom);
    ZLIST *GetSequence(int32 nr);
    virtual void AddEvent(CCutSequenceEvent *pCutEvent);
    virtual void LoadInit();
    virtual void LoadInit2();
    TSequenceData *GetSequenceData(ZLIST *pSequence);
    TSequenceInfo *GetSequenceInfo(ZLIST *pSequence, const char *szName);
protected:
    uint32 m_lTestStartNr;
    static LINKREFTAB *m_pQueue;
private:
    bool bStartCounter;
    unsigned char unknown_035[0x1];
    ZMSG m_msgStart;
    ZMSG m_msgEnd;
    ZMSG m_msgBegin;
    ZMSG m_msgLastFrame;
    ZMSG m_msgRequestData; // 0x3e
    ZMSG m_msgRequestInfo; // 0x40
    ZMSG m_msgActivate;
    ZMSG m_msgPause;
    ZMSG m_msgUnpause;
    ZMSG m_msgSetDestPos;
    ZMSG m_msgEnableInfoDisplay;
    ZMSG m_msgDeleteObject;
    ZMSG m_msgAddCamera;
    ZMSG m_msgAddCamWithPrio;
    ZMSG m_msgRemoveCamera;
    ZMSG m_msgAddForceCamera;
    ZMSG m_msgRemoveForceCamera;
    ZMSG m_msgStartScene; // 0x58
    unsigned char unknown_05a[0x2];
    REF m_rDestGroup; // 0x5c
    REF m_rHitmanLHand;
    REF m_rHitmanRHand;
    REF m_rPositionObject;
    REF m_rActiveCamera; // 0x6c
    REF m_rActivater;
    REF m_rSortCameraList;
    ZSimpleArray<ZCutSequenceListSequence> m_Sequence; // 0x78
    bool m_bForceNoCopy; // 0x80
    bool m_bFullScreen;
    bool m_bMustFinish;
    bool m_bCreateParentGroups;
    bool m_bUseSWLight; // 0x84
    unsigned char unknown_085[0x3];
    float m_fPS2LightMultiplier; // 0x88
    bool m_bSetListener; // 0x8c
    bool m_bCollisionDisabled;
    bool m_bInSequence;
    bool m_bQuit;
    bool m_bCreatedParentGroup; // 0x90
    unsigned char unknown_091[0x3];
    uint32 m_iInputState; // 0x94
    LINKSORTREFTAB m_Events; // 0x98
    REF *m_pNextEvent; // 0xc4
    TIMETYPE m_fStartTime; // 0xc8
    float m_fEndTime; // 0xcc
    float m_fPauseTime; // 0xd0
    int32 m_iNextEventFrame; // 0xd4
    int32 m_iNextEvent; // 0xd8
    REFTAB m_rtDuplicateList; // 0xdc
    REFTAB m_rtPushStateList; // 0xf8
    ZLIST *m_pCutSequenceObjects; // 0x114
    ZLIST *m_pHideObjects; // 0x118
    REFTAB32 m_HiddenObjects; // 0x11c
    bool m_bMoveMatPosAnims; // 0x1c8
    unsigned char unknown_1c9[0x3];
};

typedef char check_cutsequencelist_size[(sizeof(void *) != 4 || (sizeof(CCutSequenceList) == 0x1cc)) ? 1 : -1];

class CCutSequenceInfo : public CBaseEvent<ZLIST> {
    friend struct cProperties;
public:
    virtual ~CCutSequenceInfo();
    const ZPropertyInfo &GetProperties() const;
    static ZPropertyInfo Info;
    void CopyData(ZEventBase *pSource);
    bool PostLoad(ISerializerStream &stream);
    int32 Command(ZMSG Msg, void *pData);
    void Init();
    void InitValues();
private:
    TSequenceInfo m_CutSequenceInfo; // 0x30
    ZMSG m_msgRequestInfo; // 0x108
    unsigned char unknown_10a[2];
    ZRTString m_pObject;
    REF m_rPosition;
    REFTAB32 m_rtPositions;
    ZRTString m_pAnimations;
    float m_fFrameStart;
    float m_fFrameEnd;
    REF m_rItem;
    bool m_bDead;
    bool m_bKeepPosAfterCut;
    bool m_bHideObjsInHands;
    unsigned char unknown_1d3[1];
};

typedef char check_cutsequenceinfo_size[(sizeof(void *) != 4 || (sizeof(CCutSequenceInfo) == 0x1d4)) ? 1 : -1];

class CCutSequenceObjects : public CBaseEvent<ZLIST> {
public:
    virtual ~CCutSequenceObjects();
    const ZPropertyInfo &GetProperties() const;
    static ZPropertyInfo Info;
    void Init();
    virtual void LoadInit();
private:
};

class CCutSequenceObject : public CBaseEvent<ZLIST> {
    friend struct cProperties;
public:
    virtual ~CCutSequenceObject();
    const ZPropertyInfo &GetProperties() const;
    static ZPropertyInfo Info;
    int32 Command(ZMSG Msg, void *pData);
private:
    REF m_rCutGeom; // 0x30
    REF m_rRootGeom; // 0x34
};

class CCutSequenceEvent : public CBaseEvent<ZLIST> {
    friend struct cProperties;
public:
    virtual const ZPropertyInfo &GetProperties() const;
    static ZPropertyInfo Info;
    void Init2();
    EEventPriority GetEventPriority() const;
    virtual int32 GetFrameNr() const;
    virtual void SetFrameNr(int32 lFrameNr);
    virtual void Run(REFTAB *, REFTAB *) = 0;
    virtual ZBaseGeom *GetRootObject(REFTAB *pDuplicateTab, REF rClipObject);
    virtual ZBaseGeom *GetRootObject(REFTAB *pDuplicateTab, REFTAB *pPushStateList, const char *szName);
    void Init();
protected:
    int32 m_iFrameNr; // 0x30
    ZLIST *m_pCutSequenceObjects; // 0x34
};

typedef char check_cutsequenceevent_size[(sizeof(void *) != 4 || (sizeof(CCutSequenceEvent) == 0x38)) ? 1 : -1];

// The recovered size is 0x4c: m_msgMessage at 0x38, m_rReceiver at 0x3c,
// m_sReceiver at 0x40, m_sZDefineReceiver at 0x44 and m_lParameter at 0x48.
class CCutSequenceCommand : public CCutSequenceEvent {
    friend struct cProperties;
public:
    CCutSequenceCommand() {
        m_sReceiver.m_StringObject = 0;
        m_sZDefineReceiver.m_StringObject = 0;
    }
    virtual ~CCutSequenceCommand() {}
    const ZPropertyInfo &GetProperties() const;
    static ZPropertyInfo Info;
    bool PostLoad(ISerializerStream &stream);
    void Init();
    void Run(REFTAB *pDuplicateTab, REFTAB *pPushStateTab);

protected:
    ZMSG m_msgMessage;
    REF m_rReceiver;
    ZRTString m_sReceiver;
    ZRTString m_sZDefineReceiver;
    int32 m_lParameter;
};

typedef char check_cutsequencecommand_size[(sizeof(void *) != 4 || (sizeof(CCutSequenceCommand) == 0x4c)) ? 1 : -1];
typedef char check_cutsequencecommand_align[(sizeof(void *) != 4 || (__alignof__(CCutSequenceCommand) == 4)) ? 1 : -1];

class CExternCutSequenceCommand : public CCutSequenceCommand {
    friend struct cProperties;
public:
    virtual ~CExternCutSequenceCommand() {}
    const ZPropertyInfo &GetProperties() const;
    static ZPropertyInfo Info;
    void Init();
    void Init2();
private:
    REF m_rCutsequenceList; // 0x4c
};

typedef char check_externcutsequencecommand_size[(sizeof(void *) != 4 || (sizeof(CExternCutSequenceCommand) == 0x50)) ? 1 : -1];

class CCutSequenceShowHide : public CCutSequenceEvent {
    friend struct cProperties;
public:
    CCutSequenceShowHide() { m_sObject.m_StringObject = 0; }
    virtual ~CCutSequenceShowHide();
    void Run(REFTAB *pDuplicateTab, REFTAB *pPushStateTab);
    const ZPropertyInfo &GetProperties() const;
    static ZPropertyInfo Info;
    void Init();
private:
    REF m_rObject;
    bool m_bHide;
    unsigned char unknown_03d[3];
    ZRTString m_sObject;
};

typedef char check_cutsequenceshowhide_size[(sizeof(void *) != 4 || (sizeof(CCutSequenceShowHide) == 0x44)) ? 1 : -1];

class CCutsequenceShowSubtitle : public CCutSequenceEvent {
    friend struct cProperties;
public:
    CCutsequenceShowSubtitle() { m_sLocalePath.m_StringObject = 0; }
    virtual ~CCutsequenceShowSubtitle();
    void Run(REFTAB *pDuplicateTab, REFTAB *pPushStateTab);
    const ZPropertyInfo &GetProperties() const;
    static ZPropertyInfo Info;
private:
    ZRTString m_sLocalePath;
    int32 m_iDuration;
};

typedef char check_cutsequenceshowsubtitle_size[(sizeof(void *) != 4 || (sizeof(CCutsequenceShowSubtitle) == 0x40)) ? 1 : -1];

class CCutSequenceProxy : public CBaseEvent<ZGROUP> {
    friend struct cProperties;
public:
    virtual ~CCutSequenceProxy();
    const ZPropertyInfo &GetProperties() const;
    static ZPropertyInfo Info;
    EEventPriority GetEventPriority() const;
    void Init();
    bool PostLoad(ISerializerStream &stream);
    int32 Command(ZMSG Msg, void *pData);
private:
    REF m_rCutSequence; // 0x30
    ZMSG m_msgStart; // 0x34
    ZMSG m_msgSetDestPos; // 0x36
};

typedef char check_cutsequenceproxy_size[(sizeof(void *) != 4 || (sizeof(CCutSequenceProxy) == 0x38)) ? 1 : -1];

class CCutSequenceMove : public CBaseEvent<ZGEOM> {
    friend struct cProperties;
public:
    CCutSequenceMove();
    virtual ~CCutSequenceMove();
    const ZPropertyInfo &GetProperties() const;
    static ZPropertyInfo Info;
    EEventPriority GetEventPriority() const;
    void PostInit();
    int32 Command(ZMSG Msg, void *pData);
private:
    REF m_rCutSequenceZip; // 0x30
    REF m_rCutSequencePlayer; // 0x34
    ZMSG m_msgStartScene; // 0x38
    ZMSG m_msgEnd; // 0x3a
};

typedef char check_cutsequencemove_size[(sizeof(void *) != 4 || (sizeof(CCutSequenceMove) == 0x3c)) ? 1 : -1];

class ZCutSeqDeleteObj : public CBaseEvent<ZGEOM> {
    friend struct cProperties;
public:
    virtual ~ZCutSeqDeleteObj();
    const ZPropertyInfo &GetProperties() const;
    static ZPropertyInfo Info;
    bool PostLoad(ISerializerStream &stream);
    int32 Command(ZMSG Msg, void *pData);
private:
    ZMSG m_msgDeleteObject; // 0x30
    bool m_bDelete; // 0x32
    unsigned char unknown_033[0x1];
};

typedef char check_zcutseqdeleteobj_size[(sizeof(void *) != 4 || (sizeof(ZCutSeqDeleteObj) == 0x34)) ? 1 : -1];

class ZCutPushSceneOnKeyStart : public CBaseEvent<ZGEOM> {
    friend struct cProperties;
public:
    ZCutPushSceneOnKeyStart() { m_szSceneName.m_StringObject = 0; }
    virtual ~ZCutPushSceneOnKeyStart();
    const ZPropertyInfo &GetProperties() const;
    static ZPropertyInfo Info;
    bool PostLoad(ISerializerStream &Stream);
    void FrameUpdate();
private:
    ZRTString m_szSceneName;
};

typedef char check_zcutpushsceneonkeystart_size[(sizeof(void *) != 4 || (sizeof(ZCutPushSceneOnKeyStart) == 0x34)) ? 1 : -1];

class ZCutSeqBlood : public CBaseEvent<ZGEOM> {
public:
    virtual ~ZCutSeqBlood();
    const ZPropertyInfo &GetProperties() const;
    static ZPropertyInfo Info;
private:
};

typedef char check_zcutseqblood_size[(sizeof(void *) != 4 || (sizeof(ZCutSeqBlood) == 0x30)) ? 1 : -1];

#endif
