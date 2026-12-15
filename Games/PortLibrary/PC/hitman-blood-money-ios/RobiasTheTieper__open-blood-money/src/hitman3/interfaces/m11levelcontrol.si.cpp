#include "hitman3/interfaces/m11levelcontrol.si.h"
#include "hitman3/characters/hm3items.h"
#include "hitman3/characters/hm3actor.h"

static inline ZHM3LevelControlM11 *GetLevelControlM11() {
    return static_cast<ZHM3LevelControlM11 *>(GetHM3GameData()->GetLevelControl());
}

// 0x0041200c: M11Levelcontrol__Additemforcolicheck (196 bytes)
void M11Levelcontrol__Additemforcolicheck(REF rItem, REF rActor, float fLength) {
    ZHM3Item *pItem = static_cast<ZHM3Item *>(ZGEOM::RefToPtr(rItem));
    ZGEOM *pGeom = ZGEOM::RefToPtr(rActor);
    ZHM3LevelControlM11 *pLevelControl = GetLevelControlM11();
    if (pItem && pLevelControl && pGeom && IsGeomType<ZHM3Actor>(pGeom))
        pLevelControl->AddItemForColiCheck(pItem, static_cast<ZHM3Actor *>(pGeom), fLength);
}

// 0x004120d0: M11Levelcontrol__Removeitemforcolicheck (64 bytes)
void M11Levelcontrol__Removeitemforcolicheck(REF rItem) {
    ZHM3Item *pItem = static_cast<ZHM3Item *>(ZGEOM::RefToPtr(rItem));
    ZHM3LevelControlM11 *pLevelControl = GetLevelControlM11();
    if (pItem && pLevelControl)
        pLevelControl->RemoveItemForColiCheck(pItem);
}

// 0x00412110: M11Levelcontrol__Activatecoliforactor (140 bytes)
void M11Levelcontrol__Activatecoliforactor(REF rActor) {
    ZGEOM *pGeom = ZGEOM::RefToPtr(rActor);
    ZHM3LevelControlM11 *pLevelControl = GetLevelControlM11();
    if (pLevelControl && pGeom && IsGeomType<ZHM3Actor>(pGeom))
        pLevelControl->ActivateColiForActor(static_cast<ZHM3Actor *>(pGeom));
}

// 0x0041219c: M11Levelcontrol__Deactivatecoliforactor (140 bytes)
void M11Levelcontrol__Deactivatecoliforactor(REF rActor) {
    ZGEOM *pGeom = ZGEOM::RefToPtr(rActor);
    ZHM3LevelControlM11 *pLevelControl = GetLevelControlM11();
    if (pLevelControl && pGeom && IsGeomType<ZHM3Actor>(pGeom))
        pLevelControl->DeActivateColiForActor(static_cast<ZHM3Actor *>(pGeom));
}

// 0x00412228: M11Levelcontrol__Setarranger (116 bytes)
void M11Levelcontrol__Setarranger(REF rActor) {
    ZGEOM *pGeom = ZGEOM::RefToPtr(rActor);
    ZHM3LevelControlM11 *pLevelControl = GetLevelControlM11();
    if (pLevelControl && pGeom && IsGeomType<ZHM3Actor>(pGeom))
        pLevelControl->SetArranger(static_cast<ZHM3Actor *>(pGeom));
}

// 0x0041229c: M11Levelcontrol__Setangel (116 bytes)
void M11Levelcontrol__Setangel(REF rActor) {
    ZGEOM *pGeom = ZGEOM::RefToPtr(rActor);
    ZHM3LevelControlM11 *pLevelControl = GetLevelControlM11();
    if (pLevelControl && pGeom && IsGeomType<ZHM3Actor>(pGeom))
        pLevelControl->SetAngel(static_cast<ZHM3Actor *>(pGeom));
}

// 0x00412310: M11Levelcontrol__Usecomputer (84 bytes)
void M11Levelcontrol__Usecomputer(REF rComputer, unsigned char bPlayFullAnim) {
    ZGEOM *pComputer = ZGEOM::RefToPtr(rComputer);
    ZHitman3 *pHitman = GetHM3GameData()->GetHitman();
    if (pHitman && pComputer)
        pHitman->StartActionUseComputer(pComputer, bPlayFullAnim);
}

// 0x00412364: M11Levelcontrol__Throwknife (56 bytes)
void M11Levelcontrol__Throwknife(REF rKnife) {
    ZHM3LevelControlM11 *pLevelControl = GetLevelControlM11();
    if (pLevelControl)
        pLevelControl->ThrowKnife(rKnife);
}

// 0x0041239c: M11Levelcontrol__Operateprojector (68 bytes)
void M11Levelcontrol__Operateprojector(REF rSwitch) {
    ZGEOM *pSwitch = ZGEOM::RefToPtr(rSwitch);
    ZHitman3 *pHitman = GetHM3GameData()->GetHitman();
    if (pHitman && pSwitch)
        pHitman->StartActionUseSwitch(pSwitch, ZHM3ActionControl::eUseSwitch, false);
}

// 0x004123e0: M11Levelcontrol__Startprojector (64 bytes)
void M11Levelcontrol__Startprojector(unsigned char bStartProjector) {
    ZHM3LevelControlM11 *pLevelControl = GetLevelControlM11();
    ZHitman3 *pHitman = GetHM3GameData()->GetHitman();
    if (pLevelControl && pHitman)
        pLevelControl->StartProjector(bStartProjector != 0);
}

// 0x00412420: M11Levelcontrol__Removefromwaterbox (56 bytes)
void M11Levelcontrol__Removefromwaterbox(REF rActor) {
    ZHM3LevelControlM11 *pLevelControl = GetLevelControlM11();
    if (pLevelControl && rActor)
        pLevelControl->RemoveFromWaterBox(rActor);
}

// 0x00412458: M11Levelcontrol__Karoketimeplayed (56 bytes)
float M11Levelcontrol__Karoketimeplayed() {
    ZHM3LevelControlM11 *pLevelControl = GetLevelControlM11();
    if (pLevelControl)
        return pLevelControl->KarokeTimePlayed();
    return 0.0f;
}

// 0x00412490: M11Levelcontrol__Disablecrowdframeupdate (60 bytes)
void M11Levelcontrol__Disablecrowdframeupdate(unsigned char bDisable) {
    ZHM3LevelControlM11 *pLevelControl = GetLevelControlM11();
    if (pLevelControl)
        pLevelControl->DisableCrowdFrameupdate(bDisable);
}

