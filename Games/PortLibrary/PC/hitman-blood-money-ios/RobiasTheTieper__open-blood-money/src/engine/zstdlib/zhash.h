#ifndef OPENBLOOD_INCLUDE_ENGINE_ZSTDLIB_ZHASH_H
#define OPENBLOOD_INCLUDE_ENGINE_ZSTDLIB_ZHASH_H

#include "openblood/engine_types.h"
#include "openblood/crt.h"
#include "engine/zstdlib/zstring.h"

class ZHashBase {
public:
    virtual void SetSize(uint32 lSize) = 0;
    virtual ~ZHashBase();
    virtual const void *GetArray() const = 0;
    virtual uint32 NodeSize() = 0;
    uint32 Count() const { return m_lCount; }

protected:
    ZHashBase(uint32 lMinSize);

    uint32 hf1(uint32 iSeed) const;
    uint32 hf2(uint32 iSeed) const;
    void Grow();

    uint32 *m_aTaken;           // 0x04
    uint32 m_lSize;             // 0x08
    uint32 m_lMinSize;          // 0x0c
    uint32 m_lCount;            // 0x10
    uint32 m_lLongestSequence;  // 0x14
};

typedef char check_zhashbase_size[(sizeof(void *) != 4 || (sizeof(ZHashBase) == 0x18)) ? 1 : -1];

template <class Key, class Value> struct _SHashNode {
    Key m_Key;
    Value m_Value;
};

template <class Key, class Value> class ZHash : public ZHashBase {
public:
    ZHash(uint32 lMinSize);
    virtual ~ZHash();
    void Clear();
    Value *Get(const Key &key) const;
    _SHashNode<Key, Value> *Find(const Key &key) const;
    bool Put(const Key &key, Value value, bool grow);
    uint32 First(const Key **key, const Value **value) const;
    uint32 Next(uint32 index, const Key **key, const Value **value) const;
protected:
    _SHashNode<Key, Value> *Next(uint32 &index) const;
    virtual void SetSize(uint32 lSize);
    virtual const void *GetArray() const;
    virtual uint32 NodeSize();
    virtual void IntValue(const Key &key, uint32 &high, uint32 &low) const = 0;
    virtual bool Equals(const Key &left, const Key &right) const;
private:
    _SHashNode<Key, Value> *m_pArray;
    mutable float m_fLoad;
};

template <class Value> class ZIntHash : public ZHash<int32, Value> {
public:
    ZIntHash(uint32 lMinSize);
    virtual ~ZIntHash() {}
protected:
    virtual void IntValue(const int32 &key, uint32 &high, uint32 &low) const;
};

template <class Key, class Value>
ZHash<Key, Value>::~ZHash() {
    delete[] m_pArray;
}

template <class Key, class Value>
ZHash<Key, Value>::ZHash(uint32 lMinSize) : ZHashBase(lMinSize) {
    m_fLoad = 0.0f;
    m_pArray = 0;
    Clear();
}

template <class Key, class Value>
bool ZHash<Key, Value>::Equals(const Key &left, const Key &right) const {
    return left == right;
}

template <class Key, class Value>
const void *ZHash<Key, Value>::GetArray() const {
    return m_pArray;
}

template <class Key, class Value>
uint32 ZHash<Key, Value>::NodeSize() {
    return sizeof(_SHashNode<Key, Value>);
}

template <class Value>
void ZIntHash<Value>::IntValue(const int32 &key, uint32 &high, uint32 &low) const {
    high = low = key;
}

template <class Key, class Value>
bool ZHash<Key, Value>::Put(const Key &key, Value value, bool grow) {
    if (grow && m_lCount >= m_lSize) {
        Grow();
    }
    uint32 high, low;
    uint32 probes = 0;
    IntValue(key, high, low);
    uint32 index = hf1(high);
    uint32 step = hf2(low);
    _SHashNode<Key, Value> *node = Find(key);
    if (node) {
        node->m_Value = value;
        return true;
    }
    while ((m_aTaken[index >> 5] & (1 << (index & 31))) && !Equals(m_pArray[index].m_Key, key)) {
        index = (index + step) & (m_lSize - 1);
        ++probes;
        if (probes > m_lSize) {
            if (grow) {
                Grow();
                Put(key, value, true);
            } else {
                return false;
            }
        }
    }
    if (m_lLongestSequence < probes) {
        m_lLongestSequence = probes;
    }
    m_fLoad = m_fLoad * 0.9f + probes * 0.1f;
    m_pArray[index].m_Key = key;
    m_pArray[index].m_Value = value;
    if (!(m_aTaken[index >> 5] & (1 << (index & 31)))) {
        m_aTaken[index >> 5] |= 1 << (index & 31);
        ++m_lCount;
    }
    return true;
}

template <class Key, class Value>
_SHashNode<Key, Value> *ZHash<Key, Value>::Find(const Key &key) const {
    uint32 high, low;
    uint32 probes = 0;
    IntValue(key, high, low);
    uint32 index = hf1(high);
    uint32 step = hf2(low);
    while (!(m_aTaken[index >> 5] & (1 << (index & 31))) || !Equals(m_pArray[index].m_Key, key)) {
        index = (index + step) & (m_lSize - 1);
        if (probes > m_lLongestSequence) {
            return 0;
        }
        ++probes;
    }
    _SHashNode<Key, Value> *node = 0;
    if (m_aTaken[index >> 5] & (1 << (index & 31))) {
        m_fLoad = m_fLoad * 0.9f + probes * 0.1f;
        node = &m_pArray[index];
    }
    return node;
}

template <class Key, class Value>
Value *ZHash<Key, Value>::Get(const Key &key) const {
    _SHashNode<Key, Value> *node = Find(key);
    return node ? &node->m_Value : 0;
}

template <class Key, class Value>
uint32 ZHash<Key, Value>::First(const Key **key, const Value **value) const {
    return Next(0, key, value);
}

template <class Key, class Value>
uint32 ZHash<Key, Value>::Next(uint32 index, const Key **key, const Value **value) const {
    _SHashNode<Key, Value> *node = Next(index);
    if (node) {
        *key = &node->m_Key;
        if (value) {
            *value = &node->m_Value;
        }
        return index;
    }
    return 0;
}

template <class Key, class Value>
_SHashNode<Key, Value> *ZHash<Key, Value>::Next(uint32 &index) const {
    while (index < m_lSize) {
        if (m_aTaken[index >> 5] & (1 << (index & 31))) {
            return &m_pArray[index++];
        }
        ++index;
    }
    return 0;
}

template <class Key, class Value> void ZHash<Key, Value>::Clear() {
    if (m_lSize != m_lMinSize) {
        if (m_lSize) {
            delete[] m_pArray;
            delete[] m_aTaken;
        }
        m_pArray = new _SHashNode<Key, Value>[m_lMinSize];
        m_aTaken = new uint32[m_lMinSize >> 5];
        m_lSize = m_lMinSize;
    }
    m_lCount = 0;
    m_lLongestSequence = 0;
    memset(m_pArray, 0, m_lSize * sizeof(_SHashNode<Key, Value>));
    memset(m_aTaken, 0, (m_lSize >> 5) * sizeof(uint32));
}

template <class Key, class Value>
void ZHash<Key, Value>::SetSize(uint32 lSize) {
    if (lSize < m_lCount) {
        return;
    }
    uint32 remaining = m_lCount;
    m_fLoad = 0.0f;
    m_lSize = lSize;
    m_lCount = 0;
    m_lLongestSequence = 0;
    _SHashNode<Key, Value> *oldArray = m_pArray;
    uint32 *oldTaken = m_aTaken;
    m_pArray = new _SHashNode<Key, Value>[m_lSize];
    memset(m_pArray, 0, m_lSize * sizeof(_SHashNode<Key, Value>));
    m_aTaken = new uint32[m_lSize >> 5];
    memset(m_aTaken, 0, (m_lSize >> 5) * sizeof(uint32));
    uint32 index = 0;
    while (remaining) {
        while (!(oldTaken[index >> 5] & (1 << (index & 31)))) {
            ++index;
        }
        Put(oldArray[index].m_Key, oldArray[index].m_Value, false);
        ++index;
        --remaining;
    }
    delete[] oldArray;
    delete[] oldTaken;
}

void StrToI64(const char *const &Key, uint32 &lHigh, uint32 &lLow);

template <class Value> class ZPStrHash : public ZHash<const char *, Value> {
public:
    ZPStrHash(uint32 lMinSize);
    virtual ~ZPStrHash();
protected:
    virtual void IntValue(const char *const &key, uint32 &high, uint32 &low) const;
    virtual bool Equals(const char *const &left, const char *const &right) const;
};

template <class Value> inline ZPStrHash<Value>::~ZPStrHash() {}

template <class Value>
inline ZPStrHash<Value>::ZPStrHash(uint32 lMinSize) : ZHash<const char *, Value>(lMinSize) {}

template <class Value>
void ZPStrHash<Value>::IntValue(const char *const &key, uint32 &high, uint32 &low) const {
    StrToI64(key, high, low);
}

struct MYSTR;

template <class Value> class ZStrHash : public ZHash<MYSTR, Value> {
public:
    ZStrHash(uint32 lMinSize) : ZHash<MYSTR, Value>(lMinSize) {}
    virtual ~ZStrHash() {}
protected:
    virtual void IntValue(const MYSTR &key, uint32 &high, uint32 &low) const;
    virtual bool Equals(const MYSTR &left, const MYSTR &right) const;
};

template <class Value>
void ZStrHash<Value>::IntValue(const MYSTR &key, uint32 &high, uint32 &low) const {
    const char *szKey = key;
    StrToI64(szKey, high, low);
}

template <class Value>
bool ZStrHash<Value>::Equals(const MYSTR &left, const MYSTR &right) const {
    return strcmp(left, right) == 0;
}

template <class Value>
bool ZPStrHash<Value>::Equals(const char *const &k1, const char *const &k2) const {
    return strcmp(k1, k2) == 0;
}

#if defined(OPENBLOOD_TARGET_PS2)
typedef char check_zinthash_size[sizeof(ZIntHash<uint32>) == 0x20 ? 1 : -1];
#endif

#endif
