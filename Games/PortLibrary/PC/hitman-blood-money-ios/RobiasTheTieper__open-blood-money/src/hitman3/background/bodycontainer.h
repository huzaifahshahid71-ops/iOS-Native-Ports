#ifndef OPENBLOOD_INCLUDE_HITMAN3_BACKGROUND_BODYCONTAINER_H
#define OPENBLOOD_INCLUDE_HITMAN3_BACKGROUND_BODYCONTAINER_H
#include "openblood/engine_types.h"

class ZAction;
class ZGEOM;
class ZGROUP;
class ZActor;
#include "engine/geomsbase/baseevent.h"
#include "engine/geomsbase/cbaseevent.h"
#include "engine/geomsbase/zpropertyinfo.h"
#include "engine/zstdlib/reftab.h"
#include "engine/zstdlib/zrunmatposanim.h"
#include "engine/serializerlib/ext_zmsg.h"

enum {
    MSG_BodyContainerOpen = 0x862,
    MSG_BodyContainerClose = 0x863
};

struct SBodyContainerState {
    int32 bContainsBody;
    int32 eState;
};

enum eBCState {
    STATE_OPEN = 0,
    STATE_CLOSE = 1,
    STATE_OPENING = 2,
    STATE_CLOSING = 3
};

enum eBCType {
    BC_CRATE = 0,
    BC_DUMPSTER = 1,
    BC_GARBAGETRUCK = 2
};

class CBodyContainer : public CBaseEvent<ZGROUP> {
    friend struct cProperties;
    friend struct ZHM3ActionControl;
    friend class ZHitman3;
public:
    CBodyContainer();
    virtual ~CBodyContainer();
    const ZPropertyInfo &GetProperties() const;
    void Init2();
    void PostInit2();
    void FrameUpdate();
    int32 Command(ZMSG Msg, void *pData);
    bool Open();
    bool Close();
    bool IsClose() const { return m_eState == STATE_CLOSE; }
    bool IsClosing() const { return m_eState == STATE_CLOSING; }
    void AddBody(ZActor *m_pBody);

    static ZPropertyInfo Info;

private:
    REF PlaySound(AUDIOREF rSound);
    void CheckSetInitialState();
    float Animate(float fTime, float *m0, float *v0);
    static ZMessageResolver m_msgOpen;
    static ZMessageResolver m_msgClose;
    static ZMessageResolver m_msgGetState;

    ZGEOM *m_pDoor;
    ZGEOM *m_pOperatePoint;
    eBCState m_eState;
    eBCType m_eType;
    ZAction *m_pAction;
    REF m_rContainedBody;
    AUDIOREF m_sndOpen;
    AUDIOREF m_sndOpened;
    AUDIOREF m_sndClose;
    AUDIOREF m_sndClosed;
    REF m_rDoor;
    REF m_rOperatePoint;
    float m_fAnimTime;
    eBCState m_eInitialState;
    bool m_bRemoveBodies;
    unsigned char unknown_069[0x3];
    ZRunMatPosAnim m_Animation;
    ZGEOM *m_pEndPosGeom;
    M33 m_mActorEndMat;
    V3 m_vActorEndPos;
    float m_fOpenTime;
};

typedef char check_cbodycontainer_size[(sizeof(void *) != 4 || (sizeof(CBodyContainer) == 0xc0)) ? 1 : -1];

#endif
