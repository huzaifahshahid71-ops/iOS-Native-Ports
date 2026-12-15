#ifndef OPENBLOOD_INCLUDE_ENGINE_GEOMSEXTEND_ALLOCMANY_H
#define OPENBLOOD_INCLUDE_ENGINE_GEOMSEXTEND_ALLOCMANY_H

#include "openblood/engine_types.h"
#include "engine/geomsbase/cbaseevent.h"
class ZGEOM;
#include "engine/geomsbase/zgeomvalidator.h"
#include "engine/geomsbase/zpropertyinfo.h"
#include "engine/geomsbase/zgroup.h"

class ISerializerStream;
class ZGROUP;
class ZGEOMCLASSINFO;
struct ZBaseGeom;

enum EOperation {
    TO_DEACTIVATE = 0,
    TO_DELETE = 1
};

class ZAllocMany : public ZGROUP {
    friend struct cProperties;
public:
    ZAllocMany(const char *szName, ZBaseGeom *pBaseGeom);
    virtual ~ZAllocMany();
    virtual void PostSave(ISerializerStream &stream);
    virtual bool PostLoad(ISerializerStream &stream);
    virtual void Activate(bool b);
    virtual void ClassInit();
    virtual void ClassInit2();
    virtual void PostClassInit();
    virtual ZGEOM *Duplicate(ZGROUP *pDestGroup, const char *szName, bool Recursive);
    virtual ZGEOM *DuplicateInit(ZGROUP *pDestGroup, const float *m0, const float *p0, const char *DupName, bool Recursive);
    virtual void CopyData(const ZGEOM *pSrc);
    const ZPropertyInfo &GetProperties() const;
    static ZPropertyInfo Info;
    TypeID GetObjectId() const;
    static TypeID m_Id;
    static TypeID m_Mask;
    void GetObjectIdAndMask(TypeID &id, TypeID &mask) const;
    ZGEOMCLASSINFO *GetOldClassInfo() const;
    static ZGEOMCLASSINFO &m_OldClassInfo;
    ZAllocMany *AllocOne(ZGROUP *pParent, bool AllocCyclic);
    void FreeOne(ZAllocMany *pGeom, bool ReorderArray);
    ZGEOM *DuplicateInitAsOriginal(ZGROUP *pDestGroup, const float *m0, const float *p0, const char *DupName, bool Recursive);
    void Free(bool ReorderArray);
    int16 GetNumFree() const { return m_iNumFree; }

    friend class ZCigs;
    friend class ZHM3ClipParticleControl;

private:
    int16 m_iNumObjects;                          // 0x4a
    int16 m_iNumFree;                             // 0x4c
    int16 m_iFreeIndex;                           // 0x4e
    bool m_bNeedClean;                            // 0x50
    unsigned char unknown_051[3];
    ZAllocMany *m_pOriginal;                      // 0x54
    ZMSG m_msgActivate;                           // 0x58
    bool m_bClone;                                // 0x5a
    unsigned char unknown_05b[1];
    REF m_rCloneGroup;                            // 0x5c
    bool m_bInitClones;                           // 0x60
    unsigned char unknown_061[3];
    ZAllocMany **m_pFreeObjects;                  // 0x64
};

class CTimeOutDelete : public CBaseEvent<ZGEOM> {
    friend struct cProperties;
public:
    CTimeOutDelete() : m_fEndTime(0) {}
    virtual ~CTimeOutDelete();
    const ZPropertyInfo &GetProperties() const;
    static ZPropertyInfo Info;
    EEventPriority GetEventPriority() const;
    int32 Command(ZMSG Msg, void *pData);
    virtual bool PostLoad(ISerializerStream &stream);
    virtual void Init();
    virtual void FrameUpdate();

protected:
    void StartCountdown();

    float m_fTimeOut;
    ZMSG m_msgActivate;
    bool m_bAutoStart;
    unsigned char unknown_037[1];
    EOperation m_eOperation;
    TIMETYPE m_fEndTime;
};

typedef char check_zallocmany_size[(sizeof(void *) != 4 || (sizeof(ZAllocMany) == 0x68)) ? 1 : -1];
typedef char check_ctimeoutdelete_size[(sizeof(void *) != 4 || (sizeof(CTimeOutDelete) == 0x40)) ? 1 : -1];

#endif
