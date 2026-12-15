#ifndef OPENBLOOD_INCLUDE_HITMAN3_GUI_MCPROGRESSPS2_H
#define OPENBLOOD_INCLUDE_HITMAN3_GUI_MCPROGRESSPS2_H

extern int g_lTotal;
extern bool g_bType;
extern float g_fFakedProgress;
extern float g_advancespeed;

void SaveProgress_Init(int lTotalBytes, bool bLoad, float advanceSpeed);
void SaveProgress_End();

#endif
