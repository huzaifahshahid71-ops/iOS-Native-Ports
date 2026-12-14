#include "engine/startup/_ps2/memorycard.h"
#include "engine/system/_ps2/memorycard.h"
#include "engine/system/_ps2/sysfileps2.h"
#include "engine/system/sysfile.h"

inline void SetLightDirection(float *v, float x) {
    v[0] = x;
    v[1] = 0;
    v[2] = 0;
    v[3] = 0;
}

inline void SetLightDirection(float *v, float x, float z) {
    v[0] = x;
    v[1] = 0;
    v[2] = z;
    v[3] = 0;
}

inline void SetLightColor(float *v, float r, float g, float b) {
    v[0] = r;
    v[1] = g;
    v[2] = b;
    v[3] = 0;
}

inline void SetBackgroundColor(float *v, float r, float g, float b, float a) {
    v[0] = r;
    v[1] = g;
    v[2] = b;
    v[3] = a;
}

// 0x002b7e40: InitializeMemoryCardInfo (356 bytes)
void InitializeMemoryCardInfo() {
    STitleInfoPS2 sInfo;
    sInfo.szTitleName = "Hitman 2Silent Assassin";
    sInfo.szProductCode = "BESCES-66666";
    sInfo.szDirName = "Hitman";
    sInfo.iLineBreak = 8;
    sInfo.szIconList = "HM_Icon1.ICN";
    sInfo.szIconCopy = 0;
    sInfo.szIconDele = 0;

    SetLightDirection(sInfo.avLightDir[0], 1.0f);
    SetLightDirection(sInfo.avLightDir[1], -1.0f);
    SetLightDirection(sInfo.avLightDir[2], 1.0f, 1.0f);
    SetLightColor(sInfo.avLightCol[0], 0.5f, 0.5f, 0.5f);
    SetLightColor(sInfo.avLightCol[1], 0.5f, 0.5f, 0.5f);
    SetLightColor(sInfo.avLightCol[2], 0.5f, 0.5f, 0.5f);
    SetLightColor(sInfo.vAmbient, 0.3f, 0.3f, 0.6f);

    float *pBackground = reinterpret_cast<float *>(sInfo.vBgColor);
    SetBackgroundColor(pBackground, 255.0f, 255.0f, 255.0f, 255.0f);
    SetBackgroundColor(pBackground + 4, 255.0f, 255.0f, 255.0f, 255.0f);
    SetBackgroundColor(pBackground + 8, 255.0f, 255.0f, 255.0f, 255.0f);
    SetBackgroundColor(pBackground + 12, 255.0f, 255.0f, 255.0f, 255.0f);

    static_cast<ZSysFilePS2 *>(g_pSysFile)->SetTitleInfo(&sInfo);
}
