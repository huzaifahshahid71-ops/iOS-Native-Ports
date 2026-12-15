#ifndef OPENBLOOD_INCLUDE_COMMON_BASIC_ZCOMPONENT_H
#define OPENBLOOD_INCLUDE_COMMON_BASIC_ZCOMPONENT_H

#include "openblood/engine_types.h"

struct NotCopyable {};

// Intrusive list node shared by every component; the slot order follows
// _ZTV14ZComponentBase and slot 4 is pure.
class ZComponentBase : private NotCopyable {
    friend class ZComponentManagerBase;
    friend class ZComponentGlobalList;

public:
    ZComponentBase();
    virtual ~ZComponentBase();
    virtual void TestSetUp();
    virtual void TestTearDown();

protected:
    virtual void InitializeComponent() = 0;

private:
    ZComponentBase *m_pNext;   // 0x4
    ZComponentBase *m_pPrev;   // 0x8

protected:
    uint32 m_ComponentId;      // 0xc
};

// Owns the list of components registered with it.
class ZComponentManagerBase : public ZComponentBase {
public:
    ZComponentManagerBase();
    virtual ~ZComponentManagerBase() {}
    void Add(ZComponentBase *pComponent);

private:
    ZComponentBase *m_pFirst;  // 0x10
    ZComponentBase *m_pLast;   // 0x14
};

template <class Component, class Base>
class ZComponentSingleton : public Base {
public:
    ZComponentSingleton() { m_pInstance = static_cast<Component *>(this); }
    ~ZComponentSingleton() { m_pInstance = 0; }

    static Component &Instance() { return *m_pInstance; }
    static bool Exists() { return m_pInstance != 0; }

    static Component *m_pInstance;
};

typedef char check_zcomponentbase_size[(sizeof(void *) != 4 || (sizeof(ZComponentBase) == 0x10)) ? 1 : -1];
typedef char check_zcomponentmanagerbase_size[(sizeof(void *) != 4 || (sizeof(ZComponentManagerBase) == 0x18)) ? 1 : -1];

#endif
