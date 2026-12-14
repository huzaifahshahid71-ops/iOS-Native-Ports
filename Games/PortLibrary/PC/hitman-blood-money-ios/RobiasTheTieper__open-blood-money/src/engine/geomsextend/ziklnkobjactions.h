#ifndef OPENBLOOD_INCLUDE_ENGINE_GEOMSEXTEND_ZIKLNKOBJACTIONS_H
#define OPENBLOOD_INCLUDE_ENGINE_GEOMSEXTEND_ZIKLNKOBJACTIONS_H

#include "openblood/engine_types.h"
#include "engine/system/poolallocator.h"
#include "openblood/crt.h"

namespace Animation {
struct ActiveAnimation;
struct ZMetaKey;
}

class ZSaveGame;
class ZLoadGame;
class ISerializerStream;
class ZLnkAction {
public:
    virtual ~ZLnkAction() {}
    virtual uint32 GetActionId() const;
    virtual bool Execute();
    virtual bool CallBack();
    virtual bool Update();
    virtual void Terminate();
    virtual void Save(ZSaveGame &SaveGame);
    virtual void Load(ZLoadGame &LoadGame);
    virtual const char *Name() const;
    virtual bool DeleteOnExit();
    virtual bool AnimEnd(Animation::ActiveAnimation *pBoneAnim);
    virtual bool OnMetaKey(Animation::ActiveAnimation *pBoneAnim, Animation::ZMetaKey *MetaData,
        const char *pszMetaDataString);
    virtual bool SupportsLoadSave() const;
    virtual void LoadSave(ISerializerStream &stream, const bool saving);

    static void *operator new(size_t size) { return s_LinkActionPool.Alloc(size); }
    static void operator delete(void *pAction) { s_LinkActionPool.Free(pAction); }

#if defined(OPENBLOOD_TARGET_PS2)
    static char s_LinkActionBuffer[0x2000 * sizeof(uintptr)];
#else
    static char s_LinkActionBuffer[0x2000 * sizeof(uintptr) * 4];
#endif
    static ZPoolAllocator s_LinkActionPool;

protected:
    ZLnkAction(const uint32 lActionId) : m_lActionId(lActionId) {}

private:
    uint32 m_lActionId;                          // 0x4
};

typedef char check_zlnkaction_size[(sizeof(void *) != 4 || (sizeof(ZLnkAction) == 0x8)) ? 1 : -1];
typedef char check_zlnkaction_align[(sizeof(void *) != 4 || (__alignof__(ZLnkAction) == 4)) ? 1 : -1];

typedef uint32 (ZLnkAction::*ZLnkActionGetActionIdMethod)() const;

typedef bool (ZLnkAction::*ZLnkActionExecuteMethod)();

typedef bool (ZLnkAction::*ZLnkActionCallBackMethod)();

typedef bool (ZLnkAction::*ZLnkActionUpdateMethod)();

typedef void (ZLnkAction::*ZLnkActionTerminateMethod)();

typedef bool (ZLnkAction::*ZLnkActionDeleteOnExitMethod)();

typedef bool (ZLnkAction::*ZLnkActionSupportsLoadSaveMethod)() const;

typedef bool (ZLnkAction::*ZLnkActionOnMetaKeyMethod)(Animation::ActiveAnimation *,
    Animation::ZMetaKey *,
    const char *);

#endif
