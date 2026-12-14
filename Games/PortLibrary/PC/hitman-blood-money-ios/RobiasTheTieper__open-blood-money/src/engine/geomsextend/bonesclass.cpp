#include "engine/system/debugbreak.h"
#include "engine/geomsextend/bonesclass.h"
#include "engine/geomsextend/zfactoryproducer.h"
#include "engine/geomsextend/zlnkobj.h"
#include "engine/geomsbase/zgroup.h"
#include "engine/zstdlib/zbasegeom.h"
#include "engine/zstdlib/zcameraspace.h"
#include "engine/zstdlib/zmath.h"

uint32 Link_BonesClass;
ZROUTCLASSINFO ZLNKOBJ_StartAnim_ClassInfo("ZLNKOBJ_StartAnim", sizeof(ZStartAnim), 0, "StartAnim", "ZLNKOBJ", 0,
    0, 0);
ZFactoryProducer<ZStartAnim> ZStartAnim_Producer("ZLNKOBJ_StartAnim", ZLNKOBJ_StartAnim_ClassInfo);
ZFactoryProducer<ZStartAnim> ZStartAnim_Producer2("StartAnim", ZLNKOBJ_StartAnim_ClassInfo);
ZROUTCLASSINFO ZPlayer_ToggleStart_ClassInfo("ZPlayer_ToggleStart", sizeof(ZToggleStart), 0, "ToggleStart", "ZPlayer", 0,
    ZEventBase::ROUTCASE_FrameUpdate, 0);
ZFactoryProducer<ZToggleStart> ZToggleStart_Producer("ZPlayer_ToggleStart", ZPlayer_ToggleStart_ClassInfo);
ZFactoryProducer<ZToggleStart> ZToggleStart_Producer2("ToggleStart", ZPlayer_ToggleStart_ClassInfo);

// 0x0019c54c: ZStartAnim::ZStartAnim (52 bytes)
ZStartAnim::ZStartAnim() {
    m_pszName.m_StringObject = 0;
}

// 0x0019c580: ZStartAnim::Init (248 bytes)
void ZStartAnim::Init() {
    if (m_rStartPos) {
        ZGEOM *pStartPos = ZGEOM::RefToPtr(m_rStartPos);
        if (pStartPos) {
            M33 mStart;
            V3 vStart;
            pStartPos->GetRootTM(mStart, vStart);
            m_pBaseGeom->m_pBaseGeom->ParentGroup()->SetRootTM(mStart, vStart);
        }
    }
    Animation::Header *pAnimHeader;
    if (m_bUseAnimHandle) {
        pAnimHeader = static_cast<ZLNKOBJ *>(m_pBaseGeom)->GetAnimHeaderFromHandleName(m_pszName.GetString());
    } else {
        pAnimHeader = static_cast<ZLNKOBJ *>(m_pBaseGeom)->GetAnim(m_pszName.GetString());
    }
    static_cast<ZLNKOBJ *>(m_pBaseGeom)->ActivateAnimSegment(pAnimHeader, ANIMCON_StopMatching | ANIMCON_Loop, 0.0f, -1.0f, m_fSpeed);
    Remove();
}

// 0x0019c678: ZToggleStart::ZToggleStart (60 bytes)
ZToggleStart::ZToggleStart() : m_pStartPoses(32, 12) {}

// 0x0019c6b4: ZToggleStart::GetStartPoses (12 bytes)
void ZToggleStart::GetStartPoses(REFTAB32 &start_poses) {
    ZDebugBreak();
}

// 0x0019c6c0: ZToggleStart::SetStartPoses (260 bytes)
void ZToggleStart::SetStartPoses(const REFTAB32 &start_poses) {
    if (&start_poses) {
        RefRun run;
        start_poses.RunInitNxtRef(&run);
        REF geomRef = start_poses.RunNxtRef(&run);
        while (run._RunPtr) {
            ZGEOM *geom = ZGEOM::RefToPtr(geomRef);
            if (geom) {
                M33 rotation;
                V3 position;
                geom->GetRootTM(rotation, position);
                ZMatrix *pose = reinterpret_cast<ZMatrix *>(m_pStartPoses.REFTAB::Add(1));
                mcpy(&pose->m0[0][0], rotation);
                float *posePosition = pose->p0;
                float x = position[0];
                float y = position[1];
                float z = position[2];
                posePosition[0] = x;
                posePosition[1] = y;
                posePosition[2] = z;
                geom->Delete();
            }
            geomRef = start_poses.RunNxtRef(&run);
        }
    }
}

// 0x0019c7c4: ZToggleStart::PostLoad (40 bytes)
// The event base loads the shared event state; the toggle start then clears
// its current start-pose index and passes the base result through unchanged.
bool ZToggleStart::PostLoad(ISerializerStream &stream) {
    bool loaded = ZEventBase::PostLoad(stream);
    m_dwCurPos = 0;
    return loaded;
}

// 0x0019c7ec: ZToggleStart::End (24 bytes)
void ZToggleStart::End() {
    m_pStartPoses.Clear();
}

// 0x0019c804: ZToggleStart::FrameUpdate (12 bytes)
void ZToggleStart::FrameUpdate() {
    ZDebugBreak();
}

// 0x0019c810: __static_initialization_and_destruction_0 (996 bytes)

// 0x0019cbf4: global constructors keyed to Link_BonesClass (28 bytes)

// 0x0019cc10: global destructors keyed to Link_BonesClass (28 bytes)

// 0x00442bf0: ZStartAnim::~ZStartAnim (148 bytes)
ZStartAnim::~ZStartAnim() {}

// 0x00442c84: ZStartAnim::~ZStartAnim (164 bytes)

// 0x00442d28: ZToggleStart::~ZToggleStart (72 bytes)
ZToggleStart::~ZToggleStart() {}

// 0x00442d70: ZToggleStart::~ZToggleStart (88 bytes)

// 0x00442dc8: ZStartAnim::GetProperties (12 bytes)
const ZPropertyInfo &ZStartAnim::GetProperties() const {
    return Info;
}

// 0x00442dd4: ZToggleStart::GetProperties (12 bytes)
const ZPropertyInfo &ZToggleStart::GetProperties() const {
    return Info;
}

// 0x00442de0: ZFactoryProducer<ZStartAnim>::Create (92 bytes)
template ZBaseConRout *ZFactoryProducer<ZStartAnim>::Create(ZROUTCLASSINFO &);

// 0x00442e3c: ZFactoryProducer<ZToggleStart>::Create (92 bytes)
template ZBaseConRout *ZFactoryProducer<ZToggleStart>::Create(ZROUTCLASSINFO &);

// 0x00442e98: CBaseEvent<ZLNKOBJ>::~CBaseEvent (64 bytes)

// 0x00442ed8: CBaseEvent<ZLNKOBJ>::~CBaseEvent (36 bytes)

// 0x00442efc: CBaseEvent<ZPlayer>::~CBaseEvent (64 bytes)

// 0x00442f3c: CBaseEvent<ZPlayer>::~CBaseEvent (36 bytes)

template struct CBaseEvent<ZLNKOBJ>;
template struct CBaseEvent<ZPlayer>;
