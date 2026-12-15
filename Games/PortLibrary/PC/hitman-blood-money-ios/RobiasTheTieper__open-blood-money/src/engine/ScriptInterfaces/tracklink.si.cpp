#include "engine/ScriptInterfaces/tracklink.si.h"
#include "engine/geomsbase/zgeom.h"
#include "engine/geomsextend/zlnkobj.h"
#include "engine/animation/animation.h"
#include "engine/zstdlib/zmath.h"
#include "engine/enginedata/geombuffer.h"
#include "engine/geomsextend/zactor.h"

// The original zmath.h inlined its three-component vector copy; the recovered
// header keeps only the out-of-line declarations.
// 0x0026c32c: GetZLNKOBJ (100 bytes)
ZLNKOBJ *GetZLNKOBJ(REF Ref) {
    ZGEOM *pGeom = ZGEOM::RefToPtr(Ref);
    if (pGeom == 0)
        return 0;
    if (!IsGeomType<ZLNKOBJ>(pGeom))
        pGeom = 0;
    return static_cast<ZLNKOBJ *>(pGeom);
}

// 0x0026c390: Zlink__Stopallanims (56 bytes)
void Zlink__Stopallanims(REF Ref) {
    ZLNKOBJ *pLink = GetZLNKOBJ(Ref);
    if (pLink)
        pLink->StopAllAnims(false);
}

// 0x0026c3c8: Zlink__Stopubanims (52 bytes)
void Zlink__Stopubanims(REF Ref) {
    ZLNKOBJ *pLink = GetZLNKOBJ(Ref);
    if (pLink)
        pLink->StopUBAnims();
}

// 0x0026c3fc: Zlink__Getanim (88 bytes)
anim Zlink__Getanim(REF Ref, const char *animName) {
    ZLNKOBJ *pLink = static_cast<ZLNKOBJ *>(ZGEOM::RefToPtr(Ref));
    anim result = 0;
    if (pLink) {
        ZAnimVariationHandle handle;
        handle.iIndex = -1;
        result = pLink->GetAnimVariationHandle(handle, animName) > 0 ? handle.iIndex : -1;
    }
    return result;
}

// 0x0026c454: Zlink__Checkanimrunning (68 bytes)
unsigned char Zlink__Checkanimrunning(REF Ref, int animId) {
    ZLNKOBJ *pLink = GetZLNKOBJ(Ref);
    bool running = false;
    if (pLink)
        running = pLink->GetActiveAnimation(animId) != 0;
    return running;
}

// 0x0026c498: Zlink__Getnumberofframes (84 bytes)
int Zlink__Getnumberofframes(REF Ref, anim avhIndex) {
    ZLNKOBJ *pLink = GetZLNKOBJ(Ref);
    if (pLink == 0)
        return -1;
    ZAnimVariationHandle handle;
    handle.iIndex = avhIndex;
    Animation::Header *pHeader = pLink->GetAnimHeaderFromVariation(handle);
    if (pHeader == 0)
        return -1;
    return pHeader->m_Frames - 1;
}

// 0x0026c4ec: Zlink__Playanimsegment (156 bytes)
int Zlink__Playanimsegment(REF Ref, anim avhIndex, int mode, float from, float to, float speed) {
    ZLNKOBJ *pLinkObj = GetZLNKOBJ(Ref);
    if (pLinkObj == 0)
        return 0;
    if (avhIndex == -1)
        return 0;
    ZAnimVariationHandle handle;
    handle.iIndex = avhIndex;
    Animation::Header *pAnimHeader = pLinkObj->GetAnimHeaderFromVariation(handle);
    return pLinkObj->PlayAnimSegment(pAnimHeader, mode, from, to, speed);
}

// 0x0026c588: Zlink__Canplayanim (208 bytes)
unsigned char Zlink__Canplayanim(REF Ref, anim avhIndex, int mode) {
    unsigned char bCanPlay = 0;
    ZLNKOBJ *pLinkObj = GetZLNKOBJ(Ref);
    if (pLinkObj == 0)
        return bCanPlay;
    if (!IsGeomType<ZIKLNKOBJ>(pLinkObj))
        return bCanPlay;
    ZAnimVariationHandle handle;
    handle.iIndex = avhIndex;
    Animation::Header *pAnimHeader = pLinkObj->GetAnimHeaderFromVariation(handle);
    int32 iAnimIndex = Animation::ToIndex(pAnimHeader);
    if (iAnimIndex < 0)
        return bCanPlay;
    if (pAnimHeader == 0)
        return bCanPlay;
    bCanPlay = static_cast<ZIKLNKOBJ *>(pLinkObj)->CanPlayAnimSegment(
        pAnimHeader, 0.0f, static_cast<float>(pAnimHeader->m_Frames - 1),
        (mode & ANIMCON_Mirror) != 0);
    return bCanPlay;
}

// 0x0026c658: Zlink__Canplayanimsegment (208 bytes)
unsigned char Zlink__Canplayanimsegment(REF Ref, anim avhIndex, float from, float to, float fHeight, float fLength) {
    unsigned char bCanPlay = 0;
    ZLNKOBJ *pLinkObj = GetZLNKOBJ(Ref);
    if (pLinkObj == 0)
        return bCanPlay;
    if (!IsGeomType<ZIKLNKOBJ>(pLinkObj))
        return bCanPlay;
    ZAnimVariationHandle handle;
    handle.iIndex = avhIndex;
    Animation::Header *pAnimHeader = pLinkObj->GetAnimHeaderFromVariation(handle);
    int32 ah = Animation::ToIndex(pAnimHeader);
    if (ah == -1)
        return bCanPlay;
    bCanPlay = static_cast<ZIKLNKOBJ *>(pLinkObj)->CanPlayAnimSegment(pAnimHeader, from, to, false);
    return bCanPlay;
}

// 0x0026c728: Zlink__Playaniminterpolated (412 bytes)
int Zlink__Playaniminterpolated(REF Ref, anim avhIndex, v3 pos, v3 dir, float fLand, float start, float end, float speed, int mode) {
    ZLNKOBJ *pLinkObj = GetZLNKOBJ(Ref);
    if (pLinkObj == 0)
        return 0;
    ZAnimVariationHandle handle;
    handle.iIndex = avhIndex;
    Animation::Header *pAnimHeader = pLinkObj->GetAnimHeaderFromVariation(handle);
    int32 ah = Animation::ToIndex(pAnimHeader);
    if (ah == -1)
        return 0;
    V3 vEndFacing;
    v3copy(vEndFacing, &dir.x);
    vneg(vEndFacing);
    int32 iAnimID = 0;
    if (ah >= 0) {
        iAnimID = pLinkObj->PlayAnimSegment(pAnimHeader, mode, start, end, speed);
        if (iAnimID != 0) {
            M33 mDest;
            createmat(mDest, vEndFacing, 0);
            float fEndFrame = fLand < 0.0f ? static_cast<float>(pAnimHeader->m_Frames - 1) : fLand;
            pLinkObj->SetActiveAnimDestination(mDest, &pos.x, fEndFrame);
        }
    }
    return iAnimID;
}

// 0x0026c8c4: Zlink__Setactiveanimdest (204 bytes)
int Zlink__Setactiveanimdest(REF Ref, v3 pos, v3 dir, float frame) {
    V3 vEndFacing;
    v3copy(vEndFacing, &dir.x);
    vneg(vEndFacing);
    M33 mDest;
    createmat(mDest, vEndFacing, 0);
    ZLNKOBJ *pLinkObj = GetZLNKOBJ(Ref);
    pLinkObj->SetActiveAnimDestination(mDest, &pos.x, frame);
    return 0;
}

// 0x0026c990: Zlink__Getactiveanimdest (80 bytes)
int Zlink__Getactiveanimdest(REF Ref, v3 &pos, v3 &dir) {
    M33 mDest;
    ZLNKOBJ *pLinkObj = GetZLNKOBJ(Ref);
    int result = pLinkObj->GetActiveAnimDestination(mDest, &pos.x);
    vneg(&dir.x);
    return result;
}

// 0x0026c9e0: Zlink__Lockfacing (208 bytes)
void Zlink__Lockfacing(REF Ref, REF rObj) {
    ZLNKOBJ *pLinkObj = GetZLNKOBJ(Ref);
    if (!IsGeomType<ZIKLNKOBJ>(pLinkObj))
        return;
    // The original tests the resolved link object for null a second time
    // through a separate handle before using it.
    ZLNKOBJ *pFacingLink = pLinkObj;
    ZIKLNKOBJ *pIKLinkObj = static_cast<ZIKLNKOBJ *>(pFacingLink);
    if (rObj != 0 && pFacingLink != 0 && ZGeomBuffer::m_Instance->GeomRefToBasePtr(rObj) != 0)
        pIKLinkObj->SetFacingTarget(rObj, 0.0f, 0);
    else
        pIKLinkObj->RemoveFacingTarget(0.0f, 0);
}

// 0x0026cab0: Zlink__Getmetakeyframenr (116 bytes)
int Zlink__Getmetakeyframenr(REF Ref, anim avhIndex, eMeta nMetaValue) {
    ZLNKOBJ *pLinkObj = static_cast<ZLNKOBJ *>(ZGEOM::RefToPtr(Ref));
    if (pLinkObj == 0)
        return -1;
    ZAnimVariationHandle handle;
    handle.iIndex = avhIndex;
    Animation::Header *pAnimHeader = pLinkObj->GetAnimHeaderFromVariation(handle);
    int nFrame = -1;
    if (pAnimHeader)
        nFrame = Animation::manager->GetFrameFromMetaValue(pAnimHeader->m_MetaDataOffset, nMetaValue, 0);
    return nFrame;
}

// 0x0026cb24: Zlink__Getmetakeynrframenr (256 bytes)
int Zlink__Getmetakeynrframenr(REF Ref, anim avhIndex, eMeta nMetaValue, int iNum) {
    if (iNum < 0)
        return -1;
    ZLNKOBJ *pLinkObj = static_cast<ZLNKOBJ *>(ZGEOM::RefToPtr(Ref));
    if (pLinkObj == 0)
        return -1;
    ZAnimVariationHandle handle;
    handle.iIndex = avhIndex;
    Animation::Header *pAnimHeader = pLinkObj->GetAnimHeaderFromVariation(handle);
    int nFrame = -1;
    if (pAnimHeader != 0 && Animation::manager != 0) {
        Animation::ZMetaKey *pMetaData = Animation::manager->GetMetaKeyData(pAnimHeader->m_MetaDataOffset);
        int length = Animation::manager->GetMetaKeyDataLength(pAnimHeader->m_MetaDataOffset);
        if (iNum >= length)
            return -1;
        int j = 0;
        for (uint32 i = 0; i < length; i++) {
            Animation::ZMetaKey &meta = pMetaData[i];
            if (meta.lValue == nMetaValue) {
                if (j == iNum) {
                    nFrame = meta.lFrame;
                    break;
                }
                j++;
            }
        }
    }
    return nFrame;
}

// 0x0026cc24: Zlink__Getanimendpoint (204 bytes)
unsigned char Zlink__Getanimendpoint(REF Ref, anim avhIndex, REF rArrow, v3 &vEndPoint) {
    ZGEOM *pGeom = ZGEOM::RefToPtr(rArrow);
    ZLNKOBJ *pLinkObj = static_cast<ZLNKOBJ *>(ZGEOM::RefToPtr(Ref));
    if (pLinkObj == 0)
        return 0;
    ZAnimVariationHandle handle;
    handle.iIndex = avhIndex;
    Animation::Header *pAnimHeader = pLinkObj->GetAnimHeaderFromVariation(handle);
    if (pGeom == 0 || pAnimHeader == 0)
        return 0;
    V3 vCycleDist;
    v3copy(vCycleDist, pAnimHeader->m_CycleDist);
    pGeom->GetRootPoint(vCycleDist);
    vEndPoint.x = vCycleDist[0];
    vEndPoint.y = vCycleDist[1];
    vEndPoint.z = vCycleDist[2];
    return 1;
}

// 0x0026ccf0: Zlink__Getmetakeyframenrfrommetastring (116 bytes)
int Zlink__Getmetakeyframenrfrommetastring(REF Ref, anim avhIndex, const char *sMetaString) {
    ZLNKOBJ *pLinkObj = static_cast<ZLNKOBJ *>(ZGEOM::RefToPtr(Ref));
    if (pLinkObj == 0)
        return -1;
    ZAnimVariationHandle handle;
    handle.iIndex = avhIndex;
    Animation::Header *pAnimHeader = pLinkObj->GetAnimHeaderFromVariation(handle);
    int nFrame = -1;
    if (pAnimHeader)
        nFrame = Animation::manager->GetFrameFromMetaString(pAnimHeader->m_MetaDataOffset, sMetaString, 0);
    return nFrame;
}

// 0x0026cd64: Zlink__Setholdweaponubanim (116 bytes)
void Zlink__Setholdweaponubanim(REF Ref, anim avhIndex) {
    ZLNKOBJ *pLinkObj = GetZLNKOBJ(Ref);
    if (pLinkObj) {
        ZAnimVariationHandle handle;
        handle.iIndex = avhIndex;
        Animation::Header *pAnimHeader = pLinkObj->GetAnimHeaderFromVariation(handle);
        int32 ah = Animation::ToIndex(pAnimHeader);
        if (ah != -1)
            static_cast<ZActor *>(pLinkObj)->SetHoldWeaponUBAnim(pAnimHeader);
    }
}

