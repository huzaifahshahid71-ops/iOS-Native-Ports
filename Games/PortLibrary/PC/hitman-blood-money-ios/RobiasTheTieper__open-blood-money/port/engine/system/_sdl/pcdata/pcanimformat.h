#ifndef OPENBLOOD_PORT_ENGINE_SYSTEM__SDL_PCDATA_PCANIMFORMAT_H
#define OPENBLOOD_PORT_ENGINE_SYSTEM__SDL_PCDATA_PCANIMFORMAT_H

// The animation member's layout (docs/internals/formats/anm.md), shared by
// the PC animation checker and converter (pcanimations.cpp) and the merge
// into the PS2 member (pcanimmerge.cpp). Each unit brings the names into its
// own namespace with `using namespace PcAnimFormat;`.

#include "openblood/engine_types.h"

namespace PcAnimFormat {

// CHUNKFILE::EType: the top two bits of m_lTotalSize.
const uint32 CHUNK_TYPE_MASK = 0xc0000000u;
const uint32 CHUNK_SIZE_MASK = 0x3fffffffu;
const uint32 CHUNK_DATA_PIECES = 0x40000000u;
const uint32 CHUNK_CHILDREN = 0x80000000u;
const uint32 CHUNK_CHILDREN_AND_DATA = 0xc0000000u;

enum {
    ANM_ROOT_NAME = 0x00414e4d,         // the multi-character constant 'ANM': the bytes "MNA\0"
    CHUNK_ANIMATIONS = 4,               // Animation::Manager::LoadDataBlock
    CHUNK_VARIATIONS = 6,               // ZLNKOBJ::LoadAnimVariationsBuffer
    CHUNK_TEMPLATES = 7,                // ZAnimTemplatesNames
    CHUNK_META_KEYS = 8,                // Manager::m_pMetaKeyData
    CHUNK_META_STRINGS = 9,             // Manager::m_pMetaKeyDataStrings
    MANAGER_WORDS = 13,
    HEADER_SIZE = 0x40,
    // Animation::Header offsets (src/engine/animation/animation.h)
    HEADER_FRAMES = 0x04,
    HEADER_MASK = 0x08,
    HEADER_SIZE_FIELD = 0x0c,           // m_Size: not read by the engine
    HEADER_STATE_OFFSET = 0x10,
    HEADER_QUAT_OFFSET = 0x14,
    HEADER_GROUND_OFFSET = 0x18,
    HEADER_META_OFFSET = 0x1c,
    HEADER_POSE_OFFSET = 0x20,
    HEADER_SOUND_INDEX = 0x38,
    HEADER_NAME = 0x3c,
    HEADERMASK_HAS_UNCOMPRESSED = 0x10,
    // ZHumanState: 10 quaternions and 64 floats (m_StateId2Pos[74]).
    STATE_IDS = 74,
    // Animation::MaxBoneIDs + 1: ids a Model's bone lookups can hold.
    BONE_IDS = 1023,
    // Animation::ePoseIdNA: ids a pose lookup can hold.
    POSE_IDS = 127,
    GROUND_BONE_ID = 56,                // Animation::Ground
    EBONE_IDS = 60,                     // Animation::EBoneID: the ids every bone list starts with
    META_KEY_SIZE = 16,                 // ZMetaKey {lFrame, lValue, length, lStringOffset}
    META_KEY_VALUE = 4,
    META_VALUE_STRING = 0x400           // ZMetaKey::GetString: lStringOffset names chunk 9
};

} // namespace PcAnimFormat

#endif
