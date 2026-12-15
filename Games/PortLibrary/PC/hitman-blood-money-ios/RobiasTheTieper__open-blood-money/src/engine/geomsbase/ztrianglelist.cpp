#include "engine/geomsextend/zfactoryproducer.h"
#include "engine/geomsbase/ztrianglelist.h"
#include "engine/fysix/fysix_vector.h"
#include "engine/enginedata/enginedatabase.h"
#include "engine/geomsbase/zroom.h"
#include "engine/zstdlib/ccom.h"
#include "engine/system/sysinterface.h"
#include "engine/system/debugbreak.h"
#include "engine/drawing/old/zolddrawbase.h"
#include "openblood/crt.h"
#include "engine/zstdlib/zmath.h"

const float ZTriangleList::DefaultDirection[3] = { 0.0f, 1.0f, 0.0f };
TypeID ZTriangleList::m_Id = 0;
TypeID ZTriangleList::m_Mask = 0;
ZFactoryProducer<ZTriangleList> ZTriangleList_Producer(0x2000fe,
    ZGEOMCLASSINFO("ZTriangleList", sizeof(ZTriangleList), 0, 0x2000fe, 0, "ZSTDOBJ",
        ZGeomValidator<ZTriangleList>::SetTypeIDAndMask, &ZTriangleList::m_Id, &ZTriangleList::m_Mask));
ZGEOMCLASSINFO &ZTriangleList::m_OldClassInfo = ZTriangleList_Producer.m_Data;

// 0x0019adbc: ZTriangleList::ZTriangleList (220 bytes)
ZTriangleList::ZTriangleList(const char *pName, ZBaseGeom *pBaseGeom) : ZSTDOBJ(pName, pBaseGeom) {
    memset(m_MaterialIdtoTextureId, 0xff, sizeof(m_MaterialIdtoTextureId));
    m_bAllMaterials = false;
    m_bOnlyShotColi = true;
    m_bOptimize = true;
    m_bProject = false;
    m_fArea = 0.0f;
    m_lNrTriangles = 0;
    m_pTriangles = 0;
    float *vDirection = m_vDirection;
    zmath::vset(vDirection, 0.0f, 1.0f, 0.0f);
    m_fAngle = 45.0f;
    float *vSize = m_vSize;
    zmath::vset(vSize, 1.0f, 1.0f, 1.0f);
    float *vCenter = m_vCenter;
    vsetzero(vCenter);
    m_msgEditorCalcTable = g_pEngineData->RegisterZMsg("MSG_EDITORCALCTABLE", 0, 0, 0);
}

// 0x0019ae98: ZTriangleList::~ZTriangleList (72 bytes)
ZTriangleList::~ZTriangleList() {
    if (m_pTriangles)
        delete m_pTriangles;
}

// 0x0019aee0: ZTriangleList::~ZTriangleList (76 bytes)

// 0x0019af2c: ZTriangleList::DisableParentBoundAdjust (12 bytes)
bool ZTriangleList::DisableParentBoundAdjust() {
    return m_lNrTriangles == 0;
}

// 0x0019af38: ZTriangleList::CalcCenSize (128 bytes)
void ZTriangleList::CalcCenSize() {
    if (m_lNrTriangles) {
        SetCen(m_vCenter);
        SetSize(m_vSize);
        SetRadius(vlen(m_vSize) + 1.0f);
    } else {
        ZSTDOBJ::CalcCenSize();
    }
}

// 0x0019afb8: ZTriangleList::GetTextureIdFromMaterialName (8 bytes)
int32 ZTriangleList::GetTextureIdFromMaterialName(const char *name) {
    return -1;
}

// 0x0019afc0: ZTriangleList::CopyData (8 bytes)
void ZTriangleList::CopyData(const ZGEOM *Source) {
}

// 0x0019afc8: ZTriangleList::ClassInit (292 bytes)
void ZTriangleList::ClassInit() {
    Hide(true);
    if (m_lNrTriangles) {
        if (!m_pTriangles)
            ZDebugBreak();
        ZROOM *pRoom = m_pBaseGeom->GetOwnerRoom();
        if (pRoom)
            pRoom->m_rTriangleList = GetRef();
        for (uint32 i = 0; i != m_pTriangles->m_lNrDiffMaterials; i++)
            m_MaterialIdtoTextureId[i] = GetTextureIdFromMaterialName(m_pTriangles->m_Materials[i].m_MaterialDescName);
    }
    REF rRainLevel = CComRead(g_pEngineData->GetSceneCom(), "RainLevel");
    static_cast<ZOldDrawBase *>(g_pSysInterface->WindowFirst->GetDrawBase())->SetRainLevel(rRainLevel);
}

// 0x0019b0ec: ZTriangleList::Load2 (36 bytes)
void ZTriangleList::Load2() {
    ClassInit();
}

// 0x0019b110: __static_initialization_and_destruction_0 (340 bytes)

// 0x0019b264: global constructors keyed to ZTriangleList::DefaultDirection (28 bytes)

// 0x0019b280: global destructors keyed to ZTriangleList::DefaultDirection (28 bytes)

// 0x004428ac: ZTriangleList::GetProperties (12 bytes)
const ZPropertyInfo &ZTriangleList::GetProperties() const {
    return Info;
}

// 0x004428b8: ZTriangleList::GetObjectId (12 bytes)
TypeID ZTriangleList::GetObjectId() const {
    return m_Id;
}

// 0x004428c4: ZTriangleList::GetObjectIdAndMask (28 bytes)
void ZTriangleList::GetObjectIdAndMask(TypeID &id, TypeID &mask) const {
    id = m_Id;
    mask = m_Mask;
}

// 0x004428e0: ZTriangleList::GetOldClassInfo (12 bytes)
ZGEOMCLASSINFO *ZTriangleList::GetOldClassInfo() const {
    return &m_OldClassInfo;
}

template void ZGeomValidator<ZTriangleList>::SetTypeIDAndMask(TypeID, TypeID);

// 0x00442900: ZFactoryProducer<ZTriangleList>::Create (72 bytes)
template ZGEOM *ZFactoryProducer<ZTriangleList>::Create(ZGEOMCLASSINFO &);

template ZTriangleList *znew_placement<ZTriangleList, const char *, ZBaseGeom *>(void *, const char *, ZBaseGeom *);

