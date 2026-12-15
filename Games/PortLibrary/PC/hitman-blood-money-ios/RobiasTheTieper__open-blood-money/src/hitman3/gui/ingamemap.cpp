#include "engine/zstdlib/zhash.h"
#include "openblood/replaceable.h"
#include "engine/geomsextend/zfactoryproducer.h"
#include "engine/zwindows/winevent.h"
#include "hitman3/gui/ingamemap.h"
#include "engine/system/debugbreak.h"
#include "engine/system/sysinterface.h"
#include "engine/zstdlib/zmath.h"
#include "hitman3/levelcontrol/levelcontrolbase.h"
#include "engine/geomsextend/waterbox.h"
#include "engine/zwindows/winsys.h"
#include "engine/zwindows/zwindow.h"
#include "engine/zwindows/zbutton.h"
#include "engine/geomsbase/zprimitive.h"
#include "engine/fysix/fysix_vector.h"
#include "engine/zstdlib/zstring.h"
#include "engine/geomsbase/zroom.h"
#include "engine/zwindows/zlineobj.h"
#include "engine/enginedata/locale.h"
#include "engine/audio/sounddefowner.h"
#include "hitman3/gui/osdsound.h"
#include "hitman3/gui/gui.h"
#include "hitman3/gui/osd.h"
#include "engine/audio/soundengine/sound.h"
#include "engine/drawing/old/zdrawbuffer.h"
#include "engine/system/abs.h"
#include "engine/zwindows/zpanel.h"
#include "engine/zwindows/xmlinterface/system/menuelements.h"
#include "engine/zwindows/xmlinterface/system/xmlguisystem.h"
#include "engine/drawing/renderbase.h"
#include "hitman3/camera/hm3camera.h"
#include "engine/geomsbase/zgeom.h"
#include "engine/geomsbase/zcamera.h"
#include "engine/serializerlib/serializerstream.h"
#include "openblood/crt.h"
#include "engine/zstdlib/zscriptc_messages.h"

template <class Value>
inline ZIntHash<Value>::ZIntHash(uint32 lMinSize) : ZHash<int32, Value>(lMinSize) {}
static inline void SetXZ(float *v, const float x, const float z) {
    v[0] = x;
    v[2] = z;
}

enum EMapCommand {
    MAP_TOGGLE_LIST = 1,
    MAP_TOGGLE_LEGEND = 2,
    MAP_DISABLED_BUTTON = 3,
    MAP_CLOSE = 4,
    MAP_FIRST_GROUP = 101
};

static const uint32 MAP_GROUP_BUTTON_COUNT = 14;

static const uint32 MAP_TEXT_DRAWMODE =
    PRIMDRAWMODE_FORCE_NO_ZWRITE | PRIMDRAWMODE_NO_ZTEST | 0x10 | PRIMDRAWMODE_ADDITIVE;
static const uint32 MAP_ICON_SPRITE_DRAWMODE =
    PRIMDRAWMODE_NO_FOG | PRIMDRAWMODE_FORCE_NO_ZWRITE | PRIMDRAWMODE_NO_ZTEST | 0x10 | PRIMDRAWMODE_ADDITIVE;

uint32 Link_IngameMap = 0;
static ZSoundDllBase::EMode g_eAudio_OldListenerMode;
extern const char *IngameMap;
void ExchangeReftabWithData(ISerializerStream &stream, const bool bSaving, REFTAB *pReftab);
ZMessageResolver CMapObject::s_msgShowIcon("ShowMapIcon");
ZMessageResolver CMapObject::s_msgDeactivateIcon("DeactivateMapIcon");
TypeID CMapIconDraw::m_Id = 0;
TypeID CMapIconDraw::m_Mask = 0;
template ZGEOM *ZFactoryProducer<CMapIconDraw>::Create(ZGEOMCLASSINFO &);
ZFactoryProducer<CMapIconDraw> CMapIconDraw_Producer(0x200441,
    ZGEOMCLASSINFO("CMapIconDraw", sizeof(CMapIconDraw), 0, 0x200441, 0, "ZSTDOBJ",
        ZGeomValidator<CMapIconDraw>::SetTypeIDAndMask, &CMapIconDraw::m_Id, &CMapIconDraw::m_Mask));
ZGEOMCLASSINFO &CMapIconDraw::m_OldClassInfo = CMapIconDraw_Producer.m_Data;
ZROUTCLASSINFO ZGEOM_MapText_ClassInfo("ZGEOM_MapText", sizeof(CMapText), 0, "MapText", "ZGEOM", 0, 0, 0);
ZFactoryProducer<CMapText> CMapText_Producer("ZGEOM_MapText", ZGEOM_MapText_ClassInfo);
ZFactoryProducer<CMapText> CMapText_Producer2("MapText", ZGEOM_MapText_ClassInfo);
ZROUTCLASSINFO ZGROUP_MapGroup_ClassInfo("ZGROUP_MapGroup", sizeof(CMapGroup), 0, "MapGroup", "ZGROUP", 0, 0, 0);
ZFactoryProducer<CMapGroup> CMapGroup_Producer("ZGROUP_MapGroup", ZGROUP_MapGroup_ClassInfo);
ZFactoryProducer<CMapGroup> CMapGroup_Producer2("MapGroup", ZGROUP_MapGroup_ClassInfo);
ZROUTCLASSINFO ZWINDOW_IngameMap_ClassInfo("ZWINDOW_IngameMap", sizeof(CIngameMap), 0, "IngameMap", "ZWINDOW", 0, ZEventBase::ROUTCASE_Command, 0);
ZFactoryProducer<CIngameMap> CIngameMap_Producer("ZWINDOW_IngameMap", ZWINDOW_IngameMap_ClassInfo);
ZFactoryProducer<CIngameMap> CIngameMap_Producer2("IngameMap", ZWINDOW_IngameMap_ClassInfo);
ZROUTCLASSINFO ZGEOM_MapObject_ClassInfo("ZGEOM_MapObject", sizeof(CMapObject), 0, "MapObject", "ZGEOM", 0, 0, 0);
ZFactoryProducer<CMapObject> CMapObject_Producer("ZGEOM_MapObject", ZGEOM_MapObject_ClassInfo);
ZFactoryProducer<CMapObject> CMapObject_Producer2("MapObject", ZGEOM_MapObject_ClassInfo);

// 0x003a62cc: CMapGroup::Init2 (132 bytes)
void CMapGroup::Init2() {
    char szDebugText[128];
    strlen(m_szName.GetString());
    GetHM3GameData()->GetIngameMap()->AddMapGroup(
        m_pBaseGeom->GetRef(), m_szName.GetString(), m_rWorldGroup);
    m_pBaseGeom->Hide(true);
}

// 0x003a6350: CMapGroup::CopyData (8 bytes)
void CMapGroup::CopyData(ZEventBase *pSource) {}

// 0x003a6358: CMapObject::Init2 (120 bytes)
void CMapObject::Init2() {
    if (m_Instance.bVisible) {
        Show(true);
    }
    if (IsGeomType<ZBoxPrimitive>(m_pBaseGeom)) {
        m_pBaseGeom->Hide(true);
    }
}

// 0x003a63d0: CMapObject::Command (76 bytes)
int32 CMapObject::Command(ZMSG Msg, void *pData) {
    if (Msg == s_msgShowIcon) {
        Show(pData != 0);
    } else if (Msg == s_msgDeactivateIcon) {
        Show(false);
    }
    return 0;
}

// 0x003a641c: CMapObject::Show (96 bytes)
void CMapObject::Show(bool bShow) {
    CIngameMap *pMap = GetHM3GameData()->GetIngameMap();
    if (pMap) {
        m_Instance.bVisible = bShow;
        if (bShow) {
            pMap->AddIcon(&m_Instance, false);
        } else {
            pMap->RemoveIcon(&m_Instance);
        }
    }
}

// 0x003a647c: CMapObject::LoadSave (96 bytes)
void CMapObject::LoadSave(ISerializerStream &stream, const bool bSaving) {
    SIconInstance *instance = &m_Instance;
    ZToken token = stream.GetToken("IconInstance");
    stream.ExchangeRaw(token, instance, sizeof(*instance));
}

// 0x003a64dc: CMapText::LoadSave (96 bytes)
void CMapText::LoadSave(ISerializerStream &stream, const bool bSaving) {
    SMapText *instance = &m_Instance;
    ZToken token = stream.GetToken("IconInstance");
    stream.ExchangeRaw(token, instance, sizeof(*instance));
}

// 0x003a653c: CMapText::Init2 (120 bytes)
void CMapText::Init2() {
    if (m_Instance.bVisible) {
        Show(true);
    }
    if (IsGeomType<ZBoxPrimitive>(m_pBaseGeom)) {
        m_pBaseGeom->Hide(true);
    }
}

// 0x003a65b4: CMapText::Command (56 bytes)
int32 CMapText::Command(ZMSG Msg, void *pData) {
    if (Msg == CMapObject::s_msgShowIcon) {
        Show(pData != 0);
    }
    return 0;
}

// 0x003a65ec: CMapText::Show (88 bytes)
void CMapText::Show(bool bShow) {
    CIngameMap *pMap = GetHM3GameData()->GetIngameMap();
    if (pMap) {
        m_Instance.bVisible = bShow;
        if (bShow) {
            pMap->AddText(&m_Instance);
        } else {
            pMap->RemoveText(&m_Instance);
        }
    }
}

// 0x003a6644: CMapIconDraw::ClassInit (92 bytes)
void CMapIconDraw::ClassInit() {
    ZSTDOBJ::ClassInit();
    M33 mMatrix;
    mreset(mMatrix);
    V3 vPosition;
    vreset(vPosition);
    SetRootTM(mMatrix, vPosition);
    AllocIconSprites();
}

// 0x003a66a0: CMapIconDraw::GetTextObjects (12 bytes)
void CMapIconDraw::GetTextObjects(REFTAB32 &) {
    ZDebugBreak();
}

// 0x003a66ac: CMapIconDraw::SetTextObjects (264 bytes)
void CMapIconDraw::SetTextObjects(const REFTAB32 &text_objects) {
    if (&text_objects) {
        RefRun run;
        text_objects.RunInitNxtRef(&run);
        for (REF rText = text_objects.RunNxtRef(&run); run._RunPtr; rText = text_objects.RunNxtRef(&run)) {
            ZCHAROBJ *pTextObject = static_cast<ZCHAROBJ *>(ZGEOM::RefToPtr(rText));
            if (pTextObject) {
                if (IsGeomType<ZCHAROBJ>(pTextObject)) {
                    m_TextObjects.Add(pTextObject);
                    pTextObject->Hide(true);
                }
            }
        }
    }
}

// Sprite atlas definitions indexed by CMapObject::EIconType.
static const SIconDef s_aIconDefs[] = {
    { 1, 0, 31, 31, 0xffffffff, none, false, 3 },
    { 32, 0, 31, 31, 0xffffffff, none, false, 3 },
    { 32, 128, 47, 47, 0xff905000, scale, false, 2 },
    { 96, 0, 31, 31, 0xff21537e, none, false, 2 },
    { 128, 0, 31, 31, 0xff535353, jump, false, 3 },
    { 80, 72, 47, 47, 0xffffffff, none, true, 3 },
    { 64, 32, 63, 31, 0xffffffff, big, false, 0 },
    { 64, 64, 63, -31, 0xffffffff, big, false, 0 },
    { 160, 0, 63, 31, 0xff5060ff, none, false, 4 },
    { 63, 175, 63, 31, 0xfff2edab, small, false, 4 },
    { 144, 48, 63, 63, 0xff215321, none, true, 4 },
    { 144, 48, 63, 63, 0xff5b3d01, small, true, 2 },
    { 144, 48, 63, 63, 0xff1a2018, small, true, 3 },
    { 144, 48, 63, 63, 0xff5e1003, static_cast<EAnimMode>(scale | small), true, 4 },
    { 224, 0, 31, 31, 0xffff0000, none, false, 0 },
    { 0, 96, 31, 31, 0xff5b3d01, small, true, 3 },
    { 144, 128, 63, 63, 0xff5b3d01, small, false, 2 },
    { 144, 128, 63, 63, 0xff1a2018, small, false, 3 },
    { 144, 128, 63, 63, 0xff5e1003, small, false, 4 },
    { 0, 96, 31, 31, 0xff5b3d01, small, false, 3 },
    { 144, 48, 63, 63, 0xff1515f5, small, true, 2 },
    { 144, 128, 63, 63, 0xff1515f5, small, true, 2 },
    { 0, 189, 64, 35, 0xffffffff, big, false, 3 },
    { 144, 48, 63, 63, 0xffb8b8b8, small, true, 4 },
    { 224, 48, 31, 31, 0xffb8b8b8, small, true, 4 },
    { 96, 32, 32, 31, 0xff606060, small, false, 3 },
    { 63, 175, 63, 31, 0xfff2edab, small, false, 4 },
    { 223, 63, 31, 31, 0xffccc10f, small, false, 3 },
    { 144, 48, 63, 63, 0xff3a200e, static_cast<EAnimMode>(scale | small), true, 4 },
    { 144, 128, 63, 63, 0xff3a200e, small, false, 2 },
};

enum { MAP_ICON_TYPE_COUNT = sizeof(s_aIconDefs) / sizeof(s_aIconDefs[0]) };
typedef char check_map_icon_count[(MAP_ICON_TYPE_COUNT == CMapObject::DeadOptionalTarget + 1) ? 1 : -1];

// 0x003a67b4: CMapIconDraw::CreateUV (372 bytes)
void CMapIconDraw::CreateUV(SSpriteArrayElementRaw *pSprite, const float *m0, uint32 iIconIndex) {
    M33 mHeading;
    V3 vForward;
    float mRotation[4];

    vForward[0] = m0[0];
    vForward[1] = 0;
    vForward[2] = m0[2];
    vnorm(vForward);
    createmat(mHeading, vForward, 0);

    mRotation[0] = mHeading[6];
    mRotation[1] = mHeading[8];
    mRotation[2] = mHeading[0];
    mRotation[3] = mHeading[2];

    const SIconDef &Icon = s_aIconDefs[iIconIndex];
    // Rotate around the center of the sprite in the 256 x 256 atlas.
    const float atlasSize = 256.0f;
    float origin[2];
    float halfSize[2];
    halfSize[0] = Icon.w / (2.0f * atlasSize);
    halfSize[1] = Icon.h / (2.0f * atlasSize);
    origin[0] = Icon.u / atlasSize;
    origin[1] = Icon.v / atlasSize;
    const float corners[8] = {
        -halfSize[0], halfSize[1], halfSize[0], halfSize[1], halfSize[0], -halfSize[1], -halfSize[0], -halfSize[1]
    };

    for (int32 i = 0; i < 4; i++) {
        v2mmul(pSprite->uv + i * 2, &corners[i * 2], mRotation);
        v2add(pSprite->uv + i * 2, halfSize);
        v2add(pSprite->uv + i * 2, origin);
    }
}

// 0x003a6928: CMapIconDraw::AllocIconSprites (228 bytes)
void CMapIconDraw::AllocIconSprites() {
    m_pPrims = g_pRenderDll->m_pPrimControl->AllocPrimList(MAP_ICON_TYPE_COUNT);
    const SPrims *pPrim =
        static_cast<const SPrims *>(g_pRenderDll->m_pPrimControl->GetPrimData(PrimHandle()));
    uint32 lTextureId = pPrim->lTextureId;
    for (int32 i = 0; i < MAP_ICON_TYPE_COUNT; i++) {
        m_pPrims[i] = g_pRenderDll->m_pPrimControl->CreateSpriteArray(
            lTextureId, MAP_ICON_SPRITE_DRAWMODE, SPRITETYPE_ARRAY_RAW, false);
    }
    m_pSpriteArrays = g_pRenderDll->m_pPrimControl->AllocSpriteArrays(MAP_ICON_TYPE_COUNT);
    m_pSprites = g_pRenderDll->m_pPrimControl->AllocSpriteArrayRaw(0x100);
}

// 0x003a6a0c: CMapIconDraw::LoadSave (704 bytes)
void CMapIconDraw::LoadSave(ISerializerStream &stream, const bool bSaving) {
    ZGEOM::LoadSave(stream, bSaving);
    stream.ExchangeRaw("Icons", &m_Icons, sizeof(m_Icons));
    stream.ExchangeRaw("Texts", &m_Texts, sizeof(m_Texts));
    int numtextobjects;
    if (bSaving) {
        numtextobjects = m_TextObjects.Count();
    }
    stream.Exchange("numtextobjects", numtextobjects);
    if (bSaving) {
        for (int i = 0; i < numtextobjects; i++) {
            REF ref = m_TextObjects[i]->GetRef();
            stream.Exchange("textob", ref);
            char *pText = const_cast<char *>(m_TextObjects[i]->GetText());
            int istrlen = pText ? strlen(pText) : 0;
            stream.Exchange("strlen", istrlen);
            if (istrlen) {
                stream.ExchangeRaw("charstr", pText, istrlen);
            }
        }
    } else {
        m_TextObjects.Clear();
        for (int i = 0; i < numtextobjects; i++) {
            REF ref;
            stream.Exchange("textob", ref);
            m_TextObjects.Add(static_cast<ZCHAROBJ *>(ZGEOM::RefToPtr(ref)));
            int istrlen;
            stream.Exchange("strlen", istrlen);
            if (istrlen) {
                char buffer[512];
                stream.ExchangeRaw("charstr", buffer, istrlen);
                buffer[istrlen] = 0;
                m_TextObjects[i]->SetText(buffer);
            } else {
                m_TextObjects[i]->SetText(0);
            }
        }
    }
}

// 0x003a6ccc: CMapIconDraw::CalcCenSize (112 bytes)
void CMapIconDraw::CalcCenSize() {
    V3 vCenter;
    vreset(vCenter);
    SetCen(vCenter);
    vCenter[2] = vCenter[1] = vCenter[0] = 30000.0f;
    SetSize(vCenter);
    SetRadius(vlen(vCenter));
}

// 0x003a6d3c: CMapIconDraw::AddIcon (156 bytes)
CMapIconDraw::SIconInfo *CMapIconDraw::AddIcon(uint32 iIcon, REF rBaseGeom) {
    SIconInfo sIcon;
    sIcon.m_rBaseGeom = rBaseGeom;
    sIcon.m_iIcon = iIcon;
    uint32 index = m_Icons.Add(sIcon);
    return &m_Icons[index];
}

// 0x003a6dd8: CMapIconDraw::AddText (264 bytes)
void CMapIconDraw::AddText(const SMapText *pText) {
    ZStackArray<32, SMapText> &texts = m_Texts;
    texts.Add(*pText);
    ZCHAROBJ *pCharObj = m_TextObjects[texts.m_lNrEntries - 1];
    pCharObj->SetDrawMode(MAP_TEXT_DRAWMODE, -1);
    if (pText->szText[0] == '%') {
        pCharObj->SetText(pText->szText + 1);
    } else {
        pCharObj->SetTextId("", pText->szText);
    }
}

// 0x003a6ee0: CMapIconDraw::Clear (12 bytes)
void CMapIconDraw::Clear() {
    m_Icons.Clear();
    m_Texts.Clear();
}

// 0x003a6eec: CMapIconDraw::DrawBufferViewUpdate (40 bytes)
bool CMapIconDraw::DrawBufferViewUpdate(ZDrawBuffer *pDrawBuffer, ZCameraSpace *pCameraSpace) {
    Draw(pDrawBuffer, pCameraSpace);
    return false;
}

// 0x003a6f14: CMapIconDraw::GetAnimTime (176 bytes)
float CMapIconDraw::GetAnimTime(float fMin, float fMax, float fFreq) {
    float fPhase = fast_mod(g_pSysInterface->FrameTime, fFreq);
    float fWave = fast_sin(fPhase * (6.2831855f / fFreq));
    return (fWave + 1.0f) * (fMax - fMin) * 0.5f + fMin;
}

// 0x003a6fc4: CMapIconDraw::CalcAnimValues (608 bytes)
void CMapIconDraw::CalcAnimValues(const EAnimMode eFlags, float *pScale, float *pOffset, uint32 *pColor) {
    if (eFlags & scale) {
        *pScale *= GetAnimTime(0.75f, 1.25f, 0.6f);
    }
    if (eFlags & big) {
        *pScale *= 1.5f;
    }
    if (eFlags & small) {
        *pScale *= 0.75f;
    }
    if (eFlags & jump) {
        *pOffset += GetAnimTime(0.0f, m_fScale * 10.0f, 0.7f);
    }
    if (eFlags & alpha) {
        uint8 iAlpha = static_cast<int32>(GetAnimTime(25.0f, 255.0f, 1.0f));
        *pColor = ((iAlpha & 0xfc) << 22) | (*pColor & 0xffffff);
    }
    if (eFlags & saturation) {
        float fSatn = GetAnimTime(0.0f, 1.0f, 2.1f);
        uint32 iInv = ~*pColor;
        int32 ir = static_cast<int32>(fSatn * (iInv & 0xff0000));
        int32 ig = static_cast<int32>(fSatn * (iInv & 0xff00));
        int32 ib = static_cast<int32>(fSatn * (iInv & 0xff));
        iInv = (ir & 0xff0000) | (ig & 0xff00) | (ib & 0xff);
        *pColor += iInv;
    }
}

// 0x003a7224: CMapIconDraw::DrawIcons (1172 bytes)
void CMapIconDraw::DrawIcons(ZDrawBuffer *pDrawBuffer, ZCameraSpace *pCameraSpace) {
    uint32 countsByType[MAP_ICON_TYPE_COUNT];
    V3 c0;
    uint32 i;
    memset(countsByType, 0, sizeof(countsByType));
    for (i = 0; i < m_Icons.Count(); i++) {
        countsByType[m_Icons[i].m_iIcon]++;
    }
    vreset(c0);
    SSpriteArrayElementRaw *pSprite = m_pSprites;
    for (i = 0; i < MAP_ICON_TYPE_COUNT; i++) {
        if (countsByType[i] == 0) {
            continue;
        }
        M33 mIdentity;
        V3 vOrigin;
        m_pSpriteArrays[i].pSpritesRaw = pSprite;
        const SIconDef &Icon = s_aIconDefs[i];
        float fScale = m_fScale * 40.0f;
        float fOffset = 0.0f;
        uint32 iColor = Icon.iColor;
        CalcAnimValues(Icon.eAnimMode, &fScale, &fOffset, &iColor);
        g_pRenderDll->m_pPrimControl->ColorUTOIU(&iColor, &iColor);
        mreset(mIdentity);
        vreset(vOrigin);
        uint32 iNumSprites = 0;
        uint32 iconIndex = 0;
        for (; iconIndex < m_Icons.Count(); iconIndex++) {
            SIconInfo &Info = m_Icons[iconIndex];
            if (Info.m_iIcon != i) {
                continue;
            }
            ZGEOM *pGeom = ZGEOM::RefToPtr(Info.m_rBaseGeom);
            M33 mIcon;
            V3 vPosition;
            if (Icon.bRotate) {
                pGeom->GetRootTM(mIcon, vPosition);
                mpul(Info.m_sLastPos.mPos, Info.m_sLastPos.mPos, mIcon,
                    g_pSysInterface->DeltaFrameTime * 2.0f);
                mcpy(mIcon, Info.m_sLastPos.mPos);
                vneg(mIcon + 6);
                vneg(mIcon);
            } else {
                vreset(vPosition);
                pGeom->GetRootPoint(vPosition);
                mreset(mIcon);
                v3copy(Info.m_sLastPos.mPos, mIcon);
            }
            vpul(Info.m_sLastPos.vPos, Info.m_sLastPos.vPos, vPosition,
                g_pSysInterface->DeltaFrameTime * 2.0f);
            v3copy(vPosition, Info.m_sLastPos.vPos);
            CreateUV(pSprite, mIcon, i);
            const float aVertices[12] = { 0.0f, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f,
                1.0f, 1.0f, 0.0f, 0.0f, 1.0f, 0.0f };
            for (int32 v = 0; v < 12; v++) {
                pSprite->vertex[0][v] = aVertices[v];
            }
            pSprite->fScale[1] = fScale * ZAbs(static_cast<float>(Icon.h)) / static_cast<float>(Icon.w);
            pSprite->fScale[0] = fScale;
            vPosition[0] -= fScale * 0.5f;
            vPosition[2] -= fScale * 0.5f;
            vPosition[2] += fOffset;
            pCameraSpace->TransformInversMatPos(mIcon, vPosition);
            V2 v2dPos;
            pCameraSpace->Proj2D(v2dPos, vPosition);
            if (ZAbs(v2dPos[0]) > 0.6f || ZAbs(v2dPos[1]) > 0.6f) {
                continue;
            }
            v3copy(pSprite->p, vPosition);
            pSprite->lColor[0] = iColor;
            pSprite->lColor[1] = iColor;
            pSprite->lColor[2] = iColor;
            pSprite->lColor[3] = iColor;
            pSprite++;
            iNumSprites++;
        }
        m_pSpriteArrays[i].lNumSprites = iNumSprites;
        if (iNumSprites != 0) {
            pDrawBuffer->DrawSpriteArray(m_pPrims[i], &m_pSpriteArrays[i], mIdentity, vOrigin, 8, true, 0);
        }
    }
}

// 0x003a76b8: CMapIconDraw::DrawText (624 bytes)
OBM_FN void CMapIconDraw::DrawText(ZDrawBuffer *pDrawBuffer, ZCameraSpace *pCameraSpace) {
    V3 c0;
    M33 m1;
    V3 p1;
    vreset(c0);
    for (uint32 i = 0; i < m_Texts.Count(); i++) {
        ZCHAROBJ *pCharObj = m_TextObjects[i];
        SMapText *pText = &m_Texts[i];
        ZGEOM *pGeom = ZGEOM::RefToPtr(pText->rGeomObj);
        const float *vTextSize = pCharObj->m_pBaseGeom->m_vSize;
        if (pText->bRotate) {
            pGeom->GetRootTM(m1, p1);
        } else {
            vreset(p1);
            pGeom->GetRootPoint(p1);
            mreset(m1);
        }
        float fScale = m_fScale * pText->fSize;
        float fOffset = 0.0f;
        uint32 iColor = pText->iColor | 0xff000000;
        switch (pText->iAlignment) {
        case center:
            p1[0] -= vTextSize[0] * fScale;
            break;
        case left:
            break;
        case right:
            p1[0] -= 2.0f * vTextSize[0] * fScale;
            break;
        case top:
            p1[1] += vTextSize[1] * fScale;
            break;
        case bottom:
            p1[1] -= vTextSize[1] * fScale;
            break;
        case left_legend:
            p1[0] += 32.0f;
            break;
        }
        CalcAnimValues(pText->eAnimMode, &fScale, &fOffset, &iColor);
        p1[2] += fOffset;
        pCameraSpace->TransformInversMatPos(m1, p1);
        mreset(m1);
        static_cast<ZWINOBJ *>(pCharObj)->SetColor(iColor, true);
        vscalar(m1 + 6, fScale);
        vscalar(m1 + 3, fScale);
        vscalar(m1, fScale);
        pCharObj->DrawRaw(pDrawBuffer, m1, p1, c0, 10000.0f);
    }
}

// 0x003a7928: CMapIconDraw::Draw (72 bytes)
void CMapIconDraw::Draw(ZDrawBuffer *pDrawBuffer, ZCameraSpace *pCameraSpace) {
    DrawIcons(pDrawBuffer, pCameraSpace);
    DrawText(pDrawBuffer, pCameraSpace);
}

// 0x003a7970: CIngameMap::CIngameMap (388 bytes)
CIngameMap::CIngameMap()
    : m_ahLegend("MapLegend"),
      m_ahSelect("MapSelect"),
      m_ahCamLeft("MapCameraLeft"),
      m_ahCamRight("MapCameraRight"),
      m_ahCamUp("MapCameraUp"),
      m_ahCamDown("MapCameraDown"),
      m_ahMoveUp("MapMoveUp"),
      m_ahMoveDown("MapMoveDown"),
      m_ahPrev("MapPrev"),
      m_ahNext("MapNext"),
      m_ahMenu("Menu"),
      m_ahMap("Map"),
      m_rtGroups(8, 4),
      m_iCurrentMapIndexOffset(0),
      m_rtIcons(0x100, 3),
      m_rtTexts(0x40, 0x26),
      m_bZoom_Pressed(false),
      m_bPan_Pressed(false),
      m_sound_Moving(0),
      m_lRemMaxFrameInterval(0),
      m_pCurrentMap(0),
      m_rTmpMapGroup(0),
      m_rTmpWorldGroup(0) {
    m_pCurSniperOverlay = 0;
    m_bShowingLegend = false;
    m_bCrossHack = false;
    m_fCurrentScale = 8000.0f;
    g_eAudio_OldListenerMode = ZSoundDllBase::CAMERA_POS_CAMERA_ORIENTATION_PLAYER_VOLUME;
    if (g_pGameData) {
        GetHM3GameData()->SetIngameMap(this);
    }
}

// 0x003a7af4: CIngameMap::~CIngameMap (192 bytes)
CIngameMap::~CIngameMap() {}

const char *IngameMap =
    "IngameMap={MapLegend=tap(gc,square);MapSelect=tap(gc,cross);"
    "MapCameraRight=ana(gc,leftx);MapCameraDown=ana(gc,righty);"
    "MapMoveUp=holddown(kb,w);MapMoveDown=holddown(kb,s);"
    "MapPrev=tap(ms,wheelup);MapNext=tap(ms,wheeldown);};";

// 0x003a7c84: CIngameMap::PostInit (52 bytes)
void CIngameMap::PostInit() {
    Action::instance->AddBindings(IngameMap);
}

// 0x003a7cb8: CIngameMap::GetLegendGroup (12 bytes)
void CIngameMap::GetLegendGroup(REF &) {
    ZDebugBreak();
}

// 0x003a7cc4: CIngameMap::SetLegendGroup (264 bytes)
void CIngameMap::SetLegendGroup(const REF &legend_group) {
    m_pLegendGroup = reinterpret_cast<SMapGroup *>(m_rtGroups.Add(0) - 1);
    ZGROUP *pLegends = static_cast<ZGROUP *>(ZGEOM::RefToPtr(legend_group));
    ZGEOM *pLegend = 0;
    if (pLegends) {
        int32 iDiff = GetHM3GameData()->GetDifficulty() + 1;
        // Only difficulties 3 and 4 have their own icon set; the rest share Icons_Diff1.
        if (iDiff != 3) {
            if (iDiff < 4) {
                pLegend = pLegends->FindGeom("Icons_Diff1", 0);
            } else if (iDiff == 4) {
                pLegend = pLegends->FindGeom("Icons_Diff4", 0);
            } else {
                pLegend = pLegends->FindGeom("Icons_Diff1", 0);
            }
        } else {
            pLegend = pLegends->FindGeom("Icons_Diff3", 0);
        }
        if (!pLegend) {
            pLegend = pLegends;
        }
    }
    if (pLegend) {
        m_pLegendGroup->rMapGroup = pLegend->GetRef();
        m_pLegendGroup->szName = "AllLevels/Map/Legend";
        m_pLegendGroup->iIndex = -1;
        m_pLegendGroup->rWorldGroup = 0;
    } else {
        m_pLegendGroup->rMapGroup = 0;
    }
}

// 0x003a7dcc: CIngameMap::PostLoad (228 bytes)
bool CIngameMap::PostLoad(ISerializerStream &stream) {
    bool loaded = ZEventBase::PostLoad(stream);
    m_rReferenceMap = 0;
    m_bMouseInside = false;
    ZGEOM *pZoomCursor = ZGEOM::RefToPtr(m_rZoomCursor);
    if (pZoomCursor) {
        pZoomCursor->CreateExData();
        pZoomCursor->pExData->_lControl |= EXGEOM_MovingObject;
    }
    ZGEOM *pPanCursor = ZGEOM::RefToPtr(m_rPanCursor);
    if (pPanCursor) {
        pPanCursor->CreateExData();
        pPanCursor->pExData->_lControl |= EXGEOM_MovingObject;
    }
    ZGEOM *pSelectionList = ZGEOM::RefToPtr(m_rSelectionList);
    if (pSelectionList) {
        pSelectionList->Hide(true);
    }
    m_rHintObject = 0;
    m_fHintTimeout = 0;
    return loaded;
}

// 0x003a7eb0: CIngameMap::CopyData (8 bytes)
void CIngameMap::CopyData(ZEventBase *pSource) {}

// 0x003a7eb8: CIngameMap::End (8 bytes)
void CIngameMap::End() {}

// 0x003a7ec0: CIngameMap::Init2 (356 bytes)
void CIngameMap::Init2() {
    m_v2MousePosition[0] = 0.0f;
    m_v2MousePosition[1] = 0.0f;
    static_cast<ZGROUP *>(ZGEOM::RefToPtr(m_rBackgroundGroup))->m_lGroupCon |= GROUP_CONTROL_NO_RECURSION;
    static_cast<ZGROUP *>(ZGEOM::RefToPtr(m_rOverlayGroup))->m_lGroupCon |= GROUP_CONTROL_NO_RECURSION;
    HideAll();
    InitMapButtons();
    ZGEOM *pZoomBox = ZGEOM::RefToPtr(m_rZoomBox);
    pZoomBox->Hide(true);
    pZoomBox->SetMoving(true);
    m_v2SubScale[0] = 1.0f;
    m_v2SubScale[1] = 1.0f;
    ScaleSubs();
    m_pDraw = static_cast<CMapIconDraw *>(
        ZGEOM::RefToPtr(CComRead(g_pEngineData->GetSceneCom(), "rmapicondraw")));
    V3 vPosition;
    vreset(vPosition);
    M33 mMatrix;
    mreset(mMatrix);
    m_pDraw->SetMatPos(mMatrix, vPosition);
    if (m_pDraw) {
        m_pDraw->CreateExData();
        m_pDraw->pExData->_lControl |= EXGEOM_MovingObject;
    }
}

// 0x003a8024: CIngameMap::ScaleSubs (1380 bytes)
void CIngameMap::ScaleSubs() {
    float fScaleX = m_v2SubScale[0];
    float fScaleY = m_v2SubScale[1];
    m_v2SubScale[0] = g_pSysInterface->m_lResolution[0] / 640.0f;
    m_v2SubScale[1] = g_pSysInterface->m_lResolution[1] / 448.0f;
    fScaleX = m_v2SubScale[0] / fScaleX;
    fScaleY = m_v2SubScale[1] / fScaleY;
    ZBaseGeom *pBaseGeom = m_pBaseGeom->m_pBaseGeom;
    while (pBaseGeom) {
        if (IsGeomType<ZWINGROUP>(pBaseGeom) && !stristr(BaseGeomName(pBaseGeom), "NOMOVE")) {
            V3 p0;
            pBaseGeom->GetPos(p0);
            p0[0] = FFloor(p0[0] * fScaleX);
            p0[1] = FFloor(p0[1] * fScaleY);
            if (IsGeomType<ZCONTROL>(pBaseGeom)) {
                switch (static_cast<ZCONTROL *>(pBaseGeom->m_pExtraGeom)->GetControlId()) {
                case MAP_TOGGLE_LIST:
                case MAP_TOGGLE_LEGEND:
                case MAP_CLOSE:
                    p0[1] = static_cast<float>(g_pSysInterface->m_lResolution[1] - 36);
                    break;
                }
            }
            pBaseGeom->SetPos(p0);
        }
        m_pBaseGeom->RecurGetNext(const_cast<const ZBaseGeom **>(&pBaseGeom));
    }
    uint32 ix = g_pSysInterface->m_lResolution[0];
    uint32 iy = g_pSysInterface->m_lResolution[1];
    ZFRAME *p1 = static_cast<ZFRAME *>(static_cast<ZGROUP *>(m_pBaseGeom)->FindGeom("BackLight", 0));
    ZFRAME *p2 = static_cast<ZFRAME *>(static_cast<ZGROUP *>(m_pBaseGeom)->FindGeom("Border", 0));
    ZGEOM *p3 = static_cast<ZGROUP *>(m_pBaseGeom)->FindGeom("MapSelectionList", 0);
    if (p1 && p2) {
        p1->SetSize(ix - 60, 0);
        p2->SetSize(ix - 60, 0);
        p1->SetPos(0.0f, static_cast<float>(iy - 48), 0.0f);
        p2->SetPos(0.0f, static_cast<float>(iy - 48), 0.0f);
    }
    if (p3) {
        V3 p0;
        p3->GetPos(p0);
        p0[1] = static_cast<float>(g_pSysInterface->m_lResolution[1] - 448);
        p3->SetPos(p0);
    }
    ZWINGROUP *pCompass = static_cast<ZWINGROUP *>(ZGEOM::RefToPtr(m_rCompass));
    if (pCompass && IsGeomType<ZWINGROUP>(pCompass)) {
        V2 vTopRight;
        vTopRight[0] = FCeil(g_pSysInterface->m_lResolution[0] * 0.89f);
        vTopRight[1] = FCeil(g_pSysInterface->m_lResolution[1] * 0.18f);
        V3 p0;
        zmath::vset(p0, vTopRight[0] - 44.0f, vTopRight[1] + 44.0f);
        pCompass->SetPos(p0);
    }
}

// 0x003a8588: CIngameMap::InitZoomPanLimits (620 bytes)
void CIngameMap::InitZoomPanLimits() {
    V3 vMin;
    V3 vMax;
    zmath::vset(vMin, 1.0e38f, 1.0e38f, 1.0e38f);
    zmath::vset(vMax, -1.0e38f, -1.0e38f, -1.0e38f);
    // EE GCC emits the null check and virtual calls for these embedded table walks.
    RefRun RRun;
    if (&m_rtGroups) {
        (&m_rtGroups)->RunInitNxtRef(&RRun);
        for (REF *r = (&m_rtGroups)->RunNxtRefPtr(&RRun); r;
            r = (&m_rtGroups)->RunNxtRefPtr(&RRun)) {
            SMapGroup *pMapGroup = reinterpret_cast<SMapGroup *>(r);
            ZGEOM *pMap = ZGEOM::RefToPtr(pMapGroup->rMapGroup);
            if (!pMap) {
                (&m_rtGroups)->RunDelRef(&RRun);
            } else {
                M33 m0;
                V3 vCen;
                V3 vSize;
                V3 v0;
                V3 v1;
                pMap->GetMat(m0);
                pMap->SetMat(m0);
                pMap->GetCen(vCen);
                pMap->GetSize(vSize);
                pMap->GetRootPoint(vCen);
                pMap->GetRootVect(vSize);
                vadd(v0, vCen, vSize);
                vsub(v1, vCen, vSize);
                vmax(vMax, v0);
                vmin(vMin, v1);
            }
        }
    }
    m_vZoomPanMin[0] = vMin[0];
    m_vZoomPanMin[2] = vMin[2];
    m_vZoomPanMin[1] = 4000.0f;
    float fLengthX = vMax[0] - vMin[0];
    float fLengthZ = vMax[2] - vMin[2];
    m_vZoomPanMax[0] = fLengthX + vMin[0];
    m_vZoomPanMax[2] = fLengthZ + vMin[2];
    m_vZoomPanMax[1] = fLengthX;
    if (fLengthZ > m_vZoomPanMax[1]) {
        m_vZoomPanMax[1] = fLengthZ;
    }
    if (fLengthX > m_vZoomPanMax[1]) {
        m_vZoomPanMax[1] = fLengthX;
    }
    if (m_vZoomPanMax[1] < 8000.0f) {
        m_vZoomPanMax[1] = 8000.0f;
    }
    static_cast<ZCAMERA *>(ZGEOM::RefToPtr(m_rMapCamera))->SetFar(m_vZoomPanMax[1] * 32.0f);
    static_cast<ZCAMERA *>(ZGEOM::RefToPtr(m_rIconCamera))->SetFar(m_vZoomPanMax[1] * 32.0f);
}

// 0x003a87f4: CIngameMap::HideAll (428 bytes)
void CIngameMap::HideAll() {
    ZGEOM *pGeom = ZGEOM::RefToPtr(m_rZoomCursor);
    if (pGeom) {
        pGeom->Hide(true);
    }
    pGeom = ZGEOM::RefToPtr(m_rPanCursor);
    if (pGeom) {
        pGeom->Hide(true);
    }
    pGeom = ZGEOM::RefToPtr(m_rZoomBox);
    if (pGeom) {
        pGeom->Hide(true);
        pGeom->GetMat(m_mBoxMat);
    } else {
        mreset(m_mBoxMat);
    }
    if (pGeom) {
        m_pBaseGeom->Hide(true);
    }
    RefRun runGroups;
    if (&m_rtGroups) {
        (&m_rtGroups)->RunInitNxtRef(&runGroups);
        for (REF *r = (&m_rtGroups)->RunNxtRefPtr(&runGroups); r;
            r = (&m_rtGroups)->RunNxtRefPtr(&runGroups)) {
            SMapGroup *pMapGroup = reinterpret_cast<SMapGroup *>(r);
            ZGEOM *pMap = ZGEOM::RefToPtr(pMapGroup->rMapGroup);
            if (!pMap) {
                (&m_rtGroups)->RunDelRef(&runGroups);
            } else {
                pMap->Hide(true);
            }
        }
    }
    RefRun runButtons;
    if (&m_rtButtons) {
        (&m_rtButtons)->RunInitNxtRef(&runButtons);
        for (REF *r = (&m_rtButtons)->RunNxtRefPtr(&runButtons); r;
            r = (&m_rtButtons)->RunNxtRefPtr(&runButtons)) {
            ZGEOM *pButton = ZGEOM::RefToPtr(*r);
            pButton->Hide(true);
        }
    }
}

// 0x003a89a0: CIngameMap::LoadSave (12 bytes)
void CIngameMap::LoadSave(ISerializerStream &, const bool) {
    ZDebugBreak();
}

// 0x003a89ac: ExchangeReftabWithData (460 bytes)
void ExchangeReftabWithData(ISerializerStream &stream, const bool bSaving, REFTAB *pReftab) {
    if (bSaving) {
        int32 iSize = pReftab->GetEleSize() * 4;
        int32 iCount = pReftab->Count();
        stream.Exchange("Size", iSize);
        stream.Exchange("Count", iCount);
        RefRun run;
        pReftab->RunInitNxtRef(&run);
        for (REF *p = pReftab->RunNxtRefPtr(&run); p; p = pReftab->RunNxtRefPtr(&run)) {
            int32 iBytes = iSize;
            stream.ExchangeRaw(stream.GetToken("Data"), p, iBytes);
        }
    } else {
        int32 iSize;
        int32 iCount;
        char szBfr[256];
        stream.Exchange("Size", iSize);
        stream.Exchange("Count", iCount);
        pReftab->Clear();
        for (int32 i = 0; i < iCount; i++) {
            int32 iBytes = iSize;
            stream.ExchangeRaw(stream.GetToken("Data"), szBfr, iBytes);
            memcpy(pReftab->Add(0) - 1, szBfr, iSize);
        }
    }
}

// 0x003a8b78: CIngameMap::LoadSaveSelfOnly (232 bytes)
void CIngameMap::LoadSaveSelfOnly(ISerializerStream &stream, bool bSaving) {
    ExchangeReftabWithData(stream, bSaving, &m_rtIcons);
    ExchangeReftabWithData(stream, bSaving, &m_rtTexts);
    if (bSaving) {
        if (m_pCurrentMap) {
            stream.Exchange("rMapGroup", m_pCurrentMap->rMapGroup);
            stream.Exchange("rWorldGroup", m_pCurrentMap->rWorldGroup);
        } else {
            uint32 rEmpty = 0;
            stream.Exchange("rMapGroup", rEmpty);
            stream.Exchange("rWorldGroup", rEmpty);
        }
    } else {
        stream.Exchange("rMapGroup", m_rTmpMapGroup);
        stream.Exchange("rWorldGroup", m_rTmpWorldGroup);
        ReassignCurrentMapAfterLoad();
    }
}

// 0x003a8c60: CIngameMap::ReassignCurrentMapAfterLoad (184 bytes)
void CIngameMap::ReassignCurrentMapAfterLoad() {
    if (m_rTmpMapGroup) {
        if (m_rTmpWorldGroup) {
            InitZoomPanLimits();
            if (&m_rtGroups) {
                RefRun run;
                (&m_rtGroups)->RunInitNxtRef(&run);
                for (REF *pRef = (&m_rtGroups)->RunNxtRefPtr(&run); pRef; pRef = (&m_rtGroups)->RunNxtRefPtr(&run)) {
                    SMapGroup *pGroup = reinterpret_cast<SMapGroup *>(pRef);
                    if (pGroup->rMapGroup == m_rTmpMapGroup && pGroup->rWorldGroup == m_rTmpWorldGroup) {
                        SetCurrentMap(pGroup, false);
                        m_rTmpWorldGroup = 0;
                        m_rTmpMapGroup = 0;
                        break;
                    }
                }
            }
        }
    }
}

// 0x003a8d18: CIngameMap::FrameUpdate (704 bytes)
OBM_FN void CIngameMap::FrameUpdate() {
    if (m_ahMenu.Digital()) {
        CloseMapList();
        GetSystem()->PopWindow();
        return;
    }
    if (m_ahMap.Digital()) {
        GetSystem()->PopWindow();
        return;
    }
    if (g_pSysInterface->m_bUseGameController) {
        ShowMouse(false);
        ZGEOM *pCursor1 = ZGEOM::RefToPtr(m_rPanCursor);
        ZGEOM *pCursor2 = ZGEOM::RefToPtr(m_rZoomCursor);
        pCursor1->Hide(true);
        pCursor2->Hide(true);
        if (!m_bShowingLegend) {
            const float fMul = m_fCurrentScale / 30.0f;
            float fYDelta = (m_ahCamUp.Analog() - m_ahCamDown.Analog()) * fMul;
            float fXDelta = (m_ahCamRight.Analog() - m_ahCamLeft.Analog()) * fMul;
            float fZDelta = (m_ahMoveUp.Analog() - m_ahMoveDown.Analog()) * fMul;
            UpdateMapPosition(m_v2MapPosition[0] + fXDelta, m_v2MapPosition[1] + fYDelta,
                m_fCurrentScale - fZDelta, true);
            m_fScalePul = 0.99999f;
        }
        if (m_ahLegend.Digital()) {
            OnCommand(MAP_TOGGLE_LEGEND);
        } else if (m_ahSelect.Digital() && !m_bCrossHack) {
            if (!m_bMapListOpen) {
                OpenMapList();
                m_bCrossHack = true;
            }
        } else {
            m_bCrossHack = false;
        }
    }
    if (!m_bShowingLegend && !m_bMouseMoving && !m_bMapListOpen && m_iCurrentMapIndexOffset != 0) {
        int32 iCurrentIndex = m_pCurrentMap->iIndex;
        bool bChange = false;
        if (m_ahPrev.Digital()) {
            --iCurrentIndex;
            bChange = true;
        } else if (m_ahNext.Digital()) {
            ++iCurrentIndex;
            bChange = true;
        }
        if (bChange) {
            int32 iCommand = (iCurrentIndex + m_iCurrentMapIndexOffset) % m_iCurrentMapIndexOffset;
            m_bCrossHack = false;
            OnCommand(iCommand + MAP_FIRST_GROUP);
        }
    }
    PositionUpdate();
}

// 0x003a8fd8: CIngameMap::ShowMouse (168 bytes)
void CIngameMap::ShowMouse(bool bShow) {
    GetSystem()->SetShowMouse(true);
    ZCAMERA *pMouseCam = static_cast<ZCAMERA *>(ZGEOM::RefToPtr(CComRead(g_pEngineData->GetSceneCom(), "Mousecam")));
    if (pMouseCam) {
        if (bShow) {
            pMouseCam->ActivateCam();
        } else {
            pMouseCam->DeactivateCam();
        }
    }
}

// 0x003a9080: CIngameMap::PositionUpdate (628 bytes)
void CIngameMap::PositionUpdate() {
    float fScale = m_fCurrentScale * 8.0f;
    if (m_fScalePul != 1.0f) {
        V3 p0;
        V3 p1;
        V3 p2;
        M33 m0;
        ZCAMERA *pCam = static_cast<ZCAMERA *>(ZGEOM::RefToPtr(m_rMapCamera));
        pCam->GetRootTM(m0, p0);
        p1[1] = fScale;
        SetXZ(p1, m_v2MapPosition[0], m_v2MapPosition[1]);
        m_fScalePul += g_pSysInterface->m_fActualTimeDelta * 3.0f;
        ZGEOM *pZoomBox = ZGEOM::RefToPtr(m_rZoomBox);
        if (m_fScalePul > 1.0f || vdist(p0, p1) < 1.0f) {
            m_fScalePul = 1.0f;
            pZoomBox->Hide(true);
        }
        vpul(p2, m_vOldCamPos, p1, m_fScalePul);
        fScale = p2[1];
        pCam->SetRootTM(m0, p2);
        static_cast<ZCAMERA *>(ZGEOM::RefToPtr(m_rIconCamera))->SetRootTM(m0, p2);
        if (m_rReferenceMap) {
            static_cast<ZCAMERA *>(ZGEOM::RefToPtr(m_rReferenceCamera))->SetRootTM(m0, p2);
        }
        vsetzero(p1);
        vpul(p2, m_vOldZoomBoxPos, p1, m_fScalePul);
        pZoomBox->GetMat(m0);
        float fBoxScale = (m_fZoomBoxEndScale - m_fZoomBoxStartScale) * m_fScalePul + m_fZoomBoxStartScale;
        mcpy(m0, m_mBoxMat);
        vsetlen(m0 + 6, fBoxScale);
        vsetlen(m0 + 3, fBoxScale);
        vsetlen(m0, fBoxScale);
        pZoomBox->SetMatPos(m0, p2);
    }
    fScale = powf(fScale, 0.65f) / 12.0f;
    UpdateIconPositions(fScale * 0.125f);
}

// 0x003a92f4: InsertIcons (304 bytes)
void InsertIcons(ZGROUP *pParent, const char *szText) {
    zstring sDest;
    if (szText) {
        g_pGameData->InsertIconsInText(sDest, szText, false);
    }
    for (const ZBaseGeom *pGeom = pParent->m_pBaseGeom; pGeom; pParent->RecurGetNext(&pGeom)) {
        if (IsGeomType<ZCHAROBJ>(pGeom)) {
            ZCHAROBJ *pCharObj = static_cast<ZCHAROBJ *>(pGeom->m_pExtraGeom);
            if (!szText) {
                g_pGameData->InsertIconsInText(sDest, pCharObj->GetText(), false);
            }
            pCharObj->SetText(sDest.c_str());
        }
    }
}

// 0x003a9424: CIngameMap::OnWindowOpen (2512 bytes)
bool CIngameMap::OnWindowOpen(REF rPrev, bool bPush) {
    if (bPush) {
        SMapGroup *pMapGroup;
        ZGEOM *pCenterGeom;
        ZCAMERA *pCam;
        GetSystem()->EnableClassCall(ZEventBase::ROUTCASE_FrameUpdate | ZEventBase::ROUTCASE_FrameUpdateWhenPaused);
        GetHM3GameData()->GetMenuElements()->GetXMLGUISystem()->AddOtherWindowCount(1);
        if (g_pSysInterface->m_pSoundDll) {
            g_eAudio_OldListenerMode = g_pSysInterface->m_pSoundDll->GetListenerMode();
            g_pSysInterface->m_pSoundDll->SetPlayerListener(*GetHM3GameData()->GetHitman());
        }
        GetHM3GameData()->GetOSD()->ClearSubtitle();
        GetHM3GameData()->GetGUI()->MenuOpened(true, ZGui::eHM3Map);
        m_lRemMaxFrameInterval = g_pSysInterface->WindowFirst->SetMaxFrameInterval(1);
        ZCAMERA *pMainCamera = GetSystem()->GetMainCamera();
        if (pMainCamera) {
            pMainCamera->ActivateCam();
        }
        InitZoomPanLimits();
        m_bMapListOpen = false;
        GetHM3GameData()->GetHitman()->ResetFireWeapon();
        GetHM3GameData()->GetHitman()->DisableControls(1);
        ZHM3Camera::ECameraMode eCameraMode =
            GetHM3GameData()->GetHitman()->CameraControl()->GetCurrentCameraMode();
        if (eCameraMode == ZHM3Camera::eClosetCamera || eCameraMode == ZHM3Camera::eBinocularCamera || eCameraMode == ZHM3Camera::eKeyholeCamera) {
            GetHM3GameData()->GetHitman()->CameraControl()->DeactivateOverlay();
        } else if (eCameraMode == ZHM3Camera::eSniperScopeCamera) {
            m_pCurSniperOverlay = GetHM3GameData()->GetHitman()->CameraControl()->GetCurrentSniperOverlay();
            GetHM3GameData()->GetHitman()->CameraControl()->DeactivateOverlay();
        }
        pCenterGeom = 0;
        if (m_rHintObject && g_pSysInterface->FrameTime < m_fHintTimeout) {
            pCenterGeom = ZGEOM::RefToPtr(m_rHintObject);
            m_rHintObject = 0;
        }
        if (!pCenterGeom) {
            pCenterGeom = GetHM3GameData()->GetHitman();
        }
        pMapGroup = FindMapGroup(pCenterGeom);
        if (pMapGroup) {
            SetCurrentMap(pMapGroup, false);
        } else if ((pMapGroup = reinterpret_cast<SMapGroup *>(m_rtGroups.GetRefPtrNr(0))) != 0) {
            SetCurrentMap(pMapGroup, false);
        } else {
            SetCurrentMap(m_pLegendGroup, true);
        }
        m_bMouseMoving = false;
        m_bWasEnable4_3CutOff = g_pSysInterface->WindowFirst->m_bEnable4_3CutOff;
        g_pSysInterface->WindowFirst->m_bEnable4_3CutOff = true;
        m_fScalePul = 0.1f;
        ShowMouse(true);
        pCam = static_cast<ZCAMERA *>(ZGEOM::RefToPtr(m_rBackgroundCamera));
        g_pSysInterface->WindowFirst->AddCamera(pCam, 0, static_cast<float>(pCam->CameraListPri));
        static_cast<ZGROUP *>(ZGEOM::RefToPtr(m_rBackgroundGroup))->m_lGroupCon |= GROUP_CONTROL_NO_RECURSION;
        pCam->SetCameraRoot(m_rBackgroundGroup);
        pCam->ActivateCam();
        pCam->CameraCon &= ~CAMERA_NO_CLEAR;
        pCam->CameraCon |= CAMERA_OVERLAY | CAMERA_FOG_DISABLED;
        pCam->CameraType = 0;
        if (m_rReferenceMap) {
            pCam = static_cast<ZCAMERA *>(ZGEOM::RefToPtr(m_rReferenceCamera));
            g_pSysInterface->WindowFirst->AddCamera(pCam, 0, static_cast<float>(pCam->CameraListPri));
            pCam->SetCameraRoot(m_rReferenceMap);
            pCam->ActivateCam();
            pCam->CameraCon &= ~CAMERA_NO_CLEAR;
            pCam->CameraCon |= CAMERA_FOG_DISABLED;
            pCam->CameraType = 5;
        }
        pCam = static_cast<ZCAMERA *>(ZGEOM::RefToPtr(m_rMapCamera));
        g_pSysInterface->WindowFirst->AddCamera(pCam, 0, static_cast<float>(pCam->CameraListPri));
        pCam->ActivateCam();
        pCam->CameraCon &= ~CAMERA_NO_CLEAR;
        pCam->CameraCon |= CAMERA_FOG_DISABLED;
        pCam->CameraType = 5;
        pCam->SetFOV(11.25f);
        pCam->SetNear(100.0f);
        m_fScalePul = 0.99999f;
        pCam = static_cast<ZCAMERA *>(ZGEOM::RefToPtr(m_rIconCamera));
        g_pSysInterface->WindowFirst->AddCamera(pCam, 0, static_cast<float>(pCam->CameraListPri));
        pCam->ActivateCam();
        pCam->CameraCon &= ~CAMERA_NO_CLEAR;
        pCam->CameraCon |= CAMERA_FOG_DISABLED;
        pCam->CameraType = 5;
        pCam->SetFOV(11.25f);
        pCam->SetNear(100.0f);
        m_fScalePul = 0.99999f;
        ZGROUP *pIconGroup = m_pDraw->Parent();
        pIconGroup->SetGroupControl(GROUP_CONTROL_NO_RECURSION, 0);
        pCam->SetCameraRoot(pIconGroup->GetRef());
        pCam = static_cast<ZCAMERA *>(ZGEOM::RefToPtr(m_rOverlayCamera));
        g_pSysInterface->WindowFirst->AddCamera(pCam, 0, static_cast<float>(pCam->CameraListPri));
        pCam->SetCameraRoot(m_rOverlayGroup);
        pCam->ActivateCam();
        pCam->CameraCon |= CAMERA_FOG_DISABLED | CAMERA_NO_CLEAR;
        if (GetHM3GameData()->GetHitman() && GetHM3GameData()->GetHitman()->CameraControl()) {
            pCam = static_cast<ZCAMERA *>(GetHM3GameData()->GetHitman()->CameraControl()->GetBaseGeom());
            pCam->DeactivateCam();
            pCam->SendCommand(g_pEngineData->RegisterZMsg("MainCameraControl_DectivateCamera", 0, 0, 0), 0, 0);
        } else {
            GetSystem()->SetClearScreen(false);
        }
        m_bScopecameraDeactivatedOnWindowOpen = false;
        pCam = static_cast<ZCAMERA *>(ZGEOM::RefToPtr(CComRead(g_pEngineData->GetSceneCom(), "ScopeCamera")));
        if (pCam) {
            float fScopeQuality;
            pCam->SendCommand(g_pEngineData->RegisterZMsg("Camera_RequestQuality", 0, 0, 0), &fScopeQuality, 0);
            if (fScopeQuality == 6666.666f) {
                pCam->SendCommand(g_pEngineData->RegisterZMsg("MainCameraControl_DeactivateCamera", 0, 0, 0), 0, 0);
                m_bScopecameraDeactivatedOnWindowOpen = true;
            }
        }
        GetSystem()->AddSubscriber(ZWM_KEYDOWN, _evdata(eZW_LBUTTON), static_cast<ZWINGROUP *>(m_pBaseGeom), 10.0f, true);
        GetSystem()->AddSubscriber(ZWM_KEYDOWN, _evdata(eZW_RBUTTON), static_cast<ZWINGROUP *>(m_pBaseGeom), 10.0f, true);
        GetSystem()->AddSubscriber(ZWM_KEYDOWN, _evdata(eSpace), static_cast<ZWINGROUP *>(m_pBaseGeom), 10.0f, true);
        GetSystem()->AddSubscriber(ZWM_KEYDOWN, _evdata(eZW_CANCEL), static_cast<ZWINGROUP *>(m_pBaseGeom), 10.0f, true);
        V3 p0;
        vreset(p0);
        pCenterGeom->GetRootPoint(p0);
        UpdateMapPosition(p0[0], p0[2], 10000.0f, true);
        m_fScalePul = 0.9999f;
        PositionUpdate();
        m_bLMouseDown = false;
        ActivateFrameUpdate(false);
        if (g_pSysInterface->m_bUseGameController) {
            for (ZBaseGeom *pBase = static_cast<ZGROUP *>(m_pBaseGeom)->m_pGroupFirst; pBase; pBase = pBase->Next()) {
                if (IsGeomType<ZBUTTON>(pBase)) {
                    ZBUTTON *pButton = static_cast<ZBUTTON *>(pBase->m_pExtraGeom);
                    switch (pButton->GetControlId()) {
                    case MAP_DISABLED_BUTTON:
                        pButton->Disable();
                        pButton->Hide(true);
                    case MAP_TOGGLE_LIST:
                    case MAP_TOGGLE_LEGEND:
                    case MAP_CLOSE:
                        InsertIcons(pButton, 0);
                        break;
                    }
                }
            }
        }
        ZGEOM *pMapTitle = ZGEOM::RefToPtr(m_rCurrentMapTitle);
        if (pMapTitle) {
            pMapTitle->Hide(false);
        }
    }
    ActivateIcons(true);
    m_pDraw->Clear();
    return false;
}

// 0x003a9df4: CIngameMap::ActivateIcons (188 bytes)
void CIngameMap::ActivateIcons(bool bActivate) {
    ZMSG msg = bActivate ? static_cast<ZMSG>(ZMSG_CamEnterCamera) : static_cast<ZMSG>(ZMSG_CamLeaveCamera);
    ZGROUP *pIconGroup = static_cast<ZGROUP *>(ZGEOM::RefToPtr(m_rIconGroup));
    if (bActivate) {
        pIconGroup->MakeActive();
    } else {
        pIconGroup->MakeInactive();
    }
    ZBaseGeom *pIcon = pIconGroup->m_pGroupFirst;
    while (pIcon) {
        if (pIcon->WantCameraMsg()) {
            pIcon->m_pExtraGeom->SendCommand(msg, 0, 0);
        }
        pIcon = pIcon->Next();
    }
}

// 0x003a9eb0: CIngameMap::OnWindowClose (1312 bytes)
bool CIngameMap::OnWindowClose(REF rPrev, bool bPop) {
    ZCAMERA *pCam;
    if (bPop) {
        GetHM3GameData()->GetMenuElements()->GetXMLGUISystem()->AddOtherWindowCount(-1);
        g_pGameData->GetAudioOSDInterface().PlaySound(OSDSND_Back);
        if (m_sound_Moving) {
            ZSoundObject *pSound = g_pEngineData->SRefToPtr(m_sound_Moving);
            m_sound_Moving = 0;
            if (pSound) {
                pSound->SetFadeOut(0.4f, 0.0f, 0.0f);
            }
        }
        if (m_lRemMaxFrameInterval) {
            g_pSysInterface->WindowFirst->SetMaxFrameInterval(m_lRemMaxFrameInterval);
        }
        m_lRemMaxFrameInterval = 0;
        GetHM3GameData()->GetHitman()->EnableControls();
        if (GetHM3GameData()->GetHitman()->CameraControl()->GetCurrentCameraMode() == ZHM3Camera::eClosetCamera) {
            GetHM3GameData()->GetHitman()->CameraControl()->ActivateOverlay(ZHM3OverlayCameraClass::eCloset);
            GetHM3GameData()->GetHitman()->SetInputActive(true);
        } else if (GetHM3GameData()->GetHitman()->CameraControl()->GetCurrentCameraMode() == ZHM3Camera::eBinocularCamera) {
            GetHM3GameData()->GetHitman()->CameraControl()->ActivateOverlay(ZHM3OverlayCameraClass::eBinoculars);
            GetHM3GameData()->GetHitman()->SetInputActive(true);
        } else if (GetHM3GameData()->GetHitman()->CameraControl()->GetCurrentCameraMode() == ZHM3Camera::eSniperScopeCamera) {
            GetHM3GameData()->GetHitman()->CameraControl()->SetCurrentSniperOverlay(m_pCurSniperOverlay);
            GetHM3GameData()->GetHitman()->CameraControl()->ActivateOverlay(ZHM3OverlayCameraClass::eSniper);
            GetHM3GameData()->GetHitman()->SetInputActive(true);
        } else if (GetHM3GameData()->GetHitman()->CameraControl()->GetCurrentCameraMode() == ZHM3Camera::eKeyholeCamera) {
            GetHM3GameData()->GetHitman()->CameraControl()->ActivateOverlay(ZHM3OverlayCameraClass::eKeyhole);
            GetHM3GameData()->GetHitman()->SetInputActive(true);
        }
        g_pSysInterface->WindowFirst->m_bEnable4_3CutOff = m_bWasEnable4_3CutOff;
        GetHM3GameData()->GetGUI()->MenuOpened(false, ZGui::eHM3Map);
        ShowMouse(false);
        ZCAMERA *pMainCamera = GetSystem()->GetMainCamera();
        if (pMainCamera) {
            pMainCamera->DeactivateCam();
        }
        pCam = static_cast<ZCAMERA *>(ZGEOM::RefToPtr(m_rBackgroundCamera));
        g_pSysInterface->WindowFirst->RemoveCamera(pCam, 0);
        pCam->DeactivateCam();
        pCam = static_cast<ZCAMERA *>(ZGEOM::RefToPtr(m_rMapCamera));
        g_pSysInterface->WindowFirst->RemoveCamera(pCam, 0);
        pCam->DeactivateCam();
        pCam = static_cast<ZCAMERA *>(ZGEOM::RefToPtr(m_rIconCamera));
        g_pSysInterface->WindowFirst->RemoveCamera(pCam, 0);
        pCam->DeactivateCam();
        pCam = static_cast<ZCAMERA *>(ZGEOM::RefToPtr(m_rOverlayCamera));
        g_pSysInterface->WindowFirst->RemoveCamera(pCam, 0);
        pCam->DeactivateCam();
        if (m_rReferenceMap) {
            pCam = static_cast<ZCAMERA *>(ZGEOM::RefToPtr(m_rReferenceCamera));
            g_pSysInterface->WindowFirst->RemoveCamera(pCam, 0);
            pCam->DeactivateCam();
        }
        if (GetHM3GameData()->GetHitman() && GetHM3GameData()->GetHitman()->CameraControl()) {
            pCam = static_cast<ZCAMERA *>(GetHM3GameData()->GetHitman()->CameraControl()->GetBaseGeom());
            pCam->ActivateCam();
        } else {
            GetSystem()->SetClearScreen(true);
        }
        if (m_bScopecameraDeactivatedOnWindowOpen) {
            ZGEOM *pScopeCamera = ZGEOM::RefToPtr(CComRead(g_pEngineData->GetSceneCom(), "ScopeCamera"));
            if (pScopeCamera) {
                pScopeCamera->SendCommand(g_pEngineData->RegisterZMsg("MainCameraControl_ActivateCamera", 0, 0, 0), 0, 0);
            }
        }
        GetSystem()->RemoveSubscriber(ZWM_KEYDOWN, _evdata(eZW_LBUTTON), static_cast<ZWINGROUP *>(m_pBaseGeom));
        GetSystem()->RemoveSubscriber(ZWM_KEYDOWN, _evdata(eZW_RBUTTON), static_cast<ZWINGROUP *>(m_pBaseGeom));
        GetSystem()->RemoveSubscriber(ZWM_KEYDOWN, _evdata(eSpace), static_cast<ZWINGROUP *>(m_pBaseGeom));
        GetSystem()->RemoveSubscriber(ZWM_KEYDOWN, _evdata(eZW_CANCEL), static_cast<ZWINGROUP *>(m_pBaseGeom));
        DeactivateFrameUpdate();
        HideAll();
        m_pDraw->Hide(true);
        CloseMapList();
        GetSystem()->DisableClassCall(ZEventBase::ROUTCASE_FrameUpdate | ZEventBase::ROUTCASE_FrameUpdateWhenPaused);
    } else {
        CloseMapList();
    }
    ActivateIcons(false);
    return false;
}

// 0x003aa3d0: CIngameMap::OpenMapList (652 bytes)
void CIngameMap::OpenMapList() {
    int32 i = 0;
    bool bSetFocus = true;
    InitMapButtons();
    if (&m_rtButtons) {
        RefRun RRun;
        (&m_rtButtons)->RunInitNxtRef(&RRun);
        for (REF rButton = (&m_rtButtons)->RunNxtRef(&RRun); RRun._RunPtr; rButton = (&m_rtButtons)->RunNxtRef(&RRun)) {
            ZCONTROL *pButton = static_cast<ZCONTROL *>(ZGEOM::RefToPtr(rButton));
            bool bEnable = false;
            if (&m_rtGroups) {
                RefRun RRun2;
                (&m_rtGroups)->RunInitNxtRef(&RRun2);
                for (REF *pRef = (&m_rtGroups)->RunNxtRefPtr(&RRun2); pRef; pRef = (&m_rtGroups)->RunNxtRefPtr(&RRun2)) {
                    SMapGroup *pGroup = reinterpret_cast<SMapGroup *>(pRef);
                    if (pGroup->iIndex == pButton->GetControlId() - MAP_FIRST_GROUP) {
                        bEnable = true;
                        break;
                    }
                }
            }
            if (bEnable) {
                pButton->Hide(false);
                pButton->Enable();
                if (bSetFocus && i < m_rtGroups.Count() && IsGeomType<ZCONTROL>(static_cast<ZGEOM *>(pButton))) {
                    GetSystem()->SetFocusedControl(pButton);
                    pButton->UpdateStateGraphics(CONTROLSTATE_FOCUS);
                    if (m_pCurrentMap->iIndex == pButton->GetControlId() - MAP_FIRST_GROUP) {
                        bSetFocus = false;
                    }
                }
            } else {
                pButton->Hide(true);
                pButton->Disable();
            }
            i++;
        }
    }
    ZGEOM *pSelectionList = ZGEOM::RefToPtr(m_rSelectionList);
    pSelectionList->Hide(false);
    static_cast<ZCAMERA *>(ZGEOM::RefToPtr(m_rMapCamera))->DeactivateCam();
    static_cast<ZCAMERA *>(ZGEOM::RefToPtr(m_rIconCamera))->DeactivateCam();
    m_bMapListOpen = true;
}

// 0x003aa65c: CIngameMap::CloseMapList (284 bytes)
void CIngameMap::CloseMapList() {
    if (!m_bMapListOpen) {
        return;
    }
    if (&m_rtButtons) {
        RefRun run;
        (&m_rtButtons)->RunInitNxtRef(&run);
        for (REF rButton = (&m_rtButtons)->RunNxtRef(&run); run._RunPtr;
            rButton = (&m_rtButtons)->RunNxtRef(&run)) {
            ZGEOM *pButton = ZGEOM::RefToPtr(rButton);
            pButton->Hide(true);
        }
    }
    ZCAMERA *pMapCamera = static_cast<ZCAMERA *>(ZGEOM::RefToPtr(m_rMapCamera));
    pMapCamera->ActivateCam();
    ZCAMERA *pIconCamera = static_cast<ZCAMERA *>(ZGEOM::RefToPtr(m_rIconCamera));
    pIconCamera->ActivateCam();
    m_bMapListOpen = false;
    ZGEOM *pSelectionList = ZGEOM::RefToPtr(m_rSelectionList);
    pSelectionList->Hide(true);
    GetSystem()->SetFocusedControl(static_cast<ZWINDOW *>(m_pBaseGeom)->GetDefaultFocus());
}

// 0x003aa778: CIngameMap::OnCommand (376 bytes)
bool CIngameMap::OnCommand(uint32 iCommand) {
    m_bLMouseDown = false;
    if (iCommand == MAP_DISABLED_BUTTON) {
        return false;
    }
    if (iCommand < MAP_CLOSE) {
        switch (iCommand) {
        case MAP_TOGGLE_LIST:
            if (m_bMapListOpen) {
                CloseMapList();
            } else {
                OpenMapList();
            }
            break;
        case MAP_TOGGLE_LEGEND:
            if (m_bShowingLegend && m_pLastMap) {
                SetCurrentMap(m_pLastMap, false);
                m_pLastMap = 0;
            } else {
                m_pLastMap = m_pCurrentMap;
                SetCurrentMap(m_pLegendGroup, true);
            }
            break;
        }
    } else if (iCommand != MAP_CLOSE) {
        uint32 iIndex = iCommand - MAP_FIRST_GROUP;
        if (iIndex < MAP_GROUP_BUTTON_COUNT && !m_bCrossHack) {
            m_bCrossHack = true;
            if (&m_rtGroups) {
                RefRun run;
                (&m_rtGroups)->RunInitNxtRef(&run);
                for (REF *pRef = (&m_rtGroups)->RunNxtRefPtr(&run); pRef;
                    pRef = (&m_rtGroups)->RunNxtRefPtr(&run)) {
                    SMapGroup *pGroup = reinterpret_cast<SMapGroup *>(pRef);
                    if (pGroup->iIndex == iIndex) {
                        SetCurrentMap(pGroup, false);
                        break;
                    }
                }
            }
        }
    } else {
        GetSystem()->PopWindow();
    }
    return false;
}

// 0x003aa8f0: CIngameMap::OnKeyDown (296 bytes)
bool CIngameMap::OnKeyDown(uint32 lKey) {
    if (lKey == eZW_LBUTTON) {
        m_bLMouseDown = true;
        m_bMouseMoving = false;
        v2copy(m_v2MouseStartPosition, m_v2MousePosition);
        if (m_bMouseInside) {
            GetSystem()->AddSubscriber(ZWM_KEYUP, _evdata(lKey), static_cast<ZWINGROUP *>(m_pBaseGeom), 10.0f, true);
        }
    } else if (lKey == eZW_RBUTTON) {
        if (m_bMouseInside && m_vZoomPanMax[1] - 0.0001220703125f > m_fCurrentScale) {
            UpdateMapPosition(
                m_v2MapPosition[0] + m_v2MousePosition[0] * m_fCurrentScale / 520.0f,
                m_v2MapPosition[1] + m_v2MousePosition[1] * m_fCurrentScale / 520.0f,
                m_fCurrentScale + m_fCurrentScale, true);
        }
    } else {
        return lKey == eSpace;
    }
    return true;
}

// 0x003aaa18: CIngameMap::OnKeyUp (188 bytes)
bool CIngameMap::OnKeyUp(uint32 lKey) {
    if (lKey == eZW_LBUTTON) {
        m_bLMouseDown = false;
        if (m_bMouseMoving) {
            m_bMouseMoving = false;
            return true;
        }
        if (m_bMouseInside && m_fCurrentScale > m_vZoomPanMin[1] + 0.0001220703125f) {
            UpdateMapPosition(
                m_v2MapPosition[0] + m_v2MousePosition[0] * m_fCurrentScale / 520.0f,
                m_v2MapPosition[1] + m_v2MousePosition[1] * m_fCurrentScale / 520.0f,
                m_fCurrentScale * 0.5f, true);
        }
        m_bMouseMoving = false;
        return true;
    }
    return false;
}

// 0x003aaad4: CIngameMap::AddMapGroup (248 bytes)
void CIngameMap::AddMapGroup(REF rMapGroup, const char *szMapName, REF rWorldRoom) {
    if (strcasecmp(szMapName, "REFERENCE") == 0) {
        m_rReferenceMap = rMapGroup;
        return;
    }
    int32 iIndex = m_iCurrentMapIndexOffset++;
    if (&m_rtGroups) {
        RefRun run;
        (&m_rtGroups)->RunInitNxtRef(&run);
        for (REF *pRef = (&m_rtGroups)->RunNxtRefPtr(&run); pRef;
            pRef = (&m_rtGroups)->RunNxtRefPtr(&run)) {
            SMapGroup *pGroup = reinterpret_cast<SMapGroup *>(pRef);
            if (pGroup->rMapGroup == rMapGroup) {
                iIndex = pGroup->iIndex;
                m_iCurrentMapIndexOffset--;
                break;
            }
        }
    }
    ZGEOM::RefToPtr(rMapGroup);
    SMapGroup *pMapGroup = reinterpret_cast<SMapGroup *>(m_rtGroups.Add(rWorldRoom) - 1);
    pMapGroup->rMapGroup = rMapGroup;
    pMapGroup->szName = szMapName;
    pMapGroup->iIndex = iIndex;
}

// 0x003aabcc: CIngameMap::OpenMap (64 bytes)
void CIngameMap::OpenMap() {
    GetSystem()->PushWindow(static_cast<ZWINDOW *>(m_pBaseGeom));
}

// 0x003aac0c: CIngameMap::CloseMap (52 bytes)
void CIngameMap::CloseMap() {
    GetSystem()->PopWindow();
}

// 0x003aac40: CIngameMap::UpdateMapPosition (1028 bytes)
OBM_FN void CIngameMap::UpdateMapPosition(float fx, float fy, float fScale, bool bResetMouse) {
    ZCAMERA *pCam = static_cast<ZCAMERA *>(ZGEOM::RefToPtr(m_rMapCamera));
    ZCAMERA *pIconCam = static_cast<ZCAMERA *>(ZGEOM::RefToPtr(m_rIconCamera));
    ZCAMERA *pRefCam = static_cast<ZCAMERA *>(ZGEOM::RefToPtr(m_rReferenceCamera));
    if (!m_bShowingLegend) {
        if (fx < m_vZoomPanMin[0])
            fx = m_vZoomPanMin[0];
        if (fy < m_vZoomPanMin[2])
            fy = m_vZoomPanMin[2];
        if (fx > m_vZoomPanMax[0])
            fx = m_vZoomPanMax[0];
        if (fy > m_vZoomPanMax[2])
            fy = m_vZoomPanMax[2];
        if (fScale < m_vZoomPanMin[1])
            fScale = m_vZoomPanMin[1];
        if (fScale > m_vZoomPanMax[1])
            fScale = m_vZoomPanMax[1];
    }
    M33 m0 = { 0.0f, -1.0f, 0.0f, 0.0f, 0.0f, 1.0f, 1.0f, 0.0f, 0.0f };
    V3 p0 = { fx, fScale * 8.0f, fy };
    pCam->SetMat(m0);
    pIconCam->SetMat(m0);
    if (m_rReferenceMap) {
        pRefCam->SetMat(m0);
    }
    g_pGameData->GetAudioOSDInterface().SetEnsureOneChannel(false);
    if (m_v2MapPosition[0] != fx || m_v2MapPosition[1] != fy) {
        if (!m_bPan_Pressed) {
            m_bPan_Pressed = true;
            if (!m_bShowingLegend) {
                g_pGameData->GetAudioOSDInterface().PlaySound(OSDSND_Inventory_Scroll);
                if (!m_sound_Moving && GetHM3GameData()->GetGUI()->IsMapOpen()) {
                    m_sound_Moving = g_pEngineData->SPtrToRef(
                        g_pGameData->GetAudioOSDInterface().PlaySound(OSDSND_Binocular_ZoomIn));
                }
            }
        }
    } else if (m_bPan_Pressed) {
        m_bPan_Pressed = false;
        if (!m_bZoom_Pressed) {
            g_pGameData->GetAudioOSDInterface().PlaySound(OSDSND_Scroll);
        }
    }
    m_v2MapPosition[0] = fx;
    m_v2MapPosition[1] = fy;
    if (fScale != m_fCurrentScale) {
        pCam->GetLocalPoint(p0);
        vsetzero(m_vOldCamPos);
        pCam->GetRootPoint(m_vOldCamPos);
        m_fScalePul = 0.0f;
        m_fZoomBoxStartScale = 0.0f;
        m_fZoomBoxEndScale = 5.7599993f;
        if (m_fCurrentScale < fScale) {
            float fPrevStartScale = m_fZoomBoxStartScale;
            m_fZoomBoxStartScale = m_fZoomBoxEndScale;
            m_fZoomBoxEndScale = fPrevStartScale;
        }
        m_fCurrentScale = fScale;
        if (!m_bZoom_Pressed) {
            m_bZoom_Pressed = true;
            if (!m_bShowingLegend) {
                g_pGameData->GetAudioOSDInterface().PlaySound(OSDSND_Map_Zoom);
                if (!m_sound_Moving && GetHM3GameData()->GetGUI()->IsMapOpen()) {
                    m_sound_Moving = g_pEngineData->SPtrToRef(
                        g_pGameData->GetAudioOSDInterface().PlaySound(OSDSND_Binocular_ZoomOut));
                }
            }
        }
    } else {
        pCam->SetPos(p0);
        pIconCam->SetPos(p0);
        if (m_rReferenceMap) {
            pRefCam->SetPos(p0);
        }
        m_fScalePul = 1.0f;
        if (m_bZoom_Pressed) {
            m_bZoom_Pressed = false;
            if (!m_bPan_Pressed) {
                g_pGameData->GetAudioOSDInterface().PlaySound(OSDSND_Scroll);
            }
        }
    }
    if (m_sound_Moving && !m_bPan_Pressed && !m_bZoom_Pressed) {
        ZSoundObject *pSound = g_pEngineData->SRefToPtr(m_sound_Moving);
        m_sound_Moving = 0;
        if (pSound) {
            pSound->SetFadeOut(0.4f, 0.0f, 0.0f);
        }
    }
    if (g_pGameData->GetSoundDefOSD()) {
        g_pGameData->GetSoundDefOSD()->SetEnsureOneChannel(true);
    }
}

// 0x003ab044: CIngameMap::NotifyUpdate (220 bytes)
void CIngameMap::NotifyUpdate(REF rObject) {
    m_fHintTimeout = g_pSysInterface->FrameTime + 6.0f;
    m_rHintObject = rObject;
    REF rOSD = CComRead(g_pEngineData->GetSceneCom(), "rOSD");
    ZGEOM *pBaseGeom = m_pBaseGeom;
    ZMSG msg = g_pEngineData->RegisterZMsg("MSG_DISPLAYINFO", 0, 0, 0);
    pBaseGeom->SendCommand(rOSD, msg, const_cast<char *>("AllLevels/Info/MapUpdated"));
}

// 0x003ab120: CIngameMap::AddIcon (300 bytes)
void CIngameMap::AddIcon(const SIconInstance *pIcon, bool bForceShow) {
    RemoveIcon(pIcon);
    ZBaseGeom *pBaseGeom = ZGeomBuffer::m_Instance->GeomRefToBasePtr(pIcon->rGeomObj);
    if (!bForceShow) {
        if (strcasecmp(pBaseGeom->m_pParent->Name(), "Map_Legend_01") != 0) {
            uint32 iDiff = GetHM3GameData()->GetDifficulty();
            uint32 iMaxDiff = s_aIconDefs[pIcon->iIconIndex].iMaxDifficulty;
            if (iDiff >= iMaxDiff) {
                return;
            }
        }
    }
    SIconInstance *p = reinterpret_cast<SIconInstance *>(m_rtIcons.Add(pIcon->rGeomObj) - 1);
    p->iIconIndex = pIcon->iIconIndex;
    p->bVisible = pIcon->bVisible;
    if (pIcon->iIconIndex == CMapObject::InterestPoint) {
        if (g_pSysInterface->FrameTime > 1) {
            NotifyUpdate(ZGeomBuffer::m_Instance->GeomPtrToRef(pBaseGeom));
        }
    }
}

// 0x003ab24c: CIngameMap::GetIcon (132 bytes)
SIconInstance *CIngameMap::GetIcon(REF rGeom) {
    if (&m_rtIcons) {
        RefRun run;
        (&m_rtIcons)->RunInitNxtRef(&run);
        for (REF *pRef = (&m_rtIcons)->RunNxtRefPtr(&run); pRef; pRef = (&m_rtIcons)->RunNxtRefPtr(&run)) {
            if (*pRef == rGeom) {
                return reinterpret_cast<SIconInstance *>(pRef);
            }
        }
    }
    return 0;
}

// 0x003ab2d0: CIngameMap::RemoveIcon (144 bytes)
void CIngameMap::RemoveIcon(const SIconInstance *pIcon) {
    if (&m_rtIcons) {
        RefRun run;
        (&m_rtIcons)->RunInitNxtRef(&run);
        for (REF *pRef = (&m_rtIcons)->RunNxtRefPtr(&run); pRef; pRef = (&m_rtIcons)->RunNxtRefPtr(&run)) {
            if (*pRef == pIcon->rGeomObj) {
                (&m_rtIcons)->RunDelRef(&run);
                break;
            }
        }
    }
}

// 0x003ab360: CIngameMap::AddText (140 bytes)
void CIngameMap::AddText(const SMapText *pText) {
    RemoveText(pText);
    SMapText *pEntry = reinterpret_cast<SMapText *>(m_rtTexts.Add(pText->rGeomObj) - 1);
    *pEntry = *pText;
}

// 0x003ab3ec: CIngameMap::RemoveText (144 bytes)
void CIngameMap::RemoveText(const SMapText *pText) {
    if (&m_rtTexts) {
        RefRun run;
        (&m_rtTexts)->RunInitNxtRef(&run);
        for (REF *pRef = (&m_rtTexts)->RunNxtRefPtr(&run); pRef; pRef = (&m_rtTexts)->RunNxtRefPtr(&run)) {
            if (*pRef == pText->rGeomObj) {
                (&m_rtTexts)->RunDelRef(&run);
                break;
            }
        }
    }
}

// 0x003ab47c: CIngameMap::InitMapButtons (476 bytes)
void CIngameMap::InitMapButtons() {
    int32 i = 0;
    REFTAB32 rtDuplicates;
    if (&m_rtGroups) {
        RefRun RRun;
        (&m_rtGroups)->RunInitPrevRef(&RRun);
        for (REF *pRef = (&m_rtGroups)->RunPrevRefPtr(&RRun); pRef; pRef = (&m_rtGroups)->RunPrevRefPtr(&RRun)) {
            SMapGroup *pGroup = reinterpret_cast<SMapGroup *>(pRef);
            if (!rtDuplicates.Find(pGroup->rMapGroup) && pGroup != m_pLegendGroup) {
                rtDuplicates.Add(pGroup->rMapGroup);
                REF rButton = m_rtButtons.GetRefNr(i);
                if (!rButton) {
                    break;
                }
                ZBUTTON *pButton = static_cast<ZBUTTON *>(ZGEOM::RefToPtr(rButton));
                if (pGroup == m_pCurrentMap) {
                    pButton->GrabFocus();
                }
                pButton->SetControlId(pGroup->iIndex + MAP_FIRST_GROUP);
                for (ZBaseGeom *pTextBase = pButton->m_pGroupFirst; pTextBase; pTextBase = pTextBase->Next()) {
                    ZGEOM *pText = pTextBase->m_pExtraGeom;
                    if (!IsGeomType<ZFRAME>(pText)) {
                        static_cast<ZCHAROBJ *>(pText)->SetTextId("", pGroup->szName);
                    }
                }
                i++;
            }
        }
    }
    for (; i < m_rtButtons.Count(); i++) {
        REF rButton = m_rtButtons.GetRefNr(i);
        ZGEOM::RefToPtr(rButton)->Hide(true);
    }
}

// 0x003ab658: CIngameMap::IsIconVisible (272 bytes)
bool CIngameMap::IsIconVisible(const SIconBase *pIcon, SMapGroup *pCurrentMap) {
    ZGEOM *pGeom = ZGEOM::RefToPtr(pIcon->rGeomObj);
    if (!pGeom) {
        return false;
    }
    if (IsGeomType<ZItem>(pGeom) || IsGeomType<ZItemWeapon>(pGeom)) {
        ZGEOM *pOwner = static_cast<ZItem *>(pGeom)->GetItemOwner();
        pGeom = pOwner ? pOwner : pGeom;
    }
    if (!pGeom->Active()) {
        return false;
    }
    if (!pIcon->bVisible) {
        return false;
    }
    SMapGroup *pParentMap = FindMapGroup(pGeom);
    if (!pParentMap) {
        return false;
    }
    return pParentMap->rMapGroup == pCurrentMap->rMapGroup;
}

// 0x003ab768: CIngameMap::UpdateIconPositions (736 bytes)
OBM_FN void CIngameMap::UpdateIconPositions(float fScale) {
    m_pDraw->m_fScale = fScale;
    ZIntHash<CMapIconDraw::SMatPos> CachedPositions(0x100);
    for (uint32 i = 0; i < m_pDraw->m_Icons.Count(); i++) {
        CMapIconDraw::SIconInfo *pInfo = &m_pDraw->m_Icons[i];
        CachedPositions.Put(pInfo->m_rBaseGeom, pInfo->m_sLastPos, true);
    }
    m_pDraw->Clear();
    SMapGroup *pCurrentMap = m_pCurrentMap;
    if (&m_rtIcons) {
        RefRun RRun;
        (&m_rtIcons)->RunInitNxtRef(&RRun);
        for (REF *pRef = (&m_rtIcons)->RunNxtRefPtr(&RRun); pRef; pRef = (&m_rtIcons)->RunNxtRefPtr(&RRun)) {
            SIconInstance *pIcon = reinterpret_cast<SIconInstance *>(pRef);
            if (IsIconVisible(pIcon, pCurrentMap)) {
                REF rGeom = pIcon->rGeomObj;
                ZGEOM *pGeom = ZGEOM::RefToPtr(rGeom);
                if (pGeom && IsGeomType<ZItem>(pGeom)) {
                    REF rOwner = static_cast<ZItem *>(pGeom)->GetItemOwner()->GetRef();
                    rGeom = rOwner ? rOwner : rGeom;
                }
                CMapIconDraw::SIconInfo *pInfo = m_pDraw->AddIcon(pIcon->iIconIndex, rGeom);
                CMapIconDraw::SMatPos *pCached = CachedPositions.Get(rGeom);
                if (pCached) {
                    memcpy(&pInfo->m_sLastPos, pCached, sizeof(CMapIconDraw::SMatPos));
                } else {
                    ZGEOM::RefToPtr(rGeom)->GetRootTM(pInfo->m_sLastPos.mPos, pInfo->m_sLastPos.vPos);
                }
            }
        }
    }
    if (&m_rtTexts) {
        RefRun RRun;
        (&m_rtTexts)->RunInitNxtRef(&RRun);
        for (REF *pRef = (&m_rtTexts)->RunNxtRefPtr(&RRun); pRef; pRef = (&m_rtTexts)->RunNxtRefPtr(&RRun)) {
            if (IsIconVisible(reinterpret_cast<SIconBase *>(pRef), pCurrentMap)) {
                m_pDraw->AddText(reinterpret_cast<SMapText *>(pRef));
            }
        }
    }
}

// 0x003aba48: CIngameMap::SetCurrentMap (560 bytes)
void CIngameMap::SetCurrentMap(SMapGroup *pNewMapGroup, bool bLegend) {
    V3 vFocus;
    V3 vSize;
    g_pGameData->GetAudioOSDInterface().StopCurrentSound();
    g_pGameData->GetAudioOSDInterface().PlaySound(OSDSND_Map_Zoom);
    CloseMapList();
    m_pCurrentMap = pNewMapGroup;
    ZGEOM *pMapGroup = ZGEOM::RefToPtr(pNewMapGroup->rMapGroup);
    m_pDraw->Hide(false);
    pMapGroup->GetCen(vFocus);
    pMapGroup->GetRootPoint(vFocus);
    pMapGroup->GetSize(vSize);
    pMapGroup->GetRootVect(vSize);
    ZGROUP *pLegendButton = static_cast<ZGROUP *>(ZGEOM::RefToPtr(m_rLegendButton));
    if (pLegendButton) {
        const char *szText = g_pEngineData->m_pLocaleResources->GetResourceText("/AllLevels/Map", bLegend ? "Legend_Back_PS2_Xbox" : "Legend_PS2_Xbox");
        InsertIcons(pLegendButton, szText);
    }
    if (pNewMapGroup && pNewMapGroup->rMapGroup) {
        ZCAMERA *pMapCamera = static_cast<ZCAMERA *>(ZGEOM::RefToPtr(m_rMapCamera));
        pMapCamera->SetCameraRoot(pNewMapGroup->rMapGroup);
        ZGEOM::RefToPtr(m_rIconCamera);
    }
    ZCAMERA *pRefCam = static_cast<ZCAMERA *>(ZGEOM::RefToPtr(m_rReferenceCamera));
    m_bShowingLegend = bLegend;
    if (bLegend) {
        pRefCam->DeactivateCam();
        UpdateMapPosition(vFocus[0], vFocus[2], vlen(vSize) * 1.3f, false);
    } else {
        pRefCam->ActivateCam();
        UpdateMapPosition(vFocus[0], vFocus[2], 2.0f * vlen(vSize), false);
    }
    m_fScalePul = 0.9999f;
    ZGEOM *pZoomBox = ZGEOM::RefToPtr(m_rZoomBox);
    pZoomBox->Hide(true);
    ZCHAROBJ *pTitle = static_cast<ZCHAROBJ *>(ZGEOM::RefToPtr(m_rCurrentMapTitle));
    pTitle->SetTextId("", pNewMapGroup->szName);
    PositionUpdate();
}

// 0x003abc78: CIngameMap::FindMapGroup (764 bytes)
SMapGroup *CIngameMap::FindMapGroup(ZGEOM *pObject) {
    REF *pRef;
    ZGEOM *pParentGroup = pObject->GetOwnerRoom();
    if (pParentGroup == g_pEngineData->m_pRoot) {
        pParentGroup = pObject->Parent();
    }
    ZGEOM *pRoom = pParentGroup;
    SMapGroup *pWorldRoom = 0;
    while (pRoom) {
        REF rRoom = pRoom->GetRef();
        RefRun RRun;
        if (&m_rtGroups) {
            (&m_rtGroups)->RunInitNxtRef(&RRun);
            for (pRef = (&m_rtGroups)->RunNxtRefPtr(&RRun); pRef; pRef = (&m_rtGroups)->RunNxtRefPtr(&RRun)) {
                SMapGroup *pMapGroup = reinterpret_cast<SMapGroup *>(pRef);
                if (rRoom == pMapGroup->rMapGroup) {
                    return pMapGroup;
                }
                if (rRoom == pMapGroup->rWorldGroup) {
                    pWorldRoom = pMapGroup;
                    break;
                }
            }
        }
        if (pWorldRoom) {
            break;
        }
        pRoom = pRoom->Parent();
    }
    V3 vObject;
    vreset(vObject);
    pObject->GetRootPoint(vObject);
    RefRun RRun;
    if (&m_rtGroups) {
        (&m_rtGroups)->RunInitNxtRef(&RRun);
        for (pRef = (&m_rtGroups)->RunNxtRefPtr(&RRun); pRef; pRef = (&m_rtGroups)->RunNxtRefPtr(&RRun)) {
            SMapGroup *pMapGroup = reinterpret_cast<SMapGroup *>(pRef);
            ZGEOM *pRoom = ZGEOM::RefToPtr(*pRef);
            if (pRoom && stristr(pRoom->Name(), "MapBoxGroup")) {
                ZBaseGeom *pBase = pRoom->m_pBaseGeom;
                while (pBase) {
                    if (pBase && IsGeomType<ZBoxPrimitive>(pBase)) {
                        V3 vTmp;
                        ZGEOM *pGeom = pBase->m_pExtraGeom;
                        v3copy(vTmp, vObject);
                        pGeom->GetLocalPoint(vTmp);
                        if (pGeom->CheckPointInside(vTmp, 0.0f)) {
                            return pMapGroup;
                        }
                    }
                    pRoom->RecurGetNext(const_cast<const ZBaseGeom **>(&pBase));
                }
            } else if (pRoom && IsGeomType<ZBoxPrimitive>(pRoom)) {
                V3 vTmp;
                v3copy(vTmp, vObject);
                pRoom->GetLocalPoint(vTmp);
                if (pRoom->CheckPointInside(vTmp, 0.0f)) {
                    return pMapGroup;
                }
            }
        }
    }
    return pWorldRoom;
}

// 0x003abf74: __static_initialization_and_destruction_0 (2232 bytes)

// 0x003ac848: global constructors keyed to Link_IngameMap (28 bytes)

// 0x003ac864: global destructors keyed to Link_IngameMap (28 bytes)

template ZHash<int32, CMapIconDraw::SMatPos>::~ZHash();
template ZHash<int32, CMapIconDraw::SMatPos>::ZHash(uint32);
template void ZHash<int32, CMapIconDraw::SMatPos>::Clear();
template void ZHash<int32, CMapIconDraw::SMatPos>::SetSize(uint32);
template ZIntHash<CMapIconDraw::SMatPos>::~ZIntHash();

// 0x00468ca0: ZHash<int, CMapIconDraw::SMatPos>::~ZHash (72 bytes)

// 0x00468ce8: ZHash<int, CMapIconDraw::SMatPos>::Put (788 bytes)
template bool ZHash<int32, CMapIconDraw::SMatPos>::Put(const int32 &, CMapIconDraw::SMatPos, bool);

// 0x00468ffc: ZHash<int, CMapIconDraw::SMatPos>::Get (40 bytes)
template CMapIconDraw::SMatPos *ZHash<int32, CMapIconDraw::SMatPos>::Get(const int32 &) const;

// 0x00469024: ZHash<int, CMapIconDraw::SMatPos>::ZHash (60 bytes)

// 0x00469060: ZHash<int, CMapIconDraw::SMatPos>::Find (392 bytes)
template _SHashNode<int32, CMapIconDraw::SMatPos> *ZHash<int32, CMapIconDraw::SMatPos>::Find(const int32 &) const;

// 0x004691e8: ZHash<int, CMapIconDraw::SMatPos>::Clear (192 bytes)
// 0x004692a8: CMapGroup::~CMapGroup (148 bytes)
CMapGroup::~CMapGroup() {}

// 0x0046933c: CMapGroup::~CMapGroup (164 bytes)

// 0x004693e0: CMapIconDraw::~CMapIconDraw (36 bytes)
CMapIconDraw::~CMapIconDraw() {}

// 0x00469404: CMapIconDraw::~CMapIconDraw (52 bytes)

// 0x00469438: CMapObject::~CMapObject (36 bytes)
CMapObject::~CMapObject() {}

// 0x0046945c: CMapObject::~CMapObject (64 bytes)

// 0x0046949c: CMapText::~CMapText (36 bytes)
CMapText::~CMapText() {}

// 0x004694c0: CMapText::~CMapText (64 bytes)

// 0x00469500: CMapGroup::GetProperties (12 bytes)
const ZPropertyInfo &CMapGroup::GetProperties() const {
    return Info;
}

// 0x0046950c: CMapGroup::End (232 bytes)
void CMapGroup::End() {
    m_szName = 0;
}

// 0x004695f4: CMapIconDraw::GetProperties (12 bytes)
const ZPropertyInfo &CMapIconDraw::GetProperties() const {
    return Info;
}

// 0x00469600: CMapIconDraw::GetObjectId (12 bytes)
TypeID CMapIconDraw::GetObjectId() const {
    return m_Id;
}

// 0x0046960c: CMapIconDraw::GetObjectIdAndMask (28 bytes)
void CMapIconDraw::GetObjectIdAndMask(TypeID &id, TypeID &mask) const {
    id = m_Id;
    mask = m_Mask;
}

// 0x00469628: CMapIconDraw::GetOldClassInfo (12 bytes)
ZGEOMCLASSINFO *CMapIconDraw::GetOldClassInfo() const {
    return &m_OldClassInfo;
}

// 0x00469634: CMapIconDraw::WantDrawBufferControl (8 bytes)
bool CMapIconDraw::WantDrawBufferControl() { return true; }

// 0x0046963c: CIngameMap::GetProperties (12 bytes)
const ZPropertyInfo &CIngameMap::GetProperties() const {
    return Info;
}

// 0x00469648: CMapObject::GetProperties (12 bytes)
const ZPropertyInfo &CMapObject::GetProperties() const {
    return Info;
}

// 0x00469654: CMapObject::Init (44 bytes)
void CMapObject::Init() {
    m_Instance.rGeomObj = m_pBaseGeom->GetRef();
}

// 0x00469680: CMapObject::CopyData (8 bytes)
void CMapObject::CopyData(ZEventBase *pSource) {}

// 0x00469688: CMapText::GetProperties (12 bytes)
const ZPropertyInfo &CMapText::GetProperties() const {
    return Info;
}

// 0x00469694: CMapText::Init (8 bytes)
void CMapText::Init() {}

// 0x0046969c: CMapText::End (8 bytes)
void CMapText::End() {}

// 0x004696a4: CMapText::PostLoad (64 bytes)
bool CMapText::PostLoad(ISerializerStream &stream) {
    bool loaded = ZEventBase::PostLoad(stream);
    m_Instance.rGeomObj = m_pBaseGeom->GetRef();
    return loaded;
}

// 0x004696e4: ZIntHash<CMapIconDraw::SMatPos>::~ZIntHash (52 bytes)

// 0x00469718: ZIntHash<CMapIconDraw::SMatPos>::~ZIntHash (36 bytes)

// 0x0046973c: ZGeomValidator<CMapIconDraw>::SetTypeIDAndMask (20 bytes)
template void ZGeomValidator<CMapIconDraw>::SetTypeIDAndMask(TypeID, TypeID);

// 0x00469750: ZHash<int, CMapIconDraw::SMatPos>::~ZHash (72 bytes)

// 0x00469798: ZHash<int, CMapIconDraw::SMatPos>::~ZHash (76 bytes)

// 0x004697e4: ZHash<int, CMapIconDraw::SMatPos>::Equals (20 bytes)
template bool ZHash<int32, CMapIconDraw::SMatPos>::Equals(const int32 &, const int32 &) const;

// 0x004697f8: ZHash<int, CMapIconDraw::SMatPos>::SetSize (412 bytes)

// 0x00469994: ZHash<int, CMapIconDraw::SMatPos>::GetArray (8 bytes)
template const void *ZHash<int32, CMapIconDraw::SMatPos>::GetArray() const;

// 0x0046999c: ZHash<int, CMapIconDraw::SMatPos>::NodeSize (8 bytes)
template uint32 ZHash<int32, CMapIconDraw::SMatPos>::NodeSize();

// 0x004699a4: ZIntHash<CMapIconDraw::SMatPos>::IntValue (16 bytes)
template void ZIntHash<CMapIconDraw::SMatPos>::IntValue(const int32 &, uint32 &, uint32 &) const;

// 0x004699b4: CWinEvent<ZWINDOW>::OnKeyPress (8 bytes)
template <> bool CWinEvent<ZWINDOW>::OnKeyPress(uint32 lKey) { return false; }

// 0x004699bc: CWinEvent<ZWINDOW>::OnSliderChange (8 bytes)
template <> bool CWinEvent<ZWINDOW>::OnSliderChange(REF rSlider, uint32 iValue) { return false; }

// 0x004699c4: ZFactoryProducer<CMapIconDraw>::Create (72 bytes)

// 0x00469a0c: ZFactoryProducer<CMapText>::Create (120 bytes)
template ZBaseConRout *ZFactoryProducer<CMapText>::Create(ZROUTCLASSINFO &);

// 0x00469a84: ZFactoryProducer<CMapGroup>::Create (104 bytes)
template ZBaseConRout *ZFactoryProducer<CMapGroup>::Create(ZROUTCLASSINFO &);

// 0x00469aec: ZFactoryProducer<CIngameMap>::Create (92 bytes)
template ZBaseConRout *ZFactoryProducer<CIngameMap>::Create(ZROUTCLASSINFO &);

// 0x00469b48: ZFactoryProducer<CMapObject>::Create (100 bytes)
template ZBaseConRout *ZFactoryProducer<CMapObject>::Create(ZROUTCLASSINFO &);

// 0x00469bac: znew_placement<CMapIconDraw, char const*, ZBaseGeom*> (148 bytes)
template CMapIconDraw *znew_placement<CMapIconDraw, const char *, ZBaseGeom *>(void *, const char *, ZBaseGeom *);

// 0x00469c40: ZStackArray<32, SMapText>::ZStackArray (96 bytes)
template ZStackArray<32, SMapText>::ZStackArray();
