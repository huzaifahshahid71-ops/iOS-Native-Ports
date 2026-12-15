#ifndef OPENBLOOD_INCLUDE_ENGINE_EVENTSBASE_ZMATPOSANIM_H
#define OPENBLOOD_INCLUDE_ENGINE_EVENTSBASE_ZMATPOSANIM_H

#include "engine/geomsbase/cbaseevent.h"
#include "engine/zstdlib/zmath.h"
#include "engine/geomsbase/zpropertyinfo.h"
#include "engine/zstdlib/zrunmatposanim.h"
#include "engine/zstdlib/zmessage.h"

class ZGEOM;

typedef float *M33p;

class ZMatPosAnim : public CBaseEvent<ZGEOM> {
    friend struct cProperties;
public:
    // Phase of the random frame-time offset. A sibling MatPosAnim with the same
    // parent group draws from the same random seed, which is what
    // eSiblingSharedRandom__ selects.
    enum EPhase {
        eNeutral__ = 0,
        eRandom__ = 1,
        eSiblingSharedRandom__ = 2
    };

    ZMatPosAnim();
    virtual ~ZMatPosAnim();
    const ZPropertyInfo &GetProperties() const;
    static ZPropertyInfo Info;
    static ZMessageResolver s_msgGetFrameNr;
    static ZMessageResolver s_msgStopAnim;
    static ZMessageResolver s_msgForceStopAnim;
    static ZMessageResolver s_msgRunOffScreen;
    static ZMessageResolver s_msgContinueAnim;
    static ZMessageResolver s_msgFrameCurrent;
    static ZMessageResolver s_msgReloadRelativePos;
    void Init();
    void CopyData(ZEventBase *pSource);
    void LoadObject(IInputSerializerStream &stream);
    void SaveObject(IOutputSerializerStream &stream);
    int32 Command(ZMSG Msg, void *pData);
    void FrameUpdate();
    virtual void SetRotMat(M33p mRotMat);
    void SetOffset(float *vOffset);
    void RunOffscreen(bool bRunOffScreen);
    float SetAnimFrameTime(float fTime);
    EEventPriority GetEventPriority() const;
    void SetFrameStart(int32 lFrameStart) {
        m_lFrameStart = lFrameStart;
        RunMatPosAnim.SetFrameStart(lFrameStart);
    }
    void SetFrameEnd(int32 lFrameEnd) {
        m_lFrameEnd = lFrameEnd;
        RunMatPosAnim.SetFrameEnd(lFrameEnd);
    }
    ZRunMatPosAnim &GetRunMatPosAnim() { return RunMatPosAnim; }
private:
    ZRunMatPosAnim RunMatPosAnim;
    ZMSG m_msgActivate; // 0x4c
    unsigned char unknown_04e[0x2];
    V3 m_vOffset; // 0x50
    V3 m_vRelativeOffset; // 0x5c
    M33 m_mOffset; // 0x68
    bool m_bDelete; // 0x8c
    bool m_bDeactivate; // 0x8d
    bool m_bDeleteEmptyParent; // 0x8e
    bool m_bRunOffScreen; // 0x8f
    bool m_bRotFix; // 0x90
    bool m_bLoop; // 0x91
    bool m_bGetMatPos; // 0x92
    bool m_bRelative; // 0x93
    bool m_bAutoStart; // 0x94
    bool m_bActive; // 0x95
    unsigned char unknown_096[0x2];
    M33 m_mRotMat; // 0x98
    TIMETYPE m_fStopTime; // 0xbc
    float m_fElapsedTime; // 0xc0
    float m_fMaxKeyDistOnCam; // 0xc4
    V1 m_fFPS; // 0xc8
    int32 m_lFrameStart; // 0xcc
    int32 m_lFrameEnd; // 0xd0
    EPhase m_Phase; // 0xd4
};

typedef char check_zmatposanim_size[(sizeof(void *) != 4 || (sizeof(ZMatPosAnim) == 0xd8)) ? 1 : -1];

#endif
