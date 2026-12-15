#include "engine/enginedata/gamedata.h"
#include "common/zstl/zstlstring.h"
#include "engine/animation/animation.h"
#include "engine/system/actions_new.h"
#include "engine/audio/sounddefowner.h"
#include "engine/audio/soundengine/sound.h"
#include "engine/boids/boidsystem/boidsystem.h"
#include "engine/geomsextend/zlnkwhands.h"
#include "engine/geomsextend/zplayer.h"
#include "engine/globals/globals.h"
#include "engine/serializerlib/serializerstream.h"
#include "engine/system/debugbreak.h"
#include "engine/enginedata/enginedatabase.h"
#include "engine/enginedata/gamestats.h"
#include "engine/system/sysinput.h"
#include "engine/system/sysinterface.h"
#include "engine/zstdlib/zstring.h"
#include "engine/zwindows/xmlinterface/system/menuelements.h"
#include "openblood/crt.h"
#include "openblood/replaceable.h"

ZGameDataStripDB *g_pSTRIPDB = 0;

// 0x0014a67c: ZGameData::ZGameData (216 bytes)
ZGameData::ZGameData()
    : m_pMenuElements(0),
      m_pStats(0),
      m_pSoundDef_OSD(0),
      m_pSoundDef_Effects(0),
      m_bGameJustLoaded(false) {
    m_pTrackLinkObjectList = 0;
    m_bDisableDust = false;
    m_pParticleTemplates = new REFTAB(16, 0);
    m_pkBoidSystem = new ZBoidSystem(g_pEngineData->m_pPathfinder4Data);
    for (int i = 0; i < 4; i++)
        m_apPlayerIndex[i] = 0;
    g_pSTRIPDB = new ZGameDataStripDB;
}

// 0x0014a754: ZGameData::~ZGameData (304 bytes)
ZGameData::~ZGameData() {
    delete m_pParticleTemplates;
    delete m_pkBoidSystem;
    delete g_pSTRIPDB;
    delete m_pStats;
    g_pSTRIPDB = 0;
}

// 0x0014aaf4: ZGameData::PostFrameUpdate (8 bytes)
void ZGameData::PostFrameUpdate() {}

// 0x0014aafc: ZGameData::PreFrameUpdate (24 bytes)
void ZGameData::PreFrameUpdate() {
    m_pkBoidSystem->FrameUpdate();
}

// 0x0014ab14: ZGameData::OnLevelChangeBegin (72 bytes)
void ZGameData::OnLevelChangeBegin() {
    if (m_pMenuElements)
        m_pMenuElements->ReadXML();
    SysInput::instance->ResetTables(true);
}

// 0x0014ab5c: ZGameData::SetPlayer (92 bytes)
void ZGameData::SetPlayer(ZPlayer *pPlayer, int32 iPlayerIndex) {
    if (!m_apPlayerIndex[iPlayerIndex])
        m_apPlayerIndex[iPlayerIndex] = pPlayer;
    if (iPlayerIndex == 0 && pPlayer) {
        if (g_pSysInterface->m_pSoundDll)
            g_pSysInterface->m_pSoundDll->SetPlayerListener(*pPlayer);
    }
}

// 0x0014abb8: ZGameData::RemapRefs (8 bytes)
void ZGameData::RemapRefs(uint32 *pRemaps, uint32 lNrPackedGeoms) {}

// 0x0014abc0: ZGameData::InsertIconsInText (288 bytes)
void ZGameData::InsertIconsInText(zstring &sDestination, const char *pszSource, bool bUpperCase) {
    const char *pszText = pszSource;
    sDestination.clean();
    if (!pszSource)
        return;
    UTC4CHAR uCurrentChar;
    while ((uCurrentChar = GetNextUTC4Char(pszText)) != 0) {
        if (uCurrentChar == '{') {
            while (*pszText && *pszText != '}')
                pszText++;
            zstring sIconName(++pszSource, pszText - pszSource);
            AddIconToText(sDestination, sIconName.c_str(), bUpperCase);
            pszText++;
            pszSource = pszText;
        } else {
            sDestination.append(pszSource, pszText, std::forward_iterator_tag());
            pszSource = pszText;
        }
    }
}

// 0x0014ace0: ZGameData::ZStringToUpper (128 bytes)
OBM_FN void ZGameData::ZStringToUpper(zstring &sDestination, const char *pszSource) {
    UTC4CHAR uCurrentChar;
    while ((uCurrentChar = GetNextUTC4Char(pszSource)) != 0) {
        unsigned char tmp[5];
        int8 iLength = UTC4ToUTF8(tmp, toupper(uCurrentChar));
        tmp[iLength] = 0;
        sDestination += reinterpret_cast<const char *>(tmp);
    }
}

// 0x0014ad60: ZGameData::GetStats (80 bytes)
ZGameStats &ZGameData::GetStats() {
    if (!m_pStats) {
        m_pStats = new ZGameStats;
    }
    return *m_pStats;
}

enum EPadIconGlyph {
    GLYPH_BULLET_SQUARE = 0xE008,
    GLYPH_CROSS = 0xE007,
    GLYPH_CIRCLE = 0xE004,
    GLYPH_SQUARE = 0xE005,
    GLYPH_TRIANGLE = 0xE006,
    GLYPH_START = 0xE009
};

// 0x0014adb0: ZGameData::GetIcon (600 bytes)
OBM_FN const char *ZGameData::GetIcon(const char *pszIcon, bool bUpperCase) {
    const char *pszName = Action::instance->GetSystemKeyName(pszIcon, true);
    if (pszName && strlen(pszName) == 0)
        pszName = pszIcon;
    uint32 eIcon = 0;
    if (!strcmp(pszIcon, "bullet_square"))
        eIcon = GLYPH_BULLET_SQUARE;
    if (!strcasecmp(pszName, "cross"))
        eIcon = GLYPH_CROSS;
    if (!strcasecmp(pszName, "circle"))
        eIcon = GLYPH_CIRCLE;
    if (!strcasecmp(pszName, "square"))
        eIcon = GLYPH_SQUARE;
    if (!strcasecmp(pszName, "triangle"))
        eIcon = GLYPH_TRIANGLE;
    if (!strcasecmp(pszName, "start"))
        eIcon = GLYPH_START;
    if (!strcasecmp(pszName, "select"))
        return "SELECT";
    if (!strcasecmp(pszName, "left2"))
        return "L2";
    if (!strcasecmp(pszName, "left1"))
        return "L1";
    if (!strcasecmp(pszName, "leftstick"))
        return "L3";
    if (!strcasecmp(pszName, "rightstick"))
        return "R3";
    if (!strcasecmp(pszName, "left"))
        return "left";
    if (!strcasecmp(pszName, "right"))
        return "right";
    if (!strcasecmp(pszName, "up"))
        return "up";
    if (!strcasecmp(pszName, "down"))
        return "down";
    if (!strcasecmp(pszName, "right1"))
        return "R1";
    if (!strcasecmp(pszName, "Map"))
        return "L2";
    static char szBuffer[5];
    if (eIcon) {
        UTC4ToUTF8(reinterpret_cast<unsigned char *>(szBuffer), eIcon);
        return szBuffer;
    }
    return 0;
}

// 0x0014b008: ZGameData::AddIconToText (100 bytes)
void ZGameData::AddIconToText(zstring &sDestination, const char *pszIcon, bool bUpperCase) {
    const char *szIcon = GetIcon(pszIcon, bUpperCase);
    if (szIcon)
        sDestination += szIcon;
}

// 0x0014b06c: ZGameData::LoadSave (60 bytes)
void ZGameData::LoadSave(ISerializerStream &stream, bool isSaving) {
    m_bGameJustLoaded = stream.IsLoading();
}

// 0x0014b0a8: ZGameData::Init (144 bytes)
void ZGameData::Init() {
    if (m_pMenuElements)
        m_pMenuElements->Init();
    if (IsFrontEnd())
        SysInput::instance->SetActiveController(-1);
    else
        SysInput::instance->SetActiveController(SysInput::instance->m_iActiveController);
    ZLNKWHANDS::StaticReset();
    Animation::Model::ResolveStaticResourceRefs();
}

// 0x0014b138: ZGameData::SetAudioOSDInterface (16 bytes)
void ZGameData::SetAudioOSDInterface(ZSDOwner *pInterface) {
    m_pSoundDef_OSD = pInterface;
    pInterface->SetEnsureOneChannel(true);
}

// 0x0014b148: ZGameData::LoadGameFailureScene (44 bytes)
const char *ZGameData::LoadGameFailureScene() {
    return g_pEngineData->GetSceneName();
}

// 0x0043cea4: ZGameData::Init2 (8 bytes)
void ZGameData::Init2() {}

// 0x0043ceac: ZGameData::OnLevelChangeLoadDone (8 bytes)
void ZGameData::OnLevelChangeLoadDone() const {}

// 0x0043ceb4: ZGameData::OnLevelChangeFinish (8 bytes)
void ZGameData::OnLevelChangeFinish() const {}

// 0x0043cebc: ZGameData::AddGeomToCheckPoint (8 bytes)
void ZGameData::AddGeomToCheckPoint(ZGEOM *pGeom) {}

// 0x0043cec4: ZGameData::AddEventToCheckPoint (8 bytes)
void ZGameData::AddEventToCheckPoint(ZEventBase *pEvent) {}

// 0x0043cecc: ZGameData::AddItemOnGround (8 bytes)
void ZGameData::AddItemOnGround(ZItem *pItem) {}

// 0x0043ced4: ZGameData::RemoveItemOnGround (8 bytes)
void ZGameData::RemoveItemOnGround(ZItem *pItem) {}

// 0x0043cedc: ZGameData::CheckPointSave (8 bytes)
void ZGameData::CheckPointSave(ZCheckPointBuffer &CheckPointBufferSave) {}

// 0x0043cee4: ZGameData::CheckPointLoad (8 bytes)
void ZGameData::CheckPointLoad(ZCheckPointBuffer &CheckPointBufferLoad) {}

// 0x0043ceec: ZGameData::IsFrontEnd (8 bytes)
bool ZGameData::IsFrontEnd() const {
    return true;
}

// 0x0043cef4: ZGameData::InitExcludedAnimNames (12 bytes)
void ZGameData::InitExcludedAnimNames(uint32 *pData) {
    ZDebugBreak();
}

// 0x0043cf00: ZGameData::GetAnimExclude (12 bytes)
ZAnimExclude *ZGameData::GetAnimExclude() {
    ZDebugBreak();
    return 0;
}

// 0x0043cf0c: ZGameData::InitWeaponHandles (12 bytes)
void ZGameData::InitWeaponHandles(uint32 *pData) {
    ZDebugBreak();
}

// 0x0043cf18: ZGameData::GetTotalWeaponPrimsCount (8 bytes)
uint32 ZGameData::GetTotalWeaponPrimsCount() const {
    return 0;
}

// 0x0043cf20: ZGameData::GetTotalWeaponPrims (8 bytes)
uint32 *ZGameData::GetTotalWeaponPrims() const {
    return 0;
}

// 0x0043cf28: ZGameData::GetUsedWeaponPrimsCount (8 bytes)
uint32 ZGameData::GetUsedWeaponPrimsCount() const {
    return 0;
}

// 0x0043cf30: ZGameData::GetUsedWeaponPrims (8 bytes)
uint32 *ZGameData::GetUsedWeaponPrims() const {
    return 0;
}

// 0x0043cf38: ZGameData::GetBigWeaponPrimsCount (8 bytes)
uint32 ZGameData::GetBigWeaponPrimsCount() const {
    return 0;
}

// 0x0043cf40: ZGameData::GetBigWeaponPrims (8 bytes)
uint32 *ZGameData::GetBigWeaponPrims() const {
    return 0;
}

// 0x0043cf48: ZGameData::OnDecalRemoval (8 bytes)
void ZGameData::OnDecalRemoval(uint32 index) const {}

// 0x0043cf50: ZGameData::GetSuitcaseWeaponPrims (12 bytes)
void ZGameData::GetSuitcaseWeaponPrims(int &Count, uint32 *pPrims) const {
    ZDebugBreak();
}

// 0x0043cf5c: ZGameData::IsInCutsequence (8 bytes)
bool ZGameData::IsInCutsequence() { return false; }

// 0x0043cf64: std::allocator<ZBoid*>::deallocate (40 bytes)
template void std::allocator<ZBoid *>::deallocate(ZBoid **p, unsigned int n);

// 0x0043cf8c: std::basic_string<char, std::string_char_traits<char>, std::allocator<char> >::~basic_string (44 bytes)

