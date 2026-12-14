#include "common/basic/dictionary.h"
#include "engine/zstdlib/zrtstring.h"
#include "openblood/crt.h"

#ifndef OPENBLOOD_PLACEMENT_NEW
#define OPENBLOOD_PLACEMENT_NEW
inline void *operator new(size_t, void *pMemory) throw() { return pMemory; }
#endif

ZToken ZToken::Void = -1;
const ZToken ZToken::Unknown = -2;
const ZToken ZToken::Joker = -3;

// 0x0010bfd0: ZFastDictionary::cNode::CountNodes (104 bytes)
int ZFastDictionary::cNode::CountNodes() const {
    int count = 1;
    for (int index = 0; index < 128; ++index)
        if (m_Children[index])
            count += m_Children[index]->CountNodes();
    return count;
}

// 0x0010c038: ZFastDictionary::cNode::CountWordsLength (168 bytes)
uint32 ZFastDictionary::cNode::CountWordsLength(bool null_terminated, uint32 length) const {
    uint32 counted;
    if (m_Token != ZToken::Void)
        counted = null_terminated ? length + 1 : length;
    else
        counted = 0;
    for (int letter = 0; letter < 128; ++letter)
        if (m_Children[letter])
            counted += m_Children[letter]->CountWordsLength(null_terminated, length + 1);
    return counted;
}

// 0x0010c0e0: ZFastDictionary::cNode::Pack (256 bytes)
int ZFastDictionary::cNode::Pack(ZPackedDictionary &pdict, int &index) const {
    int local_index = index;
    for (int c = 0; c < 128; ++c)
        if (m_Children[c])
            ++index;

    for (int c = 0; c < 128; ++c) {
        if (!m_Children[c])
            continue;
        int at = local_index;
        ++local_index;
        pdict.m_Letters[at] = c;
        pdict.m_From[at] = index;
        pdict.m_To[at] = m_Children[c]->Pack(pdict, index);
        pdict.m_Tokens[at] = m_Children[c]->m_Token;
    }
    return local_index;
}

// 0x0010c1e0: ZFastDictionary::cNode::Unpack (244 bytes)
char *ZFastDictionary::cNode::Unpack(char *act, const char *word, uint32 length, const char **token_table) {
    if (m_Token != ZToken::Void) {
        token_table[m_Token.m_Token] = word;
        *act++ = 0;
    }
    bool copyWord = m_Token != ZToken::Void;
    for (int letter = 0; letter < 128; ++letter) {
        if (m_Children[letter]) {
            if (copyWord) {
                memcpy(act, word, length);
                word = act;
                act += length;
            }
            *act++ = letter;
            act = m_Children[letter]->Unpack(act, word, length + 1, token_table);
            copyWord = true;
        }
    }
    return act;
}

// 0x0010c2d4: ZFastDictionary::cNode::GetLargestToken (108 bytes)
ZToken ZFastDictionary::cNode::GetLargestToken(ZToken token) const {
    for (int index = 0; index < 128; ++index)
        if (m_Children[index])
            token = m_Children[index]->GetLargestToken(token);
    ZToken largest;
    largest.m_Token = token.m_Token < m_Token.m_Token ? m_Token.m_Token : token.m_Token;
    return largest;
}

// 0x0010c340: ZFastDictionary::FindOrAdd (212 bytes)
ZFastDictionary::cNode &ZFastDictionary::FindOrAdd(const char *word) {
    if (!word)
        return m_Root;
    cNode *act = &m_Root;
    int i;
    for (;;) {
        if (!*word)
            return *act;
        i = ReadLetter(word);
        if (!act->m_Children[i])
            break;
        act = act->m_Children[i];
    }
    for (;;) {
        act = act->m_Children[i] = new cNode;
        if (!*word)
            return *act;
        i = ReadLetter(word);
    }
}

template <> void ZSimpleArray<ZDictionary::ZTokenizedString>::Resize(uint32 size, const ZDictionary::ZTokenizedString &init);
template <> void ZSimpleArray<ZRTString>::Resize(uint32 size, const ZRTString &init);

template <class T> inline void TDynamicArray<T>::SetCapacity(uint32 size) {
    this->Resize(size, m_DefaultValue);
    if (m_Size > size)
        m_Size = size;
}

// 0x0010c414: ZDictionary::GetToken (1420 bytes)
ZToken ZDictionary::GetToken(const char *word) {
    if (!word)
        word = "";

    uint32 from = 0;
    uint32 to = m_TokenTable.GetSize();
    while (from < to) {
        uint32 mid = (from + to) >> 1;
        if (m_TokenTable[mid].m_String.Compare(word) == 0)
            return m_TokenTable[mid].m_Token;
        if (m_TokenTable[mid].m_String.Compare(word) < 0)
            from = mid + 1;
        else
            to = mid;
    }

    const uint32 token = m_StringTable.GetSize();
    m_StringTable[token] = word;
    for (uint32 index = token; from < index; --index) {
        ZTokenizedString tmp = m_TokenTable[index - 1];
        m_TokenTable[index] = tmp;
    }
    m_TokenTable[from].m_String = word;
    m_TokenTable[from].m_Token = token;
    return token;
}

// 0x0010c9a0: ZPackedDictionary::ZPackedDictionary (36 bytes)
ZPackedDictionary::ZPackedDictionary() {
    m_Size = 0;
    m_Letters = 0;
    m_From = 0;
    m_To = 0;
    m_Tokens = 0;
}

// 0x0010c9c4: ZPackedDictionary::ZPackedDictionary (140 bytes)
ZPackedDictionary::ZPackedDictionary(const ZFastDictionary &dictionary) {
    m_Size = dictionary.m_Root.CountNodes();
    Setup();
    int child_index = 1;
    m_From[0] = 1;
    m_To[0] = dictionary.m_Root.Pack(*this, child_index);
    m_Tokens[0] = dictionary.m_Root.m_Token;
}

// 0x0010ca50: ZPackedDictionary::ZPackedDictionary (160 bytes)
ZPackedDictionary::ZPackedDictionary(const ZDictionary &dictionary) {
    m_Size = CalculatePackedSize(dictionary.m_TokenTable, 0, dictionary.m_TokenTable.GetSize(), 0) + 1;
    Setup();
    uint32 cursor = 1;
    m_From[0] = 1;
    m_To[0] = PackRecursive(dictionary.m_TokenTable, cursor, 0, dictionary.m_TokenTable.GetSize(), 0);
    m_Tokens[0] = ZToken::Unknown;
}

// 0x0010caf0: ZPackedDictionary::CalculatePackedSize (272 bytes)
uint32 ZPackedDictionary::CalculatePackedSize(const TDynamicArray<ZDictionary::ZTokenizedString> &token_table, uint32 from, uint32 to, uint32 n) {
    uint32 count = 0;
    while (from < to) {
        uint32 start = from;
        ++from;
        char c = token_table[start].m_String[n];
        while (from < to && token_table[from].m_String[n] == c)
            ++from;

        ++count;
        if (token_table[start].m_String[n + 1] != 0 || ++start != from)
            count += CalculatePackedSize(token_table, start, from, n + 1);
    }
    return count;
}

// 0x0010cc00: ZPackedDictionary::PackRecursive (484 bytes)
uint32 ZPackedDictionary::PackRecursive(const TDynamicArray<ZDictionary::ZTokenizedString> &token_table, uint32 &cursor, uint32 from, uint32 to, uint32 n) {
    uint32 index = cursor;
    while (from < to) {
        uint32 start = from;
        ++from;
        char c = token_table[start].m_String[n];
        while (from < to && token_table[from].m_String[n] == c)
            ++from;
        if (token_table[start].m_String[n + 1] != 0) {
            m_Tokens[cursor] = ZToken::Unknown;
        } else {
            m_Tokens[cursor] = token_table[start].m_Token;
            ++start;
        }
        m_From[cursor] = start;
        m_To[cursor] = from;
        m_Letters[cursor] = c;
        ++cursor;
    }

    uint32 end = cursor;
    for (; index < end; ++index) {
        uint32 group_from = m_From[index];
        uint32 group_to = m_To[index];
        if (group_from < group_to) {
            m_From[index] = cursor;
            m_To[index] = PackRecursive(token_table, cursor, group_from, group_to, n + 1);
        }
    }
    return end;
}

// 0x0010cde4: ZPackedDictionary::Setup (148 bytes)
void ZPackedDictionary::Setup() {
    m_Letters = new char[m_Size];
    m_From = new uint32[m_Size];
    m_To = new uint32[m_Size];
    m_Tokens = new ZToken[m_Size];
}

// 0x0010ce78: ZPackedDictionary::Cleanup (120 bytes)
void ZPackedDictionary::Cleanup() {
    delete[] m_Letters;
    delete[] m_From;
    delete[] m_To;
    delete[] m_Tokens;
}

// 0x0010cef0: ZPackedDictionary::GetToken (180 bytes)
ZToken ZPackedDictionary::GetToken(const char *word) {
    int act = 0;
    if (m_Size == 0)
        return ZToken::Void;

    while (*word) {
        char letter = *word++ & 0x7f;
        int from = m_From[act];
        int to = m_To[act];
        for (;;) {
            act = (from + to) >> 1;
            int c = m_Letters[act];
            if (letter < c) {
                to = act;
                if (from >= to)
                    return ZToken::Unknown;
            } else if (c < letter) {
                from = act + 1;
                if (from >= to)
                    return ZToken::Unknown;
            } else {
                break;
            }
        }
    }
    return m_Tokens[act];
}

// 0x0010cfa4: ZTokenTable::ZTokenTable (140 bytes)
ZTokenTable::ZTokenTable(ZFastDictionary &dictionary) {
    m_LargestToken = -1;
    uint32 wordLength = dictionary.m_Root.CountWordsLength(true, 0);
    m_Words = new char[wordLength];
    m_LargestToken = dictionary.m_Root.GetLargestToken(ZToken::Void);
    uint32 tokenCount = m_LargestToken.m_Token + 1;
    m_Token2Name = new const char *[tokenCount];
    char *act = m_Words;
    dictionary.m_Root.Unpack(act, act, 0, m_Token2Name);
}

// 0x0010d030: ZTokenTable::ZTokenTable (488 bytes)
ZTokenTable::ZTokenTable(ZDictionary &dictionary) {
    uint32 size = 0;
    m_LargestToken = dictionary.m_StringTable.GetSize() - 1;
    for (int32 token = 0; token <= m_LargestToken; ++token)
        size += strlen(dictionary.m_StringTable[token]) + 1;
    m_Words = new char[size];
    m_Token2Name = new const char *[m_LargestToken + 1];
    char *word = m_Words;
    for (int32 token = 0; token <= m_LargestToken; ++token) {
        m_Token2Name[token] = word;
        const uint32 word_size = strlen(dictionary.m_StringTable[token]) + 1;
        memcpy(word, dictionary.m_StringTable[token], word_size);
        word += word_size;
    }
}

// 0x0010d218: ZTokenTable::~ZTokenTable (80 bytes)
ZTokenTable::~ZTokenTable() {
    delete[] m_Words;
    delete[] m_Token2Name;
}

// 0x0010d268: __static_initialization_and_destruction_0 (108 bytes)

// 0x0010d2d4: __tcf_0 (28 bytes)

// 0x0010d2f0: global constructors keyed to ZToken::Void (28 bytes)

// 0x00438ef0: ZSimpleArray<ZDictionary::ZTokenizedString>::Resize (452 bytes)
template <>
void ZSimpleArray<ZDictionary::ZTokenizedString>::Resize(const uint32 size, const ZDictionary::ZTokenizedString &init) {
    if (size == m_Size)
        return;

    char *new_array;
    if (size) {
        new_array = new char[size * sizeof(ZDictionary::ZTokenizedString)];
        Copy(reinterpret_cast<const ZDictionary::ZTokenizedString *>(m_Array), reinterpret_cast<ZDictionary::ZTokenizedString *>(new_array), m_Size < size ? m_Size : size);
    } else
        new_array = 0;

    Destruct();
    delete[] m_Array;

    if (m_Size < size)
        Fill(reinterpret_cast<ZDictionary::ZTokenizedString *>(new_array) + m_Size, size - m_Size, init);

    m_Array = new_array;
    m_Size = size;
}

// 0x004390b4: ZSimpleArray<ZRTString>::Resize (520 bytes)
template <>
void ZSimpleArray<ZRTString>::Resize(const uint32 size, const ZRTString &init) {
    if (size == m_Size)
        return;

    char *new_array;
    if (size) {
        new_array = new char[size * sizeof(ZRTString)];
        Copy(reinterpret_cast<const ZRTString *>(m_Array), reinterpret_cast<ZRTString *>(new_array), m_Size < size ? m_Size : size);
    } else
        new_array = 0;

    Destruct();
    delete[] m_Array;

    if (m_Size < size)
        Fill(reinterpret_cast<ZRTString *>(new_array) + m_Size, size - m_Size, init);

    m_Array = new_array;
    m_Size = size;
}
// 0x004392bc: ZDictionary::~ZDictionary (248 bytes)
// 0x004393b4: ZDictionary::~ZDictionary (252 bytes)
// Emitted by the compiler from ZDictionary's implicit destructor.

// 0x004394b0: ZRTString::Cleanup (116 bytes)

// 0x00439524: ZPackedDictionary::~ZPackedDictionary (60 bytes)
// 0x00439560: ZPackedDictionary::~ZPackedDictionary (64 bytes)
// Both are emitted by the compiler from the inline destructor in dictionary.h
// because the class's key function is a C++ definition in this unit.

// 0x004395a0: TDynamicArray<ZDictionary::ZTokenizedString>::SetCapacity (68 bytes)

// 0x004395e4: TDynamicArray<ZRTString>::SetCapacity (68 bytes)

// 0x00439628: IDictionary::~IDictionary (16 bytes)

// 0x00439638: IDictionary::~IDictionary (32 bytes)

template void TDynamicArray<ZDictionary::ZTokenizedString>::SetCapacity(uint32 size);
template void TDynamicArray<ZRTString>::SetCapacity(uint32 size);
