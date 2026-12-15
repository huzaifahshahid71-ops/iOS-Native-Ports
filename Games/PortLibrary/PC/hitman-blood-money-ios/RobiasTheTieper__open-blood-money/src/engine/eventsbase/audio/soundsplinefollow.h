#ifndef OPENBLOOD_INCLUDE_ENGINE_EVENTSBASE_AUDIO_SOUNDSPLINEFOLLOW_H
#define OPENBLOOD_INCLUDE_ENGINE_EVENTSBASE_AUDIO_SOUNDSPLINEFOLLOW_H

#include "engine/geomsbase/cbaseevent.h"
#include "engine/geomsextend/editorspline.h"

class ZSNDOBJ;

class ZSoundSplineFollow : public CBaseEvent<ZSNDOBJ> {
    friend struct cProperties;
    friend struct ZSoundSplineFollowLayoutCheck;
public:
    // How the sound follows the spline. The debug record calls the type eType;
    // it is nested here because the project already has several unrelated
    // global enums with that name.
    enum eType {
        LOOPING = 0,
        PINGPONG = 1,
        RANDOM = 2,
        RANDOM_AND_MOVE = 3
    };
    static ZPropertyInfo Info;
    virtual ~ZSoundSplineFollow();
    const ZPropertyInfo &GetProperties() const;
    void PostInit();
    void PostInit2();
    void FrameUpdate();
    void SetPos(ZEditorSpline *pPath);
    void RandomPos(ZEditorSpline *pPath);
    void Move(ZEditorSpline *pPath);
private:
    SSplineMover m_sMove;
    float m_fStep; // 0x78
    bool m_bSetPos; // 0x7c
    unsigned char unknown_07d[0x3];
    int32 m_lLength; // 0x80
    REF m_rPath; // 0x84 editor spline the sound follows; ZGEOM::RefToPtr resolves it
    eType m_eType; // 0x88
    float m_fSpeed; // 0x8c
    int32 m_lPoints; // 0x90
    bool m_bMoveVirtual; // 0x94
    unsigned char unknown_095[0x3];
};

#if defined(OPENBLOOD_TARGET_PS2)
struct ZSoundSplineFollowLayoutCheck {
    typedef char mover_offset[((unsigned int)&(((ZSoundSplineFollow *)0)->m_sMove) == 0x30) ? 1 : -1];
    typedef char step_offset[((unsigned int)&(((ZSoundSplineFollow *)0)->m_fStep) == 0x78) ? 1 : -1];
    typedef char length_offset[((unsigned int)&(((ZSoundSplineFollow *)0)->m_lLength) == 0x80) ? 1 : -1];
    typedef char type_offset[((unsigned int)&(((ZSoundSplineFollow *)0)->m_eType) == 0x88) ? 1 : -1];
    typedef char speed_offset[((unsigned int)&(((ZSoundSplineFollow *)0)->m_fSpeed) == 0x8c) ? 1 : -1];
    typedef char points_offset[((unsigned int)&(((ZSoundSplineFollow *)0)->m_lPoints) == 0x90) ? 1 : -1];
};
typedef char check_zsoundsplinefollow_size[(sizeof(ZSoundSplineFollow) == 0x98) ? 1 : -1];
#endif

#endif
