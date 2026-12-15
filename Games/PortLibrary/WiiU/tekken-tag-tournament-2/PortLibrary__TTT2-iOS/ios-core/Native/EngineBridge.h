#pragma once
#include <stdint.h>
#ifdef __cplusplus
extern "C" {
#endif
void TTT2SetMetalLayer(void*,uint32_t,uint32_t,float);
int TTT2StartEngine(const char*,const char*,int);
void TTT2SetPad(uint32_t,float,float,float,float);
int TTT2EngineStatus(void);
void TTT2SetVolume(float);
void TTT2SetResolution(int);
int TTT2AudioActive(void);
#ifdef __cplusplus
}
#endif
