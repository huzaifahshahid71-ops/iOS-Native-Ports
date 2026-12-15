#ifndef OPENBLOOD_INCLUDE_ENGINE_ENGINEDATA_MATERIALDESCRIPTIONDB_H
#define OPENBLOOD_INCLUDE_ENGINE_ENGINEDATA_MATERIALDESCRIPTIONDB_H

#include "engine/system/zassert.h"
#include "openblood/engine_types.h"

enum EHardTypedef_TEnumID {};
template <class T, class Tag> class ZTypedef;
typedef ZTypedef<int, EHardTypedef_TEnumID> TEnumID;

enum EHardTypedef_TScenePropertyID {};

template <class T, class Tag> class ZTypedef {
public:
    ZTypedef(const T &value) : m_Value(value) {}
    void operator=(T value) { m_Value = value; }
    T &Value() { return m_Value; }
private:
    T m_Value;
};

typedef ZTypedef<int, EHardTypedef_TScenePropertyID> TScenePropertyID;

enum EHardTypedef_TAudioPropertyID {};
typedef ZTypedef<int, EHardTypedef_TAudioPropertyID> TAudioPropertyID;

enum EHardTypedef_TMaterialDescID {};
typedef ZTypedef<int, EHardTypedef_TMaterialDescID> TMaterialDescID;

enum EHardTypedef_TFloatPropertyID {};
typedef ZTypedef<int, EHardTypedef_TFloatPropertyID> TFloatPropertyID;

namespace BS_Runtime {
template <class T> struct ZArray;
struct SMaterialDef;
struct SPropertyDef;
struct SEnumDef;
class ZStringDB;
class ZStream {
public:
    const unsigned char *Get(int index) const { return m_Data + index; }
    const unsigned char m_Data[0];
};

template <class T> struct ZReference {
    const T &GetObject(const unsigned char *basepointer) const {
        return *reinterpret_cast<const T *>(basepointer + Offset);
    }
    int Offset;
};

struct ZString {
    const char *GetCStr(const unsigned char *baseptr, const ZStringDB *strdb) const;
    int ID;
};

template <class T> struct ZArray {
    int GetSize() const { return m_Size; }
    const T *begin() const { return m_Data; }
    const T *end() const { return m_Data + m_Size; }
    const T &operator[](int index) const { return m_Data[index]; }
    int m_Size;
    const T m_Data[0];
};

struct SMaterialDef {
    ZString m_Name;
    int m_ID;
};

enum EPropertyType {
    PT_Bool = 0,
    PT_Int = 1,
    PT_Float = 2,
    PT_String = 3,
    PT_ResID_Scene = 4,
    PT_ResID_Audio = 5,
    PT_SIZE = 6
};

struct SPropertyDef {
    ZString m_Name;
    int m_Type;
    int m_Offset;
    int m_EnumIndex;
};

struct SEnumValueDef {
    ZString m_Name;
    int m_Index;
};

struct SEnumDef {
    ZString m_Name;
    ZReference<ZArray<SEnumValueDef> > m_Values;
};

struct SRoot {
    ZReference<ZArray<SMaterialDef> > m_MaterialDefinition;
    ZReference<ZArray<SPropertyDef> > m_PropertyDefinition;
    ZReference<ZArray<SEnumDef> > m_EnumDefinition;
    int m_MaterialSize;
    ZReference<ZStringDB> m_StringDB;
    ZReference<ZStream> m_MaterialData;
};

struct ZMaterialDescriptionDBLayoutCheck;

class ZMaterialDescriptionDB {
    friend struct ZMaterialDescriptionDBLayoutCheck;
public:
    void Init(unsigned char *bytestream);
    void RemapGeoms(unsigned int *pRemaps);
    TMaterialDescID GetMaterialDescriptionId(const char *name) const;
    TEnumID GetEnumId(const char *enumname, const char *enumvalue) const;
    static ZMaterialDescriptionDB &Instance() { return *m_Instance; }
    static void Create(unsigned char *bytestream, const uint32 &offset) {
        new ZMaterialDescriptionDB;
        m_Instance->Init(bytestream + offset);
    }
    static void Destroy() {
        delete m_Instance;
        m_Instance = 0;
    }
    TAudioPropertyID GetAudioPropertyId(const char *name) const {
        return GetPropertyId(name);
    }
    TFloatPropertyID GetFloatPropertyId(const char *name) const {
        return GetPropertyId(name);
    }
    TScenePropertyID GetScenePropertyId(const char *name) const {
        return GetPropertyId(name);
    }
    template <class T> T &GetProperty(EPropertyType type, int materialid, int propertyid, int enumid) const {
        ZASSERT(materialid > 0);
        ZASSERT(propertyid >= 0);
        ZASSERT((*m_PropertyDefinition)[propertyid].m_Type == type);
        return *reinterpret_cast<T *>(const_cast<unsigned char *>(GetProperty_(materialid, propertyid, enumid)));
    }
    template <class T> T &GetProperty(EPropertyType type, int materialid, int propertyid) const {
        ZASSERT(materialid > 0);
        ZASSERT(propertyid >= 0);
        ZASSERT((*m_PropertyDefinition)[propertyid].m_Type == type);
        return *reinterpret_cast<T *>(const_cast<unsigned char *>(GetProperty_(materialid, propertyid)));
    }
    REF GetSceneResourceProperty(TMaterialDescID MaterialDescID, TScenePropertyID PropertyID, TEnumID EnumID) const {
        if (MaterialDescID.Value() == 0)
            return 0;
        return GetProperty<REF>(PT_ResID_Scene, MaterialDescID.Value(), PropertyID.Value(), EnumID.Value());
    }
    float GetFloatProperty(TMaterialDescID MaterialDescID, TFloatPropertyID PropertyID, TEnumID EnumID) const {
        return MaterialDescID.Value() ? GetProperty<float>(PT_Float, MaterialDescID.Value(), PropertyID.Value(), EnumID.Value()) : 0.0f;
    }
    REF GetSceneResourceProperty(TMaterialDescID MaterialDescID, TScenePropertyID PropertyID) const {
        return MaterialDescID.Value() ? GetProperty<REF>(PT_ResID_Scene, MaterialDescID.Value(), PropertyID.Value()) : 0;
    }
    REF GetAudioResourceProperty(TMaterialDescID MaterialDescID, TAudioPropertyID PropertyID) const {
        if (MaterialDescID.Value() == 0)
            return 0;
        return GetProperty<REF>(PT_ResID_Audio, MaterialDescID.Value(), PropertyID.Value());
    }
    int32 GetAudioResource(TMaterialDescID MaterialDescID, TAudioPropertyID PropertyID) const {
        return MaterialDescID.Value() ? GetProperty<int32>(PT_ResID_Audio, MaterialDescID.Value(), PropertyID.Value()) : 0;
    }
    int32 GetSceneResource(TMaterialDescID MaterialDescID, TScenePropertyID PropertyID) const {
        return MaterialDescID.Value() ? GetProperty<int32>(PT_ResID_Scene, MaterialDescID.Value(), PropertyID.Value()) : 0;
    }
    int32 GetSceneResource(TMaterialDescID MaterialDescID, TScenePropertyID PropertyID, TEnumID EnumID) const {
        return MaterialDescID.Value() ? GetProperty<int32>(PT_ResID_Scene, MaterialDescID.Value(), PropertyID.Value(), EnumID.Value()) : 0;
    }
private:
    ZMaterialDescriptionDB()
        : m_ByteStream(0), m_MaterialDefinition(0), m_PropertyDefinition(0), m_EnumDefinition(0),
          m_MaterialSize(0), m_StringDB(0), m_MaterialData(0) {
        m_Instance = this;
    }
    static ZMaterialDescriptionDB *m_Instance;
    int GetPropertyId(const char *name) const;
    const unsigned char *GetProperty_(int materialid, int property) const {
        const SPropertyDef &definition = (*m_PropertyDefinition)[property];
        if (definition.m_EnumIndex == -1)
            return m_MaterialData->Get(m_MaterialSize * (materialid - 1) + definition.m_Offset);
        return m_MaterialData->Get(m_MaterialSize * (materialid - 1) + definition.m_Offset) + sizeof(int);
    }
    const unsigned char *GetProperty_(int materialid, int property, int enumindex) const {
        const SPropertyDef &definition = (*m_PropertyDefinition)[property];
        if (definition.m_EnumIndex != -1) {
            const unsigned char *data = m_MaterialData->Get(m_MaterialSize * (materialid - 1) + definition.m_Offset);
            return data + sizeof(int) + *reinterpret_cast<const int *>(data) * enumindex;
        }
        return m_MaterialData->Get(m_MaterialSize * (materialid - 1) + definition.m_Offset) + sizeof(int);
    }
    unsigned char *m_ByteStream;
    const ZArray<SMaterialDef> *m_MaterialDefinition;
    const ZArray<SPropertyDef> *m_PropertyDefinition;
    const ZArray<SEnumDef> *m_EnumDefinition;
    int m_MaterialSize;
    const ZStringDB *m_StringDB;
    const ZStream *m_MaterialData;
};
#if defined(OPENBLOOD_TARGET_PS2)
typedef char check_materialroot_size[(sizeof(SRoot) == 0x18) ? 1 : -1];
typedef char check_materialdefinition_size[(sizeof(SMaterialDef) == 8) ? 1 : -1];
typedef char check_propertydefinition_size[(sizeof(SPropertyDef) == 16) ? 1 : -1];
typedef char check_enumdefinition_size[(sizeof(SEnumDef) == 8) ? 1 : -1];
typedef char check_enumvaluedefinition_size[(sizeof(SEnumValueDef) == 8) ? 1 : -1];
typedef char check_materialdescriptiondb_size[(sizeof(ZMaterialDescriptionDB) == 0x1c) ? 1 : -1];
#define OPENBLOOD_MATERIALDB_OFFSET(member) ((unsigned int)&(((ZMaterialDescriptionDB *)0)->member))
struct ZMaterialDescriptionDBLayoutCheck {
    typedef char check_stream[(OPENBLOOD_MATERIALDB_OFFSET(m_ByteStream) == 0) ? 1 : -1];
    typedef char check_materials[(OPENBLOOD_MATERIALDB_OFFSET(m_MaterialDefinition) == 4) ? 1 : -1];
    typedef char check_properties[(OPENBLOOD_MATERIALDB_OFFSET(m_PropertyDefinition) == 8) ? 1 : -1];
    typedef char check_enums[(OPENBLOOD_MATERIALDB_OFFSET(m_EnumDefinition) == 12) ? 1 : -1];
    typedef char check_materialsize[(OPENBLOOD_MATERIALDB_OFFSET(m_MaterialSize) == 16) ? 1 : -1];
    typedef char check_strings[(OPENBLOOD_MATERIALDB_OFFSET(m_StringDB) == 20) ? 1 : -1];
    typedef char check_materialdata[(OPENBLOOD_MATERIALDB_OFFSET(m_MaterialData) == 24) ? 1 : -1];
};
#undef OPENBLOOD_MATERIALDB_OFFSET
#endif

}

#endif
