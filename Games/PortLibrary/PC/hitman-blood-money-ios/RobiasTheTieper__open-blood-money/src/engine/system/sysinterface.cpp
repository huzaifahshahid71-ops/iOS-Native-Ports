#include "engine/system/sysinterface.h"
#include "common/zstl/zstltree.h"
#include "engine/zstdlib/ccom.h"
#include "engine/geomsbase/baseevent.h"
#include "engine/geomsbase/zgeom.h"
#include "engine/system/inifileprocessor.h"
#include "engine/serializerlib/serializerstream.h"
#include "engine/enginedata/enginedatabase.h"
#include "engine/globals/globals.h"
#include "engine/system/sysinput.h"
#include "openblood/crt.h"

extern CGlobalCom g_GlobalCom;
#define alloca(size) __builtin_alloca(size)
extern int32 LoadIniFile(const char *pName, char **pFile);

class ZRenderDll;
ZRenderBaseDll *g_pRenderDll = 0;

namespace Action {
int Initialize();
int Free();
}

// 0x0012b50c: ZSysInterface::CalcClassInfoNrs (244 bytes)
void ZSysInterface::CalcClassInfoNrs() {
    uint32 iClassInfoNr = 0;
    for (ZFactory<ZGEOM>::Iterator i1 = ZGEOM::GetFactory().Begin(); i1 != ZGEOM::GetFactory().End(); ++i1) {
        i1->m_iClassInfoNr = iClassInfoNr++;
    }
    for (ZFactory<ZBaseConRout>::Iterator i2 = ZBaseConRout::GetFactory().Begin();
        i2 != ZBaseConRout::GetFactory().End(); ++i2) {
        i2->m_iClassInfoNr = iClassInfoNr++;
    }
}

// 0x0012b600: ZSysInterface::CreateGeomClassInfoData (276 bytes)
void ZSysInterface::CreateGeomClassInfoData() {
    for (ZFactory<ZGEOM>::Iterator i1 = ZGEOM::GetFactory().Begin(); i1 != ZGEOM::GetFactory().End(); ++i1) {
        ZGEOMCLASSINFO &info = *i1;
        info.m_lSceneInstanceCount = 0;
        if (!info.ParentClass()) {
            continue;
        }
        for (ZFactory<ZGEOM>::Iterator i2 = ZGEOM::GetFactory().Begin(); i2 != ZGEOM::GetFactory().End(); ++i2) {
            ZCLASSINFO &candidate = *i2;
            if (strcasecmp(info.ParentClass(), candidate.ClassInfoName()) == 0) {
                info.Parent = &candidate;
                break;
            }
        }
    }
}

// 0x0012b714: ZSysInterface::ResetClassInstanceCount (228 bytes)
void ZSysInterface::ResetClassInstanceCount() {
    for (ZFactory<ZGEOM>::Iterator i = ZGEOM::GetFactory().Begin(); i != ZGEOM::GetFactory().End(); ++i) {
        i->m_lSceneInstanceCount = 0;
    }
    for (ZFactory<ZBaseConRout>::Iterator i = ZBaseConRout::GetFactory().Begin();
        i != ZBaseConRout::GetFactory().End(); ++i) {
        i->m_lSceneInstanceCount = 0;
    }
}

// 0x0012b7f8: ZSysInterface::CalcDeriveIds (596 bytes)
void ZSysInterface::CalcDeriveIds() {
    std::map<int, SClassInfoHolder> DeriveMap;
    for (ZFactory<ZGEOM>::Iterator i1 = ZGEOM::GetFactory().Begin(); i1 != ZGEOM::GetFactory().End(); ++i1) {
        SClassInfoHolder s;
        s.m_pClassInfo = &*i1;
        s.m_pFirstChild = 0;
        s.m_pNext = 0;
        std::pair<std::map<int, SClassInfoHolder>::iterator, bool> ins =
            DeriveMap.insert(std::pair<int const, SClassInfoHolder>(s.m_pClassInfo->Type(), s));
    }
    for (std::map<int, SClassInfoHolder>::iterator i2 = DeriveMap.begin(); i2 != DeriveMap.end(); ++i2) {
        SClassInfoHolder &ClassInfoHolder = i2->second;
        ZGEOMCLASSINFO *pGeomClassInfo = ClassInfoHolder.m_pClassInfo;
        if (pGeomClassInfo->Parent) {
            std::map<int, SClassInfoHolder>::iterator it =
                DeriveMap.find(static_cast<ZGEOMCLASSINFO *>(pGeomClassInfo->Parent)->Type());
            SClassInfoHolder &ParentClassInfoHolder = it->second;
            ClassInfoHolder.m_pNext = ParentClassInfoHolder.m_pFirstChild;
            ParentClassInfoHolder.m_pFirstChild = &ClassInfoHolder;
        }
    }
    std::map<int, SClassInfoHolder>::iterator it = DeriveMap.find(0);
    if (it != DeriveMap.end()) {
        it->second.Validate(0, 0, 0);
    }
}

// 0x0012ba4c: SClassInfoHolder::Validate (200 bytes)
void SClassInfoHolder::Validate(TypeID id, TypeID mask, unsigned int length) {
    m_pClassInfo->SetTypeIDAndMask(id, mask);

    uint32 n_subclasses = 0;
    for (SClassInfoHolder *p = m_pFirstChild; p; p = p->m_pNext) {
        ++n_subclasses;
    }

    uint32 n_required_bits = GetMaskWidth(n_subclasses);
    TypeID inc = 1 << length;
    length += n_required_bits;
#if defined(OPENBLOOD_TARGET_PS2)
    mask = 0xffffffff >> -length;
#else
    // The EE's srl masks the shift count to five bits; the source relies on
    // that when length is 0 (the count becomes 32). Spell the mask out so the
    // host compiler cannot treat the shift as undefined.
    mask = 0xffffffffu >> ((-static_cast<int32>(length)) & 31);
#endif
    for (SClassInfoHolder *p = m_pFirstChild; p; p = p->m_pNext) {
        id += inc;
        p->Validate(id, mask, length);
    }
}

// 0x0012bb14: ZSysInterface::ZSysInterface (272 bytes)
ZSysInterface::ZSysInterface(int32 hInstance)
    : m_fRealTime(0), m_fRealPreTime(0), m_fActualTime(0), m_fMainCurTime(0), FrameTime(0), PreFrameTime(0),
      FrameTimeOffset(0), m_fFrameTimeLastKey(0), m_hInstance(hInstance), m_pSoundDll(0) {
    g_pRenderDll = 0;
    Initialize(hInstance);
}

// 0x0012bc24: ZSysInterface::Initialize (524 bytes)
void ZSysInterface::Initialize(int32 hInstance) {
    CreateGeomClassInfoData();
    CalcClassInfoNrs();
    CalcDeriveIds();
    m_bEthernetCableConnected = false;
    m_bEthernetCableMessageVisible = false;
    m_bMoviePlaying = false;
    m_iTimeMultiplier_Locked = 0;
    m_fTimeMultiplier_override = -1.0f;
    m_RunMode = RUNTIME;
    m_bUseAudioInViewer = false;
    m_bFollowRealTime = false;
    m_bTextures = true;
    m_bSRandDone = false;
    g_pSysInterface = this;
    m_bRefsLocked = false;
    m_bStitchStrips = true;
    m_bQuit = false;
    m_bInitStatus = false;
    m_fTimeMultiplier = 1.0f;
    m_lIsActive = 0;
    m_bDoDeactivate = true;
    m_bAlwaysPack = false;
    m_bAlwaysPackPathFinder = false;
    m_bDisableConfig = false;
    m_bReloadRender = false;
    m_bFullScreen = false;
    m_lBitsPerPixel = 0;
    m_lTextureResolution = 0;
    m_lShadowDetail = 2;
    m_bDisableOptions = false;
    m_bDisplayMemory = false;
    m_bDisplayTimeBar = false;
    m_bDisplayStatCounter = false;
    m_b3DStereo = false;
    m_fDirection = -1.0f;
    m_bPostFiltersAvailable = true;
    m_bWantBlood = true;
    m_bPathfinderInfo = false;
    m_bRunTimeCompileEnabled = false;
    m_bUseGameController = false;
    m_bUseDirectInputMouse = false;
    m_bUseDirectInputKeyboard = false;
    m_iHeroControlMode = -1;
    m_bDisableLight = false;
    CycSec = 0;
    m_ulSystemMemory = 0;
    m_ulVideoMemory = 0;
    m_bDebugActive = false;
    WindowFirst = 0;
    m_v4ProgressBarRect[0] = 0.125f;
    m_v4ProgressBarRect[1] = 0.48f;
    m_v4ProgressBarRect[2] = 0.75f;
    m_v4ProgressBarRect[3] = 0.04f;
    m_pConfiguration = 0;
    m_fFramesPerSecond = 60.0f;
    FrameTimeOffset = 0;
    DeltaFrameTime = 0;
    m_fActualTimeDelta = 0;
    m_fRealTimeDelta = 0;
    m_fRealTime = 0;
    m_fRealPreTime = 0;
    m_fFramesPerSecond = 60.0f;
    m_lFrameCount = 1;
    m_fAutoExitTime = 0;
    m_bDebugAnimPack = false;
    m_bUsingRawProjectPath = false;
    m_sScenesPath = "SCENES";
    m_eGameMode = 0;
    m_bScriptEnableSanityCheck = false;
    m_bScriptDebug = true;
    m_bScriptDebugPrint = true;
}

// 0x0012be30: ZSysInterface::FollowRealtime (12 bytes)
void ZSysInterface::FollowRealtime(bool bFollowRealTime) {
    m_bFollowRealTime = bFollowRealTime;
}

// 0x0012be3c: ZSysInterface::~ZSysInterface (208 bytes)
ZSysInterface::~ZSysInterface() {}

// 0x0012bf0c: ZSysInterface::~ZSysInterface (208 bytes)

// 0x0012bfdc: ZSysInterface::~ZSysInterface (208 bytes)

// 0x0012c0ac: ZSysInterface::Vsprintf (32 bytes)
int ZSysInterface::Vsprintf(char *buffer, const char *format, __builtin_va_list argptr) {
    return vsprintf(buffer, format, argptr);
}

// 0x0012c0cc: ZSysInterface::BeforeFormat (8 bytes)
ZSysInterface *ZSysInterface::BeforeFormat() {
    return this;
}

// 0x0012c0d4: ZSysInterface::LoadSave (264 bytes)
void ZSysInterface::LoadSave(ISerializerStream &stream) {
    m_fRealTime.LoadSave(stream);
    stream.Exchange("m_fRealTimeDelta", m_fRealTimeDelta);
    m_fRealPreTime.LoadSave(stream);
    m_fActualTime.LoadSave(stream);
    stream.Exchange("m_fActualTimeDelta", m_fActualTimeDelta);
    m_fMainCurTime.LoadSave(stream);
    stream.Exchange("m_lFrameCount", m_lFrameCount);
    FrameTime.LoadSave(stream);
    PreFrameTime.LoadSave(stream);
    stream.Exchange("DeltaFrameTime", DeltaFrameTime);
    FrameTimeOffset.LoadSave(stream);
    stream.Exchange("CycSec", CycSec);
    stream.Exchange("m_lRandSeed", m_lRandSeed);
    stream.Exchange("m_bSRandDone", m_bSRandDone);
}

// 0x0012c1dc: ZSysInterface::LockRefs (12 bytes)
void ZSysInterface::LockRefs() {
    m_bRefsLocked = true;
}

// 0x0012c1e8: ZSysInterface::UnlockRefs (8 bytes)
void ZSysInterface::UnlockRefs() {
    m_bRefsLocked = false;
}

// 0x0012c1f0: ZSysInterface::InitActionMap (20 bytes)
void ZSysInterface::InitActionMap() {
    Action::Initialize();
}

// 0x0012c204: ZSysInterface::FreeActionMap (20 bytes)
void ZSysInterface::FreeActionMap() {
    Action::Free();
}

// 0x0012c218: ZSysInterface::ProjectPath (44 bytes)
MYSTR ZSysInterface::ProjectPath() const {
    return m_sProjectPath;
}

// 0x0012c244: ZSysInterface::DefaultScene (44 bytes)
MYSTR ZSysInterface::DefaultScene() const {
    return m_sDefaultScene;
}

// 0x0012c270: ZSysInterface::WorldPath (124 bytes)
MYSTR ZSysInterface::WorldPath() const {
    return m_sProjectPath + "Geometry";
}

// 0x0012c2ec: ZSysInterface::DataPath (124 bytes)
MYSTR ZSysInterface::DataPath() const {
    return m_sProjectPath + "Data";
}

// 0x0012c368: ZSysInterface::ScenesPath (72 bytes)
MYSTR ZSysInterface::ScenesPath() const {
    return m_sProjectPath + m_sScenesPath;
}

// 0x0012c3b0: ZSysInterface::MastersPath (144 bytes)
MYSTR ZSysInterface::MastersPath() const {
    return WorldPath() + "/Masters";
}

// 0x0012c440: ZSysInterface::MaterialsPath (124 bytes)
MYSTR ZSysInterface::MaterialsPath() const {
    return m_sProjectPath + "Materials";
}

// 0x0012c4bc: ZSysInterface::SoundsPath (124 bytes)
MYSTR ZSysInterface::SoundsPath() const {
    return m_sProjectPath + "Audio";
}

// 0x0012c538: ZSysInterface::LocalePath (288 bytes)
MYSTR ZSysInterface::LocalePath() const {
    char *szLocalePath = 0;
    if (GetOption("Locale", &szLocalePath)) {
        return m_sProjectPath + "Locale\\" + szLocalePath;
    }
    return m_sProjectPath + "Locale";
}

// 0x0012c658: ZSysInterface::SaveGamePath (124 bytes)
MYSTR ZSysInterface::SaveGamePath() const {
    return m_sProjectPath + "Save";
}

// 0x0012c6d4: ZSysInterface::ProjectName (252 bytes)
MYSTR ZSysInterface::ProjectName() const {
    char *pProjectName = strrchr(m_sProjectPath, ':');
    if (!pProjectName) {
        MYSTR sProjectName("");
        return sProjectName;
    }
    pProjectName = strchr(pProjectName, '\\');
    if (!pProjectName) {
        MYSTR sProjectName("");
        return sProjectName;
    }
    MYSTR sProjectName = pProjectName + 1;
    pProjectName = strchr(sProjectName, '\\');
    if (!pProjectName) {
        return "";
    }
    *pProjectName = 0;
    return sProjectName;
}

// 0x0012c7d0: ZSysInterface::DatabasePath (232 bytes)
MYSTR ZSysInterface::DatabasePath() const {
    MYSTR sName;
    sName = ProjectName();
    if (sName.Length() == 0) {
        return sName;
    }
    MYSTR sPath;
    sPath = "P:\\";
    sPath += sName;
    return sPath;
}

// 0x0012c8b8: ZSysInterface::TexturePath (256 bytes)
MYSTR ZSysInterface::TexturePath() const {
    MYSTR sPath;
    if (m_sTexturePath.Length() != 0) {
        sPath = m_sTexturePath;
    } else {
        sPath = "P:\\";
        sPath += ProjectName();
    }
    sPath += "\\TextureMaps";
    return sPath;
}

// 0x0012c9b8: ZSysInterface::CorrectSceneFileName (352 bytes)
MYSTR ZSysInterface::CorrectSceneFileName(const char *pName) {
    if (!pName[0]) {
        MYSTR sSceneFileName("");
        return sSceneFileName;
    }
    MYSTR sSceneFileName = pName;
    if (!strchr(sSceneFileName, ':')) {
        sSceneFileName = ScenesPath() + MYSTR("\\") + MYSTR(pName);
    }
    return sSceneFileName;
}

// 0x0012cb18: ZSysInterface::SPrintF (56 bytes)
int ZSysInterface::SPrintF(char *buf, const char *Format, ...) {
    __builtin_va_list args;
    __builtin_stdarg_start(args, Format);
    return vsprintf(buf, Format, args);
}

// 0x0012cb50: ZSysInterface::SetCmdLine (76 bytes)
void ZSysInterface::SetCmdLine(const char *Str) {
    m_sCmdLine = Str;
}

// 0x0012cb9c: ZSysInterface::SRand (16 bytes)
void ZSysInterface::SRand(int32 lSeed, char *pSourceFile, int32 lLineNr) {
    m_lRandSeed = lSeed;
    m_bSRandDone = true;
}

// 0x0012cbac: ZSysInterface::Rand (36 bytes)
int32 ZSysInterface::Rand(char *pSourceFile, int32 lLineNr) {
#if defined(OPENBLOOD_TARGET_PS2)
    m_lRandSeed = m_lRandSeed * 0x10dcd + 1;
#else
    // The generator wraps on purpose; the EE multiplies with mult, whose low
    // 32 bits are the same as an unsigned multiply. Signed overflow in C is
    // undefined, so spell the wrap out for the host.
    m_lRandSeed = static_cast<int32>(static_cast<uint32>(m_lRandSeed) * 0x10dcdu + 1u);
#endif
    return (m_lRandSeed >> 8) & 0x7fff;
}

// 0x0012cbd0: ZSysInterface::FRand (60 bytes)
float ZSysInterface::FRand(char *pSourceFile, int32 lLineNr) {
    return Rand(pSourceFile, lLineNr) / 32768.0f;
}

// 0x0012cc0c: ZSysInterface::FRand1 (76 bytes)
float ZSysInterface::FRand1(char *pSourceFile, int32 lLineNr) {
    return (Rand(pSourceFile, lLineNr) - 16384.0f) / 16384.0f;
}

// 0x0012cc58: ZSysInterface::NormalizePath (160 bytes)
void ZSysInterface::NormalizePath(MYSTR *pPath) {
    char szDebugText[128];
    char *path = *pPath;
    unsigned int length = strlen(path);
    if (length) {
        for (unsigned int i = 0; i != length; ++i) {
            if (path[i] == '/') {
                path[i] = '\\';
            }
        }
        if (path[length - 1] != '\\') {
            *pPath += MYSTR("\\");
        }
    }
}

// 0x0012ccf8: ZSysInterface::CloseDown (12 bytes)
void ZSysInterface::CloseDown() {
    m_bQuit = true;
}

// 0x0012cd04: ZSysInterface::SetOption (32 bytes)
void ZSysInterface::SetOption(const char *pszName, const char *pszArgs) {
    g_GlobalCom.SetVal(pszName, pszArgs, CCOM_TYPE_STRING);
}

// 0x0012cd24: ZSysInterface::GetOption (60 bytes)
bool ZSysInterface::GetOption(const char *pszName, char **pszArgs) const {
    char *pszResult = g_GlobalCom.GetVal(pszName);
    if (pszArgs) {
        *pszArgs = pszResult;
    }
    return pszResult != 0;
}

// 0x0012cd60: ZSysInterface::RemoveOption (32 bytes)
void ZSysInterface::RemoveOption(const char *pszName) {
    g_GlobalCom.RemoveVal(pszName, 0);
}

// 0x0012cd80: ZSysInterface::ParseOptions (2072 bytes)
void ZSysInterface::ParseOptions() {
    char *Data;

    if (g_pSysInterface->GetOption("DebugAnimPack", &Data)) {
        m_bDebugAnimPack = true;
    }

    if (g_pSysInterface->GetOption("AutoExit", &Data)) {
        m_fAutoExitTime = atof(Data);
    }

    if (g_pSysInterface->GetOption("ConfigFile", &Data)) {
        m_sConfigFile = Data;

        if (m_sConfigFile[0] == '%') {
            int i = 1;
            while (m_sConfigFile[i] != '%') {
                i++;
            }
            while (m_sConfigFile[++i] == '\\' || m_sConfigFile[i] == '/') {
            }
            const char *pszTemp = m_sConfigFile + 1;
            if (strncmp(pszTemp, "USERPROFILE", 11) == 0) {
                char szUserPath[128];
                strcpy(szUserPath, g_pSysInterface->GetSuggestedUserPath());
                strcat(szUserPath, g_pSysInterface->m_sGameTitle);
                strcat(szUserPath, "\\");
                strcat(szUserPath, m_sConfigFile + i);
                m_sConfigFile = szUserPath;
            }
        }
    }

    if (g_pSysInterface->GetOption("DefaultScene", &Data)) {
        int32 lLen = strlen(Data);
        if (Data[0] == '"' && Data[lLen - 1] == '"') {
            m_sDefaultScene = Data + 1;
            m_sDefaultScene[lLen - 2] = 0;
        } else {
            m_sDefaultScene = Data;
        }
    }

    if (g_pSysInterface->GetOption("DisableLight", &Data)) {
        m_bDisableLight = true;
    }

    if (g_pSysInterface->GetOption("DisableConfig", &Data)) {
        m_bDisableConfig = true;
    }

    if (g_pSysInterface->GetOption("DisplayMemory", &Data)) {
        m_bDisplayMemory = true;
    }

    if (g_pSysInterface->GetOption("HeroControlMode", &Data)) {
        m_iHeroControlMode = atol(Data);
    }

    if (g_pSysInterface->GetOption("GamepadMode", &Data)) {
        SysInput::instance->m_iMode |= 1;
    }

    if (g_pSysInterface->GetOption("LocaleFile", &Data)) {
        m_sLocaleFile = Data;
    }

    if (g_pSysInterface->GetOption("MasterProject", &Data)) {
        m_sDefaultMasterBank = Data;
    }

    if (g_pSysInterface->GetOption("NoBlood", &Data)) {
        m_bWantBlood = false;
    }

    if (g_pSysInterface->GetOption("ProjectPath", &Data)) {
        m_sProjectPath = Data;
        NormalizePath(&m_sProjectPath);
        m_sProjectPath += "Final\\";
    }

    if (g_pSysInterface->GetOption("ProjectFile", &Data)) {
        SetRunMode(VIEWER);

        m_sDefaultScene = "";
        m_sProjectFile = Data;

        if (m_sProjectFile[0] == '"' && strchr(m_sProjectFile, '"')) {
            char *szTemp = static_cast<char *>(alloca(m_sProjectFile.Length()));
            strcpy(szTemp, m_sProjectFile + 1);
            *strchr(szTemp, '"') = 0;
            m_sProjectFile = szTemp;
        }
    }

    if (g_pSysInterface->GetOption("AnimCollection", &Data) || g_pSysInterface->GetOption("AnimFile", &Data)) {
        SetRunMode(ANIMATION_VIEWER);
    }

    if (g_pSysInterface->GetOption("EnableAudioInViewer", &Data)) {
        m_bUseAudioInViewer = true;
    }

    if (g_pSysInterface->GetOption("RawProjectPath", &Data)) {
        m_sProjectPath = Data;
        NormalizePath(&m_sProjectPath);
        m_bUsingRawProjectPath = true;
    }

    if (g_pSysInterface->GetOption("ScenesPath", &Data)) {
        m_sScenesPath = Data;
    }

    g_pSysInterface->GetOption("ShowGeomMem", &Data);

    if (g_pSysInterface->GetOption("ScriptDebugPrint", &Data)) {
        m_bScriptDebugPrint = true;
    }

    if (g_pSysInterface->GetOption("ScriptEnableSanityCheck", &Data)) {
        m_bScriptEnableSanityCheck = true;
    }

    if (g_pSysInterface->GetOption("TexturePath", &Data)) {
        m_sTexturePath = Data;
        NormalizePath(&m_sTexturePath);
    }

    if (g_pSysInterface->GetOption("TextureResolution", &Data)) {
        m_lTextureResolution = atoi(Data);
    }

    g_pSysInterface->GetOption("AnimationViewer", &Data);
    if (g_pSysInterface->GetOption("CharacterViewer", &Data)) {
        SetRunMode(ANIMATION_VIEWER);
    }

    if (g_pSysInterface->GetOption("Viewer", &Data)) {
        SetRunMode(VIEWER);
    }

    if (g_pSysInterface->GetOption("LevelListFile", &Data)) {
        m_sLevelListFile = Data;
    }
}

// 0x0012d598: ZSysInterface::FindDefaultIniFile (88 bytes)
bool ZSysInterface::FindDefaultIniFile() {
    m_sIniFile = "main.ini";
    return true;
}

// 0x0012d5f0: ZSysInterface::ReadCmdLine (188 bytes)
bool ZSysInterface::ReadCmdLine(const char *szCmdLine) {
    ZIniFileParserSimple parser;
    MYSTR cmdLine(parser.ProcessCmdLine(szCmdLine));
    if (static_cast<char *>(cmdLine)[0]) {
        char *pszIniFile = 0;
        LoadIniFile(static_cast<char *>(cmdLine), &pszIniFile);
        return parser.ParseIniFile(pszIniFile);
    }
    return true;
}

// 0x0012d6ac: ZSysInterface::SetProgressBarRect (20 bytes)
void ZSysInterface::SetProgressBarRect(const float x, const float y, const float w, const float h) {
    m_v4ProgressBarRect[0] = x;
    m_v4ProgressBarRect[1] = y;
    m_v4ProgressBarRect[2] = w;
    m_v4ProgressBarRect[3] = h;
}

// 0x0012d6c0: ZSysInterface::LoadConfiguration (8 bytes)
void ZSysInterface::LoadConfiguration() {
}

// 0x0012d6c8: ZSysInterface::StepFrameTime (196 bytes)
void ZSysInterface::StepFrameTime() {
    TIMETYPE time = StepTime();
    PreFrameTime = FrameTime;
    if (g_pEngineData->IsPaused()) {
        FrameTimeOffset = PreFrameTime - time;
    } else {
        FrameTime = time + FrameTimeOffset;
    }
    DeltaFrameTime = FrameTime - PreFrameTime;
}

// 0x0012d78c: ZSysInterface::Set_TimeMultiplier (24 bytes)
float ZSysInterface::Set_TimeMultiplier(float fTimeMultiplier) {
    float previous = m_fTimeMultiplier;
    if (m_iTimeMultiplier_Locked == 0) {
        m_fTimeMultiplier = fTimeMultiplier;
    }
    return previous;
}

// 0x0012d7a4: ZSysInterface::Get_TimeMultiplier (8 bytes)
float ZSysInterface::Get_TimeMultiplier() {
    return m_fTimeMultiplier;
}

// 0x0012d7ac: ZSysInterface::Lock_TimeMultiplier (16 bytes)
void ZSysInterface::Lock_TimeMultiplier() {
    m_iTimeMultiplier_Locked++;
}

// 0x0012d7bc: ZSysInterface::Unlock_TimeMultiplier (28 bytes)
void ZSysInterface::Unlock_TimeMultiplier() {
    if (m_iTimeMultiplier_Locked) {
        m_iTimeMultiplier_Locked = m_iTimeMultiplier_Locked - 1;
    }
}

// 0x0012d7d8: ZSysInterface::Reset_TimeMultiplier_Lock (8 bytes)
void ZSysInterface::Reset_TimeMultiplier_Lock() {
    m_iTimeMultiplier_Locked = 0;
}

// 0x0012d7e0: ZSysInterface::IsControllerConnected (8 bytes)
// The base interface has no controller backend, so it reports every controller
// as disconnected; the platform subclass supplies the real query.
bool ZSysInterface::IsControllerConnected(uint32 iControllerNum) {
    return false;
}

// 0x0012d7e8: ZSysInterface::GetSuggestedUserPath (72 bytes)
MYSTR ZSysInterface::GetSuggestedUserPath() const {
    return MYSTR("\\");
}

// 0x0012d830: ZSysInterface::SetRunMode (8 bytes)
void ZSysInterface::SetRunMode(ERunModes mode) {
    m_RunMode = mode;
}

// 0x0043a824: ZFactory<ZBaseConRout>::Begin (160 bytes)

// 0x0043a8c4: ZFactory<ZBaseConRout>::End (36 bytes)
template ZFactory<ZBaseConRout>::Iterator ZFactory<ZBaseConRout>::End();
template ZFactory<ZBaseConRout>::Iterator ZFactory<ZBaseConRout>::Begin();

// 0x0043a8e8: ZFactory<ZBaseConRout>::Next (136 bytes)
template void ZFactory<ZBaseConRout>::Next(ZFactory<ZBaseConRout>::ProducerData *&p, unsigned int &index);

// 0x0043a970: std::_Rb_tree<int, std::pair<int const, SClassInfoHolder>, std::_Select1st<std::pair<int const, SClassInfoHolder> >, std::less<int>, std::allocator<std::pair<int const, SClassInfoHolder> > >::insert_unique (296 bytes)

// 0x0043aa98: std::_Rb_global<bool>::_M_increment (112 bytes)
template <class _Dummy>
std::_Rb_tree_node_base *std::_Rb_global<_Dummy>::_M_increment(std::_Rb_tree_node_base *__v) {
    if (__v->_M_right != 0) {
        __v = __v->_M_right;
        while (__v->_M_left != 0) {
            __v = __v->_M_left;
        }
    } else {
        std::_Rb_tree_node_base *__y = __v->_M_parent;
        while (__v == __y->_M_right) {
            __v = __y;
            __y = __y->_M_parent;
        }
        if (__v->_M_right != __y) {
            __v = __y;
        }
    }
    return __v;
}

// 0x0043ab08: std::_Rb_tree<int, std::pair<int const, SClassInfoHolder>, std::_Select1st<std::pair<int const, SClassInfoHolder> >, std::less<int>, std::allocator<std::pair<int const, SClassInfoHolder> > >::_M_insert (352 bytes)

// 0x0043ac68: std::_Rb_global<bool>::_M_decrement (168 bytes)
template <class _Dummy>
std::_Rb_tree_node_base *std::_Rb_global<_Dummy>::_M_decrement(std::_Rb_tree_node_base *_M_node) {
    if (_M_node->_M_color == std::_S_rb_tree_red && _M_node->_M_parent->_M_parent == _M_node) {
        _M_node = _M_node->_M_right;
    } else if (_M_node->_M_left != 0) {
        std::_Rb_tree_node_base *__y = _M_node->_M_left;
        while (__y->_M_right != 0) {
            __y = __y->_M_right;
        }
        _M_node = __y;
    } else {
        std::_Rb_tree_node_base *__y = _M_node->_M_parent;
        while (_M_node == __y->_M_left) {
            _M_node = __y;
            __y = __y->_M_parent;
        }
        _M_node = __y;
    }
    return _M_node;
}

// 0x0043ad10: std::_Rb_global<bool>::_Rebalance (300 bytes)
template <class _Dummy>
void std::_Rb_global<_Dummy>::_Rebalance(std::_Rb_tree_node_base *__x, std::_Rb_tree_node_base *&__root) {
    __x->_M_color = std::_S_rb_tree_red;
    while (__x != __root && __x->_M_parent->_M_color == std::_S_rb_tree_red) {
        if (__x->_M_parent == __x->_M_parent->_M_parent->_M_left) {
            std::_Rb_tree_node_base *__y = __x->_M_parent->_M_parent->_M_right;
            if (__y && __y->_M_color == std::_S_rb_tree_red) {
                __x->_M_parent->_M_color = std::_S_rb_tree_black;
                __y->_M_color = std::_S_rb_tree_black;
                __x->_M_parent->_M_parent->_M_color = std::_S_rb_tree_red;
                __x = __x->_M_parent->_M_parent;
            } else {
                if (__x == __x->_M_parent->_M_right) {
                    __x = __x->_M_parent;
                    _Rotate_left(__x, __root);
                }
                __x->_M_parent->_M_color = std::_S_rb_tree_black;
                __x->_M_parent->_M_parent->_M_color = std::_S_rb_tree_red;
                _Rotate_right(__x->_M_parent->_M_parent, __root);
            }
        } else {
            std::_Rb_tree_node_base *__y = __x->_M_parent->_M_parent->_M_left;
            if (__y && __y->_M_color == std::_S_rb_tree_red) {
                __x->_M_parent->_M_color = std::_S_rb_tree_black;
                __y->_M_color = std::_S_rb_tree_black;
                __x->_M_parent->_M_parent->_M_color = std::_S_rb_tree_red;
                __x = __x->_M_parent->_M_parent;
            } else {
                if (__x == __x->_M_parent->_M_left) {
                    __x = __x->_M_parent;
                    _Rotate_right(__x, __root);
                }
                __x->_M_parent->_M_color = std::_S_rb_tree_black;
                __x->_M_parent->_M_parent->_M_color = std::_S_rb_tree_red;
                _Rotate_left(__x->_M_parent->_M_parent, __root);
            }
        }
    }
    __root->_M_color = std::_S_rb_tree_black;
}

template class std::_Rb_global<bool>;

// 0x0043ae3c: std::_Rb_global<bool>::_Rotate_left (76 bytes)
template <class _Dummy>
void std::_Rb_global<_Dummy>::_Rotate_left(std::_Rb_tree_node_base *__x, std::_Rb_tree_node_base *&__root) {
    std::_Rb_tree_node_base *__y = __x->_M_right;
    __x->_M_right = __y->_M_left;
    if (__y->_M_left != 0) {
        __y->_M_left->_M_parent = __x;
    }
    __y->_M_parent = __x->_M_parent;
    if (__x == __root) {
        __root = __y;
    } else if (__x == __x->_M_parent->_M_left) {
        __x->_M_parent->_M_left = __y;
    } else {
        __x->_M_parent->_M_right = __y;
    }
    __y->_M_left = __x;
    __x->_M_parent = __y;
}

// 0x0043ae88: std::_Rb_global<bool>::_Rotate_right (76 bytes)
template <class _Dummy>
void std::_Rb_global<_Dummy>::_Rotate_right(std::_Rb_tree_node_base *__x, std::_Rb_tree_node_base *&__root) {
    std::_Rb_tree_node_base *__y = __x->_M_left;
    __x->_M_left = __y->_M_right;
    if (__y->_M_right != 0) {
        __y->_M_right->_M_parent = __x;
    }
    __y->_M_parent = __x->_M_parent;
    if (__x == __root) {
        __root = __y;
    } else if (__x == __x->_M_parent->_M_right) {
        __x->_M_parent->_M_right = __y;
    } else {
        __x->_M_parent->_M_left = __y;
    }
    __y->_M_right = __x;
    __x->_M_parent = __y;
}

// 0x0043aed4: ZSysInterface::SaveGameProgress (8 bytes)
void ZSysInterface::SaveGameProgress(ESaveGameProgress eProgress) {
}

// 0x0043aedc: ZSysInterface::GetConfiguration (8 bytes)
CConfiguration *ZSysInterface::GetConfiguration() {
    return m_pConfiguration;
}

// 0x0043aee4: ZSysInterface::IsPacking (8 bytes)
bool ZSysInterface::IsPacking() {
    return false;
}

// 0x0043aeec: ZSysInterface::SetIsPacking (8 bytes)
void ZSysInterface::SetIsPacking(bool bValue) {
}

// 0x0043aef4: ZSysInterface::DisplayAssert (8 bytes)
bool ZSysInterface::DisplayAssert(const char *pszMessage, const char *pszFile, int iLine) {
    return false;
}

// 0x0043aefc: std::allocator<std::_Rb_tree_node<std::pair<int const, SClassInfoHolder> > >::deallocate (40 bytes)
// Emitted from the allocator instantiation above.

// 0x0043af24: std::_Rb_tree<int, std::pair<int const, SClassInfoHolder>, std::_Select1st<std::pair<int const, SClassInfoHolder> >, std::less<int>, std::allocator<std::pair<int const, SClassInfoHolder> > >::clear (80 bytes)
// Emitted from the _Rb_tree/allocator instantiation above.

// 0x0043af74: std::_Rb_tree<int, std::pair<int const, SClassInfoHolder>, std::_Select1st<std::pair<int const, SClassInfoHolder> >, std::less<int>, std::allocator<std::pair<int const, SClassInfoHolder> > >::_M_find<int> (96 bytes)
// Emitted from the _Rb_tree/allocator instantiation above.

// 0x0043afd4: SClassInfoHolder::GetMaskWidth (52 bytes)
uint32 SClassInfoHolder::GetMaskWidth(TypeID n) {
    uint32 width = 0;
    for (uint32 bit = 16; bit != 0; bit >>= 1) {
        TypeID upper = n >> bit;
        if (upper) {
            n = upper;
            width += bit;
        }
    }
    if (n) {
        ++width;
    }
    return width;
}

// 0x0043b008: std::_Rb_tree<int, std::pair<int const, SClassInfoHolder>, std::_Select1st<std::pair<int const, SClassInfoHolder> >, std::less<int>, std::allocator<std::pair<int const, SClassInfoHolder> > >::_M_erase (100 bytes)
// Emitted from the _Rb_tree/allocator instantiation above.

