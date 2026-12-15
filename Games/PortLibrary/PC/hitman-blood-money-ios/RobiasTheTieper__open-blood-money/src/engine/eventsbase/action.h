#ifndef OPENBLOOD_INCLUDE_ENGINE_EVENTSBASE_ACTION_H
#define OPENBLOOD_INCLUDE_ENGINE_EVENTSBASE_ACTION_H

#include "openblood/engine_types.h"
#include "engine/geomsbase/cbaseevent.h"
class ZGEOM;
#include "engine/geomsbase/zpropertyinfo.h"
#include "engine/zstdlib/zrtstring.h"
#include "engine/zstdlib/zstackarray.h"
#include "engine/serializerlib/ext_zmsg.h"
#include "openblood/crt.h"

class IInputSerializerStream;
class IOutputSerializerStream;
class ZAction;
class ZLIST;

extern uint32 lupdy;

enum EActionType {
    AT_PICKUP = 0,
    AT_BUTTON = 1,
    AT_OPENDOOR = 2,
    AT_CLOSEDOOR = 3,
    AT_CLOTHES = 4,
    AT_DIALOG = 5,
    AT_GENERIC = 6,
    AT_PLACEITEM = 7,
    AT_ALWAYSINRANGE = 8,
    AT_DRAG = 9,
    AT_PICKDOOR = 10,
    AT_PEEKHOLE = 11,
    AT_DROPBODY = 12,
    AT_CLIMBWINDOW = 13,
    AT_CLIMBWALL = 14,
    AT_HIDECLOSET = 15,
    AT_GRAB = 16,
    AT_RELEASE = 17,
    AT_PUTITEMELEVATOR = 18,
    AT_JUMPBALCONY = 19,
    AT_PLACEBOMB = 20,
    AT_ACTIONKILL = 21,
    AT_USESWITCH = 22,
    AT_HIDEBODYTABLE = 23,
    AT_OPENLID = 24,
    AT_CLOSELID = 25,
    AT_RETRIEVEITEM = 26,
    AT_PLACE_NOINIT = 27,
    AT_PICKUP_NOINIT = 28,
    AT_OPERATEDOOR = 29,
    AT_BODYCONTAINER = 30,
    AT_USEKEYCARD = 31,
    AT_CLIMBHATCH = 32,
    AT_STRANGELINELEVATOR = 33,
    AT_ELEVATORBUTTON = 34,
    AT_PLACEITEMTOPOS = 35,
    AT_HMUSEWEAPONSTORAGE = 36,
    AT_BREAKUTILBOX = 37,
    AT_USELIGHTSWITCH = 38,
    AT_USEFIREALARM = 39,
    AT_SURRENDWEAPON = 40,
    AT_STEALTAPE = 41,
    AT_LAST = 42
};

const EActionType ACTION_TYPE_ANY = static_cast<EActionType>(-1);

enum EActionControl {
    ACTIONCONTROL_Hidden = 1,
    ACTIONCONTROL_OutOfRange = 2,
    ACTIONCONTROL_Disabled = 4
};

typedef ZStackArray<32, ZAction *> ActionArray;

class ZDistCheck {
public:
    friend class ZActionController;
    ZDistCheck();
    void SetOtherObj(REF rObject) { m_rOtherObject = rObject; }
    REF GetOtherObj() const { return m_rOtherObject; }
    void Migrate(ZDistCheck *pMigrateTo);
    void Init();
    void Update();
    int32 Add(REF rObject);
    void UpdateSingleObject(REF rObject);
    void Remove(int32 lIdx);
    int32 Find(REF rObject) const;
    bool Exists(REF rObject) const { return Find(rObject) != -1; }
    int32 Count() const { return m_aLimits[7]; }
    int32 GetSectionDist(int32 iSection) {
        if (iSection < 0)
            return 0;
        return 500 << iSection;
    }
    REF Get(int32 lIdx) const { return m_pArray[lIdx]; }
    void swap(int32 lIdx1, int32 lIdx2) {
        REF rTemp = m_pArray[lIdx1];
        m_pArray[lIdx1] = m_pArray[lIdx2];
        m_pArray[lIdx2] = rTemp;
    }
private:
    void UpdateSection(int32 iSection, float *vOtherObjPos);
    int32 Promote(int32 lIdx);
    int32 Demote(int32 lIdx);
    int32 GetSectionNr(int32 lIdx);

    REF m_rOtherObject; // 0x0000
    REF m_pArray[1024]; // 0x0004
    int32 m_aLimits[8]; // 0x1004
    float m_fPrio[8];   // 0x1024
};

typedef char check_zdistcheck_size[(sizeof(void *) != 4 || (sizeof(ZDistCheck) == 0x1044)) ? 1 : -1];

class ZMsgForward : public CBaseEvent<ZGEOM> {
    friend struct cProperties;
public:
    ZMsgForward();
    virtual ~ZMsgForward();
    const ZPropertyInfo &GetProperties() const;
    void Init();
    int32 Command(ZMSG Msg, void *pData);
    static ZPropertyInfo Info;
private:
    REF m_rReceiver;   // 0x30
    ZMSG m_msgFilter;  // 0x34
};

class ZActionController : public CBaseEvent<ZLIST> {
public:
    ZActionController();
    virtual ~ZActionController();
    virtual const ZPropertyInfo &GetProperties() const;
    virtual void Init();
    virtual void End();
    static ZActionController *GetCurrentController(bool bCreateIfNotExist);
    static REFTAB *m_pDeleteActions;
    virtual void FrameUpdate();
    virtual int32 Command(ZMSG Msg, void *pData);
    virtual void Add(ZAction *pAction);
    virtual void Remove(ZAction *pAction);
    void UpdateSingleObject(ZAction *pAction);
    void AddEvaluator(REF rOther);
    void RemoveEvaluator(REF rOther);
    static ZPropertyInfo Info;
private:
    int m_iEvaluators;           // 0x0030
    int32 m_alNextAction[4];     // 0x0034
    ZDistCheck *m_apDistCheck[4]; // 0x0044
    ZDistCheck m_DistCheck;      // 0x0054
    ZMSG m_msgAddEvaluator;      // 0x1098
    ZMSG m_msgRemoveEvaluator;   // 0x109a
};

class ZAction : public CBaseEvent<ZGEOM> {
    friend struct cProperties;
    friend class ZHM3ActionControl;
    friend class ZFireAlarm;
public:
    ZAction();
    virtual ~ZAction();
    const ZPropertyInfo &GetProperties() const;
    void GetActionName(ZRTString &original_action_name);
    const char *GetActionName() const { return m_szActionName; }
    bool IsOriginalName(const char *szName) const { return strcasecmp(szName, m_szOriginalString.GetString()) == 0; }
    const char *GetOriginalName() const { return m_szOriginalString.GetString(); }
    REF GetReceiver() const { return m_rReceiver; }
    ZMSG GetMessage() const { return m_msgMessage; }
    void SetActionName(const ZRTString &original_action_name);
    void GetVisible(bool &visible);
    void SetVisible(const bool &visible);
    void EnableActions(const char *szName, bool bEnable);
    void UpdateObjectsInRange(ZGEOM *pActivator);
    void SetNames(const char *szActionName, const char *szOriginalString);
    void EnableActions(ZGEOM *pActivator);
    void DisableActions(ZGEOM *pActivator);
    void Init();
    void Init2();
    void PostInit();
    int32 Command(ZMSG Msg, void *pData);
    void End();
    void CopyData(ZEventBase *pSource);
    bool PostLoad(ISerializerStream &stream);
    void LoadInit();
    void LoadObject(IInputSerializerStream &stream);
    void SaveObject(IOutputSerializerStream &stream);
    void Hide();
    void Show();
    static ZAction *AddAction(ZGEOM *pGeom, const char *szActionName, const char *szOptionName, EActionType eType, ZMSG msgMessage, REF rReceiver, int32 lPriority, uint32 rItemTemplate);
    virtual bool InRange(ZGEOM *pGeom);
    virtual ZAction *FindAction(const char *szActionName, const char *szOptionName, EActionType eType, uint32 lUserData);
    virtual void Run(REF rActivator);
    virtual void RunMultiple(REF rActivator);
    virtual void RunFinished(ZGEOM *pActivator);
    virtual void ChangeNames(const char *szActionName);
    virtual void SetType(EActionType eType);
    virtual void SetMessage(ZMSG msgMessage);
    virtual void SetPriority(int32 lPriority);
    virtual void SafeDelete();
    virtual void Initialize(const char *szActionName, const char *szOptionName, EActionType eType, ZMSG msgMessage, REF rReceiver, int32 lPriority, int32 lRange, REF rItemTemplate);
    virtual void FrameUpdate(ZGEOM *pActivator);
    static ZPropertyInfo Info;
    static ZMessageResolver s_msgGetActionList;
    static ZMessageResolver s_msgCharacterEnterRange;
    static ZMessageResolver s_msgCharacterLeaveRange;
    static ZMessageResolver s_msgEnterItemRange;
    static ZMessageResolver s_msgLeaveItemRange;
    static ZMessageResolver s_msgOptionsChanged;
    static ZMessageResolver s_msgRequestGreying;
    static ZMessageResolver s_msgCanOperateObject;
    static ZMessageResolver s_msgRemove;
    static ZMessageResolver s_msgEnableAction;
    static ZMessageResolver s_msgDisableAction;
    static ZMessageResolver s_msgGetNearObjects;
    static ZMessageResolver s_msgRemoveNamedAction;
protected:
    ActionArray *GetActionArray();
    void Changed(bool bBigChange);
    void InitLists();
private:
    EActionType m_eType;              // 0x30
public:
    EActionType GetType() const { return m_eType; }
    int32 GetPriority() const { return m_lPriority; }
    uint32 GetActionControl() const { return m_lActionControl; }
private:
    ZMSG m_msgMessage;                // 0x34
    REF m_rReceiver;                  // 0x38
    int32 m_lPriority;                // 0x3c
    int32 m_lRange;                   // 0x40
    bool m_bHitmanReceiver;           // 0x44
    uint32 m_lActionControl;          // 0x48
    bool m_bIsMaster;                 // 0x4c
    ZMSG m_msgActionHide;             // 0x4e
    ZMSG m_msgActionShow;             // 0x50
    bool m_bIsInitialized;            // 0x52
    bool m_bIsItem;                   // 0x53
    bool m_bColi2Enabled;             // 0x54
    int32 m_lChanged;                 // 0x58
    ZStackArray<2, REF> m_NearObjects; // 0x5c
    friend class ZHM3LevelControlM10;
    friend class ZHM3LevelControlM04;
    friend class CInventory;
    friend class ZFriskBox;
protected:
    ZRTString m_szOriginalString;     // 0x68
    ZRTString m_szActionName;         // 0x6c
    ActionArray m_ActionArray;        // 0x70
    ActionArray *m_pActiveActionArray; // 0xf4
public:
    REF UserData;                     // 0xf8
};

#endif
