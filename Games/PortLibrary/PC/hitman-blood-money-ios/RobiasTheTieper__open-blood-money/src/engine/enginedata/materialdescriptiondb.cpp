#include "engine/enginedata/materialdescriptiondb.h"
#include "openblood/crt.h"

BS_Runtime::ZMaterialDescriptionDB *BS_Runtime::ZMaterialDescriptionDB::m_Instance = 0;

// 0x0014ce6c: BS_Runtime::ZMaterialDescriptionDB::Init (76 bytes)
void BS_Runtime::ZMaterialDescriptionDB::Init(unsigned char *bytestream) {
    m_ByteStream = bytestream;
    const SRoot *root = reinterpret_cast<const SRoot *>(bytestream);
    m_MaterialDefinition = &root->m_MaterialDefinition.GetObject(bytestream);
    m_PropertyDefinition = &root->m_PropertyDefinition.GetObject(bytestream);
    m_EnumDefinition = &root->m_EnumDefinition.GetObject(bytestream);
    m_MaterialSize = root->m_MaterialSize;
    m_StringDB = &root->m_StringDB.GetObject(bytestream);
    m_MaterialData = &root->m_MaterialData.GetObject(bytestream);
}

// 0x0014ceb8: BS_Runtime::ZMaterialDescriptionDB::RemapGeoms (492 bytes)
void BS_Runtime::ZMaterialDescriptionDB::RemapGeoms(unsigned int *pRemaps) {
    int materialCount = m_MaterialDefinition->GetSize();
    for (int property = 0; property < m_PropertyDefinition->GetSize(); ++property) {
        const SPropertyDef &definition = (*m_PropertyDefinition)[property];
        if (definition.m_Type == PT_ResID_Scene) {
            if (definition.m_EnumIndex == -1) {
                for (int material = 0; material < materialCount; ++material) {
                    int materialid = (*m_MaterialDefinition)[material].m_ID;
                    unsigned int *scene = reinterpret_cast<unsigned int *>(const_cast<unsigned char *>(GetProperty_(materialid, property)));
                    if (*scene == static_cast<unsigned int>(-1))
                        *scene = 0;
                    else
                        *scene = pRemaps[*scene - 1];
                }
            } else {
                int valueCount = (*m_EnumDefinition)[definition.m_EnumIndex].m_Values.GetObject(m_ByteStream).GetSize();
                for (int material = 0; material < materialCount; ++material) {
                    for (int value = 0; value < valueCount; ++value) {
                        int materialid = (*m_MaterialDefinition)[material].m_ID;
                        unsigned int *scene = reinterpret_cast<unsigned int *>(const_cast<unsigned char *>(GetProperty_(materialid, property, value)));
                        if (*scene == static_cast<unsigned int>(-1))
                            *scene = 0;
                        else
                            *scene = pRemaps[*scene - 1];
                    }
                }
            }
        }
    }
}

// 0x0014d0a4: BS_Runtime::ZMaterialDescriptionDB::GetMaterialDescriptionId (164 bytes)
TMaterialDescID BS_Runtime::ZMaterialDescriptionDB::GetMaterialDescriptionId(const char *name) const {
    for (const SMaterialDef *material = m_MaterialDefinition->begin(); material != m_MaterialDefinition->end(); ++material) {
        ZString materialName = material->m_Name;
        if (strcmp(materialName.GetCStr(m_ByteStream, m_StringDB), name) == 0)
            return material->m_ID;
    }
    return -1;
}

// 0x0014d148: BS_Runtime::ZMaterialDescriptionDB::GetPropertyId (152 bytes)
int BS_Runtime::ZMaterialDescriptionDB::GetPropertyId(const char *name) const {
    for (int property = 0; property < m_PropertyDefinition->GetSize(); ++property) {
        ZString propertyName = (*m_PropertyDefinition)[property].m_Name;
        if (strcmp(propertyName.GetCStr(m_ByteStream, m_StringDB), name) == 0)
            return property;
    }
    return -1;
}

// 0x0014d1e0: BS_Runtime::ZMaterialDescriptionDB::GetEnumId (272 bytes)
TEnumID BS_Runtime::ZMaterialDescriptionDB::GetEnumId(const char *enumname, const char *enumvalue) const {
    for (const SEnumDef *definition = m_EnumDefinition->begin(); definition != m_EnumDefinition->end(); ++definition) {
        ZString enumName = definition->m_Name;
        if (strcmp(enumName.GetCStr(m_ByteStream, m_StringDB), enumname) == 0) {
            const ZArray<SEnumValueDef> *values = &definition->m_Values.GetObject(m_ByteStream);
            for (const SEnumValueDef *value = values->begin(); value != values->end(); ++value) {
                ZString valueName = value->m_Name;
                if (strcmp(valueName.GetCStr(m_ByteStream, m_StringDB), enumvalue) == 0)
                    return value->m_Index;
            }
            return -1;
        }
    }
    return -1;
}

