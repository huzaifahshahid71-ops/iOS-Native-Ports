#include "engine/geomsextend/ziklnkobjactions.h"
#include "engine/geomsextend/ziklnkobj.h"
#include "engine/serializerlib/serializerstream.h"

ZPoolAllocator ZLnkAction::s_LinkActionPool(ZLnkAction::s_LinkActionBuffer, sizeof(ZLnkAction::s_LinkActionBuffer),
    "ZLnkAction::s_LinkActionPool", false);
#if defined(OPENBLOOD_TARGET_PS2)
char ZLnkAction::s_LinkActionBuffer[0x2000 * sizeof(uintptr)];
#else
char __attribute__((aligned(16))) ZLnkAction::s_LinkActionBuffer[0x2000 * sizeof(uintptr) * 4];
#endif

// 0x001ac534: ZLnkAction::GetActionId (8 bytes)
uint32 ZLnkAction::GetActionId() const {
    return m_lActionId;
}

// 0x001ac53c: ZLnkAction::Execute (8 bytes)
bool ZLnkAction::Execute() {
    return false;
}

// 0x001ac544: ZLnkAction::CallBack (8 bytes)
bool ZLnkAction::CallBack() {
    return true;
}

// 0x001ac54c: ZLnkAction::Update (8 bytes)
bool ZLnkAction::Update() {
    return true;
}

// 0x001ac554: ZLnkAction::Terminate (8 bytes)
// The base action has no teardown of its own; derived actions clean up what
// they started.
void ZLnkAction::Terminate() {
}

// 0x001ac55c: ZLnkAction::DeleteOnExit (8 bytes)
bool ZLnkAction::DeleteOnExit() {
    return true;
}

// 0x001ac564: ZLnkAction::OnMetaKey (8 bytes)
// The base action has no meta-key handling of its own; it accepts the key and
// reports it as handled.
bool ZLnkAction::OnMetaKey(Animation::ActiveAnimation *pBoneAnim, Animation::ZMetaKey *MetaData,
    const char *pszMetaDataString) {
    return true;
}

// 0x001ac56c: ZLnkAction::LoadSave (36 bytes)
void ZLnkAction::LoadSave(ISerializerStream &stream, const bool saving) {
    stream.Exchange("m_lActionId", m_lActionId);
}

// 0x001ac590: ZActionDispatcher::ZActionDispatcher (24 bytes)
ZActionDispatcher::ZActionDispatcher(ZIKLNKOBJ *pActor) : m_pCurrentAction(0), m_pActor(pActor) {
}

// 0x001ac5c0: ZActionDispatcher::~ZActionDispatcher (108 bytes)
ZActionDispatcher::~ZActionDispatcher() {
    if (m_pCurrentAction && m_pCurrentAction->DeleteOnExit())
        delete m_pCurrentAction;
}

// 0x001ac708: ZActionDispatcher::Execute (88 bytes)
bool ZActionDispatcher::Execute(ZLnkAction *pAction) {
    m_pCurrentAction = pAction;
    if (!pAction->Execute()) {
        RemoveCurrentAction();
        return false;
    }
    return true;
}

// 0x001ac760: ZActionDispatcher::Update (84 bytes)
void ZActionDispatcher::Update() {
    if (m_pCurrentAction && !m_pCurrentAction->Update())
        RemoveCurrentAction();
}

// 0x001ac7b4: ZActionDispatcher::CallBack (84 bytes)
void ZActionDispatcher::CallBack() {
    if (m_pCurrentAction && !m_pCurrentAction->CallBack())
        RemoveCurrentAction();
}

// 0x001ac808: ZActionDispatcher::OnMetaKey (84 bytes)
void ZActionDispatcher::OnMetaKey(Animation::ActiveAnimation *pBoneAnim, Animation::ZMetaKey *MetaData, const char *pszMetaDataString) {
    if (m_pCurrentAction && !m_pCurrentAction->OnMetaKey(pBoneAnim, MetaData, pszMetaDataString))
        RemoveCurrentAction();
}

// 0x001ac85c: ZActionDispatcher::DropAction (48 bytes)
void ZActionDispatcher::DropAction() {
    if (m_pCurrentAction)
        RemoveCurrentAction();
}

// 0x001ac88c: ZActionDispatcher::RemoveCurrentAction (96 bytes)
void ZActionDispatcher::RemoveCurrentAction() {
    ZLnkAction *pAction = m_pCurrentAction;
    m_pCurrentAction = 0;
    pAction->Terminate();
    if (pAction->DeleteOnExit())
        delete pAction;
}

// 0x001ac8ec: ZActionDispatcher::AnimEnd (84 bytes)
void ZActionDispatcher::AnimEnd(Animation::ActiveAnimation *pBoneAnim) {
    if (m_pCurrentAction && m_pCurrentAction->AnimEnd(pBoneAnim))
        RemoveCurrentAction();
}

// 0x001ac940: ZActionDispatcher::LoadSaveLnkAction (204 bytes)
void ZActionDispatcher::LoadSaveLnkAction(ISerializerStream &stream, const bool saving, ZLnkAction **pActionOut) {
    if (saving) {
        uint32 actionID = (*pActionOut)->GetActionId();
        stream.Exchange("actionID", actionID);
    } else {
        uint32 actionID;
        stream.Exchange("actionID", actionID);
        *pActionOut = m_pActor->CreateLnkAction(actionID);
    }
    if (*pActionOut)
        (*pActionOut)->LoadSave(stream, saving);
}

// 0x001aca0c: ZActionDispatcher::LoadSave (156 bytes)
void ZActionDispatcher::LoadSave(ISerializerStream &stream, const bool saving) {
    bool hasAnAction = m_pCurrentAction != 0;
    if (saving && m_pCurrentAction && !m_pCurrentAction->SupportsLoadSave())
        hasAnAction = false;
    stream.Exchange("hasAnAction", hasAnAction);
    if (hasAnAction)
        LoadSaveLnkAction(stream, saving, &m_pCurrentAction);
}

// 0x001acaa8: __static_initialization_and_destruction_0 (140 bytes)

// 0x001acb34: global constructors keyed to ZLnkAction::s_LinkActionPool (28 bytes)

// 0x001acb50: global destructors keyed to ZLnkAction::s_LinkActionPool (28 bytes)

// 0x00443b08: ZLnkAction::Save (8 bytes)
void ZLnkAction::Save(ZSaveGame &SaveGame) {}

// 0x00443b10: ZLnkAction::Load (8 bytes)
void ZLnkAction::Load(ZLoadGame &LoadGame) {}

// 0x00443b18: ZLnkAction::Name (12 bytes)
const char *ZLnkAction::Name() const {
    return "N/A";
}

// 0x00443b24: ZLnkAction::AnimEnd (8 bytes)
bool ZLnkAction::AnimEnd(Animation::ActiveAnimation *pBoneAnim) {
    return false;
}

// 0x00443b2c: ZLnkAction::SupportsLoadSave (8 bytes)
// The base action keeps no save-game state; only derived actions opt in.
bool ZLnkAction::SupportsLoadSave() const {
    return false;
}

