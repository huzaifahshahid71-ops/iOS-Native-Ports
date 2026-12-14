#include "hitman3/levelcontrol/briefingcontrol.h"
#include "engine/enginedata/enginedatabase.h"
#include "hitman3/hitman3/hm3gamedata.h"
#include "hitman3/gui/osd.h"
#include "engine/enginedata/locale.h"
#include "engine/serializerlib/serializerstream.h"
#include "engine/audio/soundengine/sound.h"
#include "engine/zstdlib/ccom.h"
#include "engine/geomsbase/zgroup.h"
#include "engine/geomsbase/zroom.h"
#include "openblood/crt.h"
#include "engine/system/sysinterface.h"

const char *ZHM3BriefingControl::s_asHiddenObjectives[3][7] = {
    { "M04", "", "", "", "", "1", "1" },
    { "M06", "", "", "", "", "", "1" },
    { "M11", "", "", "", "1", "1", "" }
};

// 0x00404678: ZHM3BriefingControl::ZHM3BriefingControl (184 bytes)
ZHM3BriefingControl::ZHM3BriefingControl() {
    m_lObjectiveHiddenFlags = 0;
    m_lObjectiveCompletedFlags = 0;
    m_iSpeaking = 0;
    m_iCurrentSpeechIdx = 0;
    m_iCurrentHint = 0;
    m_bSpoken = false;
    for (char i = 0; i < 6; i++) {
        m_aszChangedObjectiveTexts[i] = new char[128];
        m_aszChangedObjectiveTexts[i][0] = 0;
        m_aszChangedObjectivePaths[i] = new char[128];
        m_aszChangedObjectivePaths[i][0] = 0;
    }
    for (char i = 6; i < 11; i++) {
        m_aiSoundRefs[i] = 0;
    }
}

// 0x00404730: ZHM3BriefingControl::~ZHM3BriefingControl (96 bytes)
ZHM3BriefingControl::~ZHM3BriefingControl() {
    char i;
    for (i = 0; i < 6; i++) {
        delete m_aszChangedObjectiveTexts[i];
        delete m_aszChangedObjectivePaths[i];
    }
}

// 0x00404790: ZHM3BriefingControl::Update (468 bytes)
void ZHM3BriefingControl::Update() {
    if (!m_iSpeaking) {
        return;
    }
    if (m_iSpeaking >= 2) {
        m_iSpeaking = m_iSpeaking - 1;
        if (m_iSpeaking != 1) {
            return;
        }
        m_aiSoundRefs[0] = g_pEngineData->m_pRoot->AddSound2d(m_aiSoundRefs[m_iCurrentSpeechIdx]);
        ZSoundObject *pSource = g_pEngineData->SRefToPtr(m_aiSoundRefs[0]);
        if (pSource) {
            g_pEngineData->GetSceneCom()->SetVal("MissionBriefing", m_aiSoundRefs[0], CCOM_TYPE_INT32);
            pSource->m_dwPriority = 8;
            pSource->m_fDelay = 1.0f;
        }
    }
    if (m_aiSoundRefs[m_iCurrentSpeechIdx] != 0) {
        ZSoundObject *pSource = g_pEngineData->SRefToPtr(m_aiSoundRefs[m_iCurrentSpeechIdx]);
        if (pSource) {
            return;
        }
        m_iCurrentSpeechIdx = m_iCurrentSpeechIdx + 1;
        if (!m_aiSoundRefs[m_iCurrentSpeechIdx]) {
            return;
        }
        m_aiSoundRefs[m_iCurrentSpeechIdx] = g_pEngineData->m_pRoot->AddSound2d(m_aiSoundRefs[m_iCurrentSpeechIdx]);
        m_fStartTime = g_pSysInterface->m_fActualTime;
        pSource = g_pEngineData->SRefToPtr(m_aiSoundRefs[m_iCurrentSpeechIdx]);
        if (pSource) {
            g_pEngineData->GetSceneCom()->SetVal("MissionBriefing", m_aiSoundRefs[m_iCurrentSpeechIdx], CCOM_TYPE_INT32);
            pSource->m_dwPriority = 8;
            pSource->m_fDelay = 1.0f;
        }
    } else {
        m_iSpeaking = 0;
    }
}

// 0x00404964: ZHM3BriefingControl::ObjectiveExists (236 bytes)
bool ZHM3BriefingControl::ObjectiveExists(int32 iObjective, int32 iLevelNum, bool bIncludeHidden) {
    const char *levelName = GetHM3GameData()->GetLevelLinking()->LevelNumToName(iLevelNum);
    zstring key;
    key.format("/%s/MissionObjectives/%d/Type", levelName, iObjective);
    if (g_pEngineData->m_pLocaleResources->HasResource(key.c_str())) {
        if (!bIncludeHidden) {
            int8 mask = 1 << (iObjective - 1);
            if (m_lObjectiveHiddenFlags & mask) {
                return false;
            }
        }
        return true;
    }
    return false;
}

// 0x00404a50: ZHM3BriefingControl::ObjectiveExists (92 bytes)
bool ZHM3BriefingControl::ObjectiveExists(int32 iObjective, bool bIncludeHidden) {
    return ObjectiveExists(iObjective, GetHM3GameData()->GetLevelLinking()->GetCurrentLevelNum(), bIncludeHidden);
}

// 0x00404aac: ZHM3BriefingControl::HintExists (164 bytes)
bool ZHM3BriefingControl::HintExists(int32 iHint) {
    const char *levelName = GetHM3GameData()->GetLevelLinking()->GetCurrentLevelName();
    zstring key;
    key.format("/%s/MissionObjectives/Hints/Hint%d", levelName, iHint);
    if (g_pEngineData->m_pLocaleResources->HasResource(key.c_str())) {
        return true;
    }
    return false;
}

// 0x00404b50: ZHM3BriefingControl::IsObjectiveCompleted (96 bytes)
bool ZHM3BriefingControl::IsObjectiveCompleted(int32 iObjective) {
    if (ObjectiveExists(iObjective, true)) {
        int8 lMask = 1 << (iObjective - 1);
        return (m_lObjectiveCompletedFlags & lMask) != 0;
    }
    return false;
}

// 0x00404bb0: ZHM3BriefingControl::CompleteObjective (140 bytes)
void ZHM3BriefingControl::CompleteObjective(int32 iObjective, bool bTickoffMark) {
    if (ObjectiveExists(iObjective, true)) {
        int8 lMask = 1 << (iObjective - 1);
        m_lObjectiveCompletedFlags |= lMask;
        if (bTickoffMark) {
            GetHM3GameData()->GetOSD()->AddTickoffMark();
        }
    }
}

// 0x00404c3c: ZHM3BriefingControl::UnCompleteObjective (92 bytes)
void ZHM3BriefingControl::UnCompleteObjective(int32 iObjective) {
    if (ObjectiveExists(iObjective, true)) {
        int8 lMask = 1 << (iObjective - 1);
        m_lObjectiveCompletedFlags &= ~lMask;
    }
}

// 0x00404c98: ZHM3BriefingControl::HideObjective (88 bytes)
void ZHM3BriefingControl::HideObjective(int32 iObjective) {
    if (ObjectiveExists(iObjective, true)) {
        int8 lMask = 1 << (iObjective - 1);
        m_lObjectiveHiddenFlags |= lMask;
    }
}

// 0x00404cf0: ZHM3BriefingControl::UnHideObjective (92 bytes)
void ZHM3BriefingControl::UnHideObjective(int32 iObjective) {
    if (ObjectiveExists(iObjective, true)) {
        int8 lMask = 1 << (iObjective - 1);
        m_lObjectiveHiddenFlags &= ~lMask;
    }
}

// 0x00404d4c: ZHM3BriefingControl::ChangeObjectiveText (148 bytes)
void ZHM3BriefingControl::ChangeObjectiveText(int32 iObjective, const char *pText) {
    if (ObjectiveExists(iObjective, true)) {
        strcpy(m_aszChangedObjectiveTexts[iObjective - 1], g_pEngineData->m_pLocaleResources->GetResourceText("", pText));
    }
}

// 0x00404de0: ZHM3BriefingControl::ClearChangedObjectiveText (72 bytes)
void ZHM3BriefingControl::ClearChangedObjectiveText(int32 iObjective) {
    if (ObjectiveExists(iObjective, true)) {
        m_aszChangedObjectiveTexts[iObjective - 1][0] = 0;
    }
}

// 0x00404e28: ZHM3BriefingControl::GetChangedObjectiveText (76 bytes)
char *ZHM3BriefingControl::GetChangedObjectiveText(int32 iObjective) {
    if (ObjectiveExists(iObjective, true)) {
        return m_aszChangedObjectiveTexts[iObjective - 1];
    }
    return 0;
}

// 0x00404e74: ZHM3BriefingControl::ChangeObjectivePath (108 bytes)
void ZHM3BriefingControl::ChangeObjectivePath(int32 iObjective, const char *pText) {
    if (ObjectiveExists(iObjective, true)) {
        strcpy(m_aszChangedObjectivePaths[iObjective - 1], pText);
    }
}

// 0x00404ee0: ZHM3BriefingControl::ClearChangedObjectivePath (72 bytes)
void ZHM3BriefingControl::ClearChangedObjectivePath(int32 iObjective) {
    if (ObjectiveExists(iObjective, true)) {
        m_aszChangedObjectivePaths[iObjective - 1][0] = 0;
    }
}

// 0x00404f28: ZHM3BriefingControl::GetChangedObjectivePath (76 bytes)
char *ZHM3BriefingControl::GetChangedObjectivePath(int32 iObjective) {
    if (ObjectiveExists(iObjective, true)) {
        return m_aszChangedObjectivePaths[iObjective - 1];
    }
    return 0;
}

// 0x00404f74: ZHM3BriefingControl::HideObjectivesIfAny (324 bytes)
void ZHM3BriefingControl::HideObjectivesIfAny() {
    if (!GetHM3GameData()->GetLevelLinking()->IsGameInProgress()) {
        return;
    }
    int32 i = 0;
    int32 j = 1;
    zstring szLevelName = GetHM3GameData()->GetLevelLinking()->GetCurrentLevelName();
    for (i = 0; i < 3; i++) {
        if (strcmp(szLevelName.c_str(), s_asHiddenObjectives[i][0]) == 0) {
            while (j < 7) {
                if (strcmp(s_asHiddenObjectives[i][j], "") != 0) {
                    HideObjective(j);
                }
                j++;
            }
        }
    }
}

// 0x004050b8: ZHM3BriefingControl::LoadSave (604 bytes)
void ZHM3BriefingControl::LoadSave(ISerializerStream &stream, bool isSaving) {
    stream.Exchange("m_lObjectiveHiddenFlags", static_cast<char &>(m_lObjectiveHiddenFlags));
    stream.Exchange("m_lObjectiveCompletedFlags", static_cast<char &>(m_lObjectiveCompletedFlags));
    int i = 0;
    stream.Exchange("m_bSpoken", m_bSpoken);
    if (isSaving) {
        for (i = 0; i < 6; ++i) {
            uint32 length = strlen(m_aszChangedObjectiveTexts[i]);
            stream.Exchange("length", length);
            if (length) {
                char *text = m_aszChangedObjectiveTexts[i];
                uint32 size = strlen(text) + 1;
                stream.ExchangeRaw(stream.GetToken("str"), text, size);
            }
            length = strlen(m_aszChangedObjectivePaths[i]);
            stream.Exchange("length", length);
            if (length) {
                char *path = m_aszChangedObjectivePaths[i];
                uint32 size = strlen(path) + 1;
                stream.ExchangeRaw(stream.GetToken("str"), path, size);
            }
        }
    } else {
        for (i = 0; i < 6; ++i) {
            uint32 length;
            stream.Exchange("length", length);
            if (length) {
                uint32 size = length + 1;
                char *text = m_aszChangedObjectiveTexts[i];
                stream.ExchangeRaw(stream.GetToken("str"), text, size);
            }
            stream.Exchange("length", length);
            if (length) {
                uint32 size = length + 1;
                char *path = m_aszChangedObjectivePaths[i];
                stream.ExchangeRaw(stream.GetToken("str"), path, size);
            }
        }
    }
}

// 0x00405314: ZHM3BriefingControl::GetNumberOfTargetObjectives (264 bytes)
int8 ZHM3BriefingControl::GetNumberOfTargetObjectives(int32 iLevelNum) {
    int8 iCount = 0;
    zstring key;
    const char *levelName = GetHM3GameData()->GetLevelLinking()->LevelNumToName(iLevelNum);
    for (int32 i = 1; i < 7; i++) {
        if (!ObjectiveExists(i, iLevelNum, false)) {
            break;
        }
        key.format("/%s/MissionObjectives/%d/Type", levelName, i);
        const char *pType = g_pEngineData->m_pLocaleResources->GetResourceText("", key.c_str());
        if (pType[0] == 'T') {
            iCount++;
        }
    }
    return iCount;
}

// 0x0040541c: ZHM3BriefingControl::PlaySpeech (548 bytes)
void ZHM3BriefingControl::PlaySpeech(bool bForcePlay) {
    if (bForcePlay) {
        m_bSpoken = false;
    }
    if (m_iSpeaking || m_bSpoken) {
        if (m_iSpeaking) {
            m_bSpoken = true;
        }
        return;
    }
    int8 i = 0;
    for (; i < 11; i++) {
        m_aiSoundRefs[i] = 0;
    }
    m_iCurrentSpeechIdx = 0;
    m_bSpoken = true;
    if (!g_pSysInterface->m_pSoundDll) {
        return;
    }
    zstring szNum;
    zstring szResourcename;
    i = 1;
    bool bFound = true;
    do {
        Resource Res;
        if (i < 10) {
            szNum.format("0%d", i);
        } else {
            szNum.format("%d", i);
        }
        szResourcename.format("%s/MissionBriefing/%s_MB_%sD",
            GetHM3GameData()->GetLevelLinking()->GetCurrentLevelName(),
            GetHM3GameData()->GetLevelLinking()->GetCurrentLevelName(),
            szNum.c_str());
        if (g_pEngineData->m_pLocaleResources->HasResource(szResourcename.c_str())) {
            g_pEngineData->m_pLocaleResources->GetResource(szResourcename.c_str(), &Res);
            m_aiSoundRefs[i - 1] = Res.GetSoundResourceId();
            i++;
        } else {
            bFound = false;
        }
    } while (i < 12 && bFound);
    if (m_aiSoundRefs[0]) {
        m_fStartTime = g_pSysInterface->m_fActualTime;
        m_iSpeaking = 3;
    }
}

// 0x00405640: ZHM3BriefingControl::StopSpeech (124 bytes)
void ZHM3BriefingControl::StopSpeech() {
    m_iSpeaking = 0;
    for (int32 i = 0; m_aiSoundRefs[i]; i++) {
        ZSoundObject *pSound = g_pEngineData->SRefToPtr(m_aiSoundRefs[i]);
        if (pSound) {
            pSound->Stop();
            delete pSound;
        }
        m_aiSoundRefs[i] = 0;
    }
}

// 0x004056bc: ZHM3BriefingControl::GetBriefingSpeechText (348 bytes)
const char *ZHM3BriefingControl::GetBriefingSpeechText(char lNum) {
    zstring szNum;
    zstring szResourcename;
    if (lNum < 10) {
        szNum.format("0%d", lNum);
    } else {
        szNum.format("%d", lNum);
    }
    szResourcename.format("%s/MissionBriefing/%s_MB_%sD",
        GetHM3GameData()->GetLevelLinking()->GetCurrentLevelName(),
        GetHM3GameData()->GetLevelLinking()->GetCurrentLevelName(),
        szNum.c_str());
    if (g_pEngineData->m_pLocaleResources->HasResource(szResourcename.c_str())) {
        return g_pEngineData->m_pLocaleResources->GetResourceText("", szResourcename.c_str());
    }
    return 0;
}

