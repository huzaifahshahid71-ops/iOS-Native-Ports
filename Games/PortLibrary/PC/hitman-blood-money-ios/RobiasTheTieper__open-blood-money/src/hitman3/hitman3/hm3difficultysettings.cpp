#include "engine/system/sysfile.h"
#include "common/basic/zfilepath.h"
#include "openblood/crt.h"
#include "hitman3/hitman3/hm3difficultysettings.h"
#include "openblood/replaceable.h"

enum ELocaleCategory {
    LOCALE_CTYPE = 0,
    LOCALE_NUMERIC = 1,
    LOCALE_TIME = 2,
    LOCALE_COLLATE = 3,
    LOCALE_MONETARY = 4,
    LOCALE_MESSAGES = 5,
    LOCALE_ALL = 6
};

// 0x003da594: ZDifficultySettingsXMLReader::ZDifficultySettingsXMLReader (20 bytes)
ZDifficultySettingsXMLReader::ZDifficultySettingsXMLReader(sDifficultySettings *settings) : m_pSettings(settings) {}

// 0x003da5a8: ZDifficultySettingsXMLReader::XMLParse (192 bytes)
bool ZDifficultySettingsXMLReader::XMLParse(const char *pszFileName) {
    int32 fileSize = g_pSysFile->GetSize(pszFileName, false);
    if (fileSize > 0) {
        char *buffer = static_cast<char *>(__builtin_alloca(fileSize));
        g_pSysFile->Load(pszFileName, buffer, fileSize, 0, false);
        XML_Parse(buffer, fileSize, 1);
        return true;
    }
    return false;
}

// 0x003da668: ZDifficultySettingsXMLReader::startElement (1572 bytes)
void ZDifficultySettingsXMLReader::startElement(const char *name, const char **atts) {
    if (strcmp("DifficultySettings", name) == 0) {
        return;
    }
    if (strcmp("StandDownTime", name) == 0) {
        ReadFloats(&m_pSettings->fstanddowntime, atts);
        return;
    }
    if (strcmp("FollowTrailTime", name) == 0) {
        ReadFloats(&m_pSettings->ffollowtrailtime, atts);
        return;
    }
    if (strcmp("HuntTargetTrackTime", name) == 0) {
        ReadFloats(&m_pSettings->fhunttargettracktime, atts);
        return;
    }
    if (strcmp("SeeThroughDisguiseDistance", name) == 0) {
        ReadFloats(&m_pSettings->fseethroughdisguisedistance, atts);
        return;
    }
    if (strcmp("SeeThroughDisguiseSpeed", name) == 0) {
        ReadFloats(&m_pSettings->fseethroughdisguisespeed, atts);
        return;
    }
    if (strcmp("ForgetDisguiseSpeed", name) == 0) {
        ReadFloats(&m_pSettings->fforgetdisguisespeed, atts);
        return;
    }
    if (strcmp("RunSuspiciousRange", name) == 0) {
        ReadFloats(&m_pSettings->frunsuspiciousrange, atts);
        return;
    }
    if (strcmp("AccuracyModifier", name) == 0) {
        ReadFloats(&m_pSettings->faccuracymodifier, atts);
        return;
    }
    if (strcmp("BurstLength", name) == 0) {
        ReadFloats(&m_pSettings->fburstlength, atts);
        return;
    }
    if (strcmp("ROFMultiplier", name) == 0) {
        ReadFloats(&m_pSettings->frofmultiplier, atts);
        return;
    }
    if (strcmp("AimSpeed", name) == 0) {
        ReadFloats(&m_pSettings->faimspeed, atts);
        return;
    }
    if (strcmp("DrawSpeedMultiplier", name) == 0) {
        ReadFloats(&m_pSettings->fdrawspeedmultiplier, atts);
        return;
    }
    if (strcmp("ShotHearingRange", name) == 0) {
        ReadFloats(&m_pSettings->fshothearingrange, atts);
        return;
    }
    if (strcmp("ScreamHearingRange", name) == 0) {
        ReadFloats(&m_pSettings->fscreamhearingrange, atts);
        return;
    }
    if (strcmp("CheckFootstepsBehindRange", name) == 0) {
        ReadFloats(&m_pSettings->fcheckfootstepsbehindrange, atts);
        return;
    }
    if (strcmp("ActorRelaxedVisionRange", name) == 0) {
        ReadFloats(&m_pSettings->factorrelaxedvisionrange, atts);
        return;
    }
    if (strcmp("ActorRelaxedFOV", name) == 0) {
        ReadFloats(&m_pSettings->factorrelaxedfov, atts);
        return;
    }
    if (strcmp("ActorAlertVisionRange", name) == 0) {
        ReadFloats(&m_pSettings->factoralertvisionrange, atts);
        return;
    }
    if (strcmp("ActorAlertFOV", name) == 0) {
        ReadFloats(&m_pSettings->factoralertfov, atts);
        return;
    }
    if (strcmp("FallingDamageMultiplier", name) == 0) {
        ReadFloats(&m_pSettings->ffallingdamagemultiplier, atts);
        return;
    }
    if (strcmp("UseCoverPercentage", name) == 0) {
        ReadFloats(&m_pSettings->fusecoverpercentage, atts);
        return;
    }
    if (strcmp("BleedToDeathTime", name) == 0) {
        ReadFloats(&m_pSettings->fbleedtodeathtime, atts);
        return;
    }
    if (strcmp("CivilianAttackHMPercentage", name) == 0) {
        ReadFloats(&m_pSettings->fciviliansattackhmpercentage, atts);
        return;
    }
    if (strcmp("CivilianHideTime", name) == 0) {
        ReadFloats(&m_pSettings->fcivilianhidetime, atts);
        return;
    }
    if (strcmp("LockPickTimeMultiplier", name) == 0) {
        ReadFloats(&m_pSettings->flockpicktimemultiplier, atts);
        return;
    }
    if (strcmp("FriskIntrusionDecayTime", name) == 0) {
        ReadFloats(&m_pSettings->ffriskintrusiondecaytime, atts);
        return;
    }
    if (strcmp("SmallWeaponVisibleMultiplierCivilian", name) == 0) {
        ReadFloats(&m_pSettings->fsmallweaponvisiblemultiplierciv, atts);
        return;
    }
    if (strcmp("SmallWeaponVisibleMultiplierGuard", name) == 0) {
        ReadFloats(&m_pSettings->fsmallweaponvisiblemultipliergrd, atts);
        return;
    }
    if (strcmp("HitmanHitpoints", name) == 0) {
        ReadInts(&m_pSettings->ihitmanhitpoints, atts);
        return;
    }
    if (strcmp("GuardHitpoints", name) == 0) {
        ReadInts(&m_pSettings->iguardhitpoints, atts);
        return;
    }
    if (strcmp("CivilianHitpoints", name) == 0) {
        ReadInts(&m_pSettings->icivilianhitpoints, atts);
        return;
    }
    if (strcmp("TargetHitpoints", name) == 0) {
        ReadInts(&m_pSettings->itargethitpoints, atts);
        return;
    }
    if (strcmp("AutoAim", name) == 0) {
        ReadBools(&m_pSettings->bautoaim, atts);
        return;
    }
    if (strcmp("HeadshotsAgainstHitman", name) == 0) {
        ReadBools(&m_pSettings->bheadshotsagainsthitman, atts);
        return;
    }
    if (strcmp("MoneyMultiplier", name) == 0) {
        ReadFloats(&m_pSettings->fmoneymultiplier, atts);
        return;
    }
    if (strcmp("MaxMoneyMultiplier", name) == 0) {
        ReadFloats(&m_pSettings->fmaxmoneymultiplier, atts);
        return;
    }
}

// 0x003dac8c: ZDifficultySettingsXMLReader::ReadFloats (192 bytes)
// The unit is built with -fno-gcse: the original keeps the per-difficulty stride in a register.
void ZDifficultySettingsXMLReader::ReadFloats(float *setting, const char **atts) {
    int offset = sizeof(sDifficultySettings);
    const char *pszAttributes[4] = { "Rookie", "Normal", "Expert", "Professional" };
    const char **pszAttribute = pszAttributes;
    for (int i = 3; i >= 0; i--) {
        const char *pszValue = GetAttr(atts, *pszAttribute++);
        if (pszValue) {
            *setting = static_cast<float>(atof(pszValue));
        }
        setting = reinterpret_cast<float *>(reinterpret_cast<char *>(setting) + offset);
    }
}

// 0x003dad4c: ZDifficultySettingsXMLReader::ReadInts (184 bytes)
void ZDifficultySettingsXMLReader::ReadInts(int *setting, const char **atts) {
    int offset = sizeof(sDifficultySettings);
    const char *pszAttributes[4] = { "Rookie", "Normal", "Expert", "Professional" };
    const char **pszAttribute = pszAttributes;
    for (int i = 3; i >= 0; i--) {
        const char *pszValue = GetAttr(atts, *pszAttribute++);
        if (pszValue) {
            *setting = atoi(pszValue);
        }
        setting = reinterpret_cast<int *>(reinterpret_cast<char *>(setting) + offset);
    }
}

// 0x003dae04: ZDifficultySettingsXMLReader::ReadBools (196 bytes)
void ZDifficultySettingsXMLReader::ReadBools(unsigned char *setting, const char **atts) {
    int offset = sizeof(sDifficultySettings);
    const char *pszAttributes[4] = { "Rookie", "Normal", "Expert", "Professional" };
    const char **pszAttribute = pszAttributes;
    for (int i = 3; i >= 0; i--) {
        const char *pszValue = GetAttr(atts, *pszAttribute++);
        if (pszValue) {
            *setting = !strcmp("true", pszValue);
        }
        setting = reinterpret_cast<unsigned char *>(reinterpret_cast<char *>(setting) + offset);
    }
}

// 0x003daec8: ZHM3DifficultySettings::ZHM3DifficultySettings (24 bytes)
ZHM3DifficultySettings::ZHM3DifficultySettings() {
    m_bSettingsLoaded = false;
    SetDefaultValues();
}

// 0x003daee0: ZHM3DifficultySettings::SetDefaultValues (440 bytes)
void ZHM3DifficultySettings::SetDefaultValues() {
    sDifficultySettings defaults;
    defaults.fstanddowntime = 20.0f;
    defaults.ffollowtrailtime = 0.0f;
    defaults.fhunttargettracktime = 5.0f;
    defaults.fseethroughdisguisedistance = 0.5f;
    defaults.fseethroughdisguisespeed = 0.5f;
    defaults.fforgetdisguisespeed = 2.0f;
    defaults.frunsuspiciousrange = 0.0f;
    defaults.faccuracymodifier = 1.0f;
    defaults.fburstlength = 0.4f;
    defaults.frofmultiplier = 1.0f;
    defaults.faimspeed = 0.2f;
    defaults.fdrawspeedmultiplier = 0.2f;
    defaults.fshothearingrange = 20.0f;
    defaults.fscreamhearingrange = 7.0f;
    defaults.fcheckfootstepsbehindrange = 2.0f;
    defaults.factorrelaxedvisionrange = 3000.0f;
    defaults.factorrelaxedfov = 60.0f;
    defaults.factoralertvisionrange = 5000.0f;
    defaults.factoralertfov = 120.0f;
    defaults.ffallingdamagemultiplier = 1.0f;
    defaults.fusecoverpercentage = 0.75f;
    defaults.fbleedtodeathtime = 10.0f;
    defaults.fciviliansattackhmpercentage = 0.1f;
    defaults.fcivilianhidetime = 5.0f;
    defaults.flockpicktimemultiplier = 1.0f;
    defaults.ffriskintrusiondecaytime = 1.0f;
    defaults.fsmallweaponvisiblemultiplierciv = 1.0f;
    defaults.fsmallweaponvisiblemultipliergrd = 1.0f;
    defaults.ihitmanhitpoints = 60;
    defaults.iguardhitpoints = 50;
    defaults.icivilianhitpoints = 50;
    defaults.itargethitpoints = 50;
    defaults.bautoaim = 0;
    defaults.bheadshotsagainsthitman = 0;
    defaults.fmaxmoneymultiplier = 2.0f;
    defaults.fmoneymultiplier = 1.0f;
    for (int i = 0; i < 4; i++) {
        sDifficultySettings &slot = difficultySettings[i];
        slot = defaults;
    }
}

// 0x003db098: ZHM3DifficultySettings::LoadSettings (148 bytes)
void ZHM3DifficultySettings::LoadSettings() {
    ZDifficultySettingsXMLReader XMLReader(difficultySettings);
    ZFilePath DifficultySettingsFilePath;
    setlocale(LOCALE_MONETARY, "English");
    DifficultySettingsFilePath.Clear();
    DifficultySettingsFilePath.Append("DifficultySettings.xml");
    XMLReader.XMLParse(DifficultySettingsFilePath.AsChar());
    m_bSettingsLoaded = true;
}

// 0x003db12c: ZHM3DifficultySettings::GetDifficultySettings (84 bytes)
OBM_FN sDifficultySettings ZHM3DifficultySettings::GetDifficultySettings(int level) {
    const sDifficultySettings *settings = difficultySettings + level;
    return *settings;
}

