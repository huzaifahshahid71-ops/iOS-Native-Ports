#ifndef OPENBLOOD_INCLUDE_ENGINE_ZSTDLIB_ZBITFIELD_H
#define OPENBLOOD_INCLUDE_ENGINE_ZSTDLIB_ZBITFIELD_H

#include "openblood/engine_types.h"

class ZBitfieldBase {
protected:
    uint32 m_Bitfield;

public:
    ZBitfieldBase(uint32 lBitfield) : m_Bitfield(lBitfield) {}
    uint32 GetBitfield() const { return m_Bitfield; }
    void SetBitfield(uint32 lBitfield) { m_Bitfield = lBitfield; }
};

template <typename T>
class ZBitfield : public ZBitfieldBase {
public:
    ZBitfield() : ZBitfieldBase(0) {}
    ZBitfield(uint32 lBitfield) : ZBitfieldBase(lBitfield) {}
    ZBitfield &operator=(const uint32 bitfield) {
        m_Bitfield = bitfield;
        return *this;
    }
};

typedef char check_zbitfieldbase_size[(sizeof(ZBitfieldBase) == 4) ? 1 : -1];
typedef char check_zbitfieldbase_align[(__alignof__(ZBitfieldBase) == 4) ? 1 : -1];

#endif
