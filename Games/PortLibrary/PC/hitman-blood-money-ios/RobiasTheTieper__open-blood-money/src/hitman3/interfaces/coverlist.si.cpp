#include "hitman3/background/hm3coverlist.h"
#include "engine/enginedata/eventbuffer.h"
#include "engine/ScriptInterfaces/v3.h"
#include "engine/zstdlib/zmath.h"

// 0x0040f400: Coverlist__Releasecover (88 bytes)
void Coverlist__Releasecover(REF Ref, sCover &cover) {
    if (cover.indx != -1) {
        ZHM3CoverList *pList = static_cast<ZHM3CoverList *>(ZEventBuffer::Instance().ConvEventRefToPtr(Ref));
        if (pList) {
            pList->ReleaseCover(cover.indx);
            cover.indx = -1;
        }
    }
}

// 0x0040f458: Coverlist__Checkcoverfrompos (216 bytes)
sCover Coverlist__Checkcoverfrompos(REF Ref, REF rMe, v3 threatPos, float fMaxDistance, eDirection eDir) {
    sCover cover;
    cover.indx = -1;
    ZHM3CoverList *pList = static_cast<ZHM3CoverList *>(ZEventBuffer::Instance().ConvEventRefToPtr(Ref));
    if (pList)
        cover.indx = pList->GetBestCoverIndx(rMe, &threatPos.x, fMaxDistance, eDir, 0);
    return cover;
}

// 0x0040f530: Coverlist__Getbestcoverfrompos (260 bytes)
sCover Coverlist__Getbestcoverfrompos(REF Ref, REF rMe, v3 threatPos, float fMaxDistance, eDirection eDir) {
    sCover cover;
    cover.indx = -1;
    ZHM3CoverList *pList = static_cast<ZHM3CoverList *>(ZEventBuffer::Instance().ConvEventRefToPtr(Ref));
    if (pList) {
        cover.indx = pList->GetBestCoverIndx(rMe, &threatPos.x, fMaxDistance, eDir, 0);
        if (cover.indx != -1)
            pList->OccupyCover(cover.indx, rMe, 0);
    }
    return cover;
}

// 0x0040f634: Coverlist__Getbestcover (204 bytes)
sCover Coverlist__Getbestcover(REF Ref, REF rMe, REF rThreat, float fMaxDistance, eDirection eDir) {
    sCover cover;
    cover.indx = -1;
    ZHM3CoverList *pList = static_cast<ZHM3CoverList *>(ZEventBuffer::Instance().ConvEventRefToPtr(Ref));
    if (pList)
        cover.indx = pList->GetBestCoverIndx(rMe, rThreat, fMaxDistance, eDir);
    return cover;
}

// 0x0040f700: Coverlist__Getcoverindexesaroundpos (140 bytes)
int Coverlist__Getcoverindexesaroundpos(REF Ref, v3 pos, float fMaxDistance, int maxIndexes, int &array) {
    ZHM3CoverList *pList = static_cast<ZHM3CoverList *>(ZEventBuffer::Instance().ConvEventRefToPtr(Ref));
    if (pList)
        return pList->getCoversIndexesAroundPos(&pos.x, fMaxDistance, maxIndexes, &array);
    return 0;
}

// 0x0040f78c: Coverlist__Getpisscover (172 bytes)
sCover Coverlist__Getpisscover(REF Ref, REF rMe, float fMaxDistance) {
    sCover cover;
    cover.indx = -1;
    ZHM3CoverList *pList = static_cast<ZHM3CoverList *>(ZEventBuffer::Instance().ConvEventRefToPtr(Ref));
    if (pList)
        cover.indx = pList->GetPissCoverIndx(rMe, fMaxDistance);
    return cover;
}

// 0x0040f838: Coverlist__Getpissposdir (112 bytes)
void Coverlist__Getpissposdir(REF Ref, REF rMe, sCover &cover) {
    ZHM3CoverList *pList = static_cast<ZHM3CoverList *>(ZEventBuffer::Instance().ConvEventRefToPtr(Ref));
    if (pList) {
        ZHM3CoverPoint *pPoint = pList->GetCoverPoint(cover.indx);
        if (pPoint)
            pPoint->GetPissPosDir(rMe, cover);
    }
}

// 0x0040f8a8: Coverlist__Getcoverposdir (100 bytes)
void Coverlist__Getcoverposdir(REF Ref, sCover &cover) {
    ZHM3CoverList *pList = static_cast<ZHM3CoverList *>(ZEventBuffer::Instance().ConvEventRefToPtr(Ref));
    if (pList) {
        ZHM3CoverPoint *pPoint = pList->GetCoverPoint(cover.indx);
        if (pPoint)
            pPoint->GetCoverPosDir(cover, 0);
    }
}

// 0x0040f90c: Coverlist__Getcoverposdir_Pos (120 bytes)
void Coverlist__Getcoverposdir_Pos(REF Ref, sCover &cover, v3 pos) {
    ZHM3CoverList *pList = static_cast<ZHM3CoverList *>(ZEventBuffer::Instance().ConvEventRefToPtr(Ref));
    if (pList) {
        ZHM3CoverPoint *pPoint = pList->GetCoverPoint(cover.indx);
        if (pPoint)
            pPoint->GetCoverPosDir(cover, &pos.x);
    }
}

// 0x0040f984: Coverlist__Getcoverposition (160 bytes)
v3 Coverlist__Getcoverposition(REF Ref, int indx, REF rOwner, v3 pos) {
    sCover cover;
    ZHM3CoverList *pList = static_cast<ZHM3CoverList *>(ZEventBuffer::Instance().ConvEventRefToPtr(Ref));
    if (pList) {
        ZHM3CoverPoint *coverPoint = pList->GetCoverPoint(indx);
        if (coverPoint)
            coverPoint->GetCoverPosDir(cover, &pos.x);
    }
    return cover.position;
}

// 0x0040fa24: Coverlist__Getshootposdir (116 bytes)
void Coverlist__Getshootposdir(REF Ref, sCover &cover, unsigned char bDefensive) {
    ZHM3CoverList *pList = static_cast<ZHM3CoverList *>(ZEventBuffer::Instance().ConvEventRefToPtr(Ref));
    if (pList) {
        ZHM3CoverPoint *pPoint = pList->GetCoverPoint(cover.indx);
        if (pPoint)
            pPoint->GetShootPosDir(cover, 0, bDefensive);
    }
}

// 0x0040fa98: Coverlist__Getshootposdir_Pos (136 bytes)
void Coverlist__Getshootposdir_Pos(REF Ref, sCover &cover, v3 pos, unsigned char bDefensive) {
    ZHM3CoverList *pList = static_cast<ZHM3CoverList *>(ZEventBuffer::Instance().ConvEventRefToPtr(Ref));
    if (pList) {
        ZHM3CoverPoint *pPoint = pList->GetCoverPoint(cover.indx);
        if (pPoint)
            pPoint->GetShootPosDir(cover, &pos.x, bDefensive);
    }
}

// 0x0040fb20: Coverlist__Getintermediateposition (268 bytes)
v3 Coverlist__Getintermediateposition(REF Ref, sCover cover, v3 myPos, v3 targetPos, float stepLength) {
    v3 intermediatePos;
    ZHM3CoverList *pList = static_cast<ZHM3CoverList *>(ZEventBuffer::Instance().ConvEventRefToPtr(Ref));
    v3copy(&intermediatePos.x, &targetPos.x);
    if (pList) {
        ZHM3CoverPoint *coverPoint = pList->GetCoverPoint(cover.indx);
        if (coverPoint)
            coverPoint->GetIntermediatePos(&myPos.x, &targetPos.x, stepLength, &intermediatePos.x);
    }
    return intermediatePos;
}

