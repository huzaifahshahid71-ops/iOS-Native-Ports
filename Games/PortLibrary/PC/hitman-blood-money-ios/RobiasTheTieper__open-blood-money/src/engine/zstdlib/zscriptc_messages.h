#ifndef OPENBLOOD_INCLUDE_ENGINE_ZSTDLIB_ZSCRIPTC_MESSAGES_H
#define OPENBLOOD_INCLUDE_ENGINE_ZSTDLIB_ZSCRIPTC_MESSAGES_H

#ifdef __cplusplus
extern "C" {
#endif

typedef unsigned short ZMSG;
extern unsigned short ZMSG_Sizes[831];
int GetMessageBodySize(ZMSG msg);

#ifdef __cplusplus
}

// Well-known script and engine message IDs (registered in ZMSG_Sizes / script SDK).
static const ZMSG ZMSG_LnkAnimEnd = 0x803;
static const ZMSG ZMSG_CamLeaveCamera = 0x805;
static const ZMSG ZMSG_CamEnterCamera = 0x806;
static const ZMSG ZMSG_GiveAllItems = 0x807;
static const ZMSG ZMSG_ObjectVisible = 0x808;
static const ZMSG ZMSG_ObjectNotVisible = 0x809;
static const ZMSG ZMSG_FrameStart = 0x80a;
static const ZMSG ZMSG_FrameEnd = 0x80b;
static const ZMSG ZMSG_ScarySound = 0x80f;
static const ZMSG ZMSG_DinnerIsServed = 0x810;
static const ZMSG ZMSG_HitmanChangeClothes = 0x81f;
static const ZMSG ZMSG_CutSequenceStartScene = 0x820;
static const ZMSG ZMSG_EnterMirror = 0x825;
static const ZMSG ZMSG_ExitMirror = 0x826;
static const ZMSG ZMSG_RequestDoorClose = 0x82a;
static const ZMSG ZMSG_DoorClose = 0x82b;
static const ZMSG ZMSG_RequestDoorOpen = 0x82f;
static const ZMSG ZMSG_CheckInsideEnter = 0x831;
static const ZMSG ZMSG_CheckInsideLeave = 0x832;
static const ZMSG ZMSG_ActorHeroCheckInsideEnter = 0x839;
static const ZMSG ZMSG_ActorHeroCheckInsideReactivate = 0x83a;
static const ZMSG ZMSG_ScriptLnkUBAnimEnd = 0x845;
static const ZMSG ZMSG_InitiateFrisk = 0x846;
static const ZMSG ZMSG_FriskAccessGranted = 0x847;
static const ZMSG ZMSG_AccessDenied = 0x848;
static const ZMSG ZMSG_InvalidClothDenyMsg = 0x849;
static const ZMSG ZMSG_AccessGranted = 0x84a;
static const ZMSG ZMSG_SurrendWeapon = 0x84b;
static const ZMSG ZMSG_HideSurrendWeaponAction = 0x84c;
static const ZMSG ZMSG_ShowSurrendWeaponAction = 0x84d;
static const ZMSG ZMSG_StopFollowFriskTarget = 0x84e;
static const ZMSG ZMSG_ActionShow = 0x84f;
static const ZMSG ZMSG_ActionHide = 0x850;
static const ZMSG ZMSG_FireAlarm = 0x85d;
static const ZMSG ZMSG_InventoryOwnerDied = 0x865;
static const ZMSG ZMSG_InventoryOwnerAwake = 0x866;
static const ZMSG ZMSG_InventoryOwnerUnconscious = 0x867;
static const ZMSG ZMSG_Activate = 0x868;
static const ZMSG ZMSG_BreakUtilBox = 0x86b;
static const ZMSG ZMSG_UtilBoxRepaired = 0x86c;
static const ZMSG ZMSG_UtilBoxLidOpened = 0x86d;
static const ZMSG ZMSG_CutSequenceEnd = 0x89c;
static const ZMSG ZMSG_M04_StartSedating = 0x89e;
static const ZMSG ZMSG_M04_StartWakeUp = 0x8a2;
static const ZMSG ZMSG_ItemPlaced = 0x8b4;
static const ZMSG ZMSG_ObjectVisibleUpdate = 0x922;
static const ZMSG ZMSG_EnterHumanShieldState = 0x924;
static const ZMSG ZMSG_EnterZombieState = 0x928;
static const ZMSG ZMSG_ActorDropItemsInHands = 0x92a;
static const ZMSG ZMSG_ActorUnconscious = 0x92d;
static const ZMSG ZMSG_ActorDead = 0x92e;
static const ZMSG ZMSG_ActorHurt = 0x92f;
static const ZMSG ZMSG_ResumeFromZombie = 0x931;
static const ZMSG ZMSG_Disarm = 0x932;
static const ZMSG ZMSG_HM3HitObject = 0x947;
static const ZMSG ZMSG_CheatZombie = 0x952;
static const ZMSG ZMSG_WND_MESSAGE = 0x8000;
#endif

#endif
