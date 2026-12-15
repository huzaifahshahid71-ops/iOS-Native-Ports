#ifndef OPENBLOOD_ZFACTORYPRODUCERPURE_H
#define OPENBLOOD_ZFACTORYPRODUCERPURE_H

#include "common/basic/zfactory.h"

class ZGEOM;
class ZLIGHT;
class ZPlayer;
class ZFONT;
class ZGEOMCLASSINFO;

template <class T>
class ZFactoryProducerPure {
public:
    typedef typename T::ProductDescription::Product Product;
    typedef ZFactory<Product> Factory;

    ZFactoryProducerPure(typename Factory::ProductId productId, const typename Factory::Description &info)
        : m_Data(productId, info, Create) {
        Product::GetFactory().Add(&m_Data);
    }

    static ZGEOM *Create(ZGEOMCLASSINFO &u);

    typename Factory::ProducerData m_Data;
};

template <class T>
ZGEOM *ZFactoryProducerPure<T>::Create(ZGEOMCLASSINFO &) {
    return 0;
}

#endif
