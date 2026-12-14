#ifndef OPENBLOOD_INCLUDE_ENGINE_GEOMSBASE_ZGEOMVALIDATOR_H
#define OPENBLOOD_INCLUDE_ENGINE_GEOMSBASE_ZGEOMVALIDATOR_H

#include "openblood/engine_types.h"

template <class T>
struct ZGeomValidator {
    static void SetTypeIDAndMask(TypeID Id, TypeID Mask);
};

template <class T>
void ZGeomValidator<T>::SetTypeIDAndMask(TypeID Id, TypeID Mask) {
    T::m_Id = Id;
    T::m_Mask = Mask;
}

#endif
