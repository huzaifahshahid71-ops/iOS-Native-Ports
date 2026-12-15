#ifndef OPENBLOOD_INCLUDE_ENGINE_GEOMSBASE_ZLIST_H
#define OPENBLOOD_INCLUDE_ENGINE_GEOMSBASE_ZLIST_H

#include "engine/geomsbase/zgeom.h"

struct REFTAB;
struct MeshNrs;
class ISerializerStream;

#include "engine/geomsbase/zpropertyinfo.h"

namespace RTP { struct ZPropertyInfo; }
#include "engine/geomsbase/zgeomvalidator.h"

struct REFTAB32;

enum {
    GEOMCLASS_List = 0x0800001a
};

class ZLIST : public ZGEOM {
public:
    ZLIST(const char *Name = 0, ZBaseGeom *pBaseGeom = 0);
    virtual ~ZLIST();
    void Cleanup();
    virtual void CalcCenSize();
    virtual void SendCommandRecursive(ZMSG msg, void *pData, ZGEOM *pCaller);
    virtual bool CheckPointInside(const float *p0, float fDotDist) const;
    virtual void SendCommandToList(ZMSG msg, void *pData);
    virtual void AddGeom(REF GeomRef);
    virtual void AddGeom(ZGEOM *pZGeom);
    virtual void RemoveGeom(REF GeomRef);
    virtual void RemoveGeom(ZGEOM *pZGeom);
    virtual bool AddMeshNrs(MeshNrs *MeshNrsPtr);
    virtual int Script_GetRefNr(int lIdx);
    virtual int Script_GetCount();
    void GetObjectIdAndMask(TypeID &id, TypeID &mask) const;
    TypeID GetObjectId() const;
    static TypeID m_Id;
    static TypeID m_Mask;
    ZGEOMCLASSINFO *GetOldClassInfo() const;
    static ZGEOMCLASSINFO &m_OldClassInfo;
    void ClassInit();
    const ZPropertyInfo &GetProperties() const;
    static ZPropertyInfo Info;
    static ZLIST *m_TrackLinkObjectsInstance;
    void Setup();
    bool PostLoad(ISerializerStream &stream);
    bool DisableParentBoundAdjust();
    void GetGeomList(REFTAB32 &reftab);
    void SetGeomList(const REFTAB32 &reftab);

    REFTAB *m_pZList;                             // 0x10
};

// C++98 compatible compile-time checks for the historical compiler. The
// static_cast below is valid only when the member has the recovered
// bool (void) interface; the operand is unevaluated and emits no code.
#if defined(OPENBLOOD_TARGET_PS2)
typedef char check_zlist_size[(sizeof(ZLIST) == 0x14) ? 1 : -1];
typedef char check_zlist_align[(__alignof__(ZLIST) == 4) ? 1 : -1];
typedef char check_zlist_zlist_offset[(((char *)&((ZLIST *)0)->m_pZList - (char *)0) == 0x10) ? 1 : -1];
#endif

#endif
