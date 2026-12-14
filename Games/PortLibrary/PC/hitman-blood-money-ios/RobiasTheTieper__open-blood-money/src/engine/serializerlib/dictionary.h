#ifndef OPENBLOOD_INCLUDE_ENGINE_SERIALIZERLIB_DICTIONARY_H
#define OPENBLOOD_INCLUDE_ENGINE_SERIALIZERLIB_DICTIONARY_H

#include "common/basic/dictionary.h"

class ZInputStreamBase;
class ZOutputStreamBase;

class IDictionary_Serializerlib {
public:
    virtual ~IDictionary_Serializerlib() {}
    virtual void SaveAsPackedDictionary(ZOutputStreamBase &out) = 0;
    virtual void SaveAsTokenTable(ZOutputStreamBase &out) = 0;
};

class ZPackedDictionary_Serializerlib : public ZPackedDictionary {
public:
    ZPackedDictionary_Serializerlib() {}
    ZPackedDictionary_Serializerlib(const ZDictionary &dictionary) : ZPackedDictionary(dictionary) {}
    ZPackedDictionary_Serializerlib(const ZFastDictionary &dictionary) : ZPackedDictionary(dictionary) {}
    void Load(ZInputStreamBase &in);
    void Save(ZOutputStreamBase &out);
};

class ZTokenTable_Serializerlib : public ZTokenTable {
public:
    ZTokenTable_Serializerlib() {}
    ZTokenTable_Serializerlib(ZDictionary &dictionary) : ZTokenTable(dictionary) {}
    ZTokenTable_Serializerlib(ZFastDictionary &dictionary) : ZTokenTable(dictionary) {}
    void Load(ZInputStreamBase &in);
    void Save(ZOutputStreamBase &out);
};

class ZDictionary_Serializerlib : public IDictionary_Serializerlib, public ZDictionary {
public:
    virtual void SaveAsPackedDictionary(ZOutputStreamBase &out);
    virtual void SaveAsTokenTable(ZOutputStreamBase &out);
};

class ZFastDictionary_Serializerlib : public ZFastDictionary, public IDictionary_Serializerlib {
public:
    virtual ~ZFastDictionary_Serializerlib();
    virtual void SaveAsPackedDictionary(ZOutputStreamBase &out);
    virtual void SaveAsTokenTable(ZOutputStreamBase &out);
};

typedef char check_zpackeddictionary_serializerlib_size[(sizeof(void *) != 4 || (sizeof(ZPackedDictionary_Serializerlib) == 0x18)) ? 1 : -1];
typedef char check_ztokentable_serializerlib_size[(sizeof(void *) != 4 || (sizeof(ZTokenTable_Serializerlib) == 0xc)) ? 1 : -1];

#endif
