#ifndef OPENBLOOD_INCLUDE_COMMON_BASIC_ZFUNCTOR_H
#define OPENBLOOD_INCLUDE_COMMON_BASIC_ZFUNCTOR_H

#include "openblood/engine_types.h"
#include "common/zstl/vectorS"
#include "common/zstl/zstlstring.h"

class IFunctor {
public:
    virtual void operator()() const = 0;
};

template <class T, class P1, class R>
class TFunctor : public IFunctor {
public:
    typedef R (T::*Function)();
    typedef R (T::*Function1)(P1);

    TFunctor(T &object, Function pFunction)
        : m_Object(object), m_pFunction(pFunction) {
        m_pFunction2 = 0;
    }
    TFunctor(T &object, Function1 pFunction)
        : m_Object(object), m_pFunction(0) {
        m_pFunction2 = pFunction;
    }

    virtual void operator()() const;
    virtual void operator()(P1 _pParameter) const;

private:
    T &m_Object;             // 0x04 object the functor calls into
    Function m_pFunction;    // 0x08 member function without parameters
    Function1 m_pFunction2;  // 0x10 member function taking one parameter
};

namespace SoundObject {

template <class T, class Alloc>
class HooksContainer : public std::vectorS<T, 8> {
};

}

template <template <class, class> class Container, template <class> class Allocator>
class TFunctorList {
public:
    bool add(IFunctor *_functor);
    void clear();

    void operator()() const {
        IFunctor *const *end = m_Container.end();
        for (IFunctor *const *i = m_Container.begin(); i != end; ++i)
            (**i)();
    }

private:
    Container<IFunctor *, Allocator<IFunctor *> > m_Container;  // 0x00
};

typedef TFunctorList<SoundObject::HooksContainer, std::allocator> Hooks;

#endif
