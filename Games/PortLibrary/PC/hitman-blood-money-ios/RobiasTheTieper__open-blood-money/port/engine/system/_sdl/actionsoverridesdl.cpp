// The action manager's port behaviour: the disc's pad bindings of 47's controls merge
// with the PC version's keyboard and mouse ones under one action (each side keeps its
// tap, hold and chord timing), and the gameplay keys are registered for the keyboard.
// Kept out of the game source (port/overrides.json, docs/development/port/overrides.md).
#include "engine/system/actions_new.h"
#include "engine/system/debugbreak.h"
#include "engine/system/sysinput.h"
#include "engine/system/sysinterface.h"
#include "engine/globals/globals.h"
#include "openblood/crt.h"
#include "engine/system/_sdl/inputportsdl.h"
#include "engine/system/_sdl/portoverride.h"
#include "engine/mods/_sdl/modcontrol.h"

// The copied game code below switches on enums without every value, as the game does.
#pragma GCC diagnostic ignored "-Wswitch"

OBM_PRIVATE_MEMBER(ActionManagerRoot, ZActionManager, ZActionMapTree, m_kRoot);
OBM_PRIVATE_MEMBER(ActionManagerEventHorizon, ZActionManager, TIMETYPE, m_EventHorizonDelay);
OBM_PRIVATE_MEMBER(ActionTreeFirstChild, ZActionMapTree, ZActionMapTree *, m_pkFirstChild);
OBM_PRIVATE_MEMBER(ActionTreeNext, ZActionMapTree, ZActionMapTree *, m_pkNext);
OBM_PRIVATE_MEMBER(ActionTreeLastFired, ZActionMapTree, TIMETYPE, m_fLastFired);

static void ResetTreeLastFired(ZActionMapTree *pNode)
{
    if (!pNode)
        return;
    pNode->*OBM_PRIVATE(ActionTreeLastFired) = TIMETYPE(0);
    for (ZActionMapTree *pChild = pNode->*OBM_PRIVATE(ActionTreeFirstChild); pChild; pChild = pChild->*OBM_PRIVATE(ActionTreeNext))
        ResetTreeLastFired(pChild);
}

void PortActionResetTimers()
{
    if (!Action::instance)
        return;
    ZActionManager *pManager = static_cast<ZActionManager *>(Action::instance);
    pManager->*OBM_PRIVATE(ActionManagerEventHorizon) = TIMETYPE(0);
    ResetTreeLastFired(&(pManager->*OBM_PRIVATE(ActionManagerRoot)));
}

int LoadConfigFile(const char *, char **);

// Port copy of ZActionManager::ParseExp (src/engine/system/actions_new.cpp, 0x00131ca0).
ZActionMapTree *ZActionManager::ParseExp(ZTokenStream *pkStream)
{
    ZActionMapTree *tree = 0;
    ZActionMapTree *tree1;
    ZActionMapTree *tree2;
    ZActionMapTree *map;
    ZTokenStream::EToken t;
    char device[24];
    char controlname[24];
    // Port: -1 (no device, no control), as ZSysInput::MapDigital leaves an
    // unknown device; the game leaves both unset without a SysInput.
    int devid = -1;
    int ctrlid = -1;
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
            // Port: 47's keyboard keys, which the merged bindings keep for the game.
            if (!strcmp(device, "kb") && !strcmp(m_pkCurentBlock->m_acName, "HMControl"))
                InputRegisterGameplayKey(ctrlid);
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

// Port copy of ZActionManager::ParseAsignment (src/engine/system/actions_new.cpp, 0x0013219c).
ZActionMapTree *ZActionManager::ParseAsignment(ZTokenStream *pkStream)
{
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
                // Port: a disc pad binding of 47's controls joins the PC's keyboard one.
                if (!g_bPortLoadingDiscBindings || !PortMergeGameplayBinding(this, old, assignment)) {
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

// Port copy of ZActionManager::LoadBindings (src/engine/system/actions_new.cpp, 0x00132698).
bool ZActionManager::LoadBindings(const char *szFilename)
{
    char *pBindings;
    int iSize = LoadConfigFile(szFilename, &pBindings);
    bool bLoaded = false;
    if (iSize != -1) {
        pBindings[iSize] = 0;
        // Port: the file's bindings merge with the PC ones (ParseAsignment).
        // MoveHor and MoveVer combine the PC's keyboard bindings (so in-game
        // Keyboard Configuration rebinds of MoveLeft/Right/Up/Down work) with
        // the gamepad left stick. ZWINDOWSKEYS_1 adds PC's Escape back key, and
        // StatisticsTestActions adds PC's newspaper pan/zoom/continue keys.
        g_bPortLoadingDiscBindings = true;
        Action::instance->AddBindings(pBindings);
        g_bPortLoadingDiscBindings = false;
        static const char *const s_pszNewspaperBindings =
            "StatLeft=+ - hold(kb,d) hold(kb,a) ana(gc,rightx);"
            "StatUp=+ - hold(kb,s) hold(kb,w) ana(gc,righty);"
            "StatIn=|tap(ms,wheelup) tap(gc,up);"
            "StatOut=|tap(ms,wheeldown) tap(gc,down);"
            "StatInA=+ - hold(kb,down) hold(kb,up) ana(gc,lefty);"
            "StatContinue=|tap(kb,return) |tap(kb,numenter) |tap(kb,spc) tap(gc,cross);";
        AddBindings("HMControl={"
                    "MoveHor=+ - get(MoveRight) get(MoveLeft) ana(gc,leftx);"
                    "MoveVer=+ - get(MoveUp) get(MoveDown) ~ana(gc,lefty);"
                    "ZW_CANCEL=|hold(kb,esc) fasttap(gc,triangle);"
                    "};");
        // Apply newspaper bindings to both HMControl (where hm3gpad.cfg /
        // pcpadbindings.cpp places Stat*) and StatisticsTestActions so neither
        // block can shadow the other regardless of static-constructor order.
        char szBlock[512];
        snprintf(szBlock, sizeof(szBlock), "HMControl={%s};", s_pszNewspaperBindings);
        AddBindings(szBlock);
        AddBindings("ZWINDOWSKEYS_1={ZW_CANCEL=|hold(kb,esc) release(gc,triangle);};");
        snprintf(szBlock, sizeof(szBlock), "StatisticsTestActions={%s};", s_pszNewspaperBindings);
        AddBindings(szBlock);
        bLoaded = true;
    }
    return bLoaded;
}

// Port copy of ZActionMapTree::Digital (src/engine/system/actions_new.cpp, 0x00132dec).
bool ZActionMapTree::Digital()
{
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
    if (m_acName[0] && PortModControlForcedAction(m_acName)) {
        return true;
    }
    TIMETYPE now = g_pSysInterface->m_fRealTime;
    TIMETYPE eventhorizon = now - 0.2f;
    if (Action::instance->GetDisableInputTimers() > eventhorizon) {
        eventhorizon = Action::instance->GetDisableInputTimers();
    }
    if (m_fLastFired > now) {
        m_fLastFired = TIMETYPE(0);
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
        if (m_eMods & PORT_ACTION_COMBINED_INPUT) {
            // Port: sample both edge histories even when the first one fires.
            bool pc = m_pkFirstChild->Digital();
            bool pad = m_pkFirstChild->m_pkNext->Digital();
            v = pc || pad;
            break;
        }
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
