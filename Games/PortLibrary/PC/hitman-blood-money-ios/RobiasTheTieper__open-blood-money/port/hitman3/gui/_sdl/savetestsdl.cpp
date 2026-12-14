#include "hitman3/gui/_sdl/savetestsdl.h"
#include "hitman3/gui/_sdl/savestreamsdl.h"
#include "hitman3/gui/saveps2.h"
#include "engine/enginedata/enginedatabase.h"
#include "engine/system/_sdl/placementnewsdl.h"
#include "openblood/crt.h"
#include <SDL3/SDL.h>

extern ZEngineDataBase *g_pEngineData;

static TPlacementStorage<ZLoadGameInfoPS2> s_LoadGameInfo;

static int SaveTestTarget()
{
    const char *pszFrame = SDL_getenv("OPENBLOOD_SAVE_TEST_FRAME");
    return pszFrame ? SDL_atoi(pszFrame) : -1;
}

static void SaveTestWrite(const char *pszControl, const char *pszData)
{
    ZMCOutputStream Control(0, 0, pszControl);
    ZMCOutputStream Data(0, 0, pszData);
    g_pEngineData->SaveGame(Control, Data);
    SDL_Log("save test: %s %d bytes, %s %d bytes", pszControl, Control.GetBytesWritten(), pszData, Data.GetBytesWritten());
    if (!SaveStreamsFitLoadBuffers(static_cast<size_t>(Control.GetBytesWritten()), static_cast<size_t>(Data.GetBytesWritten())))
        SDL_Log("save test: save larger than the load buffers");
    SaveStreamPad(Control, SAVE_STREAM_CONTROL_SIZE);
    SaveStreamPad(Data, SAVE_STREAM_DATA_SIZE);
}

bool SaveTestFrame()
{
    static int s_lTarget = SaveTestTarget();
    static int s_lFrame = 0;
    if (s_lTarget < 0)
        return false;
    int lFrame = s_lFrame++;
    if (lFrame == s_lTarget + 1 && SDL_getenv("OPENBLOOD_SAVE_TEST_RESAVE")) {
        SaveTestWrite("savetest2.control", "savetest2.data");
        return false;
    }
    if (lFrame != s_lTarget)
        return false;
    SaveTestWrite("savetest.control", "savetest.data");
    ZLoadGameInfoPS2 *pInfo = new (s_LoadGameInfo.Address()) ZLoadGameInfoPS2;
    pInfo->SetFilenames("savetest.control", "savetest.data");
    g_pEngineData->LoadGame();
    return true;
}
