#ifndef OPENBLOOD_INCLUDE_COMMON_ZSTL_ZSTLALGO_H
#define OPENBLOOD_INCLUDE_COMMON_ZSTL_ZSTLALGO_H

#include "libraries/STLport-4.6.1/stlport/stl/_iterator_base.h"

namespace std {

template <class RandomAccessIter, class T>
RandomAccessIter __find(RandomAccessIter __first, RandomAccessIter __last, const T &__val, const random_access_iterator_tag &) {
    int __trip_count = (__last - __first) >> 2;
    for (; __trip_count > 0; --__trip_count) {
        if (*__first == __val)
            return __first;
        ++__first;
        if (*__first == __val)
            return __first;
        ++__first;
        if (*__first == __val)
            return __first;
        ++__first;
        if (*__first == __val)
            return __first;
        ++__first;
    }
    switch (__last - __first) {
    case 3:
        if (*__first == __val)
            return __first;
        ++__first;
    case 2:
        if (*__first == __val)
            return __first;
        ++__first;
    case 1:
        if (*__first == __val)
            return __first;
        ++__first;
    case 0:
    default:
        return __last;
    }
}

template <class RandomAccessIter, class T>
RandomAccessIter find(RandomAccessIter __first, RandomAccessIter __last, const T &__val) {
    return __find(__first, __last, __val, random_access_iterator_tag());
}

template <class InputIter, class OutputIter, class T>
inline OutputIter remove_copy(InputIter __first, InputIter __last, OutputIter __result, const T &__val) {
    for (; __first != __last; ++__first)
        if (!(*__first == __val))
            *__result++ = *__first;
    return __result;
}

template <class ForwardIter, class T>
inline ForwardIter remove(ForwardIter __first, ForwardIter __last, const T &__val) {
    __first = find(__first, __last, __val);
    if (__first == __last)
        return __first;
    ForwardIter __next = __first;
    return remove_copy(++__next, __last, __first, __val);
}

#ifndef OPENBLOOD_STD_FILL
#define OPENBLOOD_STD_FILL
template <class ForwardIter, class T>
inline void fill(ForwardIter __first, ForwardIter __last, const T &__val) {
    for (; __first != __last; ++__first)
        *__first = __val;
}
#endif

template <class RandomAccessIter, class OutputIter, class Distance>
inline OutputIter __copy(RandomAccessIter __first, RandomAccessIter __last, OutputIter __result, const random_access_iterator_tag &, Distance *) {
    for (Distance __n = __last - __first; __n > 0; --__n) {
        *__result = *__first;
        ++__first;
        ++__result;
    }
    return __result;
}

}

#endif
