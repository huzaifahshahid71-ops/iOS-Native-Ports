#ifndef OPENBLOOD_INCLUDE_ENGINE_ENGINEDATA_EXCHANGE_TEMPLATES_H
#define OPENBLOOD_INCLUDE_ENGINE_ENGINEDATA_EXCHANGE_TEMPLATES_H

#include "engine/serializerlib/serializerstream.h"

template <class T> struct ExchangePropertyType {
    typedef ZSerializable DataType;
    static const ISerializerStream::EPropertyType Value = ISerializerStream::PT_Object;
};

template <> struct ExchangePropertyType<bool> {
    typedef bool DataType;
    static const ISerializerStream::EPropertyType Value = ISerializerStream::PT_Bool;
};

template <> struct ExchangePropertyType<int> {
    typedef int DataType;
    static const ISerializerStream::EPropertyType Value = ISerializerStream::PT_Int32;
};

template <> struct ExchangePropertyType<unsigned int> {
    typedef unsigned int DataType;
    static const ISerializerStream::EPropertyType Value = ISerializerStream::PT_UInt32;
};

template <> struct ExchangePropertyType<float> {
    typedef float DataType;
    static const ISerializerStream::EPropertyType Value = ISerializerStream::PT_Float32;
};

template <> struct ExchangePropertyType<const char *> {
    typedef const char *DataType;
    static const ISerializerStream::EPropertyType Value = ISerializerStream::PT_String;
};

template <class T> void ISerializerStream::Exchange(ZToken token, T &value) {
    typename ExchangePropertyType<T>::DataType &data = value;
    ExchangeHeader(token, ExchangePropertyType<T>::Value);
    ExchangeData(data);
    ExchangeFooter(ExchangePropertyType<T>::Value);
}

#if !defined(OPENBLOOD_TARGET_PS2)
template <> void ISerializerStream::Exchange<REF>(ZToken token, REF &value);
#endif

template <class T> void ISerializerStream::Exchange(const char *name, T &value) {
    ZToken token;
    token = GetToken(name);
    Exchange(token, value);
}

template <class T> void ISerializerStream::Exchange(ZTokenCache &cache_item, T &value) {
    ZToken token;
    token = GetToken(cache_item);
    Exchange(token, value);
}

template <class T> void ISerializerStream::ExchangeArray(ZToken token, T *address, uint32 amount) {
    BeginArray(token, amount);
    for (uint32 index = 0; index < amount; index++) {
        Exchange(token, address[index]);
    }
    EndArray();
}

template <class T> void ISerializerStream::ExchangeArray(const char *name, T *address, uint32 amount) {
    ZToken token;
    token = GetToken(name);
    ExchangeArray(token, address, amount);
}

#endif
