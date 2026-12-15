#ifndef OPENBLOOD_PORT_ENGINE_MODS__SDL_MODLUA_H
#define OPENBLOOD_PORT_ENGINE_MODS__SDL_MODLUA_H

#include "openblood/engine_types.h"
#include "engine/zstdlib/_sdl/scriptcallsdl.h"
#include "engine/mods/_sdl/modhooks.h"
#include <stddef.h>

struct SDL_GPUDevice;
struct SModInfo;
struct SModJson;
SModJson *ModLuaLauncherPage(const SModInfo *pMod, const char *pszAction);

struct SModAtmosphere {
    bool bActive;
    float fTintR;
    float fTintG;
    float fTintB;
    float fBrightness;
    float fContrast;
    float fSaturation;
    float fBloomBoost;
    float fNoise;
};

enum EModShaderPreset {
    MOD_SHADER_NONE = 0,
    MOD_SHADER_THERMAL = 1,
    MOD_SHADER_NIGHTVISION = 2,
    MOD_SHADER_SINCITY = 3,
    MOD_SHADER_CRT = 4,
    MOD_SHADER_SONAR = 5,
    MOD_SHADER_COMIC = 6
};

struct SModShaderConfig {
    int32 ePreset;
    float afParams[4];
    char szSpvPath[192];
    char szMslPath[192];
    bool bCustom;
};

// Persistent Lua 5.5 runtime lifecycle (lives outside the game heap across scene loads).
void ModRuntimeInit();
void ModRuntimeShutdown();
void ModRuntimeReload();
void ModRuntimeFrame();
void ModRuntimeSceneUnload();
void ModRuntimeHudDraw();
void ModRuntimeUiDraw();
bool ModRuntimeHudWanted();
// A mod holds the mission (obm.mission.hold) and its black covers the screen:
// the scene change's fade of the last picture goes straight to black.
bool ModRuntimeHoldCoversScreen();
bool ModRuntimeWantsUiInput();
void ModRuntimeToggleConsole();
struct SModJson;
SModJson *ModRuntimeEval(const char *pszCode, size_t lLength);
void ModRuntimeTasksFrame();
SModJson *ModRuntimeTaskResult(uint32 lId);
void ModRuntimeTaskCancel(uint32 lId);
SModJson *ModRuntimeMemoryJson();
bool IsGameplayScene(const char *pszScene);
// The F1 debug overlay's Mods tab: what each Lua mod costs per frame.
void ModRuntimeDebugPanel();
// The debug overlay's tabs that mods add (obm.debug.add_tab), inside its tab
// bar; pszSelect names one to bring to the front, or 0.
void ModRuntimeDebugTabs(const char *pszSelect);
void PortModRegisterDevice(SDL_GPUDevice *pDevice);
void PortModHudShutdownGpu();

// Port renderer and audio -> Lua runtime queries (the game's hooks are in engine/mods/_sdl/modhooks.h).
bool PortModGetAtmosphere(SModAtmosphere *pOut);
bool PortModGetShader(SModShaderConfig *pOut);
float PortModTimeScale();
float PortModCameraFovScale();
bool PortModLightTint(float *pRgb);
void PortModRecordCameraPose(const float *pCamPos3, const float *pCamMat9);
bool PortModGetCameraOverride(float *pOutPos3, float *pOutMatrix9);
float PortModOverrideFov(float fFov);
class ZCAMERA;
// A camera override that moves the game's main camera (obm.camera.set_override
// with move_camera): puts pCamera there when it is the main camera.
bool PortModRenderOnlyCamera();
bool PortModMoveMainCamera(ZCAMERA *pCamera);
// The game's cheat menu action (C, or L1 R1 R2 on a pad) during play: the
// "cheat_menu" event.
void PortModCheatMenuRequested();
// A movie is starting: the "movie_start" event; true when a mod skips it
// (obm.movies.skip), when obm.movies.skip_intros skips an intro, or when the
// launcher's settings skip it (bLauncherSkips; for an intro only while no
// mod has called skip_intros).
bool PortModMovieStart(const char *pszName, bool bIntro, bool bLauncherSkips);
// The movie movie_start announced has ended or was skipped (movie_end).
void PortModMovieEnd();
enum { MOD_LUA_MAX_DYN_LIGHTS = 16 };

struct SModSurfaceLight {
    float PositionRadius[4];
    float DirectionCone[4];
    float Radiance[4];
};

struct SModSurfaceLights {
    int32 Count[4];
    SModSurfaceLight Lamps[MOD_LUA_MAX_DYN_LIGHTS];
};

void PortModReadSurfaceLights(SModSurfaceLights *pLights);
bool PortModApplyDynamicLights(const float *pWorldPos3, float *pColorScale3);

#endif
