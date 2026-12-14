#ifndef OPENBLOOD_INCLUDE_ENGINE_GEOMSEXTEND_BONESCLASS_H
#define OPENBLOOD_INCLUDE_ENGINE_GEOMSEXTEND_BONESCLASS_H

#include "openblood/engine_types.h"
#include "engine/geomsbase/cbaseevent.h"
class ZPlayer;
#include "engine/zstdlib/reftab.h"
#include "engine/zstdlib/zrtstring.h"
class ZLNKOBJ;

class ISerializerStream;

struct ZToggleStartLayoutCheck;

#include "engine/geomsbase/zpropertyinfo.h"

namespace RTP { struct ZPropertyInfo; }
class ZToggleStart : public CBaseEvent<ZPlayer> {
    friend struct cProperties;
    friend struct ZToggleStartLayoutCheck;

public:
    ZToggleStart();
    virtual ~ZToggleStart();
    const ZPropertyInfo &GetProperties() const;
    static ZPropertyInfo Info;
    bool PostLoad(ISerializerStream &stream);
    void GetStartPoses(REFTAB32 &start_poses);
    void SetStartPoses(const REFTAB32 &start_poses);
    virtual void FrameUpdate();
    virtual void End();

private:
    REFTAB m_pStartPoses;          // 0x30 embedded start-pose reference table
    int32 m_dwCurPos;              // 0x4c current start-pose index
    int32 m_dwKey;                 // 0x50 toggle key
};

class ZStartAnim : public CBaseEvent<ZLNKOBJ> {
    friend struct cProperties;
public:
    ZStartAnim();
    virtual ~ZStartAnim();
    virtual const ZPropertyInfo &GetProperties() const;
    virtual void Init();
    static ZPropertyInfo Info;

protected:
    REF m_rStartPos;       // 0x30
    ZRTString m_pszName;   // 0x34
    bool m_bUseAnimHandle; // 0x38
    unsigned char unknown_039[3];
    float m_fSpeed;        // 0x3c
};

#if defined(OPENBLOOD_TARGET_PS2)
typedef char check_zstartanim_size[(sizeof(ZStartAnim) == 0x40) ? 1 : -1];
typedef char check_ztogglestart_size[(sizeof(ZToggleStart) == 0x54) ? 1 : -1];
typedef char check_ztogglestart_align[(__alignof__(ZToggleStart) == 4) ? 1 : -1];
struct ZToggleStartLayoutCheck {
    typedef char check_ztogglestart_startposes_offset[((unsigned int)&(((ZToggleStart *)0)->m_pStartPoses) == 0x30) ? 1 : -1];
    typedef char check_ztogglestart_curpos_offset[((unsigned int)&(((ZToggleStart *)0)->m_dwCurPos) == 0x4c) ? 1 : -1];
    typedef char check_ztogglestart_key_offset[((unsigned int)&(((ZToggleStart *)0)->m_dwKey) == 0x50) ? 1 : -1];
};
#endif

#endif
