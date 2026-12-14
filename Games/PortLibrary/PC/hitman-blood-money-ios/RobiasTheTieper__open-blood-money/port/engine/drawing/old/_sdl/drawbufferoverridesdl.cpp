// The draw buffer's port behaviour, kept out of the game source
// (port/overrides.json, docs/development/port/overrides.md): the launcher's widescreen HUD
// anchoring moves sprite arrays sideways (ZOSD sets the shift per element).
#include "engine/drawing/old/zdrawbuffer.h"
#include "engine/drawing/old/zolddrawbase.h"
#include "engine/drawing/renderbase.h"
#include "engine/system/sysinterface.h"
#include "engine/fysix/fysix_vector.h"
#include "hitman3/gui/_sdl/hudanchorsdl.h"

float g_fPortSpriteShiftX = 0.0f;

// Port copy of 0x00278224: ZDrawBuffer::DrawSpriteArray (180 bytes) (src/engine/drawing/old/zdrawbuffer.cpp)
ZPrimInstViewEntry *ZDrawBuffer::DrawSpriteArray(uint32 lPrim, SSpriteArray *pSpriteArray, const float *m0, const float *p0, uint8 lPriority, bool bLocal, uint32 lDrawMask)
{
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
    // Port: the widescreen HUD anchoring.
    pPrimInstViewEntry->m_pOverrideMatrix->p0[0] += g_fPortSpriteShiftX * p0[2];
    return pPrimInstViewEntry;
}
