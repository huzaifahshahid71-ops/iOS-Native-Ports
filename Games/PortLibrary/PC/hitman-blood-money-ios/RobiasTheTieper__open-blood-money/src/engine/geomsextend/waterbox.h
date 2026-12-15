#ifndef OPENBLOOD_INCLUDE_ENGINE_GEOMSEXTEND_WATERBOX_H
#define OPENBLOOD_INCLUDE_ENGINE_GEOMSEXTEND_WATERBOX_H

#include "openblood/engine_types.h"
#include "engine/geomsbase/zstdobj.h"
#include "engine/zstdlib/reftab.h"
#include "engine/serializerlib/ext_zmsg.h"

class ISerializerStream;

#include "engine/system/sysmem.h"

struct ZWaterBox;

class ZWaterBoxManager : public ZComponentSingleton<ZWaterBoxManager, ZRuntimeComponentBase> {
public:
    void NukeAndRestart();
    bool Add(ZWaterBox *pWaterBox);
    bool Add(REF WaterBox);
    void Remove(const ZWaterBox *pWaterBox);
    void Remove(REF WaterBox);

    uint32 Count() const { return m_WaterBoxList.Count(); }
    ZWaterBox *operator[](uint32 nIndex) { return Find(nIndex); }

    ZWaterBox *Find(ZGEOM *pGeom) const;
    ZWaterBox *Find(uint32 nIndex) const;

private:
    REFTAB32 m_WaterBoxList;  // 0x10
};

typedef char check_zwaterboxmanager_size[(sizeof(void *) != 4 || (sizeof(ZWaterBoxManager) == 0xbc)) ? 1 : -1];

#include "engine/geomsbase/zprimitive.h"
#if defined(OPENBLOOD_TARGET_PS2)
typedef char check_zboxprimitive_size[(sizeof(ZBoxPrimitive) == 0x1c) ? 1 : -1];
typedef char check_zboxprimitive_align[(__alignof__(ZBoxPrimitive) == 4) ? 1 : -1];
typedef char check_zboxprimitive_scale_offset[(((char *)&((ZBoxPrimitive *)0)->m_vScale - (char *)0) == 0x10) ? 1 : -1];
#endif

// The geometry reference table at 0x1c and the current-position vector at
// 0xc8 are the only ZWaterBox members the recovered methods access.
#include "engine/geomsbase/zpropertyinfo.h"

namespace RTP { struct ZPropertyInfo; }
#include "engine/geomsbase/zgeomvalidator.h"

struct ZWaterBox : public ZBoxPrimitive {
    ZWaterBox(const char *Name, ZBaseGeom *pBaseGeom);
    virtual ~ZWaterBox();
    virtual void ClassInit();
    virtual void ClassFrameUpdate();
    virtual int32 ClassCommand(ZMSG Msg, void *pData);
    virtual void CopyData(const ZGEOM *Source);
    void GetObjectIdAndMask(TypeID &id, TypeID &mask) const;
    TypeID GetObjectId() const;
    static TypeID m_Id;
    static TypeID m_Mask;
    ZGEOMCLASSINFO *GetOldClassInfo() const;
    static ZGEOMCLASSINFO &m_OldClassInfo;
    const ZPropertyInfo &GetProperties() const;
    static ZPropertyInfo Info;
    static ZMessageResolver m_msgSetCurrent;
    static ZMessageResolver m_msgRemoveGeom;
    static ZMessageResolver m_msgWaterBoxEnter;
    static ZMessageResolver m_msgWaterBoxLeave;
    REFTAB32 m_Geoms;                 // 0x1c geometry references
    V3 m_vCurrent;                    // 0xc8 current water position

    bool Exists(REF geom) const;
    bool Add(REF geom);
    void Remove(REF geom);
    bool PostLoad(ISerializerStream &stream);

private:
    void RemoveLostGeoms();
};

#if defined(OPENBLOOD_TARGET_PS2)
typedef char check_waterbox_size[(sizeof(ZWaterBox) == 0xd4) ? 1 : -1];
typedef char check_waterbox_align[(__alignof__(ZWaterBox) == 4) ? 1 : -1];
typedef char check_waterbox_geoms_offset[(((char *)&((ZWaterBox *)0)->m_Geoms - (char *)0) == 0x1c) ? 1 : -1];
typedef char check_waterbox_current_offset[(((char *)&((ZWaterBox *)0)->m_vCurrent - (char *)0) == 0xc8) ? 1 : -1];
#endif

#endif
