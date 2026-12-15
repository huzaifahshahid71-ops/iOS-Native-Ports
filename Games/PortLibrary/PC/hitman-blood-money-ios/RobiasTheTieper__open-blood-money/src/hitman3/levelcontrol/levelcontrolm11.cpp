#include "hitman3/characters/zhitman3actions.h"
#include "hitman3/levelcontrol/levelcontrolm11.h"
#include "engine/geomsextend/zfactoryproducer.h"
#include "engine/serializerlib/serializerstream.h"
#include "engine/system/sysinterface.h"
#include "hitman3/characters/hm3actor.h"
#include "hitman3/characters/zhitman3.h"
#include "engine/fysix/fysix_vector.h"
#include "hitman3/characters/hm3items.h"
#include "hitman3/hitman3/hm3gamedata.h"
#include "engine/enginedata/enginedatabase.h"
#include "engine/zstdlib/ccom.h"
#include "engine/audio/soundengine/sound.h"
#include "engine/geomsextend/waterbox.h"
#include "engine/geomsbase/zroom.h"
#include "hitman3/background/knifethrower.h"
#include "openblood/crt.h"
#include "engine/zstdlib/zscriptc_messages.h"
#include "engine/zstdlib/zmath.h"

static const ZMSG ZMSG_M11_SendActivateRecursive = 0x8fb;
static const ZMSG ZMSG_M11_SpittingPerson = 0x8fc;
static const ZMSG ZMSG_M11_StartKaraoke = 0x8fd;
static const ZMSG ZMSG_M11_StopKaraoke = 0x8fe;
static const ZMSG ZMSG_M11_BurnArranger = 0x903;
static const ZMSG ZMSG_M11_StartDuelMusic = 0x905;
static const ZMSG ZMSG_M11_FemaleAssassinAttacking = 0x906;

ZMessageResolver ZHM3LevelControlM11::m_msgActivate("Activate");
ZMessageResolver ZHM3LevelControlM11::m_msgKaraokeStarted("KaraokeStarted");
ZMessageResolver ZHM3LevelControlM11::m_msgDeathCutM11("msgDeathCutM11");
ZROUTCLASSINFO ZBoxPrimitive_LevelControlM11_ClassInfo("ZBoxPrimitive_LevelControlM11", sizeof(ZHM3LevelControlM11), 0, "LevelControlM11", "ZBoxPrimitive", 1, ZEventBase::ROUTCASE_FrameUpdate | ZEventBase::ROUTCASE_Command | ZEventBase::ROUTCASE_FrameUpdateWhenPaused, 0);
ZFactoryProducer<ZHM3LevelControlM11> ZHM3LevelControlM11_Producer("ZBoxPrimitive_LevelControlM11", ZBoxPrimitive_LevelControlM11_ClassInfo);
ZFactoryProducer<ZHM3LevelControlM11> ZHM3LevelControlM11_Producer2("LevelControlM11", ZBoxPrimitive_LevelControlM11_ClassInfo);
bool ZHM3LevelControlM11::s_Music_PlayKaraoke = false;

using namespace Audio::Definitions::Project::Music;

// 0x003fa3b8: ZHM3LevelControlM11::ZHM3LevelControlM11 (212 bytes)
ZHM3LevelControlM11::ZHM3LevelControlM11()
    : m_lNoDisarm(4, 0), m_rBarfingGuy(0), m_rPartyGirlArranger(0), m_lPuke(1, 0), m_lBurn(6, 0), m_bColiCheckArranger(false), m_bColiCheckAngel(false), m_pArranger(0), m_pAngel(0), m_fTimeNoDamage(0.0f), m_fWaterBoxSendTime(0.0f), m_bBurnArranger(false), m_fTimeBurnArranger(0.0f), m_rSpittingPerson(0), m_bProjectorRunning(false), m_TimeKaraokeStarted(0.0f), m_rCrowdController(0) {
    for (int i = 0; i < 3; i++) {
        m_pColiCheckItem[i] = 0;
        m_pColiCheckActor[i] = 0;
        m_fColiCheckLength[i] = 0.0f;
    }
    m_rKaraokeSinger = 0;
    m_rKaraokeVocals = 0;
    s_Music_PlayKaraoke = false;
    m_pMusicController->m_3DStartMusicRequest = Audio::Definitions::Project::Music::eSilence;
}

// 0x003fa48c: ZHM3LevelControlM11::~ZHM3LevelControlM11 (180 bytes)
ZHM3LevelControlM11::~ZHM3LevelControlM11() {}

// 0x003fa540: ZHM3LevelControlM11::~ZHM3LevelControlM11 (196 bytes)

// 0x003fa604: ZHM3LevelControlM11::Init (224 bytes)
void ZHM3LevelControlM11::Init() {
    ZHM3LevelControl::Init();
    ZLevelLinking *pLevelLinking = GetHM3GameData()->GetLevelLinking();
    if (pLevelLinking) {
        if (!pLevelLinking->IsGameInProgress()) {
            pLevelLinking->Init(0, "SingleSceneRun", false);
        }
        pLevelLinking->SetCurrentLevel("M11");
    }
    g_pEngineData->GetSceneCom()->SetVal("CutDeathM11", m_pBaseGeom->GetRef(), CCOM_TYPE_GEOMREF);
    m_msg_evM11_EscapeCutEnd = g_pEngineData->RegisterZMsg("evM11_EscapeCutEnd", 0, 0, 0);
}

// 0x003fa6e4: ZHM3LevelControlM11::Init2 (136 bytes)
void ZHM3LevelControlM11::Init2() {
    ZHM3LevelControl::Init2();
    if (g_pSysInterface->m_pSoundDll) {
        static_cast<ZDllSound *>(g_pSysInterface->m_pSoundDll)->SetMaxGraphReflections(1);
    }
    m_rCrowdController = CComRead(g_pEngineData->GetSceneCom(), "rCrowd");
}

// 0x003fa76c: ZHM3LevelControlM11::PostInit2 (72 bytes)
void ZHM3LevelControlM11::PostInit2() {
    ZHM3LevelControl::PostInit2();
    if (g_pSysInterface->m_pSoundDll) {
        m_pMusicController->Init3DMusicSoundObjects();
    }
}

// 0x003fa7b4: ZHM3LevelControlM11::LoadObject (100 bytes)
void ZHM3LevelControlM11::LoadObject(IInputSerializerStream &stream) {
    ZHM3LevelControl::LoadObject(stream);
    if (stream.IsSavedGame()) {
        stream.Exchange("ZHM3LevelControlM11::s_Music_PlayKaraoke", s_Music_PlayKaraoke);
    }
}

// 0x003fa818: ZHM3LevelControlM11::SaveObject (112 bytes)
void ZHM3LevelControlM11::SaveObject(IOutputSerializerStream &stream) {
    ZHM3LevelControl::SaveObject(stream);
    if (stream.IsSavedGame()) {
        ZToken token;
        token = stream.GetToken("ZHM3LevelControlM11::s_Music_PlayKaraoke");
        stream.Exchange(token, s_Music_PlayKaraoke);
    }
}

// 0x003fa888: ZHM3LevelControlM11::CanHMPutItemIntoElevator (260 bytes)
bool ZHM3LevelControlM11::CanHMPutItemIntoElevator(ZGEOM *pElevator) const {
    bool bRet = false;
    ZItem *pItem = GetHM3GameData()->GetHitman()->GetLHandItem();
    if (pItem && IsGeomType<ZHM3ItemContainer>(pItem)) {
        bRet = static_cast<ZHM3ItemContainer *>(pItem)->GetHM3ItemType() == eHM3M11KitchenCrate;
    }
    pItem = GetHM3GameData()->GetHitman()->GetRHandItem();
    if (pItem && IsGeomType<ZHM3ItemContainer>(pItem)) {
        if (static_cast<ZHM3ItemContainer *>(pItem)->GetHM3ItemType() == eHM3M11KitchenCrate) {
            bRet = true;
        }
    }
    return bRet;
}

// 0x003fa98c: ZHM3LevelControlM11::CanHitmanOperateGenericAction (484 bytes)
bool ZHM3LevelControlM11::CanHitmanOperateGenericAction(ZAction *pAction, bool &bHandled) {
    bHandled = false;
    bool bResult = false;
    ZGEOM *pGeom = pAction->m_pBaseGeom;
    if (stristr(BaseGeomName(pGeom->m_pBaseGeom), "Projectorswitch")) {
        bHandled = true;
        V3 vHitmanPos;
        V3 vGeomPos;
        vreset(vHitmanPos);
        vreset(vGeomPos);
        pGeom->GetRootPoint(vGeomPos);
        GetHM3GameData()->GetHitman()->GetRootPoint(vHitmanPos);
        if (vdist(vGeomPos, vHitmanPos) > 150.0f) {
            return false;
        }
        pGeom->GetLocalPoint(vHitmanPos);
        GetHM3GameData()->GetHitman()->GetLocalPoint(vGeomPos);
        if (vHitmanPos[2] < 0.0f && vGeomPos[2] < 0.0f) {
            bResult = true;
        }
    } else if (stristr(BaseGeomName(pGeom->m_pBaseGeom), "LaptopInfo")) {
        bHandled = true;
        V3 vHitmanPos;
        V3 vGeomPos;
        vreset(vHitmanPos);
        vreset(vGeomPos);
        pGeom->GetRootPoint(vGeomPos);
        GetHM3GameData()->GetHitman()->GetRootPoint(vHitmanPos);
        if (vdist(vGeomPos, vHitmanPos) > 120.0f) {
            return false;
        }
        pGeom->GetLocalPoint(vHitmanPos);
        GetHM3GameData()->GetHitman()->GetLocalPoint(vGeomPos);
        if (vHitmanPos[2] < 0.0f && vGeomPos[2] < 0.0f) {
            bResult = true;
        }
    }
    return bResult;
}

// 0x003fab70: ZHM3LevelControlM11::MusicInit (200 bytes)
void ZHM3LevelControlM11::MusicInit() {
    ZHM3LevelControl::MusicInit();
    m_pMusicController->ResetActionList();
    m_pMusicController->AddToPlayList(ZMC_ACTION, eAction1, 0, 1.5f, 3.0f, 0.0f);
    m_pMusicController->LocationCallback = MusicCallBackLocation11;
    m_pMusicController->EventCallback = MusicCallBackEvent11;
    m_pMusicController->StoppedCallback = MusicCallBackStopped11;
    m_pMusicController->ActionCallback = MusicCallBackAction11;
    m_pMusicController->Stopped3dMusicCallback = Music3dCallBackStopped11;
    m_pMusicController->Register3DMusicObject(m_rHellMusic, MUSIC_HELL);
    m_pMusicController->Register3DMusicObject(m_rHeavenMusic, MUSIC_HEAVEN);
    ZMusicController *pMusicController = m_pMusicController;
    pMusicController->Register3DMusicObject(m_rKaraokeMusic, MUSIC_KARAOKE);
}

// 0x003fac38: ZHM3LevelControlM11::End (20 bytes)
void ZHM3LevelControlM11::End() {
    ZHM3LevelControl::End();
}

// 0x003fac4c: ZHM3LevelControlM11::CopyData (20 bytes)
void ZHM3LevelControlM11::CopyData(ZEventBase *pSource) {
    ZHM3LevelControl::CopyData(pSource);
}

// 0x003fac60: ZHM3LevelControlM11::DisguiseUsed (352 bytes)
void ZHM3LevelControlM11::DisguiseUsed(REF rDisguise) {
    ZHM3LevelControl::DisguiseUsed(rDisguise);
    const char *pName = BaseGeomName(ZGEOM::RefToPtr(rDisguise)->m_pBaseGeom);
    if (m_pMusicController->IsAny3DMusicObjectPlaying()) {
        return;
    }
    if (stristr(pName, "GuestMale_01_Hell")) {
        if (m_pMusicController->m_lCurrentLocationId == 5) {
            m_pMusicController->EventMusic(eAmbZone, -1);
        }
        return;
    }
    if (stristr(pName, "GuestMale_01_Heaven")) {
        if (m_pMusicController->m_lCurrentLocationId == 5) {
            m_pMusicController->EventMusic(eChoir5, -1);
        }
        return;
    }
    if (stristr(pName, "PartyGuard")) {
        if (m_pMusicController->IsAny3DMusicObjectPlaying()) {
            return;
        }
        m_pMusicController->EventMusic(eHunterIntro, -1);
        return;
    }
    if (!strcmp(pName, "HM3AS_GuestMale_01_CIA")) {
        if (m_pMusicController->IsAny3DMusicObjectPlaying()) {
            return;
        }
        m_pMusicController->EventMusic(eBeforeTheStorm, 1);
        return;
    }
    if (stristr(pName, "chef")) {
        if (m_pMusicController->IsAny3DMusicObjectPlaying()) {
            return;
        }
        m_pMusicController->EventMusic(eAmbientLight, -1);
    }
}

// 0x003fadc0: ZHM3LevelControlM11::CharacterKilled (244 bytes)
void ZHM3LevelControlM11::CharacterKilled(REF rCharacter) {
    ZHM3LevelControl::CharacterKilled(rCharacter);
    const char *pGroupName = BaseGeomName(ZGEOM::RefToPtr(rCharacter)->m_pBaseGeom->ParentGroup()->m_pBaseGeom);
    if (rCharacter == m_rKaraokeSinger) {
        StopKaraoke();
        if (m_pMusicController->GetCurrentMusic() == eAction1) {
            m_pMusicController->StopCurrentMusic(10.0f);
        }
    } else if (!strcmp(pGroupName, "Specials!BartenderAssassin!BartenderAssassin")) {
        if (m_pMusicController->GetCurrentMusic() == eAction5) {
            m_pMusicController->StopCurrentMusic(10.0f);
            m_pMusicController->m_3DStartMusicRequest = eSilence;
        }
    }
}

// 0x003faeb4: ZHM3LevelControlM11::Command (532 bytes)
int32 ZHM3LevelControlM11::Command(ZMSG Msg, void *pData) {
    ZHM3LevelControl::Command(Msg, pData);
    if (Msg == ZMSG_M11_SendActivateRecursive) {
        GetBaseGeom()->SendCommandRecursive(*static_cast<REF *>(pData), m_msgActivate, 0);
    } else if (Msg == ZMSG_M11_BurnArranger) {
        m_bBurnArranger = true;
    } else if (Msg == ZMSG_M11_SpittingPerson) {
        if (pData && *static_cast<REF *>(pData)) {
            SetSpittingPerson(*static_cast<REF *>(pData));
        }
    } else if (Msg == ZMSG_M11_StartKaraoke) {
        m_rKaraokeSinger = *static_cast<REF *>(pData);
        if (GetMusicController()->Is3DMusicObjectPlaying(MUSIC_HEAVEN)) {
            GetMusicController()->Stop3DMusicObject(MUSIC_HEAVEN, 1.0f);
            GetMusicController()->Set3DStartMusicRequest(eTomorrowNeverDies_Mix);
        } else if (GetMusicController()->Playing()) {
            GetMusicController()->StopCurrentMusic(2.0f);
            GetMusicController()->Set3DStartMusicRequest(eTomorrowNeverDies_Mix);
        } else {
            PlayKaraokeMusic();
        }
    }
    if (Msg == m_msgKaraokeStarted) {
        return 0;
    }
    if (Msg == ZMSG_M11_StopKaraoke) {
        StopKaraoke();
    } else if (Msg == ZMSG_M11_StartDuelMusic) {
        if (GetMusicController()->Is3DMusicObjectPlaying(MUSIC_HELL)) {
            GetMusicController()->Stop3DMusicObject(MUSIC_HELL, 0.0f);
            GetMusicController()->End3DMusicObject(MUSIC_HELL);
            GetMusicController()->Set3DStartMusicRequest(eAction5);
        } else {
            GetMusicController()->EventMusic(eAction5, 3);
        }
    } else if (Msg == ZMSG_M11_FemaleAssassinAttacking) {
        if (!GetMusicController()->IsAny3DMusicObjectPlaying()) {
            GetMusicController()->EventMusic(eAction1, 3);
        }
    } else if (Msg == m_msgDeathCutM11) {
        MissionFailed("/AllLevels/Interface/MissionFailed/HitmanDied");
    } else if (Msg == m_msg_evM11_EscapeCutEnd) {
        MissionCompleted();
    }
    return 0;
}

// 0x003fb0c8: ZHM3LevelControlM11::FrameUpdate (284 bytes)
void ZHM3LevelControlM11::FrameUpdate() {
    ZHM3LevelControl::FrameUpdate();
    ColiCheckForItems();
    ZHM3Actor *pBarfingGuy = static_cast<ZHM3Actor *>(ZGEOM::RefToPtr(m_rBarfingGuy));
    if (pBarfingGuy && pBarfingGuy->GetActorState() != ZActor::ACTORSTATE_DEAD) {
        if (&m_lPuke) {
            RefRun run;
            (&m_lPuke)->RunInitNxtRef(&run);
            REF pukeRef = (&m_lPuke)->RunNxtRef(&run);
            while (run._RunPtr) {
                if (pukeRef) {
                    SetEmitterPosDir(m_rBarfingGuy, pukeRef, 7);
                }
                pukeRef = (&m_lPuke)->RunNxtRef(&run);
            }
        }
    }
    ZHM3Actor *pSpittingPerson = static_cast<ZHM3Actor *>(ZGEOM::RefToPtr(m_rSpittingPerson));
    if (m_rSpittingPerson && pSpittingPerson && pSpittingPerson->GetActorState() != ZActor::ACTORSTATE_DEAD) {
        SetEmitterPosDir(m_rSpittingPerson, m_rSpitDrink, 7);
    }
    BurnArranger();
    ProjectorFrameupdate();
    PollWaterBox();
    if (s_Music_PlayKaraoke) {
        PlayKaraokeMusic();
    }
}

// 0x003fb1e4: ZHM3LevelControlM11::AddItemForColiCheck (80 bytes)
void ZHM3LevelControlM11::AddItemForColiCheck(ZHM3Item *pItem, ZHM3Actor *pActor, float fLength) {
    if (pItem == 0 || pActor == 0 || fLength == 0.0f) {
        return;
    }
    for (int i = 0; i < 3; i++) {
        if (m_pColiCheckItem[i] == 0) {
            m_pColiCheckItem[i] = pItem;
            m_pColiCheckActor[i] = pActor;
            m_fColiCheckLength[i] = fLength;
            return;
        }
    }
}

// 0x003fb234: ZHM3LevelControlM11::RemoveItemForColiCheck (52 bytes)
void ZHM3LevelControlM11::RemoveItemForColiCheck(ZHM3Item *pItem) {
    for (int i = 0; i < 3; i++) {
        if (m_pColiCheckItem[i] == pItem) {
            m_pColiCheckItem[i] = 0;
            m_pColiCheckActor[i] = 0;
            m_fColiCheckLength[i] = 0.0f;
            return;
        }
    }
}

// 0x003fb268: ZHM3LevelControlM11::ActivateColiForActor (44 bytes)
void ZHM3LevelControlM11::ActivateColiForActor(ZHM3Actor *pActor) {
    if (pActor == m_pArranger) {
        m_bColiCheckArranger = true;
    } else if (pActor == m_pAngel) {
        m_bColiCheckAngel = true;
    }
}

// 0x003fb294: ZHM3LevelControlM11::DeActivateColiForActor (36 bytes)
void ZHM3LevelControlM11::DeActivateColiForActor(ZHM3Actor *pActor) {
    if (pActor == m_pArranger) {
        m_bColiCheckArranger = false;
    } else if (pActor == m_pAngel) {
        m_bColiCheckAngel = false;
    }
}

// 0x003fb2b8: ZHM3LevelControlM11::ColiCheckForItems (236 bytes)
void ZHM3LevelControlM11::ColiCheckForItems() {
    if (!m_bColiCheckAngel && !m_bColiCheckArranger) {
        return;
    }
    if (static_cast<float>(g_pSysInterface->FrameTime) < m_fTimeNoDamage) {
        return;
    }
    char i;
    for (i = 0; i < 3; i++) {
        if (m_bColiCheckArranger) {
            if (m_pColiCheckActor[i] == m_pArranger) {
                DoColiCheck(m_pColiCheckItem[i], m_pColiCheckActor[i], m_fColiCheckLength[i]);
            }
        }
        if (m_bColiCheckAngel) {
            if (m_pColiCheckActor[i] == m_pAngel) {
                DoColiCheck(m_pColiCheckItem[i], m_pColiCheckActor[i], m_fColiCheckLength[i]);
            }
        }
    }
}

// 0x003fb3a4: ZHM3LevelControlM11::DoColiCheck (496 bytes)
void ZHM3LevelControlM11::DoColiCheck(ZHM3Item *pItem, ZHM3Actor *pActor, float fLength) {
    uint32 lControl = pActor->m_pBaseGeom->m_lControl & COLIMASK_Background;
    pActor->m_pBaseGeom->SetControl(0, lControl);
    COLI coli;
    coli.t = 1.0f;
    coli.m_bBothSides = false;
    M33 mItem;
    V3 vPos;
    pItem->GetMainItemRootTM(mItem, vPos);
    int32 lRow = (pActor != m_pAngel) ? 3 : 0;
    float *pRow = &mItem[lRow];
    V3 vDir;
    v3copy(vDir, pRow);
    vneg(vDir);
    v3copy(coli.lp, vPos);
    if (pActor != m_pAngel) {
        vaddscalar(coli.lp, pRow, fLength);
    }
    vreset(coli.ln);
    vaddscalar(coli.ln, vDir, fLength);
    if (g_pEngineData->m_pRoot->ChkLineColi(&coli, GT_StdObjs, COLIMASK_Background, -1, false, true)) {
        if (coli.ColiRef) {
            ZGEOM *pGeom = ZGEOM::RefToPtr(coli.ColiRef);
            if (pGeom) {
                if (pGeom == GetHM3GameData()->GetHitman()) {
                    V3 vHitPos;
                    vadd(vHitPos, coli.lp, coli.ln);
                    DamageHitman(pItem, pActor, vHitPos);
                }
            }
        }
    }
    pActor->m_pBaseGeom->SetControl(lControl, 0);
}

// 0x003fb594: ZHM3LevelControlM11::DamageHitman (568 bytes)
void ZHM3LevelControlM11::DamageHitman(ZHM3Item *pItem, ZHM3Actor *pActor, float *vPosHitRoot) {
    ZHitman3 *pHitman = GetHM3GameData()->GetHitman();
    REF rEnemy = pActor->GetRef();
    ZHM3Damage Damage;
    Damage.m_eDamageType = CLOSECOMBAT;
    Damage.m_fBaseDamage = 1.0f;
    Damage.HitInfo.rWeaponOwner = rEnemy;
    // The hit record points at its own embedded collision line.
    Damage.HitInfo.pColi = &Damage.m_Coli;
    V3 p0;
    vcopy(p0, pHitman->m_pBaseGeom->m_vCen);
    V3 p1;
    vcopy(p1, vPosHitRoot);
    pHitman->GetLocalPoint(p1);
    V3 v0;
    vsub(v0, p0, p1);
    pHitman->GetRootVect(v0);
    vnorm(v0);
    vcopy(Damage.GetHitLocation(), p0);
    vcopy(Damage.GetHitNormal(), v0);
    Damage.m_fBaseDamage = g_pSysInterface->FRand(0, 0) * 20.0f + 55.0f;
    Damage.HitInfo.rWeapon = pItem->GetRef();
    pHitman->OnZHM3Damage(&Damage);
    m_fTimeNoDamage = static_cast<float>(g_pSysInterface->FrameTime) + 1.0f;
}

// 0x003fb7cc: ZHM3LevelControlM11::OnHitmanMayDisarmTarget (152 bytes)
bool ZHM3LevelControlM11::OnHitmanMayDisarmTarget(ZHM3Actor *pActor) {
    if (&m_lNoDisarm) {
        RefRun run;
        (&m_lNoDisarm)->RunInitNxtRef(&run);
        REF actorRef = (&m_lNoDisarm)->RunNxtRef(&run);
        while (run._RunPtr) {
            if (actorRef && pActor == ZGEOM::RefToPtr(actorRef)) {
                return false;
            }
            actorRef = (&m_lNoDisarm)->RunNxtRef(&run);
        }
    }
    return true;
}

// 0x003fb864: ZHM3LevelControlM11::SetEmitterPosDir (388 bytes)
void ZHM3LevelControlM11::SetEmitterPosDir(REF rActor, REF rEffect, uint32 lBoneId) {
    if (!rActor) {
        return;
    }
    if (!rEffect) {
        return;
    }
    ZHM3Actor *pActor = static_cast<ZHM3Actor *>(ZGEOM::RefToPtr(rActor));
    ZGEOM *pEffect = ZGEOM::RefToPtr(rEffect);
    if (!pActor) {
        return;
    }
    if (!pEffect) {
        return;
    }
    M33 m;
    V3 v;
    V3 offset;
    M33 rotation;
    mreset(m);
    vreset(v);
    pActor->GetBoneMatPos(m, v, lBoneId);
    if (lBoneId == HEAD) {
        zmath::vset(offset, 13.0f, 0.0f, 1.0f);
    } else {
        vreset(offset);
    }
    vmmul(offset, offset, m);
    vadd(v, offset);
    pActor->GetRootMatPos(m, v);
    mrotaxis(90.0f, m[3], m[4], m[5], rotation);
    mmmul(m, rotation);
    pEffect->SetRootTM(m, v);
}

// 0x003fb9e8: ZHM3LevelControlM11::BurnArranger (468 bytes)
void ZHM3LevelControlM11::BurnArranger() {
    if (!m_rPartyGirlArranger) {
        return;
    }
    ZHM3Actor *pArranger = static_cast<ZHM3Actor *>(ZGEOM::RefToPtr(m_rPartyGirlArranger));
    if (!pArranger) {
        return;
    }
    if (m_bBurnArranger) {
        if (&m_lBurn) {
            RefRun run;
            (&m_lBurn)->RunInitNxtRef(&run);
            REF burnRef = (&m_lBurn)->RunNxtRef(&run);
            uint8 i = 0;
            while (run._RunPtr) {
                if (burnRef) {
                    SetEmitterPosDir(m_rPartyGirlArranger, burnRef, GetArrangerBurnBones(i++));
                }
                burnRef = (&m_lBurn)->RunNxtRef(&run);
            }
        }
    }
    float fTime = g_pSysInterface->FrameTime;
    if (!m_bBurnArranger) {
        return;
    }
    if (pArranger->IsDead()) {
        return;
    }
    if (m_fTimeBurnArranger < fTime) {
        if (&m_lBurn) {
            RefRun run;
            (&m_lBurn)->RunInitNxtRef(&run);
            REF burnRef = (&m_lBurn)->RunNxtRef(&run);
            while (run._RunPtr) {
                if (burnRef) {
                    m_pBaseGeom->SendCommandRecursive(burnRef, m_msgActivate, 0);
                }
                burnRef = (&m_lBurn)->RunNxtRef(&run);
            }
        }
        m_fTimeBurnArranger = fTime + 0.5f;
    }
}

// 0x003fbbbc: ZHM3LevelControlM11::GetArrangerBurnBones (88 bytes)
uint32 ZHM3LevelControlM11::GetArrangerBurnBones(uint8 i) {
    switch (i) {
    case 0:
        return 14;
    case 1:
        return 19;
    case 2:
        return 25;
    case 3:
        return 24;
    case 4:
        return 10;
    case 5:
        return 20;
    default:
        return 14;
    }
}

// 0x003fbc14: ZHM3LevelControlM11::ThrowKnife (508 bytes)
void ZHM3LevelControlM11::ThrowKnife(REF rKnife) {
    ZItem *pKnife = static_cast<ZItem *>(ZGEOM::RefToPtr(rKnife));
    bool bKnife = false;
    if (pKnife && IsGeomType<ZItemWeapon>(pKnife)) {
        bKnife = static_cast<ZItemTemplateWeapon *>(pKnife->GetItemTemplate())->GetWeaponType() == WT_KNIFE;
    }
    REF rOwner = pKnife->GetItemOwner()->GetRef();
    ZHM3Actor *pOwner = static_cast<ZHM3Actor *>(ZGEOM::RefToPtr(rOwner));
    if (!bKnife) {
        return;
    }
    if (!pOwner) {
        return;
    }
    if (!IsGeomType<ZHM3Actor>(pOwner)) {
        return;
    }
    ZKnifeThrower *pThrower = static_cast<ZKnifeThrower *>(pKnife->AddEvent("ZGEOM_KnifeThrower"));
    if (!pThrower) {
        return;
    }
    V3 vTarget;
    vreset(vTarget);
    GetHM3GameData()->GetHitman()->GetRootPoint(vTarget);
    vTarget[1] += 100.0f;
    M33 mKnife;
    V3 vPos;
    pKnife->GetMainItemRootTM(mKnife, vPos);
    pOwner->AttachRHandItem(0);
    pKnife->SetItemOwner(0, pOwner->GetOwner(false), true, true);
    pKnife->SetState(IS_NORMAL, 0);
    pKnife->SetWorldPosition(vPos);
    pThrower->SetTarget(vTarget);
    pThrower->m_rOwner = rOwner;
}

// 0x003fbe10: ZHM3LevelControlM11::StartProjector (28 bytes)
void ZHM3LevelControlM11::StartProjector(bool bStartProjector) {
    if (bStartProjector) {
        m_bProjectorRunning = true;
    } else {
        m_bProjectorRunning = false;
    }
}

// 0x003fbe2c: ZHM3LevelControlM11::ProjectorFrameupdate (548 bytes)
void ZHM3LevelControlM11::ProjectorFrameupdate() {
    if (!m_bProjectorRunning) {
        return;
    }
    static float fRotLeft = 0.0f;
    fRotLeft += g_pSysInterface->DeltaFrameTime * 87.5f;
    if (fRotLeft > 360.0f) {
        fRotLeft -= 360.0f;
    }
    V3 p0;
    // Base orientation of a film roll; the original initialises the same
    // literal in both the top and the bottom roll block.
    M33 m0 = { 1.0f, 0.0f, 0.0f,
        0.0f, 0.0f, 1.0f,
        0.0f, 1.0f, 0.0f };
    M33 mRot;
    ZGEOM *pG = ZGEOM::RefToPtr(m_rProjectorFilmRollTop);
    if (pG) {
        vreset(p0);
        pG->GetRootPoint(p0);
        mrotaxis(fRotLeft, 0.0f, 1.0f, 0.0f, mRot);
        mmmul(mRot, m0);
        pG->SetRootTM(mRot, p0);
    }
    pG = ZGEOM::RefToPtr(m_rProjectorFilmRollBottom);
    if (pG) {
        float fRotRight = 360.0f - fRotLeft;
        vreset(p0);
        pG->GetRootPoint(p0);
        M33 m0 = { 1.0f, 0.0f, 0.0f,
            0.0f, 0.0f, 1.0f,
            0.0f, 1.0f, 0.0f };
        mrotaxis(fRotRight, 0.0f, -1.0f, 0.0f, mRot);
        mmmul(mRot, m0);
        pG->SetRootTM(mRot, p0);
    }
}

// 0x003fc050: ZHM3LevelControlM11::PollWaterBox (312 bytes)
void ZHM3LevelControlM11::PollWaterBox() {
    float fTime = g_pSysInterface->FrameTime;
    if (fTime < m_fWaterBoxSendTime) {
        return;
    }
    m_fWaterBoxSendTime = fTime + 3.0f;
    const ZWaterBox *pWaterBox = static_cast<const ZWaterBox *>(ZGEOM::RefToPtr(m_rWaterBox));
    ZHM3Actor *pShark = static_cast<ZHM3Actor *>(ZGEOM::RefToPtr(m_rEatingShark));
    if (!pWaterBox) {
        return;
    }
    if (!pShark) {
        return;
    }
    const REFTAB &geoms = pWaterBox->m_Geoms;
    if (&geoms) {
        RefRun run;
        geoms.RunInitNxtRef(&run);
        REF geomRef = geoms.RunNxtRef(&run);
        while (run._RunPtr) {
            ZGEOM *pGeom = ZGEOM::RefToPtr(geomRef);
            if (pGeom && IsGeomType<ZHM3Actor>(pGeom)) {
                REF rGeom = geomRef;
                pShark->SendCommand(ZMSG_DinnerIsServed, &rGeom, 0);
                return;
            }
            geomRef = geoms.RunNxtRef(&run);
        }
    }
}

// 0x003fc188: ZHM3LevelControlM11::PlayKaraokeMusic (360 bytes)
void ZHM3LevelControlM11::PlayKaraokeMusic() {
    if (!m_pMusicController->Is3DMusicObjectOn(MUSIC_KARAOKE)) {
        m_pMusicController->Begin3DMusicObject(MUSIC_KARAOKE);
        m_bKaraokeMusicPlaying = true;
        m_TimeKaraokeStarted = g_pSysInterface->FrameTime;
    }
    if (m_pMusicController->m_lCurrentLocationId == 3 || m_pMusicController->m_lCurrentLocationId == 7) {
        ZSoundObject *pMusicObj = m_pMusicController->Get3DMusicZSoundObject(MUSIC_KARAOKE);
        if (pMusicObj) {
            float fadeIn = 0.0f;
            TIMETYPE timeLeft(g_pSysInterface->FrameTime - TIMETYPE(m_pMusicController->m_3DMusicStartTimes[MUSIC_KARAOKE] + pMusicObj->GetLatency()));
            float fRemaining = timeLeft;
            if (1.0f < fRemaining) {
                fadeIn = 3.0f;
            }
            m_pMusicController->Start3DMusicObject(MUSIC_KARAOKE, fadeIn, 0.0f, fRemaining);
            pMusicObj->AddNotifyStarted(m_rKaraokeSinger);
            pMusicObj->AddNotifyTarget(m_rKaraokeSinger);
            pMusicObj->SoundCon |= SOUNDCON_NotifyStarted;
        }
    }
    s_Music_PlayKaraoke = false;
}

// 0x003fc2f0: ZHM3LevelControlM11::StopKaraoke (228 bytes)
void ZHM3LevelControlM11::StopKaraoke() {
    if (!m_bKaraokeMusicPlaying) {
        return;
    }
    if (m_pMusicController->Is3DMusicObjectPlaying(MUSIC_KARAOKE)) {
        m_pMusicController->Stop3DMusicObject(MUSIC_KARAOKE, 0.0f);
        m_pMusicController->m_3DStartMusicRequest = eClubHeaven;
    } else {
        float fVolume = 0.0f;
        m_pMusicController->Stop3DMusicObject(MUSIC_KARAOKE, fVolume);
        if (m_pMusicController->m_lCurrentLocationId == 3 || m_pMusicController->m_lCurrentLocationId == 7) {
            m_pMusicController->Start3DMusicObject(MUSIC_HEAVEN, 6.0f, fVolume, fVolume);
            m_pMusicController->Begin3DMusicObject(MUSIC_HEAVEN);
        }
    }
    ZMusicController *pMusicController = m_pMusicController;
    m_TimeKaraokeStarted = 0.0f;
    m_bKaraokeMusicPlaying = false;
    pMusicController->End3DMusicObject(MUSIC_KARAOKE);
}

// 0x003fc3d4: ZHM3LevelControlM11::RemoveFromWaterBox (76 bytes)
void ZHM3LevelControlM11::RemoveFromWaterBox(REF rActor) {
    ZWaterBox *pWaterBox = static_cast<ZWaterBox *>(ZGEOM::RefToPtr(m_rWaterBox));
    if (pWaterBox && rActor) {
        pWaterBox->Remove(rActor);
    }
}

// 0x003fc420: ZHM3LevelControlM11::CompleteObjective (92 bytes)
void ZHM3LevelControlM11::CompleteObjective(int32 iObjective, bool bTickoffMark) {
    ZHM3LevelControl::CompleteObjective(iObjective, bTickoffMark);
    if (iObjective == 3) {
        m_pMusicController->EventMusic(eAction3endElectronics, 1);
    }
}

// 0x003fc47c: ZHM3LevelControlM11::KarokeTimePlayed (60 bytes)
float ZHM3LevelControlM11::KarokeTimePlayed() {
    if (m_TimeKaraokeStarted == 0.0f) {
        return 0.0f;
    }
    return static_cast<float>(g_pSysInterface->FrameTime) - m_TimeKaraokeStarted;
}

// 0x003fc4b8: ZHM3LevelControlM11::DisableCrowdFrameupdate (96 bytes)
void ZHM3LevelControlM11::DisableCrowdFrameupdate(bool bDisable) {
    ZGEOM *pCrowdController = ZGEOM::RefToPtr(m_rCrowdController);
    if (pCrowdController) {
        if (bDisable) {
            pCrowdController->DisableClassCall(ZEventBase::ROUTCASE_FrameUpdate);
        } else {
            pCrowdController->EnableClassCall(ZEventBase::ROUTCASE_FrameUpdate);
        }
    }
}

// 0x003fc518: ZHM3LevelControlM11::OnActorDropItemsInHand (232 bytes)
void ZHM3LevelControlM11::OnActorDropItemsInHand(ZHM3Actor *pActor) {
    if (pActor != ZGEOM::RefToPtr(m_rPartyGirlArranger)) {
        return;
    }
    ZItem *pSword1 = static_cast<ZItem *>(ZGEOM::RefToPtr(m_rArrangerSword1));
    ZItem *pSword3 = static_cast<ZItem *>(ZGEOM::RefToPtr(m_rArrangerSword3));
    ZItem *pItemInHand = pActor->GetLHandItem();
    if (pItemInHand != pSword3) {
        return;
    }
    pActor->AttachRHandItem(0);
    pItemInHand->SetState(IS_HIDE, 0);
    pSword1->Hide(false);
    pSword1->MakeActive();
    pActor->ForceLHandItem(pSword1, false);
}

// 0x003fc600: MusicCallBackEvent11 (8 bytes)
eEventCallBack MusicCallBackEvent11(ZMusicController &Control, ZMusicController::SPlayListEntry &Entry, int32 lLocation) { return EV_Ok; }

// 0x003fc608: MusicCallBackLocation11 (776 bytes)
eLocationCallBack MusicCallBackLocation11(ZMusicController &Control, int32 lLocation) {
    int previousLoc = Control.m_lPreviousLocationId;
    if (Control.m_bPlaying) {
        // The reference asks the controller for the playing track here and
        // then compares against m_lPreviousLocationId below.
        Control.GetCurrentMusic();
    }
    switch (previousLoc) {
    case 3:
    case 7:
        if (lLocation != 3 && lLocation != 7) {
            if (Control.Is3DMusicObjectOn(MUSIC_HEAVEN)) {
                Control.Stop3DMusicObject(MUSIC_HEAVEN, 2.0f);
                Control.End3DMusicObject(MUSIC_HEAVEN);
            }
            if (Control.Is3DMusicObjectOn(MUSIC_KARAOKE)) {
                Control.Stop3DMusicObject(MUSIC_KARAOKE, 3.0f);
            }
            Control.m_3DStartMusicRequest = eSilence;
        }
        break;
    case 2:
    case 6:
        if (lLocation != 2 && lLocation != 6) {
            Control.Stop3DMusicObject(MUSIC_HELL, 2.0f);
            Control.End3DMusicObject(MUSIC_HELL);
            if (Control.m_3DStartMusicRequest != eAction5) {
                Control.m_3DStartMusicRequest = eSilence;
            }
        }
        break;
    }
    switch (lLocation) {
    case 0:
    case 4:
    case 5:
        return LC_NoMusicChange;
    case 1:
        if (Control.TimesPlayed(eAmbientBeats)) {
            return LC_NoMusicChange;
        }
        return Control.AddGeneralLocationMusicToPlaylist(eAmbientBeats, 0, 0.0f, 4.0f);
    case 2:
    case 6:
        if (previousLoc == 2 || previousLoc == 6) {
            return LC_NoMusicChange;
        }
        if (Control.m_bPlaying) {
            Control.StopCurrentMusic(2.0f);
            Control.m_3DStartMusicRequest = eClubHell;
        } else {
            Control.Start3DMusicObject(MUSIC_HELL, 3.0f, 0.0f, g_pSysInterface->FrameTime);
            Control.Begin3DMusicObject(MUSIC_HELL);
            Control.ExitActionModeAtOnce();
            Control.PreventActionMode(true);
        }
        return LC_NoMusicChange;
    case 3:
    case 7:
        if (previousLoc == 3 || previousLoc == 7) {
            return LC_NoMusicChange;
        }
        if (Control.Is3DMusicObjectOn(MUSIC_KARAOKE)) {
            if (Control.m_bPlaying) {
                Control.StopCurrentMusic(2.0f);
                Control.m_3DStartMusicRequest = eTomorrowNeverDies_Mix;
            } else {
                ZHM3LevelControlM11::s_Music_PlayKaraoke = true;
            }
        } else if (Control.m_bPlaying) {
            Control.StopCurrentMusic(4.0f);
            Control.m_3DStartMusicRequest = eClubHeaven;
        } else {
            Control.Start3DMusicObject(MUSIC_HEAVEN, 3.0f, 0.0f, g_pSysInterface->FrameTime);
            Control.Begin3DMusicObject(MUSIC_HEAVEN);
        }
        Control.ExitActionModeAtOnce();
        Control.PreventActionMode(true);
        return LC_NoMusicChange;
    }
    return LC_NoMusicChange;
}

// 0x003fc910: Music3dCallBackStopped11 (404 bytes)
eStoppedCallBack Music3dCallBackStopped11(ZMusicController &Control, int iMusic) {
    if (!iMusic) {
        return MU_Ok;
    }
    switch (Control.m_3DStartMusicRequest) {
    case eClubHeaven:
        if (Control.m_lCurrentLocationId == 3 || Control.m_lCurrentLocationId == 7) {
            Control.Start3DMusicObject(MUSIC_HEAVEN, 3.0f, 0.0f, g_pSysInterface->FrameTime);
            Control.Begin3DMusicObject(MUSIC_HEAVEN);
            Control.ExitActionModeAtOnce();
            Control.PreventActionMode(true);
        }
        break;
    case eSilence:
        if (!Control.IsAny3DMusicObjectPlaying()) {
            Control.PreventActionMode(false);
        }
        break;
    case eClubHell:
        if (Control.m_lCurrentLocationId == 2 || Control.m_lCurrentLocationId == 6) {
            Control.Start3DMusicObject(MUSIC_HELL, 3.0f, 0.0f, g_pSysInterface->FrameTime);
            Control.Begin3DMusicObject(MUSIC_HELL);
            Control.ExitActionModeAtOnce();
            Control.PreventActionMode(true);
        }
        break;
    case eTomorrowNeverDies_Mix:
        ZHM3LevelControlM11::s_Music_PlayKaraoke = true;
        break;
    case eAction3endElectronics:
        Control.EventMusic(eAction3endElectronics, 1);
        break;
    case eAction5:
        Control.ExitActionModeAtOnce();
        Control.PreventActionMode(true);
        Control.EventMusic(eAction5, 3);
        break;
    default:
        break;
    }
    return MU_Ok;
}

// 0x003fcaa4: MusicCallBackStopped11 (364 bytes)
eStoppedCallBack MusicCallBackStopped11(ZMusicController &Control, EType lMusicID) {
    if (lMusicID == eSilence) {
        return MU_Ok;
    }
    switch (Control.m_3DStartMusicRequest) {
    case eClubHell:
    case eAction5:
        if (Control.m_lCurrentLocationId == 2 || Control.m_lCurrentLocationId == 6) {
            Control.Start3DMusicObject(MUSIC_HELL, 3.0f, 0.0f, g_pSysInterface->FrameTime);
            Control.Begin3DMusicObject(MUSIC_HELL);
            Control.ExitActionModeAtOnce();
            Control.PreventActionMode(true);
        }
        break;
    case eClubHeaven:
        if (Control.m_lCurrentLocationId == 3 || Control.m_lCurrentLocationId == 7) {
            Control.Start3DMusicObject(MUSIC_HEAVEN, 3.0f, 0.0f, g_pSysInterface->FrameTime);
            Control.Begin3DMusicObject(MUSIC_HEAVEN);
            Control.ExitActionModeAtOnce();
            Control.PreventActionMode(true);
        }
        break;
    case eSilence:
        if (!Control.IsAny3DMusicObjectPlaying()) {
            Control.PreventActionMode(false);
        }
        break;
    case eTomorrowNeverDies_Mix:
        ZHM3LevelControlM11::s_Music_PlayKaraoke = true;
        break;
    default:
        break;
    }
    Control.m_3DStartMusicRequest = eSilence;
    return MU_Ok;
}

// 0x003fcc10: MusicCallBackAction11 (64 bytes)
eActionCallBack MusicCallBackAction11(ZMusicController &Control, ZMusicController::SPlayListEntry &_entry) {
    if (Control.IsAny3DMusicObjectPlaying()) {
        Control.StopCurrentMusic(0.0f);
        Control.ExitActionModeAtOnce();
    }
    return AC_Ok;
}

// 0x003fcc50: __static_initialization_and_destruction_0 (856 bytes)

// 0x003fcfa8: global constructors keyed to ZHM3LevelControlM11::m_msgActivate (28 bytes)

// 0x003fcfc4: global destructors keyed to ZHM3LevelControlM11::m_msgActivate (28 bytes)

// 0x004780dc: ZHM3LevelControlM11::GetProperties (12 bytes)
const ZPropertyInfo &ZHM3LevelControlM11::GetProperties() const {
    return Info;
}

// 0x004780e8: ZFactoryProducer<ZHM3LevelControlM11>::Create (92 bytes)
template ZBaseConRout *ZFactoryProducer<ZHM3LevelControlM11>::Create(ZROUTCLASSINFO &);
