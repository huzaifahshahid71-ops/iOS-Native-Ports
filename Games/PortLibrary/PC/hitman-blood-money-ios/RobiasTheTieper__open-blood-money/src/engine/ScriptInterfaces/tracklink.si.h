#ifndef OPENBLOOD_INCLUDE_ENGINE_SCRIPTINTERFACES_TRACKLINK_SI_H
#define OPENBLOOD_INCLUDE_ENGINE_SCRIPTINTERFACES_TRACKLINK_SI_H

#include "openblood/engine_types.h"
#include "engine/ScriptInterfaces/v3.h"

class ZLNKOBJ;

enum _eMeta {
    eMeta_PICKUP = 0,
    eMeta_START = 1,
    eMeta_END = 2,
    eMeta_STARTRIGIDBODY = 3,
    eMeta_ENDRIGIDBODY = 4,
    eMeta_CONTACT = 5,
    eMeta_JUMP_CONTACT = 6,
    eMeta_CAMERA_ON = 7,
    eMeta_CAMERA_OFF = 8,
    eMeta_SOUNDSTART = 9,
    eMeta_SOUNDEND = 10,
    eMeta_WEAPONCLIPHIDE = 11,
    eMeta_WEAPONCLIPSHOW = 12,
    eMeta_WEAPONCLIPRELEASE = 13,
    eMeta_ALIGNEND = 14,
    eMeta_IMPACT_BLOOD_CLOUD = 15,
    eMeta_LEFT_HAND = 16,
    eMeta_RIGHT_HAND = 17,
    eMeta_PUT_DOWN = 18,
    eMeta_SHOOT_START = 19
};

typedef _eMeta eMeta;

ZLNKOBJ *GetZLNKOBJ(REF Ref);
void Zlink__Stopallanims(REF Ref);
void Zlink__Stopubanims(REF Ref);
anim Zlink__Getanim(REF Ref, const char *animName);
unsigned char Zlink__Checkanimrunning(REF Ref, int animId);
int Zlink__Getnumberofframes(REF Ref, anim avhIndex);
int Zlink__Playanimsegment(REF Ref, anim avhIndex, int mode, float from, float to, float speed);
unsigned char Zlink__Canplayanim(REF Ref, anim avhIndex, int mode);
unsigned char Zlink__Canplayanimsegment(REF Ref, anim avhIndex, float from, float to, float fHeight, float fLength);
int Zlink__Playaniminterpolated(REF Ref, anim avhIndex, v3 pos, v3 dir, float fLand, float start, float end, float speed, int mode);
int Zlink__Setactiveanimdest(REF Ref, v3 pos, v3 dir, float frame);
int Zlink__Getactiveanimdest(REF Ref, v3 &pos, v3 &dir);
void Zlink__Lockfacing(REF Ref, REF rObj);
int Zlink__Getmetakeyframenr(REF Ref, anim avhIndex, eMeta nMetaValue);
int Zlink__Getmetakeynrframenr(REF Ref, anim avhIndex, eMeta nMetaValue, int iNum);
unsigned char Zlink__Getanimendpoint(REF Ref, anim avhIndex, REF rArrow, v3 &vEndPoint);
int Zlink__Getmetakeyframenrfrommetastring(REF Ref, anim avhIndex, const char *sMetaString);
void Zlink__Setholdweaponubanim(REF Ref, anim avhIndex);

#endif
