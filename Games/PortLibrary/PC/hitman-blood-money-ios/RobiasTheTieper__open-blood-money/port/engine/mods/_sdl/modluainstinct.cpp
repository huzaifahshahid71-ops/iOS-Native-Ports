// obm.instinct and obm.gaze: Reprisal's Instinct tracker (what Instinct
// highlights), the overrides file that corrects it per mission, the game
// states that refuse Instinct, and the gaze choice of the object 47 acts on.
// docs/development/reprisal-differences/instinct-and-highlights.md describes
// Reprisal's behaviour; the built-in instinct and interaction mods use these.

#include "engine/mods/_sdl/modluastate.h"
#include "engine/mods/_sdl/modluainstinct.h"
#include "engine/audio/audioutils.h"
#include "engine/audio/sounddefowner.h"
#include "engine/audio/soundengine/sound.h"
#include "engine/enginedata/eventbuffer.h"
#include "engine/enginedata/gamedata.h"
#include "engine/eventsbase/action.h"
#include "engine/geomsbase/zgroup.h"
#include "engine/geomsbase/zsndobj.h"
#include "engine/drawing/zprimcontrolbase.h"
#include "engine/system/_sdl/pcdata/pcprims.h"
#include "engine/system/_sdl/touchcontrolssdl.h"
#include "engine/zstdlib/zbasegeom.h"
#include "hitman3/background/explosioncontroller.h"
#include "hitman3/background/placebomb.h"
#include "hitman3/characters/zhitman3inventory.h"
#include "hitman3/gui/gui.h"
#include "hitman3/gui/ingamemenus.h"
#include "hitman3/gui/osdsound.h"
#include "hitman3/levelcontrol/musiccontroller.h"
#include "engine/debug/_sdl/tracesdl.h"

enum EInstinctCategorySDL {
    INSTINCT_TARGET = 0,
    INSTINCT_GUARD = 1,
    INSTINCT_OBJECT = 2,
    INSTINCT_CLIMBABLE = 3,
    INSTINCT_CATEGORY_COUNT = 4
};

enum {
    // The overrides file holds 226 entries, at most 34 for one mission.
    INSTINCT_MAX_OVERRIDES = 128,
    INSTINCT_MAX_SUBOBJECTS = 32,
    INSTINCT_MAX_LINKS = 256,
    // Security cameras, explosion controllers and bomb places of a scene.
    INSTINCT_MAX_STATIC = 512,
    // The action controller holds at most 1024 actions.
    INSTINCT_MAX_TRACKERS = 1024 + INSTINCT_MAX_STATIC + INSTINCT_MAX_OVERRIDES,
    GAZE_MAX_TARGETS = 256,
    PATH_SEGMENT_MAX = 160
};

static const char *const s_apszCategories[INSTINCT_CATEGORY_COUNT] = { "target", "guard", "object", "climbable" };
// The categories' priorities (Reprisal's table at 0x32a38b8).
static const int32 s_alCategoryPriority[INSTINCT_CATEGORY_COUNT] = { 3, 2, 1, 0 };

// The gaze ray's length and the fuzzy radius around it
// (FuzzyGazeOuterColliderSize, registered default 100.0).
static const float GAZE_RAY_LENGTH = 100000.0f;
static const float FUZZY_GAZE_OUTER_COLLIDER_SIZE = 100.0f;

// The OSD sounds Reprisal plays when Instinct turns on and off.
static const int32 INSTINCT_SOUND_ON = OSDSND_InScopeCamera;
static const int32 INSTINCT_SOUND_OFF = OSDSND_Hint_PipDisabled;
// The last of them played. In the PC and PS2 data sound 16 is the scope's
// breathing, a loop the scope stops as it closes, so the next change stops it.
static SREF s_rInstinctSound = 0;

OBM_PRIVATE_MEMBER(InstinctActionDistCheck, ZActionController, ZDistCheck, m_DistCheck);
OBM_PRIVATE_MEMBER(InstinctPlaceBombGeoms, ZPlaceBomb, REFTAB, m_AffectedGeoms);

// One entry of the overrides file, resolved in the current scene.
struct SInstinctOverrideSDL {
    REF rGeom;
    uint8 lCategory;
    bool bForceHide;
    bool bAuto;
    bool bNoGazeHighlight;      // the gaze picks its links' actions but draws no highlight
    uint32 lNrSubobjects;
    int32 alSubobjects[INSTINCT_MAX_SUBOBJECTS];
};

// A geom with an Action event that an override links to its own geom: the
// gaze tests the override's geom instead and gives the action's geom.
struct SGazeLinkSDL {
    REF rActionGeom;
    uint32 lOverride;
};

struct STrackerSDL {
    REF rGeom;
    uint8 lCategory;
    bool bForceHide;
    // The override that made the tracker, whose sub-objects it lists, or -1
    // for one an action or a static source made (no sub-objects).
    int32 lOverride;
};

struct SGazeTargetSDL {
    // The geom the ray is tested against and the highlight drawn on.
    REF rGeom;
    // The geom whose actions are offered: rGeom, or the linked action's geom.
    REF rActionGeom;
    // The override whose sub-objects rGeom lists, or -1.
    int32 lOverride;
};

static struct {
    SModJson *pFile;
    bool bFileTried;
    // The scene the lists below belong to.
    const void *pRoot;
    char szScene[128];
    SInstinctOverrideSDL aOverrides[INSTINCT_MAX_OVERRIDES];
    uint32 lNrOverrides;
    SGazeLinkSDL aLinks[INSTINCT_MAX_LINKS];
    uint32 lNrLinks;
    REF arStatic[INSTINCT_MAX_STATIC];
    uint32 lNrStatic;
    STrackerSDL aTrackers[INSTINCT_MAX_TRACKERS];
    // This frame's gaze (PortGazeUpdateActionControl, obm.gaze).
    uint32 lGazeFrame;
    bool bGazeValid;
    REF rGazed;
    REF rGazeHighlight;
    // The override whose sub-objects the gaze highlight lists, or -1.
    int32 lGazeOverride;
} s_Instinct;

static ZGEOM *GeomOfRef(REF rGeom)
{
    return rGeom ? ModRefToGeom(static_cast<lua_Integer>(rGeom)) : 0;
}

static void GeomOrigin(const ZGEOM *pGeom, float *vPos)
{
    vPos[0] = vPos[1] = vPos[2] = 0.0f;
    pGeom->GetRootPoint(vPos);
}

// OPENBLOOD_TRACE_INSTINCT=1 turns on the traces below.
static bool TraceInstinct()
{
    return TraceLevelSDL(TRACE_INSTINCT) != 0;
}

// --- The objects file ---

// instinct/objects.json: the port's list of Reprisal's per-mission Instinct
// corrections, by the PC version's scenes ({ "scenes": { "M05_Main": [ ... ] } }).
// Each entry names its geom by its path in the PC scene graph, a list of node
// names from the root's child down.
static const SModJson *ObjectsFile()
{
    if (!s_Instinct.bFileTried) {
        s_Instinct.bFileTried = true;
        const char *pszFolder = ModManagerBuiltinFolder();
        if (pszFolder && pszFolder[0]) {
            char szPath[512];
            SDL_snprintf(szPath, sizeof(szPath), "%s/instinct/objects.json", pszFolder);
            s_Instinct.pFile = ModJsonLoadFile(szPath, MOD_JSON_MAX_FILE_SIZE);
        }
        if (!s_Instinct.pFile || s_Instinct.pFile->eType != MOD_JSON_OBJECT)
            SDL_Log("instinct: no instinct/objects.json in the built-in mods");
    }
    return s_Instinct.pFile && s_Instinct.pFile->eType == MOD_JSON_OBJECT ? s_Instinct.pFile : 0;
}

// The file's entries for the current scene, its key matched without case.
static const SModJson *SceneEntries()
{
    const SModJson *pScenes = ModJsonGet(ObjectsFile(), "scenes");
    if (!pScenes || pScenes->eType != MOD_JSON_OBJECT)
        return 0;
    for (uint32 i = 0; i < pScenes->lCount; i++) {
        const SModJsonMember *pMember = &pScenes->pMembers[i];
        if (pMember->pszKey && SDL_strcasecmp(pMember->pszKey, s_Instinct.szScene) == 0)
            return pMember->pValue && pMember->pValue->eType == MOD_JSON_ARRAY ? pMember->pValue : 0;
    }
    return 0;
}

// A child of pGroup by name. A name that ends in "#n" with no child of that
// exact name is the n-th of the children named by the rest (counted from 0).
static ZGEOM *FindChild(ZGEOM *pGroup, const char *pszName)
{
    if (!pGroup || !IsGeomType<ZGROUP>(pGroup))
        return 0;
    char szBase[PATH_SEGMENT_MAX];
    SDL_strlcpy(szBase, pszName, sizeof(szBase));
    int32 lIndex = -1;
    char *pHash = SDL_strrchr(szBase, '#');
    if (pHash && pHash[1]) {
        lIndex = SDL_atoi(pHash + 1);
        for (const char *p = pHash + 1; *p; p++) {
            if (*p < '0' || *p > '9')
                lIndex = -1;
        }
        if (lIndex >= 0)
            *pHash = 0;
    }
    ZGEOM *pDuplicate = 0;
    int32 lSeen = 0;
    for (ZBaseGeom *pChild = static_cast<ZGROUP *>(pGroup)->m_pGroupFirst; pChild; pChild = pChild->Next()) {
        const char *pszChild = pChild->Name();
        if (!pszChild || !pChild->m_pExtraGeom)
            continue;
        if (SDL_strcasecmp(pszChild, pszName) == 0)
            return pChild->m_pExtraGeom;
        if (lIndex >= 0 && SDL_strcasecmp(pszChild, szBase) == 0) {
            if (lSeen == lIndex && !pDuplicate)
                pDuplicate = pChild->m_pExtraGeom;
            lSeen++;
        }
    }
    return pDuplicate;
}

// A path of the file (a list of node names from the root's child down) in the
// current scene, or 0 when it is not there.
static ZGEOM *ResolvePath(const SModJson *pPath)
{
    if (!pPath || pPath->eType != MOD_JSON_ARRAY || !pPath->lCount || !g_pEngineData || !g_pEngineData->m_pRoot)
        return 0;
    ZGEOM *pGeom = g_pEngineData->m_pRoot;
    for (uint32 i = 0; pGeom && i < pPath->lCount; i++) {
        const SModJson *pName = pPath->ppItems[i];
        pGeom = pName && pName->eType == MOD_JSON_STRING ? FindChild(pGeom, pName->pszValue) : 0;
    }
    return pGeom;
}

// The scene path of a geom, its names from the root joined by '\'.
static void GeomScenePath(const ZBaseGeom *pBase, char *pszPath, size_t lSize)
{
    pszPath[0] = 0;
    for (const ZBaseGeom *pNode = pBase; pNode; pNode = pNode->Parent()) {
        char szPart[512];
        SDL_snprintf(szPart, sizeof(szPart), "%s%s%s", pNode->Name() ? pNode->Name() : "?", pszPath[0] ? "\\" : "", pszPath);
        SDL_strlcpy(pszPath, szPart, lSize);
    }
}

// OPENBLOOD_TRACE_INSTINCT=1 logs each path of this scene's entries that does
// not resolve, with the scene path of every geom whose name contains its last
// name.
static void TraceUnresolved(const SModJson *pPath)
{
    if (!TraceInstinct() || !pPath || pPath->eType != MOD_JSON_ARRAY || !pPath->lCount || !g_pEngineData || !g_pEngineData->m_pRoot)
        return;
    char szJoined[1024] = "";
    for (uint32 i = 0; i < pPath->lCount; i++) {
        if (i)
            SDL_strlcat(szJoined, "\\", sizeof(szJoined));
        if (pPath->ppItems[i] && pPath->ppItems[i]->eType == MOD_JSON_STRING)
            SDL_strlcat(szJoined, pPath->ppItems[i]->pszValue, sizeof(szJoined));
    }
    const SModJson *pLast = pPath->ppItems[pPath->lCount - 1];
    const char *pszLast = pLast && pLast->eType == MOD_JSON_STRING ? pLast->pszValue : "";
    SDL_Log("instinct: unresolved %s", szJoined);
    for (const ZBaseGeom *pBase = g_pEngineData->m_pRoot->m_pBaseGeom; pBase; g_pEngineData->m_pRoot->RecurGetNext(&pBase)) {
        if (!pBase->m_Name || !pszLast[0] || !SDL_strcasestr(pBase->m_Name, pszLast))
            continue;
        char szPath[512];
        GeomScenePath(pBase, szPath, sizeof(szPath));
        SDL_Log("instinct:   a geom named like it is at %s", szPath);
    }
}

// Whether the highlight renderer can draw anything of a geom: a mesh of its
// own or of a geom below it, not hidden.
static bool GeomDrawsMesh(const ZBaseGeom *pBase, uint32 lDepth)
{
    if (!pBase || pBase->IsHidden() || lDepth > 32)
        return false;
    if (pBase->GetPrimHandle())
        return true;
    if (!pBase->m_pExtraGeom || !IsGeomType<ZGROUP>(pBase->m_pExtraGeom))
        return false;
    for (const ZBaseGeom *pChild = static_cast<ZGROUP *>(pBase->m_pExtraGeom)->m_pGroupFirst; pChild; pChild = pChild->Next()) {
        if (GeomDrawsMesh(pChild, lDepth + 1))
            return true;
    }
    return false;
}

// OPENBLOOD_TRACE_INSTINCT=1 logs, once per scene, each highlight that would
// draw nothing because its geom has no mesh, with its scene path.
static void TraceMeshless(REF rGeom, const char *pszWhat)
{
    static const void *s_pRoot;
    static REF s_arLogged[256];
    static uint32 s_lNrLogged;
    ZGEOM *pGeom = TraceInstinct() ? GeomOfRef(rGeom) : 0;
    if (!pGeom || !pGeom->m_pBaseGeom || GeomDrawsMesh(pGeom->m_pBaseGeom, 0))
        return;
    if (s_pRoot != s_Instinct.pRoot) {
        s_pRoot = s_Instinct.pRoot;
        s_lNrLogged = 0;
    }
    for (uint32 i = 0; i != s_lNrLogged; i++) {
        if (s_arLogged[i] == rGeom)
            return;
    }
    if (s_lNrLogged == SDL_arraysize(s_arLogged))
        return;
    s_arLogged[s_lNrLogged++] = rGeom;
    char szPath[512];
    GeomScenePath(pGeom->m_pBaseGeom, szPath, sizeof(szPath));
    SDL_Log("instinct: %s highlight draws no mesh: %s", pszWhat, szPath);
}

static uint8 ParseCategory(const char *pszCategory)
{
    for (uint8 c = 0; c != INSTINCT_CATEGORY_COUNT; c++) {
        if (pszCategory && SDL_strcasecmp(pszCategory, s_apszCategories[c]) == 0)
            return c;
    }
    return INSTINCT_OBJECT;
}

static void ResolveOverrides()
{
    s_Instinct.lNrOverrides = 0;
    s_Instinct.lNrLinks = 0;
    const SModJson *pEntries = SceneEntries();
    for (uint32 e = 0; pEntries && e < pEntries->lCount && s_Instinct.lNrOverrides < INSTINCT_MAX_OVERRIDES; e++) {
        const SModJson *pEntry = pEntries->ppItems[e];
        if (!pEntry || pEntry->eType != MOD_JSON_OBJECT)
            continue;
        ZGEOM *pGeom = ResolvePath(ModJsonGet(pEntry, "path"));
        if (!pGeom) {
            TraceUnresolved(ModJsonGet(pEntry, "path"));
            continue;
        }
        const uint32 lIndex = s_Instinct.lNrOverrides++;
        SInstinctOverrideSDL *pOverride = &s_Instinct.aOverrides[lIndex];
        SDL_zerop(pOverride);
        pOverride->rGeom = pGeom->GetRef();
        pOverride->lCategory = ParseCategory(ModJsonString(pEntry, "category", "object"));
        pOverride->bForceHide = ModJsonBool(pEntry, "hide", false);
        pOverride->bAuto = ModJsonBool(pEntry, "auto_tracker", false);
        pOverride->bNoGazeHighlight = !ModJsonBool(pEntry, "gaze_highlight", true);
        const SModJson *pSub = ModJsonGet(pEntry, "subobjects");
        for (uint32 i = 0; pSub && pSub->eType == MOD_JSON_ARRAY && i < pSub->lCount && pOverride->lNrSubobjects < INSTINCT_MAX_SUBOBJECTS; i++) {
            if (pSub->ppItems[i] && pSub->ppItems[i]->eType == MOD_JSON_NUMBER)
                pOverride->alSubobjects[pOverride->lNrSubobjects++] = static_cast<int32>(pSub->ppItems[i]->fValue);
        }
        // Each linked geom with an Action event uses this geom as its target.
        const SModJson *pLinks = ModJsonGet(pEntry, "links");
        for (uint32 i = 0; pLinks && pLinks->eType == MOD_JSON_ARRAY && i < pLinks->lCount && s_Instinct.lNrLinks < INSTINCT_MAX_LINKS; i++) {
            ZGEOM *pActionGeom = ResolvePath(pLinks->ppItems[i]);
            if (pActionGeom && pActionGeom->FindEvent("Action")) {
                SGazeLinkSDL *pLink = &s_Instinct.aLinks[s_Instinct.lNrLinks++];
                pLink->rActionGeom = pActionGeom->GetRef();
                pLink->lOverride = lIndex;
            } else if (!pActionGeom) {
                TraceUnresolved(pLinks->ppItems[i]);
            }
        }
    }
}

// The security cameras, explosion controllers and bomb places of the scene,
// which add their geoms when they initialise (and a bomb place each geom in
// its list).
static void AddStatic(REF rGeom)
{
    if (rGeom && s_Instinct.lNrStatic < INSTINCT_MAX_STATIC)
        s_Instinct.arStatic[s_Instinct.lNrStatic++] = rGeom;
}

static void FindStaticSources()
{
    s_Instinct.lNrStatic = 0;
    if (!g_pEngineData || !g_pEngineData->m_pRoot)
        return;
    for (const ZBaseGeom *pBase = g_pEngineData->m_pRoot->m_pBaseGeom; pBase; g_pEngineData->m_pRoot->RecurGetNext(&pBase)) {
        ZGEOM *pGeom = pBase->m_pExtraGeom;
        if (!pGeom || !pGeom->ChkEvents())
            continue;
        if (FindCameraEvent(pGeom) || pGeom->FindEvent("ExplosionController"))
            AddStatic(pGeom->GetRef());
        ZPlaceBomb *pBomb = static_cast<ZPlaceBomb *>(pGeom->FindEvent("PlaceBomb"));
        if (pBomb) {
            AddStatic(pGeom->GetRef());
            REFTAB &Geoms = pBomb->*OBM_PRIVATE(InstinctPlaceBombGeoms);
            RefRun Run;
            Geoms.RunInitNxtRef(&Run);
            for (REF rGeom = Geoms.RunNxtRef(&Run); Run._RunPtr; rGeom = Geoms.RunNxtRef(&Run))
                AddStatic(rGeom);
        }
    }
}

// The scene's overrides and static sources, found again when the scene changes.
static void UpdateScene()
{
    if (!g_pEngineData || !g_pEngineData->m_pRoot || !g_pEngineData->m_pScene || !g_pEngineData->m_pScene->m_Loaded) {
        s_Instinct.pRoot = 0;
        s_Instinct.lNrOverrides = 0;
        s_Instinct.lNrLinks = 0;
        s_Instinct.lNrStatic = 0;
        return;
    }
    // "scenes\M00\M00_Main.gms" gives "M00_Main".
    char szScene[128];
    SceneBaseName(g_pEngineData->GetSceneName(), szScene, sizeof(szScene));
    if (s_Instinct.pRoot == g_pEngineData->m_pRoot && SDL_strcasecmp(szScene, s_Instinct.szScene) == 0)
        return;
    s_Instinct.pRoot = g_pEngineData->m_pRoot;
    SDL_strlcpy(s_Instinct.szScene, szScene, sizeof(s_Instinct.szScene));
    ResolveOverrides();
    FindStaticSources();
    if (TraceInstinct())
        SDL_Log("instinct: scene %s, %u overrides, %u action links, %u static sources", s_Instinct.szScene, s_Instinct.lNrOverrides,
            s_Instinct.lNrLinks, s_Instinct.lNrStatic);
}

// --- The tracker ---

static int SDLCALL CompareTrackers(const void *pA, const void *pB)
{
    const REF rA = static_cast<const STrackerSDL *>(pA)->rGeom;
    const REF rB = static_cast<const STrackerSDL *>(pB)->rGeom;
    return rA < rB ? -1 : (rA > rB ? 1 : 0);
}

// Whether a ZAction makes its geom tracked (Reprisal's 0x15a04b0). The item
// template flags and virtual Reprisal also checks are not identified; items
// are tracked through their actions like any other geom.
static bool ActionTracksGeom(const ZAction *pAction, ZGEOM *pGeom, const ZHitman3 *pHitman)
{
    if (!pGeom || pGeom == pHitman)
        return false;
    // Civilians are never tracked; characters come from their type (the
    // instinct mod).
    if (IsGeomType<ZActor>(pGeom) || IsGeomType<ZHM3Actor>(pGeom))
        return false;
    if (IsGeomType<ZItem>(pGeom) && ZHM3Inventory::GetItemType(pGeom) == eHM3ItemScopeVideoCamera && pAction->GetType() != AT_STEALTAPE)
        return false;
    return true;
}

static uint32 CollectAutoTrackers(ZHitman3 *pHitman)
{
    uint32 lCount = 0;
    ZActionController *pController = ZActionController::GetCurrentController(false);
    if (pController) {
        const ZDistCheck &List = pController->*OBM_PRIVATE(InstinctActionDistCheck);
        for (int32 i = 0; i < List.Count() && lCount < INSTINCT_MAX_TRACKERS; i++) {
            const ZAction *pAction = static_cast<const ZAction *>(ZEventBuffer::Instance().ConvEventRefToPtr(List.Get(i)));
            ZGEOM *pGeom = pAction ? pAction->GetBaseGeom() : 0;
            if (!ActionTracksGeom(pAction, pGeom, pHitman))
                continue;
            STrackerSDL *pTracker = &s_Instinct.aTrackers[lCount++];
            pTracker->rGeom = pGeom->GetRef();
            pTracker->lCategory = INSTINCT_OBJECT;
            pTracker->bForceHide = false;
            pTracker->lOverride = -1;
        }
    }
    for (uint32 i = 0; i != s_Instinct.lNrStatic && lCount < INSTINCT_MAX_TRACKERS; i++) {
        STrackerSDL *pTracker = &s_Instinct.aTrackers[lCount++];
        pTracker->rGeom = s_Instinct.arStatic[i];
        pTracker->lCategory = INSTINCT_OBJECT;
        pTracker->bForceHide = false;
        pTracker->lOverride = -1;
    }
    // One automatic tracker per geom.
    SDL_qsort(s_Instinct.aTrackers, lCount, sizeof(STrackerSDL), CompareTrackers);
    uint32 lUnique = 0;
    for (uint32 i = 0; i != lCount; i++) {
        if (!lUnique || s_Instinct.aTrackers[lUnique - 1].rGeom != s_Instinct.aTrackers[i].rGeom)
            s_Instinct.aTrackers[lUnique++] = s_Instinct.aTrackers[i];
    }
    return lUnique;
}

static bool SameSubobjects(int32 lOverrideA, int32 lOverrideB)
{
    const SInstinctOverrideSDL *pA = lOverrideA >= 0 ? &s_Instinct.aOverrides[lOverrideA] : 0;
    const SInstinctOverrideSDL *pB = lOverrideB >= 0 ? &s_Instinct.aOverrides[lOverrideB] : 0;
    const uint32 lNrA = pA ? pA->lNrSubobjects : 0;
    const uint32 lNrB = pB ? pB->lNrSubobjects : 0;
    return lNrA == lNrB && (!lNrA || SDL_memcmp(pA->alSubobjects, pB->alSubobjects, lNrA * sizeof(int32)) == 0);
}

// The tracker an override changes (Reprisal's 0x12b6d74): with IsAuto the
// geom's first tracker, otherwise its first whose sub-objects are the
// entry's, so an entry with none changes the tracker the geom's action made.
// The automatic trackers come first, sorted, then the overrides' own.
static STrackerSDL *FindOverrideTracker(uint32 lOverride, uint32 lNrAuto, uint32 lCount)
{
    const SInstinctOverrideSDL *pOverride = &s_Instinct.aOverrides[lOverride];
    STrackerSDL Key;
    Key.rGeom = pOverride->rGeom;
    STrackerSDL *pAuto = static_cast<STrackerSDL *>(SDL_bsearch(&Key, s_Instinct.aTrackers, lNrAuto, sizeof(STrackerSDL), CompareTrackers));
    if (pAuto && (pOverride->bAuto || SameSubobjects(pAuto->lOverride, static_cast<int32>(lOverride))))
        return pAuto;
    for (uint32 i = lNrAuto; i != lCount; i++) {
        STrackerSDL *pTracker = &s_Instinct.aTrackers[i];
        if (pTracker->rGeom == pOverride->rGeom && (pOverride->bAuto || SameSubobjects(pTracker->lOverride, static_cast<int32>(lOverride))))
            return pTracker;
    }
    return 0;
}

// The tracker's own visibility test: a weapon only lying around or in a
// container, a container only when 47 does not carry it.
static bool TrackerOwnerVisible(ZGEOM *pGeom, const ZHitman3 *pHitman)
{
    if (IsGeomType<ZHM3ItemWeapon>(pGeom)) {
        ZGEOM *pHolder = static_cast<ZItem *>(pGeom)->GetItemOwner();
        return !pHolder || IsGeomType<ZHM3ItemContainer>(pHolder);
    }
    if (IsGeomType<ZHM3ItemContainer>(pGeom))
        return static_cast<ZItem *>(pGeom)->GetItemOwner() != pHitman;
    return true;
}

struct SInstinctShownSDL {
    REF rGeom;
    uint8 lCategory;
    int32 lOverride;
    float fDistance;
};

// An override's sub-objects as an array, or nil when it lists none.
static void PushSubobjects(lua_State *L, int32 lOverride)
{
    const SInstinctOverrideSDL *pOverride = lOverride >= 0 ? &s_Instinct.aOverrides[lOverride] : 0;
    if (!pOverride || !pOverride->lNrSubobjects) {
        lua_pushnil(L);
        return;
    }
    lua_createtable(L, static_cast<int>(pOverride->lNrSubobjects), 0);
    for (uint32 i = 0; i != pOverride->lNrSubobjects; i++) {
        lua_pushinteger(L, pOverride->alSubobjects[i]);
        lua_rawseti(L, -2, static_cast<lua_Integer>(i + 1));
    }
}

static int SDLCALL CompareShown(const void *pA, const void *pB)
{
    const float fA = static_cast<const SInstinctShownSDL *>(pA)->fDistance;
    const float fB = static_cast<const SInstinctShownSDL *>(pB)->fDistance;
    return fA < fB ? -1 : (fA > fB ? 1 : 0);
}

static SInstinctShownSDL s_aShown[INSTINCT_MAX_TRACKERS];

// obm.instinct.objects([range]): the objects Instinct shows now, nearest
// first: an array of { ref, category ("object" or "climbable"), dist,
// subobjects (the mesh sub-objects to highlight, nil for all) }. The
// trackers of objects with an action, security cameras, explosion
// controllers and bomb places, corrected by the overrides file, within range
// (default 1000, InstinctModeRange) of 47, measured between the origins.
// Characters are the caller's (obm.world.actors).
static int LuaInstinctObjects(lua_State *L)
{
    const float fRange = static_cast<float>(ModOptFinite(L, 1, 1000.0));
    lua_newtable(L);
    ZHitman3 *pHitman = ModHitman();
    if (!pHitman || !g_pEngineData)
        return 1;
    UpdateScene();
    const uint32 lNrAuto = CollectAutoTrackers(pHitman);
    uint32 lCount = lNrAuto;
    for (uint32 i = 0; i != s_Instinct.lNrOverrides; i++) {
        const SInstinctOverrideSDL *pOverride = &s_Instinct.aOverrides[i];
        // When no tracker matches, the entry is a tracker of its own.
        STrackerSDL *pTracker = FindOverrideTracker(i, lNrAuto, lCount);
        if (!pTracker) {
            if (lCount == INSTINCT_MAX_TRACKERS)
                continue;
            pTracker = &s_Instinct.aTrackers[lCount++];
            pTracker->rGeom = pOverride->rGeom;
        }
        // The entry sets the tracker's sub-objects.
        pTracker->lOverride = static_cast<int32>(i);
        pTracker->lCategory = pOverride->lCategory;
        pTracker->bForceHide = pOverride->bForceHide;
    }
    float vHitman[3];
    GeomOrigin(pHitman, vHitman);
    uint32 lNrShown = 0;
    for (uint32 i = 0; i != lCount; i++) {
        const STrackerSDL *pTracker = &s_Instinct.aTrackers[i];
        ZGEOM *pGeom = pTracker->bForceHide ? 0 : GeomOfRef(pTracker->rGeom);
        if (!pGeom || !pGeom->m_pBaseGeom || !TrackerOwnerVisible(pGeom, pHitman))
            continue;
        float vPos[3];
        GeomOrigin(pGeom, vPos);
        const float dx = vPos[0] - vHitman[0];
        const float dy = vPos[1] - vHitman[1];
        const float dz = vPos[2] - vHitman[2];
        const float fDistance = SDL_sqrtf(dx * dx + dy * dy + dz * dz);
        if (!(fDistance < fRange))
            continue;
        TraceMeshless(pTracker->rGeom, "instinct");
        // Trackers of one geom and the same sub-objects show the
        // highest-priority category.
        uint32 s = 0;
        while (s != lNrShown && (s_aShown[s].rGeom != pTracker->rGeom || !SameSubobjects(s_aShown[s].lOverride, pTracker->lOverride)))
            s++;
        if (s == lNrShown) {
            s_aShown[lNrShown].rGeom = pTracker->rGeom;
            s_aShown[lNrShown].lCategory = pTracker->lCategory;
            s_aShown[lNrShown].lOverride = pTracker->lOverride;
            s_aShown[lNrShown].fDistance = fDistance;
            lNrShown++;
        } else if (s_alCategoryPriority[pTracker->lCategory] > s_alCategoryPriority[s_aShown[s].lCategory]) {
            s_aShown[s].lCategory = pTracker->lCategory;
        }
    }
    SDL_qsort(s_aShown, lNrShown, sizeof(SInstinctShownSDL), CompareShown);
    for (uint32 i = 0; i != lNrShown; i++) {
        lua_createtable(L, 0, 4);
        lua_pushinteger(L, static_cast<lua_Integer>(s_aShown[i].rGeom));
        lua_setfield(L, -2, "ref");
        lua_pushstring(L, s_apszCategories[s_aShown[i].lCategory]);
        lua_setfield(L, -2, "category");
        lua_pushnumber(L, s_aShown[i].fDistance);
        lua_setfield(L, -2, "dist");
        PushSubobjects(L, s_aShown[i].lOverride);
        lua_setfield(L, -2, "subobjects");
        lua_rawseti(L, -2, static_cast<lua_Integer>(i + 1));
    }
    return 1;
}

// obm.instinct.state(): what refuses Instinct, or nil without 47.
// cut_sequence: a cut sequence camera runs; camera: 47's camera is in a mode
// other than third or first person (scope, keyhole, closet, binoculars and
// the other scripted cameras); map and pickup: the map or the pickup menu is
// open; injecting: 47 uses the syringe on an item; touch: the touch controls
// are in use; input: 47's input control takes input.
static int LuaInstinctState(lua_State *L)
{
    ZHM3GameData *pGame = HM3Game();
    ZHitman3 *pHitman = ModHitman();
    if (!pHitman || !g_pSysInterface) {
        lua_pushnil(L);
        return 1;
    }
    ZGui *pGui = pGame->GetGUI();
    ZHM3Camera *pCamera = pHitman->CameraControl();
    const int32 lMode = pCamera ? static_cast<int32>(pCamera->GetCurrentCameraMode()) : ZHM3Camera::eNoCamera;
    lua_createtable(L, 0, 7);
    lua_pushboolean(L, g_pSysInterface->WindowFirst && g_pSysInterface->WindowFirst->m_lInCutSequence != 0);
    lua_setfield(L, -2, "cut_sequence");
    lua_pushboolean(L, lMode != ZHM3Camera::e3rdPersonCamera && lMode != ZHM3Camera::e1stPersonCamera);
    lua_setfield(L, -2, "camera");
    lua_pushboolean(L, pGui && pGui->IsMapOpen());
    lua_setfield(L, -2, "map");
    lua_pushboolean(L, pGui && pGui->GetUIState().bPickupOpen);
    lua_setfield(L, -2, "pickup");
    // The item form of the syringe action leaves the victim empty.
    lua_pushboolean(L, pHitman->m_ActionState.m_bInjecting && !pHitman->m_pCurrentVictim);
    lua_setfield(L, -2, "injecting");
    lua_pushboolean(L, TouchControlsActive());
    lua_setfield(L, -2, "touch");
    lua_pushboolean(L, static_cast<ZHM3InputControl *>(pHitman)->m_bActive);
    lua_setfield(L, -2, "input");
    return 1;
}

// obm.instinct.sound(on): stops the OSD sound and plays Reprisal's Instinct
// sound for turning on (OSD sound 16) or off (17).
static int LuaInstinctSound(lua_State *L)
{
    const int32 lSound = lua_toboolean(L, 1) ? INSTINCT_SOUND_ON : INSTINCT_SOUND_OFF;
    ZSDOwner *pOwner = g_pGameData ? g_pGameData->GetOSDSoundDef() : 0;
    // Port: StopCurrentSound stops only a sound still inside the owner's
    // one-channel window, which the breathing loop outlasts, so it played on.
    const SREF rStopped = s_rInstinctSound;
    if (g_pEngineData)
        Audio::StopSound(s_rInstinctSound);
    if (pOwner) {
        pOwner->StopCurrentSound();
        ZSoundObject *pSound = static_cast<uint32>(lSound) < pOwner->GetEnumSize() ? pOwner->PlaySound(lSound) : 0;
        if (pSound && g_pEngineData)
            s_rInstinctSound = g_pEngineData->SPtrToRef(pSound);
    }
    if (TraceInstinct())
        SDL_Log("instinct: sound %d, stopped ref=%x, playing ref=%x", lSound, rStopped, s_rInstinctSound);
    return 0;
}

enum {
    EMITTERS_MAX = 64
};

// The level's sound objects obm.instinct.duck_emitters names, found once per
// scene and set of names.
static struct {
    const void *pRoot;
    char szKey[256];
    REF arGeoms[EMITTERS_MAX];
    uint8 alEntry[EMITTERS_MAX];
    uint32 lCount;
} s_Emitters;

// The attenuation obm.audio.duck_music gave the sound: the music's, the
// emitters' for the music controller's other sounds, else none.
struct SDuckedBase {
    ZSoundObject *pSound;
    float fMusic;
    float fEmitters;
    bool bFound;
    float fBase;
};

static void FindDuckedBase(ZSoundObject *pSound, bool bMusic, void *pContext)
{
    SDuckedBase *pFind = static_cast<SDuckedBase *>(pContext);
    if (pFind->bFound || pSound != pFind->pSound)
        return;
    pFind->bFound = true;
    pFind->fBase = bMusic ? pFind->fMusic : pFind->fEmitters;
}

static float DuckedBase(ZSoundObject *pSound, float fMusic, float fEmitters)
{
    SDuckedBase Find = { pSound, fMusic, fEmitters, false, 1.0f };
    ModVisitMusicSounds(FindDuckedBase, &Find);
    return Find.fBase;
}

// obm.instinct.duck_emitters(entries, music, emitters): after
// obm.audio.duck_music(music, emitters), lowers the level's sound objects of
// the given names further, as Reprisal's Instinct does on M00 and M01.
// entries is an array of { name, volume = v [, all = true] }: the first sound
// object of that name, or with all every one, plays at v times what the music
// controller gives it; v = 1 restores it.
static int LuaInstinctDuckEmitters(lua_State *L)
{
    luaL_checktype(L, 1, LUA_TTABLE);
    const float fMusic = SDL_clamp(static_cast<float>(ModOptFinite(L, 2, 1.0)), 0.0f, 1.0f);
    const float fEmitters = SDL_clamp(static_cast<float>(ModOptFinite(L, 3, fMusic)), 0.0f, 1.0f);
    if (!g_pEngineData || !g_pEngineData->m_pRoot)
        return 0;
    const lua_Integer lNrEntries = SDL_min(static_cast<lua_Integer>(luaL_len(L, 1)), static_cast<lua_Integer>(32));
    // The names, which key the cache.
    char szKey[256] = "";
    for (lua_Integer e = 1; e <= lNrEntries; e++) {
        lua_rawgeti(L, 1, e);
        if (lua_istable(L, -1)) {
            lua_rawgeti(L, -1, 1);
            const char *pszName = lua_tostring(L, -1);
            lua_getfield(L, -2, "all");
            SDL_strlcat(szKey, lua_toboolean(L, -1) ? "*" : "", sizeof(szKey));
            SDL_strlcat(szKey, pszName ? pszName : "", sizeof(szKey));
            SDL_strlcat(szKey, "|", sizeof(szKey));
            lua_pop(L, 2);
        }
        lua_pop(L, 1);
    }
    if (s_Emitters.pRoot != g_pEngineData->m_pRoot || SDL_strcmp(s_Emitters.szKey, szKey) != 0) {
        s_Emitters.pRoot = g_pEngineData->m_pRoot;
        SDL_strlcpy(s_Emitters.szKey, szKey, sizeof(s_Emitters.szKey));
        s_Emitters.lCount = 0;
        for (lua_Integer e = 1; e <= lNrEntries; e++) {
            lua_rawgeti(L, 1, e);
            const char *pszName = 0;
            bool bAll = false;
            if (lua_istable(L, -1)) {
                lua_rawgeti(L, -1, 1);
                pszName = lua_tostring(L, -1);
                lua_getfield(L, -2, "all");
                bAll = lua_toboolean(L, -1) != 0;
                lua_pop(L, 2);
            }
            for (const ZBaseGeom *pBase = g_pEngineData->m_pRoot->m_pBaseGeom; pszName && pBase; g_pEngineData->m_pRoot->RecurGetNext(&pBase)) {
                if (!pBase->m_pExtraGeom || !pBase->Name() || SDL_strcasecmp(pBase->Name(), pszName) != 0 ||
                    !IsGeomType<ZSNDOBJ>(pBase->m_pExtraGeom) || s_Emitters.lCount == EMITTERS_MAX)
                    continue;
                s_Emitters.arGeoms[s_Emitters.lCount] = pBase->m_pExtraGeom->GetRef();
                s_Emitters.alEntry[s_Emitters.lCount] = static_cast<uint8>(e);
                s_Emitters.lCount++;
                if (!bAll)
                    break;
            }
            lua_pop(L, 1);
        }
    }
    for (uint32 i = 0; i != s_Emitters.lCount; i++) {
        ZSNDOBJ *pGeom = static_cast<ZSNDOBJ *>(GeomOfRef(s_Emitters.arGeoms[i]));
        ZSoundObject *pSound = pGeom && IsGeomType<ZSNDOBJ>(pGeom) ? pGeom->GetSoundObject() : 0;
        if (!pSound)
            continue;
        lua_rawgeti(L, 1, s_Emitters.alEntry[i]);
        lua_getfield(L, -1, "volume");
        const float fVolume = SDL_clamp(static_cast<float>(luaL_optnumber(L, -1, 1.0)), 0.0f, 1.0f);
        lua_pop(L, 2);
        pSound->SetVolumeAttenuation(DuckedBase(pSound, fMusic, fEmitters) * fVolume, 1);
    }
    return 0;
}

static const luaL_Reg s_aObmInstinctFunctions[] = {
    { "objects", LuaInstinctObjects },
    { "state", LuaInstinctState },
    { "sound", LuaInstinctSound },
    { "duck_emitters", LuaInstinctDuckEmitters },
    { 0, 0 }
};

// --- Gaze ---

static bool GazeEnabled()
{
    return BuiltinModOption("openblood.interaction", "gaze");
}

static ActionArray *GeomActions(ZGEOM *pGeom, ZHitman3 *pHitman)
{
    ActionArray *pActions = 0;
    if (pGeom)
        pGeom->SendCommand(ZHM3ActionControl::m_msgAction_GetActionList, &pActions, pHitman);
    return pActions;
}

static bool LineHitsGeom(ZGEOM *pGeom, const float *vStart, const float *vRay)
{
    COLI Coli;
    for (uint32 c = 0; c != 3; c++) {
        Coli.lp[c] = vStart[c];
        Coli.ln[c] = vRay[c];
    }
    Coli.t = 1.0f;
    Coli.m_bBothSides = true;
    return pGeom->ChkLineColi(&Coli, true);
}

// Reprisal's exact test: the collision line test on the geom, child by child
// for a group. A target with sub-objects is tested triangle by triangle on
// them in Reprisal; the port tests the whole geom.
static bool RayHitsTarget(ZGEOM *pGeom, const float *vStart, const float *vRay)
{
    if (!IsGeomType<ZGROUP>(pGeom))
        return LineHitsGeom(pGeom, vStart, vRay);
    for (ZBaseGeom *pChild = static_cast<ZGROUP *>(pGeom)->m_pGroupFirst; pChild; pChild = pChild->Next()) {
        if (pChild->m_pExtraGeom && LineHitsGeom(pChild->m_pExtraGeom, vStart, vRay))
            return true;
    }
    return false;
}

static void ClosestOnSegment(const float *vA, const float *vB, const float *vPoint, float *vOut)
{
    float vAB[3];
    float fLength = 0.0f;
    float fDot = 0.0f;
    for (uint32 c = 0; c != 3; c++) {
        vAB[c] = vB[c] - vA[c];
        fLength += vAB[c] * vAB[c];
        fDot += (vPoint[c] - vA[c]) * vAB[c];
    }
    const float t = fLength > 0.0f ? SDL_clamp(fDot / fLength, 0.0f, 1.0f) : 0.0f;
    for (uint32 c = 0; c != 3; c++)
        vOut[c] = vA[c] + vAB[c] * t;
}

// The shortest distance from the gaze segment to the geom's bounding box, in
// the geom's own space (Reprisal measures to its mesh's triangle edges).
static float SegmentDistanceToGeom(ZGEOM *pGeom, const float *vStart, const float *vEnd)
{
    float m0[9];
    float p0[3];
    float vCen[3];
    float vSize[3];
    pGeom->GetRootTM(m0, p0);
    pGeom->GetCen(vCen);
    pGeom->GetSize(vSize);
    float vA[3];
    float vB[3];
    for (uint32 c = 0; c != 3; c++) {
        vA[c] = vStart[c] - p0[c];
        vB[c] = vEnd[c] - p0[c];
    }
    vmtmul(vA, m0);
    vmtmul(vB, m0);
    // Alternating projections between two convex sets meet at their nearest
    // points.
    float vOnSegment[3];
    float vOnBox[3];
    ClosestOnSegment(vA, vB, vCen, vOnSegment);
    for (uint32 i = 0; i != 16; i++) {
        for (uint32 c = 0; c != 3; c++) {
            const float fHalf = SDL_fabsf(vSize[c]);
            vOnBox[c] = SDL_clamp(vOnSegment[c], vCen[c] - fHalf, vCen[c] + fHalf);
        }
        ClosestOnSegment(vA, vB, vOnBox, vOnSegment);
    }
    float fDistance = 0.0f;
    for (uint32 c = 0; c != 3; c++)
        fDistance += (vOnSegment[c] - vOnBox[c]) * (vOnSegment[c] - vOnBox[c]);
    return SDL_sqrtf(fDistance);
}

static bool NameIs(const ZGEOM *pGeom, const char *pszName)
{
    const char *pszGeom = pGeom && pGeom->m_pBaseGeom ? pGeom->m_pBaseGeom->Name() : 0;
    return pszGeom && SDL_strcasecmp(pszGeom, pszName) == 0;
}

static bool OverrideListsSubobject(int32 lOverride, int32 lSubobject)
{
    if (lOverride < 0)
        return false;
    const SInstinctOverrideSDL *pOverride = &s_Instinct.aOverrides[lOverride];
    for (uint32 i = 0; i != pOverride->lNrSubobjects; i++) {
        if (pOverride->alSubobjects[i] == lSubobject)
            return true;
    }
    return false;
}

static bool OffersEscape(ZGEOM *pGeom, ZHitman3 *pHitman)
{
    ActionArray *pActions = GeomActions(pGeom, pHitman);
    for (uint32 i = 0; pActions && i < pActions->Count(); i++) {
        const ZAction *pAction = (*pActions)[i];
        const char *pszName = pAction ? pAction->GetOriginalName() : 0;
        if (pszName && (SDL_strcasestr(pszName, "AllLevels/Actions/Escape") || SDL_strcasestr(pszName, "AllLevels/Actions/ExitHideout")))
            return true;
    }
    return false;
}

// The fuzzy test's distance, a tenth of it for the three objects Reprisal
// names.
static float FuzzyDistance(const SGazeTargetSDL *pTarget, const float *vStart, const float *vEnd)
{
    ZGEOM *pGeom = GeomOfRef(pTarget->rGeom);
    if (!pGeom)
        return FUZZY_GAZE_OUTER_COLLIDER_SIZE;
    float fDistance = SegmentDistanceToGeom(pGeom, vStart, vEnd);
    if ((NameIs(pGeom, "Si10O_Elevator_Car_A_01") && OverrideListsSubobject(pTarget->lOverride, 17)) || NameIs(pGeom, "KnifeThrowing_TestRoom") ||
        NameIs(pGeom, "Food_Aphrodisiac_01"))
        fDistance *= 0.1f;
    return fDistance;
}

static SGazeTargetSDL s_aGazeTargets[GAZE_MAX_TARGETS];

// Reprisal's gaze picker: the near objects (or, for an object an override
// links, the override's geoms) tested against the ray from the camera; when
// none is hit, an escape, else the nearest to the ray within the fuzzy
// radius.
static bool GazePick(ZHitman3 *pHitman, REF *prGazed, REF *prHighlight, int32 *plOverride)
{
    *prGazed = 0;
    *prHighlight = 0;
    *plOverride = -1;
    REFTAB *pNear = pHitman->GetNearItems();
    float vForward[3];
    float vRight[3];
    // The ray runs from the main view's camera along its axis, as the last
    // frame was drawn. (47's camera geom can lie elsewhere between updates,
    // pulled in by its collision.)
    if (!pNear || !g_ModLua.bHasCamPose || !ModLuaCameraAxes(vForward, vRight))
        return false;
    float vStart[3];
    SDL_memcpy(vStart, g_ModLua.vCamPos, sizeof(vStart));
    UpdateScene();
    uint32 lCount = 0;
    RefRun Run;
    pNear->RunInitNxtRef(&Run);
    for (REF rObject = pNear->RunNxtRef(&Run); Run._RunPtr && lCount < GAZE_MAX_TARGETS; rObject = pNear->RunNxtRef(&Run)) {
        ZGEOM *pObject = GeomOfRef(rObject);
        if (!pObject)
            continue;
        bool bLinked = false;
        if (!NameIs(pObject, "Speakerbox")) {
            for (uint32 i = 0; i != s_Instinct.lNrLinks && lCount < GAZE_MAX_TARGETS; i++) {
                if (s_Instinct.aLinks[i].rActionGeom != rObject)
                    continue;
                SGazeTargetSDL *pTarget = &s_aGazeTargets[lCount++];
                pTarget->rGeom = s_Instinct.aOverrides[s_Instinct.aLinks[i].lOverride].rGeom;
                pTarget->rActionGeom = rObject;
                pTarget->lOverride = static_cast<int32>(s_Instinct.aLinks[i].lOverride);
                bLinked = true;
            }
        }
        if (!bLinked && lCount < GAZE_MAX_TARGETS) {
            SGazeTargetSDL *pTarget = &s_aGazeTargets[lCount++];
            pTarget->rGeom = rObject;
            pTarget->rActionGeom = rObject;
            pTarget->lOverride = -1;
        }
    }
    float vRay[3];
    float vEnd[3];
    for (uint32 c = 0; c != 3; c++) {
        vRay[c] = vForward[c] * GAZE_RAY_LENGTH;
        vEnd[c] = vStart[c] + vRay[c];
    }
    // The first target in the list the ray hits.
    int32 lChosen = -1;
    for (uint32 i = 0; i != lCount && lChosen < 0; i++) {
        ZGEOM *pGeom = GeomOfRef(s_aGazeTargets[i].rGeom);
        if (pGeom && RayHitsTarget(pGeom, vStart, vRay))
            lChosen = static_cast<int32>(i);
    }
    if (lChosen < 0 || NameIs(GeomOfRef(s_aGazeTargets[lChosen].rGeom), "Ground")) {
        lChosen = -1;
        // An escape or a hideout's exit is chosen at once.
        for (uint32 i = 0; i != lCount && lChosen < 0; i++) {
            if (OffersEscape(GeomOfRef(s_aGazeTargets[i].rGeom), pHitman))
                lChosen = static_cast<int32>(i);
        }
        // Else the target nearest the ray, within the fuzzy radius.
        float fBest = FUZZY_GAZE_OUTER_COLLIDER_SIZE;
        const bool bEscape = lChosen >= 0;
        for (uint32 i = 0; i != lCount && !bEscape; i++) {
            const float fDistance = FuzzyDistance(&s_aGazeTargets[i], vStart, vEnd);
            if (fDistance < fBest) {
                fBest = fDistance;
                lChosen = static_cast<int32>(i);
            }
        }
    }
    if (lChosen < 0)
        return false;
    *prGazed = s_aGazeTargets[lChosen].rActionGeom;
    *prHighlight = s_aGazeTargets[lChosen].rGeom;
    *plOverride = s_aGazeTargets[lChosen].lOverride;
    return true;
}

// OPENBLOOD_TRACE_INSTINCT=1 logs each change of the gazed object and its
// highlight geom.
static void TraceGaze()
{
    static REF s_rGazed;
    static REF s_rHighlight;
    if (!TraceInstinct() || (s_rGazed == s_Instinct.rGazed && s_rHighlight == s_Instinct.rGazeHighlight))
        return;
    s_rGazed = s_Instinct.rGazed;
    s_rHighlight = s_Instinct.rGazeHighlight;
    const ZGEOM *pGazed = GeomOfRef(s_rGazed);
    const ZGEOM *pHighlight = GeomOfRef(s_rHighlight);
    SDL_Log("instinct: gaze %s, highlight %s", pGazed && pGazed->m_pBaseGeom ? pGazed->m_pBaseGeom->Name() : "none",
        pHighlight && pHighlight->m_pBaseGeom ? pHighlight->m_pBaseGeom->Name() : "none");
    // The highlight geom's prims and the PC objects (sub-objects) they draw.
    if (pHighlight && pHighlight->m_pBaseGeom && s_Instinct.lGazeOverride >= 0) {
        char szChain[256];
        szChain[0] = 0;
        uint32 lHandle = pHighlight->m_pBaseGeom->GetPrimHandle();
        for (uint32 i = 0; lHandle && i < 40; i++) {
            const SPrims *pPrim = ResolvePrim(lHandle);
            if (!pPrim)
                break;
            char szItem[16];
            SDL_snprintf(szItem, sizeof(szItem), " %d", static_cast<int>(PcPrimPcObject(lHandle)));
            SDL_strlcat(szChain, szItem, sizeof(szChain));
            lHandle = pPrim->lNextPrim;
        }
        SDL_Log("instinct: highlight prims' sub-objects:%s", szChain);
    }
}

// This frame's gaze, picked once.
static void UpdateGaze(ZHitman3 *pHitman)
{
    const uint32 lFrame = g_pSysInterface ? g_pSysInterface->m_lFrameCount : 0;
    if (s_Instinct.bGazeValid && s_Instinct.lGazeFrame == lFrame)
        return;
    s_Instinct.bGazeValid = true;
    s_Instinct.lGazeFrame = lFrame;
    if (!pHitman || !GazePick(pHitman, &s_Instinct.rGazed, &s_Instinct.rGazeHighlight, &s_Instinct.lGazeOverride)) {
        s_Instinct.rGazed = 0;
        s_Instinct.rGazeHighlight = 0;
        s_Instinct.lGazeOverride = -1;
    }
    TraceMeshless(s_Instinct.rGazeHighlight, "gaze");
    TraceGaze();
}

// The gazed geom's action to offer: of those not a pickup or a change of
// clothes, and not hidden, out of range or disabled, the highest priority
// (the first of equals). Distance and facing play no part.
static ZAction *GazedAction(ZHitman3 *pHitman)
{
    ActionArray *pActions = GeomActions(GeomOfRef(s_Instinct.rGazed), pHitman);
    ZAction *pBest = 0;
    for (uint32 i = 0; pActions && i < pActions->Count(); i++) {
        ZAction *pAction = (*pActions)[i];
        if (!pAction || (pAction->GetActionControl() & (ACTIONCONTROL_Hidden | ACTIONCONTROL_OutOfRange | ACTIONCONTROL_Disabled)))
            continue;
        if (pAction->GetType() == AT_PICKUP || pAction->GetType() == AT_CLOTHES)
            continue;
        if (!pBest || pAction->GetPriority() > pBest->GetPriority())
            pBest = pAction;
    }
    return pBest;
}

void PortGazeUpdateActionControl()
{
    ZHitman3 *pHitman = ModHitman();
    if (!pHitman || !g_pSysInterface || !GazeEnabled())
        return;
    // As ZHitman3::UpdateActionControl, once a frame, with the gazed action
    // in place of GetNearestActionObject's.
    s_Instinct.bGazeValid = false;
    UpdateGaze(pHitman);
    pHitman->m_ttLastUpdateActionControl = g_pSysInterface->FrameTime;
    static_cast<ZHM3ActionControl *>(pHitman)->Update(GazedAction(pHitman));
}

bool PortGazeAllowsTapPickup()
{
    return !GazeEnabled() || (s_Instinct.bGazeValid && GeomOfRef(s_Instinct.rGazed));
}

static bool IsHitmansOwn(const ZGEOM *pGeom, ZHitman3 *pHitman)
{
    return pGeom && (pGeom == pHitman->GetLHandItem() || pGeom == pHitman->GetRHandItem());
}

// obm.gaze.target(): the object 47 gazes at, the geom its highlight goes on
// (an override's model for a linked action) and that model's sub-objects to
// highlight (nil for all), or nil. With the interaction mod's gaze option
// off, nil. The highlight is nil for 47's own items and for an objects file
// entry with "gaze_highlight": false.
static int LuaGazeTarget(lua_State *L)
{
    ZHitman3 *pHitman = ModHitman();
    if (!pHitman || !GazeEnabled()) {
        lua_pushnil(L);
        return 1;
    }
    UpdateGaze(pHitman);
    ZGEOM *pGazed = GeomOfRef(s_Instinct.rGazed);
    ZGEOM *pHighlight = GeomOfRef(s_Instinct.rGazeHighlight);
    if (!pGazed) {
        lua_pushnil(L);
        return 1;
    }
    lua_pushinteger(L, static_cast<lua_Integer>(s_Instinct.rGazed));
    const int32 lOverride = s_Instinct.lGazeOverride;
    const bool bNoHighlight = lOverride >= 0 && static_cast<uint32>(lOverride) < s_Instinct.lNrOverrides &&
        s_Instinct.aOverrides[lOverride].bNoGazeHighlight;
    if (pHighlight && !IsHitmansOwn(pGazed, pHitman) && !bNoHighlight) {
        lua_pushinteger(L, static_cast<lua_Integer>(s_Instinct.rGazeHighlight));
        PushSubobjects(L, s_Instinct.lGazeOverride);
        return 3;
    }
    lua_pushnil(L);
    return 2;
}

// obm.gaze.pickup(): the pickup menu's selected object (its first entry while
// it is closed) and whether the menu is open, or nil.
static int LuaGazePickup(lua_State *L)
{
    ZHM3GameData *pGame = HM3Game();
    ZOSD *pOsd = pGame ? pGame->GetOSD() : 0;
    ZActionMenuBase *pMenu = pOsd ? pOsd->GetPickupMenu() : 0;
    const uint32 lCount = ModActionMenuCount(pMenu);
    if (!ModHitman() || !lCount) {
        lua_pushnil(L);
        return 1;
    }
    for (uint32 n = 0; n != lCount; n++) {
        ZGEOM *pObject = ModActionMenuObject(pMenu, n);
        if (!pObject)
            continue;
        ZGui *pGui = pGame->GetGUI();
        lua_pushinteger(L, static_cast<lua_Integer>(pObject->GetRef()));
        lua_pushboolean(L, pGui && pGui->GetUIState().bPickupOpen);
        return 2;
    }
    lua_pushnil(L);
    return 1;
}

static const luaL_Reg s_aObmGazeFunctions[] = {
    { "target", LuaGazeTarget },
    { "pickup", LuaGazePickup },
    { 0, 0 }
};

void ModLuaRegisterInstinct(lua_State *L)
{
    ModLuaAddNamespace(L, "instinct", s_aObmInstinctFunctions);
    ModLuaAddNamespace(L, "gaze", s_aObmGazeFunctions);
}
