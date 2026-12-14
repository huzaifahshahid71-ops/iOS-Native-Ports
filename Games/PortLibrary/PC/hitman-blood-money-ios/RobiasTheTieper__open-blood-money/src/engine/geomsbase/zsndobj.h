#ifndef OPENBLOOD_INCLUDE_ENGINE_GEOMSBASE_ZSNDOBJ_H
#define OPENBLOOD_INCLUDE_ENGINE_GEOMSBASE_ZSNDOBJ_H
#include "openblood/engine_types.h"

enum {
    SNDOBJ_GEOMCON_REMOVE_MASK = 0x38003
};

enum {
    SOUNDCON_ClearedOnActivate = 0x40000000
};

// Category of bound tree a scene object participates in. The enum is shared
// engine state; its original common header is not recoverable, so it is
// declared here for the object that overrides the query.
#include "openblood/eglobaltreetype.h"

// 32-bit audio and sound-reference handles; STABS records both members as
// handles rather than pointers.

#include "engine/geomsbase/zpropertyinfo.h"
#include "engine/geomsbase/zstdobj.h"
#include "engine/zstdlib/zbasegeom.h"
#include "engine/serializerlib/ext_zmsg.h"

namespace RTP { struct ZPropertyInfo; }
#include "engine/geomsbase/zgeomvalidator.h"

class ZGEOMCLASSINFO;
class ZSoundObject;
class ZSNDOBJ : public ZSTDOBJ {
public:
    ZSNDOBJ(const char *Name, ZBaseGeom *pBaseGeom);
    virtual ~ZSNDOBJ();
    virtual void CalcCenSize();
    virtual void Activate(bool bActive);
    virtual void ClassInit();
    virtual void ClassInit2();
    virtual int32 ClassCommand(ZMSG Msg, void *pData);
    virtual void CopyData(const ZGEOM *Source);
    void GetObjectIdAndMask(TypeID &id, TypeID &mask) const;
    ZGEOMCLASSINFO *GetOldClassInfo() const;
    static ZGEOMCLASSINFO &m_OldClassInfo;
    TypeID GetObjectId() const;
    static TypeID m_Id;
    static TypeID m_Mask;
    const ZPropertyInfo &GetProperties() const;
    static ZPropertyInfo Info;
    static ZMessageResolver m_msgDeleteSound;
    static ZMessageResolver m_msgActivateSound;
    static ZMessageResolver m_msgDeactivateSound;
    static ZMessageResolver m_msgActivate;
    static ZMessageResolver m_msgDeactivate;
    eGlobalTreeType GetBoundTreeType();
    bool DisableParentBoundAdjust();
    void PostClassInit2();
    virtual void ModifyGeomCon(int32 AddBits, int32 RemoveBits);
    void Free();
    bool Start(float fadein);
    bool Stop(float fadeout);
    void SetNewParent(REF rParent);
    bool AttachToDefaultRoom(bool bOverride);
    ZSoundObject *GetSoundObject();

    AUDIOREF m_AudioRef;                           // 0x10
    SREF m_rZSoundRef;                             // 0x14
    bool m_bPlayable;                              // 0x18
    bool m_bActive;                                // 0x19
};

// The pinned EE toolchain ships no <stddef.h>, so member offsets are checked
// with the standard null-object address idiom in compile-time array bounds.
#define OPENBLOOD_MEMBER_OFFSET(type, member) ((unsigned int)&(((type *)0)->member))
typedef char check_zsndobj_size[(sizeof(void *) != 4 || (sizeof(ZSNDOBJ) == 0x1c)) ? 1 : -1];
#if defined(OPENBLOOD_TARGET_PS2)
typedef char check_zsndobj_audioref_offset[(OPENBLOOD_MEMBER_OFFSET(ZSNDOBJ, m_AudioRef) == 0x10) ? 1 : -1];
typedef char check_zsndobj_soundref_offset[(OPENBLOOD_MEMBER_OFFSET(ZSNDOBJ, m_rZSoundRef) == 0x14) ? 1 : -1];
typedef char check_zsndobj_playable_offset[(OPENBLOOD_MEMBER_OFFSET(ZSNDOBJ, m_bPlayable) == 0x18) ? 1 : -1];
typedef char check_zsndobj_active_offset[(OPENBLOOD_MEMBER_OFFSET(ZSNDOBJ, m_bActive) == 0x19) ? 1 : -1];
#endif
struct ZSNDOBJAlignmentProbe {
    unsigned char leading_byte;
    ZSNDOBJ value;
};
#if defined(OPENBLOOD_TARGET_PS2)
typedef char check_zsndobj_alignment[(OPENBLOOD_MEMBER_OFFSET(ZSNDOBJAlignmentProbe, value) == 4) ? 1 : -1];
#endif
#undef OPENBLOOD_MEMBER_OFFSET

#endif
