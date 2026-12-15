#ifndef OPENBLOOD_INCLUDE_ENGINE_ZSTDLIB_DLLBASE_H
#define OPENBLOOD_INCLUDE_ENGINE_ZSTDLIB_DLLBASE_H

// Dynamic library wrapper; the slot order follows _ZTV8ZDllBase.
class ZDllBase {
public:
    ZDllBase();
    virtual ~ZDllBase();
    virtual bool CleanupBeforeCloseDown();
    virtual void FreeMem();
    virtual void Init();
    virtual void End();
    virtual void PushScene(const char *pszName);
    virtual void PopScene();
    virtual void AllocSequenceStart();
    virtual void AllocSequenceEnd();
    virtual void InsertStart();
    virtual void InsertEnd();
    virtual void CrashFree();
    virtual void Set(void *hHandle, const char *pDllName);
    virtual void *GetAddress(const char *pProcName);
    virtual void PrintStatus();

protected:
    char *m_pName;    // 0x4
    void *m_Handle;   // 0x8
};

typedef char check_zdllbase_size[(sizeof(void *) != 4 || (sizeof(ZDllBase) == 0xc)) ? 1 : -1];

#endif
