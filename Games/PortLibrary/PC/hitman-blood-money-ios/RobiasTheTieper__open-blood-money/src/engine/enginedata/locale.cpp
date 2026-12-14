#include "engine/enginedata/locale.h"
#include "engine/system/sysfile.h"
#include "openblood/crt.h"
#include "openblood/replaceable.h"

// 0x0014c33c: Resource::SetKey (192 bytes)
void Resource::SetKey(const char *key) {
    int32 i = 0;
    int32 j = 0;
    while (key[i] == '/') {
        i++;
    }
    do {
        char cKey = key[i];
        if (cKey == '/') {
            m_sKey[j] = m_sFilename[j] = cKey;
            while (key[i + 1] == '/') {
                i++;
            }
        } else {
            m_sKey[j] = m_sFilename[j] = key[i];
        }
        i++;
        j++;
    } while (key[i] != 0);
    m_sKey[j] = 0;
    strcpy(&m_sFilename[j], ".wav");
}

// 0x0014c3fc: Resource::GetKey (12 bytes)
const char *Resource::GetKey() const {
    return m_sKey;
}

// 0x0014c408: Resource::SetData (8 bytes)
void Resource::SetData(char *data) {
    m_pData = data;
}

enum EResourceEntryFlag {
    RES_FLAG_HAS_TEXT = 0x01,
    RES_FLAG_HAS_EXTRA_STRING = 0x02,
    RES_FLAG_IS_FOLDER = 0x10,
    RES_FLAG_HAS_SOUND_ID = 0x20
};

static inline uint32 ReadUnalignedLE32(const char *p) {
    return (static_cast<uint8>(p[3]) << 24) | (static_cast<uint8>(p[2]) << 16)
        | (static_cast<uint8>(p[1]) << 8) | static_cast<uint8>(p[0]);
}

static inline int32 ReadPrevUnalignedLE32(const unsigned char *pEnd) {
    return (pEnd[-1] << 24) | (pEnd[-2] << 16) | (pEnd[-3] << 8) | pEnd[-4];
}

// 0x0014c410: Resource::GetText (40 bytes)
const char *Resource::GetText() {
    if (*m_pData & RES_FLAG_HAS_TEXT) {
        return m_pData + 1;
    }
    return "";
}

// 0x0014c438: Resource::GetSoundResourceId (176 bytes)
uint32 Resource::GetSoundResourceId() const {
    if (m_pData == 0) {
        return 0;
    }
    uint8 iMask = static_cast<uint8>(*m_pData);
    if (iMask & RES_FLAG_HAS_SOUND_ID) {
        const char *p = m_pData + 1;
        if (iMask & RES_FLAG_HAS_TEXT) {
            p += strlen(p) + 1;
        }
        if (iMask & RES_FLAG_HAS_EXTRA_STRING) {
            p += strlen(p) + 1;
        }
        return ReadUnalignedLE32(p);
    }
    return 0;
}

// 0x0014c4e8: ResourceCollection::ResourceCollection (20 bytes)
ResourceCollection::ResourceCollection() : m_pBuffer(0) {}

// 0x0014c4fc: ResourceCollection::LoadFile (168 bytes)
OBM_FN void ResourceCollection::LoadFile(char *szPackedFile) {
    int32 size = g_pSysFile->GetSize(szPackedFile, false);
    if (size <= 0) {
        return;
    }
    if (m_pBuffer != 0) {
        delete m_pBuffer;
    }
    m_pBuffer = new char[size];
    g_pSysFile->Load(szPackedFile, m_pBuffer, size, 0, false);
}

// 0x0014c5a4: ResourceCollection::Lookup (448 bytes)
OBM_FN char *ResourceCollection::Lookup(const char *key, const char *data) {
    for (;;) {
        while (*key == '/') {
            key++;
        }
        int32 l = 0;
        while (key[l] != '/' && key[l] != 0) {
            l++;
        }
        uint8 numElems = static_cast<uint8>(*data);
        int32 p = numElems * 4 - 3;
        int32 *offsets = reinterpret_cast<int32 *>(const_cast<char *>(data) + 1);
        int32 len = numElems;
        int32 half;
        int32 middle;
        int32 first = 0;
        while (len > 0) {
            half = len >> 1;
            middle = first + half;
            const char *p1;
            if (middle != 0) {
                const unsigned char *pOffset = reinterpret_cast<const unsigned char *>(offsets + middle);
                p1 = data + (p + ReadPrevUnalignedLE32(pOffset));
            } else {
                p1 = data + p;
            }
            if (strncasecmp(p1, key, l) < 0) {
                first = middle + 1;
                len = len - half - 1;
            } else {
                len = half;
            }
        }
        int32 offset = p;
        if (first != 0) {
            const unsigned char *pOffset = reinterpret_cast<const unsigned char *>(offsets + first);
            offset = p + ReadPrevUnalignedLE32(pOffset);
        }
        if (first < numElems && strncasecmp(data + offset, key, l) == 0) {
            data = data + (offset + l) + 2;
            if (key[l] == 0) {
                return const_cast<char *>(data) - 1;
            }
            key = key + l + 1;
            continue;
        }
        return 0;
    }
}

// 0x0014c764: ResourceCollection::LookupElement (532 bytes)
char *ResourceCollection::LookupElement(const char *folder, char **resid, int i) {
    char *data = m_pBuffer;
    if (data == 0) {
        return 0;
    }
    for (;;) {
        while (*folder == '/') {
            folder++;
        }
        int32 l = 0;
        while (folder[l] != '/' && folder[l] != 0) {
            l++;
        }
        uint8 numElems = static_cast<uint8>(*data);
        int32 p = numElems * 4 - 3;
        int32 *offsets = reinterpret_cast<int32 *>(data + 1);
        int32 len = numElems;
        int32 half;
        int32 middle;
        int32 first = 0;
        while (len > 0) {
            half = len >> 1;
            middle = first + half;
            const char *p1;
            if (middle != 0) {
                const unsigned char *pOffset = reinterpret_cast<const unsigned char *>(offsets + middle);
                p1 = data + (p + ReadPrevUnalignedLE32(pOffset));
            } else {
                p1 = data + p;
            }
            if (strncasecmp(p1, folder, l) < 0) {
                first = middle + 1;
                len = len - half - 1;
            } else {
                len = half;
            }
        }
        int32 offset = p;
        if (first != 0) {
            const unsigned char *pOffset = reinterpret_cast<const unsigned char *>(offsets + first);
            offset = p + ReadPrevUnalignedLE32(pOffset);
        }
        if (first >= numElems) {
            return 0;
        }
        const char *p1 = data + offset;
        if (strncasecmp(p1, folder, l) != 0) {
            return 0;
        }
        data = data + (offset + l) + 2;
        if (folder[l] == 0) {
            if ((data[-1] & RES_FLAG_IS_FOLDER) == 0) {
                return 0;
            }
            return LookupElementFrom(data, i, resid);
        }
        folder = folder + l + 1;
    }
}

// 0x0014c978: ResourceCollection::LookupElementFrom (144 bytes)
char *ResourceCollection::LookupElementFrom(const char *data, int i, char **resid) {
    int numElems = *data;
    const unsigned char *offsets = reinterpret_cast<const unsigned char *>(data + 1);
    if (i < 0 || i >= numElems) {
        return 0;
    }
    char *pStrings = const_cast<char *>(data) + numElems * 4 - 3;
    char *pKey = pStrings;
    if (i != 0) {
        const unsigned char *pOffsetEnd = offsets + i * 4;
        uint32 offset = ReadPrevUnalignedLE32(pOffsetEnd);
        pKey = pStrings + offset;
    }
    *resid = pKey;
    return pStrings + strlen(pKey) + 2;
}

// 0x0014ca08: ResourceCollection::GetNumElements (476 bytes)
int ResourceCollection::GetNumElements(const char *folder) {
    char *data = m_pBuffer;
    if (data == 0) {
        return 0;
    }
    for (;;) {
        while (*folder == '/') {
            folder++;
        }
        int32 l = 0;
        while (folder[l] != '/' && folder[l] != 0) {
            l++;
        }
        uint8 numElems = static_cast<uint8>(*data);
        int32 p = numElems * 4 - 3;
        int32 *offsets = reinterpret_cast<int32 *>(data + 1);
        int32 len = numElems;
        int32 half;
        int32 middle;
        int32 first = 0;
        while (len > 0) {
            half = len >> 1;
            middle = first + half;
            const char *p1;
            if (middle != 0) {
                const unsigned char *pOffset = reinterpret_cast<const unsigned char *>(offsets + middle);
                p1 = data + (p + ReadPrevUnalignedLE32(pOffset));
            } else {
                p1 = data + p;
            }
            if (strncasecmp(p1, folder, l) < 0) {
                first = middle + 1;
                len = len - half - 1;
            } else {
                len = half;
            }
        }
        int32 offset = p;
        if (first != 0) {
            const unsigned char *pOffset = reinterpret_cast<const unsigned char *>(offsets + first);
            offset = p + ReadPrevUnalignedLE32(pOffset);
        }
        if (first < numElems && strncasecmp(data + offset, folder, l) == 0) {
            data = data + (offset + l) + 2;
            if (folder[l] == 0) {
                if ((data[-1] & RES_FLAG_IS_FOLDER) == 0) {
                    return -1;
                }
                return *data;
            }
            folder = folder + l + 1;
            continue;
        }
        return 0;
    }
}

// 0x0014cbe4: ResourceCollection::GetElementResource (164 bytes)
Resource *ResourceCollection::GetElementResource(const char *folder, int i, Resource *result) {
    char *resid;
    if (m_pBuffer == 0) {
        return 0;
    }
    char *data = LookupElement(folder, &resid, i);
    if (data != 0) {
        char fullname[256];
        strcpy(fullname, folder);
        strcat(fullname, "/");
        strcat(fullname, resid);
        result->SetKey(fullname);
        result->SetData(data);
        return result;
    }
    return 0;
}

// 0x0014cc88: ResourceCollection::HasResource (48 bytes)
bool ResourceCollection::HasResource(const char *szKey) {
    return m_pBuffer != 0 && Lookup(szKey, m_pBuffer) != 0;
}

// 0x0014ccb8: ResourceCollection::GetResource (164 bytes)
Resource *ResourceCollection::GetResource(const char *szKey, Resource *result) {
    if (strlen(szKey) == 0) {
        result->SetData(0);
        return 0;
    }
    if (m_pBuffer == 0) {
        return 0;
    }
    char *data = Lookup(szKey, m_pBuffer);
    if (data != 0) {
        result->SetKey(szKey);
        result->SetData(data);
        return result;
    }
    return 0;
}

// 0x0014cd5c: ResourceCollection::GetResourceText (56 bytes)
const char *ResourceCollection::GetResourceText(const char *szKey) {
    Resource resource;
    if (GetResource(szKey, &resource)) {
        return resource.GetText();
    }
    return 0;
}

// 0x0014cd94: ResourceCollection::GetResourceText (160 bytes)
const char *ResourceCollection::GetResourceText(const char *first, const char *last) {
    char key[200];
    uint32 len = strlen(first);
    if (len != 0) {
        strcpy(key, first);
        if (strlen(last) != 0) {
            key[len] = '/';
            len++;
        }
    }
    strcpy(&key[len], last);
    const char *result = GetResourceText(key);
    if (result == 0) {
        result = last;
    }
    return result;
}

// 0x0014ce34: ResourceCollection::GetElementText (56 bytes)
const char *ResourceCollection::GetElementText(const char *folder, int i) {
    Resource resource;
    if (GetElementResource(folder, i, &resource)) {
        return resource.GetText();
    }
    return 0;
}

