#ifndef OPENBLOOD_INCLUDE_COMMON_BASIC_ZFACTORY_H
#define OPENBLOOD_INCLUDE_COMMON_BASIC_ZFACTORY_H

#include "openblood/engine_types.h"
#include "common/basic/zcomponent.h"
#include "openblood/crt.h"

template <class TProduct, class TProductId, int THashSize, class TDescription, class TCreator>
struct ZProductDescription {
    typedef TProduct Product;
    typedef TProductId ProductId;
    typedef TDescription Description;
    typedef TCreator Creator;

    enum { HashSize = THashSize };
};

template <class T>
class ZFactory : private NotCopyable {
public:
    ~ZFactory() {}

    typedef typename T::ProductDescription ProductDescription;
    typedef typename ProductDescription::ProductId ProductId;
    typedef typename ProductDescription::Description Description;
    typedef T *(*CreateFunction)(Description &);

    struct ProducerData : public Description {
        ProducerData(ProductId productId, const Description &description, CreateFunction pCreator)
            : Description(description), m_ProductId(productId), m_pCreator(pCreator) {
        }

        ProductId m_ProductId;
        CreateFunction m_pCreator;
        ProducerData *m_pNext;
    };

    bool Add(ProducerData *p) {
        if (!Find(p->m_ProductId)) {
            ProducerData *&pFirst = GetData(p->m_ProductId);
            p->m_pNext = pFirst;
            pFirst = p;
            return true;
        }
        return false;
    }

    ProducerData *Find(ProductId productId) {
        for (ProducerData *p = GetData(productId); p; p = p->m_pNext) {
            if (Equals(p->m_ProductId, productId)) {
                return p;
            }
        }
        return 0;
    }

    struct Iterator {
        Iterator(ProducerData *p, ZFactory &factory, unsigned int hashIndex)
            : m_p(p), m_HashIndex(hashIndex), m_Factory(factory) {
        }

        ProducerData &operator*() { return *m_p; }
        ProducerData *operator->() { return m_p; }
        Iterator &operator++() {
            m_Factory.Next(m_p, m_HashIndex);
            return *this;
        }
        bool operator==(const Iterator &other) const { return m_p == other.m_p; }
        bool operator!=(const Iterator &other) const { return m_p != other.m_p; }

    private:
        ProducerData *m_p;
        unsigned int m_HashIndex;
        ZFactory &m_Factory;
    };

    Iterator Begin();

    Iterator End();

    void Next(ProducerData *&p, unsigned int &index);

private:
    ProducerData *&GetData(ProductId productId) {
        return m_DataMap[Hash(productId) % ProductDescription::HashSize];
    }

    bool Equals(const char *a, const char *b) { return strcmp(a, b) == 0; }

    template <class TId>
    bool Equals(TId a, TId b) { return a == b; }

    unsigned int Hash(const char *t) {
        unsigned long hash = 0;
        while (*t) {
            hash = hash * 5 + *t++;
        }
        return hash;
    }

    template <class TId>
    unsigned int Hash(TId productId) { return productId; }

    ProducerData *m_DataMap[ProductDescription::HashSize];
};

template <class T>
typename ZFactory<T>::Iterator ZFactory<T>::End() {
    return Iterator(0, *this, ProductDescription::HashSize);
}

template <class T>
typename ZFactory<T>::Iterator ZFactory<T>::Begin() {
    unsigned int index = 0;
    while (index < ProductDescription::HashSize && !m_DataMap[index]) {
        ++index;
    }
    if (index < ProductDescription::HashSize) {
        Iterator it(m_DataMap[index], *this, index);
        return it;
    }
    return End();
}

template <class T>
void ZFactory<T>::Next(ProducerData *&p, unsigned int &index) {
    if (!p) {
        return;
    }
    p = p->m_pNext;
    if (p) {
        return;
    }
    for (++index; index < ProductDescription::HashSize && !m_DataMap[index]; ++index) {
    }
    if (index < ProductDescription::HashSize) {
        p = m_DataMap[index];
    }
}

#endif
