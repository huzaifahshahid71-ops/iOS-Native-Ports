#ifndef OPENBLOOD_INCLUDE_ENGINE_EVENTSBASE_CUTSEQUENCE2_H
#define OPENBLOOD_INCLUDE_ENGINE_EVENTSBASE_CUTSEQUENCE2_H

#include "engine/geomsbase/cbaseevent.h"
#include "engine/geomsbase/zstdobj.h"
#include "engine/zstdlib/reftab.h"
#include "common/zstl/zstlstring.h"
#include "common/zstl/zstlvector.h"
#include "openblood/engine_types.h"
#include "engine/geomsbase/zpropertyinfo.h"

namespace RTP { struct ZPropertyInfo; }
#include "engine/geomsbase/zgeomvalidator.h"
#include "engine/drawing/zprimcontrolbase.h"

class ZCAMERA;
class ZLIST;
class ZGEOMCLASSINFO;

struct SKeyFrame {
    endian_uint32 iFrame; // 0x00
    V3 vPosition;         // 0x04
    M33 mOrientation;     // 0x10
    float fFov;           // 0x34
};

typedef char check_skeyframe_size[(sizeof(SKeyFrame) == 0x38) ? 1 : -1];

struct SCut {
    endian_uint32 iKeyFrameNum;
    endian_uint32 iInLength;
    endian_uint32 iOutLength;
    endian_uint32 iInColor;
    endian_uint32 iOutColor;
    endian_uint32 iBackColor;
    endian_uint32 iAspectRatio;
    float fClipNear;
    float fClipFar;
    float fFogNear;
    float fFogFar;
    bool bFogEnabled;
    bool bDisableGates;
    bool bRenderShadows;
    SKeyFrame *pKeyFrame;
};

typedef char check_scut_size[(sizeof(void *) != 4 || (sizeof(SCut) == 0x34)) ? 1 : -1];

// Payload of the "16_9_Queue" scene-COM entry. CCutSequenceList creates that
// table as LINKREFTAB(4, 2), two extra words per reference, and Add() returns
// the element's payload pointer. The message is stored full width, matching the
// word the queue writer stores.
struct SCutSequenceQueueEntry {
    REF rActivater;
    int32 lMsgStartScene;
};

class ZFadeFullScreen : public ZSTDOBJ {
public:
    ZFadeFullScreen(const char *pName = 0, ZBaseGeom *pBaseGeom = 0) : ZSTDOBJ(pName, pBaseGeom) {}
    virtual ~ZFadeFullScreen();
    virtual void GetObjectIdAndMask(TypeID &id, TypeID &mask) const;
    virtual ZGEOMCLASSINFO *GetOldClassInfo() const;
    static ZGEOMCLASSINFO &m_OldClassInfo;
    virtual TypeID GetObjectId() const;
    static TypeID m_Id;
    static TypeID m_Mask;
    virtual const ZPropertyInfo &GetProperties() const;
    static ZPropertyInfo Info;
    virtual bool WantDrawBufferControl();
    virtual bool DrawBufferViewUpdate(ZDrawBuffer *pDrawBuffer, ZCameraSpace *pCameraSpace);
    virtual void ClassInit();
    void StopFade() { m_sCut.iKeyFrameNum = 0; }
    endian_uint32 *m_pPrims; // 0x10
    SSpriteArray *m_pSpriteArrays; // 0x14
    SSpriteArrayElement *m_pSprites; // 0x18
    float m_fStartFrame; // 0x1c
    SCut m_sCut; // 0x20
};

typedef char check_zfadefullscreen_size[(sizeof(void *) != 4 || (sizeof(ZFadeFullScreen) == 0x54)) ? 1 : -1];

class ZCAMERA;

namespace Audio {
void StopSound(uint32 &soundObject);
}

class ZCutSequenceCamera : public CBaseEvent<ZCAMERA> {
    friend struct cProperties;
public:
    ZCutSequenceCamera();
    static ZPropertyInfo Info;
    virtual ~ZCutSequenceCamera();
    const ZPropertyInfo &GetProperties() const;
    void Init();
    void CopyData(ZEventBase *pSource);
    void FrameUpdate();
    int32 Command(ZMSG Msg, void *pData);
    void SetCutProperties();
    void ActivateCamera();
    void DeactivateCamera();
    void StartFade(SCut &sCut);
    void StopFade();
private:
    ZMSG m_msgActivate; // 0x30
    ZMSG m_msgDeactivate; // 0x32
    ZMSG m_msgStartScene; // 0x34
    ZMSG m_msgCutEnd; // 0x36
    uint32 m_iCutNum; // 0x38
    uint32 m_iCurrentCut; // 0x3c
    uint32 m_iCurrentKeyFrame; // 0x40
    uint32 m_iNextKeyFrame; // 0x44
    bool m_bActive; // 0x48
    bool m_bWl2; // 0x49
    bool m_bPushedCameraMode; // 0x4a
    unsigned char unknown_04b[0x1];
    SCut *m_pCuts; // 0x4c
    float m_fStartFrame; // 0x50
    M33 m_mOffset; // 0x54
    V3 m_vOffset; // 0x78
    ZGEOM *m_pActivateGeom; // 0x84
    REFTAB m_rtDeactivatedCameras; // 0x88
    uint32 m_iInputState; // 0xa4
    ZGEOM *m_pPlayerListener; // 0xa8
    ZFadeFullScreen *m_pFadeFullScreen; // 0xac
    bool m_bMustFinish; // 0xb0
    unsigned char unknown_0b1[0x3];
#if !defined(OPENBLOOD_TARGET_PS2)
    // The CUTS chunk stores PlayStation 2 SCut records: 0x34 bytes each, with a
    // four-byte trailing keyframe pointer. The native SCut widens that pointer
    // to eight bytes, so the record stride would be wrong. Init copies the
    // records into this array, sets each pKeyFrame from the keyframe block and
    // points m_pCuts at the copy.
    SCut *m_pOwnedCuts;
#endif
};

#if !defined(__wasm__)
typedef char check_zcutsequencecamera_size[(sizeof(void *) != 4 || (sizeof(ZCutSequenceCamera) == 0xb4)) ? 1 : -1];
#endif

namespace std {

template <>
struct allocator<ZGEOM *> {
    allocator() {}
    allocator(const allocator &) {}
    void deallocate(ZGEOM **__p, unsigned int __n);
};

}

class ZCutSequencePlayer : public CBaseEvent<ZLIST> {
    friend struct cProperties;
public:
    ZCutSequencePlayer();
    virtual ~ZCutSequencePlayer();
    const ZPropertyInfo &GetProperties() const;
    static ZPropertyInfo Info;
    void Init();
    void FrameUpdate();
    int32 Command(ZMSG Msg, void *pData);
    void PlayCutScene();
    void StopSound();
    void CopyData(ZEventBase *pSource);
private:
    ZMSG m_msgActivate; // 0x30
    ZMSG m_msgDeactivate; // 0x32
    ZMSG m_msgCutEnd; // 0x34
    ZMSG m_msgReplyWhenReady; // 0x36
    ZMSG m_msgStartScene; // 0x38
    ZMSG m_msgStart; // 0x3a
    ZMSG m_msgEnd; // 0x3c
    unsigned char unknown_03e[0x2];
    ZCAMERA *m_pCutSequenceCamera; // 0x40
    ZLIST *m_pCutSequenceList; // 0x44
    std::vector<ZGEOM *, std::allocator<ZGEOM *> > m_Geoms; // 0x48
    ZGEOM **m_itGeoms; // 0x54
    bool m_bIsCutSequencePlaying; // 0x58
    unsigned char unknown_059[0x3];
    int32 m_EntryPosition; // 0x5c
    REF m_rActivater; // 0x60
    REF m_rReplyToWhenReady; // 0x64
    uint32 m_rSound;
    bool m_bSoundStart; // 0x6c
    bool m_bAutoStart; // 0x6d
    unsigned char unknown_06e[0x2];
    AUDIOREF m_rSoundIndex; // 0x70
};

typedef char check_zcutsequenceplayer_size[(sizeof(void *) != 4 || (sizeof(ZCutSequencePlayer) == 0x74)) ? 1 : -1];

#endif
