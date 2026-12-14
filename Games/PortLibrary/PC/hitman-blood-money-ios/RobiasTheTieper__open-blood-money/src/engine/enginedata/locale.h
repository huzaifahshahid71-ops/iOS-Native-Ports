#ifndef OPENBLOOD_INCLUDE_ENGINE_ENGINEDATA_LOCALE_H
#define OPENBLOOD_INCLUDE_ENGINE_ENGINEDATA_LOCALE_H

#include "openblood/engine_types.h"

class Resource {
public:
    Resource() : m_pData(0) {}
    void SetKey(const char *key);
    const char *GetKey() const;
    void SetData(char *data);
    const char *GetText();
    uint32 GetSoundResourceId() const;

private:
    char *m_pData;          // 0x000
    char m_sKey[256];       // 0x004
    char m_sFilename[256];  // 0x104
};

typedef char check_resource_size[(sizeof(void *) != 4 || (sizeof(Resource) == 0x204)) ? 1 : -1];

class ResourceCollection {
public:
    ResourceCollection();
#if !defined(OPENBLOOD_TARGET_PS2)
    static const char *GetPackedResourceText(char *buffer, const char *key) {
        ResourceCollection resources;
        resources.m_pBuffer = buffer;
        return resources.GetResourceText(key);
    }
#endif
    void LoadFile(char *szPackedFile);
    int GetNumElements(const char *folder);
    Resource *GetElementResource(const char *folder, int i, Resource *result);
    bool HasResource(const char *szKey);
    Resource *GetResource(const char *szKey, Resource *result);
    virtual const char *GetResourceText(const char *szKey);
    virtual const char *GetResourceText(const char *first, const char *last);
    virtual const char *GetElementText(const char *folder, int i);

private:
    char *Lookup(const char *key, const char *data);
    char *LookupElement(const char *folder, char **resid, int i);
    char *LookupElementFrom(const char *data, int i, char **resid);

    char *m_pBuffer;        // 0x004
};

typedef char check_resourcecollection_size[(sizeof(void *) != 4 || (sizeof(ResourceCollection) == 0x8)) ? 1 : -1];

#endif
