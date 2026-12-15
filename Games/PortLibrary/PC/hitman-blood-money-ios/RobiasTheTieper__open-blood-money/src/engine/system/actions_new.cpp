#include "engine/system/actions_new.h"
#include "engine/system/debugbreak.h"
#include "engine/system/sysinput.h"
#include "engine/system/sysinterface.h"
#include "engine/globals/globals.h"
#include "openblood/crt.h"
#include "openblood/replaceable.h"

Action::Interface *Action::instance = 0;

int32 ZActionManager::m_iSeq = 0;

Action::ZStaticBinds *Action::ZStaticBinds::pFirst = 0;

int LoadConfigFile(const char *, char **);

// 0x00131294: Action::Initialize (60 bytes)
int Action::Initialize() {
    ZActionManager *manager = new ZActionManager;
    instance = manager;
    return manager != 0;
}

// 0x001312d0: Action::Free (68 bytes)
int Action::Free() {
    if (instance != 0) {
        delete instance;
        instance = 0;
    }
    return 1;
}

// 0x00131314: Action::ZStaticBinds::ZStaticBinds (24 bytes)
Action::ZStaticBinds::ZStaticBinds(const char *szStaticBinds) {
    szBinds = szStaticBinds;
    pNext = pFirst;
    pFirst = this;
}

// 0x0013132c: ZTokenStream::ZTokenStream (124 bytes)
ZTokenStream::ZTokenStream(const char *data) {
    m_szData = data;
    ZTokenData *current = &kaTokens[0];
    *current = ParseToken();
}

// 0x001313a8: ZTokenStream::ParseToken (1172 bytes)
ZTokenData ZTokenStream::ParseToken() {
    ZTokenData td;
    int p;
    int numerical;

    td.eType = eINVALID;
    while (*m_szData) {
        while (*m_szData && (*m_szData == ' ' || *m_szData == '\t' || *m_szData == '\n' || *m_szData == '\r')) {
            m_szData++;
        }
        if (m_szData[0] == '/' && m_szData[1] == '/') {
            while (*m_szData && *m_szData != '\n' && *m_szData != '\r') {
                m_szData++;
            }
            continue;
        }
        break;
    }
    switch (*m_szData) {
    case 0:
        td.eType = eEND;
        break;
    case ';':
        td.eType = eSEMICOLON;
        break;
    case '(':
        td.eType = eLPAR;
        break;
    case ')':
        td.eType = eRPAR;
        break;
    case '{':
        td.eType = eLBRACE;
        break;
    case '}':
        td.eType = eRBRACE;
        break;
    case '|':
        td.eType = eOR;
        break;
    case '&':
        td.eType = eAND;
        break;
    case '<':
        td.eType = eLT;
        break;
    case '>':
        td.eType = eGT;
        break;
    case '=':
        td.eType = eEQUAL;
        break;
    case '!':
        td.eType = eBANG;
        break;
    case ',':
        td.eType = eCOMMA;
        break;
    case '~':
        td.eType = eUMINUS;
        break;
    case '+':
        td.eType = ePLUS;
        break;
    case '-':
        td.eType = eMINUS;
        break;
    case '*':
        td.eType = eMULT;
        break;
    }
    if (td.eType != eINVALID) {
        m_szData++;
        return td;
    }
    numerical = (*m_szData >= '0' && *m_szData <= '9') || *m_szData == '.';
    p = 0;
    while (p < 24 && *m_szData && ((*m_szData >= '0' && *m_szData <= '9') || (*m_szData >= 'a' && *m_szData <= 'z') || (*m_szData >= 'A' && *m_szData <= 'Z') || *m_szData == '.' || *m_szData == '_')) {
        td.acVal[p] = *m_szData;
        p++;
        m_szData++;
    }
    if (p == 0) {
        return td;
    }
    if (p == 24) {
        return td;
    }
    td.acVal[p] = 0;
    if (numerical) {
        td.eType = eNUMBER;
        td.fVal = atof(td.acVal);
    } else if (!strcmp(td.acVal, "tap")) {
        td.eType = eTAP;
    } else if (!strcmp(td.acVal, "hold")) {
        td.eType = eHOLD;
    } else if (!strcmp(td.acVal, "release")) {
        td.eType = eRELEASE;
    } else if (!strcmp(td.acVal, "downedge")) {
        td.eType = eDOWNEDGE;
    } else if (!strcmp(td.acVal, "fasttap")) {
        td.eType = eFASTTAP;
    } else if (!strcmp(td.acVal, "doubleclick")) {
        td.eType = eDOUBLECLICK;
    } else if (!strcmp(td.acVal, "holddown")) {
        td.eType = eHOLDDOWN;
    } else if (!strcmp(td.acVal, "clickhold")) {
        td.eType = eCLICKHOLD;
    } else if (!strcmp(td.acVal, "press")) {
        td.eType = ePRESS;
    } else if (!strcmp(td.acVal, "true")) {
        td.eType = eVTRUE;
    } else if (!strcmp(td.acVal, "false")) {
        td.eType = eVFALSE;
    } else if (!strcmp(td.acVal, "ana")) {
        td.eType = eANA;
    } else if (!strcmp(td.acVal, "rel")) {
        td.eType = eREL;
    } else if (!strcmp(td.acVal, "seq")) {
        td.eType = eSEQ;
    } else if (!strcmp(td.acVal, "get")) {
        td.eType = eGET;
    } else {
        td.eType = eSYMBOL;
    }
    return td;
}

// 0x0013183c: ZTokenStream::Peek (8 bytes)
EToken ZTokenStream::Peek() {
    return kaTokens[0].eType;
}

// 0x00131844: ZTokenStream::Swallow (136 bytes)
EToken ZTokenStream::Swallow() {
    ZTokenData *current = &kaTokens[0];
    EToken swallowed = current->eType;
    *current = ParseToken();
    return swallowed;
}

// 0x001318cc: ZTokenStream::Swallow (76 bytes)
bool ZTokenStream::Swallow(EToken eToken) {
    if (eToken != Peek()) {
        return false;
    }
    Swallow();
    return true;
}

// 0x00131918: ZTokenStream::Swallow (128 bytes)
bool ZTokenStream::Swallow(EToken eToken, char *szName) {
    if (!(eToken == Peek()) && (eToken != eSYMBOL || Peek() != eNUMBER)) {
        return false;
    }
    strcpy(szName, kaTokens[0].acVal);
    Swallow();
    return true;
}

// 0x00131998: ZTokenStream::Swallow (92 bytes)
bool ZTokenStream::Swallow(EToken eToken, float &fValue) {
    if (eToken != Peek()) {
        return false;
    }
    fValue = kaTokens[0].fVal;
    Swallow();
    return true;
}

// 0x001319f4: ZActionManager::ZActionManager (180 bytes)
ZActionManager::ZActionManager() {
    m_JoinControllers = false;
    m_kRoot.SetName("Root");
    m_iBindMem = 0;
    m_bEnabled = true;
    m_pkCurentBlock = &m_kRoot;
    m_iSeq++;
    m_bDebugKeys = false;
    for (Action::ZStaticBinds *binds = Action::ZStaticBinds::GetFirst(); binds != 0; binds = binds->GetNext()) {
        AddBindings(binds->GetBinds());
    }
    TIMETYPE noDelay;
    if (&m_EventHorizonDelay != &noDelay) {
        m_EventHorizonDelay = noDelay;
    }
}

// 0x00131aa8: ZActionManager::~ZActionManager (128 bytes)
ZActionManager::~ZActionManager() {
    ZActionMapTree *root = &m_kRoot;
    ZActionMapTree *child = root->m_pkFirstChild;
    while (child != 0) {
        ZActionMapTree *next = child->m_pkNext;
        delete child;
        child = next;
    }
}

// 0x00131bac: ZActionManager::SetJoinControllers (60 bytes)
void ZActionManager::SetJoinControllers(bool bJoin, int iDevice) {
    m_JoinControllers = bJoin;
    if (!bJoin && iDevice != -1) {
        m_kRoot.SetDevice(iDevice);
    }
}

// 0x00131be8: ZActionManager::DeleteTree (88 bytes)
void ZActionManager::DeleteTree(ZActionMapTree *pkMap) {
    ZActionMapTree *child = pkMap->m_pkFirstChild;
    while (child != 0) {
        ZActionMapTree *next = child->m_pkNext;
        DeleteTree(child);
        child = next;
    }
    FreeMap(pkMap);
}

// 0x00131c40: ZActionManager::FreeMap (44 bytes)
void ZActionManager::FreeMap(ZActionMapTree *pkMap) {
    if (pkMap != 0) {
        delete pkMap;
    }
}

// 0x00131c6c: ZActionManager::AllocMap (52 bytes)
ZActionMapTree *ZActionManager::AllocMap() {
    return new ZActionMapTree;
}

// 0x00131ca0: ZActionManager::ParseExp (1276 bytes)
OBM_FN ZActionMapTree *ZActionManager::ParseExp(ZTokenStream *pkStream) {
    ZActionMapTree *tree = 0;
    ZActionMapTree *tree1;
    ZActionMapTree *tree2;
    ZActionMapTree *map;
    ZTokenStream::EToken t;
    char device[24];
    char controlname[24];
    int devid;
    int ctrlid;
    float number;
    switch (t = pkStream->Peek()) {
    case ZTokenStream::eOR:
    case ZTokenStream::eAND:
    case ZTokenStream::eGT:
    case ZTokenStream::eLT:
    case ZTokenStream::ePLUS:
    case ZTokenStream::eMINUS:
    case ZTokenStream::eMULT: {
        t = pkStream->Swallow();
        tree1 = ParseExp(pkStream);
        if (tree1 == 0) {
            return 0;
        }
        tree2 = ParseExp(pkStream);
        if (tree2 == 0) {
            return 0;
        }
        tree = AllocMap();
        tree->Init(t);
        tree->AddChild(tree1);
        tree->AddChild(tree2);
        break;
    }
    case ZTokenStream::eUMINUS:
    case ZTokenStream::eBANG:
        pkStream->Swallow();
        tree = ParseExp(pkStream);
        tree->m_eMods ^= ZActionMapTree::eNEG;
        break;
    case ZTokenStream::eTAP:
    case ZTokenStream::eRELEASE:
    case ZTokenStream::eDOWNEDGE:
    case ZTokenStream::eFASTTAP:
    case ZTokenStream::eDOUBLECLICK:
    case ZTokenStream::eHOLDDOWN:
    case ZTokenStream::eCLICKHOLD:
    case ZTokenStream::ePRESS:
    case ZTokenStream::eHOLD: {
        t = pkStream->Swallow();
        if (!pkStream->Swallow(ZTokenStream::eLPAR)) {
            return 0;
        }
        if (!pkStream->Swallow(ZTokenStream::eSYMBOL, device)) {
            return 0;
        }
        if (!pkStream->Swallow(ZTokenStream::eCOMMA)) {
            return 0;
        }
        if (!pkStream->Swallow(ZTokenStream::eSYMBOL, controlname)) {
            return 0;
        }
        if (!pkStream->Swallow(ZTokenStream::eRPAR)) {
            return 0;
        }
        if (SysInput::instance != 0) {
            SysInput::instance->MapDigital(device, controlname, devid, ctrlid);
        }
        tree = AllocMap();
        tree->Init(t, devid, ctrlid);
        break;
    }
    case ZTokenStream::eANA: {
        if (!pkStream->Swallow(ZTokenStream::eANA)) {
            return 0;
        }
        if (!pkStream->Swallow(ZTokenStream::eLPAR)) {
            return 0;
        }
        if (!pkStream->Swallow(ZTokenStream::eSYMBOL, device)) {
            return 0;
        }
        if (!pkStream->Swallow(ZTokenStream::eCOMMA)) {
            return 0;
        }
        if (!pkStream->Swallow(ZTokenStream::eSYMBOL, controlname)) {
            return 0;
        }
        if (!pkStream->Swallow(ZTokenStream::eRPAR)) {
            return 0;
        }
        SysInput::instance->MapAnalog(device, controlname, devid, ctrlid);
        tree = AllocMap();
        tree->Init(ZTokenStream::eANA, devid, ctrlid);
        break;
    }
    case ZTokenStream::eREL: {
        if (!pkStream->Swallow(ZTokenStream::eREL)) {
            return 0;
        }
        if (!pkStream->Swallow(ZTokenStream::eLPAR)) {
            return 0;
        }
        if (!pkStream->Swallow(ZTokenStream::eSYMBOL, device)) {
            return 0;
        }
        if (!pkStream->Swallow(ZTokenStream::eCOMMA)) {
            return 0;
        }
        if (!pkStream->Swallow(ZTokenStream::eSYMBOL, controlname)) {
            return 0;
        }
        if (!pkStream->Swallow(ZTokenStream::eRPAR)) {
            return 0;
        }
        SysInput::instance->MapAnalog(device, controlname, devid, ctrlid);
        tree = AllocMap();
        tree->Init(ZTokenStream::eREL, devid, ctrlid);
        break;
    }
    case ZTokenStream::eGET: {
        if (!pkStream->Swallow(ZTokenStream::eGET)) {
            return 0;
        }
        if (!pkStream->Swallow(ZTokenStream::eLPAR)) {
            return 0;
        }
        if (!pkStream->Swallow(ZTokenStream::eSYMBOL, controlname)) {
            return 0;
        }
        if (!pkStream->Swallow(ZTokenStream::eRPAR)) {
            return 0;
        }
        map = GetMapping(controlname);
        tree = AllocMap();
        tree->Init(map);
        break;
    }
    case ZTokenStream::eSEQ: {
        if (!pkStream->Swallow(ZTokenStream::eSEQ)) {
            return 0;
        }
        if (!pkStream->Swallow(ZTokenStream::eLPAR)) {
            return 0;
        }
        tree = AllocMap();
        tree->Init(ZTokenStream::eSEQ);
        while (pkStream->Peek() != ZTokenStream::eRPAR) {
            ZActionMapTree *arg = ParseExp(pkStream);
            if (arg == 0) {
                return 0;
            }
            tree->AddChild(arg);
            if (pkStream->Peek() == ZTokenStream::eRPAR) {
                break;
            }
            if (!pkStream->Swallow(ZTokenStream::eCOMMA)) {
                return 0;
            }
        }
        if (!pkStream->Swallow(ZTokenStream::eRPAR)) {
            return 0;
        }
        break;
    }
    case ZTokenStream::eNUMBER: {
        if (!pkStream->Swallow(ZTokenStream::eNUMBER, number)) {
            return 0;
        }
        tree = AllocMap();
        tree->Init(number);
        break;
    }
    case ZTokenStream::eVTRUE:
    case ZTokenStream::eVFALSE: {
        t = pkStream->Swallow();
        tree = AllocMap();
        tree->Init(t);
        break;
    }
    }
    return tree;
}

// 0x0013219c: ZActionManager::ParseAsignment (324 bytes)
OBM_FN ZActionMapTree *ZActionManager::ParseAsignment(ZTokenStream *pkStream) {
    ZActionMapTree *assignment = 0;
    char acName[24];
    if (pkStream->Peek() == ZTokenStream::eSYMBOL) {
        if (!pkStream->Swallow(ZTokenStream::eSYMBOL, acName)) {
            return 0;
        }
        if (!pkStream->Swallow(ZTokenStream::eEQUAL)) {
            return 0;
        }
        assignment = ParseExp(pkStream);
        if (assignment != 0) {
            ZActionMapTree *old = m_pkCurentBlock->m_pkFirstChild;
            while (old != 0) {
                if (strcmp(old->m_acName, acName) == 0) {
                    break;
                }
                old = old->m_pkNext;
            }
            if (old != 0) {
                old->RemoveFromTree();
                {
                    ZActionMapTree *oldChild = old->m_pkFirstChild;
                    while (oldChild != 0) {
                        ZActionMapTree *next = oldChild->m_pkNext;
                        DeleteTree(oldChild);
                        oldChild = next;
                    }
                }
            }
            m_pkCurentBlock->AddChild(assignment);
            assignment->SetName(acName);
        }
        if (assignment == 0) {
            assignment = ParseBlock(pkStream, acName);
            if (assignment == 0) {
                return 0;
            }
        }
        if (!pkStream->Swallow(ZTokenStream::eSEMICOLON)) {
            return 0;
        }
    }
    return assignment;
}

// 0x001322e0: ZActionManager::ParseBlock (288 bytes)
ZActionMapTree *ZActionManager::ParseBlock(ZTokenStream *pkStream, char *pzName) {
    ZActionMapTree *block = 0;
    if (pkStream->Peek() == ZTokenStream::eLBRACE) {
        if (!pkStream->Swallow(ZTokenStream::eLBRACE)) {
            return 0;
        }
        ZActionMapTree *child = m_pkCurentBlock->m_pkFirstChild;
        while (child != 0) {
            if (strcmp(child->m_acName, pzName) == 0) {
                break;
            }
            child = child->m_pkNext;
        }
        if (child != 0) {
            block = child;
            m_pkCurentBlock = block;
        } else {
            block = AllocMap();
            block->SetName(pzName);
            m_pkCurentBlock->AddChild(block);
            m_pkCurentBlock = block;
        }
        while (pkStream->Peek() != ZTokenStream::eRBRACE) {
            if (!ParseAsignment(pkStream)) {
                return 0;
            }
        }
        if (!pkStream->Swallow(ZTokenStream::eRBRACE)) {
            return 0;
        }
        m_pkCurentBlock = m_pkCurentBlock->m_pkParent;
    }
    return block;
}

// 0x00132400: ZActionManager::ParseBinds (96 bytes)
bool ZActionManager::ParseBinds(ZTokenStream *pkStream) {
    while (pkStream->Peek() != ZTokenStream::eEND) {
        if (!ParseAsignment(pkStream)) {
            return false;
        }
    }
    return true;
}

// 0x00132460: ZActionManager::IsEnabled (8 bytes)
bool ZActionManager::IsEnabled() {
    return m_bEnabled;
}

// 0x00132468: ZActionManager::Enable (12 bytes)
void ZActionManager::Enable() {
    m_bEnabled = true;
}

// 0x00132474: ZActionManager::Disable (8 bytes)
void ZActionManager::Disable() {
    m_bEnabled = false;
}

// 0x0013247c: ZActionManager::AddBindings (92 bytes)
bool ZActionManager::AddBindings(const char *binds) {
    ZTokenStream stream(binds);
    m_pkCurentBlock = &m_kRoot;
    if (!ParseBinds(&stream)) {
        return false;
    }
    m_iSeq++;
    return true;
}

// 0x001324d8: ZActionManager::GetSystemKeyName (76 bytes)
char *ZActionManager::GetSystemKeyName(const char *szAction, bool firstKey) {
    ZActionMapTree *pMap = GetMapping(szAction);
    if (pMap) {
        return pMap->GetSystemKeyName(firstKey);
    }
    return const_cast<char *>("");
}

// 0x00132524: ZActionManager::GetKeyName (56 bytes)
char *ZActionManager::GetKeyName(const char *szAction) {
    ZActionMapTree *pMap = GetMapping(szAction);
    if (pMap) {
        return pMap->GetKeyName();
    }
    return const_cast<char *>("");
}

// 0x0013255c: ZActionManager::GetMapping (128 bytes)
ZActionMapTree *ZActionManager::GetMapping(ZActionMapTree *node, const char *name) {
    if (strcmp(node->m_acName, name) == 0) {
        return node;
    }
    for (ZActionMapTree *child = node->m_pkFirstChild; child != 0; child = child->m_pkNext) {
        ZActionMapTree *found = GetMapping(child, name);
        if (found != 0) {
            return found;
        }
    }
    return 0;
}

// 0x001325dc: ZActionManager::GetMapping (32 bytes)
ZActionMapTree *ZActionManager::GetMapping(const char *name) {
    return GetMapping(&m_kRoot, name);
}

// 0x001325fc: ZActionManager::RevertToDefault (24 bytes)
void ZActionManager::RevertToDefault() {
    m_kRoot.RevertToDefault();
}

// 0x00132614: ZActionManager::GetDisableInputTimers (16 bytes)
TIMETYPE ZActionManager::GetDisableInputTimers() {
    return m_EventHorizonDelay;
}

// 0x00132624: ZActionManager::DisableInputTimer (116 bytes)
void ZActionManager::DisableInputTimer(float deltaTime) {
    if (deltaTime == -1.0f) {
        m_EventHorizonDelay = 0.0f;
    }
    m_EventHorizonDelay = g_pSysInterface->m_fRealTime + deltaTime;
}

// 0x00132698: ZActionManager::LoadBindings (88 bytes)
OBM_FN bool ZActionManager::LoadBindings(const char *szFilename) {
    char *pBindings;
    int iSize = LoadConfigFile(szFilename, &pBindings);
    bool bLoaded = false;
    if (iSize != -1) {
        pBindings[iSize] = 0;
        Action::instance->AddBindings(pBindings);
        bLoaded = true;
    }
    return bLoaded;
}

// 0x001326f0: ZActionMapTree::ZActionMapTree (36 bytes)
ZActionMapTree::ZActionMapTree() {
    Init();
}

// 0x00132714: ZActionMapTree::~ZActionMapTree (36 bytes)
// 0x00132738: ZActionMapTree::~ZActionMapTree (52 bytes)
// The debug record only exposes the destructor type; the deleting variant is
// emitted from the same definition.
ZActionMapTree::~ZActionMapTree() {
    if (m_eMods & eSTATIC) {
        ZDebugBreak();
    }
}

// 0x0013276c: ZActionMapTree::Init (80 bytes)
void ZActionMapTree::Init() {
    m_pkParent = 0;
    m_iLastDevice = -1;
    m_pkFirstChild = 0;
    m_pkNext = 0;
    m_pkGetTree = 0;
    m_acName[0] = 0;
    m_eType = eUNDEFINED;
    m_iDeviceId = -1;
    m_iControlId = -1;
    m_iOrgDeviceId = -1;
    m_eMods = eNONE;
    m_iOrgControlId = -1;
    TIMETYPE never;
    if (&m_fLastFired != &never) {
        m_fLastFired = never;
    }
}

// 0x001327bc: ZActionMapTree::Init (148 bytes)
void ZActionMapTree::Init(ZTokenStream::EToken token, int devid, int ctrlid) {
    switch (token) {
    case ZTokenStream::eHOLD:
        m_eType = eHOLD;
        break;
    case ZTokenStream::eTAP:
        m_eType = eTAP;
        break;
    case ZTokenStream::eRELEASE:
        m_eType = eRELEASE;
        break;
    case ZTokenStream::eDOWNEDGE:
        m_eType = eDOWNEDGE;
        break;
    case ZTokenStream::eFASTTAP:
        m_eType = eFASTTAP;
        break;
    case ZTokenStream::eDOUBLECLICK:
        m_eType = eDOUBLECLICK;
        break;
    case ZTokenStream::eHOLDDOWN:
        m_eType = eHOLDDOWN;
        break;
    case ZTokenStream::eCLICKHOLD:
        m_eType = eCLICKHOLD;
        break;
    case ZTokenStream::ePRESS:
        m_eType = ePRESS;
        break;
    case ZTokenStream::eANA:
        m_eType = eANALOG;
        break;
    case ZTokenStream::eREL:
        m_eType = eRELATIVE;
        break;
    }
    m_iDeviceId = devid;
    m_iControlId = ctrlid;
    m_iOrgDeviceId = devid;
    m_iOrgControlId = ctrlid;
}

// 0x00132850: ZActionMapTree::Init (16 bytes)
void ZActionMapTree::Init(ZActionMapTree *gettree) {
    m_pkGetTree = gettree;
    m_eType = eGET;
}

// 0x00132860: ZActionMapTree::Init (156 bytes)
void ZActionMapTree::Init(ZTokenStream::EToken token) {
    switch (token) {
    case ZTokenStream::eOR:
        m_eType = eOR;
        break;
    case ZTokenStream::eAND:
        m_eType = eAND;
        break;
    case ZTokenStream::eGT:
        m_eType = eGT;
        break;
    case ZTokenStream::eLT:
        m_eType = eLT;
        break;
    case ZTokenStream::ePLUS:
        m_eType = ePLUS;
        break;
    case ZTokenStream::eMINUS:
        m_eType = eMINUS;
        break;
    case ZTokenStream::eMULT:
        m_eType = eMULT;
        break;
    case ZTokenStream::eSEQ:
        m_eType = eSEQUENCE;
        break;
    case ZTokenStream::eVTRUE:
        m_eType = eCONSTANT;
        m_fConstant = 1.0f;
        break;
    case ZTokenStream::eVFALSE:
        m_eType = eCONSTANT;
        m_fConstant = 0.0f;
        break;
    }
}

// 0x001328fc: ZActionMapTree::Init (16 bytes)
void ZActionMapTree::Init(float fv) {
    m_fConstant = fv;
    m_eType = eCONSTANT;
}

// 0x0013290c: ZActionMapTree::GetSystemKeyName (444 bytes)
char *ZActionMapTree::GetSystemKeyName(bool firstKey) {
    if (m_iDeviceId == -1 || m_iControlId == -1) {
        return const_cast<char *>("");
    }
    SysInput::ZDevice *device = SysInput::instance->GetDevice(m_iDeviceId);
    bool bDigital;
    switch (m_eType) {
    case eANALOG:
    case eRELATIVE:
        bDigital = false;
        break;
    case eHOLD:
    case eTAP:
    case eRELEASE:
    case eDOWNEDGE:
    case eFASTTAP:
    case eDOUBLECLICK:
    case eHOLDDOWN:
    case eCLICKHOLD:
    case ePRESS:
        bDigital = true;
        break;
    case eAND:
    case eOR: {
        if (firstKey) {
            return m_pkFirstChild->GetSystemKeyName(false);
        }
        char *pszFirst = m_pkFirstChild->GetSystemKeyName(false);
        char *pszSecond = m_pkFirstChild->m_pkNext->GetSystemKeyName(false);
        char *pszConjunction = const_cast<char *>(m_eType == eOR ? "or" : "and");
        static char nameBuf[49];
        int iLength = strlen(pszFirst) + strlen(pszConjunction) + strlen(pszSecond) + 2;
        if (iLength < sizeof(nameBuf)) {
            sprintf(nameBuf, "%s %s %s", pszFirst, pszConjunction, pszSecond);
        }
        return nameBuf;
    }
    default:
        return const_cast<char *>("NA");
    }
    if (bDigital) {
        return device->DigitalSystemName(m_iControlId);
    }
    return device->AnalogName(m_iControlId);
}

// 0x00132ac8: ZActionMapTree::GetKeyName (180 bytes)
char *ZActionMapTree::GetKeyName() {
    if (m_iDeviceId == -1 || m_iControlId == -1) {
        return const_cast<char *>("");
    }
    SysInput::ZDevice *device = SysInput::instance->GetDevice(m_iDeviceId);
    bool bDigital;
    switch (m_eType) {
    case eANALOG:
    case eRELATIVE:
        bDigital = false;
        break;
    case eHOLD:
    case eTAP:
    case eRELEASE:
    case eDOWNEDGE:
    case eFASTTAP:
    case eDOUBLECLICK:
    case eHOLDDOWN:
    case eCLICKHOLD:
    case ePRESS:
        bDigital = true;
        break;
    default:
        return const_cast<char *>("");
    }
    if (bDigital) {
        return device->DigitalName(m_iControlId);
    }
    return device->AnalogName(m_iControlId);
}

// 0x00132b7c: ZActionMapTree::RevertToDefault (88 bytes)
void ZActionMapTree::RevertToDefault() {
    m_iDeviceId = m_iOrgDeviceId;
    m_iControlId = m_iOrgControlId;
    m_eMods &= ~eOVERRIDDEN;
    for (ZActionMapTree *child = m_pkFirstChild; child != 0; child = child->m_pkNext) {
        child->RevertToDefault();
    }
}

// 0x00132bd4: ZActionMapTree::SetDevice (148 bytes)
void ZActionMapTree::SetDevice(int iDeviceId) {
    if (SysInput::instance->DeviceType(iDeviceId) == SysInput::instance->DeviceType(m_iDeviceId)) {
        m_iDeviceId = iDeviceId;
    }
    for (ZActionMapTree *child = m_pkFirstChild; child != 0; child = child->m_pkNext) {
        child->SetDevice(iDeviceId);
    }
}

// 0x00132c68: ZActionMapTree::Override (208 bytes)
int ZActionMapTree::Override(int *piDeviceIds, int *piControlIds) {
    int overridden = 0;
    switch (m_eType) {
    case eHOLD:
    case eTAP:
    case eRELEASE:
    case eDOWNEDGE:
    case eFASTTAP:
    case eDOUBLECLICK:
    case eHOLDDOWN:
    case eCLICKHOLD:
    case ePRESS:
    case eANALOG:
    case eRELATIVE:
        m_iDeviceId = *piDeviceIds;
        m_iControlId = *piControlIds;
        m_eMods |= eOVERRIDDEN;
        overridden = 1;
        break;
    case eGET:
        overridden = m_pkGetTree->Override(piDeviceIds, piControlIds);
        break;
    default:
        for (ZActionMapTree *child = m_pkFirstChild; child != 0; child = child->m_pkNext) {
            overridden += child->Override(piDeviceIds, piControlIds);
        }
        break;
    }
    return overridden;
}

// 0x00132d38: ZActionMapTree::Disabled (180 bytes)
bool ZActionMapTree::Disabled() {
    ZActionMapTree *node = this;
    if (!Action::instance->IsEnabled()) {
        return true;
    }
    for (; node != 0; node = node->m_pkParent) {
        if (node->m_eMods & eDISABLED) {
            return true;
        }
        // eALWAYS keeps the action usable while the debug key map is active.
        if (node->m_eMods & eALWAYS) {
            return false;
        }
        if (node->m_eMods & eDEBUGKEYS) {
            return !Action::instance->GetDebugKeys();
        }
    }
    return Action::instance->GetDebugKeys();
}

// 0x00132dec: ZActionMapTree::Digital (2352 bytes)
OBM_FN bool ZActionMapTree::Digital() {
    if (SysInput::instance == 0) {
        return false;
    }
    ZActionMapTree *itr;
    ZActionMapTree *child1;
    ZActionMapTree *child2;
    TIMETYPE h0;
    TIMETYPE h1;
    TIMETYPE h2;
    TIMETYPE h3;
    SysInput::ZDevice *device = 0;
    bool v = false;
    int count;
    if (Disabled()) {
        return false;
    }
    TIMETYPE now = g_pSysInterface->m_fRealTime;
    TIMETYPE eventhorizon = now - 0.2f;
    if (Action::instance->GetDisableInputTimers() > eventhorizon) {
        eventhorizon = Action::instance->GetDisableInputTimers();
    }
    eventhorizon = m_fLastFired > eventhorizon ? m_fLastFired : eventhorizon;
    if (m_iDeviceId != -1) {
        device = SysInput::instance->GetDevice(m_iDeviceId);
    }
    switch (m_eType) {
    case eHOLDDOWN:
        if (device == 0 || m_iControlId < 0) {
            return false;
        }
        v = device->DigitalState(m_iControlId) != 0;
        if (v) {
            h0 = device->DigitalHist(m_iControlId, 0);
            v &= h0 < eventhorizon;
        } else {
            h0 = device->DigitalHist(m_iControlId, 0);
            h1 = device->DigitalHist(m_iControlId, 1);
            v = h0 - h1 >= 0.2f && h0 > eventhorizon && h1 < eventhorizon && h1 > m_fLastFired;
        }
        break;
    case eFASTTAP:
        if (device == 0 || m_iControlId < 0) {
            return false;
        }
        v = device->DigitalState(m_iControlId) == 0;
        h0 = device->DigitalHist(m_iControlId, 0);
        h1 = device->DigitalHist(m_iControlId, 1);
        v &= h0 - h1 < 0.2f && h0 > eventhorizon;
        break;
    case eCLICKHOLD:
        if (device == 0 || m_iControlId < 0) {
            return false;
        }
        v = device->DigitalState(m_iControlId) != 0;
        h0 = device->DigitalHist(m_iControlId, 0);
        h1 = device->DigitalHist(m_iControlId, 1);
        h2 = device->DigitalHist(m_iControlId, 2);
        eventhorizon = h0 - 0.2f;
        v &= eventhorizon < h1 && eventhorizon < h2;
        break;
    case eHOLD:
    case ePRESS:
        if (device == 0 || m_iControlId < 0) {
            return false;
        }
        v = device->DigitalState(m_iControlId) != 0;
        break;
    case eTAP:
        if (device == 0 || m_iControlId < 0) {
            return false;
        }
        v = device->DigitalState(m_iControlId) != 0;
        h0 = device->DigitalHist(m_iControlId, 0);
        h1 = device->DigitalHist(m_iControlId, 1);
        if (!v) {
            v = h0 > eventhorizon && h1 > eventhorizon;
        } else {
            v &= h0 > eventhorizon;
        }
        break;
    case eRELEASE:
        if (device == 0 || m_iControlId < 0) {
            return false;
        }
        v = device->DigitalState(m_iControlId) == 0;
        h0 = device->DigitalHist(m_iControlId, 0);
        v &= h0 > eventhorizon;
        break;
    case eDOWNEDGE:
        if (device == 0 || m_iControlId < 0) {
            return false;
        }
        v = device->DigitalState(m_iControlId) != 0;
        h0 = device->DigitalHist(m_iControlId, 0);
        v &= h0 > eventhorizon;
        break;
    case eDOUBLECLICK:
        if (device == 0 || m_iControlId < 0) {
            return false;
        }
        v = device->DigitalState(m_iControlId) == 0;
        h0 = device->DigitalHist(m_iControlId, 0);
        h1 = device->DigitalHist(m_iControlId, 1);
        h2 = device->DigitalHist(m_iControlId, 2);
        h3 = device->DigitalHist(m_iControlId, 3);
        eventhorizon = now - 0.3f;
        eventhorizon = m_fLastFired > eventhorizon ? m_fLastFired : eventhorizon;
        v &= h0 > eventhorizon && h1 > eventhorizon && h2 > eventhorizon && h3 > eventhorizon;
        break;
    case eGET:
        v = m_pkGetTree->Digital();
        break;
    case eAND:
        itr = m_pkFirstChild;
        while (itr != 0) {
            v = itr->Digital();
            if (!v) {
                break;
            }
            itr = itr->m_pkNext;
        }
        break;
    case eOR:
        itr = m_pkFirstChild;
        while (itr != 0) {
            v = itr->Digital();
            if (v) {
                break;
            }
            itr = itr->m_pkNext;
        }
        break;
    case eGT:
    case eLT:
        child1 = m_pkFirstChild;
        if (child1 != 0) {
            child2 = child1->m_pkNext;
            if (child2 != 0) {
                if (m_eType != eGT) {
                    if (m_eType == eLT) {
                        v = child1->Analog() < child2->Analog();
                    }
                } else {
                    v = child1->Analog() > child2->Analog();
                }
            }
        }
        break;
    case eSEQUENCE:
        if (m_pkFirstChild != 0) {
            for (itr = m_pkFirstChild; itr != 0; itr = itr->m_pkNext) {
                itr->Digital();
            }
            v = true;
            count = 1;
            for (itr = m_pkFirstChild; itr != 0 && itr->m_pkNext != 0; itr = itr->m_pkNext, count++) {
                v = itr->m_fLastFired < itr->m_pkNext->m_fLastFired;
                if (!v) {
                    break;
                }
            }
            eventhorizon = now - count * 0.2f;
            eventhorizon = m_fLastFired > eventhorizon ? m_fLastFired : eventhorizon;
            v &= m_pkFirstChild->m_fLastFired > eventhorizon;
        }
        break;
    case eCONSTANT:
        v = m_fConstant != 0.0f;
        break;
    }
    if (m_eMods & eNEG) {
        v = !v;
    }
    if (v) {
        m_fLastFired = now;
        m_iLastDevice = m_iDeviceId;
    }
    return v;
}

// 0x0013371c: ZActionMapTree::Analog (484 bytes)
float ZActionMapTree::Analog() {
    float fValue = 0.0f;
    SysInput::ZDevice *device = 0;
    if (Disabled()) {
        return fValue;
    }
    // Any type that is not a named operator or constant falls back to the
    // digital state, which is why the digital cases and the default share a
    // target in the original jump table.
    switch (m_eType) {
    case eCONSTANT:
        fValue = m_fConstant;
        break;
    case eGET:
        fValue = m_pkGetTree->Analog();
        break;
    default:
    case eHOLD:
    case eTAP:
    case eRELEASE:
    case eDOWNEDGE:
    case eFASTTAP:
    case eDOUBLECLICK:
    case eHOLDDOWN:
    case eCLICKHOLD:
    case ePRESS:
    case eAND:
    case eOR:
    case eGT:
    case eLT:
    case eSEQUENCE:
        return static_cast<float>(Digital());
    case eANALOG:
        if (m_iDeviceId != -1) {
            device = SysInput::instance->GetDevice(m_iDeviceId);
        }
        if (device != 0 && m_iControlId >= 0) {
            fValue = device->AnalogState(m_iControlId);
        }
        break;
    case eRELATIVE:
        if (m_iDeviceId != -1) {
            device = SysInput::instance->GetDevice(m_iDeviceId);
        }
        if (device != 0 && m_iControlId >= 0) {
            fValue = device->AnalogMotion(m_iControlId);
        }
        break;
    case ePLUS:
    case eMINUS:
    case eMULT: {
        ZActionMapTree *first = m_pkFirstChild;
        if (first != 0) {
            ZActionMapTree *next = first->m_pkNext;
            if (next != 0) {
                switch (m_eType) {
                case ePLUS:
                    fValue = first->Analog() + next->Analog();
                    break;
                case eMINUS:
                    fValue = first->Analog() - next->Analog();
                    break;
                case eMULT:
                    fValue = first->Analog() * next->Analog();
                    break;
                }
            }
        }
        break;
    }
    }
    if (m_eMods & eNEG) {
        fValue = -fValue;
    }
    return fValue;
}

// 0x00133900: ZActionMapTree::SetName (120 bytes)
void ZActionMapTree::SetName(char *name) {
    strncpy(m_acName, name, sizeof(m_acName));
    if (strcmp(name, "DebugKeys") == 0) {
        m_eMods |= eDEBUGKEYS;
    }
    if (strcmp(name, "DebugAlways") == 0) {
        m_eMods |= eALWAYS;
    }
}

// 0x00133978: ZActionMapTree::RemoveFromTree (100 bytes)
void ZActionMapTree::RemoveFromTree() {
    ZActionMapTree *parent = m_pkParent;
    if (parent == 0) {
        return;
    }
    ZActionMapTree *node = parent->m_pkFirstChild;
    if (node == this) {
        parent->m_pkFirstChild = m_pkNext;
    } else {
        while (node != 0 && node->m_pkNext != this) {
            node = node->m_pkNext;
        }
        if (node == 0) {
            ZDebugBreak();
            return;
        }
        node->m_pkNext = node->m_pkNext->m_pkNext;
    }
    m_pkParent = 0;
}

// 0x001339dc: ZActionMapTree::AddChild (52 bytes)
int ZActionMapTree::AddChild(ZActionMapTree *child) {
    if (m_pkFirstChild == 0) {
        m_pkFirstChild = child;
    } else {
        ZActionMapTree *last = m_pkFirstChild;
        while (last->m_pkNext != 0) {
            last = last->m_pkNext;
        }
        last->m_pkNext = child;
    }
    child->m_pkParent = this;
    child->m_pkNext = 0;
    return 1;
}

// 0x00133a10: Action::ZHandle::ZHandle (20 bytes)
Action::ZHandle::ZHandle(const char *name) {
    m_pkMap = 0;
    m_iSeq = -1;
    m_szName = name;
}

// 0x00133a24: Action::ZHandle::~ZHandle (8 bytes)
Action::ZHandle::~ZHandle() {}

// 0x00133a2c: Action::ZHandle::ActivatedBy (56 bytes)
int Action::ZHandle::ActivatedBy() {
    if (!CheckMap()) {
        return -1;
    }
    return m_pkMap->m_iLastDevice;
}

// 0x00133a64: Action::ZHandle::Override (108 bytes)
int Action::ZHandle::Override(int *piDeviceIds, int *piControlIds) {
    CheckMap();
    if (m_pkMap != 0) {
        return m_pkMap->Override(piDeviceIds, piControlIds);
    }
    return 0;
}

// 0x00133ad0: Action::ZHandle::CheckMap (104 bytes)
bool Action::ZHandle::CheckMap() {
    ZActionManager *manager = static_cast<ZActionManager *>(instance);
    if (manager == 0) {
        return false;
    }
    if (ZActionManager::m_iSeq != m_iSeq) {
        m_pkMap = manager->GetMapping(m_szName);
        m_iSeq = ZActionManager::m_iSeq;
    }
    return m_pkMap != 0;
}

// 0x00133b38: Action::ZHandle::Digital (232 bytes)
bool Action::ZHandle::Digital() {
    if (!CheckMap()) {
        return false;
    }
    bool pressed = false;
    if (!Action::instance->GetJoinControllers()) {
        return m_pkMap->Digital();
    }
    for (int i = 0; i < SysInput::instance->DeviceCount(SysInput::eGAMECONTROL_TYPE); i++) {
        m_pkMap->SetDevice(SysInput::instance->GetNthDevice(SysInput::eGAMECONTROL_TYPE, i));
        pressed |= m_pkMap->Digital();
    }
    return pressed;
}

// 0x00133c20: Action::ZHandle::Analog (236 bytes)
float Action::ZHandle::Analog() {
    if (!CheckMap()) {
        return 0.0f;
    }
    float value = 0.0f;
    if (!Action::instance->GetJoinControllers()) {
        return m_pkMap->Analog();
    }
    for (int i = 0; i < SysInput::instance->DeviceCount(SysInput::eGAMECONTROL_TYPE); i++) {
        m_pkMap->SetDevice(SysInput::instance->GetNthDevice(SysInput::eGAMECONTROL_TYPE, i));
        value += m_pkMap->Analog();
    }
    return value;
}

// 0x0043b454: ZActionManager::GetJoinControllers (8 bytes)
bool ZActionManager::GetJoinControllers() {
    return m_JoinControllers;
}

// 0x0043b45c: ZActionManager::SetDebugKeys (12 bytes)
void ZActionManager::SetDebugKeys(bool bDebugKeys) {
    m_bDebugKeys = bDebugKeys;
}

// 0x0043b468: ZActionManager::GetDebugKeys (8 bytes)
bool ZActionManager::GetDebugKeys() {
    return m_bDebugKeys;
}

