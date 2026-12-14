#ifndef OPENBLOOD_INCLUDE_ENGINE_DRAWING_SHADOWLIST_H
#define OPENBLOOD_INCLUDE_ENGINE_DRAWING_SHADOWLIST_H

#include "openblood/engine_types.h"

class ZBaseGeom;
class ZOldDrawBase;
class CListUser;

struct SetHeader {
    const ZBaseGeom *pLight; // 0x0
    SetHeader *pNext; // 0x4
    int lNumCasters; // 0x8
};

struct CasterHeader {
    const ZBaseGeom *pCaster; // 0x0
    int lNumReceivers; // 0x4
};

typedef char check_setheader_size[(sizeof(void *) != 4 || (sizeof(SetHeader) == 0xc)) ? 1 : -1];
typedef char check_casterheader_size[(sizeof(void *) != 4 || (sizeof(CasterHeader) == 0x8)) ? 1 : -1];

class ZShadowListUser {
public:
    void Init(void *pxData);
    int GetNumSets();
    SetHeader *GetSetHeader();
    CasterHeader *GetCasterHeader();
    const ZBaseGeom **GetReceiverBase(int nReceivers);

private:
    uint8 *m_pxData; // 0x0
    uint8 *m_pxWork; // 0x4
};

class ZShadowListBuild {
public:
    ZShadowListBuild(ZOldDrawBase *pDrawBase) { m_pDrawBase = pDrawBase; }
    void Init(void *pxCompiled, int lBufferSize);
    void ProcessLight(CListUser *pListUser, ZBaseGeom *pLightBaseGeom);
    void Compile();
    void ProcessEnvironment();
    bool NewSetBegin(const ZBaseGeom *pLight);
    void NewSetEnd();
    bool NewCasterBegin(const ZBaseGeom *pCaster);
    void RegisterReceiver(const ZBaseGeom *pReceiver);
    bool ValidateCaster(const ZBaseGeom *pCaster) const;
    bool ValidateReceiver(const ZBaseGeom *pReceiver) const;

private:
    const ZBaseGeom **m_paReceivers; // 0x00
    const ZBaseGeom **m_paCasters; // 0x04
    uint8 *m_pxCompiled; // 0x08
    const ZBaseGeom **m_pRecStore; // 0x0c
    SetHeader *m_pSetHeader; // 0x10
    CasterHeader *m_pCasterHeader; // 0x14
    int m_lNumSets; // 0x18
    int m_lNumCasters; // 0x1c
    int m_lNumReceivers; // 0x20
    uint8 *m_pxStore; // 0x24
    uint8 *m_pxEnd; // 0x28
    ZOldDrawBase *m_pDrawBase; // 0x2c
};

typedef char check_zshadowlistbuild_size[(sizeof(void *) != 4 || (sizeof(ZShadowListBuild) == 0x30)) ? 1 : -1];
typedef char check_zshadowlistuser_size[(sizeof(void *) != 4 || (sizeof(ZShadowListUser) == 0x8)) ? 1 : -1];

#endif
