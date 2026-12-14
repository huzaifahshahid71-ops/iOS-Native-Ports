#ifndef OPENBLOOD_INCLUDE_ENGINE_EVENTSBASE_STDROUTS_H
#define OPENBLOOD_INCLUDE_ENGINE_EVENTSBASE_STDROUTS_H

#include "openblood/engine_types.h"
#include "engine/geomsbase/cbaseevent.h"
#include "engine/zstdlib/zrtstring.h"
class ZGEOM;
class ZSTDOBJ;
struct ZRTString;
#include "engine/geomsbase/zpropertyinfo.h"

namespace RTP { struct ZPropertyInfo; }
struct ZTextureBase;
class ZScrollTexture : public CBaseEvent<ZSTDOBJ> {
public:
    ZScrollTexture();
    virtual ~ZScrollTexture();
    void Init();
    void CopyData(ZEventBase *pSource);
    void FrameUpdate();
    int32 Command(ZMSG Msg, void *pData);
    const ZPropertyInfo &GetProperties() const;
    static ZPropertyInfo Info;
    void End();
private:
    V2 m_OffsetUV; // 0x30
    V2 m_SpeedUV; // 0x38
    V2 m_RangeU; // 0x40
    V2 m_RangeV; // 0x48
    uint32 m_lTextureId; // 0x50
    ZTextureBase *m_pTexture;
    ZMSG m_msgStartAnimation;
    ZMSG m_msgStopAnimation;
};

class ZSpin : public CBaseEvent<ZGEOM> {
    friend struct cProperties;
public:
    ZSpin() : m_fSpinDownBeginTime(0) {}
    virtual ~ZSpin();
    void Init();
    void FrameUpdate();
    int32 Command(ZMSG Msg, void *pData);
    virtual void CorrectMatrix(float *M);
    const ZPropertyInfo &GetProperties() const;
    static ZPropertyInfo Info;
    void GetStartSpinning(bool &start_spinning);
    void SetStartSpinning(const bool &start_spinning);
    void End();
private:
    ZMSG m_msgStart;
    ZMSG m_msgStop;
    V3 m_vSpeed;
    bool m_bSpinDown;
    bool m_bSpinUp;
    bool m_bIdioticDesignOfItems;
    unsigned char unknown_043[0x1];
    TIMETYPE m_fSpinDownBeginTime;
    V3 m_vAxisDot;
    V3 m_vRotationRadius;
    V3 m_vUnitAxis;
};

typedef char check_zspin_size[(sizeof(void *) != 4 || (sizeof(ZSpin) == 0x6c)) ? 1 : -1];

class ZSetZDefine : public CBaseEvent<ZGEOM> {
    friend struct cProperties;
public:
    ZSetZDefine() { m_pszOptionalName.m_StringObject = 0; }
    virtual ~ZSetZDefine();
    const ZPropertyInfo &GetProperties() const;
    static ZPropertyInfo Info;
    void CopyData(ZEventBase *pSource);
    void Init();
private:
    bool m_bUseParent;
    unsigned char unknown_031[3];
    ZRTString m_pszOptionalName;
};

typedef char check_zsetzdefine_size[(sizeof(void *) != 4 || (sizeof(ZSetZDefine) == 0x38)) ? 1 : -1];

class CRegisterSceneValName : public CBaseEvent<ZGEOM> {
public:
    static ZPropertyInfo Info;
    virtual ~CRegisterSceneValName();
    const ZPropertyInfo &GetProperties() const;
    void Init();
    void CopyData(ZEventBase *pSource);
    void GetName(ZRTString &name);
    void SetName(const ZRTString &name);
private:
};

typedef char check_cregisterscenevalname_size[(sizeof(void *) != 4 || (sizeof(CRegisterSceneValName) == 0x30)) ? 1 : -1];

class ZPICOBJ;

class CCameraFog : public CBaseEvent<ZPICOBJ> {
    friend struct cProperties;
public:
    static ZPropertyInfo Info;
    virtual ~CCameraFog();
    const ZPropertyInfo &GetProperties() const;
    void FrameUpdate();
private:
    REF m_rCamera; // 0x30
};

typedef char check_ccamerafog_size[(sizeof(void *) != 4 || (sizeof(CCameraFog) == 0x34)) ? 1 : -1];

#endif
