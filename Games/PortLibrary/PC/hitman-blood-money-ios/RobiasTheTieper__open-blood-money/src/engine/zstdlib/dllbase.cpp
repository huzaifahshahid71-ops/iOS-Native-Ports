#include "engine/zstdlib/dllbase.h"
#include "openblood/crt.h"

// 0x00110d08: ZDllBase::ZDllBase (24 bytes)
ZDllBase::ZDllBase() {
    m_pName = 0;
    m_Handle = 0;
}

// 0x00110d20: ZDllBase::~ZDllBase (52 bytes)
ZDllBase::~ZDllBase() {
    if (m_pName) {
        delete m_pName;
    }
}

// 0x00110d54: ZDllBase::~ZDllBase (52 bytes)

// 0x00110d88: ZDllBase::~ZDllBase (68 bytes)

// 0x00110dcc: ZDllBase::CleanupBeforeCloseDown (8 bytes)
bool ZDllBase::CleanupBeforeCloseDown() { return true; }

// 0x00110dd4: ZDllBase::Set (112 bytes)
void ZDllBase::Set(void *hHandle, const char *pDllName) {
    if (m_pName) {
        delete m_pName;
    }
    m_pName = new char[strlen(pDllName) + 1];
    strcpy(m_pName, pDllName);
    m_Handle = hHandle;
}

// 0x00110e44: ZDllBase::FreeMem (8 bytes)
void ZDllBase::FreeMem() {}

// 0x00110e4c: ZDllBase::Init (8 bytes)
void ZDllBase::Init() {}

// 0x00110e54: ZDllBase::End (8 bytes)
void ZDllBase::End() {}

// 0x00110e5c: ZDllBase::PushScene (8 bytes)
void ZDllBase::PushScene(const char *pszName) {}

// 0x00110e64: ZDllBase::PopScene (8 bytes)
void ZDllBase::PopScene() {}

// 0x00110e6c: ZDllBase::AllocSequenceStart (8 bytes)
void ZDllBase::AllocSequenceStart() {}

// 0x00110e74: ZDllBase::AllocSequenceEnd (8 bytes)
void ZDllBase::AllocSequenceEnd() {}

// 0x00110e7c: ZDllBase::InsertStart (8 bytes)
void ZDllBase::InsertStart() {}

// 0x00110e84: ZDllBase::InsertEnd (8 bytes)
void ZDllBase::InsertEnd() {}

// 0x00110e8c: ZDllBase::CrashFree (8 bytes)
void ZDllBase::CrashFree() {}

// 0x00110e94: ZDllBase::GetAddress (8 bytes)
void *ZDllBase::GetAddress(const char *pProcName) { return 0; }

// 0x004399b8: ZDllBase::PrintStatus (8 bytes)
void ZDllBase::PrintStatus() {}

