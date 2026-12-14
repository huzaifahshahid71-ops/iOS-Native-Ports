#include "engine/drawing/old/zdrawbuffer.h"
#include "engine/drawing/old/zolddrawbase.h"
#include "engine/drawing/renderbase.h"
#include "engine/system/sysinterface.h"
#include "engine/fysix/fysix_vector.h"
#include "openblood/replaceable.h"

// 0x002780b8: ZDrawBuffer::ZDrawBuffer (40 bytes)
ZDrawBuffer::ZDrawBuffer() {
    m_pRoomViewEntry = 0;
    m_pGeomViewEntry = 0;
    m_pViewBase = 0;
    m_pRender = 0;
    m_lIdListIndex = DRAW_ID_LIST_NONE;
}

// 0x002780e0: ZDrawBuffer::GetSizeX (20 bytes)
int32 ZDrawBuffer::GetSizeX() const {
    return m_pViewBase->m_lViewPort[2] - m_pViewBase->m_lViewPort[0];
}

// 0x002780f4: ZDrawBuffer::GetSizeY (20 bytes)
int32 ZDrawBuffer::GetSizeY() const {
    return m_pViewBase->m_lViewPort[3] - m_pViewBase->m_lViewPort[1];
}

// 0x00278108: ZDrawBuffer::PixelAspectXY (40 bytes)
float ZDrawBuffer::PixelAspectXY() const {
    return m_pRender->PixelAspectXY();
}

// 0x00278130: ZDrawBuffer::ViewAspectXY (212 bytes)
float ZDrawBuffer::ViewAspectXY() const {
    float fScreenWidth = g_pSysInterface->WindowFirst->GetSizeX();
    float fScreenHeight = g_pSysInterface->WindowFirst->GetSizeY();
    float fViewWidth = GetSizeX();
    float fViewHeight = GetSizeY();
    float fAspectX = fViewWidth / fScreenWidth;
    float fAspectY = fViewHeight / fScreenHeight;
    return fAspectY / fAspectX;
}

// 0x00278204: ZDrawBuffer::BeginCamera (8 bytes)
void ZDrawBuffer::BeginCamera(const ZCAMERA *pCamera, const uint32 lFlushFlags) {}

// 0x0027820c: ZDrawBuffer::EndCamera (8 bytes)
void ZDrawBuffer::EndCamera() {}

// 0x00278214: ZDrawBuffer::GetObjectToRootMatrix (16 bytes)
ZMatrix *ZDrawBuffer::GetObjectToRootMatrix() {
    return &static_cast<ZGeomDrawEntry *>(m_pGeomViewEntry->m_pDrawEntry)->m_RootMatrix;
}

// 0x00278224: ZDrawBuffer::DrawSpriteArray (180 bytes)
OBM_FN ZPrimInstViewEntry *ZDrawBuffer::DrawSpriteArray(uint32 lPrim, SSpriteArray *pSpriteArray, const float *m0, const float *p0, uint8 lPriority, bool bLocal, uint32 lDrawMask) {
    if (!lPrim) {
        return 0;
    }
    if (!pSpriteArray->lNumSprites) {
        return 0;
    }
    ZPrimInstViewEntry *pPrimInstViewEntry = m_pViewBase->ExtendPrimInstanceNotify(lPrim, lPriority, bLocal);
    if (!pPrimInstViewEntry) {
        return 0;
    }
    mcpy(&pPrimInstViewEntry->m_pOverrideMatrix->m0[0][0], m0);
    vcopy(pPrimInstViewEntry->m_pOverrideMatrix->p0, p0);
    pPrimInstViewEntry->m_pSpriteArray = pSpriteArray;
    pSpriteArray->lDrawMask = lDrawMask;
    return pPrimInstViewEntry;
}

// 0x002782d8: ZDrawBuffer::DrawBonesArray (84 bytes)
ZPrimInstViewEntry *ZDrawBuffer::DrawBonesArray(uint32 lPrim, const SBonesArray *pBonesArray) {
    if (!pBonesArray->lNumInstances) {
        return 0;
    }
    ZPrimInstViewEntry *pPrimInstViewEntry = m_pViewBase->ExtendPrimInstanceNotify(lPrim, 7, false);
    if (!pPrimInstViewEntry) {
        return 0;
    }
    pPrimInstViewEntry->m_pBonesArray = pBonesArray;
    pPrimInstViewEntry->m_pOverrideMatrix = 0;
    return pPrimInstViewEntry;
}

// 0x00456418: ZDrawBuffer::GetRender (8 bytes)
ZRender *ZDrawBuffer::GetRender() { return m_pRender; }

// 0x00456420: ZDrawBuffer::GetViewBase (8 bytes)
ZOldViewBase *ZDrawBuffer::GetViewBase() const { return m_pViewBase; }

