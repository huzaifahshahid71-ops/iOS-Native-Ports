#ifndef OPENBLOOD_INCLUDE_ENGINE_SYSTEM_ZASSERT_H
#define OPENBLOOD_INCLUDE_ENGINE_SYSTEM_ZASSERT_H

#define ZASSERT(expression) \
    do { \
        if (!(expression)) { \
        } \
    } while (0)

#define ZTRACE(...) \
    while (0) { \
    }

#endif
