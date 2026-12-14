#include "engine/boids/boid.h"
#include "engine/enginedata/enginedatabase.h"
#include "engine/enginedata/exchange_templates.h"
#include "engine/pathfinder4/pf4interface.h"

template <> void ISerializerStream::Exchange<char>(ZToken token, char &data);

// 0x002297cc: ZBoid::ZBoid (140 bytes)
ZBoid::ZBoid(int iID, ZVector3f kPos) {
    m_Mask = eBlockableMask;
    m_Weight = 1.0f;
    m_iID = iID;
    m_kPosition = kPos;
    m_Tracker = kPos;
    m_TrackerDist = 50.0f;
    m_pActor = 0;
    m_fSpeed = 0.0f;
    m_PushRadius = 70.0f;
}

// 0x00229858: ZBoid::SetPositionAndSpeed (188 bytes)
void ZBoid::SetPositionAndSpeed(const ZVector3f &kPos, float fTimeStep) {
    if (fTimeStep != 0.0f) {
        SetSpeed((kPos - m_kPosition).Length() / fTimeStep);
        ZVector3f *position = &m_kPosition;
        ZVector3f *tracker = &m_Tracker;
        *position = kPos;
        *tracker = kPos;
    }
}

// 0x00229914: ZBoid::SetSpeed (8 bytes)
void ZBoid::SetSpeed(float newSpeed) {
    m_fSpeed = newSpeed;
}

// 0x0022991c: ZBoid::FrameUpdate (8 bytes)
void ZBoid::FrameUpdate(const ZBoidList &pkBoids, float fTimeStep) {}

// 0x00229924: ZBoid::Move (8 bytes)
void ZBoid::Move(const ZBoidList &pkBoids, float fTimeStep) {}

// 0x0022992c: ZBoid::LoadSave (416 bytes)
void ZBoid::LoadSave(ISerializerStream &stream, bool isSaving) {
    stream.ExchangeArray("m_kPosition", &m_kPosition.x, 3);
    stream.ExchangeArray("m_Tracker", &m_Tracker.x, 3);
    char int8type = m_eState;
    stream.Exchange("m_eState", int8type);
    m_eState = (EBoidState)int8type;
    stream.Exchange("m_fSpeed", m_fSpeed);
    stream.Exchange("m_TrackerDist", m_TrackerDist);
    stream.Exchange("m_Mask", m_Mask);
    stream.Exchange("m_Weight", m_Weight);
    stream.Exchange("m_PushRadius", m_PushRadius);
    if (isSaving) {
        PF4::ZLocation loc(m_pMetaNode->GetLocation());
        loc.LoadSave(stream, isSaving);
    } else {
        PF4::ZLocation loc;
        loc.LoadSave(stream, false);
        g_pEngineData->m_pPathfinder4Data->RemoveNode(m_pMetaNode);
        g_pEngineData->m_pPathfinder4Data->AddNode(m_pMetaNode, loc);
    }
}

// 0x0044e8b0: ZBoid::Draw (8 bytes)
void ZBoid::Draw() {}

// 0x0044e8b8: ZBoid::GetSpeed (8 bytes)
float ZBoid::GetSpeed() { return m_fSpeed; }

// 0x0044e8c0: ZBoid::AvoidBoids (32 bytes)
ZVector3f ZBoid::AvoidBoids(const ZBoidList &pkBoids, float timestep) {
    return ZVector3f(0.0f, 0.0f, 0.0f);
}

// 0x0044e8e0: ZBoid::HardAvoidBoids (32 bytes)
ZVector3f ZBoid::HardAvoidBoids(const ZBoidList &pkBoids, float timestep) {
    return ZVector3f(0.0f, 0.0f, 0.0f);
}

// 0x0044e900: ZBoid::MovePosition (60 bytes)
void ZBoid::MovePosition(const ZVector3f &kPos) {
    ZVector3f *position = &m_kPosition;
    ZVector3f *tracker = &m_Tracker;
    *position = kPos;
    *tracker = kPos;
}

// 0x0044e93c: ZBoid::TeleportPosition (64 bytes)
bool ZBoid::TeleportPosition(const ZVector3f &kPos) {
    ZVector3f *position = &m_kPosition;
    ZVector3f *tracker = &m_Tracker;
    *position = kPos;
    *tracker = kPos;
    return true;
}

