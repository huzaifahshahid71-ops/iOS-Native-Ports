#ifndef OPENBLOOD_INCLUDE_ENGINE_GEOMSEXTEND_ZFACTORYPRODUCER_H
#define OPENBLOOD_INCLUDE_ENGINE_GEOMSEXTEND_ZFACTORYPRODUCER_H

#include "engine/geomsbase/zgeom.h"
#include "engine/geomsbase/baseevent.h"
#include "engine/enginedata/eventbuffer.h"
#include "engine/globals/classinfo.h"
#include "common/basic/zfactory.h"

extern const char *g_pGeomName;
extern ZBaseGeom *g_pBaseGeom;

#include "engine/drawing/old/zolddrawarray.h"
#include "openblood/crt.h"

struct ZEventBufferTag {};

inline void *operator new(size_t lSize, ZEventBufferTag) {
    return ZEventBuffer::Instance().AllocEventRam(lSize);
}

template <class T, class NameType, class BaseGeomType>
T *znew_placement(void *pMemory, NameType pName, BaseGeomType pBaseGeom) {
    return new (pMemory) T(pName, pBaseGeom);
}

template <class T>
class ZFactoryProducer {
public:
    typedef typename T::ProductDescription ProductDescription;
    typedef ZFactory<typename ProductDescription::Product> Factory;
    typedef typename Factory::ProducerData ProducerData;

    ZFactoryProducer(typename Factory::ProductId productId, const typename Factory::Description &description)
        : m_Data(productId, description, &Create) {
        T::GetFactory().Add(&m_Data);
    }

    static ZGEOM *Create(ZGEOMCLASSINFO &classInfo);
    static ZBaseConRout *Create(ZROUTCLASSINFO &classInfo);

    ProducerData m_Data;
};

template <class T>
ZGEOM *ZFactoryProducer<T>::Create(ZGEOMCLASSINFO &) {
    ZGEOM *pGeom = ZGEOM::AllocExtraGeomHelper(sizeof(T));
    if (pGeom) {
        znew_placement<T, const char *, ZBaseGeom *>(pGeom, g_pGeomName, g_pBaseGeom);
    }
    return pGeom;
}

template <class T>
ZBaseConRout *ZFactoryProducer<T>::Create(ZROUTCLASSINFO &classInfo) {
    ZEventBufferTag eventBuffer;
    T *pEvent = new (eventBuffer) T;
    pEvent->InitBaseConRout(&classInfo);
    return pEvent;
}

#endif
