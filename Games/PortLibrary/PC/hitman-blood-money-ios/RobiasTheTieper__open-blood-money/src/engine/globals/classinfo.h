#ifndef OPENBLOOD_INCLUDE_ENGINE_GLOBALS_CLASSINFO_H
#define OPENBLOOD_INCLUDE_ENGINE_GLOBALS_CLASSINFO_H

#include "openblood/engine_types.h"

// SetTypeIDAndMask forwards its two TypeID arguments to the hook stored at
// 0x20; the call at 0x00128440 passes id in a0 and mask in a1.
typedef void (*pfnSetTypeIDAndMask)(TypeID id, TypeID mask);

struct ZCLASSINFO {
    ZCLASSINFO(const char *szClassInfoName, int32 ClassInfoType)
        : m_szClassInfoName(szClassInfoName), m_iClassInfoType(ClassInfoType) {
    }

    const char *m_szClassInfoName;  // 0x00
    int32 m_iClassInfoType;         // 0x04
    int32 m_lSceneInstanceCount;    // 0x08
    ZCLASSINFO *Parent;             // 0x0c
    ZCLASSINFO *Prev;               // 0x10
    ZCLASSINFO *Next;               // 0x14

    const char *ClassInfoName() const { return m_szClassInfoName; }
};

enum ClassInfoType {
    CIT_GeomClass = 0,
    CIT_RoutClass = 1,
    CIT_GlobalResourceClass = 2,
    CIT_GeomResourceClass = 3,
    CIT_RoutResourceClass = 4,
    CIT_ScriptResourceClass = 5,
    CIT_ViewFactoryClass = 6
};

struct ZNonResourceClassInfo : ZCLASSINFO {
    ZNonResourceClassInfo(const char *szClassInfoName, int32 ClassInfoType, uint32 lSize, const char *szParameters);
    ~ZNonResourceClassInfo() {}

    uint32 m_lSize;                 // 0x18
    bool m_bResourceLinked;         // 0x1c
};

struct ZGEOMCLASSINFOLayoutCheck;

struct ZGEOMCLASSINFO : ZNonResourceClassInfo {
    friend struct ZGEOMCLASSINFOLayoutCheck;

public:
    ZGEOMCLASSINFO(const char *szClassInfoName, uint32 lSize, const char *szParameters, uint32 lType,
        uint32 lGeomCases, const char *szParentClass, pfnSetTypeIDAndMask pSetTypeIDAndMask,
        TypeID *pClassId, TypeID *pMaskId)
        : ZNonResourceClassInfo(szClassInfoName, CIT_GeomClass, lSize, szParameters) {
        m_pSetTypeIDAndMask = pSetTypeIDAndMask;
        m_lType = lType;
        m_lGeomCases = lGeomCases;
        m_szParentClass = szParentClass;
        m_pClassId = pClassId;
        m_pMaskId = pMaskId;
    }

    void SetTypeIDAndMask(TypeID id, TypeID mask);
    bool IsDerivedFrom(const ZGEOMCLASSINFO *pOtherGeomClassInfo) const;
    uint32 Type() const { return m_lType; }
    // The class id and mask live in the class's own statics; the class info
    // only points at them.
    TypeID GetClassId() const { return *m_pClassId; }
    TypeID GetMaskId() const { return *m_pMaskId; }
    const char *ParentClass() const { return m_szParentClass; }

protected:
    pfnSetTypeIDAndMask m_pSetTypeIDAndMask;  // 0x20
    uint32 m_lType;                           // 0x24
    uint32 m_lGeomCases;                      // 0x28
    const char *m_szParentClass;              // 0x2c
    TypeID *m_pClassId;                       // 0x30
    TypeID *m_pMaskId;                        // 0x34

public:
    uint16 m_iClassInfoNr;                    // 0x38
};

inline bool ZGEOMCLASSINFO::IsDerivedFrom(const ZGEOMCLASSINFO *pOtherGeomClassInfo) const {
    if (!pOtherGeomClassInfo)
        return false;
    return (GetClassId() & pOtherGeomClassInfo->GetMaskId()) == pOtherGeomClassInfo->GetClassId();
}

typedef char check_zclassinfo_size[(sizeof(void *) != 4 || (sizeof(ZCLASSINFO) == 0x18)) ? 1 : -1];
typedef char check_zclassinfo_align[(sizeof(void *) != 4 || (__alignof__(ZCLASSINFO) == 4)) ? 1 : -1];
typedef char check_znonresourceclassinfo_size[(sizeof(void *) != 4 || (sizeof(ZNonResourceClassInfo) == 0x20)) ? 1 : -1];
typedef char check_znonresourceclassinfo_align[(sizeof(void *) != 4 || (__alignof__(ZNonResourceClassInfo) == 4)) ? 1 : -1];
typedef char check_zgeomclassinfo_size[(sizeof(void *) != 4 || (sizeof(ZGEOMCLASSINFO) == 0x3c)) ? 1 : -1];
typedef char check_zgeomclassinfo_align[(sizeof(void *) != 4 || (__alignof__(ZGEOMCLASSINFO) == 4)) ? 1 : -1];

#if defined(OPENBLOOD_TARGET_PS2)
struct ZGEOMCLASSINFOLayoutCheck {
    typedef char check_zgeomclassinfo_settypeidandmask_offset[((unsigned int)&(((ZGEOMCLASSINFO *)0)->m_pSetTypeIDAndMask) == 0x20) ? 1 : -1];
    typedef char check_zgeomclassinfo_classinfonr_offset[((unsigned int)&(((ZGEOMCLASSINFO *)0)->m_iClassInfoNr) == 0x38) ? 1 : -1];
};
#endif

typedef void (ZGEOMCLASSINFO::*ZGEOMCLASSINFOSetTypeIDAndMaskMethod)(TypeID id, TypeID mask);

#endif
