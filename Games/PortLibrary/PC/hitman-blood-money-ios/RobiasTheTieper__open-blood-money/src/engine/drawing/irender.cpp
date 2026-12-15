#include "engine/drawing/renderbase.h"
#include "engine/drawing/renderdrawbase.h"
#include "engine/system/sysinterface.h"

// 0x00134af0: IDraw::Instance (48 bytes)
IDraw& IDraw::Instance() {
    return *g_pSysInterface->WindowFirst->GetDrawBase();
}

