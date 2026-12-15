#ifndef OPENBLOOD_INCLUDE_ENGINE_DRAWING_OLD__PS2_MAGICMEMSAVE_H
#define OPENBLOOD_INCLUDE_ENGINE_DRAWING_OLD__PS2_MAGICMEMSAVE_H

#include "openblood/engine_types.h"

class CMagicMemSave {
public:
    CMagicMemSave() : m_bReadyForUpload(true) {}
    void Upload(void *pPtr, uint32 uSizeIn1024Bytes, uint32 uDstPtr);
    void Download(void *pPointerDest, uint32 uSizeIn1024Bytes, uint32 uGSPtr);
private:
    void Fetch(uint32 base_addr, uint32 uGSSrc, uint32 uQuadSize);

    void *m_pPtr; // 0x0
    uint32 m_uSizeIn1024Bytes; // 0x4
    bool m_bReadyForUpload; // 0x8
};

#endif
