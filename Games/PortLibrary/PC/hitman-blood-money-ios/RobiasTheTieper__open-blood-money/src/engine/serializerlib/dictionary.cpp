#include "engine/serializerlib/dictionary.h"
#include "engine/serializerlib/packed_stream.h"
#include "openblood/crt.h"

// 0x00165e0c: ZPackedDictionary_Serializerlib::Load (428 bytes)
void ZPackedDictionary_Serializerlib::Load(ZInputStreamBase &in) {
    Cleanup();
    in >> m_Size;
    Setup();
    in.Read(m_Letters, m_Size);
    in.Read(m_From, m_Size);
    in.Read(m_To, m_Size);
    for (uint32 index = 0; index < m_Size; ++index)
        m_Tokens[index] = in.Read<uint32>();
}

// 0x00165fb8: ZPackedDictionary_Serializerlib::Save (396 bytes)
void ZPackedDictionary_Serializerlib::Save(ZOutputStreamBase &out) {
    out << m_Size;
    out.Write(m_Letters, m_Size);
    out.Write(m_From, m_Size);
    out.Write(m_To, m_Size);
    for (uint32 index = 0; index < m_Size; ++index) {
        ZToken &token = m_Tokens[index];
        out << token;
    }
}

// 0x00166144: ZTokenTable_Serializerlib::Load (372 bytes)
void ZTokenTable_Serializerlib::Load(ZInputStreamBase &in) {
    m_LargestToken = in.Read<uint32>();
    delete[] m_Token2Name;
    m_Token2Name = new const char *[m_LargestToken + 1];

    uint32 length = in.Read<uint32>();
    delete[] m_Words;
    m_Words = new char[length];
    in.Read(m_Words, length);

    char *word = m_Words;
    for (ZToken c = 0; c <= m_LargestToken; ++c) {
        m_Token2Name[c] = word;
        word += strlen(word) + 1;
    }
}

// 0x001662b8: ZTokenTable_Serializerlib::Save (392 bytes)
void ZTokenTable_Serializerlib::Save(ZOutputStreamBase &out) {
    out << m_LargestToken;

    uint32 len = 0;
    for (ZToken c = 0; c <= m_LargestToken; ++c)
        len += strlen(m_Token2Name[c]) + 1;
    out << len;

    for (ZToken c = 0; c <= m_LargestToken; ++c) {
        len = strlen(m_Token2Name[c]) + 1;
        out.Write(m_Token2Name[c], len);
    }
}

// 0x00166440: ZDictionary_Serializerlib::SaveAsPackedDictionary (92 bytes)
void ZDictionary_Serializerlib::SaveAsPackedDictionary(ZOutputStreamBase &out) {
    ZPackedDictionary_Serializerlib dictionary(*this);
    dictionary.Save(out);
}

// 0x0016649c: ZDictionary_Serializerlib::SaveAsTokenTable (68 bytes)
void ZDictionary_Serializerlib::SaveAsTokenTable(ZOutputStreamBase &out) {
    ZTokenTable_Serializerlib token_table(*this);
    token_table.Save(out);
}

// 0x001664e0: ZFastDictionary_Serializerlib::SaveAsPackedDictionary (88 bytes)
void ZFastDictionary_Serializerlib::SaveAsPackedDictionary(ZOutputStreamBase &out) {
    ZPackedDictionary_Serializerlib dictionary(*this);
    dictionary.Save(out);
}

// 0x00166538: ZFastDictionary_Serializerlib::SaveAsTokenTable (64 bytes)
void ZFastDictionary_Serializerlib::SaveAsTokenTable(ZOutputStreamBase &out) {
    ZTokenTable_Serializerlib token_table(*this);
    token_table.Save(out);
}

// 0x0043e6fc: non-virtual thunk to ZFastDictionary_Serializerlib::SaveAsPackedDictionary(ZOutputStreamBase&) (24 bytes)

// 0x0043e714: non-virtual thunk to ZFastDictionary_Serializerlib::SaveAsTokenTable(ZOutputStreamBase&) (24 bytes)

// 0x0043e72c: ZDictionary_Serializerlib::~ZDictionary_Serializerlib (284 bytes)

// 0x0043e848: non-virtual thunk to ZDictionary_Serializerlib::~ZDictionary_Serializerlib() (24 bytes)

// 0x0043e860: ZDictionary_Serializerlib::~ZDictionary_Serializerlib (132 bytes)

// 0x0043e8e4: non-virtual thunk to ZDictionary_Serializerlib::~ZDictionary_Serializerlib() (24 bytes)

// 0x0043e8fc: ZFastDictionary_Serializerlib::~ZFastDictionary_Serializerlib (144 bytes)
ZFastDictionary_Serializerlib::~ZFastDictionary_Serializerlib() {}

// 0x0043e98c: non-virtual thunk to ZFastDictionary_Serializerlib::~ZFastDictionary_Serializerlib() (24 bytes)

// 0x0043e9a4: ZFastDictionary_Serializerlib::~ZFastDictionary_Serializerlib (148 bytes)

// 0x0043ea38: non-virtual thunk to ZFastDictionary_Serializerlib::~ZFastDictionary_Serializerlib() (24 bytes)

// 0x0043ea50: ZFastDictionary::cNode::~cNode (96 bytes)

// 0x0043eab0: ZFastDictionary::GetToken (76 bytes)
ZToken ZFastDictionary::GetToken(const char *word) {
    cNode &node = FindOrAdd(word);
    if (node.m_Token == ZToken::Void)
        node.m_Token = ++m_NextToken;
    return node.m_Token;
}

// 0x0043eafc: ZPackedDictionary_Serializerlib::~ZPackedDictionary_Serializerlib (64 bytes)

// 0x0043eb3c: ZPackedDictionary_Serializerlib::~ZPackedDictionary_Serializerlib (60 bytes)

// 0x0043eb78: ZSimpleArray<ZRTString>::~ZSimpleArray (128 bytes)

// 0x0043ebf8: ZSimpleArray<ZDictionary::ZTokenizedString>::~ZSimpleArray (128 bytes)

// 0x0043ec78: ZFastDictionary::~ZFastDictionary (140 bytes)

// 0x0043ed04: ZFastDictionary::~ZFastDictionary (136 bytes)

// 0x0043ed8c: IDictionary_Serializerlib::~IDictionary_Serializerlib (16 bytes)

// 0x0043ed9c: IDictionary_Serializerlib::~IDictionary_Serializerlib (32 bytes)
