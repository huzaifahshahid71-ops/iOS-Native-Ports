#ifndef OPENBLOOD_INCLUDE_COMMON_CONTAINERS_BLOCK_ARRAY_H
#define OPENBLOOD_INCLUDE_COMMON_CONTAINERS_BLOCK_ARRAY_H

#include "openblood/engine_types.h"

class ZBlockArrayBase {
public:
    uint32 GetSize() const { return m_Size; }
    void Resize(const uint32 size);
    void Setup(const uint32 size);
    void Cleanup();
    void *GetItem(const uint32 index) {
        if (index >= m_Size)
            Resize(index + 1);
        return m_PrimaryArray[index >> m_BlockSizeExhibitor] + (index & m_SubIndexMask) * m_ItemSize;
    }

protected:
    char *GetItemAddress(const uint32 index) const {
        return m_PrimaryArray[index >> m_BlockSizeExhibitor] + (index & m_SubIndexMask) * m_ItemSize;
    }
    ZBlockArrayBase(const uint32 item_size, const uint32 block_size_exhibitor);
    virtual ~ZBlockArrayBase();

private:
    uint32 CalculatePrimaryArraySize(uint32 size) { return (size + m_SubIndexMask) >> m_BlockSizeExhibitor; }
    void SetupWithoutInit(const uint32 size);
    void ConstructItems(const uint32 from, const uint32 to);
    void DestructItems(const uint32 from, const uint32 to);
    virtual void Construct(void *address) const = 0;
    virtual void Destruct(void *address) const = 0;
    virtual void Copy(void *to, const void *from) const = 0;

    const uint32 m_ItemSize;                // 0x04
    const uint32 m_BlockSizeExhibitor;      // 0x08
    const uint32 m_SubIndexMask;            // 0x0c
    uint32 m_PrimaryArrayCapacity;          // 0x10
    char **m_PrimaryArray;                  // 0x14
    uint32 m_Size;                          // 0x18
};

typedef char check_zblockarraybase_size[(sizeof(void *) != 4 || (sizeof(ZBlockArrayBase) == 0x1c)) ? 1 : -1];

#endif
