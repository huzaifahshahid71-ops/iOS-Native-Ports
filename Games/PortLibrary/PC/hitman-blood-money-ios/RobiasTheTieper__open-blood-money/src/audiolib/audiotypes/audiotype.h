#ifndef OPENBLOOD_INCLUDE_AUDIOLIB_AUDIOTYPES_AUDIOTYPE_H
#define OPENBLOOD_INCLUDE_AUDIOLIB_AUDIOTYPES_AUDIOTYPE_H

#include "openblood/engine_types.h"

namespace ZAudioTypes {
enum EType {
    Base = 0,
    Sound = 1,
    Set = 2,
    Seq = 3,
    Wave = 4,
    Def = 5,
    DefMaster = 6,
    RoomEffect = 7,
    LowPass = 8,
    Ambience = 9,
    LocationSounds = 10,
    LocationCues = 11,
    Location = 12,
    Music = 13,
    Acoustics = 14,
    Ambience3d = 15,
    Dropped = 16,
    Mapping = 17,
    ObjectProperty = 18,
    SurfaceProperty = 19,
    Material = 20,
    Filter = 21,
    WaveHeader = 22,
    Group = 23,
    Layered = 24,
    LastEntry = 25
};
}

struct ZAudioTypeBase {
    struct ZPackedBase {
        uint32 m_Type; // 0x00
        uint8 m_Filler1; // 0x04
        uint32 m_ResourceNameOffset; // 0x08
        uint16 m_lControllerCount; // 0x0c
        uint32 m_lControllerOffset; // 0x10
        ZAudioTypes::EType GetType() const { return (ZAudioTypes::EType)m_Type; }
        bool IsSound() const { return GetType() == ZAudioTypes::Sound; }
        uint16 GetControllerCount() const { return m_lControllerCount; }
        uint32 GetControllerOffset() const { return m_lControllerOffset; }
        int32 AsIndex();
        const char *GetResourceName() const;
        void *GetControllerAtIndex(uint8 _iIndex);
    };
};

typedef char check_zaudiotypebase_packedbase_size[(sizeof(ZAudioTypeBase::ZPackedBase) == 0x14) ? 1 : -1];

template <ZAudioTypes::EType T> struct ZAudioType {
    struct TPacked;
    struct ZPacked;
};

template <> struct ZAudioType<ZAudioTypes::ObjectProperty>::TPacked : ZAudioTypeBase::ZPackedBase {
};

template <> struct ZAudioType<ZAudioTypes::ObjectProperty>::ZPacked : ZAudioType<ZAudioTypes::ObjectProperty>::TPacked {
    uint32 m_lMaterialId; // 0x14
    uint32 m_lSize; // 0x18
};

typedef ZAudioType<ZAudioTypes::ObjectProperty>::ZPacked SObjectProperty;

template <> struct ZAudioType<ZAudioTypes::SurfaceProperty>::TPacked : ZAudioTypeBase::ZPackedBase {
};

template <> struct ZAudioType<ZAudioTypes::SurfaceProperty>::ZPacked : ZAudioType<ZAudioTypes::SurfaceProperty>::TPacked {
    uint32 m_lMaterialId; // 0x14
    int32 m_lOcclusion; // 0x18
    float m_fOcclusionLFRatio; // 0x1c
    float m_fOcclusionRoomRatio; // 0x20
};

typedef ZAudioType<ZAudioTypes::SurfaceProperty>::ZPacked SSurfaceProperty;

#endif
