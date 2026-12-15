#ifndef OPENBLOOD_INCLUDE_ENGINE_ZSTDLIB_ZARRAY_H
#define OPENBLOOD_INCLUDE_ENGINE_ZSTDLIB_ZARRAY_H

#include "common/containers/block_array.h"
#include "openblood/crt.h"

struct ZBlockArrayItemAddress {
    void *address;
};

inline void *operator new(size_t, ZBlockArrayItemAddress item) throw() { return item.address; }

template <class T>
class ZBlockArrayBase2 : public ZBlockArrayBase {
public:
    virtual ~ZBlockArrayBase2() { Cleanup(); }

    T &operator[](const uint32 index) { return *reinterpret_cast<T *>(GetItemAddress(index)); }
    const T &operator[](const uint32 index) const { return *reinterpret_cast<const T *>(GetItemAddress(index)); }

protected:
    explicit ZBlockArrayBase2(const uint32 block_size_exhibitor)
        : ZBlockArrayBase(sizeof(T), block_size_exhibitor) {}

private:
    virtual void Construct(void *address) const {
        ZBlockArrayItemAddress item = { address };
        new (item) T;
    }
    virtual void Destruct(void *address) const { static_cast<T *>(address)->~T(); }
    virtual void Copy(void *to, const void *from) const {
        ZBlockArrayItemAddress item = { to };
        new (item) T(*static_cast<const T *>(from));
    }
};

template <class T, uint32 block_size_exhibitor>
class ZBlockArray : public ZBlockArrayBase2<T> {
protected:
    ZBlockArray() : ZBlockArrayBase2<T>(block_size_exhibitor) {}
};

template <class T>
class ZArray : public ZBlockArray<T, 5> {
public:
    ZArray() {}

    uint32 Count() const { return this->GetSize(); }
    T &Get(const uint32 index) {
        return *static_cast<T *>(this->GetItem(index));
    }
    void Add(T Element) { Get(this->GetSize()) = Element; }
    void RemoveByIdx(const uint32 index) {
        const uint32 new_size = this->GetSize() - 1;
        for (uint32 c = index; c < new_size; c++)
            Get(c) = Get(c + 1);
        this->Resize(new_size);
    }
    virtual ~ZArray() {}
};

#endif
