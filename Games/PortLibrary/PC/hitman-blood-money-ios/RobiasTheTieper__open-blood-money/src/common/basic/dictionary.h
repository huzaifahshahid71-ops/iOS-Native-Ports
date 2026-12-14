#ifndef OPENBLOOD_INCLUDE_COMMON_BASIC_DICTIONARY_H
#define OPENBLOOD_INCLUDE_COMMON_BASIC_DICTIONARY_H

#include "openblood/engine_types.h"
#include "engine/zstdlib/zrtstring.h"

class ZFastDictionary;
class ZPackedDictionary;

inline uint8 ReadLetter(const char *&word) { return *word++ & 0x7f; }

template <class T> struct ZSimpleArray {
    ZSimpleArray() : m_Array(0), m_Size(0) {}
    void Reset(uint32 size);
    uint32 GetSize() const { return m_Size; }
    T *Begin() { return reinterpret_cast<T *>(m_Array); }
    T *End() { return reinterpret_cast<T *>(m_Array) + m_Size; }
    const T *Begin() const { return reinterpret_cast<const T *>(m_Array); }
    T &operator[](uint32 index) { return Begin()[index]; }
    const T &operator[](uint32 index) const { return Begin()[index]; }
    void Resize(uint32 size, const T &init);

    ~ZSimpleArray() {
        Destruct();
        delete[] m_Array;
    }

protected:
    static void Copy(const T *from, T *to, uint32 amount) {
        while (amount--)
            new (to++) T(*from++);
    }

    static void Fill(T *ptr, uint32 amount, const T &init) {
        while (amount--)
            new (ptr++) T(init);
    }

    void Destruct() {
        T *ptr = reinterpret_cast<T *>(m_Array);
        for (uint32 c = m_Size; c-- != 0;) {
            ptr->~T();
            ++ptr;
        }
    }

public:
    char *m_Array; // 0x0
    uint32 m_Size; // 0x4
};

#include "engine/serializerlib/serializerstream.h"

template <class T> struct TDynamicArray : private ZSimpleArray<T> {
public:
    TDynamicArray(const T &default_value = T());
    uint32 GetSize() const { return m_Size; }
    T &operator[](uint32 index) {
        if (index >= m_Size) {
            m_Size = index + 1;
            if (index >= GetCapacity())
                SetCapacity(m_Size * 2);
        }
        return ZSimpleArray<T>::operator[](index);
    }
    const T &operator[](uint32 index) const { return ZSimpleArray<T>::operator[](index); }

    inline void SetCapacity(uint32 size);

private:
    uint32 GetCapacity() const { return ZSimpleArray<T>::GetSize(); }

    uint32 m_Size; // 0x8
    T m_DefaultValue; // 0xc
};

class IDictionary {
public:
    virtual ~IDictionary() {}
    virtual ZToken GetToken(const char *word) = 0;
};

class ZDictionary : public IDictionary {
public:
    struct ZTokenizedString {
        ZTokenizedString() : m_Token(-1) {}
        ZRTString m_String; // 0x0
        ZToken m_Token; // 0x4
    };

    virtual ZToken GetToken(const char *word);

private:
    friend class ZPackedDictionary;
    friend class ZTokenTable;

    TDynamicArray<ZRTString> m_StringTable; // 0x4
    TDynamicArray<ZTokenizedString> m_TokenTable; // 0x14
};

typedef char check_zdictionary_size[(sizeof(void *) != 4 || (sizeof(ZDictionary) == 0x28)) ? 1 : -1];

class ZFastDictionary : public IDictionary {
public:
    struct cNode {
        cNode() {
            for (int c = 0; c < 128; ++c)
                m_Children[c] = 0;
        }
        ~cNode() {
            for (int letter = 0; letter < 128; ++letter)
                delete m_Children[letter];
        }

        char *Unpack(char *act, const char *word, uint32 length, const char **token_table);
        int CountNodes() const;
        uint32 CountWordsLength(bool null_terminated, uint32 length) const;
        int Pack(ZPackedDictionary &pdict, int &index) const;
        ZToken GetLargestToken(ZToken token) const;

        cNode *m_Children[128]; // 0x0
        ZToken m_Token; // 0x200
    };

    cNode &FindOrAdd(const char *word);
    ZFastDictionary() : m_NextToken(-1) {}
    virtual ~ZFastDictionary() {}
    virtual ZToken GetToken(const char *word);

private:
    friend class ZPackedOutput;
    friend class ZPackedDictionary;
    friend class ZTokenTable;

    cNode m_Root; // 0x4
    ZToken m_NextToken; // 0x208
};

typedef char check_zfastdictionary_size[(sizeof(void *) != 4 || (sizeof(ZFastDictionary) == 0x20c)) ? 1 : -1];

class ZPackedDictionary : public IDictionary {
public:
    ZPackedDictionary();
    ZPackedDictionary(const ZFastDictionary &dictionary);
    ZPackedDictionary(const ZDictionary &dictionary);
    virtual ~ZPackedDictionary() { Cleanup(); }
    virtual ZToken GetToken(const char *word);

protected:
    friend class ZFastDictionary::cNode;

    void Setup();
    void Cleanup();

    uint32 m_Size; // 0x4
    char *m_Letters; // 0x8
    uint32 *m_From; // 0xc
    uint32 *m_To; // 0x10
    ZToken *m_Tokens; // 0x14

private:
    static uint32 CalculatePackedSize(const TDynamicArray<ZDictionary::ZTokenizedString> &token_table, uint32 from, uint32 to, uint32 n);
    uint32 PackRecursive(const TDynamicArray<ZDictionary::ZTokenizedString> &token_table, uint32 &cursor, uint32 from, uint32 to, uint32 n);
};

typedef char check_zpackeddictionary_size[(sizeof(void *) != 4 || (sizeof(ZPackedDictionary) == 0x18)) ? 1 : -1];

class ZTokenTable {
public:
    ZTokenTable();
    ZTokenTable(ZFastDictionary &dictionary);
    ZTokenTable(ZDictionary &dictionary);
    ~ZTokenTable();

    const char *GetWord(ZToken token) const { return m_Token2Name[token.m_Token]; }

protected:
    ZToken m_LargestToken; // 0x0
    char *m_Words; // 0x4
    const char **m_Token2Name; // 0x8
};

inline ZTokenTable::ZTokenTable() : m_LargestToken(-1) {
    m_Token2Name = 0;
    m_Words = 0;
}

typedef char check_ztokentable_size[(sizeof(void *) != 4 || (sizeof(ZTokenTable) == 0xc)) ? 1 : -1];

#endif
