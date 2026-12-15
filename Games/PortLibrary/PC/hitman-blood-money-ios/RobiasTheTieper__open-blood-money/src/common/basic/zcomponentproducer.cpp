#include "common/basic/zcomponentproducer.h"
#include "common/basic/zcomponentgloballist.h"
#include "openblood/crt.h"

namespace {

// 0x0010bb24: (anonymous namespace)::GetToken (156 bytes)
const char *GetToken(const char *&p) {
    while (*p && isspace(*p))
        p++;
    const char *token = p;
    while (*p && isalnum(*p))
        p++;
    if (*p)
        p++;
    return token;
}

}

// 0x0010bbc0: ZComponentProducerData::ZComponentProducerData (276 bytes)
ZComponentProducerData::ZComponentProducerData(ZComponentId componentId, uint16 componentGroup,
    ZComponentBase *(*pCreator)(),
    void (*pDestructor)(ZComponentBase *),
    void (*pSetInstance)(ZComponentBase *),
    const char *creationParameters) {
    m_ComponentId = componentId;
    m_ComponentGroup = componentGroup;
    m_pComponentPointer = &m_pComponent;
    m_pCreator = pCreator;
    m_pDestructor = pDestructor;
    m_pSetInstance = pSetInstance;
    m_Type = DEPENDENT;
    m_IsInitialized = false;
    m_pComponent = 0;
    m_pNext = 0;
    if (creationParameters) {
        const char *command = GetToken(creationParameters);
        if (command[0]) {
            if (CompareIds(command, "depends")) {
                m_Type = DEPENDENT;
                for (;;) {
                    const char *dependentId = GetToken(creationParameters);
                    if (!dependentId[0]) {
                        break;
                    }
                    AddDependency(dependentId);
                }
            } else if (CompareIds(command, "parent")) {
                m_Type = CHILD;
                const char *parentId = GetToken(creationParameters);
                if (parentId[0]) {
                    SetParent(parentId);
                }
            }
        }
    }
    ZComponentGlobalList::Instance().Add(this);
}

// 0x0010bcd4: ZComponentProducerData::~ZComponentProducerData (8 bytes)
ZComponentProducerData::~ZComponentProducerData() {}

// 0x0010bcdc: ZComponentProducerData::Create (36 bytes)
ZComponentBase *ZComponentProducerData::Create() {
    m_IsInitialized = true;
    return m_pCreator();
}

// 0x0010bd00: ZComponentProducerData::SetInstance (56 bytes)
void ZComponentProducerData::SetInstance() {
    m_pSetInstance(*m_pComponentPointer);
    m_IsInitialized = true;
}

// 0x0010bd38: ZComponentProducerData::Destroy (48 bytes)
void ZComponentProducerData::Destroy(ZComponentBase *p) {
    m_pDestructor(p);
    m_IsInitialized = false;
}

// 0x0010bd68: ZComponentProducerData::CompareIds (220 bytes)
bool ZComponentProducerData::CompareIds(ZComponentId id1, ZComponentId id2) {
    while (*id1 && isalnum(*id1) && *id2 && isalnum(*id2)) {
        if (tolower(*id1++) != tolower(*id2++)) {
            return false;
        }
    }
    return (!*id1 || isspace(*id1)) && (!*id2 || isspace(*id2));
}

// 0x0010be44: ZComponentProducerData::AddDependency (32 bytes)
void ZComponentProducerData::AddDependency(ZComponentId dependentId) {
    m_DependentIds[m_DependencySize++] = dependentId;
}

// 0x0010be64: ZComponentProducerData::GetDependency (16 bytes)
ZComponentId ZComponentProducerData::GetDependency(int i) {
    // AddDependency appends the creation-time ids in order; i selects one of
    // the four-byte entries starting at 0x08.
    return m_DependentIds[i];
}

// 0x0010be74: ZComponentProducerData::SetParent (32 bytes)
void ZComponentProducerData::SetParent(ZComponentId parentId) {
    // A CHILD record stores its parent reference the same way dependencies are
    // appended, so GetParent reads the first entry of the same id array.
    m_DependentIds[m_DependencySize++] = parentId;
}

// 0x0010be94: ZComponentProducerData::GetParent (8 bytes)
ZComponentId ZComponentProducerData::GetParent() {
    // A CHILD record's creation parameters store its parent id first, via SetParent.
    return m_DependentIds[0];
}

// 0x0010be9c: ZComponentProducerData::SetComponent (8 bytes)
void ZComponentProducerData::SetComponent(ZComponentBase *pComponent) {
    m_pComponent = pComponent;
}

// 0x0010bea4: ZComponentProducerData::SetComponentPointer (12 bytes)
void ZComponentProducerData::SetComponentPointer(ZComponentProducerData *pData) {
    m_pComponentPointer = pData->m_pComponentPointer;
}

