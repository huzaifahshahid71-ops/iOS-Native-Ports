#ifndef OPENBLOOD_INCLUDE_ENGINE_SERIALIZERLIB_SERIALIZERSTREAM_H
#define OPENBLOOD_INCLUDE_ENGINE_SERIALIZERLIB_SERIALIZERSTREAM_H

#include "openblood/engine_types.h"
#include "common/basic/list.h"
#include "engine/zstdlib/reftab.h"

class zstring;
class ZBitfieldBase;
class ZSerializable;
class ISerializerStream;
class ISerializerVisitor;

#include "engine/serializerlib/enumdescription.h"

struct ZToken {
    ZToken() : m_Token(-1) {}
    ZToken(int32 token) : m_Token(token) {}
    int32 m_Token;
    operator int32() const { return m_Token; }
    ZToken &operator++() {
        ++m_Token;
        return *this;
    }
    bool operator==(const ZToken &other) const { return m_Token == other.m_Token; }
    bool operator!=(const ZToken &other) const { return m_Token != other.m_Token; }
    bool operator<=(const ZToken &other) const { return !(*this > other); }
    bool operator<(const ZToken &other) const { return m_Token < other.m_Token; }
    bool operator>=(const ZToken &other) const { return !(*this < other); }
    bool operator>(const ZToken &other) const { return m_Token > other.m_Token; }
    static ZToken Void;
    static const ZToken Unknown;
    static const ZToken Joker;
};

typedef char check_ztoken_size[(sizeof(void *) != 4 || (sizeof(ZToken) == 4)) ? 1 : -1];

class ZTokenCache : public ZListNode<ZTokenCache, 0>, private ZToken {
public:
    ZTokenCache(const char *name) : ZToken(-1), m_Name(name), m_Stream(0) {}
    void Flush() {
        Unlink();
        m_Stream = 0;
    }
    const char *GetName() const { return m_Name; }
    friend class ISerializerStream;

private:
    const char *m_Name; // 0xc
    ISerializerStream *m_Stream; // 0x10
};

typedef char check_ztokencache_size[(sizeof(void *) != 4 || (sizeof(ZTokenCache) == 0x14)) ? 1 : -1];

#include "common/basic/dictionary.h"

class ISerializerStream {
public:
    class IREFConverter {
    public:
        virtual uint32 GetRef() const = 0;
        virtual void SetRef(uint32 ref) const = 0;
    };

    template <class T> class ZREFConverter : public IREFConverter {
    public:
        ZREFConverter(T *&object) : m_Object(object) {}
        virtual uint32 GetRef() const;
        virtual void SetRef(uint32 ref) const;

    private:
        T *&m_Object;
    };

    virtual ~ISerializerStream();

    template <class T> void Exchange(const char *name, T &value);
    template <class T> void Exchange(ZToken token, T &value);
    template <class T> void Exchange(ZTokenCache &cache_item, T &value);
    template <class T> void ExchangeArray(const char *name, T *address, uint32 amount);
    template <class T> void ExchangeArray(ZToken token, T *address, uint32 amount);

    enum EPropertyType {
        PT_RawData = 0,
        PT_Char = 1,
        PT_Bool = 2,
        PT_Int8 = 3,
        PT_UInt8 = 4,
        PT_Int16 = 5,
        PT_UInt16 = 6,
        PT_Int32 = 7,
        PT_UInt32 = 8,
        PT_Float32 = 9,
        PT_Float64 = 10,
        PT_String = 11,
        PT_Enum = 12,
        PT_Bitfield = 13,
        PT_Object = 14,
        PT_Reference = 15,
        PT_Container = 16
    };

    enum EType {
        TYPE_ILLEGAL = 255,
        TYPE_DataOnly = 0,
        TYPE_Tags = 1,
        TYPE_Dictionary = 2,
        TYPE_TagsAndDictionary = 3,
        TYPE_StringEnums = 4,
        TYPE_StringTable = 8,
        TYPE_LevelFileDebug = 15,
        TYPE_LevelFile = 13,
        TYPE_LevelFileRelease = 12,
        TYPE_SavedGame = 8
    };

    enum EContent {
        CONTENT_LevelFile = 0,
        CONTENT_SavedGame = 1,
        CONTENT_SimpleRepack = 2,
        CONTENT_ILLEGAL = 3
    };

    virtual void Skip() = 0;
    virtual void End();
    virtual bool IsSaving() const = 0;
    bool IsLoading() const { return !IsSaving(); }
    virtual void ExchangeContainer(const ZToken token, uint32 &size) = 0;
    void ExchangeContainer(const char *name, uint32 &size) {
        ExchangeContainer(GetToken(name), size);
    }
    void ExchangeContainer(ZTokenCache &cache_item, uint32 &size) {
        ExchangeContainer(GetToken(cache_item), size);
    }
    virtual void ExchangeRaw(const ZToken token, void *address, const uint32 size) = 0;
    void ExchangeRaw(const char *name, void *address, const uint32 size) {
        ExchangeRaw(GetToken(name), address, size);
    }
    virtual void ExchangeREF(const ZToken token, IREFConverter &ref_converter) = 0;
    virtual void ExchangeReftab(const ZToken token, REFTAB &reftab) = 0;
    virtual ZToken GetToken(const char *name) = 0;
    virtual void BeginArray(const ZToken token, const uint32 size) = 0;
    virtual void EndArray() = 0;
    virtual void ExchangeHeader(const ZToken name, const EPropertyType type) = 0;
    virtual void ExchangeFooter(const EPropertyType type) = 0;
    virtual void ExchangeData(bool &data) = 0;
    virtual void ExchangeData(int32 &data) = 0;
    virtual void ExchangeData(uint32 &data) = 0;
    virtual void ExchangeData(int16 &data) = 0;
    virtual void ExchangeData(uint16 &data) = 0;
    virtual void ExchangeData(char &data) = 0;
    virtual void ExchangeData(uint8 &data) = 0;
    virtual void ExchangeData(float &data) = 0;
    virtual void ExchangeData(double &data) = 0;
    virtual void ExchangeData(const char *&data) = 0;
    virtual void ExchangeData(zstring &data) = 0;
    virtual void ExchangeData(void *data, const ZEnumInfo &description) = 0;
    virtual void ExchangeData(ZBitfieldBase &data, const ZEnumInfo &description) = 0;
    virtual void ExchangeData(ZSerializable &data) = 0;

    void ExchangeEnum(ZToken token, void *address, const uint32 amount, const ZEnumInfo &description);
    void ExchangeBitfield(ZToken token, ZBitfieldBase &data, const ZEnumInfo &description);
    void ExchangeArray(ZToken token, REFTAB *address, const uint32 amount);
    void ExchangeArray(ZToken token, REFTAB32 *address, const uint32 amount);
    ZToken GetToken(ZTokenCache &cache_item);
    EContent GetContent() const { return m_Content; }
    bool IncludesContent(EContent content) const { return ((1 << m_Content) >> content) & 1; }
    bool IsSavedGame() const { return IncludesContent(CONTENT_SavedGame); }
    bool TestStreamFilter(const uint32 filter) const { return ((1 << m_Content) & filter) != 0; }
    bool IsTagged() const { return UsesTags() != 0; }

protected:
    ISerializerStream(EType type = TYPE_ILLEGAL, EContent content = CONTENT_ILLEGAL)
        : m_Type(type), m_Content(content), m_Status(true), m_Finished(false) {}

    bool UsesTags() const { return (m_Type & TYPE_Tags) == TYPE_Tags; }
    bool UsesDictionary() const { return m_Type & TYPE_Dictionary; }
    bool UsesStringEnums() const { return m_Type & TYPE_StringEnums; }
    bool UsesStringTable() const { return m_Type & TYPE_StringTable; }

    EType m_Type; // 0x4
    EContent m_Content; // 0x8
    bool m_Status; // 0xc
    bool m_Finished; // 0xd
    unsigned char unknown_00e[0x2];
    ZList<ZTokenCache, false, 0> m_Cache; // 0x10
};

typedef char check_iserializerstream_size[(sizeof(void *) != 4 || (sizeof(ISerializerStream) == 0x18)) ? 1 : -1];

class IOutputSerializerStream : public ISerializerStream {
public:
    IOutputSerializerStream(EType type, EContent content) : ISerializerStream(type, content) {}
    virtual ~IOutputSerializerStream() {}
    virtual bool IsSaving() const { return true; }
protected:
    void _ExchangeObject(ZSerializable &serializable);
public:
    virtual void ExchangeREF(const ZToken token, IREFConverter &ref_converter);
    virtual void ExchangeReftab(const ZToken token, REFTAB &reftab);
    void SaveContainer(const ZToken token, const uint32 &size) {
        ExchangeContainer(token, const_cast<uint32 &>(size));
    }
    void SaveContainer(const char *name, const uint32 &size) {
        SaveContainer(GetToken(name), size);
    }
    template <class T> void Save(const ZToken token, const T &data) {
        Exchange(token, const_cast<T &>(data));
    }
    template <class T> void Save(const char *name, const T &data) {
        Save(GetToken(name), data);
    }
};

class IInputSerializerStream : public ISerializerStream {
public:
    IInputSerializerStream();
    virtual ~IInputSerializerStream() {}
    virtual bool IsSaving() const { return false; }
    void SkipObject();
    virtual void Skip();
    virtual void ExchangeREF(const ZToken token, IREFConverter &ref_converter);
    virtual void ExchangeReftab(const ZToken token, REFTAB &reftab);
    virtual bool Visit(ISerializerVisitor &visitor) = 0;
protected:
    void _ExchangeObject(ZSerializable &serializable);
    void PostProcess();
    ZSimpleArray<ZSerializable *> m_ProcessTable;
private:
    uint32 PostProcessWrite; // 0x20
};

typedef char check_iinputserializerstream_size[(sizeof(void *) != 4 || (sizeof(IInputSerializerStream) == 0x24)) ? 1 : -1];

class ISerializerVisitor {
public:
    virtual void Data(ZToken token, void *address, const uint32 size) = 0;
    virtual void Data(ZToken token, bool &data) = 0;
    virtual void Data(ZToken token, char &data) = 0;
    virtual void Data(ZToken token, uint16 &data) = 0;
    virtual void Data(ZToken token, int16 &data) = 0;
    virtual void Data(ZToken token, uint32 &data) = 0;
    virtual void Data(ZToken token, int32 &data) = 0;
    virtual void Data(ZToken token, float &data) = 0;
    virtual void Data(ZToken token, double &data) = 0;
    virtual void Data(ZToken token, const char *string) = 0;
    virtual void Bitfield(ZToken token, const char *(&strings)[32]) = 0;
    virtual void Reference(ZToken token, uint32 serialnumber) = 0;
    virtual void Container(ZToken token, const uint32 size) = 0;
    virtual void BeginObject(ZToken token) = 0;
    virtual void EndObject() = 0;
    virtual void BeginArray(ZToken token, const uint32 size) {}
    virtual void EndArray() {}
    virtual void Skip() {}
    virtual void End() = 0;
};

class ZSerializerVisitor_Skip : public ISerializerVisitor {
public:
    ZSerializerVisitor_Skip(uint32 depth = 0) : m_Depth(depth) {}
    virtual void Data(ZToken token, void *address, const uint32 size) {}
    virtual void Data(ZToken token, bool &data) {}
    virtual void Data(ZToken token, char &data) {}
    virtual void Data(ZToken token, uint16 &data) {}
    virtual void Data(ZToken token, int16 &data) {}
    virtual void Data(ZToken token, uint32 &data) {}
    virtual void Data(ZToken token, int32 &data) {}
    virtual void Data(ZToken token, float &data) {}
    virtual void Data(ZToken token, double &data) {}
    virtual void Data(ZToken token, const char *string) {}
    virtual void Bitfield(ZToken token, const char *(&strings)[32]) {}
    virtual void Reference(ZToken token, uint32 serialnumber) {}
    virtual void Container(ZToken token, const uint32 size) {}
    virtual void BeginObject(ZToken token) { m_Depth++; }
    virtual void EndObject();
    virtual void End() {}
protected:
    uint32 m_Depth; // 0x4
};

class ZSerializerVisitor_SkipObject : public ZSerializerVisitor_Skip {
public:
    operator bool() const { return m_Depth != 0; }
};

class ZSerializerVisitor_SkipToNextMark : public ZSerializerVisitor_Skip {
public:
    ZSerializerVisitor_SkipToNextMark() : ZSerializerVisitor_Skip(1), m_SkipFound(false) {}
    virtual void Skip();
    virtual void EndObject();
    operator bool() const { return !m_SkipFound; }
private:
    bool m_SkipFound; // 0x8
};

typedef char check_zserializervisitor_skip_size[(sizeof(void *) != 4 || (sizeof(ZSerializerVisitor_Skip) == 0x8)) ? 1 : -1];
typedef char check_zserializervisitor_skiptonextmark_size[(sizeof(void *) != 4 || (sizeof(ZSerializerVisitor_SkipToNextMark) == 0xc)) ? 1 : -1];

#endif
