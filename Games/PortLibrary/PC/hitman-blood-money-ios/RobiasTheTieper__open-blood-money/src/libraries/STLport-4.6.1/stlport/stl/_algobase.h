#ifndef OPENBLOOD_INCLUDE_LIBRARIES_STLPORT_4_6_1_STLPORT_STL__ALGOBASE_H
#define OPENBLOOD_INCLUDE_LIBRARIES_STLPORT_4_6_1_STLPORT_STL__ALGOBASE_H

#include "openblood/crt.h"

namespace std {

inline void *__copy_trivial(const void *__first, const void *__last, void *__result) {
    return (__last == __first) ? __result : static_cast<char *>(memmove(__result, __first, static_cast<const char *>(__last) - static_cast<const char *>(__first))) + (static_cast<const char *>(__last) - static_cast<const char *>(__first));
}

}

#endif
