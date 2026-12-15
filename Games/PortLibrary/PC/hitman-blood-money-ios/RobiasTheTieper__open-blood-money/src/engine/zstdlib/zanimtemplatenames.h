#ifndef OPENBLOOD_INCLUDE_ENGINE_ZSTDLIB_ZANIMTEMPLATENAMES_H
#define OPENBLOOD_INCLUDE_ENGINE_ZSTDLIB_ZANIMTEMPLATENAMES_H

#include "openblood/engine_types.h"

struct SAnimTemplateNameEntry {
    int32 iNameOffset;
    int32 iTemplateId;
};

typedef char check_sanimtemplatenameentry_size[sizeof(SAnimTemplateNameEntry) == 0x8 ? 1 : -1];

struct SAnimTemplateNames {
    int32 iCount;
    SAnimTemplateNameEntry aEntries[0];
};

struct ZAnimTemplatesNames {
    ZAnimTemplatesNames() : m_pBuffer(0) {}
    int32 GetAnimCount() const {
        return m_pBuffer->iCount;
    }
    bool FindAnimVariationHandle(ZAnimVariationHandle &anim, const char *pName) const;
    bool GetAnim(int32 iAnimNr, ZAnimVariationHandle &anim) const;
    bool Init();

private:
    void SetBuffer(const char *pBuffer) {
        m_pBuffer = reinterpret_cast<const SAnimTemplateNames *>(pBuffer);
    }

    const SAnimTemplateNames *m_pBuffer;
};

typedef char check_zanimtemplatesnames_size[(sizeof(void *) != 4 || (sizeof(ZAnimTemplatesNames) == 0x4)) ? 1 : -1];

#endif
