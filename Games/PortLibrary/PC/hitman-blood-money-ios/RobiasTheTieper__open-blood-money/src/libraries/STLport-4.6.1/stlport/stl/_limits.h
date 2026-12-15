#ifndef OPENBLOOD_INCLUDE_LIBRARIES_STLPORT_4_6_1_STLPORT_STL__LIMITS_H
#define OPENBLOOD_INCLUDE_LIBRARIES_STLPORT_4_6_1_STLPORT_STL__LIMITS_H

namespace std {

template <class T>
class numeric_limits;

template <>
class numeric_limits<float> {
public:
    static float max() { return 6.80564694e+38f; }
};

}

#endif
