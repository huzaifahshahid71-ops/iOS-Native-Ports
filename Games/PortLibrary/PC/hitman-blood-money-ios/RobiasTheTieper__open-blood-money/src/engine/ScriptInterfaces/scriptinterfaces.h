#ifndef OPENBLOOD_INCLUDE_ENGINE_SCRIPTINTERFACES_SCRIPTINTERFACES_H
#define OPENBLOOD_INCLUDE_ENGINE_SCRIPTINTERFACES_SCRIPTINTERFACES_H

#include "openblood/engine_types.h"
#include "engine/ScriptInterfaces/v3.h"
#include "engine/ScriptInterfaces/zscevent.h"
#include "engine/ScriptInterfaces/audioevent.h"
#include "engine/ScriptInterfaces/moveset.h"
#include "engine/ScriptInterfaces/tracklink.si.h"
#include "hitman3/gui/interestlevel.h"
#include "hitman3/interfaces/pathfollower.si.h"
#include "hitman3/interfaces/hm3Weapon.si.h"
#include "hitman3/interfaces/direction.h"
#include "hitman3/interfaces/need.h"
#include "hitman3/interfaces/charactertype.h"
#include "hitman3/interfaces/eventcameraposition.h"
#include "hitman3/interfaces/mood.h"
#include "hitman3/interfaces/audiotype.h"
#include "hitman3/interfaces/friskop.h"
#include "hitman3/interfaces/eventcameratype.h"
#include "hitman3/interfaces/attackstyle.h"

struct _sCover;
typedef _sCover sCover;
struct _sGQCTask;
typedef _sGQCTask sGQCTask;
struct _sDifficultySettings;
typedef _sDifficultySettings sDifficultySettings;

void Zcar__Moveto(REF Ref, v3 pos, unsigned char bStopAtDist);
void Zcar__Setspeedmultiplier(REF Ref, float fSpeed);
void Zcar__Settargetspeedmultiplier(REF Ref, float fSpeed, float fAcc);
v3 Zcar__Getpathendpoint(REF Ref);
v3 Zcar__Getpathstartpoint(REF Ref);
void Zcar__Setpath(REF Ref, REF rPath, unsigned char bInitDirPos);
REF Zcar__Getposobj(REF Ref, const char *name);
void Zcar__Attachactortoseat(REF Ref, REF actor, int seat);
void Zcar__Detachactorfromseat(REF Ref, REF actor, int seat);
void Zcar__Stop(REF Ref, float fStopDist);
void Zcar__Tempstop(REF Ref, float fStopDist);
void Zcar__Continue_(REF Ref);
void Zcar__Hithitman(REF Ref);
void Zcar__Setcarposdir(REF Ref, v3 pos, v3 dir);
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
void Zhm3Actor__Setblinking(REF Ref, unsigned char enable);
void Zhm3Actor__Initmapicon(REF Ref);
void Zhm3Actor__Forceshowmapicon(REF Ref);
void Zhm3Actor__Die(REF Ref);
void Zhm3Actor__Initializehitpoints(REF Ref, int hp);
void Zhm3Actor__Sethitpoints(REF Ref, float hp);
void Zhm3Actor__Setcharactertype(REF Ref, eCharacterType eType);
eCharacterType Zhm3Actor__Getcharactertype(REF Ref, REF rActor);
void Zhm3Actor__Changemapiconandcharactertype(REF Ref, eCharacterType eType, unsigned char bForceDead);
void Zhm3Actor__Removefrommap(REF Ref);
float Zhm3Actor__Gethitpoints(REF Ref);
float Zhm3Actor__Takedamage(REF Ref, float hp);
void Zhm3Actor__Setleavebloodtrail(REF Ref, unsigned char b);
void Zhm3Actor__Setvisionrangesandfovs(REF Ref, float relaxedrange, float relaxedfov, float alertrange, float alertfov);
void Zhm3Actor__Setvisionrangeandfov(REF Ref, float range, float fov);
void Zhm3Actor__Setmood(REF Ref, eMood mood, float weight);
float Zhm3Actor__Gettension(REF Ref);
void Zhm3Actor__Settension(REF Ref, eInterestlevel l);
void Zhm3Actor__Increasetension(REF Ref, eInterestlevel l, float t);
void Zhm3Actor__Releasetension(REF Ref, eInterestlevel l);
eNeed Zhm3Actor__Getmaxneed(REF Ref, float min);
void Zhm3Actor__Setneed(REF Ref, eNeed need, float t);
void Zhm3Actor__Setneedtime(REF Ref, eNeed need, float t);
float Zhm3Actor__Getneed(REF Ref, eNeed need);
void Zhm3Actor__Lockubanim(REF Ref, unsigned char bLock);
void Zhm3Actor__Enableubholdanims(REF Ref);
void Zhm3Actor__Disableubholdanims(REF Ref);
unsigned char Zhm3Actor__Enableubholdanim(REF Ref);
unsigned char Zhm3Actor__Isubanimlocked(REF Ref);
int Zhm3Actor__Setscriptubanim(REF Ref, anim ubAnimvhIndex);
void Zhm3Actor__Resetscriptubanim(REF Ref);
int Zhm3Actor__Playscriptubanim(REF Ref, anim ubAnimvhIndex, unsigned char bMirror);
int Zhm3Actor__Playscriptubanimloop(REF Ref, anim ubAnimvhIndex, unsigned char bMirror);
int Zhm3Actor__Stopscriptubanimplay(REF Ref);
unsigned char Zhm3Actor__Hasrunningubanim(REF Ref);
void Zhm3Actor__Setweapontemplate(REF Ref, REF rWeapon);
REF Zhm3Actor__Getweapontemplate(REF Ref);
void Zhm3Actor__Setweapon(REF Ref, REF rWeapon);
void Zhm3Actor__Resetweapon(REF Ref);
REF Zhm3Actor__Getweapon(REF Ref);
void Zhm3Actor__Setammoinweapon(REF Ref, int nShots);
void Zhm3Actor__Pullweapon(REF Ref);
unsigned char Zhm3Actor__Ownsownweapon(REF Ref);
unsigned char Zhm3Actor__Isweapondrawn(REF Ref);
unsigned char Zhm3Actor__Currentweaponcanbeholstered(REF Ref);
unsigned char Zhm3Actor__Holsterweapon(REF Ref);
unsigned char Zhm3Actor__Isholdingitem(REF Ref);
unsigned char Zhm3Actor__Hasfreehand(REF Ref);
unsigned char Zhm3Actor__Islinkactionrunning(REF Ref);
void Zhm3Actor__Putiteminrightpocket(REF Ref, REF rItem);
void Zhm3Actor__Putiteminleftpocket(REF Ref, REF rItem);
unsigned char Zhm3Actor__Pullitemfromrightpocket(REF Ref, REF rItem);
unsigned char Zhm3Actor__Pullitemfromleftpocket(REF Ref, REF rItem);
void Zhm3Actor__Setisholdingshootableiteml(REF Ref, unsigned char b);
void Zhm3Actor__Setisholdingshootableitemr(REF Ref, unsigned char b);
void Zhm3Actor__Makeitemvisible(REF Ref, REF rItem);
void Zhm3Actor__Makeiteminvisible(REF Ref, REF rItem);
unsigned char Zhm3Actor__Makeactorvisible(REF Ref, REF rActor);
unsigned char Zhm3Actor__Makeactorinvisible(REF Ref, REF rActor);
void Zhm3Actor__Removedecal(REF Ref, int id);
int Zhm3Actor__Setvisibletypes(REF Ref, int lVisibleTypes);
int Zhm3Actor__Getvisibletypes(REF Ref);
void Zhm3Actor__Setseerblind(REF Ref, unsigned char b);
unsigned char Zhm3Actor__Disablevision(REF Ref, REF rActor);
unsigned char Zhm3Actor__Enablevision(REF Ref, REF rActor);
void Zhm3Actor__Disablepickupclothes(REF Ref, REF rActor);
void Zhm3Actor__Enablepickupclothes(REF Ref, REF rActor);
int Zhm3Actor__Getvisibleprojectileweapons(REF Ref, REF &array, int capacity, REF rInvalidWeapon);
unsigned char Zhm3Actor__Isitemedible(REF Ref, REF rItem);
unsigned char Zhm3Actor__Isitemdrinkable(REF Ref, REF rItem);
int Zhm3Actor__Getitemnumbitestotal(REF Ref, REF rItem);
int Zhm3Actor__Getitemnumbites(REF Ref, REF rItem);
int Zhm3Actor__Removeitembite(REF Ref, REF rItem);
void Zhm3Actor__Restoreitembites(REF Ref, REF rItem, int iNumBites);
int Zhm3Actor__Getiteminfectiontype(REF Ref, REF rItem);
void Zhm3Actor__Aimweaponatgeom(REF Ref, REF rGeom, float aimTime);
void Zhm3Actor__Aimweaponatpos(REF Ref, v3 vPos, float aimTime);
void Zhm3Actor__Fireweapon(REF Ref, unsigned char aim, float precision, unsigned char bWantSoundEvents);
void Zhm3Actor__Playfireweaponsound(REF Ref, REF rWeapon);
void Zhm3Actor__M12_Albinofireweapon(REF Ref, unsigned char aim, float precision, unsigned char bWantSoundEvents);
unsigned char Zhm3Actor__Triggerweaponpush(REF Ref, REF rWeapon);
unsigned char Zhm3Actor__Isaiminposition(REF Ref);
unsigned char Zhm3Actor__Isaimingattarget(REF Ref, REF rTarget, float precision, REF &rColiRef, v3 &vColiPos);
unsigned char Zhm3Actor__Reloadweapon(REF Ref, unsigned char forceReload);
int Zhm3Actor__Numberofshotsleft(REF Ref);
unsigned char Zhm3Actor__Isbodyknownandunchanged(REF Ref, REF rBody);
void Zhm3Actor__Registerdeadbody(REF Ref, REF rBody);
unsigned char Zhm3Actor__Isobjectvisible(REF Ref, REF rObj);
unsigned char Zhm3Actor__Objectisinfront(REF Ref, REF rObj);
float Zhm3Actor__Chkcolibeforeactor(REF Ref, float fDist, float fLength, v3 &colipoint);
REF Zhm3Actor__Isitemininventory(REF Ref, const char *sTemplateName);
unsigned char Zhm3Actor__Additemtoinventory(REF Ref, REF rItem);
unsigned char Zhm3Actor__Removeitemfrominventory(REF Ref, REF rItem);
void Zhm3Actor__Dumpinventorytoground(REF Ref);
REF Zhm3Actor__Undress(REF Ref);
unsigned char Zhm3Actor__Dress(REF Ref, REF rBundle);
void Zhm3Actor__Dialoglisten(REF Ref);
void Zhm3Actor__Dialogtalk(REF Ref);
void Zhm3Actor__Throwknifeatref(REF Ref, REF rKnife, REF rTarget);
unsigned char Zhm3Actor__Findsitdowngeom(REF Ref, v3 &vPos, v3 &vDir, int &iIsBarChair, int iSitDirection, REF rGeom);
int Zhm3Actor__Sitdown(REF Ref, anim avhIndexSitdown, unsigned char bMirror);
int Zhm3Actor__Sitdowninstant(REF Ref, anim avhIndexSitdown, unsigned char bMirror);
unsigned char Zhm3Actor__Movechairifapplicable(REF Ref, anim avhIndex, unsigned char bReset);
void Zhm3Actor__Movechair(REF Ref, anim avhIndex, unsigned char bReset);
void Zhm3Actor__Situp(REF Ref);
unsigned char Zhm3Actor__Findliedowngeom(REF Ref, v3 &vPos, v3 &vDir, unsigned char bFromLeft);
int Zhm3Actor__Liedown(REF Ref, unsigned char bFromLeft);
REF Zhm3Actor__Findlightswitch(REF Ref);
void Zhm3Actor__Togglelightswitch(REF Ref, REF rSwitch, unsigned char bOn);
unsigned char Zhm3Actor__Getlightswitchstate(REF Ref, REF rSwitch);
int Zhm3Actor__Getbodyposition(REF Ref);
void Zhm3Actor__Setbodyposition(REF Ref, int iBodyPosition);
void Zhm3Actor__Setbodypositionunknown(REF Ref);
void Zhm3Actor__Setbodypositionnormal(REF Ref);
void Zhm3Actor__Sethmescort(REF Ref, REF rEscort);
REF Zhm3Actor__Gethmescort(REF Ref);
void Zhm3Actor__Playsound(REF Ref, eAudioEvent eEvent);
unsigned char Zhm3Actor__Isweaponallowed(REF Ref, REF rWeaponTemplate);
unsigned char Zhm3Actor__Isweaponfoundathitman(REF Ref);
REF Zhm3Actor__Transferhitmanweaponstoactor(REF Ref);
unsigned char Zhm3Actor__Isonback(REF Ref);
void Zhm3Actor__Setneardeath(REF Ref, unsigned char bOnOff);
void Zhm3Actor__Dropbloodstain(REF Ref);
void Zhm3Actor__Activatebloodspurt(REF Ref, int iBoneId, v3 &vSpurtDir);
void Zhm3Actor__Wantbloodstain(REF Ref, unsigned char bWantIt);
void Zhm3Actor__Setwantbloodonhit(REF Ref, unsigned char bWantIt);
unsigned char Zhm3Actor__Isactor(REF Ref, REF rObj);
unsigned char Zhm3Actor__Ishitmandraggingactor(REF Ref, REF rObj);
unsigned char Zhm3Actor__Iswearingclothes(REF Ref, REF rObj);
REF Zhm3Actor__Getoriginalsuit(REF Ref, REF rActor);
unsigned char Zhm3Actor__Getflankingpos(REF Ref, REF rTarget, eDirection dir, v3 &pos);
unsigned char Zhm3Actor__Getbodycheckposdir(REF Ref, REF rActor, v3 &pos, v3 &dir);
void Zhm3Actor__Getposonpath(REF Ref, REF rActor, float fDist, v3 &pos);
void Zhm3Actor__Blowhitmandisguise(REF Ref);
void Zhm3Actor__Generateaudioevent(REF Ref, eAudioEvent AudioEvent);
void Zhm3Actor__Playactorspeech(REF Ref, eAudioType type, eAudioEvent ev);
int Zhm3Actor__Playresourceasspeech(REF Ref, int lResource);
int Zhm3Actor__Playlocaleresourceasspeech(REF Ref, const char *sLocaleId);
int Zhm3Actor__Getlocalesoundresource(REF Ref, const char *sLocaleId);
int Zhm3Actor__Playrandomlocaleresourceasspeech(REF Ref, const char *sLocaleId);
unsigned char Zhm3Actor__Isspeechplaying(REF Ref);
void Zhm3Actor__Stopspeech(REF Ref);
void Zhm3Actor__Bite(REF Ref, anim avhIndex, v3 pos, v3 dir, float frame, float damage);
void Zhm3Actor__Punch(REF Ref);
void Zhm3Actor__Stungunattack(REF Ref);
void Zhm3Actor__Activaterigidbody(REF Ref);
void Zhm3Actor__Userigidbodyonpush(REF Ref, unsigned char bOnOff);
void Zhm3Actor__Useubragdoll(REF Ref, unsigned char bOnOff);
void Zhm3Actor__Dragbody(REF Ref, REF rBody);
unsigned char Zhm3Actor__Actorbeingpushed(REF Ref);
unsigned char Zhm3Actor__Isactorbeingkilled(REF Ref, REF rActor);
void Zhm3Actor__Changeintobodybag(REF Ref, REF rBody);
unsigned char Zhm3Actor__Isbodybag(REF Ref, REF rBody);
unsigned char Zhm3Actor__Maybebodybagged(REF Ref, REF rBody);
void Zhm3Actor__Setmaybebodybagged(REF Ref, unsigned char bOnOff);
void Zhm3Actor__Setignorehelprequests(REF Ref, unsigned char bOnOff);
void Zhm3Actor__Setissearching(REF Ref, unsigned char bOnOff);
void Zhm3Actor__Disabledrag(REF Ref, REF rBody);
int Zhm3Actor__Getnumberofavailableragdolls(REF Ref);
void Zhm3Actor__Setactorspecies(REF Ref, int i);
void Zhm3Actor__Sendeventtoactorswithinbox(REF Ref, ZSC_EVENT rEvent, REF rBox);
int Zhm3Actor__Playanimwithcamerabone(REF Ref, anim avhIndex);
REF Zhm3Actor__Findclosestcharactertype(REF Ref, int charMask, v3 vDir, float maxDistance);
void Zhm3Actor__Disableragdollanddieanim(REF Ref);
void Zhm3Actor__Dummy(REF Ref);
void Zhm3Actor__Repairutilbox(REF Ref, REF rUtilBox);
void Zhm3Actor__Terminatecurrentlnkaction(REF Ref);
int Zhm3Actor__Getsecuritydeviceloopingsound(REF Ref, REF rSecurityDevice);
int Zhm3Actor__Getsecuritydeviceweaponfoundsound(REF Ref, REF rSecurityDevice);
void Zhm3Actor__Activateragdollnextframe(REF Ref);
unsigned char Zhm3Actor__Activateragdoll(REF Ref);
void Zhm3Actor__Hitragdoll(REF Ref, v3 position, v3 direction, float fForce);
unsigned char Zhm3Actor__Ishitmanvisible(REF Ref);
void Zhm3Actor__Setignoredisguise(REF Ref, unsigned char bValue);
unsigned char Zhm3Actor__Isignoredisguise(REF Ref);
unsigned char Zhm3Actor__Canplayanimpf(REF Ref, anim avhIndex, int mode);
void Zhm3Actor__Setposdiractor(REF Ref, v3 &pos, v3 &dir);
float Zhm3Actor__Calculatestopdistancetoavoidobstacle(REF Ref);
void Zhm3Actor__Setinterruptable(REF Ref, unsigned char v);
void Zhm3Actor__Positionlock(REF Ref);
void Zhm3Actor__Positionunlock(REF Ref);
unsigned char Zhm3Actor__Isanimubanim(REF Ref, anim AnimvhIndex);
float Zhm3Actor__Getangletoactor2(REF Ref, REF rActor1, REF rActor2);
void Zhm3Actor__Addmouthemitter(REF Ref, REF rEmitter);
void Zhm3Actor__Removemouthemitter(REF Ref, REF rEmitter);
void Zhm3Actor__Onpickupitem(REF Ref, REF rItem);
unsigned char Zhm3Actor__Isenteringorleavingelevator(REF Ref);
unsigned char Zhm3Actor__Isinorusingelevator(REF Ref);
unsigned char Zhm3Actor__Isinoutsidelocation(REF Ref);
REF Zhm3Actor__Isinelevator(REF Ref);
REF Zhm3Actor__Getelevatorhatchgeom(REF Ref);
void Zhm3Actor__Broadcasttoothersinelevator(REF Ref, REF rElevator, ZSC_EVENT r);
unsigned char Zhm3Actor__Isaccidentkilled(REF Ref);
unsigned char Zhm3Actor__Ispointinsideelevatorarea(REF Ref, v3 vPos);
void Zhm3Actor__Setsuspectedsuit(REF Ref, REF rSuit);
unsigned char Zhm3Actor__Ishitmanhidingbehindnextdoor(REF Ref, REF &rDoor, v3 &vDoorCorner);
void Zhm3Actor__Idlelookat(REF Ref, REF rLookAt);
void Zhm3Actor__Setdisableragdollforshots(REF Ref, unsigned char bDisable);
void Zactor__Setscriptpaused(REF Ref, unsigned char b);
void Zactor__Setmoveset(REF Ref, eMoveSet number, int moveState);
void Zactor__Stopmovementatdistance(REF Ref, float fDist);
void Zactor__Setmovespeedmultiplier(REF Ref, float speed);
float Zactor__Getactorspeed(REF Ref, REF rActor);
void Zactor__Dontstop(REF Ref, unsigned char b);
int Zactor__Movetoposq(REF Ref, v3 pos, float speed, eMoveSet moveSetID, int moveState);
int Zactor__Movetolocationq(REF Ref, REF refLocation, float speed, eMoveSet moveSetID, int moveState);
void Zactor__Stoppath(REF Ref);
void Zactor__Setstopdistance(REF Ref, float d);
void Zactor__Setpathnotify(REF Ref, float d);
void Zactor__Setupdateposition(REF Ref, unsigned char b);
void Zactor__Lockmovement(REF Ref);
void Zactor__Unlockmovement(REF Ref);
void Zactor__Clearreservation(REF Ref);
void Zactor__Ignorereservations(REF Ref);
void Zactor__Usereservations(REF Ref);
unsigned char Zactor__Isragdollactive(REF Ref, REF rActor);
unsigned char Zactor__Isdead(REF Ref);
unsigned char Zactor__Isunconscious(REF Ref);
unsigned char Zactor__Isawake(REF Ref);
int Zactor__Getactorstate(REF Ref);
void Zactor__Setawake(REF Ref);
void Zactor__Setunconscious(REF Ref);
void Zactor__Setsleeping(REF Ref);
void Zactor__Setdead(REF Ref);
void Zactor__Lookat(REF Ref, REF refObject);
REF Zactor__Getlookat(REF Ref);
void Zactor__Enablelookat(REF Ref, unsigned char bValue);
unsigned char Zactor__Islookatenabled(REF Ref);
void Zactor__Setactorposdir(REF Ref, v3 pos, v3 dir);
void Zactor__Copytoref(REF Ref, REF rTarget);
void Zactor__Setvisfov(REF Ref, float fFOV);
unsigned char Zactor__Isonstairs(REF Ref);
void Zactor__Setshootintoground(REF Ref, unsigned char bOnOff);
void Zactor__Setshootintogroundinfullbody(REF Ref, unsigned char bOnOff);
float Zactor__Getboidspeed(REF Ref);
void Zactor__Inactivateboid(REF Ref);
void Zactor__Placeactorinmovinggroup(REF Ref, REF rGroup, REF rPosGeom);
void Zactor__Removeactorfrommovinggroup(REF Ref, REF rGroup);
int Zactor__Getnumoftransitions(REF Ref, eMoveSet iSetNr);
void Zactor__Setnumoftransitions(REF Ref, eMoveSet iSetNr, int nNum);
void Zactor__Setfootwearmaterial(REF Ref, int material);
void Zactor__Setmovepoolweight(REF Ref, float fWeight);
void Zactor__Sethandtarget(REF Ref, int iHand, REF rTarget, float weight);
int Zactor__Getvariant(REF Ref);
void Zactor__Setvariant(REF Ref, int iID);
void Zactor__Addtoforcedrawoffscreenlist(REF Ref);
void Zactor__Removefromforcedrawoffscreenlist(REF Ref);
void Zactor__Turnactor(REF Ref, float degrees);
void Zactor__Setcanopendoors(REF Ref, unsigned char value);
void Hm3Gui__Displayinfo(const char *text);
void Hm3Gui__Displaypipinfo(const char *text);
void Hm3Gui__Displaywarning(const char *text);
void Hm3Gui__Displaypipwarning(const char *text);
void Hm3Gui__Displayhint(const char *text);
void Hm3Gui__Displaysubtitle(const char *text);
void Hm3Gui__Displaysubtitletimed(const char *text, float fTime);
void Silevelcontrol__Missioncompleted();
void Silevelcontrol__Missionfailed(const char *pText);
void Silevelcontrol__Characterkilled(REF rActor);
void Silevelcontrol__Characterharmed(REF rActor);
void Silevelcontrol__Completeobjective(int id);
void Silevelcontrol__Completeobjectivenotickoffmark(int id);
void Silevelcontrol__Uncompleteobjective(int id);
void Silevelcontrol__Hideobjective(int id);
void Silevelcontrol__Unhideobjective(int id);
unsigned char Silevelcontrol__Isobjectivecompleted(int id);
void Silevelcontrol__Changeobjectivetext(int id, const char *pText);
void Silevelcontrol__Clearchangedobjectivetext(int id);
void Silevelcontrol__Changeobjectivepath(int id, const char *pText);
void Silevelcontrol__Clearchangedobjectivepath(int id);
REF Silevelcontrol__Getlevelcontrol();
REF Silevelcontrol__Gethitman();
unsigned char Silevelcontrol__Ishitmanrecognizable();
void Silevelcontrol__Killhitman();
int Silevelcontrol__Getnotoriety();
REF Silevelcontrol__Getcoverlist();
void Silevelcontrol__Start_Actorinvestigatehitman(REF rActor);
void Silevelcontrol__End_Actorinvestigatehitman(REF rActor);
sDifficultySettings Silevelcontrol__Getdifficultysettings();
int Silevelcontrol__Getdifficulty();
unsigned char Silevelcontrol__Ishitmantrespassing();
unsigned char Silevelcontrol__Ishitmaninoutsidelocation();
unsigned char Silevelcontrol__Iscontainerallowedhere(REF rItem);
REF Silevelcontrol__Gethumanshieldtarget();
REF Silevelcontrol__Gethitmanhidecloset();
REF Silevelcontrol__Getcurrentvictim();
unsigned char Silevelcontrol__Ishitmanincloset(REF rCloset);
void Silevelcontrol__Killhitmanincloset();
REF Silevelcontrol__Getdoorpickedbyhm();
unsigned char Silevelcontrol__Ishitmanlockpicking();
unsigned char Silevelcontrol__Ishitmanloookingthroughkeyhole();
unsigned char Silevelcontrol__Ishitmanthrowingstuff();
void Silevelcontrol__Subscribehitmanchangeclothes(REF rSubscriber);
REF Silevelcontrol__Getcurrenthitmansuit();
unsigned char Silevelcontrol__Ishitmanwearinghitmansuit();
REF Silevelcontrol__Getcurrenthitmanlefthanditem();
REF Silevelcontrol__Getcurrenthitmanweapontemplate();
REF Silevelcontrol__Getactorfriskinghm();
void Silevelcontrol__Setactorfriskinghm(REF rActor);
eFriskOp Silevelcontrol__Getfriskoperation();
void Silevelcontrol__Setfriskoperation(eFriskOp fOp);
int Silevelcontrol__Getcurrentzone();
int Silevelcontrol__Starteventcamera(REF rTarget, eEventCameraType type, REF rExtraGeom, eEventCameraPosition ePosition);
int Silevelcontrol__Starteventcameralookatgeom(REF rTarget, REF rPos, eEventCameraPosition ePosition);
int Silevelcontrol__Starteventcamerawithcameraboneanim(REF rTarget, int PlayAnimId, int iPosition);
void Silevelcontrol__Endeventcamera(int id);
REF Silevelcontrol__Getguardsfriskbox(REF rActor);
unsigned char Silevelcontrol__Hashmweaponinhand();
void Silevelcontrol__Incfriskfails();
void Silevelcontrol__Incheadshots();
void Silevelcontrol__Inctargetspoisoned();
void Silevelcontrol__Incsedates();
void Silevelcontrol__Incimpersonations();
void Silevelcontrol__Incpusheddeath();
void Silevelcontrol__Inctargetssniped();
void Silevelcontrol__Incbodiesfound(REF rActor);
void Silevelcontrol__Incsedatedbodiesfound();
void Silevelcontrol__Incbloodtrailsfound();
void Silevelcontrol__Incclosecombatkill();
void Silevelcontrol__Incaccidentkill(REF rActor);
void Silevelcontrol__Incaccidentkillignoredamage(REF rActor);
void Silevelcontrol__Setchangeclothesallowed(unsigned char bValue);
void Silevelcontrol__Caughtontape();
void Silevelcontrol__Tapestolen();
void Silevelcontrol__Weaponused(REF rWeapon, REF rVictim);
void Silevelcontrol__Settargetnum(REF rTarget, int iTargetNum);
REF Silevelcontrol__Gethminventoryitem(const char *sTemplateName);
unsigned char Silevelcontrol__Isitemtemplateinhminventory(REF itemTemplate);
unsigned char Silevelcontrol__Isiteminhminventory(REF item);
void Silevelcontrol__Copyhmtoref(REF rPos);
void Silevelcontrol__Audioaddpauseobject(REF rSource);
int Silevelcontrol__Starteventmusic(int SoundDefEntry);
REF Silevelcontrol__Createsecuritydevicefromtemplate();
REF Silevelcontrol__Getsuitcaseinhitmanshand();
unsigned char Silevelcontrol__Isdooropen(REF rDoor);
unsigned char Silevelcontrol__Isdoorlocked(REF rDoor);
void Silevelcontrol__Getclosestposter(REF rActor, REF &rPoster, v3 &pos);
void Silevelcontrol__Getreachablehitmanpfpos(v3 &pos);
unsigned char Silevelcontrol__Getclosestexitposforclimbinghitman(v3 checkPos, v3 &exitPos);
unsigned char Silevelcontrol__Ishitmaninreachableposition();
unsigned char Silevelcontrol__Ishitmaninsidepathfinder();
void Silevelcontrol__Forcecloselasthitmandoor();
REF Silevelcontrol__Ishitmaninelevator();
unsigned char Silevelcontrol__Ishitmantopofelevator();
void Silevelcontrol__Showonmap(REF rObj, unsigned char bShow);
unsigned char Silevelcontrol__Isactorinwaterbox(REF rActor);
void Silevelcontrol__Remove_Existing_Eventcam();
unsigned char Pathfollower__Ispathfollowervalid(REF Ref);
int Pathfollower__Numwaypointlists(REF Ref);
void Pathfollower__Setwaypointindex(REF Ref, int index);
void Pathfollower__Useclosestonstart(REF Ref, unsigned char b);
REF Pathfollower__Getnextwaypoint(REF Ref);
void Pathfollower__Setwaypointlist(REF Ref, int indx);
REF Pathfollower__Getcurrentwaypointlist(REF Ref);
void Pathfollower__Setexternalwaypointlist(REF Ref, REF rList);
void Pathfollower__Setpathtype(REF Ref, eScriptPathType type);
eScriptPathType Pathfollower__Getpathtype(REF Ref);
unsigned char Pathfollower__Getusewalk(REF Ref);
unsigned char Pathfollower__Getplayanimswhilewalking(REF Ref);
REF Hm3Weapon__Getweapontemplate(REF rWeapon);
eWeaponType Hm3Weapon__Getweapontype(REF rWeaponTemplate);
float Hm3Weapon__Gettimebetweenshots(REF rWeaponTemplate);
int Hm3Weapon__Getweaponoperations(REF rWeaponTemplate);
unsigned char Hm3Weapon__Weaponfiresprojectiles(REF rWeapon);
int Hm3Weapon__Getprojectilesinmagazine(REF rWeapon);
unsigned char Hm3Weapon__Emptyweapon(REF rWeapon);
unsigned char Hm3Weapon__Setprojectilesinmagazine(REF rWeapon, char iNumBullets, unsigned char bBulletInChamber);
unsigned char Hm3Weapon__Weaponissmall(REF rWeapon);
unsigned char Hm3Weapon__Issniper(REF rWeapon);
unsigned char Hm3Weapon__Isdetectable(REF rItemContainer);
void Coverlist__Releasecover(REF Ref, sCover &cover);
sCover Coverlist__Checkcoverfrompos(REF Ref, REF rMe, v3 threatPos, float fMaxDistance, eDirection eDir);
sCover Coverlist__Getbestcoverfrompos(REF Ref, REF rMe, v3 threatPos, float fMaxDistance, eDirection eDir);
sCover Coverlist__Getbestcover(REF Ref, REF rMe, REF rThreat, float fMaxDistance, eDirection eDir);
int Coverlist__Getcoverindexesaroundpos(REF Ref, v3 pos, float fMaxDistance, int maxIndexes, int &array);
sCover Coverlist__Getpisscover(REF Ref, REF rMe, float fMaxDistance);
void Coverlist__Getpissposdir(REF Ref, REF rMe, sCover &cover);
void Coverlist__Getcoverposdir(REF Ref, sCover &cover);
void Coverlist__Getcoverposdir_Pos(REF Ref, sCover &cover, v3 pos);
v3 Coverlist__Getcoverposition(REF Ref, int indx, REF rOwner, v3 pos);
void Coverlist__Getshootposdir(REF Ref, sCover &cover, unsigned char bDefensive);
void Coverlist__Getshootposdir_Pos(REF Ref, sCover &cover, v3 pos, unsigned char bDefensive);
v3 Coverlist__Getintermediateposition(REF Ref, sCover cover, v3 myPos, v3 targetPos, float stepLength);
void Actorcommunication__Registerradiouser(REF rUser, int channel);
void Actorcommunication__Sendradiomessage(REF rSender, int channel, ZSC_EVENT r);
void Actorcommunication__Sendradiomessagetoclosestn(REF rSender, int channel, int n, ZSC_EVENT r);
void Actorcommunication__Sendradiomessagetoneedeforce(REF rSender, int channel, float force, ZSC_EVENT r);
void Actorcommunication__Sendrangedmessage(REF rSender, float range, ZSC_EVENT r);
void Actorcommunication__Sendglobalevent(REF rSender, ZSC_EVENT r);
void Actorcommunication__Sendeventtoactorsinbox(REF rBox, ZSC_EVENT r);
void Actorcommunication__Sendeventtoactorsinbox2(REF rBox, ZSC_EVENT r);
eAttackStyle Fightcontroller__Attackingtarget(REF rAttacker, int channel, REF rTarget);
void Fightcontroller__Requestcoverfire(REF rActor, REF rTarget);
void Fightcontroller__Huntingtarget(REF rAttacker, int channel, REF rTarget);
void Fightcontroller__Standby(REF rAttacker, int channel, REF rTarget);
void Fightcontroller__Updatetargetinfo(REF rAttacker, REF rTarget, REF rDress);
void Fightcontroller__Signoff(REF rAttacker);
REF Fightcontroller__Querytarget(REF rAttacker, int channel);
REF Fightcontroller__Querytargetclose(REF rAttacker);
unsigned char Fightcontroller__Queryshouldattack(REF rAttacker, REF rTarget);
unsigned char Fightcontroller__Iscombathappening();
void Fightcontroller__Requestnewposition(REF rAttacker);
void Guardquartercontroller__Initializeweaponstorage(REF Ref, REF rWeaponTemplate);
void Guardquartercontroller__Registeractor(REF Ref, REF rActor);
void Guardquartercontroller__Delegatetask(REF Ref, sGQCTask task);
void Guardquartercontroller__Taskdone(REF Ref, REF rGuard);
void Guardquartercontroller__Accepttask(REF Ref, sGQCTask task);
void Guardquartercontroller__Actornotavailable(REF Ref, REF rGuard);
REF Guardquartercontroller__Getclosestbodybagbox(REF Ref, REF rActor);
void Guardquartercontroller__Decreasebodybagboxcapacity(REF Ref, REF rBox);
unsigned char Guardquartercontroller__Canaddweapontostorage(REF Ref, REF rWeapon);
void Guardquartercontroller__Placeweaponinstorage(REF Ref, REF rWeapon);
void Guardquartercontroller__Removeweaponfromstorage(REF Ref, REF rWeapon);
void Guardquartercontroller__Getstorageposdirref(REF Ref, v3 &pos, v3 &dir, REF &rBox);
unsigned char Guardquartercontroller__Isweaponinstorage(REF Ref, REF rWeaponTemplate);
REF Guardquartercontroller__Getweaponreffromstorage(REF Ref, REF rWeaponTemplate);
void Dialog__Startdialog(REF rActor1, REF rActor2, const char *szPrefix, const char *szActor1, const char *szActor2);
void Dialog__Startonelinerdialog(REF rActor1, REF rActor2, const char *szPrefix);
void Dialog__Startonelinerdialognoturn(REF rActor1, REF rActor2, const char *szPrefix);
void Dialog__Pushdialogcamera(REF rActor1, REF rActor2);
void Dialog__Popdialogcamera();
void Dialog__Startdialogex(REF rActor1, REF rActor2, const char *szPrefix, const char *szActor1, const char *szActor2, int start, unsigned char bTurnA, unsigned char bTurnB, unsigned char bPlayActorAnimA, unsigned char bPlayActorAnimB);
unsigned char Dialog__Isplaying();
void Dialog__Setnotifytarget(REF rTarget, ZSC_EVENT msgMessage);
void Dialog__Stopdialog();
unsigned char Dialog__Actorplaynextdialog(REF rActor, const char *sPrefix, int iNumber, const char *sPostfix);
void Dialog__Setdialogskipable(unsigned char bValue);
void Dialog__Sethmposbeforedialog(v3 Pos);
void Zusepoint__Lock(REF Ref);
void Zusepoint__Unlock(REF Ref);
void Zusepoint__Changeprobability(REF Ref, float fProb);
void Zusepoint__Relocate(REF Ref);
unsigned char Zusepoint__Islocked(REF Ref);
v3 Zgeom__Getsize(REF Ref);
void Zgeom__Setposition(REF Ref, float x, float y, float z);
v3 Zgeom__Getposition(REF Ref);
void Zgeom__Getlocalpoint(REF Ref, v3 &pos);
void Zgeom__Getposdir(REF Ref, v3 &pos, v3 &dir);
void Zgeom__Setposdir(REF Ref, v3 &pos, v3 &dir);
unsigned char Zgeom__Getclosestposdirinbox(REF Ref, REF rCage, REF rObj, float dist, v3 &boxPos, v3 &boxDir);
float Zgeom__Getdistancetoobject(REF Ref, REF rObject);
float Zgeom__Getdistancetopos(REF Ref, v3 pos);
unsigned char Zgeom__Hascontroller(REF Ref, const char *name);
REF Zgeom__Getcontroller(REF Ref, const char *name);
float Zgeom__Getangletoobject(REF Ref, REF rObj);
float Zgeom__Getangletodir(REF Ref, v3 dir);
float Zgeom__Getangletogeomdir(REF Ref, REF rObj);
void Zgeom__Copyobjectposdir(REF Ref, REF rSource);
void Zgeom__Copyobjectpos(REF Ref, REF rSource);
void Zgeom__Copyobjectdir(REF Ref, REF rSource);
v3 Zgeom__Getobjectrelpos(REF Ref, float x, float y, float z);
unsigned char Zgeom__Checkworldpointinside(REF Ref, v3 p);
unsigned char Zgeom__Isinview(REF Ref);
void Zgeom__Printname(REF Ref);
float Zgeom__Getdistancetoitem(REF Ref, REF rItem);
void Zgeom__Makeinactive(REF Ref);
void Zgeom__Makeactive(REF Ref);
void Zgeom__Hide(REF Ref, unsigned char bValue);
REF Zgeom__Getcurrentroom(REF Ref);
int Zgeom__Numberofexitsfromgeomscurrentroom(REF Ref, REF rGeom);
void Zhm3Boid__Die(REF Ref);
float Zhm3Boid__Getdistancefrombonetoobject(REF Ref, int bone, REF rObj);
v3 Zhm3Boid__Getfacing(REF Ref);
void Zhm3Boid__Disableboid(REF Ref);
void Zhm3Boid__Shootintoground(REF Ref);
void Zhm3Boid__Disableallbehaviors(REF Ref);
void Zhm3Boid__Updatelocalspace(REF Ref, unsigned char bOnOff);
void Zhm3Boid__Setminmaxspeed(REF Ref, float minSpeed, float maxSpeed);
void Zhm3Boid__Resetspeed(REF Ref);
void Zhm3Boid__Setminmaxforce(REF Ref, float minForce, float maxForce);
void Zhm3Boid__Setvisionrangeandangle(REF Ref, float range, float angle);
void Zhm3Boid__Applyconstantforce(REF Ref, float x, float y, float z, unsigned char onOff);
void Zhm3Boid__Enablebanking(REF Ref, unsigned char bOnOff);
void Zhm3Boid__Setforceconstraint(REF Ref, float x, float y, float z);
void Zhm3Boid__Enableseparation(REF Ref, float separationDist, int priority);
void Zhm3Boid__Enablecohesion(REF Ref, int priority);
void Zhm3Boid__Enableallignment(REF Ref, int priority);
void Zhm3Boid__Enableflee(REF Ref, REF rFlee, float threshold, int priority);
void Zhm3Boid__Enablefall(REF Ref, float x, float y, float z, int priority);
void Zhm3Boid__Enablestayinbox(REF Ref, REF rBox, int priority);
void Zhm3Boid__Enablestayinspherepos(REF Ref, v3 p, float radius, int priority);
void Zhm3Boid__Enablestayinsphere(REF Ref, REF Sphere, float radius, int priority);
void Zhm3Boid__Enablefollowwaypoints(REF Ref, REF rWpList, float swDist, int mode, int priority);
void Zhm3Boid__Enablewander2D(REF Ref, float dtheta, float radius, float OffsetX, float OffsetZ, int priority);
void Zhm3Boid__Enableseekref(REF Ref, REF rTarget, int priority);
void Zhm3Boid__Enableseekpos(REF Ref, v3 p, int priority);
void Zhm3Boid__Enablefallbehavior(REF Ref, float x, float y, float z, int priority);
void Zhm3Boid__Setdragtarget(REF Ref, REF rTarget, int boneNr, v3 pos);
void Zhm3Boid__Releasedragtarget(REF Ref, unsigned char bDisable);
void Zhm3Boid__Setpos(REF Ref, float x, float y, float z);
void Zhm3Boid__Setglobalbonescale(REF Ref, float fScale);
void Friskbox__Addguardtofriskbox(REF Ref, REF rGuard);
void Friskbox__Removeguardfromfriskbox(REF Ref, REF rGuard);
void Friskbox__Setenabled(REF Ref, unsigned char bValue);
unsigned char Friskbox__Isenabled(REF Ref);
unsigned char Friskbox__Playfriskokanimmirrored(REF Ref, REF rFriskGuard);
void Friskbox__Addsuitcase(REF Ref, REF rSuitcase);
void Friskbox__Removesuitcase(REF Ref, REF rSuitcase);
unsigned char Friskbox__Ishitmancarryingconfsuitcase(REF Ref);
void Friskbox__Setsuitcaseplaced(REF Ref, REF rSuitcase);
unsigned char Friskbox__Issurrendweaponenabled(REF Ref);
unsigned char Friskbox__Canpickupweaponsitems(REF Ref);
void Friskbox__Sethitmanssuitcasechecked(REF Ref, unsigned char b);
void Osd__Addinfo(const char *StringName, const char *Append);
void Osd__Addtickoffmark();
REF Zhm3Securitycamera__Getfusebox(REF rthis);
int Zhm3Securitycamera__Getradiochannel(REF rthis);
v3 Zhm3Securitycamera__Getfootpoint(REF rthis);
void Poscontroller__Addactor(REF Ref, REF rActor);
void Poscontroller__Removeactor(REF Ref, REF rActor);
v3 Poscontroller__Getposition(REF Ref, REF rActor);
unsigned char M04Levelcontrol__Isglobeopen();
unsigned char M04Levelcontrol__Didhmtalktoagent();
unsigned char M04Levelcontrol__Ishmashitman();
unsigned char M04Levelcontrol__Ishmasbodyguard();
unsigned char M04Levelcontrol__Ishmaspatient();
unsigned char M04Levelcontrol__Ishmasguard();
unsigned char M04Levelcontrol__Ishmaswarden();
unsigned char M04Levelcontrol__Ishmastherapist();
void M11Levelcontrol__Additemforcolicheck(REF rItem, REF rActor, float fLength);
void M11Levelcontrol__Removeitemforcolicheck(REF rItem);
void M11Levelcontrol__Activatecoliforactor(REF rActor);
void M11Levelcontrol__Deactivatecoliforactor(REF rActor);
void M11Levelcontrol__Setarranger(REF rActor);
void M11Levelcontrol__Setangel(REF rActor);
void M11Levelcontrol__Usecomputer(REF rComputer, unsigned char bPlayFullAnim);
void M11Levelcontrol__Throwknife(REF rKnife);
void M11Levelcontrol__Operateprojector(REF rSwitch);
void M11Levelcontrol__Startprojector(unsigned char bStartProjector);
void M11Levelcontrol__Removefromwaterbox(REF rActor);
float M11Levelcontrol__Karoketimeplayed();
void M11Levelcontrol__Disablecrowdframeupdate(unsigned char bDisable);
void M12Levelcontrol__Sionhighnoon();
void M12Levelcontrol__Siafterhighnoon();
unsigned char M12Levelcontrol__Sihighnoonactive();
unsigned char M12Levelcontrol__Sihighnoonsilenced();
unsigned char M12Levelcontrol__Isweaponremotebomb(REF rWeapon);
void M12Levelcontrol__Displaybombhint();
void M12Levelcontrol__Moveobject(REF rItem, REF rFrom, REF rTo, float fLength, float fPause);
void M12Levelcontrol__Disablehitmancontrols(unsigned char bDisable);
void M12Levelcontrol__Hitmanfallforward();
unsigned char Holevelcontrol__Hideoutcheckitem(REF rItem);
unsigned char Holevelcontrol__Checkcustomweaponstate(REF rItem);
void Holevelcontrol__Showhappysubtitle(const char *pText, float fTime);
unsigned char Bloodtrail__Isbloodtrail(REF rObj);
REF Bloodtrail__Getnexttrailpoint(REF rCurrentPoint);
int Bloodtrail__Gettrailnumber(REF rCurrentPoint);
void Bloodtrail__Deactivatetrail(REF rTrailPoint);
REF Cigs__Getcig(REF Ref, REF &smoke);
void Cigs__Freecig(REF Ref, REF r);
REF Zlist__Getrndref(REF Ref);
int Zlist__Getcount(REF Ref);
REF Zlist__Getref(REF Ref, int iNr);
int Zlist__Getindex(REF Ref, REF rRef);
unsigned char Zlist__Contains(REF Ref, REF rRef);
void Zlist__Add(REF Ref, REF rGeom);
void Zlist__Remove(REF Ref, REF rGeom);
void Zlist__Clear(REF Ref);
void Zlist__Sendeventtolist(REF Ref, ZSC_EVENT ev);
void Addlinedecay(v3 p1, v3 p2, int icolor, float secsToLive);
void Addvectordecay(v3 p, v3 dir, float scale, int icolor, float secsToLive);
void Debugfunctions__Displayscriptline(REF rStart, REF rEnd, int color);
void Debugfunctions__Displayscriptlinefrompos(v3 vStartPos, v3 vEndPos, int color);
int Debugfunctions__Displaypermanentscriptline(REF rStart, REF rEnd, int color);
int Debugfunctions__Displaypermanentscriptlinefrompos(v3 vStartPos, v3 vEndPos, int color);
unsigned char Debugfunctions__Modifypermanentscriptline(int lineID, REF rStart, REF rEnd, int color);
int Debugfunctions__Addpermanentscripttext(REF rPos, int fYoffset, int color, const char *text, ...);
unsigned char Physics__Releasebone(int lRefToBreak, v3 vPos, float fRadius);
unsigned char Physics__Setvelocity(int lRefRigidBody, float fXdeg, float fYdeg, float fZdeg, v3 vVelocity);
int Item__Attachrhand(REF rActor, REF rItem);
int Item__Attachlhand(REF rActor, REF rItem);
int Item__Detachrhand(REF rActor, REF rItem);
int Item__Detachlhand(REF rActor, REF rItem);
void Item__Resetedibleitem(REF rItem, v3 rRebirthPosition);
REF Item__Getlhanditem(REF rActor);
REF Item__Getrhanditem(REF rActor);
void Item__Enablepickup(REF rItem, unsigned char bEnable);
int Item__Setowner(REF rActor, REF rItem);
int Item__Setownerparent(REF rOwner, REF rParent, REF rItem);
REF Item__Getparent(REF rItem);
REF Item__Getowner(REF rItem);
void Item__Setitemstate(REF rItem, int nState);
int Item__Getitemstate(REF rItem);
unsigned char Item__Isitemhidden(REF rItem);
unsigned char Item__Isitemactive(REF rItem);
REF Item__Sliprighthanditem(REF rActor);
REF Item__Sliprighthanditemnoevent(REF rActor);
REF Item__Sliplefthanditem(REF rActor);
REF Item__Sliplefthanditemnoevent(REF rActor);
unsigned char Item__Isitemcontainer(REF rItem);
void Item__Insertitemincontainer(REF rItem, REF rItemContainer);
void Item__Removeitemfromcontainer(REF rItem, REF rItemContainer);
REF Item__Putlhitemtopos(REF rActor, v3 pos);
REF Item__Putrhitemtopos(REF rActor, v3 pos);
unsigned char Item__Containweapons(REF rItemContainer);
unsigned char Item__Containmetallicweapons(REF rItemContainer);
unsigned char Item__Iscontainerisempty(REF rItemContainer);
void Item__Setvisibletonpcs(REF rItem, unsigned char bValue);
unsigned char Item__Iscontainercontainsitem(REF rItemContainer, REF rItem);
REF Item__Getitemincontainer(REF rItemContainer, const char *pTemplateName);
void Item__Clearfooddrinkinfection(REF rItem);
anim Item__Getanim(REF rItem, const char *animName);
int Item__Playanimsegment(REF rItem, anim avhIndex, int mode, float from, float to, float speed);
unsigned char Item__Useitemactivateanimation(REF rWeapon);
void Item__Setforceunpickablebyhm(REF rItem, unsigned char bValue);
unsigned char Item__Getforceunpickablebyhm(REF rItem);
void Item__Hideitem(REF rItem);
void Item__Showitem(REF rItem);
unsigned char Item__Isitemlarge(REF rItem);
unsigned char Item__Isitemcigarette(REF rItem);
unsigned char Item__Hastemplate(REF rTemplate, REF rItem);
unsigned char Item__Isitemontopofelevator(REF rItem);
void Item__Setscale(REF rItem, float fScale);
void Print(const char *str, ...);
void Error(const char *str, ...);
void Warning(const char *str, ...);
void Zscassert(unsigned char bCond);
float Engine__Random();
int Engine__Randomrange(int a, int b);
float Engine__Gettime();
REF Engine__Getsceneval(const char *name);
void Engine__Setsceneval(const char *name, REF rValue);
unsigned char Engine__Localeexists(const char *sString);
unsigned char Engine__Isvalidvector(v3 v);
void Scene__Setobjectposition(REF rObj, float x, float y, float z);
void Scene__Setobjectpositionv3(REF rObj, v3 pos);
v3 Scene__Getobjectposition(REF rObj);
int Scene__Getgeomsinsidebox(REF rBox, REF &GeomArray, int capacity, unsigned char bStatic, unsigned char bDynamic);
int Scene__Getactorsinbox(REF rBox, REF &ActorArray, int capacity);
unsigned char Scene__Isbox(REF rBox);
unsigned char Scene__Isposinsidebox(REF rBox, v3 pos);
v3 Scene__Getposinbox(REF rBox);
void Scene__Setscale(REF rBox, float x, float y, float z);
unsigned char Scene__Objecthascontroller(REF geom, const char *name);
REF Scene__Getcontrolleronobject(REF geom, const char *name);
float Scene__Getdistancebetweenobjects(REF object1, REF object2);
float Scene__Getdistbetweenobjectandpos(REF object1, v3 vPos);
float Scene__Getdistbetweenobjectandpos2D(REF object1, v3 vPos);
int Scene__Getnumofaccessdenies(REF rFriskBox, REF rFriskTarget);
void Scene__Makeinactive(REF rObj);
void Scene__Makeactive(REF rObj);
int Scene__Getdoorstatus(REF rDoor);
REF Scene__Getparent(REF rGeom);
unsigned char Scene__Isshattered(REF rShatterGroup);
unsigned char Scene__Isground(REF rGeom);
unsigned char Scene__Setnoiselevel(REF rRoom, int iNoiseLevel);
int Scene__Getnoiselevel(REF rRoom);
unsigned char Scene__Getisinoutsidelocation(REF rGeom);
int Audio__Playsound2D(int ResourceId);
int Audio__Playsound3D(int ResourceId, int lGeomRef);
int Audio__Playlocaleresource2D(const char *localeId);
int Audio__Getlocaleresource(const char *localeId);
void Audio__Setnotifytarget(REF rTarget, int lSourceRef);
float Audio__Getplayposition(int lSourceRef);
float Audio__Gettimeleft(int lSourceRef);
void Audio__Stopsound(int lSourceRef);
void Audio__Setvolume(int lSourceRef, float fVolume);
REF Audio__Getsndobjsoundobjectref(REF rSndObj);
void Audio__Setsoundobjectautodelete(REF rSoundObjectRef, unsigned char bAutoDelete);
void Math__Vset(v3 &v, float x, float y, float z);
void Math__Vcpy(v3 &dest, v3 src);
void Math__Vscalar(v3 &vRes, v3 v1, float scale);
void Math__Vaddscalar(v3 &vRes, v3 v1, v3 v2, float scale);
float Math__Vdist(v3 p1, v3 p2);
void Math__Vsub(v3 &vRes, v3 p1, v3 p2);
void Math__Vadd(v3 &vRes, v3 p1, v3 p2);
void Math__Vneg(v3 &vRes);
void Math__Vreset(v3 &vRes);
float Math__Vdot(v3 v1, v3 v2);
float Math__Vlen(v3 vect);
float Math__Vnorm(v3 &vect);
void Math__Vpul(v3 &vres, v3 v0, v3 v1, float t);
float Math__Sqrt(float x);
void Math__Vrot(v3 &dir, v3 vAxis);
unsigned char Istring__Isnameequal(REF rObject, const char *sString);
unsigned char Istring__Isnamecontains(REF rObject, const char *sSubString);
unsigned char Istring__Isempty(const char *a);
unsigned char Pathfinder__Isvectinside(v3 vIn);
unsigned char Pathfinder__Isposinside(float x, float y, float z);
v3 Pathfinder__Getsearchposaroundpos(v3 center, float radius, int nPositions, int posNr);
v3 Pathfinder__Getposaroundpos(v3 pos, float radius);
v3 Pathfinder__Getentitypos(REF rActor);
v3 Pathfinder__Getclosestwallpos(REF rActor, v3 vDest);
void Pathfinder__Teleportboid(REF rActor, v3 pos);
unsigned char Pathfinder__Iswallbetweenpoints(v3 vPos, v3 vPos2);

void *ScriptInterfaces[716] = {
    (void *)Zcar__Moveto,
    (void *)Zcar__Setspeedmultiplier,
    (void *)Zcar__Settargetspeedmultiplier,
    (void *)Zcar__Getpathendpoint,
    (void *)Zcar__Getpathstartpoint,
    (void *)Zcar__Setpath,
    (void *)Zcar__Getposobj,
    (void *)Zcar__Attachactortoseat,
    (void *)Zcar__Detachactorfromseat,
    (void *)Zcar__Stop,
    (void *)Zcar__Tempstop,
    (void *)Zcar__Continue_,
    (void *)Zcar__Hithitman,
    (void *)Zcar__Setcarposdir,
    (void *)Zlink__Stopallanims,
    (void *)Zlink__Stopubanims,
    (void *)Zlink__Getanim,
    (void *)Zlink__Checkanimrunning,
    (void *)Zlink__Getnumberofframes,
    (void *)Zlink__Playanimsegment,
    (void *)Zlink__Canplayanim,
    (void *)Zlink__Canplayanimsegment,
    (void *)Zlink__Playaniminterpolated,
    (void *)Zlink__Setactiveanimdest,
    (void *)Zlink__Getactiveanimdest,
    (void *)Zlink__Lockfacing,
    (void *)Zlink__Getmetakeyframenr,
    (void *)Zlink__Getmetakeynrframenr,
    (void *)Zlink__Getanimendpoint,
    (void *)Zlink__Getmetakeyframenrfrommetastring,
    (void *)Zlink__Setholdweaponubanim,
    (void *)Zhm3Actor__Setblinking,
    (void *)Zhm3Actor__Initmapicon,
    (void *)Zhm3Actor__Forceshowmapicon,
    (void *)Zhm3Actor__Die,
    (void *)Zhm3Actor__Initializehitpoints,
    (void *)Zhm3Actor__Sethitpoints,
    (void *)Zhm3Actor__Setcharactertype,
    (void *)Zhm3Actor__Getcharactertype,
    (void *)Zhm3Actor__Changemapiconandcharactertype,
    (void *)Zhm3Actor__Removefrommap,
    (void *)Zhm3Actor__Gethitpoints,
    (void *)Zhm3Actor__Takedamage,
    (void *)Zhm3Actor__Setleavebloodtrail,
    (void *)Zhm3Actor__Setvisionrangesandfovs,
    (void *)Zhm3Actor__Setvisionrangeandfov,
    (void *)Zhm3Actor__Setmood,
    (void *)Zhm3Actor__Gettension,
    (void *)Zhm3Actor__Settension,
    (void *)Zhm3Actor__Increasetension,
    (void *)Zhm3Actor__Releasetension,
    (void *)Zhm3Actor__Getmaxneed,
    (void *)Zhm3Actor__Setneed,
    (void *)Zhm3Actor__Setneedtime,
    (void *)Zhm3Actor__Getneed,
    (void *)Zhm3Actor__Lockubanim,
    (void *)Zhm3Actor__Enableubholdanims,
    (void *)Zhm3Actor__Disableubholdanims,
    (void *)Zhm3Actor__Enableubholdanim,
    (void *)Zhm3Actor__Isubanimlocked,
    (void *)Zhm3Actor__Setscriptubanim,
    (void *)Zhm3Actor__Resetscriptubanim,
    (void *)Zhm3Actor__Playscriptubanim,
    (void *)Zhm3Actor__Playscriptubanimloop,
    (void *)Zhm3Actor__Stopscriptubanimplay,
    (void *)Zhm3Actor__Hasrunningubanim,
    (void *)Zhm3Actor__Setweapontemplate,
    (void *)Zhm3Actor__Getweapontemplate,
    (void *)Zhm3Actor__Setweapon,
    (void *)Zhm3Actor__Resetweapon,
    (void *)Zhm3Actor__Getweapon,
    (void *)Zhm3Actor__Setammoinweapon,
    (void *)Zhm3Actor__Pullweapon,
    (void *)Zhm3Actor__Ownsownweapon,
    (void *)Zhm3Actor__Isweapondrawn,
    (void *)Zhm3Actor__Currentweaponcanbeholstered,
    (void *)Zhm3Actor__Holsterweapon,
    (void *)Zhm3Actor__Isholdingitem,
    (void *)Zhm3Actor__Hasfreehand,
    (void *)Zhm3Actor__Islinkactionrunning,
    (void *)Zhm3Actor__Putiteminrightpocket,
    (void *)Zhm3Actor__Putiteminleftpocket,
    (void *)Zhm3Actor__Pullitemfromrightpocket,
    (void *)Zhm3Actor__Pullitemfromleftpocket,
    (void *)Zhm3Actor__Setisholdingshootableiteml,
    (void *)Zhm3Actor__Setisholdingshootableitemr,
    (void *)Zhm3Actor__Makeitemvisible,
    (void *)Zhm3Actor__Makeiteminvisible,
    (void *)Zhm3Actor__Makeactorvisible,
    (void *)Zhm3Actor__Makeactorinvisible,
    (void *)Zhm3Actor__Removedecal,
    (void *)Zhm3Actor__Setvisibletypes,
    (void *)Zhm3Actor__Getvisibletypes,
    (void *)Zhm3Actor__Setseerblind,
    (void *)Zhm3Actor__Disablevision,
    (void *)Zhm3Actor__Enablevision,
    (void *)Zhm3Actor__Disablepickupclothes,
    (void *)Zhm3Actor__Enablepickupclothes,
    (void *)Zhm3Actor__Getvisibleprojectileweapons,
    (void *)Zhm3Actor__Isitemedible,
    (void *)Zhm3Actor__Isitemdrinkable,
    (void *)Zhm3Actor__Getitemnumbitestotal,
    (void *)Zhm3Actor__Getitemnumbites,
    (void *)Zhm3Actor__Removeitembite,
    (void *)Zhm3Actor__Restoreitembites,
    (void *)Zhm3Actor__Getiteminfectiontype,
    (void *)Zhm3Actor__Aimweaponatgeom,
    (void *)Zhm3Actor__Aimweaponatpos,
    (void *)Zhm3Actor__Fireweapon,
    (void *)Zhm3Actor__Playfireweaponsound,
    (void *)Zhm3Actor__M12_Albinofireweapon,
    (void *)Zhm3Actor__Triggerweaponpush,
    (void *)Zhm3Actor__Isaiminposition,
    (void *)Zhm3Actor__Isaimingattarget,
    (void *)Zhm3Actor__Reloadweapon,
    (void *)Zhm3Actor__Numberofshotsleft,
    (void *)Zhm3Actor__Isbodyknownandunchanged,
    (void *)Zhm3Actor__Registerdeadbody,
    (void *)Zhm3Actor__Isobjectvisible,
    (void *)Zhm3Actor__Objectisinfront,
    (void *)Zhm3Actor__Chkcolibeforeactor,
    (void *)Zhm3Actor__Isitemininventory,
    (void *)Zhm3Actor__Additemtoinventory,
    (void *)Zhm3Actor__Removeitemfrominventory,
    (void *)Zhm3Actor__Dumpinventorytoground,
    (void *)Zhm3Actor__Undress,
    (void *)Zhm3Actor__Dress,
    (void *)Zhm3Actor__Dialoglisten,
    (void *)Zhm3Actor__Dialogtalk,
    (void *)Zhm3Actor__Throwknifeatref,
    (void *)Zhm3Actor__Findsitdowngeom,
    (void *)Zhm3Actor__Sitdown,
    (void *)Zhm3Actor__Sitdowninstant,
    (void *)Zhm3Actor__Movechairifapplicable,
    (void *)Zhm3Actor__Movechair,
    (void *)Zhm3Actor__Situp,
    (void *)Zhm3Actor__Findliedowngeom,
    (void *)Zhm3Actor__Liedown,
    (void *)Zhm3Actor__Findlightswitch,
    (void *)Zhm3Actor__Togglelightswitch,
    (void *)Zhm3Actor__Getlightswitchstate,
    (void *)Zhm3Actor__Getbodyposition,
    (void *)Zhm3Actor__Setbodyposition,
    (void *)Zhm3Actor__Setbodypositionunknown,
    (void *)Zhm3Actor__Setbodypositionnormal,
    (void *)Zhm3Actor__Sethmescort,
    (void *)Zhm3Actor__Gethmescort,
    (void *)Zhm3Actor__Playsound,
    (void *)Zhm3Actor__Isweaponallowed,
    (void *)Zhm3Actor__Isweaponfoundathitman,
    (void *)Zhm3Actor__Transferhitmanweaponstoactor,
    (void *)Zhm3Actor__Isonback,
    (void *)Zhm3Actor__Setneardeath,
    (void *)Zhm3Actor__Dropbloodstain,
    (void *)Zhm3Actor__Activatebloodspurt,
    (void *)Zhm3Actor__Wantbloodstain,
    (void *)Zhm3Actor__Setwantbloodonhit,
    (void *)Zhm3Actor__Isactor,
    (void *)Zhm3Actor__Ishitmandraggingactor,
    (void *)Zhm3Actor__Iswearingclothes,
    (void *)Zhm3Actor__Getoriginalsuit,
    (void *)Zhm3Actor__Getflankingpos,
    (void *)Zhm3Actor__Getbodycheckposdir,
    (void *)Zhm3Actor__Getposonpath,
    (void *)Zhm3Actor__Blowhitmandisguise,
    (void *)Zhm3Actor__Generateaudioevent,
    (void *)Zhm3Actor__Playactorspeech,
    (void *)Zhm3Actor__Playresourceasspeech,
    (void *)Zhm3Actor__Playlocaleresourceasspeech,
    (void *)Zhm3Actor__Getlocalesoundresource,
    (void *)Zhm3Actor__Playrandomlocaleresourceasspeech,
    (void *)Zhm3Actor__Isspeechplaying,
    (void *)Zhm3Actor__Stopspeech,
    (void *)Zhm3Actor__Bite,
    (void *)Zhm3Actor__Punch,
    (void *)Zhm3Actor__Stungunattack,
    (void *)Zhm3Actor__Activaterigidbody,
    (void *)Zhm3Actor__Userigidbodyonpush,
    (void *)Zhm3Actor__Useubragdoll,
    (void *)Zhm3Actor__Dragbody,
    (void *)Zhm3Actor__Actorbeingpushed,
    (void *)Zhm3Actor__Isactorbeingkilled,
    (void *)Zhm3Actor__Changeintobodybag,
    (void *)Zhm3Actor__Isbodybag,
    (void *)Zhm3Actor__Maybebodybagged,
    (void *)Zhm3Actor__Setmaybebodybagged,
    (void *)Zhm3Actor__Setignorehelprequests,
    (void *)Zhm3Actor__Setissearching,
    (void *)Zhm3Actor__Disabledrag,
    (void *)Zhm3Actor__Getnumberofavailableragdolls,
    (void *)Zhm3Actor__Setactorspecies,
    (void *)Zhm3Actor__Sendeventtoactorswithinbox,
    (void *)Zhm3Actor__Playanimwithcamerabone,
    (void *)Zhm3Actor__Findclosestcharactertype,
    (void *)Zhm3Actor__Disableragdollanddieanim,
    (void *)Zhm3Actor__Dummy,
    (void *)Zhm3Actor__Repairutilbox,
    (void *)Zhm3Actor__Terminatecurrentlnkaction,
    (void *)Zhm3Actor__Getsecuritydeviceloopingsound,
    (void *)Zhm3Actor__Getsecuritydeviceweaponfoundsound,
    (void *)Zhm3Actor__Activateragdollnextframe,
    (void *)Zhm3Actor__Activateragdoll,
    (void *)Zhm3Actor__Hitragdoll,
    (void *)Zhm3Actor__Ishitmanvisible,
    (void *)Zhm3Actor__Setignoredisguise,
    (void *)Zhm3Actor__Isignoredisguise,
    (void *)Zhm3Actor__Canplayanimpf,
    (void *)Zhm3Actor__Setposdiractor,
    (void *)Zhm3Actor__Calculatestopdistancetoavoidobstacle,
    (void *)Zhm3Actor__Setinterruptable,
    (void *)Zhm3Actor__Positionlock,
    (void *)Zhm3Actor__Positionunlock,
    (void *)Zhm3Actor__Isanimubanim,
    (void *)Zhm3Actor__Getangletoactor2,
    (void *)Zhm3Actor__Addmouthemitter,
    (void *)Zhm3Actor__Removemouthemitter,
    (void *)Zhm3Actor__Onpickupitem,
    (void *)Zhm3Actor__Isenteringorleavingelevator,
    (void *)Zhm3Actor__Isinorusingelevator,
    (void *)Zhm3Actor__Isinoutsidelocation,
    (void *)Zhm3Actor__Isinelevator,
    (void *)Zhm3Actor__Getelevatorhatchgeom,
    (void *)Zhm3Actor__Broadcasttoothersinelevator,
    (void *)Zhm3Actor__Isaccidentkilled,
    (void *)Zhm3Actor__Ispointinsideelevatorarea,
    (void *)Zhm3Actor__Setsuspectedsuit,
    (void *)Zhm3Actor__Ishitmanhidingbehindnextdoor,
    (void *)Zhm3Actor__Idlelookat,
    (void *)Zhm3Actor__Setdisableragdollforshots,
    (void *)Zactor__Setscriptpaused,
    (void *)Zactor__Setmoveset,
    (void *)Zactor__Stopmovementatdistance,
    (void *)Zactor__Setmovespeedmultiplier,
    (void *)Zactor__Getactorspeed,
    (void *)Zactor__Dontstop,
    (void *)Zactor__Movetoposq,
    (void *)Zactor__Movetolocationq,
    (void *)Zactor__Stoppath,
    (void *)Zactor__Setstopdistance,
    (void *)Zactor__Setpathnotify,
    (void *)Zactor__Setupdateposition,
    (void *)Zactor__Lockmovement,
    (void *)Zactor__Unlockmovement,
    (void *)Zactor__Clearreservation,
    (void *)Zactor__Ignorereservations,
    (void *)Zactor__Usereservations,
    (void *)Zactor__Isragdollactive,
    (void *)Zactor__Isdead,
    (void *)Zactor__Isunconscious,
    (void *)Zactor__Isawake,
    (void *)Zactor__Getactorstate,
    (void *)Zactor__Setawake,
    (void *)Zactor__Setunconscious,
    (void *)Zactor__Setsleeping,
    (void *)Zactor__Setdead,
    (void *)Zactor__Lookat,
    (void *)Zactor__Getlookat,
    (void *)Zactor__Enablelookat,
    (void *)Zactor__Islookatenabled,
    (void *)Zactor__Setactorposdir,
    (void *)Zactor__Copytoref,
    (void *)Zactor__Setvisfov,
    (void *)Zactor__Isonstairs,
    (void *)Zactor__Setshootintoground,
    (void *)Zactor__Setshootintogroundinfullbody,
    (void *)Zactor__Getboidspeed,
    (void *)Zactor__Inactivateboid,
    (void *)Zactor__Placeactorinmovinggroup,
    (void *)Zactor__Removeactorfrommovinggroup,
    (void *)Zactor__Getnumoftransitions,
    (void *)Zactor__Setnumoftransitions,
    (void *)Zactor__Setfootwearmaterial,
    (void *)Zactor__Setmovepoolweight,
    (void *)Zactor__Sethandtarget,
    (void *)Zactor__Getvariant,
    (void *)Zactor__Setvariant,
    (void *)Zactor__Addtoforcedrawoffscreenlist,
    (void *)Zactor__Removefromforcedrawoffscreenlist,
    (void *)Zactor__Turnactor,
    (void *)Zactor__Setcanopendoors,
    (void *)Hm3Gui__Displayinfo,
    (void *)Hm3Gui__Displaypipinfo,
    (void *)Hm3Gui__Displaywarning,
    (void *)Hm3Gui__Displaypipwarning,
    (void *)Hm3Gui__Displayhint,
    (void *)Hm3Gui__Displaysubtitle,
    (void *)Hm3Gui__Displaysubtitletimed,
    (void *)Silevelcontrol__Missioncompleted,
    (void *)Silevelcontrol__Missionfailed,
    (void *)Silevelcontrol__Characterkilled,
    (void *)Silevelcontrol__Characterharmed,
    (void *)Silevelcontrol__Completeobjective,
    (void *)Silevelcontrol__Completeobjectivenotickoffmark,
    (void *)Silevelcontrol__Uncompleteobjective,
    (void *)Silevelcontrol__Hideobjective,
    (void *)Silevelcontrol__Unhideobjective,
    (void *)Silevelcontrol__Isobjectivecompleted,
    (void *)Silevelcontrol__Changeobjectivetext,
    (void *)Silevelcontrol__Clearchangedobjectivetext,
    (void *)Silevelcontrol__Changeobjectivepath,
    (void *)Silevelcontrol__Clearchangedobjectivepath,
    (void *)Silevelcontrol__Getlevelcontrol,
    (void *)Silevelcontrol__Gethitman,
    (void *)Silevelcontrol__Ishitmanrecognizable,
    (void *)Silevelcontrol__Killhitman,
    (void *)Silevelcontrol__Getnotoriety,
    (void *)Silevelcontrol__Getcoverlist,
    (void *)Silevelcontrol__Start_Actorinvestigatehitman,
    (void *)Silevelcontrol__End_Actorinvestigatehitman,
    (void *)Silevelcontrol__Getdifficultysettings,
    (void *)Silevelcontrol__Getdifficulty,
    (void *)Silevelcontrol__Ishitmantrespassing,
    (void *)Silevelcontrol__Ishitmaninoutsidelocation,
    (void *)Silevelcontrol__Iscontainerallowedhere,
    (void *)Silevelcontrol__Gethumanshieldtarget,
    (void *)Silevelcontrol__Gethitmanhidecloset,
    (void *)Silevelcontrol__Getcurrentvictim,
    (void *)Silevelcontrol__Ishitmanincloset,
    (void *)Silevelcontrol__Killhitmanincloset,
    (void *)Silevelcontrol__Getdoorpickedbyhm,
    (void *)Silevelcontrol__Ishitmanlockpicking,
    (void *)Silevelcontrol__Ishitmanloookingthroughkeyhole,
    (void *)Silevelcontrol__Ishitmanthrowingstuff,
    (void *)Silevelcontrol__Subscribehitmanchangeclothes,
    (void *)Silevelcontrol__Getcurrenthitmansuit,
    (void *)Silevelcontrol__Ishitmanwearinghitmansuit,
    (void *)Silevelcontrol__Getcurrenthitmanlefthanditem,
    (void *)Silevelcontrol__Getcurrenthitmanweapontemplate,
    (void *)Silevelcontrol__Getactorfriskinghm,
    (void *)Silevelcontrol__Setactorfriskinghm,
    (void *)Silevelcontrol__Getfriskoperation,
    (void *)Silevelcontrol__Setfriskoperation,
    (void *)Silevelcontrol__Getcurrentzone,
    (void *)Silevelcontrol__Starteventcamera,
    (void *)Silevelcontrol__Starteventcameralookatgeom,
    (void *)Silevelcontrol__Starteventcamerawithcameraboneanim,
    (void *)Silevelcontrol__Endeventcamera,
    (void *)Silevelcontrol__Getguardsfriskbox,
    (void *)Silevelcontrol__Hashmweaponinhand,
    (void *)Silevelcontrol__Incfriskfails,
    (void *)Silevelcontrol__Incheadshots,
    (void *)Silevelcontrol__Inctargetspoisoned,
    (void *)Silevelcontrol__Incsedates,
    (void *)Silevelcontrol__Incimpersonations,
    (void *)Silevelcontrol__Incpusheddeath,
    (void *)Silevelcontrol__Inctargetssniped,
    (void *)Silevelcontrol__Incbodiesfound,
    (void *)Silevelcontrol__Incsedatedbodiesfound,
    (void *)Silevelcontrol__Incbloodtrailsfound,
    (void *)Silevelcontrol__Incclosecombatkill,
    (void *)Silevelcontrol__Incaccidentkill,
    (void *)Silevelcontrol__Incaccidentkillignoredamage,
    (void *)Silevelcontrol__Setchangeclothesallowed,
    (void *)Silevelcontrol__Caughtontape,
    (void *)Silevelcontrol__Tapestolen,
    (void *)Silevelcontrol__Weaponused,
    (void *)Silevelcontrol__Settargetnum,
    (void *)Silevelcontrol__Gethminventoryitem,
    (void *)Silevelcontrol__Isitemtemplateinhminventory,
    (void *)Silevelcontrol__Isiteminhminventory,
    (void *)Silevelcontrol__Copyhmtoref,
    (void *)Silevelcontrol__Audioaddpauseobject,
    (void *)Silevelcontrol__Starteventmusic,
    (void *)Silevelcontrol__Createsecuritydevicefromtemplate,
    (void *)Silevelcontrol__Getsuitcaseinhitmanshand,
    (void *)Silevelcontrol__Isdooropen,
    (void *)Silevelcontrol__Isdoorlocked,
    (void *)Silevelcontrol__Getclosestposter,
    (void *)Silevelcontrol__Getreachablehitmanpfpos,
    (void *)Silevelcontrol__Getclosestexitposforclimbinghitman,
    (void *)Silevelcontrol__Ishitmaninreachableposition,
    (void *)Silevelcontrol__Ishitmaninsidepathfinder,
    (void *)Silevelcontrol__Forcecloselasthitmandoor,
    (void *)Silevelcontrol__Ishitmaninelevator,
    (void *)Silevelcontrol__Ishitmantopofelevator,
    (void *)Silevelcontrol__Showonmap,
    (void *)Silevelcontrol__Isactorinwaterbox,
    (void *)Silevelcontrol__Remove_Existing_Eventcam,
    (void *)Pathfollower__Ispathfollowervalid,
    (void *)Pathfollower__Numwaypointlists,
    (void *)Pathfollower__Setwaypointindex,
    (void *)Pathfollower__Useclosestonstart,
    (void *)Pathfollower__Getnextwaypoint,
    (void *)Pathfollower__Setwaypointlist,
    (void *)Pathfollower__Getcurrentwaypointlist,
    (void *)Pathfollower__Setexternalwaypointlist,
    (void *)Pathfollower__Setpathtype,
    (void *)Pathfollower__Getpathtype,
    (void *)Pathfollower__Getusewalk,
    (void *)Pathfollower__Getplayanimswhilewalking,
    (void *)Hm3Weapon__Getweapontemplate,
    (void *)Hm3Weapon__Getweapontype,
    (void *)Hm3Weapon__Gettimebetweenshots,
    (void *)Hm3Weapon__Getweaponoperations,
    (void *)Hm3Weapon__Weaponfiresprojectiles,
    (void *)Hm3Weapon__Getprojectilesinmagazine,
    (void *)Hm3Weapon__Emptyweapon,
    (void *)Hm3Weapon__Setprojectilesinmagazine,
    (void *)Hm3Weapon__Weaponissmall,
    (void *)Hm3Weapon__Issniper,
    (void *)Hm3Weapon__Isdetectable,
    (void *)Coverlist__Releasecover,
    (void *)Coverlist__Checkcoverfrompos,
    (void *)Coverlist__Getbestcoverfrompos,
    (void *)Coverlist__Getbestcover,
    (void *)Coverlist__Getcoverindexesaroundpos,
    (void *)Coverlist__Getpisscover,
    (void *)Coverlist__Getpissposdir,
    (void *)Coverlist__Getcoverposdir,
    (void *)Coverlist__Getcoverposdir_Pos,
    (void *)Coverlist__Getcoverposition,
    (void *)Coverlist__Getshootposdir,
    (void *)Coverlist__Getshootposdir_Pos,
    (void *)Coverlist__Getintermediateposition,
    (void *)Actorcommunication__Registerradiouser,
    (void *)Actorcommunication__Sendradiomessage,
    (void *)Actorcommunication__Sendradiomessagetoclosestn,
    (void *)Actorcommunication__Sendradiomessagetoneedeforce,
    (void *)Actorcommunication__Sendrangedmessage,
    (void *)Actorcommunication__Sendglobalevent,
    (void *)Actorcommunication__Sendeventtoactorsinbox,
    (void *)Actorcommunication__Sendeventtoactorsinbox2,
    (void *)Fightcontroller__Attackingtarget,
    (void *)Fightcontroller__Requestcoverfire,
    (void *)Fightcontroller__Huntingtarget,
    (void *)Fightcontroller__Standby,
    (void *)Fightcontroller__Updatetargetinfo,
    (void *)Fightcontroller__Signoff,
    (void *)Fightcontroller__Querytarget,
    (void *)Fightcontroller__Querytargetclose,
    (void *)Fightcontroller__Queryshouldattack,
    (void *)Fightcontroller__Iscombathappening,
    (void *)Fightcontroller__Requestnewposition,
    (void *)Guardquartercontroller__Initializeweaponstorage,
    (void *)Guardquartercontroller__Registeractor,
    (void *)Guardquartercontroller__Delegatetask,
    (void *)Guardquartercontroller__Taskdone,
    (void *)Guardquartercontroller__Accepttask,
    (void *)Guardquartercontroller__Actornotavailable,
    (void *)Guardquartercontroller__Getclosestbodybagbox,
    (void *)Guardquartercontroller__Decreasebodybagboxcapacity,
    (void *)Guardquartercontroller__Canaddweapontostorage,
    (void *)Guardquartercontroller__Placeweaponinstorage,
    (void *)Guardquartercontroller__Removeweaponfromstorage,
    (void *)Guardquartercontroller__Getstorageposdirref,
    (void *)Guardquartercontroller__Isweaponinstorage,
    (void *)Guardquartercontroller__Getweaponreffromstorage,
    (void *)Dialog__Startdialog,
    (void *)Dialog__Startonelinerdialog,
    (void *)Dialog__Startonelinerdialognoturn,
    (void *)Dialog__Pushdialogcamera,
    (void *)Dialog__Popdialogcamera,
    (void *)Dialog__Startdialogex,
    (void *)Dialog__Isplaying,
    (void *)Dialog__Setnotifytarget,
    (void *)Dialog__Stopdialog,
    (void *)Dialog__Actorplaynextdialog,
    (void *)Dialog__Setdialogskipable,
    (void *)Dialog__Sethmposbeforedialog,
    (void *)Zusepoint__Lock,
    (void *)Zusepoint__Unlock,
    (void *)Zusepoint__Changeprobability,
    (void *)Zusepoint__Relocate,
    (void *)Zusepoint__Islocked,
    (void *)Zgeom__Getsize,
    (void *)Zgeom__Setposition,
    (void *)Zgeom__Getposition,
    (void *)Zgeom__Getlocalpoint,
    (void *)Zgeom__Getposdir,
    (void *)Zgeom__Setposdir,
    (void *)Zgeom__Getclosestposdirinbox,
    (void *)Zgeom__Getdistancetoobject,
    (void *)Zgeom__Getdistancetopos,
    (void *)Zgeom__Hascontroller,
    (void *)Zgeom__Getcontroller,
    (void *)Zgeom__Getangletoobject,
    (void *)Zgeom__Getangletodir,
    (void *)Zgeom__Getangletogeomdir,
    (void *)Zgeom__Copyobjectposdir,
    (void *)Zgeom__Copyobjectpos,
    (void *)Zgeom__Copyobjectdir,
    (void *)Zgeom__Getobjectrelpos,
    (void *)Zgeom__Checkworldpointinside,
    (void *)Zgeom__Isinview,
    (void *)Zgeom__Printname,
    (void *)Zgeom__Getdistancetoitem,
    (void *)Zgeom__Makeinactive,
    (void *)Zgeom__Makeactive,
    (void *)Zgeom__Hide,
    (void *)Zgeom__Getcurrentroom,
    (void *)Zgeom__Numberofexitsfromgeomscurrentroom,
    (void *)Zhm3Boid__Die,
    (void *)Zhm3Boid__Getdistancefrombonetoobject,
    (void *)Zhm3Boid__Getfacing,
    (void *)Zhm3Boid__Disableboid,
    (void *)Zhm3Boid__Shootintoground,
    (void *)Zhm3Boid__Disableallbehaviors,
    (void *)Zhm3Boid__Updatelocalspace,
    (void *)Zhm3Boid__Setminmaxspeed,
    (void *)Zhm3Boid__Resetspeed,
    (void *)Zhm3Boid__Setminmaxforce,
    (void *)Zhm3Boid__Setvisionrangeandangle,
    (void *)Zhm3Boid__Applyconstantforce,
    (void *)Zhm3Boid__Enablebanking,
    (void *)Zhm3Boid__Setforceconstraint,
    (void *)Zhm3Boid__Enableseparation,
    (void *)Zhm3Boid__Enablecohesion,
    (void *)Zhm3Boid__Enableallignment,
    (void *)Zhm3Boid__Enableflee,
    (void *)Zhm3Boid__Enablefall,
    (void *)Zhm3Boid__Enablestayinbox,
    (void *)Zhm3Boid__Enablestayinspherepos,
    (void *)Zhm3Boid__Enablestayinsphere,
    (void *)Zhm3Boid__Enablefollowwaypoints,
    (void *)Zhm3Boid__Enablewander2D,
    (void *)Zhm3Boid__Enableseekref,
    (void *)Zhm3Boid__Enableseekpos,
    (void *)Zhm3Boid__Enablefallbehavior,
    (void *)Zhm3Boid__Setdragtarget,
    (void *)Zhm3Boid__Releasedragtarget,
    (void *)Zhm3Boid__Setpos,
    (void *)Zhm3Boid__Setglobalbonescale,
    (void *)Friskbox__Addguardtofriskbox,
    (void *)Friskbox__Removeguardfromfriskbox,
    (void *)Friskbox__Setenabled,
    (void *)Friskbox__Isenabled,
    (void *)Friskbox__Playfriskokanimmirrored,
    (void *)Friskbox__Addsuitcase,
    (void *)Friskbox__Removesuitcase,
    (void *)Friskbox__Ishitmancarryingconfsuitcase,
    (void *)Friskbox__Setsuitcaseplaced,
    (void *)Friskbox__Issurrendweaponenabled,
    (void *)Friskbox__Canpickupweaponsitems,
    (void *)Friskbox__Sethitmanssuitcasechecked,
    (void *)Osd__Addinfo,
    (void *)Osd__Addtickoffmark,
    (void *)Zhm3Securitycamera__Getfusebox,
    (void *)Zhm3Securitycamera__Getradiochannel,
    (void *)Zhm3Securitycamera__Getfootpoint,
    (void *)Poscontroller__Addactor,
    (void *)Poscontroller__Removeactor,
    (void *)Poscontroller__Getposition,
    (void *)M04Levelcontrol__Isglobeopen,
    (void *)M04Levelcontrol__Didhmtalktoagent,
    (void *)M04Levelcontrol__Ishmashitman,
    (void *)M04Levelcontrol__Ishmasbodyguard,
    (void *)M04Levelcontrol__Ishmaspatient,
    (void *)M04Levelcontrol__Ishmasguard,
    (void *)M04Levelcontrol__Ishmaswarden,
    (void *)M04Levelcontrol__Ishmastherapist,
    (void *)M11Levelcontrol__Additemforcolicheck,
    (void *)M11Levelcontrol__Removeitemforcolicheck,
    (void *)M11Levelcontrol__Activatecoliforactor,
    (void *)M11Levelcontrol__Deactivatecoliforactor,
    (void *)M11Levelcontrol__Setarranger,
    (void *)M11Levelcontrol__Setangel,
    (void *)M11Levelcontrol__Usecomputer,
    (void *)M11Levelcontrol__Throwknife,
    (void *)M11Levelcontrol__Operateprojector,
    (void *)M11Levelcontrol__Startprojector,
    (void *)M11Levelcontrol__Removefromwaterbox,
    (void *)M11Levelcontrol__Karoketimeplayed,
    (void *)M11Levelcontrol__Disablecrowdframeupdate,
    (void *)M12Levelcontrol__Sionhighnoon,
    (void *)M12Levelcontrol__Siafterhighnoon,
    (void *)M12Levelcontrol__Sihighnoonactive,
    (void *)M12Levelcontrol__Sihighnoonsilenced,
    (void *)M12Levelcontrol__Isweaponremotebomb,
    (void *)M12Levelcontrol__Displaybombhint,
    (void *)M12Levelcontrol__Moveobject,
    (void *)M12Levelcontrol__Disablehitmancontrols,
    (void *)M12Levelcontrol__Hitmanfallforward,
    (void *)Holevelcontrol__Hideoutcheckitem,
    (void *)Holevelcontrol__Checkcustomweaponstate,
    (void *)Holevelcontrol__Showhappysubtitle,
    (void *)Bloodtrail__Isbloodtrail,
    (void *)Bloodtrail__Getnexttrailpoint,
    (void *)Bloodtrail__Gettrailnumber,
    (void *)Bloodtrail__Deactivatetrail,
    (void *)Cigs__Getcig,
    (void *)Cigs__Freecig,
    (void *)Zlist__Getrndref,
    (void *)Zlist__Getcount,
    (void *)Zlist__Getref,
    (void *)Zlist__Getindex,
    (void *)Zlist__Contains,
    (void *)Zlist__Add,
    (void *)Zlist__Remove,
    (void *)Zlist__Clear,
    (void *)Zlist__Sendeventtolist,
    (void *)Addlinedecay,
    (void *)Addvectordecay,
    (void *)Debugfunctions__Displayscriptline,
    (void *)Debugfunctions__Displayscriptlinefrompos,
    (void *)Debugfunctions__Displaypermanentscriptline,
    (void *)Debugfunctions__Displaypermanentscriptlinefrompos,
    (void *)Debugfunctions__Modifypermanentscriptline,
    (void *)Debugfunctions__Addpermanentscripttext,
    (void *)Physics__Releasebone,
    (void *)Physics__Setvelocity,
    (void *)Item__Attachrhand,
    (void *)Item__Attachlhand,
    (void *)Item__Detachrhand,
    (void *)Item__Detachlhand,
    (void *)Item__Resetedibleitem,
    (void *)Item__Getlhanditem,
    (void *)Item__Getrhanditem,
    (void *)Item__Enablepickup,
    (void *)Item__Setowner,
    (void *)Item__Setownerparent,
    (void *)Item__Getparent,
    (void *)Item__Getowner,
    (void *)Item__Setitemstate,
    (void *)Item__Getitemstate,
    (void *)Item__Isitemhidden,
    (void *)Item__Isitemactive,
    (void *)Item__Sliprighthanditem,
    (void *)Item__Sliprighthanditemnoevent,
    (void *)Item__Sliplefthanditem,
    (void *)Item__Sliplefthanditemnoevent,
    (void *)Item__Isitemcontainer,
    (void *)Item__Insertitemincontainer,
    (void *)Item__Removeitemfromcontainer,
    (void *)Item__Putlhitemtopos,
    (void *)Item__Putrhitemtopos,
    (void *)Item__Containweapons,
    (void *)Item__Containmetallicweapons,
    (void *)Item__Iscontainerisempty,
    (void *)Item__Setvisibletonpcs,
    (void *)Item__Iscontainercontainsitem,
    (void *)Item__Getitemincontainer,
    (void *)Item__Clearfooddrinkinfection,
    (void *)Item__Getanim,
    (void *)Item__Playanimsegment,
    (void *)Item__Useitemactivateanimation,
    (void *)Item__Setforceunpickablebyhm,
    (void *)Item__Getforceunpickablebyhm,
    (void *)Item__Hideitem,
    (void *)Item__Showitem,
    (void *)Item__Isitemlarge,
    (void *)Item__Isitemcigarette,
    (void *)Item__Hastemplate,
    (void *)Item__Isitemontopofelevator,
    (void *)Item__Setscale,
    (void *)Print,
    (void *)Error,
    (void *)Warning,
    (void *)Zscassert,
    (void *)Engine__Random,
    (void *)Engine__Randomrange,
    (void *)Engine__Gettime,
    (void *)Engine__Getsceneval,
    (void *)Engine__Setsceneval,
    (void *)Engine__Localeexists,
    (void *)Engine__Isvalidvector,
    (void *)Scene__Setobjectposition,
    (void *)Scene__Setobjectpositionv3,
    (void *)Scene__Getobjectposition,
    (void *)Scene__Getgeomsinsidebox,
    (void *)Scene__Getactorsinbox,
    (void *)Scene__Isbox,
    (void *)Scene__Isposinsidebox,
    (void *)Scene__Getposinbox,
    (void *)Scene__Setscale,
    (void *)Scene__Objecthascontroller,
    (void *)Scene__Getcontrolleronobject,
    (void *)Scene__Getdistancebetweenobjects,
    (void *)Scene__Getdistbetweenobjectandpos,
    (void *)Scene__Getdistbetweenobjectandpos2D,
    (void *)Scene__Getnumofaccessdenies,
    (void *)Scene__Makeinactive,
    (void *)Scene__Makeactive,
    (void *)Scene__Getdoorstatus,
    (void *)Scene__Getparent,
    (void *)Scene__Isshattered,
    (void *)Scene__Isground,
    (void *)Scene__Setnoiselevel,
    (void *)Scene__Getnoiselevel,
    (void *)Scene__Getisinoutsidelocation,
    (void *)Audio__Playsound2D,
    (void *)Audio__Playsound3D,
    (void *)Audio__Playlocaleresource2D,
    (void *)Audio__Getlocaleresource,
    (void *)Audio__Setnotifytarget,
    (void *)Audio__Getplayposition,
    (void *)Audio__Gettimeleft,
    (void *)Audio__Stopsound,
    (void *)Audio__Setvolume,
    (void *)Audio__Getsndobjsoundobjectref,
    (void *)Audio__Setsoundobjectautodelete,
    (void *)Math__Vset,
    (void *)Math__Vcpy,
    (void *)Math__Vscalar,
    (void *)Math__Vaddscalar,
    (void *)Math__Vdist,
    (void *)Math__Vsub,
    (void *)Math__Vadd,
    (void *)Math__Vneg,
    (void *)Math__Vreset,
    (void *)Math__Vdot,
    (void *)Math__Vlen,
    (void *)Math__Vnorm,
    (void *)Math__Vpul,
    (void *)Math__Sqrt,
    (void *)Math__Vrot,
    (void *)Istring__Isnameequal,
    (void *)Istring__Isnamecontains,
    (void *)Istring__Isempty,
    (void *)Pathfinder__Isvectinside,
    (void *)Pathfinder__Isposinside,
    (void *)Pathfinder__Getsearchposaroundpos,
    (void *)Pathfinder__Getposaroundpos,
    (void *)Pathfinder__Getentitypos,
    (void *)Pathfinder__Getclosestwallpos,
    (void *)Pathfinder__Teleportboid,
    (void *)Pathfinder__Iswallbetweenpoints,
};

#endif
