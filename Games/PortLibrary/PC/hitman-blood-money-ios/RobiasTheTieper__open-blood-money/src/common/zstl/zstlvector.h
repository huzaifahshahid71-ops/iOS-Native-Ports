#ifndef OPENBLOOD_INCLUDE_COMMON_ZSTL_ZSTLVECTOR_H
#define OPENBLOOD_INCLUDE_COMMON_ZSTL_ZSTLVECTOR_H

#include "common/zstl/zstlstring.h"
#include "common/zstl/zstlalgo.h"
#include "openblood/crt.h"

#if !defined(OPENBLOOD_MINIMAL_STD_VECTOR)
#define OPENBLOOD_MINIMAL_STD_VECTOR
#ifndef OPENBLOOD_PLACEMENT_NEW
#define OPENBLOOD_PLACEMENT_NEW
inline void *operator new(size_t, void *__p) throw() { return __p; }
#endif

namespace std {

struct __true_type {};
struct __false_type {};

template <class T>
struct __type_traits {
    typedef __false_type has_trivial_assignment_operator;
    typedef __false_type has_trivial_destructor;
};

template <class T>
struct __type_traits<T *> {
    typedef __true_type has_trivial_assignment_operator;
    typedef __true_type has_trivial_destructor;
};

template <class OutputIter, class Size, class T>
inline OutputIter fill_n(OutputIter __first, Size __n, const T &__val) {
    for (; __n > 0; --__n, ++__first)
        *__first = __val;
    return __first;
}

template <class T1, class T2>
inline void _Construct(T1 *__p, const T2 &__val) {
    new (__p) T1(__val);
}

template <class T>
inline void _Destroy(T *__pointer) {
    __pointer->~T();
}

template <class ForwardIter>
inline void __destroy_aux(ForwardIter __first, ForwardIter __last, const __false_type &) {
    for (; __first != __last; ++__first)
        _Destroy(&*__first);
}

template <class ForwardIter>
inline void __destroy_aux(ForwardIter, ForwardIter, const __true_type &) {}

template <class ForwardIter, class T>
inline void __destroy(ForwardIter __first, ForwardIter __last, T *) {
    typedef typename __type_traits<T>::has_trivial_destructor _Trivial_destructor;
    __destroy_aux(__first, __last, _Trivial_destructor());
}

template <class T>
inline void _Destroy(T *__first, T *__last) {
    __destroy(__first, __last, __first);
}

template <class InputIter, class ForwardIter>
inline ForwardIter __uninitialized_copy(InputIter __first, InputIter __last, ForwardIter __result, const __false_type &) {
    ForwardIter __cur = __result;
    for (; __first != __last; ++__first, ++__cur)
        _Construct(&*__cur, *__first);
    return __cur;
}

template <class ForwardIter, class Size, class T>
inline ForwardIter __uninitialized_fill_n(ForwardIter __first, Size __n, const T &__x, const __false_type &) {
    ForwardIter __cur = __first;
    for (; __n > 0; --__n, ++__cur)
        _Construct(&*__cur, __x);
    return __cur;
}

template <class InputIter, class OutputIter>
inline OutputIter __copy_ptrs(InputIter __first, InputIter __last, OutputIter __result, const __false_type &) {
    return __copy(__first, __last, __result, random_access_iterator_tag(), static_cast<int *>(0));
}

template <class InputIter, class OutputIter>
inline OutputIter __copy_ptrs(InputIter __first, InputIter __last, OutputIter __result, const __true_type &) {
    return static_cast<OutputIter>(__copy_trivial(__first, __last, __result));
}

template <class T, class Alloc>
struct _Vector_base {
    _Vector_base(const Alloc &__a) : m_pStart(0), m_pFinish(0), m_EndOfStorage(0, __a) {}
    ~_Vector_base() {
        if (m_pStart != 0)
            m_EndOfStorage.deallocate(m_pStart, m_EndOfStorage.m_pData - m_pStart);
    }

    T *m_pStart;                          // 0x0
    T *m_pFinish;                         // 0x4
    _AllocProxy<T, Alloc> m_EndOfStorage; // 0x8
};

template <class T, class Alloc>
class vector : public _Vector_base<T, Alloc> {
public:
    using _Vector_base<T, Alloc>::m_pStart;
    using _Vector_base<T, Alloc>::m_pFinish;
    using _Vector_base<T, Alloc>::m_EndOfStorage;

    typedef T value_type;
    typedef T *iterator;
    typedef typename __type_traits<T>::has_trivial_assignment_operator _TrivialAss;
    typedef typename __type_traits<T>::has_trivial_assignment_operator _IsPODType;

    explicit vector(const Alloc &__a = Alloc()) : _Vector_base<T, Alloc>(__a) {}
    ~vector() { _Destroy(m_pStart, m_pFinish); }

    iterator begin() { return m_pStart; }
    iterator end() { return m_pFinish; }
    const T *begin() const { return m_pStart; }
    const T *end() const { return m_pFinish; }
    unsigned int size() const { return m_pFinish - m_pStart; }
    T &operator[](unsigned int index) { return *(begin() + index); }
    const T &operator[](unsigned int index) const { return *(begin() + index); }
    void clear() { erase(begin(), end()); }

    void push_back(const T &x) {
        if (m_pFinish != m_EndOfStorage.m_pData) {
            _Construct(m_pFinish, x);
            ++m_pFinish;
        } else {
            _M_insert_overflow(m_pFinish, x, _IsPODType(), 1, true);
        }
    }

    iterator erase(iterator __position) {
        if (__position + 1 != end())
            __copy_ptrs(__position + 1, m_pFinish, __position, _TrivialAss());
        --m_pFinish;
        _Destroy(m_pFinish);
        return __position;
    }

    iterator erase(iterator __first, iterator __last) {
        T *__i = __copy_ptrs(__last, m_pFinish, __first, _TrivialAss());
        _Destroy(__i, m_pFinish);
        m_pFinish = __i;
        return __first;
    }

    void resize(unsigned int newSize) { resize(newSize, T()); }
    void resize(unsigned int newSize, const T &x) {
        if (newSize < size())
            m_pFinish = m_pStart + newSize;
        else
            _M_fill_insert(m_pFinish, newSize - size(), x);
    }

    void _M_fill_insert(T *position, unsigned int n, const T &x);

    void _M_insert_overflow(T *__position, const T &__x, const __true_type &, unsigned int __fill_len, bool __atend) {
        const unsigned int __old_size = size();
        const unsigned int __len = __old_size + max(__old_size, __fill_len);
        T *__new_start = m_EndOfStorage.allocate(__len);
        T *__new_finish = static_cast<T *>(__copy_trivial(m_pStart, __position, __new_start));
        __new_finish = fill_n(__new_finish, __fill_len, __x);
        if (!__atend)
            __new_finish = static_cast<T *>(__copy_trivial(__position, m_pFinish, __new_finish));
        _M_clear();
        _M_set(__new_start, __new_finish, __new_start + __len);
    }

    void _M_insert_overflow(T *__position, const T &__x, const __false_type &, unsigned int __fill_len, bool __atend) {
        const unsigned int __old_size = size();
        const unsigned int __len = __old_size + max(__old_size, __fill_len);
        T *__new_start = m_EndOfStorage.allocate(__len);
        T *__new_finish = __new_start;
        __new_finish = __uninitialized_copy(m_pStart, __position, __new_start, __false_type());
        if (__fill_len == 1) {
            _Construct(__new_finish, __x);
            ++__new_finish;
        } else
            __new_finish = __uninitialized_fill_n(__new_finish, __fill_len, __x, __false_type());
        if (!__atend)
            __new_finish = __uninitialized_copy(__position, m_pFinish, __new_finish, __false_type());
        _M_clear();
        _M_set(__new_start, __new_finish, __new_start + __len);
    }

    void _M_clear() {
        _Destroy(m_pStart, m_pFinish);
        m_EndOfStorage.deallocate(m_pStart, m_EndOfStorage.m_pData - m_pStart);
    }

    void _M_set(T *__s, T *__f, T *__e) {
        m_pStart = __s;
        m_pFinish = __f;
        m_EndOfStorage.m_pData = __e;
    }
};

inline void *__copy_trivial_backward(const void *__first, const void *__last, void *__result) {
    const int _Num = static_cast<const char *>(__last) - static_cast<const char *>(__first);
    return (_Num > 0) ? memmove(static_cast<char *>(__result) - _Num, __first, _Num) : __result;
}

#ifndef OPENBLOOD_STD_FILL
#define OPENBLOOD_STD_FILL
template <class ForwardIter, class T>
inline void fill(ForwardIter __first, ForwardIter __last, const T &__val) {
    for (; __first != __last; ++__first)
        *__first = __val;
}
#endif

template <class T, class Alloc>
void vector<T, Alloc>::_M_fill_insert(T *__position, unsigned int __n, const T &__x) {
    if (__n != 0) {
        if (static_cast<unsigned int>(m_EndOfStorage.m_pData - m_pFinish) >= __n) {
            T __x_copy = __x;
            const unsigned int __elems_after = m_pFinish - __position;
            T *__old_finish = m_pFinish;
            if (__elems_after > __n) {
                __copy_trivial(m_pFinish - __n, m_pFinish, m_pFinish);
                m_pFinish += __n;
                __copy_trivial_backward(__position, __old_finish - __n, __old_finish);
                fill(__position, __position + __n, __x_copy);
            } else {
                fill_n(m_pFinish, __n - __elems_after, __x_copy);
                m_pFinish += __n - __elems_after;
                __copy_trivial(__position, __old_finish, m_pFinish);
                m_pFinish += __elems_after;
                fill(__position, __old_finish, __x_copy);
            }
        } else {
            _M_insert_overflow(__position, __x, _IsPODType(), __n, false);
        }
    }
}

}
#endif

#endif
