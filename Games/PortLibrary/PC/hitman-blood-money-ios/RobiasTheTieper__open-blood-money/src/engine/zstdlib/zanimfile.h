#ifndef OPENBLOOD_INCLUDE_ENGINE_ZSTDLIB_ZANIMFILE_H
#define OPENBLOOD_INCLUDE_ENGINE_ZSTDLIB_ZANIMFILE_H

#include "openblood/engine_types.h"
#include "engine/zstdlib/iozip.h"
#include "engine/zstdlib/zanimtemplatenames.h"

enum EPackedAnimationChunk {
    ANIMCHUNK_MANAGER_DATA = 4,
    ANIMCHUNK_VARIATIONS = 6,
    ANIMCHUNK_TEMPLATES = 7,
    ANIMCHUNK_META_KEYS = 8,
    ANIMCHUNK_META_KEY_STRINGS = 9
};

// The random-variation bits a pair can ask for and the mask of the flags that
// have to match the actor state. Both come from the debug records.
enum EAnimVariationFlags {
    ANIMVAR_RANDOM50 = 1,
    ANIMVAR_RANDOM33 = 2,
    ANIMVAR_RANDOM10 = 4,
    ANIMVAR_RANDOM_BITS = 7,
    ANIMVAR_NON_RANDOM_BITS = -8,
    ANIMVAR_ONEHANDEDWEAPON = 8
};

// One entry of a variation table: the state flags the entry answers and the
// offset of its animation data, both stored big endian in the file.
struct SFlagOffsetPair {
    uint32 AnimOffset() const {
        const uint32 lOuter = (static_cast<uint8>(iOffset.Value[3]) << 24) | static_cast<uint8>(iOffset.Value[0]);
        const uint32 lInner = (static_cast<uint8>(iOffset.Value[1]) << 8) | (static_cast<uint8>(iOffset.Value[2]) << 16);
        return lOuter | lInner;
    }

    /* 0x0 */ odduint32 iFlags;
    /* 0x4 */ oddint32 iOffset;
};

typedef char check_sflagoffsetpair_size[(sizeof(void *) != 4 || (sizeof(SFlagOffsetPair) == 0x8)) ? 1 : -1];

// One animation variation of a template: the pair list followed by the list of
// animation offsets. GetPairs returns the pair list the buffer points at.
struct ZAnimVariation {
    ZAnimVariation() : m_pData(0) {}
    void SetData(const char *pData) {
        m_pData = pData;
    }
    uint32 GetAnimOffset(uint32 iStateFlags, float fRand) const;

private:
    float AnimWeight(uint32 iStateFlags) const;
    const SFlagOffsetPair *GetPairs() const {
        return reinterpret_cast<const SFlagOffsetPair *>(m_pData);
    }

    /* 0x0 */ const char *m_pData;
};

typedef char check_zanimvariation_size[(sizeof(void *) != 4 || (sizeof(ZAnimVariation) == 0x4)) ? 1 : -1];

struct SAnimVariationTable {
    oddint32 iListCount;
    SFlagOffsetPair aPairs[0];
};

struct SAnimVariationOffsets {
    int32 iCount;
    int32 aOffsets[0];
};

struct SAnimVariationDirectory {
    uint32 lReserved;
    SAnimVariationOffsets Offsets;
};

typedef char check_sanimvariationtable_size[sizeof(SAnimVariationTable) == 0x4 ? 1 : -1];
typedef char check_sanimvariationdirectory_size[sizeof(SAnimVariationDirectory) == 0x8 ? 1 : -1];

struct ZAnimVariationBuffer {
    ZAnimVariationBuffer() : m_pBuffer(0), m_pAnimList(0) {}
    void SetBuffer(const char *pBuffer);
    void FindAnimListStart();
    const char *GetBuffer() const { return m_pBuffer; }
    bool GetAnimVariation(ZAnimVariation &anim, ZAnimVariationHandle &handle) const;

    const char *m_pBuffer;        // 0x0
    const SAnimVariationOffsets *m_pAnimList;     // 0x4
};

typedef char check_zanimvariationbuffer_size[(sizeof(void *) != 4 || (sizeof(ZAnimVariationBuffer) == 0x8)) ? 1 : -1];

#endif
