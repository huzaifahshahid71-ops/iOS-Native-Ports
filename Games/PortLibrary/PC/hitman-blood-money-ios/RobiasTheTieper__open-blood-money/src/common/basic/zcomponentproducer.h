#ifndef OPENBLOOD_INCLUDE_COMMON_BASIC_ZCOMPONENTPRODUCER_H
#define OPENBLOOD_INCLUDE_COMMON_BASIC_ZCOMPONENTPRODUCER_H

#include "openblood/engine_types.h"
#include "openblood/crt.h"

typedef const char *ZComponentId;

struct ZComponentBase;
struct ZComponentProducerDataChecks;

// Layout recovered from HITMAN3.ELF debug information and confirmed by the
// constructor, AddDependency, SetParent, GetDependency, SetComponent,
// SetInstance and SetComponentPointer instructions.
struct ZComponentProducerData {
    friend struct ZComponentProducerDataChecks;
    friend class ZComponentGlobalList;

private:
    ZComponentId m_ComponentId;           // 0x00
    unsigned short m_ComponentGroup;      // 0x04
    unsigned char m_Type;                 // 0x06
    unsigned char m_DependencySize;       // 0x07
    ZComponentId m_DependentIds[5];       // 0x08
    bool m_IsInitialized;                 // 0x1C
                                          // 0x1D: alignment padding
    ZComponentBase *m_pComponent;         // 0x20
    ZComponentBase **m_pComponentPointer; // 0x24 address of the component slot; SetComponentPointer aliases it
    ZComponentProducerData *m_pNext;      // 0x28 next producer in the global list
    ZComponentBase *(*m_pCreator)();      // 0x2C
    void (*m_pDestructor)(ZComponentBase *);   // 0x30
    void (*m_pSetInstance)(ZComponentBase *);  // 0x34

    void SetComponent(ZComponentBase *pComponent);
    void SetComponentPointer(ZComponentProducerData *pData);
    ZComponentBase *Create();

protected:
    void SetParent(ZComponentId parentId);

public:
    enum Types { DEPENDENT = 1,
        CHILD = 2 };
    ZComponentProducerData(ZComponentId componentId, uint16 componentGroup,
        ZComponentBase *(*pCreator)(), void (*pDestructor)(ZComponentBase *),
        void (*pSetInstance)(ZComponentBase *), const char *creationParameters);
    uint8 GetType() const { return m_Type; }
    unsigned short GetComponentGroup() const { return m_ComponentGroup; }
    ZComponentProducerData *GetNext() { return m_pNext; }
    ~ZComponentProducerData();
    void SetInstance();
    void Destroy(ZComponentBase *p);
    static bool CompareIds(ZComponentId id1, ZComponentId id2);
    void AddDependency(ZComponentId dependentId);
    ZComponentId GetDependency(int i);
    ZComponentId GetParent();
};

void *operator new[](size_t size);
void operator delete(void *p);

struct ZComponentDefaultAllocator {
    static void *Alloc(uint32 size) { return operator new[](size); }
    static void Free(void *p) { operator delete(p); }
};

struct ZGlobalComponentAllocator {
    static void *Alloc(uint32 size);
    static void Free(void *p);
};

template <unsigned int N, class Allocator>
struct ZComponentDescription {
    template <class T>
    struct MakeFunctions {
        static ZComponentBase *Create();
        static void Destroy(ZComponentBase *p);
        static void SetInstance(ZComponentBase *p);
    };
};

#if defined(OPENBLOOD_TARGET_PS2)
typedef char check_zcomponentproducerdata_size[(sizeof(ZComponentProducerData) == 0x38) ? 1 : -1];
typedef char check_zcomponentproducerdata_align[(__alignof__(ZComponentProducerData) == 4) ? 1 : -1];
#endif

// GetDependency indexes the 5-element id array at 0x08 with a scale of four
// bytes, and SetParent advances the one-byte count at 0x07. The probe is
// friended by the class so these checks can name the private members; every
// operand is unevaluated and emits neither data nor code.
struct ZComponentProducerDataChecks {
#if defined(OPENBLOOD_TARGET_PS2)
    typedef char check_zcomponentproducerdata_dependentids_offset[(((char *)&((ZComponentProducerData *)0)->m_DependentIds - (char *)0) == 0x08) ? 1 : -1];
    typedef char check_zcomponentproducerdata_dependentid_size[(sizeof(((ZComponentProducerData *)0)->m_DependentIds[0]) == 0x04) ? 1 : -1];
    typedef char check_zcomponentproducerdata_dependencysize_offset[(((char *)&((ZComponentProducerData *)0)->m_DependencySize - (char *)0) == 0x07) ? 1 : -1];
    typedef char check_zcomponentproducerdata_dependencysize_size[(sizeof(((ZComponentProducerData *)0)->m_DependencySize) == 0x01) ? 1 : -1];

    typedef char check_zcomponentproducerdata_isinitialized_offset[(((char *)&((ZComponentProducerData *)0)->m_IsInitialized - (char *)0) == 0x1C) ? 1 : -1];
    typedef char check_zcomponentproducerdata_next_offset[(((char *)&((ZComponentProducerData *)0)->m_pNext - (char *)0) == 0x28) ? 1 : -1];
    typedef char check_zcomponentproducerdata_creator_offset[(((char *)&((ZComponentProducerData *)0)->m_pCreator - (char *)0) == 0x2C) ? 1 : -1];
    typedef char check_zcomponentproducerdata_destructor_offset[(((char *)&((ZComponentProducerData *)0)->m_pDestructor - (char *)0) == 0x30) ? 1 : -1];
    typedef char check_zcomponentproducerdata_setinstance_offset[(((char *)&((ZComponentProducerData *)0)->m_pSetInstance - (char *)0) == 0x34) ? 1 : -1];
#endif
};

#endif
