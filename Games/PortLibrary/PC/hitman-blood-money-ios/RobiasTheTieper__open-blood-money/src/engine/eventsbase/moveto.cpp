#include "engine/geomsextend/zfactoryproducer.h"
#include "engine/eventsbase/moveto.h"
#include "engine/geomsbase/zgroup.h"
#include "engine/geomsbase/zsndobj.h"

ZROUTCLASSINFO ZGEOM_MoveTo_ClassInfo("ZGEOM_MoveTo", sizeof(ZMoveTo), 0, "MoveTo", "ZGEOM", 0, 0, 0);
ZFactoryProducer<ZMoveTo> ZMoveTo_Producer("ZGEOM_MoveTo",
    ZGEOM_MoveTo_ClassInfo);
ZFactoryProducer<ZMoveTo> ZMoveTo_Producer2("MoveTo",
    ZGEOM_MoveTo_ClassInfo);

// 0x001f49a4: ZMoveTo::Init (220 bytes)
void ZMoveTo::Init() {
    if (m_rGroup) {
        ZGEOM *pGroup = ZGEOM::RefToPtr(m_rGroup);
        if (pGroup) {
            if (IsGeomType<ZGROUP>(pGroup)) {
                ZBaseGeom *pBase = m_pBaseGeom->m_pBaseGeom;
                static_cast<ZGROUP *>(pGroup)->AttachGeom(pBase, true);
                if (IsGeomType<ZSNDOBJ>(m_pBaseGeom)) {
                    static_cast<ZSNDOBJ *>(m_pBaseGeom)->SetNewParent(m_rGroup);
                }
            }
        }
    }
    Remove();
}

// 0x00449c40: ZMoveTo::~ZMoveTo (36 bytes)
ZMoveTo::~ZMoveTo() {}

// 0x00449c64: ZMoveTo::~ZMoveTo (64 bytes)

// 0x00449ca4: ZMoveTo::GetProperties (12 bytes)
const ZPropertyInfo &ZMoveTo::GetProperties() const {
    return Info;
}

// 0x00449cb0: ZFactoryProducer<ZMoveTo>::Create (100 bytes)
template ZBaseConRout *ZFactoryProducer<ZMoveTo>::Create(ZROUTCLASSINFO &);

