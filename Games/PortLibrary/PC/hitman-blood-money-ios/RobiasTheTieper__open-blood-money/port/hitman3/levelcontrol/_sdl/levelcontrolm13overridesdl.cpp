// M13's port behaviour, kept out of the game source (port/overrides.json,
// docs/development/port/overrides.md): the revival on the table drains and refills
// 47's health as fast per second at any frame rate (docs/guide/frame-rate.md).
#include "hitman3/levelcontrol/levelcontrolm13.h"
#include "hitman3/levelcontrol/musiccontroller.h"
#include "hitman3/hitman3/hm3gamedata.h"
#include "engine/geomsextend/zfactoryproducer.h"
#include "engine/serializerlib/serializerstream.h"
#include "engine/enginedata/enginedatabase.h"
#include "engine/zstdlib/ccom.h"
#include "engine/system/sysinterface.h"
#include "engine/audio/soundengine/sound.h"
#include "engine/eventsbase/postfilter.h"
#include "hitman3/characters/zhitman3.h"
#include "hitman3/camera/hm3camera.h"
#include "engine/geomsbase/zlist.h"
#include "engine/rendervideo/video.h"
#include "hitman3/gui/osd.h"
#include "hitman3/gui/gui.h"
#include "engine/zwindows/xmlinterface/system/menuelements.h"
#include "engine/zwindows/xmlinterface/system/xmlguisystem.h"
#include "engine/geomsbase/zroom.h"
#include "external/j/jamout_hitman3/scriptc/headers/messages/framestart.h"
#include "external/j/jamout_hitman3/scriptc/headers/messages/frameend.h"
#include "engine/fysix/fysix_vector.h"
#include "hitman3/gui/menu/elements/textcredits.h"
#include "hitman3/characters/zhitman3movement.h"
#include "engine/zwindows/xmlinterface/windows/windowinterface.h"
#include "engine/zstdlib/zscriptc_messages.h"
#include "engine/system/_sdl/frameratesdl.h"
#include "engine/system/_sdl/inputportsdl.h"
#include "engine/mods/_sdl/modmanager.h"

// The copied game code below switches on enums without every value, as the game does.
#pragma GCC diagnostic ignored "-Wswitch"
// Port copy of ZHM3LevelControlM13::FrameUpdate (src/hitman3/levelcontrol/levelcontrolm13.cpp, 0x003fee80).
void ZHM3LevelControlM13::FrameUpdate()
{
    if (m_bMissionComplete) {
        bool bIsTRCOpen = GetHM3GameData()->GetMenuElements()->GetXMLGUISystem()->IsTRCWindowOpen();
        if (bIsTRCOpen) {
            return;
        }
        m_bMissionComplete = false;
        GetHM3GameData()->GetMenuElements()->GetXMLGUISystem()->ActivateMenu("CreditsEndMenu", true);
        SREF rSource = m_Music.GetSoundFromEnumIndex(Audio::Definitions::Project::Music::eCredits);
        uint32 lResourceIdx = g_pEngineData->m_pRoot->AddSound2d(rSource);
        ZSoundObject *pSource = g_pEngineData->SRefToPtr(lResourceIdx);
        if (pSource) {
            pSource->ChangeCon(0, SOUNDCON_Paused);
            pSource->SetLooping(true);
        }
    }
    ZHM3LevelControl::FrameUpdate();
    float fFrameTime = g_pSysInterface->FrameTime;
    if (GetHM3GameData()->GetMenuElements()->GetXMLGUISystem()) {
        bool bIsTRCOpen = GetHM3GameData()->GetMenuElements()->GetXMLGUISystem()->IsTRCWindowOpen();
        if (bIsTRCOpen) {
            return;
        }
        if (m_bFirstFrame) {
            GetHM3GameData()->GetGUI()->Disable(0);
            ZOSD *pOSD = GetHM3GameData()->GetOSD();
            pOSD->SetForceHideCrosshair(true);
            pOSD->DrawOSD(false, true, false);
            GetHM3GameData()->SetHitmanCameraToggleAllowed(false);
            g_pSysInterface->Set_TimeMultiplier(0.1f);
            m_bFirstFrame = false;
            GetHM3GameData()->GetMenuElements()->GetXMLGUISystem()->ActivateMenu("CreditsMenu", true);
            ZTextCredits *pCreditsText = static_cast<ZTextCredits *>(GetHM3GameData()->GetMenuElements()->GetGUIElement("CreditsText"));
            pCreditsText->SetNotifyTarget(ZGEOM::RefToPtr(m_rPriest));
        }
    }
    if (m_bTableMoving) {
        m_PodiumController.FrameUpdate();
        if (!m_bHitmanRevived) {
            return;
        }
    } else if (m_fLeftTableTime > 0.0f && fFrameTime < m_fLeftTableTime + 5.0f) {
        float timemult = (fFrameTime - m_fLeftTableTime) / 4.5f;
        if (timemult > 1.0f) {
            m_fLeftTableTime = -10.0f;
            timemult = 1.0f;
        }
        g_pSysInterface->Set_TimeMultiplier(timemult * 0.7f + 0.3f);
    }
    if (!m_bHitmanRevived) {
        ZHitman3 *pHM = GetHM3GameData()->GetHitman();
        if (fFrameTime < 0.1f) {
            pHM->SetHitpoints(1.0f);
            ZOSD *pOSD = GetHM3GameData()->GetOSD();
            if (pOSD) {
                pOSD->SetHitpoints(1);
            }
        }
        // Port: 47's health drains by 0.995 and the heartbeat boost by 0.9 every
        // 1/30 s, and a change of his move speed by more than 0.5 between two
        // 1/30 s ticks gives him 5 back. The PS2 does all three once a frame (the
        // speed change between two frames), which made the revival harder above
        // 30 frames a second: more drain per second, and smaller changes per frame.
        const bool bTick = PS2FrameTick();
        float hp = pHM->m_fHitpoints;
        const float fBeatHp = hp;
        hp *= PS2FrameDecay(0.995f);
        hp = hp > 1.0f ? hp : 1.0f;
        float maxHP = pHM->GetMaxHitpoints();
        m_fHeartBeatBoost *= PS2FrameDecay(0.9f);
        float pfValue;
        V3 dir;
        // Port: with Reprisal's vibration (openblood.reprisal_aim), Reprisal's
        // beat (ZHM3LevelControlM13::v31, 0x17d4a00): every 1.2 - 0.86667 x
        // hp / max seconds (the health before this frame's drain), felt as effect
        // 13 and, more than 0.3 s later, effect 14. Its TriggerHeartBeat
        // (0x17d53b8) no longer sets the heartbeat boost, so the picture does not
        // clear on each beat.
        static bool s_bHeartbeatEcho;
        // A restart between a beat and its echo must not carry the echo over.
        if (fFrameTime < 0.1f)
            s_bHeartbeatEcho = false;
        const bool bReprisalBeat = BuiltinModOption("openblood.reprisal_aim", "vibration");
        if (bReprisalBeat && s_bHeartbeatEcho && fFrameTime - m_fLastHeartBeat > 0.3f) {
            s_bHeartbeatEcho = false;
            InputRumbleHeartbeat(true);
        }
        const float fBeat = bReprisalBeat ? 1.2f - 0.86667f * fBeatHp / maxHP : (1.0f - hp / maxHP > 0.3f ? 1.0f - hp / maxHP : 0.3f);
        if (fBeat < fFrameTime - m_fLastHeartBeat) {
            const float fBoost = m_fHeartBeatBoost;
            TriggerHeartBeat(fFrameTime, maxHP, hp);
            if (bReprisalBeat) {
                m_fHeartBeatBoost = fBoost;
                InputRumbleHeartbeat(false);
                s_bHeartbeatEcho = true;
            }
        }
        pfValue = 1.0f - (hp + m_fHeartBeatBoost) / maxHP;
        if (pfValue < 0.0f) {
            pfValue = 0.0f;
        } else if (pfValue > 1.0f) {
            pfValue = 1.0f;
        }
        if (m_pPF && m_pPFSet) {
            m_pPFSet->SetfPriorityBlend(pfValue);
            g_pSysInterface->Set_TimeMultiplier((1.0f - pfValue) * 0.1f + 0.2f);
        }
        v3copy(dir, pHM->GetMoveSpeed());
        if (bTick && vdist(dir, m_vOldDir) > 0.5f) {
            if (hp > 2.0f) {
                GetHM3GameData()->GetOSD()->DrawOSD(true, false, true);
            }
            hp += 5.0f;
            hp = hp > 1.0f ? hp : 1.0f;
            hp = hp < maxHP ? hp : maxHP;
            if (hp == maxHP) {
                m_bHitmanRevived = true;
                GetHM3GameData()->GetGUI()->Enable();
                GetHM3GameData()->GetOSD()->SetForceHideCrosshair(false);
                GetHM3GameData()->GetHitman()->SetEnableWeaponUse(true);
                IWindowInterface *pWindowInterface = GetHM3GameData()->GetMenuElements()->GetXMLGUISystem()->GetTopWindow();
                if (pWindowInterface && !strcmp(pWindowInterface->GetName(), "CreditsMenu")) {
                    GetHM3GameData()->GetMenuElements()->GetXMLGUISystem()->CloseWindow(false);
                }
                if (!m_PodiumController.IsMoving() && !m_bHitmanLeftTable) {
                    pHM->GetMovementOnTable()->StartGetUp();
                    m_bHitmanLeftTable = true;
                    m_fLeftTableTime = fFrameTime;
                    m_PodiumController.SetHitmanOnTable(false);
                    GetHM3GameData()->GetOSD()->AddHint("", false, false, OSDELEM_ALL, true, 0);
                    if (m_pPF && m_pPFSet) {
                        int iPrim = 0;
                        m_pPFSet->SetiPrim(iPrim);
                        float fBlend = 0.0f;
                        m_pPFSet->SetfPriorityBlend(fBlend);
                    }
                }
            }
        }
        if (bTick)
            v3copy(m_vOldDir, dir);
        pHM->SetHitpoints(hp);
        if (GetHM3GameData()->GetOSD()) {
            float fBar = 1.0f - pfValue;
            GetHM3GameData()->GetOSD()->SetHitpoints(static_cast<int32>((fBar < 1.0f ? fBar : 1.0f) * 100.0f));
        }
        return;
    }
    if (m_bTriggerHumanShield) {
        if (GetHM3GameData()->GetHitman()->GetActiveMovementType() == HM3MC_M13TABLE) {
            return;
        }
        m_bTriggerHumanShield = false;
        GetHM3GameData()->GetHitman()->StartActionHumanShield(static_cast<ZHM3Actor *>(ZGEOM::RefToPtr(m_rPriest)));
    }
}
