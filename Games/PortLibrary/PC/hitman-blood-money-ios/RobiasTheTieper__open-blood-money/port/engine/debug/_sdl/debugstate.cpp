#include "engine/debug/_sdl/debugstate.h"
#include "engine/debug/_sdl/debuggame.h"
#include "engine/system/_sdl/userfiles.h"
#include "engine/system/sysinterface.h"
#include "engine/enginedata/enginedatabase.h"
#include "engine/enginedata/gamedata.h"
#include "engine/enginedata/scene.h"
#include "hitman3/levelcontrol/levelcontrolbase.h"
#include "engine/serializerlib/_ps2/filestreamps2.h"
#include "hitman3/gui/saveps2.h"
#include "hitman3/gui/_sdl/savestreamsdl.h"
#include "engine/system/_sdl/placementnewsdl.h"
#include "openblood/crt.h"
#include <SDL3/SDL.h>

extern ZEngineDataBase *g_pEngineData;
extern ZSysInterface *g_pSysInterface;

enum {
    DEBUG_STATE_FILE_PATH = 1024,
    DEBUG_STATE_META_LINE = 512,
    DEBUG_STATE_MAGIC = 1,
    DEBUG_STATE_LOAD_MAX_FRAMES = 240
};

struct SDebugStateLoad {
    TPlacementStorage<ZLoadGameInfoPS2> LoadGameInfo;
    ZLoadGameInfoPS2 *pLoadGameInfo;
    int32 lFramesPending;
};

static SDebugStateLoad s_Load;
static char s_szDirectory[USER_FILE_MAX_PATH];
// The files of a state: the record, then the engine's two save streams.
static const char *const s_aszStateExtensions[] = { "txt", "control", "data" };

static void StrCopy(char *pszDestination, uint32 lSize, const char *pszSource)
{
    SDL_strlcpy(pszDestination, pszSource ? pszSource : "", lSize);
}

static void SetMessage(char *pszMessage, uint32 lSize, const char *pszText)
{
    StrCopy(pszMessage, lSize, pszText);
}

static bool FilePath(const char *pszName, const char *pszExtension, char *pszPath, uint32 lPathSize)
{
    char szRelative[USER_FILE_MAX_PATH];
    SDL_snprintf(szRelative, sizeof(szRelative), "mc0/savestates/%s.%s", pszName, pszExtension);
    if (strlen(szRelative) >= lPathSize)
        return false;
    UserSavePath(szRelative, pszPath);
    return true;
}

static bool ValidName(const char *pszName)
{
    if (!pszName || !pszName[0] || strlen(pszName) >= DEBUG_STATE_NAME_SIZE)
        return false;
    for (const char *p = pszName; *p; p++) {
        bool bLetter = (*p >= 'a' && *p <= 'z') || (*p >= 'A' && *p <= 'Z');
        bool bDigit = *p >= '0' && *p <= '9';
        if (!bLetter && !bDigit && *p != '_' && *p != '-' && *p != '.')
            return false;
    }
    return true;
}

static const char *StateDirectory()
{
    if (!s_szDirectory[0])
        UserSavePath("mc0/savestates", s_szDirectory);
    return s_szDirectory;
}

void DebugStateInitialize()
{
    s_Load.pLoadGameInfo = 0;
    s_Load.lFramesPending = -1;
}

void DebugStateShutdown()
{
    DebugStateCancelLoad();
}

static bool WriteMeta(const char *pszName, const char *pszLabel, const char *pszScene, uint32 lFrame)
{
    char szPath[DEBUG_STATE_FILE_PATH];
    if (!FilePath(pszName, "txt", szPath, sizeof(szPath)))
        return false;
    SDL_IOStream *pStream = SDL_IOFromFile(szPath, "wb");
    if (!pStream)
        return false;
    SDL_Time Ticks = 0;
    SDL_GetCurrentTime(&Ticks);
    char szText[DEBUG_STATE_META_LINE];
    SDL_snprintf(szText, sizeof(szText), "openblood-savestate %d\nname=%s\nlabel=%s\nscene=%s\nframe=%u\ntime=%llu\n", DEBUG_STATE_MAGIC, pszName,
        pszLabel, pszScene, lFrame, static_cast<unsigned long long>(Ticks));
    size_t lLength = strlen(szText);
    bool bWritten = SDL_WriteIO(pStream, szText, lLength) == lLength;
    SDL_CloseIO(pStream);
    return bWritten;
}

static void RemoveFiles(const char *pszName)
{
    for (uint32 i = 0; i < SDL_arraysize(s_aszStateExtensions); i++) {
        char szPath[DEBUG_STATE_FILE_PATH];
        if (FilePath(pszName, s_aszStateExtensions[i], szPath, sizeof(szPath)))
            SDL_RemovePath(szPath);
    }
}

// The sizes of the state's two save streams, 0 for a missing one.
static void ReadStreamSizes(const char *pszName, SDebugSaveState *pState)
{
    char szPart[DEBUG_STATE_FILE_PATH];
    SDL_PathInfo Info;
    if (FilePath(pszName, "control", szPart, sizeof(szPart)) && SDL_GetPathInfo(szPart, &Info) && Info.type == SDL_PATHTYPE_FILE)
        pState->lControlSize = static_cast<uint32>(Info.size);
    if (FilePath(pszName, "data", szPart, sizeof(szPart)) && SDL_GetPathInfo(szPart, &Info) && Info.type == SDL_PATHTYPE_FILE)
        pState->lDataSize = static_cast<uint32>(Info.size);
}

static bool ReadMetaFile(const char *pszPath, SDebugSaveState *pState)
{
    size_t lSize = 0;
    char *pText = static_cast<char *>(SDL_LoadFile(pszPath, &lSize));
    if (!pText)
        return false;
    memset(pState, 0, sizeof(*pState));
    int iMagic = 0;
    char *pLine = pText;
    while (pLine && *pLine) {
        char *pNext = SDL_strchr(pLine, '\n');
        if (pNext)
            *pNext++ = 0;
        char *pEnd = pLine + strlen(pLine);
        while (pEnd > pLine && (pEnd[-1] == '\r' || pEnd[-1] == ' '))
            *--pEnd = 0;
        if (SDL_strncmp(pLine, "openblood-savestate ", 20) == 0) {
            iMagic = SDL_atoi(pLine + 20);
        } else if (SDL_strncmp(pLine, "name=", 5) == 0) {
            StrCopy(pState->szName, sizeof(pState->szName), pLine + 5);
        } else if (SDL_strncmp(pLine, "label=", 6) == 0) {
            StrCopy(pState->szLabel, sizeof(pState->szLabel), pLine + 6);
        } else if (SDL_strncmp(pLine, "scene=", 6) == 0) {
            StrCopy(pState->szScene, sizeof(pState->szScene), pLine + 6);
        } else if (SDL_strncmp(pLine, "frame=", 6) == 0) {
            pState->lFrame = static_cast<uint32>(SDL_strtoul(pLine + 6, 0, 10));
        } else if (SDL_strncmp(pLine, "time=", 5) == 0) {
            pState->lTime = SDL_strtoull(pLine + 5, 0, 10);
        }
        pLine = pNext;
    }
    SDL_free(pText);
    return iMagic == DEBUG_STATE_MAGIC && pState->szName[0] && pState->szScene[0];
}

static uint32 ReadState(const char *pszName, SDebugSaveState *pState)
{
    char szPath[DEBUG_STATE_FILE_PATH];
    if (!FilePath(pszName, "txt", szPath, sizeof(szPath)))
        return 0;
    if (!ReadMetaFile(szPath, pState))
        return 0;
    ReadStreamSizes(pszName, pState);
    return pState->lControlSize && pState->lDataSize ? 1 : 0;
}

static const char *CurrentSceneName()
{
    if (!g_pEngineData)
        return "";
    const char *pszFileName = g_pEngineData->GetSceneName();
    return pszFileName ? pszFileName : "";
}

static bool PlayerExists()
{
    ZHM3GameData *pGame = DebugGameData();
    return pGame && pGame->GetHitman() != 0;
}

bool DebugStateSave(const char *pszName, char *pszMessage, uint32 lMessageSize)
{
    if (!ValidName(pszName)) {
        SetMessage(pszMessage, lMessageSize, "use a name of letters, digits, '_', '-' or '.'");
        return false;
    }
    if (!g_pEngineData || !g_pEngineData->m_pScene || !g_pEngineData->m_pScene->m_Loaded) {
        SetMessage(pszMessage, lMessageSize, "there is no loaded scene to save");
        return false;
    }
#if !defined(OPENBLOOD_TARGET_PS2)
    if (g_pEngineData->m_pScene->m_Changing) {
        // Half of the previous scene is still alive during a transition; the
        // saved graph would mix objects from both and restore into a mess.
        SetMessage(pszMessage, lMessageSize, "wait for the scene change to finish");
        return false;
    }
#endif
    if (!g_pEngineData->m_pRoot) {
        SetMessage(pszMessage, lMessageSize, "the scene has no root group to save");
        return false;
    }
    if (!PlayerExists()) {
        SetMessage(pszMessage, lMessageSize, "this scene has no player, load a mission before saving a state");
        return false;
    }
    SDL_CreateDirectory(StateDirectory());
    char szControl[USER_FILE_MAX_PATH];
    char szData[USER_FILE_MAX_PATH];
    SDL_snprintf(szControl, sizeof(szControl), "savestates/%s.control", pszName);
    SDL_snprintf(szData, sizeof(szData), "savestates/%s.data", pszName);
    bool bWritten = false;
    const char *pszFailure = "cannot create the save-state files";
    int lControlBytes = 0;
    int lDataBytes = 0;
    {
        ZMCOutputStream Control(0, 0, szControl);
        ZMCOutputStream Data(0, 0, szData);
        if (!Control.ErrorsExist() && !Data.ErrorsExist()) {
            g_pEngineData->SaveGame(Control, Data);
            lControlBytes = Control.GetBytesWritten();
            lDataBytes = Data.GetBytesWritten();
            if (lControlBytes > 0 && lDataBytes > 0 && SaveStreamsFitLoadBuffers(static_cast<size_t>(lControlBytes), static_cast<size_t>(lDataBytes))) {
                if (SaveStreamPad(Control, SAVE_STREAM_CONTROL_SIZE) && SaveStreamPad(Data, SAVE_STREAM_DATA_SIZE)) {
                    bWritten = true;
                } else {
                    pszFailure = "cannot pad the save-state files to the save block sizes";
                }
            } else {
                pszFailure = "the engine failed to write the save state";
            }
        }
    }
    const char *pszScene = CurrentSceneName();
    uint32 lFrame = g_pSysInterface ? g_pSysInterface->m_lFrameCount : 0;
    if (bWritten && WriteMeta(pszName, pszName, pszScene, lFrame)) {
        char szStatus[DEBUG_STATE_META_LINE];
        SDL_snprintf(szStatus, sizeof(szStatus), "saved state %s (%d control, %d data bytes) in %s", pszName, lControlBytes, lDataBytes, pszScene);
        SetMessage(pszMessage, lMessageSize, szStatus);
        return true;
    }
    RemoveFiles(pszName);
    SetMessage(pszMessage, lMessageSize, bWritten ? "cannot write the save-state record" : pszFailure);
    return false;
}

bool DebugStateBeginLoad(const char *pszName, char *pszScene, uint32 lSceneSize, char *pszMessage, uint32 lMessageSize)
{
    DebugStateCancelLoad();
    SDebugSaveState State;
    if (!ValidName(pszName) || !ReadState(pszName, &State)) {
        SetMessage(pszMessage, lMessageSize, "no readable save state with that name");
        return false;
    }
    char szControl[USER_FILE_MAX_PATH];
    char szData[USER_FILE_MAX_PATH];
    SDL_snprintf(szControl, sizeof(szControl), "savestates/%s.control", pszName);
    SDL_snprintf(szData, sizeof(szData), "savestates/%s.data", pszName);
    s_Load.pLoadGameInfo = new (s_Load.LoadGameInfo.Address()) ZLoadGameInfoPS2;
    s_Load.pLoadGameInfo->SetFilenames(szControl, szData);
    s_Load.lFramesPending = 0;
    StrCopy(pszScene, lSceneSize, State.szScene);
    char szStatus[DEBUG_STATE_META_LINE];
    SDL_snprintf(szStatus, sizeof(szStatus), "loading state %s from %s", pszName, State.szScene);
    SetMessage(pszMessage, lMessageSize, szStatus);
    return true;
}

void DebugStateCancelLoad()
{
    if (s_Load.pLoadGameInfo) {
        // The engine destroys the load info itself when AllocSequence finishes
        // reading the state, so the public Destroy() is the only safe call: it
        // is a no-op once m_Instance has been cleared. Calling the destructor
        // directly would run it twice and trap in the abstract base's stub.
        ZLoadGameInfoBase::Destroy();
        s_Load.pLoadGameInfo = 0;
    }
    s_Load.lFramesPending = -1;
}

bool DebugStatePollLoad()
{
    if (s_Load.lFramesPending < 0)
        return false;
    s_Load.lFramesPending++;
    bool bLoaded = g_pEngineData && g_pEngineData->m_pScene && g_pEngineData->m_pScene->m_Loaded;
    // Keep the info alive while the scene change is still pending: the engine
    // opens the saved streams from inside AllocSequence of the reload.
    bool bChanging = g_pEngineData && g_pEngineData->m_pScene && g_pEngineData->m_pScene->m_Changing;
    if (bLoaded && !bChanging && s_Load.lFramesPending > 1) {
        DebugStateCancelLoad();
        return true;
    }
    if (s_Load.lFramesPending > DEBUG_STATE_LOAD_MAX_FRAMES)
        DebugStateCancelLoad();
    return false;
}

bool DebugStateDelete(const char *pszName, char *pszMessage, uint32 lMessageSize)
{
    if (!ValidName(pszName)) {
        SetMessage(pszMessage, lMessageSize, "no save state with that name");
        return false;
    }
    bool bRemoved = false;
    for (uint32 i = 0; i < SDL_arraysize(s_aszStateExtensions); i++) {
        char szPath[DEBUG_STATE_FILE_PATH];
        if (!FilePath(pszName, s_aszStateExtensions[i], szPath, sizeof(szPath)))
            continue;
        if (SDL_RemovePath(szPath))
            bRemoved = true;
    }
    char szStatus[DEBUG_STATE_META_LINE];
    SDL_snprintf(szStatus, sizeof(szStatus), bRemoved ? "deleted state %s" : "no state %s to delete", pszName);
    SetMessage(pszMessage, lMessageSize, szStatus);
    return bRemoved;
}

struct SStateEnumeration {
    SDebugSaveState *pStates;
    uint32 lMax;
    uint32 lCount;
};

static SDL_EnumerationResult MatchStateFile(void *pUserData, const char *pszDirectory, const char *pszName)
{
    SStateEnumeration *pEnumeration = static_cast<SStateEnumeration *>(pUserData);
    size_t lLength = strlen(pszName);
    if (lLength < 5 || SDL_strcasecmp(pszName + lLength - 4, ".txt") != 0)
        return SDL_ENUM_CONTINUE;
    if (pEnumeration->lCount == pEnumeration->lMax)
        return SDL_ENUM_SUCCESS;
    char szPath[DEBUG_STATE_FILE_PATH];
    SDL_snprintf(szPath, sizeof(szPath), "%s/%s", pszDirectory, pszName);
    SDebugSaveState State;
    if (ReadMetaFile(szPath, &State)) {
        ReadStreamSizes(State.szName, &State);
        pEnumeration->pStates[pEnumeration->lCount++] = State;
    }
    return SDL_ENUM_CONTINUE;
}

uint32 DebugStateEnumerate(SDebugSaveState *pStates, uint32 lMax)
{
    SStateEnumeration Enumeration;
    Enumeration.pStates = pStates;
    Enumeration.lMax = lMax;
    Enumeration.lCount = 0;
    SDL_EnumerateDirectory(StateDirectory(), MatchStateFile, &Enumeration);
    for (uint32 i = 1; i < Enumeration.lCount; i++) {
        SDebugSaveState State = pStates[i];
        uint32 j = i;
        while (j > 0 && pStates[j - 1].lTime < State.lTime) {
            pStates[j] = pStates[j - 1];
            j--;
        }
        pStates[j] = State;
    }
    return Enumeration.lCount;
}
