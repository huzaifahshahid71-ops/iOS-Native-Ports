#ifndef OPENBLOOD_INCLUDE_ENGINE_FYSIX_DYNAMICSEXTENDRUNTIME_H
#define OPENBLOOD_INCLUDE_ENGINE_FYSIX_DYNAMICSEXTENDRUNTIME_H

#include "openblood/engine_types.h"
#include "engine/fysix/dynamicsextend.h"
#include "engine/fysix/boneextend.h"

// The pre-processor file format types (Fysix::PP_ and its linked lists) are
// declared in constraintsystem.h, which is where the debug information places
// them.

typedef uint32 PrimID;

struct SDXHeader {
    char id[3];         // 0x0
    uint8 version;      // 0x3
    uint16 bsystems;    // 0x4
    uint16 vsystems;    // 0x6
    uint8 dummy[8];     // 0x8
};

// The two mappers share the SBoneMapper element layout; only the serialized
// format of the children differs. The original's vertex reader,
// ReadVertexMapper (0x00253598), returns 0 without reading anything.
struct SVertexMapper : SBoneMapper {
};

struct SExtendData {
    SExtendData()
        : dxs(0), mappings(0), mapper(0), prim(0), pp(0), last(0), id(0) {}
    ~SExtendData();

    uint8 dxs;                  // 0x00
    uint8 dummy[1];             // 0x01
    uint16 mappings;            // 0x02
    SBoneMapper *mapper;        // 0x04
    PrimID prim;                // 0x08
    float energy;               // 0x0c
    Fysix::PreProcessor *pp;    // 0x10
    Fysix::PreBdy *last;        // 0x14
    uint32 id;                  // 0x18
};

typedef char check_sdxheader_size[(sizeof(void *) != 4 || (sizeof(SDXHeader) == 0x10)) ? 1 : -1];
typedef char check_sextenddata_size[(sizeof(void *) != 4 || (sizeof(SExtendData) == 0x1c)) ? 1 : -1];
typedef char check_pp_size[(sizeof(void *) != 4 || (sizeof(Fysix::PP_) == 0x30)) ? 1 : -1];
typedef char check_prepar_size[(sizeof(void *) != 4 || (sizeof(Fysix::PrePar) == 0x8)) ? 1 : -1];

class ZDynamicsExtendRuntime {
public:
    static bool ReadDataBuffer(const uint8 *data);

    static SVertexMapper *ReadVertexMapper(const uint8 *&data, uint16 total);

private:
    static SDXHeader ReadHeader(const uint8 *&data);
    static SExtendData *ReadData(SExtendData &xd, const uint8 *&data);
    static SBoneMapper *ReadBoneMapper(const uint8 *&data, uint16 total);
    static Fysix::PreProcessor *ReadPreProcessor(const uint8 *&data);

    static const char *sm_FDX_ID;
    static const uint8 sm_MIN_VERSION;
    static const uint8 sm_MAX_VERSION;
};

#endif
