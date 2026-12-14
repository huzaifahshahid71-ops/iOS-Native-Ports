#ifndef OPENBLOOD_INCLUDE_ENGINE_SYSTEM_ACTIONS_NEW_H
#define OPENBLOOD_INCLUDE_ENGINE_SYSTEM_ACTIONS_NEW_H

#include "openblood/engine_types.h"

struct ZTokenStream {
    enum EToken {
        eEND = 0,
        eINVALID = 1,
        eSEMICOLON = 2,
        eEQUAL = 3,
        eCOMMA = 4,
        eLBRACE = 5,
        eRBRACE = 6,
        eLPAR = 7,
        eRPAR = 8,
        eVTRUE = 9,
        eVFALSE = 10,
        eGET = 11,
        eOR = 12,
        eAND = 13,
        eGT = 14,
        eLT = 15,
        ePLUS = 16,
        eMINUS = 17,
        eMULT = 18,
        eUMINUS = 19,
        eBANG = 20,
        eSYMBOL = 21,
        eNUMBER = 22,
        eTAP = 23,
        eRELEASE = 24,
        eDOWNEDGE = 25,
        eFASTTAP = 26,
        eDOUBLECLICK = 27,
        eHOLDDOWN = 28,
        eCLICKHOLD = 29,
        ePRESS = 30,
        eHOLD = 31,
        eANA = 32,
        eREL = 33,
        eSEQ = 34
    };

    struct ZTokenData {
        EToken eType;       // 0x00
        float fVal;         // 0x04
        char acVal[24];     // 0x08
    };

private:
    const char *m_szData;    // 0x00
    ZTokenData kaTokens[1];  // 0x04
public:
    ZTokenStream(const char *data);
    ZTokenData ParseToken();
    EToken Peek();
    EToken Swallow();
    bool Swallow(EToken eToken);
    bool Swallow(EToken eToken, char *szName);
    bool Swallow(EToken eToken, float &fValue);
};

typedef ZTokenStream::EToken EToken;
typedef ZTokenStream::ZTokenData ZTokenData;

class ZActionMapTree;
class ZActionManager;

namespace Action {
class ZHandle;

class ZStaticBinds {
public:
    ZStaticBinds(const char *szStaticBinds);
    static ZStaticBinds *GetFirst() { return pFirst; }
    ZStaticBinds *GetNext() const { return pNext; }
    const char *GetBinds() const { return szBinds; }
private:
    static ZStaticBinds *pFirst;
    ZStaticBinds *pNext;     // 0x00
    const char *szBinds;     // 0x04
};

class Interface {
public:
    virtual ~Interface() {}
    virtual void SetJoinControllers(bool bJoin, int iDevice) = 0;
    virtual bool GetJoinControllers() = 0;
    virtual bool AddBindings(const char *binds) = 0;
    virtual bool LoadBindings(const char *szFilename) = 0;
    virtual char *GetKeyName(const char *szAction) = 0;
    virtual char *GetSystemKeyName(const char *szAction, bool firstKey) = 0;
    virtual TIMETYPE GetDisableInputTimers() = 0;
    virtual void DisableInputTimer(float deltaTime) = 0;
    virtual void RevertToDefault() = 0;
    virtual void SetDebugKeys(bool bDebugKeys) = 0;
    virtual bool GetDebugKeys() = 0;
    virtual void Enable() = 0;
    virtual void Disable() = 0;
    virtual bool IsEnabled() = 0;
};

extern Interface *instance;
int Initialize();
int Free();
}

class ZActionMapTree {
    friend class ZActionManager;
    friend class Action::ZHandle;
public:
    enum EType {
        eUNDEFINED = 0,
        eGET = 1,
        eCONSTANT = 2,
        eHOLD = 3,
        eTAP = 4,
        eRELEASE = 5,
        eDOWNEDGE = 6,
        eFASTTAP = 7,
        eDOUBLECLICK = 8,
        eHOLDDOWN = 9,
        eCLICKHOLD = 10,
        ePRESS = 11,
        eAND = 12,
        eOR = 13,
        eGT = 14,
        eLT = 15,
        eSEQUENCE = 16,
        eANALOG = 17,
        eRELATIVE = 18,
        ePLUS = 19,
        eMINUS = 20,
        eMULT = 21
    };

    enum EModifiers {
        eNONE = 0,
        eNEG = 1,
        eDISABLED = 2,
        eOVERRIDDEN = 4,
        eSTATIC = 8,
        eDEBUGKEYS = 16,
        eALWAYS = 32,
    };

    ZActionMapTree();
    virtual ~ZActionMapTree();
    void Init();
    void Init(ZActionMapTree *gettree);
    void Init(float fv);
    void Init(ZTokenStream::EToken token);
    void Init(ZTokenStream::EToken token, int devid, int ctrlid);
    void RevertToDefault();
    void SetDevice(int iDeviceId);
    int AddChild(ZActionMapTree *child);
    void RemoveFromTree();
    void SetName(char *name);
    char *GetKeyName();
    char *GetSystemKeyName(bool firstKey);
    int Override(int *piDeviceIds, int *piControlIds);
    bool Digital();
    float Analog();
    bool Disabled();
private:
    ZActionMapTree *m_pkParent;       // 0x04
    ZActionMapTree *m_pkFirstChild;   // 0x08
    ZActionMapTree *m_pkNext;         // 0x0c
    uint8 m_eType;                    // 0x10
    uint8 m_eMods;                    // 0x11
    int16 m_iLastDevice;              // 0x12
    int16 m_iDeviceId;                // 0x14
    int16 m_iControlId;               // 0x16
    int16 m_iOrgDeviceId;             // 0x18
    int16 m_iOrgControlId;            // 0x1a
    char m_acName[24];                // 0x1c
    float m_fConstant;                // 0x34
    TIMETYPE m_fLastFired;            // 0x38
    ZActionMapTree *m_pkGetTree;      // 0x3c
};

class ZActionManager : public Action::Interface {
    friend class Action::ZHandle;
public:
    ZActionManager();
    virtual ~ZActionManager();
    bool IsEnabled();
    void Enable();
    void Disable();
    bool GetJoinControllers();
    bool GetDebugKeys();
    TIMETYPE GetDisableInputTimers();
    void SetJoinControllers(bool bJoin, int iDevice);
    void RevertToDefault();
    ZActionMapTree *AllocMap();
    ZActionMapTree *GetMapping(ZActionMapTree *node, const char *name);
    ZActionMapTree *GetMapping(const char *name);
    bool AddBindings(const char *binds);
    bool LoadBindings(const char *szFilename);
    void DisableInputTimer(float deltaTime);
    void SetDebugKeys(bool bDebugKeys);
    char *GetKeyName(const char *szAction);
    char *GetSystemKeyName(const char *szAction, bool firstKey);
private:
    void DeleteTree(ZActionMapTree *pkMap);
    void FreeMap(ZActionMapTree *pkMap);
    bool ParseBinds(ZTokenStream *pkStream);
    ZActionMapTree *ParseExp(ZTokenStream *pkStream);
    ZActionMapTree *ParseAsignment(ZTokenStream *pkStream);
    ZActionMapTree *ParseBlock(ZTokenStream *pkStream, char *pzName);
    ZActionMapTree m_kRoot;                // 0x04
    ZActionMapTree *m_pkCurentBlock;       // 0x44
    static int32 m_iSeq;
    int m_iBindMem;                        // 0x48
    bool m_bDebugKeys;                     // 0x4c
    bool m_bEnabled;                       // 0x4d
    bool m_JoinControllers;                // 0x4e
    TIMETYPE m_EventHorizonDelay;          // 0x50
};

namespace Action {
class ZHandle {
public:
    ZHandle(const char *name);
    ~ZHandle();
    bool Digital();
    float Analog();
    int ActivatedBy();
    bool CheckMap();
    int Override(int *piDeviceIds, int *piControlIds);
private:
    const char *m_szName;       // 0x00
    ZActionMapTree *m_pkMap;    // 0x04
    int32 m_iSeq;               // 0x08
};
}

typedef char check_zhandle_size[(sizeof(void *) != 4 || (sizeof(Action::ZHandle) == 0x0c)) ? 1 : -1];
typedef char check_zactionmaptree_size[(sizeof(void *) != 4 || (sizeof(ZActionMapTree) == 0x40)) ? 1 : -1];
typedef char check_zactionmanager_size[(sizeof(void *) != 4 || (sizeof(ZActionManager) == 0x54)) ? 1 : -1];
typedef char check_zactionmanager_align[(sizeof(void *) != 4 || (__alignof__(ZActionManager) == 4)) ? 1 : -1];

typedef char check_etoken_size[(sizeof(void *) != 4 || (sizeof(EToken) == 4)) ? 1 : -1];
typedef char check_ztokendata_size[(sizeof(void *) != 4 || (sizeof(ZTokenData) == 0x20)) ? 1 : -1];
typedef char check_ztokendata_align[(sizeof(void *) != 4 || (__alignof__(ZTokenData) == 4)) ? 1 : -1];
typedef char check_ztokenstream_size[(sizeof(void *) != 4 || (sizeof(ZTokenStream) == 0x24)) ? 1 : -1];
typedef char check_ztokenstream_align[(sizeof(void *) != 4 || (__alignof__(ZTokenStream) == 4)) ? 1 : -1];

#endif
