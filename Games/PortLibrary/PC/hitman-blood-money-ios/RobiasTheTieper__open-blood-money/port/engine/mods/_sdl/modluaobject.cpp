#include "engine/mods/_sdl/modluastate.h"
#include "engine/mods/_sdl/modluaobject.h"
#include "engine/geomsbase/zgroup.h"
#include "engine/geomsbase/zroom.h"
#include "engine/globals/classinfo.h"
#include "engine/timetype.h"
#include "engine/zstdlib/reftab.h"
#include "engine/zstdlib/zrtstring.h"
#include "engine/zstdlib/zstring.h"
#include "hitman3/hitman3/hm3properties.h"

static ZBaseGeom *SceneRoot()
{
    if (!g_pEngineData || !g_pEngineData->m_pRoot)
        return 0;
    return g_pEngineData->m_pRoot->m_pBaseGeom;
}

static ZBaseGeom *ArgBaseGeom(lua_State *L, int lArg)
{
    const lua_Integer lRef = luaL_checkinteger(L, lArg);
    if (!SceneRoot())
        return 0;
    return ModRefToBaseGeom(lRef);
}

static void PushVector(lua_State *L, const float *pValues, int32 lCount)
{
    lua_createtable(L, lCount, 0);
    for (int32 i = 0; i < lCount; i++) {
        lua_pushnumber(L, pValues[i]);
        lua_rawseti(L, -2, i + 1);
    }
}

static void PushPath(lua_State *L, ZBaseGeom *pBase)
{
    if (pBase->m_pExtraGeom) {
        MYSTR sPath = pBase->m_pExtraGeom->CalcTotalName(true);
        lua_pushstring(L, static_cast<char *>(sPath));
        return;
    }
    ZBaseGeom *pParent = pBase->Parent();
    if (!pParent || !pParent->m_pExtraGeom) {
        lua_pushstring(L, pBase->Name());
        return;
    }
    MYSTR sPath = pParent->m_pExtraGeom->CalcTotalName(true);
    lua_pushfstring(L, "%s\\%s", static_cast<char *>(sPath), pBase->Name());
}

static const char *ClassName(ZBaseGeom *pBase)
{
    if (!pBase->m_pExtraGeom)
        return 0;
    ZGEOMCLASSINFO *pInfo = pBase->m_pExtraGeom->GetOldClassInfo();
    return pInfo ? pInfo->ClassInfoName() : 0;
}

static ZGROUP *GroupOf(ZBaseGeom *pBase)
{
    if (!pBase->m_pExtraGeom || !IsGeomType<ZGROUP>(pBase))
        return 0;
    return static_cast<ZGROUP *>(pBase->m_pExtraGeom);
}

static int LuaWorldObject(lua_State *L)
{
    ZBaseGeom *pBase = ArgBaseGeom(L, 1);
    if (!pBase) {
        lua_pushnil(L);
        return 1;
    }
    float mRoot[9] = { 1, 0, 0, 0, 1, 0, 0, 0, 1 };
    float vRoot[3] = { 0, 0, 0 };
    pBase->GetRootMatPos(mRoot, vRoot);
    float vCen[3];
    float vSize[3];
    pBase->GetRootBox(vCen, vSize);
    const float vMin[3] = { vCen[0] - vSize[0], vCen[1] - vSize[1], vCen[2] - vSize[2] };
    const float vMax[3] = { vCen[0] + vSize[0], vCen[1] + vSize[1], vCen[2] + vSize[2] };
    const uint32 lControl = pBase->Control();
    lua_createtable(L, 0, 20);
    lua_pushinteger(L, static_cast<lua_Integer>(pBase->GetRef()));
    lua_setfield(L, -2, "ref");
    lua_pushstring(L, pBase->Name());
    lua_setfield(L, -2, "name");
    const char *pszClass = ClassName(pBase);
    if (pszClass) {
        lua_pushstring(L, pszClass);
        lua_setfield(L, -2, "class");
    }
    lua_pushinteger(L, static_cast<lua_Integer>(pBase->Parent() ? pBase->Parent()->GetRef() : 0));
    lua_setfield(L, -2, "parent");
    PushPath(L, pBase);
    lua_setfield(L, -2, "path");
    lua_pushnumber(L, vRoot[0]);
    lua_setfield(L, -2, "x");
    lua_pushnumber(L, vRoot[1]);
    lua_setfield(L, -2, "y");
    lua_pushnumber(L, vRoot[2]);
    lua_setfield(L, -2, "z");
    PushVector(L, mRoot, 9);
    lua_setfield(L, -2, "matrix");
    PushVector(L, pBase->Pos(), 3);
    lua_setfield(L, -2, "local_pos");
    PushVector(L, pBase->Mat(), 9);
    lua_setfield(L, -2, "local_matrix");
    lua_createtable(L, 0, 2);
    PushVector(L, vMin, 3);
    lua_setfield(L, -2, "min");
    PushVector(L, vMax, 3);
    lua_setfield(L, -2, "max");
    lua_setfield(L, -2, "bounds");
    lua_pushnumber(L, pBase->Radius());
    lua_setfield(L, -2, "radius");
    lua_pushboolean(L, pBase->IsHidden() ? 1 : 0);
    lua_setfield(L, -2, "hidden");
    lua_pushboolean(L, pBase->IsActive() ? 1 : 0);
    lua_setfield(L, -2, "active");
    lua_pushboolean(L, (lControl & BASEGEOM_Dynamic) ? 1 : 0);
    lua_setfield(L, -2, "dynamic");
    lua_pushboolean(L, (lControl & BASEGEOM_StaticLevelGeom) ? 1 : 0);
    lua_setfield(L, -2, "static");
    lua_pushinteger(L, static_cast<lua_Integer>(lControl & BASEGEOM_ColiBits));
    lua_setfield(L, -2, "collision");
    lua_pushboolean(L, pBase->m_pExtraGeom ? 1 : 0);
    lua_setfield(L, -2, "has_object");
    ZGROUP *pGroup = GroupOf(pBase);
    lua_pushboolean(L, pGroup ? 1 : 0);
    lua_setfield(L, -2, "group");
    return 1;
}

static int LuaWorldRoot(lua_State *L)
{
    ZBaseGeom *pRoot = SceneRoot();
    if (!pRoot) {
        lua_pushnil(L);
        return 1;
    }
    lua_pushinteger(L, static_cast<lua_Integer>(pRoot->GetRef()));
    return 1;
}

static int LuaWorldChildren(lua_State *L)
{
    ZBaseGeom *pBase = luaL_optinteger(L, 1, 0) == 0 ? SceneRoot() : ArgBaseGeom(L, 1);
    if (!pBase) {
        lua_pushnil(L);
        return 1;
    }
    lua_newtable(L);
    ZGROUP *pGroup = GroupOf(pBase);
    if (!pGroup)
        return 1;
    lua_Integer lIndex = 1;
    for (ZBaseGeom *pChild = pGroup->m_pGroupFirst; pChild; pChild = pChild->Next()) {
        lua_pushinteger(L, static_cast<lua_Integer>(pChild->GetRef()));
        lua_rawseti(L, -2, lIndex++);
    }
    return 1;
}

static int LuaWorldScenePath(lua_State *L)
{
    ZBaseGeom *pBase = ArgBaseGeom(L, 1);
    if (!pBase) {
        lua_pushnil(L);
        return 1;
    }
    PushPath(L, pBase);
    return 1;
}

static const SModProperty *FindProperty(const RTP::cNode *pNode)
{
    for (int32 i = 0; i < g_lModPropertyCount; i++) {
        if (g_aModProperties[i].pNode == pNode)
            return &g_aModProperties[i];
    }
    return 0;
}

static ZSerializableBase &SerializableOf(ZGEOM *pGeom)
{
    RTP::cBase &Base = *pGeom;
    return Base;
}

template <class T>
static typename RTP::ZPropertyStorage<T>::Type &DataField(ZGEOM *pGeom, const SModProperty *pProp)
{
    const RTP::ZDataProperty<T> *pData = reinterpret_cast<const RTP::ZDataProperty<T> *>(pProp->pNode);
    return SerializableOf(pGeom).*(pData->m_Offset);
}

template <class T>
static T *DataArray(ZGEOM *pGeom, const SModProperty *pProp)
{
    const RTP::ZDataProperty<T[1]> *pData = reinterpret_cast<const RTP::ZDataProperty<T[1]> *>(pProp->pNode);
    return &(SerializableOf(pGeom).*(pData->m_Offset))[0];
}

static REF *GeomRefArray(ZGEOM *pGeom, const SModProperty *pProp)
{
    const RTP::ZDataProperty<ZGEOMREF[1]> *pData = reinterpret_cast<const RTP::ZDataProperty<ZGEOMREF[1]> *>(pProp->pNode);
    return &(SerializableOf(pGeom).*(pData->m_Offset))[0];
}

template <class T>
static const RTP::ZVirtualProperty<T> *VirtualOf(const SModProperty *pProp)
{
    return reinterpret_cast<const RTP::ZVirtualProperty<T> *>(pProp->pNode);
}

static const RTP::ZEnumProperty *EnumOf(const SModProperty *pProp)
{
    return reinterpret_cast<const RTP::ZEnumProperty *>(pProp->pNode);
}

static int64 EnumRead(ZGEOM *pGeom, const SModProperty *pProp)
{
    const RTP::ZEnumProperty *pEnum = EnumOf(pProp);
    RTP::EnumValue &Value = SerializableOf(pGeom).*(pEnum->m_Offset);
    const uint32 lSize = pEnum->m_Info ? pEnum->m_Info->GetSize() : 4;
    if (lSize == 1)
        return Value.Data_1;
    if (lSize == 2)
        return Value.Data_2;
    return Value.Data_4;
}

static void PushRef(lua_State *L, REF rRef)
{
    lua_pushinteger(L, static_cast<lua_Integer>(rRef));
}

static bool IsLiveGeom(const ZGEOM *pTarget)
{
    if (!pTarget || !g_pEngineData || !g_pEngineData->m_pRoot)
        return false;
    for (const ZBaseGeom *pBase = g_pEngineData->m_pRoot->m_pBaseGeom; pBase; g_pEngineData->m_pRoot->RecurGetNext(&pBase)) {
        if (pBase->m_pExtraGeom == pTarget)
            return true;
    }
    return false;
}

static void PushGeomPointer(lua_State *L, ZGEOM *pTarget)
{
    lua_pushinteger(L, static_cast<lua_Integer>(IsLiveGeom(pTarget) ? pTarget->GetRef() : 0));
}

static void PushRefTab(lua_State *L, const REFTAB &Tab)
{
    const int32 lCount = Tab.Count();
    lua_createtable(L, lCount > 0 ? lCount : 0, 0);
    for (int32 i = 0; i < lCount; i++) {
        PushRef(L, Tab.GetRefNr(i));
        lua_rawseti(L, -2, i + 1);
    }
}

static void PushRefArray(lua_State *L, const REF *pRefs, int32 lCount)
{
    lua_createtable(L, lCount, 0);
    for (int32 i = 0; i < lCount; i++) {
        PushRef(L, pRefs[i]);
        lua_rawseti(L, -2, i + 1);
    }
}

static void PushIntArray(lua_State *L, const int32 *pValues, int32 lCount)
{
    lua_createtable(L, lCount, 0);
    for (int32 i = 0; i < lCount; i++) {
        lua_pushinteger(L, pValues[i]);
        lua_rawseti(L, -2, i + 1);
    }
}

static void PushUintArray(lua_State *L, const uint32 *pValues, int32 lCount)
{
    lua_createtable(L, lCount, 0);
    for (int32 i = 0; i < lCount; i++) {
        lua_pushinteger(L, static_cast<lua_Integer>(pValues[i]));
        lua_rawseti(L, -2, i + 1);
    }
}

static void PushEnum(lua_State *L, ZGEOM *pGeom, const SModProperty *pProp)
{
    const int64 lValue = EnumRead(pGeom, pProp);
    const ZEnumInfo *pInfo = EnumOf(pProp)->m_Info;
    const char *pszName = pInfo ? pInfo->FindItem(static_cast<uint32>(lValue)) : 0;
    if (pszName)
        lua_pushstring(L, pszName);
    else
        lua_pushinteger(L, static_cast<lua_Integer>(lValue));
}

static bool PushPropertyValue(lua_State *L, ZGEOM *pGeom, const SModProperty *pProp)
{
    if (pProp->bNoGetter)
        return false;
    ZSerializableBase &Object = SerializableOf(pGeom);
    switch (pProp->eKind) {
    case MOD_PROP_FLOAT:
        lua_pushnumber(L, DataField<float>(pGeom, pProp));
        return true;
    case MOD_PROP_INT:
        lua_pushinteger(L, DataField<int>(pGeom, pProp));
        return true;
    case MOD_PROP_UINT:
        lua_pushinteger(L, static_cast<lua_Integer>(DataField<unsigned int>(pGeom, pProp)));
        return true;
    case MOD_PROP_BOOL:
        lua_pushboolean(L, DataField<bool>(pGeom, pProp) ? 1 : 0);
        return true;
    case MOD_PROP_UINT8:
        lua_pushinteger(L, DataField<unsigned char>(pGeom, pProp));
        return true;
    case MOD_PROP_INT8:
        lua_pushinteger(L, static_cast<signed char>(DataField<char>(pGeom, pProp)));
        return true;
    case MOD_PROP_INT16:
        lua_pushinteger(L, DataField<short>(pGeom, pProp));
        return true;
    case MOD_PROP_UINT16:
        lua_pushinteger(L, DataField<unsigned short>(pGeom, pProp));
        return true;
    case MOD_PROP_COLOR:
        lua_pushinteger(L, static_cast<lua_Integer>(DataField<ZCOLOR>(pGeom, pProp)));
        return true;
    case MOD_PROP_AUDIOREF:
        lua_pushinteger(L, static_cast<lua_Integer>(DataField<ZAUDIOREF>(pGeom, pProp)));
        return true;
    case MOD_PROP_MSG:
        lua_pushinteger(L, DataField<ZMsg>(pGeom, pProp));
        return true;
    case MOD_PROP_TIME:
        lua_pushnumber(L, static_cast<lua_Number>(DataField<TIMETYPE>(pGeom, pProp).secs) / 1024.0);
        return true;
    case MOD_PROP_STRING:
        lua_pushstring(L, DataField<ZRTString>(pGeom, pProp).GetString());
        return true;
    case MOD_PROP_FILENAME:
        lua_pushstring(L, DataField<ZFILENAME>(pGeom, pProp).GetString());
        return true;
    case MOD_PROP_GEOMREF:
        PushRef(L, DataField<ZGEOMREF>(pGeom, pProp));
        return true;
    case MOD_PROP_REFTAB:
        PushRefTab(L, DataField<REFTAB>(pGeom, pProp));
        return true;
    case MOD_PROP_REFTAB32:
        PushRefTab(L, DataField<REFTAB32>(pGeom, pProp));
        return true;
    case MOD_PROP_PTR_GEOM:
        PushGeomPointer(L, DataField<ZGEOM *>(pGeom, pProp));
        return true;
    case MOD_PROP_PTR_GROUP:
        PushGeomPointer(L, DataField<ZGROUP *>(pGeom, pProp));
        return true;
    case MOD_PROP_PTR_ACTOR:
        PushGeomPointer(L, DataField<ZHM3Actor *>(pGeom, pProp));
        return true;
    case MOD_PROP_PTR_ROOM:
        PushGeomPointer(L, DataField<ZROOM *>(pGeom, pProp));
        return true;
    case MOD_PROP_PTR_ITEM:
        PushGeomPointer(L, DataField<ZItem *>(pGeom, pProp));
        return true;
    case MOD_PROP_PTR_WEAPON:
        PushGeomPointer(L, DataField<ZHM3ItemWeapon *>(pGeom, pProp));
        return true;
    case MOD_PROP_FLOATS:
        PushVector(L, DataArray<float>(pGeom, pProp), pProp->lCount);
        return true;
    case MOD_PROP_INTS:
        PushIntArray(L, DataArray<int>(pGeom, pProp), pProp->lCount);
        return true;
    case MOD_PROP_UINTS:
        PushUintArray(L, DataArray<unsigned int>(pGeom, pProp), pProp->lCount);
        return true;
    case MOD_PROP_GEOMREFS:
        PushRefArray(L, GeomRefArray(pGeom, pProp), pProp->lCount);
        return true;
    case MOD_PROP_ENUM:
        PushEnum(L, pGeom, pProp);
        return true;
    case MOD_PROP_VBOOL: {
        bool bValue = false;
        (Object.*(VirtualOf<bool>(pProp)->m_Get))(bValue);
        lua_pushboolean(L, bValue ? 1 : 0);
        return true;
    }
    case MOD_PROP_VFLOAT: {
        float fValue = 0.0f;
        (Object.*(VirtualOf<float>(pProp)->m_Get))(fValue);
        lua_pushnumber(L, fValue);
        return true;
    }
    case MOD_PROP_VINT: {
        int lValue = 0;
        (Object.*(VirtualOf<int>(pProp)->m_Get))(lValue);
        lua_pushinteger(L, lValue);
        return true;
    }
    case MOD_PROP_VUINT: {
        unsigned int lValue = 0;
        (Object.*(VirtualOf<unsigned int>(pProp)->m_Get))(lValue);
        lua_pushinteger(L, static_cast<lua_Integer>(lValue));
        return true;
    }
    case MOD_PROP_VCOLOR: {
        uint32 lValue = 0;
        (Object.*(VirtualOf<ZCOLOR>(pProp)->m_Get))(lValue);
        lua_pushinteger(L, static_cast<lua_Integer>(lValue));
        return true;
    }
    case MOD_PROP_VGEOMREF: {
        REF rValue = 0;
        (Object.*(VirtualOf<ZGEOMREF>(pProp)->m_Get))(rValue);
        PushRef(L, rValue);
        return true;
    }
    case MOD_PROP_VFLOAT3: {
        float vValue[3] = { 0, 0, 0 };
        (Object.*(VirtualOf<float[3]>(pProp)->m_Get))(vValue);
        PushVector(L, vValue, 3);
        return true;
    }
    case MOD_PROP_VFLOAT4: {
        float vValue[4] = { 0, 0, 0, 0 };
        (Object.*(VirtualOf<float[4]>(pProp)->m_Get))(vValue);
        PushVector(L, vValue, 4);
        return true;
    }
    case MOD_PROP_VFLOAT9: {
        float vValue[9] = { 1, 0, 0, 0, 1, 0, 0, 0, 1 };
        (Object.*(VirtualOf<float[9]>(pProp)->m_Get))(vValue);
        PushVector(L, vValue, 9);
        return true;
    }
    case MOD_PROP_VSTRING: {
        ZRTString sValue;
        (Object.*(VirtualOf<ZRTString>(pProp)->m_Get))(sValue);
        lua_pushstring(L, sValue.GetString());
        return true;
    }
    }
    return false;
}

static bool Writable(const SModProperty *pProp)
{
    if (pProp->bNoSetter)
        return false;
    switch (pProp->eKind) {
    case MOD_PROP_FLOAT:
    case MOD_PROP_INT:
    case MOD_PROP_UINT:
    case MOD_PROP_BOOL:
    case MOD_PROP_UINT8:
    case MOD_PROP_INT8:
    case MOD_PROP_INT16:
    case MOD_PROP_UINT16:
    case MOD_PROP_COLOR:
    case MOD_PROP_TIME:
    case MOD_PROP_STRING:
    case MOD_PROP_GEOMREF:
    case MOD_PROP_FLOATS:
    case MOD_PROP_INTS:
    case MOD_PROP_UINTS:
    case MOD_PROP_GEOMREFS:
    case MOD_PROP_ENUM:
    case MOD_PROP_VBOOL:
    case MOD_PROP_VFLOAT:
    case MOD_PROP_VCOLOR:
    case MOD_PROP_VFLOAT3:
    case MOD_PROP_VFLOAT4:
    case MOD_PROP_VFLOAT9:
        return true;
    }
    return false;
}

static const char *ReadInteger(lua_State *L, int lArg, int64 lMin, int64 lMax, int64 *pValue)
{
    if (!lua_isinteger(L, lArg))
        return "an integer is expected";
    const int64 lValue = lua_tointeger(L, lArg);
    if (lValue < lMin || lValue > lMax)
        return "the value is out of range for this property";
    *pValue = lValue;
    return 0;
}

static const char *ReadNumber(lua_State *L, int lArg, float *pValue)
{
    if (lua_type(L, lArg) != LUA_TNUMBER || !ModIsFinite(lua_tonumber(L, lArg)))
        return "a finite number is expected";
    *pValue = static_cast<float>(lua_tonumber(L, lArg));
    return 0;
}

static const char *ReadFloats(lua_State *L, int lArg, float *pValues, int32 lCount)
{
    if (!lua_istable(L, lArg) || static_cast<int32>(lua_rawlen(L, lArg)) != lCount)
        return "a table of numbers of the property's length is expected";
    for (int32 i = 0; i < lCount; i++) {
        lua_rawgeti(L, lArg, i + 1);
        const bool bOk = lua_type(L, -1) == LUA_TNUMBER && ModIsFinite(lua_tonumber(L, -1));
        pValues[i] = static_cast<float>(lua_tonumber(L, -1));
        lua_pop(L, 1);
        if (!bOk)
            return "a table of finite numbers is expected";
    }
    return 0;
}

static const char *ReadIntegers(lua_State *L, int lArg, int64 *pValues, int32 lCount, int64 lMin, int64 lMax)
{
    if (!lua_istable(L, lArg) || static_cast<int32>(lua_rawlen(L, lArg)) != lCount)
        return "a table of integers of the property's length is expected";
    for (int32 i = 0; i < lCount; i++) {
        lua_rawgeti(L, lArg, i + 1);
        const bool bOk = lua_isinteger(L, -1) && lua_tointeger(L, -1) >= lMin && lua_tointeger(L, -1) <= lMax;
        pValues[i] = lua_tointeger(L, -1);
        lua_pop(L, 1);
        if (!bOk)
            return "a table of integers in range is expected";
    }
    return 0;
}

static const char *CheckRefFits(REF rOld, int64 lNew)
{
    if (lNew == 0)
        return 0;
    ZBaseGeom *pNew = ModRefToBaseGeom(lNew);
    if (!pNew)
        return "the ref does not name an object in the scene";
    ZBaseGeom *pOld = rOld ? ModRefToBaseGeom(static_cast<lua_Integer>(rOld)) : 0;
    if (!pOld)
        return "the property holds no object, so the kind of object it takes is unknown";
    if (!pOld->m_pExtraGeom)
        return pNew->m_pExtraGeom ? "the property holds an object of another kind" : 0;
    if (!pNew->m_pExtraGeom)
        return "the property holds an object of another kind";
    ZGEOMCLASSINFO *pOldClass = pOld->m_pExtraGeom->GetOldClassInfo();
    ZGEOMCLASSINFO *pNewClass = pNew->m_pExtraGeom->GetOldClassInfo();
    if (pOldClass && pNewClass && pOldClass != pNewClass && !pNewClass->IsDerivedFrom(pOldClass))
        return "the property holds an object of another kind";
    return 0;
}

static const char *ReadRef(lua_State *L, int lArg, REF rOld, REF *pValue)
{
    if (!lua_isinteger(L, lArg))
        return "a ref is expected";
    const int64 lNew = lua_tointeger(L, lArg);
    const char *pszError = CheckRefFits(rOld, lNew);
    if (!pszError)
        *pValue = static_cast<REF>(lNew);
    return pszError;
}

static const char *SetInteger(lua_State *L, ZGEOM *pGeom, const SModProperty *pProp, int lArg)
{
    int64 lValue = 0;
    const char *pszError = 0;
    switch (pProp->eKind) {
    case MOD_PROP_INT:
        pszError = ReadInteger(L, lArg, SDL_MIN_SINT32, SDL_MAX_SINT32, &lValue);
        if (!pszError)
            DataField<int>(pGeom, pProp) = static_cast<int>(lValue);
        return pszError;
    case MOD_PROP_UINT:
        pszError = ReadInteger(L, lArg, 0, SDL_MAX_UINT32, &lValue);
        if (!pszError)
            DataField<unsigned int>(pGeom, pProp) = static_cast<unsigned int>(lValue);
        return pszError;
    case MOD_PROP_COLOR:
        pszError = ReadInteger(L, lArg, 0, SDL_MAX_UINT32, &lValue);
        if (!pszError)
            DataField<ZCOLOR>(pGeom, pProp) = static_cast<uint32>(lValue);
        return pszError;
    case MOD_PROP_UINT8:
        pszError = ReadInteger(L, lArg, 0, 255, &lValue);
        if (!pszError)
            DataField<unsigned char>(pGeom, pProp) = static_cast<unsigned char>(lValue);
        return pszError;
    case MOD_PROP_INT8:
        pszError = ReadInteger(L, lArg, -128, 127, &lValue);
        if (!pszError)
            DataField<char>(pGeom, pProp) = static_cast<char>(lValue);
        return pszError;
    case MOD_PROP_INT16:
        pszError = ReadInteger(L, lArg, SDL_MIN_SINT16, SDL_MAX_SINT16, &lValue);
        if (!pszError)
            DataField<short>(pGeom, pProp) = static_cast<short>(lValue);
        return pszError;
    case MOD_PROP_UINT16:
        pszError = ReadInteger(L, lArg, 0, SDL_MAX_UINT16, &lValue);
        if (!pszError)
            DataField<unsigned short>(pGeom, pProp) = static_cast<unsigned short>(lValue);
        return pszError;
    }
    return "the property cannot be set";
}

static const char *SetArray(lua_State *L, ZGEOM *pGeom, const SModProperty *pProp, int lArg)
{
    const int32 lCount = pProp->lCount;
    if (pProp->eKind == MOD_PROP_FLOATS) {
        float aValues[256];
        const char *pszError = ReadFloats(L, lArg, aValues, lCount);
        if (!pszError)
            SDL_memcpy(DataArray<float>(pGeom, pProp), aValues, sizeof(float) * lCount);
        return pszError;
    }
    int64 aValues[256];
    if (pProp->eKind == MOD_PROP_INTS) {
        const char *pszError = ReadIntegers(L, lArg, aValues, lCount, SDL_MIN_SINT32, SDL_MAX_SINT32);
        int *pTarget = DataArray<int>(pGeom, pProp);
        for (int32 i = 0; !pszError && i < lCount; i++)
            pTarget[i] = static_cast<int>(aValues[i]);
        return pszError;
    }
    if (pProp->eKind == MOD_PROP_UINTS) {
        const char *pszError = ReadIntegers(L, lArg, aValues, lCount, 0, SDL_MAX_UINT32);
        unsigned int *pTarget = DataArray<unsigned int>(pGeom, pProp);
        for (int32 i = 0; !pszError && i < lCount; i++)
            pTarget[i] = static_cast<unsigned int>(aValues[i]);
        return pszError;
    }
    const char *pszError = ReadIntegers(L, lArg, aValues, lCount, 0, 0xffffffffll);
    REF *pTarget = GeomRefArray(pGeom, pProp);
    for (int32 i = 0; !pszError && i < lCount; i++)
        pszError = CheckRefFits(pTarget[i], aValues[i]);
    for (int32 i = 0; !pszError && i < lCount; i++)
        pTarget[i] = static_cast<REF>(aValues[i]);
    return pszError;
}

static const char *SetEnum(lua_State *L, ZGEOM *pGeom, const SModProperty *pProp, int lArg)
{
    const RTP::ZEnumProperty *pEnum = EnumOf(pProp);
    const ZEnumInfo *pInfo = pEnum->m_Info;
    if (!pInfo)
        return "the property cannot be set";
    const uint32 lMissing = 0x7fffffff;
    uint32 lValue = lMissing;
    if (lua_type(L, lArg) == LUA_TSTRING)
        lValue = pInfo->FindItem(lua_tostring(L, lArg), lMissing);
    else if (lua_isinteger(L, lArg) && pInfo->FindItem(static_cast<uint32>(lua_tointeger(L, lArg))))
        lValue = static_cast<uint32>(lua_tointeger(L, lArg));
    if (lValue == lMissing)
        return "the value is not one of the enum's names or values";
    RTP::EnumValue &Value = SerializableOf(pGeom).*(pEnum->m_Offset);
    if (pInfo->GetSize() == 1)
        Value.Data_1 = static_cast<char>(lValue);
    else if (pInfo->GetSize() == 2)
        Value.Data_2 = static_cast<int16>(lValue);
    else
        Value.Data_4 = static_cast<int32>(lValue);
    return 0;
}

static const char *SetVirtual(lua_State *L, ZGEOM *pGeom, const SModProperty *pProp, int lArg)
{
    ZSerializableBase &Object = SerializableOf(pGeom);
    int64 lValue = 0;
    float vValues[9];
    const char *pszError = 0;
    switch (pProp->eKind) {
    case MOD_PROP_VBOOL: {
        if (!lua_isboolean(L, lArg))
            return "a boolean is expected";
        const bool bValue = lua_toboolean(L, lArg) != 0;
        (Object.*(VirtualOf<bool>(pProp)->m_Set))(bValue);
        return 0;
    }
    case MOD_PROP_VFLOAT:
        pszError = ReadNumber(L, lArg, vValues);
        if (!pszError)
            (Object.*(VirtualOf<float>(pProp)->m_Set))(vValues[0]);
        return pszError;
    case MOD_PROP_VCOLOR: {
        pszError = ReadInteger(L, lArg, 0, SDL_MAX_UINT32, &lValue);
        const uint32 lColor = static_cast<uint32>(lValue);
        if (!pszError)
            (Object.*(VirtualOf<ZCOLOR>(pProp)->m_Set))(lColor);
        return pszError;
    }
    case MOD_PROP_VFLOAT3: {
        float vValue[3];
        pszError = ReadFloats(L, lArg, vValue, 3);
        if (!pszError)
            (Object.*(VirtualOf<float[3]>(pProp)->m_Set))(vValue);
        return pszError;
    }
    case MOD_PROP_VFLOAT4: {
        float vValue[4];
        pszError = ReadFloats(L, lArg, vValue, 4);
        if (!pszError)
            (Object.*(VirtualOf<float[4]>(pProp)->m_Set))(vValue);
        return pszError;
    }
    case MOD_PROP_VFLOAT9: {
        float vValue[9];
        pszError = ReadFloats(L, lArg, vValue, 9);
        if (!pszError)
            (Object.*(VirtualOf<float[9]>(pProp)->m_Set))(vValue);
        return pszError;
    }
    }
    return "the property cannot be set";
}

static const char *SetPropertyValue(lua_State *L, ZGEOM *pGeom, const SModProperty *pProp, int lArg)
{
    float fValue = 0.0f;
    const char *pszError = 0;
    switch (pProp->eKind) {
    case MOD_PROP_FLOAT:
        pszError = ReadNumber(L, lArg, &fValue);
        if (!pszError)
            DataField<float>(pGeom, pProp) = fValue;
        return pszError;
    case MOD_PROP_BOOL:
        if (!lua_isboolean(L, lArg))
            return "a boolean is expected";
        DataField<bool>(pGeom, pProp) = lua_toboolean(L, lArg) != 0;
        return 0;
    case MOD_PROP_TIME:
        pszError = ReadNumber(L, lArg, &fValue);
        if (!pszError && (fValue > 2000000.0f || fValue < -2000000.0f))
            pszError = "the time is out of range";
        if (!pszError)
            DataField<TIMETYPE>(pGeom, pProp).secs = static_cast<int32>(fValue * 1024.0f);
        return pszError;
    case MOD_PROP_STRING:
        if (lua_type(L, lArg) != LUA_TSTRING)
            return "a string is expected";
        DataField<ZRTString>(pGeom, pProp) = lua_tostring(L, lArg);
        return 0;
    case MOD_PROP_GEOMREF: {
        REF &rTarget = DataField<ZGEOMREF>(pGeom, pProp);
        REF rValue = 0;
        pszError = ReadRef(L, lArg, rTarget, &rValue);
        if (!pszError)
            rTarget = rValue;
        return pszError;
    }
    case MOD_PROP_FLOATS:
    case MOD_PROP_INTS:
    case MOD_PROP_UINTS:
    case MOD_PROP_GEOMREFS:
        return SetArray(L, pGeom, pProp, lArg);
    case MOD_PROP_ENUM:
        return SetEnum(L, pGeom, pProp, lArg);
    case MOD_PROP_VBOOL:
    case MOD_PROP_VFLOAT:
    case MOD_PROP_VCOLOR:
    case MOD_PROP_VFLOAT3:
    case MOD_PROP_VFLOAT4:
    case MOD_PROP_VFLOAT9:
        return SetVirtual(L, pGeom, pProp, lArg);
    }
    return SetInteger(L, pGeom, pProp, lArg);
}

static ZGEOM *ArgObject(lua_State *L, int lArg)
{
    ZBaseGeom *pBase = ArgBaseGeom(L, lArg);
    return pBase ? pBase->m_pExtraGeom : 0;
}

static const SModProperty *FindNamedProperty(ZGEOM *pGeom, const char *pszName)
{
    for (const ZPropertyInfo *pInfo = &pGeom->GetProperties(); pInfo; pInfo = pInfo->Super) {
        for (const RTP::cNode *pNode = pInfo->First; pNode; pNode = pNode->m_Next) {
            const SModProperty *pProp = FindProperty(pNode);
            if (pProp && SDL_strcasecmp(pProp->pszName, pszName) == 0)
                return pProp;
        }
    }
    return 0;
}

static int LuaWorldProps(lua_State *L)
{
    ZGEOM *pGeom = ArgObject(L, 1);
    if (!pGeom) {
        lua_pushnil(L);
        return 1;
    }
    lua_newtable(L);
    lua_Integer lIndex = 1;
    for (const ZPropertyInfo *pInfo = &pGeom->GetProperties(); pInfo; pInfo = pInfo->Super) {
        for (const RTP::cNode *pNode = pInfo->First; pNode; pNode = pNode->m_Next) {
            const SModProperty *pProp = FindProperty(pNode);
            if (!pProp)
                continue;
            lua_createtable(L, 0, 5);
            lua_pushstring(L, pProp->pszName);
            lua_setfield(L, -2, "name");
            lua_pushstring(L, pProp->pszClass);
            lua_setfield(L, -2, "class");
            lua_pushstring(L, pProp->pszType);
            lua_setfield(L, -2, "type");
            lua_pushboolean(L, Writable(pProp) ? 1 : 0);
            lua_setfield(L, -2, "writable");
            if (PushPropertyValue(L, pGeom, pProp))
                lua_setfield(L, -2, "value");
            lua_rawseti(L, -2, lIndex++);
        }
    }
    return 1;
}

static int LuaWorldGetProp(lua_State *L)
{
    ZGEOM *pGeom = ArgObject(L, 1);
    const char *pszName = luaL_checkstring(L, 2);
    const SModProperty *pProp = pGeom ? FindNamedProperty(pGeom, pszName) : 0;
    if (!pProp) {
        lua_pushnil(L);
        lua_pushstring(L, pGeom ? "the object has no property with that name" : "no such object");
        return 2;
    }
    if (!PushPropertyValue(L, pGeom, pProp)) {
        lua_pushnil(L);
        lua_pushstring(L, pProp->bNoGetter ? "the game has no way to read the property" : "a property of that type cannot be read");
        return 2;
    }
    return 1;
}

static int LuaWorldSetProp(lua_State *L)
{
    ZGEOM *pGeom = ArgObject(L, 1);
    const char *pszName = luaL_checkstring(L, 2);
    luaL_checkany(L, 3);
    const SModProperty *pProp = pGeom ? FindNamedProperty(pGeom, pszName) : 0;
    const char *pszError = pGeom ? (pProp ? 0 : "the object has no property with that name") : "no such object";
    if (pProp && !Writable(pProp))
        pszError = "the property cannot be set";
    if (!pszError)
        pszError = SetPropertyValue(L, pGeom, pProp, 3);
    lua_pushboolean(L, pszError ? 0 : 1);
    if (!pszError)
        return 1;
    lua_pushstring(L, pszError);
    return 2;
}

static const luaL_Reg s_aObmObjectFunctions[] = {
    { "object", LuaWorldObject },
    { "root", LuaWorldRoot },
    { "children", LuaWorldChildren },
    { "scene_path", LuaWorldScenePath },
    { "props", LuaWorldProps },
    { "get_prop", LuaWorldGetProp },
    { "set_prop", LuaWorldSetProp },
    { 0, 0 }
};

void ModLuaRegisterObject(lua_State *L)
{
    ModLuaAddNamespace(L, "world", s_aObmObjectFunctions);
}
