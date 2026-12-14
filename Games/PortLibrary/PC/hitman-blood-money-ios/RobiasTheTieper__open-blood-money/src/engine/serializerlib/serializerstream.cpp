#include "engine/enginedata/zserializable.h"
#include "engine/serializerlib/serializerstream.h"

// 0x0016a5c4: ZSerializerVisitor_Skip::EndObject (16 bytes)
void ZSerializerVisitor_Skip::EndObject() {
    m_Depth--;
}

// 0x0016a5dc: ZSerializerVisitor_SkipToNextMark::Skip (12 bytes)
void ZSerializerVisitor_SkipToNextMark::Skip() {
    m_SkipFound = true;
}

// 0x0016a5e8: ZSerializerVisitor_SkipToNextMark::EndObject (28 bytes)
void ZSerializerVisitor_SkipToNextMark::EndObject() {
    ZSerializerVisitor_Skip::EndObject();
    return;
}

// 0x0016a604: ISerializerStream::~ISerializerStream (116 bytes)
ISerializerStream::~ISerializerStream() {
    m_Cache.Count();
    for (;;) {
        ZListIterator<ZTokenCache, 0> item = m_Cache.Begin();
        if (item == m_Cache.End())
            break;
        item->Flush();
    }
}

// 0x0016a678: ISerializerStream::~ISerializerStream (116 bytes)

// 0x0016a6ec: ISerializerStream::~ISerializerStream (124 bytes)

// 0x0016a768: ISerializerStream::End (12 bytes)
void ISerializerStream::End() {
    m_Finished = true;
}

// 0x0016a774: ISerializerStream::ExchangeEnum (192 bytes)
void ISerializerStream::ExchangeEnum(ZToken token, void *address, const uint32 amount, const ZEnumInfo &description) {
    for (uint32 i = 0; i < amount; i++) {
        ExchangeHeader(token, PT_Enum);
        ExchangeData(address, description);
        ExchangeFooter(PT_Enum);
        address = static_cast<char *>(address) + description.GetSize();
    }
}

// 0x0016a834: ISerializerStream::ExchangeBitfield (116 bytes)
void ISerializerStream::ExchangeBitfield(ZToken token, ZBitfieldBase &data, const ZEnumInfo &description) {
    ExchangeHeader(token, PT_Bitfield);
    ExchangeData(data, description);
    ExchangeFooter(PT_Bitfield);
}

// 0x0016a8a8: ISerializerStream::ExchangeArray (132 bytes)
void ISerializerStream::ExchangeArray(ZToken token, REFTAB *address, const uint32 amount) {
    for (uint32 i = 0; i < amount; i++)
        ExchangeReftab(token, address[i]);
}

// 0x0016a92c: ISerializerStream::ExchangeArray (132 bytes)
void ISerializerStream::ExchangeArray(ZToken token, REFTAB32 *address, const uint32 amount) {
    for (uint32 i = 0; i < amount; i++)
        ExchangeReftab(token, address[i]);
}

// 0x0016a9b0: ISerializerStream::GetToken (112 bytes)
ZToken ISerializerStream::GetToken(ZTokenCache &cache_item) {
    if (cache_item.m_Stream != this) {
        if (cache_item.m_Stream)
            cache_item.Unlink();
        cache_item.m_Token = GetToken(cache_item.m_Name);
        m_Cache.m_Head.AddPrev(&cache_item);
        cache_item.m_Stream = this;
    }
    return cache_item.m_Token;
}

// 0x0016aa20: IInputSerializerStream::IInputSerializerStream (68 bytes)
IInputSerializerStream::IInputSerializerStream() : PostProcessWrite(0) {
}

// 0x0016aa64: IInputSerializerStream::SkipObject (80 bytes)
void IInputSerializerStream::SkipObject() {
    ZSerializerVisitor_SkipObject visitor;
    do
        Visit(visitor);
    while (visitor);
}

// 0x0016aab4: IInputSerializerStream::Skip (92 bytes)
void IInputSerializerStream::Skip() {
    ZSerializerVisitor_SkipToNextMark visitor;
    do
        Visit(visitor);
    while (visitor);
}

// 0x0016ab10: IInputSerializerStream::_ExchangeObject (180 bytes)
void IInputSerializerStream::_ExchangeObject(ZSerializable &serializable) {
    serializable.PreLoad(*this);
    serializable.LoadObject(*this);
    if (!serializable.PostLoad(*this))
        m_ProcessTable[PostProcessWrite++] = &serializable;
    if (m_Content == CONTENT_SavedGame)
        serializable.LoadSave(*this, false);
}

// 0x0016abc4: IInputSerializerStream::PostProcess (220 bytes)
void IInputSerializerStream::PostProcess() {
    for (uint32 pass = 0; PostProcessWrite != 0; pass++) {
        uint32 count = PostProcessWrite;
        PostProcessWrite = 0;
        for (uint32 i = 0; i < count; i++) {
            if (!m_ProcessTable[i]->PostProcess(1 << m_Content, pass))
                m_ProcessTable[PostProcessWrite++] = m_ProcessTable[i];
        }
    }
}

// 0x0016aca0: IInputSerializerStream::ExchangeREF (60 bytes)
void IInputSerializerStream::ExchangeREF(ZToken token, IREFConverter &ref_converter) {
    uint32 serialnumber;
    Exchange(token, serialnumber);
    ref_converter.SetRef(serialnumber);
}

// 0x0016acdc: IInputSerializerStream::ExchangeReftab (160 bytes)
void IInputSerializerStream::ExchangeReftab(ZToken token, REFTAB &reftab) {
    uint32 size;
    ExchangeContainer(token, size);
    reftab.Clear();
    uint32 reference;
    for (uint32 i = size; i-- != 0;) {
        Exchange(ZToken::Void, reference);
        reftab.Add(reference);
    }
}

// 0x0016ad7c: IOutputSerializerStream::_ExchangeObject (144 bytes)
void IOutputSerializerStream::_ExchangeObject(ZSerializable &serializable) {
    serializable.PreSave(*this);
    serializable.SaveObject(*this);
    serializable.PostSave(*this);
    if (m_Content == CONTENT_SavedGame)
        serializable.LoadSave(*this, true);
}

// 0x0016ae0c: IOutputSerializerStream::ExchangeREF (80 bytes)
void IOutputSerializerStream::ExchangeREF(ZToken token, IREFConverter &ref_converter) {
    uint32 serialnumber = ref_converter.GetRef();
    Exchange(token, serialnumber);
}

// 0x0016ae5c: IOutputSerializerStream::ExchangeReftab (180 bytes)
void IOutputSerializerStream::ExchangeReftab(ZToken token, REFTAB &reftab) {
    uint32 size = reftab.Count();
    ExchangeContainer(token, size);
    RefRun run;
    reftab.RunInitNxtRef(&run);
    uint32 reference = reftab.RunNxtRef(&run);
    while (run._RunPtr != 0) {
        Exchange(ZToken::Void, reference);
        reference = reftab.RunNxtRef(&run);
    }
}

// 0x0043f2a8: IInputSerializerStream::~IInputSerializerStream (116 bytes)

// 0x0043f31c: IInputSerializerStream::~IInputSerializerStream (120 bytes)

// 0x0043f394: IOutputSerializerStream::~IOutputSerializerStream (36 bytes)

// 0x0043f3b8: IOutputSerializerStream::~IOutputSerializerStream (52 bytes)
