#include "engine/audio/soundengine/sound.h"
#include "engine/eventsbase/audio/soundsplinefollow.h"
#include "engine/fysix/fysix_vector.h"
#include "engine/geomsbase/zsndobj.h"
#include "engine/geomsextend/zfactoryproducer.h"
#include "engine/system/sysinterface.h"
#include "hitman3/levelcontrol/musiccontroller.h"

ZROUTCLASSINFO ZSNDOBJ_SoundSplineFollow_ClassInfo("ZSNDOBJ_SoundSplineFollow", sizeof(ZSoundSplineFollow), 0, "SoundSplineFollow", "ZSNDOBJ", 0, ZEventBase::ROUTCASE_FrameUpdate, 0);
ZFactoryProducer<ZSoundSplineFollow> ZSoundSplineFollow_Producer("ZSNDOBJ_SoundSplineFollow",
    ZSNDOBJ_SoundSplineFollow_ClassInfo);
ZFactoryProducer<ZSoundSplineFollow> ZSoundSplineFollow_Producer2("SoundSplineFollow",
    ZSNDOBJ_SoundSplineFollow_ClassInfo);

// 0x001f6e50: ZSoundSplineFollow::PostInit (424 bytes)
void ZSoundSplineFollow::PostInit() {
    uint32 lStep;
    ZEditorSpline *pPath = static_cast<ZEditorSpline *>(ZGEOM::RefToPtr(m_rPath));
    if (pPath == 0) {
        Remove();
        return;
    }
    if (!IsGeomType<ZEditorSpline>(pPath)) {
        Remove();
        return;
    }
    m_lLength = 0;
    SSplineMover sMove;
    pPath->ResetMover(&sMove);
    lStep = 0;
    while (pPath->MoveForward(&sMove, 100.0f) > 0.0f) {
        lStep++;
    }
    if (m_lPoints == 0)
        m_lPoints = 1;
    m_fStep = static_cast<float>(lStep) / static_cast<float>(m_lPoints) * 100.0f;
    m_lLength = lStep;
    pPath->ResetMover(&m_sMove);
    SetPos(pPath);
    if (m_fSpeed < 0.0f)
        m_fSpeed = -m_fSpeed;
    if (m_fSpeed < 0.001f)
        m_fSpeed = 0.001f;
    m_bSetPos = true;
}

// 0x001f6ff8: ZSoundSplineFollow::PostInit2 (220 bytes)
void ZSoundSplineFollow::PostInit2() {
    ZEditorSpline *pPath = static_cast<ZEditorSpline *>(ZGEOM::RefToPtr(m_rPath));
    if (pPath == 0)
        return;
    M33 pMat;
    V3 vPos;
    vset(vPos, 0.0f, 0.0f, 0.0f);
    pPath->GetRootTM(pMat, vPos);
    SSplineMover sMove;
    pPath->ResetMover(&sMove);
    pPath->GetPos(&sMove, vPos);
    m_pBaseGeom->SetRootTM(pMat, vPos);
    static_cast<ZSNDOBJ *>(m_pBaseGeom)->AttachToDefaultRoom(true);
}

// 0x001f70d4: ZSoundSplineFollow::FrameUpdate (360 bytes)
void ZSoundSplineFollow::FrameUpdate() {
    ZEditorSpline *pPath = static_cast<ZEditorSpline *>(ZGEOM::RefToPtr(m_rPath));
    if (pPath == 0)
        return;
    switch (m_eType) {
    case LOOPING:
        Move(pPath);
        return;
    case PINGPONG:
        return;
    case RANDOM: {
        ZSoundObject *pSoundObject = static_cast<ZSNDOBJ *>(m_pBaseGeom)->GetSoundObject();
        if (pSoundObject) {
            if (IsSoundObjectPlaying(pSoundObject)) {
                m_bSetPos = true;
                return;
            }
            if (m_bMoveVirtual && (pSoundObject->SoundCon & SOUNDCON_Active)) {
                m_bSetPos = true;
                return;
            }
        }
        if (m_bSetPos)
            RandomPos(pPath);
        return;
    }
    case RANDOM_AND_MOVE: {
        ZSoundObject *pSoundObject = static_cast<ZSNDOBJ *>(m_pBaseGeom)->GetSoundObject();
        if (pSoundObject) {
            if (IsSoundObjectPlaying(pSoundObject)) {
                Move(pPath);
                m_bSetPos = true;
                return;
            }
            if (m_bMoveVirtual && (pSoundObject->SoundCon & SOUNDCON_Active)) {
                Move(pPath);
                m_bSetPos = true;
                return;
            }
        }
        if (m_bSetPos)
            RandomPos(pPath);
        return;
    }
    }
}

// 0x001f723c: ZSoundSplineFollow::SetPos (100 bytes)
void ZSoundSplineFollow::SetPos(ZEditorSpline *pPath) {
    V3 position;
    pPath->GetPos(&m_sMove, position);
    pPath->GetRootPoint(position);
    m_pBaseGeom->SetPos(position);
}

// 0x001f72a0: ZSoundSplineFollow::RandomPos (200 bytes)
void ZSoundSplineFollow::RandomPos(ZEditorSpline *pPath) {
    pPath->ResetMover(&m_sMove);
    float points = m_lPoints;
    points *= g_pSysInterface->FRand(0, 0);
    if (pPath->MoveForward(&m_sMove, m_fStep * static_cast<int32>(points)) > 0.0f) {
        SetPos(pPath);
    }
    m_bSetPos = false;
}

// 0x001f7368: ZSoundSplineFollow::Move (248 bytes)
void ZSoundSplineFollow::Move(ZEditorSpline *pPath) {
    float distance = g_pSysInterface->DeltaFrameTime * m_fSpeed * 100.0f;
    if (distance != 0.0f) {
        if (pPath->MoveForward(&m_sMove, distance) > 0.0f) {
            SetPos(pPath);
        } else if (distance > m_lLength * 0.01f) {
            pPath->ResetMover(&m_sMove);
        }
    }
}

// 0x0044a0d0: ZSoundSplineFollow::~ZSoundSplineFollow (36 bytes)
ZSoundSplineFollow::~ZSoundSplineFollow() {}

// 0x0044a0f4: ZSoundSplineFollow::~ZSoundSplineFollow (64 bytes)

// 0x0044a134: ZSoundSplineFollow::GetProperties (12 bytes)
const ZPropertyInfo &ZSoundSplineFollow::GetProperties() const {
    return Info;
}

// 0x0044a140: ZFactoryProducer<ZSoundSplineFollow>::Create (128 bytes)
template ZBaseConRout *ZFactoryProducer<ZSoundSplineFollow>::Create(ZROUTCLASSINFO &);

