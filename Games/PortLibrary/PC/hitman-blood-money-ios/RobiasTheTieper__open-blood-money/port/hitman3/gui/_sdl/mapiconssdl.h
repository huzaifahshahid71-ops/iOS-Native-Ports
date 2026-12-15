#ifndef OPENBLOOD_PORT_HITMAN3_GUI__SDL_MAPICONSSDL_H
#define OPENBLOOD_PORT_HITMAN3_GUI__SDL_MAPICONSSDL_H

#include "openblood/engine_types.h"

class ZGEOM;

// The pause map's live icons (CIngameMap) as the port's HUD additions use
// them through Lua's obm.world.map_icons (modluaworld.cpp), such as the
// Reprisal HUD's minimap. The difficulty's choice of icons is already applied,
// so the list holds what the pause map would show.

enum EMapIconKindSDL {
    MAP_ICON_PERSON = 0,
    MAP_ICON_DEAD,
    MAP_ICON_TARGET,
    MAP_ICON_POINT_OF_INTEREST,
    MAP_ICON_EXIT,
    // The map's navigation symbols, gathered only on request.
    MAP_ICON_STAIRS,
    MAP_ICON_STAIRS_UP,
    MAP_ICON_STAIRS_DOWN,
    MAP_ICON_LADDER,
    MAP_ICON_ELEVATOR,
    MAP_ICON_SEWER,
    MAP_ICON_POWER_SWITCH,
    MAP_ICON_VEHICLE,
    MAP_ICON_HELICOPTER,
    MAP_ICON_PICKUP,
    MAP_ICON_GUARD_QUARTERS,
    // The agency's places (CMapObject::ICA), FeralMapIcon_ICA in Reprisal.
    MAP_ICON_ICA,
    MAP_ICON_ANIMAL,
    MAP_ICON_DEAD_ANIMAL
};

// Who a person or body icon stands for.
enum EMapIconRoleSDL {
    MAP_ROLE_NONE = 0,
    MAP_ROLE_GUARD,
    MAP_ROLE_POLICE,
    MAP_ROLE_CIVILIAN,
    MAP_ROLE_VIP,
    MAP_ROLE_TARGET,
    MAP_ROLE_OPTIONAL_TARGET
};

struct SMapIconSDL {
    uint32 lType;
    int32 lKind;
    int32 lRole;
    // The icon's object: the person, the place, or the owner of a carried
    // item, as the map shows it.
    ZGEOM *pGeom;
    float vPosition[3];
    // On the map 47 is on (CIngameMap::IsIconVisible against his map), the
    // only icons Reprisal's minimap shows.
    bool bCurrent;
};

struct SMapFloorTriangle {
    float xz[3][2];
    uint32 rgb;
    float height;
    int32 drawOrder;
};

// World-space pause map geometry, valid until the floor or scene changes.
const SMapFloorTriangle *MapFloorTriangles(int32 *pCount);
void MapFloorReset();

// Fills pIcons with up to lMax icons and returns how many. Leaves out 47, the
// map legend's sample icons, hidden or inactive icons and the kinds the list
// has no use for. bNavigation adds the stairs, ladders, lifts and other
// navigation symbols. bAnimals adds living and dead animals.
int32 MapIconsGather(SMapIconSDL *pIcons, int32 lMax, bool bNavigation = false, bool bAnimals = false);
// The pause map's text labels (room and area names) as the map shows them,
// resolved to the current language, with their world position. bCurrent is
// true for the labels of the map 47 is on (his floor).
struct SMapLabelSDL {
    char szText[128];
    float vPosition[3];
    bool bCurrent;
};

int32 MapLabelsGather(SMapLabelSDL *pLabels, int32 lMax);
const char *MapIconKindName(int32 lKind);
const char *MapIconRoleName(int32 lRole);

#endif
