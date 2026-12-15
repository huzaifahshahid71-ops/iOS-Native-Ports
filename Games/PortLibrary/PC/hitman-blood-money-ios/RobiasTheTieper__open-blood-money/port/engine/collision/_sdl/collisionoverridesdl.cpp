// Port replacement of ZCollisionBase::FindMaterialDescriptor
// (src/engine/collision/old/zcollisionbaseold.cpp, 0x001514e0).
//
// On PC (0x004bba00), FindMaterialDescriptor looks up the primitive's own
// material_id directly in the .MAT table (+0x18) instead of reading the
// diffuse texture's m_lMaterialDescription. Reading the texture breaks both
// untextured collision surfaces (e.g. water volumes with no diffuse map) and
// diffuse textures shared by materials with different surface types.
#include "engine/collision/old/zcollisionbaseold.h"
#include "engine/drawing/renderbase.h"
#include "engine/drawing/zprimcontrolbase.h"
#include "engine/drawing/old/ztexturebase.h"
#include "hitman3/hitman3/_ps2/startup.h"
#include "engine/system/_sdl/pcdata/pcdata.h"
#include "engine/system/_sdl/pcdata/pcprims.h"

uint32 ZCollisionBase::FindMaterialDescriptor(uint32 lPrim) const
{
    if (!lPrim) {
        return 1;
    }
    if (PcDataActive()) {
        const uint32 lDesc = PcPrimMaterialDescription(lPrim);
        if (lDesc) {
            return lDesc;
        }
    }
    const SPrims *pPrim = static_cast<const SPrims *>(g_pRenderDll->m_pPrimControl->GetPrimData(lPrim));
    if (pPrim->lType == PRIMTYPE_STRIPS || pPrim->lType == PRIMTYPE_STRIPS_DOT3 || pPrim->lType == PRIMTYPE_BONE_STRIPS) {
        if (pPrim->lTextureId) {
            const ZTexturePS2 *pTexture = static_cast<const ZTexturePS2 *>(g_pRenderDll->GetTexture(pPrim->lTextureId));
            return pTexture->m_lMaterialDescription;
        }
        return 1;
    }
    return 1;
}
