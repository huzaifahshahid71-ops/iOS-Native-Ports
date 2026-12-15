#include "common/containers/block_array.h"

// 0x0010e4e0: ZBlockArrayBase::ZBlockArrayBase (52 bytes)
ZBlockArrayBase::ZBlockArrayBase(const uint32 item_size, const uint32 block_size_exhibitor)
    : m_ItemSize(item_size),
      m_BlockSizeExhibitor(block_size_exhibitor),
      m_SubIndexMask((1 << block_size_exhibitor) - 1) {
    m_PrimaryArray = 0;
    m_PrimaryArrayCapacity = 0;
    m_Size = 0;
}

// 0x0010e514: ZBlockArrayBase::~ZBlockArrayBase (16 bytes)
ZBlockArrayBase::~ZBlockArrayBase() {}

// 0x0010e524: ZBlockArrayBase::~ZBlockArrayBase (16 bytes)

// 0x0010e534: ZBlockArrayBase::~ZBlockArrayBase (32 bytes)

// 0x0010e554: ZBlockArrayBase::Resize (392 bytes)
void ZBlockArrayBase::Resize(const uint32 size) {
    if (size == m_Size) {
        return;
    }
    const uint32 primary_array_size = CalculatePrimaryArraySize(m_Size);
    const uint32 new_primary_array_size = CalculatePrimaryArraySize(size);
    if (m_Size < size) {
        if (primary_array_size < new_primary_array_size) {
            const uint32 secondary_array_size = m_ItemSize << m_BlockSizeExhibitor;
            if (m_PrimaryArrayCapacity < new_primary_array_size) {
                m_PrimaryArrayCapacity = new_primary_array_size * 2;
                char **new_primary_array = new char *[new_primary_array_size * 2];
                for (uint32 c = 0; c < primary_array_size; c++) {
                    new_primary_array[c] = m_PrimaryArray[c];
                }
                if (m_PrimaryArray) {
                    delete[] m_PrimaryArray;
                }
                m_PrimaryArray = new_primary_array;
            }
            for (uint32 c = primary_array_size; c < new_primary_array_size; c++) {
                m_PrimaryArray[c] = new char[secondary_array_size];
            }
        }
        ConstructItems(m_Size, size);
    } else {
        DestructItems(m_Size, size);
        for (uint32 c = new_primary_array_size; c < primary_array_size; c++) {
            if (m_PrimaryArray[c]) {
                delete[] m_PrimaryArray[c];
            }
        }
    }
    m_Size = size;
}

// 0x0010e6dc: ZBlockArrayBase::SetupWithoutInit (252 bytes)
void ZBlockArrayBase::SetupWithoutInit(const uint32 size) {
    const uint32 new_primary_array_size = CalculatePrimaryArraySize(size);
    m_PrimaryArrayCapacity = new_primary_array_size * 2;
    m_PrimaryArray = new char *[new_primary_array_size * 2];
    const uint32 secondary_array_size = m_ItemSize << m_BlockSizeExhibitor;
    for (uint32 i = 0; i < new_primary_array_size; i++) {
        m_PrimaryArray[i] = new char[secondary_array_size];
    }
    for (uint32 c = new_primary_array_size; c < m_PrimaryArrayCapacity; c++) {
        m_PrimaryArray[c] = 0;
    }
    m_Size = size;
}

// 0x0010e7d8: ZBlockArrayBase::Setup (60 bytes)
void ZBlockArrayBase::Setup(const uint32 size) {
    SetupWithoutInit(size);
    ConstructItems(0, size);
}

// 0x0010e814: ZBlockArrayBase::Cleanup (160 bytes)
void ZBlockArrayBase::Cleanup() {
    DestructItems(m_Size, 0);
    for (uint32 block = CalculatePrimaryArraySize(m_Size); block-- != 0;) {
        if (m_PrimaryArray[block]) {
            delete[] m_PrimaryArray[block];
        }
    }
    if (m_PrimaryArray) {
        delete[] m_PrimaryArray;
    }
}

// 0x0010e8b4: ZBlockArrayBase::ConstructItems (140 bytes)
void ZBlockArrayBase::ConstructItems(const uint32 from, const uint32 to) {
    for (uint32 c = from; c < to; c++) {
        Construct(GetItemAddress(c));
    }
}

// 0x0010e940: ZBlockArrayBase::DestructItems (144 bytes)
void ZBlockArrayBase::DestructItems(const uint32, const uint32 to) {
    for (uint32 c = m_Size; to < c;) {
        c--;
        Destruct(GetItemAddress(c));
    }
}

