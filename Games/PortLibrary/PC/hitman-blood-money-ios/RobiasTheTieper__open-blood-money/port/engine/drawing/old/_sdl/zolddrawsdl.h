#ifndef OPENBLOOD_PORT_ENGINE_DRAWING_OLD__SDL_ZOLDDRAWSDL_H
#define OPENBLOOD_PORT_ENGINE_DRAWING_OLD__SDL_ZOLDDRAWSDL_H

#include "engine/drawing/old/zolddrawbase.h"

namespace Animation {
struct Model;
}
struct SBoneDefinition;

class ZOldDrawSDL : public ZOldDrawBase {
public:
    ZOldDrawSDL();
    virtual ~ZOldDrawSDL();
    virtual ZRenderViewBase *NewView(ZRender *pRender, uint32 lViewNumber, uint32 lViewId);
    virtual void UpdateAnimatedTextures();
    virtual void UpdateDynamic();
    virtual void Update(ZRender *pUpdateRender);
    virtual bool GeomCreate(ZGeomDrawEntry *pGeomDrawEntry);
    virtual void GeomFree(ZGeomDrawEntry *pGeomDrawEntry);
    virtual bool PrimInstanceCreate(ZPrimInstDrawEntry *pPrimInstDrawEntry, const SPrims *pPrim, ZGeomDrawEntry *pGeomDrawEntry);
    virtual void PrimInstanceFree(ZPrimInstDrawEntry *pPrimInstDrawEntry);
    virtual void UpdateBoneModifiers();
    virtual void UpdateLight();
    virtual void CreatePrettyLightsBuffer(ZGeomDrawEntry *pGeomDrawEntry, ZBaseGeom **pLights, uint32 lNrLights, float *vAmbientColor, float *vDirectionColor,
        float *vDirection);
    using ZOldDrawBase::CreateDefaultBones;
    virtual void CreateDefaultBones(ZGeomDrawEntry *pGeomDrawEntry, bool bFirstTime, uint32 lFirstBoneNum);
    virtual void DrawShadow(const ZBaseGeom *pLight, const ZBaseGeom *pCaster, const ZBaseGeom **pReceivers, uint32 lNrReceivers);
    void QueueShadow(const ZBaseGeom *pLight, const ZBaseGeom *pCaster, float fAlpha);

    void UpdateBoneModifiersIK(ZGeomDrawEntry *pRenderEntryBones);
    void UpdateBoneModifiersIKH0(ZGeomDrawEntry *pRenderEntryBones);
    void UpdateBoneModifiersIKH1(ZGeomDrawEntry *pRenderEntryBones);
    void UpdateBoneModifiersIKH2(ZGeomDrawEntry *pRenderEntryBones);
    void FinishBones(ZGeomDrawEntry *pRenderEntryBones, ZGEOM *pGeom, ZBoneModifyBase *pBoneModify, Animation::Model *pModel, const SBoneDefinition *pBoneDefinition);
    void CreateDeformBones();
    void UpdateStaticLights(ZGeomDrawEntry *pGeomDrawEntry);

private:
    void UpdateDynamicBeforeDraw();

    // Set when UpdateDynamic already ran for the draw list being built, so the
    // call from ZRenderSDL::Flip does not run it a second time that frame.
    bool m_bDynamicUpdatedForDraw;
};

#endif
