/* headless: no remake look, so no sub render params (port/settings/hd/remake_3d_api/sublight.inc) */
#include "port/remake_subparams.h"

void portRemake3dSubParams(const char* slot, float ms) {
    (void)slot;
    (void)ms;
}
const char* portRemake3dSubParamsPrev(void) { return "default"; }
const char* portRemake3dBattleStage(void) { return ""; }
void portRemakeSubParamsField(const char* slot, float ms, const char* record) {
    (void)slot;
    (void)ms;
    (void)record;
}
void portRemakeSubParamsFieldLater(const char* slot, float ms, float delayMs) {
    (void)slot;
    (void)ms;
    (void)delayMs;
}
void portRemakeSubParamsRoomLoad(void) {}
void portRemake3dSubParamsEye(const float* eye) { (void)eye; }
