#ifndef OPENBLOOD_INCLUDE_ENGINE_DRAWING__PS2_LOADER_SEQUENCE_PLAYER_PS2_H
#define OPENBLOOD_INCLUDE_ENGINE_DRAWING__PS2_LOADER_SEQUENCE_PLAYER_PS2_H

#include "openblood/engine_types.h"
#include "engine/drawing/loader_sequence_player_base.h"

// One entry of the packed geoms table in a compiled world file. The low 24 bits
// of lCompiledGeomOffset hold the word offset of the matching SCompiledGeom
// record; the loader resolves the entry by its TypeID.
struct SPackedGeomsTree {
    endian_uint32 lCompiledGeomOffset;
    endian_uint32 lLightListID;
};

class ZLoader_Sequence_PS2 : public ZLoader_Sequence_Player_Base {
public:
    ZLoader_Sequence_PS2();
    virtual ~ZLoader_Sequence_PS2();
    static ZLoader_Sequence_Player_Base *Create();

protected:
    virtual void Start();
    virtual void Finish();
    virtual void Progress(float fProgress);
    virtual void Disable_Render();
    virtual void Enable_Render();

private:
    bool m_bSuccess; // 0x4
};

typedef char check_zloader_sequence_ps2_size[(sizeof(void *) != 4 || (sizeof(ZLoader_Sequence_PS2) == 0x8)) ? 1 : -1];
typedef char check_zloader_sequence_ps2_align[(sizeof(void *) != 4 || (__alignof__(ZLoader_Sequence_PS2) == 4)) ? 1 : -1];

void LoadHandlerInit(void *pxData);
void LoadHandlerExit(void *pxData);

extern bool g_interrupt;

struct ZSet_Create_Func {
    ZSet_Create_Func(ZLoader_Sequence_Player_Base *(*pCreate_Func)()) {
        ZLoader_Sequence_Player::m_pCreate_Func = pCreate_Func;
    }
};

#endif
