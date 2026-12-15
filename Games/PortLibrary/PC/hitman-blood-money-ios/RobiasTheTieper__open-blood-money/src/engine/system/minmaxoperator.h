#ifndef OPENBLOOD_INCLUDE_ENGINE_SYSTEM_MINMAXOPERATOR_H
#define OPENBLOOD_INCLUDE_ENGINE_SYSTEM_MINMAXOPERATOR_H

template <typename T> inline T ZMIN(T a, T b) { return b < a ? b : a; }
template <typename T> inline T ZMAX(T a, T b) { return b > a ? b : a; }

#endif
