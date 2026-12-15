#ifndef OPENBLOOD_INCLUDE_ENGINE_EVENTSBASE_ZATTACHGEOMTOBONE_H
#define OPENBLOOD_INCLUDE_ENGINE_EVENTSBASE_ZATTACHGEOMTOBONE_H

#include "engine/geomsbase/cbaseevent.h"
#include "openblood/refcast.h"
#include "engine/fysix/ragdoll.h"

class ZGEOM;

class ZLNKOBJ;

class ZAttachGeomToBone : public CBaseEvent<ZGEOM> {
    friend struct cProperties;
public:
    static ZPropertyInfo Info;
    virtual ~ZAttachGeomToBone();
    const ZPropertyInfo &GetProperties() const;
    ZGEOM *GetGeomToAttach() const {
        return ref_cast<ZGEOM>(m_rGeomToAttach);
    }
    REF GetGeomToAttachRef() const { return m_rGeomToAttach; }
    eBoneID GetBoneID() const { return m_lBoneId; }
    void Init();
    void FrameUpdate();
    int32 Command(ZMSG Msg, void *pData);
    virtual void Attach();
    virtual void Detach();
private:
    ZMSG m_msgAttach; // 0x30
    ZMSG m_msgDetach; // 0x32
    REF m_rGeomToAttach; // 0x34
    eBoneID m_lBoneId; // 0x38
    bool m_bOwnerDraw; // 0x3c
    bool m_bAttached; // 0x3d
    unsigned char unknown_03e[0x2];
    ZLNKOBJ *m_pActor;
};

typedef char check_zattachgeomtobone_size[(sizeof(void *) != 4 || (sizeof(ZAttachGeomToBone) == 0x44)) ? 1 : -1];

#endif
