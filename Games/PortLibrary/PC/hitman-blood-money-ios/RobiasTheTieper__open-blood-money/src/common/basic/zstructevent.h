#ifndef OPENBLOOD_INCLUDE_COMMON_BASIC_ZSTRUCTEVENT_H
#define OPENBLOOD_INCLUDE_COMMON_BASIC_ZSTRUCTEVENT_H

#include "openblood/engine_types.h"
#include "common/zstl/vectorS"
#include "common/zstl/zstlstring.h"

namespace StructEvent {

struct empty {
};

}

template <class Parameter, template <class, class> class ContainerT, template <class> class AllocT>
struct TStructEvent;

// Receiver registered on a struct event. The interface declares no destructor,
// so releasing a registration only frees its storage. The registration itself
// resolves the receiving object and member function through _HasClass and
// _HasClassFunction.
class IStructEventCall {
public:
    template <class, template <class, class> class, template <class> class>
    friend struct TStructEvent;

    virtual void operator()(void *pObject) = 0;
    virtual IStructEventCall *GetClone() const = 0;
    void SetOneShot(bool bOneShot) { m_bOneShot = bOneShot; }
    bool IsOneShot() const { return m_bOneShot; }
    bool HasClass(void *pClassAddress) const { return _HasClass(pClassAddress); }
    bool HasClassFunction(void *pObjectFunctionAddress) const { return _HasClassFunction(pObjectFunctionAddress); }

protected:
    virtual bool _HasClass(void *pClassAddress) const = 0;
    virtual bool _HasClassFunction(void *pObjectFunctionAddress) const = 0;

    bool m_bOneShot; // 0x4
};

namespace Audio {

namespace Events {

// Receiver table of a struct event: a fixed-capacity vector of the registered
// receivers. A new registration takes the front slot.
template <class T, class Alloc>
struct Container : std::vectorS<T, 1024> {
    Container() { this->m_iSize = 0; }

    void push_front(const T &value) {
        for (unsigned int i = this->m_iSize; i > 0; --i) {
            this->m_Data[i] = this->m_Data[i - 1];
        }
        this->m_Data[0] = value;
        ++this->m_iSize;
    }
};

}

}

// A struct event. The receiver container and its allocator are template
// parameters in the original declaration, which is the form the instantiated
// symbols carry.
template <class Parameter, template <class, class> class ContainerT, template <class> class AllocT>
struct TStructEvent {
    TStructEvent() : m_bEnabled(true), m_AbortEventLoop(false) {}
    ~TStructEvent() {
        ContainerT<IStructEventCall *, AllocT<IStructEventCall *> > &calls = m_EventCalls;
        IStructEventCall **end = calls.end();
        for (IStructEventCall **i = calls.begin(); i != end; ++i)
            delete *i;
        calls.clear();
    }

    template <class T, class P>
    IStructEventCall *AddReceiver(T &_classObject, P (T::*_pFunction)(), bool _topPriority);

    template <class T>
    bool RemoveReceiver(T &_classObject);

    void RemoveReceivers();
    void operator()(Parameter &_parameter);

protected:
    void _RemoveEvents();

private:
    ContainerT<IStructEventCall *, AllocT<IStructEventCall *> > m_EventCalls; // 0x0000
    bool m_bEnabled;                                                          // 0x1004
    bool m_AbortEventLoop;                                                    // 0x1005
};

template <class Parameter, template <class, class> class ContainerT, template <class> class AllocT>
void TStructEvent<Parameter, ContainerT, AllocT>::operator()(Parameter &_parameter) {
    _RemoveEvents();
    if (!m_bEnabled)
        return;
    m_AbortEventLoop = false;
    IStructEventCall **end = m_EventCalls.end();
    for (IStructEventCall **i = m_EventCalls.begin(); i != end; ++i) {
        if (m_AbortEventLoop) {
            m_AbortEventLoop = false;
            break;
        }
        if (!m_bEnabled)
            break;
        if (!*i)
            continue;
        (*i)->operator()(&_parameter);
        if (*i && (*i)->IsOneShot())
            *i = 0;
    }
    _RemoveEvents();
}

template <class Parameter, template <class, class> class ContainerT, template <class> class AllocT>
void TStructEvent<Parameter, ContainerT, AllocT>::RemoveReceivers() {
    IStructEventCall **end = m_EventCalls.end();
    for (IStructEventCall **i = m_EventCalls.begin(); i != end; ++i)
        delete *i;
    m_EventCalls.clear();
}

#endif
