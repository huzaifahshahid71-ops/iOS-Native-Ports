#ifndef OPENBLOOD_INCLUDE_HITMAN3_BACKGROUND_COMBINEITEMS_H
#define OPENBLOOD_INCLUDE_HITMAN3_BACKGROUND_COMBINEITEMS_H

class REFTAB;
class ZItem;
class ZItemTemplate;
#include "engine/geomsbase/zstdobj.h"
#include "engine/geomsbase/zgroup.h"
#include "engine/geomsbase/zgeomvalidator.h"
#include "engine/geomsbase/zpropertyinfo.h"
#include "engine/zstdlib/reftab.h"
#include "engine/serializerlib/ext_zmsg.h"

class ZIKHAND;
#include "hitman3/characters/hm3itemtype.h"

class ZHM3CombineItems : public ZGROUP {
    friend struct cProperties;
public:
    ZHM3CombineItems(const char *pName, ZBaseGeom *pBaseGeom);
    virtual ~ZHM3CombineItems();
    bool PostLoad(ISerializerStream &Stream);
    const ZPropertyInfo &GetProperties() const;
    TypeID GetObjectId() const;
    void GetObjectIdAndMask(TypeID &id, TypeID &mask) const;
    ZGEOMCLASSINFO *GetOldClassInfo() const;
    void ClassInit2();
    int32 ClassCommand(ZMSG Msg, void *pData);
    void CombineItems(ZItem *pCombine1, ZItem *pCombine2);
    void SpawnCombineItems(ZGEOM *pGeom);
    void DetachAndInactivateItem(ZItem *pItem);
    ZIKHAND *GetItemHand(ZItem *pItem);
    EHM3ItemType GetItemType(ZGEOM *pGeom);
    void CopyData(const ZGEOM *pZSourceGeom);

    static TypeID m_Id;
    static TypeID m_Mask;
    static ZGEOMCLASSINFO &m_OldClassInfo;
    static ZPropertyInfo Info;
    static ZMessageResolver m_msgCombineItems;

private:
    ZItemTemplate *m_pCombine1;
    ZItemTemplate *m_pCombine2;
    int32 m_iAllocNumber;
    int32 m_iSpawnedNumber;
    bool m_bSpawnInInventory;
    REF m_rCombine1;
    REF m_rCombine2;
    REFTAB *m_pCombineCloneGroups;
};

typedef char check_zhm3combineitems_size[(sizeof(void *) != 4 || (sizeof(ZHM3CombineItems) == 0x6c)) ? 1 : -1];

#endif
