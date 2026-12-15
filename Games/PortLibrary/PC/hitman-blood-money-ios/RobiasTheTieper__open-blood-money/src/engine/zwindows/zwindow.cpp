#include "engine/zwindows/zwindow.h"
#include "engine/zwindows/winsys.h"
#include "engine/enginedata/enginedatabase.h"
#include "engine/zstdlib/ccom.h"
#include "engine/geomsextend/zfactoryproducer.h"

TypeID ZWINDOW::m_Id = 0;
TypeID ZWINDOW::m_Mask = 0;
ZFactoryProducer<ZWINDOW> ZWINDOW_Producer(0x100031,
    ZGEOMCLASSINFO("ZWINDOW", sizeof(ZWINDOW), 0, 0x100031, 0, "ZWINGROUP",
        ZGeomValidator<ZWINDOW>::SetTypeIDAndMask, &ZWINDOW::m_Id, &ZWINDOW::m_Mask));
ZGEOMCLASSINFO &ZWINDOW::m_OldClassInfo = ZWINDOW_Producer.m_Data;

// 0x0021217c: ZWINDOW::ZWINDOW (52 bytes)
ZWINDOW::ZWINDOW(const char *Name, ZBaseGeom *pBaseGeom) : ZWINGROUP(Name, pBaseGeom), m_rDefaultFocus(0) {}

// 0x002121b0: ZWINDOW::~ZWINDOW (36 bytes)
ZWINDOW::~ZWINDOW() {}

// 0x002121d4: ZWINDOW::~ZWINDOW (52 bytes)

// 0x00212208: ZWINDOW::CopyData (20 bytes)
void ZWINDOW::CopyData(const ZGEOM *Source) {
    ZWINGROUP::CopyData(Source);
}

// 0x0021221c: ZWINDOW::ClassInit2 (268 bytes)
void ZWINDOW::ClassInit2() {
    ZGEOM::ClassInit2();
    if (!GetSystem()) {
        Delete();
        return;
    }
    ZGROUP *pParent = m_pBaseGeom->ParentGroup();
    if (!IsGeomType<ZWINGROUP>(pParent)) {
        GetSystem()->AttachGeom(this, true);
    }
    if (!(m_pBaseGeom->m_lControl & BASEGEOM_Hidden)) {
        ZWINGROUP *pDefaultFocus = GetDefaultFocus();
        if (pDefaultFocus) {
            GetSystem()->SetFocusedControl(pDefaultFocus);
        }
    }
}

// 0x00212328: ZWINDOW::Hide (232 bytes)
void ZWINDOW::Hide(bool bHide) {
    ZGEOM::Hide(bHide);
    if (!bHide) {
        ZWINGROUP *pDefaultFocus = GetDefaultFocus();
        if (pDefaultFocus) {
            GetSystem()->SetFocusedControl(pDefaultFocus);
        }
    } else {
        ZWINGROUP *pFocused = GetSystem()->GetFocusedControl();
        for (ZGROUP *pControl = pFocused; pControl; pControl = pControl->m_pBaseGeom->ParentGroup()) {
            if (pControl == this) {
                GetSystem()->ReleaseFocusedControl(pFocused, true);
                break;
            }
        }
    }
}

// 0x00212410: ZWINDOW::WndMessage (104 bytes)
bool ZWINDOW::WndMessage(ZWMEVENT *pMsg) {
    switch (pMsg->Message) {
    case ZWM_WINDOWOPEN:
        return OnWindowOpen(pMsg->Param1._uint, pMsg->Param2._uint != 0);
    case ZWM_WINDOWCLOSE:
        return OnWindowClose(pMsg->Param1._uint, pMsg->Param2._uint != 0);
    default:
        return false;
    }
}

// 0x00212478: ZWINDOW::OnWindowOpen (40 bytes)
bool ZWINDOW::OnWindowOpen(REF rPrevWindow, bool bPush) {
    Hide(false);
    return false;
}

// 0x002124a0: ZWINDOW::OnWindowClose (172 bytes)
bool ZWINDOW::OnWindowClose(REF rNextWindow, bool bPop) {
    ZWINGROUP *pFocused = GetSystem()->GetFocusedControl();
    for (ZGROUP *pControl = pFocused; pControl; pControl = pControl->m_pBaseGeom->ParentGroup()) {
        if (pControl == this) {
            GetSystem()->ReleaseFocusedControl(pFocused, false);
            break;
        }
    }
    Hide(true);
    return false;
}

// 0x0021254c: ZWINDOW::GetSystem (96 bytes)
ZWINDOWS *ZWINDOW::GetSystem() {
    REF rWindows;
    if (m_rWindows) {
        rWindows = m_rWindows;
    } else {
        rWindows = CComRead(g_pEngineData->GetSceneCom(), "rWindows");
    }
    return static_cast<ZWINDOWS *>(ZGEOM::RefToPtr(rWindows));
}

// 0x002125ac: __static_initialization_and_destruction_0 (340 bytes)

// 0x00212700: global constructors keyed to ZWINDOW::m_Id (28 bytes)

// 0x0021271c: global destructors keyed to ZWINDOW::m_Id (28 bytes)

// 0x0044d6e8: ZWINDOW::GetProperties (12 bytes)
const ZPropertyInfo &ZWINDOW::GetProperties() const {
    return Info;
}

// 0x0044d6f4: ZWINDOW::GetObjectId (12 bytes)
TypeID ZWINDOW::GetObjectId() const {
    return m_Id;
}

// 0x0044d700: ZWINDOW::GetObjectIdAndMask (28 bytes)
void ZWINDOW::GetObjectIdAndMask(TypeID &id, TypeID &mask) const {
    id = m_Id;
    mask = m_Mask;
}

// 0x0044d71c: ZWINDOW::GetOldClassInfo (12 bytes)
ZGEOMCLASSINFO *ZWINDOW::GetOldClassInfo() const {
    return &m_OldClassInfo;
}

// 0x0044d728: ZWINDOW::GetDefaultFocus (24 bytes)
ZWINGROUP *ZWINDOW::GetDefaultFocus() const {
    return static_cast<ZWINGROUP *>(RefToPtr(m_rDefaultFocus));
}

// 0x0044d740: ZWINDOW::SetDefaultFocus (44 bytes)
void ZWINDOW::SetDefaultFocus(ZWINGROUP *pDefFocus) {
    m_rDefaultFocus = pDefFocus->GetRef();
}

// 0x0044d76c: ZGeomValidator<ZWINDOW>::SetTypeIDAndMask (20 bytes)
template void ZGeomValidator<ZWINDOW>::SetTypeIDAndMask(TypeID, TypeID);

// 0x0044d780: ZFactoryProducer<ZWINDOW>::Create (72 bytes)
template ZGEOM *ZFactoryProducer<ZWINDOW>::Create(ZGEOMCLASSINFO &);

// 0x0044d7c8: znew_placement<ZWINDOW, char const*, ZBaseGeom*> (48 bytes)
template ZWINDOW *znew_placement<ZWINDOW, const char *, ZBaseGeom *>(void *, const char *, ZBaseGeom *);

