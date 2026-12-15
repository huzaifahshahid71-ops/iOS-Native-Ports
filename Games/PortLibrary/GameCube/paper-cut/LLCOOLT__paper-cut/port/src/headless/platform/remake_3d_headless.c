/* Remake models and Remake maps on the headless build: the C++ half (port/settings/hd/remake_3d.cpp) is Aurora's
 * only, so here both features stay off and the game's C half (port/src/common/remake_3d_pc.c) draws nothing. */
#include "port/remake_3d.h"
#include "../../../settings/hd/remake_3d_internal.h"

int portRemakeModelsOn(void) { return 0; }
int portRemakeMapsOn(void) { return 0; }
int portRemakeMapsChosen(void) { return 0; }
int portRemakeLookParts(void) { return 0; }

int portRemake3dCharDraw(const char* file, const char* anim, float frame, float (*matrix)[4], float (*view)[4],
                         float gcHeight, float rotY, float scale, const unsigned char* tint) {
    (void)file; (void)anim; (void)frame; (void)matrix; (void)view; (void)gcHeight; (void)rotY; (void)scale;
    (void)tint;
    return 0;
}
int portRemake3dSameClip(const char* file, const char* a, const char* b) {
    (void)file; (void)a; (void)b;
    return 0;
}
int portRemake3dCharCapture(const char* file, const char* anim, float frame, float (*matrix)[4], float (*view)[4],
                            float gcHeight, float scale) {
    (void)file; (void)anim; (void)frame; (void)matrix; (void)view; (void)gcHeight; (void)scale;
    return 0;
}
const char* portRemake3dRowModel(const char* row) { (void)row; return NULL; }
int portRemake3dItemBox(const char* row, float* full, float* lo, float* hi) {
    (void)row; (void)full; (void)lo; (void)hi;
    return 0;
}
void portRemake3dItemAlbedo(const void* texObj) { (void)texObj; }
void portRemake3dSetBattle(int battle) { (void)battle; }
int portRemake3dRetargetWants(const char* file) { (void)file; return 0; }
const char* portRemake3dRetargetKeepPart(void) { return NULL; }
int portRemake3dRetargetKeepAt(float out[3]) { (void)out; return 0; }
void portRemake3dRetargetPose(const char* file, int n, const char* const* names, const float (*now)[3][4],
                              const float (*rest)[3][4], const int* tex) {
    (void)file; (void)n; (void)names; (void)now; (void)rest; (void)tex;
}
int portRemakeRetargetCovers(const char* file, const char* anim) {
    (void)file; (void)anim;
    return 0;
}
void portRemake3dHoldModels(int on) { (void)on; }
void portRemake3dSetRetargetCovers(int (*covers)(const char* file, const char* anim)) { (void)covers; }
void portRemake3dCharTint(const int* rgb, int n) { (void)rgb; (void)n; }
void portRemake3dCharInstance(int id) { (void)id; }
void portRemake3dCharRole(int role, int stop) { (void)role; (void)stop; }
void portRemake3dCharMenu(int menu) { (void)menu; }
void portRemake3dItemDrawing(int on) { (void)on; }
int portRemake3dRoomSet(const char* map) { (void)map; return 0; }
int portRemake3dRoomSkip(const char* name) { (void)name; return 0; }
void portRemake3dGcDrawn(const char* name, const char* kept) { (void)name; (void)kept; }
int portRemake3dSeeUnmark(const char* name, int alpha) { (void)name; (void)alpha; return 0; }
int portRemake3dBgSkip(void) { return 0; }
float portRemake3dBgGain(void) { return 1.0f; }
int portRemake3dRoomSwap(const char* name, float (*world)[4], const float* bbMin, const float* bbMax) {
    (void)name; (void)world; (void)bbMin; (void)bbMax;
    return 0;
}
int portRemake3dFrame(void) { return 0; }
int portRemake3dRoomActive(void) { return 0; }
const char* portRemake3dRootDir(void) { return ""; }
int portRemake3dRoomPlace(const char** map, const char** remake, float place[5]) {
    (void)map; (void)remake; (void)place;
    return 0;
}
int portRemake3dRecordPlay(const char* record, const char* anim, int loop) {
    (void)record; (void)anim; (void)loop;
    return 0;
}
int portRemake3dRecordPlace(const char* record, float (*world)[4]) {
    (void)record; (void)world;
    return 0;
}
void portRemake3dRoomDraw(float (*view)[4]) { (void)view; }
void portRemake3dRoomLate(float (*view)[4]) { (void)view; }
void portRemake3dRoomTint(const unsigned char* rgba) { (void)rgba; }
int portRemake3dHasSet(void) { return 0; }
void portRemake3dMarioAt(const float* pos) { (void)pos; }
void portRemake3dViewAt(const float* pos) { (void)pos; }
void portRemake3dRoomFade(const char* name, const char* path, float (*world)[4], const float* bbMin, const float* bbMax,
                          int alpha, int scripted) {
    (void)name; (void)path; (void)world; (void)bbMin; (void)bbMax; (void)alpha; (void)scripted;
}
int portRemake3dFloorNear(float x, float y, float z, float range, float* floorY, const char** mat) {
    (void)x; (void)y; (void)z; (void)range; (void)floorY; (void)mat;
    return 0;
}
int portRemake3dSegmentHit(const float* from, const float* to, float* t, const char** mat) {
    (void)from; (void)to; (void)t; (void)mat;
    return 0;
}
void portRemake3dFlipRegion(const float* lo, const float* hi, int alpha) { (void)lo; (void)hi; (void)alpha; }
void portRemake3dStats(double* modelUs, double* mapUs) {
    if (modelUs) *modelUs = 0.0;
    if (mapUs) *mapUs = 0.0;
}

/* the remake's battle stages (port/settings/hd/remake_3d_stage.h): none on the headless build */
#include "../../../settings/hd/remake_3d_stage.h"
void portRemake3dStageSet(const char* area, const char* sig, int rank) { (void)area; (void)sig; (void)rank; }
int portRemake3dStageAnchors(void) { return 0; }
const char* portRemake3dStageAnchorName(int i) { (void)i; return ""; }
void portRemake3dStageAnchor(int i, float (*mtx)[4], int shown, int alpha) {
    (void)i; (void)mtx; (void)shown; (void)alpha;
}
/* (declared in port/remake_theatre.h, included below) */
void portRemake3dStagePieceClip(const char* gc, const char* clip, float frame) { (void)gc; (void)clip; (void)frame; }
void portRemake3dStageStep(void) {}
void portRemake3dStageLevelUp(int phase) { (void)phase; }
int portRemake3dStageLvupCurtain(void) { return 0; }
void portRemake3dStageSeatPop(float x, float z) { (void)x; (void)z; }

/* the remake's theatre extras and audience (port/remake_theatre.h): none on the headless build */
#include "port/remake_theatre.h"
int portRemake3dTheatreOn(void) { return 0; }
int portRemake3dTheatreDraw(const char* model, const char* anim, float frame, float (*matrix)[4], float (*view)[4],
                            float scale, const unsigned char* tint, int flags) {
    (void)model; (void)anim; (void)frame; (void)matrix; (void)view; (void)scale; (void)tint; (void)flags;
    return 0;
}
void portRemake3dTheatreNextBake(float mix) { (void)mix; }
float portRemake3dTheatreHeight(const char* model) { (void)model; return 0.0f; }
int portRemake3dTheatreHasAnim(const char* model, const char* anim) { (void)model; (void)anim; return 0; }

/* the remake 2D's drawn boards, gauges and plates (port/src/aurora/remake_labels_aurora.c, Aurora only): none headless,
 * so the game draws its own */
#include "port/remake_icons.h"
int portRemakeParlorWindowDisp(int ranking, float x, float y, float w, float h, float* tabY) {
    (void)ranking; (void)x; (void)y; (void)w; (void)h; (void)tabY;
    return 0;
}
int portRemakeArenaRankDisp(float x, float y, float w, float h, float* tabY) {
    (void)x; (void)y; (void)w; (void)h; (void)tabY;
    return 0;
}
int portRemakeArenaRuleDisp(float x, float y, float w, float h) { (void)x; (void)y; (void)w; (void)h; return 0; }
int portRemakeAcGaugeDisp(int x, int y, int width, float ratio, int level, int a, int b, int c, int flags,
                          const unsigned char* tint) {
    (void)x; (void)y; (void)width; (void)ratio; (void)level; (void)a; (void)b; (void)c; (void)flags; (void)tint;
    return 0;
}
int portRemakeTargetNameDisp(int party, float x, float y, float w, float h) {
    (void)party; (void)x; (void)y; (void)w; (void)h;
    return 0;
}
int portRemakeStarPointsStripDisp(float x, float y, float w, float h) { (void)x; (void)y; (void)w; (void)h; return 0; }
/* the Star Power moves' pieces, the guards' rating colours and the bingo reels' panel: the game's own headless */
int portRemakeSpBarDisp(int kind, float x0, float y0, float x1, float y1, float ratio, const unsigned char* rgba,
                        int alpha) {
    (void)kind; (void)x0; (void)y0; (void)x1; (void)y1; (void)ratio; (void)rgba; (void)alpha;
    return 0;
}
int portRemakeSpArrowDisp(int defense, float x, float y, float h, int alpha) {
    (void)defense; (void)x; (void)y; (void)h; (void)alpha;
    return 0;
}
void portRemakeSpIconNext(int which) { (void)which; }
int portRemakeSpIconTex(void* texObj) { (void)texObj; return 0; }
int portRemakeSpLineDisp(float x0, float y0, float x1, float y1, float width, int grey) {
    (void)x0; (void)y0; (void)x1; (void)y1; (void)width; (void)grey;
    return 0;
}
void portRemakeGuardDraw(int on) { (void)on; }
const void* portRemakeGuardTex(const void* data, int width, int height, int fmt) {
    (void)width; (void)height; (void)fmt;
    return data;
}
int portRemakeSlotBaseDisp(const void* mtx, float w, float h, int alpha) {
    (void)mtx; (void)w; (void)h; (void)alpha;
    return 0;
}
int portRemakeSlotGlowDisp(const void* mtx, float w, float h, int alpha) {
    (void)mtx; (void)w; (void)h; (void)alpha;
    return 0;
}
int portRemakeMiniSlotGlowDisp(float x, float y, float size, int alpha) {
    (void)x; (void)y; (void)size; (void)alpha;
    return 0;
}
int portRemakeResultFrameDisp(int which, float x, float y, float w, float h, int alpha) {
    (void)which; (void)x; (void)y; (void)w; (void)h; (void)alpha;
    return 0;
}
int portRemakeSpKeyRowDisp(int count, float x, float y, float spacing, int alpha) {
    (void)count; (void)x; (void)y; (void)spacing; (void)alpha;
    return 0;
}
int portRemakeSpKeyBaseDisp(float x, float y, float size, int alpha) {
    (void)x; (void)y; (void)size; (void)alpha;
    return 0;
}
int portRemakeOwnWordDisp(int which, float x, float y, float w, float h, int alpha) {
    (void)which; (void)x; (void)y; (void)w; (void)h; (void)alpha;
    return 0;
}
int portRemakeHealBlockDisp(const void* mtx, int number, int frame, int alpha) {
    (void)mtx; (void)number; (void)frame; (void)alpha;
    return 0;
}
int portRemakeHudOn(void) { return 0; }
int portRemakeHudDisp(PortRemakeHud* hud, float dy) {
    (void)hud; (void)dy;
    return 0;
}
int portRemakeChoiceLayout(PortRemakeChoice* c) {
    (void)c;
    return 0;
}
int portRemakeChoiceDisp(const PortRemakeChoice* c, int sel, int alpha, float push) {
    (void)c; (void)sel; (void)alpha; (void)push;
    return 0;
}
void portRemakeChoiceFinger(const PortRemakeChoice* c, float y, int alpha) {
    (void)c; (void)y; (void)alpha;
}

/* the remake's credits pictures (port/settings/hd/remake_credits.cpp, Aurora only): none headless */
#include "port/remake_end.h"
int portRemakeCreditsOn(void) { return 0; }
void portRemakeCreditsMonitorDraw(float (*view)[4], int frame, int final, int gcPicture, int remakeMusic,
                                  int yoshiColor, int mowz) {
    (void)view; (void)frame; (void)final; (void)gcPicture; (void)remakeMusic; (void)yoshiColor; (void)mowz;
}
int portRemakeCreditsNamesOn(void) { return 0; }
void portRemakeCreditsNamesDraw(int frame) { (void)frame; }
void portRemakeCreditsLogoDraw(int which, int alpha) { (void)which; (void)alpha; }
int portRemakeCreditsEndDraw(int alpha) { (void)alpha; return 0; }
void portRemakeCreditsFree(void) {}
const char* portRemake3dHouseInside(void) { return 0; } /* (no remake maps headless) */
/* (portRemake3dItemPicture and the deferred pass's: remake_3d_stubs/deferred_gc.c) */
