#ifndef OPENBLOOD_INCLUDE_ENGINE_ZSTDLIB_ZENGINECOMPONENTS_H
#define OPENBLOOD_INCLUDE_ENGINE_ZSTDLIB_ZENGINECOMPONENTS_H

#include "openblood/engine_types.h"
#include "common/basic/zcomponent.h"
#include "common/basic/zcomponentproducer.h"

// Slot layout from _ZTV10ZComponentI...: the destructor slots hold
// __cxa_pure_virtual, so the template destructor is pure and defined only for
// the base-object destructor its subclasses call.
template <class Component, class Description>
class ZComponent : public ZComponentBase {
public:
    virtual ~ZComponent() = 0;

protected:
    virtual void InitializeComponent();
};

// _ZTV21ZRuntimeComponentBase: 6 slots, the inherited five plus NukeAndRestart.
class ZRuntimeComponentBase
    : public ZComponent<ZRuntimeComponentBase,
          ZComponentDescription<0, ZComponentDefaultAllocator> > {
public:
    static const char *ComponentId();
    virtual void NukeAndRestart();
};

// _ZTV20ZGlobalComponentBase: same shape as ZRuntimeComponentBase, global heap.
class ZGlobalComponentBase
    : public ZComponent<ZGlobalComponentBase,
          ZComponentDescription<1, ZGlobalComponentAllocator> > {
public:
    static const char *ComponentId();
    virtual void NukeAndRestart();
};

// _ZTV22ZStandardComponentBase: the five inherited slots, no new virtuals.
class ZStandardComponentBase
    : public ZComponent<ZStandardComponentBase,
          ZComponentDescription<0, ZComponentDefaultAllocator> > {
};

// One manager instance per component base class; the manager owns the
// registered component list it inherits from ZComponentManagerBase.
template <class Base>
class ZComponentManager : public ZComponentManagerBase {
public:
    ZComponentManager() { m_pInstance = this; }
    virtual ~ZComponentManager();

    static ZComponentManager &Instance() { return *m_pInstance; }

    static ZComponentManager *m_pInstance;

private:
    virtual void InitializeComponent();
};

typedef char check_zruntimecomponentbase_size[(sizeof(void *) != 4 || (sizeof(ZRuntimeComponentBase) == 0x10)) ? 1 : -1];
typedef char check_zcomponentmanager_size[(sizeof(void *) != 4 || (sizeof(ZComponentManager<ZRuntimeComponentBase>) == 0x18)) ? 1 : -1];

#endif
