#include "engine/fysix/dynamicsextendruntime.h"
#include "engine/fysix/boneextend.h"
#include "engine/fysix/dynamicsextendpool.h"
#include "openblood/crt.h"

const char *ZDynamicsExtendRuntime::sm_FDX_ID = "FDX";
const uint8 ZDynamicsExtendRuntime::sm_MIN_VERSION = 1;
const uint8 ZDynamicsExtendRuntime::sm_MAX_VERSION = 4;

// 0x00252fb4: SExtendData::~SExtendData (340 bytes)
SExtendData::~SExtendData() {
    delete pp;
    if (!dxs)
        delete[] mapper;
}

// 0x00253108: ZDynamicsExtendRuntime::ReadDataBuffer (412 bytes)
bool ZDynamicsExtendRuntime::ReadDataBuffer(const uint8 *data) {
    SDXHeader hdr;
    hdr = ReadHeader(data);

    if (memcmp(hdr.id, sm_FDX_ID, sizeof(hdr.id)) != 0)
        return false;
    if (hdr.version < sm_MIN_VERSION || hdr.version > sm_MAX_VERSION)
        return false;
    if (hdr.version < sm_MAX_VERSION)
        return false;

    ZBoneExtendPool &bxp = ZBoneExtendPool::Instance();
    if (!bxp.Create(hdr.bsystems))
        return false;

    const uint16 tot = hdr.bsystems + hdr.vsystems;
    hdr.bsystems = 0;
    hdr.vsystems = 0;

    uint16 n;
    for (n = 0; n < tot; n++) {
        SExtendData xd;
        ZDynamicsExtend *dx = 0;
        ReadData(xd, data);
        if (!xd.dxs)
            dx = bxp.Get(hdr.bsystems++);
        if (dx == 0 || !dx->Create(xd.pp, xd.mapper, xd.mappings))
            return false;
        dx->SetSleepEnergy(xd.energy);
    }
    return true;
}

namespace {

struct SExtendDataTail {
    PrimID prim;
    float energy;
};

struct SBoneMapperRecord {
    uint16 bone;
    uint16 id;
    uint16 parent;
    uint16 count;
};

struct SPreProcessorRecord {
    float fx;
    float fy;
    float fz;
    uint16 type;
    uint16 itors;
    float damping;
    uint16 p_cnt;
    uint16 g_cnt;
    uint16 c_cnt;
    uint16 b_cnt;
    uint32 ghost;
};

struct SPreParRecord {
    float x;
    float y;
    float z;
    float m;
    float r;
    uint32 fixed;
};

struct SPreGrpRecord {
    uint16 type;
    uint16 enabled;
    float g;
    float m;
    float e;
};

struct SPreConRecord {
    uint32 g;
    uint16 x1;
    uint16 x2;
};

struct SPreBdyRecord {
    float x;
    float y;
    float z;
    float r0x;
    float r0y;
    float r0z;
    float r1x;
    float r1y;
    float r1z;
    float r2x;
    float r2y;
    float r2z;
};

} // namespace

// 0x002532a4: ZDynamicsExtendRuntime::ReadHeader (168 bytes)
SDXHeader ZDynamicsExtendRuntime::ReadHeader(const uint8 *&data) {
    SDXHeader res;
    memcpy(res.id, data, sizeof(res.id));
    data += sizeof(res.id);
    res.version = *data;
    const uint16 *systems = reinterpret_cast<const uint16 *>(data + 1);
    data += 5;
    res.bsystems = systems[0];
    res.vsystems = systems[1];
    memcpy(res.dummy, data, sizeof(res.dummy));
    data += sizeof(res.dummy);
    return res;
}

// 0x0025334c: ZDynamicsExtendRuntime::ReadData (188 bytes)
SExtendData *ZDynamicsExtendRuntime::ReadData(SExtendData &xd, const uint8 *&data) {
    xd.dxs = *data;
    data += 1;
    memcpy(xd.dummy, data, sizeof(xd.dummy));
    xd.mappings = *reinterpret_cast<const uint16 *>(data + 1);
    data += 3;
    if (!xd.dxs)
        xd.mapper = ReadBoneMapper(data, xd.mappings);
    else
        xd.mapper = ReadVertexMapper(data, xd.mappings);
    const SExtendDataTail *tail = reinterpret_cast<const SExtendDataTail *>(data);
    xd.prim = tail->prim;
    xd.energy = tail->energy;
    data += sizeof(*tail);
    xd.pp = ReadPreProcessor(data);
    return &xd;
}

// 0x00253408: ZDynamicsExtendRuntime::ReadBoneMapper (400 bytes)
SBoneMapper *ZDynamicsExtendRuntime::ReadBoneMapper(const uint8 *&data, uint16 total) {
    SBoneMapper *res = total ? new SBoneMapper[total] : 0;
    uint16 test = 0;
    for (uint16 n = 0; n < total; n++) {
        const SBoneMapperRecord *rec = reinterpret_cast<const SBoneMapperRecord *>(data);
        res[n].bone = rec->bone;
        res[n].id = rec->id;
        res[n].parent = rec->parent;
        res[n].count = rec->count;
        data += sizeof(*rec);
        res[n].children = res[n].count ? new uint16[res[n].count] : 0;
        for (uint16 i = 0; i < res[n].count; i++) {
            res[n].children[i] = *reinterpret_cast<const uint16 *>(data);
            data += sizeof(uint16);
        }
        test += res[n].count;
    }
    if (test & 1)
        data += sizeof(uint16);
    return res;
}

// 0x00253598: ZDynamicsExtendRuntime::ReadVertexMapper (8 bytes)
SVertexMapper *ZDynamicsExtendRuntime::ReadVertexMapper(const uint8 *&data, uint16 total) {
    return 0;
}

// 0x002535a0: ZDynamicsExtendRuntime::ReadPreProcessor (1012 bytes)
Fysix::PreProcessor *ZDynamicsExtendRuntime::ReadPreProcessor(const uint8 *&data) {
    Fysix::PreProcessor *pp = new Fysix::PreProcessor;

    const SPreProcessorRecord *hdr = reinterpret_cast<const SPreProcessorRecord *>(data);
    pp->fx = hdr->fx;
    pp->fy = hdr->fy;
    pp->fz = hdr->fz;
    pp->type = hdr->type;
    pp->itors = hdr->itors;
    pp->damping = hdr->damping;
    pp->p_cnt = hdr->p_cnt;
    pp->g_cnt = hdr->g_cnt;
    pp->c_cnt = hdr->c_cnt;
    pp->b_cnt = hdr->b_cnt;
    pp->ghost = hdr->ghost;
    data += sizeof(*hdr);

    Fysix::PrePar *lastPar = 0;
    for (uint16 n = 0; n < pp->p_cnt; n++) {
        Fysix::PrePar *node;
        if (lastPar)
            node = lastPar->next = Fysix::PrePar::Create();
        else
            node = pp->particles = Fysix::PrePar::Create();
        lastPar = node;
        Fysix::PP_Par *par = node->obj;
        const SPreParRecord *rec = reinterpret_cast<const SPreParRecord *>(data);
        par->x = rec->x;
        par->y = rec->y;
        par->z = rec->z;
        par->m = rec->m;
        par->r = rec->r;
        par->fixed = rec->fixed;
        data += sizeof(*rec);
    }

    Fysix::PreGrp *lastGrp = 0;
    for (uint16 n = 0; n < pp->g_cnt; n++) {
        Fysix::PreGrp *node;
        if (lastGrp)
            node = lastGrp->next = Fysix::PreGrp::Create();
        else
            node = pp->groups = Fysix::PreGrp::Create();
        lastGrp = node;
        Fysix::PP_Grp *grp = node->obj;
        const SPreGrpRecord *rec = reinterpret_cast<const SPreGrpRecord *>(data);
        grp->type = rec->type;
        grp->enabled = rec->enabled;
        grp->g = rec->g;
        grp->m = rec->m;
        grp->e = rec->e;
        data += sizeof(*rec);
    }

    Fysix::PreCon *lastCon = 0;
    for (uint16 n = 0; n < pp->c_cnt; n++) {
        Fysix::PreCon *node;
        if (lastCon)
            node = lastCon->next = Fysix::PreCon::Create();
        else
            node = pp->constraints = Fysix::PreCon::Create();
        lastCon = node;
        Fysix::PP_Con *con = node->obj;
        const SPreConRecord *rec = reinterpret_cast<const SPreConRecord *>(data);
        con->g = rec->g;
        con->x1 = rec->x1;
        con->x2 = rec->x2;
        data += sizeof(*rec);
    }

    Fysix::PreBdy *lastBdy = 0;
    for (uint16 n = 0; n < pp->b_cnt; n++) {
        Fysix::PreBdy *node;
        if (lastBdy)
            node = lastBdy->next = Fysix::PreBdy::Create();
        else
            node = pp->bodies = Fysix::PreBdy::Create();
        lastBdy = node;
        Fysix::PP_Bdy *bdy = node->obj;
        const SPreBdyRecord *rec = reinterpret_cast<const SPreBdyRecord *>(data);
        bdy->x = rec->x;
        bdy->y = rec->y;
        bdy->z = rec->z;
        bdy->r0x = rec->r0x;
        bdy->r0y = rec->r0y;
        bdy->r0z = rec->r0z;
        bdy->r1x = rec->r1x;
        bdy->r1y = rec->r1y;
        bdy->r1z = rec->r1z;
        bdy->r2x = rec->r2x;
        bdy->r2y = rec->r2y;
        bdy->r2z = rec->r2z;
        data += sizeof(*rec);
    }
    return pp;
}

// 0x00451e9c: SBoneMapper::~SBoneMapper (76 bytes)
SBoneMapper::~SBoneMapper() {
    delete[] children;
}
