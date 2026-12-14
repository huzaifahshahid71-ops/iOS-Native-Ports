#include "engine/mods/_sdl/modhooks.h"
#include "hitman3/gui/_sdl/mapiconssdl.h"
#include "hitman3/characters/zhitman3.h"
#include "hitman3/gui/ingamemap.h"
#include "hitman3/hitman3/hm3gamedata.h"
#include "engine/geomsbase/zgeom.h"
#include "engine/geomsbase/zroom.h"
#include "engine/zstdlib/zbasegeom.h"
#include "engine/drawing/old/_sdl/primdecodesdl.h"
#include "engine/fysix/_sdl/physicsportsdl.h"
#include "imgui.h"
#include "engine/geomsextend/zitem.h"
#include "hitman3/levelcontrol/levelcontrolbase.h"
#include "engine/system/_sdl/portoverride.h"
#include "engine/enginedata/enginedatabase.h"
#include "engine/enginedata/locale.h"
#include <SDL3/SDL.h>

// The kind of a navigation symbol, false for other icons.
static bool ClassifyNavigation(uint32 lIcon, int32 *plKind)
{
    switch (lIcon) {
    case CMapObject::Stairs:
        *plKind = MAP_ICON_STAIRS;
        return true;
    case CMapObject::StairsUp:
        *plKind = MAP_ICON_STAIRS_UP;
        return true;
    case CMapObject::StairsDown:
        *plKind = MAP_ICON_STAIRS_DOWN;
        return true;
    case CMapObject::Ladder:
        *plKind = MAP_ICON_LADDER;
        return true;
    case CMapObject::Elevator:
        *plKind = MAP_ICON_ELEVATOR;
        return true;
    case CMapObject::SewerHole:
        *plKind = MAP_ICON_SEWER;
        return true;
    case CMapObject::PowerSwitch:
        *plKind = MAP_ICON_POWER_SWITCH;
        return true;
    case CMapObject::Vehicle:
        *plKind = MAP_ICON_VEHICLE;
        return true;
    case CMapObject::Helicopter:
        *plKind = MAP_ICON_HELICOPTER;
        return true;
    case CMapObject::Pickup:
        *plKind = MAP_ICON_PICKUP;
        return true;
    case CMapObject::Guardquarters:
        *plKind = MAP_ICON_GUARD_QUARTERS;
        return true;
    case CMapObject::ICA:
        *plKind = MAP_ICON_ICA;
        return true;
    default:
        return false;
    }
}

// The kind and role of a map icon, false for icons the list leaves out.
static bool ClassifyIcon(uint32 lIcon, int32 *plKind, int32 *plRole)
{
    *plRole = MAP_ROLE_NONE;
    switch (lIcon) {
    case CMapObject::Enemy:
        *plKind = MAP_ICON_PERSON;
        *plRole = MAP_ROLE_GUARD;
        return true;
    case CMapObject::Police:
        *plKind = MAP_ICON_PERSON;
        *plRole = MAP_ROLE_POLICE;
        return true;
    case CMapObject::Neutral:
        *plKind = MAP_ICON_PERSON;
        *plRole = MAP_ROLE_CIVILIAN;
        return true;
    case CMapObject::VIP:
        *plKind = MAP_ICON_PERSON;
        *plRole = MAP_ROLE_VIP;
        return true;
    case CMapObject::Target:
        *plKind = MAP_ICON_TARGET;
        *plRole = MAP_ROLE_TARGET;
        return true;
    case CMapObject::OptionalTarget:
        *plKind = MAP_ICON_TARGET;
        *plRole = MAP_ROLE_OPTIONAL_TARGET;
        return true;
    case CMapObject::EnemyDead:
        *plKind = MAP_ICON_DEAD;
        *plRole = MAP_ROLE_GUARD;
        return true;
    case CMapObject::PoliceDead:
        *plKind = MAP_ICON_DEAD;
        *plRole = MAP_ROLE_POLICE;
        return true;
    case CMapObject::TargetDead:
        *plKind = MAP_ICON_DEAD;
        *plRole = MAP_ROLE_TARGET;
        return true;
    case CMapObject::DeadOptionalTarget:
        *plKind = MAP_ICON_DEAD;
        *plRole = MAP_ROLE_OPTIONAL_TARGET;
        return true;
    case CMapObject::NeutralDead:
        *plKind = MAP_ICON_DEAD;
        *plRole = MAP_ROLE_CIVILIAN;
        return true;
    case CMapObject::VIPDead:
        *plKind = MAP_ICON_DEAD;
        *plRole = MAP_ROLE_VIP;
        return true;
    case CMapObject::InterestPoint:
        *plKind = MAP_ICON_POINT_OF_INTEREST;
        return true;
    case CMapObject::ExitPoint:
        *plKind = MAP_ICON_EXIT;
        return true;
    default:
        return false;
    }
}

// The map's live icons (SIconInstance entries, the difficulty's choice already
// applied) and the legend's map group.
OBM_PRIVATE_MEMBER(IngameMapIcons, CIngameMap, REFTAB, m_rtIcons);
OBM_PRIVATE_MEMBER(IngameMapLegendGroup, CIngameMap, SMapGroup *, m_pLegendGroup);
OBM_PRIVATE_MEMBER(IngameMapTexts, CIngameMap, REFTAB, m_rtTexts);
typedef SMapGroup *IngameMapFindGroupFn(ZGEOM *);
OBM_PRIVATE_MEMBER(IngameMapFindGroup, CIngameMap, IngameMapFindGroupFn, FindMapGroup);

// The legend's icon sets (Icons_Diff1 to Icons_Diff4, one per difficulty):
// sample icons laid out in the level for the map's legend. The map keeps the
// set of the current difficulty; their parent holds them all.
static const ZGEOM *MapLegendRoot(const CIngameMap *pMap)
{
    const SMapGroup *pGroup = pMap->*OBM_PRIVATE(IngameMapLegendGroup);
    const ZGEOM *pSet = pGroup ? ZGEOM::RefToPtr(pGroup->rMapGroup) : 0;
    if (!pSet)
        return 0;
    const char *pszName = BaseGeomName(pSet->m_pBaseGeom);
    if (pszName && SDL_strncmp(pszName, "Icons_Diff", 10) == 0 && pSet->Parent())
        return pSet->Parent();
    return pSet;
}

// Whether a geom is in the map legend's icon sets, which are not people or
// places.
static bool InMapLegend(const ZGEOM *pLegend, const ZGEOM *pGeom)
{
    for (const ZGEOM *p = pGeom; p && pLegend; p = p->Parent()) {
        if (p == pLegend)
            return true;
    }
    return false;
}

// The icon's geom, or the owner of an item someone carries, as the map does;
// none for the legend's sample icons.
static ZGEOM *IconGeom(const ZGEOM *pLegend, const SIconInstance *pIcon)
{
    ZGEOM *pGeom = ZGEOM::RefToPtr(pIcon->rGeomObj);
    if (InMapLegend(pLegend, pGeom))
        return 0;
    if (pGeom && (IsGeomType<ZItem>(pGeom) || IsGeomType<ZItemWeapon>(pGeom))) {
        ZGEOM *pOwner = static_cast<ZItem *>(pGeom)->GetItemOwner();
        pGeom = pOwner ? pOwner : pGeom;
    }
    return pGeom && pGeom->Active() && pIcon->bVisible ? pGeom : 0;
}

OBM_PRIVATE_MEMBER(IngameMapGroups, CIngameMap, REFTAB, m_rtGroups);

static const CIngameMap *s_pMap;
static REF s_rGroup;
static REF s_rDecodedGroup;
static ImVector<SMapFloorTriangle> s_Floor;

void MapFloorReset()
{
    s_pMap = 0;
    s_rGroup = s_rDecodedGroup = 0;
    s_Floor.clear();
}

// Reprisal splits the two shared staircase rooms by 47's height.
static const SMapGroup *StaircaseFloor(CIngameMap *pMap, ZHitman3 *pHitman)
{
    const ZROOM *room = pHitman->GetOwnerRoom();
    const char *name = room ? BaseGeomName(room->m_pBaseGeom) : 0;
    if (!name || (SDL_strcmp(name, "M03_Staircase_Right_101") && SDL_strcmp(name, "M03_Staircase_Left_101")))
        return 0;
    V3 pos;
    pHitman->GetWorldPosition(pos);
    const char *floor = pos[1] <= -845 ? "M03/Map/1stFloor" : pos[1] <= -425 ? "M03/Map/2ndFloor"
                                                                             : "M03/Map/3rdFloor";
    REFTAB &groups = pMap->*OBM_PRIVATE(IngameMapGroups);
    RefRun run;
    groups.RunInitNxtRef(&run);
    for (REF *ref = groups.RunNxtRefPtr(&run); ref; ref = groups.RunNxtRefPtr(&run)) {
        const SMapGroup *group = reinterpret_cast<const SMapGroup *>(ref);
        if (group->szName && !SDL_strcmp(group->szName, floor))
            return group;
    }
    return 0;
}

// The map 47 is on, as Reprisal's minimap follows him from floor to floor:
// the map group that holds him, else the one he was last in, else the first,
// as the pause map opens.
static REF CurrentMapGroup(CIngameMap *pMap, ZHitman3 *pHitman)
{
    if (s_pMap != pMap) {
        MapFloorReset();
        s_pMap = pMap;
    }
    const SMapGroup *pGroup = pHitman ? StaircaseFloor(pMap, pHitman) : 0;
    if (!pGroup && pHitman)
        pGroup = (pMap->*OBM_PRIVATE(IngameMapFindGroup))(pHitman);
    if (pGroup)
        s_rGroup = pGroup->rMapGroup;
    if (!s_rGroup) {
        pGroup = reinterpret_cast<const SMapGroup *>((pMap->*OBM_PRIVATE(IngameMapGroups)).GetRefPtrNr(0));
        if (pGroup)
            s_rGroup = pGroup->rMapGroup;
    }
    return s_rGroup;
}

static void AddFloorMesh(const SPrimDecodeMesh &mesh, const SPrimDecodeSubMesh &sub, void *context)
{
    const ZBaseGeom *part = static_cast<const ZBaseGeom *>(context);
    for (uint32 i = 0; i + 2 < sub.lNrIndices; i += 3) {
        SMapFloorTriangle triangle = {};
        // Prim colours have red in the low byte. The HUD takes 0xRRGGBB.
        const uint32 color = sub.lDiffuseColor;
        triangle.rgb = ((color & 0xff) << 16) | (color & 0xff00) | ((color >> 16) & 0xff);
        triangle.drawOrder = s_Floor.Size;
        for (int j = 0; j < 3; ++j) {
            const uint32 index = sub.lFirstVertex + mesh.pIndices[sub.lFirstIndex + i + j];
            if (index >= mesh.Used.lNrVertices)
                return;
            const float *v = mesh.pVertices[index].vPosition;
            V3 pos = { v[0], v[1], v[2] };
            part->GetRootPoint(pos);
            triangle.height += pos[1];
            triangle.xz[j][0] = pos[0];
            triangle.xz[j][1] = pos[2];
        }
        triangle.height /= 3.0f;
        s_Floor.push_back(triangle);
    }
}

// The HUD has no depth buffer. Paint the lower surfaces first so that, for
// example, M05's ground plane cannot obscure the streets above it.
static int SDLCALL CompareFloorHeight(const void *a, const void *b)
{
    const SMapFloorTriangle &left = *static_cast<const SMapFloorTriangle *>(a);
    const SMapFloorTriangle &right = *static_cast<const SMapFloorTriangle *>(b);
    if (left.height != right.height)
        return left.height < right.height ? -1 : 1;
    return left.drawOrder - right.drawOrder;
}

const SMapFloorTriangle *MapFloorTriangles(int32 *pCount)
{
    *pCount = 0;
    CIngameMap *map = g_pGameData ? GetHM3GameData()->GetIngameMap() : 0;
    if (!map)
        return 0;
    const REF group = CurrentMapGroup(map, GetHM3GameData()->GetHitman());
    if (group != s_rDecodedGroup) {
        ZGEOM *root = ZGEOM::RefToPtr(group);
        if (!root)
            return 0;
        s_Floor.resize(0);
        for (const ZBaseGeom *part = root->m_pBaseGeom; part; root->RecurGetNext(&part)) {
            if (part->GetPrimHandle())
                PortVisitSolidSubMeshes(part, AddFloorMesh, const_cast<ZBaseGeom *>(part));
        }
        if (s_Floor.Size > 1)
            SDL_qsort(s_Floor.Data, s_Floor.Size, sizeof(SMapFloorTriangle), CompareFloorHeight);
        s_rDecodedGroup = group;
    }
    *pCount = s_Floor.Size;
    return s_Floor.Data;
}

// Whether a geom is on the given map (CIngameMap::IsIconVisible).
static bool OnMapGroup(CIngameMap *pMap, ZGEOM *pGeom, REF rGroup)
{
    const SMapGroup *pGroup = (pMap->*OBM_PRIVATE(IngameMapFindGroup))(pGeom);
    return pGroup && rGroup && pGroup->rMapGroup == rGroup;
}

int32 MapIconsGather(SMapIconSDL *pIcons, int32 lMax, bool bNavigation, bool bAnimals)
{
    if (!g_pGameData || lMax <= 0)
        return 0;
    CIngameMap *pMap = GetHM3GameData()->GetIngameMap();
    if (!pMap)
        return 0;
    ZHitman3 *pHitman = GetHM3GameData()->GetHitman();
    const REF rCurrent = CurrentMapGroup(pMap, pHitman);
    const ZGEOM *pLegend = MapLegendRoot(pMap);
    int32 lCount = 0;
    REFTAB &Icons = pMap->*OBM_PRIVATE(IngameMapIcons);
    RefRun Run;
    Icons.RunInitNxtRef(&Run);
    for (REF *pRef = Icons.RunNxtRefPtr(&Run); pRef && lCount != lMax; pRef = Icons.RunNxtRefPtr(&Run)) {
        const SIconInstance *pIcon = reinterpret_cast<const SIconInstance *>(pRef);
        int32 lKind;
        int32 lRole;
        const uint32 lType = PortModMapIcon(pIcon->rGeomObj, pIcon->iIconIndex);
        if (!ClassifyIcon(lType, &lKind, &lRole)) {
            if (bAnimals && (lType == CMapObject::Animal || lType == CMapObject::AnimalDead))
                lKind = lType == CMapObject::Animal ? MAP_ICON_ANIMAL : MAP_ICON_DEAD_ANIMAL;
            else if (!bNavigation || !ClassifyNavigation(lType, &lKind))
                continue;
        }
        ZGEOM *pGeom = IconGeom(pLegend, pIcon);
        if (!pGeom || pGeom == pHitman)
            continue;
        SMapIconSDL &Out = pIcons[lCount++];
        Out.lType = lType;
        Out.lKind = lKind;
        Out.lRole = lRole;
        Out.pGeom = pGeom;
        Out.vPosition[0] = 0.0f;
        Out.vPosition[1] = 0.0f;
        Out.vPosition[2] = 0.0f;
        pGeom->GetRootPoint(Out.vPosition);
        Out.bCurrent = OnMapGroup(pMap, pGeom, rCurrent);
    }
    return lCount;
}

int32 MapLabelsGather(SMapLabelSDL *pLabels, int32 lMax)
{
    if (!g_pGameData || lMax <= 0)
        return 0;
    CIngameMap *pMap = GetHM3GameData()->GetIngameMap();
    ZHitman3 *pHitman = GetHM3GameData()->GetHitman();
    if (!pMap || !pHitman)
        return 0;
    const REF rCurrent = CurrentMapGroup(pMap, pHitman);
    const ZGEOM *pLegend = MapLegendRoot(pMap);
    int32 lCount = 0;
    REFTAB &Texts = pMap->*OBM_PRIVATE(IngameMapTexts);
    RefRun Run;
    Texts.RunInitNxtRef(&Run);
    for (REF *pRef = Texts.RunNxtRefPtr(&Run); pRef && lCount != lMax; pRef = Texts.RunNxtRefPtr(&Run)) {
        const SMapText *pText = reinterpret_cast<const SMapText *>(pRef);
        ZGEOM *pGeom = ZGEOM::RefToPtr(pText->rGeomObj);
        if (!pGeom || !pText->bVisible || !pText->szText[0] || InMapLegend(pLegend, pGeom))
            continue;
        // A leading % marks literal text; anything else names a string, as
        // CMapIconDraw::AddText resolves it.
        const char *pszText = pText->szText[0] == '%' ? pText->szText + 1 : g_pEngineData->m_pLocaleResources->GetResourceText("", pText->szText);
        if (!pszText || !pszText[0])
            continue;
        SMapLabelSDL &Out = pLabels[lCount++];
        SDL_strlcpy(Out.szText, pszText, sizeof(Out.szText));
        Out.vPosition[0] = 0.0f;
        Out.vPosition[1] = 0.0f;
        Out.vPosition[2] = 0.0f;
        pGeom->GetRootPoint(Out.vPosition);
        Out.bCurrent = OnMapGroup(pMap, pGeom, rCurrent);
    }
    return lCount;
}

const char *MapIconKindName(int32 lKind)
{
    switch (lKind) {
    case MAP_ICON_PERSON:
        return "person";
    case MAP_ICON_DEAD:
        return "dead";
    case MAP_ICON_TARGET:
        return "target";
    case MAP_ICON_POINT_OF_INTEREST:
        return "point_of_interest";
    case MAP_ICON_EXIT:
        return "exit";
    case MAP_ICON_STAIRS:
        return "stairs";
    case MAP_ICON_STAIRS_UP:
        return "stairs_up";
    case MAP_ICON_STAIRS_DOWN:
        return "stairs_down";
    case MAP_ICON_LADDER:
        return "ladder";
    case MAP_ICON_ELEVATOR:
        return "elevator";
    case MAP_ICON_SEWER:
        return "sewer";
    case MAP_ICON_POWER_SWITCH:
        return "power_switch";
    case MAP_ICON_VEHICLE:
        return "vehicle";
    case MAP_ICON_HELICOPTER:
        return "helicopter";
    case MAP_ICON_ANIMAL:
        return "animal";
    case MAP_ICON_DEAD_ANIMAL:
        return "dead_animal";
    case MAP_ICON_PICKUP:
        return "pickup";
    case MAP_ICON_GUARD_QUARTERS:
        return "guard_quarters";
    case MAP_ICON_ICA:
        return "ica";
    default:
        return "other";
    }
}

const char *MapIconRoleName(int32 lRole)
{
    switch (lRole) {
    case MAP_ROLE_GUARD:
        return "guard";
    case MAP_ROLE_POLICE:
        return "police";
    case MAP_ROLE_CIVILIAN:
        return "civilian";
    case MAP_ROLE_VIP:
        return "vip";
    case MAP_ROLE_TARGET:
        return "target";
    case MAP_ROLE_OPTIONAL_TARGET:
        return "optional_target";
    default:
        return "";
    }
}
