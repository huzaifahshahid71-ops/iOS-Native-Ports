#include "engine/zstdlib/_sdl/scriptcallsdl.h"
#include "openblood/crt.h"
#include <SDL3/SDL.h>
#include <stdarg.h>

#include "hitman3/background/hm3coverpoint.h"
#include "hitman3/characters/guardquartercontroller.h"
#include "hitman3/levelcontrol/levelcontrolbase.h"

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

typedef char check_script_v3_size[(sizeof(v3) == 0xc) ? 1 : -1];
typedef char check_script_scover_size[(sizeof(sCover) == 0x24) ? 1 : -1];
typedef char check_script_sdifficultysettings_size[(sizeof(sDifficultySettings) == 0xa4) ? 1 : -1];


enum {
    SCRIPT_INTERFACE_COUNT = 716,
    SCRIPT_REF_ARRAY_LIMIT = 256
};

struct ScriptTask {
    uint32 m_lType;
    uint32 m_rTarget;
};

static void ScriptAbort(const char *pszName, const char *pszProblem, unsigned long long lValue)
{
    SDL_LogCritical(SDL_LOG_CATEGORY_APPLICATION, "%s: %s (0x%llx)", pszName, pszProblem, lValue);
    abort();
}

static uint32 ScriptNarrowRef(REF rValue, const char *pszName)
{
    if (rValue > 0xffffffffu)
        ScriptAbort(pszName, "REF does not fit a script's 32-bit REF", rValue);
    return (uint32)rValue;
}

static int ScriptRefArrayCount(int lCapacity, const char *pszName)
{
    if (lCapacity > SCRIPT_REF_ARRAY_LIMIT)
        ScriptAbort(pszName, "REF array capacity exceeds the thunk limit", lCapacity);
    if (lCapacity < 0)
        return 0;
    return lCapacity;
}

static void ScriptRefsFromScript(REF *pRefs, const uint32 *pSlots, int lCount)
{
    for (int i = 0; i < lCount; i++)
        pRefs[i] = pSlots[i];
}

static void ScriptRefsToScript(uint32 *pSlots, const REF *pRefs, int lCount, const char *pszName)
{
    for (int i = 0; i < lCount; i++)
        pSlots[i] = ScriptNarrowRef(pRefs[i], pszName);
}

static ZSC_EVENT ScriptEventFromCall(const ScriptCall *pCall, int lSlot)
{
    ZSC_EVENT event;
    event.zmsg = (ZMSG)pCall->m_aIntegers[lSlot];
    event.pData = pCall->m_apData[lSlot];
    return event;
}

static sGQCTask ScriptTaskFromCall(const ScriptCall *pCall, int lSlot)
{
    sGQCTask task;
    task.type = (eGQCTaskType)(uint32)pCall->m_aIntegers[lSlot];
    task.rtarget = (uint32)(pCall->m_aIntegers[lSlot] >> 32);
    return task;
}

static void ScriptThunk_Zcar__Moveto(ScriptCall *pCall)
{
    REF Ref = (uint32)pCall->m_aIntegers[0];
    v3 pos = *(const v3 *)ScriptCallPointer(pCall, 1);
    unsigned char bStopAtDist = (unsigned char)(uint32)pCall->m_aIntegers[2];
    Zcar__Moveto(Ref, pos, bStopAtDist);
}

static void ScriptThunk_Zcar__Setspeedmultiplier(ScriptCall *pCall)
{
    REF Ref = (uint32)pCall->m_aIntegers[0];
    float fSpeed = pCall->m_aFloats[0];
    Zcar__Setspeedmultiplier(Ref, fSpeed);
}

static void ScriptThunk_Zcar__Settargetspeedmultiplier(ScriptCall *pCall)
{
    REF Ref = (uint32)pCall->m_aIntegers[0];
    float fSpeed = pCall->m_aFloats[0];
    float fAcc = pCall->m_aFloats[1];
    Zcar__Settargetspeedmultiplier(Ref, fSpeed, fAcc);
}

static void ScriptThunk_Zcar__Getpathendpoint(ScriptCall *pCall)
{
    REF Ref = (uint32)pCall->m_aIntegers[1];
    *(v3 *)ScriptCallPointer(pCall, 0) = Zcar__Getpathendpoint(Ref);
    pCall->m_lResult = pCall->m_aIntegers[0];
}

static void ScriptThunk_Zcar__Getpathstartpoint(ScriptCall *pCall)
{
    REF Ref = (uint32)pCall->m_aIntegers[1];
    *(v3 *)ScriptCallPointer(pCall, 0) = Zcar__Getpathstartpoint(Ref);
    pCall->m_lResult = pCall->m_aIntegers[0];
}

static void ScriptThunk_Zcar__Setpath(ScriptCall *pCall)
{
    REF Ref = (uint32)pCall->m_aIntegers[0];
    REF rPath = (uint32)pCall->m_aIntegers[1];
    unsigned char bInitDirPos = (unsigned char)(uint32)pCall->m_aIntegers[2];
    Zcar__Setpath(Ref, rPath, bInitDirPos);
}

static void ScriptThunk_Zcar__Getposobj(ScriptCall *pCall)
{
    REF Ref = (uint32)pCall->m_aIntegers[0];
    const char *name = (const char *)ScriptCallPointer(pCall, 1);
    pCall->m_lResult = ScriptNarrowRef(Zcar__Getposobj(Ref, name), "Zcar__Getposobj");
}

static void ScriptThunk_Zcar__Attachactortoseat(ScriptCall *pCall)
{
    REF Ref = (uint32)pCall->m_aIntegers[0];
    REF actor = (uint32)pCall->m_aIntegers[1];
    int seat = (int)(uint32)pCall->m_aIntegers[2];
    Zcar__Attachactortoseat(Ref, actor, seat);
}

static void ScriptThunk_Zcar__Detachactorfromseat(ScriptCall *pCall)
{
    REF Ref = (uint32)pCall->m_aIntegers[0];
    REF actor = (uint32)pCall->m_aIntegers[1];
    int seat = (int)(uint32)pCall->m_aIntegers[2];
    Zcar__Detachactorfromseat(Ref, actor, seat);
}

static void ScriptThunk_Zcar__Stop(ScriptCall *pCall)
{
    REF Ref = (uint32)pCall->m_aIntegers[0];
    float fStopDist = pCall->m_aFloats[0];
    Zcar__Stop(Ref, fStopDist);
}

static void ScriptThunk_Zcar__Tempstop(ScriptCall *pCall)
{
    REF Ref = (uint32)pCall->m_aIntegers[0];
    float fStopDist = pCall->m_aFloats[0];
    Zcar__Tempstop(Ref, fStopDist);
}

static void ScriptThunk_Zcar__Continue_(ScriptCall *pCall)
{
    REF Ref = (uint32)pCall->m_aIntegers[0];
    Zcar__Continue_(Ref);
}

static void ScriptThunk_Zcar__Hithitman(ScriptCall *pCall)
{
    REF Ref = (uint32)pCall->m_aIntegers[0];
    Zcar__Hithitman(Ref);
}

static void ScriptThunk_Zcar__Setcarposdir(ScriptCall *pCall)
{
    REF Ref = (uint32)pCall->m_aIntegers[0];
    v3 pos = *(const v3 *)ScriptCallPointer(pCall, 1);
    v3 dir = *(const v3 *)ScriptCallPointer(pCall, 2);
    Zcar__Setcarposdir(Ref, pos, dir);
}

static void ScriptThunk_Zlink__Stopallanims(ScriptCall *pCall)
{
    REF Ref = (uint32)pCall->m_aIntegers[0];
    Zlink__Stopallanims(Ref);
}

static void ScriptThunk_Zlink__Stopubanims(ScriptCall *pCall)
{
    REF Ref = (uint32)pCall->m_aIntegers[0];
    Zlink__Stopubanims(Ref);
}

static void ScriptThunk_Zlink__Getanim(ScriptCall *pCall)
{
    REF Ref = (uint32)pCall->m_aIntegers[0];
    const char *animName = (const char *)ScriptCallPointer(pCall, 1);
    pCall->m_lResult = (uint32)(Zlink__Getanim(Ref, animName));
}

static void ScriptThunk_Zlink__Checkanimrunning(ScriptCall *pCall)
{
    REF Ref = (uint32)pCall->m_aIntegers[0];
    int animId = (int)(uint32)pCall->m_aIntegers[1];
    pCall->m_lResult = (uint32)(Zlink__Checkanimrunning(Ref, animId));
}

static void ScriptThunk_Zlink__Getnumberofframes(ScriptCall *pCall)
{
    REF Ref = (uint32)pCall->m_aIntegers[0];
    anim avhIndex = (anim)(uint32)pCall->m_aIntegers[1];
    pCall->m_lResult = (uint32)(Zlink__Getnumberofframes(Ref, avhIndex));
}

static void ScriptThunk_Zlink__Playanimsegment(ScriptCall *pCall)
{
    REF Ref = (uint32)pCall->m_aIntegers[0];
    anim avhIndex = (anim)(uint32)pCall->m_aIntegers[1];
    int mode = (int)(uint32)pCall->m_aIntegers[2];
    float from = pCall->m_aFloats[0];
    float to = pCall->m_aFloats[1];
    float speed = pCall->m_aFloats[2];
    pCall->m_lResult = (uint32)(Zlink__Playanimsegment(Ref, avhIndex, mode, from, to, speed));
}

static void ScriptThunk_Zlink__Canplayanim(ScriptCall *pCall)
{
    REF Ref = (uint32)pCall->m_aIntegers[0];
    anim avhIndex = (anim)(uint32)pCall->m_aIntegers[1];
    int mode = (int)(uint32)pCall->m_aIntegers[2];
    pCall->m_lResult = (uint32)(Zlink__Canplayanim(Ref, avhIndex, mode));
}

static void ScriptThunk_Zlink__Canplayanimsegment(ScriptCall *pCall)
{
    REF Ref = (uint32)pCall->m_aIntegers[0];
    anim avhIndex = (anim)(uint32)pCall->m_aIntegers[1];
    float from = pCall->m_aFloats[0];
    float to = pCall->m_aFloats[1];
    float fHeight = pCall->m_aFloats[2];
    float fLength = pCall->m_aFloats[3];
    pCall->m_lResult = (uint32)(Zlink__Canplayanimsegment(Ref, avhIndex, from, to, fHeight, fLength));
}

static void ScriptThunk_Zlink__Playaniminterpolated(ScriptCall *pCall)
{
    REF Ref = (uint32)pCall->m_aIntegers[0];
    anim avhIndex = (anim)(uint32)pCall->m_aIntegers[1];
    v3 pos = *(const v3 *)ScriptCallPointer(pCall, 2);
    v3 dir = *(const v3 *)ScriptCallPointer(pCall, 3);
    float fLand = pCall->m_aFloats[0];
    float start = pCall->m_aFloats[1];
    float end = pCall->m_aFloats[2];
    float speed = pCall->m_aFloats[3];
    int mode = (int)(uint32)pCall->m_aIntegers[4];
    pCall->m_lResult = (uint32)(Zlink__Playaniminterpolated(Ref, avhIndex, pos, dir, fLand, start, end, speed, mode));
}

static void ScriptThunk_Zlink__Setactiveanimdest(ScriptCall *pCall)
{
    REF Ref = (uint32)pCall->m_aIntegers[0];
    v3 pos = *(const v3 *)ScriptCallPointer(pCall, 1);
    v3 dir = *(const v3 *)ScriptCallPointer(pCall, 2);
    float frame = pCall->m_aFloats[0];
    pCall->m_lResult = (uint32)(Zlink__Setactiveanimdest(Ref, pos, dir, frame));
}

static void ScriptThunk_Zlink__Getactiveanimdest(ScriptCall *pCall)
{
    REF Ref = (uint32)pCall->m_aIntegers[0];
    v3 &pos = *(v3 *)ScriptCallPointer(pCall, 1);
    v3 &dir = *(v3 *)ScriptCallPointer(pCall, 2);
    pCall->m_lResult = (uint32)(Zlink__Getactiveanimdest(Ref, pos, dir));
}

static void ScriptThunk_Zlink__Lockfacing(ScriptCall *pCall)
{
    REF Ref = (uint32)pCall->m_aIntegers[0];
    REF rObj = (uint32)pCall->m_aIntegers[1];
    Zlink__Lockfacing(Ref, rObj);
}

static void ScriptThunk_Zlink__Getmetakeyframenr(ScriptCall *pCall)
{
    REF Ref = (uint32)pCall->m_aIntegers[0];
    anim avhIndex = (anim)(uint32)pCall->m_aIntegers[1];
    eMeta nMetaValue = (eMeta)(uint32)pCall->m_aIntegers[2];
    pCall->m_lResult = (uint32)(Zlink__Getmetakeyframenr(Ref, avhIndex, nMetaValue));
}

static void ScriptThunk_Zlink__Getmetakeynrframenr(ScriptCall *pCall)
{
    REF Ref = (uint32)pCall->m_aIntegers[0];
    anim avhIndex = (anim)(uint32)pCall->m_aIntegers[1];
    eMeta nMetaValue = (eMeta)(uint32)pCall->m_aIntegers[2];
    int iNum = (int)(uint32)pCall->m_aIntegers[3];
    pCall->m_lResult = (uint32)(Zlink__Getmetakeynrframenr(Ref, avhIndex, nMetaValue, iNum));
}

static void ScriptThunk_Zlink__Getanimendpoint(ScriptCall *pCall)
{
    REF Ref = (uint32)pCall->m_aIntegers[0];
    anim avhIndex = (anim)(uint32)pCall->m_aIntegers[1];
    REF rArrow = (uint32)pCall->m_aIntegers[2];
    v3 &vEndPoint = *(v3 *)ScriptCallPointer(pCall, 3);
    pCall->m_lResult = (uint32)(Zlink__Getanimendpoint(Ref, avhIndex, rArrow, vEndPoint));
}

static void ScriptThunk_Zlink__Getmetakeyframenrfrommetastring(ScriptCall *pCall)
{
    REF Ref = (uint32)pCall->m_aIntegers[0];
    anim avhIndex = (anim)(uint32)pCall->m_aIntegers[1];
    const char *sMetaString = (const char *)ScriptCallPointer(pCall, 2);
    pCall->m_lResult = (uint32)(Zlink__Getmetakeyframenrfrommetastring(Ref, avhIndex, sMetaString));
}

static void ScriptThunk_Zlink__Setholdweaponubanim(ScriptCall *pCall)
{
    REF Ref = (uint32)pCall->m_aIntegers[0];
    anim avhIndex = (anim)(uint32)pCall->m_aIntegers[1];
    Zlink__Setholdweaponubanim(Ref, avhIndex);
}

static void ScriptThunk_Zhm3Actor__Setblinking(ScriptCall *pCall)
{
    REF Ref = (uint32)pCall->m_aIntegers[0];
    unsigned char enable = (unsigned char)(uint32)pCall->m_aIntegers[1];
    Zhm3Actor__Setblinking(Ref, enable);
}

static void ScriptThunk_Zhm3Actor__Initmapicon(ScriptCall *pCall)
{
    REF Ref = (uint32)pCall->m_aIntegers[0];
    Zhm3Actor__Initmapicon(Ref);
}

static void ScriptThunk_Zhm3Actor__Forceshowmapicon(ScriptCall *pCall)
{
    REF Ref = (uint32)pCall->m_aIntegers[0];
    Zhm3Actor__Forceshowmapicon(Ref);
}

static void ScriptThunk_Zhm3Actor__Die(ScriptCall *pCall)
{
    REF Ref = (uint32)pCall->m_aIntegers[0];
    Zhm3Actor__Die(Ref);
}

static void ScriptThunk_Zhm3Actor__Initializehitpoints(ScriptCall *pCall)
{
    REF Ref = (uint32)pCall->m_aIntegers[0];
    int hp = (int)(uint32)pCall->m_aIntegers[1];
    Zhm3Actor__Initializehitpoints(Ref, hp);
}

static void ScriptThunk_Zhm3Actor__Sethitpoints(ScriptCall *pCall)
{
    REF Ref = (uint32)pCall->m_aIntegers[0];
    float hp = pCall->m_aFloats[0];
    Zhm3Actor__Sethitpoints(Ref, hp);
}

static void ScriptThunk_Zhm3Actor__Setcharactertype(ScriptCall *pCall)
{
    REF Ref = (uint32)pCall->m_aIntegers[0];
    eCharacterType eType = (eCharacterType)(uint32)pCall->m_aIntegers[1];
    Zhm3Actor__Setcharactertype(Ref, eType);
}

static void ScriptThunk_Zhm3Actor__Getcharactertype(ScriptCall *pCall)
{
    REF Ref = (uint32)pCall->m_aIntegers[0];
    REF rActor = (uint32)pCall->m_aIntegers[1];
    pCall->m_lResult = (uint32)(Zhm3Actor__Getcharactertype(Ref, rActor));
}

static void ScriptThunk_Zhm3Actor__Changemapiconandcharactertype(ScriptCall *pCall)
{
    REF Ref = (uint32)pCall->m_aIntegers[0];
    eCharacterType eType = (eCharacterType)(uint32)pCall->m_aIntegers[1];
    unsigned char bForceDead = (unsigned char)(uint32)pCall->m_aIntegers[2];
    Zhm3Actor__Changemapiconandcharactertype(Ref, eType, bForceDead);
}

static void ScriptThunk_Zhm3Actor__Removefrommap(ScriptCall *pCall)
{
    REF Ref = (uint32)pCall->m_aIntegers[0];
    Zhm3Actor__Removefrommap(Ref);
}

static void ScriptThunk_Zhm3Actor__Gethitpoints(ScriptCall *pCall)
{
    REF Ref = (uint32)pCall->m_aIntegers[0];
    pCall->m_fResult = Zhm3Actor__Gethitpoints(Ref);
}

static void ScriptThunk_Zhm3Actor__Takedamage(ScriptCall *pCall)
{
    REF Ref = (uint32)pCall->m_aIntegers[0];
    float hp = pCall->m_aFloats[0];
    pCall->m_fResult = Zhm3Actor__Takedamage(Ref, hp);
}

static void ScriptThunk_Zhm3Actor__Setleavebloodtrail(ScriptCall *pCall)
{
    REF Ref = (uint32)pCall->m_aIntegers[0];
    unsigned char b = (unsigned char)(uint32)pCall->m_aIntegers[1];
    Zhm3Actor__Setleavebloodtrail(Ref, b);
}

static void ScriptThunk_Zhm3Actor__Setvisionrangesandfovs(ScriptCall *pCall)
{
    REF Ref = (uint32)pCall->m_aIntegers[0];
    float relaxedrange = pCall->m_aFloats[0];
    float relaxedfov = pCall->m_aFloats[1];
    float alertrange = pCall->m_aFloats[2];
    float alertfov = pCall->m_aFloats[3];
    Zhm3Actor__Setvisionrangesandfovs(Ref, relaxedrange, relaxedfov, alertrange, alertfov);
}

static void ScriptThunk_Zhm3Actor__Setvisionrangeandfov(ScriptCall *pCall)
{
    REF Ref = (uint32)pCall->m_aIntegers[0];
    float range = pCall->m_aFloats[0];
    float fov = pCall->m_aFloats[1];
    Zhm3Actor__Setvisionrangeandfov(Ref, range, fov);
}

static void ScriptThunk_Zhm3Actor__Setmood(ScriptCall *pCall)
{
    REF Ref = (uint32)pCall->m_aIntegers[0];
    eMood mood = (eMood)(uint32)pCall->m_aIntegers[1];
    float weight = pCall->m_aFloats[0];
    Zhm3Actor__Setmood(Ref, mood, weight);
}

static void ScriptThunk_Zhm3Actor__Gettension(ScriptCall *pCall)
{
    REF Ref = (uint32)pCall->m_aIntegers[0];
    pCall->m_fResult = Zhm3Actor__Gettension(Ref);
}

static void ScriptThunk_Zhm3Actor__Settension(ScriptCall *pCall)
{
    REF Ref = (uint32)pCall->m_aIntegers[0];
    eInterestlevel l = (eInterestlevel)(uint32)pCall->m_aIntegers[1];
    Zhm3Actor__Settension(Ref, l);
}

static void ScriptThunk_Zhm3Actor__Increasetension(ScriptCall *pCall)
{
    REF Ref = (uint32)pCall->m_aIntegers[0];
    eInterestlevel l = (eInterestlevel)(uint32)pCall->m_aIntegers[1];
    float t = pCall->m_aFloats[0];
    Zhm3Actor__Increasetension(Ref, l, t);
}

static void ScriptThunk_Zhm3Actor__Releasetension(ScriptCall *pCall)
{
    REF Ref = (uint32)pCall->m_aIntegers[0];
    eInterestlevel l = (eInterestlevel)(uint32)pCall->m_aIntegers[1];
    Zhm3Actor__Releasetension(Ref, l);
}

static void ScriptThunk_Zhm3Actor__Getmaxneed(ScriptCall *pCall)
{
    REF Ref = (uint32)pCall->m_aIntegers[0];
    float min = pCall->m_aFloats[0];
    pCall->m_lResult = (uint32)(Zhm3Actor__Getmaxneed(Ref, min));
}

static void ScriptThunk_Zhm3Actor__Setneed(ScriptCall *pCall)
{
    REF Ref = (uint32)pCall->m_aIntegers[0];
    eNeed need = (eNeed)(uint32)pCall->m_aIntegers[1];
    float t = pCall->m_aFloats[0];
    Zhm3Actor__Setneed(Ref, need, t);
}

static void ScriptThunk_Zhm3Actor__Setneedtime(ScriptCall *pCall)
{
    REF Ref = (uint32)pCall->m_aIntegers[0];
    eNeed need = (eNeed)(uint32)pCall->m_aIntegers[1];
    float t = pCall->m_aFloats[0];
    Zhm3Actor__Setneedtime(Ref, need, t);
}

static void ScriptThunk_Zhm3Actor__Getneed(ScriptCall *pCall)
{
    REF Ref = (uint32)pCall->m_aIntegers[0];
    eNeed need = (eNeed)(uint32)pCall->m_aIntegers[1];
    pCall->m_fResult = Zhm3Actor__Getneed(Ref, need);
}

static void ScriptThunk_Zhm3Actor__Lockubanim(ScriptCall *pCall)
{
    REF Ref = (uint32)pCall->m_aIntegers[0];
    unsigned char bLock = (unsigned char)(uint32)pCall->m_aIntegers[1];
    Zhm3Actor__Lockubanim(Ref, bLock);
}

static void ScriptThunk_Zhm3Actor__Enableubholdanims(ScriptCall *pCall)
{
    REF Ref = (uint32)pCall->m_aIntegers[0];
    Zhm3Actor__Enableubholdanims(Ref);
}

static void ScriptThunk_Zhm3Actor__Disableubholdanims(ScriptCall *pCall)
{
    REF Ref = (uint32)pCall->m_aIntegers[0];
    Zhm3Actor__Disableubholdanims(Ref);
}

static void ScriptThunk_Zhm3Actor__Enableubholdanim(ScriptCall *pCall)
{
    REF Ref = (uint32)pCall->m_aIntegers[0];
    pCall->m_lResult = (uint32)(Zhm3Actor__Enableubholdanim(Ref));
}

static void ScriptThunk_Zhm3Actor__Isubanimlocked(ScriptCall *pCall)
{
    REF Ref = (uint32)pCall->m_aIntegers[0];
    pCall->m_lResult = (uint32)(Zhm3Actor__Isubanimlocked(Ref));
}

static void ScriptThunk_Zhm3Actor__Setscriptubanim(ScriptCall *pCall)
{
    REF Ref = (uint32)pCall->m_aIntegers[0];
    anim ubAnimvhIndex = (anim)(uint32)pCall->m_aIntegers[1];
    pCall->m_lResult = (uint32)(Zhm3Actor__Setscriptubanim(Ref, ubAnimvhIndex));
}

static void ScriptThunk_Zhm3Actor__Resetscriptubanim(ScriptCall *pCall)
{
    REF Ref = (uint32)pCall->m_aIntegers[0];
    Zhm3Actor__Resetscriptubanim(Ref);
}

static void ScriptThunk_Zhm3Actor__Playscriptubanim(ScriptCall *pCall)
{
    REF Ref = (uint32)pCall->m_aIntegers[0];
    anim ubAnimvhIndex = (anim)(uint32)pCall->m_aIntegers[1];
    unsigned char bMirror = (unsigned char)(uint32)pCall->m_aIntegers[2];
    pCall->m_lResult = (uint32)(Zhm3Actor__Playscriptubanim(Ref, ubAnimvhIndex, bMirror));
}

static void ScriptThunk_Zhm3Actor__Playscriptubanimloop(ScriptCall *pCall)
{
    REF Ref = (uint32)pCall->m_aIntegers[0];
    anim ubAnimvhIndex = (anim)(uint32)pCall->m_aIntegers[1];
    unsigned char bMirror = (unsigned char)(uint32)pCall->m_aIntegers[2];
    pCall->m_lResult = (uint32)(Zhm3Actor__Playscriptubanimloop(Ref, ubAnimvhIndex, bMirror));
}

static void ScriptThunk_Zhm3Actor__Stopscriptubanimplay(ScriptCall *pCall)
{
    REF Ref = (uint32)pCall->m_aIntegers[0];
    pCall->m_lResult = (uint32)(Zhm3Actor__Stopscriptubanimplay(Ref));
}

static void ScriptThunk_Zhm3Actor__Hasrunningubanim(ScriptCall *pCall)
{
    REF Ref = (uint32)pCall->m_aIntegers[0];
    pCall->m_lResult = (uint32)(Zhm3Actor__Hasrunningubanim(Ref));
}

static void ScriptThunk_Zhm3Actor__Setweapontemplate(ScriptCall *pCall)
{
    REF Ref = (uint32)pCall->m_aIntegers[0];
    REF rWeapon = (uint32)pCall->m_aIntegers[1];
    Zhm3Actor__Setweapontemplate(Ref, rWeapon);
}

static void ScriptThunk_Zhm3Actor__Getweapontemplate(ScriptCall *pCall)
{
    REF Ref = (uint32)pCall->m_aIntegers[0];
    pCall->m_lResult = ScriptNarrowRef(Zhm3Actor__Getweapontemplate(Ref), "Zhm3Actor__Getweapontemplate");
}

static void ScriptThunk_Zhm3Actor__Setweapon(ScriptCall *pCall)
{
    REF Ref = (uint32)pCall->m_aIntegers[0];
    REF rWeapon = (uint32)pCall->m_aIntegers[1];
    Zhm3Actor__Setweapon(Ref, rWeapon);
}

static void ScriptThunk_Zhm3Actor__Resetweapon(ScriptCall *pCall)
{
    REF Ref = (uint32)pCall->m_aIntegers[0];
    Zhm3Actor__Resetweapon(Ref);
}

static void ScriptThunk_Zhm3Actor__Getweapon(ScriptCall *pCall)
{
    REF Ref = (uint32)pCall->m_aIntegers[0];
    pCall->m_lResult = ScriptNarrowRef(Zhm3Actor__Getweapon(Ref), "Zhm3Actor__Getweapon");
}

static void ScriptThunk_Zhm3Actor__Setammoinweapon(ScriptCall *pCall)
{
    REF Ref = (uint32)pCall->m_aIntegers[0];
    int nShots = (int)(uint32)pCall->m_aIntegers[1];
    Zhm3Actor__Setammoinweapon(Ref, nShots);
}

static void ScriptThunk_Zhm3Actor__Pullweapon(ScriptCall *pCall)
{
    REF Ref = (uint32)pCall->m_aIntegers[0];
    Zhm3Actor__Pullweapon(Ref);
}

static void ScriptThunk_Zhm3Actor__Ownsownweapon(ScriptCall *pCall)
{
    REF Ref = (uint32)pCall->m_aIntegers[0];
    pCall->m_lResult = (uint32)(Zhm3Actor__Ownsownweapon(Ref));
}

static void ScriptThunk_Zhm3Actor__Isweapondrawn(ScriptCall *pCall)
{
    REF Ref = (uint32)pCall->m_aIntegers[0];
    pCall->m_lResult = (uint32)(Zhm3Actor__Isweapondrawn(Ref));
}

static void ScriptThunk_Zhm3Actor__Currentweaponcanbeholstered(ScriptCall *pCall)
{
    REF Ref = (uint32)pCall->m_aIntegers[0];
    pCall->m_lResult = (uint32)(Zhm3Actor__Currentweaponcanbeholstered(Ref));
}

static void ScriptThunk_Zhm3Actor__Holsterweapon(ScriptCall *pCall)
{
    REF Ref = (uint32)pCall->m_aIntegers[0];
    pCall->m_lResult = (uint32)(Zhm3Actor__Holsterweapon(Ref));
}

static void ScriptThunk_Zhm3Actor__Isholdingitem(ScriptCall *pCall)
{
    REF Ref = (uint32)pCall->m_aIntegers[0];
    pCall->m_lResult = (uint32)(Zhm3Actor__Isholdingitem(Ref));
}

static void ScriptThunk_Zhm3Actor__Hasfreehand(ScriptCall *pCall)
{
    REF Ref = (uint32)pCall->m_aIntegers[0];
    pCall->m_lResult = (uint32)(Zhm3Actor__Hasfreehand(Ref));
}

static void ScriptThunk_Zhm3Actor__Islinkactionrunning(ScriptCall *pCall)
{
    REF Ref = (uint32)pCall->m_aIntegers[0];
    pCall->m_lResult = (uint32)(Zhm3Actor__Islinkactionrunning(Ref));
}

static void ScriptThunk_Zhm3Actor__Putiteminrightpocket(ScriptCall *pCall)
{
    REF Ref = (uint32)pCall->m_aIntegers[0];
    REF rItem = (uint32)pCall->m_aIntegers[1];
    Zhm3Actor__Putiteminrightpocket(Ref, rItem);
}

static void ScriptThunk_Zhm3Actor__Putiteminleftpocket(ScriptCall *pCall)
{
    REF Ref = (uint32)pCall->m_aIntegers[0];
    REF rItem = (uint32)pCall->m_aIntegers[1];
    Zhm3Actor__Putiteminleftpocket(Ref, rItem);
}

static void ScriptThunk_Zhm3Actor__Pullitemfromrightpocket(ScriptCall *pCall)
{
    REF Ref = (uint32)pCall->m_aIntegers[0];
    REF rItem = (uint32)pCall->m_aIntegers[1];
    pCall->m_lResult = (uint32)(Zhm3Actor__Pullitemfromrightpocket(Ref, rItem));
}

static void ScriptThunk_Zhm3Actor__Pullitemfromleftpocket(ScriptCall *pCall)
{
    REF Ref = (uint32)pCall->m_aIntegers[0];
    REF rItem = (uint32)pCall->m_aIntegers[1];
    pCall->m_lResult = (uint32)(Zhm3Actor__Pullitemfromleftpocket(Ref, rItem));
}

static void ScriptThunk_Zhm3Actor__Setisholdingshootableiteml(ScriptCall *pCall)
{
    REF Ref = (uint32)pCall->m_aIntegers[0];
    unsigned char b = (unsigned char)(uint32)pCall->m_aIntegers[1];
    Zhm3Actor__Setisholdingshootableiteml(Ref, b);
}

static void ScriptThunk_Zhm3Actor__Setisholdingshootableitemr(ScriptCall *pCall)
{
    REF Ref = (uint32)pCall->m_aIntegers[0];
    unsigned char b = (unsigned char)(uint32)pCall->m_aIntegers[1];
    Zhm3Actor__Setisholdingshootableitemr(Ref, b);
}

static void ScriptThunk_Zhm3Actor__Makeitemvisible(ScriptCall *pCall)
{
    REF Ref = (uint32)pCall->m_aIntegers[0];
    REF rItem = (uint32)pCall->m_aIntegers[1];
    Zhm3Actor__Makeitemvisible(Ref, rItem);
}

static void ScriptThunk_Zhm3Actor__Makeiteminvisible(ScriptCall *pCall)
{
    REF Ref = (uint32)pCall->m_aIntegers[0];
    REF rItem = (uint32)pCall->m_aIntegers[1];
    Zhm3Actor__Makeiteminvisible(Ref, rItem);
}

static void ScriptThunk_Zhm3Actor__Makeactorvisible(ScriptCall *pCall)
{
    REF Ref = (uint32)pCall->m_aIntegers[0];
    REF rActor = (uint32)pCall->m_aIntegers[1];
    pCall->m_lResult = (uint32)(Zhm3Actor__Makeactorvisible(Ref, rActor));
}

static void ScriptThunk_Zhm3Actor__Makeactorinvisible(ScriptCall *pCall)
{
    REF Ref = (uint32)pCall->m_aIntegers[0];
    REF rActor = (uint32)pCall->m_aIntegers[1];
    pCall->m_lResult = (uint32)(Zhm3Actor__Makeactorinvisible(Ref, rActor));
}

static void ScriptThunk_Zhm3Actor__Removedecal(ScriptCall *pCall)
{
    REF Ref = (uint32)pCall->m_aIntegers[0];
    int id = (int)(uint32)pCall->m_aIntegers[1];
    Zhm3Actor__Removedecal(Ref, id);
}

static void ScriptThunk_Zhm3Actor__Setvisibletypes(ScriptCall *pCall)
{
    REF Ref = (uint32)pCall->m_aIntegers[0];
    int lVisibleTypes = (int)(uint32)pCall->m_aIntegers[1];
    pCall->m_lResult = (uint32)(Zhm3Actor__Setvisibletypes(Ref, lVisibleTypes));
}

static void ScriptThunk_Zhm3Actor__Getvisibletypes(ScriptCall *pCall)
{
    REF Ref = (uint32)pCall->m_aIntegers[0];
    pCall->m_lResult = (uint32)(Zhm3Actor__Getvisibletypes(Ref));
}

static void ScriptThunk_Zhm3Actor__Setseerblind(ScriptCall *pCall)
{
    REF Ref = (uint32)pCall->m_aIntegers[0];
    unsigned char b = (unsigned char)(uint32)pCall->m_aIntegers[1];
    Zhm3Actor__Setseerblind(Ref, b);
}

static void ScriptThunk_Zhm3Actor__Disablevision(ScriptCall *pCall)
{
    REF Ref = (uint32)pCall->m_aIntegers[0];
    REF rActor = (uint32)pCall->m_aIntegers[1];
    pCall->m_lResult = (uint32)(Zhm3Actor__Disablevision(Ref, rActor));
}

static void ScriptThunk_Zhm3Actor__Enablevision(ScriptCall *pCall)
{
    REF Ref = (uint32)pCall->m_aIntegers[0];
    REF rActor = (uint32)pCall->m_aIntegers[1];
    pCall->m_lResult = (uint32)(Zhm3Actor__Enablevision(Ref, rActor));
}

static void ScriptThunk_Zhm3Actor__Disablepickupclothes(ScriptCall *pCall)
{
    REF Ref = (uint32)pCall->m_aIntegers[0];
    REF rActor = (uint32)pCall->m_aIntegers[1];
    Zhm3Actor__Disablepickupclothes(Ref, rActor);
}

static void ScriptThunk_Zhm3Actor__Enablepickupclothes(ScriptCall *pCall)
{
    REF Ref = (uint32)pCall->m_aIntegers[0];
    REF rActor = (uint32)pCall->m_aIntegers[1];
    Zhm3Actor__Enablepickupclothes(Ref, rActor);
}

static void ScriptThunk_Zhm3Actor__Getvisibleprojectileweapons(ScriptCall *pCall)
{
    REF Ref = (uint32)pCall->m_aIntegers[0];
    uint32 *pArraySlot = (uint32 *)ScriptCallPointer(pCall, 1);
    int capacity = (int)(uint32)pCall->m_aIntegers[2];
    REF rInvalidWeapon = (uint32)pCall->m_aIntegers[3];
    REF aArray[SCRIPT_REF_ARRAY_LIMIT];
    int lArrayCount = ScriptRefArrayCount(capacity, "Zhm3Actor__Getvisibleprojectileweapons");
    ScriptRefsFromScript(aArray, pArraySlot, lArrayCount);
    int result = Zhm3Actor__Getvisibleprojectileweapons(Ref, aArray[0], capacity, rInvalidWeapon);
    ScriptRefsToScript(pArraySlot, aArray, lArrayCount, "Zhm3Actor__Getvisibleprojectileweapons");
    pCall->m_lResult = (uint32)(result);
}

static void ScriptThunk_Zhm3Actor__Isitemedible(ScriptCall *pCall)
{
    REF Ref = (uint32)pCall->m_aIntegers[0];
    REF rItem = (uint32)pCall->m_aIntegers[1];
    pCall->m_lResult = (uint32)(Zhm3Actor__Isitemedible(Ref, rItem));
}

static void ScriptThunk_Zhm3Actor__Isitemdrinkable(ScriptCall *pCall)
{
    REF Ref = (uint32)pCall->m_aIntegers[0];
    REF rItem = (uint32)pCall->m_aIntegers[1];
    pCall->m_lResult = (uint32)(Zhm3Actor__Isitemdrinkable(Ref, rItem));
}

static void ScriptThunk_Zhm3Actor__Getitemnumbitestotal(ScriptCall *pCall)
{
    REF Ref = (uint32)pCall->m_aIntegers[0];
    REF rItem = (uint32)pCall->m_aIntegers[1];
    pCall->m_lResult = (uint32)(Zhm3Actor__Getitemnumbitestotal(Ref, rItem));
}

static void ScriptThunk_Zhm3Actor__Getitemnumbites(ScriptCall *pCall)
{
    REF Ref = (uint32)pCall->m_aIntegers[0];
    REF rItem = (uint32)pCall->m_aIntegers[1];
    pCall->m_lResult = (uint32)(Zhm3Actor__Getitemnumbites(Ref, rItem));
}

static void ScriptThunk_Zhm3Actor__Removeitembite(ScriptCall *pCall)
{
    REF Ref = (uint32)pCall->m_aIntegers[0];
    REF rItem = (uint32)pCall->m_aIntegers[1];
    pCall->m_lResult = (uint32)(Zhm3Actor__Removeitembite(Ref, rItem));
}

static void ScriptThunk_Zhm3Actor__Restoreitembites(ScriptCall *pCall)
{
    REF Ref = (uint32)pCall->m_aIntegers[0];
    REF rItem = (uint32)pCall->m_aIntegers[1];
    int iNumBites = (int)(uint32)pCall->m_aIntegers[2];
    Zhm3Actor__Restoreitembites(Ref, rItem, iNumBites);
}

static void ScriptThunk_Zhm3Actor__Getiteminfectiontype(ScriptCall *pCall)
{
    REF Ref = (uint32)pCall->m_aIntegers[0];
    REF rItem = (uint32)pCall->m_aIntegers[1];
    pCall->m_lResult = (uint32)(Zhm3Actor__Getiteminfectiontype(Ref, rItem));
}

static void ScriptThunk_Zhm3Actor__Aimweaponatgeom(ScriptCall *pCall)
{
    REF Ref = (uint32)pCall->m_aIntegers[0];
    REF rGeom = (uint32)pCall->m_aIntegers[1];
    float aimTime = pCall->m_aFloats[0];
    Zhm3Actor__Aimweaponatgeom(Ref, rGeom, aimTime);
}

static void ScriptThunk_Zhm3Actor__Aimweaponatpos(ScriptCall *pCall)
{
    REF Ref = (uint32)pCall->m_aIntegers[0];
    v3 vPos = *(const v3 *)ScriptCallPointer(pCall, 1);
    float aimTime = pCall->m_aFloats[0];
    Zhm3Actor__Aimweaponatpos(Ref, vPos, aimTime);
}

static void ScriptThunk_Zhm3Actor__Fireweapon(ScriptCall *pCall)
{
    REF Ref = (uint32)pCall->m_aIntegers[0];
    unsigned char aim = (unsigned char)(uint32)pCall->m_aIntegers[1];
    float precision = pCall->m_aFloats[0];
    unsigned char bWantSoundEvents = (unsigned char)(uint32)pCall->m_aIntegers[2];
    Zhm3Actor__Fireweapon(Ref, aim, precision, bWantSoundEvents);
}

static void ScriptThunk_Zhm3Actor__Playfireweaponsound(ScriptCall *pCall)
{
    REF Ref = (uint32)pCall->m_aIntegers[0];
    REF rWeapon = (uint32)pCall->m_aIntegers[1];
    Zhm3Actor__Playfireweaponsound(Ref, rWeapon);
}

static void ScriptThunk_Zhm3Actor__M12_Albinofireweapon(ScriptCall *pCall)
{
    REF Ref = (uint32)pCall->m_aIntegers[0];
    unsigned char aim = (unsigned char)(uint32)pCall->m_aIntegers[1];
    float precision = pCall->m_aFloats[0];
    unsigned char bWantSoundEvents = (unsigned char)(uint32)pCall->m_aIntegers[2];
    Zhm3Actor__M12_Albinofireweapon(Ref, aim, precision, bWantSoundEvents);
}

static void ScriptThunk_Zhm3Actor__Triggerweaponpush(ScriptCall *pCall)
{
    REF Ref = (uint32)pCall->m_aIntegers[0];
    REF rWeapon = (uint32)pCall->m_aIntegers[1];
    pCall->m_lResult = (uint32)(Zhm3Actor__Triggerweaponpush(Ref, rWeapon));
}

static void ScriptThunk_Zhm3Actor__Isaiminposition(ScriptCall *pCall)
{
    REF Ref = (uint32)pCall->m_aIntegers[0];
    pCall->m_lResult = (uint32)(Zhm3Actor__Isaiminposition(Ref));
}

static void ScriptThunk_Zhm3Actor__Isaimingattarget(ScriptCall *pCall)
{
    REF Ref = (uint32)pCall->m_aIntegers[0];
    REF rTarget = (uint32)pCall->m_aIntegers[1];
    float precision = pCall->m_aFloats[0];
    uint32 *pRColiRefSlot = (uint32 *)ScriptCallPointer(pCall, 2);
    REF rColiRef = *pRColiRefSlot;
    v3 &vColiPos = *(v3 *)ScriptCallPointer(pCall, 3);
    unsigned char result = Zhm3Actor__Isaimingattarget(Ref, rTarget, precision, rColiRef, vColiPos);
    *pRColiRefSlot = ScriptNarrowRef(rColiRef, "Zhm3Actor__Isaimingattarget");
    pCall->m_lResult = (uint32)(result);
}

static void ScriptThunk_Zhm3Actor__Reloadweapon(ScriptCall *pCall)
{
    REF Ref = (uint32)pCall->m_aIntegers[0];
    unsigned char forceReload = (unsigned char)(uint32)pCall->m_aIntegers[1];
    pCall->m_lResult = (uint32)(Zhm3Actor__Reloadweapon(Ref, forceReload));
}

static void ScriptThunk_Zhm3Actor__Numberofshotsleft(ScriptCall *pCall)
{
    REF Ref = (uint32)pCall->m_aIntegers[0];
    pCall->m_lResult = (uint32)(Zhm3Actor__Numberofshotsleft(Ref));
}

static void ScriptThunk_Zhm3Actor__Isbodyknownandunchanged(ScriptCall *pCall)
{
    REF Ref = (uint32)pCall->m_aIntegers[0];
    REF rBody = (uint32)pCall->m_aIntegers[1];
    pCall->m_lResult = (uint32)(Zhm3Actor__Isbodyknownandunchanged(Ref, rBody));
}

static void ScriptThunk_Zhm3Actor__Registerdeadbody(ScriptCall *pCall)
{
    REF Ref = (uint32)pCall->m_aIntegers[0];
    REF rBody = (uint32)pCall->m_aIntegers[1];
    Zhm3Actor__Registerdeadbody(Ref, rBody);
}

static void ScriptThunk_Zhm3Actor__Isobjectvisible(ScriptCall *pCall)
{
    REF Ref = (uint32)pCall->m_aIntegers[0];
    REF rObj = (uint32)pCall->m_aIntegers[1];
    pCall->m_lResult = (uint32)(Zhm3Actor__Isobjectvisible(Ref, rObj));
}

static void ScriptThunk_Zhm3Actor__Objectisinfront(ScriptCall *pCall)
{
    REF Ref = (uint32)pCall->m_aIntegers[0];
    REF rObj = (uint32)pCall->m_aIntegers[1];
    pCall->m_lResult = (uint32)(Zhm3Actor__Objectisinfront(Ref, rObj));
}

static void ScriptThunk_Zhm3Actor__Chkcolibeforeactor(ScriptCall *pCall)
{
    REF Ref = (uint32)pCall->m_aIntegers[0];
    float fDist = pCall->m_aFloats[0];
    float fLength = pCall->m_aFloats[1];
    v3 &colipoint = *(v3 *)ScriptCallPointer(pCall, 1);
    pCall->m_fResult = Zhm3Actor__Chkcolibeforeactor(Ref, fDist, fLength, colipoint);
}

static void ScriptThunk_Zhm3Actor__Isitemininventory(ScriptCall *pCall)
{
    REF Ref = (uint32)pCall->m_aIntegers[0];
    const char *sTemplateName = (const char *)ScriptCallPointer(pCall, 1);
    pCall->m_lResult = ScriptNarrowRef(Zhm3Actor__Isitemininventory(Ref, sTemplateName), "Zhm3Actor__Isitemininventory");
}

static void ScriptThunk_Zhm3Actor__Additemtoinventory(ScriptCall *pCall)
{
    REF Ref = (uint32)pCall->m_aIntegers[0];
    REF rItem = (uint32)pCall->m_aIntegers[1];
    pCall->m_lResult = (uint32)(Zhm3Actor__Additemtoinventory(Ref, rItem));
}

static void ScriptThunk_Zhm3Actor__Removeitemfrominventory(ScriptCall *pCall)
{
    REF Ref = (uint32)pCall->m_aIntegers[0];
    REF rItem = (uint32)pCall->m_aIntegers[1];
    pCall->m_lResult = (uint32)(Zhm3Actor__Removeitemfrominventory(Ref, rItem));
}

static void ScriptThunk_Zhm3Actor__Dumpinventorytoground(ScriptCall *pCall)
{
    REF Ref = (uint32)pCall->m_aIntegers[0];
    Zhm3Actor__Dumpinventorytoground(Ref);
}

static void ScriptThunk_Zhm3Actor__Undress(ScriptCall *pCall)
{
    REF Ref = (uint32)pCall->m_aIntegers[0];
    pCall->m_lResult = ScriptNarrowRef(Zhm3Actor__Undress(Ref), "Zhm3Actor__Undress");
}

static void ScriptThunk_Zhm3Actor__Dress(ScriptCall *pCall)
{
    REF Ref = (uint32)pCall->m_aIntegers[0];
    REF rBundle = (uint32)pCall->m_aIntegers[1];
    pCall->m_lResult = (uint32)(Zhm3Actor__Dress(Ref, rBundle));
}

static void ScriptThunk_Zhm3Actor__Dialoglisten(ScriptCall *pCall)
{
    REF Ref = (uint32)pCall->m_aIntegers[0];
    Zhm3Actor__Dialoglisten(Ref);
}

static void ScriptThunk_Zhm3Actor__Dialogtalk(ScriptCall *pCall)
{
    REF Ref = (uint32)pCall->m_aIntegers[0];
    Zhm3Actor__Dialogtalk(Ref);
}

static void ScriptThunk_Zhm3Actor__Throwknifeatref(ScriptCall *pCall)
{
    REF Ref = (uint32)pCall->m_aIntegers[0];
    REF rKnife = (uint32)pCall->m_aIntegers[1];
    REF rTarget = (uint32)pCall->m_aIntegers[2];
    Zhm3Actor__Throwknifeatref(Ref, rKnife, rTarget);
}

static void ScriptThunk_Zhm3Actor__Findsitdowngeom(ScriptCall *pCall)
{
    REF Ref = (uint32)pCall->m_aIntegers[0];
    v3 &vPos = *(v3 *)ScriptCallPointer(pCall, 1);
    v3 &vDir = *(v3 *)ScriptCallPointer(pCall, 2);
    int &iIsBarChair = *(int *)ScriptCallPointer(pCall, 3);
    int iSitDirection = (int)(uint32)pCall->m_aIntegers[4];
    REF rGeom = (uint32)pCall->m_aIntegers[5];
    pCall->m_lResult = (uint32)(Zhm3Actor__Findsitdowngeom(Ref, vPos, vDir, iIsBarChair, iSitDirection, rGeom));
}

static void ScriptThunk_Zhm3Actor__Sitdown(ScriptCall *pCall)
{
    REF Ref = (uint32)pCall->m_aIntegers[0];
    anim avhIndexSitdown = (anim)(uint32)pCall->m_aIntegers[1];
    unsigned char bMirror = (unsigned char)(uint32)pCall->m_aIntegers[2];
    pCall->m_lResult = (uint32)(Zhm3Actor__Sitdown(Ref, avhIndexSitdown, bMirror));
}

static void ScriptThunk_Zhm3Actor__Sitdowninstant(ScriptCall *pCall)
{
    REF Ref = (uint32)pCall->m_aIntegers[0];
    anim avhIndexSitdown = (anim)(uint32)pCall->m_aIntegers[1];
    unsigned char bMirror = (unsigned char)(uint32)pCall->m_aIntegers[2];
    pCall->m_lResult = (uint32)(Zhm3Actor__Sitdowninstant(Ref, avhIndexSitdown, bMirror));
}

static void ScriptThunk_Zhm3Actor__Movechairifapplicable(ScriptCall *pCall)
{
    REF Ref = (uint32)pCall->m_aIntegers[0];
    anim avhIndex = (anim)(uint32)pCall->m_aIntegers[1];
    unsigned char bReset = (unsigned char)(uint32)pCall->m_aIntegers[2];
    pCall->m_lResult = (uint32)(Zhm3Actor__Movechairifapplicable(Ref, avhIndex, bReset));
}

static void ScriptThunk_Zhm3Actor__Movechair(ScriptCall *pCall)
{
    REF Ref = (uint32)pCall->m_aIntegers[0];
    anim avhIndex = (anim)(uint32)pCall->m_aIntegers[1];
    unsigned char bReset = (unsigned char)(uint32)pCall->m_aIntegers[2];
    Zhm3Actor__Movechair(Ref, avhIndex, bReset);
}

static void ScriptThunk_Zhm3Actor__Situp(ScriptCall *pCall)
{
    REF Ref = (uint32)pCall->m_aIntegers[0];
    Zhm3Actor__Situp(Ref);
}

static void ScriptThunk_Zhm3Actor__Findliedowngeom(ScriptCall *pCall)
{
    REF Ref = (uint32)pCall->m_aIntegers[0];
    v3 &vPos = *(v3 *)ScriptCallPointer(pCall, 1);
    v3 &vDir = *(v3 *)ScriptCallPointer(pCall, 2);
    unsigned char bFromLeft = (unsigned char)(uint32)pCall->m_aIntegers[3];
    pCall->m_lResult = (uint32)(Zhm3Actor__Findliedowngeom(Ref, vPos, vDir, bFromLeft));
}

static void ScriptThunk_Zhm3Actor__Liedown(ScriptCall *pCall)
{
    REF Ref = (uint32)pCall->m_aIntegers[0];
    unsigned char bFromLeft = (unsigned char)(uint32)pCall->m_aIntegers[1];
    pCall->m_lResult = (uint32)(Zhm3Actor__Liedown(Ref, bFromLeft));
}

static void ScriptThunk_Zhm3Actor__Findlightswitch(ScriptCall *pCall)
{
    REF Ref = (uint32)pCall->m_aIntegers[0];
    pCall->m_lResult = ScriptNarrowRef(Zhm3Actor__Findlightswitch(Ref), "Zhm3Actor__Findlightswitch");
}

static void ScriptThunk_Zhm3Actor__Togglelightswitch(ScriptCall *pCall)
{
    REF Ref = (uint32)pCall->m_aIntegers[0];
    REF rSwitch = (uint32)pCall->m_aIntegers[1];
    unsigned char bOn = (unsigned char)(uint32)pCall->m_aIntegers[2];
    Zhm3Actor__Togglelightswitch(Ref, rSwitch, bOn);
}

static void ScriptThunk_Zhm3Actor__Getlightswitchstate(ScriptCall *pCall)
{
    REF Ref = (uint32)pCall->m_aIntegers[0];
    REF rSwitch = (uint32)pCall->m_aIntegers[1];
    pCall->m_lResult = (uint32)(Zhm3Actor__Getlightswitchstate(Ref, rSwitch));
}

static void ScriptThunk_Zhm3Actor__Getbodyposition(ScriptCall *pCall)
{
    REF Ref = (uint32)pCall->m_aIntegers[0];
    pCall->m_lResult = (uint32)(Zhm3Actor__Getbodyposition(Ref));
}

static void ScriptThunk_Zhm3Actor__Setbodyposition(ScriptCall *pCall)
{
    REF Ref = (uint32)pCall->m_aIntegers[0];
    int iBodyPosition = (int)(uint32)pCall->m_aIntegers[1];
    Zhm3Actor__Setbodyposition(Ref, iBodyPosition);
}

static void ScriptThunk_Zhm3Actor__Setbodypositionunknown(ScriptCall *pCall)
{
    REF Ref = (uint32)pCall->m_aIntegers[0];
    Zhm3Actor__Setbodypositionunknown(Ref);
}

static void ScriptThunk_Zhm3Actor__Setbodypositionnormal(ScriptCall *pCall)
{
    REF Ref = (uint32)pCall->m_aIntegers[0];
    Zhm3Actor__Setbodypositionnormal(Ref);
}

static void ScriptThunk_Zhm3Actor__Sethmescort(ScriptCall *pCall)
{
    REF Ref = (uint32)pCall->m_aIntegers[0];
    REF rEscort = (uint32)pCall->m_aIntegers[1];
    Zhm3Actor__Sethmescort(Ref, rEscort);
}

static void ScriptThunk_Zhm3Actor__Gethmescort(ScriptCall *pCall)
{
    REF Ref = (uint32)pCall->m_aIntegers[0];
    pCall->m_lResult = ScriptNarrowRef(Zhm3Actor__Gethmescort(Ref), "Zhm3Actor__Gethmescort");
}

static void ScriptThunk_Zhm3Actor__Playsound(ScriptCall *pCall)
{
    REF Ref = (uint32)pCall->m_aIntegers[0];
    eAudioEvent eEvent = (eAudioEvent)(uint32)pCall->m_aIntegers[1];
    Zhm3Actor__Playsound(Ref, eEvent);
}

static void ScriptThunk_Zhm3Actor__Isweaponallowed(ScriptCall *pCall)
{
    REF Ref = (uint32)pCall->m_aIntegers[0];
    REF rWeaponTemplate = (uint32)pCall->m_aIntegers[1];
    pCall->m_lResult = (uint32)(Zhm3Actor__Isweaponallowed(Ref, rWeaponTemplate));
}

static void ScriptThunk_Zhm3Actor__Isweaponfoundathitman(ScriptCall *pCall)
{
    REF Ref = (uint32)pCall->m_aIntegers[0];
    pCall->m_lResult = (uint32)(Zhm3Actor__Isweaponfoundathitman(Ref));
}

static void ScriptThunk_Zhm3Actor__Transferhitmanweaponstoactor(ScriptCall *pCall)
{
    REF Ref = (uint32)pCall->m_aIntegers[0];
    pCall->m_lResult = ScriptNarrowRef(Zhm3Actor__Transferhitmanweaponstoactor(Ref), "Zhm3Actor__Transferhitmanweaponstoactor");
}

static void ScriptThunk_Zhm3Actor__Isonback(ScriptCall *pCall)
{
    REF Ref = (uint32)pCall->m_aIntegers[0];
    pCall->m_lResult = (uint32)(Zhm3Actor__Isonback(Ref));
}

static void ScriptThunk_Zhm3Actor__Setneardeath(ScriptCall *pCall)
{
    REF Ref = (uint32)pCall->m_aIntegers[0];
    unsigned char bOnOff = (unsigned char)(uint32)pCall->m_aIntegers[1];
    Zhm3Actor__Setneardeath(Ref, bOnOff);
}

static void ScriptThunk_Zhm3Actor__Dropbloodstain(ScriptCall *pCall)
{
    REF Ref = (uint32)pCall->m_aIntegers[0];
    Zhm3Actor__Dropbloodstain(Ref);
}

static void ScriptThunk_Zhm3Actor__Activatebloodspurt(ScriptCall *pCall)
{
    REF Ref = (uint32)pCall->m_aIntegers[0];
    int iBoneId = (int)(uint32)pCall->m_aIntegers[1];
    v3 &vSpurtDir = *(v3 *)ScriptCallPointer(pCall, 2);
    Zhm3Actor__Activatebloodspurt(Ref, iBoneId, vSpurtDir);
}

static void ScriptThunk_Zhm3Actor__Wantbloodstain(ScriptCall *pCall)
{
    REF Ref = (uint32)pCall->m_aIntegers[0];
    unsigned char bWantIt = (unsigned char)(uint32)pCall->m_aIntegers[1];
    Zhm3Actor__Wantbloodstain(Ref, bWantIt);
}

static void ScriptThunk_Zhm3Actor__Setwantbloodonhit(ScriptCall *pCall)
{
    REF Ref = (uint32)pCall->m_aIntegers[0];
    unsigned char bWantIt = (unsigned char)(uint32)pCall->m_aIntegers[1];
    Zhm3Actor__Setwantbloodonhit(Ref, bWantIt);
}

static void ScriptThunk_Zhm3Actor__Isactor(ScriptCall *pCall)
{
    REF Ref = (uint32)pCall->m_aIntegers[0];
    REF rObj = (uint32)pCall->m_aIntegers[1];
    pCall->m_lResult = (uint32)(Zhm3Actor__Isactor(Ref, rObj));
}

static void ScriptThunk_Zhm3Actor__Ishitmandraggingactor(ScriptCall *pCall)
{
    REF Ref = (uint32)pCall->m_aIntegers[0];
    REF rObj = (uint32)pCall->m_aIntegers[1];
    pCall->m_lResult = (uint32)(Zhm3Actor__Ishitmandraggingactor(Ref, rObj));
}

static void ScriptThunk_Zhm3Actor__Iswearingclothes(ScriptCall *pCall)
{
    REF Ref = (uint32)pCall->m_aIntegers[0];
    REF rObj = (uint32)pCall->m_aIntegers[1];
    pCall->m_lResult = (uint32)(Zhm3Actor__Iswearingclothes(Ref, rObj));
}

static void ScriptThunk_Zhm3Actor__Getoriginalsuit(ScriptCall *pCall)
{
    REF Ref = (uint32)pCall->m_aIntegers[0];
    REF rActor = (uint32)pCall->m_aIntegers[1];
    pCall->m_lResult = ScriptNarrowRef(Zhm3Actor__Getoriginalsuit(Ref, rActor), "Zhm3Actor__Getoriginalsuit");
}

static void ScriptThunk_Zhm3Actor__Getflankingpos(ScriptCall *pCall)
{
    REF Ref = (uint32)pCall->m_aIntegers[0];
    REF rTarget = (uint32)pCall->m_aIntegers[1];
    eDirection dir = (eDirection)(uint32)pCall->m_aIntegers[2];
    v3 &pos = *(v3 *)ScriptCallPointer(pCall, 3);
    pCall->m_lResult = (uint32)(Zhm3Actor__Getflankingpos(Ref, rTarget, dir, pos));
}

static void ScriptThunk_Zhm3Actor__Getbodycheckposdir(ScriptCall *pCall)
{
    REF Ref = (uint32)pCall->m_aIntegers[0];
    REF rActor = (uint32)pCall->m_aIntegers[1];
    v3 &pos = *(v3 *)ScriptCallPointer(pCall, 2);
    v3 &dir = *(v3 *)ScriptCallPointer(pCall, 3);
    pCall->m_lResult = (uint32)(Zhm3Actor__Getbodycheckposdir(Ref, rActor, pos, dir));
}

static void ScriptThunk_Zhm3Actor__Getposonpath(ScriptCall *pCall)
{
    REF Ref = (uint32)pCall->m_aIntegers[0];
    REF rActor = (uint32)pCall->m_aIntegers[1];
    float fDist = pCall->m_aFloats[0];
    v3 &pos = *(v3 *)ScriptCallPointer(pCall, 2);
    Zhm3Actor__Getposonpath(Ref, rActor, fDist, pos);
}

static void ScriptThunk_Zhm3Actor__Blowhitmandisguise(ScriptCall *pCall)
{
    REF Ref = (uint32)pCall->m_aIntegers[0];
    Zhm3Actor__Blowhitmandisguise(Ref);
}

static void ScriptThunk_Zhm3Actor__Generateaudioevent(ScriptCall *pCall)
{
    REF Ref = (uint32)pCall->m_aIntegers[0];
    eAudioEvent AudioEvent = (eAudioEvent)(uint32)pCall->m_aIntegers[1];
    Zhm3Actor__Generateaudioevent(Ref, AudioEvent);
}

static void ScriptThunk_Zhm3Actor__Playactorspeech(ScriptCall *pCall)
{
    REF Ref = (uint32)pCall->m_aIntegers[0];
    eAudioType type = (eAudioType)(uint32)pCall->m_aIntegers[1];
    eAudioEvent ev = (eAudioEvent)(uint32)pCall->m_aIntegers[2];
    Zhm3Actor__Playactorspeech(Ref, type, ev);
}

static void ScriptThunk_Zhm3Actor__Playresourceasspeech(ScriptCall *pCall)
{
    REF Ref = (uint32)pCall->m_aIntegers[0];
    int lResource = (int)(uint32)pCall->m_aIntegers[1];
    pCall->m_lResult = (uint32)(Zhm3Actor__Playresourceasspeech(Ref, lResource));
}

static void ScriptThunk_Zhm3Actor__Playlocaleresourceasspeech(ScriptCall *pCall)
{
    REF Ref = (uint32)pCall->m_aIntegers[0];
    const char *sLocaleId = (const char *)ScriptCallPointer(pCall, 1);
    pCall->m_lResult = (uint32)(Zhm3Actor__Playlocaleresourceasspeech(Ref, sLocaleId));
}

static void ScriptThunk_Zhm3Actor__Getlocalesoundresource(ScriptCall *pCall)
{
    REF Ref = (uint32)pCall->m_aIntegers[0];
    const char *sLocaleId = (const char *)ScriptCallPointer(pCall, 1);
    pCall->m_lResult = (uint32)(Zhm3Actor__Getlocalesoundresource(Ref, sLocaleId));
}

static void ScriptThunk_Zhm3Actor__Playrandomlocaleresourceasspeech(ScriptCall *pCall)
{
    REF Ref = (uint32)pCall->m_aIntegers[0];
    const char *sLocaleId = (const char *)ScriptCallPointer(pCall, 1);
    pCall->m_lResult = (uint32)(Zhm3Actor__Playrandomlocaleresourceasspeech(Ref, sLocaleId));
}

static void ScriptThunk_Zhm3Actor__Isspeechplaying(ScriptCall *pCall)
{
    REF Ref = (uint32)pCall->m_aIntegers[0];
    pCall->m_lResult = (uint32)(Zhm3Actor__Isspeechplaying(Ref));
}

static void ScriptThunk_Zhm3Actor__Stopspeech(ScriptCall *pCall)
{
    REF Ref = (uint32)pCall->m_aIntegers[0];
    Zhm3Actor__Stopspeech(Ref);
}

static void ScriptThunk_Zhm3Actor__Bite(ScriptCall *pCall)
{
    REF Ref = (uint32)pCall->m_aIntegers[0];
    anim avhIndex = (anim)(uint32)pCall->m_aIntegers[1];
    v3 pos = *(const v3 *)ScriptCallPointer(pCall, 2);
    v3 dir = *(const v3 *)ScriptCallPointer(pCall, 3);
    float frame = pCall->m_aFloats[0];
    float damage = pCall->m_aFloats[1];
    Zhm3Actor__Bite(Ref, avhIndex, pos, dir, frame, damage);
}

static void ScriptThunk_Zhm3Actor__Punch(ScriptCall *pCall)
{
    REF Ref = (uint32)pCall->m_aIntegers[0];
    Zhm3Actor__Punch(Ref);
}

static void ScriptThunk_Zhm3Actor__Stungunattack(ScriptCall *pCall)
{
    REF Ref = (uint32)pCall->m_aIntegers[0];
    Zhm3Actor__Stungunattack(Ref);
}

static void ScriptThunk_Zhm3Actor__Activaterigidbody(ScriptCall *pCall)
{
    REF Ref = (uint32)pCall->m_aIntegers[0];
    Zhm3Actor__Activaterigidbody(Ref);
}

static void ScriptThunk_Zhm3Actor__Userigidbodyonpush(ScriptCall *pCall)
{
    REF Ref = (uint32)pCall->m_aIntegers[0];
    unsigned char bOnOff = (unsigned char)(uint32)pCall->m_aIntegers[1];
    Zhm3Actor__Userigidbodyonpush(Ref, bOnOff);
}

static void ScriptThunk_Zhm3Actor__Useubragdoll(ScriptCall *pCall)
{
    REF Ref = (uint32)pCall->m_aIntegers[0];
    unsigned char bOnOff = (unsigned char)(uint32)pCall->m_aIntegers[1];
    Zhm3Actor__Useubragdoll(Ref, bOnOff);
}

static void ScriptThunk_Zhm3Actor__Dragbody(ScriptCall *pCall)
{
    REF Ref = (uint32)pCall->m_aIntegers[0];
    REF rBody = (uint32)pCall->m_aIntegers[1];
    Zhm3Actor__Dragbody(Ref, rBody);
}

static void ScriptThunk_Zhm3Actor__Actorbeingpushed(ScriptCall *pCall)
{
    REF Ref = (uint32)pCall->m_aIntegers[0];
    pCall->m_lResult = (uint32)(Zhm3Actor__Actorbeingpushed(Ref));
}

static void ScriptThunk_Zhm3Actor__Isactorbeingkilled(ScriptCall *pCall)
{
    REF Ref = (uint32)pCall->m_aIntegers[0];
    REF rActor = (uint32)pCall->m_aIntegers[1];
    pCall->m_lResult = (uint32)(Zhm3Actor__Isactorbeingkilled(Ref, rActor));
}

static void ScriptThunk_Zhm3Actor__Changeintobodybag(ScriptCall *pCall)
{
    REF Ref = (uint32)pCall->m_aIntegers[0];
    REF rBody = (uint32)pCall->m_aIntegers[1];
    Zhm3Actor__Changeintobodybag(Ref, rBody);
}

static void ScriptThunk_Zhm3Actor__Isbodybag(ScriptCall *pCall)
{
    REF Ref = (uint32)pCall->m_aIntegers[0];
    REF rBody = (uint32)pCall->m_aIntegers[1];
    pCall->m_lResult = (uint32)(Zhm3Actor__Isbodybag(Ref, rBody));
}

static void ScriptThunk_Zhm3Actor__Maybebodybagged(ScriptCall *pCall)
{
    REF Ref = (uint32)pCall->m_aIntegers[0];
    REF rBody = (uint32)pCall->m_aIntegers[1];
    pCall->m_lResult = (uint32)(Zhm3Actor__Maybebodybagged(Ref, rBody));
}

static void ScriptThunk_Zhm3Actor__Setmaybebodybagged(ScriptCall *pCall)
{
    REF Ref = (uint32)pCall->m_aIntegers[0];
    unsigned char bOnOff = (unsigned char)(uint32)pCall->m_aIntegers[1];
    Zhm3Actor__Setmaybebodybagged(Ref, bOnOff);
}

static void ScriptThunk_Zhm3Actor__Setignorehelprequests(ScriptCall *pCall)
{
    REF Ref = (uint32)pCall->m_aIntegers[0];
    unsigned char bOnOff = (unsigned char)(uint32)pCall->m_aIntegers[1];
    Zhm3Actor__Setignorehelprequests(Ref, bOnOff);
}

static void ScriptThunk_Zhm3Actor__Setissearching(ScriptCall *pCall)
{
    REF Ref = (uint32)pCall->m_aIntegers[0];
    unsigned char bOnOff = (unsigned char)(uint32)pCall->m_aIntegers[1];
    Zhm3Actor__Setissearching(Ref, bOnOff);
}

static void ScriptThunk_Zhm3Actor__Disabledrag(ScriptCall *pCall)
{
    REF Ref = (uint32)pCall->m_aIntegers[0];
    REF rBody = (uint32)pCall->m_aIntegers[1];
    Zhm3Actor__Disabledrag(Ref, rBody);
}

static void ScriptThunk_Zhm3Actor__Getnumberofavailableragdolls(ScriptCall *pCall)
{
    REF Ref = (uint32)pCall->m_aIntegers[0];
    pCall->m_lResult = (uint32)(Zhm3Actor__Getnumberofavailableragdolls(Ref));
}

static void ScriptThunk_Zhm3Actor__Setactorspecies(ScriptCall *pCall)
{
    REF Ref = (uint32)pCall->m_aIntegers[0];
    int i = (int)(uint32)pCall->m_aIntegers[1];
    Zhm3Actor__Setactorspecies(Ref, i);
}

static void ScriptThunk_Zhm3Actor__Sendeventtoactorswithinbox(ScriptCall *pCall)
{
    REF Ref = (uint32)pCall->m_aIntegers[0];
    ScriptPayload rEventPayload;
    ZSC_EVENT rEvent = ScriptEventFromCall(pCall, 1);
    rEvent.pData = ScriptPayloadFromScript(rEvent.zmsg, rEvent.pData, &rEventPayload);
    REF rBox = (uint32)pCall->m_aIntegers[2];
    Zhm3Actor__Sendeventtoactorswithinbox(Ref, rEvent, rBox);
    ScriptPayloadBackToScript(&rEventPayload);
}

static void ScriptThunk_Zhm3Actor__Playanimwithcamerabone(ScriptCall *pCall)
{
    REF Ref = (uint32)pCall->m_aIntegers[0];
    anim avhIndex = (anim)(uint32)pCall->m_aIntegers[1];
    pCall->m_lResult = (uint32)(Zhm3Actor__Playanimwithcamerabone(Ref, avhIndex));
}

static void ScriptThunk_Zhm3Actor__Findclosestcharactertype(ScriptCall *pCall)
{
    REF Ref = (uint32)pCall->m_aIntegers[0];
    int charMask = (int)(uint32)pCall->m_aIntegers[1];
    v3 vDir = *(const v3 *)ScriptCallPointer(pCall, 2);
    float maxDistance = pCall->m_aFloats[0];
    pCall->m_lResult = ScriptNarrowRef(Zhm3Actor__Findclosestcharactertype(Ref, charMask, vDir, maxDistance), "Zhm3Actor__Findclosestcharactertype");
}

static void ScriptThunk_Zhm3Actor__Disableragdollanddieanim(ScriptCall *pCall)
{
    REF Ref = (uint32)pCall->m_aIntegers[0];
    Zhm3Actor__Disableragdollanddieanim(Ref);
}

static void ScriptThunk_Zhm3Actor__Dummy(ScriptCall *pCall)
{
    REF Ref = (uint32)pCall->m_aIntegers[0];
    Zhm3Actor__Dummy(Ref);
}

static void ScriptThunk_Zhm3Actor__Repairutilbox(ScriptCall *pCall)
{
    REF Ref = (uint32)pCall->m_aIntegers[0];
    REF rUtilBox = (uint32)pCall->m_aIntegers[1];
    Zhm3Actor__Repairutilbox(Ref, rUtilBox);
}

static void ScriptThunk_Zhm3Actor__Terminatecurrentlnkaction(ScriptCall *pCall)
{
    REF Ref = (uint32)pCall->m_aIntegers[0];
    Zhm3Actor__Terminatecurrentlnkaction(Ref);
}

static void ScriptThunk_Zhm3Actor__Getsecuritydeviceloopingsound(ScriptCall *pCall)
{
    REF Ref = (uint32)pCall->m_aIntegers[0];
    REF rSecurityDevice = (uint32)pCall->m_aIntegers[1];
    pCall->m_lResult = (uint32)(Zhm3Actor__Getsecuritydeviceloopingsound(Ref, rSecurityDevice));
}

static void ScriptThunk_Zhm3Actor__Getsecuritydeviceweaponfoundsound(ScriptCall *pCall)
{
    REF Ref = (uint32)pCall->m_aIntegers[0];
    REF rSecurityDevice = (uint32)pCall->m_aIntegers[1];
    pCall->m_lResult = (uint32)(Zhm3Actor__Getsecuritydeviceweaponfoundsound(Ref, rSecurityDevice));
}

static void ScriptThunk_Zhm3Actor__Activateragdollnextframe(ScriptCall *pCall)
{
    REF Ref = (uint32)pCall->m_aIntegers[0];
    Zhm3Actor__Activateragdollnextframe(Ref);
}

static void ScriptThunk_Zhm3Actor__Activateragdoll(ScriptCall *pCall)
{
    REF Ref = (uint32)pCall->m_aIntegers[0];
    pCall->m_lResult = (uint32)(Zhm3Actor__Activateragdoll(Ref));
}

static void ScriptThunk_Zhm3Actor__Hitragdoll(ScriptCall *pCall)
{
    REF Ref = (uint32)pCall->m_aIntegers[0];
    v3 position = *(const v3 *)ScriptCallPointer(pCall, 1);
    v3 direction = *(const v3 *)ScriptCallPointer(pCall, 2);
    float fForce = pCall->m_aFloats[0];
    Zhm3Actor__Hitragdoll(Ref, position, direction, fForce);
}

static void ScriptThunk_Zhm3Actor__Ishitmanvisible(ScriptCall *pCall)
{
    REF Ref = (uint32)pCall->m_aIntegers[0];
    pCall->m_lResult = (uint32)(Zhm3Actor__Ishitmanvisible(Ref));
}

static void ScriptThunk_Zhm3Actor__Setignoredisguise(ScriptCall *pCall)
{
    REF Ref = (uint32)pCall->m_aIntegers[0];
    unsigned char bValue = (unsigned char)(uint32)pCall->m_aIntegers[1];
    Zhm3Actor__Setignoredisguise(Ref, bValue);
}

static void ScriptThunk_Zhm3Actor__Isignoredisguise(ScriptCall *pCall)
{
    REF Ref = (uint32)pCall->m_aIntegers[0];
    pCall->m_lResult = (uint32)(Zhm3Actor__Isignoredisguise(Ref));
}

static void ScriptThunk_Zhm3Actor__Canplayanimpf(ScriptCall *pCall)
{
    REF Ref = (uint32)pCall->m_aIntegers[0];
    anim avhIndex = (anim)(uint32)pCall->m_aIntegers[1];
    int mode = (int)(uint32)pCall->m_aIntegers[2];
    pCall->m_lResult = (uint32)(Zhm3Actor__Canplayanimpf(Ref, avhIndex, mode));
}

static void ScriptThunk_Zhm3Actor__Setposdiractor(ScriptCall *pCall)
{
    REF Ref = (uint32)pCall->m_aIntegers[0];
    v3 &pos = *(v3 *)ScriptCallPointer(pCall, 1);
    v3 &dir = *(v3 *)ScriptCallPointer(pCall, 2);
    Zhm3Actor__Setposdiractor(Ref, pos, dir);
}

static void ScriptThunk_Zhm3Actor__Calculatestopdistancetoavoidobstacle(ScriptCall *pCall)
{
    REF Ref = (uint32)pCall->m_aIntegers[0];
    pCall->m_fResult = Zhm3Actor__Calculatestopdistancetoavoidobstacle(Ref);
}

static void ScriptThunk_Zhm3Actor__Setinterruptable(ScriptCall *pCall)
{
    REF Ref = (uint32)pCall->m_aIntegers[0];
    unsigned char v = (unsigned char)(uint32)pCall->m_aIntegers[1];
    Zhm3Actor__Setinterruptable(Ref, v);
}

static void ScriptThunk_Zhm3Actor__Positionlock(ScriptCall *pCall)
{
    REF Ref = (uint32)pCall->m_aIntegers[0];
    Zhm3Actor__Positionlock(Ref);
}

static void ScriptThunk_Zhm3Actor__Positionunlock(ScriptCall *pCall)
{
    REF Ref = (uint32)pCall->m_aIntegers[0];
    Zhm3Actor__Positionunlock(Ref);
}

static void ScriptThunk_Zhm3Actor__Isanimubanim(ScriptCall *pCall)
{
    REF Ref = (uint32)pCall->m_aIntegers[0];
    anim AnimvhIndex = (anim)(uint32)pCall->m_aIntegers[1];
    pCall->m_lResult = (uint32)(Zhm3Actor__Isanimubanim(Ref, AnimvhIndex));
}

static void ScriptThunk_Zhm3Actor__Getangletoactor2(ScriptCall *pCall)
{
    REF Ref = (uint32)pCall->m_aIntegers[0];
    REF rActor1 = (uint32)pCall->m_aIntegers[1];
    REF rActor2 = (uint32)pCall->m_aIntegers[2];
    pCall->m_fResult = Zhm3Actor__Getangletoactor2(Ref, rActor1, rActor2);
}

static void ScriptThunk_Zhm3Actor__Addmouthemitter(ScriptCall *pCall)
{
    REF Ref = (uint32)pCall->m_aIntegers[0];
    REF rEmitter = (uint32)pCall->m_aIntegers[1];
    Zhm3Actor__Addmouthemitter(Ref, rEmitter);
}

static void ScriptThunk_Zhm3Actor__Removemouthemitter(ScriptCall *pCall)
{
    REF Ref = (uint32)pCall->m_aIntegers[0];
    REF rEmitter = (uint32)pCall->m_aIntegers[1];
    Zhm3Actor__Removemouthemitter(Ref, rEmitter);
}

static void ScriptThunk_Zhm3Actor__Onpickupitem(ScriptCall *pCall)
{
    REF Ref = (uint32)pCall->m_aIntegers[0];
    REF rItem = (uint32)pCall->m_aIntegers[1];
    Zhm3Actor__Onpickupitem(Ref, rItem);
}

static void ScriptThunk_Zhm3Actor__Isenteringorleavingelevator(ScriptCall *pCall)
{
    REF Ref = (uint32)pCall->m_aIntegers[0];
    pCall->m_lResult = (uint32)(Zhm3Actor__Isenteringorleavingelevator(Ref));
}

static void ScriptThunk_Zhm3Actor__Isinorusingelevator(ScriptCall *pCall)
{
    REF Ref = (uint32)pCall->m_aIntegers[0];
    pCall->m_lResult = (uint32)(Zhm3Actor__Isinorusingelevator(Ref));
}

static void ScriptThunk_Zhm3Actor__Isinoutsidelocation(ScriptCall *pCall)
{
    REF Ref = (uint32)pCall->m_aIntegers[0];
    pCall->m_lResult = (uint32)(Zhm3Actor__Isinoutsidelocation(Ref));
}

static void ScriptThunk_Zhm3Actor__Isinelevator(ScriptCall *pCall)
{
    REF Ref = (uint32)pCall->m_aIntegers[0];
    pCall->m_lResult = ScriptNarrowRef(Zhm3Actor__Isinelevator(Ref), "Zhm3Actor__Isinelevator");
}

static void ScriptThunk_Zhm3Actor__Getelevatorhatchgeom(ScriptCall *pCall)
{
    REF Ref = (uint32)pCall->m_aIntegers[0];
    pCall->m_lResult = ScriptNarrowRef(Zhm3Actor__Getelevatorhatchgeom(Ref), "Zhm3Actor__Getelevatorhatchgeom");
}

static void ScriptThunk_Zhm3Actor__Broadcasttoothersinelevator(ScriptCall *pCall)
{
    REF Ref = (uint32)pCall->m_aIntegers[0];
    REF rElevator = (uint32)pCall->m_aIntegers[1];
    ScriptPayload rPayload;
    ZSC_EVENT r = ScriptEventFromCall(pCall, 2);
    r.pData = ScriptPayloadFromScript(r.zmsg, r.pData, &rPayload);
    Zhm3Actor__Broadcasttoothersinelevator(Ref, rElevator, r);
    ScriptPayloadBackToScript(&rPayload);
}

static void ScriptThunk_Zhm3Actor__Isaccidentkilled(ScriptCall *pCall)
{
    REF Ref = (uint32)pCall->m_aIntegers[0];
    pCall->m_lResult = (uint32)(Zhm3Actor__Isaccidentkilled(Ref));
}

static void ScriptThunk_Zhm3Actor__Ispointinsideelevatorarea(ScriptCall *pCall)
{
    REF Ref = (uint32)pCall->m_aIntegers[0];
    v3 vPos = *(const v3 *)ScriptCallPointer(pCall, 1);
    pCall->m_lResult = (uint32)(Zhm3Actor__Ispointinsideelevatorarea(Ref, vPos));
}

static void ScriptThunk_Zhm3Actor__Setsuspectedsuit(ScriptCall *pCall)
{
    REF Ref = (uint32)pCall->m_aIntegers[0];
    REF rSuit = (uint32)pCall->m_aIntegers[1];
    Zhm3Actor__Setsuspectedsuit(Ref, rSuit);
}

static void ScriptThunk_Zhm3Actor__Ishitmanhidingbehindnextdoor(ScriptCall *pCall)
{
    REF Ref = (uint32)pCall->m_aIntegers[0];
    uint32 *pRDoorSlot = (uint32 *)ScriptCallPointer(pCall, 1);
    REF rDoor = *pRDoorSlot;
    v3 &vDoorCorner = *(v3 *)ScriptCallPointer(pCall, 2);
    unsigned char result = Zhm3Actor__Ishitmanhidingbehindnextdoor(Ref, rDoor, vDoorCorner);
    *pRDoorSlot = ScriptNarrowRef(rDoor, "Zhm3Actor__Ishitmanhidingbehindnextdoor");
    pCall->m_lResult = (uint32)(result);
}

static void ScriptThunk_Zhm3Actor__Idlelookat(ScriptCall *pCall)
{
    REF Ref = (uint32)pCall->m_aIntegers[0];
    REF rLookAt = (uint32)pCall->m_aIntegers[1];
    Zhm3Actor__Idlelookat(Ref, rLookAt);
}

static void ScriptThunk_Zhm3Actor__Setdisableragdollforshots(ScriptCall *pCall)
{
    REF Ref = (uint32)pCall->m_aIntegers[0];
    unsigned char bDisable = (unsigned char)(uint32)pCall->m_aIntegers[1];
    Zhm3Actor__Setdisableragdollforshots(Ref, bDisable);
}

static void ScriptThunk_Zactor__Setscriptpaused(ScriptCall *pCall)
{
    REF Ref = (uint32)pCall->m_aIntegers[0];
    unsigned char b = (unsigned char)(uint32)pCall->m_aIntegers[1];
    Zactor__Setscriptpaused(Ref, b);
}

static void ScriptThunk_Zactor__Setmoveset(ScriptCall *pCall)
{
    REF Ref = (uint32)pCall->m_aIntegers[0];
    eMoveSet number = (eMoveSet)(uint32)pCall->m_aIntegers[1];
    int moveState = (int)(uint32)pCall->m_aIntegers[2];
    Zactor__Setmoveset(Ref, number, moveState);
}

static void ScriptThunk_Zactor__Stopmovementatdistance(ScriptCall *pCall)
{
    REF Ref = (uint32)pCall->m_aIntegers[0];
    float fDist = pCall->m_aFloats[0];
    Zactor__Stopmovementatdistance(Ref, fDist);
}

static void ScriptThunk_Zactor__Setmovespeedmultiplier(ScriptCall *pCall)
{
    REF Ref = (uint32)pCall->m_aIntegers[0];
    float speed = pCall->m_aFloats[0];
    Zactor__Setmovespeedmultiplier(Ref, speed);
}

static void ScriptThunk_Zactor__Getactorspeed(ScriptCall *pCall)
{
    REF Ref = (uint32)pCall->m_aIntegers[0];
    REF rActor = (uint32)pCall->m_aIntegers[1];
    pCall->m_fResult = Zactor__Getactorspeed(Ref, rActor);
}

static void ScriptThunk_Zactor__Dontstop(ScriptCall *pCall)
{
    REF Ref = (uint32)pCall->m_aIntegers[0];
    unsigned char b = (unsigned char)(uint32)pCall->m_aIntegers[1];
    Zactor__Dontstop(Ref, b);
}

static void ScriptThunk_Zactor__Movetoposq(ScriptCall *pCall)
{
    REF Ref = (uint32)pCall->m_aIntegers[0];
    v3 pos = *(const v3 *)ScriptCallPointer(pCall, 1);
    float speed = pCall->m_aFloats[0];
    eMoveSet moveSetID = (eMoveSet)(uint32)pCall->m_aIntegers[2];
    int moveState = (int)(uint32)pCall->m_aIntegers[3];
    pCall->m_lResult = (uint32)(Zactor__Movetoposq(Ref, pos, speed, moveSetID, moveState));
}

static void ScriptThunk_Zactor__Movetolocationq(ScriptCall *pCall)
{
    REF Ref = (uint32)pCall->m_aIntegers[0];
    REF refLocation = (uint32)pCall->m_aIntegers[1];
    float speed = pCall->m_aFloats[0];
    eMoveSet moveSetID = (eMoveSet)(uint32)pCall->m_aIntegers[2];
    int moveState = (int)(uint32)pCall->m_aIntegers[3];
    pCall->m_lResult = (uint32)(Zactor__Movetolocationq(Ref, refLocation, speed, moveSetID, moveState));
}

static void ScriptThunk_Zactor__Stoppath(ScriptCall *pCall)
{
    REF Ref = (uint32)pCall->m_aIntegers[0];
    Zactor__Stoppath(Ref);
}

static void ScriptThunk_Zactor__Setstopdistance(ScriptCall *pCall)
{
    REF Ref = (uint32)pCall->m_aIntegers[0];
    float d = pCall->m_aFloats[0];
    Zactor__Setstopdistance(Ref, d);
}

static void ScriptThunk_Zactor__Setpathnotify(ScriptCall *pCall)
{
    REF Ref = (uint32)pCall->m_aIntegers[0];
    float d = pCall->m_aFloats[0];
    Zactor__Setpathnotify(Ref, d);
}

static void ScriptThunk_Zactor__Setupdateposition(ScriptCall *pCall)
{
    REF Ref = (uint32)pCall->m_aIntegers[0];
    unsigned char b = (unsigned char)(uint32)pCall->m_aIntegers[1];
    Zactor__Setupdateposition(Ref, b);
}

static void ScriptThunk_Zactor__Lockmovement(ScriptCall *pCall)
{
    REF Ref = (uint32)pCall->m_aIntegers[0];
    Zactor__Lockmovement(Ref);
}

static void ScriptThunk_Zactor__Unlockmovement(ScriptCall *pCall)
{
    REF Ref = (uint32)pCall->m_aIntegers[0];
    Zactor__Unlockmovement(Ref);
}

static void ScriptThunk_Zactor__Clearreservation(ScriptCall *pCall)
{
    REF Ref = (uint32)pCall->m_aIntegers[0];
    Zactor__Clearreservation(Ref);
}

static void ScriptThunk_Zactor__Ignorereservations(ScriptCall *pCall)
{
    REF Ref = (uint32)pCall->m_aIntegers[0];
    Zactor__Ignorereservations(Ref);
}

static void ScriptThunk_Zactor__Usereservations(ScriptCall *pCall)
{
    REF Ref = (uint32)pCall->m_aIntegers[0];
    Zactor__Usereservations(Ref);
}

static void ScriptThunk_Zactor__Isragdollactive(ScriptCall *pCall)
{
    REF Ref = (uint32)pCall->m_aIntegers[0];
    REF rActor = (uint32)pCall->m_aIntegers[1];
    pCall->m_lResult = (uint32)(Zactor__Isragdollactive(Ref, rActor));
}

static void ScriptThunk_Zactor__Isdead(ScriptCall *pCall)
{
    REF Ref = (uint32)pCall->m_aIntegers[0];
    pCall->m_lResult = (uint32)(Zactor__Isdead(Ref));
}

static void ScriptThunk_Zactor__Isunconscious(ScriptCall *pCall)
{
    REF Ref = (uint32)pCall->m_aIntegers[0];
    pCall->m_lResult = (uint32)(Zactor__Isunconscious(Ref));
}

static void ScriptThunk_Zactor__Isawake(ScriptCall *pCall)
{
    REF Ref = (uint32)pCall->m_aIntegers[0];
    pCall->m_lResult = (uint32)(Zactor__Isawake(Ref));
}

static void ScriptThunk_Zactor__Getactorstate(ScriptCall *pCall)
{
    REF Ref = (uint32)pCall->m_aIntegers[0];
    pCall->m_lResult = (uint32)(Zactor__Getactorstate(Ref));
}

static void ScriptThunk_Zactor__Setawake(ScriptCall *pCall)
{
    REF Ref = (uint32)pCall->m_aIntegers[0];
    Zactor__Setawake(Ref);
}

static void ScriptThunk_Zactor__Setunconscious(ScriptCall *pCall)
{
    REF Ref = (uint32)pCall->m_aIntegers[0];
    Zactor__Setunconscious(Ref);
}

static void ScriptThunk_Zactor__Setsleeping(ScriptCall *pCall)
{
    REF Ref = (uint32)pCall->m_aIntegers[0];
    Zactor__Setsleeping(Ref);
}

static void ScriptThunk_Zactor__Setdead(ScriptCall *pCall)
{
    REF Ref = (uint32)pCall->m_aIntegers[0];
    Zactor__Setdead(Ref);
}

static void ScriptThunk_Zactor__Lookat(ScriptCall *pCall)
{
    REF Ref = (uint32)pCall->m_aIntegers[0];
    REF refObject = (uint32)pCall->m_aIntegers[1];
    Zactor__Lookat(Ref, refObject);
}

static void ScriptThunk_Zactor__Getlookat(ScriptCall *pCall)
{
    REF Ref = (uint32)pCall->m_aIntegers[0];
    pCall->m_lResult = ScriptNarrowRef(Zactor__Getlookat(Ref), "Zactor__Getlookat");
}

static void ScriptThunk_Zactor__Enablelookat(ScriptCall *pCall)
{
    REF Ref = (uint32)pCall->m_aIntegers[0];
    unsigned char bValue = (unsigned char)(uint32)pCall->m_aIntegers[1];
    Zactor__Enablelookat(Ref, bValue);
}

static void ScriptThunk_Zactor__Islookatenabled(ScriptCall *pCall)
{
    REF Ref = (uint32)pCall->m_aIntegers[0];
    pCall->m_lResult = (uint32)(Zactor__Islookatenabled(Ref));
}

static void ScriptThunk_Zactor__Setactorposdir(ScriptCall *pCall)
{
    REF Ref = (uint32)pCall->m_aIntegers[0];
    v3 pos = *(const v3 *)ScriptCallPointer(pCall, 1);
    v3 dir = *(const v3 *)ScriptCallPointer(pCall, 2);
    Zactor__Setactorposdir(Ref, pos, dir);
}

static void ScriptThunk_Zactor__Copytoref(ScriptCall *pCall)
{
    REF Ref = (uint32)pCall->m_aIntegers[0];
    REF rTarget = (uint32)pCall->m_aIntegers[1];
    Zactor__Copytoref(Ref, rTarget);
}

static void ScriptThunk_Zactor__Setvisfov(ScriptCall *pCall)
{
    REF Ref = (uint32)pCall->m_aIntegers[0];
    float fFOV = pCall->m_aFloats[0];
    Zactor__Setvisfov(Ref, fFOV);
}

static void ScriptThunk_Zactor__Isonstairs(ScriptCall *pCall)
{
    REF Ref = (uint32)pCall->m_aIntegers[0];
    pCall->m_lResult = (uint32)(Zactor__Isonstairs(Ref));
}

static void ScriptThunk_Zactor__Setshootintoground(ScriptCall *pCall)
{
    REF Ref = (uint32)pCall->m_aIntegers[0];
    unsigned char bOnOff = (unsigned char)(uint32)pCall->m_aIntegers[1];
    Zactor__Setshootintoground(Ref, bOnOff);
}

static void ScriptThunk_Zactor__Setshootintogroundinfullbody(ScriptCall *pCall)
{
    REF Ref = (uint32)pCall->m_aIntegers[0];
    unsigned char bOnOff = (unsigned char)(uint32)pCall->m_aIntegers[1];
    Zactor__Setshootintogroundinfullbody(Ref, bOnOff);
}

static void ScriptThunk_Zactor__Getboidspeed(ScriptCall *pCall)
{
    REF Ref = (uint32)pCall->m_aIntegers[0];
    pCall->m_fResult = Zactor__Getboidspeed(Ref);
}

static void ScriptThunk_Zactor__Inactivateboid(ScriptCall *pCall)
{
    REF Ref = (uint32)pCall->m_aIntegers[0];
    Zactor__Inactivateboid(Ref);
}

static void ScriptThunk_Zactor__Placeactorinmovinggroup(ScriptCall *pCall)
{
    REF Ref = (uint32)pCall->m_aIntegers[0];
    REF rGroup = (uint32)pCall->m_aIntegers[1];
    REF rPosGeom = (uint32)pCall->m_aIntegers[2];
    Zactor__Placeactorinmovinggroup(Ref, rGroup, rPosGeom);
}

static void ScriptThunk_Zactor__Removeactorfrommovinggroup(ScriptCall *pCall)
{
    REF Ref = (uint32)pCall->m_aIntegers[0];
    REF rGroup = (uint32)pCall->m_aIntegers[1];
    Zactor__Removeactorfrommovinggroup(Ref, rGroup);
}

static void ScriptThunk_Zactor__Getnumoftransitions(ScriptCall *pCall)
{
    REF Ref = (uint32)pCall->m_aIntegers[0];
    eMoveSet iSetNr = (eMoveSet)(uint32)pCall->m_aIntegers[1];
    pCall->m_lResult = (uint32)(Zactor__Getnumoftransitions(Ref, iSetNr));
}

static void ScriptThunk_Zactor__Setnumoftransitions(ScriptCall *pCall)
{
    REF Ref = (uint32)pCall->m_aIntegers[0];
    eMoveSet iSetNr = (eMoveSet)(uint32)pCall->m_aIntegers[1];
    int nNum = (int)(uint32)pCall->m_aIntegers[2];
    Zactor__Setnumoftransitions(Ref, iSetNr, nNum);
}

static void ScriptThunk_Zactor__Setfootwearmaterial(ScriptCall *pCall)
{
    REF Ref = (uint32)pCall->m_aIntegers[0];
    int material = (int)(uint32)pCall->m_aIntegers[1];
    Zactor__Setfootwearmaterial(Ref, material);
}

static void ScriptThunk_Zactor__Setmovepoolweight(ScriptCall *pCall)
{
    REF Ref = (uint32)pCall->m_aIntegers[0];
    float fWeight = pCall->m_aFloats[0];
    Zactor__Setmovepoolweight(Ref, fWeight);
}

static void ScriptThunk_Zactor__Sethandtarget(ScriptCall *pCall)
{
    REF Ref = (uint32)pCall->m_aIntegers[0];
    int iHand = (int)(uint32)pCall->m_aIntegers[1];
    REF rTarget = (uint32)pCall->m_aIntegers[2];
    float weight = pCall->m_aFloats[0];
    Zactor__Sethandtarget(Ref, iHand, rTarget, weight);
}

static void ScriptThunk_Zactor__Getvariant(ScriptCall *pCall)
{
    REF Ref = (uint32)pCall->m_aIntegers[0];
    pCall->m_lResult = (uint32)(Zactor__Getvariant(Ref));
}

static void ScriptThunk_Zactor__Setvariant(ScriptCall *pCall)
{
    REF Ref = (uint32)pCall->m_aIntegers[0];
    int iID = (int)(uint32)pCall->m_aIntegers[1];
    Zactor__Setvariant(Ref, iID);
}

static void ScriptThunk_Zactor__Addtoforcedrawoffscreenlist(ScriptCall *pCall)
{
    REF Ref = (uint32)pCall->m_aIntegers[0];
    Zactor__Addtoforcedrawoffscreenlist(Ref);
}

static void ScriptThunk_Zactor__Removefromforcedrawoffscreenlist(ScriptCall *pCall)
{
    REF Ref = (uint32)pCall->m_aIntegers[0];
    Zactor__Removefromforcedrawoffscreenlist(Ref);
}

static void ScriptThunk_Zactor__Turnactor(ScriptCall *pCall)
{
    REF Ref = (uint32)pCall->m_aIntegers[0];
    float degrees = pCall->m_aFloats[0];
    Zactor__Turnactor(Ref, degrees);
}

static void ScriptThunk_Zactor__Setcanopendoors(ScriptCall *pCall)
{
    REF Ref = (uint32)pCall->m_aIntegers[0];
    unsigned char value = (unsigned char)(uint32)pCall->m_aIntegers[1];
    Zactor__Setcanopendoors(Ref, value);
}

static void ScriptThunk_Hm3Gui__Displayinfo(ScriptCall *pCall)
{
    const char *text = (const char *)ScriptCallPointer(pCall, 0);
    Hm3Gui__Displayinfo(text);
}

static void ScriptThunk_Hm3Gui__Displaypipinfo(ScriptCall *pCall)
{
    const char *text = (const char *)ScriptCallPointer(pCall, 0);
    Hm3Gui__Displaypipinfo(text);
}

static void ScriptThunk_Hm3Gui__Displaywarning(ScriptCall *pCall)
{
    const char *text = (const char *)ScriptCallPointer(pCall, 0);
    Hm3Gui__Displaywarning(text);
}

static void ScriptThunk_Hm3Gui__Displaypipwarning(ScriptCall *pCall)
{
    const char *text = (const char *)ScriptCallPointer(pCall, 0);
    Hm3Gui__Displaypipwarning(text);
}

static void ScriptThunk_Hm3Gui__Displayhint(ScriptCall *pCall)
{
    const char *text = (const char *)ScriptCallPointer(pCall, 0);
    Hm3Gui__Displayhint(text);
}

static void ScriptThunk_Hm3Gui__Displaysubtitle(ScriptCall *pCall)
{
    const char *text = (const char *)ScriptCallPointer(pCall, 0);
    Hm3Gui__Displaysubtitle(text);
}

static void ScriptThunk_Hm3Gui__Displaysubtitletimed(ScriptCall *pCall)
{
    const char *text = (const char *)ScriptCallPointer(pCall, 0);
    float fTime = pCall->m_aFloats[0];
    Hm3Gui__Displaysubtitletimed(text, fTime);
}

static void ScriptThunk_Silevelcontrol__Missioncompleted(ScriptCall *pCall)
{
    Silevelcontrol__Missioncompleted();
}

static void ScriptThunk_Silevelcontrol__Missionfailed(ScriptCall *pCall)
{
    const char *pText = (const char *)ScriptCallPointer(pCall, 0);
    Silevelcontrol__Missionfailed(pText);
}

static void ScriptThunk_Silevelcontrol__Characterkilled(ScriptCall *pCall)
{
    REF rActor = (uint32)pCall->m_aIntegers[0];
    Silevelcontrol__Characterkilled(rActor);
}

static void ScriptThunk_Silevelcontrol__Characterharmed(ScriptCall *pCall)
{
    REF rActor = (uint32)pCall->m_aIntegers[0];
    Silevelcontrol__Characterharmed(rActor);
}

static void ScriptThunk_Silevelcontrol__Completeobjective(ScriptCall *pCall)
{
    int id = (int)(uint32)pCall->m_aIntegers[0];
    Silevelcontrol__Completeobjective(id);
}

static void ScriptThunk_Silevelcontrol__Completeobjectivenotickoffmark(ScriptCall *pCall)
{
    int id = (int)(uint32)pCall->m_aIntegers[0];
    Silevelcontrol__Completeobjectivenotickoffmark(id);
}

static void ScriptThunk_Silevelcontrol__Uncompleteobjective(ScriptCall *pCall)
{
    int id = (int)(uint32)pCall->m_aIntegers[0];
    Silevelcontrol__Uncompleteobjective(id);
}

static void ScriptThunk_Silevelcontrol__Hideobjective(ScriptCall *pCall)
{
    int id = (int)(uint32)pCall->m_aIntegers[0];
    Silevelcontrol__Hideobjective(id);
}

static void ScriptThunk_Silevelcontrol__Unhideobjective(ScriptCall *pCall)
{
    int id = (int)(uint32)pCall->m_aIntegers[0];
    Silevelcontrol__Unhideobjective(id);
}

static void ScriptThunk_Silevelcontrol__Isobjectivecompleted(ScriptCall *pCall)
{
    int id = (int)(uint32)pCall->m_aIntegers[0];
    pCall->m_lResult = (uint32)(Silevelcontrol__Isobjectivecompleted(id));
}

static void ScriptThunk_Silevelcontrol__Changeobjectivetext(ScriptCall *pCall)
{
    int id = (int)(uint32)pCall->m_aIntegers[0];
    const char *pText = (const char *)ScriptCallPointer(pCall, 1);
    Silevelcontrol__Changeobjectivetext(id, pText);
}

static void ScriptThunk_Silevelcontrol__Clearchangedobjectivetext(ScriptCall *pCall)
{
    int id = (int)(uint32)pCall->m_aIntegers[0];
    Silevelcontrol__Clearchangedobjectivetext(id);
}

static void ScriptThunk_Silevelcontrol__Changeobjectivepath(ScriptCall *pCall)
{
    int id = (int)(uint32)pCall->m_aIntegers[0];
    const char *pText = (const char *)ScriptCallPointer(pCall, 1);
    Silevelcontrol__Changeobjectivepath(id, pText);
}

static void ScriptThunk_Silevelcontrol__Clearchangedobjectivepath(ScriptCall *pCall)
{
    int id = (int)(uint32)pCall->m_aIntegers[0];
    Silevelcontrol__Clearchangedobjectivepath(id);
}

static void ScriptThunk_Silevelcontrol__Getlevelcontrol(ScriptCall *pCall)
{
    pCall->m_lResult = ScriptNarrowRef(Silevelcontrol__Getlevelcontrol(), "Silevelcontrol__Getlevelcontrol");
}

static void ScriptThunk_Silevelcontrol__Gethitman(ScriptCall *pCall)
{
    pCall->m_lResult = ScriptNarrowRef(Silevelcontrol__Gethitman(), "Silevelcontrol__Gethitman");
}

static void ScriptThunk_Silevelcontrol__Ishitmanrecognizable(ScriptCall *pCall)
{
    pCall->m_lResult = (uint32)(Silevelcontrol__Ishitmanrecognizable());
}

static void ScriptThunk_Silevelcontrol__Killhitman(ScriptCall *pCall)
{
    Silevelcontrol__Killhitman();
}

static void ScriptThunk_Silevelcontrol__Getnotoriety(ScriptCall *pCall)
{
    pCall->m_lResult = (uint32)(Silevelcontrol__Getnotoriety());
}

static void ScriptThunk_Silevelcontrol__Getcoverlist(ScriptCall *pCall)
{
    pCall->m_lResult = ScriptNarrowRef(Silevelcontrol__Getcoverlist(), "Silevelcontrol__Getcoverlist");
}

static void ScriptThunk_Silevelcontrol__Start_Actorinvestigatehitman(ScriptCall *pCall)
{
    REF rActor = (uint32)pCall->m_aIntegers[0];
    Silevelcontrol__Start_Actorinvestigatehitman(rActor);
}

static void ScriptThunk_Silevelcontrol__End_Actorinvestigatehitman(ScriptCall *pCall)
{
    REF rActor = (uint32)pCall->m_aIntegers[0];
    Silevelcontrol__End_Actorinvestigatehitman(rActor);
}

static void ScriptThunk_Silevelcontrol__Getdifficultysettings(ScriptCall *pCall)
{
    *(sDifficultySettings *)ScriptCallPointer(pCall, 0) = Silevelcontrol__Getdifficultysettings();
    pCall->m_lResult = pCall->m_aIntegers[0];
}

static void ScriptThunk_Silevelcontrol__Getdifficulty(ScriptCall *pCall)
{
    pCall->m_lResult = (uint32)(Silevelcontrol__Getdifficulty());
}

static void ScriptThunk_Silevelcontrol__Ishitmantrespassing(ScriptCall *pCall)
{
    pCall->m_lResult = (uint32)(Silevelcontrol__Ishitmantrespassing());
}

static void ScriptThunk_Silevelcontrol__Ishitmaninoutsidelocation(ScriptCall *pCall)
{
    pCall->m_lResult = (uint32)(Silevelcontrol__Ishitmaninoutsidelocation());
}

static void ScriptThunk_Silevelcontrol__Iscontainerallowedhere(ScriptCall *pCall)
{
    REF rItem = (uint32)pCall->m_aIntegers[0];
    pCall->m_lResult = (uint32)(Silevelcontrol__Iscontainerallowedhere(rItem));
}

static void ScriptThunk_Silevelcontrol__Gethumanshieldtarget(ScriptCall *pCall)
{
    pCall->m_lResult = ScriptNarrowRef(Silevelcontrol__Gethumanshieldtarget(), "Silevelcontrol__Gethumanshieldtarget");
}

static void ScriptThunk_Silevelcontrol__Gethitmanhidecloset(ScriptCall *pCall)
{
    pCall->m_lResult = ScriptNarrowRef(Silevelcontrol__Gethitmanhidecloset(), "Silevelcontrol__Gethitmanhidecloset");
}

static void ScriptThunk_Silevelcontrol__Getcurrentvictim(ScriptCall *pCall)
{
    pCall->m_lResult = ScriptNarrowRef(Silevelcontrol__Getcurrentvictim(), "Silevelcontrol__Getcurrentvictim");
}

static void ScriptThunk_Silevelcontrol__Ishitmanincloset(ScriptCall *pCall)
{
    REF rCloset = (uint32)pCall->m_aIntegers[0];
    pCall->m_lResult = (uint32)(Silevelcontrol__Ishitmanincloset(rCloset));
}

static void ScriptThunk_Silevelcontrol__Killhitmanincloset(ScriptCall *pCall)
{
    Silevelcontrol__Killhitmanincloset();
}

static void ScriptThunk_Silevelcontrol__Getdoorpickedbyhm(ScriptCall *pCall)
{
    pCall->m_lResult = ScriptNarrowRef(Silevelcontrol__Getdoorpickedbyhm(), "Silevelcontrol__Getdoorpickedbyhm");
}

static void ScriptThunk_Silevelcontrol__Ishitmanlockpicking(ScriptCall *pCall)
{
    pCall->m_lResult = (uint32)(Silevelcontrol__Ishitmanlockpicking());
}

static void ScriptThunk_Silevelcontrol__Ishitmanloookingthroughkeyhole(ScriptCall *pCall)
{
    pCall->m_lResult = (uint32)(Silevelcontrol__Ishitmanloookingthroughkeyhole());
}

static void ScriptThunk_Silevelcontrol__Ishitmanthrowingstuff(ScriptCall *pCall)
{
    pCall->m_lResult = (uint32)(Silevelcontrol__Ishitmanthrowingstuff());
}

static void ScriptThunk_Silevelcontrol__Subscribehitmanchangeclothes(ScriptCall *pCall)
{
    REF rSubscriber = (uint32)pCall->m_aIntegers[0];
    Silevelcontrol__Subscribehitmanchangeclothes(rSubscriber);
}

static void ScriptThunk_Silevelcontrol__Getcurrenthitmansuit(ScriptCall *pCall)
{
    pCall->m_lResult = ScriptNarrowRef(Silevelcontrol__Getcurrenthitmansuit(), "Silevelcontrol__Getcurrenthitmansuit");
}

static void ScriptThunk_Silevelcontrol__Ishitmanwearinghitmansuit(ScriptCall *pCall)
{
    pCall->m_lResult = (uint32)(Silevelcontrol__Ishitmanwearinghitmansuit());
}

static void ScriptThunk_Silevelcontrol__Getcurrenthitmanlefthanditem(ScriptCall *pCall)
{
    pCall->m_lResult = ScriptNarrowRef(Silevelcontrol__Getcurrenthitmanlefthanditem(), "Silevelcontrol__Getcurrenthitmanlefthanditem");
}

static void ScriptThunk_Silevelcontrol__Getcurrenthitmanweapontemplate(ScriptCall *pCall)
{
    pCall->m_lResult = ScriptNarrowRef(Silevelcontrol__Getcurrenthitmanweapontemplate(), "Silevelcontrol__Getcurrenthitmanweapontemplate");
}

static void ScriptThunk_Silevelcontrol__Getactorfriskinghm(ScriptCall *pCall)
{
    pCall->m_lResult = ScriptNarrowRef(Silevelcontrol__Getactorfriskinghm(), "Silevelcontrol__Getactorfriskinghm");
}

static void ScriptThunk_Silevelcontrol__Setactorfriskinghm(ScriptCall *pCall)
{
    REF rActor = (uint32)pCall->m_aIntegers[0];
    Silevelcontrol__Setactorfriskinghm(rActor);
}

static void ScriptThunk_Silevelcontrol__Getfriskoperation(ScriptCall *pCall)
{
    pCall->m_lResult = (uint32)(Silevelcontrol__Getfriskoperation());
}

static void ScriptThunk_Silevelcontrol__Setfriskoperation(ScriptCall *pCall)
{
    eFriskOp fOp = (eFriskOp)(uint32)pCall->m_aIntegers[0];
    Silevelcontrol__Setfriskoperation(fOp);
}

static void ScriptThunk_Silevelcontrol__Getcurrentzone(ScriptCall *pCall)
{
    pCall->m_lResult = (uint32)(Silevelcontrol__Getcurrentzone());
}

static void ScriptThunk_Silevelcontrol__Starteventcamera(ScriptCall *pCall)
{
    REF rTarget = (uint32)pCall->m_aIntegers[0];
    eEventCameraType type = (eEventCameraType)(uint32)pCall->m_aIntegers[1];
    REF rExtraGeom = (uint32)pCall->m_aIntegers[2];
    eEventCameraPosition ePosition = (eEventCameraPosition)(uint32)pCall->m_aIntegers[3];
    pCall->m_lResult = (uint32)(Silevelcontrol__Starteventcamera(rTarget, type, rExtraGeom, ePosition));
}

static void ScriptThunk_Silevelcontrol__Starteventcameralookatgeom(ScriptCall *pCall)
{
    REF rTarget = (uint32)pCall->m_aIntegers[0];
    REF rPos = (uint32)pCall->m_aIntegers[1];
    eEventCameraPosition ePosition = (eEventCameraPosition)(uint32)pCall->m_aIntegers[2];
    pCall->m_lResult = (uint32)(Silevelcontrol__Starteventcameralookatgeom(rTarget, rPos, ePosition));
}

static void ScriptThunk_Silevelcontrol__Starteventcamerawithcameraboneanim(ScriptCall *pCall)
{
    REF rTarget = (uint32)pCall->m_aIntegers[0];
    int PlayAnimId = (int)(uint32)pCall->m_aIntegers[1];
    int iPosition = (int)(uint32)pCall->m_aIntegers[2];
    pCall->m_lResult = (uint32)(Silevelcontrol__Starteventcamerawithcameraboneanim(rTarget, PlayAnimId, iPosition));
}

static void ScriptThunk_Silevelcontrol__Endeventcamera(ScriptCall *pCall)
{
    int id = (int)(uint32)pCall->m_aIntegers[0];
    Silevelcontrol__Endeventcamera(id);
}

static void ScriptThunk_Silevelcontrol__Getguardsfriskbox(ScriptCall *pCall)
{
    REF rActor = (uint32)pCall->m_aIntegers[0];
    pCall->m_lResult = ScriptNarrowRef(Silevelcontrol__Getguardsfriskbox(rActor), "Silevelcontrol__Getguardsfriskbox");
}

static void ScriptThunk_Silevelcontrol__Hashmweaponinhand(ScriptCall *pCall)
{
    pCall->m_lResult = (uint32)(Silevelcontrol__Hashmweaponinhand());
}

static void ScriptThunk_Silevelcontrol__Incfriskfails(ScriptCall *pCall)
{
    Silevelcontrol__Incfriskfails();
}

static void ScriptThunk_Silevelcontrol__Incheadshots(ScriptCall *pCall)
{
    Silevelcontrol__Incheadshots();
}

static void ScriptThunk_Silevelcontrol__Inctargetspoisoned(ScriptCall *pCall)
{
    Silevelcontrol__Inctargetspoisoned();
}

static void ScriptThunk_Silevelcontrol__Incsedates(ScriptCall *pCall)
{
    Silevelcontrol__Incsedates();
}

static void ScriptThunk_Silevelcontrol__Incimpersonations(ScriptCall *pCall)
{
    Silevelcontrol__Incimpersonations();
}

static void ScriptThunk_Silevelcontrol__Incpusheddeath(ScriptCall *pCall)
{
    Silevelcontrol__Incpusheddeath();
}

static void ScriptThunk_Silevelcontrol__Inctargetssniped(ScriptCall *pCall)
{
    Silevelcontrol__Inctargetssniped();
}

static void ScriptThunk_Silevelcontrol__Incbodiesfound(ScriptCall *pCall)
{
    REF rActor = (uint32)pCall->m_aIntegers[0];
    Silevelcontrol__Incbodiesfound(rActor);
}

static void ScriptThunk_Silevelcontrol__Incsedatedbodiesfound(ScriptCall *pCall)
{
    Silevelcontrol__Incsedatedbodiesfound();
}

static void ScriptThunk_Silevelcontrol__Incbloodtrailsfound(ScriptCall *pCall)
{
    Silevelcontrol__Incbloodtrailsfound();
}

static void ScriptThunk_Silevelcontrol__Incclosecombatkill(ScriptCall *pCall)
{
    Silevelcontrol__Incclosecombatkill();
}

static void ScriptThunk_Silevelcontrol__Incaccidentkill(ScriptCall *pCall)
{
    REF rActor = (uint32)pCall->m_aIntegers[0];
    Silevelcontrol__Incaccidentkill(rActor);
}

static void ScriptThunk_Silevelcontrol__Incaccidentkillignoredamage(ScriptCall *pCall)
{
    REF rActor = (uint32)pCall->m_aIntegers[0];
    Silevelcontrol__Incaccidentkillignoredamage(rActor);
}

static void ScriptThunk_Silevelcontrol__Setchangeclothesallowed(ScriptCall *pCall)
{
    unsigned char bValue = (unsigned char)(uint32)pCall->m_aIntegers[0];
    Silevelcontrol__Setchangeclothesallowed(bValue);
}

static void ScriptThunk_Silevelcontrol__Caughtontape(ScriptCall *pCall)
{
    Silevelcontrol__Caughtontape();
}

static void ScriptThunk_Silevelcontrol__Tapestolen(ScriptCall *pCall)
{
    Silevelcontrol__Tapestolen();
}

static void ScriptThunk_Silevelcontrol__Weaponused(ScriptCall *pCall)
{
    REF rWeapon = (uint32)pCall->m_aIntegers[0];
    REF rVictim = (uint32)pCall->m_aIntegers[1];
    Silevelcontrol__Weaponused(rWeapon, rVictim);
}

static void ScriptThunk_Silevelcontrol__Settargetnum(ScriptCall *pCall)
{
    REF rTarget = (uint32)pCall->m_aIntegers[0];
    int iTargetNum = (int)(uint32)pCall->m_aIntegers[1];
    Silevelcontrol__Settargetnum(rTarget, iTargetNum);
}

static void ScriptThunk_Silevelcontrol__Gethminventoryitem(ScriptCall *pCall)
{
    const char *sTemplateName = (const char *)ScriptCallPointer(pCall, 0);
    pCall->m_lResult = ScriptNarrowRef(Silevelcontrol__Gethminventoryitem(sTemplateName), "Silevelcontrol__Gethminventoryitem");
}

static void ScriptThunk_Silevelcontrol__Isitemtemplateinhminventory(ScriptCall *pCall)
{
    REF itemTemplate = (uint32)pCall->m_aIntegers[0];
    pCall->m_lResult = (uint32)(Silevelcontrol__Isitemtemplateinhminventory(itemTemplate));
}

static void ScriptThunk_Silevelcontrol__Isiteminhminventory(ScriptCall *pCall)
{
    REF item = (uint32)pCall->m_aIntegers[0];
    pCall->m_lResult = (uint32)(Silevelcontrol__Isiteminhminventory(item));
}

static void ScriptThunk_Silevelcontrol__Copyhmtoref(ScriptCall *pCall)
{
    REF rPos = (uint32)pCall->m_aIntegers[0];
    Silevelcontrol__Copyhmtoref(rPos);
}

static void ScriptThunk_Silevelcontrol__Audioaddpauseobject(ScriptCall *pCall)
{
    REF rSource = (uint32)pCall->m_aIntegers[0];
    Silevelcontrol__Audioaddpauseobject(rSource);
}

static void ScriptThunk_Silevelcontrol__Starteventmusic(ScriptCall *pCall)
{
    int SoundDefEntry = (int)(uint32)pCall->m_aIntegers[0];
    pCall->m_lResult = (uint32)(Silevelcontrol__Starteventmusic(SoundDefEntry));
}

static void ScriptThunk_Silevelcontrol__Createsecuritydevicefromtemplate(ScriptCall *pCall)
{
    pCall->m_lResult = ScriptNarrowRef(Silevelcontrol__Createsecuritydevicefromtemplate(), "Silevelcontrol__Createsecuritydevicefromtemplate");
}

static void ScriptThunk_Silevelcontrol__Getsuitcaseinhitmanshand(ScriptCall *pCall)
{
    pCall->m_lResult = ScriptNarrowRef(Silevelcontrol__Getsuitcaseinhitmanshand(), "Silevelcontrol__Getsuitcaseinhitmanshand");
}

static void ScriptThunk_Silevelcontrol__Isdooropen(ScriptCall *pCall)
{
    REF rDoor = (uint32)pCall->m_aIntegers[0];
    pCall->m_lResult = (uint32)(Silevelcontrol__Isdooropen(rDoor));
}

static void ScriptThunk_Silevelcontrol__Isdoorlocked(ScriptCall *pCall)
{
    REF rDoor = (uint32)pCall->m_aIntegers[0];
    pCall->m_lResult = (uint32)(Silevelcontrol__Isdoorlocked(rDoor));
}

static void ScriptThunk_Silevelcontrol__Getclosestposter(ScriptCall *pCall)
{
    REF rActor = (uint32)pCall->m_aIntegers[0];
    uint32 *pRPosterSlot = (uint32 *)ScriptCallPointer(pCall, 1);
    REF rPoster = *pRPosterSlot;
    v3 &pos = *(v3 *)ScriptCallPointer(pCall, 2);
    Silevelcontrol__Getclosestposter(rActor, rPoster, pos);
    *pRPosterSlot = ScriptNarrowRef(rPoster, "Silevelcontrol__Getclosestposter");
}

static void ScriptThunk_Silevelcontrol__Getreachablehitmanpfpos(ScriptCall *pCall)
{
    v3 &pos = *(v3 *)ScriptCallPointer(pCall, 0);
    Silevelcontrol__Getreachablehitmanpfpos(pos);
}

static void ScriptThunk_Silevelcontrol__Getclosestexitposforclimbinghitman(ScriptCall *pCall)
{
    v3 checkPos = *(const v3 *)ScriptCallPointer(pCall, 0);
    v3 &exitPos = *(v3 *)ScriptCallPointer(pCall, 1);
    pCall->m_lResult = (uint32)(Silevelcontrol__Getclosestexitposforclimbinghitman(checkPos, exitPos));
}

static void ScriptThunk_Silevelcontrol__Ishitmaninreachableposition(ScriptCall *pCall)
{
    pCall->m_lResult = (uint32)(Silevelcontrol__Ishitmaninreachableposition());
}

static void ScriptThunk_Silevelcontrol__Ishitmaninsidepathfinder(ScriptCall *pCall)
{
    pCall->m_lResult = (uint32)(Silevelcontrol__Ishitmaninsidepathfinder());
}

static void ScriptThunk_Silevelcontrol__Forcecloselasthitmandoor(ScriptCall *pCall)
{
    Silevelcontrol__Forcecloselasthitmandoor();
}

static void ScriptThunk_Silevelcontrol__Ishitmaninelevator(ScriptCall *pCall)
{
    pCall->m_lResult = ScriptNarrowRef(Silevelcontrol__Ishitmaninelevator(), "Silevelcontrol__Ishitmaninelevator");
}

static void ScriptThunk_Silevelcontrol__Ishitmantopofelevator(ScriptCall *pCall)
{
    pCall->m_lResult = (uint32)(Silevelcontrol__Ishitmantopofelevator());
}

static void ScriptThunk_Silevelcontrol__Showonmap(ScriptCall *pCall)
{
    REF rObj = (uint32)pCall->m_aIntegers[0];
    unsigned char bShow = (unsigned char)(uint32)pCall->m_aIntegers[1];
    Silevelcontrol__Showonmap(rObj, bShow);
}

static void ScriptThunk_Silevelcontrol__Isactorinwaterbox(ScriptCall *pCall)
{
    REF rActor = (uint32)pCall->m_aIntegers[0];
    pCall->m_lResult = (uint32)(Silevelcontrol__Isactorinwaterbox(rActor));
}

static void ScriptThunk_Silevelcontrol__Remove_Existing_Eventcam(ScriptCall *pCall)
{
    Silevelcontrol__Remove_Existing_Eventcam();
}

static void ScriptThunk_Pathfollower__Ispathfollowervalid(ScriptCall *pCall)
{
    REF Ref = (uint32)pCall->m_aIntegers[0];
    pCall->m_lResult = (uint32)(Pathfollower__Ispathfollowervalid(Ref));
}

static void ScriptThunk_Pathfollower__Numwaypointlists(ScriptCall *pCall)
{
    REF Ref = (uint32)pCall->m_aIntegers[0];
    pCall->m_lResult = (uint32)(Pathfollower__Numwaypointlists(Ref));
}

static void ScriptThunk_Pathfollower__Setwaypointindex(ScriptCall *pCall)
{
    REF Ref = (uint32)pCall->m_aIntegers[0];
    int index = (int)(uint32)pCall->m_aIntegers[1];
    Pathfollower__Setwaypointindex(Ref, index);
}

static void ScriptThunk_Pathfollower__Useclosestonstart(ScriptCall *pCall)
{
    REF Ref = (uint32)pCall->m_aIntegers[0];
    unsigned char b = (unsigned char)(uint32)pCall->m_aIntegers[1];
    Pathfollower__Useclosestonstart(Ref, b);
}

static void ScriptThunk_Pathfollower__Getnextwaypoint(ScriptCall *pCall)
{
    REF Ref = (uint32)pCall->m_aIntegers[0];
    pCall->m_lResult = ScriptNarrowRef(Pathfollower__Getnextwaypoint(Ref), "Pathfollower__Getnextwaypoint");
}

static void ScriptThunk_Pathfollower__Setwaypointlist(ScriptCall *pCall)
{
    REF Ref = (uint32)pCall->m_aIntegers[0];
    int indx = (int)(uint32)pCall->m_aIntegers[1];
    Pathfollower__Setwaypointlist(Ref, indx);
}

static void ScriptThunk_Pathfollower__Getcurrentwaypointlist(ScriptCall *pCall)
{
    REF Ref = (uint32)pCall->m_aIntegers[0];
    pCall->m_lResult = ScriptNarrowRef(Pathfollower__Getcurrentwaypointlist(Ref), "Pathfollower__Getcurrentwaypointlist");
}

static void ScriptThunk_Pathfollower__Setexternalwaypointlist(ScriptCall *pCall)
{
    REF Ref = (uint32)pCall->m_aIntegers[0];
    REF rList = (uint32)pCall->m_aIntegers[1];
    Pathfollower__Setexternalwaypointlist(Ref, rList);
}

static void ScriptThunk_Pathfollower__Setpathtype(ScriptCall *pCall)
{
    REF Ref = (uint32)pCall->m_aIntegers[0];
    eScriptPathType type = (eScriptPathType)(uint32)pCall->m_aIntegers[1];
    Pathfollower__Setpathtype(Ref, type);
}

static void ScriptThunk_Pathfollower__Getpathtype(ScriptCall *pCall)
{
    REF Ref = (uint32)pCall->m_aIntegers[0];
    pCall->m_lResult = (uint32)(Pathfollower__Getpathtype(Ref));
}

static void ScriptThunk_Pathfollower__Getusewalk(ScriptCall *pCall)
{
    REF Ref = (uint32)pCall->m_aIntegers[0];
    pCall->m_lResult = (uint32)(Pathfollower__Getusewalk(Ref));
}

static void ScriptThunk_Pathfollower__Getplayanimswhilewalking(ScriptCall *pCall)
{
    REF Ref = (uint32)pCall->m_aIntegers[0];
    pCall->m_lResult = (uint32)(Pathfollower__Getplayanimswhilewalking(Ref));
}

static void ScriptThunk_Hm3Weapon__Getweapontemplate(ScriptCall *pCall)
{
    REF rWeapon = (uint32)pCall->m_aIntegers[0];
    pCall->m_lResult = ScriptNarrowRef(Hm3Weapon__Getweapontemplate(rWeapon), "Hm3Weapon__Getweapontemplate");
}

static void ScriptThunk_Hm3Weapon__Getweapontype(ScriptCall *pCall)
{
    REF rWeaponTemplate = (uint32)pCall->m_aIntegers[0];
    pCall->m_lResult = (uint32)(Hm3Weapon__Getweapontype(rWeaponTemplate));
}

static void ScriptThunk_Hm3Weapon__Gettimebetweenshots(ScriptCall *pCall)
{
    REF rWeaponTemplate = (uint32)pCall->m_aIntegers[0];
    pCall->m_fResult = Hm3Weapon__Gettimebetweenshots(rWeaponTemplate);
}

static void ScriptThunk_Hm3Weapon__Getweaponoperations(ScriptCall *pCall)
{
    REF rWeaponTemplate = (uint32)pCall->m_aIntegers[0];
    pCall->m_lResult = (uint32)(Hm3Weapon__Getweaponoperations(rWeaponTemplate));
}

static void ScriptThunk_Hm3Weapon__Weaponfiresprojectiles(ScriptCall *pCall)
{
    REF rWeapon = (uint32)pCall->m_aIntegers[0];
    pCall->m_lResult = (uint32)(Hm3Weapon__Weaponfiresprojectiles(rWeapon));
}

static void ScriptThunk_Hm3Weapon__Getprojectilesinmagazine(ScriptCall *pCall)
{
    REF rWeapon = (uint32)pCall->m_aIntegers[0];
    pCall->m_lResult = (uint32)(Hm3Weapon__Getprojectilesinmagazine(rWeapon));
}

static void ScriptThunk_Hm3Weapon__Emptyweapon(ScriptCall *pCall)
{
    REF rWeapon = (uint32)pCall->m_aIntegers[0];
    pCall->m_lResult = (uint32)(Hm3Weapon__Emptyweapon(rWeapon));
}

static void ScriptThunk_Hm3Weapon__Setprojectilesinmagazine(ScriptCall *pCall)
{
    REF rWeapon = (uint32)pCall->m_aIntegers[0];
    char iNumBullets = (char)(uint32)pCall->m_aIntegers[1];
    unsigned char bBulletInChamber = (unsigned char)(uint32)pCall->m_aIntegers[2];
    pCall->m_lResult = (uint32)(Hm3Weapon__Setprojectilesinmagazine(rWeapon, iNumBullets, bBulletInChamber));
}

static void ScriptThunk_Hm3Weapon__Weaponissmall(ScriptCall *pCall)
{
    REF rWeapon = (uint32)pCall->m_aIntegers[0];
    pCall->m_lResult = (uint32)(Hm3Weapon__Weaponissmall(rWeapon));
}

static void ScriptThunk_Hm3Weapon__Issniper(ScriptCall *pCall)
{
    REF rWeapon = (uint32)pCall->m_aIntegers[0];
    pCall->m_lResult = (uint32)(Hm3Weapon__Issniper(rWeapon));
}

static void ScriptThunk_Hm3Weapon__Isdetectable(ScriptCall *pCall)
{
    REF rItemContainer = (uint32)pCall->m_aIntegers[0];
    pCall->m_lResult = (uint32)(Hm3Weapon__Isdetectable(rItemContainer));
}

static void ScriptThunk_Coverlist__Releasecover(ScriptCall *pCall)
{
    REF Ref = (uint32)pCall->m_aIntegers[0];
    sCover &cover = *(sCover *)ScriptCallPointer(pCall, 1);
    Coverlist__Releasecover(Ref, cover);
}

static void ScriptThunk_Coverlist__Checkcoverfrompos(ScriptCall *pCall)
{
    REF Ref = (uint32)pCall->m_aIntegers[1];
    REF rMe = (uint32)pCall->m_aIntegers[2];
    v3 threatPos = *(const v3 *)ScriptCallPointer(pCall, 3);
    float fMaxDistance = pCall->m_aFloats[0];
    eDirection eDir = (eDirection)(uint32)pCall->m_aIntegers[4];
    *(sCover *)ScriptCallPointer(pCall, 0) = Coverlist__Checkcoverfrompos(Ref, rMe, threatPos, fMaxDistance, eDir);
    pCall->m_lResult = pCall->m_aIntegers[0];
}

static void ScriptThunk_Coverlist__Getbestcoverfrompos(ScriptCall *pCall)
{
    REF Ref = (uint32)pCall->m_aIntegers[1];
    REF rMe = (uint32)pCall->m_aIntegers[2];
    v3 threatPos = *(const v3 *)ScriptCallPointer(pCall, 3);
    float fMaxDistance = pCall->m_aFloats[0];
    eDirection eDir = (eDirection)(uint32)pCall->m_aIntegers[4];
    *(sCover *)ScriptCallPointer(pCall, 0) = Coverlist__Getbestcoverfrompos(Ref, rMe, threatPos, fMaxDistance, eDir);
    pCall->m_lResult = pCall->m_aIntegers[0];
}

static void ScriptThunk_Coverlist__Getbestcover(ScriptCall *pCall)
{
    REF Ref = (uint32)pCall->m_aIntegers[1];
    REF rMe = (uint32)pCall->m_aIntegers[2];
    REF rThreat = (uint32)pCall->m_aIntegers[3];
    float fMaxDistance = pCall->m_aFloats[0];
    eDirection eDir = (eDirection)(uint32)pCall->m_aIntegers[4];
    *(sCover *)ScriptCallPointer(pCall, 0) = Coverlist__Getbestcover(Ref, rMe, rThreat, fMaxDistance, eDir);
    pCall->m_lResult = pCall->m_aIntegers[0];
}

static void ScriptThunk_Coverlist__Getcoverindexesaroundpos(ScriptCall *pCall)
{
    REF Ref = (uint32)pCall->m_aIntegers[0];
    v3 pos = *(const v3 *)ScriptCallPointer(pCall, 1);
    float fMaxDistance = pCall->m_aFloats[0];
    int maxIndexes = (int)(uint32)pCall->m_aIntegers[2];
    int &array = *(int *)ScriptCallPointer(pCall, 3);
    pCall->m_lResult = (uint32)(Coverlist__Getcoverindexesaroundpos(Ref, pos, fMaxDistance, maxIndexes, array));
}

static void ScriptThunk_Coverlist__Getpisscover(ScriptCall *pCall)
{
    REF Ref = (uint32)pCall->m_aIntegers[1];
    REF rMe = (uint32)pCall->m_aIntegers[2];
    float fMaxDistance = pCall->m_aFloats[0];
    *(sCover *)ScriptCallPointer(pCall, 0) = Coverlist__Getpisscover(Ref, rMe, fMaxDistance);
    pCall->m_lResult = pCall->m_aIntegers[0];
}

static void ScriptThunk_Coverlist__Getpissposdir(ScriptCall *pCall)
{
    REF Ref = (uint32)pCall->m_aIntegers[0];
    REF rMe = (uint32)pCall->m_aIntegers[1];
    sCover &cover = *(sCover *)ScriptCallPointer(pCall, 2);
    Coverlist__Getpissposdir(Ref, rMe, cover);
}

static void ScriptThunk_Coverlist__Getcoverposdir(ScriptCall *pCall)
{
    REF Ref = (uint32)pCall->m_aIntegers[0];
    sCover &cover = *(sCover *)ScriptCallPointer(pCall, 1);
    Coverlist__Getcoverposdir(Ref, cover);
}

static void ScriptThunk_Coverlist__Getcoverposdir_Pos(ScriptCall *pCall)
{
    REF Ref = (uint32)pCall->m_aIntegers[0];
    sCover &cover = *(sCover *)ScriptCallPointer(pCall, 1);
    v3 pos = *(const v3 *)ScriptCallPointer(pCall, 2);
    Coverlist__Getcoverposdir_Pos(Ref, cover, pos);
}

static void ScriptThunk_Coverlist__Getcoverposition(ScriptCall *pCall)
{
    REF Ref = (uint32)pCall->m_aIntegers[1];
    int indx = (int)(uint32)pCall->m_aIntegers[2];
    REF rOwner = (uint32)pCall->m_aIntegers[3];
    v3 pos = *(const v3 *)ScriptCallPointer(pCall, 4);
    *(v3 *)ScriptCallPointer(pCall, 0) = Coverlist__Getcoverposition(Ref, indx, rOwner, pos);
    pCall->m_lResult = pCall->m_aIntegers[0];
}

static void ScriptThunk_Coverlist__Getshootposdir(ScriptCall *pCall)
{
    REF Ref = (uint32)pCall->m_aIntegers[0];
    sCover &cover = *(sCover *)ScriptCallPointer(pCall, 1);
    unsigned char bDefensive = (unsigned char)(uint32)pCall->m_aIntegers[2];
    Coverlist__Getshootposdir(Ref, cover, bDefensive);
}

static void ScriptThunk_Coverlist__Getshootposdir_Pos(ScriptCall *pCall)
{
    REF Ref = (uint32)pCall->m_aIntegers[0];
    sCover &cover = *(sCover *)ScriptCallPointer(pCall, 1);
    v3 pos = *(const v3 *)ScriptCallPointer(pCall, 2);
    unsigned char bDefensive = (unsigned char)(uint32)pCall->m_aIntegers[3];
    Coverlist__Getshootposdir_Pos(Ref, cover, pos, bDefensive);
}

static void ScriptThunk_Coverlist__Getintermediateposition(ScriptCall *pCall)
{
    REF Ref = (uint32)pCall->m_aIntegers[1];
    sCover cover = *(const sCover *)ScriptCallPointer(pCall, 2);
    v3 myPos = *(const v3 *)ScriptCallPointer(pCall, 3);
    v3 targetPos = *(const v3 *)ScriptCallPointer(pCall, 4);
    float stepLength = pCall->m_aFloats[0];
    *(v3 *)ScriptCallPointer(pCall, 0) = Coverlist__Getintermediateposition(Ref, cover, myPos, targetPos, stepLength);
    pCall->m_lResult = pCall->m_aIntegers[0];
}

static void ScriptThunk_Actorcommunication__Registerradiouser(ScriptCall *pCall)
{
    REF rUser = (uint32)pCall->m_aIntegers[0];
    int channel = (int)(uint32)pCall->m_aIntegers[1];
    Actorcommunication__Registerradiouser(rUser, channel);
}

static void ScriptThunk_Actorcommunication__Sendradiomessage(ScriptCall *pCall)
{
    REF rSender = (uint32)pCall->m_aIntegers[0];
    int channel = (int)(uint32)pCall->m_aIntegers[1];
    ScriptPayload rPayload;
    ZSC_EVENT r = ScriptEventFromCall(pCall, 2);
    r.pData = ScriptPayloadFromScript(r.zmsg, r.pData, &rPayload);
    Actorcommunication__Sendradiomessage(rSender, channel, r);
    ScriptPayloadBackToScript(&rPayload);
}

static void ScriptThunk_Actorcommunication__Sendradiomessagetoclosestn(ScriptCall *pCall)
{
    REF rSender = (uint32)pCall->m_aIntegers[0];
    int channel = (int)(uint32)pCall->m_aIntegers[1];
    int n = (int)(uint32)pCall->m_aIntegers[2];
    ScriptPayload rPayload;
    ZSC_EVENT r = ScriptEventFromCall(pCall, 3);
    r.pData = ScriptPayloadFromScript(r.zmsg, r.pData, &rPayload);
    Actorcommunication__Sendradiomessagetoclosestn(rSender, channel, n, r);
    ScriptPayloadBackToScript(&rPayload);
}

static void ScriptThunk_Actorcommunication__Sendradiomessagetoneedeforce(ScriptCall *pCall)
{
    REF rSender = (uint32)pCall->m_aIntegers[0];
    int channel = (int)(uint32)pCall->m_aIntegers[1];
    float force = pCall->m_aFloats[0];
    ScriptPayload rPayload;
    ZSC_EVENT r = ScriptEventFromCall(pCall, 2);
    r.pData = ScriptPayloadFromScript(r.zmsg, r.pData, &rPayload);
    Actorcommunication__Sendradiomessagetoneedeforce(rSender, channel, force, r);
    ScriptPayloadBackToScript(&rPayload);
}

static void ScriptThunk_Actorcommunication__Sendrangedmessage(ScriptCall *pCall)
{
    REF rSender = (uint32)pCall->m_aIntegers[0];
    float range = pCall->m_aFloats[0];
    ScriptPayload rPayload;
    ZSC_EVENT r = ScriptEventFromCall(pCall, 1);
    r.pData = ScriptPayloadFromScript(r.zmsg, r.pData, &rPayload);
    Actorcommunication__Sendrangedmessage(rSender, range, r);
    ScriptPayloadBackToScript(&rPayload);
}

static void ScriptThunk_Actorcommunication__Sendglobalevent(ScriptCall *pCall)
{
    REF rSender = (uint32)pCall->m_aIntegers[0];
    ScriptPayload rPayload;
    ZSC_EVENT r = ScriptEventFromCall(pCall, 1);
    r.pData = ScriptPayloadFromScript(r.zmsg, r.pData, &rPayload);
    Actorcommunication__Sendglobalevent(rSender, r);
    ScriptPayloadBackToScript(&rPayload);
}

static void ScriptThunk_Actorcommunication__Sendeventtoactorsinbox(ScriptCall *pCall)
{
    REF rBox = (uint32)pCall->m_aIntegers[0];
    ScriptPayload rPayload;
    ZSC_EVENT r = ScriptEventFromCall(pCall, 1);
    r.pData = ScriptPayloadFromScript(r.zmsg, r.pData, &rPayload);
    Actorcommunication__Sendeventtoactorsinbox(rBox, r);
    ScriptPayloadBackToScript(&rPayload);
}

static void ScriptThunk_Actorcommunication__Sendeventtoactorsinbox2(ScriptCall *pCall)
{
    REF rBox = (uint32)pCall->m_aIntegers[0];
    ScriptPayload rPayload;
    ZSC_EVENT r = ScriptEventFromCall(pCall, 1);
    r.pData = ScriptPayloadFromScript(r.zmsg, r.pData, &rPayload);
    Actorcommunication__Sendeventtoactorsinbox2(rBox, r);
    ScriptPayloadBackToScript(&rPayload);
}

static void ScriptThunk_Fightcontroller__Attackingtarget(ScriptCall *pCall)
{
    REF rAttacker = (uint32)pCall->m_aIntegers[0];
    int channel = (int)(uint32)pCall->m_aIntegers[1];
    REF rTarget = (uint32)pCall->m_aIntegers[2];
    pCall->m_lResult = (uint32)(Fightcontroller__Attackingtarget(rAttacker, channel, rTarget));
}

static void ScriptThunk_Fightcontroller__Requestcoverfire(ScriptCall *pCall)
{
    REF rActor = (uint32)pCall->m_aIntegers[0];
    REF rTarget = (uint32)pCall->m_aIntegers[1];
    Fightcontroller__Requestcoverfire(rActor, rTarget);
}

static void ScriptThunk_Fightcontroller__Huntingtarget(ScriptCall *pCall)
{
    REF rAttacker = (uint32)pCall->m_aIntegers[0];
    int channel = (int)(uint32)pCall->m_aIntegers[1];
    REF rTarget = (uint32)pCall->m_aIntegers[2];
    Fightcontroller__Huntingtarget(rAttacker, channel, rTarget);
}

static void ScriptThunk_Fightcontroller__Standby(ScriptCall *pCall)
{
    REF rAttacker = (uint32)pCall->m_aIntegers[0];
    int channel = (int)(uint32)pCall->m_aIntegers[1];
    REF rTarget = (uint32)pCall->m_aIntegers[2];
    Fightcontroller__Standby(rAttacker, channel, rTarget);
}

static void ScriptThunk_Fightcontroller__Updatetargetinfo(ScriptCall *pCall)
{
    REF rAttacker = (uint32)pCall->m_aIntegers[0];
    REF rTarget = (uint32)pCall->m_aIntegers[1];
    REF rDress = (uint32)pCall->m_aIntegers[2];
    Fightcontroller__Updatetargetinfo(rAttacker, rTarget, rDress);
}

static void ScriptThunk_Fightcontroller__Signoff(ScriptCall *pCall)
{
    REF rAttacker = (uint32)pCall->m_aIntegers[0];
    Fightcontroller__Signoff(rAttacker);
}

static void ScriptThunk_Fightcontroller__Querytarget(ScriptCall *pCall)
{
    REF rAttacker = (uint32)pCall->m_aIntegers[0];
    int channel = (int)(uint32)pCall->m_aIntegers[1];
    pCall->m_lResult = ScriptNarrowRef(Fightcontroller__Querytarget(rAttacker, channel), "Fightcontroller__Querytarget");
}

static void ScriptThunk_Fightcontroller__Querytargetclose(ScriptCall *pCall)
{
    REF rAttacker = (uint32)pCall->m_aIntegers[0];
    pCall->m_lResult = ScriptNarrowRef(Fightcontroller__Querytargetclose(rAttacker), "Fightcontroller__Querytargetclose");
}

static void ScriptThunk_Fightcontroller__Queryshouldattack(ScriptCall *pCall)
{
    REF rAttacker = (uint32)pCall->m_aIntegers[0];
    REF rTarget = (uint32)pCall->m_aIntegers[1];
    pCall->m_lResult = (uint32)(Fightcontroller__Queryshouldattack(rAttacker, rTarget));
}

static void ScriptThunk_Fightcontroller__Iscombathappening(ScriptCall *pCall)
{
    pCall->m_lResult = (uint32)(Fightcontroller__Iscombathappening());
}

static void ScriptThunk_Fightcontroller__Requestnewposition(ScriptCall *pCall)
{
    REF rAttacker = (uint32)pCall->m_aIntegers[0];
    Fightcontroller__Requestnewposition(rAttacker);
}

static void ScriptThunk_Guardquartercontroller__Initializeweaponstorage(ScriptCall *pCall)
{
    REF Ref = (uint32)pCall->m_aIntegers[0];
    REF rWeaponTemplate = (uint32)pCall->m_aIntegers[1];
    Guardquartercontroller__Initializeweaponstorage(Ref, rWeaponTemplate);
}

static void ScriptThunk_Guardquartercontroller__Registeractor(ScriptCall *pCall)
{
    REF Ref = (uint32)pCall->m_aIntegers[0];
    REF rActor = (uint32)pCall->m_aIntegers[1];
    Guardquartercontroller__Registeractor(Ref, rActor);
}

static void ScriptThunk_Guardquartercontroller__Delegatetask(ScriptCall *pCall)
{
    REF Ref = (uint32)pCall->m_aIntegers[0];
    sGQCTask task = ScriptTaskFromCall(pCall, 1);
    Guardquartercontroller__Delegatetask(Ref, task);
}

static void ScriptThunk_Guardquartercontroller__Taskdone(ScriptCall *pCall)
{
    REF Ref = (uint32)pCall->m_aIntegers[0];
    REF rGuard = (uint32)pCall->m_aIntegers[1];
    Guardquartercontroller__Taskdone(Ref, rGuard);
}

static void ScriptThunk_Guardquartercontroller__Accepttask(ScriptCall *pCall)
{
    REF Ref = (uint32)pCall->m_aIntegers[0];
    sGQCTask task = ScriptTaskFromCall(pCall, 1);
    Guardquartercontroller__Accepttask(Ref, task);
}

static void ScriptThunk_Guardquartercontroller__Actornotavailable(ScriptCall *pCall)
{
    REF Ref = (uint32)pCall->m_aIntegers[0];
    REF rGuard = (uint32)pCall->m_aIntegers[1];
    Guardquartercontroller__Actornotavailable(Ref, rGuard);
}

static void ScriptThunk_Guardquartercontroller__Getclosestbodybagbox(ScriptCall *pCall)
{
    REF Ref = (uint32)pCall->m_aIntegers[0];
    REF rActor = (uint32)pCall->m_aIntegers[1];
    pCall->m_lResult = ScriptNarrowRef(Guardquartercontroller__Getclosestbodybagbox(Ref, rActor), "Guardquartercontroller__Getclosestbodybagbox");
}

static void ScriptThunk_Guardquartercontroller__Decreasebodybagboxcapacity(ScriptCall *pCall)
{
    REF Ref = (uint32)pCall->m_aIntegers[0];
    REF rBox = (uint32)pCall->m_aIntegers[1];
    Guardquartercontroller__Decreasebodybagboxcapacity(Ref, rBox);
}

static void ScriptThunk_Guardquartercontroller__Canaddweapontostorage(ScriptCall *pCall)
{
    REF Ref = (uint32)pCall->m_aIntegers[0];
    REF rWeapon = (uint32)pCall->m_aIntegers[1];
    pCall->m_lResult = (uint32)(Guardquartercontroller__Canaddweapontostorage(Ref, rWeapon));
}

static void ScriptThunk_Guardquartercontroller__Placeweaponinstorage(ScriptCall *pCall)
{
    REF Ref = (uint32)pCall->m_aIntegers[0];
    REF rWeapon = (uint32)pCall->m_aIntegers[1];
    Guardquartercontroller__Placeweaponinstorage(Ref, rWeapon);
}

static void ScriptThunk_Guardquartercontroller__Removeweaponfromstorage(ScriptCall *pCall)
{
    REF Ref = (uint32)pCall->m_aIntegers[0];
    REF rWeapon = (uint32)pCall->m_aIntegers[1];
    Guardquartercontroller__Removeweaponfromstorage(Ref, rWeapon);
}

static void ScriptThunk_Guardquartercontroller__Getstorageposdirref(ScriptCall *pCall)
{
    REF Ref = (uint32)pCall->m_aIntegers[0];
    v3 &pos = *(v3 *)ScriptCallPointer(pCall, 1);
    v3 &dir = *(v3 *)ScriptCallPointer(pCall, 2);
    uint32 *pRBoxSlot = (uint32 *)ScriptCallPointer(pCall, 3);
    REF rBox = *pRBoxSlot;
    Guardquartercontroller__Getstorageposdirref(Ref, pos, dir, rBox);
    *pRBoxSlot = ScriptNarrowRef(rBox, "Guardquartercontroller__Getstorageposdirref");
}

static void ScriptThunk_Guardquartercontroller__Isweaponinstorage(ScriptCall *pCall)
{
    REF Ref = (uint32)pCall->m_aIntegers[0];
    REF rWeaponTemplate = (uint32)pCall->m_aIntegers[1];
    pCall->m_lResult = (uint32)(Guardquartercontroller__Isweaponinstorage(Ref, rWeaponTemplate));
}

static void ScriptThunk_Guardquartercontroller__Getweaponreffromstorage(ScriptCall *pCall)
{
    REF Ref = (uint32)pCall->m_aIntegers[0];
    REF rWeaponTemplate = (uint32)pCall->m_aIntegers[1];
    pCall->m_lResult = ScriptNarrowRef(Guardquartercontroller__Getweaponreffromstorage(Ref, rWeaponTemplate), "Guardquartercontroller__Getweaponreffromstorage");
}

static void ScriptThunk_Dialog__Startdialog(ScriptCall *pCall)
{
    REF rActor1 = (uint32)pCall->m_aIntegers[0];
    REF rActor2 = (uint32)pCall->m_aIntegers[1];
    const char *szPrefix = (const char *)ScriptCallPointer(pCall, 2);
    const char *szActor1 = (const char *)ScriptCallPointer(pCall, 3);
    const char *szActor2 = (const char *)ScriptCallPointer(pCall, 4);
    Dialog__Startdialog(rActor1, rActor2, szPrefix, szActor1, szActor2);
}

static void ScriptThunk_Dialog__Startonelinerdialog(ScriptCall *pCall)
{
    REF rActor1 = (uint32)pCall->m_aIntegers[0];
    REF rActor2 = (uint32)pCall->m_aIntegers[1];
    const char *szPrefix = (const char *)ScriptCallPointer(pCall, 2);
    Dialog__Startonelinerdialog(rActor1, rActor2, szPrefix);
}

static void ScriptThunk_Dialog__Startonelinerdialognoturn(ScriptCall *pCall)
{
    REF rActor1 = (uint32)pCall->m_aIntegers[0];
    REF rActor2 = (uint32)pCall->m_aIntegers[1];
    const char *szPrefix = (const char *)ScriptCallPointer(pCall, 2);
    Dialog__Startonelinerdialognoturn(rActor1, rActor2, szPrefix);
}

static void ScriptThunk_Dialog__Pushdialogcamera(ScriptCall *pCall)
{
    REF rActor1 = (uint32)pCall->m_aIntegers[0];
    REF rActor2 = (uint32)pCall->m_aIntegers[1];
    Dialog__Pushdialogcamera(rActor1, rActor2);
}

static void ScriptThunk_Dialog__Popdialogcamera(ScriptCall *pCall)
{
    Dialog__Popdialogcamera();
}

static void ScriptThunk_Dialog__Startdialogex(ScriptCall *pCall)
{
    REF rActor1 = (uint32)pCall->m_aIntegers[0];
    REF rActor2 = (uint32)pCall->m_aIntegers[1];
    const char *szPrefix = (const char *)ScriptCallPointer(pCall, 2);
    const char *szActor1 = (const char *)ScriptCallPointer(pCall, 3);
    const char *szActor2 = (const char *)ScriptCallPointer(pCall, 4);
    int start = (int)(uint32)pCall->m_aIntegers[5];
    unsigned char bTurnA = (unsigned char)(uint32)pCall->m_aIntegers[6];
    unsigned char bTurnB = (unsigned char)(uint32)pCall->m_aIntegers[7];
    unsigned char bPlayActorAnimA = (unsigned char)(uint32)pCall->m_aIntegers[8];
    unsigned char bPlayActorAnimB = (unsigned char)(uint32)pCall->m_aIntegers[9];
    Dialog__Startdialogex(rActor1, rActor2, szPrefix, szActor1, szActor2, start, bTurnA, bTurnB, bPlayActorAnimA, bPlayActorAnimB);
}

static void ScriptThunk_Dialog__Isplaying(ScriptCall *pCall)
{
    pCall->m_lResult = (uint32)(Dialog__Isplaying());
}

static void ScriptThunk_Dialog__Setnotifytarget(ScriptCall *pCall)
{
    REF rTarget = (uint32)pCall->m_aIntegers[0];
    ScriptPayload msgMessagePayload;
    ZSC_EVENT msgMessage = ScriptEventFromCall(pCall, 1);
    msgMessage.pData = ScriptPayloadFromScript(msgMessage.zmsg, msgMessage.pData, &msgMessagePayload);
    Dialog__Setnotifytarget(rTarget, msgMessage);
    ScriptPayloadBackToScript(&msgMessagePayload);
}

static void ScriptThunk_Dialog__Stopdialog(ScriptCall *pCall)
{
    Dialog__Stopdialog();
}

static void ScriptThunk_Dialog__Actorplaynextdialog(ScriptCall *pCall)
{
    REF rActor = (uint32)pCall->m_aIntegers[0];
    const char *sPrefix = (const char *)ScriptCallPointer(pCall, 1);
    int iNumber = (int)(uint32)pCall->m_aIntegers[2];
    const char *sPostfix = (const char *)ScriptCallPointer(pCall, 3);
    pCall->m_lResult = (uint32)(Dialog__Actorplaynextdialog(rActor, sPrefix, iNumber, sPostfix));
}

static void ScriptThunk_Dialog__Setdialogskipable(ScriptCall *pCall)
{
    unsigned char bValue = (unsigned char)(uint32)pCall->m_aIntegers[0];
    Dialog__Setdialogskipable(bValue);
}

static void ScriptThunk_Dialog__Sethmposbeforedialog(ScriptCall *pCall)
{
    v3 Pos = *(const v3 *)ScriptCallPointer(pCall, 0);
    Dialog__Sethmposbeforedialog(Pos);
}

static void ScriptThunk_Zusepoint__Lock(ScriptCall *pCall)
{
    REF Ref = (uint32)pCall->m_aIntegers[0];
    Zusepoint__Lock(Ref);
}

static void ScriptThunk_Zusepoint__Unlock(ScriptCall *pCall)
{
    REF Ref = (uint32)pCall->m_aIntegers[0];
    Zusepoint__Unlock(Ref);
}

static void ScriptThunk_Zusepoint__Changeprobability(ScriptCall *pCall)
{
    REF Ref = (uint32)pCall->m_aIntegers[0];
    float fProb = pCall->m_aFloats[0];
    Zusepoint__Changeprobability(Ref, fProb);
}

static void ScriptThunk_Zusepoint__Relocate(ScriptCall *pCall)
{
    REF Ref = (uint32)pCall->m_aIntegers[0];
    Zusepoint__Relocate(Ref);
}

static void ScriptThunk_Zusepoint__Islocked(ScriptCall *pCall)
{
    REF Ref = (uint32)pCall->m_aIntegers[0];
    pCall->m_lResult = (uint32)(Zusepoint__Islocked(Ref));
}

static void ScriptThunk_Zgeom__Getsize(ScriptCall *pCall)
{
    REF Ref = (uint32)pCall->m_aIntegers[1];
    *(v3 *)ScriptCallPointer(pCall, 0) = Zgeom__Getsize(Ref);
    pCall->m_lResult = pCall->m_aIntegers[0];
}

static void ScriptThunk_Zgeom__Setposition(ScriptCall *pCall)
{
    REF Ref = (uint32)pCall->m_aIntegers[0];
    float x = pCall->m_aFloats[0];
    float y = pCall->m_aFloats[1];
    float z = pCall->m_aFloats[2];
    Zgeom__Setposition(Ref, x, y, z);
}

static void ScriptThunk_Zgeom__Getposition(ScriptCall *pCall)
{
    REF Ref = (uint32)pCall->m_aIntegers[1];
    *(v3 *)ScriptCallPointer(pCall, 0) = Zgeom__Getposition(Ref);
    pCall->m_lResult = pCall->m_aIntegers[0];
}

static void ScriptThunk_Zgeom__Getlocalpoint(ScriptCall *pCall)
{
    REF Ref = (uint32)pCall->m_aIntegers[0];
    v3 &pos = *(v3 *)ScriptCallPointer(pCall, 1);
    Zgeom__Getlocalpoint(Ref, pos);
}

static void ScriptThunk_Zgeom__Getposdir(ScriptCall *pCall)
{
    REF Ref = (uint32)pCall->m_aIntegers[0];
    v3 &pos = *(v3 *)ScriptCallPointer(pCall, 1);
    v3 &dir = *(v3 *)ScriptCallPointer(pCall, 2);
    Zgeom__Getposdir(Ref, pos, dir);
}

static void ScriptThunk_Zgeom__Setposdir(ScriptCall *pCall)
{
    REF Ref = (uint32)pCall->m_aIntegers[0];
    v3 &pos = *(v3 *)ScriptCallPointer(pCall, 1);
    v3 &dir = *(v3 *)ScriptCallPointer(pCall, 2);
    Zgeom__Setposdir(Ref, pos, dir);
}

static void ScriptThunk_Zgeom__Getclosestposdirinbox(ScriptCall *pCall)
{
    REF Ref = (uint32)pCall->m_aIntegers[0];
    REF rCage = (uint32)pCall->m_aIntegers[1];
    REF rObj = (uint32)pCall->m_aIntegers[2];
    float dist = pCall->m_aFloats[0];
    v3 &boxPos = *(v3 *)ScriptCallPointer(pCall, 3);
    v3 &boxDir = *(v3 *)ScriptCallPointer(pCall, 4);
    pCall->m_lResult = (uint32)(Zgeom__Getclosestposdirinbox(Ref, rCage, rObj, dist, boxPos, boxDir));
}

static void ScriptThunk_Zgeom__Getdistancetoobject(ScriptCall *pCall)
{
    REF Ref = (uint32)pCall->m_aIntegers[0];
    REF rObject = (uint32)pCall->m_aIntegers[1];
    pCall->m_fResult = Zgeom__Getdistancetoobject(Ref, rObject);
}

static void ScriptThunk_Zgeom__Getdistancetopos(ScriptCall *pCall)
{
    REF Ref = (uint32)pCall->m_aIntegers[0];
    v3 pos = *(const v3 *)ScriptCallPointer(pCall, 1);
    pCall->m_fResult = Zgeom__Getdistancetopos(Ref, pos);
}

static void ScriptThunk_Zgeom__Hascontroller(ScriptCall *pCall)
{
    REF Ref = (uint32)pCall->m_aIntegers[0];
    const char *name = (const char *)ScriptCallPointer(pCall, 1);
    pCall->m_lResult = (uint32)(Zgeom__Hascontroller(Ref, name));
}

static void ScriptThunk_Zgeom__Getcontroller(ScriptCall *pCall)
{
    REF Ref = (uint32)pCall->m_aIntegers[0];
    const char *name = (const char *)ScriptCallPointer(pCall, 1);
    pCall->m_lResult = ScriptNarrowRef(Zgeom__Getcontroller(Ref, name), "Zgeom__Getcontroller");
}

static void ScriptThunk_Zgeom__Getangletoobject(ScriptCall *pCall)
{
    REF Ref = (uint32)pCall->m_aIntegers[0];
    REF rObj = (uint32)pCall->m_aIntegers[1];
    pCall->m_fResult = Zgeom__Getangletoobject(Ref, rObj);
}

static void ScriptThunk_Zgeom__Getangletodir(ScriptCall *pCall)
{
    REF Ref = (uint32)pCall->m_aIntegers[0];
    v3 dir = *(const v3 *)ScriptCallPointer(pCall, 1);
    pCall->m_fResult = Zgeom__Getangletodir(Ref, dir);
}

static void ScriptThunk_Zgeom__Getangletogeomdir(ScriptCall *pCall)
{
    REF Ref = (uint32)pCall->m_aIntegers[0];
    REF rObj = (uint32)pCall->m_aIntegers[1];
    pCall->m_fResult = Zgeom__Getangletogeomdir(Ref, rObj);
}

static void ScriptThunk_Zgeom__Copyobjectposdir(ScriptCall *pCall)
{
    REF Ref = (uint32)pCall->m_aIntegers[0];
    REF rSource = (uint32)pCall->m_aIntegers[1];
    Zgeom__Copyobjectposdir(Ref, rSource);
}

static void ScriptThunk_Zgeom__Copyobjectpos(ScriptCall *pCall)
{
    REF Ref = (uint32)pCall->m_aIntegers[0];
    REF rSource = (uint32)pCall->m_aIntegers[1];
    Zgeom__Copyobjectpos(Ref, rSource);
}

static void ScriptThunk_Zgeom__Copyobjectdir(ScriptCall *pCall)
{
    REF Ref = (uint32)pCall->m_aIntegers[0];
    REF rSource = (uint32)pCall->m_aIntegers[1];
    Zgeom__Copyobjectdir(Ref, rSource);
}

static void ScriptThunk_Zgeom__Getobjectrelpos(ScriptCall *pCall)
{
    REF Ref = (uint32)pCall->m_aIntegers[1];
    float x = pCall->m_aFloats[0];
    float y = pCall->m_aFloats[1];
    float z = pCall->m_aFloats[2];
    *(v3 *)ScriptCallPointer(pCall, 0) = Zgeom__Getobjectrelpos(Ref, x, y, z);
    pCall->m_lResult = pCall->m_aIntegers[0];
}

static void ScriptThunk_Zgeom__Checkworldpointinside(ScriptCall *pCall)
{
    REF Ref = (uint32)pCall->m_aIntegers[0];
    v3 p = *(const v3 *)ScriptCallPointer(pCall, 1);
    pCall->m_lResult = (uint32)(Zgeom__Checkworldpointinside(Ref, p));
}

static void ScriptThunk_Zgeom__Isinview(ScriptCall *pCall)
{
    REF Ref = (uint32)pCall->m_aIntegers[0];
    pCall->m_lResult = (uint32)(Zgeom__Isinview(Ref));
}

static void ScriptThunk_Zgeom__Printname(ScriptCall *pCall)
{
    REF Ref = (uint32)pCall->m_aIntegers[0];
    Zgeom__Printname(Ref);
}

static void ScriptThunk_Zgeom__Getdistancetoitem(ScriptCall *pCall)
{
    REF Ref = (uint32)pCall->m_aIntegers[0];
    REF rItem = (uint32)pCall->m_aIntegers[1];
    pCall->m_fResult = Zgeom__Getdistancetoitem(Ref, rItem);
}

static void ScriptThunk_Zgeom__Makeinactive(ScriptCall *pCall)
{
    REF Ref = (uint32)pCall->m_aIntegers[0];
    Zgeom__Makeinactive(Ref);
}

static void ScriptThunk_Zgeom__Makeactive(ScriptCall *pCall)
{
    REF Ref = (uint32)pCall->m_aIntegers[0];
    Zgeom__Makeactive(Ref);
}

static void ScriptThunk_Zgeom__Hide(ScriptCall *pCall)
{
    REF Ref = (uint32)pCall->m_aIntegers[0];
    unsigned char bValue = (unsigned char)(uint32)pCall->m_aIntegers[1];
    Zgeom__Hide(Ref, bValue);
}

static void ScriptThunk_Zgeom__Getcurrentroom(ScriptCall *pCall)
{
    REF Ref = (uint32)pCall->m_aIntegers[0];
    pCall->m_lResult = ScriptNarrowRef(Zgeom__Getcurrentroom(Ref), "Zgeom__Getcurrentroom");
}

static void ScriptThunk_Zgeom__Numberofexitsfromgeomscurrentroom(ScriptCall *pCall)
{
    REF Ref = (uint32)pCall->m_aIntegers[0];
    REF rGeom = (uint32)pCall->m_aIntegers[1];
    pCall->m_lResult = (uint32)(Zgeom__Numberofexitsfromgeomscurrentroom(Ref, rGeom));
}

static void ScriptThunk_Zhm3Boid__Die(ScriptCall *pCall)
{
    REF Ref = (uint32)pCall->m_aIntegers[0];
    Zhm3Boid__Die(Ref);
}

static void ScriptThunk_Zhm3Boid__Getdistancefrombonetoobject(ScriptCall *pCall)
{
    REF Ref = (uint32)pCall->m_aIntegers[0];
    int bone = (int)(uint32)pCall->m_aIntegers[1];
    REF rObj = (uint32)pCall->m_aIntegers[2];
    pCall->m_fResult = Zhm3Boid__Getdistancefrombonetoobject(Ref, bone, rObj);
}

static void ScriptThunk_Zhm3Boid__Getfacing(ScriptCall *pCall)
{
    REF Ref = (uint32)pCall->m_aIntegers[1];
    *(v3 *)ScriptCallPointer(pCall, 0) = Zhm3Boid__Getfacing(Ref);
    pCall->m_lResult = pCall->m_aIntegers[0];
}

static void ScriptThunk_Zhm3Boid__Disableboid(ScriptCall *pCall)
{
    REF Ref = (uint32)pCall->m_aIntegers[0];
    Zhm3Boid__Disableboid(Ref);
}

static void ScriptThunk_Zhm3Boid__Shootintoground(ScriptCall *pCall)
{
    REF Ref = (uint32)pCall->m_aIntegers[0];
    Zhm3Boid__Shootintoground(Ref);
}

static void ScriptThunk_Zhm3Boid__Disableallbehaviors(ScriptCall *pCall)
{
    REF Ref = (uint32)pCall->m_aIntegers[0];
    Zhm3Boid__Disableallbehaviors(Ref);
}

static void ScriptThunk_Zhm3Boid__Updatelocalspace(ScriptCall *pCall)
{
    REF Ref = (uint32)pCall->m_aIntegers[0];
    unsigned char bOnOff = (unsigned char)(uint32)pCall->m_aIntegers[1];
    Zhm3Boid__Updatelocalspace(Ref, bOnOff);
}

static void ScriptThunk_Zhm3Boid__Setminmaxspeed(ScriptCall *pCall)
{
    REF Ref = (uint32)pCall->m_aIntegers[0];
    float minSpeed = pCall->m_aFloats[0];
    float maxSpeed = pCall->m_aFloats[1];
    Zhm3Boid__Setminmaxspeed(Ref, minSpeed, maxSpeed);
}

static void ScriptThunk_Zhm3Boid__Resetspeed(ScriptCall *pCall)
{
    REF Ref = (uint32)pCall->m_aIntegers[0];
    Zhm3Boid__Resetspeed(Ref);
}

static void ScriptThunk_Zhm3Boid__Setminmaxforce(ScriptCall *pCall)
{
    REF Ref = (uint32)pCall->m_aIntegers[0];
    float minForce = pCall->m_aFloats[0];
    float maxForce = pCall->m_aFloats[1];
    Zhm3Boid__Setminmaxforce(Ref, minForce, maxForce);
}

static void ScriptThunk_Zhm3Boid__Setvisionrangeandangle(ScriptCall *pCall)
{
    REF Ref = (uint32)pCall->m_aIntegers[0];
    float range = pCall->m_aFloats[0];
    float angle = pCall->m_aFloats[1];
    Zhm3Boid__Setvisionrangeandangle(Ref, range, angle);
}

static void ScriptThunk_Zhm3Boid__Applyconstantforce(ScriptCall *pCall)
{
    REF Ref = (uint32)pCall->m_aIntegers[0];
    float x = pCall->m_aFloats[0];
    float y = pCall->m_aFloats[1];
    float z = pCall->m_aFloats[2];
    unsigned char onOff = (unsigned char)(uint32)pCall->m_aIntegers[1];
    Zhm3Boid__Applyconstantforce(Ref, x, y, z, onOff);
}

static void ScriptThunk_Zhm3Boid__Enablebanking(ScriptCall *pCall)
{
    REF Ref = (uint32)pCall->m_aIntegers[0];
    unsigned char bOnOff = (unsigned char)(uint32)pCall->m_aIntegers[1];
    Zhm3Boid__Enablebanking(Ref, bOnOff);
}

static void ScriptThunk_Zhm3Boid__Setforceconstraint(ScriptCall *pCall)
{
    REF Ref = (uint32)pCall->m_aIntegers[0];
    float x = pCall->m_aFloats[0];
    float y = pCall->m_aFloats[1];
    float z = pCall->m_aFloats[2];
    Zhm3Boid__Setforceconstraint(Ref, x, y, z);
}

static void ScriptThunk_Zhm3Boid__Enableseparation(ScriptCall *pCall)
{
    REF Ref = (uint32)pCall->m_aIntegers[0];
    float separationDist = pCall->m_aFloats[0];
    int priority = (int)(uint32)pCall->m_aIntegers[1];
    Zhm3Boid__Enableseparation(Ref, separationDist, priority);
}

static void ScriptThunk_Zhm3Boid__Enablecohesion(ScriptCall *pCall)
{
    REF Ref = (uint32)pCall->m_aIntegers[0];
    int priority = (int)(uint32)pCall->m_aIntegers[1];
    Zhm3Boid__Enablecohesion(Ref, priority);
}

static void ScriptThunk_Zhm3Boid__Enableallignment(ScriptCall *pCall)
{
    REF Ref = (uint32)pCall->m_aIntegers[0];
    int priority = (int)(uint32)pCall->m_aIntegers[1];
    Zhm3Boid__Enableallignment(Ref, priority);
}

static void ScriptThunk_Zhm3Boid__Enableflee(ScriptCall *pCall)
{
    REF Ref = (uint32)pCall->m_aIntegers[0];
    REF rFlee = (uint32)pCall->m_aIntegers[1];
    float threshold = pCall->m_aFloats[0];
    int priority = (int)(uint32)pCall->m_aIntegers[2];
    Zhm3Boid__Enableflee(Ref, rFlee, threshold, priority);
}

static void ScriptThunk_Zhm3Boid__Enablefall(ScriptCall *pCall)
{
    REF Ref = (uint32)pCall->m_aIntegers[0];
    float x = pCall->m_aFloats[0];
    float y = pCall->m_aFloats[1];
    float z = pCall->m_aFloats[2];
    int priority = (int)(uint32)pCall->m_aIntegers[1];
    Zhm3Boid__Enablefall(Ref, x, y, z, priority);
}

static void ScriptThunk_Zhm3Boid__Enablestayinbox(ScriptCall *pCall)
{
    REF Ref = (uint32)pCall->m_aIntegers[0];
    REF rBox = (uint32)pCall->m_aIntegers[1];
    int priority = (int)(uint32)pCall->m_aIntegers[2];
    Zhm3Boid__Enablestayinbox(Ref, rBox, priority);
}

static void ScriptThunk_Zhm3Boid__Enablestayinspherepos(ScriptCall *pCall)
{
    REF Ref = (uint32)pCall->m_aIntegers[0];
    v3 p = *(const v3 *)ScriptCallPointer(pCall, 1);
    float radius = pCall->m_aFloats[0];
    int priority = (int)(uint32)pCall->m_aIntegers[2];
    Zhm3Boid__Enablestayinspherepos(Ref, p, radius, priority);
}

static void ScriptThunk_Zhm3Boid__Enablestayinsphere(ScriptCall *pCall)
{
    REF Ref = (uint32)pCall->m_aIntegers[0];
    REF Sphere = (uint32)pCall->m_aIntegers[1];
    float radius = pCall->m_aFloats[0];
    int priority = (int)(uint32)pCall->m_aIntegers[2];
    Zhm3Boid__Enablestayinsphere(Ref, Sphere, radius, priority);
}

static void ScriptThunk_Zhm3Boid__Enablefollowwaypoints(ScriptCall *pCall)
{
    REF Ref = (uint32)pCall->m_aIntegers[0];
    REF rWpList = (uint32)pCall->m_aIntegers[1];
    float swDist = pCall->m_aFloats[0];
    int mode = (int)(uint32)pCall->m_aIntegers[2];
    int priority = (int)(uint32)pCall->m_aIntegers[3];
    Zhm3Boid__Enablefollowwaypoints(Ref, rWpList, swDist, mode, priority);
}

static void ScriptThunk_Zhm3Boid__Enablewander2D(ScriptCall *pCall)
{
    REF Ref = (uint32)pCall->m_aIntegers[0];
    float dtheta = pCall->m_aFloats[0];
    float radius = pCall->m_aFloats[1];
    float OffsetX = pCall->m_aFloats[2];
    float OffsetZ = pCall->m_aFloats[3];
    int priority = (int)(uint32)pCall->m_aIntegers[1];
    Zhm3Boid__Enablewander2D(Ref, dtheta, radius, OffsetX, OffsetZ, priority);
}

static void ScriptThunk_Zhm3Boid__Enableseekref(ScriptCall *pCall)
{
    REF Ref = (uint32)pCall->m_aIntegers[0];
    REF rTarget = (uint32)pCall->m_aIntegers[1];
    int priority = (int)(uint32)pCall->m_aIntegers[2];
    Zhm3Boid__Enableseekref(Ref, rTarget, priority);
}

static void ScriptThunk_Zhm3Boid__Enableseekpos(ScriptCall *pCall)
{
    REF Ref = (uint32)pCall->m_aIntegers[0];
    v3 p = *(const v3 *)ScriptCallPointer(pCall, 1);
    int priority = (int)(uint32)pCall->m_aIntegers[2];
    Zhm3Boid__Enableseekpos(Ref, p, priority);
}

static void ScriptThunk_Zhm3Boid__Enablefallbehavior(ScriptCall *pCall)
{
    REF Ref = (uint32)pCall->m_aIntegers[0];
    float x = pCall->m_aFloats[0];
    float y = pCall->m_aFloats[1];
    float z = pCall->m_aFloats[2];
    int priority = (int)(uint32)pCall->m_aIntegers[1];
    Zhm3Boid__Enablefallbehavior(Ref, x, y, z, priority);
}

static void ScriptThunk_Zhm3Boid__Setdragtarget(ScriptCall *pCall)
{
    REF Ref = (uint32)pCall->m_aIntegers[0];
    REF rTarget = (uint32)pCall->m_aIntegers[1];
    int boneNr = (int)(uint32)pCall->m_aIntegers[2];
    v3 pos = *(const v3 *)ScriptCallPointer(pCall, 3);
    Zhm3Boid__Setdragtarget(Ref, rTarget, boneNr, pos);
}

static void ScriptThunk_Zhm3Boid__Releasedragtarget(ScriptCall *pCall)
{
    REF Ref = (uint32)pCall->m_aIntegers[0];
    unsigned char bDisable = (unsigned char)(uint32)pCall->m_aIntegers[1];
    Zhm3Boid__Releasedragtarget(Ref, bDisable);
}

static void ScriptThunk_Zhm3Boid__Setpos(ScriptCall *pCall)
{
    REF Ref = (uint32)pCall->m_aIntegers[0];
    float x = pCall->m_aFloats[0];
    float y = pCall->m_aFloats[1];
    float z = pCall->m_aFloats[2];
    Zhm3Boid__Setpos(Ref, x, y, z);
}

static void ScriptThunk_Zhm3Boid__Setglobalbonescale(ScriptCall *pCall)
{
    REF Ref = (uint32)pCall->m_aIntegers[0];
    float fScale = pCall->m_aFloats[0];
    Zhm3Boid__Setglobalbonescale(Ref, fScale);
}

static void ScriptThunk_Friskbox__Addguardtofriskbox(ScriptCall *pCall)
{
    REF Ref = (uint32)pCall->m_aIntegers[0];
    REF rGuard = (uint32)pCall->m_aIntegers[1];
    Friskbox__Addguardtofriskbox(Ref, rGuard);
}

static void ScriptThunk_Friskbox__Removeguardfromfriskbox(ScriptCall *pCall)
{
    REF Ref = (uint32)pCall->m_aIntegers[0];
    REF rGuard = (uint32)pCall->m_aIntegers[1];
    Friskbox__Removeguardfromfriskbox(Ref, rGuard);
}

static void ScriptThunk_Friskbox__Setenabled(ScriptCall *pCall)
{
    REF Ref = (uint32)pCall->m_aIntegers[0];
    unsigned char bValue = (unsigned char)(uint32)pCall->m_aIntegers[1];
    Friskbox__Setenabled(Ref, bValue);
}

static void ScriptThunk_Friskbox__Isenabled(ScriptCall *pCall)
{
    REF Ref = (uint32)pCall->m_aIntegers[0];
    pCall->m_lResult = (uint32)(Friskbox__Isenabled(Ref));
}

static void ScriptThunk_Friskbox__Playfriskokanimmirrored(ScriptCall *pCall)
{
    REF Ref = (uint32)pCall->m_aIntegers[0];
    REF rFriskGuard = (uint32)pCall->m_aIntegers[1];
    pCall->m_lResult = (uint32)(Friskbox__Playfriskokanimmirrored(Ref, rFriskGuard));
}

static void ScriptThunk_Friskbox__Addsuitcase(ScriptCall *pCall)
{
    REF Ref = (uint32)pCall->m_aIntegers[0];
    REF rSuitcase = (uint32)pCall->m_aIntegers[1];
    Friskbox__Addsuitcase(Ref, rSuitcase);
}

static void ScriptThunk_Friskbox__Removesuitcase(ScriptCall *pCall)
{
    REF Ref = (uint32)pCall->m_aIntegers[0];
    REF rSuitcase = (uint32)pCall->m_aIntegers[1];
    Friskbox__Removesuitcase(Ref, rSuitcase);
}

static void ScriptThunk_Friskbox__Ishitmancarryingconfsuitcase(ScriptCall *pCall)
{
    REF Ref = (uint32)pCall->m_aIntegers[0];
    pCall->m_lResult = (uint32)(Friskbox__Ishitmancarryingconfsuitcase(Ref));
}

static void ScriptThunk_Friskbox__Setsuitcaseplaced(ScriptCall *pCall)
{
    REF Ref = (uint32)pCall->m_aIntegers[0];
    REF rSuitcase = (uint32)pCall->m_aIntegers[1];
    Friskbox__Setsuitcaseplaced(Ref, rSuitcase);
}

static void ScriptThunk_Friskbox__Issurrendweaponenabled(ScriptCall *pCall)
{
    REF Ref = (uint32)pCall->m_aIntegers[0];
    pCall->m_lResult = (uint32)(Friskbox__Issurrendweaponenabled(Ref));
}

static void ScriptThunk_Friskbox__Canpickupweaponsitems(ScriptCall *pCall)
{
    REF Ref = (uint32)pCall->m_aIntegers[0];
    pCall->m_lResult = (uint32)(Friskbox__Canpickupweaponsitems(Ref));
}

static void ScriptThunk_Friskbox__Sethitmanssuitcasechecked(ScriptCall *pCall)
{
    REF Ref = (uint32)pCall->m_aIntegers[0];
    unsigned char b = (unsigned char)(uint32)pCall->m_aIntegers[1];
    Friskbox__Sethitmanssuitcasechecked(Ref, b);
}

static void ScriptThunk_Osd__Addinfo(ScriptCall *pCall)
{
    const char *StringName = (const char *)ScriptCallPointer(pCall, 0);
    const char *Append = (const char *)ScriptCallPointer(pCall, 1);
    Osd__Addinfo(StringName, Append);
}

static void ScriptThunk_Osd__Addtickoffmark(ScriptCall *pCall)
{
    Osd__Addtickoffmark();
}

static void ScriptThunk_Zhm3Securitycamera__Getfusebox(ScriptCall *pCall)
{
    REF rthis = (uint32)pCall->m_aIntegers[0];
    pCall->m_lResult = ScriptNarrowRef(Zhm3Securitycamera__Getfusebox(rthis), "Zhm3Securitycamera__Getfusebox");
}

static void ScriptThunk_Zhm3Securitycamera__Getradiochannel(ScriptCall *pCall)
{
    REF rthis = (uint32)pCall->m_aIntegers[0];
    pCall->m_lResult = (uint32)(Zhm3Securitycamera__Getradiochannel(rthis));
}

static void ScriptThunk_Zhm3Securitycamera__Getfootpoint(ScriptCall *pCall)
{
    REF rthis = (uint32)pCall->m_aIntegers[1];
    *(v3 *)ScriptCallPointer(pCall, 0) = Zhm3Securitycamera__Getfootpoint(rthis);
    pCall->m_lResult = pCall->m_aIntegers[0];
}

static void ScriptThunk_Poscontroller__Addactor(ScriptCall *pCall)
{
    REF Ref = (uint32)pCall->m_aIntegers[0];
    REF rActor = (uint32)pCall->m_aIntegers[1];
    Poscontroller__Addactor(Ref, rActor);
}

static void ScriptThunk_Poscontroller__Removeactor(ScriptCall *pCall)
{
    REF Ref = (uint32)pCall->m_aIntegers[0];
    REF rActor = (uint32)pCall->m_aIntegers[1];
    Poscontroller__Removeactor(Ref, rActor);
}

static void ScriptThunk_Poscontroller__Getposition(ScriptCall *pCall)
{
    REF Ref = (uint32)pCall->m_aIntegers[1];
    REF rActor = (uint32)pCall->m_aIntegers[2];
    *(v3 *)ScriptCallPointer(pCall, 0) = Poscontroller__Getposition(Ref, rActor);
    pCall->m_lResult = pCall->m_aIntegers[0];
}

static void ScriptThunk_M04Levelcontrol__Isglobeopen(ScriptCall *pCall)
{
    pCall->m_lResult = (uint32)(M04Levelcontrol__Isglobeopen());
}

static void ScriptThunk_M04Levelcontrol__Didhmtalktoagent(ScriptCall *pCall)
{
    pCall->m_lResult = (uint32)(M04Levelcontrol__Didhmtalktoagent());
}

static void ScriptThunk_M04Levelcontrol__Ishmashitman(ScriptCall *pCall)
{
    pCall->m_lResult = (uint32)(M04Levelcontrol__Ishmashitman());
}

static void ScriptThunk_M04Levelcontrol__Ishmasbodyguard(ScriptCall *pCall)
{
    pCall->m_lResult = (uint32)(M04Levelcontrol__Ishmasbodyguard());
}

static void ScriptThunk_M04Levelcontrol__Ishmaspatient(ScriptCall *pCall)
{
    pCall->m_lResult = (uint32)(M04Levelcontrol__Ishmaspatient());
}

static void ScriptThunk_M04Levelcontrol__Ishmasguard(ScriptCall *pCall)
{
    pCall->m_lResult = (uint32)(M04Levelcontrol__Ishmasguard());
}

static void ScriptThunk_M04Levelcontrol__Ishmaswarden(ScriptCall *pCall)
{
    pCall->m_lResult = (uint32)(M04Levelcontrol__Ishmaswarden());
}

static void ScriptThunk_M04Levelcontrol__Ishmastherapist(ScriptCall *pCall)
{
    pCall->m_lResult = (uint32)(M04Levelcontrol__Ishmastherapist());
}

static void ScriptThunk_M11Levelcontrol__Additemforcolicheck(ScriptCall *pCall)
{
    REF rItem = (uint32)pCall->m_aIntegers[0];
    REF rActor = (uint32)pCall->m_aIntegers[1];
    float fLength = pCall->m_aFloats[0];
    M11Levelcontrol__Additemforcolicheck(rItem, rActor, fLength);
}

static void ScriptThunk_M11Levelcontrol__Removeitemforcolicheck(ScriptCall *pCall)
{
    REF rItem = (uint32)pCall->m_aIntegers[0];
    M11Levelcontrol__Removeitemforcolicheck(rItem);
}

static void ScriptThunk_M11Levelcontrol__Activatecoliforactor(ScriptCall *pCall)
{
    REF rActor = (uint32)pCall->m_aIntegers[0];
    M11Levelcontrol__Activatecoliforactor(rActor);
}

static void ScriptThunk_M11Levelcontrol__Deactivatecoliforactor(ScriptCall *pCall)
{
    REF rActor = (uint32)pCall->m_aIntegers[0];
    M11Levelcontrol__Deactivatecoliforactor(rActor);
}

static void ScriptThunk_M11Levelcontrol__Setarranger(ScriptCall *pCall)
{
    REF rActor = (uint32)pCall->m_aIntegers[0];
    M11Levelcontrol__Setarranger(rActor);
}

static void ScriptThunk_M11Levelcontrol__Setangel(ScriptCall *pCall)
{
    REF rActor = (uint32)pCall->m_aIntegers[0];
    M11Levelcontrol__Setangel(rActor);
}

static void ScriptThunk_M11Levelcontrol__Usecomputer(ScriptCall *pCall)
{
    REF rComputer = (uint32)pCall->m_aIntegers[0];
    unsigned char bPlayFullAnim = (unsigned char)(uint32)pCall->m_aIntegers[1];
    M11Levelcontrol__Usecomputer(rComputer, bPlayFullAnim);
}

static void ScriptThunk_M11Levelcontrol__Throwknife(ScriptCall *pCall)
{
    REF rKnife = (uint32)pCall->m_aIntegers[0];
    M11Levelcontrol__Throwknife(rKnife);
}

static void ScriptThunk_M11Levelcontrol__Operateprojector(ScriptCall *pCall)
{
    REF rSwitch = (uint32)pCall->m_aIntegers[0];
    M11Levelcontrol__Operateprojector(rSwitch);
}

static void ScriptThunk_M11Levelcontrol__Startprojector(ScriptCall *pCall)
{
    unsigned char bStartProjector = (unsigned char)(uint32)pCall->m_aIntegers[0];
    M11Levelcontrol__Startprojector(bStartProjector);
}

static void ScriptThunk_M11Levelcontrol__Removefromwaterbox(ScriptCall *pCall)
{
    REF rActor = (uint32)pCall->m_aIntegers[0];
    M11Levelcontrol__Removefromwaterbox(rActor);
}

static void ScriptThunk_M11Levelcontrol__Karoketimeplayed(ScriptCall *pCall)
{
    pCall->m_fResult = M11Levelcontrol__Karoketimeplayed();
}

static void ScriptThunk_M11Levelcontrol__Disablecrowdframeupdate(ScriptCall *pCall)
{
    unsigned char bDisable = (unsigned char)(uint32)pCall->m_aIntegers[0];
    M11Levelcontrol__Disablecrowdframeupdate(bDisable);
}

static void ScriptThunk_M12Levelcontrol__Sionhighnoon(ScriptCall *pCall)
{
    M12Levelcontrol__Sionhighnoon();
}

static void ScriptThunk_M12Levelcontrol__Siafterhighnoon(ScriptCall *pCall)
{
    M12Levelcontrol__Siafterhighnoon();
}

static void ScriptThunk_M12Levelcontrol__Sihighnoonactive(ScriptCall *pCall)
{
    pCall->m_lResult = (uint32)(M12Levelcontrol__Sihighnoonactive());
}

static void ScriptThunk_M12Levelcontrol__Sihighnoonsilenced(ScriptCall *pCall)
{
    pCall->m_lResult = (uint32)(M12Levelcontrol__Sihighnoonsilenced());
}

static void ScriptThunk_M12Levelcontrol__Isweaponremotebomb(ScriptCall *pCall)
{
    REF rWeapon = (uint32)pCall->m_aIntegers[0];
    pCall->m_lResult = (uint32)(M12Levelcontrol__Isweaponremotebomb(rWeapon));
}

static void ScriptThunk_M12Levelcontrol__Displaybombhint(ScriptCall *pCall)
{
    M12Levelcontrol__Displaybombhint();
}

static void ScriptThunk_M12Levelcontrol__Moveobject(ScriptCall *pCall)
{
    REF rItem = (uint32)pCall->m_aIntegers[0];
    REF rFrom = (uint32)pCall->m_aIntegers[1];
    REF rTo = (uint32)pCall->m_aIntegers[2];
    float fLength = pCall->m_aFloats[0];
    float fPause = pCall->m_aFloats[1];
    M12Levelcontrol__Moveobject(rItem, rFrom, rTo, fLength, fPause);
}

static void ScriptThunk_M12Levelcontrol__Disablehitmancontrols(ScriptCall *pCall)
{
    unsigned char bDisable = (unsigned char)(uint32)pCall->m_aIntegers[0];
    M12Levelcontrol__Disablehitmancontrols(bDisable);
}

static void ScriptThunk_M12Levelcontrol__Hitmanfallforward(ScriptCall *pCall)
{
    M12Levelcontrol__Hitmanfallforward();
}

static void ScriptThunk_Holevelcontrol__Hideoutcheckitem(ScriptCall *pCall)
{
    REF rItem = (uint32)pCall->m_aIntegers[0];
    pCall->m_lResult = (uint32)(Holevelcontrol__Hideoutcheckitem(rItem));
}

static void ScriptThunk_Holevelcontrol__Checkcustomweaponstate(ScriptCall *pCall)
{
    REF rItem = (uint32)pCall->m_aIntegers[0];
    pCall->m_lResult = (uint32)(Holevelcontrol__Checkcustomweaponstate(rItem));
}

static void ScriptThunk_Holevelcontrol__Showhappysubtitle(ScriptCall *pCall)
{
    const char *pText = (const char *)ScriptCallPointer(pCall, 0);
    float fTime = pCall->m_aFloats[0];
    Holevelcontrol__Showhappysubtitle(pText, fTime);
}

static void ScriptThunk_Bloodtrail__Isbloodtrail(ScriptCall *pCall)
{
    REF rObj = (uint32)pCall->m_aIntegers[0];
    pCall->m_lResult = (uint32)(Bloodtrail__Isbloodtrail(rObj));
}

static void ScriptThunk_Bloodtrail__Getnexttrailpoint(ScriptCall *pCall)
{
    REF rCurrentPoint = (uint32)pCall->m_aIntegers[0];
    pCall->m_lResult = ScriptNarrowRef(Bloodtrail__Getnexttrailpoint(rCurrentPoint), "Bloodtrail__Getnexttrailpoint");
}

static void ScriptThunk_Bloodtrail__Gettrailnumber(ScriptCall *pCall)
{
    REF rCurrentPoint = (uint32)pCall->m_aIntegers[0];
    pCall->m_lResult = (uint32)(Bloodtrail__Gettrailnumber(rCurrentPoint));
}

static void ScriptThunk_Bloodtrail__Deactivatetrail(ScriptCall *pCall)
{
    REF rTrailPoint = (uint32)pCall->m_aIntegers[0];
    Bloodtrail__Deactivatetrail(rTrailPoint);
}

static void ScriptThunk_Cigs__Getcig(ScriptCall *pCall)
{
    REF Ref = (uint32)pCall->m_aIntegers[0];
    uint32 *pSmokeSlot = (uint32 *)ScriptCallPointer(pCall, 1);
    REF smoke = *pSmokeSlot;
    REF result = Cigs__Getcig(Ref, smoke);
    *pSmokeSlot = ScriptNarrowRef(smoke, "Cigs__Getcig");
    pCall->m_lResult = ScriptNarrowRef(result, "Cigs__Getcig");
}

static void ScriptThunk_Cigs__Freecig(ScriptCall *pCall)
{
    REF Ref = (uint32)pCall->m_aIntegers[0];
    REF r = (uint32)pCall->m_aIntegers[1];
    Cigs__Freecig(Ref, r);
}

static void ScriptThunk_Zlist__Getrndref(ScriptCall *pCall)
{
    REF Ref = (uint32)pCall->m_aIntegers[0];
    pCall->m_lResult = ScriptNarrowRef(Zlist__Getrndref(Ref), "Zlist__Getrndref");
}

static void ScriptThunk_Zlist__Getcount(ScriptCall *pCall)
{
    REF Ref = (uint32)pCall->m_aIntegers[0];
    pCall->m_lResult = (uint32)(Zlist__Getcount(Ref));
}

static void ScriptThunk_Zlist__Getref(ScriptCall *pCall)
{
    REF Ref = (uint32)pCall->m_aIntegers[0];
    int iNr = (int)(uint32)pCall->m_aIntegers[1];
    pCall->m_lResult = ScriptNarrowRef(Zlist__Getref(Ref, iNr), "Zlist__Getref");
}

static void ScriptThunk_Zlist__Getindex(ScriptCall *pCall)
{
    REF Ref = (uint32)pCall->m_aIntegers[0];
    REF rRef = (uint32)pCall->m_aIntegers[1];
    pCall->m_lResult = (uint32)(Zlist__Getindex(Ref, rRef));
}

static void ScriptThunk_Zlist__Contains(ScriptCall *pCall)
{
    REF Ref = (uint32)pCall->m_aIntegers[0];
    REF rRef = (uint32)pCall->m_aIntegers[1];
    pCall->m_lResult = (uint32)(Zlist__Contains(Ref, rRef));
}

static void ScriptThunk_Zlist__Add(ScriptCall *pCall)
{
    REF Ref = (uint32)pCall->m_aIntegers[0];
    REF rGeom = (uint32)pCall->m_aIntegers[1];
    Zlist__Add(Ref, rGeom);
}

static void ScriptThunk_Zlist__Remove(ScriptCall *pCall)
{
    REF Ref = (uint32)pCall->m_aIntegers[0];
    REF rGeom = (uint32)pCall->m_aIntegers[1];
    Zlist__Remove(Ref, rGeom);
}

static void ScriptThunk_Zlist__Clear(ScriptCall *pCall)
{
    REF Ref = (uint32)pCall->m_aIntegers[0];
    Zlist__Clear(Ref);
}

static void ScriptThunk_Zlist__Sendeventtolist(ScriptCall *pCall)
{
    REF Ref = (uint32)pCall->m_aIntegers[0];
    ScriptPayload evPayload;
    ZSC_EVENT ev = ScriptEventFromCall(pCall, 1);
    ev.pData = ScriptPayloadFromScript(ev.zmsg, ev.pData, &evPayload);
    Zlist__Sendeventtolist(Ref, ev);
    ScriptPayloadBackToScript(&evPayload);
}

static void ScriptThunk_Addlinedecay(ScriptCall *pCall)
{
    v3 p1 = *(const v3 *)ScriptCallPointer(pCall, 0);
    v3 p2 = *(const v3 *)ScriptCallPointer(pCall, 1);
    int icolor = (int)(uint32)pCall->m_aIntegers[2];
    float secsToLive = pCall->m_aFloats[0];
    Addlinedecay(p1, p2, icolor, secsToLive);
}

static void ScriptThunk_Addvectordecay(ScriptCall *pCall)
{
    v3 p = *(const v3 *)ScriptCallPointer(pCall, 0);
    v3 dir = *(const v3 *)ScriptCallPointer(pCall, 1);
    float scale = pCall->m_aFloats[0];
    int icolor = (int)(uint32)pCall->m_aIntegers[2];
    float secsToLive = pCall->m_aFloats[1];
    Addvectordecay(p, dir, scale, icolor, secsToLive);
}

static void ScriptThunk_Debugfunctions__Displayscriptline(ScriptCall *pCall)
{
    REF rStart = (uint32)pCall->m_aIntegers[0];
    REF rEnd = (uint32)pCall->m_aIntegers[1];
    int color = (int)(uint32)pCall->m_aIntegers[2];
    Debugfunctions__Displayscriptline(rStart, rEnd, color);
}

static void ScriptThunk_Debugfunctions__Displayscriptlinefrompos(ScriptCall *pCall)
{
    v3 vStartPos = *(const v3 *)ScriptCallPointer(pCall, 0);
    v3 vEndPos = *(const v3 *)ScriptCallPointer(pCall, 1);
    int color = (int)(uint32)pCall->m_aIntegers[2];
    Debugfunctions__Displayscriptlinefrompos(vStartPos, vEndPos, color);
}

static void ScriptThunk_Debugfunctions__Displaypermanentscriptline(ScriptCall *pCall)
{
    REF rStart = (uint32)pCall->m_aIntegers[0];
    REF rEnd = (uint32)pCall->m_aIntegers[1];
    int color = (int)(uint32)pCall->m_aIntegers[2];
    pCall->m_lResult = (uint32)(Debugfunctions__Displaypermanentscriptline(rStart, rEnd, color));
}

static void ScriptThunk_Debugfunctions__Displaypermanentscriptlinefrompos(ScriptCall *pCall)
{
    v3 vStartPos = *(const v3 *)ScriptCallPointer(pCall, 0);
    v3 vEndPos = *(const v3 *)ScriptCallPointer(pCall, 1);
    int color = (int)(uint32)pCall->m_aIntegers[2];
    pCall->m_lResult = (uint32)(Debugfunctions__Displaypermanentscriptlinefrompos(vStartPos, vEndPos, color));
}

static void ScriptThunk_Debugfunctions__Modifypermanentscriptline(ScriptCall *pCall)
{
    int lineID = (int)(uint32)pCall->m_aIntegers[0];
    REF rStart = (uint32)pCall->m_aIntegers[1];
    REF rEnd = (uint32)pCall->m_aIntegers[2];
    int color = (int)(uint32)pCall->m_aIntegers[3];
    pCall->m_lResult = (uint32)(Debugfunctions__Modifypermanentscriptline(lineID, rStart, rEnd, color));
}

static void ScriptThunk_Debugfunctions__Addpermanentscripttext(ScriptCall *pCall)
{
    REF rPos = (uint32)pCall->m_aIntegers[0];
    int fYoffset = (int)(uint32)pCall->m_aIntegers[1];
    int color = (int)(uint32)pCall->m_aIntegers[2];
    const char *text = (const char *)ScriptCallPointer(pCall, 3);
    pCall->m_lResult = (uint32)(Debugfunctions__Addpermanentscripttext(rPos, fYoffset, color, "%s", text));
}

static void ScriptThunk_Physics__Releasebone(ScriptCall *pCall)
{
    int lRefToBreak = (int)(uint32)pCall->m_aIntegers[0];
    v3 vPos = *(const v3 *)ScriptCallPointer(pCall, 1);
    float fRadius = pCall->m_aFloats[0];
    pCall->m_lResult = (uint32)(Physics__Releasebone(lRefToBreak, vPos, fRadius));
}

static void ScriptThunk_Physics__Setvelocity(ScriptCall *pCall)
{
    int lRefRigidBody = (int)(uint32)pCall->m_aIntegers[0];
    float fXdeg = pCall->m_aFloats[0];
    float fYdeg = pCall->m_aFloats[1];
    float fZdeg = pCall->m_aFloats[2];
    v3 vVelocity = *(const v3 *)ScriptCallPointer(pCall, 1);
    pCall->m_lResult = (uint32)(Physics__Setvelocity(lRefRigidBody, fXdeg, fYdeg, fZdeg, vVelocity));
}

static void ScriptThunk_Item__Attachrhand(ScriptCall *pCall)
{
    REF rActor = (uint32)pCall->m_aIntegers[0];
    REF rItem = (uint32)pCall->m_aIntegers[1];
    pCall->m_lResult = (uint32)(Item__Attachrhand(rActor, rItem));
}

static void ScriptThunk_Item__Attachlhand(ScriptCall *pCall)
{
    REF rActor = (uint32)pCall->m_aIntegers[0];
    REF rItem = (uint32)pCall->m_aIntegers[1];
    pCall->m_lResult = (uint32)(Item__Attachlhand(rActor, rItem));
}

static void ScriptThunk_Item__Detachrhand(ScriptCall *pCall)
{
    REF rActor = (uint32)pCall->m_aIntegers[0];
    REF rItem = (uint32)pCall->m_aIntegers[1];
    pCall->m_lResult = (uint32)(Item__Detachrhand(rActor, rItem));
}

static void ScriptThunk_Item__Detachlhand(ScriptCall *pCall)
{
    REF rActor = (uint32)pCall->m_aIntegers[0];
    REF rItem = (uint32)pCall->m_aIntegers[1];
    pCall->m_lResult = (uint32)(Item__Detachlhand(rActor, rItem));
}

static void ScriptThunk_Item__Resetedibleitem(ScriptCall *pCall)
{
    REF rItem = (uint32)pCall->m_aIntegers[0];
    v3 rRebirthPosition = *(const v3 *)ScriptCallPointer(pCall, 1);
    Item__Resetedibleitem(rItem, rRebirthPosition);
}

static void ScriptThunk_Item__Getlhanditem(ScriptCall *pCall)
{
    REF rActor = (uint32)pCall->m_aIntegers[0];
    pCall->m_lResult = ScriptNarrowRef(Item__Getlhanditem(rActor), "Item__Getlhanditem");
}

static void ScriptThunk_Item__Getrhanditem(ScriptCall *pCall)
{
    REF rActor = (uint32)pCall->m_aIntegers[0];
    pCall->m_lResult = ScriptNarrowRef(Item__Getrhanditem(rActor), "Item__Getrhanditem");
}

static void ScriptThunk_Item__Enablepickup(ScriptCall *pCall)
{
    REF rItem = (uint32)pCall->m_aIntegers[0];
    unsigned char bEnable = (unsigned char)(uint32)pCall->m_aIntegers[1];
    Item__Enablepickup(rItem, bEnable);
}

static void ScriptThunk_Item__Setowner(ScriptCall *pCall)
{
    REF rActor = (uint32)pCall->m_aIntegers[0];
    REF rItem = (uint32)pCall->m_aIntegers[1];
    pCall->m_lResult = (uint32)(Item__Setowner(rActor, rItem));
}

static void ScriptThunk_Item__Setownerparent(ScriptCall *pCall)
{
    REF rOwner = (uint32)pCall->m_aIntegers[0];
    REF rParent = (uint32)pCall->m_aIntegers[1];
    REF rItem = (uint32)pCall->m_aIntegers[2];
    pCall->m_lResult = (uint32)(Item__Setownerparent(rOwner, rParent, rItem));
}

static void ScriptThunk_Item__Getparent(ScriptCall *pCall)
{
    REF rItem = (uint32)pCall->m_aIntegers[0];
    pCall->m_lResult = ScriptNarrowRef(Item__Getparent(rItem), "Item__Getparent");
}

static void ScriptThunk_Item__Getowner(ScriptCall *pCall)
{
    REF rItem = (uint32)pCall->m_aIntegers[0];
    pCall->m_lResult = ScriptNarrowRef(Item__Getowner(rItem), "Item__Getowner");
}

static void ScriptThunk_Item__Setitemstate(ScriptCall *pCall)
{
    REF rItem = (uint32)pCall->m_aIntegers[0];
    int nState = (int)(uint32)pCall->m_aIntegers[1];
    Item__Setitemstate(rItem, nState);
}

static void ScriptThunk_Item__Getitemstate(ScriptCall *pCall)
{
    REF rItem = (uint32)pCall->m_aIntegers[0];
    pCall->m_lResult = (uint32)(Item__Getitemstate(rItem));
}

static void ScriptThunk_Item__Isitemhidden(ScriptCall *pCall)
{
    REF rItem = (uint32)pCall->m_aIntegers[0];
    pCall->m_lResult = (uint32)(Item__Isitemhidden(rItem));
}

static void ScriptThunk_Item__Isitemactive(ScriptCall *pCall)
{
    REF rItem = (uint32)pCall->m_aIntegers[0];
    pCall->m_lResult = (uint32)(Item__Isitemactive(rItem));
}

static void ScriptThunk_Item__Sliprighthanditem(ScriptCall *pCall)
{
    REF rActor = (uint32)pCall->m_aIntegers[0];
    pCall->m_lResult = ScriptNarrowRef(Item__Sliprighthanditem(rActor), "Item__Sliprighthanditem");
}

static void ScriptThunk_Item__Sliprighthanditemnoevent(ScriptCall *pCall)
{
    REF rActor = (uint32)pCall->m_aIntegers[0];
    pCall->m_lResult = ScriptNarrowRef(Item__Sliprighthanditemnoevent(rActor), "Item__Sliprighthanditemnoevent");
}

static void ScriptThunk_Item__Sliplefthanditem(ScriptCall *pCall)
{
    REF rActor = (uint32)pCall->m_aIntegers[0];
    pCall->m_lResult = ScriptNarrowRef(Item__Sliplefthanditem(rActor), "Item__Sliplefthanditem");
}

static void ScriptThunk_Item__Sliplefthanditemnoevent(ScriptCall *pCall)
{
    REF rActor = (uint32)pCall->m_aIntegers[0];
    pCall->m_lResult = ScriptNarrowRef(Item__Sliplefthanditemnoevent(rActor), "Item__Sliplefthanditemnoevent");
}

static void ScriptThunk_Item__Isitemcontainer(ScriptCall *pCall)
{
    REF rItem = (uint32)pCall->m_aIntegers[0];
    pCall->m_lResult = (uint32)(Item__Isitemcontainer(rItem));
}

static void ScriptThunk_Item__Insertitemincontainer(ScriptCall *pCall)
{
    REF rItem = (uint32)pCall->m_aIntegers[0];
    REF rItemContainer = (uint32)pCall->m_aIntegers[1];
    Item__Insertitemincontainer(rItem, rItemContainer);
}

static void ScriptThunk_Item__Removeitemfromcontainer(ScriptCall *pCall)
{
    REF rItem = (uint32)pCall->m_aIntegers[0];
    REF rItemContainer = (uint32)pCall->m_aIntegers[1];
    Item__Removeitemfromcontainer(rItem, rItemContainer);
}

static void ScriptThunk_Item__Putlhitemtopos(ScriptCall *pCall)
{
    REF rActor = (uint32)pCall->m_aIntegers[0];
    v3 pos = *(const v3 *)ScriptCallPointer(pCall, 1);
    pCall->m_lResult = ScriptNarrowRef(Item__Putlhitemtopos(rActor, pos), "Item__Putlhitemtopos");
}

static void ScriptThunk_Item__Putrhitemtopos(ScriptCall *pCall)
{
    REF rActor = (uint32)pCall->m_aIntegers[0];
    v3 pos = *(const v3 *)ScriptCallPointer(pCall, 1);
    pCall->m_lResult = ScriptNarrowRef(Item__Putrhitemtopos(rActor, pos), "Item__Putrhitemtopos");
}

static void ScriptThunk_Item__Containweapons(ScriptCall *pCall)
{
    REF rItemContainer = (uint32)pCall->m_aIntegers[0];
    pCall->m_lResult = (uint32)(Item__Containweapons(rItemContainer));
}

static void ScriptThunk_Item__Containmetallicweapons(ScriptCall *pCall)
{
    REF rItemContainer = (uint32)pCall->m_aIntegers[0];
    pCall->m_lResult = (uint32)(Item__Containmetallicweapons(rItemContainer));
}

static void ScriptThunk_Item__Iscontainerisempty(ScriptCall *pCall)
{
    REF rItemContainer = (uint32)pCall->m_aIntegers[0];
    pCall->m_lResult = (uint32)(Item__Iscontainerisempty(rItemContainer));
}

static void ScriptThunk_Item__Setvisibletonpcs(ScriptCall *pCall)
{
    REF rItem = (uint32)pCall->m_aIntegers[0];
    unsigned char bValue = (unsigned char)(uint32)pCall->m_aIntegers[1];
    Item__Setvisibletonpcs(rItem, bValue);
}

static void ScriptThunk_Item__Iscontainercontainsitem(ScriptCall *pCall)
{
    REF rItemContainer = (uint32)pCall->m_aIntegers[0];
    REF rItem = (uint32)pCall->m_aIntegers[1];
    pCall->m_lResult = (uint32)(Item__Iscontainercontainsitem(rItemContainer, rItem));
}

static void ScriptThunk_Item__Getitemincontainer(ScriptCall *pCall)
{
    REF rItemContainer = (uint32)pCall->m_aIntegers[0];
    const char *pTemplateName = (const char *)ScriptCallPointer(pCall, 1);
    pCall->m_lResult = ScriptNarrowRef(Item__Getitemincontainer(rItemContainer, pTemplateName), "Item__Getitemincontainer");
}

static void ScriptThunk_Item__Clearfooddrinkinfection(ScriptCall *pCall)
{
    REF rItem = (uint32)pCall->m_aIntegers[0];
    Item__Clearfooddrinkinfection(rItem);
}

static void ScriptThunk_Item__Getanim(ScriptCall *pCall)
{
    REF rItem = (uint32)pCall->m_aIntegers[0];
    const char *animName = (const char *)ScriptCallPointer(pCall, 1);
    pCall->m_lResult = (uint32)(Item__Getanim(rItem, animName));
}

static void ScriptThunk_Item__Playanimsegment(ScriptCall *pCall)
{
    REF rItem = (uint32)pCall->m_aIntegers[0];
    anim avhIndex = (anim)(uint32)pCall->m_aIntegers[1];
    int mode = (int)(uint32)pCall->m_aIntegers[2];
    float from = pCall->m_aFloats[0];
    float to = pCall->m_aFloats[1];
    float speed = pCall->m_aFloats[2];
    pCall->m_lResult = (uint32)(Item__Playanimsegment(rItem, avhIndex, mode, from, to, speed));
}

static void ScriptThunk_Item__Useitemactivateanimation(ScriptCall *pCall)
{
    REF rWeapon = (uint32)pCall->m_aIntegers[0];
    pCall->m_lResult = (uint32)(Item__Useitemactivateanimation(rWeapon));
}

static void ScriptThunk_Item__Setforceunpickablebyhm(ScriptCall *pCall)
{
    REF rItem = (uint32)pCall->m_aIntegers[0];
    unsigned char bValue = (unsigned char)(uint32)pCall->m_aIntegers[1];
    Item__Setforceunpickablebyhm(rItem, bValue);
}

static void ScriptThunk_Item__Getforceunpickablebyhm(ScriptCall *pCall)
{
    REF rItem = (uint32)pCall->m_aIntegers[0];
    pCall->m_lResult = (uint32)(Item__Getforceunpickablebyhm(rItem));
}

static void ScriptThunk_Item__Hideitem(ScriptCall *pCall)
{
    REF rItem = (uint32)pCall->m_aIntegers[0];
    Item__Hideitem(rItem);
}

static void ScriptThunk_Item__Showitem(ScriptCall *pCall)
{
    REF rItem = (uint32)pCall->m_aIntegers[0];
    Item__Showitem(rItem);
}

static void ScriptThunk_Item__Isitemlarge(ScriptCall *pCall)
{
    REF rItem = (uint32)pCall->m_aIntegers[0];
    pCall->m_lResult = (uint32)(Item__Isitemlarge(rItem));
}

static void ScriptThunk_Item__Isitemcigarette(ScriptCall *pCall)
{
    REF rItem = (uint32)pCall->m_aIntegers[0];
    pCall->m_lResult = (uint32)(Item__Isitemcigarette(rItem));
}

static void ScriptThunk_Item__Hastemplate(ScriptCall *pCall)
{
    REF rTemplate = (uint32)pCall->m_aIntegers[0];
    REF rItem = (uint32)pCall->m_aIntegers[1];
    pCall->m_lResult = (uint32)(Item__Hastemplate(rTemplate, rItem));
}

static void ScriptThunk_Item__Isitemontopofelevator(ScriptCall *pCall)
{
    REF rItem = (uint32)pCall->m_aIntegers[0];
    pCall->m_lResult = (uint32)(Item__Isitemontopofelevator(rItem));
}

static void ScriptThunk_Item__Setscale(ScriptCall *pCall)
{
    REF rItem = (uint32)pCall->m_aIntegers[0];
    float fScale = pCall->m_aFloats[0];
    Item__Setscale(rItem, fScale);
}

static void ScriptThunk_Print(ScriptCall *pCall)
{
    const char *str = (const char *)ScriptCallPointer(pCall, 0);
    SDL_LogMessage(SDL_LOG_CATEGORY_APPLICATION, SDL_LOG_PRIORITY_INFO, "script: %s", str);
    Print("%s", str);
}

static void ScriptThunk_Error(ScriptCall *pCall)
{
    const char *str = (const char *)ScriptCallPointer(pCall, 0);
    SDL_LogMessage(SDL_LOG_CATEGORY_APPLICATION, SDL_LOG_PRIORITY_ERROR, "script: %s", str);
    Error("%s", str);
}

static void ScriptThunk_Warning(ScriptCall *pCall)
{
    const char *str = (const char *)ScriptCallPointer(pCall, 0);
    SDL_LogMessage(SDL_LOG_CATEGORY_APPLICATION, SDL_LOG_PRIORITY_WARN, "script: %s", str);
    Warning("%s", str);
}

static void ScriptThunk_Zscassert(ScriptCall *pCall)
{
    unsigned char bCond = (unsigned char)(uint32)pCall->m_aIntegers[0];
    Zscassert(bCond);
}

static void ScriptThunk_Engine__Random(ScriptCall *pCall)
{
    pCall->m_fResult = Engine__Random();
}

static void ScriptThunk_Engine__Randomrange(ScriptCall *pCall)
{
    int a = (int)(uint32)pCall->m_aIntegers[0];
    int b = (int)(uint32)pCall->m_aIntegers[1];
    pCall->m_lResult = (uint32)(Engine__Randomrange(a, b));
}

static void ScriptThunk_Engine__Gettime(ScriptCall *pCall)
{
    pCall->m_fResult = Engine__Gettime();
}

static void ScriptThunk_Engine__Getsceneval(ScriptCall *pCall)
{
    const char *name = (const char *)ScriptCallPointer(pCall, 0);
    pCall->m_lResult = ScriptNarrowRef(Engine__Getsceneval(name), "Engine__Getsceneval");
}

static void ScriptThunk_Engine__Setsceneval(ScriptCall *pCall)
{
    const char *name = (const char *)ScriptCallPointer(pCall, 0);
    REF rValue = (uint32)pCall->m_aIntegers[1];
    Engine__Setsceneval(name, rValue);
}

static void ScriptThunk_Engine__Localeexists(ScriptCall *pCall)
{
    const char *sString = (const char *)ScriptCallPointer(pCall, 0);
    pCall->m_lResult = (uint32)(Engine__Localeexists(sString));
}

static void ScriptThunk_Engine__Isvalidvector(ScriptCall *pCall)
{
    v3 v = *(const v3 *)ScriptCallPointer(pCall, 0);
    pCall->m_lResult = (uint32)(Engine__Isvalidvector(v));
}

static void ScriptThunk_Scene__Setobjectposition(ScriptCall *pCall)
{
    REF rObj = (uint32)pCall->m_aIntegers[0];
    float x = pCall->m_aFloats[0];
    float y = pCall->m_aFloats[1];
    float z = pCall->m_aFloats[2];
    Scene__Setobjectposition(rObj, x, y, z);
}

static void ScriptThunk_Scene__Setobjectpositionv3(ScriptCall *pCall)
{
    REF rObj = (uint32)pCall->m_aIntegers[0];
    v3 pos = *(const v3 *)ScriptCallPointer(pCall, 1);
    Scene__Setobjectpositionv3(rObj, pos);
}

static void ScriptThunk_Scene__Getobjectposition(ScriptCall *pCall)
{
    REF rObj = (uint32)pCall->m_aIntegers[1];
    *(v3 *)ScriptCallPointer(pCall, 0) = Scene__Getobjectposition(rObj);
    pCall->m_lResult = pCall->m_aIntegers[0];
}

static void ScriptThunk_Scene__Getgeomsinsidebox(ScriptCall *pCall)
{
    REF rBox = (uint32)pCall->m_aIntegers[0];
    uint32 *pGeomArraySlot = (uint32 *)ScriptCallPointer(pCall, 1);
    int capacity = (int)(uint32)pCall->m_aIntegers[2];
    unsigned char bStatic = (unsigned char)(uint32)pCall->m_aIntegers[3];
    unsigned char bDynamic = (unsigned char)(uint32)pCall->m_aIntegers[4];
    REF aGeomArray[SCRIPT_REF_ARRAY_LIMIT];
    int lGeomArrayCount = ScriptRefArrayCount(capacity, "Scene__Getgeomsinsidebox");
    ScriptRefsFromScript(aGeomArray, pGeomArraySlot, lGeomArrayCount);
    int result = Scene__Getgeomsinsidebox(rBox, aGeomArray[0], capacity, bStatic, bDynamic);
    ScriptRefsToScript(pGeomArraySlot, aGeomArray, lGeomArrayCount, "Scene__Getgeomsinsidebox");
    pCall->m_lResult = (uint32)(result);
}

static void ScriptThunk_Scene__Getactorsinbox(ScriptCall *pCall)
{
    REF rBox = (uint32)pCall->m_aIntegers[0];
    uint32 *pActorArraySlot = (uint32 *)ScriptCallPointer(pCall, 1);
    int capacity = (int)(uint32)pCall->m_aIntegers[2];
    REF aActorArray[SCRIPT_REF_ARRAY_LIMIT];
    int lActorArrayCount = ScriptRefArrayCount(capacity, "Scene__Getactorsinbox");
    ScriptRefsFromScript(aActorArray, pActorArraySlot, lActorArrayCount);
    int result = Scene__Getactorsinbox(rBox, aActorArray[0], capacity);
    ScriptRefsToScript(pActorArraySlot, aActorArray, lActorArrayCount, "Scene__Getactorsinbox");
    pCall->m_lResult = (uint32)(result);
}

static void ScriptThunk_Scene__Isbox(ScriptCall *pCall)
{
    REF rBox = (uint32)pCall->m_aIntegers[0];
    pCall->m_lResult = (uint32)(Scene__Isbox(rBox));
}

static void ScriptThunk_Scene__Isposinsidebox(ScriptCall *pCall)
{
    REF rBox = (uint32)pCall->m_aIntegers[0];
    v3 pos = *(const v3 *)ScriptCallPointer(pCall, 1);
    pCall->m_lResult = (uint32)(Scene__Isposinsidebox(rBox, pos));
}

static void ScriptThunk_Scene__Getposinbox(ScriptCall *pCall)
{
    REF rBox = (uint32)pCall->m_aIntegers[1];
    *(v3 *)ScriptCallPointer(pCall, 0) = Scene__Getposinbox(rBox);
    pCall->m_lResult = pCall->m_aIntegers[0];
}

static void ScriptThunk_Scene__Setscale(ScriptCall *pCall)
{
    REF rBox = (uint32)pCall->m_aIntegers[0];
    float x = pCall->m_aFloats[0];
    float y = pCall->m_aFloats[1];
    float z = pCall->m_aFloats[2];
    Scene__Setscale(rBox, x, y, z);
}

static void ScriptThunk_Scene__Objecthascontroller(ScriptCall *pCall)
{
    REF geom = (uint32)pCall->m_aIntegers[0];
    const char *name = (const char *)ScriptCallPointer(pCall, 1);
    pCall->m_lResult = (uint32)(Scene__Objecthascontroller(geom, name));
}

static void ScriptThunk_Scene__Getcontrolleronobject(ScriptCall *pCall)
{
    REF geom = (uint32)pCall->m_aIntegers[0];
    const char *name = (const char *)ScriptCallPointer(pCall, 1);
    pCall->m_lResult = ScriptNarrowRef(Scene__Getcontrolleronobject(geom, name), "Scene__Getcontrolleronobject");
}

static void ScriptThunk_Scene__Getdistancebetweenobjects(ScriptCall *pCall)
{
    REF object1 = (uint32)pCall->m_aIntegers[0];
    REF object2 = (uint32)pCall->m_aIntegers[1];
    pCall->m_fResult = Scene__Getdistancebetweenobjects(object1, object2);
}

static void ScriptThunk_Scene__Getdistbetweenobjectandpos(ScriptCall *pCall)
{
    REF object1 = (uint32)pCall->m_aIntegers[0];
    v3 vPos = *(const v3 *)ScriptCallPointer(pCall, 1);
    pCall->m_fResult = Scene__Getdistbetweenobjectandpos(object1, vPos);
}

static void ScriptThunk_Scene__Getdistbetweenobjectandpos2D(ScriptCall *pCall)
{
    REF object1 = (uint32)pCall->m_aIntegers[0];
    v3 vPos = *(const v3 *)ScriptCallPointer(pCall, 1);
    pCall->m_fResult = Scene__Getdistbetweenobjectandpos2D(object1, vPos);
}

static void ScriptThunk_Scene__Getnumofaccessdenies(ScriptCall *pCall)
{
    REF rFriskBox = (uint32)pCall->m_aIntegers[0];
    REF rFriskTarget = (uint32)pCall->m_aIntegers[1];
    pCall->m_lResult = (uint32)(Scene__Getnumofaccessdenies(rFriskBox, rFriskTarget));
}

static void ScriptThunk_Scene__Makeinactive(ScriptCall *pCall)
{
    REF rObj = (uint32)pCall->m_aIntegers[0];
    Scene__Makeinactive(rObj);
}

static void ScriptThunk_Scene__Makeactive(ScriptCall *pCall)
{
    REF rObj = (uint32)pCall->m_aIntegers[0];
    Scene__Makeactive(rObj);
}

static void ScriptThunk_Scene__Getdoorstatus(ScriptCall *pCall)
{
    REF rDoor = (uint32)pCall->m_aIntegers[0];
    pCall->m_lResult = (uint32)(Scene__Getdoorstatus(rDoor));
}

static void ScriptThunk_Scene__Getparent(ScriptCall *pCall)
{
    REF rGeom = (uint32)pCall->m_aIntegers[0];
    pCall->m_lResult = ScriptNarrowRef(Scene__Getparent(rGeom), "Scene__Getparent");
}

static void ScriptThunk_Scene__Isshattered(ScriptCall *pCall)
{
    REF rShatterGroup = (uint32)pCall->m_aIntegers[0];
    pCall->m_lResult = (uint32)(Scene__Isshattered(rShatterGroup));
}

static void ScriptThunk_Scene__Isground(ScriptCall *pCall)
{
    REF rGeom = (uint32)pCall->m_aIntegers[0];
    pCall->m_lResult = (uint32)(Scene__Isground(rGeom));
}

static void ScriptThunk_Scene__Setnoiselevel(ScriptCall *pCall)
{
    REF rRoom = (uint32)pCall->m_aIntegers[0];
    int iNoiseLevel = (int)(uint32)pCall->m_aIntegers[1];
    pCall->m_lResult = (uint32)(Scene__Setnoiselevel(rRoom, iNoiseLevel));
}

static void ScriptThunk_Scene__Getnoiselevel(ScriptCall *pCall)
{
    REF rRoom = (uint32)pCall->m_aIntegers[0];
    pCall->m_lResult = (uint32)(Scene__Getnoiselevel(rRoom));
}

static void ScriptThunk_Scene__Getisinoutsidelocation(ScriptCall *pCall)
{
    REF rGeom = (uint32)pCall->m_aIntegers[0];
    pCall->m_lResult = (uint32)(Scene__Getisinoutsidelocation(rGeom));
}

static void ScriptThunk_Audio__Playsound2D(ScriptCall *pCall)
{
    int ResourceId = (int)(uint32)pCall->m_aIntegers[0];
    pCall->m_lResult = (uint32)(Audio__Playsound2D(ResourceId));
}

static void ScriptThunk_Audio__Playsound3D(ScriptCall *pCall)
{
    int ResourceId = (int)(uint32)pCall->m_aIntegers[0];
    int lGeomRef = (int)(uint32)pCall->m_aIntegers[1];
    pCall->m_lResult = (uint32)(Audio__Playsound3D(ResourceId, lGeomRef));
}

static void ScriptThunk_Audio__Playlocaleresource2D(ScriptCall *pCall)
{
    const char *localeId = (const char *)ScriptCallPointer(pCall, 0);
    pCall->m_lResult = (uint32)(Audio__Playlocaleresource2D(localeId));
}

static void ScriptThunk_Audio__Getlocaleresource(ScriptCall *pCall)
{
    const char *localeId = (const char *)ScriptCallPointer(pCall, 0);
    pCall->m_lResult = (uint32)(Audio__Getlocaleresource(localeId));
}

static void ScriptThunk_Audio__Setnotifytarget(ScriptCall *pCall)
{
    REF rTarget = (uint32)pCall->m_aIntegers[0];
    int lSourceRef = (int)(uint32)pCall->m_aIntegers[1];
    Audio__Setnotifytarget(rTarget, lSourceRef);
}

static void ScriptThunk_Audio__Getplayposition(ScriptCall *pCall)
{
    int lSourceRef = (int)(uint32)pCall->m_aIntegers[0];
    pCall->m_fResult = Audio__Getplayposition(lSourceRef);
}

static void ScriptThunk_Audio__Gettimeleft(ScriptCall *pCall)
{
    int lSourceRef = (int)(uint32)pCall->m_aIntegers[0];
    pCall->m_fResult = Audio__Gettimeleft(lSourceRef);
}

static void ScriptThunk_Audio__Stopsound(ScriptCall *pCall)
{
    int lSourceRef = (int)(uint32)pCall->m_aIntegers[0];
    Audio__Stopsound(lSourceRef);
}

static void ScriptThunk_Audio__Setvolume(ScriptCall *pCall)
{
    int lSourceRef = (int)(uint32)pCall->m_aIntegers[0];
    float fVolume = pCall->m_aFloats[0];
    Audio__Setvolume(lSourceRef, fVolume);
}

static void ScriptThunk_Audio__Getsndobjsoundobjectref(ScriptCall *pCall)
{
    REF rSndObj = (uint32)pCall->m_aIntegers[0];
    pCall->m_lResult = ScriptNarrowRef(Audio__Getsndobjsoundobjectref(rSndObj), "Audio__Getsndobjsoundobjectref");
}

static void ScriptThunk_Audio__Setsoundobjectautodelete(ScriptCall *pCall)
{
    REF rSoundObjectRef = (uint32)pCall->m_aIntegers[0];
    unsigned char bAutoDelete = (unsigned char)(uint32)pCall->m_aIntegers[1];
    Audio__Setsoundobjectautodelete(rSoundObjectRef, bAutoDelete);
}

static void ScriptThunk_Math__Vset(ScriptCall *pCall)
{
    v3 &v = *(v3 *)ScriptCallPointer(pCall, 0);
    float x = pCall->m_aFloats[0];
    float y = pCall->m_aFloats[1];
    float z = pCall->m_aFloats[2];
    Math__Vset(v, x, y, z);
}

static void ScriptThunk_Math__Vcpy(ScriptCall *pCall)
{
    v3 &dest = *(v3 *)ScriptCallPointer(pCall, 0);
    v3 src = *(const v3 *)ScriptCallPointer(pCall, 1);
    Math__Vcpy(dest, src);
}

static void ScriptThunk_Math__Vscalar(ScriptCall *pCall)
{
    v3 &vRes = *(v3 *)ScriptCallPointer(pCall, 0);
    v3 v1 = *(const v3 *)ScriptCallPointer(pCall, 1);
    float scale = pCall->m_aFloats[0];
    Math__Vscalar(vRes, v1, scale);
}

static void ScriptThunk_Math__Vaddscalar(ScriptCall *pCall)
{
    v3 &vRes = *(v3 *)ScriptCallPointer(pCall, 0);
    v3 v1 = *(const v3 *)ScriptCallPointer(pCall, 1);
    v3 v2 = *(const v3 *)ScriptCallPointer(pCall, 2);
    float scale = pCall->m_aFloats[0];
    Math__Vaddscalar(vRes, v1, v2, scale);
}

static void ScriptThunk_Math__Vdist(ScriptCall *pCall)
{
    v3 p1 = *(const v3 *)ScriptCallPointer(pCall, 0);
    v3 p2 = *(const v3 *)ScriptCallPointer(pCall, 1);
    pCall->m_fResult = Math__Vdist(p1, p2);
}

static void ScriptThunk_Math__Vsub(ScriptCall *pCall)
{
    v3 &vRes = *(v3 *)ScriptCallPointer(pCall, 0);
    v3 p1 = *(const v3 *)ScriptCallPointer(pCall, 1);
    v3 p2 = *(const v3 *)ScriptCallPointer(pCall, 2);
    Math__Vsub(vRes, p1, p2);
}

static void ScriptThunk_Math__Vadd(ScriptCall *pCall)
{
    v3 &vRes = *(v3 *)ScriptCallPointer(pCall, 0);
    v3 p1 = *(const v3 *)ScriptCallPointer(pCall, 1);
    v3 p2 = *(const v3 *)ScriptCallPointer(pCall, 2);
    Math__Vadd(vRes, p1, p2);
}

static void ScriptThunk_Math__Vneg(ScriptCall *pCall)
{
    v3 &vRes = *(v3 *)ScriptCallPointer(pCall, 0);
    Math__Vneg(vRes);
}

static void ScriptThunk_Math__Vreset(ScriptCall *pCall)
{
    v3 &vRes = *(v3 *)ScriptCallPointer(pCall, 0);
    Math__Vreset(vRes);
}

static void ScriptThunk_Math__Vdot(ScriptCall *pCall)
{
    v3 v1 = *(const v3 *)ScriptCallPointer(pCall, 0);
    v3 v2 = *(const v3 *)ScriptCallPointer(pCall, 1);
    pCall->m_fResult = Math__Vdot(v1, v2);
}

static void ScriptThunk_Math__Vlen(ScriptCall *pCall)
{
    v3 vect = *(const v3 *)ScriptCallPointer(pCall, 0);
    pCall->m_fResult = Math__Vlen(vect);
}

static void ScriptThunk_Math__Vnorm(ScriptCall *pCall)
{
    v3 &vect = *(v3 *)ScriptCallPointer(pCall, 0);
    pCall->m_fResult = Math__Vnorm(vect);
}

static void ScriptThunk_Math__Vpul(ScriptCall *pCall)
{
    v3 &vres = *(v3 *)ScriptCallPointer(pCall, 0);
    v3 v0 = *(const v3 *)ScriptCallPointer(pCall, 1);
    v3 v1 = *(const v3 *)ScriptCallPointer(pCall, 2);
    float t = pCall->m_aFloats[0];
    Math__Vpul(vres, v0, v1, t);
}

static void ScriptThunk_Math__Sqrt(ScriptCall *pCall)
{
    float x = pCall->m_aFloats[0];
    pCall->m_fResult = Math__Sqrt(x);
}

static void ScriptThunk_Math__Vrot(ScriptCall *pCall)
{
    v3 &dir = *(v3 *)ScriptCallPointer(pCall, 0);
    v3 vAxis = *(const v3 *)ScriptCallPointer(pCall, 1);
    Math__Vrot(dir, vAxis);
}

static void ScriptThunk_Istring__Isnameequal(ScriptCall *pCall)
{
    REF rObject = (uint32)pCall->m_aIntegers[0];
    const char *sString = (const char *)ScriptCallPointer(pCall, 1);
    pCall->m_lResult = (uint32)(Istring__Isnameequal(rObject, sString));
}

static void ScriptThunk_Istring__Isnamecontains(ScriptCall *pCall)
{
    REF rObject = (uint32)pCall->m_aIntegers[0];
    const char *sSubString = (const char *)ScriptCallPointer(pCall, 1);
    pCall->m_lResult = (uint32)(Istring__Isnamecontains(rObject, sSubString));
}

static void ScriptThunk_Istring__Isempty(ScriptCall *pCall)
{
    const char *a = (const char *)ScriptCallPointer(pCall, 0);
    pCall->m_lResult = (uint32)(Istring__Isempty(a));
}

static void ScriptThunk_Pathfinder__Isvectinside(ScriptCall *pCall)
{
    v3 vIn = *(const v3 *)ScriptCallPointer(pCall, 0);
    pCall->m_lResult = (uint32)(Pathfinder__Isvectinside(vIn));
}

static void ScriptThunk_Pathfinder__Isposinside(ScriptCall *pCall)
{
    float x = pCall->m_aFloats[0];
    float y = pCall->m_aFloats[1];
    float z = pCall->m_aFloats[2];
    pCall->m_lResult = (uint32)(Pathfinder__Isposinside(x, y, z));
}

static void ScriptThunk_Pathfinder__Getsearchposaroundpos(ScriptCall *pCall)
{
    v3 center = *(const v3 *)ScriptCallPointer(pCall, 1);
    float radius = pCall->m_aFloats[0];
    int nPositions = (int)(uint32)pCall->m_aIntegers[2];
    int posNr = (int)(uint32)pCall->m_aIntegers[3];
    *(v3 *)ScriptCallPointer(pCall, 0) = Pathfinder__Getsearchposaroundpos(center, radius, nPositions, posNr);
    pCall->m_lResult = pCall->m_aIntegers[0];
}

static void ScriptThunk_Pathfinder__Getposaroundpos(ScriptCall *pCall)
{
    v3 pos = *(const v3 *)ScriptCallPointer(pCall, 1);
    float radius = pCall->m_aFloats[0];
    *(v3 *)ScriptCallPointer(pCall, 0) = Pathfinder__Getposaroundpos(pos, radius);
    pCall->m_lResult = pCall->m_aIntegers[0];
}

static void ScriptThunk_Pathfinder__Getentitypos(ScriptCall *pCall)
{
    REF rActor = (uint32)pCall->m_aIntegers[1];
    *(v3 *)ScriptCallPointer(pCall, 0) = Pathfinder__Getentitypos(rActor);
    pCall->m_lResult = pCall->m_aIntegers[0];
}

static void ScriptThunk_Pathfinder__Getclosestwallpos(ScriptCall *pCall)
{
    REF rActor = (uint32)pCall->m_aIntegers[1];
    v3 vDest = *(const v3 *)ScriptCallPointer(pCall, 2);
    *(v3 *)ScriptCallPointer(pCall, 0) = Pathfinder__Getclosestwallpos(rActor, vDest);
    pCall->m_lResult = pCall->m_aIntegers[0];
}

static void ScriptThunk_Pathfinder__Teleportboid(ScriptCall *pCall)
{
    REF rActor = (uint32)pCall->m_aIntegers[0];
    v3 pos = *(const v3 *)ScriptCallPointer(pCall, 1);
    Pathfinder__Teleportboid(rActor, pos);
}

static void ScriptThunk_Pathfinder__Iswallbetweenpoints(ScriptCall *pCall)
{
    v3 vPos = *(const v3 *)ScriptCallPointer(pCall, 0);
    v3 vPos2 = *(const v3 *)ScriptCallPointer(pCall, 1);
    pCall->m_lResult = (uint32)(Pathfinder__Iswallbetweenpoints(vPos, vPos2));
}

extern const ScriptInterface g_aScriptInterfaces[SCRIPT_INTERFACE_COUNT];

static void ScriptAdapter_Zcar__Moveto(uint32 Ref, const v3 * pos, unsigned char bStopAtDist)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallWord(&Call, 0, (int32)Ref);
    ScriptCallAddress(&Call, 1, pos);
    ScriptCallWord(&Call, 2, (int32)bStopAtDist);
    ScriptDispatch(&g_aScriptInterfaces[0], &Call);
}

static void ScriptAdapter_Zcar__Setspeedmultiplier(uint32 Ref, float fSpeed)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallWord(&Call, 0, (int32)Ref);
    Call.m_aFloats[0] = fSpeed;
    ScriptDispatch(&g_aScriptInterfaces[1], &Call);
}

static void ScriptAdapter_Zcar__Settargetspeedmultiplier(uint32 Ref, float fSpeed, float fAcc)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallWord(&Call, 0, (int32)Ref);
    Call.m_aFloats[0] = fSpeed;
    Call.m_aFloats[1] = fAcc;
    ScriptDispatch(&g_aScriptInterfaces[2], &Call);
}

static void ScriptAdapter_Zcar__Getpathendpoint(v3 *pResult, uint32 Ref)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallAddress(&Call, 0, pResult);
    ScriptCallWord(&Call, 1, (int32)Ref);
    ScriptDispatch(&g_aScriptInterfaces[3], &Call);
}

static void ScriptAdapter_Zcar__Getpathstartpoint(v3 *pResult, uint32 Ref)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallAddress(&Call, 0, pResult);
    ScriptCallWord(&Call, 1, (int32)Ref);
    ScriptDispatch(&g_aScriptInterfaces[4], &Call);
}

static void ScriptAdapter_Zcar__Setpath(uint32 Ref, uint32 rPath, unsigned char bInitDirPos)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallWord(&Call, 0, (int32)Ref);
    ScriptCallWord(&Call, 1, (int32)rPath);
    ScriptCallWord(&Call, 2, (int32)bInitDirPos);
    ScriptDispatch(&g_aScriptInterfaces[5], &Call);
}

static uint32 ScriptAdapter_Zcar__Getposobj(uint32 Ref, const char * name)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallWord(&Call, 0, (int32)Ref);
    ScriptCallAddress(&Call, 1, name);
    ScriptDispatch(&g_aScriptInterfaces[6], &Call);
    return (uint32)Call.m_lResult;
}

static void ScriptAdapter_Zcar__Attachactortoseat(uint32 Ref, uint32 actor, int seat)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallWord(&Call, 0, (int32)Ref);
    ScriptCallWord(&Call, 1, (int32)actor);
    ScriptCallWord(&Call, 2, (int32)seat);
    ScriptDispatch(&g_aScriptInterfaces[7], &Call);
}

static void ScriptAdapter_Zcar__Detachactorfromseat(uint32 Ref, uint32 actor, int seat)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallWord(&Call, 0, (int32)Ref);
    ScriptCallWord(&Call, 1, (int32)actor);
    ScriptCallWord(&Call, 2, (int32)seat);
    ScriptDispatch(&g_aScriptInterfaces[8], &Call);
}

static void ScriptAdapter_Zcar__Stop(uint32 Ref, float fStopDist)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallWord(&Call, 0, (int32)Ref);
    Call.m_aFloats[0] = fStopDist;
    ScriptDispatch(&g_aScriptInterfaces[9], &Call);
}

static void ScriptAdapter_Zcar__Tempstop(uint32 Ref, float fStopDist)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallWord(&Call, 0, (int32)Ref);
    Call.m_aFloats[0] = fStopDist;
    ScriptDispatch(&g_aScriptInterfaces[10], &Call);
}

static void ScriptAdapter_Zcar__Continue_(uint32 Ref)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallWord(&Call, 0, (int32)Ref);
    ScriptDispatch(&g_aScriptInterfaces[11], &Call);
}

static void ScriptAdapter_Zcar__Hithitman(uint32 Ref)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallWord(&Call, 0, (int32)Ref);
    ScriptDispatch(&g_aScriptInterfaces[12], &Call);
}

static void ScriptAdapter_Zcar__Setcarposdir(uint32 Ref, const v3 * pos, const v3 * dir)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallWord(&Call, 0, (int32)Ref);
    ScriptCallAddress(&Call, 1, pos);
    ScriptCallAddress(&Call, 2, dir);
    ScriptDispatch(&g_aScriptInterfaces[13], &Call);
}

static void ScriptAdapter_Zlink__Stopallanims(uint32 Ref)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallWord(&Call, 0, (int32)Ref);
    ScriptDispatch(&g_aScriptInterfaces[14], &Call);
}

static void ScriptAdapter_Zlink__Stopubanims(uint32 Ref)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallWord(&Call, 0, (int32)Ref);
    ScriptDispatch(&g_aScriptInterfaces[15], &Call);
}

static anim ScriptAdapter_Zlink__Getanim(uint32 Ref, const char * animName)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallWord(&Call, 0, (int32)Ref);
    ScriptCallAddress(&Call, 1, animName);
    ScriptDispatch(&g_aScriptInterfaces[16], &Call);
    return (anim)Call.m_lResult;
}

static unsigned char ScriptAdapter_Zlink__Checkanimrunning(uint32 Ref, int animId)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallWord(&Call, 0, (int32)Ref);
    ScriptCallWord(&Call, 1, (int32)animId);
    ScriptDispatch(&g_aScriptInterfaces[17], &Call);
    return (unsigned char)Call.m_lResult;
}

static int ScriptAdapter_Zlink__Getnumberofframes(uint32 Ref, anim avhIndex)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallWord(&Call, 0, (int32)Ref);
    ScriptCallWord(&Call, 1, (int32)avhIndex);
    ScriptDispatch(&g_aScriptInterfaces[18], &Call);
    return (int)Call.m_lResult;
}

static int ScriptAdapter_Zlink__Playanimsegment(uint32 Ref, anim avhIndex, int mode, float from, float to, float speed)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallWord(&Call, 0, (int32)Ref);
    ScriptCallWord(&Call, 1, (int32)avhIndex);
    ScriptCallWord(&Call, 2, (int32)mode);
    Call.m_aFloats[0] = from;
    Call.m_aFloats[1] = to;
    Call.m_aFloats[2] = speed;
    ScriptDispatch(&g_aScriptInterfaces[19], &Call);
    return (int)Call.m_lResult;
}

static unsigned char ScriptAdapter_Zlink__Canplayanim(uint32 Ref, anim avhIndex, int mode)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallWord(&Call, 0, (int32)Ref);
    ScriptCallWord(&Call, 1, (int32)avhIndex);
    ScriptCallWord(&Call, 2, (int32)mode);
    ScriptDispatch(&g_aScriptInterfaces[20], &Call);
    return (unsigned char)Call.m_lResult;
}

static unsigned char ScriptAdapter_Zlink__Canplayanimsegment(uint32 Ref, anim avhIndex, float from, float to, float fHeight, float fLength)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallWord(&Call, 0, (int32)Ref);
    ScriptCallWord(&Call, 1, (int32)avhIndex);
    Call.m_aFloats[0] = from;
    Call.m_aFloats[1] = to;
    Call.m_aFloats[2] = fHeight;
    Call.m_aFloats[3] = fLength;
    ScriptDispatch(&g_aScriptInterfaces[21], &Call);
    return (unsigned char)Call.m_lResult;
}

static int ScriptAdapter_Zlink__Playaniminterpolated(uint32 Ref, anim avhIndex, const v3 * pos, const v3 * dir, float fLand, float start, float end, float speed, int mode)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallWord(&Call, 0, (int32)Ref);
    ScriptCallWord(&Call, 1, (int32)avhIndex);
    ScriptCallAddress(&Call, 2, pos);
    ScriptCallAddress(&Call, 3, dir);
    Call.m_aFloats[0] = fLand;
    Call.m_aFloats[1] = start;
    Call.m_aFloats[2] = end;
    Call.m_aFloats[3] = speed;
    ScriptCallWord(&Call, 4, (int32)mode);
    ScriptDispatch(&g_aScriptInterfaces[22], &Call);
    return (int)Call.m_lResult;
}

static int ScriptAdapter_Zlink__Setactiveanimdest(uint32 Ref, const v3 * pos, const v3 * dir, float frame)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallWord(&Call, 0, (int32)Ref);
    ScriptCallAddress(&Call, 1, pos);
    ScriptCallAddress(&Call, 2, dir);
    Call.m_aFloats[0] = frame;
    ScriptDispatch(&g_aScriptInterfaces[23], &Call);
    return (int)Call.m_lResult;
}

static int ScriptAdapter_Zlink__Getactiveanimdest(uint32 Ref, v3 * pos, v3 * dir)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallWord(&Call, 0, (int32)Ref);
    ScriptCallAddress(&Call, 1, pos);
    ScriptCallAddress(&Call, 2, dir);
    ScriptDispatch(&g_aScriptInterfaces[24], &Call);
    return (int)Call.m_lResult;
}

static void ScriptAdapter_Zlink__Lockfacing(uint32 Ref, uint32 rObj)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallWord(&Call, 0, (int32)Ref);
    ScriptCallWord(&Call, 1, (int32)rObj);
    ScriptDispatch(&g_aScriptInterfaces[25], &Call);
}

static int ScriptAdapter_Zlink__Getmetakeyframenr(uint32 Ref, anim avhIndex, eMeta nMetaValue)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallWord(&Call, 0, (int32)Ref);
    ScriptCallWord(&Call, 1, (int32)avhIndex);
    ScriptCallWord(&Call, 2, (int32)nMetaValue);
    ScriptDispatch(&g_aScriptInterfaces[26], &Call);
    return (int)Call.m_lResult;
}

static int ScriptAdapter_Zlink__Getmetakeynrframenr(uint32 Ref, anim avhIndex, eMeta nMetaValue, int iNum)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallWord(&Call, 0, (int32)Ref);
    ScriptCallWord(&Call, 1, (int32)avhIndex);
    ScriptCallWord(&Call, 2, (int32)nMetaValue);
    ScriptCallWord(&Call, 3, (int32)iNum);
    ScriptDispatch(&g_aScriptInterfaces[27], &Call);
    return (int)Call.m_lResult;
}

static unsigned char ScriptAdapter_Zlink__Getanimendpoint(uint32 Ref, anim avhIndex, uint32 rArrow, v3 * vEndPoint)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallWord(&Call, 0, (int32)Ref);
    ScriptCallWord(&Call, 1, (int32)avhIndex);
    ScriptCallWord(&Call, 2, (int32)rArrow);
    ScriptCallAddress(&Call, 3, vEndPoint);
    ScriptDispatch(&g_aScriptInterfaces[28], &Call);
    return (unsigned char)Call.m_lResult;
}

static int ScriptAdapter_Zlink__Getmetakeyframenrfrommetastring(uint32 Ref, anim avhIndex, const char * sMetaString)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallWord(&Call, 0, (int32)Ref);
    ScriptCallWord(&Call, 1, (int32)avhIndex);
    ScriptCallAddress(&Call, 2, sMetaString);
    ScriptDispatch(&g_aScriptInterfaces[29], &Call);
    return (int)Call.m_lResult;
}

static void ScriptAdapter_Zlink__Setholdweaponubanim(uint32 Ref, anim avhIndex)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallWord(&Call, 0, (int32)Ref);
    ScriptCallWord(&Call, 1, (int32)avhIndex);
    ScriptDispatch(&g_aScriptInterfaces[30], &Call);
}

static void ScriptAdapter_Zhm3Actor__Setblinking(uint32 Ref, unsigned char enable)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallWord(&Call, 0, (int32)Ref);
    ScriptCallWord(&Call, 1, (int32)enable);
    ScriptDispatch(&g_aScriptInterfaces[31], &Call);
}

static void ScriptAdapter_Zhm3Actor__Initmapicon(uint32 Ref)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallWord(&Call, 0, (int32)Ref);
    ScriptDispatch(&g_aScriptInterfaces[32], &Call);
}

static void ScriptAdapter_Zhm3Actor__Forceshowmapicon(uint32 Ref)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallWord(&Call, 0, (int32)Ref);
    ScriptDispatch(&g_aScriptInterfaces[33], &Call);
}

static void ScriptAdapter_Zhm3Actor__Die(uint32 Ref)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallWord(&Call, 0, (int32)Ref);
    ScriptDispatch(&g_aScriptInterfaces[34], &Call);
}

static void ScriptAdapter_Zhm3Actor__Initializehitpoints(uint32 Ref, int hp)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallWord(&Call, 0, (int32)Ref);
    ScriptCallWord(&Call, 1, (int32)hp);
    ScriptDispatch(&g_aScriptInterfaces[35], &Call);
}

static void ScriptAdapter_Zhm3Actor__Sethitpoints(uint32 Ref, float hp)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallWord(&Call, 0, (int32)Ref);
    Call.m_aFloats[0] = hp;
    ScriptDispatch(&g_aScriptInterfaces[36], &Call);
}

static void ScriptAdapter_Zhm3Actor__Setcharactertype(uint32 Ref, eCharacterType eType)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallWord(&Call, 0, (int32)Ref);
    ScriptCallWord(&Call, 1, (int32)eType);
    ScriptDispatch(&g_aScriptInterfaces[37], &Call);
}

static eCharacterType ScriptAdapter_Zhm3Actor__Getcharactertype(uint32 Ref, uint32 rActor)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallWord(&Call, 0, (int32)Ref);
    ScriptCallWord(&Call, 1, (int32)rActor);
    ScriptDispatch(&g_aScriptInterfaces[38], &Call);
    return (eCharacterType)Call.m_lResult;
}

static void ScriptAdapter_Zhm3Actor__Changemapiconandcharactertype(uint32 Ref, eCharacterType eType, unsigned char bForceDead)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallWord(&Call, 0, (int32)Ref);
    ScriptCallWord(&Call, 1, (int32)eType);
    ScriptCallWord(&Call, 2, (int32)bForceDead);
    ScriptDispatch(&g_aScriptInterfaces[39], &Call);
}

static void ScriptAdapter_Zhm3Actor__Removefrommap(uint32 Ref)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallWord(&Call, 0, (int32)Ref);
    ScriptDispatch(&g_aScriptInterfaces[40], &Call);
}

static float ScriptAdapter_Zhm3Actor__Gethitpoints(uint32 Ref)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallWord(&Call, 0, (int32)Ref);
    ScriptDispatch(&g_aScriptInterfaces[41], &Call);
    return Call.m_fResult;
}

static float ScriptAdapter_Zhm3Actor__Takedamage(uint32 Ref, float hp)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallWord(&Call, 0, (int32)Ref);
    Call.m_aFloats[0] = hp;
    ScriptDispatch(&g_aScriptInterfaces[42], &Call);
    return Call.m_fResult;
}

static void ScriptAdapter_Zhm3Actor__Setleavebloodtrail(uint32 Ref, unsigned char b)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallWord(&Call, 0, (int32)Ref);
    ScriptCallWord(&Call, 1, (int32)b);
    ScriptDispatch(&g_aScriptInterfaces[43], &Call);
}

static void ScriptAdapter_Zhm3Actor__Setvisionrangesandfovs(uint32 Ref, float relaxedrange, float relaxedfov, float alertrange, float alertfov)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallWord(&Call, 0, (int32)Ref);
    Call.m_aFloats[0] = relaxedrange;
    Call.m_aFloats[1] = relaxedfov;
    Call.m_aFloats[2] = alertrange;
    Call.m_aFloats[3] = alertfov;
    ScriptDispatch(&g_aScriptInterfaces[44], &Call);
}

static void ScriptAdapter_Zhm3Actor__Setvisionrangeandfov(uint32 Ref, float range, float fov)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallWord(&Call, 0, (int32)Ref);
    Call.m_aFloats[0] = range;
    Call.m_aFloats[1] = fov;
    ScriptDispatch(&g_aScriptInterfaces[45], &Call);
}

static void ScriptAdapter_Zhm3Actor__Setmood(uint32 Ref, eMood mood, float weight)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallWord(&Call, 0, (int32)Ref);
    ScriptCallWord(&Call, 1, (int32)mood);
    Call.m_aFloats[0] = weight;
    ScriptDispatch(&g_aScriptInterfaces[46], &Call);
}

static float ScriptAdapter_Zhm3Actor__Gettension(uint32 Ref)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallWord(&Call, 0, (int32)Ref);
    ScriptDispatch(&g_aScriptInterfaces[47], &Call);
    return Call.m_fResult;
}

static void ScriptAdapter_Zhm3Actor__Settension(uint32 Ref, eInterestlevel l)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallWord(&Call, 0, (int32)Ref);
    ScriptCallWord(&Call, 1, (int32)l);
    ScriptDispatch(&g_aScriptInterfaces[48], &Call);
}

static void ScriptAdapter_Zhm3Actor__Increasetension(uint32 Ref, eInterestlevel l, float t)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallWord(&Call, 0, (int32)Ref);
    ScriptCallWord(&Call, 1, (int32)l);
    Call.m_aFloats[0] = t;
    ScriptDispatch(&g_aScriptInterfaces[49], &Call);
}

static void ScriptAdapter_Zhm3Actor__Releasetension(uint32 Ref, eInterestlevel l)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallWord(&Call, 0, (int32)Ref);
    ScriptCallWord(&Call, 1, (int32)l);
    ScriptDispatch(&g_aScriptInterfaces[50], &Call);
}

static eNeed ScriptAdapter_Zhm3Actor__Getmaxneed(uint32 Ref, float min)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallWord(&Call, 0, (int32)Ref);
    Call.m_aFloats[0] = min;
    ScriptDispatch(&g_aScriptInterfaces[51], &Call);
    return (eNeed)Call.m_lResult;
}

static void ScriptAdapter_Zhm3Actor__Setneed(uint32 Ref, eNeed need, float t)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallWord(&Call, 0, (int32)Ref);
    ScriptCallWord(&Call, 1, (int32)need);
    Call.m_aFloats[0] = t;
    ScriptDispatch(&g_aScriptInterfaces[52], &Call);
}

static void ScriptAdapter_Zhm3Actor__Setneedtime(uint32 Ref, eNeed need, float t)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallWord(&Call, 0, (int32)Ref);
    ScriptCallWord(&Call, 1, (int32)need);
    Call.m_aFloats[0] = t;
    ScriptDispatch(&g_aScriptInterfaces[53], &Call);
}

static float ScriptAdapter_Zhm3Actor__Getneed(uint32 Ref, eNeed need)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallWord(&Call, 0, (int32)Ref);
    ScriptCallWord(&Call, 1, (int32)need);
    ScriptDispatch(&g_aScriptInterfaces[54], &Call);
    return Call.m_fResult;
}

static void ScriptAdapter_Zhm3Actor__Lockubanim(uint32 Ref, unsigned char bLock)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallWord(&Call, 0, (int32)Ref);
    ScriptCallWord(&Call, 1, (int32)bLock);
    ScriptDispatch(&g_aScriptInterfaces[55], &Call);
}

static void ScriptAdapter_Zhm3Actor__Enableubholdanims(uint32 Ref)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallWord(&Call, 0, (int32)Ref);
    ScriptDispatch(&g_aScriptInterfaces[56], &Call);
}

static void ScriptAdapter_Zhm3Actor__Disableubholdanims(uint32 Ref)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallWord(&Call, 0, (int32)Ref);
    ScriptDispatch(&g_aScriptInterfaces[57], &Call);
}

static unsigned char ScriptAdapter_Zhm3Actor__Enableubholdanim(uint32 Ref)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallWord(&Call, 0, (int32)Ref);
    ScriptDispatch(&g_aScriptInterfaces[58], &Call);
    return (unsigned char)Call.m_lResult;
}

static unsigned char ScriptAdapter_Zhm3Actor__Isubanimlocked(uint32 Ref)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallWord(&Call, 0, (int32)Ref);
    ScriptDispatch(&g_aScriptInterfaces[59], &Call);
    return (unsigned char)Call.m_lResult;
}

static int ScriptAdapter_Zhm3Actor__Setscriptubanim(uint32 Ref, anim ubAnimvhIndex)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallWord(&Call, 0, (int32)Ref);
    ScriptCallWord(&Call, 1, (int32)ubAnimvhIndex);
    ScriptDispatch(&g_aScriptInterfaces[60], &Call);
    return (int)Call.m_lResult;
}

static void ScriptAdapter_Zhm3Actor__Resetscriptubanim(uint32 Ref)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallWord(&Call, 0, (int32)Ref);
    ScriptDispatch(&g_aScriptInterfaces[61], &Call);
}

static int ScriptAdapter_Zhm3Actor__Playscriptubanim(uint32 Ref, anim ubAnimvhIndex, unsigned char bMirror)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallWord(&Call, 0, (int32)Ref);
    ScriptCallWord(&Call, 1, (int32)ubAnimvhIndex);
    ScriptCallWord(&Call, 2, (int32)bMirror);
    ScriptDispatch(&g_aScriptInterfaces[62], &Call);
    return (int)Call.m_lResult;
}

static int ScriptAdapter_Zhm3Actor__Playscriptubanimloop(uint32 Ref, anim ubAnimvhIndex, unsigned char bMirror)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallWord(&Call, 0, (int32)Ref);
    ScriptCallWord(&Call, 1, (int32)ubAnimvhIndex);
    ScriptCallWord(&Call, 2, (int32)bMirror);
    ScriptDispatch(&g_aScriptInterfaces[63], &Call);
    return (int)Call.m_lResult;
}

static int ScriptAdapter_Zhm3Actor__Stopscriptubanimplay(uint32 Ref)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallWord(&Call, 0, (int32)Ref);
    ScriptDispatch(&g_aScriptInterfaces[64], &Call);
    return (int)Call.m_lResult;
}

static unsigned char ScriptAdapter_Zhm3Actor__Hasrunningubanim(uint32 Ref)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallWord(&Call, 0, (int32)Ref);
    ScriptDispatch(&g_aScriptInterfaces[65], &Call);
    return (unsigned char)Call.m_lResult;
}

static void ScriptAdapter_Zhm3Actor__Setweapontemplate(uint32 Ref, uint32 rWeapon)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallWord(&Call, 0, (int32)Ref);
    ScriptCallWord(&Call, 1, (int32)rWeapon);
    ScriptDispatch(&g_aScriptInterfaces[66], &Call);
}

static uint32 ScriptAdapter_Zhm3Actor__Getweapontemplate(uint32 Ref)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallWord(&Call, 0, (int32)Ref);
    ScriptDispatch(&g_aScriptInterfaces[67], &Call);
    return (uint32)Call.m_lResult;
}

static void ScriptAdapter_Zhm3Actor__Setweapon(uint32 Ref, uint32 rWeapon)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallWord(&Call, 0, (int32)Ref);
    ScriptCallWord(&Call, 1, (int32)rWeapon);
    ScriptDispatch(&g_aScriptInterfaces[68], &Call);
}

static void ScriptAdapter_Zhm3Actor__Resetweapon(uint32 Ref)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallWord(&Call, 0, (int32)Ref);
    ScriptDispatch(&g_aScriptInterfaces[69], &Call);
}

static uint32 ScriptAdapter_Zhm3Actor__Getweapon(uint32 Ref)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallWord(&Call, 0, (int32)Ref);
    ScriptDispatch(&g_aScriptInterfaces[70], &Call);
    return (uint32)Call.m_lResult;
}

static void ScriptAdapter_Zhm3Actor__Setammoinweapon(uint32 Ref, int nShots)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallWord(&Call, 0, (int32)Ref);
    ScriptCallWord(&Call, 1, (int32)nShots);
    ScriptDispatch(&g_aScriptInterfaces[71], &Call);
}

static void ScriptAdapter_Zhm3Actor__Pullweapon(uint32 Ref)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallWord(&Call, 0, (int32)Ref);
    ScriptDispatch(&g_aScriptInterfaces[72], &Call);
}

static unsigned char ScriptAdapter_Zhm3Actor__Ownsownweapon(uint32 Ref)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallWord(&Call, 0, (int32)Ref);
    ScriptDispatch(&g_aScriptInterfaces[73], &Call);
    return (unsigned char)Call.m_lResult;
}

static unsigned char ScriptAdapter_Zhm3Actor__Isweapondrawn(uint32 Ref)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallWord(&Call, 0, (int32)Ref);
    ScriptDispatch(&g_aScriptInterfaces[74], &Call);
    return (unsigned char)Call.m_lResult;
}

static unsigned char ScriptAdapter_Zhm3Actor__Currentweaponcanbeholstered(uint32 Ref)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallWord(&Call, 0, (int32)Ref);
    ScriptDispatch(&g_aScriptInterfaces[75], &Call);
    return (unsigned char)Call.m_lResult;
}

static unsigned char ScriptAdapter_Zhm3Actor__Holsterweapon(uint32 Ref)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallWord(&Call, 0, (int32)Ref);
    ScriptDispatch(&g_aScriptInterfaces[76], &Call);
    return (unsigned char)Call.m_lResult;
}

static unsigned char ScriptAdapter_Zhm3Actor__Isholdingitem(uint32 Ref)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallWord(&Call, 0, (int32)Ref);
    ScriptDispatch(&g_aScriptInterfaces[77], &Call);
    return (unsigned char)Call.m_lResult;
}

static unsigned char ScriptAdapter_Zhm3Actor__Hasfreehand(uint32 Ref)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallWord(&Call, 0, (int32)Ref);
    ScriptDispatch(&g_aScriptInterfaces[78], &Call);
    return (unsigned char)Call.m_lResult;
}

static unsigned char ScriptAdapter_Zhm3Actor__Islinkactionrunning(uint32 Ref)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallWord(&Call, 0, (int32)Ref);
    ScriptDispatch(&g_aScriptInterfaces[79], &Call);
    return (unsigned char)Call.m_lResult;
}

static void ScriptAdapter_Zhm3Actor__Putiteminrightpocket(uint32 Ref, uint32 rItem)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallWord(&Call, 0, (int32)Ref);
    ScriptCallWord(&Call, 1, (int32)rItem);
    ScriptDispatch(&g_aScriptInterfaces[80], &Call);
}

static void ScriptAdapter_Zhm3Actor__Putiteminleftpocket(uint32 Ref, uint32 rItem)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallWord(&Call, 0, (int32)Ref);
    ScriptCallWord(&Call, 1, (int32)rItem);
    ScriptDispatch(&g_aScriptInterfaces[81], &Call);
}

static unsigned char ScriptAdapter_Zhm3Actor__Pullitemfromrightpocket(uint32 Ref, uint32 rItem)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallWord(&Call, 0, (int32)Ref);
    ScriptCallWord(&Call, 1, (int32)rItem);
    ScriptDispatch(&g_aScriptInterfaces[82], &Call);
    return (unsigned char)Call.m_lResult;
}

static unsigned char ScriptAdapter_Zhm3Actor__Pullitemfromleftpocket(uint32 Ref, uint32 rItem)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallWord(&Call, 0, (int32)Ref);
    ScriptCallWord(&Call, 1, (int32)rItem);
    ScriptDispatch(&g_aScriptInterfaces[83], &Call);
    return (unsigned char)Call.m_lResult;
}

static void ScriptAdapter_Zhm3Actor__Setisholdingshootableiteml(uint32 Ref, unsigned char b)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallWord(&Call, 0, (int32)Ref);
    ScriptCallWord(&Call, 1, (int32)b);
    ScriptDispatch(&g_aScriptInterfaces[84], &Call);
}

static void ScriptAdapter_Zhm3Actor__Setisholdingshootableitemr(uint32 Ref, unsigned char b)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallWord(&Call, 0, (int32)Ref);
    ScriptCallWord(&Call, 1, (int32)b);
    ScriptDispatch(&g_aScriptInterfaces[85], &Call);
}

static void ScriptAdapter_Zhm3Actor__Makeitemvisible(uint32 Ref, uint32 rItem)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallWord(&Call, 0, (int32)Ref);
    ScriptCallWord(&Call, 1, (int32)rItem);
    ScriptDispatch(&g_aScriptInterfaces[86], &Call);
}

static void ScriptAdapter_Zhm3Actor__Makeiteminvisible(uint32 Ref, uint32 rItem)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallWord(&Call, 0, (int32)Ref);
    ScriptCallWord(&Call, 1, (int32)rItem);
    ScriptDispatch(&g_aScriptInterfaces[87], &Call);
}

static unsigned char ScriptAdapter_Zhm3Actor__Makeactorvisible(uint32 Ref, uint32 rActor)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallWord(&Call, 0, (int32)Ref);
    ScriptCallWord(&Call, 1, (int32)rActor);
    ScriptDispatch(&g_aScriptInterfaces[88], &Call);
    return (unsigned char)Call.m_lResult;
}

static unsigned char ScriptAdapter_Zhm3Actor__Makeactorinvisible(uint32 Ref, uint32 rActor)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallWord(&Call, 0, (int32)Ref);
    ScriptCallWord(&Call, 1, (int32)rActor);
    ScriptDispatch(&g_aScriptInterfaces[89], &Call);
    return (unsigned char)Call.m_lResult;
}

static void ScriptAdapter_Zhm3Actor__Removedecal(uint32 Ref, int id)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallWord(&Call, 0, (int32)Ref);
    ScriptCallWord(&Call, 1, (int32)id);
    ScriptDispatch(&g_aScriptInterfaces[90], &Call);
}

static int ScriptAdapter_Zhm3Actor__Setvisibletypes(uint32 Ref, int lVisibleTypes)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallWord(&Call, 0, (int32)Ref);
    ScriptCallWord(&Call, 1, (int32)lVisibleTypes);
    ScriptDispatch(&g_aScriptInterfaces[91], &Call);
    return (int)Call.m_lResult;
}

static int ScriptAdapter_Zhm3Actor__Getvisibletypes(uint32 Ref)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallWord(&Call, 0, (int32)Ref);
    ScriptDispatch(&g_aScriptInterfaces[92], &Call);
    return (int)Call.m_lResult;
}

static void ScriptAdapter_Zhm3Actor__Setseerblind(uint32 Ref, unsigned char b)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallWord(&Call, 0, (int32)Ref);
    ScriptCallWord(&Call, 1, (int32)b);
    ScriptDispatch(&g_aScriptInterfaces[93], &Call);
}

static unsigned char ScriptAdapter_Zhm3Actor__Disablevision(uint32 Ref, uint32 rActor)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallWord(&Call, 0, (int32)Ref);
    ScriptCallWord(&Call, 1, (int32)rActor);
    ScriptDispatch(&g_aScriptInterfaces[94], &Call);
    return (unsigned char)Call.m_lResult;
}

static unsigned char ScriptAdapter_Zhm3Actor__Enablevision(uint32 Ref, uint32 rActor)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallWord(&Call, 0, (int32)Ref);
    ScriptCallWord(&Call, 1, (int32)rActor);
    ScriptDispatch(&g_aScriptInterfaces[95], &Call);
    return (unsigned char)Call.m_lResult;
}

static void ScriptAdapter_Zhm3Actor__Disablepickupclothes(uint32 Ref, uint32 rActor)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallWord(&Call, 0, (int32)Ref);
    ScriptCallWord(&Call, 1, (int32)rActor);
    ScriptDispatch(&g_aScriptInterfaces[96], &Call);
}

static void ScriptAdapter_Zhm3Actor__Enablepickupclothes(uint32 Ref, uint32 rActor)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallWord(&Call, 0, (int32)Ref);
    ScriptCallWord(&Call, 1, (int32)rActor);
    ScriptDispatch(&g_aScriptInterfaces[97], &Call);
}

static int ScriptAdapter_Zhm3Actor__Getvisibleprojectileweapons(uint32 Ref, uint32 * array, int capacity, uint32 rInvalidWeapon)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallWord(&Call, 0, (int32)Ref);
    ScriptCallAddress(&Call, 1, array);
    ScriptCallWord(&Call, 2, (int32)capacity);
    ScriptCallWord(&Call, 3, (int32)rInvalidWeapon);
    ScriptDispatch(&g_aScriptInterfaces[98], &Call);
    return (int)Call.m_lResult;
}

static unsigned char ScriptAdapter_Zhm3Actor__Isitemedible(uint32 Ref, uint32 rItem)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallWord(&Call, 0, (int32)Ref);
    ScriptCallWord(&Call, 1, (int32)rItem);
    ScriptDispatch(&g_aScriptInterfaces[99], &Call);
    return (unsigned char)Call.m_lResult;
}

static unsigned char ScriptAdapter_Zhm3Actor__Isitemdrinkable(uint32 Ref, uint32 rItem)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallWord(&Call, 0, (int32)Ref);
    ScriptCallWord(&Call, 1, (int32)rItem);
    ScriptDispatch(&g_aScriptInterfaces[100], &Call);
    return (unsigned char)Call.m_lResult;
}

static int ScriptAdapter_Zhm3Actor__Getitemnumbitestotal(uint32 Ref, uint32 rItem)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallWord(&Call, 0, (int32)Ref);
    ScriptCallWord(&Call, 1, (int32)rItem);
    ScriptDispatch(&g_aScriptInterfaces[101], &Call);
    return (int)Call.m_lResult;
}

static int ScriptAdapter_Zhm3Actor__Getitemnumbites(uint32 Ref, uint32 rItem)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallWord(&Call, 0, (int32)Ref);
    ScriptCallWord(&Call, 1, (int32)rItem);
    ScriptDispatch(&g_aScriptInterfaces[102], &Call);
    return (int)Call.m_lResult;
}

static int ScriptAdapter_Zhm3Actor__Removeitembite(uint32 Ref, uint32 rItem)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallWord(&Call, 0, (int32)Ref);
    ScriptCallWord(&Call, 1, (int32)rItem);
    ScriptDispatch(&g_aScriptInterfaces[103], &Call);
    return (int)Call.m_lResult;
}

static void ScriptAdapter_Zhm3Actor__Restoreitembites(uint32 Ref, uint32 rItem, int iNumBites)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallWord(&Call, 0, (int32)Ref);
    ScriptCallWord(&Call, 1, (int32)rItem);
    ScriptCallWord(&Call, 2, (int32)iNumBites);
    ScriptDispatch(&g_aScriptInterfaces[104], &Call);
}

static int ScriptAdapter_Zhm3Actor__Getiteminfectiontype(uint32 Ref, uint32 rItem)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallWord(&Call, 0, (int32)Ref);
    ScriptCallWord(&Call, 1, (int32)rItem);
    ScriptDispatch(&g_aScriptInterfaces[105], &Call);
    return (int)Call.m_lResult;
}

static void ScriptAdapter_Zhm3Actor__Aimweaponatgeom(uint32 Ref, uint32 rGeom, float aimTime)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallWord(&Call, 0, (int32)Ref);
    ScriptCallWord(&Call, 1, (int32)rGeom);
    Call.m_aFloats[0] = aimTime;
    ScriptDispatch(&g_aScriptInterfaces[106], &Call);
}

static void ScriptAdapter_Zhm3Actor__Aimweaponatpos(uint32 Ref, const v3 * vPos, float aimTime)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallWord(&Call, 0, (int32)Ref);
    ScriptCallAddress(&Call, 1, vPos);
    Call.m_aFloats[0] = aimTime;
    ScriptDispatch(&g_aScriptInterfaces[107], &Call);
}

static void ScriptAdapter_Zhm3Actor__Fireweapon(uint32 Ref, unsigned char aim, float precision, unsigned char bWantSoundEvents)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallWord(&Call, 0, (int32)Ref);
    ScriptCallWord(&Call, 1, (int32)aim);
    Call.m_aFloats[0] = precision;
    ScriptCallWord(&Call, 2, (int32)bWantSoundEvents);
    ScriptDispatch(&g_aScriptInterfaces[108], &Call);
}

static void ScriptAdapter_Zhm3Actor__Playfireweaponsound(uint32 Ref, uint32 rWeapon)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallWord(&Call, 0, (int32)Ref);
    ScriptCallWord(&Call, 1, (int32)rWeapon);
    ScriptDispatch(&g_aScriptInterfaces[109], &Call);
}

static void ScriptAdapter_Zhm3Actor__M12_Albinofireweapon(uint32 Ref, unsigned char aim, float precision, unsigned char bWantSoundEvents)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallWord(&Call, 0, (int32)Ref);
    ScriptCallWord(&Call, 1, (int32)aim);
    Call.m_aFloats[0] = precision;
    ScriptCallWord(&Call, 2, (int32)bWantSoundEvents);
    ScriptDispatch(&g_aScriptInterfaces[110], &Call);
}

static unsigned char ScriptAdapter_Zhm3Actor__Triggerweaponpush(uint32 Ref, uint32 rWeapon)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallWord(&Call, 0, (int32)Ref);
    ScriptCallWord(&Call, 1, (int32)rWeapon);
    ScriptDispatch(&g_aScriptInterfaces[111], &Call);
    return (unsigned char)Call.m_lResult;
}

static unsigned char ScriptAdapter_Zhm3Actor__Isaiminposition(uint32 Ref)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallWord(&Call, 0, (int32)Ref);
    ScriptDispatch(&g_aScriptInterfaces[112], &Call);
    return (unsigned char)Call.m_lResult;
}

static unsigned char ScriptAdapter_Zhm3Actor__Isaimingattarget(uint32 Ref, uint32 rTarget, float precision, uint32 * rColiRef, v3 * vColiPos)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallWord(&Call, 0, (int32)Ref);
    ScriptCallWord(&Call, 1, (int32)rTarget);
    Call.m_aFloats[0] = precision;
    ScriptCallAddress(&Call, 2, rColiRef);
    ScriptCallAddress(&Call, 3, vColiPos);
    ScriptDispatch(&g_aScriptInterfaces[113], &Call);
    return (unsigned char)Call.m_lResult;
}

static unsigned char ScriptAdapter_Zhm3Actor__Reloadweapon(uint32 Ref, unsigned char forceReload)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallWord(&Call, 0, (int32)Ref);
    ScriptCallWord(&Call, 1, (int32)forceReload);
    ScriptDispatch(&g_aScriptInterfaces[114], &Call);
    return (unsigned char)Call.m_lResult;
}

static int ScriptAdapter_Zhm3Actor__Numberofshotsleft(uint32 Ref)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallWord(&Call, 0, (int32)Ref);
    ScriptDispatch(&g_aScriptInterfaces[115], &Call);
    return (int)Call.m_lResult;
}

static unsigned char ScriptAdapter_Zhm3Actor__Isbodyknownandunchanged(uint32 Ref, uint32 rBody)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallWord(&Call, 0, (int32)Ref);
    ScriptCallWord(&Call, 1, (int32)rBody);
    ScriptDispatch(&g_aScriptInterfaces[116], &Call);
    return (unsigned char)Call.m_lResult;
}

static void ScriptAdapter_Zhm3Actor__Registerdeadbody(uint32 Ref, uint32 rBody)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallWord(&Call, 0, (int32)Ref);
    ScriptCallWord(&Call, 1, (int32)rBody);
    ScriptDispatch(&g_aScriptInterfaces[117], &Call);
}

static unsigned char ScriptAdapter_Zhm3Actor__Isobjectvisible(uint32 Ref, uint32 rObj)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallWord(&Call, 0, (int32)Ref);
    ScriptCallWord(&Call, 1, (int32)rObj);
    ScriptDispatch(&g_aScriptInterfaces[118], &Call);
    return (unsigned char)Call.m_lResult;
}

static unsigned char ScriptAdapter_Zhm3Actor__Objectisinfront(uint32 Ref, uint32 rObj)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallWord(&Call, 0, (int32)Ref);
    ScriptCallWord(&Call, 1, (int32)rObj);
    ScriptDispatch(&g_aScriptInterfaces[119], &Call);
    return (unsigned char)Call.m_lResult;
}

static float ScriptAdapter_Zhm3Actor__Chkcolibeforeactor(uint32 Ref, float fDist, float fLength, v3 * colipoint)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallWord(&Call, 0, (int32)Ref);
    Call.m_aFloats[0] = fDist;
    Call.m_aFloats[1] = fLength;
    ScriptCallAddress(&Call, 1, colipoint);
    ScriptDispatch(&g_aScriptInterfaces[120], &Call);
    return Call.m_fResult;
}

static uint32 ScriptAdapter_Zhm3Actor__Isitemininventory(uint32 Ref, const char * sTemplateName)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallWord(&Call, 0, (int32)Ref);
    ScriptCallAddress(&Call, 1, sTemplateName);
    ScriptDispatch(&g_aScriptInterfaces[121], &Call);
    return (uint32)Call.m_lResult;
}

static unsigned char ScriptAdapter_Zhm3Actor__Additemtoinventory(uint32 Ref, uint32 rItem)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallWord(&Call, 0, (int32)Ref);
    ScriptCallWord(&Call, 1, (int32)rItem);
    ScriptDispatch(&g_aScriptInterfaces[122], &Call);
    return (unsigned char)Call.m_lResult;
}

static unsigned char ScriptAdapter_Zhm3Actor__Removeitemfrominventory(uint32 Ref, uint32 rItem)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallWord(&Call, 0, (int32)Ref);
    ScriptCallWord(&Call, 1, (int32)rItem);
    ScriptDispatch(&g_aScriptInterfaces[123], &Call);
    return (unsigned char)Call.m_lResult;
}

static void ScriptAdapter_Zhm3Actor__Dumpinventorytoground(uint32 Ref)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallWord(&Call, 0, (int32)Ref);
    ScriptDispatch(&g_aScriptInterfaces[124], &Call);
}

static uint32 ScriptAdapter_Zhm3Actor__Undress(uint32 Ref)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallWord(&Call, 0, (int32)Ref);
    ScriptDispatch(&g_aScriptInterfaces[125], &Call);
    return (uint32)Call.m_lResult;
}

static unsigned char ScriptAdapter_Zhm3Actor__Dress(uint32 Ref, uint32 rBundle)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallWord(&Call, 0, (int32)Ref);
    ScriptCallWord(&Call, 1, (int32)rBundle);
    ScriptDispatch(&g_aScriptInterfaces[126], &Call);
    return (unsigned char)Call.m_lResult;
}

static void ScriptAdapter_Zhm3Actor__Dialoglisten(uint32 Ref)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallWord(&Call, 0, (int32)Ref);
    ScriptDispatch(&g_aScriptInterfaces[127], &Call);
}

static void ScriptAdapter_Zhm3Actor__Dialogtalk(uint32 Ref)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallWord(&Call, 0, (int32)Ref);
    ScriptDispatch(&g_aScriptInterfaces[128], &Call);
}

static void ScriptAdapter_Zhm3Actor__Throwknifeatref(uint32 Ref, uint32 rKnife, uint32 rTarget)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallWord(&Call, 0, (int32)Ref);
    ScriptCallWord(&Call, 1, (int32)rKnife);
    ScriptCallWord(&Call, 2, (int32)rTarget);
    ScriptDispatch(&g_aScriptInterfaces[129], &Call);
}

static unsigned char ScriptAdapter_Zhm3Actor__Findsitdowngeom(uint32 Ref, v3 * vPos, v3 * vDir, int * iIsBarChair, int iSitDirection, uint32 rGeom)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallWord(&Call, 0, (int32)Ref);
    ScriptCallAddress(&Call, 1, vPos);
    ScriptCallAddress(&Call, 2, vDir);
    ScriptCallAddress(&Call, 3, iIsBarChair);
    ScriptCallWord(&Call, 4, (int32)iSitDirection);
    ScriptCallWord(&Call, 5, (int32)rGeom);
    ScriptDispatch(&g_aScriptInterfaces[130], &Call);
    return (unsigned char)Call.m_lResult;
}

static int ScriptAdapter_Zhm3Actor__Sitdown(uint32 Ref, anim avhIndexSitdown, unsigned char bMirror)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallWord(&Call, 0, (int32)Ref);
    ScriptCallWord(&Call, 1, (int32)avhIndexSitdown);
    ScriptCallWord(&Call, 2, (int32)bMirror);
    ScriptDispatch(&g_aScriptInterfaces[131], &Call);
    return (int)Call.m_lResult;
}

static int ScriptAdapter_Zhm3Actor__Sitdowninstant(uint32 Ref, anim avhIndexSitdown, unsigned char bMirror)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallWord(&Call, 0, (int32)Ref);
    ScriptCallWord(&Call, 1, (int32)avhIndexSitdown);
    ScriptCallWord(&Call, 2, (int32)bMirror);
    ScriptDispatch(&g_aScriptInterfaces[132], &Call);
    return (int)Call.m_lResult;
}

static unsigned char ScriptAdapter_Zhm3Actor__Movechairifapplicable(uint32 Ref, anim avhIndex, unsigned char bReset)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallWord(&Call, 0, (int32)Ref);
    ScriptCallWord(&Call, 1, (int32)avhIndex);
    ScriptCallWord(&Call, 2, (int32)bReset);
    ScriptDispatch(&g_aScriptInterfaces[133], &Call);
    return (unsigned char)Call.m_lResult;
}

static void ScriptAdapter_Zhm3Actor__Movechair(uint32 Ref, anim avhIndex, unsigned char bReset)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallWord(&Call, 0, (int32)Ref);
    ScriptCallWord(&Call, 1, (int32)avhIndex);
    ScriptCallWord(&Call, 2, (int32)bReset);
    ScriptDispatch(&g_aScriptInterfaces[134], &Call);
}

static void ScriptAdapter_Zhm3Actor__Situp(uint32 Ref)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallWord(&Call, 0, (int32)Ref);
    ScriptDispatch(&g_aScriptInterfaces[135], &Call);
}

static unsigned char ScriptAdapter_Zhm3Actor__Findliedowngeom(uint32 Ref, v3 * vPos, v3 * vDir, unsigned char bFromLeft)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallWord(&Call, 0, (int32)Ref);
    ScriptCallAddress(&Call, 1, vPos);
    ScriptCallAddress(&Call, 2, vDir);
    ScriptCallWord(&Call, 3, (int32)bFromLeft);
    ScriptDispatch(&g_aScriptInterfaces[136], &Call);
    return (unsigned char)Call.m_lResult;
}

static int ScriptAdapter_Zhm3Actor__Liedown(uint32 Ref, unsigned char bFromLeft)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallWord(&Call, 0, (int32)Ref);
    ScriptCallWord(&Call, 1, (int32)bFromLeft);
    ScriptDispatch(&g_aScriptInterfaces[137], &Call);
    return (int)Call.m_lResult;
}

static uint32 ScriptAdapter_Zhm3Actor__Findlightswitch(uint32 Ref)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallWord(&Call, 0, (int32)Ref);
    ScriptDispatch(&g_aScriptInterfaces[138], &Call);
    return (uint32)Call.m_lResult;
}

static void ScriptAdapter_Zhm3Actor__Togglelightswitch(uint32 Ref, uint32 rSwitch, unsigned char bOn)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallWord(&Call, 0, (int32)Ref);
    ScriptCallWord(&Call, 1, (int32)rSwitch);
    ScriptCallWord(&Call, 2, (int32)bOn);
    ScriptDispatch(&g_aScriptInterfaces[139], &Call);
}

static unsigned char ScriptAdapter_Zhm3Actor__Getlightswitchstate(uint32 Ref, uint32 rSwitch)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallWord(&Call, 0, (int32)Ref);
    ScriptCallWord(&Call, 1, (int32)rSwitch);
    ScriptDispatch(&g_aScriptInterfaces[140], &Call);
    return (unsigned char)Call.m_lResult;
}

static int ScriptAdapter_Zhm3Actor__Getbodyposition(uint32 Ref)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallWord(&Call, 0, (int32)Ref);
    ScriptDispatch(&g_aScriptInterfaces[141], &Call);
    return (int)Call.m_lResult;
}

static void ScriptAdapter_Zhm3Actor__Setbodyposition(uint32 Ref, int iBodyPosition)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallWord(&Call, 0, (int32)Ref);
    ScriptCallWord(&Call, 1, (int32)iBodyPosition);
    ScriptDispatch(&g_aScriptInterfaces[142], &Call);
}

static void ScriptAdapter_Zhm3Actor__Setbodypositionunknown(uint32 Ref)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallWord(&Call, 0, (int32)Ref);
    ScriptDispatch(&g_aScriptInterfaces[143], &Call);
}

static void ScriptAdapter_Zhm3Actor__Setbodypositionnormal(uint32 Ref)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallWord(&Call, 0, (int32)Ref);
    ScriptDispatch(&g_aScriptInterfaces[144], &Call);
}

static void ScriptAdapter_Zhm3Actor__Sethmescort(uint32 Ref, uint32 rEscort)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallWord(&Call, 0, (int32)Ref);
    ScriptCallWord(&Call, 1, (int32)rEscort);
    ScriptDispatch(&g_aScriptInterfaces[145], &Call);
}

static uint32 ScriptAdapter_Zhm3Actor__Gethmescort(uint32 Ref)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallWord(&Call, 0, (int32)Ref);
    ScriptDispatch(&g_aScriptInterfaces[146], &Call);
    return (uint32)Call.m_lResult;
}

static void ScriptAdapter_Zhm3Actor__Playsound(uint32 Ref, eAudioEvent eEvent)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallWord(&Call, 0, (int32)Ref);
    ScriptCallWord(&Call, 1, (int32)eEvent);
    ScriptDispatch(&g_aScriptInterfaces[147], &Call);
}

static unsigned char ScriptAdapter_Zhm3Actor__Isweaponallowed(uint32 Ref, uint32 rWeaponTemplate)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallWord(&Call, 0, (int32)Ref);
    ScriptCallWord(&Call, 1, (int32)rWeaponTemplate);
    ScriptDispatch(&g_aScriptInterfaces[148], &Call);
    return (unsigned char)Call.m_lResult;
}

static unsigned char ScriptAdapter_Zhm3Actor__Isweaponfoundathitman(uint32 Ref)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallWord(&Call, 0, (int32)Ref);
    ScriptDispatch(&g_aScriptInterfaces[149], &Call);
    return (unsigned char)Call.m_lResult;
}

static uint32 ScriptAdapter_Zhm3Actor__Transferhitmanweaponstoactor(uint32 Ref)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallWord(&Call, 0, (int32)Ref);
    ScriptDispatch(&g_aScriptInterfaces[150], &Call);
    return (uint32)Call.m_lResult;
}

static unsigned char ScriptAdapter_Zhm3Actor__Isonback(uint32 Ref)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallWord(&Call, 0, (int32)Ref);
    ScriptDispatch(&g_aScriptInterfaces[151], &Call);
    return (unsigned char)Call.m_lResult;
}

static void ScriptAdapter_Zhm3Actor__Setneardeath(uint32 Ref, unsigned char bOnOff)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallWord(&Call, 0, (int32)Ref);
    ScriptCallWord(&Call, 1, (int32)bOnOff);
    ScriptDispatch(&g_aScriptInterfaces[152], &Call);
}

static void ScriptAdapter_Zhm3Actor__Dropbloodstain(uint32 Ref)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallWord(&Call, 0, (int32)Ref);
    ScriptDispatch(&g_aScriptInterfaces[153], &Call);
}

static void ScriptAdapter_Zhm3Actor__Activatebloodspurt(uint32 Ref, int iBoneId, v3 * vSpurtDir)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallWord(&Call, 0, (int32)Ref);
    ScriptCallWord(&Call, 1, (int32)iBoneId);
    ScriptCallAddress(&Call, 2, vSpurtDir);
    ScriptDispatch(&g_aScriptInterfaces[154], &Call);
}

static void ScriptAdapter_Zhm3Actor__Wantbloodstain(uint32 Ref, unsigned char bWantIt)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallWord(&Call, 0, (int32)Ref);
    ScriptCallWord(&Call, 1, (int32)bWantIt);
    ScriptDispatch(&g_aScriptInterfaces[155], &Call);
}

static void ScriptAdapter_Zhm3Actor__Setwantbloodonhit(uint32 Ref, unsigned char bWantIt)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallWord(&Call, 0, (int32)Ref);
    ScriptCallWord(&Call, 1, (int32)bWantIt);
    ScriptDispatch(&g_aScriptInterfaces[156], &Call);
}

static unsigned char ScriptAdapter_Zhm3Actor__Isactor(uint32 Ref, uint32 rObj)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallWord(&Call, 0, (int32)Ref);
    ScriptCallWord(&Call, 1, (int32)rObj);
    ScriptDispatch(&g_aScriptInterfaces[157], &Call);
    return (unsigned char)Call.m_lResult;
}

static unsigned char ScriptAdapter_Zhm3Actor__Ishitmandraggingactor(uint32 Ref, uint32 rObj)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallWord(&Call, 0, (int32)Ref);
    ScriptCallWord(&Call, 1, (int32)rObj);
    ScriptDispatch(&g_aScriptInterfaces[158], &Call);
    return (unsigned char)Call.m_lResult;
}

static unsigned char ScriptAdapter_Zhm3Actor__Iswearingclothes(uint32 Ref, uint32 rObj)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallWord(&Call, 0, (int32)Ref);
    ScriptCallWord(&Call, 1, (int32)rObj);
    ScriptDispatch(&g_aScriptInterfaces[159], &Call);
    return (unsigned char)Call.m_lResult;
}

static uint32 ScriptAdapter_Zhm3Actor__Getoriginalsuit(uint32 Ref, uint32 rActor)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallWord(&Call, 0, (int32)Ref);
    ScriptCallWord(&Call, 1, (int32)rActor);
    ScriptDispatch(&g_aScriptInterfaces[160], &Call);
    return (uint32)Call.m_lResult;
}

static unsigned char ScriptAdapter_Zhm3Actor__Getflankingpos(uint32 Ref, uint32 rTarget, eDirection dir, v3 * pos)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallWord(&Call, 0, (int32)Ref);
    ScriptCallWord(&Call, 1, (int32)rTarget);
    ScriptCallWord(&Call, 2, (int32)dir);
    ScriptCallAddress(&Call, 3, pos);
    ScriptDispatch(&g_aScriptInterfaces[161], &Call);
    return (unsigned char)Call.m_lResult;
}

static unsigned char ScriptAdapter_Zhm3Actor__Getbodycheckposdir(uint32 Ref, uint32 rActor, v3 * pos, v3 * dir)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallWord(&Call, 0, (int32)Ref);
    ScriptCallWord(&Call, 1, (int32)rActor);
    ScriptCallAddress(&Call, 2, pos);
    ScriptCallAddress(&Call, 3, dir);
    ScriptDispatch(&g_aScriptInterfaces[162], &Call);
    return (unsigned char)Call.m_lResult;
}

static void ScriptAdapter_Zhm3Actor__Getposonpath(uint32 Ref, uint32 rActor, float fDist, v3 * pos)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallWord(&Call, 0, (int32)Ref);
    ScriptCallWord(&Call, 1, (int32)rActor);
    Call.m_aFloats[0] = fDist;
    ScriptCallAddress(&Call, 2, pos);
    ScriptDispatch(&g_aScriptInterfaces[163], &Call);
}

static void ScriptAdapter_Zhm3Actor__Blowhitmandisguise(uint32 Ref)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallWord(&Call, 0, (int32)Ref);
    ScriptDispatch(&g_aScriptInterfaces[164], &Call);
}

static void ScriptAdapter_Zhm3Actor__Generateaudioevent(uint32 Ref, eAudioEvent AudioEvent)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallWord(&Call, 0, (int32)Ref);
    ScriptCallWord(&Call, 1, (int32)AudioEvent);
    ScriptDispatch(&g_aScriptInterfaces[165], &Call);
}

static void ScriptAdapter_Zhm3Actor__Playactorspeech(uint32 Ref, eAudioType type, eAudioEvent ev)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallWord(&Call, 0, (int32)Ref);
    ScriptCallWord(&Call, 1, (int32)type);
    ScriptCallWord(&Call, 2, (int32)ev);
    ScriptDispatch(&g_aScriptInterfaces[166], &Call);
}

static int ScriptAdapter_Zhm3Actor__Playresourceasspeech(uint32 Ref, int lResource)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallWord(&Call, 0, (int32)Ref);
    ScriptCallWord(&Call, 1, (int32)lResource);
    ScriptDispatch(&g_aScriptInterfaces[167], &Call);
    return (int)Call.m_lResult;
}

static int ScriptAdapter_Zhm3Actor__Playlocaleresourceasspeech(uint32 Ref, const char * sLocaleId)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallWord(&Call, 0, (int32)Ref);
    ScriptCallAddress(&Call, 1, sLocaleId);
    ScriptDispatch(&g_aScriptInterfaces[168], &Call);
    return (int)Call.m_lResult;
}

static int ScriptAdapter_Zhm3Actor__Getlocalesoundresource(uint32 Ref, const char * sLocaleId)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallWord(&Call, 0, (int32)Ref);
    ScriptCallAddress(&Call, 1, sLocaleId);
    ScriptDispatch(&g_aScriptInterfaces[169], &Call);
    return (int)Call.m_lResult;
}

static int ScriptAdapter_Zhm3Actor__Playrandomlocaleresourceasspeech(uint32 Ref, const char * sLocaleId)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallWord(&Call, 0, (int32)Ref);
    ScriptCallAddress(&Call, 1, sLocaleId);
    ScriptDispatch(&g_aScriptInterfaces[170], &Call);
    return (int)Call.m_lResult;
}

static unsigned char ScriptAdapter_Zhm3Actor__Isspeechplaying(uint32 Ref)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallWord(&Call, 0, (int32)Ref);
    ScriptDispatch(&g_aScriptInterfaces[171], &Call);
    return (unsigned char)Call.m_lResult;
}

static void ScriptAdapter_Zhm3Actor__Stopspeech(uint32 Ref)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallWord(&Call, 0, (int32)Ref);
    ScriptDispatch(&g_aScriptInterfaces[172], &Call);
}

static void ScriptAdapter_Zhm3Actor__Bite(uint32 Ref, anim avhIndex, const v3 * pos, const v3 * dir, float frame, float damage)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallWord(&Call, 0, (int32)Ref);
    ScriptCallWord(&Call, 1, (int32)avhIndex);
    ScriptCallAddress(&Call, 2, pos);
    ScriptCallAddress(&Call, 3, dir);
    Call.m_aFloats[0] = frame;
    Call.m_aFloats[1] = damage;
    ScriptDispatch(&g_aScriptInterfaces[173], &Call);
}

static void ScriptAdapter_Zhm3Actor__Punch(uint32 Ref)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallWord(&Call, 0, (int32)Ref);
    ScriptDispatch(&g_aScriptInterfaces[174], &Call);
}

static void ScriptAdapter_Zhm3Actor__Stungunattack(uint32 Ref)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallWord(&Call, 0, (int32)Ref);
    ScriptDispatch(&g_aScriptInterfaces[175], &Call);
}

static void ScriptAdapter_Zhm3Actor__Activaterigidbody(uint32 Ref)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallWord(&Call, 0, (int32)Ref);
    ScriptDispatch(&g_aScriptInterfaces[176], &Call);
}

static void ScriptAdapter_Zhm3Actor__Userigidbodyonpush(uint32 Ref, unsigned char bOnOff)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallWord(&Call, 0, (int32)Ref);
    ScriptCallWord(&Call, 1, (int32)bOnOff);
    ScriptDispatch(&g_aScriptInterfaces[177], &Call);
}

static void ScriptAdapter_Zhm3Actor__Useubragdoll(uint32 Ref, unsigned char bOnOff)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallWord(&Call, 0, (int32)Ref);
    ScriptCallWord(&Call, 1, (int32)bOnOff);
    ScriptDispatch(&g_aScriptInterfaces[178], &Call);
}

static void ScriptAdapter_Zhm3Actor__Dragbody(uint32 Ref, uint32 rBody)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallWord(&Call, 0, (int32)Ref);
    ScriptCallWord(&Call, 1, (int32)rBody);
    ScriptDispatch(&g_aScriptInterfaces[179], &Call);
}

static unsigned char ScriptAdapter_Zhm3Actor__Actorbeingpushed(uint32 Ref)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallWord(&Call, 0, (int32)Ref);
    ScriptDispatch(&g_aScriptInterfaces[180], &Call);
    return (unsigned char)Call.m_lResult;
}

static unsigned char ScriptAdapter_Zhm3Actor__Isactorbeingkilled(uint32 Ref, uint32 rActor)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallWord(&Call, 0, (int32)Ref);
    ScriptCallWord(&Call, 1, (int32)rActor);
    ScriptDispatch(&g_aScriptInterfaces[181], &Call);
    return (unsigned char)Call.m_lResult;
}

static void ScriptAdapter_Zhm3Actor__Changeintobodybag(uint32 Ref, uint32 rBody)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallWord(&Call, 0, (int32)Ref);
    ScriptCallWord(&Call, 1, (int32)rBody);
    ScriptDispatch(&g_aScriptInterfaces[182], &Call);
}

static unsigned char ScriptAdapter_Zhm3Actor__Isbodybag(uint32 Ref, uint32 rBody)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallWord(&Call, 0, (int32)Ref);
    ScriptCallWord(&Call, 1, (int32)rBody);
    ScriptDispatch(&g_aScriptInterfaces[183], &Call);
    return (unsigned char)Call.m_lResult;
}

static unsigned char ScriptAdapter_Zhm3Actor__Maybebodybagged(uint32 Ref, uint32 rBody)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallWord(&Call, 0, (int32)Ref);
    ScriptCallWord(&Call, 1, (int32)rBody);
    ScriptDispatch(&g_aScriptInterfaces[184], &Call);
    return (unsigned char)Call.m_lResult;
}

static void ScriptAdapter_Zhm3Actor__Setmaybebodybagged(uint32 Ref, unsigned char bOnOff)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallWord(&Call, 0, (int32)Ref);
    ScriptCallWord(&Call, 1, (int32)bOnOff);
    ScriptDispatch(&g_aScriptInterfaces[185], &Call);
}

static void ScriptAdapter_Zhm3Actor__Setignorehelprequests(uint32 Ref, unsigned char bOnOff)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallWord(&Call, 0, (int32)Ref);
    ScriptCallWord(&Call, 1, (int32)bOnOff);
    ScriptDispatch(&g_aScriptInterfaces[186], &Call);
}

static void ScriptAdapter_Zhm3Actor__Setissearching(uint32 Ref, unsigned char bOnOff)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallWord(&Call, 0, (int32)Ref);
    ScriptCallWord(&Call, 1, (int32)bOnOff);
    ScriptDispatch(&g_aScriptInterfaces[187], &Call);
}

static void ScriptAdapter_Zhm3Actor__Disabledrag(uint32 Ref, uint32 rBody)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallWord(&Call, 0, (int32)Ref);
    ScriptCallWord(&Call, 1, (int32)rBody);
    ScriptDispatch(&g_aScriptInterfaces[188], &Call);
}

static int ScriptAdapter_Zhm3Actor__Getnumberofavailableragdolls(uint32 Ref)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallWord(&Call, 0, (int32)Ref);
    ScriptDispatch(&g_aScriptInterfaces[189], &Call);
    return (int)Call.m_lResult;
}

static void ScriptAdapter_Zhm3Actor__Setactorspecies(uint32 Ref, int i)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallWord(&Call, 0, (int32)Ref);
    ScriptCallWord(&Call, 1, (int32)i);
    ScriptDispatch(&g_aScriptInterfaces[190], &Call);
}

static void ScriptAdapter_Zhm3Actor__Sendeventtoactorswithinbox(uint32 Ref, ZSC_EVENT rEvent, uint32 rBox)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallWord(&Call, 0, (int32)Ref);
    Call.m_aIntegers[1] = rEvent.zmsg;
    Call.m_apData[1] = rEvent.pData;
    ScriptCallWord(&Call, 2, (int32)rBox);
    ScriptDispatch(&g_aScriptInterfaces[191], &Call);
}

static int ScriptAdapter_Zhm3Actor__Playanimwithcamerabone(uint32 Ref, anim avhIndex)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallWord(&Call, 0, (int32)Ref);
    ScriptCallWord(&Call, 1, (int32)avhIndex);
    ScriptDispatch(&g_aScriptInterfaces[192], &Call);
    return (int)Call.m_lResult;
}

static uint32 ScriptAdapter_Zhm3Actor__Findclosestcharactertype(uint32 Ref, int charMask, const v3 * vDir, float maxDistance)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallWord(&Call, 0, (int32)Ref);
    ScriptCallWord(&Call, 1, (int32)charMask);
    ScriptCallAddress(&Call, 2, vDir);
    Call.m_aFloats[0] = maxDistance;
    ScriptDispatch(&g_aScriptInterfaces[193], &Call);
    return (uint32)Call.m_lResult;
}

static void ScriptAdapter_Zhm3Actor__Disableragdollanddieanim(uint32 Ref)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallWord(&Call, 0, (int32)Ref);
    ScriptDispatch(&g_aScriptInterfaces[194], &Call);
}

static void ScriptAdapter_Zhm3Actor__Dummy(uint32 Ref)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallWord(&Call, 0, (int32)Ref);
    ScriptDispatch(&g_aScriptInterfaces[195], &Call);
}

static void ScriptAdapter_Zhm3Actor__Repairutilbox(uint32 Ref, uint32 rUtilBox)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallWord(&Call, 0, (int32)Ref);
    ScriptCallWord(&Call, 1, (int32)rUtilBox);
    ScriptDispatch(&g_aScriptInterfaces[196], &Call);
}

static void ScriptAdapter_Zhm3Actor__Terminatecurrentlnkaction(uint32 Ref)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallWord(&Call, 0, (int32)Ref);
    ScriptDispatch(&g_aScriptInterfaces[197], &Call);
}

static int ScriptAdapter_Zhm3Actor__Getsecuritydeviceloopingsound(uint32 Ref, uint32 rSecurityDevice)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallWord(&Call, 0, (int32)Ref);
    ScriptCallWord(&Call, 1, (int32)rSecurityDevice);
    ScriptDispatch(&g_aScriptInterfaces[198], &Call);
    return (int)Call.m_lResult;
}

static int ScriptAdapter_Zhm3Actor__Getsecuritydeviceweaponfoundsound(uint32 Ref, uint32 rSecurityDevice)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallWord(&Call, 0, (int32)Ref);
    ScriptCallWord(&Call, 1, (int32)rSecurityDevice);
    ScriptDispatch(&g_aScriptInterfaces[199], &Call);
    return (int)Call.m_lResult;
}

static void ScriptAdapter_Zhm3Actor__Activateragdollnextframe(uint32 Ref)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallWord(&Call, 0, (int32)Ref);
    ScriptDispatch(&g_aScriptInterfaces[200], &Call);
}

static unsigned char ScriptAdapter_Zhm3Actor__Activateragdoll(uint32 Ref)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallWord(&Call, 0, (int32)Ref);
    ScriptDispatch(&g_aScriptInterfaces[201], &Call);
    return (unsigned char)Call.m_lResult;
}

static void ScriptAdapter_Zhm3Actor__Hitragdoll(uint32 Ref, const v3 * position, const v3 * direction, float fForce)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallWord(&Call, 0, (int32)Ref);
    ScriptCallAddress(&Call, 1, position);
    ScriptCallAddress(&Call, 2, direction);
    Call.m_aFloats[0] = fForce;
    ScriptDispatch(&g_aScriptInterfaces[202], &Call);
}

static unsigned char ScriptAdapter_Zhm3Actor__Ishitmanvisible(uint32 Ref)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallWord(&Call, 0, (int32)Ref);
    ScriptDispatch(&g_aScriptInterfaces[203], &Call);
    return (unsigned char)Call.m_lResult;
}

static void ScriptAdapter_Zhm3Actor__Setignoredisguise(uint32 Ref, unsigned char bValue)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallWord(&Call, 0, (int32)Ref);
    ScriptCallWord(&Call, 1, (int32)bValue);
    ScriptDispatch(&g_aScriptInterfaces[204], &Call);
}

static unsigned char ScriptAdapter_Zhm3Actor__Isignoredisguise(uint32 Ref)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallWord(&Call, 0, (int32)Ref);
    ScriptDispatch(&g_aScriptInterfaces[205], &Call);
    return (unsigned char)Call.m_lResult;
}

static unsigned char ScriptAdapter_Zhm3Actor__Canplayanimpf(uint32 Ref, anim avhIndex, int mode)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallWord(&Call, 0, (int32)Ref);
    ScriptCallWord(&Call, 1, (int32)avhIndex);
    ScriptCallWord(&Call, 2, (int32)mode);
    ScriptDispatch(&g_aScriptInterfaces[206], &Call);
    return (unsigned char)Call.m_lResult;
}

static void ScriptAdapter_Zhm3Actor__Setposdiractor(uint32 Ref, v3 * pos, v3 * dir)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallWord(&Call, 0, (int32)Ref);
    ScriptCallAddress(&Call, 1, pos);
    ScriptCallAddress(&Call, 2, dir);
    ScriptDispatch(&g_aScriptInterfaces[207], &Call);
}

static float ScriptAdapter_Zhm3Actor__Calculatestopdistancetoavoidobstacle(uint32 Ref)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallWord(&Call, 0, (int32)Ref);
    ScriptDispatch(&g_aScriptInterfaces[208], &Call);
    return Call.m_fResult;
}

static void ScriptAdapter_Zhm3Actor__Setinterruptable(uint32 Ref, unsigned char v)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallWord(&Call, 0, (int32)Ref);
    ScriptCallWord(&Call, 1, (int32)v);
    ScriptDispatch(&g_aScriptInterfaces[209], &Call);
}

static void ScriptAdapter_Zhm3Actor__Positionlock(uint32 Ref)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallWord(&Call, 0, (int32)Ref);
    ScriptDispatch(&g_aScriptInterfaces[210], &Call);
}

static void ScriptAdapter_Zhm3Actor__Positionunlock(uint32 Ref)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallWord(&Call, 0, (int32)Ref);
    ScriptDispatch(&g_aScriptInterfaces[211], &Call);
}

static unsigned char ScriptAdapter_Zhm3Actor__Isanimubanim(uint32 Ref, anim AnimvhIndex)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallWord(&Call, 0, (int32)Ref);
    ScriptCallWord(&Call, 1, (int32)AnimvhIndex);
    ScriptDispatch(&g_aScriptInterfaces[212], &Call);
    return (unsigned char)Call.m_lResult;
}

static float ScriptAdapter_Zhm3Actor__Getangletoactor2(uint32 Ref, uint32 rActor1, uint32 rActor2)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallWord(&Call, 0, (int32)Ref);
    ScriptCallWord(&Call, 1, (int32)rActor1);
    ScriptCallWord(&Call, 2, (int32)rActor2);
    ScriptDispatch(&g_aScriptInterfaces[213], &Call);
    return Call.m_fResult;
}

static void ScriptAdapter_Zhm3Actor__Addmouthemitter(uint32 Ref, uint32 rEmitter)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallWord(&Call, 0, (int32)Ref);
    ScriptCallWord(&Call, 1, (int32)rEmitter);
    ScriptDispatch(&g_aScriptInterfaces[214], &Call);
}

static void ScriptAdapter_Zhm3Actor__Removemouthemitter(uint32 Ref, uint32 rEmitter)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallWord(&Call, 0, (int32)Ref);
    ScriptCallWord(&Call, 1, (int32)rEmitter);
    ScriptDispatch(&g_aScriptInterfaces[215], &Call);
}

static void ScriptAdapter_Zhm3Actor__Onpickupitem(uint32 Ref, uint32 rItem)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallWord(&Call, 0, (int32)Ref);
    ScriptCallWord(&Call, 1, (int32)rItem);
    ScriptDispatch(&g_aScriptInterfaces[216], &Call);
}

static unsigned char ScriptAdapter_Zhm3Actor__Isenteringorleavingelevator(uint32 Ref)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallWord(&Call, 0, (int32)Ref);
    ScriptDispatch(&g_aScriptInterfaces[217], &Call);
    return (unsigned char)Call.m_lResult;
}

static unsigned char ScriptAdapter_Zhm3Actor__Isinorusingelevator(uint32 Ref)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallWord(&Call, 0, (int32)Ref);
    ScriptDispatch(&g_aScriptInterfaces[218], &Call);
    return (unsigned char)Call.m_lResult;
}

static unsigned char ScriptAdapter_Zhm3Actor__Isinoutsidelocation(uint32 Ref)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallWord(&Call, 0, (int32)Ref);
    ScriptDispatch(&g_aScriptInterfaces[219], &Call);
    return (unsigned char)Call.m_lResult;
}

static uint32 ScriptAdapter_Zhm3Actor__Isinelevator(uint32 Ref)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallWord(&Call, 0, (int32)Ref);
    ScriptDispatch(&g_aScriptInterfaces[220], &Call);
    return (uint32)Call.m_lResult;
}

static uint32 ScriptAdapter_Zhm3Actor__Getelevatorhatchgeom(uint32 Ref)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallWord(&Call, 0, (int32)Ref);
    ScriptDispatch(&g_aScriptInterfaces[221], &Call);
    return (uint32)Call.m_lResult;
}

static void ScriptAdapter_Zhm3Actor__Broadcasttoothersinelevator(uint32 Ref, uint32 rElevator, ZSC_EVENT r)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallWord(&Call, 0, (int32)Ref);
    ScriptCallWord(&Call, 1, (int32)rElevator);
    Call.m_aIntegers[2] = r.zmsg;
    Call.m_apData[2] = r.pData;
    ScriptDispatch(&g_aScriptInterfaces[222], &Call);
}

static unsigned char ScriptAdapter_Zhm3Actor__Isaccidentkilled(uint32 Ref)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallWord(&Call, 0, (int32)Ref);
    ScriptDispatch(&g_aScriptInterfaces[223], &Call);
    return (unsigned char)Call.m_lResult;
}

static unsigned char ScriptAdapter_Zhm3Actor__Ispointinsideelevatorarea(uint32 Ref, const v3 * vPos)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallWord(&Call, 0, (int32)Ref);
    ScriptCallAddress(&Call, 1, vPos);
    ScriptDispatch(&g_aScriptInterfaces[224], &Call);
    return (unsigned char)Call.m_lResult;
}

static void ScriptAdapter_Zhm3Actor__Setsuspectedsuit(uint32 Ref, uint32 rSuit)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallWord(&Call, 0, (int32)Ref);
    ScriptCallWord(&Call, 1, (int32)rSuit);
    ScriptDispatch(&g_aScriptInterfaces[225], &Call);
}

static unsigned char ScriptAdapter_Zhm3Actor__Ishitmanhidingbehindnextdoor(uint32 Ref, uint32 * rDoor, v3 * vDoorCorner)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallWord(&Call, 0, (int32)Ref);
    ScriptCallAddress(&Call, 1, rDoor);
    ScriptCallAddress(&Call, 2, vDoorCorner);
    ScriptDispatch(&g_aScriptInterfaces[226], &Call);
    return (unsigned char)Call.m_lResult;
}

static void ScriptAdapter_Zhm3Actor__Idlelookat(uint32 Ref, uint32 rLookAt)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallWord(&Call, 0, (int32)Ref);
    ScriptCallWord(&Call, 1, (int32)rLookAt);
    ScriptDispatch(&g_aScriptInterfaces[227], &Call);
}

static void ScriptAdapter_Zhm3Actor__Setdisableragdollforshots(uint32 Ref, unsigned char bDisable)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallWord(&Call, 0, (int32)Ref);
    ScriptCallWord(&Call, 1, (int32)bDisable);
    ScriptDispatch(&g_aScriptInterfaces[228], &Call);
}

static void ScriptAdapter_Zactor__Setscriptpaused(uint32 Ref, unsigned char b)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallWord(&Call, 0, (int32)Ref);
    ScriptCallWord(&Call, 1, (int32)b);
    ScriptDispatch(&g_aScriptInterfaces[229], &Call);
}

static void ScriptAdapter_Zactor__Setmoveset(uint32 Ref, eMoveSet number, int moveState)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallWord(&Call, 0, (int32)Ref);
    ScriptCallWord(&Call, 1, (int32)number);
    ScriptCallWord(&Call, 2, (int32)moveState);
    ScriptDispatch(&g_aScriptInterfaces[230], &Call);
}

static void ScriptAdapter_Zactor__Stopmovementatdistance(uint32 Ref, float fDist)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallWord(&Call, 0, (int32)Ref);
    Call.m_aFloats[0] = fDist;
    ScriptDispatch(&g_aScriptInterfaces[231], &Call);
}

static void ScriptAdapter_Zactor__Setmovespeedmultiplier(uint32 Ref, float speed)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallWord(&Call, 0, (int32)Ref);
    Call.m_aFloats[0] = speed;
    ScriptDispatch(&g_aScriptInterfaces[232], &Call);
}

static float ScriptAdapter_Zactor__Getactorspeed(uint32 Ref, uint32 rActor)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallWord(&Call, 0, (int32)Ref);
    ScriptCallWord(&Call, 1, (int32)rActor);
    ScriptDispatch(&g_aScriptInterfaces[233], &Call);
    return Call.m_fResult;
}

static void ScriptAdapter_Zactor__Dontstop(uint32 Ref, unsigned char b)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallWord(&Call, 0, (int32)Ref);
    ScriptCallWord(&Call, 1, (int32)b);
    ScriptDispatch(&g_aScriptInterfaces[234], &Call);
}

static int ScriptAdapter_Zactor__Movetoposq(uint32 Ref, const v3 * pos, float speed, eMoveSet moveSetID, int moveState)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallWord(&Call, 0, (int32)Ref);
    ScriptCallAddress(&Call, 1, pos);
    Call.m_aFloats[0] = speed;
    ScriptCallWord(&Call, 2, (int32)moveSetID);
    ScriptCallWord(&Call, 3, (int32)moveState);
    ScriptDispatch(&g_aScriptInterfaces[235], &Call);
    return (int)Call.m_lResult;
}

static int ScriptAdapter_Zactor__Movetolocationq(uint32 Ref, uint32 refLocation, float speed, eMoveSet moveSetID, int moveState)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallWord(&Call, 0, (int32)Ref);
    ScriptCallWord(&Call, 1, (int32)refLocation);
    Call.m_aFloats[0] = speed;
    ScriptCallWord(&Call, 2, (int32)moveSetID);
    ScriptCallWord(&Call, 3, (int32)moveState);
    ScriptDispatch(&g_aScriptInterfaces[236], &Call);
    return (int)Call.m_lResult;
}

static void ScriptAdapter_Zactor__Stoppath(uint32 Ref)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallWord(&Call, 0, (int32)Ref);
    ScriptDispatch(&g_aScriptInterfaces[237], &Call);
}

static void ScriptAdapter_Zactor__Setstopdistance(uint32 Ref, float d)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallWord(&Call, 0, (int32)Ref);
    Call.m_aFloats[0] = d;
    ScriptDispatch(&g_aScriptInterfaces[238], &Call);
}

static void ScriptAdapter_Zactor__Setpathnotify(uint32 Ref, float d)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallWord(&Call, 0, (int32)Ref);
    Call.m_aFloats[0] = d;
    ScriptDispatch(&g_aScriptInterfaces[239], &Call);
}

static void ScriptAdapter_Zactor__Setupdateposition(uint32 Ref, unsigned char b)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallWord(&Call, 0, (int32)Ref);
    ScriptCallWord(&Call, 1, (int32)b);
    ScriptDispatch(&g_aScriptInterfaces[240], &Call);
}

static void ScriptAdapter_Zactor__Lockmovement(uint32 Ref)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallWord(&Call, 0, (int32)Ref);
    ScriptDispatch(&g_aScriptInterfaces[241], &Call);
}

static void ScriptAdapter_Zactor__Unlockmovement(uint32 Ref)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallWord(&Call, 0, (int32)Ref);
    ScriptDispatch(&g_aScriptInterfaces[242], &Call);
}

static void ScriptAdapter_Zactor__Clearreservation(uint32 Ref)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallWord(&Call, 0, (int32)Ref);
    ScriptDispatch(&g_aScriptInterfaces[243], &Call);
}

static void ScriptAdapter_Zactor__Ignorereservations(uint32 Ref)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallWord(&Call, 0, (int32)Ref);
    ScriptDispatch(&g_aScriptInterfaces[244], &Call);
}

static void ScriptAdapter_Zactor__Usereservations(uint32 Ref)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallWord(&Call, 0, (int32)Ref);
    ScriptDispatch(&g_aScriptInterfaces[245], &Call);
}

static unsigned char ScriptAdapter_Zactor__Isragdollactive(uint32 Ref, uint32 rActor)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallWord(&Call, 0, (int32)Ref);
    ScriptCallWord(&Call, 1, (int32)rActor);
    ScriptDispatch(&g_aScriptInterfaces[246], &Call);
    return (unsigned char)Call.m_lResult;
}

static unsigned char ScriptAdapter_Zactor__Isdead(uint32 Ref)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallWord(&Call, 0, (int32)Ref);
    ScriptDispatch(&g_aScriptInterfaces[247], &Call);
    return (unsigned char)Call.m_lResult;
}

static unsigned char ScriptAdapter_Zactor__Isunconscious(uint32 Ref)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallWord(&Call, 0, (int32)Ref);
    ScriptDispatch(&g_aScriptInterfaces[248], &Call);
    return (unsigned char)Call.m_lResult;
}

static unsigned char ScriptAdapter_Zactor__Isawake(uint32 Ref)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallWord(&Call, 0, (int32)Ref);
    ScriptDispatch(&g_aScriptInterfaces[249], &Call);
    return (unsigned char)Call.m_lResult;
}

static int ScriptAdapter_Zactor__Getactorstate(uint32 Ref)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallWord(&Call, 0, (int32)Ref);
    ScriptDispatch(&g_aScriptInterfaces[250], &Call);
    return (int)Call.m_lResult;
}

static void ScriptAdapter_Zactor__Setawake(uint32 Ref)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallWord(&Call, 0, (int32)Ref);
    ScriptDispatch(&g_aScriptInterfaces[251], &Call);
}

static void ScriptAdapter_Zactor__Setunconscious(uint32 Ref)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallWord(&Call, 0, (int32)Ref);
    ScriptDispatch(&g_aScriptInterfaces[252], &Call);
}

static void ScriptAdapter_Zactor__Setsleeping(uint32 Ref)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallWord(&Call, 0, (int32)Ref);
    ScriptDispatch(&g_aScriptInterfaces[253], &Call);
}

static void ScriptAdapter_Zactor__Setdead(uint32 Ref)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallWord(&Call, 0, (int32)Ref);
    ScriptDispatch(&g_aScriptInterfaces[254], &Call);
}

static void ScriptAdapter_Zactor__Lookat(uint32 Ref, uint32 refObject)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallWord(&Call, 0, (int32)Ref);
    ScriptCallWord(&Call, 1, (int32)refObject);
    ScriptDispatch(&g_aScriptInterfaces[255], &Call);
}

static uint32 ScriptAdapter_Zactor__Getlookat(uint32 Ref)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallWord(&Call, 0, (int32)Ref);
    ScriptDispatch(&g_aScriptInterfaces[256], &Call);
    return (uint32)Call.m_lResult;
}

static void ScriptAdapter_Zactor__Enablelookat(uint32 Ref, unsigned char bValue)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallWord(&Call, 0, (int32)Ref);
    ScriptCallWord(&Call, 1, (int32)bValue);
    ScriptDispatch(&g_aScriptInterfaces[257], &Call);
}

static unsigned char ScriptAdapter_Zactor__Islookatenabled(uint32 Ref)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallWord(&Call, 0, (int32)Ref);
    ScriptDispatch(&g_aScriptInterfaces[258], &Call);
    return (unsigned char)Call.m_lResult;
}

static void ScriptAdapter_Zactor__Setactorposdir(uint32 Ref, const v3 * pos, const v3 * dir)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallWord(&Call, 0, (int32)Ref);
    ScriptCallAddress(&Call, 1, pos);
    ScriptCallAddress(&Call, 2, dir);
    ScriptDispatch(&g_aScriptInterfaces[259], &Call);
}

static void ScriptAdapter_Zactor__Copytoref(uint32 Ref, uint32 rTarget)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallWord(&Call, 0, (int32)Ref);
    ScriptCallWord(&Call, 1, (int32)rTarget);
    ScriptDispatch(&g_aScriptInterfaces[260], &Call);
}

static void ScriptAdapter_Zactor__Setvisfov(uint32 Ref, float fFOV)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallWord(&Call, 0, (int32)Ref);
    Call.m_aFloats[0] = fFOV;
    ScriptDispatch(&g_aScriptInterfaces[261], &Call);
}

static unsigned char ScriptAdapter_Zactor__Isonstairs(uint32 Ref)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallWord(&Call, 0, (int32)Ref);
    ScriptDispatch(&g_aScriptInterfaces[262], &Call);
    return (unsigned char)Call.m_lResult;
}

static void ScriptAdapter_Zactor__Setshootintoground(uint32 Ref, unsigned char bOnOff)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallWord(&Call, 0, (int32)Ref);
    ScriptCallWord(&Call, 1, (int32)bOnOff);
    ScriptDispatch(&g_aScriptInterfaces[263], &Call);
}

static void ScriptAdapter_Zactor__Setshootintogroundinfullbody(uint32 Ref, unsigned char bOnOff)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallWord(&Call, 0, (int32)Ref);
    ScriptCallWord(&Call, 1, (int32)bOnOff);
    ScriptDispatch(&g_aScriptInterfaces[264], &Call);
}

static float ScriptAdapter_Zactor__Getboidspeed(uint32 Ref)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallWord(&Call, 0, (int32)Ref);
    ScriptDispatch(&g_aScriptInterfaces[265], &Call);
    return Call.m_fResult;
}

static void ScriptAdapter_Zactor__Inactivateboid(uint32 Ref)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallWord(&Call, 0, (int32)Ref);
    ScriptDispatch(&g_aScriptInterfaces[266], &Call);
}

static void ScriptAdapter_Zactor__Placeactorinmovinggroup(uint32 Ref, uint32 rGroup, uint32 rPosGeom)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallWord(&Call, 0, (int32)Ref);
    ScriptCallWord(&Call, 1, (int32)rGroup);
    ScriptCallWord(&Call, 2, (int32)rPosGeom);
    ScriptDispatch(&g_aScriptInterfaces[267], &Call);
}

static void ScriptAdapter_Zactor__Removeactorfrommovinggroup(uint32 Ref, uint32 rGroup)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallWord(&Call, 0, (int32)Ref);
    ScriptCallWord(&Call, 1, (int32)rGroup);
    ScriptDispatch(&g_aScriptInterfaces[268], &Call);
}

static int ScriptAdapter_Zactor__Getnumoftransitions(uint32 Ref, eMoveSet iSetNr)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallWord(&Call, 0, (int32)Ref);
    ScriptCallWord(&Call, 1, (int32)iSetNr);
    ScriptDispatch(&g_aScriptInterfaces[269], &Call);
    return (int)Call.m_lResult;
}

static void ScriptAdapter_Zactor__Setnumoftransitions(uint32 Ref, eMoveSet iSetNr, int nNum)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallWord(&Call, 0, (int32)Ref);
    ScriptCallWord(&Call, 1, (int32)iSetNr);
    ScriptCallWord(&Call, 2, (int32)nNum);
    ScriptDispatch(&g_aScriptInterfaces[270], &Call);
}

static void ScriptAdapter_Zactor__Setfootwearmaterial(uint32 Ref, int material)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallWord(&Call, 0, (int32)Ref);
    ScriptCallWord(&Call, 1, (int32)material);
    ScriptDispatch(&g_aScriptInterfaces[271], &Call);
}

static void ScriptAdapter_Zactor__Setmovepoolweight(uint32 Ref, float fWeight)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallWord(&Call, 0, (int32)Ref);
    Call.m_aFloats[0] = fWeight;
    ScriptDispatch(&g_aScriptInterfaces[272], &Call);
}

static void ScriptAdapter_Zactor__Sethandtarget(uint32 Ref, int iHand, uint32 rTarget, float weight)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallWord(&Call, 0, (int32)Ref);
    ScriptCallWord(&Call, 1, (int32)iHand);
    ScriptCallWord(&Call, 2, (int32)rTarget);
    Call.m_aFloats[0] = weight;
    ScriptDispatch(&g_aScriptInterfaces[273], &Call);
}

static int ScriptAdapter_Zactor__Getvariant(uint32 Ref)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallWord(&Call, 0, (int32)Ref);
    ScriptDispatch(&g_aScriptInterfaces[274], &Call);
    return (int)Call.m_lResult;
}

static void ScriptAdapter_Zactor__Setvariant(uint32 Ref, int iID)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallWord(&Call, 0, (int32)Ref);
    ScriptCallWord(&Call, 1, (int32)iID);
    ScriptDispatch(&g_aScriptInterfaces[275], &Call);
}

static void ScriptAdapter_Zactor__Addtoforcedrawoffscreenlist(uint32 Ref)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallWord(&Call, 0, (int32)Ref);
    ScriptDispatch(&g_aScriptInterfaces[276], &Call);
}

static void ScriptAdapter_Zactor__Removefromforcedrawoffscreenlist(uint32 Ref)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallWord(&Call, 0, (int32)Ref);
    ScriptDispatch(&g_aScriptInterfaces[277], &Call);
}

static void ScriptAdapter_Zactor__Turnactor(uint32 Ref, float degrees)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallWord(&Call, 0, (int32)Ref);
    Call.m_aFloats[0] = degrees;
    ScriptDispatch(&g_aScriptInterfaces[278], &Call);
}

static void ScriptAdapter_Zactor__Setcanopendoors(uint32 Ref, unsigned char value)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallWord(&Call, 0, (int32)Ref);
    ScriptCallWord(&Call, 1, (int32)value);
    ScriptDispatch(&g_aScriptInterfaces[279], &Call);
}

static void ScriptAdapter_Hm3Gui__Displayinfo(const char * text)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallAddress(&Call, 0, text);
    ScriptDispatch(&g_aScriptInterfaces[280], &Call);
}

static void ScriptAdapter_Hm3Gui__Displaypipinfo(const char * text)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallAddress(&Call, 0, text);
    ScriptDispatch(&g_aScriptInterfaces[281], &Call);
}

static void ScriptAdapter_Hm3Gui__Displaywarning(const char * text)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallAddress(&Call, 0, text);
    ScriptDispatch(&g_aScriptInterfaces[282], &Call);
}

static void ScriptAdapter_Hm3Gui__Displaypipwarning(const char * text)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallAddress(&Call, 0, text);
    ScriptDispatch(&g_aScriptInterfaces[283], &Call);
}

static void ScriptAdapter_Hm3Gui__Displayhint(const char * text)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallAddress(&Call, 0, text);
    ScriptDispatch(&g_aScriptInterfaces[284], &Call);
}

static void ScriptAdapter_Hm3Gui__Displaysubtitle(const char * text)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallAddress(&Call, 0, text);
    ScriptDispatch(&g_aScriptInterfaces[285], &Call);
}

static void ScriptAdapter_Hm3Gui__Displaysubtitletimed(const char * text, float fTime)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallAddress(&Call, 0, text);
    Call.m_aFloats[0] = fTime;
    ScriptDispatch(&g_aScriptInterfaces[286], &Call);
}

static void ScriptAdapter_Silevelcontrol__Missioncompleted(void)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptDispatch(&g_aScriptInterfaces[287], &Call);
}

static void ScriptAdapter_Silevelcontrol__Missionfailed(const char * pText)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallAddress(&Call, 0, pText);
    ScriptDispatch(&g_aScriptInterfaces[288], &Call);
}

static void ScriptAdapter_Silevelcontrol__Characterkilled(uint32 rActor)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallWord(&Call, 0, (int32)rActor);
    ScriptDispatch(&g_aScriptInterfaces[289], &Call);
}

static void ScriptAdapter_Silevelcontrol__Characterharmed(uint32 rActor)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallWord(&Call, 0, (int32)rActor);
    ScriptDispatch(&g_aScriptInterfaces[290], &Call);
}

static void ScriptAdapter_Silevelcontrol__Completeobjective(int id)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallWord(&Call, 0, (int32)id);
    ScriptDispatch(&g_aScriptInterfaces[291], &Call);
}

static void ScriptAdapter_Silevelcontrol__Completeobjectivenotickoffmark(int id)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallWord(&Call, 0, (int32)id);
    ScriptDispatch(&g_aScriptInterfaces[292], &Call);
}

static void ScriptAdapter_Silevelcontrol__Uncompleteobjective(int id)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallWord(&Call, 0, (int32)id);
    ScriptDispatch(&g_aScriptInterfaces[293], &Call);
}

static void ScriptAdapter_Silevelcontrol__Hideobjective(int id)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallWord(&Call, 0, (int32)id);
    ScriptDispatch(&g_aScriptInterfaces[294], &Call);
}

static void ScriptAdapter_Silevelcontrol__Unhideobjective(int id)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallWord(&Call, 0, (int32)id);
    ScriptDispatch(&g_aScriptInterfaces[295], &Call);
}

static unsigned char ScriptAdapter_Silevelcontrol__Isobjectivecompleted(int id)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallWord(&Call, 0, (int32)id);
    ScriptDispatch(&g_aScriptInterfaces[296], &Call);
    return (unsigned char)Call.m_lResult;
}

static void ScriptAdapter_Silevelcontrol__Changeobjectivetext(int id, const char * pText)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallWord(&Call, 0, (int32)id);
    ScriptCallAddress(&Call, 1, pText);
    ScriptDispatch(&g_aScriptInterfaces[297], &Call);
}

static void ScriptAdapter_Silevelcontrol__Clearchangedobjectivetext(int id)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallWord(&Call, 0, (int32)id);
    ScriptDispatch(&g_aScriptInterfaces[298], &Call);
}

static void ScriptAdapter_Silevelcontrol__Changeobjectivepath(int id, const char * pText)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallWord(&Call, 0, (int32)id);
    ScriptCallAddress(&Call, 1, pText);
    ScriptDispatch(&g_aScriptInterfaces[299], &Call);
}

static void ScriptAdapter_Silevelcontrol__Clearchangedobjectivepath(int id)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallWord(&Call, 0, (int32)id);
    ScriptDispatch(&g_aScriptInterfaces[300], &Call);
}

static uint32 ScriptAdapter_Silevelcontrol__Getlevelcontrol(void)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptDispatch(&g_aScriptInterfaces[301], &Call);
    return (uint32)Call.m_lResult;
}

static uint32 ScriptAdapter_Silevelcontrol__Gethitman(void)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptDispatch(&g_aScriptInterfaces[302], &Call);
    return (uint32)Call.m_lResult;
}

static unsigned char ScriptAdapter_Silevelcontrol__Ishitmanrecognizable(void)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptDispatch(&g_aScriptInterfaces[303], &Call);
    return (unsigned char)Call.m_lResult;
}

static void ScriptAdapter_Silevelcontrol__Killhitman(void)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptDispatch(&g_aScriptInterfaces[304], &Call);
}

static int ScriptAdapter_Silevelcontrol__Getnotoriety(void)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptDispatch(&g_aScriptInterfaces[305], &Call);
    return (int)Call.m_lResult;
}

static uint32 ScriptAdapter_Silevelcontrol__Getcoverlist(void)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptDispatch(&g_aScriptInterfaces[306], &Call);
    return (uint32)Call.m_lResult;
}

static void ScriptAdapter_Silevelcontrol__Start_Actorinvestigatehitman(uint32 rActor)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallWord(&Call, 0, (int32)rActor);
    ScriptDispatch(&g_aScriptInterfaces[307], &Call);
}

static void ScriptAdapter_Silevelcontrol__End_Actorinvestigatehitman(uint32 rActor)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallWord(&Call, 0, (int32)rActor);
    ScriptDispatch(&g_aScriptInterfaces[308], &Call);
}

static void ScriptAdapter_Silevelcontrol__Getdifficultysettings(sDifficultySettings *pResult)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallAddress(&Call, 0, pResult);
    ScriptDispatch(&g_aScriptInterfaces[309], &Call);
}

static int ScriptAdapter_Silevelcontrol__Getdifficulty(void)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptDispatch(&g_aScriptInterfaces[310], &Call);
    return (int)Call.m_lResult;
}

static unsigned char ScriptAdapter_Silevelcontrol__Ishitmantrespassing(void)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptDispatch(&g_aScriptInterfaces[311], &Call);
    return (unsigned char)Call.m_lResult;
}

static unsigned char ScriptAdapter_Silevelcontrol__Ishitmaninoutsidelocation(void)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptDispatch(&g_aScriptInterfaces[312], &Call);
    return (unsigned char)Call.m_lResult;
}

static unsigned char ScriptAdapter_Silevelcontrol__Iscontainerallowedhere(uint32 rItem)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallWord(&Call, 0, (int32)rItem);
    ScriptDispatch(&g_aScriptInterfaces[313], &Call);
    return (unsigned char)Call.m_lResult;
}

static uint32 ScriptAdapter_Silevelcontrol__Gethumanshieldtarget(void)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptDispatch(&g_aScriptInterfaces[314], &Call);
    return (uint32)Call.m_lResult;
}

static uint32 ScriptAdapter_Silevelcontrol__Gethitmanhidecloset(void)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptDispatch(&g_aScriptInterfaces[315], &Call);
    return (uint32)Call.m_lResult;
}

static uint32 ScriptAdapter_Silevelcontrol__Getcurrentvictim(void)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptDispatch(&g_aScriptInterfaces[316], &Call);
    return (uint32)Call.m_lResult;
}

static unsigned char ScriptAdapter_Silevelcontrol__Ishitmanincloset(uint32 rCloset)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallWord(&Call, 0, (int32)rCloset);
    ScriptDispatch(&g_aScriptInterfaces[317], &Call);
    return (unsigned char)Call.m_lResult;
}

static void ScriptAdapter_Silevelcontrol__Killhitmanincloset(void)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptDispatch(&g_aScriptInterfaces[318], &Call);
}

static uint32 ScriptAdapter_Silevelcontrol__Getdoorpickedbyhm(void)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptDispatch(&g_aScriptInterfaces[319], &Call);
    return (uint32)Call.m_lResult;
}

static unsigned char ScriptAdapter_Silevelcontrol__Ishitmanlockpicking(void)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptDispatch(&g_aScriptInterfaces[320], &Call);
    return (unsigned char)Call.m_lResult;
}

static unsigned char ScriptAdapter_Silevelcontrol__Ishitmanloookingthroughkeyhole(void)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptDispatch(&g_aScriptInterfaces[321], &Call);
    return (unsigned char)Call.m_lResult;
}

static unsigned char ScriptAdapter_Silevelcontrol__Ishitmanthrowingstuff(void)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptDispatch(&g_aScriptInterfaces[322], &Call);
    return (unsigned char)Call.m_lResult;
}

static void ScriptAdapter_Silevelcontrol__Subscribehitmanchangeclothes(uint32 rSubscriber)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallWord(&Call, 0, (int32)rSubscriber);
    ScriptDispatch(&g_aScriptInterfaces[323], &Call);
}

static uint32 ScriptAdapter_Silevelcontrol__Getcurrenthitmansuit(void)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptDispatch(&g_aScriptInterfaces[324], &Call);
    return (uint32)Call.m_lResult;
}

static unsigned char ScriptAdapter_Silevelcontrol__Ishitmanwearinghitmansuit(void)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptDispatch(&g_aScriptInterfaces[325], &Call);
    return (unsigned char)Call.m_lResult;
}

static uint32 ScriptAdapter_Silevelcontrol__Getcurrenthitmanlefthanditem(void)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptDispatch(&g_aScriptInterfaces[326], &Call);
    return (uint32)Call.m_lResult;
}

static uint32 ScriptAdapter_Silevelcontrol__Getcurrenthitmanweapontemplate(void)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptDispatch(&g_aScriptInterfaces[327], &Call);
    return (uint32)Call.m_lResult;
}

static uint32 ScriptAdapter_Silevelcontrol__Getactorfriskinghm(void)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptDispatch(&g_aScriptInterfaces[328], &Call);
    return (uint32)Call.m_lResult;
}

static void ScriptAdapter_Silevelcontrol__Setactorfriskinghm(uint32 rActor)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallWord(&Call, 0, (int32)rActor);
    ScriptDispatch(&g_aScriptInterfaces[329], &Call);
}

static eFriskOp ScriptAdapter_Silevelcontrol__Getfriskoperation(void)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptDispatch(&g_aScriptInterfaces[330], &Call);
    return (eFriskOp)Call.m_lResult;
}

static void ScriptAdapter_Silevelcontrol__Setfriskoperation(eFriskOp fOp)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallWord(&Call, 0, (int32)fOp);
    ScriptDispatch(&g_aScriptInterfaces[331], &Call);
}

static int ScriptAdapter_Silevelcontrol__Getcurrentzone(void)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptDispatch(&g_aScriptInterfaces[332], &Call);
    return (int)Call.m_lResult;
}

static int ScriptAdapter_Silevelcontrol__Starteventcamera(uint32 rTarget, eEventCameraType type, uint32 rExtraGeom, eEventCameraPosition ePosition)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallWord(&Call, 0, (int32)rTarget);
    ScriptCallWord(&Call, 1, (int32)type);
    ScriptCallWord(&Call, 2, (int32)rExtraGeom);
    ScriptCallWord(&Call, 3, (int32)ePosition);
    ScriptDispatch(&g_aScriptInterfaces[333], &Call);
    return (int)Call.m_lResult;
}

static int ScriptAdapter_Silevelcontrol__Starteventcameralookatgeom(uint32 rTarget, uint32 rPos, eEventCameraPosition ePosition)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallWord(&Call, 0, (int32)rTarget);
    ScriptCallWord(&Call, 1, (int32)rPos);
    ScriptCallWord(&Call, 2, (int32)ePosition);
    ScriptDispatch(&g_aScriptInterfaces[334], &Call);
    return (int)Call.m_lResult;
}

static int ScriptAdapter_Silevelcontrol__Starteventcamerawithcameraboneanim(uint32 rTarget, int PlayAnimId, int iPosition)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallWord(&Call, 0, (int32)rTarget);
    ScriptCallWord(&Call, 1, (int32)PlayAnimId);
    ScriptCallWord(&Call, 2, (int32)iPosition);
    ScriptDispatch(&g_aScriptInterfaces[335], &Call);
    return (int)Call.m_lResult;
}

static void ScriptAdapter_Silevelcontrol__Endeventcamera(int id)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallWord(&Call, 0, (int32)id);
    ScriptDispatch(&g_aScriptInterfaces[336], &Call);
}

static uint32 ScriptAdapter_Silevelcontrol__Getguardsfriskbox(uint32 rActor)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallWord(&Call, 0, (int32)rActor);
    ScriptDispatch(&g_aScriptInterfaces[337], &Call);
    return (uint32)Call.m_lResult;
}

static unsigned char ScriptAdapter_Silevelcontrol__Hashmweaponinhand(void)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptDispatch(&g_aScriptInterfaces[338], &Call);
    return (unsigned char)Call.m_lResult;
}

static void ScriptAdapter_Silevelcontrol__Incfriskfails(void)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptDispatch(&g_aScriptInterfaces[339], &Call);
}

static void ScriptAdapter_Silevelcontrol__Incheadshots(void)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptDispatch(&g_aScriptInterfaces[340], &Call);
}

static void ScriptAdapter_Silevelcontrol__Inctargetspoisoned(void)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptDispatch(&g_aScriptInterfaces[341], &Call);
}

static void ScriptAdapter_Silevelcontrol__Incsedates(void)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptDispatch(&g_aScriptInterfaces[342], &Call);
}

static void ScriptAdapter_Silevelcontrol__Incimpersonations(void)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptDispatch(&g_aScriptInterfaces[343], &Call);
}

static void ScriptAdapter_Silevelcontrol__Incpusheddeath(void)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptDispatch(&g_aScriptInterfaces[344], &Call);
}

static void ScriptAdapter_Silevelcontrol__Inctargetssniped(void)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptDispatch(&g_aScriptInterfaces[345], &Call);
}

static void ScriptAdapter_Silevelcontrol__Incbodiesfound(uint32 rActor)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallWord(&Call, 0, (int32)rActor);
    ScriptDispatch(&g_aScriptInterfaces[346], &Call);
}

static void ScriptAdapter_Silevelcontrol__Incsedatedbodiesfound(void)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptDispatch(&g_aScriptInterfaces[347], &Call);
}

static void ScriptAdapter_Silevelcontrol__Incbloodtrailsfound(void)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptDispatch(&g_aScriptInterfaces[348], &Call);
}

static void ScriptAdapter_Silevelcontrol__Incclosecombatkill(void)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptDispatch(&g_aScriptInterfaces[349], &Call);
}

static void ScriptAdapter_Silevelcontrol__Incaccidentkill(uint32 rActor)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallWord(&Call, 0, (int32)rActor);
    ScriptDispatch(&g_aScriptInterfaces[350], &Call);
}

static void ScriptAdapter_Silevelcontrol__Incaccidentkillignoredamage(uint32 rActor)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallWord(&Call, 0, (int32)rActor);
    ScriptDispatch(&g_aScriptInterfaces[351], &Call);
}

static void ScriptAdapter_Silevelcontrol__Setchangeclothesallowed(unsigned char bValue)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallWord(&Call, 0, (int32)bValue);
    ScriptDispatch(&g_aScriptInterfaces[352], &Call);
}

static void ScriptAdapter_Silevelcontrol__Caughtontape(void)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptDispatch(&g_aScriptInterfaces[353], &Call);
}

static void ScriptAdapter_Silevelcontrol__Tapestolen(void)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptDispatch(&g_aScriptInterfaces[354], &Call);
}

static void ScriptAdapter_Silevelcontrol__Weaponused(uint32 rWeapon, uint32 rVictim)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallWord(&Call, 0, (int32)rWeapon);
    ScriptCallWord(&Call, 1, (int32)rVictim);
    ScriptDispatch(&g_aScriptInterfaces[355], &Call);
}

static void ScriptAdapter_Silevelcontrol__Settargetnum(uint32 rTarget, int iTargetNum)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallWord(&Call, 0, (int32)rTarget);
    ScriptCallWord(&Call, 1, (int32)iTargetNum);
    ScriptDispatch(&g_aScriptInterfaces[356], &Call);
}

static uint32 ScriptAdapter_Silevelcontrol__Gethminventoryitem(const char * sTemplateName)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallAddress(&Call, 0, sTemplateName);
    ScriptDispatch(&g_aScriptInterfaces[357], &Call);
    return (uint32)Call.m_lResult;
}

static unsigned char ScriptAdapter_Silevelcontrol__Isitemtemplateinhminventory(uint32 itemTemplate)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallWord(&Call, 0, (int32)itemTemplate);
    ScriptDispatch(&g_aScriptInterfaces[358], &Call);
    return (unsigned char)Call.m_lResult;
}

static unsigned char ScriptAdapter_Silevelcontrol__Isiteminhminventory(uint32 item)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallWord(&Call, 0, (int32)item);
    ScriptDispatch(&g_aScriptInterfaces[359], &Call);
    return (unsigned char)Call.m_lResult;
}

static void ScriptAdapter_Silevelcontrol__Copyhmtoref(uint32 rPos)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallWord(&Call, 0, (int32)rPos);
    ScriptDispatch(&g_aScriptInterfaces[360], &Call);
}

static void ScriptAdapter_Silevelcontrol__Audioaddpauseobject(uint32 rSource)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallWord(&Call, 0, (int32)rSource);
    ScriptDispatch(&g_aScriptInterfaces[361], &Call);
}

static int ScriptAdapter_Silevelcontrol__Starteventmusic(int SoundDefEntry)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallWord(&Call, 0, (int32)SoundDefEntry);
    ScriptDispatch(&g_aScriptInterfaces[362], &Call);
    return (int)Call.m_lResult;
}

static uint32 ScriptAdapter_Silevelcontrol__Createsecuritydevicefromtemplate(void)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptDispatch(&g_aScriptInterfaces[363], &Call);
    return (uint32)Call.m_lResult;
}

static uint32 ScriptAdapter_Silevelcontrol__Getsuitcaseinhitmanshand(void)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptDispatch(&g_aScriptInterfaces[364], &Call);
    return (uint32)Call.m_lResult;
}

static unsigned char ScriptAdapter_Silevelcontrol__Isdooropen(uint32 rDoor)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallWord(&Call, 0, (int32)rDoor);
    ScriptDispatch(&g_aScriptInterfaces[365], &Call);
    return (unsigned char)Call.m_lResult;
}

static unsigned char ScriptAdapter_Silevelcontrol__Isdoorlocked(uint32 rDoor)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallWord(&Call, 0, (int32)rDoor);
    ScriptDispatch(&g_aScriptInterfaces[366], &Call);
    return (unsigned char)Call.m_lResult;
}

static void ScriptAdapter_Silevelcontrol__Getclosestposter(uint32 rActor, uint32 * rPoster, v3 * pos)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallWord(&Call, 0, (int32)rActor);
    ScriptCallAddress(&Call, 1, rPoster);
    ScriptCallAddress(&Call, 2, pos);
    ScriptDispatch(&g_aScriptInterfaces[367], &Call);
}

static void ScriptAdapter_Silevelcontrol__Getreachablehitmanpfpos(v3 * pos)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallAddress(&Call, 0, pos);
    ScriptDispatch(&g_aScriptInterfaces[368], &Call);
}

static unsigned char ScriptAdapter_Silevelcontrol__Getclosestexitposforclimbinghitman(const v3 * checkPos, v3 * exitPos)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallAddress(&Call, 0, checkPos);
    ScriptCallAddress(&Call, 1, exitPos);
    ScriptDispatch(&g_aScriptInterfaces[369], &Call);
    return (unsigned char)Call.m_lResult;
}

static unsigned char ScriptAdapter_Silevelcontrol__Ishitmaninreachableposition(void)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptDispatch(&g_aScriptInterfaces[370], &Call);
    return (unsigned char)Call.m_lResult;
}

static unsigned char ScriptAdapter_Silevelcontrol__Ishitmaninsidepathfinder(void)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptDispatch(&g_aScriptInterfaces[371], &Call);
    return (unsigned char)Call.m_lResult;
}

static void ScriptAdapter_Silevelcontrol__Forcecloselasthitmandoor(void)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptDispatch(&g_aScriptInterfaces[372], &Call);
}

static uint32 ScriptAdapter_Silevelcontrol__Ishitmaninelevator(void)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptDispatch(&g_aScriptInterfaces[373], &Call);
    return (uint32)Call.m_lResult;
}

static unsigned char ScriptAdapter_Silevelcontrol__Ishitmantopofelevator(void)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptDispatch(&g_aScriptInterfaces[374], &Call);
    return (unsigned char)Call.m_lResult;
}

static void ScriptAdapter_Silevelcontrol__Showonmap(uint32 rObj, unsigned char bShow)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallWord(&Call, 0, (int32)rObj);
    ScriptCallWord(&Call, 1, (int32)bShow);
    ScriptDispatch(&g_aScriptInterfaces[375], &Call);
}

static unsigned char ScriptAdapter_Silevelcontrol__Isactorinwaterbox(uint32 rActor)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallWord(&Call, 0, (int32)rActor);
    ScriptDispatch(&g_aScriptInterfaces[376], &Call);
    return (unsigned char)Call.m_lResult;
}

static void ScriptAdapter_Silevelcontrol__Remove_Existing_Eventcam(void)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptDispatch(&g_aScriptInterfaces[377], &Call);
}

static unsigned char ScriptAdapter_Pathfollower__Ispathfollowervalid(uint32 Ref)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallWord(&Call, 0, (int32)Ref);
    ScriptDispatch(&g_aScriptInterfaces[378], &Call);
    return (unsigned char)Call.m_lResult;
}

static int ScriptAdapter_Pathfollower__Numwaypointlists(uint32 Ref)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallWord(&Call, 0, (int32)Ref);
    ScriptDispatch(&g_aScriptInterfaces[379], &Call);
    return (int)Call.m_lResult;
}

static void ScriptAdapter_Pathfollower__Setwaypointindex(uint32 Ref, int index)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallWord(&Call, 0, (int32)Ref);
    ScriptCallWord(&Call, 1, (int32)index);
    ScriptDispatch(&g_aScriptInterfaces[380], &Call);
}

static void ScriptAdapter_Pathfollower__Useclosestonstart(uint32 Ref, unsigned char b)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallWord(&Call, 0, (int32)Ref);
    ScriptCallWord(&Call, 1, (int32)b);
    ScriptDispatch(&g_aScriptInterfaces[381], &Call);
}

static uint32 ScriptAdapter_Pathfollower__Getnextwaypoint(uint32 Ref)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallWord(&Call, 0, (int32)Ref);
    ScriptDispatch(&g_aScriptInterfaces[382], &Call);
    return (uint32)Call.m_lResult;
}

static void ScriptAdapter_Pathfollower__Setwaypointlist(uint32 Ref, int indx)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallWord(&Call, 0, (int32)Ref);
    ScriptCallWord(&Call, 1, (int32)indx);
    ScriptDispatch(&g_aScriptInterfaces[383], &Call);
}

static uint32 ScriptAdapter_Pathfollower__Getcurrentwaypointlist(uint32 Ref)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallWord(&Call, 0, (int32)Ref);
    ScriptDispatch(&g_aScriptInterfaces[384], &Call);
    return (uint32)Call.m_lResult;
}

static void ScriptAdapter_Pathfollower__Setexternalwaypointlist(uint32 Ref, uint32 rList)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallWord(&Call, 0, (int32)Ref);
    ScriptCallWord(&Call, 1, (int32)rList);
    ScriptDispatch(&g_aScriptInterfaces[385], &Call);
}

static void ScriptAdapter_Pathfollower__Setpathtype(uint32 Ref, eScriptPathType type)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallWord(&Call, 0, (int32)Ref);
    ScriptCallWord(&Call, 1, (int32)type);
    ScriptDispatch(&g_aScriptInterfaces[386], &Call);
}

static eScriptPathType ScriptAdapter_Pathfollower__Getpathtype(uint32 Ref)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallWord(&Call, 0, (int32)Ref);
    ScriptDispatch(&g_aScriptInterfaces[387], &Call);
    return (eScriptPathType)Call.m_lResult;
}

static unsigned char ScriptAdapter_Pathfollower__Getusewalk(uint32 Ref)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallWord(&Call, 0, (int32)Ref);
    ScriptDispatch(&g_aScriptInterfaces[388], &Call);
    return (unsigned char)Call.m_lResult;
}

static unsigned char ScriptAdapter_Pathfollower__Getplayanimswhilewalking(uint32 Ref)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallWord(&Call, 0, (int32)Ref);
    ScriptDispatch(&g_aScriptInterfaces[389], &Call);
    return (unsigned char)Call.m_lResult;
}

static uint32 ScriptAdapter_Hm3Weapon__Getweapontemplate(uint32 rWeapon)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallWord(&Call, 0, (int32)rWeapon);
    ScriptDispatch(&g_aScriptInterfaces[390], &Call);
    return (uint32)Call.m_lResult;
}

static eWeaponType ScriptAdapter_Hm3Weapon__Getweapontype(uint32 rWeaponTemplate)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallWord(&Call, 0, (int32)rWeaponTemplate);
    ScriptDispatch(&g_aScriptInterfaces[391], &Call);
    return (eWeaponType)Call.m_lResult;
}

static float ScriptAdapter_Hm3Weapon__Gettimebetweenshots(uint32 rWeaponTemplate)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallWord(&Call, 0, (int32)rWeaponTemplate);
    ScriptDispatch(&g_aScriptInterfaces[392], &Call);
    return Call.m_fResult;
}

static int ScriptAdapter_Hm3Weapon__Getweaponoperations(uint32 rWeaponTemplate)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallWord(&Call, 0, (int32)rWeaponTemplate);
    ScriptDispatch(&g_aScriptInterfaces[393], &Call);
    return (int)Call.m_lResult;
}

static unsigned char ScriptAdapter_Hm3Weapon__Weaponfiresprojectiles(uint32 rWeapon)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallWord(&Call, 0, (int32)rWeapon);
    ScriptDispatch(&g_aScriptInterfaces[394], &Call);
    return (unsigned char)Call.m_lResult;
}

static int ScriptAdapter_Hm3Weapon__Getprojectilesinmagazine(uint32 rWeapon)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallWord(&Call, 0, (int32)rWeapon);
    ScriptDispatch(&g_aScriptInterfaces[395], &Call);
    return (int)Call.m_lResult;
}

static unsigned char ScriptAdapter_Hm3Weapon__Emptyweapon(uint32 rWeapon)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallWord(&Call, 0, (int32)rWeapon);
    ScriptDispatch(&g_aScriptInterfaces[396], &Call);
    return (unsigned char)Call.m_lResult;
}

static unsigned char ScriptAdapter_Hm3Weapon__Setprojectilesinmagazine(uint32 rWeapon, char iNumBullets, unsigned char bBulletInChamber)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallWord(&Call, 0, (int32)rWeapon);
    ScriptCallWord(&Call, 1, (int32)iNumBullets);
    ScriptCallWord(&Call, 2, (int32)bBulletInChamber);
    ScriptDispatch(&g_aScriptInterfaces[397], &Call);
    return (unsigned char)Call.m_lResult;
}

static unsigned char ScriptAdapter_Hm3Weapon__Weaponissmall(uint32 rWeapon)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallWord(&Call, 0, (int32)rWeapon);
    ScriptDispatch(&g_aScriptInterfaces[398], &Call);
    return (unsigned char)Call.m_lResult;
}

static unsigned char ScriptAdapter_Hm3Weapon__Issniper(uint32 rWeapon)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallWord(&Call, 0, (int32)rWeapon);
    ScriptDispatch(&g_aScriptInterfaces[399], &Call);
    return (unsigned char)Call.m_lResult;
}

static unsigned char ScriptAdapter_Hm3Weapon__Isdetectable(uint32 rItemContainer)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallWord(&Call, 0, (int32)rItemContainer);
    ScriptDispatch(&g_aScriptInterfaces[400], &Call);
    return (unsigned char)Call.m_lResult;
}

static void ScriptAdapter_Coverlist__Releasecover(uint32 Ref, sCover * cover)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallWord(&Call, 0, (int32)Ref);
    ScriptCallAddress(&Call, 1, cover);
    ScriptDispatch(&g_aScriptInterfaces[401], &Call);
}

static void ScriptAdapter_Coverlist__Checkcoverfrompos(sCover *pResult, uint32 Ref, uint32 rMe, const v3 * threatPos, float fMaxDistance, eDirection eDir)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallAddress(&Call, 0, pResult);
    ScriptCallWord(&Call, 1, (int32)Ref);
    ScriptCallWord(&Call, 2, (int32)rMe);
    ScriptCallAddress(&Call, 3, threatPos);
    Call.m_aFloats[0] = fMaxDistance;
    ScriptCallWord(&Call, 4, (int32)eDir);
    ScriptDispatch(&g_aScriptInterfaces[402], &Call);
}

static void ScriptAdapter_Coverlist__Getbestcoverfrompos(sCover *pResult, uint32 Ref, uint32 rMe, const v3 * threatPos, float fMaxDistance, eDirection eDir)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallAddress(&Call, 0, pResult);
    ScriptCallWord(&Call, 1, (int32)Ref);
    ScriptCallWord(&Call, 2, (int32)rMe);
    ScriptCallAddress(&Call, 3, threatPos);
    Call.m_aFloats[0] = fMaxDistance;
    ScriptCallWord(&Call, 4, (int32)eDir);
    ScriptDispatch(&g_aScriptInterfaces[403], &Call);
}

static void ScriptAdapter_Coverlist__Getbestcover(sCover *pResult, uint32 Ref, uint32 rMe, uint32 rThreat, float fMaxDistance, eDirection eDir)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallAddress(&Call, 0, pResult);
    ScriptCallWord(&Call, 1, (int32)Ref);
    ScriptCallWord(&Call, 2, (int32)rMe);
    ScriptCallWord(&Call, 3, (int32)rThreat);
    Call.m_aFloats[0] = fMaxDistance;
    ScriptCallWord(&Call, 4, (int32)eDir);
    ScriptDispatch(&g_aScriptInterfaces[404], &Call);
}

static int ScriptAdapter_Coverlist__Getcoverindexesaroundpos(uint32 Ref, const v3 * pos, float fMaxDistance, int maxIndexes, int * array)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallWord(&Call, 0, (int32)Ref);
    ScriptCallAddress(&Call, 1, pos);
    Call.m_aFloats[0] = fMaxDistance;
    ScriptCallWord(&Call, 2, (int32)maxIndexes);
    ScriptCallAddress(&Call, 3, array);
    ScriptDispatch(&g_aScriptInterfaces[405], &Call);
    return (int)Call.m_lResult;
}

static void ScriptAdapter_Coverlist__Getpisscover(sCover *pResult, uint32 Ref, uint32 rMe, float fMaxDistance)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallAddress(&Call, 0, pResult);
    ScriptCallWord(&Call, 1, (int32)Ref);
    ScriptCallWord(&Call, 2, (int32)rMe);
    Call.m_aFloats[0] = fMaxDistance;
    ScriptDispatch(&g_aScriptInterfaces[406], &Call);
}

static void ScriptAdapter_Coverlist__Getpissposdir(uint32 Ref, uint32 rMe, sCover * cover)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallWord(&Call, 0, (int32)Ref);
    ScriptCallWord(&Call, 1, (int32)rMe);
    ScriptCallAddress(&Call, 2, cover);
    ScriptDispatch(&g_aScriptInterfaces[407], &Call);
}

static void ScriptAdapter_Coverlist__Getcoverposdir(uint32 Ref, sCover * cover)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallWord(&Call, 0, (int32)Ref);
    ScriptCallAddress(&Call, 1, cover);
    ScriptDispatch(&g_aScriptInterfaces[408], &Call);
}

static void ScriptAdapter_Coverlist__Getcoverposdir_Pos(uint32 Ref, sCover * cover, const v3 * pos)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallWord(&Call, 0, (int32)Ref);
    ScriptCallAddress(&Call, 1, cover);
    ScriptCallAddress(&Call, 2, pos);
    ScriptDispatch(&g_aScriptInterfaces[409], &Call);
}

static void ScriptAdapter_Coverlist__Getcoverposition(v3 *pResult, uint32 Ref, int indx, uint32 rOwner, const v3 * pos)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallAddress(&Call, 0, pResult);
    ScriptCallWord(&Call, 1, (int32)Ref);
    ScriptCallWord(&Call, 2, (int32)indx);
    ScriptCallWord(&Call, 3, (int32)rOwner);
    ScriptCallAddress(&Call, 4, pos);
    ScriptDispatch(&g_aScriptInterfaces[410], &Call);
}

static void ScriptAdapter_Coverlist__Getshootposdir(uint32 Ref, sCover * cover, unsigned char bDefensive)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallWord(&Call, 0, (int32)Ref);
    ScriptCallAddress(&Call, 1, cover);
    ScriptCallWord(&Call, 2, (int32)bDefensive);
    ScriptDispatch(&g_aScriptInterfaces[411], &Call);
}

static void ScriptAdapter_Coverlist__Getshootposdir_Pos(uint32 Ref, sCover * cover, const v3 * pos, unsigned char bDefensive)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallWord(&Call, 0, (int32)Ref);
    ScriptCallAddress(&Call, 1, cover);
    ScriptCallAddress(&Call, 2, pos);
    ScriptCallWord(&Call, 3, (int32)bDefensive);
    ScriptDispatch(&g_aScriptInterfaces[412], &Call);
}

static void ScriptAdapter_Coverlist__Getintermediateposition(v3 *pResult, uint32 Ref, const sCover * cover, const v3 * myPos, const v3 * targetPos, float stepLength)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallAddress(&Call, 0, pResult);
    ScriptCallWord(&Call, 1, (int32)Ref);
    ScriptCallAddress(&Call, 2, cover);
    ScriptCallAddress(&Call, 3, myPos);
    ScriptCallAddress(&Call, 4, targetPos);
    Call.m_aFloats[0] = stepLength;
    ScriptDispatch(&g_aScriptInterfaces[413], &Call);
}

static void ScriptAdapter_Actorcommunication__Registerradiouser(uint32 rUser, int channel)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallWord(&Call, 0, (int32)rUser);
    ScriptCallWord(&Call, 1, (int32)channel);
    ScriptDispatch(&g_aScriptInterfaces[414], &Call);
}

static void ScriptAdapter_Actorcommunication__Sendradiomessage(uint32 rSender, int channel, ZSC_EVENT r)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallWord(&Call, 0, (int32)rSender);
    ScriptCallWord(&Call, 1, (int32)channel);
    Call.m_aIntegers[2] = r.zmsg;
    Call.m_apData[2] = r.pData;
    ScriptDispatch(&g_aScriptInterfaces[415], &Call);
}

static void ScriptAdapter_Actorcommunication__Sendradiomessagetoclosestn(uint32 rSender, int channel, int n, ZSC_EVENT r)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallWord(&Call, 0, (int32)rSender);
    ScriptCallWord(&Call, 1, (int32)channel);
    ScriptCallWord(&Call, 2, (int32)n);
    Call.m_aIntegers[3] = r.zmsg;
    Call.m_apData[3] = r.pData;
    ScriptDispatch(&g_aScriptInterfaces[416], &Call);
}

static void ScriptAdapter_Actorcommunication__Sendradiomessagetoneedeforce(uint32 rSender, int channel, float force, ZSC_EVENT r)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallWord(&Call, 0, (int32)rSender);
    ScriptCallWord(&Call, 1, (int32)channel);
    Call.m_aFloats[0] = force;
    Call.m_aIntegers[2] = r.zmsg;
    Call.m_apData[2] = r.pData;
    ScriptDispatch(&g_aScriptInterfaces[417], &Call);
}

static void ScriptAdapter_Actorcommunication__Sendrangedmessage(uint32 rSender, float range, ZSC_EVENT r)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallWord(&Call, 0, (int32)rSender);
    Call.m_aFloats[0] = range;
    Call.m_aIntegers[1] = r.zmsg;
    Call.m_apData[1] = r.pData;
    ScriptDispatch(&g_aScriptInterfaces[418], &Call);
}

static void ScriptAdapter_Actorcommunication__Sendglobalevent(uint32 rSender, ZSC_EVENT r)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallWord(&Call, 0, (int32)rSender);
    Call.m_aIntegers[1] = r.zmsg;
    Call.m_apData[1] = r.pData;
    ScriptDispatch(&g_aScriptInterfaces[419], &Call);
}

static void ScriptAdapter_Actorcommunication__Sendeventtoactorsinbox(uint32 rBox, ZSC_EVENT r)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallWord(&Call, 0, (int32)rBox);
    Call.m_aIntegers[1] = r.zmsg;
    Call.m_apData[1] = r.pData;
    ScriptDispatch(&g_aScriptInterfaces[420], &Call);
}

static void ScriptAdapter_Actorcommunication__Sendeventtoactorsinbox2(uint32 rBox, ZSC_EVENT r)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallWord(&Call, 0, (int32)rBox);
    Call.m_aIntegers[1] = r.zmsg;
    Call.m_apData[1] = r.pData;
    ScriptDispatch(&g_aScriptInterfaces[421], &Call);
}

static eAttackStyle ScriptAdapter_Fightcontroller__Attackingtarget(uint32 rAttacker, int channel, uint32 rTarget)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallWord(&Call, 0, (int32)rAttacker);
    ScriptCallWord(&Call, 1, (int32)channel);
    ScriptCallWord(&Call, 2, (int32)rTarget);
    ScriptDispatch(&g_aScriptInterfaces[422], &Call);
    return (eAttackStyle)Call.m_lResult;
}

static void ScriptAdapter_Fightcontroller__Requestcoverfire(uint32 rActor, uint32 rTarget)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallWord(&Call, 0, (int32)rActor);
    ScriptCallWord(&Call, 1, (int32)rTarget);
    ScriptDispatch(&g_aScriptInterfaces[423], &Call);
}

static void ScriptAdapter_Fightcontroller__Huntingtarget(uint32 rAttacker, int channel, uint32 rTarget)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallWord(&Call, 0, (int32)rAttacker);
    ScriptCallWord(&Call, 1, (int32)channel);
    ScriptCallWord(&Call, 2, (int32)rTarget);
    ScriptDispatch(&g_aScriptInterfaces[424], &Call);
}

static void ScriptAdapter_Fightcontroller__Standby(uint32 rAttacker, int channel, uint32 rTarget)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallWord(&Call, 0, (int32)rAttacker);
    ScriptCallWord(&Call, 1, (int32)channel);
    ScriptCallWord(&Call, 2, (int32)rTarget);
    ScriptDispatch(&g_aScriptInterfaces[425], &Call);
}

static void ScriptAdapter_Fightcontroller__Updatetargetinfo(uint32 rAttacker, uint32 rTarget, uint32 rDress)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallWord(&Call, 0, (int32)rAttacker);
    ScriptCallWord(&Call, 1, (int32)rTarget);
    ScriptCallWord(&Call, 2, (int32)rDress);
    ScriptDispatch(&g_aScriptInterfaces[426], &Call);
}

static void ScriptAdapter_Fightcontroller__Signoff(uint32 rAttacker)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallWord(&Call, 0, (int32)rAttacker);
    ScriptDispatch(&g_aScriptInterfaces[427], &Call);
}

static uint32 ScriptAdapter_Fightcontroller__Querytarget(uint32 rAttacker, int channel)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallWord(&Call, 0, (int32)rAttacker);
    ScriptCallWord(&Call, 1, (int32)channel);
    ScriptDispatch(&g_aScriptInterfaces[428], &Call);
    return (uint32)Call.m_lResult;
}

static uint32 ScriptAdapter_Fightcontroller__Querytargetclose(uint32 rAttacker)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallWord(&Call, 0, (int32)rAttacker);
    ScriptDispatch(&g_aScriptInterfaces[429], &Call);
    return (uint32)Call.m_lResult;
}

static unsigned char ScriptAdapter_Fightcontroller__Queryshouldattack(uint32 rAttacker, uint32 rTarget)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallWord(&Call, 0, (int32)rAttacker);
    ScriptCallWord(&Call, 1, (int32)rTarget);
    ScriptDispatch(&g_aScriptInterfaces[430], &Call);
    return (unsigned char)Call.m_lResult;
}

static unsigned char ScriptAdapter_Fightcontroller__Iscombathappening(void)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptDispatch(&g_aScriptInterfaces[431], &Call);
    return (unsigned char)Call.m_lResult;
}

static void ScriptAdapter_Fightcontroller__Requestnewposition(uint32 rAttacker)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallWord(&Call, 0, (int32)rAttacker);
    ScriptDispatch(&g_aScriptInterfaces[432], &Call);
}

static void ScriptAdapter_Guardquartercontroller__Initializeweaponstorage(uint32 Ref, uint32 rWeaponTemplate)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallWord(&Call, 0, (int32)Ref);
    ScriptCallWord(&Call, 1, (int32)rWeaponTemplate);
    ScriptDispatch(&g_aScriptInterfaces[433], &Call);
}

static void ScriptAdapter_Guardquartercontroller__Registeractor(uint32 Ref, uint32 rActor)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallWord(&Call, 0, (int32)Ref);
    ScriptCallWord(&Call, 1, (int32)rActor);
    ScriptDispatch(&g_aScriptInterfaces[434], &Call);
}

static void ScriptAdapter_Guardquartercontroller__Delegatetask(uint32 Ref, ScriptTask task)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallWord(&Call, 0, (int32)Ref);
    Call.m_aIntegers[1] = task.m_lType | (uint64)task.m_rTarget << 32;
    ScriptDispatch(&g_aScriptInterfaces[435], &Call);
}

static void ScriptAdapter_Guardquartercontroller__Taskdone(uint32 Ref, uint32 rGuard)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallWord(&Call, 0, (int32)Ref);
    ScriptCallWord(&Call, 1, (int32)rGuard);
    ScriptDispatch(&g_aScriptInterfaces[436], &Call);
}

static void ScriptAdapter_Guardquartercontroller__Accepttask(uint32 Ref, ScriptTask task)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallWord(&Call, 0, (int32)Ref);
    Call.m_aIntegers[1] = task.m_lType | (uint64)task.m_rTarget << 32;
    ScriptDispatch(&g_aScriptInterfaces[437], &Call);
}

static void ScriptAdapter_Guardquartercontroller__Actornotavailable(uint32 Ref, uint32 rGuard)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallWord(&Call, 0, (int32)Ref);
    ScriptCallWord(&Call, 1, (int32)rGuard);
    ScriptDispatch(&g_aScriptInterfaces[438], &Call);
}

static uint32 ScriptAdapter_Guardquartercontroller__Getclosestbodybagbox(uint32 Ref, uint32 rActor)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallWord(&Call, 0, (int32)Ref);
    ScriptCallWord(&Call, 1, (int32)rActor);
    ScriptDispatch(&g_aScriptInterfaces[439], &Call);
    return (uint32)Call.m_lResult;
}

static void ScriptAdapter_Guardquartercontroller__Decreasebodybagboxcapacity(uint32 Ref, uint32 rBox)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallWord(&Call, 0, (int32)Ref);
    ScriptCallWord(&Call, 1, (int32)rBox);
    ScriptDispatch(&g_aScriptInterfaces[440], &Call);
}

static unsigned char ScriptAdapter_Guardquartercontroller__Canaddweapontostorage(uint32 Ref, uint32 rWeapon)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallWord(&Call, 0, (int32)Ref);
    ScriptCallWord(&Call, 1, (int32)rWeapon);
    ScriptDispatch(&g_aScriptInterfaces[441], &Call);
    return (unsigned char)Call.m_lResult;
}

static void ScriptAdapter_Guardquartercontroller__Placeweaponinstorage(uint32 Ref, uint32 rWeapon)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallWord(&Call, 0, (int32)Ref);
    ScriptCallWord(&Call, 1, (int32)rWeapon);
    ScriptDispatch(&g_aScriptInterfaces[442], &Call);
}

static void ScriptAdapter_Guardquartercontroller__Removeweaponfromstorage(uint32 Ref, uint32 rWeapon)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallWord(&Call, 0, (int32)Ref);
    ScriptCallWord(&Call, 1, (int32)rWeapon);
    ScriptDispatch(&g_aScriptInterfaces[443], &Call);
}

static void ScriptAdapter_Guardquartercontroller__Getstorageposdirref(uint32 Ref, v3 * pos, v3 * dir, uint32 * rBox)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallWord(&Call, 0, (int32)Ref);
    ScriptCallAddress(&Call, 1, pos);
    ScriptCallAddress(&Call, 2, dir);
    ScriptCallAddress(&Call, 3, rBox);
    ScriptDispatch(&g_aScriptInterfaces[444], &Call);
}

static unsigned char ScriptAdapter_Guardquartercontroller__Isweaponinstorage(uint32 Ref, uint32 rWeaponTemplate)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallWord(&Call, 0, (int32)Ref);
    ScriptCallWord(&Call, 1, (int32)rWeaponTemplate);
    ScriptDispatch(&g_aScriptInterfaces[445], &Call);
    return (unsigned char)Call.m_lResult;
}

static uint32 ScriptAdapter_Guardquartercontroller__Getweaponreffromstorage(uint32 Ref, uint32 rWeaponTemplate)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallWord(&Call, 0, (int32)Ref);
    ScriptCallWord(&Call, 1, (int32)rWeaponTemplate);
    ScriptDispatch(&g_aScriptInterfaces[446], &Call);
    return (uint32)Call.m_lResult;
}

static void ScriptAdapter_Dialog__Startdialog(uint32 rActor1, uint32 rActor2, const char * szPrefix, const char * szActor1, const char * szActor2)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallWord(&Call, 0, (int32)rActor1);
    ScriptCallWord(&Call, 1, (int32)rActor2);
    ScriptCallAddress(&Call, 2, szPrefix);
    ScriptCallAddress(&Call, 3, szActor1);
    ScriptCallAddress(&Call, 4, szActor2);
    ScriptDispatch(&g_aScriptInterfaces[447], &Call);
}

static void ScriptAdapter_Dialog__Startonelinerdialog(uint32 rActor1, uint32 rActor2, const char * szPrefix)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallWord(&Call, 0, (int32)rActor1);
    ScriptCallWord(&Call, 1, (int32)rActor2);
    ScriptCallAddress(&Call, 2, szPrefix);
    ScriptDispatch(&g_aScriptInterfaces[448], &Call);
}

static void ScriptAdapter_Dialog__Startonelinerdialognoturn(uint32 rActor1, uint32 rActor2, const char * szPrefix)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallWord(&Call, 0, (int32)rActor1);
    ScriptCallWord(&Call, 1, (int32)rActor2);
    ScriptCallAddress(&Call, 2, szPrefix);
    ScriptDispatch(&g_aScriptInterfaces[449], &Call);
}

static void ScriptAdapter_Dialog__Pushdialogcamera(uint32 rActor1, uint32 rActor2)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallWord(&Call, 0, (int32)rActor1);
    ScriptCallWord(&Call, 1, (int32)rActor2);
    ScriptDispatch(&g_aScriptInterfaces[450], &Call);
}

static void ScriptAdapter_Dialog__Popdialogcamera(void)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptDispatch(&g_aScriptInterfaces[451], &Call);
}

static void ScriptAdapter_Dialog__Startdialogex(uint32 rActor1, uint32 rActor2, const char * szPrefix, const char * szActor1, const char * szActor2, int start, unsigned char bTurnA, unsigned char bTurnB, unsigned char bPlayActorAnimA, unsigned char bPlayActorAnimB)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallWord(&Call, 0, (int32)rActor1);
    ScriptCallWord(&Call, 1, (int32)rActor2);
    ScriptCallAddress(&Call, 2, szPrefix);
    ScriptCallAddress(&Call, 3, szActor1);
    ScriptCallAddress(&Call, 4, szActor2);
    ScriptCallWord(&Call, 5, (int32)start);
    ScriptCallWord(&Call, 6, (int32)bTurnA);
    ScriptCallWord(&Call, 7, (int32)bTurnB);
    ScriptCallWord(&Call, 8, (int32)bPlayActorAnimA);
    ScriptCallWord(&Call, 9, (int32)bPlayActorAnimB);
    ScriptDispatch(&g_aScriptInterfaces[452], &Call);
}

static unsigned char ScriptAdapter_Dialog__Isplaying(void)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptDispatch(&g_aScriptInterfaces[453], &Call);
    return (unsigned char)Call.m_lResult;
}

static void ScriptAdapter_Dialog__Setnotifytarget(uint32 rTarget, ZSC_EVENT msgMessage)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallWord(&Call, 0, (int32)rTarget);
    Call.m_aIntegers[1] = msgMessage.zmsg;
    Call.m_apData[1] = msgMessage.pData;
    ScriptDispatch(&g_aScriptInterfaces[454], &Call);
}

static void ScriptAdapter_Dialog__Stopdialog(void)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptDispatch(&g_aScriptInterfaces[455], &Call);
}

static unsigned char ScriptAdapter_Dialog__Actorplaynextdialog(uint32 rActor, const char * sPrefix, int iNumber, const char * sPostfix)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallWord(&Call, 0, (int32)rActor);
    ScriptCallAddress(&Call, 1, sPrefix);
    ScriptCallWord(&Call, 2, (int32)iNumber);
    ScriptCallAddress(&Call, 3, sPostfix);
    ScriptDispatch(&g_aScriptInterfaces[456], &Call);
    return (unsigned char)Call.m_lResult;
}

static void ScriptAdapter_Dialog__Setdialogskipable(unsigned char bValue)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallWord(&Call, 0, (int32)bValue);
    ScriptDispatch(&g_aScriptInterfaces[457], &Call);
}

static void ScriptAdapter_Dialog__Sethmposbeforedialog(const v3 * Pos)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallAddress(&Call, 0, Pos);
    ScriptDispatch(&g_aScriptInterfaces[458], &Call);
}

static void ScriptAdapter_Zusepoint__Lock(uint32 Ref)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallWord(&Call, 0, (int32)Ref);
    ScriptDispatch(&g_aScriptInterfaces[459], &Call);
}

static void ScriptAdapter_Zusepoint__Unlock(uint32 Ref)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallWord(&Call, 0, (int32)Ref);
    ScriptDispatch(&g_aScriptInterfaces[460], &Call);
}

static void ScriptAdapter_Zusepoint__Changeprobability(uint32 Ref, float fProb)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallWord(&Call, 0, (int32)Ref);
    Call.m_aFloats[0] = fProb;
    ScriptDispatch(&g_aScriptInterfaces[461], &Call);
}

static void ScriptAdapter_Zusepoint__Relocate(uint32 Ref)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallWord(&Call, 0, (int32)Ref);
    ScriptDispatch(&g_aScriptInterfaces[462], &Call);
}

static unsigned char ScriptAdapter_Zusepoint__Islocked(uint32 Ref)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallWord(&Call, 0, (int32)Ref);
    ScriptDispatch(&g_aScriptInterfaces[463], &Call);
    return (unsigned char)Call.m_lResult;
}

static void ScriptAdapter_Zgeom__Getsize(v3 *pResult, uint32 Ref)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallAddress(&Call, 0, pResult);
    ScriptCallWord(&Call, 1, (int32)Ref);
    ScriptDispatch(&g_aScriptInterfaces[464], &Call);
}

static void ScriptAdapter_Zgeom__Setposition(uint32 Ref, float x, float y, float z)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallWord(&Call, 0, (int32)Ref);
    Call.m_aFloats[0] = x;
    Call.m_aFloats[1] = y;
    Call.m_aFloats[2] = z;
    ScriptDispatch(&g_aScriptInterfaces[465], &Call);
}

static void ScriptAdapter_Zgeom__Getposition(v3 *pResult, uint32 Ref)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallAddress(&Call, 0, pResult);
    ScriptCallWord(&Call, 1, (int32)Ref);
    ScriptDispatch(&g_aScriptInterfaces[466], &Call);
}

static void ScriptAdapter_Zgeom__Getlocalpoint(uint32 Ref, v3 * pos)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallWord(&Call, 0, (int32)Ref);
    ScriptCallAddress(&Call, 1, pos);
    ScriptDispatch(&g_aScriptInterfaces[467], &Call);
}

static void ScriptAdapter_Zgeom__Getposdir(uint32 Ref, v3 * pos, v3 * dir)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallWord(&Call, 0, (int32)Ref);
    ScriptCallAddress(&Call, 1, pos);
    ScriptCallAddress(&Call, 2, dir);
    ScriptDispatch(&g_aScriptInterfaces[468], &Call);
}

static void ScriptAdapter_Zgeom__Setposdir(uint32 Ref, v3 * pos, v3 * dir)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallWord(&Call, 0, (int32)Ref);
    ScriptCallAddress(&Call, 1, pos);
    ScriptCallAddress(&Call, 2, dir);
    ScriptDispatch(&g_aScriptInterfaces[469], &Call);
}

static unsigned char ScriptAdapter_Zgeom__Getclosestposdirinbox(uint32 Ref, uint32 rCage, uint32 rObj, float dist, v3 * boxPos, v3 * boxDir)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallWord(&Call, 0, (int32)Ref);
    ScriptCallWord(&Call, 1, (int32)rCage);
    ScriptCallWord(&Call, 2, (int32)rObj);
    Call.m_aFloats[0] = dist;
    ScriptCallAddress(&Call, 3, boxPos);
    ScriptCallAddress(&Call, 4, boxDir);
    ScriptDispatch(&g_aScriptInterfaces[470], &Call);
    return (unsigned char)Call.m_lResult;
}

static float ScriptAdapter_Zgeom__Getdistancetoobject(uint32 Ref, uint32 rObject)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallWord(&Call, 0, (int32)Ref);
    ScriptCallWord(&Call, 1, (int32)rObject);
    ScriptDispatch(&g_aScriptInterfaces[471], &Call);
    return Call.m_fResult;
}

static float ScriptAdapter_Zgeom__Getdistancetopos(uint32 Ref, const v3 * pos)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallWord(&Call, 0, (int32)Ref);
    ScriptCallAddress(&Call, 1, pos);
    ScriptDispatch(&g_aScriptInterfaces[472], &Call);
    return Call.m_fResult;
}

static unsigned char ScriptAdapter_Zgeom__Hascontroller(uint32 Ref, const char * name)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallWord(&Call, 0, (int32)Ref);
    ScriptCallAddress(&Call, 1, name);
    ScriptDispatch(&g_aScriptInterfaces[473], &Call);
    return (unsigned char)Call.m_lResult;
}

static uint32 ScriptAdapter_Zgeom__Getcontroller(uint32 Ref, const char * name)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallWord(&Call, 0, (int32)Ref);
    ScriptCallAddress(&Call, 1, name);
    ScriptDispatch(&g_aScriptInterfaces[474], &Call);
    return (uint32)Call.m_lResult;
}

static float ScriptAdapter_Zgeom__Getangletoobject(uint32 Ref, uint32 rObj)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallWord(&Call, 0, (int32)Ref);
    ScriptCallWord(&Call, 1, (int32)rObj);
    ScriptDispatch(&g_aScriptInterfaces[475], &Call);
    return Call.m_fResult;
}

static float ScriptAdapter_Zgeom__Getangletodir(uint32 Ref, const v3 * dir)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallWord(&Call, 0, (int32)Ref);
    ScriptCallAddress(&Call, 1, dir);
    ScriptDispatch(&g_aScriptInterfaces[476], &Call);
    return Call.m_fResult;
}

static float ScriptAdapter_Zgeom__Getangletogeomdir(uint32 Ref, uint32 rObj)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallWord(&Call, 0, (int32)Ref);
    ScriptCallWord(&Call, 1, (int32)rObj);
    ScriptDispatch(&g_aScriptInterfaces[477], &Call);
    return Call.m_fResult;
}

static void ScriptAdapter_Zgeom__Copyobjectposdir(uint32 Ref, uint32 rSource)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallWord(&Call, 0, (int32)Ref);
    ScriptCallWord(&Call, 1, (int32)rSource);
    ScriptDispatch(&g_aScriptInterfaces[478], &Call);
}

static void ScriptAdapter_Zgeom__Copyobjectpos(uint32 Ref, uint32 rSource)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallWord(&Call, 0, (int32)Ref);
    ScriptCallWord(&Call, 1, (int32)rSource);
    ScriptDispatch(&g_aScriptInterfaces[479], &Call);
}

static void ScriptAdapter_Zgeom__Copyobjectdir(uint32 Ref, uint32 rSource)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallWord(&Call, 0, (int32)Ref);
    ScriptCallWord(&Call, 1, (int32)rSource);
    ScriptDispatch(&g_aScriptInterfaces[480], &Call);
}

static void ScriptAdapter_Zgeom__Getobjectrelpos(v3 *pResult, uint32 Ref, float x, float y, float z)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallAddress(&Call, 0, pResult);
    ScriptCallWord(&Call, 1, (int32)Ref);
    Call.m_aFloats[0] = x;
    Call.m_aFloats[1] = y;
    Call.m_aFloats[2] = z;
    ScriptDispatch(&g_aScriptInterfaces[481], &Call);
}

static unsigned char ScriptAdapter_Zgeom__Checkworldpointinside(uint32 Ref, const v3 * p)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallWord(&Call, 0, (int32)Ref);
    ScriptCallAddress(&Call, 1, p);
    ScriptDispatch(&g_aScriptInterfaces[482], &Call);
    return (unsigned char)Call.m_lResult;
}

static unsigned char ScriptAdapter_Zgeom__Isinview(uint32 Ref)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallWord(&Call, 0, (int32)Ref);
    ScriptDispatch(&g_aScriptInterfaces[483], &Call);
    return (unsigned char)Call.m_lResult;
}

static void ScriptAdapter_Zgeom__Printname(uint32 Ref)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallWord(&Call, 0, (int32)Ref);
    ScriptDispatch(&g_aScriptInterfaces[484], &Call);
}

static float ScriptAdapter_Zgeom__Getdistancetoitem(uint32 Ref, uint32 rItem)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallWord(&Call, 0, (int32)Ref);
    ScriptCallWord(&Call, 1, (int32)rItem);
    ScriptDispatch(&g_aScriptInterfaces[485], &Call);
    return Call.m_fResult;
}

static void ScriptAdapter_Zgeom__Makeinactive(uint32 Ref)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallWord(&Call, 0, (int32)Ref);
    ScriptDispatch(&g_aScriptInterfaces[486], &Call);
}

static void ScriptAdapter_Zgeom__Makeactive(uint32 Ref)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallWord(&Call, 0, (int32)Ref);
    ScriptDispatch(&g_aScriptInterfaces[487], &Call);
}

static void ScriptAdapter_Zgeom__Hide(uint32 Ref, unsigned char bValue)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallWord(&Call, 0, (int32)Ref);
    ScriptCallWord(&Call, 1, (int32)bValue);
    ScriptDispatch(&g_aScriptInterfaces[488], &Call);
}

static uint32 ScriptAdapter_Zgeom__Getcurrentroom(uint32 Ref)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallWord(&Call, 0, (int32)Ref);
    ScriptDispatch(&g_aScriptInterfaces[489], &Call);
    return (uint32)Call.m_lResult;
}

static int ScriptAdapter_Zgeom__Numberofexitsfromgeomscurrentroom(uint32 Ref, uint32 rGeom)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallWord(&Call, 0, (int32)Ref);
    ScriptCallWord(&Call, 1, (int32)rGeom);
    ScriptDispatch(&g_aScriptInterfaces[490], &Call);
    return (int)Call.m_lResult;
}

static void ScriptAdapter_Zhm3Boid__Die(uint32 Ref)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallWord(&Call, 0, (int32)Ref);
    ScriptDispatch(&g_aScriptInterfaces[491], &Call);
}

static float ScriptAdapter_Zhm3Boid__Getdistancefrombonetoobject(uint32 Ref, int bone, uint32 rObj)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallWord(&Call, 0, (int32)Ref);
    ScriptCallWord(&Call, 1, (int32)bone);
    ScriptCallWord(&Call, 2, (int32)rObj);
    ScriptDispatch(&g_aScriptInterfaces[492], &Call);
    return Call.m_fResult;
}

static void ScriptAdapter_Zhm3Boid__Getfacing(v3 *pResult, uint32 Ref)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallAddress(&Call, 0, pResult);
    ScriptCallWord(&Call, 1, (int32)Ref);
    ScriptDispatch(&g_aScriptInterfaces[493], &Call);
}

static void ScriptAdapter_Zhm3Boid__Disableboid(uint32 Ref)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallWord(&Call, 0, (int32)Ref);
    ScriptDispatch(&g_aScriptInterfaces[494], &Call);
}

static void ScriptAdapter_Zhm3Boid__Shootintoground(uint32 Ref)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallWord(&Call, 0, (int32)Ref);
    ScriptDispatch(&g_aScriptInterfaces[495], &Call);
}

static void ScriptAdapter_Zhm3Boid__Disableallbehaviors(uint32 Ref)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallWord(&Call, 0, (int32)Ref);
    ScriptDispatch(&g_aScriptInterfaces[496], &Call);
}

static void ScriptAdapter_Zhm3Boid__Updatelocalspace(uint32 Ref, unsigned char bOnOff)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallWord(&Call, 0, (int32)Ref);
    ScriptCallWord(&Call, 1, (int32)bOnOff);
    ScriptDispatch(&g_aScriptInterfaces[497], &Call);
}

static void ScriptAdapter_Zhm3Boid__Setminmaxspeed(uint32 Ref, float minSpeed, float maxSpeed)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallWord(&Call, 0, (int32)Ref);
    Call.m_aFloats[0] = minSpeed;
    Call.m_aFloats[1] = maxSpeed;
    ScriptDispatch(&g_aScriptInterfaces[498], &Call);
}

static void ScriptAdapter_Zhm3Boid__Resetspeed(uint32 Ref)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallWord(&Call, 0, (int32)Ref);
    ScriptDispatch(&g_aScriptInterfaces[499], &Call);
}

static void ScriptAdapter_Zhm3Boid__Setminmaxforce(uint32 Ref, float minForce, float maxForce)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallWord(&Call, 0, (int32)Ref);
    Call.m_aFloats[0] = minForce;
    Call.m_aFloats[1] = maxForce;
    ScriptDispatch(&g_aScriptInterfaces[500], &Call);
}

static void ScriptAdapter_Zhm3Boid__Setvisionrangeandangle(uint32 Ref, float range, float angle)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallWord(&Call, 0, (int32)Ref);
    Call.m_aFloats[0] = range;
    Call.m_aFloats[1] = angle;
    ScriptDispatch(&g_aScriptInterfaces[501], &Call);
}

static void ScriptAdapter_Zhm3Boid__Applyconstantforce(uint32 Ref, float x, float y, float z, unsigned char onOff)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallWord(&Call, 0, (int32)Ref);
    Call.m_aFloats[0] = x;
    Call.m_aFloats[1] = y;
    Call.m_aFloats[2] = z;
    ScriptCallWord(&Call, 1, (int32)onOff);
    ScriptDispatch(&g_aScriptInterfaces[502], &Call);
}

static void ScriptAdapter_Zhm3Boid__Enablebanking(uint32 Ref, unsigned char bOnOff)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallWord(&Call, 0, (int32)Ref);
    ScriptCallWord(&Call, 1, (int32)bOnOff);
    ScriptDispatch(&g_aScriptInterfaces[503], &Call);
}

static void ScriptAdapter_Zhm3Boid__Setforceconstraint(uint32 Ref, float x, float y, float z)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallWord(&Call, 0, (int32)Ref);
    Call.m_aFloats[0] = x;
    Call.m_aFloats[1] = y;
    Call.m_aFloats[2] = z;
    ScriptDispatch(&g_aScriptInterfaces[504], &Call);
}

static void ScriptAdapter_Zhm3Boid__Enableseparation(uint32 Ref, float separationDist, int priority)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallWord(&Call, 0, (int32)Ref);
    Call.m_aFloats[0] = separationDist;
    ScriptCallWord(&Call, 1, (int32)priority);
    ScriptDispatch(&g_aScriptInterfaces[505], &Call);
}

static void ScriptAdapter_Zhm3Boid__Enablecohesion(uint32 Ref, int priority)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallWord(&Call, 0, (int32)Ref);
    ScriptCallWord(&Call, 1, (int32)priority);
    ScriptDispatch(&g_aScriptInterfaces[506], &Call);
}

static void ScriptAdapter_Zhm3Boid__Enableallignment(uint32 Ref, int priority)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallWord(&Call, 0, (int32)Ref);
    ScriptCallWord(&Call, 1, (int32)priority);
    ScriptDispatch(&g_aScriptInterfaces[507], &Call);
}

static void ScriptAdapter_Zhm3Boid__Enableflee(uint32 Ref, uint32 rFlee, float threshold, int priority)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallWord(&Call, 0, (int32)Ref);
    ScriptCallWord(&Call, 1, (int32)rFlee);
    Call.m_aFloats[0] = threshold;
    ScriptCallWord(&Call, 2, (int32)priority);
    ScriptDispatch(&g_aScriptInterfaces[508], &Call);
}

static void ScriptAdapter_Zhm3Boid__Enablefall(uint32 Ref, float x, float y, float z, int priority)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallWord(&Call, 0, (int32)Ref);
    Call.m_aFloats[0] = x;
    Call.m_aFloats[1] = y;
    Call.m_aFloats[2] = z;
    ScriptCallWord(&Call, 1, (int32)priority);
    ScriptDispatch(&g_aScriptInterfaces[509], &Call);
}

static void ScriptAdapter_Zhm3Boid__Enablestayinbox(uint32 Ref, uint32 rBox, int priority)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallWord(&Call, 0, (int32)Ref);
    ScriptCallWord(&Call, 1, (int32)rBox);
    ScriptCallWord(&Call, 2, (int32)priority);
    ScriptDispatch(&g_aScriptInterfaces[510], &Call);
}

static void ScriptAdapter_Zhm3Boid__Enablestayinspherepos(uint32 Ref, const v3 * p, float radius, int priority)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallWord(&Call, 0, (int32)Ref);
    ScriptCallAddress(&Call, 1, p);
    Call.m_aFloats[0] = radius;
    ScriptCallWord(&Call, 2, (int32)priority);
    ScriptDispatch(&g_aScriptInterfaces[511], &Call);
}

static void ScriptAdapter_Zhm3Boid__Enablestayinsphere(uint32 Ref, uint32 Sphere, float radius, int priority)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallWord(&Call, 0, (int32)Ref);
    ScriptCallWord(&Call, 1, (int32)Sphere);
    Call.m_aFloats[0] = radius;
    ScriptCallWord(&Call, 2, (int32)priority);
    ScriptDispatch(&g_aScriptInterfaces[512], &Call);
}

static void ScriptAdapter_Zhm3Boid__Enablefollowwaypoints(uint32 Ref, uint32 rWpList, float swDist, int mode, int priority)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallWord(&Call, 0, (int32)Ref);
    ScriptCallWord(&Call, 1, (int32)rWpList);
    Call.m_aFloats[0] = swDist;
    ScriptCallWord(&Call, 2, (int32)mode);
    ScriptCallWord(&Call, 3, (int32)priority);
    ScriptDispatch(&g_aScriptInterfaces[513], &Call);
}

static void ScriptAdapter_Zhm3Boid__Enablewander2D(uint32 Ref, float dtheta, float radius, float OffsetX, float OffsetZ, int priority)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallWord(&Call, 0, (int32)Ref);
    Call.m_aFloats[0] = dtheta;
    Call.m_aFloats[1] = radius;
    Call.m_aFloats[2] = OffsetX;
    Call.m_aFloats[3] = OffsetZ;
    ScriptCallWord(&Call, 1, (int32)priority);
    ScriptDispatch(&g_aScriptInterfaces[514], &Call);
}

static void ScriptAdapter_Zhm3Boid__Enableseekref(uint32 Ref, uint32 rTarget, int priority)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallWord(&Call, 0, (int32)Ref);
    ScriptCallWord(&Call, 1, (int32)rTarget);
    ScriptCallWord(&Call, 2, (int32)priority);
    ScriptDispatch(&g_aScriptInterfaces[515], &Call);
}

static void ScriptAdapter_Zhm3Boid__Enableseekpos(uint32 Ref, const v3 * p, int priority)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallWord(&Call, 0, (int32)Ref);
    ScriptCallAddress(&Call, 1, p);
    ScriptCallWord(&Call, 2, (int32)priority);
    ScriptDispatch(&g_aScriptInterfaces[516], &Call);
}

static void ScriptAdapter_Zhm3Boid__Enablefallbehavior(uint32 Ref, float x, float y, float z, int priority)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallWord(&Call, 0, (int32)Ref);
    Call.m_aFloats[0] = x;
    Call.m_aFloats[1] = y;
    Call.m_aFloats[2] = z;
    ScriptCallWord(&Call, 1, (int32)priority);
    ScriptDispatch(&g_aScriptInterfaces[517], &Call);
}

static void ScriptAdapter_Zhm3Boid__Setdragtarget(uint32 Ref, uint32 rTarget, int boneNr, const v3 * pos)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallWord(&Call, 0, (int32)Ref);
    ScriptCallWord(&Call, 1, (int32)rTarget);
    ScriptCallWord(&Call, 2, (int32)boneNr);
    ScriptCallAddress(&Call, 3, pos);
    ScriptDispatch(&g_aScriptInterfaces[518], &Call);
}

static void ScriptAdapter_Zhm3Boid__Releasedragtarget(uint32 Ref, unsigned char bDisable)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallWord(&Call, 0, (int32)Ref);
    ScriptCallWord(&Call, 1, (int32)bDisable);
    ScriptDispatch(&g_aScriptInterfaces[519], &Call);
}

static void ScriptAdapter_Zhm3Boid__Setpos(uint32 Ref, float x, float y, float z)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallWord(&Call, 0, (int32)Ref);
    Call.m_aFloats[0] = x;
    Call.m_aFloats[1] = y;
    Call.m_aFloats[2] = z;
    ScriptDispatch(&g_aScriptInterfaces[520], &Call);
}

static void ScriptAdapter_Zhm3Boid__Setglobalbonescale(uint32 Ref, float fScale)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallWord(&Call, 0, (int32)Ref);
    Call.m_aFloats[0] = fScale;
    ScriptDispatch(&g_aScriptInterfaces[521], &Call);
}

static void ScriptAdapter_Friskbox__Addguardtofriskbox(uint32 Ref, uint32 rGuard)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallWord(&Call, 0, (int32)Ref);
    ScriptCallWord(&Call, 1, (int32)rGuard);
    ScriptDispatch(&g_aScriptInterfaces[522], &Call);
}

static void ScriptAdapter_Friskbox__Removeguardfromfriskbox(uint32 Ref, uint32 rGuard)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallWord(&Call, 0, (int32)Ref);
    ScriptCallWord(&Call, 1, (int32)rGuard);
    ScriptDispatch(&g_aScriptInterfaces[523], &Call);
}

static void ScriptAdapter_Friskbox__Setenabled(uint32 Ref, unsigned char bValue)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallWord(&Call, 0, (int32)Ref);
    ScriptCallWord(&Call, 1, (int32)bValue);
    ScriptDispatch(&g_aScriptInterfaces[524], &Call);
}

static unsigned char ScriptAdapter_Friskbox__Isenabled(uint32 Ref)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallWord(&Call, 0, (int32)Ref);
    ScriptDispatch(&g_aScriptInterfaces[525], &Call);
    return (unsigned char)Call.m_lResult;
}

static unsigned char ScriptAdapter_Friskbox__Playfriskokanimmirrored(uint32 Ref, uint32 rFriskGuard)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallWord(&Call, 0, (int32)Ref);
    ScriptCallWord(&Call, 1, (int32)rFriskGuard);
    ScriptDispatch(&g_aScriptInterfaces[526], &Call);
    return (unsigned char)Call.m_lResult;
}

static void ScriptAdapter_Friskbox__Addsuitcase(uint32 Ref, uint32 rSuitcase)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallWord(&Call, 0, (int32)Ref);
    ScriptCallWord(&Call, 1, (int32)rSuitcase);
    ScriptDispatch(&g_aScriptInterfaces[527], &Call);
}

static void ScriptAdapter_Friskbox__Removesuitcase(uint32 Ref, uint32 rSuitcase)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallWord(&Call, 0, (int32)Ref);
    ScriptCallWord(&Call, 1, (int32)rSuitcase);
    ScriptDispatch(&g_aScriptInterfaces[528], &Call);
}

static unsigned char ScriptAdapter_Friskbox__Ishitmancarryingconfsuitcase(uint32 Ref)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallWord(&Call, 0, (int32)Ref);
    ScriptDispatch(&g_aScriptInterfaces[529], &Call);
    return (unsigned char)Call.m_lResult;
}

static void ScriptAdapter_Friskbox__Setsuitcaseplaced(uint32 Ref, uint32 rSuitcase)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallWord(&Call, 0, (int32)Ref);
    ScriptCallWord(&Call, 1, (int32)rSuitcase);
    ScriptDispatch(&g_aScriptInterfaces[530], &Call);
}

static unsigned char ScriptAdapter_Friskbox__Issurrendweaponenabled(uint32 Ref)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallWord(&Call, 0, (int32)Ref);
    ScriptDispatch(&g_aScriptInterfaces[531], &Call);
    return (unsigned char)Call.m_lResult;
}

static unsigned char ScriptAdapter_Friskbox__Canpickupweaponsitems(uint32 Ref)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallWord(&Call, 0, (int32)Ref);
    ScriptDispatch(&g_aScriptInterfaces[532], &Call);
    return (unsigned char)Call.m_lResult;
}

static void ScriptAdapter_Friskbox__Sethitmanssuitcasechecked(uint32 Ref, unsigned char b)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallWord(&Call, 0, (int32)Ref);
    ScriptCallWord(&Call, 1, (int32)b);
    ScriptDispatch(&g_aScriptInterfaces[533], &Call);
}

static void ScriptAdapter_Osd__Addinfo(const char * StringName, const char * Append)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallAddress(&Call, 0, StringName);
    ScriptCallAddress(&Call, 1, Append);
    ScriptDispatch(&g_aScriptInterfaces[534], &Call);
}

static void ScriptAdapter_Osd__Addtickoffmark(void)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptDispatch(&g_aScriptInterfaces[535], &Call);
}

static uint32 ScriptAdapter_Zhm3Securitycamera__Getfusebox(uint32 rthis)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallWord(&Call, 0, (int32)rthis);
    ScriptDispatch(&g_aScriptInterfaces[536], &Call);
    return (uint32)Call.m_lResult;
}

static int ScriptAdapter_Zhm3Securitycamera__Getradiochannel(uint32 rthis)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallWord(&Call, 0, (int32)rthis);
    ScriptDispatch(&g_aScriptInterfaces[537], &Call);
    return (int)Call.m_lResult;
}

static void ScriptAdapter_Zhm3Securitycamera__Getfootpoint(v3 *pResult, uint32 rthis)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallAddress(&Call, 0, pResult);
    ScriptCallWord(&Call, 1, (int32)rthis);
    ScriptDispatch(&g_aScriptInterfaces[538], &Call);
}

static void ScriptAdapter_Poscontroller__Addactor(uint32 Ref, uint32 rActor)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallWord(&Call, 0, (int32)Ref);
    ScriptCallWord(&Call, 1, (int32)rActor);
    ScriptDispatch(&g_aScriptInterfaces[539], &Call);
}

static void ScriptAdapter_Poscontroller__Removeactor(uint32 Ref, uint32 rActor)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallWord(&Call, 0, (int32)Ref);
    ScriptCallWord(&Call, 1, (int32)rActor);
    ScriptDispatch(&g_aScriptInterfaces[540], &Call);
}

static void ScriptAdapter_Poscontroller__Getposition(v3 *pResult, uint32 Ref, uint32 rActor)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallAddress(&Call, 0, pResult);
    ScriptCallWord(&Call, 1, (int32)Ref);
    ScriptCallWord(&Call, 2, (int32)rActor);
    ScriptDispatch(&g_aScriptInterfaces[541], &Call);
}

static unsigned char ScriptAdapter_M04Levelcontrol__Isglobeopen(void)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptDispatch(&g_aScriptInterfaces[542], &Call);
    return (unsigned char)Call.m_lResult;
}

static unsigned char ScriptAdapter_M04Levelcontrol__Didhmtalktoagent(void)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptDispatch(&g_aScriptInterfaces[543], &Call);
    return (unsigned char)Call.m_lResult;
}

static unsigned char ScriptAdapter_M04Levelcontrol__Ishmashitman(void)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptDispatch(&g_aScriptInterfaces[544], &Call);
    return (unsigned char)Call.m_lResult;
}

static unsigned char ScriptAdapter_M04Levelcontrol__Ishmasbodyguard(void)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptDispatch(&g_aScriptInterfaces[545], &Call);
    return (unsigned char)Call.m_lResult;
}

static unsigned char ScriptAdapter_M04Levelcontrol__Ishmaspatient(void)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptDispatch(&g_aScriptInterfaces[546], &Call);
    return (unsigned char)Call.m_lResult;
}

static unsigned char ScriptAdapter_M04Levelcontrol__Ishmasguard(void)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptDispatch(&g_aScriptInterfaces[547], &Call);
    return (unsigned char)Call.m_lResult;
}

static unsigned char ScriptAdapter_M04Levelcontrol__Ishmaswarden(void)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptDispatch(&g_aScriptInterfaces[548], &Call);
    return (unsigned char)Call.m_lResult;
}

static unsigned char ScriptAdapter_M04Levelcontrol__Ishmastherapist(void)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptDispatch(&g_aScriptInterfaces[549], &Call);
    return (unsigned char)Call.m_lResult;
}

static void ScriptAdapter_M11Levelcontrol__Additemforcolicheck(uint32 rItem, uint32 rActor, float fLength)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallWord(&Call, 0, (int32)rItem);
    ScriptCallWord(&Call, 1, (int32)rActor);
    Call.m_aFloats[0] = fLength;
    ScriptDispatch(&g_aScriptInterfaces[550], &Call);
}

static void ScriptAdapter_M11Levelcontrol__Removeitemforcolicheck(uint32 rItem)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallWord(&Call, 0, (int32)rItem);
    ScriptDispatch(&g_aScriptInterfaces[551], &Call);
}

static void ScriptAdapter_M11Levelcontrol__Activatecoliforactor(uint32 rActor)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallWord(&Call, 0, (int32)rActor);
    ScriptDispatch(&g_aScriptInterfaces[552], &Call);
}

static void ScriptAdapter_M11Levelcontrol__Deactivatecoliforactor(uint32 rActor)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallWord(&Call, 0, (int32)rActor);
    ScriptDispatch(&g_aScriptInterfaces[553], &Call);
}

static void ScriptAdapter_M11Levelcontrol__Setarranger(uint32 rActor)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallWord(&Call, 0, (int32)rActor);
    ScriptDispatch(&g_aScriptInterfaces[554], &Call);
}

static void ScriptAdapter_M11Levelcontrol__Setangel(uint32 rActor)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallWord(&Call, 0, (int32)rActor);
    ScriptDispatch(&g_aScriptInterfaces[555], &Call);
}

static void ScriptAdapter_M11Levelcontrol__Usecomputer(uint32 rComputer, unsigned char bPlayFullAnim)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallWord(&Call, 0, (int32)rComputer);
    ScriptCallWord(&Call, 1, (int32)bPlayFullAnim);
    ScriptDispatch(&g_aScriptInterfaces[556], &Call);
}

static void ScriptAdapter_M11Levelcontrol__Throwknife(uint32 rKnife)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallWord(&Call, 0, (int32)rKnife);
    ScriptDispatch(&g_aScriptInterfaces[557], &Call);
}

static void ScriptAdapter_M11Levelcontrol__Operateprojector(uint32 rSwitch)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallWord(&Call, 0, (int32)rSwitch);
    ScriptDispatch(&g_aScriptInterfaces[558], &Call);
}

static void ScriptAdapter_M11Levelcontrol__Startprojector(unsigned char bStartProjector)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallWord(&Call, 0, (int32)bStartProjector);
    ScriptDispatch(&g_aScriptInterfaces[559], &Call);
}

static void ScriptAdapter_M11Levelcontrol__Removefromwaterbox(uint32 rActor)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallWord(&Call, 0, (int32)rActor);
    ScriptDispatch(&g_aScriptInterfaces[560], &Call);
}

static float ScriptAdapter_M11Levelcontrol__Karoketimeplayed(void)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptDispatch(&g_aScriptInterfaces[561], &Call);
    return Call.m_fResult;
}

static void ScriptAdapter_M11Levelcontrol__Disablecrowdframeupdate(unsigned char bDisable)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallWord(&Call, 0, (int32)bDisable);
    ScriptDispatch(&g_aScriptInterfaces[562], &Call);
}

static void ScriptAdapter_M12Levelcontrol__Sionhighnoon(void)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptDispatch(&g_aScriptInterfaces[563], &Call);
}

static void ScriptAdapter_M12Levelcontrol__Siafterhighnoon(void)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptDispatch(&g_aScriptInterfaces[564], &Call);
}

static unsigned char ScriptAdapter_M12Levelcontrol__Sihighnoonactive(void)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptDispatch(&g_aScriptInterfaces[565], &Call);
    return (unsigned char)Call.m_lResult;
}

static unsigned char ScriptAdapter_M12Levelcontrol__Sihighnoonsilenced(void)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptDispatch(&g_aScriptInterfaces[566], &Call);
    return (unsigned char)Call.m_lResult;
}

static unsigned char ScriptAdapter_M12Levelcontrol__Isweaponremotebomb(uint32 rWeapon)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallWord(&Call, 0, (int32)rWeapon);
    ScriptDispatch(&g_aScriptInterfaces[567], &Call);
    return (unsigned char)Call.m_lResult;
}

static void ScriptAdapter_M12Levelcontrol__Displaybombhint(void)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptDispatch(&g_aScriptInterfaces[568], &Call);
}

static void ScriptAdapter_M12Levelcontrol__Moveobject(uint32 rItem, uint32 rFrom, uint32 rTo, float fLength, float fPause)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallWord(&Call, 0, (int32)rItem);
    ScriptCallWord(&Call, 1, (int32)rFrom);
    ScriptCallWord(&Call, 2, (int32)rTo);
    Call.m_aFloats[0] = fLength;
    Call.m_aFloats[1] = fPause;
    ScriptDispatch(&g_aScriptInterfaces[569], &Call);
}

static void ScriptAdapter_M12Levelcontrol__Disablehitmancontrols(unsigned char bDisable)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallWord(&Call, 0, (int32)bDisable);
    ScriptDispatch(&g_aScriptInterfaces[570], &Call);
}

static void ScriptAdapter_M12Levelcontrol__Hitmanfallforward(void)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptDispatch(&g_aScriptInterfaces[571], &Call);
}

static unsigned char ScriptAdapter_Holevelcontrol__Hideoutcheckitem(uint32 rItem)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallWord(&Call, 0, (int32)rItem);
    ScriptDispatch(&g_aScriptInterfaces[572], &Call);
    return (unsigned char)Call.m_lResult;
}

static unsigned char ScriptAdapter_Holevelcontrol__Checkcustomweaponstate(uint32 rItem)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallWord(&Call, 0, (int32)rItem);
    ScriptDispatch(&g_aScriptInterfaces[573], &Call);
    return (unsigned char)Call.m_lResult;
}

static void ScriptAdapter_Holevelcontrol__Showhappysubtitle(const char * pText, float fTime)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallAddress(&Call, 0, pText);
    Call.m_aFloats[0] = fTime;
    ScriptDispatch(&g_aScriptInterfaces[574], &Call);
}

static unsigned char ScriptAdapter_Bloodtrail__Isbloodtrail(uint32 rObj)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallWord(&Call, 0, (int32)rObj);
    ScriptDispatch(&g_aScriptInterfaces[575], &Call);
    return (unsigned char)Call.m_lResult;
}

static uint32 ScriptAdapter_Bloodtrail__Getnexttrailpoint(uint32 rCurrentPoint)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallWord(&Call, 0, (int32)rCurrentPoint);
    ScriptDispatch(&g_aScriptInterfaces[576], &Call);
    return (uint32)Call.m_lResult;
}

static int ScriptAdapter_Bloodtrail__Gettrailnumber(uint32 rCurrentPoint)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallWord(&Call, 0, (int32)rCurrentPoint);
    ScriptDispatch(&g_aScriptInterfaces[577], &Call);
    return (int)Call.m_lResult;
}

static void ScriptAdapter_Bloodtrail__Deactivatetrail(uint32 rTrailPoint)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallWord(&Call, 0, (int32)rTrailPoint);
    ScriptDispatch(&g_aScriptInterfaces[578], &Call);
}

static uint32 ScriptAdapter_Cigs__Getcig(uint32 Ref, uint32 * smoke)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallWord(&Call, 0, (int32)Ref);
    ScriptCallAddress(&Call, 1, smoke);
    ScriptDispatch(&g_aScriptInterfaces[579], &Call);
    return (uint32)Call.m_lResult;
}

static void ScriptAdapter_Cigs__Freecig(uint32 Ref, uint32 r)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallWord(&Call, 0, (int32)Ref);
    ScriptCallWord(&Call, 1, (int32)r);
    ScriptDispatch(&g_aScriptInterfaces[580], &Call);
}

static uint32 ScriptAdapter_Zlist__Getrndref(uint32 Ref)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallWord(&Call, 0, (int32)Ref);
    ScriptDispatch(&g_aScriptInterfaces[581], &Call);
    return (uint32)Call.m_lResult;
}

static int ScriptAdapter_Zlist__Getcount(uint32 Ref)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallWord(&Call, 0, (int32)Ref);
    ScriptDispatch(&g_aScriptInterfaces[582], &Call);
    return (int)Call.m_lResult;
}

static uint32 ScriptAdapter_Zlist__Getref(uint32 Ref, int iNr)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallWord(&Call, 0, (int32)Ref);
    ScriptCallWord(&Call, 1, (int32)iNr);
    ScriptDispatch(&g_aScriptInterfaces[583], &Call);
    return (uint32)Call.m_lResult;
}

static int ScriptAdapter_Zlist__Getindex(uint32 Ref, uint32 rRef)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallWord(&Call, 0, (int32)Ref);
    ScriptCallWord(&Call, 1, (int32)rRef);
    ScriptDispatch(&g_aScriptInterfaces[584], &Call);
    return (int)Call.m_lResult;
}

static unsigned char ScriptAdapter_Zlist__Contains(uint32 Ref, uint32 rRef)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallWord(&Call, 0, (int32)Ref);
    ScriptCallWord(&Call, 1, (int32)rRef);
    ScriptDispatch(&g_aScriptInterfaces[585], &Call);
    return (unsigned char)Call.m_lResult;
}

static void ScriptAdapter_Zlist__Add(uint32 Ref, uint32 rGeom)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallWord(&Call, 0, (int32)Ref);
    ScriptCallWord(&Call, 1, (int32)rGeom);
    ScriptDispatch(&g_aScriptInterfaces[586], &Call);
}

static void ScriptAdapter_Zlist__Remove(uint32 Ref, uint32 rGeom)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallWord(&Call, 0, (int32)Ref);
    ScriptCallWord(&Call, 1, (int32)rGeom);
    ScriptDispatch(&g_aScriptInterfaces[587], &Call);
}

static void ScriptAdapter_Zlist__Clear(uint32 Ref)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallWord(&Call, 0, (int32)Ref);
    ScriptDispatch(&g_aScriptInterfaces[588], &Call);
}

static void ScriptAdapter_Zlist__Sendeventtolist(uint32 Ref, ZSC_EVENT ev)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallWord(&Call, 0, (int32)Ref);
    Call.m_aIntegers[1] = ev.zmsg;
    Call.m_apData[1] = ev.pData;
    ScriptDispatch(&g_aScriptInterfaces[589], &Call);
}

static void ScriptAdapter_Addlinedecay(const v3 * p1, const v3 * p2, int icolor, float secsToLive)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallAddress(&Call, 0, p1);
    ScriptCallAddress(&Call, 1, p2);
    ScriptCallWord(&Call, 2, (int32)icolor);
    Call.m_aFloats[0] = secsToLive;
    ScriptDispatch(&g_aScriptInterfaces[590], &Call);
}

static void ScriptAdapter_Addvectordecay(const v3 * p, const v3 * dir, float scale, int icolor, float secsToLive)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallAddress(&Call, 0, p);
    ScriptCallAddress(&Call, 1, dir);
    Call.m_aFloats[0] = scale;
    ScriptCallWord(&Call, 2, (int32)icolor);
    Call.m_aFloats[1] = secsToLive;
    ScriptDispatch(&g_aScriptInterfaces[591], &Call);
}

static void ScriptAdapter_Debugfunctions__Displayscriptline(uint32 rStart, uint32 rEnd, int color)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallWord(&Call, 0, (int32)rStart);
    ScriptCallWord(&Call, 1, (int32)rEnd);
    ScriptCallWord(&Call, 2, (int32)color);
    ScriptDispatch(&g_aScriptInterfaces[592], &Call);
}

static void ScriptAdapter_Debugfunctions__Displayscriptlinefrompos(const v3 * vStartPos, const v3 * vEndPos, int color)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallAddress(&Call, 0, vStartPos);
    ScriptCallAddress(&Call, 1, vEndPos);
    ScriptCallWord(&Call, 2, (int32)color);
    ScriptDispatch(&g_aScriptInterfaces[593], &Call);
}

static int ScriptAdapter_Debugfunctions__Displaypermanentscriptline(uint32 rStart, uint32 rEnd, int color)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallWord(&Call, 0, (int32)rStart);
    ScriptCallWord(&Call, 1, (int32)rEnd);
    ScriptCallWord(&Call, 2, (int32)color);
    ScriptDispatch(&g_aScriptInterfaces[594], &Call);
    return (int)Call.m_lResult;
}

static int ScriptAdapter_Debugfunctions__Displaypermanentscriptlinefrompos(const v3 * vStartPos, const v3 * vEndPos, int color)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallAddress(&Call, 0, vStartPos);
    ScriptCallAddress(&Call, 1, vEndPos);
    ScriptCallWord(&Call, 2, (int32)color);
    ScriptDispatch(&g_aScriptInterfaces[595], &Call);
    return (int)Call.m_lResult;
}

static unsigned char ScriptAdapter_Debugfunctions__Modifypermanentscriptline(int lineID, uint32 rStart, uint32 rEnd, int color)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallWord(&Call, 0, (int32)lineID);
    ScriptCallWord(&Call, 1, (int32)rStart);
    ScriptCallWord(&Call, 2, (int32)rEnd);
    ScriptCallWord(&Call, 3, (int32)color);
    ScriptDispatch(&g_aScriptInterfaces[596], &Call);
    return (unsigned char)Call.m_lResult;
}

static int ScriptAdapter_Debugfunctions__Addpermanentscripttext(uint32 rPos, int fYoffset, int color, const char * text, ...)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    char szText[SCRIPT_TEXT_SIZE];
    va_list Arguments;
    ScriptCallWord(&Call, 0, (int32)rPos);
    ScriptCallWord(&Call, 1, (int32)fYoffset);
    ScriptCallWord(&Call, 2, (int32)color);
    ScriptCallAddress(&Call, 3, text);
    va_start(Arguments, text);
    vsnprintf(szText, sizeof(szText), text, Arguments);
    va_end(Arguments);
    ScriptCallAddress(&Call, 3, szText);
    ScriptDispatch(&g_aScriptInterfaces[597], &Call);
    return (int)Call.m_lResult;
}

static unsigned char ScriptAdapter_Physics__Releasebone(int lRefToBreak, const v3 * vPos, float fRadius)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallWord(&Call, 0, (int32)lRefToBreak);
    ScriptCallAddress(&Call, 1, vPos);
    Call.m_aFloats[0] = fRadius;
    ScriptDispatch(&g_aScriptInterfaces[598], &Call);
    return (unsigned char)Call.m_lResult;
}

static unsigned char ScriptAdapter_Physics__Setvelocity(int lRefRigidBody, float fXdeg, float fYdeg, float fZdeg, const v3 * vVelocity)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallWord(&Call, 0, (int32)lRefRigidBody);
    Call.m_aFloats[0] = fXdeg;
    Call.m_aFloats[1] = fYdeg;
    Call.m_aFloats[2] = fZdeg;
    ScriptCallAddress(&Call, 1, vVelocity);
    ScriptDispatch(&g_aScriptInterfaces[599], &Call);
    return (unsigned char)Call.m_lResult;
}

static int ScriptAdapter_Item__Attachrhand(uint32 rActor, uint32 rItem)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallWord(&Call, 0, (int32)rActor);
    ScriptCallWord(&Call, 1, (int32)rItem);
    ScriptDispatch(&g_aScriptInterfaces[600], &Call);
    return (int)Call.m_lResult;
}

static int ScriptAdapter_Item__Attachlhand(uint32 rActor, uint32 rItem)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallWord(&Call, 0, (int32)rActor);
    ScriptCallWord(&Call, 1, (int32)rItem);
    ScriptDispatch(&g_aScriptInterfaces[601], &Call);
    return (int)Call.m_lResult;
}

static int ScriptAdapter_Item__Detachrhand(uint32 rActor, uint32 rItem)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallWord(&Call, 0, (int32)rActor);
    ScriptCallWord(&Call, 1, (int32)rItem);
    ScriptDispatch(&g_aScriptInterfaces[602], &Call);
    return (int)Call.m_lResult;
}

static int ScriptAdapter_Item__Detachlhand(uint32 rActor, uint32 rItem)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallWord(&Call, 0, (int32)rActor);
    ScriptCallWord(&Call, 1, (int32)rItem);
    ScriptDispatch(&g_aScriptInterfaces[603], &Call);
    return (int)Call.m_lResult;
}

static void ScriptAdapter_Item__Resetedibleitem(uint32 rItem, const v3 * rRebirthPosition)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallWord(&Call, 0, (int32)rItem);
    ScriptCallAddress(&Call, 1, rRebirthPosition);
    ScriptDispatch(&g_aScriptInterfaces[604], &Call);
}

static uint32 ScriptAdapter_Item__Getlhanditem(uint32 rActor)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallWord(&Call, 0, (int32)rActor);
    ScriptDispatch(&g_aScriptInterfaces[605], &Call);
    return (uint32)Call.m_lResult;
}

static uint32 ScriptAdapter_Item__Getrhanditem(uint32 rActor)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallWord(&Call, 0, (int32)rActor);
    ScriptDispatch(&g_aScriptInterfaces[606], &Call);
    return (uint32)Call.m_lResult;
}

static void ScriptAdapter_Item__Enablepickup(uint32 rItem, unsigned char bEnable)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallWord(&Call, 0, (int32)rItem);
    ScriptCallWord(&Call, 1, (int32)bEnable);
    ScriptDispatch(&g_aScriptInterfaces[607], &Call);
}

static int ScriptAdapter_Item__Setowner(uint32 rActor, uint32 rItem)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallWord(&Call, 0, (int32)rActor);
    ScriptCallWord(&Call, 1, (int32)rItem);
    ScriptDispatch(&g_aScriptInterfaces[608], &Call);
    return (int)Call.m_lResult;
}

static int ScriptAdapter_Item__Setownerparent(uint32 rOwner, uint32 rParent, uint32 rItem)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallWord(&Call, 0, (int32)rOwner);
    ScriptCallWord(&Call, 1, (int32)rParent);
    ScriptCallWord(&Call, 2, (int32)rItem);
    ScriptDispatch(&g_aScriptInterfaces[609], &Call);
    return (int)Call.m_lResult;
}

static uint32 ScriptAdapter_Item__Getparent(uint32 rItem)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallWord(&Call, 0, (int32)rItem);
    ScriptDispatch(&g_aScriptInterfaces[610], &Call);
    return (uint32)Call.m_lResult;
}

static uint32 ScriptAdapter_Item__Getowner(uint32 rItem)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallWord(&Call, 0, (int32)rItem);
    ScriptDispatch(&g_aScriptInterfaces[611], &Call);
    return (uint32)Call.m_lResult;
}

static void ScriptAdapter_Item__Setitemstate(uint32 rItem, int nState)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallWord(&Call, 0, (int32)rItem);
    ScriptCallWord(&Call, 1, (int32)nState);
    ScriptDispatch(&g_aScriptInterfaces[612], &Call);
}

static int ScriptAdapter_Item__Getitemstate(uint32 rItem)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallWord(&Call, 0, (int32)rItem);
    ScriptDispatch(&g_aScriptInterfaces[613], &Call);
    return (int)Call.m_lResult;
}

static unsigned char ScriptAdapter_Item__Isitemhidden(uint32 rItem)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallWord(&Call, 0, (int32)rItem);
    ScriptDispatch(&g_aScriptInterfaces[614], &Call);
    return (unsigned char)Call.m_lResult;
}

static unsigned char ScriptAdapter_Item__Isitemactive(uint32 rItem)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallWord(&Call, 0, (int32)rItem);
    ScriptDispatch(&g_aScriptInterfaces[615], &Call);
    return (unsigned char)Call.m_lResult;
}

static uint32 ScriptAdapter_Item__Sliprighthanditem(uint32 rActor)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallWord(&Call, 0, (int32)rActor);
    ScriptDispatch(&g_aScriptInterfaces[616], &Call);
    return (uint32)Call.m_lResult;
}

static uint32 ScriptAdapter_Item__Sliprighthanditemnoevent(uint32 rActor)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallWord(&Call, 0, (int32)rActor);
    ScriptDispatch(&g_aScriptInterfaces[617], &Call);
    return (uint32)Call.m_lResult;
}

static uint32 ScriptAdapter_Item__Sliplefthanditem(uint32 rActor)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallWord(&Call, 0, (int32)rActor);
    ScriptDispatch(&g_aScriptInterfaces[618], &Call);
    return (uint32)Call.m_lResult;
}

static uint32 ScriptAdapter_Item__Sliplefthanditemnoevent(uint32 rActor)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallWord(&Call, 0, (int32)rActor);
    ScriptDispatch(&g_aScriptInterfaces[619], &Call);
    return (uint32)Call.m_lResult;
}

static unsigned char ScriptAdapter_Item__Isitemcontainer(uint32 rItem)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallWord(&Call, 0, (int32)rItem);
    ScriptDispatch(&g_aScriptInterfaces[620], &Call);
    return (unsigned char)Call.m_lResult;
}

static void ScriptAdapter_Item__Insertitemincontainer(uint32 rItem, uint32 rItemContainer)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallWord(&Call, 0, (int32)rItem);
    ScriptCallWord(&Call, 1, (int32)rItemContainer);
    ScriptDispatch(&g_aScriptInterfaces[621], &Call);
}

static void ScriptAdapter_Item__Removeitemfromcontainer(uint32 rItem, uint32 rItemContainer)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallWord(&Call, 0, (int32)rItem);
    ScriptCallWord(&Call, 1, (int32)rItemContainer);
    ScriptDispatch(&g_aScriptInterfaces[622], &Call);
}

static uint32 ScriptAdapter_Item__Putlhitemtopos(uint32 rActor, const v3 * pos)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallWord(&Call, 0, (int32)rActor);
    ScriptCallAddress(&Call, 1, pos);
    ScriptDispatch(&g_aScriptInterfaces[623], &Call);
    return (uint32)Call.m_lResult;
}

static uint32 ScriptAdapter_Item__Putrhitemtopos(uint32 rActor, const v3 * pos)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallWord(&Call, 0, (int32)rActor);
    ScriptCallAddress(&Call, 1, pos);
    ScriptDispatch(&g_aScriptInterfaces[624], &Call);
    return (uint32)Call.m_lResult;
}

static unsigned char ScriptAdapter_Item__Containweapons(uint32 rItemContainer)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallWord(&Call, 0, (int32)rItemContainer);
    ScriptDispatch(&g_aScriptInterfaces[625], &Call);
    return (unsigned char)Call.m_lResult;
}

static unsigned char ScriptAdapter_Item__Containmetallicweapons(uint32 rItemContainer)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallWord(&Call, 0, (int32)rItemContainer);
    ScriptDispatch(&g_aScriptInterfaces[626], &Call);
    return (unsigned char)Call.m_lResult;
}

static unsigned char ScriptAdapter_Item__Iscontainerisempty(uint32 rItemContainer)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallWord(&Call, 0, (int32)rItemContainer);
    ScriptDispatch(&g_aScriptInterfaces[627], &Call);
    return (unsigned char)Call.m_lResult;
}

static void ScriptAdapter_Item__Setvisibletonpcs(uint32 rItem, unsigned char bValue)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallWord(&Call, 0, (int32)rItem);
    ScriptCallWord(&Call, 1, (int32)bValue);
    ScriptDispatch(&g_aScriptInterfaces[628], &Call);
}

static unsigned char ScriptAdapter_Item__Iscontainercontainsitem(uint32 rItemContainer, uint32 rItem)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallWord(&Call, 0, (int32)rItemContainer);
    ScriptCallWord(&Call, 1, (int32)rItem);
    ScriptDispatch(&g_aScriptInterfaces[629], &Call);
    return (unsigned char)Call.m_lResult;
}

static uint32 ScriptAdapter_Item__Getitemincontainer(uint32 rItemContainer, const char * pTemplateName)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallWord(&Call, 0, (int32)rItemContainer);
    ScriptCallAddress(&Call, 1, pTemplateName);
    ScriptDispatch(&g_aScriptInterfaces[630], &Call);
    return (uint32)Call.m_lResult;
}

static void ScriptAdapter_Item__Clearfooddrinkinfection(uint32 rItem)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallWord(&Call, 0, (int32)rItem);
    ScriptDispatch(&g_aScriptInterfaces[631], &Call);
}

static anim ScriptAdapter_Item__Getanim(uint32 rItem, const char * animName)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallWord(&Call, 0, (int32)rItem);
    ScriptCallAddress(&Call, 1, animName);
    ScriptDispatch(&g_aScriptInterfaces[632], &Call);
    return (anim)Call.m_lResult;
}

static int ScriptAdapter_Item__Playanimsegment(uint32 rItem, anim avhIndex, int mode, float from, float to, float speed)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallWord(&Call, 0, (int32)rItem);
    ScriptCallWord(&Call, 1, (int32)avhIndex);
    ScriptCallWord(&Call, 2, (int32)mode);
    Call.m_aFloats[0] = from;
    Call.m_aFloats[1] = to;
    Call.m_aFloats[2] = speed;
    ScriptDispatch(&g_aScriptInterfaces[633], &Call);
    return (int)Call.m_lResult;
}

static unsigned char ScriptAdapter_Item__Useitemactivateanimation(uint32 rWeapon)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallWord(&Call, 0, (int32)rWeapon);
    ScriptDispatch(&g_aScriptInterfaces[634], &Call);
    return (unsigned char)Call.m_lResult;
}

static void ScriptAdapter_Item__Setforceunpickablebyhm(uint32 rItem, unsigned char bValue)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallWord(&Call, 0, (int32)rItem);
    ScriptCallWord(&Call, 1, (int32)bValue);
    ScriptDispatch(&g_aScriptInterfaces[635], &Call);
}

static unsigned char ScriptAdapter_Item__Getforceunpickablebyhm(uint32 rItem)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallWord(&Call, 0, (int32)rItem);
    ScriptDispatch(&g_aScriptInterfaces[636], &Call);
    return (unsigned char)Call.m_lResult;
}

static void ScriptAdapter_Item__Hideitem(uint32 rItem)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallWord(&Call, 0, (int32)rItem);
    ScriptDispatch(&g_aScriptInterfaces[637], &Call);
}

static void ScriptAdapter_Item__Showitem(uint32 rItem)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallWord(&Call, 0, (int32)rItem);
    ScriptDispatch(&g_aScriptInterfaces[638], &Call);
}

static unsigned char ScriptAdapter_Item__Isitemlarge(uint32 rItem)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallWord(&Call, 0, (int32)rItem);
    ScriptDispatch(&g_aScriptInterfaces[639], &Call);
    return (unsigned char)Call.m_lResult;
}

static unsigned char ScriptAdapter_Item__Isitemcigarette(uint32 rItem)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallWord(&Call, 0, (int32)rItem);
    ScriptDispatch(&g_aScriptInterfaces[640], &Call);
    return (unsigned char)Call.m_lResult;
}

static unsigned char ScriptAdapter_Item__Hastemplate(uint32 rTemplate, uint32 rItem)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallWord(&Call, 0, (int32)rTemplate);
    ScriptCallWord(&Call, 1, (int32)rItem);
    ScriptDispatch(&g_aScriptInterfaces[641], &Call);
    return (unsigned char)Call.m_lResult;
}

static unsigned char ScriptAdapter_Item__Isitemontopofelevator(uint32 rItem)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallWord(&Call, 0, (int32)rItem);
    ScriptDispatch(&g_aScriptInterfaces[642], &Call);
    return (unsigned char)Call.m_lResult;
}

static void ScriptAdapter_Item__Setscale(uint32 rItem, float fScale)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallWord(&Call, 0, (int32)rItem);
    Call.m_aFloats[0] = fScale;
    ScriptDispatch(&g_aScriptInterfaces[643], &Call);
}

static void ScriptAdapter_Print(const char * str, ...)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    char szText[SCRIPT_TEXT_SIZE];
    va_list Arguments;
    ScriptCallAddress(&Call, 0, str);
    va_start(Arguments, str);
    vsnprintf(szText, sizeof(szText), str, Arguments);
    va_end(Arguments);
    ScriptCallAddress(&Call, 0, szText);
    ScriptDispatch(&g_aScriptInterfaces[644], &Call);
}

static void ScriptAdapter_Error(const char * str, ...)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    char szText[SCRIPT_TEXT_SIZE];
    va_list Arguments;
    ScriptCallAddress(&Call, 0, str);
    va_start(Arguments, str);
    vsnprintf(szText, sizeof(szText), str, Arguments);
    va_end(Arguments);
    ScriptCallAddress(&Call, 0, szText);
    ScriptDispatch(&g_aScriptInterfaces[645], &Call);
}

static void ScriptAdapter_Warning(const char * str, ...)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    char szText[SCRIPT_TEXT_SIZE];
    va_list Arguments;
    ScriptCallAddress(&Call, 0, str);
    va_start(Arguments, str);
    vsnprintf(szText, sizeof(szText), str, Arguments);
    va_end(Arguments);
    ScriptCallAddress(&Call, 0, szText);
    ScriptDispatch(&g_aScriptInterfaces[646], &Call);
}

static void ScriptAdapter_Zscassert(unsigned char bCond)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallWord(&Call, 0, (int32)bCond);
    ScriptDispatch(&g_aScriptInterfaces[647], &Call);
}

static float ScriptAdapter_Engine__Random(void)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptDispatch(&g_aScriptInterfaces[648], &Call);
    return Call.m_fResult;
}

static int ScriptAdapter_Engine__Randomrange(int a, int b)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallWord(&Call, 0, (int32)a);
    ScriptCallWord(&Call, 1, (int32)b);
    ScriptDispatch(&g_aScriptInterfaces[649], &Call);
    return (int)Call.m_lResult;
}

static float ScriptAdapter_Engine__Gettime(void)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptDispatch(&g_aScriptInterfaces[650], &Call);
    return Call.m_fResult;
}

static uint32 ScriptAdapter_Engine__Getsceneval(const char * name)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallAddress(&Call, 0, name);
    ScriptDispatch(&g_aScriptInterfaces[651], &Call);
    return (uint32)Call.m_lResult;
}

static void ScriptAdapter_Engine__Setsceneval(const char * name, uint32 rValue)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallAddress(&Call, 0, name);
    ScriptCallWord(&Call, 1, (int32)rValue);
    ScriptDispatch(&g_aScriptInterfaces[652], &Call);
}

static unsigned char ScriptAdapter_Engine__Localeexists(const char * sString)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallAddress(&Call, 0, sString);
    ScriptDispatch(&g_aScriptInterfaces[653], &Call);
    return (unsigned char)Call.m_lResult;
}

static unsigned char ScriptAdapter_Engine__Isvalidvector(const v3 * v)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallAddress(&Call, 0, v);
    ScriptDispatch(&g_aScriptInterfaces[654], &Call);
    return (unsigned char)Call.m_lResult;
}

static void ScriptAdapter_Scene__Setobjectposition(uint32 rObj, float x, float y, float z)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallWord(&Call, 0, (int32)rObj);
    Call.m_aFloats[0] = x;
    Call.m_aFloats[1] = y;
    Call.m_aFloats[2] = z;
    ScriptDispatch(&g_aScriptInterfaces[655], &Call);
}

static void ScriptAdapter_Scene__Setobjectpositionv3(uint32 rObj, const v3 * pos)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallWord(&Call, 0, (int32)rObj);
    ScriptCallAddress(&Call, 1, pos);
    ScriptDispatch(&g_aScriptInterfaces[656], &Call);
}

static void ScriptAdapter_Scene__Getobjectposition(v3 *pResult, uint32 rObj)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallAddress(&Call, 0, pResult);
    ScriptCallWord(&Call, 1, (int32)rObj);
    ScriptDispatch(&g_aScriptInterfaces[657], &Call);
}

static int ScriptAdapter_Scene__Getgeomsinsidebox(uint32 rBox, uint32 * GeomArray, int capacity, unsigned char bStatic, unsigned char bDynamic)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallWord(&Call, 0, (int32)rBox);
    ScriptCallAddress(&Call, 1, GeomArray);
    ScriptCallWord(&Call, 2, (int32)capacity);
    ScriptCallWord(&Call, 3, (int32)bStatic);
    ScriptCallWord(&Call, 4, (int32)bDynamic);
    ScriptDispatch(&g_aScriptInterfaces[658], &Call);
    return (int)Call.m_lResult;
}

static int ScriptAdapter_Scene__Getactorsinbox(uint32 rBox, uint32 * ActorArray, int capacity)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallWord(&Call, 0, (int32)rBox);
    ScriptCallAddress(&Call, 1, ActorArray);
    ScriptCallWord(&Call, 2, (int32)capacity);
    ScriptDispatch(&g_aScriptInterfaces[659], &Call);
    return (int)Call.m_lResult;
}

static unsigned char ScriptAdapter_Scene__Isbox(uint32 rBox)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallWord(&Call, 0, (int32)rBox);
    ScriptDispatch(&g_aScriptInterfaces[660], &Call);
    return (unsigned char)Call.m_lResult;
}

static unsigned char ScriptAdapter_Scene__Isposinsidebox(uint32 rBox, const v3 * pos)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallWord(&Call, 0, (int32)rBox);
    ScriptCallAddress(&Call, 1, pos);
    ScriptDispatch(&g_aScriptInterfaces[661], &Call);
    return (unsigned char)Call.m_lResult;
}

static void ScriptAdapter_Scene__Getposinbox(v3 *pResult, uint32 rBox)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallAddress(&Call, 0, pResult);
    ScriptCallWord(&Call, 1, (int32)rBox);
    ScriptDispatch(&g_aScriptInterfaces[662], &Call);
}

static void ScriptAdapter_Scene__Setscale(uint32 rBox, float x, float y, float z)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallWord(&Call, 0, (int32)rBox);
    Call.m_aFloats[0] = x;
    Call.m_aFloats[1] = y;
    Call.m_aFloats[2] = z;
    ScriptDispatch(&g_aScriptInterfaces[663], &Call);
}

static unsigned char ScriptAdapter_Scene__Objecthascontroller(uint32 geom, const char * name)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallWord(&Call, 0, (int32)geom);
    ScriptCallAddress(&Call, 1, name);
    ScriptDispatch(&g_aScriptInterfaces[664], &Call);
    return (unsigned char)Call.m_lResult;
}

static uint32 ScriptAdapter_Scene__Getcontrolleronobject(uint32 geom, const char * name)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallWord(&Call, 0, (int32)geom);
    ScriptCallAddress(&Call, 1, name);
    ScriptDispatch(&g_aScriptInterfaces[665], &Call);
    return (uint32)Call.m_lResult;
}

static float ScriptAdapter_Scene__Getdistancebetweenobjects(uint32 object1, uint32 object2)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallWord(&Call, 0, (int32)object1);
    ScriptCallWord(&Call, 1, (int32)object2);
    ScriptDispatch(&g_aScriptInterfaces[666], &Call);
    return Call.m_fResult;
}

static float ScriptAdapter_Scene__Getdistbetweenobjectandpos(uint32 object1, const v3 * vPos)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallWord(&Call, 0, (int32)object1);
    ScriptCallAddress(&Call, 1, vPos);
    ScriptDispatch(&g_aScriptInterfaces[667], &Call);
    return Call.m_fResult;
}

static float ScriptAdapter_Scene__Getdistbetweenobjectandpos2D(uint32 object1, const v3 * vPos)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallWord(&Call, 0, (int32)object1);
    ScriptCallAddress(&Call, 1, vPos);
    ScriptDispatch(&g_aScriptInterfaces[668], &Call);
    return Call.m_fResult;
}

static int ScriptAdapter_Scene__Getnumofaccessdenies(uint32 rFriskBox, uint32 rFriskTarget)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallWord(&Call, 0, (int32)rFriskBox);
    ScriptCallWord(&Call, 1, (int32)rFriskTarget);
    ScriptDispatch(&g_aScriptInterfaces[669], &Call);
    return (int)Call.m_lResult;
}

static void ScriptAdapter_Scene__Makeinactive(uint32 rObj)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallWord(&Call, 0, (int32)rObj);
    ScriptDispatch(&g_aScriptInterfaces[670], &Call);
}

static void ScriptAdapter_Scene__Makeactive(uint32 rObj)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallWord(&Call, 0, (int32)rObj);
    ScriptDispatch(&g_aScriptInterfaces[671], &Call);
}

static int ScriptAdapter_Scene__Getdoorstatus(uint32 rDoor)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallWord(&Call, 0, (int32)rDoor);
    ScriptDispatch(&g_aScriptInterfaces[672], &Call);
    return (int)Call.m_lResult;
}

static uint32 ScriptAdapter_Scene__Getparent(uint32 rGeom)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallWord(&Call, 0, (int32)rGeom);
    ScriptDispatch(&g_aScriptInterfaces[673], &Call);
    return (uint32)Call.m_lResult;
}

static unsigned char ScriptAdapter_Scene__Isshattered(uint32 rShatterGroup)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallWord(&Call, 0, (int32)rShatterGroup);
    ScriptDispatch(&g_aScriptInterfaces[674], &Call);
    return (unsigned char)Call.m_lResult;
}

static unsigned char ScriptAdapter_Scene__Isground(uint32 rGeom)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallWord(&Call, 0, (int32)rGeom);
    ScriptDispatch(&g_aScriptInterfaces[675], &Call);
    return (unsigned char)Call.m_lResult;
}

static unsigned char ScriptAdapter_Scene__Setnoiselevel(uint32 rRoom, int iNoiseLevel)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallWord(&Call, 0, (int32)rRoom);
    ScriptCallWord(&Call, 1, (int32)iNoiseLevel);
    ScriptDispatch(&g_aScriptInterfaces[676], &Call);
    return (unsigned char)Call.m_lResult;
}

static int ScriptAdapter_Scene__Getnoiselevel(uint32 rRoom)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallWord(&Call, 0, (int32)rRoom);
    ScriptDispatch(&g_aScriptInterfaces[677], &Call);
    return (int)Call.m_lResult;
}

static unsigned char ScriptAdapter_Scene__Getisinoutsidelocation(uint32 rGeom)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallWord(&Call, 0, (int32)rGeom);
    ScriptDispatch(&g_aScriptInterfaces[678], &Call);
    return (unsigned char)Call.m_lResult;
}

static int ScriptAdapter_Audio__Playsound2D(int ResourceId)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallWord(&Call, 0, (int32)ResourceId);
    ScriptDispatch(&g_aScriptInterfaces[679], &Call);
    return (int)Call.m_lResult;
}

static int ScriptAdapter_Audio__Playsound3D(int ResourceId, int lGeomRef)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallWord(&Call, 0, (int32)ResourceId);
    ScriptCallWord(&Call, 1, (int32)lGeomRef);
    ScriptDispatch(&g_aScriptInterfaces[680], &Call);
    return (int)Call.m_lResult;
}

static int ScriptAdapter_Audio__Playlocaleresource2D(const char * localeId)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallAddress(&Call, 0, localeId);
    ScriptDispatch(&g_aScriptInterfaces[681], &Call);
    return (int)Call.m_lResult;
}

static int ScriptAdapter_Audio__Getlocaleresource(const char * localeId)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallAddress(&Call, 0, localeId);
    ScriptDispatch(&g_aScriptInterfaces[682], &Call);
    return (int)Call.m_lResult;
}

static void ScriptAdapter_Audio__Setnotifytarget(uint32 rTarget, int lSourceRef)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallWord(&Call, 0, (int32)rTarget);
    ScriptCallWord(&Call, 1, (int32)lSourceRef);
    ScriptDispatch(&g_aScriptInterfaces[683], &Call);
}

static float ScriptAdapter_Audio__Getplayposition(int lSourceRef)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallWord(&Call, 0, (int32)lSourceRef);
    ScriptDispatch(&g_aScriptInterfaces[684], &Call);
    return Call.m_fResult;
}

static float ScriptAdapter_Audio__Gettimeleft(int lSourceRef)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallWord(&Call, 0, (int32)lSourceRef);
    ScriptDispatch(&g_aScriptInterfaces[685], &Call);
    return Call.m_fResult;
}

static void ScriptAdapter_Audio__Stopsound(int lSourceRef)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallWord(&Call, 0, (int32)lSourceRef);
    ScriptDispatch(&g_aScriptInterfaces[686], &Call);
}

static void ScriptAdapter_Audio__Setvolume(int lSourceRef, float fVolume)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallWord(&Call, 0, (int32)lSourceRef);
    Call.m_aFloats[0] = fVolume;
    ScriptDispatch(&g_aScriptInterfaces[687], &Call);
}

static uint32 ScriptAdapter_Audio__Getsndobjsoundobjectref(uint32 rSndObj)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallWord(&Call, 0, (int32)rSndObj);
    ScriptDispatch(&g_aScriptInterfaces[688], &Call);
    return (uint32)Call.m_lResult;
}

static void ScriptAdapter_Audio__Setsoundobjectautodelete(uint32 rSoundObjectRef, unsigned char bAutoDelete)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallWord(&Call, 0, (int32)rSoundObjectRef);
    ScriptCallWord(&Call, 1, (int32)bAutoDelete);
    ScriptDispatch(&g_aScriptInterfaces[689], &Call);
}

static void ScriptAdapter_Math__Vset(v3 * v, float x, float y, float z)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallAddress(&Call, 0, v);
    Call.m_aFloats[0] = x;
    Call.m_aFloats[1] = y;
    Call.m_aFloats[2] = z;
    ScriptDispatch(&g_aScriptInterfaces[690], &Call);
}

static void ScriptAdapter_Math__Vcpy(v3 * dest, const v3 * src)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallAddress(&Call, 0, dest);
    ScriptCallAddress(&Call, 1, src);
    ScriptDispatch(&g_aScriptInterfaces[691], &Call);
}

static void ScriptAdapter_Math__Vscalar(v3 * vRes, const v3 * v1, float scale)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallAddress(&Call, 0, vRes);
    ScriptCallAddress(&Call, 1, v1);
    Call.m_aFloats[0] = scale;
    ScriptDispatch(&g_aScriptInterfaces[692], &Call);
}

static void ScriptAdapter_Math__Vaddscalar(v3 * vRes, const v3 * v1, const v3 * v2, float scale)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallAddress(&Call, 0, vRes);
    ScriptCallAddress(&Call, 1, v1);
    ScriptCallAddress(&Call, 2, v2);
    Call.m_aFloats[0] = scale;
    ScriptDispatch(&g_aScriptInterfaces[693], &Call);
}

static float ScriptAdapter_Math__Vdist(const v3 * p1, const v3 * p2)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallAddress(&Call, 0, p1);
    ScriptCallAddress(&Call, 1, p2);
    ScriptDispatch(&g_aScriptInterfaces[694], &Call);
    return Call.m_fResult;
}

static void ScriptAdapter_Math__Vsub(v3 * vRes, const v3 * p1, const v3 * p2)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallAddress(&Call, 0, vRes);
    ScriptCallAddress(&Call, 1, p1);
    ScriptCallAddress(&Call, 2, p2);
    ScriptDispatch(&g_aScriptInterfaces[695], &Call);
}

static void ScriptAdapter_Math__Vadd(v3 * vRes, const v3 * p1, const v3 * p2)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallAddress(&Call, 0, vRes);
    ScriptCallAddress(&Call, 1, p1);
    ScriptCallAddress(&Call, 2, p2);
    ScriptDispatch(&g_aScriptInterfaces[696], &Call);
}

static void ScriptAdapter_Math__Vneg(v3 * vRes)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallAddress(&Call, 0, vRes);
    ScriptDispatch(&g_aScriptInterfaces[697], &Call);
}

static void ScriptAdapter_Math__Vreset(v3 * vRes)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallAddress(&Call, 0, vRes);
    ScriptDispatch(&g_aScriptInterfaces[698], &Call);
}

static float ScriptAdapter_Math__Vdot(const v3 * v1, const v3 * v2)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallAddress(&Call, 0, v1);
    ScriptCallAddress(&Call, 1, v2);
    ScriptDispatch(&g_aScriptInterfaces[699], &Call);
    return Call.m_fResult;
}

static float ScriptAdapter_Math__Vlen(const v3 * vect)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallAddress(&Call, 0, vect);
    ScriptDispatch(&g_aScriptInterfaces[700], &Call);
    return Call.m_fResult;
}

static float ScriptAdapter_Math__Vnorm(v3 * vect)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallAddress(&Call, 0, vect);
    ScriptDispatch(&g_aScriptInterfaces[701], &Call);
    return Call.m_fResult;
}

static void ScriptAdapter_Math__Vpul(v3 * vres, const v3 * v0, const v3 * v1, float t)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallAddress(&Call, 0, vres);
    ScriptCallAddress(&Call, 1, v0);
    ScriptCallAddress(&Call, 2, v1);
    Call.m_aFloats[0] = t;
    ScriptDispatch(&g_aScriptInterfaces[702], &Call);
}

static float ScriptAdapter_Math__Sqrt(float x)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    Call.m_aFloats[0] = x;
    ScriptDispatch(&g_aScriptInterfaces[703], &Call);
    return Call.m_fResult;
}

static void ScriptAdapter_Math__Vrot(v3 * dir, const v3 * vAxis)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallAddress(&Call, 0, dir);
    ScriptCallAddress(&Call, 1, vAxis);
    ScriptDispatch(&g_aScriptInterfaces[704], &Call);
}

static unsigned char ScriptAdapter_Istring__Isnameequal(uint32 rObject, const char * sString)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallWord(&Call, 0, (int32)rObject);
    ScriptCallAddress(&Call, 1, sString);
    ScriptDispatch(&g_aScriptInterfaces[705], &Call);
    return (unsigned char)Call.m_lResult;
}

static unsigned char ScriptAdapter_Istring__Isnamecontains(uint32 rObject, const char * sSubString)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallWord(&Call, 0, (int32)rObject);
    ScriptCallAddress(&Call, 1, sSubString);
    ScriptDispatch(&g_aScriptInterfaces[706], &Call);
    return (unsigned char)Call.m_lResult;
}

static unsigned char ScriptAdapter_Istring__Isempty(const char * a)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallAddress(&Call, 0, a);
    ScriptDispatch(&g_aScriptInterfaces[707], &Call);
    return (unsigned char)Call.m_lResult;
}

static unsigned char ScriptAdapter_Pathfinder__Isvectinside(const v3 * vIn)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallAddress(&Call, 0, vIn);
    ScriptDispatch(&g_aScriptInterfaces[708], &Call);
    return (unsigned char)Call.m_lResult;
}

static unsigned char ScriptAdapter_Pathfinder__Isposinside(float x, float y, float z)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    Call.m_aFloats[0] = x;
    Call.m_aFloats[1] = y;
    Call.m_aFloats[2] = z;
    ScriptDispatch(&g_aScriptInterfaces[709], &Call);
    return (unsigned char)Call.m_lResult;
}

static void ScriptAdapter_Pathfinder__Getsearchposaroundpos(v3 *pResult, const v3 * center, float radius, int nPositions, int posNr)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallAddress(&Call, 0, pResult);
    ScriptCallAddress(&Call, 1, center);
    Call.m_aFloats[0] = radius;
    ScriptCallWord(&Call, 2, (int32)nPositions);
    ScriptCallWord(&Call, 3, (int32)posNr);
    ScriptDispatch(&g_aScriptInterfaces[710], &Call);
}

static void ScriptAdapter_Pathfinder__Getposaroundpos(v3 *pResult, const v3 * pos, float radius)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallAddress(&Call, 0, pResult);
    ScriptCallAddress(&Call, 1, pos);
    Call.m_aFloats[0] = radius;
    ScriptDispatch(&g_aScriptInterfaces[711], &Call);
}

static void ScriptAdapter_Pathfinder__Getentitypos(v3 *pResult, uint32 rActor)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallAddress(&Call, 0, pResult);
    ScriptCallWord(&Call, 1, (int32)rActor);
    ScriptDispatch(&g_aScriptInterfaces[712], &Call);
}

static void ScriptAdapter_Pathfinder__Getclosestwallpos(v3 *pResult, uint32 rActor, const v3 * vDest)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallAddress(&Call, 0, pResult);
    ScriptCallWord(&Call, 1, (int32)rActor);
    ScriptCallAddress(&Call, 2, vDest);
    ScriptDispatch(&g_aScriptInterfaces[713], &Call);
}

static void ScriptAdapter_Pathfinder__Teleportboid(uint32 rActor, const v3 * pos)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallWord(&Call, 0, (int32)rActor);
    ScriptCallAddress(&Call, 1, pos);
    ScriptDispatch(&g_aScriptInterfaces[714], &Call);
}

static unsigned char ScriptAdapter_Pathfinder__Iswallbetweenpoints(const v3 * vPos, const v3 * vPos2)
{
    ScriptCall Call;
    memset(&Call, 0, sizeof(Call));
    ScriptCallAddress(&Call, 0, vPos);
    ScriptCallAddress(&Call, 1, vPos2);
    ScriptDispatch(&g_aScriptInterfaces[715], &Call);
    return (unsigned char)Call.m_lResult;
}

static const uint8 s_aTypes_Zcar__Moveto[] = {SCRIPT_TYPE_WORD, SCRIPT_TYPE_POINTER, SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Zcar__Setspeedmultiplier[] = {SCRIPT_TYPE_WORD, SCRIPT_TYPE_FLOAT, SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Zcar__Settargetspeedmultiplier[] = {SCRIPT_TYPE_WORD, SCRIPT_TYPE_FLOAT, SCRIPT_TYPE_FLOAT, SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Zcar__Getpathendpoint[] = {SCRIPT_TYPE_POINTER, SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Zcar__Getpathstartpoint[] = {SCRIPT_TYPE_POINTER, SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Zcar__Setpath[] = {SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Zcar__Getposobj[] = {SCRIPT_TYPE_WORD, SCRIPT_TYPE_POINTER, SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Zcar__Attachactortoseat[] = {SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Zcar__Detachactorfromseat[] = {SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Zcar__Stop[] = {SCRIPT_TYPE_WORD, SCRIPT_TYPE_FLOAT, SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Zcar__Tempstop[] = {SCRIPT_TYPE_WORD, SCRIPT_TYPE_FLOAT, SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Zcar__Continue_[] = {SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Zcar__Hithitman[] = {SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Zcar__Setcarposdir[] = {SCRIPT_TYPE_WORD, SCRIPT_TYPE_POINTER, SCRIPT_TYPE_POINTER, SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Zlink__Stopallanims[] = {SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Zlink__Stopubanims[] = {SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Zlink__Getanim[] = {SCRIPT_TYPE_WORD, SCRIPT_TYPE_POINTER, SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Zlink__Checkanimrunning[] = {SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Zlink__Getnumberofframes[] = {SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Zlink__Playanimsegment[] = {SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD, SCRIPT_TYPE_FLOAT, SCRIPT_TYPE_FLOAT, SCRIPT_TYPE_FLOAT, SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Zlink__Canplayanim[] = {SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Zlink__Canplayanimsegment[] = {SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD, SCRIPT_TYPE_FLOAT, SCRIPT_TYPE_FLOAT, SCRIPT_TYPE_FLOAT, SCRIPT_TYPE_FLOAT, SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Zlink__Playaniminterpolated[] = {SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD, SCRIPT_TYPE_POINTER, SCRIPT_TYPE_POINTER, SCRIPT_TYPE_FLOAT, SCRIPT_TYPE_FLOAT, SCRIPT_TYPE_FLOAT, SCRIPT_TYPE_FLOAT, SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Zlink__Setactiveanimdest[] = {SCRIPT_TYPE_WORD, SCRIPT_TYPE_POINTER, SCRIPT_TYPE_POINTER, SCRIPT_TYPE_FLOAT, SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Zlink__Getactiveanimdest[] = {SCRIPT_TYPE_WORD, SCRIPT_TYPE_POINTER, SCRIPT_TYPE_POINTER, SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Zlink__Lockfacing[] = {SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Zlink__Getmetakeyframenr[] = {SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Zlink__Getmetakeynrframenr[] = {SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Zlink__Getanimendpoint[] = {SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD, SCRIPT_TYPE_POINTER, SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Zlink__Getmetakeyframenrfrommetastring[] = {SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD, SCRIPT_TYPE_POINTER, SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Zlink__Setholdweaponubanim[] = {SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Zhm3Actor__Setblinking[] = {SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Zhm3Actor__Initmapicon[] = {SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Zhm3Actor__Forceshowmapicon[] = {SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Zhm3Actor__Die[] = {SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Zhm3Actor__Initializehitpoints[] = {SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Zhm3Actor__Sethitpoints[] = {SCRIPT_TYPE_WORD, SCRIPT_TYPE_FLOAT, SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Zhm3Actor__Setcharactertype[] = {SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Zhm3Actor__Getcharactertype[] = {SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Zhm3Actor__Changemapiconandcharactertype[] = {SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Zhm3Actor__Removefrommap[] = {SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Zhm3Actor__Gethitpoints[] = {SCRIPT_TYPE_WORD, SCRIPT_TYPE_FLOAT};
static const uint8 s_aTypes_Zhm3Actor__Takedamage[] = {SCRIPT_TYPE_WORD, SCRIPT_TYPE_FLOAT, SCRIPT_TYPE_FLOAT};
static const uint8 s_aTypes_Zhm3Actor__Setleavebloodtrail[] = {SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Zhm3Actor__Setvisionrangesandfovs[] = {SCRIPT_TYPE_WORD, SCRIPT_TYPE_FLOAT, SCRIPT_TYPE_FLOAT, SCRIPT_TYPE_FLOAT, SCRIPT_TYPE_FLOAT, SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Zhm3Actor__Setvisionrangeandfov[] = {SCRIPT_TYPE_WORD, SCRIPT_TYPE_FLOAT, SCRIPT_TYPE_FLOAT, SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Zhm3Actor__Setmood[] = {SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD, SCRIPT_TYPE_FLOAT, SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Zhm3Actor__Gettension[] = {SCRIPT_TYPE_WORD, SCRIPT_TYPE_FLOAT};
static const uint8 s_aTypes_Zhm3Actor__Settension[] = {SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Zhm3Actor__Increasetension[] = {SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD, SCRIPT_TYPE_FLOAT, SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Zhm3Actor__Releasetension[] = {SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Zhm3Actor__Getmaxneed[] = {SCRIPT_TYPE_WORD, SCRIPT_TYPE_FLOAT, SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Zhm3Actor__Setneed[] = {SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD, SCRIPT_TYPE_FLOAT, SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Zhm3Actor__Setneedtime[] = {SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD, SCRIPT_TYPE_FLOAT, SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Zhm3Actor__Getneed[] = {SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD, SCRIPT_TYPE_FLOAT};
static const uint8 s_aTypes_Zhm3Actor__Lockubanim[] = {SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Zhm3Actor__Enableubholdanims[] = {SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Zhm3Actor__Disableubholdanims[] = {SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Zhm3Actor__Enableubholdanim[] = {SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Zhm3Actor__Isubanimlocked[] = {SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Zhm3Actor__Setscriptubanim[] = {SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Zhm3Actor__Resetscriptubanim[] = {SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Zhm3Actor__Playscriptubanim[] = {SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Zhm3Actor__Playscriptubanimloop[] = {SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Zhm3Actor__Stopscriptubanimplay[] = {SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Zhm3Actor__Hasrunningubanim[] = {SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Zhm3Actor__Setweapontemplate[] = {SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Zhm3Actor__Getweapontemplate[] = {SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Zhm3Actor__Setweapon[] = {SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Zhm3Actor__Resetweapon[] = {SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Zhm3Actor__Getweapon[] = {SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Zhm3Actor__Setammoinweapon[] = {SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Zhm3Actor__Pullweapon[] = {SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Zhm3Actor__Ownsownweapon[] = {SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Zhm3Actor__Isweapondrawn[] = {SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Zhm3Actor__Currentweaponcanbeholstered[] = {SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Zhm3Actor__Holsterweapon[] = {SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Zhm3Actor__Isholdingitem[] = {SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Zhm3Actor__Hasfreehand[] = {SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Zhm3Actor__Islinkactionrunning[] = {SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Zhm3Actor__Putiteminrightpocket[] = {SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Zhm3Actor__Putiteminleftpocket[] = {SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Zhm3Actor__Pullitemfromrightpocket[] = {SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Zhm3Actor__Pullitemfromleftpocket[] = {SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Zhm3Actor__Setisholdingshootableiteml[] = {SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Zhm3Actor__Setisholdingshootableitemr[] = {SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Zhm3Actor__Makeitemvisible[] = {SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Zhm3Actor__Makeiteminvisible[] = {SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Zhm3Actor__Makeactorvisible[] = {SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Zhm3Actor__Makeactorinvisible[] = {SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Zhm3Actor__Removedecal[] = {SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Zhm3Actor__Setvisibletypes[] = {SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Zhm3Actor__Getvisibletypes[] = {SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Zhm3Actor__Setseerblind[] = {SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Zhm3Actor__Disablevision[] = {SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Zhm3Actor__Enablevision[] = {SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Zhm3Actor__Disablepickupclothes[] = {SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Zhm3Actor__Enablepickupclothes[] = {SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Zhm3Actor__Getvisibleprojectileweapons[] = {SCRIPT_TYPE_WORD, SCRIPT_TYPE_POINTER, SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Zhm3Actor__Isitemedible[] = {SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Zhm3Actor__Isitemdrinkable[] = {SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Zhm3Actor__Getitemnumbitestotal[] = {SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Zhm3Actor__Getitemnumbites[] = {SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Zhm3Actor__Removeitembite[] = {SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Zhm3Actor__Restoreitembites[] = {SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Zhm3Actor__Getiteminfectiontype[] = {SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Zhm3Actor__Aimweaponatgeom[] = {SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD, SCRIPT_TYPE_FLOAT, SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Zhm3Actor__Aimweaponatpos[] = {SCRIPT_TYPE_WORD, SCRIPT_TYPE_POINTER, SCRIPT_TYPE_FLOAT, SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Zhm3Actor__Fireweapon[] = {SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD, SCRIPT_TYPE_FLOAT, SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Zhm3Actor__Playfireweaponsound[] = {SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Zhm3Actor__M12_Albinofireweapon[] = {SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD, SCRIPT_TYPE_FLOAT, SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Zhm3Actor__Triggerweaponpush[] = {SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Zhm3Actor__Isaiminposition[] = {SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Zhm3Actor__Isaimingattarget[] = {SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD, SCRIPT_TYPE_FLOAT, SCRIPT_TYPE_POINTER, SCRIPT_TYPE_POINTER, SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Zhm3Actor__Reloadweapon[] = {SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Zhm3Actor__Numberofshotsleft[] = {SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Zhm3Actor__Isbodyknownandunchanged[] = {SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Zhm3Actor__Registerdeadbody[] = {SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Zhm3Actor__Isobjectvisible[] = {SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Zhm3Actor__Objectisinfront[] = {SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Zhm3Actor__Chkcolibeforeactor[] = {SCRIPT_TYPE_WORD, SCRIPT_TYPE_FLOAT, SCRIPT_TYPE_FLOAT, SCRIPT_TYPE_POINTER, SCRIPT_TYPE_FLOAT};
static const uint8 s_aTypes_Zhm3Actor__Isitemininventory[] = {SCRIPT_TYPE_WORD, SCRIPT_TYPE_POINTER, SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Zhm3Actor__Additemtoinventory[] = {SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Zhm3Actor__Removeitemfrominventory[] = {SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Zhm3Actor__Dumpinventorytoground[] = {SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Zhm3Actor__Undress[] = {SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Zhm3Actor__Dress[] = {SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Zhm3Actor__Dialoglisten[] = {SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Zhm3Actor__Dialogtalk[] = {SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Zhm3Actor__Throwknifeatref[] = {SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Zhm3Actor__Findsitdowngeom[] = {SCRIPT_TYPE_WORD, SCRIPT_TYPE_POINTER, SCRIPT_TYPE_POINTER, SCRIPT_TYPE_POINTER, SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Zhm3Actor__Sitdown[] = {SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Zhm3Actor__Sitdowninstant[] = {SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Zhm3Actor__Movechairifapplicable[] = {SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Zhm3Actor__Movechair[] = {SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Zhm3Actor__Situp[] = {SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Zhm3Actor__Findliedowngeom[] = {SCRIPT_TYPE_WORD, SCRIPT_TYPE_POINTER, SCRIPT_TYPE_POINTER, SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Zhm3Actor__Liedown[] = {SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Zhm3Actor__Findlightswitch[] = {SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Zhm3Actor__Togglelightswitch[] = {SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Zhm3Actor__Getlightswitchstate[] = {SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Zhm3Actor__Getbodyposition[] = {SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Zhm3Actor__Setbodyposition[] = {SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Zhm3Actor__Setbodypositionunknown[] = {SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Zhm3Actor__Setbodypositionnormal[] = {SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Zhm3Actor__Sethmescort[] = {SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Zhm3Actor__Gethmescort[] = {SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Zhm3Actor__Playsound[] = {SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Zhm3Actor__Isweaponallowed[] = {SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Zhm3Actor__Isweaponfoundathitman[] = {SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Zhm3Actor__Transferhitmanweaponstoactor[] = {SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Zhm3Actor__Isonback[] = {SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Zhm3Actor__Setneardeath[] = {SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Zhm3Actor__Dropbloodstain[] = {SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Zhm3Actor__Activatebloodspurt[] = {SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD, SCRIPT_TYPE_POINTER, SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Zhm3Actor__Wantbloodstain[] = {SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Zhm3Actor__Setwantbloodonhit[] = {SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Zhm3Actor__Isactor[] = {SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Zhm3Actor__Ishitmandraggingactor[] = {SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Zhm3Actor__Iswearingclothes[] = {SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Zhm3Actor__Getoriginalsuit[] = {SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Zhm3Actor__Getflankingpos[] = {SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD, SCRIPT_TYPE_POINTER, SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Zhm3Actor__Getbodycheckposdir[] = {SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD, SCRIPT_TYPE_POINTER, SCRIPT_TYPE_POINTER, SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Zhm3Actor__Getposonpath[] = {SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD, SCRIPT_TYPE_FLOAT, SCRIPT_TYPE_POINTER, SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Zhm3Actor__Blowhitmandisguise[] = {SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Zhm3Actor__Generateaudioevent[] = {SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Zhm3Actor__Playactorspeech[] = {SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Zhm3Actor__Playresourceasspeech[] = {SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Zhm3Actor__Playlocaleresourceasspeech[] = {SCRIPT_TYPE_WORD, SCRIPT_TYPE_POINTER, SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Zhm3Actor__Getlocalesoundresource[] = {SCRIPT_TYPE_WORD, SCRIPT_TYPE_POINTER, SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Zhm3Actor__Playrandomlocaleresourceasspeech[] = {SCRIPT_TYPE_WORD, SCRIPT_TYPE_POINTER, SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Zhm3Actor__Isspeechplaying[] = {SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Zhm3Actor__Stopspeech[] = {SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Zhm3Actor__Bite[] = {SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD, SCRIPT_TYPE_POINTER, SCRIPT_TYPE_POINTER, SCRIPT_TYPE_FLOAT, SCRIPT_TYPE_FLOAT, SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Zhm3Actor__Punch[] = {SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Zhm3Actor__Stungunattack[] = {SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Zhm3Actor__Activaterigidbody[] = {SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Zhm3Actor__Userigidbodyonpush[] = {SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Zhm3Actor__Useubragdoll[] = {SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Zhm3Actor__Dragbody[] = {SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Zhm3Actor__Actorbeingpushed[] = {SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Zhm3Actor__Isactorbeingkilled[] = {SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Zhm3Actor__Changeintobodybag[] = {SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Zhm3Actor__Isbodybag[] = {SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Zhm3Actor__Maybebodybagged[] = {SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Zhm3Actor__Setmaybebodybagged[] = {SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Zhm3Actor__Setignorehelprequests[] = {SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Zhm3Actor__Setissearching[] = {SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Zhm3Actor__Disabledrag[] = {SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Zhm3Actor__Getnumberofavailableragdolls[] = {SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Zhm3Actor__Setactorspecies[] = {SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Zhm3Actor__Sendeventtoactorswithinbox[] = {SCRIPT_TYPE_WORD, SCRIPT_TYPE_WIDE, SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Zhm3Actor__Playanimwithcamerabone[] = {SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Zhm3Actor__Findclosestcharactertype[] = {SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD, SCRIPT_TYPE_POINTER, SCRIPT_TYPE_FLOAT, SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Zhm3Actor__Disableragdollanddieanim[] = {SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Zhm3Actor__Dummy[] = {SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Zhm3Actor__Repairutilbox[] = {SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Zhm3Actor__Terminatecurrentlnkaction[] = {SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Zhm3Actor__Getsecuritydeviceloopingsound[] = {SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Zhm3Actor__Getsecuritydeviceweaponfoundsound[] = {SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Zhm3Actor__Activateragdollnextframe[] = {SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Zhm3Actor__Activateragdoll[] = {SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Zhm3Actor__Hitragdoll[] = {SCRIPT_TYPE_WORD, SCRIPT_TYPE_POINTER, SCRIPT_TYPE_POINTER, SCRIPT_TYPE_FLOAT, SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Zhm3Actor__Ishitmanvisible[] = {SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Zhm3Actor__Setignoredisguise[] = {SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Zhm3Actor__Isignoredisguise[] = {SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Zhm3Actor__Canplayanimpf[] = {SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Zhm3Actor__Setposdiractor[] = {SCRIPT_TYPE_WORD, SCRIPT_TYPE_POINTER, SCRIPT_TYPE_POINTER, SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Zhm3Actor__Calculatestopdistancetoavoidobstacle[] = {SCRIPT_TYPE_WORD, SCRIPT_TYPE_FLOAT};
static const uint8 s_aTypes_Zhm3Actor__Setinterruptable[] = {SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Zhm3Actor__Positionlock[] = {SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Zhm3Actor__Positionunlock[] = {SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Zhm3Actor__Isanimubanim[] = {SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Zhm3Actor__Getangletoactor2[] = {SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD, SCRIPT_TYPE_FLOAT};
static const uint8 s_aTypes_Zhm3Actor__Addmouthemitter[] = {SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Zhm3Actor__Removemouthemitter[] = {SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Zhm3Actor__Onpickupitem[] = {SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Zhm3Actor__Isenteringorleavingelevator[] = {SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Zhm3Actor__Isinorusingelevator[] = {SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Zhm3Actor__Isinoutsidelocation[] = {SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Zhm3Actor__Isinelevator[] = {SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Zhm3Actor__Getelevatorhatchgeom[] = {SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Zhm3Actor__Broadcasttoothersinelevator[] = {SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD, SCRIPT_TYPE_WIDE, SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Zhm3Actor__Isaccidentkilled[] = {SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Zhm3Actor__Ispointinsideelevatorarea[] = {SCRIPT_TYPE_WORD, SCRIPT_TYPE_POINTER, SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Zhm3Actor__Setsuspectedsuit[] = {SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Zhm3Actor__Ishitmanhidingbehindnextdoor[] = {SCRIPT_TYPE_WORD, SCRIPT_TYPE_POINTER, SCRIPT_TYPE_POINTER, SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Zhm3Actor__Idlelookat[] = {SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Zhm3Actor__Setdisableragdollforshots[] = {SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Zactor__Setscriptpaused[] = {SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Zactor__Setmoveset[] = {SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Zactor__Stopmovementatdistance[] = {SCRIPT_TYPE_WORD, SCRIPT_TYPE_FLOAT, SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Zactor__Setmovespeedmultiplier[] = {SCRIPT_TYPE_WORD, SCRIPT_TYPE_FLOAT, SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Zactor__Getactorspeed[] = {SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD, SCRIPT_TYPE_FLOAT};
static const uint8 s_aTypes_Zactor__Dontstop[] = {SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Zactor__Movetoposq[] = {SCRIPT_TYPE_WORD, SCRIPT_TYPE_POINTER, SCRIPT_TYPE_FLOAT, SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Zactor__Movetolocationq[] = {SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD, SCRIPT_TYPE_FLOAT, SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Zactor__Stoppath[] = {SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Zactor__Setstopdistance[] = {SCRIPT_TYPE_WORD, SCRIPT_TYPE_FLOAT, SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Zactor__Setpathnotify[] = {SCRIPT_TYPE_WORD, SCRIPT_TYPE_FLOAT, SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Zactor__Setupdateposition[] = {SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Zactor__Lockmovement[] = {SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Zactor__Unlockmovement[] = {SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Zactor__Clearreservation[] = {SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Zactor__Ignorereservations[] = {SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Zactor__Usereservations[] = {SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Zactor__Isragdollactive[] = {SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Zactor__Isdead[] = {SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Zactor__Isunconscious[] = {SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Zactor__Isawake[] = {SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Zactor__Getactorstate[] = {SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Zactor__Setawake[] = {SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Zactor__Setunconscious[] = {SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Zactor__Setsleeping[] = {SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Zactor__Setdead[] = {SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Zactor__Lookat[] = {SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Zactor__Getlookat[] = {SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Zactor__Enablelookat[] = {SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Zactor__Islookatenabled[] = {SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Zactor__Setactorposdir[] = {SCRIPT_TYPE_WORD, SCRIPT_TYPE_POINTER, SCRIPT_TYPE_POINTER, SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Zactor__Copytoref[] = {SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Zactor__Setvisfov[] = {SCRIPT_TYPE_WORD, SCRIPT_TYPE_FLOAT, SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Zactor__Isonstairs[] = {SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Zactor__Setshootintoground[] = {SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Zactor__Setshootintogroundinfullbody[] = {SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Zactor__Getboidspeed[] = {SCRIPT_TYPE_WORD, SCRIPT_TYPE_FLOAT};
static const uint8 s_aTypes_Zactor__Inactivateboid[] = {SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Zactor__Placeactorinmovinggroup[] = {SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Zactor__Removeactorfrommovinggroup[] = {SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Zactor__Getnumoftransitions[] = {SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Zactor__Setnumoftransitions[] = {SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Zactor__Setfootwearmaterial[] = {SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Zactor__Setmovepoolweight[] = {SCRIPT_TYPE_WORD, SCRIPT_TYPE_FLOAT, SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Zactor__Sethandtarget[] = {SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD, SCRIPT_TYPE_FLOAT, SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Zactor__Getvariant[] = {SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Zactor__Setvariant[] = {SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Zactor__Addtoforcedrawoffscreenlist[] = {SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Zactor__Removefromforcedrawoffscreenlist[] = {SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Zactor__Turnactor[] = {SCRIPT_TYPE_WORD, SCRIPT_TYPE_FLOAT, SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Zactor__Setcanopendoors[] = {SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Hm3Gui__Displayinfo[] = {SCRIPT_TYPE_POINTER, SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Hm3Gui__Displaypipinfo[] = {SCRIPT_TYPE_POINTER, SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Hm3Gui__Displaywarning[] = {SCRIPT_TYPE_POINTER, SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Hm3Gui__Displaypipwarning[] = {SCRIPT_TYPE_POINTER, SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Hm3Gui__Displayhint[] = {SCRIPT_TYPE_POINTER, SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Hm3Gui__Displaysubtitle[] = {SCRIPT_TYPE_POINTER, SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Hm3Gui__Displaysubtitletimed[] = {SCRIPT_TYPE_POINTER, SCRIPT_TYPE_FLOAT, SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Silevelcontrol__Missioncompleted[] = {SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Silevelcontrol__Missionfailed[] = {SCRIPT_TYPE_POINTER, SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Silevelcontrol__Characterkilled[] = {SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Silevelcontrol__Characterharmed[] = {SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Silevelcontrol__Completeobjective[] = {SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Silevelcontrol__Completeobjectivenotickoffmark[] = {SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Silevelcontrol__Uncompleteobjective[] = {SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Silevelcontrol__Hideobjective[] = {SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Silevelcontrol__Unhideobjective[] = {SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Silevelcontrol__Isobjectivecompleted[] = {SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Silevelcontrol__Changeobjectivetext[] = {SCRIPT_TYPE_WORD, SCRIPT_TYPE_POINTER, SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Silevelcontrol__Clearchangedobjectivetext[] = {SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Silevelcontrol__Changeobjectivepath[] = {SCRIPT_TYPE_WORD, SCRIPT_TYPE_POINTER, SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Silevelcontrol__Clearchangedobjectivepath[] = {SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Silevelcontrol__Getlevelcontrol[] = {SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Silevelcontrol__Gethitman[] = {SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Silevelcontrol__Ishitmanrecognizable[] = {SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Silevelcontrol__Killhitman[] = {SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Silevelcontrol__Getnotoriety[] = {SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Silevelcontrol__Getcoverlist[] = {SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Silevelcontrol__Start_Actorinvestigatehitman[] = {SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Silevelcontrol__End_Actorinvestigatehitman[] = {SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Silevelcontrol__Getdifficultysettings[] = {SCRIPT_TYPE_POINTER, SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Silevelcontrol__Getdifficulty[] = {SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Silevelcontrol__Ishitmantrespassing[] = {SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Silevelcontrol__Ishitmaninoutsidelocation[] = {SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Silevelcontrol__Iscontainerallowedhere[] = {SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Silevelcontrol__Gethumanshieldtarget[] = {SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Silevelcontrol__Gethitmanhidecloset[] = {SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Silevelcontrol__Getcurrentvictim[] = {SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Silevelcontrol__Ishitmanincloset[] = {SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Silevelcontrol__Killhitmanincloset[] = {SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Silevelcontrol__Getdoorpickedbyhm[] = {SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Silevelcontrol__Ishitmanlockpicking[] = {SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Silevelcontrol__Ishitmanloookingthroughkeyhole[] = {SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Silevelcontrol__Ishitmanthrowingstuff[] = {SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Silevelcontrol__Subscribehitmanchangeclothes[] = {SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Silevelcontrol__Getcurrenthitmansuit[] = {SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Silevelcontrol__Ishitmanwearinghitmansuit[] = {SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Silevelcontrol__Getcurrenthitmanlefthanditem[] = {SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Silevelcontrol__Getcurrenthitmanweapontemplate[] = {SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Silevelcontrol__Getactorfriskinghm[] = {SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Silevelcontrol__Setactorfriskinghm[] = {SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Silevelcontrol__Getfriskoperation[] = {SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Silevelcontrol__Setfriskoperation[] = {SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Silevelcontrol__Getcurrentzone[] = {SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Silevelcontrol__Starteventcamera[] = {SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Silevelcontrol__Starteventcameralookatgeom[] = {SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Silevelcontrol__Starteventcamerawithcameraboneanim[] = {SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Silevelcontrol__Endeventcamera[] = {SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Silevelcontrol__Getguardsfriskbox[] = {SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Silevelcontrol__Hashmweaponinhand[] = {SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Silevelcontrol__Incfriskfails[] = {SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Silevelcontrol__Incheadshots[] = {SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Silevelcontrol__Inctargetspoisoned[] = {SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Silevelcontrol__Incsedates[] = {SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Silevelcontrol__Incimpersonations[] = {SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Silevelcontrol__Incpusheddeath[] = {SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Silevelcontrol__Inctargetssniped[] = {SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Silevelcontrol__Incbodiesfound[] = {SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Silevelcontrol__Incsedatedbodiesfound[] = {SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Silevelcontrol__Incbloodtrailsfound[] = {SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Silevelcontrol__Incclosecombatkill[] = {SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Silevelcontrol__Incaccidentkill[] = {SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Silevelcontrol__Incaccidentkillignoredamage[] = {SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Silevelcontrol__Setchangeclothesallowed[] = {SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Silevelcontrol__Caughtontape[] = {SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Silevelcontrol__Tapestolen[] = {SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Silevelcontrol__Weaponused[] = {SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Silevelcontrol__Settargetnum[] = {SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Silevelcontrol__Gethminventoryitem[] = {SCRIPT_TYPE_POINTER, SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Silevelcontrol__Isitemtemplateinhminventory[] = {SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Silevelcontrol__Isiteminhminventory[] = {SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Silevelcontrol__Copyhmtoref[] = {SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Silevelcontrol__Audioaddpauseobject[] = {SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Silevelcontrol__Starteventmusic[] = {SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Silevelcontrol__Createsecuritydevicefromtemplate[] = {SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Silevelcontrol__Getsuitcaseinhitmanshand[] = {SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Silevelcontrol__Isdooropen[] = {SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Silevelcontrol__Isdoorlocked[] = {SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Silevelcontrol__Getclosestposter[] = {SCRIPT_TYPE_WORD, SCRIPT_TYPE_POINTER, SCRIPT_TYPE_POINTER, SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Silevelcontrol__Getreachablehitmanpfpos[] = {SCRIPT_TYPE_POINTER, SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Silevelcontrol__Getclosestexitposforclimbinghitman[] = {SCRIPT_TYPE_POINTER, SCRIPT_TYPE_POINTER, SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Silevelcontrol__Ishitmaninreachableposition[] = {SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Silevelcontrol__Ishitmaninsidepathfinder[] = {SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Silevelcontrol__Forcecloselasthitmandoor[] = {SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Silevelcontrol__Ishitmaninelevator[] = {SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Silevelcontrol__Ishitmantopofelevator[] = {SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Silevelcontrol__Showonmap[] = {SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Silevelcontrol__Isactorinwaterbox[] = {SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Silevelcontrol__Remove_Existing_Eventcam[] = {SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Pathfollower__Ispathfollowervalid[] = {SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Pathfollower__Numwaypointlists[] = {SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Pathfollower__Setwaypointindex[] = {SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Pathfollower__Useclosestonstart[] = {SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Pathfollower__Getnextwaypoint[] = {SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Pathfollower__Setwaypointlist[] = {SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Pathfollower__Getcurrentwaypointlist[] = {SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Pathfollower__Setexternalwaypointlist[] = {SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Pathfollower__Setpathtype[] = {SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Pathfollower__Getpathtype[] = {SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Pathfollower__Getusewalk[] = {SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Pathfollower__Getplayanimswhilewalking[] = {SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Hm3Weapon__Getweapontemplate[] = {SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Hm3Weapon__Getweapontype[] = {SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Hm3Weapon__Gettimebetweenshots[] = {SCRIPT_TYPE_WORD, SCRIPT_TYPE_FLOAT};
static const uint8 s_aTypes_Hm3Weapon__Getweaponoperations[] = {SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Hm3Weapon__Weaponfiresprojectiles[] = {SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Hm3Weapon__Getprojectilesinmagazine[] = {SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Hm3Weapon__Emptyweapon[] = {SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Hm3Weapon__Setprojectilesinmagazine[] = {SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Hm3Weapon__Weaponissmall[] = {SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Hm3Weapon__Issniper[] = {SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Hm3Weapon__Isdetectable[] = {SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Coverlist__Releasecover[] = {SCRIPT_TYPE_WORD, SCRIPT_TYPE_POINTER, SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Coverlist__Checkcoverfrompos[] = {SCRIPT_TYPE_POINTER, SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD, SCRIPT_TYPE_POINTER, SCRIPT_TYPE_FLOAT, SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Coverlist__Getbestcoverfrompos[] = {SCRIPT_TYPE_POINTER, SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD, SCRIPT_TYPE_POINTER, SCRIPT_TYPE_FLOAT, SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Coverlist__Getbestcover[] = {SCRIPT_TYPE_POINTER, SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD, SCRIPT_TYPE_FLOAT, SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Coverlist__Getcoverindexesaroundpos[] = {SCRIPT_TYPE_WORD, SCRIPT_TYPE_POINTER, SCRIPT_TYPE_FLOAT, SCRIPT_TYPE_WORD, SCRIPT_TYPE_POINTER, SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Coverlist__Getpisscover[] = {SCRIPT_TYPE_POINTER, SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD, SCRIPT_TYPE_FLOAT, SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Coverlist__Getpissposdir[] = {SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD, SCRIPT_TYPE_POINTER, SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Coverlist__Getcoverposdir[] = {SCRIPT_TYPE_WORD, SCRIPT_TYPE_POINTER, SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Coverlist__Getcoverposdir_Pos[] = {SCRIPT_TYPE_WORD, SCRIPT_TYPE_POINTER, SCRIPT_TYPE_POINTER, SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Coverlist__Getcoverposition[] = {SCRIPT_TYPE_POINTER, SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD, SCRIPT_TYPE_POINTER, SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Coverlist__Getshootposdir[] = {SCRIPT_TYPE_WORD, SCRIPT_TYPE_POINTER, SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Coverlist__Getshootposdir_Pos[] = {SCRIPT_TYPE_WORD, SCRIPT_TYPE_POINTER, SCRIPT_TYPE_POINTER, SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Coverlist__Getintermediateposition[] = {SCRIPT_TYPE_POINTER, SCRIPT_TYPE_WORD, SCRIPT_TYPE_POINTER, SCRIPT_TYPE_POINTER, SCRIPT_TYPE_POINTER, SCRIPT_TYPE_FLOAT, SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Actorcommunication__Registerradiouser[] = {SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Actorcommunication__Sendradiomessage[] = {SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD, SCRIPT_TYPE_WIDE, SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Actorcommunication__Sendradiomessagetoclosestn[] = {SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD, SCRIPT_TYPE_WIDE, SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Actorcommunication__Sendradiomessagetoneedeforce[] = {SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD, SCRIPT_TYPE_FLOAT, SCRIPT_TYPE_WIDE, SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Actorcommunication__Sendrangedmessage[] = {SCRIPT_TYPE_WORD, SCRIPT_TYPE_FLOAT, SCRIPT_TYPE_WIDE, SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Actorcommunication__Sendglobalevent[] = {SCRIPT_TYPE_WORD, SCRIPT_TYPE_WIDE, SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Actorcommunication__Sendeventtoactorsinbox[] = {SCRIPT_TYPE_WORD, SCRIPT_TYPE_WIDE, SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Actorcommunication__Sendeventtoactorsinbox2[] = {SCRIPT_TYPE_WORD, SCRIPT_TYPE_WIDE, SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Fightcontroller__Attackingtarget[] = {SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Fightcontroller__Requestcoverfire[] = {SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Fightcontroller__Huntingtarget[] = {SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Fightcontroller__Standby[] = {SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Fightcontroller__Updatetargetinfo[] = {SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Fightcontroller__Signoff[] = {SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Fightcontroller__Querytarget[] = {SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Fightcontroller__Querytargetclose[] = {SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Fightcontroller__Queryshouldattack[] = {SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Fightcontroller__Iscombathappening[] = {SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Fightcontroller__Requestnewposition[] = {SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Guardquartercontroller__Initializeweaponstorage[] = {SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Guardquartercontroller__Registeractor[] = {SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Guardquartercontroller__Delegatetask[] = {SCRIPT_TYPE_WORD, SCRIPT_TYPE_WIDE, SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Guardquartercontroller__Taskdone[] = {SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Guardquartercontroller__Accepttask[] = {SCRIPT_TYPE_WORD, SCRIPT_TYPE_WIDE, SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Guardquartercontroller__Actornotavailable[] = {SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Guardquartercontroller__Getclosestbodybagbox[] = {SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Guardquartercontroller__Decreasebodybagboxcapacity[] = {SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Guardquartercontroller__Canaddweapontostorage[] = {SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Guardquartercontroller__Placeweaponinstorage[] = {SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Guardquartercontroller__Removeweaponfromstorage[] = {SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Guardquartercontroller__Getstorageposdirref[] = {SCRIPT_TYPE_WORD, SCRIPT_TYPE_POINTER, SCRIPT_TYPE_POINTER, SCRIPT_TYPE_POINTER, SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Guardquartercontroller__Isweaponinstorage[] = {SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Guardquartercontroller__Getweaponreffromstorage[] = {SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Dialog__Startdialog[] = {SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD, SCRIPT_TYPE_POINTER, SCRIPT_TYPE_POINTER, SCRIPT_TYPE_POINTER, SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Dialog__Startonelinerdialog[] = {SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD, SCRIPT_TYPE_POINTER, SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Dialog__Startonelinerdialognoturn[] = {SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD, SCRIPT_TYPE_POINTER, SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Dialog__Pushdialogcamera[] = {SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Dialog__Popdialogcamera[] = {SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Dialog__Startdialogex[] = {SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD, SCRIPT_TYPE_POINTER, SCRIPT_TYPE_POINTER, SCRIPT_TYPE_POINTER, SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Dialog__Isplaying[] = {SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Dialog__Setnotifytarget[] = {SCRIPT_TYPE_WORD, SCRIPT_TYPE_WIDE, SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Dialog__Stopdialog[] = {SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Dialog__Actorplaynextdialog[] = {SCRIPT_TYPE_WORD, SCRIPT_TYPE_POINTER, SCRIPT_TYPE_WORD, SCRIPT_TYPE_POINTER, SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Dialog__Setdialogskipable[] = {SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Dialog__Sethmposbeforedialog[] = {SCRIPT_TYPE_POINTER, SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Zusepoint__Lock[] = {SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Zusepoint__Unlock[] = {SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Zusepoint__Changeprobability[] = {SCRIPT_TYPE_WORD, SCRIPT_TYPE_FLOAT, SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Zusepoint__Relocate[] = {SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Zusepoint__Islocked[] = {SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Zgeom__Getsize[] = {SCRIPT_TYPE_POINTER, SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Zgeom__Setposition[] = {SCRIPT_TYPE_WORD, SCRIPT_TYPE_FLOAT, SCRIPT_TYPE_FLOAT, SCRIPT_TYPE_FLOAT, SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Zgeom__Getposition[] = {SCRIPT_TYPE_POINTER, SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Zgeom__Getlocalpoint[] = {SCRIPT_TYPE_WORD, SCRIPT_TYPE_POINTER, SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Zgeom__Getposdir[] = {SCRIPT_TYPE_WORD, SCRIPT_TYPE_POINTER, SCRIPT_TYPE_POINTER, SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Zgeom__Setposdir[] = {SCRIPT_TYPE_WORD, SCRIPT_TYPE_POINTER, SCRIPT_TYPE_POINTER, SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Zgeom__Getclosestposdirinbox[] = {SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD, SCRIPT_TYPE_FLOAT, SCRIPT_TYPE_POINTER, SCRIPT_TYPE_POINTER, SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Zgeom__Getdistancetoobject[] = {SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD, SCRIPT_TYPE_FLOAT};
static const uint8 s_aTypes_Zgeom__Getdistancetopos[] = {SCRIPT_TYPE_WORD, SCRIPT_TYPE_POINTER, SCRIPT_TYPE_FLOAT};
static const uint8 s_aTypes_Zgeom__Hascontroller[] = {SCRIPT_TYPE_WORD, SCRIPT_TYPE_POINTER, SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Zgeom__Getcontroller[] = {SCRIPT_TYPE_WORD, SCRIPT_TYPE_POINTER, SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Zgeom__Getangletoobject[] = {SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD, SCRIPT_TYPE_FLOAT};
static const uint8 s_aTypes_Zgeom__Getangletodir[] = {SCRIPT_TYPE_WORD, SCRIPT_TYPE_POINTER, SCRIPT_TYPE_FLOAT};
static const uint8 s_aTypes_Zgeom__Getangletogeomdir[] = {SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD, SCRIPT_TYPE_FLOAT};
static const uint8 s_aTypes_Zgeom__Copyobjectposdir[] = {SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Zgeom__Copyobjectpos[] = {SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Zgeom__Copyobjectdir[] = {SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Zgeom__Getobjectrelpos[] = {SCRIPT_TYPE_POINTER, SCRIPT_TYPE_WORD, SCRIPT_TYPE_FLOAT, SCRIPT_TYPE_FLOAT, SCRIPT_TYPE_FLOAT, SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Zgeom__Checkworldpointinside[] = {SCRIPT_TYPE_WORD, SCRIPT_TYPE_POINTER, SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Zgeom__Isinview[] = {SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Zgeom__Printname[] = {SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Zgeom__Getdistancetoitem[] = {SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD, SCRIPT_TYPE_FLOAT};
static const uint8 s_aTypes_Zgeom__Makeinactive[] = {SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Zgeom__Makeactive[] = {SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Zgeom__Hide[] = {SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Zgeom__Getcurrentroom[] = {SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Zgeom__Numberofexitsfromgeomscurrentroom[] = {SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Zhm3Boid__Die[] = {SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Zhm3Boid__Getdistancefrombonetoobject[] = {SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD, SCRIPT_TYPE_FLOAT};
static const uint8 s_aTypes_Zhm3Boid__Getfacing[] = {SCRIPT_TYPE_POINTER, SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Zhm3Boid__Disableboid[] = {SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Zhm3Boid__Shootintoground[] = {SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Zhm3Boid__Disableallbehaviors[] = {SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Zhm3Boid__Updatelocalspace[] = {SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Zhm3Boid__Setminmaxspeed[] = {SCRIPT_TYPE_WORD, SCRIPT_TYPE_FLOAT, SCRIPT_TYPE_FLOAT, SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Zhm3Boid__Resetspeed[] = {SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Zhm3Boid__Setminmaxforce[] = {SCRIPT_TYPE_WORD, SCRIPT_TYPE_FLOAT, SCRIPT_TYPE_FLOAT, SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Zhm3Boid__Setvisionrangeandangle[] = {SCRIPT_TYPE_WORD, SCRIPT_TYPE_FLOAT, SCRIPT_TYPE_FLOAT, SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Zhm3Boid__Applyconstantforce[] = {SCRIPT_TYPE_WORD, SCRIPT_TYPE_FLOAT, SCRIPT_TYPE_FLOAT, SCRIPT_TYPE_FLOAT, SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Zhm3Boid__Enablebanking[] = {SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Zhm3Boid__Setforceconstraint[] = {SCRIPT_TYPE_WORD, SCRIPT_TYPE_FLOAT, SCRIPT_TYPE_FLOAT, SCRIPT_TYPE_FLOAT, SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Zhm3Boid__Enableseparation[] = {SCRIPT_TYPE_WORD, SCRIPT_TYPE_FLOAT, SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Zhm3Boid__Enablecohesion[] = {SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Zhm3Boid__Enableallignment[] = {SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Zhm3Boid__Enableflee[] = {SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD, SCRIPT_TYPE_FLOAT, SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Zhm3Boid__Enablefall[] = {SCRIPT_TYPE_WORD, SCRIPT_TYPE_FLOAT, SCRIPT_TYPE_FLOAT, SCRIPT_TYPE_FLOAT, SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Zhm3Boid__Enablestayinbox[] = {SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Zhm3Boid__Enablestayinspherepos[] = {SCRIPT_TYPE_WORD, SCRIPT_TYPE_POINTER, SCRIPT_TYPE_FLOAT, SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Zhm3Boid__Enablestayinsphere[] = {SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD, SCRIPT_TYPE_FLOAT, SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Zhm3Boid__Enablefollowwaypoints[] = {SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD, SCRIPT_TYPE_FLOAT, SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Zhm3Boid__Enablewander2D[] = {SCRIPT_TYPE_WORD, SCRIPT_TYPE_FLOAT, SCRIPT_TYPE_FLOAT, SCRIPT_TYPE_FLOAT, SCRIPT_TYPE_FLOAT, SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Zhm3Boid__Enableseekref[] = {SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Zhm3Boid__Enableseekpos[] = {SCRIPT_TYPE_WORD, SCRIPT_TYPE_POINTER, SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Zhm3Boid__Enablefallbehavior[] = {SCRIPT_TYPE_WORD, SCRIPT_TYPE_FLOAT, SCRIPT_TYPE_FLOAT, SCRIPT_TYPE_FLOAT, SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Zhm3Boid__Setdragtarget[] = {SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD, SCRIPT_TYPE_POINTER, SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Zhm3Boid__Releasedragtarget[] = {SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Zhm3Boid__Setpos[] = {SCRIPT_TYPE_WORD, SCRIPT_TYPE_FLOAT, SCRIPT_TYPE_FLOAT, SCRIPT_TYPE_FLOAT, SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Zhm3Boid__Setglobalbonescale[] = {SCRIPT_TYPE_WORD, SCRIPT_TYPE_FLOAT, SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Friskbox__Addguardtofriskbox[] = {SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Friskbox__Removeguardfromfriskbox[] = {SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Friskbox__Setenabled[] = {SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Friskbox__Isenabled[] = {SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Friskbox__Playfriskokanimmirrored[] = {SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Friskbox__Addsuitcase[] = {SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Friskbox__Removesuitcase[] = {SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Friskbox__Ishitmancarryingconfsuitcase[] = {SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Friskbox__Setsuitcaseplaced[] = {SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Friskbox__Issurrendweaponenabled[] = {SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Friskbox__Canpickupweaponsitems[] = {SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Friskbox__Sethitmanssuitcasechecked[] = {SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Osd__Addinfo[] = {SCRIPT_TYPE_POINTER, SCRIPT_TYPE_POINTER, SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Osd__Addtickoffmark[] = {SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Zhm3Securitycamera__Getfusebox[] = {SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Zhm3Securitycamera__Getradiochannel[] = {SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Zhm3Securitycamera__Getfootpoint[] = {SCRIPT_TYPE_POINTER, SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Poscontroller__Addactor[] = {SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Poscontroller__Removeactor[] = {SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Poscontroller__Getposition[] = {SCRIPT_TYPE_POINTER, SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_M04Levelcontrol__Isglobeopen[] = {SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_M04Levelcontrol__Didhmtalktoagent[] = {SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_M04Levelcontrol__Ishmashitman[] = {SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_M04Levelcontrol__Ishmasbodyguard[] = {SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_M04Levelcontrol__Ishmaspatient[] = {SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_M04Levelcontrol__Ishmasguard[] = {SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_M04Levelcontrol__Ishmaswarden[] = {SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_M04Levelcontrol__Ishmastherapist[] = {SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_M11Levelcontrol__Additemforcolicheck[] = {SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD, SCRIPT_TYPE_FLOAT, SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_M11Levelcontrol__Removeitemforcolicheck[] = {SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_M11Levelcontrol__Activatecoliforactor[] = {SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_M11Levelcontrol__Deactivatecoliforactor[] = {SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_M11Levelcontrol__Setarranger[] = {SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_M11Levelcontrol__Setangel[] = {SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_M11Levelcontrol__Usecomputer[] = {SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_M11Levelcontrol__Throwknife[] = {SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_M11Levelcontrol__Operateprojector[] = {SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_M11Levelcontrol__Startprojector[] = {SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_M11Levelcontrol__Removefromwaterbox[] = {SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_M11Levelcontrol__Karoketimeplayed[] = {SCRIPT_TYPE_FLOAT};
static const uint8 s_aTypes_M11Levelcontrol__Disablecrowdframeupdate[] = {SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_M12Levelcontrol__Sionhighnoon[] = {SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_M12Levelcontrol__Siafterhighnoon[] = {SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_M12Levelcontrol__Sihighnoonactive[] = {SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_M12Levelcontrol__Sihighnoonsilenced[] = {SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_M12Levelcontrol__Isweaponremotebomb[] = {SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_M12Levelcontrol__Displaybombhint[] = {SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_M12Levelcontrol__Moveobject[] = {SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD, SCRIPT_TYPE_FLOAT, SCRIPT_TYPE_FLOAT, SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_M12Levelcontrol__Disablehitmancontrols[] = {SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_M12Levelcontrol__Hitmanfallforward[] = {SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Holevelcontrol__Hideoutcheckitem[] = {SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Holevelcontrol__Checkcustomweaponstate[] = {SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Holevelcontrol__Showhappysubtitle[] = {SCRIPT_TYPE_POINTER, SCRIPT_TYPE_FLOAT, SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Bloodtrail__Isbloodtrail[] = {SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Bloodtrail__Getnexttrailpoint[] = {SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Bloodtrail__Gettrailnumber[] = {SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Bloodtrail__Deactivatetrail[] = {SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Cigs__Getcig[] = {SCRIPT_TYPE_WORD, SCRIPT_TYPE_POINTER, SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Cigs__Freecig[] = {SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Zlist__Getrndref[] = {SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Zlist__Getcount[] = {SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Zlist__Getref[] = {SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Zlist__Getindex[] = {SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Zlist__Contains[] = {SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Zlist__Add[] = {SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Zlist__Remove[] = {SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Zlist__Clear[] = {SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Zlist__Sendeventtolist[] = {SCRIPT_TYPE_WORD, SCRIPT_TYPE_WIDE, SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Addlinedecay[] = {SCRIPT_TYPE_POINTER, SCRIPT_TYPE_POINTER, SCRIPT_TYPE_WORD, SCRIPT_TYPE_FLOAT, SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Addvectordecay[] = {SCRIPT_TYPE_POINTER, SCRIPT_TYPE_POINTER, SCRIPT_TYPE_FLOAT, SCRIPT_TYPE_WORD, SCRIPT_TYPE_FLOAT, SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Debugfunctions__Displayscriptline[] = {SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Debugfunctions__Displayscriptlinefrompos[] = {SCRIPT_TYPE_POINTER, SCRIPT_TYPE_POINTER, SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Debugfunctions__Displaypermanentscriptline[] = {SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Debugfunctions__Displaypermanentscriptlinefrompos[] = {SCRIPT_TYPE_POINTER, SCRIPT_TYPE_POINTER, SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Debugfunctions__Modifypermanentscriptline[] = {SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Debugfunctions__Addpermanentscripttext[] = {SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD, SCRIPT_TYPE_POINTER, SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Physics__Releasebone[] = {SCRIPT_TYPE_WORD, SCRIPT_TYPE_POINTER, SCRIPT_TYPE_FLOAT, SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Physics__Setvelocity[] = {SCRIPT_TYPE_WORD, SCRIPT_TYPE_FLOAT, SCRIPT_TYPE_FLOAT, SCRIPT_TYPE_FLOAT, SCRIPT_TYPE_POINTER, SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Item__Attachrhand[] = {SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Item__Attachlhand[] = {SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Item__Detachrhand[] = {SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Item__Detachlhand[] = {SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Item__Resetedibleitem[] = {SCRIPT_TYPE_WORD, SCRIPT_TYPE_POINTER, SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Item__Getlhanditem[] = {SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Item__Getrhanditem[] = {SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Item__Enablepickup[] = {SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Item__Setowner[] = {SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Item__Setownerparent[] = {SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Item__Getparent[] = {SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Item__Getowner[] = {SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Item__Setitemstate[] = {SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Item__Getitemstate[] = {SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Item__Isitemhidden[] = {SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Item__Isitemactive[] = {SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Item__Sliprighthanditem[] = {SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Item__Sliprighthanditemnoevent[] = {SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Item__Sliplefthanditem[] = {SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Item__Sliplefthanditemnoevent[] = {SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Item__Isitemcontainer[] = {SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Item__Insertitemincontainer[] = {SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Item__Removeitemfromcontainer[] = {SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Item__Putlhitemtopos[] = {SCRIPT_TYPE_WORD, SCRIPT_TYPE_POINTER, SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Item__Putrhitemtopos[] = {SCRIPT_TYPE_WORD, SCRIPT_TYPE_POINTER, SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Item__Containweapons[] = {SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Item__Containmetallicweapons[] = {SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Item__Iscontainerisempty[] = {SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Item__Setvisibletonpcs[] = {SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Item__Iscontainercontainsitem[] = {SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Item__Getitemincontainer[] = {SCRIPT_TYPE_WORD, SCRIPT_TYPE_POINTER, SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Item__Clearfooddrinkinfection[] = {SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Item__Getanim[] = {SCRIPT_TYPE_WORD, SCRIPT_TYPE_POINTER, SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Item__Playanimsegment[] = {SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD, SCRIPT_TYPE_FLOAT, SCRIPT_TYPE_FLOAT, SCRIPT_TYPE_FLOAT, SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Item__Useitemactivateanimation[] = {SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Item__Setforceunpickablebyhm[] = {SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Item__Getforceunpickablebyhm[] = {SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Item__Hideitem[] = {SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Item__Showitem[] = {SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Item__Isitemlarge[] = {SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Item__Isitemcigarette[] = {SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Item__Hastemplate[] = {SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Item__Isitemontopofelevator[] = {SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Item__Setscale[] = {SCRIPT_TYPE_WORD, SCRIPT_TYPE_FLOAT, SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Print[] = {SCRIPT_TYPE_POINTER, SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Error[] = {SCRIPT_TYPE_POINTER, SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Warning[] = {SCRIPT_TYPE_POINTER, SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Zscassert[] = {SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Engine__Random[] = {SCRIPT_TYPE_FLOAT};
static const uint8 s_aTypes_Engine__Randomrange[] = {SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Engine__Gettime[] = {SCRIPT_TYPE_FLOAT};
static const uint8 s_aTypes_Engine__Getsceneval[] = {SCRIPT_TYPE_POINTER, SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Engine__Setsceneval[] = {SCRIPT_TYPE_POINTER, SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Engine__Localeexists[] = {SCRIPT_TYPE_POINTER, SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Engine__Isvalidvector[] = {SCRIPT_TYPE_POINTER, SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Scene__Setobjectposition[] = {SCRIPT_TYPE_WORD, SCRIPT_TYPE_FLOAT, SCRIPT_TYPE_FLOAT, SCRIPT_TYPE_FLOAT, SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Scene__Setobjectpositionv3[] = {SCRIPT_TYPE_WORD, SCRIPT_TYPE_POINTER, SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Scene__Getobjectposition[] = {SCRIPT_TYPE_POINTER, SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Scene__Getgeomsinsidebox[] = {SCRIPT_TYPE_WORD, SCRIPT_TYPE_POINTER, SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Scene__Getactorsinbox[] = {SCRIPT_TYPE_WORD, SCRIPT_TYPE_POINTER, SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Scene__Isbox[] = {SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Scene__Isposinsidebox[] = {SCRIPT_TYPE_WORD, SCRIPT_TYPE_POINTER, SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Scene__Getposinbox[] = {SCRIPT_TYPE_POINTER, SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Scene__Setscale[] = {SCRIPT_TYPE_WORD, SCRIPT_TYPE_FLOAT, SCRIPT_TYPE_FLOAT, SCRIPT_TYPE_FLOAT, SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Scene__Objecthascontroller[] = {SCRIPT_TYPE_WORD, SCRIPT_TYPE_POINTER, SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Scene__Getcontrolleronobject[] = {SCRIPT_TYPE_WORD, SCRIPT_TYPE_POINTER, SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Scene__Getdistancebetweenobjects[] = {SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD, SCRIPT_TYPE_FLOAT};
static const uint8 s_aTypes_Scene__Getdistbetweenobjectandpos[] = {SCRIPT_TYPE_WORD, SCRIPT_TYPE_POINTER, SCRIPT_TYPE_FLOAT};
static const uint8 s_aTypes_Scene__Getdistbetweenobjectandpos2D[] = {SCRIPT_TYPE_WORD, SCRIPT_TYPE_POINTER, SCRIPT_TYPE_FLOAT};
static const uint8 s_aTypes_Scene__Getnumofaccessdenies[] = {SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Scene__Makeinactive[] = {SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Scene__Makeactive[] = {SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Scene__Getdoorstatus[] = {SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Scene__Getparent[] = {SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Scene__Isshattered[] = {SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Scene__Isground[] = {SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Scene__Setnoiselevel[] = {SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Scene__Getnoiselevel[] = {SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Scene__Getisinoutsidelocation[] = {SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Audio__Playsound2D[] = {SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Audio__Playsound3D[] = {SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Audio__Playlocaleresource2D[] = {SCRIPT_TYPE_POINTER, SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Audio__Getlocaleresource[] = {SCRIPT_TYPE_POINTER, SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Audio__Setnotifytarget[] = {SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Audio__Getplayposition[] = {SCRIPT_TYPE_WORD, SCRIPT_TYPE_FLOAT};
static const uint8 s_aTypes_Audio__Gettimeleft[] = {SCRIPT_TYPE_WORD, SCRIPT_TYPE_FLOAT};
static const uint8 s_aTypes_Audio__Stopsound[] = {SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Audio__Setvolume[] = {SCRIPT_TYPE_WORD, SCRIPT_TYPE_FLOAT, SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Audio__Getsndobjsoundobjectref[] = {SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Audio__Setsoundobjectautodelete[] = {SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Math__Vset[] = {SCRIPT_TYPE_POINTER, SCRIPT_TYPE_FLOAT, SCRIPT_TYPE_FLOAT, SCRIPT_TYPE_FLOAT, SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Math__Vcpy[] = {SCRIPT_TYPE_POINTER, SCRIPT_TYPE_POINTER, SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Math__Vscalar[] = {SCRIPT_TYPE_POINTER, SCRIPT_TYPE_POINTER, SCRIPT_TYPE_FLOAT, SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Math__Vaddscalar[] = {SCRIPT_TYPE_POINTER, SCRIPT_TYPE_POINTER, SCRIPT_TYPE_POINTER, SCRIPT_TYPE_FLOAT, SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Math__Vdist[] = {SCRIPT_TYPE_POINTER, SCRIPT_TYPE_POINTER, SCRIPT_TYPE_FLOAT};
static const uint8 s_aTypes_Math__Vsub[] = {SCRIPT_TYPE_POINTER, SCRIPT_TYPE_POINTER, SCRIPT_TYPE_POINTER, SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Math__Vadd[] = {SCRIPT_TYPE_POINTER, SCRIPT_TYPE_POINTER, SCRIPT_TYPE_POINTER, SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Math__Vneg[] = {SCRIPT_TYPE_POINTER, SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Math__Vreset[] = {SCRIPT_TYPE_POINTER, SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Math__Vdot[] = {SCRIPT_TYPE_POINTER, SCRIPT_TYPE_POINTER, SCRIPT_TYPE_FLOAT};
static const uint8 s_aTypes_Math__Vlen[] = {SCRIPT_TYPE_POINTER, SCRIPT_TYPE_FLOAT};
static const uint8 s_aTypes_Math__Vnorm[] = {SCRIPT_TYPE_POINTER, SCRIPT_TYPE_FLOAT};
static const uint8 s_aTypes_Math__Vpul[] = {SCRIPT_TYPE_POINTER, SCRIPT_TYPE_POINTER, SCRIPT_TYPE_POINTER, SCRIPT_TYPE_FLOAT, SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Math__Sqrt[] = {SCRIPT_TYPE_FLOAT, SCRIPT_TYPE_FLOAT};
static const uint8 s_aTypes_Math__Vrot[] = {SCRIPT_TYPE_POINTER, SCRIPT_TYPE_POINTER, SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Istring__Isnameequal[] = {SCRIPT_TYPE_WORD, SCRIPT_TYPE_POINTER, SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Istring__Isnamecontains[] = {SCRIPT_TYPE_WORD, SCRIPT_TYPE_POINTER, SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Istring__Isempty[] = {SCRIPT_TYPE_POINTER, SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Pathfinder__Isvectinside[] = {SCRIPT_TYPE_POINTER, SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Pathfinder__Isposinside[] = {SCRIPT_TYPE_FLOAT, SCRIPT_TYPE_FLOAT, SCRIPT_TYPE_FLOAT, SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Pathfinder__Getsearchposaroundpos[] = {SCRIPT_TYPE_POINTER, SCRIPT_TYPE_POINTER, SCRIPT_TYPE_FLOAT, SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Pathfinder__Getposaroundpos[] = {SCRIPT_TYPE_POINTER, SCRIPT_TYPE_POINTER, SCRIPT_TYPE_FLOAT, SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Pathfinder__Getentitypos[] = {SCRIPT_TYPE_POINTER, SCRIPT_TYPE_WORD, SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Pathfinder__Getclosestwallpos[] = {SCRIPT_TYPE_POINTER, SCRIPT_TYPE_WORD, SCRIPT_TYPE_POINTER, SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Pathfinder__Teleportboid[] = {SCRIPT_TYPE_WORD, SCRIPT_TYPE_POINTER, SCRIPT_TYPE_WORD};
static const uint8 s_aTypes_Pathfinder__Iswallbetweenpoints[] = {SCRIPT_TYPE_POINTER, SCRIPT_TYPE_POINTER, SCRIPT_TYPE_WORD};


const ScriptInterface g_aScriptInterfaces[SCRIPT_INTERFACE_COUNT] = {
    {"Zcar__Moveto", ScriptThunk_Zcar__Moveto, (void *)ScriptAdapter_Zcar__Moveto, s_aTypes_Zcar__Moveto, 3, 0, "vwpw"},
    {"Zcar__Setspeedmultiplier", ScriptThunk_Zcar__Setspeedmultiplier, (void *)ScriptAdapter_Zcar__Setspeedmultiplier, s_aTypes_Zcar__Setspeedmultiplier, 2, 0, "vwf"},
    {"Zcar__Settargetspeedmultiplier", ScriptThunk_Zcar__Settargetspeedmultiplier, (void *)ScriptAdapter_Zcar__Settargetspeedmultiplier, s_aTypes_Zcar__Settargetspeedmultiplier, 3, 0, "vwff"},
    {"Zcar__Getpathendpoint", ScriptThunk_Zcar__Getpathendpoint, (void *)ScriptAdapter_Zcar__Getpathendpoint, s_aTypes_Zcar__Getpathendpoint, 2, 0, "mw"},
    {"Zcar__Getpathstartpoint", ScriptThunk_Zcar__Getpathstartpoint, (void *)ScriptAdapter_Zcar__Getpathstartpoint, s_aTypes_Zcar__Getpathstartpoint, 2, 0, "mw"},
    {"Zcar__Setpath", ScriptThunk_Zcar__Setpath, (void *)ScriptAdapter_Zcar__Setpath, s_aTypes_Zcar__Setpath, 3, 0, "vwww"},
    {"Zcar__Getposobj", ScriptThunk_Zcar__Getposobj, (void *)ScriptAdapter_Zcar__Getposobj, s_aTypes_Zcar__Getposobj, 2, 1, "wws"},
    {"Zcar__Attachactortoseat", ScriptThunk_Zcar__Attachactortoseat, (void *)ScriptAdapter_Zcar__Attachactortoseat, s_aTypes_Zcar__Attachactortoseat, 3, 0, "vwww"},
    {"Zcar__Detachactorfromseat", ScriptThunk_Zcar__Detachactorfromseat, (void *)ScriptAdapter_Zcar__Detachactorfromseat, s_aTypes_Zcar__Detachactorfromseat, 3, 0, "vwww"},
    {"Zcar__Stop", ScriptThunk_Zcar__Stop, (void *)ScriptAdapter_Zcar__Stop, s_aTypes_Zcar__Stop, 2, 0, "vwf"},
    {"Zcar__Tempstop", ScriptThunk_Zcar__Tempstop, (void *)ScriptAdapter_Zcar__Tempstop, s_aTypes_Zcar__Tempstop, 2, 0, "vwf"},
    {"Zcar__Continue_", ScriptThunk_Zcar__Continue_, (void *)ScriptAdapter_Zcar__Continue_, s_aTypes_Zcar__Continue_, 1, 0, "vw"},
    {"Zcar__Hithitman", ScriptThunk_Zcar__Hithitman, (void *)ScriptAdapter_Zcar__Hithitman, s_aTypes_Zcar__Hithitman, 1, 0, "vw"},
    {"Zcar__Setcarposdir", ScriptThunk_Zcar__Setcarposdir, (void *)ScriptAdapter_Zcar__Setcarposdir, s_aTypes_Zcar__Setcarposdir, 3, 0, "vwpp"},
    {"Zlink__Stopallanims", ScriptThunk_Zlink__Stopallanims, (void *)ScriptAdapter_Zlink__Stopallanims, s_aTypes_Zlink__Stopallanims, 1, 0, "vw"},
    {"Zlink__Stopubanims", ScriptThunk_Zlink__Stopubanims, (void *)ScriptAdapter_Zlink__Stopubanims, s_aTypes_Zlink__Stopubanims, 1, 0, "vw"},
    {"Zlink__Getanim", ScriptThunk_Zlink__Getanim, (void *)ScriptAdapter_Zlink__Getanim, s_aTypes_Zlink__Getanim, 2, 1, "wws"},
    {"Zlink__Checkanimrunning", ScriptThunk_Zlink__Checkanimrunning, (void *)ScriptAdapter_Zlink__Checkanimrunning, s_aTypes_Zlink__Checkanimrunning, 2, 1, "www"},
    {"Zlink__Getnumberofframes", ScriptThunk_Zlink__Getnumberofframes, (void *)ScriptAdapter_Zlink__Getnumberofframes, s_aTypes_Zlink__Getnumberofframes, 2, 1, "www"},
    {"Zlink__Playanimsegment", ScriptThunk_Zlink__Playanimsegment, (void *)ScriptAdapter_Zlink__Playanimsegment, s_aTypes_Zlink__Playanimsegment, 6, 1, "wwwwfff"},
    {"Zlink__Canplayanim", ScriptThunk_Zlink__Canplayanim, (void *)ScriptAdapter_Zlink__Canplayanim, s_aTypes_Zlink__Canplayanim, 3, 1, "wwww"},
    {"Zlink__Canplayanimsegment", ScriptThunk_Zlink__Canplayanimsegment, (void *)ScriptAdapter_Zlink__Canplayanimsegment, s_aTypes_Zlink__Canplayanimsegment, 6, 1, "wwwffff"},
    {"Zlink__Playaniminterpolated", ScriptThunk_Zlink__Playaniminterpolated, (void *)ScriptAdapter_Zlink__Playaniminterpolated, s_aTypes_Zlink__Playaniminterpolated, 9, 1, "wwwppffffw"},
    {"Zlink__Setactiveanimdest", ScriptThunk_Zlink__Setactiveanimdest, (void *)ScriptAdapter_Zlink__Setactiveanimdest, s_aTypes_Zlink__Setactiveanimdest, 4, 1, "wwppf"},
    {"Zlink__Getactiveanimdest", ScriptThunk_Zlink__Getactiveanimdest, (void *)ScriptAdapter_Zlink__Getactiveanimdest, s_aTypes_Zlink__Getactiveanimdest, 3, 1, "wwpp"},
    {"Zlink__Lockfacing", ScriptThunk_Zlink__Lockfacing, (void *)ScriptAdapter_Zlink__Lockfacing, s_aTypes_Zlink__Lockfacing, 2, 0, "vww"},
    {"Zlink__Getmetakeyframenr", ScriptThunk_Zlink__Getmetakeyframenr, (void *)ScriptAdapter_Zlink__Getmetakeyframenr, s_aTypes_Zlink__Getmetakeyframenr, 3, 1, "wwww"},
    {"Zlink__Getmetakeynrframenr", ScriptThunk_Zlink__Getmetakeynrframenr, (void *)ScriptAdapter_Zlink__Getmetakeynrframenr, s_aTypes_Zlink__Getmetakeynrframenr, 4, 1, "wwwww"},
    {"Zlink__Getanimendpoint", ScriptThunk_Zlink__Getanimendpoint, (void *)ScriptAdapter_Zlink__Getanimendpoint, s_aTypes_Zlink__Getanimendpoint, 4, 1, "wwwwp"},
    {"Zlink__Getmetakeyframenrfrommetastring", ScriptThunk_Zlink__Getmetakeyframenrfrommetastring, (void *)ScriptAdapter_Zlink__Getmetakeyframenrfrommetastring, s_aTypes_Zlink__Getmetakeyframenrfrommetastring, 3, 1, "wwws"},
    {"Zlink__Setholdweaponubanim", ScriptThunk_Zlink__Setholdweaponubanim, (void *)ScriptAdapter_Zlink__Setholdweaponubanim, s_aTypes_Zlink__Setholdweaponubanim, 2, 0, "vww"},
    {"Zhm3Actor__Setblinking", ScriptThunk_Zhm3Actor__Setblinking, (void *)ScriptAdapter_Zhm3Actor__Setblinking, s_aTypes_Zhm3Actor__Setblinking, 2, 0, "vww"},
    {"Zhm3Actor__Initmapicon", ScriptThunk_Zhm3Actor__Initmapicon, (void *)ScriptAdapter_Zhm3Actor__Initmapicon, s_aTypes_Zhm3Actor__Initmapicon, 1, 0, "vw"},
    {"Zhm3Actor__Forceshowmapicon", ScriptThunk_Zhm3Actor__Forceshowmapicon, (void *)ScriptAdapter_Zhm3Actor__Forceshowmapicon, s_aTypes_Zhm3Actor__Forceshowmapicon, 1, 0, "vw"},
    {"Zhm3Actor__Die", ScriptThunk_Zhm3Actor__Die, (void *)ScriptAdapter_Zhm3Actor__Die, s_aTypes_Zhm3Actor__Die, 1, 0, "vw"},
    {"Zhm3Actor__Initializehitpoints", ScriptThunk_Zhm3Actor__Initializehitpoints, (void *)ScriptAdapter_Zhm3Actor__Initializehitpoints, s_aTypes_Zhm3Actor__Initializehitpoints, 2, 0, "vww"},
    {"Zhm3Actor__Sethitpoints", ScriptThunk_Zhm3Actor__Sethitpoints, (void *)ScriptAdapter_Zhm3Actor__Sethitpoints, s_aTypes_Zhm3Actor__Sethitpoints, 2, 0, "vwf"},
    {"Zhm3Actor__Setcharactertype", ScriptThunk_Zhm3Actor__Setcharactertype, (void *)ScriptAdapter_Zhm3Actor__Setcharactertype, s_aTypes_Zhm3Actor__Setcharactertype, 2, 0, "vww"},
    {"Zhm3Actor__Getcharactertype", ScriptThunk_Zhm3Actor__Getcharactertype, (void *)ScriptAdapter_Zhm3Actor__Getcharactertype, s_aTypes_Zhm3Actor__Getcharactertype, 2, 1, "www"},
    {"Zhm3Actor__Changemapiconandcharactertype", ScriptThunk_Zhm3Actor__Changemapiconandcharactertype, (void *)ScriptAdapter_Zhm3Actor__Changemapiconandcharactertype, s_aTypes_Zhm3Actor__Changemapiconandcharactertype, 3, 0, "vwww"},
    {"Zhm3Actor__Removefrommap", ScriptThunk_Zhm3Actor__Removefrommap, (void *)ScriptAdapter_Zhm3Actor__Removefrommap, s_aTypes_Zhm3Actor__Removefrommap, 1, 0, "vw"},
    {"Zhm3Actor__Gethitpoints", ScriptThunk_Zhm3Actor__Gethitpoints, (void *)ScriptAdapter_Zhm3Actor__Gethitpoints, s_aTypes_Zhm3Actor__Gethitpoints, 1, 1, "fw"},
    {"Zhm3Actor__Takedamage", ScriptThunk_Zhm3Actor__Takedamage, (void *)ScriptAdapter_Zhm3Actor__Takedamage, s_aTypes_Zhm3Actor__Takedamage, 2, 1, "fwf"},
    {"Zhm3Actor__Setleavebloodtrail", ScriptThunk_Zhm3Actor__Setleavebloodtrail, (void *)ScriptAdapter_Zhm3Actor__Setleavebloodtrail, s_aTypes_Zhm3Actor__Setleavebloodtrail, 2, 0, "vww"},
    {"Zhm3Actor__Setvisionrangesandfovs", ScriptThunk_Zhm3Actor__Setvisionrangesandfovs, (void *)ScriptAdapter_Zhm3Actor__Setvisionrangesandfovs, s_aTypes_Zhm3Actor__Setvisionrangesandfovs, 5, 0, "vwffff"},
    {"Zhm3Actor__Setvisionrangeandfov", ScriptThunk_Zhm3Actor__Setvisionrangeandfov, (void *)ScriptAdapter_Zhm3Actor__Setvisionrangeandfov, s_aTypes_Zhm3Actor__Setvisionrangeandfov, 3, 0, "vwff"},
    {"Zhm3Actor__Setmood", ScriptThunk_Zhm3Actor__Setmood, (void *)ScriptAdapter_Zhm3Actor__Setmood, s_aTypes_Zhm3Actor__Setmood, 3, 0, "vwwf"},
    {"Zhm3Actor__Gettension", ScriptThunk_Zhm3Actor__Gettension, (void *)ScriptAdapter_Zhm3Actor__Gettension, s_aTypes_Zhm3Actor__Gettension, 1, 1, "fw"},
    {"Zhm3Actor__Settension", ScriptThunk_Zhm3Actor__Settension, (void *)ScriptAdapter_Zhm3Actor__Settension, s_aTypes_Zhm3Actor__Settension, 2, 0, "vww"},
    {"Zhm3Actor__Increasetension", ScriptThunk_Zhm3Actor__Increasetension, (void *)ScriptAdapter_Zhm3Actor__Increasetension, s_aTypes_Zhm3Actor__Increasetension, 3, 0, "vwwf"},
    {"Zhm3Actor__Releasetension", ScriptThunk_Zhm3Actor__Releasetension, (void *)ScriptAdapter_Zhm3Actor__Releasetension, s_aTypes_Zhm3Actor__Releasetension, 2, 0, "vww"},
    {"Zhm3Actor__Getmaxneed", ScriptThunk_Zhm3Actor__Getmaxneed, (void *)ScriptAdapter_Zhm3Actor__Getmaxneed, s_aTypes_Zhm3Actor__Getmaxneed, 2, 1, "wwf"},
    {"Zhm3Actor__Setneed", ScriptThunk_Zhm3Actor__Setneed, (void *)ScriptAdapter_Zhm3Actor__Setneed, s_aTypes_Zhm3Actor__Setneed, 3, 0, "vwwf"},
    {"Zhm3Actor__Setneedtime", ScriptThunk_Zhm3Actor__Setneedtime, (void *)ScriptAdapter_Zhm3Actor__Setneedtime, s_aTypes_Zhm3Actor__Setneedtime, 3, 0, "vwwf"},
    {"Zhm3Actor__Getneed", ScriptThunk_Zhm3Actor__Getneed, (void *)ScriptAdapter_Zhm3Actor__Getneed, s_aTypes_Zhm3Actor__Getneed, 2, 1, "fww"},
    {"Zhm3Actor__Lockubanim", ScriptThunk_Zhm3Actor__Lockubanim, (void *)ScriptAdapter_Zhm3Actor__Lockubanim, s_aTypes_Zhm3Actor__Lockubanim, 2, 0, "vww"},
    {"Zhm3Actor__Enableubholdanims", ScriptThunk_Zhm3Actor__Enableubholdanims, (void *)ScriptAdapter_Zhm3Actor__Enableubholdanims, s_aTypes_Zhm3Actor__Enableubholdanims, 1, 0, "vw"},
    {"Zhm3Actor__Disableubholdanims", ScriptThunk_Zhm3Actor__Disableubholdanims, (void *)ScriptAdapter_Zhm3Actor__Disableubholdanims, s_aTypes_Zhm3Actor__Disableubholdanims, 1, 0, "vw"},
    {"Zhm3Actor__Enableubholdanim", ScriptThunk_Zhm3Actor__Enableubholdanim, (void *)ScriptAdapter_Zhm3Actor__Enableubholdanim, s_aTypes_Zhm3Actor__Enableubholdanim, 1, 1, "ww"},
    {"Zhm3Actor__Isubanimlocked", ScriptThunk_Zhm3Actor__Isubanimlocked, (void *)ScriptAdapter_Zhm3Actor__Isubanimlocked, s_aTypes_Zhm3Actor__Isubanimlocked, 1, 1, "ww"},
    {"Zhm3Actor__Setscriptubanim", ScriptThunk_Zhm3Actor__Setscriptubanim, (void *)ScriptAdapter_Zhm3Actor__Setscriptubanim, s_aTypes_Zhm3Actor__Setscriptubanim, 2, 1, "www"},
    {"Zhm3Actor__Resetscriptubanim", ScriptThunk_Zhm3Actor__Resetscriptubanim, (void *)ScriptAdapter_Zhm3Actor__Resetscriptubanim, s_aTypes_Zhm3Actor__Resetscriptubanim, 1, 0, "vw"},
    {"Zhm3Actor__Playscriptubanim", ScriptThunk_Zhm3Actor__Playscriptubanim, (void *)ScriptAdapter_Zhm3Actor__Playscriptubanim, s_aTypes_Zhm3Actor__Playscriptubanim, 3, 1, "wwww"},
    {"Zhm3Actor__Playscriptubanimloop", ScriptThunk_Zhm3Actor__Playscriptubanimloop, (void *)ScriptAdapter_Zhm3Actor__Playscriptubanimloop, s_aTypes_Zhm3Actor__Playscriptubanimloop, 3, 1, "wwww"},
    {"Zhm3Actor__Stopscriptubanimplay", ScriptThunk_Zhm3Actor__Stopscriptubanimplay, (void *)ScriptAdapter_Zhm3Actor__Stopscriptubanimplay, s_aTypes_Zhm3Actor__Stopscriptubanimplay, 1, 1, "ww"},
    {"Zhm3Actor__Hasrunningubanim", ScriptThunk_Zhm3Actor__Hasrunningubanim, (void *)ScriptAdapter_Zhm3Actor__Hasrunningubanim, s_aTypes_Zhm3Actor__Hasrunningubanim, 1, 1, "ww"},
    {"Zhm3Actor__Setweapontemplate", ScriptThunk_Zhm3Actor__Setweapontemplate, (void *)ScriptAdapter_Zhm3Actor__Setweapontemplate, s_aTypes_Zhm3Actor__Setweapontemplate, 2, 0, "vww"},
    {"Zhm3Actor__Getweapontemplate", ScriptThunk_Zhm3Actor__Getweapontemplate, (void *)ScriptAdapter_Zhm3Actor__Getweapontemplate, s_aTypes_Zhm3Actor__Getweapontemplate, 1, 1, "ww"},
    {"Zhm3Actor__Setweapon", ScriptThunk_Zhm3Actor__Setweapon, (void *)ScriptAdapter_Zhm3Actor__Setweapon, s_aTypes_Zhm3Actor__Setweapon, 2, 0, "vww"},
    {"Zhm3Actor__Resetweapon", ScriptThunk_Zhm3Actor__Resetweapon, (void *)ScriptAdapter_Zhm3Actor__Resetweapon, s_aTypes_Zhm3Actor__Resetweapon, 1, 0, "vw"},
    {"Zhm3Actor__Getweapon", ScriptThunk_Zhm3Actor__Getweapon, (void *)ScriptAdapter_Zhm3Actor__Getweapon, s_aTypes_Zhm3Actor__Getweapon, 1, 1, "ww"},
    {"Zhm3Actor__Setammoinweapon", ScriptThunk_Zhm3Actor__Setammoinweapon, (void *)ScriptAdapter_Zhm3Actor__Setammoinweapon, s_aTypes_Zhm3Actor__Setammoinweapon, 2, 0, "vww"},
    {"Zhm3Actor__Pullweapon", ScriptThunk_Zhm3Actor__Pullweapon, (void *)ScriptAdapter_Zhm3Actor__Pullweapon, s_aTypes_Zhm3Actor__Pullweapon, 1, 0, "vw"},
    {"Zhm3Actor__Ownsownweapon", ScriptThunk_Zhm3Actor__Ownsownweapon, (void *)ScriptAdapter_Zhm3Actor__Ownsownweapon, s_aTypes_Zhm3Actor__Ownsownweapon, 1, 1, "ww"},
    {"Zhm3Actor__Isweapondrawn", ScriptThunk_Zhm3Actor__Isweapondrawn, (void *)ScriptAdapter_Zhm3Actor__Isweapondrawn, s_aTypes_Zhm3Actor__Isweapondrawn, 1, 1, "ww"},
    {"Zhm3Actor__Currentweaponcanbeholstered", ScriptThunk_Zhm3Actor__Currentweaponcanbeholstered, (void *)ScriptAdapter_Zhm3Actor__Currentweaponcanbeholstered, s_aTypes_Zhm3Actor__Currentweaponcanbeholstered, 1, 1, "ww"},
    {"Zhm3Actor__Holsterweapon", ScriptThunk_Zhm3Actor__Holsterweapon, (void *)ScriptAdapter_Zhm3Actor__Holsterweapon, s_aTypes_Zhm3Actor__Holsterweapon, 1, 1, "ww"},
    {"Zhm3Actor__Isholdingitem", ScriptThunk_Zhm3Actor__Isholdingitem, (void *)ScriptAdapter_Zhm3Actor__Isholdingitem, s_aTypes_Zhm3Actor__Isholdingitem, 1, 1, "ww"},
    {"Zhm3Actor__Hasfreehand", ScriptThunk_Zhm3Actor__Hasfreehand, (void *)ScriptAdapter_Zhm3Actor__Hasfreehand, s_aTypes_Zhm3Actor__Hasfreehand, 1, 1, "ww"},
    {"Zhm3Actor__Islinkactionrunning", ScriptThunk_Zhm3Actor__Islinkactionrunning, (void *)ScriptAdapter_Zhm3Actor__Islinkactionrunning, s_aTypes_Zhm3Actor__Islinkactionrunning, 1, 1, "ww"},
    {"Zhm3Actor__Putiteminrightpocket", ScriptThunk_Zhm3Actor__Putiteminrightpocket, (void *)ScriptAdapter_Zhm3Actor__Putiteminrightpocket, s_aTypes_Zhm3Actor__Putiteminrightpocket, 2, 0, "vww"},
    {"Zhm3Actor__Putiteminleftpocket", ScriptThunk_Zhm3Actor__Putiteminleftpocket, (void *)ScriptAdapter_Zhm3Actor__Putiteminleftpocket, s_aTypes_Zhm3Actor__Putiteminleftpocket, 2, 0, "vww"},
    {"Zhm3Actor__Pullitemfromrightpocket", ScriptThunk_Zhm3Actor__Pullitemfromrightpocket, (void *)ScriptAdapter_Zhm3Actor__Pullitemfromrightpocket, s_aTypes_Zhm3Actor__Pullitemfromrightpocket, 2, 1, "www"},
    {"Zhm3Actor__Pullitemfromleftpocket", ScriptThunk_Zhm3Actor__Pullitemfromleftpocket, (void *)ScriptAdapter_Zhm3Actor__Pullitemfromleftpocket, s_aTypes_Zhm3Actor__Pullitemfromleftpocket, 2, 1, "www"},
    {"Zhm3Actor__Setisholdingshootableiteml", ScriptThunk_Zhm3Actor__Setisholdingshootableiteml, (void *)ScriptAdapter_Zhm3Actor__Setisholdingshootableiteml, s_aTypes_Zhm3Actor__Setisholdingshootableiteml, 2, 0, "vww"},
    {"Zhm3Actor__Setisholdingshootableitemr", ScriptThunk_Zhm3Actor__Setisholdingshootableitemr, (void *)ScriptAdapter_Zhm3Actor__Setisholdingshootableitemr, s_aTypes_Zhm3Actor__Setisholdingshootableitemr, 2, 0, "vww"},
    {"Zhm3Actor__Makeitemvisible", ScriptThunk_Zhm3Actor__Makeitemvisible, (void *)ScriptAdapter_Zhm3Actor__Makeitemvisible, s_aTypes_Zhm3Actor__Makeitemvisible, 2, 0, "vww"},
    {"Zhm3Actor__Makeiteminvisible", ScriptThunk_Zhm3Actor__Makeiteminvisible, (void *)ScriptAdapter_Zhm3Actor__Makeiteminvisible, s_aTypes_Zhm3Actor__Makeiteminvisible, 2, 0, "vww"},
    {"Zhm3Actor__Makeactorvisible", ScriptThunk_Zhm3Actor__Makeactorvisible, (void *)ScriptAdapter_Zhm3Actor__Makeactorvisible, s_aTypes_Zhm3Actor__Makeactorvisible, 2, 1, "www"},
    {"Zhm3Actor__Makeactorinvisible", ScriptThunk_Zhm3Actor__Makeactorinvisible, (void *)ScriptAdapter_Zhm3Actor__Makeactorinvisible, s_aTypes_Zhm3Actor__Makeactorinvisible, 2, 1, "www"},
    {"Zhm3Actor__Removedecal", ScriptThunk_Zhm3Actor__Removedecal, (void *)ScriptAdapter_Zhm3Actor__Removedecal, s_aTypes_Zhm3Actor__Removedecal, 2, 0, "vww"},
    {"Zhm3Actor__Setvisibletypes", ScriptThunk_Zhm3Actor__Setvisibletypes, (void *)ScriptAdapter_Zhm3Actor__Setvisibletypes, s_aTypes_Zhm3Actor__Setvisibletypes, 2, 1, "www"},
    {"Zhm3Actor__Getvisibletypes", ScriptThunk_Zhm3Actor__Getvisibletypes, (void *)ScriptAdapter_Zhm3Actor__Getvisibletypes, s_aTypes_Zhm3Actor__Getvisibletypes, 1, 1, "ww"},
    {"Zhm3Actor__Setseerblind", ScriptThunk_Zhm3Actor__Setseerblind, (void *)ScriptAdapter_Zhm3Actor__Setseerblind, s_aTypes_Zhm3Actor__Setseerblind, 2, 0, "vww"},
    {"Zhm3Actor__Disablevision", ScriptThunk_Zhm3Actor__Disablevision, (void *)ScriptAdapter_Zhm3Actor__Disablevision, s_aTypes_Zhm3Actor__Disablevision, 2, 1, "www"},
    {"Zhm3Actor__Enablevision", ScriptThunk_Zhm3Actor__Enablevision, (void *)ScriptAdapter_Zhm3Actor__Enablevision, s_aTypes_Zhm3Actor__Enablevision, 2, 1, "www"},
    {"Zhm3Actor__Disablepickupclothes", ScriptThunk_Zhm3Actor__Disablepickupclothes, (void *)ScriptAdapter_Zhm3Actor__Disablepickupclothes, s_aTypes_Zhm3Actor__Disablepickupclothes, 2, 0, "vww"},
    {"Zhm3Actor__Enablepickupclothes", ScriptThunk_Zhm3Actor__Enablepickupclothes, (void *)ScriptAdapter_Zhm3Actor__Enablepickupclothes, s_aTypes_Zhm3Actor__Enablepickupclothes, 2, 0, "vww"},
    {"Zhm3Actor__Getvisibleprojectileweapons", ScriptThunk_Zhm3Actor__Getvisibleprojectileweapons, (void *)ScriptAdapter_Zhm3Actor__Getvisibleprojectileweapons, s_aTypes_Zhm3Actor__Getvisibleprojectileweapons, 4, 1, "wwpww"},
    {"Zhm3Actor__Isitemedible", ScriptThunk_Zhm3Actor__Isitemedible, (void *)ScriptAdapter_Zhm3Actor__Isitemedible, s_aTypes_Zhm3Actor__Isitemedible, 2, 1, "www"},
    {"Zhm3Actor__Isitemdrinkable", ScriptThunk_Zhm3Actor__Isitemdrinkable, (void *)ScriptAdapter_Zhm3Actor__Isitemdrinkable, s_aTypes_Zhm3Actor__Isitemdrinkable, 2, 1, "www"},
    {"Zhm3Actor__Getitemnumbitestotal", ScriptThunk_Zhm3Actor__Getitemnumbitestotal, (void *)ScriptAdapter_Zhm3Actor__Getitemnumbitestotal, s_aTypes_Zhm3Actor__Getitemnumbitestotal, 2, 1, "www"},
    {"Zhm3Actor__Getitemnumbites", ScriptThunk_Zhm3Actor__Getitemnumbites, (void *)ScriptAdapter_Zhm3Actor__Getitemnumbites, s_aTypes_Zhm3Actor__Getitemnumbites, 2, 1, "www"},
    {"Zhm3Actor__Removeitembite", ScriptThunk_Zhm3Actor__Removeitembite, (void *)ScriptAdapter_Zhm3Actor__Removeitembite, s_aTypes_Zhm3Actor__Removeitembite, 2, 1, "www"},
    {"Zhm3Actor__Restoreitembites", ScriptThunk_Zhm3Actor__Restoreitembites, (void *)ScriptAdapter_Zhm3Actor__Restoreitembites, s_aTypes_Zhm3Actor__Restoreitembites, 3, 0, "vwww"},
    {"Zhm3Actor__Getiteminfectiontype", ScriptThunk_Zhm3Actor__Getiteminfectiontype, (void *)ScriptAdapter_Zhm3Actor__Getiteminfectiontype, s_aTypes_Zhm3Actor__Getiteminfectiontype, 2, 1, "www"},
    {"Zhm3Actor__Aimweaponatgeom", ScriptThunk_Zhm3Actor__Aimweaponatgeom, (void *)ScriptAdapter_Zhm3Actor__Aimweaponatgeom, s_aTypes_Zhm3Actor__Aimweaponatgeom, 3, 0, "vwwf"},
    {"Zhm3Actor__Aimweaponatpos", ScriptThunk_Zhm3Actor__Aimweaponatpos, (void *)ScriptAdapter_Zhm3Actor__Aimweaponatpos, s_aTypes_Zhm3Actor__Aimweaponatpos, 3, 0, "vwpf"},
    {"Zhm3Actor__Fireweapon", ScriptThunk_Zhm3Actor__Fireweapon, (void *)ScriptAdapter_Zhm3Actor__Fireweapon, s_aTypes_Zhm3Actor__Fireweapon, 4, 0, "vwwfw"},
    {"Zhm3Actor__Playfireweaponsound", ScriptThunk_Zhm3Actor__Playfireweaponsound, (void *)ScriptAdapter_Zhm3Actor__Playfireweaponsound, s_aTypes_Zhm3Actor__Playfireweaponsound, 2, 0, "vww"},
    {"Zhm3Actor__M12_Albinofireweapon", ScriptThunk_Zhm3Actor__M12_Albinofireweapon, (void *)ScriptAdapter_Zhm3Actor__M12_Albinofireweapon, s_aTypes_Zhm3Actor__M12_Albinofireweapon, 4, 0, "vwwfw"},
    {"Zhm3Actor__Triggerweaponpush", ScriptThunk_Zhm3Actor__Triggerweaponpush, (void *)ScriptAdapter_Zhm3Actor__Triggerweaponpush, s_aTypes_Zhm3Actor__Triggerweaponpush, 2, 1, "www"},
    {"Zhm3Actor__Isaiminposition", ScriptThunk_Zhm3Actor__Isaiminposition, (void *)ScriptAdapter_Zhm3Actor__Isaiminposition, s_aTypes_Zhm3Actor__Isaiminposition, 1, 1, "ww"},
    {"Zhm3Actor__Isaimingattarget", ScriptThunk_Zhm3Actor__Isaimingattarget, (void *)ScriptAdapter_Zhm3Actor__Isaimingattarget, s_aTypes_Zhm3Actor__Isaimingattarget, 5, 1, "wwwfpp"},
    {"Zhm3Actor__Reloadweapon", ScriptThunk_Zhm3Actor__Reloadweapon, (void *)ScriptAdapter_Zhm3Actor__Reloadweapon, s_aTypes_Zhm3Actor__Reloadweapon, 2, 1, "www"},
    {"Zhm3Actor__Numberofshotsleft", ScriptThunk_Zhm3Actor__Numberofshotsleft, (void *)ScriptAdapter_Zhm3Actor__Numberofshotsleft, s_aTypes_Zhm3Actor__Numberofshotsleft, 1, 1, "ww"},
    {"Zhm3Actor__Isbodyknownandunchanged", ScriptThunk_Zhm3Actor__Isbodyknownandunchanged, (void *)ScriptAdapter_Zhm3Actor__Isbodyknownandunchanged, s_aTypes_Zhm3Actor__Isbodyknownandunchanged, 2, 1, "www"},
    {"Zhm3Actor__Registerdeadbody", ScriptThunk_Zhm3Actor__Registerdeadbody, (void *)ScriptAdapter_Zhm3Actor__Registerdeadbody, s_aTypes_Zhm3Actor__Registerdeadbody, 2, 0, "vww"},
    {"Zhm3Actor__Isobjectvisible", ScriptThunk_Zhm3Actor__Isobjectvisible, (void *)ScriptAdapter_Zhm3Actor__Isobjectvisible, s_aTypes_Zhm3Actor__Isobjectvisible, 2, 1, "www"},
    {"Zhm3Actor__Objectisinfront", ScriptThunk_Zhm3Actor__Objectisinfront, (void *)ScriptAdapter_Zhm3Actor__Objectisinfront, s_aTypes_Zhm3Actor__Objectisinfront, 2, 1, "www"},
    {"Zhm3Actor__Chkcolibeforeactor", ScriptThunk_Zhm3Actor__Chkcolibeforeactor, (void *)ScriptAdapter_Zhm3Actor__Chkcolibeforeactor, s_aTypes_Zhm3Actor__Chkcolibeforeactor, 4, 1, "fwffp"},
    {"Zhm3Actor__Isitemininventory", ScriptThunk_Zhm3Actor__Isitemininventory, (void *)ScriptAdapter_Zhm3Actor__Isitemininventory, s_aTypes_Zhm3Actor__Isitemininventory, 2, 1, "wws"},
    {"Zhm3Actor__Additemtoinventory", ScriptThunk_Zhm3Actor__Additemtoinventory, (void *)ScriptAdapter_Zhm3Actor__Additemtoinventory, s_aTypes_Zhm3Actor__Additemtoinventory, 2, 1, "www"},
    {"Zhm3Actor__Removeitemfrominventory", ScriptThunk_Zhm3Actor__Removeitemfrominventory, (void *)ScriptAdapter_Zhm3Actor__Removeitemfrominventory, s_aTypes_Zhm3Actor__Removeitemfrominventory, 2, 1, "www"},
    {"Zhm3Actor__Dumpinventorytoground", ScriptThunk_Zhm3Actor__Dumpinventorytoground, (void *)ScriptAdapter_Zhm3Actor__Dumpinventorytoground, s_aTypes_Zhm3Actor__Dumpinventorytoground, 1, 0, "vw"},
    {"Zhm3Actor__Undress", ScriptThunk_Zhm3Actor__Undress, (void *)ScriptAdapter_Zhm3Actor__Undress, s_aTypes_Zhm3Actor__Undress, 1, 1, "ww"},
    {"Zhm3Actor__Dress", ScriptThunk_Zhm3Actor__Dress, (void *)ScriptAdapter_Zhm3Actor__Dress, s_aTypes_Zhm3Actor__Dress, 2, 1, "www"},
    {"Zhm3Actor__Dialoglisten", ScriptThunk_Zhm3Actor__Dialoglisten, (void *)ScriptAdapter_Zhm3Actor__Dialoglisten, s_aTypes_Zhm3Actor__Dialoglisten, 1, 0, "vw"},
    {"Zhm3Actor__Dialogtalk", ScriptThunk_Zhm3Actor__Dialogtalk, (void *)ScriptAdapter_Zhm3Actor__Dialogtalk, s_aTypes_Zhm3Actor__Dialogtalk, 1, 0, "vw"},
    {"Zhm3Actor__Throwknifeatref", ScriptThunk_Zhm3Actor__Throwknifeatref, (void *)ScriptAdapter_Zhm3Actor__Throwknifeatref, s_aTypes_Zhm3Actor__Throwknifeatref, 3, 0, "vwww"},
    {"Zhm3Actor__Findsitdowngeom", ScriptThunk_Zhm3Actor__Findsitdowngeom, (void *)ScriptAdapter_Zhm3Actor__Findsitdowngeom, s_aTypes_Zhm3Actor__Findsitdowngeom, 6, 1, "wwpppww"},
    {"Zhm3Actor__Sitdown", ScriptThunk_Zhm3Actor__Sitdown, (void *)ScriptAdapter_Zhm3Actor__Sitdown, s_aTypes_Zhm3Actor__Sitdown, 3, 1, "wwww"},
    {"Zhm3Actor__Sitdowninstant", ScriptThunk_Zhm3Actor__Sitdowninstant, (void *)ScriptAdapter_Zhm3Actor__Sitdowninstant, s_aTypes_Zhm3Actor__Sitdowninstant, 3, 1, "wwww"},
    {"Zhm3Actor__Movechairifapplicable", ScriptThunk_Zhm3Actor__Movechairifapplicable, (void *)ScriptAdapter_Zhm3Actor__Movechairifapplicable, s_aTypes_Zhm3Actor__Movechairifapplicable, 3, 1, "wwww"},
    {"Zhm3Actor__Movechair", ScriptThunk_Zhm3Actor__Movechair, (void *)ScriptAdapter_Zhm3Actor__Movechair, s_aTypes_Zhm3Actor__Movechair, 3, 0, "vwww"},
    {"Zhm3Actor__Situp", ScriptThunk_Zhm3Actor__Situp, (void *)ScriptAdapter_Zhm3Actor__Situp, s_aTypes_Zhm3Actor__Situp, 1, 0, "vw"},
    {"Zhm3Actor__Findliedowngeom", ScriptThunk_Zhm3Actor__Findliedowngeom, (void *)ScriptAdapter_Zhm3Actor__Findliedowngeom, s_aTypes_Zhm3Actor__Findliedowngeom, 4, 1, "wwppw"},
    {"Zhm3Actor__Liedown", ScriptThunk_Zhm3Actor__Liedown, (void *)ScriptAdapter_Zhm3Actor__Liedown, s_aTypes_Zhm3Actor__Liedown, 2, 1, "www"},
    {"Zhm3Actor__Findlightswitch", ScriptThunk_Zhm3Actor__Findlightswitch, (void *)ScriptAdapter_Zhm3Actor__Findlightswitch, s_aTypes_Zhm3Actor__Findlightswitch, 1, 1, "ww"},
    {"Zhm3Actor__Togglelightswitch", ScriptThunk_Zhm3Actor__Togglelightswitch, (void *)ScriptAdapter_Zhm3Actor__Togglelightswitch, s_aTypes_Zhm3Actor__Togglelightswitch, 3, 0, "vwww"},
    {"Zhm3Actor__Getlightswitchstate", ScriptThunk_Zhm3Actor__Getlightswitchstate, (void *)ScriptAdapter_Zhm3Actor__Getlightswitchstate, s_aTypes_Zhm3Actor__Getlightswitchstate, 2, 1, "www"},
    {"Zhm3Actor__Getbodyposition", ScriptThunk_Zhm3Actor__Getbodyposition, (void *)ScriptAdapter_Zhm3Actor__Getbodyposition, s_aTypes_Zhm3Actor__Getbodyposition, 1, 1, "ww"},
    {"Zhm3Actor__Setbodyposition", ScriptThunk_Zhm3Actor__Setbodyposition, (void *)ScriptAdapter_Zhm3Actor__Setbodyposition, s_aTypes_Zhm3Actor__Setbodyposition, 2, 0, "vww"},
    {"Zhm3Actor__Setbodypositionunknown", ScriptThunk_Zhm3Actor__Setbodypositionunknown, (void *)ScriptAdapter_Zhm3Actor__Setbodypositionunknown, s_aTypes_Zhm3Actor__Setbodypositionunknown, 1, 0, "vw"},
    {"Zhm3Actor__Setbodypositionnormal", ScriptThunk_Zhm3Actor__Setbodypositionnormal, (void *)ScriptAdapter_Zhm3Actor__Setbodypositionnormal, s_aTypes_Zhm3Actor__Setbodypositionnormal, 1, 0, "vw"},
    {"Zhm3Actor__Sethmescort", ScriptThunk_Zhm3Actor__Sethmescort, (void *)ScriptAdapter_Zhm3Actor__Sethmescort, s_aTypes_Zhm3Actor__Sethmescort, 2, 0, "vww"},
    {"Zhm3Actor__Gethmescort", ScriptThunk_Zhm3Actor__Gethmescort, (void *)ScriptAdapter_Zhm3Actor__Gethmescort, s_aTypes_Zhm3Actor__Gethmescort, 1, 1, "ww"},
    {"Zhm3Actor__Playsound", ScriptThunk_Zhm3Actor__Playsound, (void *)ScriptAdapter_Zhm3Actor__Playsound, s_aTypes_Zhm3Actor__Playsound, 2, 0, "vww"},
    {"Zhm3Actor__Isweaponallowed", ScriptThunk_Zhm3Actor__Isweaponallowed, (void *)ScriptAdapter_Zhm3Actor__Isweaponallowed, s_aTypes_Zhm3Actor__Isweaponallowed, 2, 1, "www"},
    {"Zhm3Actor__Isweaponfoundathitman", ScriptThunk_Zhm3Actor__Isweaponfoundathitman, (void *)ScriptAdapter_Zhm3Actor__Isweaponfoundathitman, s_aTypes_Zhm3Actor__Isweaponfoundathitman, 1, 1, "ww"},
    {"Zhm3Actor__Transferhitmanweaponstoactor", ScriptThunk_Zhm3Actor__Transferhitmanweaponstoactor, (void *)ScriptAdapter_Zhm3Actor__Transferhitmanweaponstoactor, s_aTypes_Zhm3Actor__Transferhitmanweaponstoactor, 1, 1, "ww"},
    {"Zhm3Actor__Isonback", ScriptThunk_Zhm3Actor__Isonback, (void *)ScriptAdapter_Zhm3Actor__Isonback, s_aTypes_Zhm3Actor__Isonback, 1, 1, "ww"},
    {"Zhm3Actor__Setneardeath", ScriptThunk_Zhm3Actor__Setneardeath, (void *)ScriptAdapter_Zhm3Actor__Setneardeath, s_aTypes_Zhm3Actor__Setneardeath, 2, 0, "vww"},
    {"Zhm3Actor__Dropbloodstain", ScriptThunk_Zhm3Actor__Dropbloodstain, (void *)ScriptAdapter_Zhm3Actor__Dropbloodstain, s_aTypes_Zhm3Actor__Dropbloodstain, 1, 0, "vw"},
    {"Zhm3Actor__Activatebloodspurt", ScriptThunk_Zhm3Actor__Activatebloodspurt, (void *)ScriptAdapter_Zhm3Actor__Activatebloodspurt, s_aTypes_Zhm3Actor__Activatebloodspurt, 3, 0, "vwwp"},
    {"Zhm3Actor__Wantbloodstain", ScriptThunk_Zhm3Actor__Wantbloodstain, (void *)ScriptAdapter_Zhm3Actor__Wantbloodstain, s_aTypes_Zhm3Actor__Wantbloodstain, 2, 0, "vww"},
    {"Zhm3Actor__Setwantbloodonhit", ScriptThunk_Zhm3Actor__Setwantbloodonhit, (void *)ScriptAdapter_Zhm3Actor__Setwantbloodonhit, s_aTypes_Zhm3Actor__Setwantbloodonhit, 2, 0, "vww"},
    {"Zhm3Actor__Isactor", ScriptThunk_Zhm3Actor__Isactor, (void *)ScriptAdapter_Zhm3Actor__Isactor, s_aTypes_Zhm3Actor__Isactor, 2, 1, "www"},
    {"Zhm3Actor__Ishitmandraggingactor", ScriptThunk_Zhm3Actor__Ishitmandraggingactor, (void *)ScriptAdapter_Zhm3Actor__Ishitmandraggingactor, s_aTypes_Zhm3Actor__Ishitmandraggingactor, 2, 1, "www"},
    {"Zhm3Actor__Iswearingclothes", ScriptThunk_Zhm3Actor__Iswearingclothes, (void *)ScriptAdapter_Zhm3Actor__Iswearingclothes, s_aTypes_Zhm3Actor__Iswearingclothes, 2, 1, "www"},
    {"Zhm3Actor__Getoriginalsuit", ScriptThunk_Zhm3Actor__Getoriginalsuit, (void *)ScriptAdapter_Zhm3Actor__Getoriginalsuit, s_aTypes_Zhm3Actor__Getoriginalsuit, 2, 1, "www"},
    {"Zhm3Actor__Getflankingpos", ScriptThunk_Zhm3Actor__Getflankingpos, (void *)ScriptAdapter_Zhm3Actor__Getflankingpos, s_aTypes_Zhm3Actor__Getflankingpos, 4, 1, "wwwwp"},
    {"Zhm3Actor__Getbodycheckposdir", ScriptThunk_Zhm3Actor__Getbodycheckposdir, (void *)ScriptAdapter_Zhm3Actor__Getbodycheckposdir, s_aTypes_Zhm3Actor__Getbodycheckposdir, 4, 1, "wwwpp"},
    {"Zhm3Actor__Getposonpath", ScriptThunk_Zhm3Actor__Getposonpath, (void *)ScriptAdapter_Zhm3Actor__Getposonpath, s_aTypes_Zhm3Actor__Getposonpath, 4, 0, "vwwfp"},
    {"Zhm3Actor__Blowhitmandisguise", ScriptThunk_Zhm3Actor__Blowhitmandisguise, (void *)ScriptAdapter_Zhm3Actor__Blowhitmandisguise, s_aTypes_Zhm3Actor__Blowhitmandisguise, 1, 0, "vw"},
    {"Zhm3Actor__Generateaudioevent", ScriptThunk_Zhm3Actor__Generateaudioevent, (void *)ScriptAdapter_Zhm3Actor__Generateaudioevent, s_aTypes_Zhm3Actor__Generateaudioevent, 2, 0, "vww"},
    {"Zhm3Actor__Playactorspeech", ScriptThunk_Zhm3Actor__Playactorspeech, (void *)ScriptAdapter_Zhm3Actor__Playactorspeech, s_aTypes_Zhm3Actor__Playactorspeech, 3, 0, "vwww"},
    {"Zhm3Actor__Playresourceasspeech", ScriptThunk_Zhm3Actor__Playresourceasspeech, (void *)ScriptAdapter_Zhm3Actor__Playresourceasspeech, s_aTypes_Zhm3Actor__Playresourceasspeech, 2, 1, "www"},
    {"Zhm3Actor__Playlocaleresourceasspeech", ScriptThunk_Zhm3Actor__Playlocaleresourceasspeech, (void *)ScriptAdapter_Zhm3Actor__Playlocaleresourceasspeech, s_aTypes_Zhm3Actor__Playlocaleresourceasspeech, 2, 1, "wws"},
    {"Zhm3Actor__Getlocalesoundresource", ScriptThunk_Zhm3Actor__Getlocalesoundresource, (void *)ScriptAdapter_Zhm3Actor__Getlocalesoundresource, s_aTypes_Zhm3Actor__Getlocalesoundresource, 2, 1, "wws"},
    {"Zhm3Actor__Playrandomlocaleresourceasspeech", ScriptThunk_Zhm3Actor__Playrandomlocaleresourceasspeech, (void *)ScriptAdapter_Zhm3Actor__Playrandomlocaleresourceasspeech, s_aTypes_Zhm3Actor__Playrandomlocaleresourceasspeech, 2, 1, "wws"},
    {"Zhm3Actor__Isspeechplaying", ScriptThunk_Zhm3Actor__Isspeechplaying, (void *)ScriptAdapter_Zhm3Actor__Isspeechplaying, s_aTypes_Zhm3Actor__Isspeechplaying, 1, 1, "ww"},
    {"Zhm3Actor__Stopspeech", ScriptThunk_Zhm3Actor__Stopspeech, (void *)ScriptAdapter_Zhm3Actor__Stopspeech, s_aTypes_Zhm3Actor__Stopspeech, 1, 0, "vw"},
    {"Zhm3Actor__Bite", ScriptThunk_Zhm3Actor__Bite, (void *)ScriptAdapter_Zhm3Actor__Bite, s_aTypes_Zhm3Actor__Bite, 6, 0, "vwwppff"},
    {"Zhm3Actor__Punch", ScriptThunk_Zhm3Actor__Punch, (void *)ScriptAdapter_Zhm3Actor__Punch, s_aTypes_Zhm3Actor__Punch, 1, 0, "vw"},
    {"Zhm3Actor__Stungunattack", ScriptThunk_Zhm3Actor__Stungunattack, (void *)ScriptAdapter_Zhm3Actor__Stungunattack, s_aTypes_Zhm3Actor__Stungunattack, 1, 0, "vw"},
    {"Zhm3Actor__Activaterigidbody", ScriptThunk_Zhm3Actor__Activaterigidbody, (void *)ScriptAdapter_Zhm3Actor__Activaterigidbody, s_aTypes_Zhm3Actor__Activaterigidbody, 1, 0, "vw"},
    {"Zhm3Actor__Userigidbodyonpush", ScriptThunk_Zhm3Actor__Userigidbodyonpush, (void *)ScriptAdapter_Zhm3Actor__Userigidbodyonpush, s_aTypes_Zhm3Actor__Userigidbodyonpush, 2, 0, "vww"},
    {"Zhm3Actor__Useubragdoll", ScriptThunk_Zhm3Actor__Useubragdoll, (void *)ScriptAdapter_Zhm3Actor__Useubragdoll, s_aTypes_Zhm3Actor__Useubragdoll, 2, 0, "vww"},
    {"Zhm3Actor__Dragbody", ScriptThunk_Zhm3Actor__Dragbody, (void *)ScriptAdapter_Zhm3Actor__Dragbody, s_aTypes_Zhm3Actor__Dragbody, 2, 0, "vww"},
    {"Zhm3Actor__Actorbeingpushed", ScriptThunk_Zhm3Actor__Actorbeingpushed, (void *)ScriptAdapter_Zhm3Actor__Actorbeingpushed, s_aTypes_Zhm3Actor__Actorbeingpushed, 1, 1, "ww"},
    {"Zhm3Actor__Isactorbeingkilled", ScriptThunk_Zhm3Actor__Isactorbeingkilled, (void *)ScriptAdapter_Zhm3Actor__Isactorbeingkilled, s_aTypes_Zhm3Actor__Isactorbeingkilled, 2, 1, "www"},
    {"Zhm3Actor__Changeintobodybag", ScriptThunk_Zhm3Actor__Changeintobodybag, (void *)ScriptAdapter_Zhm3Actor__Changeintobodybag, s_aTypes_Zhm3Actor__Changeintobodybag, 2, 0, "vww"},
    {"Zhm3Actor__Isbodybag", ScriptThunk_Zhm3Actor__Isbodybag, (void *)ScriptAdapter_Zhm3Actor__Isbodybag, s_aTypes_Zhm3Actor__Isbodybag, 2, 1, "www"},
    {"Zhm3Actor__Maybebodybagged", ScriptThunk_Zhm3Actor__Maybebodybagged, (void *)ScriptAdapter_Zhm3Actor__Maybebodybagged, s_aTypes_Zhm3Actor__Maybebodybagged, 2, 1, "www"},
    {"Zhm3Actor__Setmaybebodybagged", ScriptThunk_Zhm3Actor__Setmaybebodybagged, (void *)ScriptAdapter_Zhm3Actor__Setmaybebodybagged, s_aTypes_Zhm3Actor__Setmaybebodybagged, 2, 0, "vww"},
    {"Zhm3Actor__Setignorehelprequests", ScriptThunk_Zhm3Actor__Setignorehelprequests, (void *)ScriptAdapter_Zhm3Actor__Setignorehelprequests, s_aTypes_Zhm3Actor__Setignorehelprequests, 2, 0, "vww"},
    {"Zhm3Actor__Setissearching", ScriptThunk_Zhm3Actor__Setissearching, (void *)ScriptAdapter_Zhm3Actor__Setissearching, s_aTypes_Zhm3Actor__Setissearching, 2, 0, "vww"},
    {"Zhm3Actor__Disabledrag", ScriptThunk_Zhm3Actor__Disabledrag, (void *)ScriptAdapter_Zhm3Actor__Disabledrag, s_aTypes_Zhm3Actor__Disabledrag, 2, 0, "vww"},
    {"Zhm3Actor__Getnumberofavailableragdolls", ScriptThunk_Zhm3Actor__Getnumberofavailableragdolls, (void *)ScriptAdapter_Zhm3Actor__Getnumberofavailableragdolls, s_aTypes_Zhm3Actor__Getnumberofavailableragdolls, 1, 1, "ww"},
    {"Zhm3Actor__Setactorspecies", ScriptThunk_Zhm3Actor__Setactorspecies, (void *)ScriptAdapter_Zhm3Actor__Setactorspecies, s_aTypes_Zhm3Actor__Setactorspecies, 2, 0, "vww"},
    {"Zhm3Actor__Sendeventtoactorswithinbox", ScriptThunk_Zhm3Actor__Sendeventtoactorswithinbox, (void *)ScriptAdapter_Zhm3Actor__Sendeventtoactorswithinbox, s_aTypes_Zhm3Actor__Sendeventtoactorswithinbox, 3, 0, "vwpw"},
    {"Zhm3Actor__Playanimwithcamerabone", ScriptThunk_Zhm3Actor__Playanimwithcamerabone, (void *)ScriptAdapter_Zhm3Actor__Playanimwithcamerabone, s_aTypes_Zhm3Actor__Playanimwithcamerabone, 2, 1, "www"},
    {"Zhm3Actor__Findclosestcharactertype", ScriptThunk_Zhm3Actor__Findclosestcharactertype, (void *)ScriptAdapter_Zhm3Actor__Findclosestcharactertype, s_aTypes_Zhm3Actor__Findclosestcharactertype, 4, 1, "wwwpf"},
    {"Zhm3Actor__Disableragdollanddieanim", ScriptThunk_Zhm3Actor__Disableragdollanddieanim, (void *)ScriptAdapter_Zhm3Actor__Disableragdollanddieanim, s_aTypes_Zhm3Actor__Disableragdollanddieanim, 1, 0, "vw"},
    {"Zhm3Actor__Dummy", ScriptThunk_Zhm3Actor__Dummy, (void *)ScriptAdapter_Zhm3Actor__Dummy, s_aTypes_Zhm3Actor__Dummy, 1, 0, "vw"},
    {"Zhm3Actor__Repairutilbox", ScriptThunk_Zhm3Actor__Repairutilbox, (void *)ScriptAdapter_Zhm3Actor__Repairutilbox, s_aTypes_Zhm3Actor__Repairutilbox, 2, 0, "vww"},
    {"Zhm3Actor__Terminatecurrentlnkaction", ScriptThunk_Zhm3Actor__Terminatecurrentlnkaction, (void *)ScriptAdapter_Zhm3Actor__Terminatecurrentlnkaction, s_aTypes_Zhm3Actor__Terminatecurrentlnkaction, 1, 0, "vw"},
    {"Zhm3Actor__Getsecuritydeviceloopingsound", ScriptThunk_Zhm3Actor__Getsecuritydeviceloopingsound, (void *)ScriptAdapter_Zhm3Actor__Getsecuritydeviceloopingsound, s_aTypes_Zhm3Actor__Getsecuritydeviceloopingsound, 2, 1, "www"},
    {"Zhm3Actor__Getsecuritydeviceweaponfoundsound", ScriptThunk_Zhm3Actor__Getsecuritydeviceweaponfoundsound, (void *)ScriptAdapter_Zhm3Actor__Getsecuritydeviceweaponfoundsound, s_aTypes_Zhm3Actor__Getsecuritydeviceweaponfoundsound, 2, 1, "www"},
    {"Zhm3Actor__Activateragdollnextframe", ScriptThunk_Zhm3Actor__Activateragdollnextframe, (void *)ScriptAdapter_Zhm3Actor__Activateragdollnextframe, s_aTypes_Zhm3Actor__Activateragdollnextframe, 1, 0, "vw"},
    {"Zhm3Actor__Activateragdoll", ScriptThunk_Zhm3Actor__Activateragdoll, (void *)ScriptAdapter_Zhm3Actor__Activateragdoll, s_aTypes_Zhm3Actor__Activateragdoll, 1, 1, "ww"},
    {"Zhm3Actor__Hitragdoll", ScriptThunk_Zhm3Actor__Hitragdoll, (void *)ScriptAdapter_Zhm3Actor__Hitragdoll, s_aTypes_Zhm3Actor__Hitragdoll, 4, 0, "vwppf"},
    {"Zhm3Actor__Ishitmanvisible", ScriptThunk_Zhm3Actor__Ishitmanvisible, (void *)ScriptAdapter_Zhm3Actor__Ishitmanvisible, s_aTypes_Zhm3Actor__Ishitmanvisible, 1, 1, "ww"},
    {"Zhm3Actor__Setignoredisguise", ScriptThunk_Zhm3Actor__Setignoredisguise, (void *)ScriptAdapter_Zhm3Actor__Setignoredisguise, s_aTypes_Zhm3Actor__Setignoredisguise, 2, 0, "vww"},
    {"Zhm3Actor__Isignoredisguise", ScriptThunk_Zhm3Actor__Isignoredisguise, (void *)ScriptAdapter_Zhm3Actor__Isignoredisguise, s_aTypes_Zhm3Actor__Isignoredisguise, 1, 1, "ww"},
    {"Zhm3Actor__Canplayanimpf", ScriptThunk_Zhm3Actor__Canplayanimpf, (void *)ScriptAdapter_Zhm3Actor__Canplayanimpf, s_aTypes_Zhm3Actor__Canplayanimpf, 3, 1, "wwww"},
    {"Zhm3Actor__Setposdiractor", ScriptThunk_Zhm3Actor__Setposdiractor, (void *)ScriptAdapter_Zhm3Actor__Setposdiractor, s_aTypes_Zhm3Actor__Setposdiractor, 3, 0, "vwpp"},
    {"Zhm3Actor__Calculatestopdistancetoavoidobstacle", ScriptThunk_Zhm3Actor__Calculatestopdistancetoavoidobstacle, (void *)ScriptAdapter_Zhm3Actor__Calculatestopdistancetoavoidobstacle, s_aTypes_Zhm3Actor__Calculatestopdistancetoavoidobstacle, 1, 1, "fw"},
    {"Zhm3Actor__Setinterruptable", ScriptThunk_Zhm3Actor__Setinterruptable, (void *)ScriptAdapter_Zhm3Actor__Setinterruptable, s_aTypes_Zhm3Actor__Setinterruptable, 2, 0, "vww"},
    {"Zhm3Actor__Positionlock", ScriptThunk_Zhm3Actor__Positionlock, (void *)ScriptAdapter_Zhm3Actor__Positionlock, s_aTypes_Zhm3Actor__Positionlock, 1, 0, "vw"},
    {"Zhm3Actor__Positionunlock", ScriptThunk_Zhm3Actor__Positionunlock, (void *)ScriptAdapter_Zhm3Actor__Positionunlock, s_aTypes_Zhm3Actor__Positionunlock, 1, 0, "vw"},
    {"Zhm3Actor__Isanimubanim", ScriptThunk_Zhm3Actor__Isanimubanim, (void *)ScriptAdapter_Zhm3Actor__Isanimubanim, s_aTypes_Zhm3Actor__Isanimubanim, 2, 1, "www"},
    {"Zhm3Actor__Getangletoactor2", ScriptThunk_Zhm3Actor__Getangletoactor2, (void *)ScriptAdapter_Zhm3Actor__Getangletoactor2, s_aTypes_Zhm3Actor__Getangletoactor2, 3, 1, "fwww"},
    {"Zhm3Actor__Addmouthemitter", ScriptThunk_Zhm3Actor__Addmouthemitter, (void *)ScriptAdapter_Zhm3Actor__Addmouthemitter, s_aTypes_Zhm3Actor__Addmouthemitter, 2, 0, "vww"},
    {"Zhm3Actor__Removemouthemitter", ScriptThunk_Zhm3Actor__Removemouthemitter, (void *)ScriptAdapter_Zhm3Actor__Removemouthemitter, s_aTypes_Zhm3Actor__Removemouthemitter, 2, 0, "vww"},
    {"Zhm3Actor__Onpickupitem", ScriptThunk_Zhm3Actor__Onpickupitem, (void *)ScriptAdapter_Zhm3Actor__Onpickupitem, s_aTypes_Zhm3Actor__Onpickupitem, 2, 0, "vww"},
    {"Zhm3Actor__Isenteringorleavingelevator", ScriptThunk_Zhm3Actor__Isenteringorleavingelevator, (void *)ScriptAdapter_Zhm3Actor__Isenteringorleavingelevator, s_aTypes_Zhm3Actor__Isenteringorleavingelevator, 1, 1, "ww"},
    {"Zhm3Actor__Isinorusingelevator", ScriptThunk_Zhm3Actor__Isinorusingelevator, (void *)ScriptAdapter_Zhm3Actor__Isinorusingelevator, s_aTypes_Zhm3Actor__Isinorusingelevator, 1, 1, "ww"},
    {"Zhm3Actor__Isinoutsidelocation", ScriptThunk_Zhm3Actor__Isinoutsidelocation, (void *)ScriptAdapter_Zhm3Actor__Isinoutsidelocation, s_aTypes_Zhm3Actor__Isinoutsidelocation, 1, 1, "ww"},
    {"Zhm3Actor__Isinelevator", ScriptThunk_Zhm3Actor__Isinelevator, (void *)ScriptAdapter_Zhm3Actor__Isinelevator, s_aTypes_Zhm3Actor__Isinelevator, 1, 1, "ww"},
    {"Zhm3Actor__Getelevatorhatchgeom", ScriptThunk_Zhm3Actor__Getelevatorhatchgeom, (void *)ScriptAdapter_Zhm3Actor__Getelevatorhatchgeom, s_aTypes_Zhm3Actor__Getelevatorhatchgeom, 1, 1, "ww"},
    {"Zhm3Actor__Broadcasttoothersinelevator", ScriptThunk_Zhm3Actor__Broadcasttoothersinelevator, (void *)ScriptAdapter_Zhm3Actor__Broadcasttoothersinelevator, s_aTypes_Zhm3Actor__Broadcasttoothersinelevator, 3, 0, "vwwp"},
    {"Zhm3Actor__Isaccidentkilled", ScriptThunk_Zhm3Actor__Isaccidentkilled, (void *)ScriptAdapter_Zhm3Actor__Isaccidentkilled, s_aTypes_Zhm3Actor__Isaccidentkilled, 1, 1, "ww"},
    {"Zhm3Actor__Ispointinsideelevatorarea", ScriptThunk_Zhm3Actor__Ispointinsideelevatorarea, (void *)ScriptAdapter_Zhm3Actor__Ispointinsideelevatorarea, s_aTypes_Zhm3Actor__Ispointinsideelevatorarea, 2, 1, "wwp"},
    {"Zhm3Actor__Setsuspectedsuit", ScriptThunk_Zhm3Actor__Setsuspectedsuit, (void *)ScriptAdapter_Zhm3Actor__Setsuspectedsuit, s_aTypes_Zhm3Actor__Setsuspectedsuit, 2, 0, "vww"},
    {"Zhm3Actor__Ishitmanhidingbehindnextdoor", ScriptThunk_Zhm3Actor__Ishitmanhidingbehindnextdoor, (void *)ScriptAdapter_Zhm3Actor__Ishitmanhidingbehindnextdoor, s_aTypes_Zhm3Actor__Ishitmanhidingbehindnextdoor, 3, 1, "wwpp"},
    {"Zhm3Actor__Idlelookat", ScriptThunk_Zhm3Actor__Idlelookat, (void *)ScriptAdapter_Zhm3Actor__Idlelookat, s_aTypes_Zhm3Actor__Idlelookat, 2, 0, "vww"},
    {"Zhm3Actor__Setdisableragdollforshots", ScriptThunk_Zhm3Actor__Setdisableragdollforshots, (void *)ScriptAdapter_Zhm3Actor__Setdisableragdollforshots, s_aTypes_Zhm3Actor__Setdisableragdollforshots, 2, 0, "vww"},
    {"Zactor__Setscriptpaused", ScriptThunk_Zactor__Setscriptpaused, (void *)ScriptAdapter_Zactor__Setscriptpaused, s_aTypes_Zactor__Setscriptpaused, 2, 0, "vww"},
    {"Zactor__Setmoveset", ScriptThunk_Zactor__Setmoveset, (void *)ScriptAdapter_Zactor__Setmoveset, s_aTypes_Zactor__Setmoveset, 3, 0, "vwww"},
    {"Zactor__Stopmovementatdistance", ScriptThunk_Zactor__Stopmovementatdistance, (void *)ScriptAdapter_Zactor__Stopmovementatdistance, s_aTypes_Zactor__Stopmovementatdistance, 2, 0, "vwf"},
    {"Zactor__Setmovespeedmultiplier", ScriptThunk_Zactor__Setmovespeedmultiplier, (void *)ScriptAdapter_Zactor__Setmovespeedmultiplier, s_aTypes_Zactor__Setmovespeedmultiplier, 2, 0, "vwf"},
    {"Zactor__Getactorspeed", ScriptThunk_Zactor__Getactorspeed, (void *)ScriptAdapter_Zactor__Getactorspeed, s_aTypes_Zactor__Getactorspeed, 2, 1, "fww"},
    {"Zactor__Dontstop", ScriptThunk_Zactor__Dontstop, (void *)ScriptAdapter_Zactor__Dontstop, s_aTypes_Zactor__Dontstop, 2, 0, "vww"},
    {"Zactor__Movetoposq", ScriptThunk_Zactor__Movetoposq, (void *)ScriptAdapter_Zactor__Movetoposq, s_aTypes_Zactor__Movetoposq, 5, 1, "wwpfww"},
    {"Zactor__Movetolocationq", ScriptThunk_Zactor__Movetolocationq, (void *)ScriptAdapter_Zactor__Movetolocationq, s_aTypes_Zactor__Movetolocationq, 5, 1, "wwwfww"},
    {"Zactor__Stoppath", ScriptThunk_Zactor__Stoppath, (void *)ScriptAdapter_Zactor__Stoppath, s_aTypes_Zactor__Stoppath, 1, 0, "vw"},
    {"Zactor__Setstopdistance", ScriptThunk_Zactor__Setstopdistance, (void *)ScriptAdapter_Zactor__Setstopdistance, s_aTypes_Zactor__Setstopdistance, 2, 0, "vwf"},
    {"Zactor__Setpathnotify", ScriptThunk_Zactor__Setpathnotify, (void *)ScriptAdapter_Zactor__Setpathnotify, s_aTypes_Zactor__Setpathnotify, 2, 0, "vwf"},
    {"Zactor__Setupdateposition", ScriptThunk_Zactor__Setupdateposition, (void *)ScriptAdapter_Zactor__Setupdateposition, s_aTypes_Zactor__Setupdateposition, 2, 0, "vww"},
    {"Zactor__Lockmovement", ScriptThunk_Zactor__Lockmovement, (void *)ScriptAdapter_Zactor__Lockmovement, s_aTypes_Zactor__Lockmovement, 1, 0, "vw"},
    {"Zactor__Unlockmovement", ScriptThunk_Zactor__Unlockmovement, (void *)ScriptAdapter_Zactor__Unlockmovement, s_aTypes_Zactor__Unlockmovement, 1, 0, "vw"},
    {"Zactor__Clearreservation", ScriptThunk_Zactor__Clearreservation, (void *)ScriptAdapter_Zactor__Clearreservation, s_aTypes_Zactor__Clearreservation, 1, 0, "vw"},
    {"Zactor__Ignorereservations", ScriptThunk_Zactor__Ignorereservations, (void *)ScriptAdapter_Zactor__Ignorereservations, s_aTypes_Zactor__Ignorereservations, 1, 0, "vw"},
    {"Zactor__Usereservations", ScriptThunk_Zactor__Usereservations, (void *)ScriptAdapter_Zactor__Usereservations, s_aTypes_Zactor__Usereservations, 1, 0, "vw"},
    {"Zactor__Isragdollactive", ScriptThunk_Zactor__Isragdollactive, (void *)ScriptAdapter_Zactor__Isragdollactive, s_aTypes_Zactor__Isragdollactive, 2, 1, "www"},
    {"Zactor__Isdead", ScriptThunk_Zactor__Isdead, (void *)ScriptAdapter_Zactor__Isdead, s_aTypes_Zactor__Isdead, 1, 1, "ww"},
    {"Zactor__Isunconscious", ScriptThunk_Zactor__Isunconscious, (void *)ScriptAdapter_Zactor__Isunconscious, s_aTypes_Zactor__Isunconscious, 1, 1, "ww"},
    {"Zactor__Isawake", ScriptThunk_Zactor__Isawake, (void *)ScriptAdapter_Zactor__Isawake, s_aTypes_Zactor__Isawake, 1, 1, "ww"},
    {"Zactor__Getactorstate", ScriptThunk_Zactor__Getactorstate, (void *)ScriptAdapter_Zactor__Getactorstate, s_aTypes_Zactor__Getactorstate, 1, 1, "ww"},
    {"Zactor__Setawake", ScriptThunk_Zactor__Setawake, (void *)ScriptAdapter_Zactor__Setawake, s_aTypes_Zactor__Setawake, 1, 0, "vw"},
    {"Zactor__Setunconscious", ScriptThunk_Zactor__Setunconscious, (void *)ScriptAdapter_Zactor__Setunconscious, s_aTypes_Zactor__Setunconscious, 1, 0, "vw"},
    {"Zactor__Setsleeping", ScriptThunk_Zactor__Setsleeping, (void *)ScriptAdapter_Zactor__Setsleeping, s_aTypes_Zactor__Setsleeping, 1, 0, "vw"},
    {"Zactor__Setdead", ScriptThunk_Zactor__Setdead, (void *)ScriptAdapter_Zactor__Setdead, s_aTypes_Zactor__Setdead, 1, 0, "vw"},
    {"Zactor__Lookat", ScriptThunk_Zactor__Lookat, (void *)ScriptAdapter_Zactor__Lookat, s_aTypes_Zactor__Lookat, 2, 0, "vww"},
    {"Zactor__Getlookat", ScriptThunk_Zactor__Getlookat, (void *)ScriptAdapter_Zactor__Getlookat, s_aTypes_Zactor__Getlookat, 1, 1, "ww"},
    {"Zactor__Enablelookat", ScriptThunk_Zactor__Enablelookat, (void *)ScriptAdapter_Zactor__Enablelookat, s_aTypes_Zactor__Enablelookat, 2, 0, "vww"},
    {"Zactor__Islookatenabled", ScriptThunk_Zactor__Islookatenabled, (void *)ScriptAdapter_Zactor__Islookatenabled, s_aTypes_Zactor__Islookatenabled, 1, 1, "ww"},
    {"Zactor__Setactorposdir", ScriptThunk_Zactor__Setactorposdir, (void *)ScriptAdapter_Zactor__Setactorposdir, s_aTypes_Zactor__Setactorposdir, 3, 0, "vwpp"},
    {"Zactor__Copytoref", ScriptThunk_Zactor__Copytoref, (void *)ScriptAdapter_Zactor__Copytoref, s_aTypes_Zactor__Copytoref, 2, 0, "vww"},
    {"Zactor__Setvisfov", ScriptThunk_Zactor__Setvisfov, (void *)ScriptAdapter_Zactor__Setvisfov, s_aTypes_Zactor__Setvisfov, 2, 0, "vwf"},
    {"Zactor__Isonstairs", ScriptThunk_Zactor__Isonstairs, (void *)ScriptAdapter_Zactor__Isonstairs, s_aTypes_Zactor__Isonstairs, 1, 1, "ww"},
    {"Zactor__Setshootintoground", ScriptThunk_Zactor__Setshootintoground, (void *)ScriptAdapter_Zactor__Setshootintoground, s_aTypes_Zactor__Setshootintoground, 2, 0, "vww"},
    {"Zactor__Setshootintogroundinfullbody", ScriptThunk_Zactor__Setshootintogroundinfullbody, (void *)ScriptAdapter_Zactor__Setshootintogroundinfullbody, s_aTypes_Zactor__Setshootintogroundinfullbody, 2, 0, "vww"},
    {"Zactor__Getboidspeed", ScriptThunk_Zactor__Getboidspeed, (void *)ScriptAdapter_Zactor__Getboidspeed, s_aTypes_Zactor__Getboidspeed, 1, 1, "fw"},
    {"Zactor__Inactivateboid", ScriptThunk_Zactor__Inactivateboid, (void *)ScriptAdapter_Zactor__Inactivateboid, s_aTypes_Zactor__Inactivateboid, 1, 0, "vw"},
    {"Zactor__Placeactorinmovinggroup", ScriptThunk_Zactor__Placeactorinmovinggroup, (void *)ScriptAdapter_Zactor__Placeactorinmovinggroup, s_aTypes_Zactor__Placeactorinmovinggroup, 3, 0, "vwww"},
    {"Zactor__Removeactorfrommovinggroup", ScriptThunk_Zactor__Removeactorfrommovinggroup, (void *)ScriptAdapter_Zactor__Removeactorfrommovinggroup, s_aTypes_Zactor__Removeactorfrommovinggroup, 2, 0, "vww"},
    {"Zactor__Getnumoftransitions", ScriptThunk_Zactor__Getnumoftransitions, (void *)ScriptAdapter_Zactor__Getnumoftransitions, s_aTypes_Zactor__Getnumoftransitions, 2, 1, "www"},
    {"Zactor__Setnumoftransitions", ScriptThunk_Zactor__Setnumoftransitions, (void *)ScriptAdapter_Zactor__Setnumoftransitions, s_aTypes_Zactor__Setnumoftransitions, 3, 0, "vwww"},
    {"Zactor__Setfootwearmaterial", ScriptThunk_Zactor__Setfootwearmaterial, (void *)ScriptAdapter_Zactor__Setfootwearmaterial, s_aTypes_Zactor__Setfootwearmaterial, 2, 0, "vww"},
    {"Zactor__Setmovepoolweight", ScriptThunk_Zactor__Setmovepoolweight, (void *)ScriptAdapter_Zactor__Setmovepoolweight, s_aTypes_Zactor__Setmovepoolweight, 2, 0, "vwf"},
    {"Zactor__Sethandtarget", ScriptThunk_Zactor__Sethandtarget, (void *)ScriptAdapter_Zactor__Sethandtarget, s_aTypes_Zactor__Sethandtarget, 4, 0, "vwwwf"},
    {"Zactor__Getvariant", ScriptThunk_Zactor__Getvariant, (void *)ScriptAdapter_Zactor__Getvariant, s_aTypes_Zactor__Getvariant, 1, 1, "ww"},
    {"Zactor__Setvariant", ScriptThunk_Zactor__Setvariant, (void *)ScriptAdapter_Zactor__Setvariant, s_aTypes_Zactor__Setvariant, 2, 0, "vww"},
    {"Zactor__Addtoforcedrawoffscreenlist", ScriptThunk_Zactor__Addtoforcedrawoffscreenlist, (void *)ScriptAdapter_Zactor__Addtoforcedrawoffscreenlist, s_aTypes_Zactor__Addtoforcedrawoffscreenlist, 1, 0, "vw"},
    {"Zactor__Removefromforcedrawoffscreenlist", ScriptThunk_Zactor__Removefromforcedrawoffscreenlist, (void *)ScriptAdapter_Zactor__Removefromforcedrawoffscreenlist, s_aTypes_Zactor__Removefromforcedrawoffscreenlist, 1, 0, "vw"},
    {"Zactor__Turnactor", ScriptThunk_Zactor__Turnactor, (void *)ScriptAdapter_Zactor__Turnactor, s_aTypes_Zactor__Turnactor, 2, 0, "vwf"},
    {"Zactor__Setcanopendoors", ScriptThunk_Zactor__Setcanopendoors, (void *)ScriptAdapter_Zactor__Setcanopendoors, s_aTypes_Zactor__Setcanopendoors, 2, 0, "vww"},
    {"Hm3Gui__Displayinfo", ScriptThunk_Hm3Gui__Displayinfo, (void *)ScriptAdapter_Hm3Gui__Displayinfo, s_aTypes_Hm3Gui__Displayinfo, 1, 0, "vs"},
    {"Hm3Gui__Displaypipinfo", ScriptThunk_Hm3Gui__Displaypipinfo, (void *)ScriptAdapter_Hm3Gui__Displaypipinfo, s_aTypes_Hm3Gui__Displaypipinfo, 1, 0, "vs"},
    {"Hm3Gui__Displaywarning", ScriptThunk_Hm3Gui__Displaywarning, (void *)ScriptAdapter_Hm3Gui__Displaywarning, s_aTypes_Hm3Gui__Displaywarning, 1, 0, "vs"},
    {"Hm3Gui__Displaypipwarning", ScriptThunk_Hm3Gui__Displaypipwarning, (void *)ScriptAdapter_Hm3Gui__Displaypipwarning, s_aTypes_Hm3Gui__Displaypipwarning, 1, 0, "vs"},
    {"Hm3Gui__Displayhint", ScriptThunk_Hm3Gui__Displayhint, (void *)ScriptAdapter_Hm3Gui__Displayhint, s_aTypes_Hm3Gui__Displayhint, 1, 0, "vs"},
    {"Hm3Gui__Displaysubtitle", ScriptThunk_Hm3Gui__Displaysubtitle, (void *)ScriptAdapter_Hm3Gui__Displaysubtitle, s_aTypes_Hm3Gui__Displaysubtitle, 1, 0, "vs"},
    {"Hm3Gui__Displaysubtitletimed", ScriptThunk_Hm3Gui__Displaysubtitletimed, (void *)ScriptAdapter_Hm3Gui__Displaysubtitletimed, s_aTypes_Hm3Gui__Displaysubtitletimed, 2, 0, "vsf"},
    {"Silevelcontrol__Missioncompleted", ScriptThunk_Silevelcontrol__Missioncompleted, (void *)ScriptAdapter_Silevelcontrol__Missioncompleted, s_aTypes_Silevelcontrol__Missioncompleted, 0, 0, "v"},
    {"Silevelcontrol__Missionfailed", ScriptThunk_Silevelcontrol__Missionfailed, (void *)ScriptAdapter_Silevelcontrol__Missionfailed, s_aTypes_Silevelcontrol__Missionfailed, 1, 0, "vs"},
    {"Silevelcontrol__Characterkilled", ScriptThunk_Silevelcontrol__Characterkilled, (void *)ScriptAdapter_Silevelcontrol__Characterkilled, s_aTypes_Silevelcontrol__Characterkilled, 1, 0, "vw"},
    {"Silevelcontrol__Characterharmed", ScriptThunk_Silevelcontrol__Characterharmed, (void *)ScriptAdapter_Silevelcontrol__Characterharmed, s_aTypes_Silevelcontrol__Characterharmed, 1, 0, "vw"},
    {"Silevelcontrol__Completeobjective", ScriptThunk_Silevelcontrol__Completeobjective, (void *)ScriptAdapter_Silevelcontrol__Completeobjective, s_aTypes_Silevelcontrol__Completeobjective, 1, 0, "vw"},
    {"Silevelcontrol__Completeobjectivenotickoffmark", ScriptThunk_Silevelcontrol__Completeobjectivenotickoffmark, (void *)ScriptAdapter_Silevelcontrol__Completeobjectivenotickoffmark, s_aTypes_Silevelcontrol__Completeobjectivenotickoffmark, 1, 0, "vw"},
    {"Silevelcontrol__Uncompleteobjective", ScriptThunk_Silevelcontrol__Uncompleteobjective, (void *)ScriptAdapter_Silevelcontrol__Uncompleteobjective, s_aTypes_Silevelcontrol__Uncompleteobjective, 1, 0, "vw"},
    {"Silevelcontrol__Hideobjective", ScriptThunk_Silevelcontrol__Hideobjective, (void *)ScriptAdapter_Silevelcontrol__Hideobjective, s_aTypes_Silevelcontrol__Hideobjective, 1, 0, "vw"},
    {"Silevelcontrol__Unhideobjective", ScriptThunk_Silevelcontrol__Unhideobjective, (void *)ScriptAdapter_Silevelcontrol__Unhideobjective, s_aTypes_Silevelcontrol__Unhideobjective, 1, 0, "vw"},
    {"Silevelcontrol__Isobjectivecompleted", ScriptThunk_Silevelcontrol__Isobjectivecompleted, (void *)ScriptAdapter_Silevelcontrol__Isobjectivecompleted, s_aTypes_Silevelcontrol__Isobjectivecompleted, 1, 1, "ww"},
    {"Silevelcontrol__Changeobjectivetext", ScriptThunk_Silevelcontrol__Changeobjectivetext, (void *)ScriptAdapter_Silevelcontrol__Changeobjectivetext, s_aTypes_Silevelcontrol__Changeobjectivetext, 2, 0, "vws"},
    {"Silevelcontrol__Clearchangedobjectivetext", ScriptThunk_Silevelcontrol__Clearchangedobjectivetext, (void *)ScriptAdapter_Silevelcontrol__Clearchangedobjectivetext, s_aTypes_Silevelcontrol__Clearchangedobjectivetext, 1, 0, "vw"},
    {"Silevelcontrol__Changeobjectivepath", ScriptThunk_Silevelcontrol__Changeobjectivepath, (void *)ScriptAdapter_Silevelcontrol__Changeobjectivepath, s_aTypes_Silevelcontrol__Changeobjectivepath, 2, 0, "vws"},
    {"Silevelcontrol__Clearchangedobjectivepath", ScriptThunk_Silevelcontrol__Clearchangedobjectivepath, (void *)ScriptAdapter_Silevelcontrol__Clearchangedobjectivepath, s_aTypes_Silevelcontrol__Clearchangedobjectivepath, 1, 0, "vw"},
    {"Silevelcontrol__Getlevelcontrol", ScriptThunk_Silevelcontrol__Getlevelcontrol, (void *)ScriptAdapter_Silevelcontrol__Getlevelcontrol, s_aTypes_Silevelcontrol__Getlevelcontrol, 0, 1, "w"},
    {"Silevelcontrol__Gethitman", ScriptThunk_Silevelcontrol__Gethitman, (void *)ScriptAdapter_Silevelcontrol__Gethitman, s_aTypes_Silevelcontrol__Gethitman, 0, 1, "w"},
    {"Silevelcontrol__Ishitmanrecognizable", ScriptThunk_Silevelcontrol__Ishitmanrecognizable, (void *)ScriptAdapter_Silevelcontrol__Ishitmanrecognizable, s_aTypes_Silevelcontrol__Ishitmanrecognizable, 0, 1, "w"},
    {"Silevelcontrol__Killhitman", ScriptThunk_Silevelcontrol__Killhitman, (void *)ScriptAdapter_Silevelcontrol__Killhitman, s_aTypes_Silevelcontrol__Killhitman, 0, 0, "v"},
    {"Silevelcontrol__Getnotoriety", ScriptThunk_Silevelcontrol__Getnotoriety, (void *)ScriptAdapter_Silevelcontrol__Getnotoriety, s_aTypes_Silevelcontrol__Getnotoriety, 0, 1, "w"},
    {"Silevelcontrol__Getcoverlist", ScriptThunk_Silevelcontrol__Getcoverlist, (void *)ScriptAdapter_Silevelcontrol__Getcoverlist, s_aTypes_Silevelcontrol__Getcoverlist, 0, 1, "w"},
    {"Silevelcontrol__Start_Actorinvestigatehitman", ScriptThunk_Silevelcontrol__Start_Actorinvestigatehitman, (void *)ScriptAdapter_Silevelcontrol__Start_Actorinvestigatehitman, s_aTypes_Silevelcontrol__Start_Actorinvestigatehitman, 1, 0, "vw"},
    {"Silevelcontrol__End_Actorinvestigatehitman", ScriptThunk_Silevelcontrol__End_Actorinvestigatehitman, (void *)ScriptAdapter_Silevelcontrol__End_Actorinvestigatehitman, s_aTypes_Silevelcontrol__End_Actorinvestigatehitman, 1, 0, "vw"},
    {"Silevelcontrol__Getdifficultysettings", ScriptThunk_Silevelcontrol__Getdifficultysettings, (void *)ScriptAdapter_Silevelcontrol__Getdifficultysettings, s_aTypes_Silevelcontrol__Getdifficultysettings, 1, 0, "m"},
    {"Silevelcontrol__Getdifficulty", ScriptThunk_Silevelcontrol__Getdifficulty, (void *)ScriptAdapter_Silevelcontrol__Getdifficulty, s_aTypes_Silevelcontrol__Getdifficulty, 0, 1, "w"},
    {"Silevelcontrol__Ishitmantrespassing", ScriptThunk_Silevelcontrol__Ishitmantrespassing, (void *)ScriptAdapter_Silevelcontrol__Ishitmantrespassing, s_aTypes_Silevelcontrol__Ishitmantrespassing, 0, 1, "w"},
    {"Silevelcontrol__Ishitmaninoutsidelocation", ScriptThunk_Silevelcontrol__Ishitmaninoutsidelocation, (void *)ScriptAdapter_Silevelcontrol__Ishitmaninoutsidelocation, s_aTypes_Silevelcontrol__Ishitmaninoutsidelocation, 0, 1, "w"},
    {"Silevelcontrol__Iscontainerallowedhere", ScriptThunk_Silevelcontrol__Iscontainerallowedhere, (void *)ScriptAdapter_Silevelcontrol__Iscontainerallowedhere, s_aTypes_Silevelcontrol__Iscontainerallowedhere, 1, 1, "ww"},
    {"Silevelcontrol__Gethumanshieldtarget", ScriptThunk_Silevelcontrol__Gethumanshieldtarget, (void *)ScriptAdapter_Silevelcontrol__Gethumanshieldtarget, s_aTypes_Silevelcontrol__Gethumanshieldtarget, 0, 1, "w"},
    {"Silevelcontrol__Gethitmanhidecloset", ScriptThunk_Silevelcontrol__Gethitmanhidecloset, (void *)ScriptAdapter_Silevelcontrol__Gethitmanhidecloset, s_aTypes_Silevelcontrol__Gethitmanhidecloset, 0, 1, "w"},
    {"Silevelcontrol__Getcurrentvictim", ScriptThunk_Silevelcontrol__Getcurrentvictim, (void *)ScriptAdapter_Silevelcontrol__Getcurrentvictim, s_aTypes_Silevelcontrol__Getcurrentvictim, 0, 1, "w"},
    {"Silevelcontrol__Ishitmanincloset", ScriptThunk_Silevelcontrol__Ishitmanincloset, (void *)ScriptAdapter_Silevelcontrol__Ishitmanincloset, s_aTypes_Silevelcontrol__Ishitmanincloset, 1, 1, "ww"},
    {"Silevelcontrol__Killhitmanincloset", ScriptThunk_Silevelcontrol__Killhitmanincloset, (void *)ScriptAdapter_Silevelcontrol__Killhitmanincloset, s_aTypes_Silevelcontrol__Killhitmanincloset, 0, 0, "v"},
    {"Silevelcontrol__Getdoorpickedbyhm", ScriptThunk_Silevelcontrol__Getdoorpickedbyhm, (void *)ScriptAdapter_Silevelcontrol__Getdoorpickedbyhm, s_aTypes_Silevelcontrol__Getdoorpickedbyhm, 0, 1, "w"},
    {"Silevelcontrol__Ishitmanlockpicking", ScriptThunk_Silevelcontrol__Ishitmanlockpicking, (void *)ScriptAdapter_Silevelcontrol__Ishitmanlockpicking, s_aTypes_Silevelcontrol__Ishitmanlockpicking, 0, 1, "w"},
    {"Silevelcontrol__Ishitmanloookingthroughkeyhole", ScriptThunk_Silevelcontrol__Ishitmanloookingthroughkeyhole, (void *)ScriptAdapter_Silevelcontrol__Ishitmanloookingthroughkeyhole, s_aTypes_Silevelcontrol__Ishitmanloookingthroughkeyhole, 0, 1, "w"},
    {"Silevelcontrol__Ishitmanthrowingstuff", ScriptThunk_Silevelcontrol__Ishitmanthrowingstuff, (void *)ScriptAdapter_Silevelcontrol__Ishitmanthrowingstuff, s_aTypes_Silevelcontrol__Ishitmanthrowingstuff, 0, 1, "w"},
    {"Silevelcontrol__Subscribehitmanchangeclothes", ScriptThunk_Silevelcontrol__Subscribehitmanchangeclothes, (void *)ScriptAdapter_Silevelcontrol__Subscribehitmanchangeclothes, s_aTypes_Silevelcontrol__Subscribehitmanchangeclothes, 1, 0, "vw"},
    {"Silevelcontrol__Getcurrenthitmansuit", ScriptThunk_Silevelcontrol__Getcurrenthitmansuit, (void *)ScriptAdapter_Silevelcontrol__Getcurrenthitmansuit, s_aTypes_Silevelcontrol__Getcurrenthitmansuit, 0, 1, "w"},
    {"Silevelcontrol__Ishitmanwearinghitmansuit", ScriptThunk_Silevelcontrol__Ishitmanwearinghitmansuit, (void *)ScriptAdapter_Silevelcontrol__Ishitmanwearinghitmansuit, s_aTypes_Silevelcontrol__Ishitmanwearinghitmansuit, 0, 1, "w"},
    {"Silevelcontrol__Getcurrenthitmanlefthanditem", ScriptThunk_Silevelcontrol__Getcurrenthitmanlefthanditem, (void *)ScriptAdapter_Silevelcontrol__Getcurrenthitmanlefthanditem, s_aTypes_Silevelcontrol__Getcurrenthitmanlefthanditem, 0, 1, "w"},
    {"Silevelcontrol__Getcurrenthitmanweapontemplate", ScriptThunk_Silevelcontrol__Getcurrenthitmanweapontemplate, (void *)ScriptAdapter_Silevelcontrol__Getcurrenthitmanweapontemplate, s_aTypes_Silevelcontrol__Getcurrenthitmanweapontemplate, 0, 1, "w"},
    {"Silevelcontrol__Getactorfriskinghm", ScriptThunk_Silevelcontrol__Getactorfriskinghm, (void *)ScriptAdapter_Silevelcontrol__Getactorfriskinghm, s_aTypes_Silevelcontrol__Getactorfriskinghm, 0, 1, "w"},
    {"Silevelcontrol__Setactorfriskinghm", ScriptThunk_Silevelcontrol__Setactorfriskinghm, (void *)ScriptAdapter_Silevelcontrol__Setactorfriskinghm, s_aTypes_Silevelcontrol__Setactorfriskinghm, 1, 0, "vw"},
    {"Silevelcontrol__Getfriskoperation", ScriptThunk_Silevelcontrol__Getfriskoperation, (void *)ScriptAdapter_Silevelcontrol__Getfriskoperation, s_aTypes_Silevelcontrol__Getfriskoperation, 0, 1, "w"},
    {"Silevelcontrol__Setfriskoperation", ScriptThunk_Silevelcontrol__Setfriskoperation, (void *)ScriptAdapter_Silevelcontrol__Setfriskoperation, s_aTypes_Silevelcontrol__Setfriskoperation, 1, 0, "vw"},
    {"Silevelcontrol__Getcurrentzone", ScriptThunk_Silevelcontrol__Getcurrentzone, (void *)ScriptAdapter_Silevelcontrol__Getcurrentzone, s_aTypes_Silevelcontrol__Getcurrentzone, 0, 1, "w"},
    {"Silevelcontrol__Starteventcamera", ScriptThunk_Silevelcontrol__Starteventcamera, (void *)ScriptAdapter_Silevelcontrol__Starteventcamera, s_aTypes_Silevelcontrol__Starteventcamera, 4, 1, "wwwww"},
    {"Silevelcontrol__Starteventcameralookatgeom", ScriptThunk_Silevelcontrol__Starteventcameralookatgeom, (void *)ScriptAdapter_Silevelcontrol__Starteventcameralookatgeom, s_aTypes_Silevelcontrol__Starteventcameralookatgeom, 3, 1, "wwww"},
    {"Silevelcontrol__Starteventcamerawithcameraboneanim", ScriptThunk_Silevelcontrol__Starteventcamerawithcameraboneanim, (void *)ScriptAdapter_Silevelcontrol__Starteventcamerawithcameraboneanim, s_aTypes_Silevelcontrol__Starteventcamerawithcameraboneanim, 3, 1, "wwww"},
    {"Silevelcontrol__Endeventcamera", ScriptThunk_Silevelcontrol__Endeventcamera, (void *)ScriptAdapter_Silevelcontrol__Endeventcamera, s_aTypes_Silevelcontrol__Endeventcamera, 1, 0, "vw"},
    {"Silevelcontrol__Getguardsfriskbox", ScriptThunk_Silevelcontrol__Getguardsfriskbox, (void *)ScriptAdapter_Silevelcontrol__Getguardsfriskbox, s_aTypes_Silevelcontrol__Getguardsfriskbox, 1, 1, "ww"},
    {"Silevelcontrol__Hashmweaponinhand", ScriptThunk_Silevelcontrol__Hashmweaponinhand, (void *)ScriptAdapter_Silevelcontrol__Hashmweaponinhand, s_aTypes_Silevelcontrol__Hashmweaponinhand, 0, 1, "w"},
    {"Silevelcontrol__Incfriskfails", ScriptThunk_Silevelcontrol__Incfriskfails, (void *)ScriptAdapter_Silevelcontrol__Incfriskfails, s_aTypes_Silevelcontrol__Incfriskfails, 0, 0, "v"},
    {"Silevelcontrol__Incheadshots", ScriptThunk_Silevelcontrol__Incheadshots, (void *)ScriptAdapter_Silevelcontrol__Incheadshots, s_aTypes_Silevelcontrol__Incheadshots, 0, 0, "v"},
    {"Silevelcontrol__Inctargetspoisoned", ScriptThunk_Silevelcontrol__Inctargetspoisoned, (void *)ScriptAdapter_Silevelcontrol__Inctargetspoisoned, s_aTypes_Silevelcontrol__Inctargetspoisoned, 0, 0, "v"},
    {"Silevelcontrol__Incsedates", ScriptThunk_Silevelcontrol__Incsedates, (void *)ScriptAdapter_Silevelcontrol__Incsedates, s_aTypes_Silevelcontrol__Incsedates, 0, 0, "v"},
    {"Silevelcontrol__Incimpersonations", ScriptThunk_Silevelcontrol__Incimpersonations, (void *)ScriptAdapter_Silevelcontrol__Incimpersonations, s_aTypes_Silevelcontrol__Incimpersonations, 0, 0, "v"},
    {"Silevelcontrol__Incpusheddeath", ScriptThunk_Silevelcontrol__Incpusheddeath, (void *)ScriptAdapter_Silevelcontrol__Incpusheddeath, s_aTypes_Silevelcontrol__Incpusheddeath, 0, 0, "v"},
    {"Silevelcontrol__Inctargetssniped", ScriptThunk_Silevelcontrol__Inctargetssniped, (void *)ScriptAdapter_Silevelcontrol__Inctargetssniped, s_aTypes_Silevelcontrol__Inctargetssniped, 0, 0, "v"},
    {"Silevelcontrol__Incbodiesfound", ScriptThunk_Silevelcontrol__Incbodiesfound, (void *)ScriptAdapter_Silevelcontrol__Incbodiesfound, s_aTypes_Silevelcontrol__Incbodiesfound, 1, 0, "vw"},
    {"Silevelcontrol__Incsedatedbodiesfound", ScriptThunk_Silevelcontrol__Incsedatedbodiesfound, (void *)ScriptAdapter_Silevelcontrol__Incsedatedbodiesfound, s_aTypes_Silevelcontrol__Incsedatedbodiesfound, 0, 0, "v"},
    {"Silevelcontrol__Incbloodtrailsfound", ScriptThunk_Silevelcontrol__Incbloodtrailsfound, (void *)ScriptAdapter_Silevelcontrol__Incbloodtrailsfound, s_aTypes_Silevelcontrol__Incbloodtrailsfound, 0, 0, "v"},
    {"Silevelcontrol__Incclosecombatkill", ScriptThunk_Silevelcontrol__Incclosecombatkill, (void *)ScriptAdapter_Silevelcontrol__Incclosecombatkill, s_aTypes_Silevelcontrol__Incclosecombatkill, 0, 0, "v"},
    {"Silevelcontrol__Incaccidentkill", ScriptThunk_Silevelcontrol__Incaccidentkill, (void *)ScriptAdapter_Silevelcontrol__Incaccidentkill, s_aTypes_Silevelcontrol__Incaccidentkill, 1, 0, "vw"},
    {"Silevelcontrol__Incaccidentkillignoredamage", ScriptThunk_Silevelcontrol__Incaccidentkillignoredamage, (void *)ScriptAdapter_Silevelcontrol__Incaccidentkillignoredamage, s_aTypes_Silevelcontrol__Incaccidentkillignoredamage, 1, 0, "vw"},
    {"Silevelcontrol__Setchangeclothesallowed", ScriptThunk_Silevelcontrol__Setchangeclothesallowed, (void *)ScriptAdapter_Silevelcontrol__Setchangeclothesallowed, s_aTypes_Silevelcontrol__Setchangeclothesallowed, 1, 0, "vw"},
    {"Silevelcontrol__Caughtontape", ScriptThunk_Silevelcontrol__Caughtontape, (void *)ScriptAdapter_Silevelcontrol__Caughtontape, s_aTypes_Silevelcontrol__Caughtontape, 0, 0, "v"},
    {"Silevelcontrol__Tapestolen", ScriptThunk_Silevelcontrol__Tapestolen, (void *)ScriptAdapter_Silevelcontrol__Tapestolen, s_aTypes_Silevelcontrol__Tapestolen, 0, 0, "v"},
    {"Silevelcontrol__Weaponused", ScriptThunk_Silevelcontrol__Weaponused, (void *)ScriptAdapter_Silevelcontrol__Weaponused, s_aTypes_Silevelcontrol__Weaponused, 2, 0, "vww"},
    {"Silevelcontrol__Settargetnum", ScriptThunk_Silevelcontrol__Settargetnum, (void *)ScriptAdapter_Silevelcontrol__Settargetnum, s_aTypes_Silevelcontrol__Settargetnum, 2, 0, "vww"},
    {"Silevelcontrol__Gethminventoryitem", ScriptThunk_Silevelcontrol__Gethminventoryitem, (void *)ScriptAdapter_Silevelcontrol__Gethminventoryitem, s_aTypes_Silevelcontrol__Gethminventoryitem, 1, 1, "ws"},
    {"Silevelcontrol__Isitemtemplateinhminventory", ScriptThunk_Silevelcontrol__Isitemtemplateinhminventory, (void *)ScriptAdapter_Silevelcontrol__Isitemtemplateinhminventory, s_aTypes_Silevelcontrol__Isitemtemplateinhminventory, 1, 1, "ww"},
    {"Silevelcontrol__Isiteminhminventory", ScriptThunk_Silevelcontrol__Isiteminhminventory, (void *)ScriptAdapter_Silevelcontrol__Isiteminhminventory, s_aTypes_Silevelcontrol__Isiteminhminventory, 1, 1, "ww"},
    {"Silevelcontrol__Copyhmtoref", ScriptThunk_Silevelcontrol__Copyhmtoref, (void *)ScriptAdapter_Silevelcontrol__Copyhmtoref, s_aTypes_Silevelcontrol__Copyhmtoref, 1, 0, "vw"},
    {"Silevelcontrol__Audioaddpauseobject", ScriptThunk_Silevelcontrol__Audioaddpauseobject, (void *)ScriptAdapter_Silevelcontrol__Audioaddpauseobject, s_aTypes_Silevelcontrol__Audioaddpauseobject, 1, 0, "vw"},
    {"Silevelcontrol__Starteventmusic", ScriptThunk_Silevelcontrol__Starteventmusic, (void *)ScriptAdapter_Silevelcontrol__Starteventmusic, s_aTypes_Silevelcontrol__Starteventmusic, 1, 1, "ww"},
    {"Silevelcontrol__Createsecuritydevicefromtemplate", ScriptThunk_Silevelcontrol__Createsecuritydevicefromtemplate, (void *)ScriptAdapter_Silevelcontrol__Createsecuritydevicefromtemplate, s_aTypes_Silevelcontrol__Createsecuritydevicefromtemplate, 0, 1, "w"},
    {"Silevelcontrol__Getsuitcaseinhitmanshand", ScriptThunk_Silevelcontrol__Getsuitcaseinhitmanshand, (void *)ScriptAdapter_Silevelcontrol__Getsuitcaseinhitmanshand, s_aTypes_Silevelcontrol__Getsuitcaseinhitmanshand, 0, 1, "w"},
    {"Silevelcontrol__Isdooropen", ScriptThunk_Silevelcontrol__Isdooropen, (void *)ScriptAdapter_Silevelcontrol__Isdooropen, s_aTypes_Silevelcontrol__Isdooropen, 1, 1, "ww"},
    {"Silevelcontrol__Isdoorlocked", ScriptThunk_Silevelcontrol__Isdoorlocked, (void *)ScriptAdapter_Silevelcontrol__Isdoorlocked, s_aTypes_Silevelcontrol__Isdoorlocked, 1, 1, "ww"},
    {"Silevelcontrol__Getclosestposter", ScriptThunk_Silevelcontrol__Getclosestposter, (void *)ScriptAdapter_Silevelcontrol__Getclosestposter, s_aTypes_Silevelcontrol__Getclosestposter, 3, 0, "vwpp"},
    {"Silevelcontrol__Getreachablehitmanpfpos", ScriptThunk_Silevelcontrol__Getreachablehitmanpfpos, (void *)ScriptAdapter_Silevelcontrol__Getreachablehitmanpfpos, s_aTypes_Silevelcontrol__Getreachablehitmanpfpos, 1, 0, "vp"},
    {"Silevelcontrol__Getclosestexitposforclimbinghitman", ScriptThunk_Silevelcontrol__Getclosestexitposforclimbinghitman, (void *)ScriptAdapter_Silevelcontrol__Getclosestexitposforclimbinghitman, s_aTypes_Silevelcontrol__Getclosestexitposforclimbinghitman, 2, 1, "wpp"},
    {"Silevelcontrol__Ishitmaninreachableposition", ScriptThunk_Silevelcontrol__Ishitmaninreachableposition, (void *)ScriptAdapter_Silevelcontrol__Ishitmaninreachableposition, s_aTypes_Silevelcontrol__Ishitmaninreachableposition, 0, 1, "w"},
    {"Silevelcontrol__Ishitmaninsidepathfinder", ScriptThunk_Silevelcontrol__Ishitmaninsidepathfinder, (void *)ScriptAdapter_Silevelcontrol__Ishitmaninsidepathfinder, s_aTypes_Silevelcontrol__Ishitmaninsidepathfinder, 0, 1, "w"},
    {"Silevelcontrol__Forcecloselasthitmandoor", ScriptThunk_Silevelcontrol__Forcecloselasthitmandoor, (void *)ScriptAdapter_Silevelcontrol__Forcecloselasthitmandoor, s_aTypes_Silevelcontrol__Forcecloselasthitmandoor, 0, 0, "v"},
    {"Silevelcontrol__Ishitmaninelevator", ScriptThunk_Silevelcontrol__Ishitmaninelevator, (void *)ScriptAdapter_Silevelcontrol__Ishitmaninelevator, s_aTypes_Silevelcontrol__Ishitmaninelevator, 0, 1, "w"},
    {"Silevelcontrol__Ishitmantopofelevator", ScriptThunk_Silevelcontrol__Ishitmantopofelevator, (void *)ScriptAdapter_Silevelcontrol__Ishitmantopofelevator, s_aTypes_Silevelcontrol__Ishitmantopofelevator, 0, 1, "w"},
    {"Silevelcontrol__Showonmap", ScriptThunk_Silevelcontrol__Showonmap, (void *)ScriptAdapter_Silevelcontrol__Showonmap, s_aTypes_Silevelcontrol__Showonmap, 2, 0, "vww"},
    {"Silevelcontrol__Isactorinwaterbox", ScriptThunk_Silevelcontrol__Isactorinwaterbox, (void *)ScriptAdapter_Silevelcontrol__Isactorinwaterbox, s_aTypes_Silevelcontrol__Isactorinwaterbox, 1, 1, "ww"},
    {"Silevelcontrol__Remove_Existing_Eventcam", ScriptThunk_Silevelcontrol__Remove_Existing_Eventcam, (void *)ScriptAdapter_Silevelcontrol__Remove_Existing_Eventcam, s_aTypes_Silevelcontrol__Remove_Existing_Eventcam, 0, 0, "v"},
    {"Pathfollower__Ispathfollowervalid", ScriptThunk_Pathfollower__Ispathfollowervalid, (void *)ScriptAdapter_Pathfollower__Ispathfollowervalid, s_aTypes_Pathfollower__Ispathfollowervalid, 1, 1, "ww"},
    {"Pathfollower__Numwaypointlists", ScriptThunk_Pathfollower__Numwaypointlists, (void *)ScriptAdapter_Pathfollower__Numwaypointlists, s_aTypes_Pathfollower__Numwaypointlists, 1, 1, "ww"},
    {"Pathfollower__Setwaypointindex", ScriptThunk_Pathfollower__Setwaypointindex, (void *)ScriptAdapter_Pathfollower__Setwaypointindex, s_aTypes_Pathfollower__Setwaypointindex, 2, 0, "vww"},
    {"Pathfollower__Useclosestonstart", ScriptThunk_Pathfollower__Useclosestonstart, (void *)ScriptAdapter_Pathfollower__Useclosestonstart, s_aTypes_Pathfollower__Useclosestonstart, 2, 0, "vww"},
    {"Pathfollower__Getnextwaypoint", ScriptThunk_Pathfollower__Getnextwaypoint, (void *)ScriptAdapter_Pathfollower__Getnextwaypoint, s_aTypes_Pathfollower__Getnextwaypoint, 1, 1, "ww"},
    {"Pathfollower__Setwaypointlist", ScriptThunk_Pathfollower__Setwaypointlist, (void *)ScriptAdapter_Pathfollower__Setwaypointlist, s_aTypes_Pathfollower__Setwaypointlist, 2, 0, "vww"},
    {"Pathfollower__Getcurrentwaypointlist", ScriptThunk_Pathfollower__Getcurrentwaypointlist, (void *)ScriptAdapter_Pathfollower__Getcurrentwaypointlist, s_aTypes_Pathfollower__Getcurrentwaypointlist, 1, 1, "ww"},
    {"Pathfollower__Setexternalwaypointlist", ScriptThunk_Pathfollower__Setexternalwaypointlist, (void *)ScriptAdapter_Pathfollower__Setexternalwaypointlist, s_aTypes_Pathfollower__Setexternalwaypointlist, 2, 0, "vww"},
    {"Pathfollower__Setpathtype", ScriptThunk_Pathfollower__Setpathtype, (void *)ScriptAdapter_Pathfollower__Setpathtype, s_aTypes_Pathfollower__Setpathtype, 2, 0, "vww"},
    {"Pathfollower__Getpathtype", ScriptThunk_Pathfollower__Getpathtype, (void *)ScriptAdapter_Pathfollower__Getpathtype, s_aTypes_Pathfollower__Getpathtype, 1, 1, "ww"},
    {"Pathfollower__Getusewalk", ScriptThunk_Pathfollower__Getusewalk, (void *)ScriptAdapter_Pathfollower__Getusewalk, s_aTypes_Pathfollower__Getusewalk, 1, 1, "ww"},
    {"Pathfollower__Getplayanimswhilewalking", ScriptThunk_Pathfollower__Getplayanimswhilewalking, (void *)ScriptAdapter_Pathfollower__Getplayanimswhilewalking, s_aTypes_Pathfollower__Getplayanimswhilewalking, 1, 1, "ww"},
    {"Hm3Weapon__Getweapontemplate", ScriptThunk_Hm3Weapon__Getweapontemplate, (void *)ScriptAdapter_Hm3Weapon__Getweapontemplate, s_aTypes_Hm3Weapon__Getweapontemplate, 1, 1, "ww"},
    {"Hm3Weapon__Getweapontype", ScriptThunk_Hm3Weapon__Getweapontype, (void *)ScriptAdapter_Hm3Weapon__Getweapontype, s_aTypes_Hm3Weapon__Getweapontype, 1, 1, "ww"},
    {"Hm3Weapon__Gettimebetweenshots", ScriptThunk_Hm3Weapon__Gettimebetweenshots, (void *)ScriptAdapter_Hm3Weapon__Gettimebetweenshots, s_aTypes_Hm3Weapon__Gettimebetweenshots, 1, 1, "fw"},
    {"Hm3Weapon__Getweaponoperations", ScriptThunk_Hm3Weapon__Getweaponoperations, (void *)ScriptAdapter_Hm3Weapon__Getweaponoperations, s_aTypes_Hm3Weapon__Getweaponoperations, 1, 1, "ww"},
    {"Hm3Weapon__Weaponfiresprojectiles", ScriptThunk_Hm3Weapon__Weaponfiresprojectiles, (void *)ScriptAdapter_Hm3Weapon__Weaponfiresprojectiles, s_aTypes_Hm3Weapon__Weaponfiresprojectiles, 1, 1, "ww"},
    {"Hm3Weapon__Getprojectilesinmagazine", ScriptThunk_Hm3Weapon__Getprojectilesinmagazine, (void *)ScriptAdapter_Hm3Weapon__Getprojectilesinmagazine, s_aTypes_Hm3Weapon__Getprojectilesinmagazine, 1, 1, "ww"},
    {"Hm3Weapon__Emptyweapon", ScriptThunk_Hm3Weapon__Emptyweapon, (void *)ScriptAdapter_Hm3Weapon__Emptyweapon, s_aTypes_Hm3Weapon__Emptyweapon, 1, 1, "ww"},
    {"Hm3Weapon__Setprojectilesinmagazine", ScriptThunk_Hm3Weapon__Setprojectilesinmagazine, (void *)ScriptAdapter_Hm3Weapon__Setprojectilesinmagazine, s_aTypes_Hm3Weapon__Setprojectilesinmagazine, 3, 1, "wwww"},
    {"Hm3Weapon__Weaponissmall", ScriptThunk_Hm3Weapon__Weaponissmall, (void *)ScriptAdapter_Hm3Weapon__Weaponissmall, s_aTypes_Hm3Weapon__Weaponissmall, 1, 1, "ww"},
    {"Hm3Weapon__Issniper", ScriptThunk_Hm3Weapon__Issniper, (void *)ScriptAdapter_Hm3Weapon__Issniper, s_aTypes_Hm3Weapon__Issniper, 1, 1, "ww"},
    {"Hm3Weapon__Isdetectable", ScriptThunk_Hm3Weapon__Isdetectable, (void *)ScriptAdapter_Hm3Weapon__Isdetectable, s_aTypes_Hm3Weapon__Isdetectable, 1, 1, "ww"},
    {"Coverlist__Releasecover", ScriptThunk_Coverlist__Releasecover, (void *)ScriptAdapter_Coverlist__Releasecover, s_aTypes_Coverlist__Releasecover, 2, 0, "vwp"},
    {"Coverlist__Checkcoverfrompos", ScriptThunk_Coverlist__Checkcoverfrompos, (void *)ScriptAdapter_Coverlist__Checkcoverfrompos, s_aTypes_Coverlist__Checkcoverfrompos, 6, 0, "mwwpfw"},
    {"Coverlist__Getbestcoverfrompos", ScriptThunk_Coverlist__Getbestcoverfrompos, (void *)ScriptAdapter_Coverlist__Getbestcoverfrompos, s_aTypes_Coverlist__Getbestcoverfrompos, 6, 0, "mwwpfw"},
    {"Coverlist__Getbestcover", ScriptThunk_Coverlist__Getbestcover, (void *)ScriptAdapter_Coverlist__Getbestcover, s_aTypes_Coverlist__Getbestcover, 6, 0, "mwwwfw"},
    {"Coverlist__Getcoverindexesaroundpos", ScriptThunk_Coverlist__Getcoverindexesaroundpos, (void *)ScriptAdapter_Coverlist__Getcoverindexesaroundpos, s_aTypes_Coverlist__Getcoverindexesaroundpos, 5, 1, "wwpfwp"},
    {"Coverlist__Getpisscover", ScriptThunk_Coverlist__Getpisscover, (void *)ScriptAdapter_Coverlist__Getpisscover, s_aTypes_Coverlist__Getpisscover, 4, 0, "mwwf"},
    {"Coverlist__Getpissposdir", ScriptThunk_Coverlist__Getpissposdir, (void *)ScriptAdapter_Coverlist__Getpissposdir, s_aTypes_Coverlist__Getpissposdir, 3, 0, "vwwp"},
    {"Coverlist__Getcoverposdir", ScriptThunk_Coverlist__Getcoverposdir, (void *)ScriptAdapter_Coverlist__Getcoverposdir, s_aTypes_Coverlist__Getcoverposdir, 2, 0, "vwp"},
    {"Coverlist__Getcoverposdir_Pos", ScriptThunk_Coverlist__Getcoverposdir_Pos, (void *)ScriptAdapter_Coverlist__Getcoverposdir_Pos, s_aTypes_Coverlist__Getcoverposdir_Pos, 3, 0, "vwpp"},
    {"Coverlist__Getcoverposition", ScriptThunk_Coverlist__Getcoverposition, (void *)ScriptAdapter_Coverlist__Getcoverposition, s_aTypes_Coverlist__Getcoverposition, 5, 0, "mwwwp"},
    {"Coverlist__Getshootposdir", ScriptThunk_Coverlist__Getshootposdir, (void *)ScriptAdapter_Coverlist__Getshootposdir, s_aTypes_Coverlist__Getshootposdir, 3, 0, "vwpw"},
    {"Coverlist__Getshootposdir_Pos", ScriptThunk_Coverlist__Getshootposdir_Pos, (void *)ScriptAdapter_Coverlist__Getshootposdir_Pos, s_aTypes_Coverlist__Getshootposdir_Pos, 4, 0, "vwppw"},
    {"Coverlist__Getintermediateposition", ScriptThunk_Coverlist__Getintermediateposition, (void *)ScriptAdapter_Coverlist__Getintermediateposition, s_aTypes_Coverlist__Getintermediateposition, 6, 0, "mwpppf"},
    {"Actorcommunication__Registerradiouser", ScriptThunk_Actorcommunication__Registerradiouser, (void *)ScriptAdapter_Actorcommunication__Registerradiouser, s_aTypes_Actorcommunication__Registerradiouser, 2, 0, "vww"},
    {"Actorcommunication__Sendradiomessage", ScriptThunk_Actorcommunication__Sendradiomessage, (void *)ScriptAdapter_Actorcommunication__Sendradiomessage, s_aTypes_Actorcommunication__Sendradiomessage, 3, 0, "vwwp"},
    {"Actorcommunication__Sendradiomessagetoclosestn", ScriptThunk_Actorcommunication__Sendradiomessagetoclosestn, (void *)ScriptAdapter_Actorcommunication__Sendradiomessagetoclosestn, s_aTypes_Actorcommunication__Sendradiomessagetoclosestn, 4, 0, "vwwwp"},
    {"Actorcommunication__Sendradiomessagetoneedeforce", ScriptThunk_Actorcommunication__Sendradiomessagetoneedeforce, (void *)ScriptAdapter_Actorcommunication__Sendradiomessagetoneedeforce, s_aTypes_Actorcommunication__Sendradiomessagetoneedeforce, 4, 0, "vwwfp"},
    {"Actorcommunication__Sendrangedmessage", ScriptThunk_Actorcommunication__Sendrangedmessage, (void *)ScriptAdapter_Actorcommunication__Sendrangedmessage, s_aTypes_Actorcommunication__Sendrangedmessage, 3, 0, "vwfp"},
    {"Actorcommunication__Sendglobalevent", ScriptThunk_Actorcommunication__Sendglobalevent, (void *)ScriptAdapter_Actorcommunication__Sendglobalevent, s_aTypes_Actorcommunication__Sendglobalevent, 2, 0, "vwp"},
    {"Actorcommunication__Sendeventtoactorsinbox", ScriptThunk_Actorcommunication__Sendeventtoactorsinbox, (void *)ScriptAdapter_Actorcommunication__Sendeventtoactorsinbox, s_aTypes_Actorcommunication__Sendeventtoactorsinbox, 2, 0, "vwp"},
    {"Actorcommunication__Sendeventtoactorsinbox2", ScriptThunk_Actorcommunication__Sendeventtoactorsinbox2, (void *)ScriptAdapter_Actorcommunication__Sendeventtoactorsinbox2, s_aTypes_Actorcommunication__Sendeventtoactorsinbox2, 2, 0, "vwp"},
    {"Fightcontroller__Attackingtarget", ScriptThunk_Fightcontroller__Attackingtarget, (void *)ScriptAdapter_Fightcontroller__Attackingtarget, s_aTypes_Fightcontroller__Attackingtarget, 3, 1, "wwww"},
    {"Fightcontroller__Requestcoverfire", ScriptThunk_Fightcontroller__Requestcoverfire, (void *)ScriptAdapter_Fightcontroller__Requestcoverfire, s_aTypes_Fightcontroller__Requestcoverfire, 2, 0, "vww"},
    {"Fightcontroller__Huntingtarget", ScriptThunk_Fightcontroller__Huntingtarget, (void *)ScriptAdapter_Fightcontroller__Huntingtarget, s_aTypes_Fightcontroller__Huntingtarget, 3, 0, "vwww"},
    {"Fightcontroller__Standby", ScriptThunk_Fightcontroller__Standby, (void *)ScriptAdapter_Fightcontroller__Standby, s_aTypes_Fightcontroller__Standby, 3, 0, "vwww"},
    {"Fightcontroller__Updatetargetinfo", ScriptThunk_Fightcontroller__Updatetargetinfo, (void *)ScriptAdapter_Fightcontroller__Updatetargetinfo, s_aTypes_Fightcontroller__Updatetargetinfo, 3, 0, "vwww"},
    {"Fightcontroller__Signoff", ScriptThunk_Fightcontroller__Signoff, (void *)ScriptAdapter_Fightcontroller__Signoff, s_aTypes_Fightcontroller__Signoff, 1, 0, "vw"},
    {"Fightcontroller__Querytarget", ScriptThunk_Fightcontroller__Querytarget, (void *)ScriptAdapter_Fightcontroller__Querytarget, s_aTypes_Fightcontroller__Querytarget, 2, 1, "www"},
    {"Fightcontroller__Querytargetclose", ScriptThunk_Fightcontroller__Querytargetclose, (void *)ScriptAdapter_Fightcontroller__Querytargetclose, s_aTypes_Fightcontroller__Querytargetclose, 1, 1, "ww"},
    {"Fightcontroller__Queryshouldattack", ScriptThunk_Fightcontroller__Queryshouldattack, (void *)ScriptAdapter_Fightcontroller__Queryshouldattack, s_aTypes_Fightcontroller__Queryshouldattack, 2, 1, "www"},
    {"Fightcontroller__Iscombathappening", ScriptThunk_Fightcontroller__Iscombathappening, (void *)ScriptAdapter_Fightcontroller__Iscombathappening, s_aTypes_Fightcontroller__Iscombathappening, 0, 1, "w"},
    {"Fightcontroller__Requestnewposition", ScriptThunk_Fightcontroller__Requestnewposition, (void *)ScriptAdapter_Fightcontroller__Requestnewposition, s_aTypes_Fightcontroller__Requestnewposition, 1, 0, "vw"},
    {"Guardquartercontroller__Initializeweaponstorage", ScriptThunk_Guardquartercontroller__Initializeweaponstorage, (void *)ScriptAdapter_Guardquartercontroller__Initializeweaponstorage, s_aTypes_Guardquartercontroller__Initializeweaponstorage, 2, 0, "vww"},
    {"Guardquartercontroller__Registeractor", ScriptThunk_Guardquartercontroller__Registeractor, (void *)ScriptAdapter_Guardquartercontroller__Registeractor, s_aTypes_Guardquartercontroller__Registeractor, 2, 0, "vww"},
    {"Guardquartercontroller__Delegatetask", ScriptThunk_Guardquartercontroller__Delegatetask, (void *)ScriptAdapter_Guardquartercontroller__Delegatetask, s_aTypes_Guardquartercontroller__Delegatetask, 2, 0, "vwp"},
    {"Guardquartercontroller__Taskdone", ScriptThunk_Guardquartercontroller__Taskdone, (void *)ScriptAdapter_Guardquartercontroller__Taskdone, s_aTypes_Guardquartercontroller__Taskdone, 2, 0, "vww"},
    {"Guardquartercontroller__Accepttask", ScriptThunk_Guardquartercontroller__Accepttask, (void *)ScriptAdapter_Guardquartercontroller__Accepttask, s_aTypes_Guardquartercontroller__Accepttask, 2, 0, "vwp"},
    {"Guardquartercontroller__Actornotavailable", ScriptThunk_Guardquartercontroller__Actornotavailable, (void *)ScriptAdapter_Guardquartercontroller__Actornotavailable, s_aTypes_Guardquartercontroller__Actornotavailable, 2, 0, "vww"},
    {"Guardquartercontroller__Getclosestbodybagbox", ScriptThunk_Guardquartercontroller__Getclosestbodybagbox, (void *)ScriptAdapter_Guardquartercontroller__Getclosestbodybagbox, s_aTypes_Guardquartercontroller__Getclosestbodybagbox, 2, 1, "www"},
    {"Guardquartercontroller__Decreasebodybagboxcapacity", ScriptThunk_Guardquartercontroller__Decreasebodybagboxcapacity, (void *)ScriptAdapter_Guardquartercontroller__Decreasebodybagboxcapacity, s_aTypes_Guardquartercontroller__Decreasebodybagboxcapacity, 2, 0, "vww"},
    {"Guardquartercontroller__Canaddweapontostorage", ScriptThunk_Guardquartercontroller__Canaddweapontostorage, (void *)ScriptAdapter_Guardquartercontroller__Canaddweapontostorage, s_aTypes_Guardquartercontroller__Canaddweapontostorage, 2, 1, "www"},
    {"Guardquartercontroller__Placeweaponinstorage", ScriptThunk_Guardquartercontroller__Placeweaponinstorage, (void *)ScriptAdapter_Guardquartercontroller__Placeweaponinstorage, s_aTypes_Guardquartercontroller__Placeweaponinstorage, 2, 0, "vww"},
    {"Guardquartercontroller__Removeweaponfromstorage", ScriptThunk_Guardquartercontroller__Removeweaponfromstorage, (void *)ScriptAdapter_Guardquartercontroller__Removeweaponfromstorage, s_aTypes_Guardquartercontroller__Removeweaponfromstorage, 2, 0, "vww"},
    {"Guardquartercontroller__Getstorageposdirref", ScriptThunk_Guardquartercontroller__Getstorageposdirref, (void *)ScriptAdapter_Guardquartercontroller__Getstorageposdirref, s_aTypes_Guardquartercontroller__Getstorageposdirref, 4, 0, "vwppp"},
    {"Guardquartercontroller__Isweaponinstorage", ScriptThunk_Guardquartercontroller__Isweaponinstorage, (void *)ScriptAdapter_Guardquartercontroller__Isweaponinstorage, s_aTypes_Guardquartercontroller__Isweaponinstorage, 2, 1, "www"},
    {"Guardquartercontroller__Getweaponreffromstorage", ScriptThunk_Guardquartercontroller__Getweaponreffromstorage, (void *)ScriptAdapter_Guardquartercontroller__Getweaponreffromstorage, s_aTypes_Guardquartercontroller__Getweaponreffromstorage, 2, 1, "www"},
    {"Dialog__Startdialog", ScriptThunk_Dialog__Startdialog, (void *)ScriptAdapter_Dialog__Startdialog, s_aTypes_Dialog__Startdialog, 5, 0, "vwwsss"},
    {"Dialog__Startonelinerdialog", ScriptThunk_Dialog__Startonelinerdialog, (void *)ScriptAdapter_Dialog__Startonelinerdialog, s_aTypes_Dialog__Startonelinerdialog, 3, 0, "vwws"},
    {"Dialog__Startonelinerdialognoturn", ScriptThunk_Dialog__Startonelinerdialognoturn, (void *)ScriptAdapter_Dialog__Startonelinerdialognoturn, s_aTypes_Dialog__Startonelinerdialognoturn, 3, 0, "vwws"},
    {"Dialog__Pushdialogcamera", ScriptThunk_Dialog__Pushdialogcamera, (void *)ScriptAdapter_Dialog__Pushdialogcamera, s_aTypes_Dialog__Pushdialogcamera, 2, 0, "vww"},
    {"Dialog__Popdialogcamera", ScriptThunk_Dialog__Popdialogcamera, (void *)ScriptAdapter_Dialog__Popdialogcamera, s_aTypes_Dialog__Popdialogcamera, 0, 0, "v"},
    {"Dialog__Startdialogex", ScriptThunk_Dialog__Startdialogex, (void *)ScriptAdapter_Dialog__Startdialogex, s_aTypes_Dialog__Startdialogex, 10, 0, "vwwssswwwww"},
    {"Dialog__Isplaying", ScriptThunk_Dialog__Isplaying, (void *)ScriptAdapter_Dialog__Isplaying, s_aTypes_Dialog__Isplaying, 0, 1, "w"},
    {"Dialog__Setnotifytarget", ScriptThunk_Dialog__Setnotifytarget, (void *)ScriptAdapter_Dialog__Setnotifytarget, s_aTypes_Dialog__Setnotifytarget, 2, 0, "vwp"},
    {"Dialog__Stopdialog", ScriptThunk_Dialog__Stopdialog, (void *)ScriptAdapter_Dialog__Stopdialog, s_aTypes_Dialog__Stopdialog, 0, 0, "v"},
    {"Dialog__Actorplaynextdialog", ScriptThunk_Dialog__Actorplaynextdialog, (void *)ScriptAdapter_Dialog__Actorplaynextdialog, s_aTypes_Dialog__Actorplaynextdialog, 4, 1, "wwsws"},
    {"Dialog__Setdialogskipable", ScriptThunk_Dialog__Setdialogskipable, (void *)ScriptAdapter_Dialog__Setdialogskipable, s_aTypes_Dialog__Setdialogskipable, 1, 0, "vw"},
    {"Dialog__Sethmposbeforedialog", ScriptThunk_Dialog__Sethmposbeforedialog, (void *)ScriptAdapter_Dialog__Sethmposbeforedialog, s_aTypes_Dialog__Sethmposbeforedialog, 1, 0, "vp"},
    {"Zusepoint__Lock", ScriptThunk_Zusepoint__Lock, (void *)ScriptAdapter_Zusepoint__Lock, s_aTypes_Zusepoint__Lock, 1, 0, "vw"},
    {"Zusepoint__Unlock", ScriptThunk_Zusepoint__Unlock, (void *)ScriptAdapter_Zusepoint__Unlock, s_aTypes_Zusepoint__Unlock, 1, 0, "vw"},
    {"Zusepoint__Changeprobability", ScriptThunk_Zusepoint__Changeprobability, (void *)ScriptAdapter_Zusepoint__Changeprobability, s_aTypes_Zusepoint__Changeprobability, 2, 0, "vwf"},
    {"Zusepoint__Relocate", ScriptThunk_Zusepoint__Relocate, (void *)ScriptAdapter_Zusepoint__Relocate, s_aTypes_Zusepoint__Relocate, 1, 0, "vw"},
    {"Zusepoint__Islocked", ScriptThunk_Zusepoint__Islocked, (void *)ScriptAdapter_Zusepoint__Islocked, s_aTypes_Zusepoint__Islocked, 1, 1, "ww"},
    {"Zgeom__Getsize", ScriptThunk_Zgeom__Getsize, (void *)ScriptAdapter_Zgeom__Getsize, s_aTypes_Zgeom__Getsize, 2, 0, "mw"},
    {"Zgeom__Setposition", ScriptThunk_Zgeom__Setposition, (void *)ScriptAdapter_Zgeom__Setposition, s_aTypes_Zgeom__Setposition, 4, 0, "vwfff"},
    {"Zgeom__Getposition", ScriptThunk_Zgeom__Getposition, (void *)ScriptAdapter_Zgeom__Getposition, s_aTypes_Zgeom__Getposition, 2, 0, "mw"},
    {"Zgeom__Getlocalpoint", ScriptThunk_Zgeom__Getlocalpoint, (void *)ScriptAdapter_Zgeom__Getlocalpoint, s_aTypes_Zgeom__Getlocalpoint, 2, 0, "vwp"},
    {"Zgeom__Getposdir", ScriptThunk_Zgeom__Getposdir, (void *)ScriptAdapter_Zgeom__Getposdir, s_aTypes_Zgeom__Getposdir, 3, 0, "vwpp"},
    {"Zgeom__Setposdir", ScriptThunk_Zgeom__Setposdir, (void *)ScriptAdapter_Zgeom__Setposdir, s_aTypes_Zgeom__Setposdir, 3, 0, "vwpp"},
    {"Zgeom__Getclosestposdirinbox", ScriptThunk_Zgeom__Getclosestposdirinbox, (void *)ScriptAdapter_Zgeom__Getclosestposdirinbox, s_aTypes_Zgeom__Getclosestposdirinbox, 6, 1, "wwwwfpp"},
    {"Zgeom__Getdistancetoobject", ScriptThunk_Zgeom__Getdistancetoobject, (void *)ScriptAdapter_Zgeom__Getdistancetoobject, s_aTypes_Zgeom__Getdistancetoobject, 2, 1, "fww"},
    {"Zgeom__Getdistancetopos", ScriptThunk_Zgeom__Getdistancetopos, (void *)ScriptAdapter_Zgeom__Getdistancetopos, s_aTypes_Zgeom__Getdistancetopos, 2, 1, "fwp"},
    {"Zgeom__Hascontroller", ScriptThunk_Zgeom__Hascontroller, (void *)ScriptAdapter_Zgeom__Hascontroller, s_aTypes_Zgeom__Hascontroller, 2, 1, "wws"},
    {"Zgeom__Getcontroller", ScriptThunk_Zgeom__Getcontroller, (void *)ScriptAdapter_Zgeom__Getcontroller, s_aTypes_Zgeom__Getcontroller, 2, 1, "wws"},
    {"Zgeom__Getangletoobject", ScriptThunk_Zgeom__Getangletoobject, (void *)ScriptAdapter_Zgeom__Getangletoobject, s_aTypes_Zgeom__Getangletoobject, 2, 1, "fww"},
    {"Zgeom__Getangletodir", ScriptThunk_Zgeom__Getangletodir, (void *)ScriptAdapter_Zgeom__Getangletodir, s_aTypes_Zgeom__Getangletodir, 2, 1, "fwp"},
    {"Zgeom__Getangletogeomdir", ScriptThunk_Zgeom__Getangletogeomdir, (void *)ScriptAdapter_Zgeom__Getangletogeomdir, s_aTypes_Zgeom__Getangletogeomdir, 2, 1, "fww"},
    {"Zgeom__Copyobjectposdir", ScriptThunk_Zgeom__Copyobjectposdir, (void *)ScriptAdapter_Zgeom__Copyobjectposdir, s_aTypes_Zgeom__Copyobjectposdir, 2, 0, "vww"},
    {"Zgeom__Copyobjectpos", ScriptThunk_Zgeom__Copyobjectpos, (void *)ScriptAdapter_Zgeom__Copyobjectpos, s_aTypes_Zgeom__Copyobjectpos, 2, 0, "vww"},
    {"Zgeom__Copyobjectdir", ScriptThunk_Zgeom__Copyobjectdir, (void *)ScriptAdapter_Zgeom__Copyobjectdir, s_aTypes_Zgeom__Copyobjectdir, 2, 0, "vww"},
    {"Zgeom__Getobjectrelpos", ScriptThunk_Zgeom__Getobjectrelpos, (void *)ScriptAdapter_Zgeom__Getobjectrelpos, s_aTypes_Zgeom__Getobjectrelpos, 5, 0, "mwfff"},
    {"Zgeom__Checkworldpointinside", ScriptThunk_Zgeom__Checkworldpointinside, (void *)ScriptAdapter_Zgeom__Checkworldpointinside, s_aTypes_Zgeom__Checkworldpointinside, 2, 1, "wwp"},
    {"Zgeom__Isinview", ScriptThunk_Zgeom__Isinview, (void *)ScriptAdapter_Zgeom__Isinview, s_aTypes_Zgeom__Isinview, 1, 1, "ww"},
    {"Zgeom__Printname", ScriptThunk_Zgeom__Printname, (void *)ScriptAdapter_Zgeom__Printname, s_aTypes_Zgeom__Printname, 1, 0, "vw"},
    {"Zgeom__Getdistancetoitem", ScriptThunk_Zgeom__Getdistancetoitem, (void *)ScriptAdapter_Zgeom__Getdistancetoitem, s_aTypes_Zgeom__Getdistancetoitem, 2, 1, "fww"},
    {"Zgeom__Makeinactive", ScriptThunk_Zgeom__Makeinactive, (void *)ScriptAdapter_Zgeom__Makeinactive, s_aTypes_Zgeom__Makeinactive, 1, 0, "vw"},
    {"Zgeom__Makeactive", ScriptThunk_Zgeom__Makeactive, (void *)ScriptAdapter_Zgeom__Makeactive, s_aTypes_Zgeom__Makeactive, 1, 0, "vw"},
    {"Zgeom__Hide", ScriptThunk_Zgeom__Hide, (void *)ScriptAdapter_Zgeom__Hide, s_aTypes_Zgeom__Hide, 2, 0, "vww"},
    {"Zgeom__Getcurrentroom", ScriptThunk_Zgeom__Getcurrentroom, (void *)ScriptAdapter_Zgeom__Getcurrentroom, s_aTypes_Zgeom__Getcurrentroom, 1, 1, "ww"},
    {"Zgeom__Numberofexitsfromgeomscurrentroom", ScriptThunk_Zgeom__Numberofexitsfromgeomscurrentroom, (void *)ScriptAdapter_Zgeom__Numberofexitsfromgeomscurrentroom, s_aTypes_Zgeom__Numberofexitsfromgeomscurrentroom, 2, 1, "www"},
    {"Zhm3Boid__Die", ScriptThunk_Zhm3Boid__Die, (void *)ScriptAdapter_Zhm3Boid__Die, s_aTypes_Zhm3Boid__Die, 1, 0, "vw"},
    {"Zhm3Boid__Getdistancefrombonetoobject", ScriptThunk_Zhm3Boid__Getdistancefrombonetoobject, (void *)ScriptAdapter_Zhm3Boid__Getdistancefrombonetoobject, s_aTypes_Zhm3Boid__Getdistancefrombonetoobject, 3, 1, "fwww"},
    {"Zhm3Boid__Getfacing", ScriptThunk_Zhm3Boid__Getfacing, (void *)ScriptAdapter_Zhm3Boid__Getfacing, s_aTypes_Zhm3Boid__Getfacing, 2, 0, "mw"},
    {"Zhm3Boid__Disableboid", ScriptThunk_Zhm3Boid__Disableboid, (void *)ScriptAdapter_Zhm3Boid__Disableboid, s_aTypes_Zhm3Boid__Disableboid, 1, 0, "vw"},
    {"Zhm3Boid__Shootintoground", ScriptThunk_Zhm3Boid__Shootintoground, (void *)ScriptAdapter_Zhm3Boid__Shootintoground, s_aTypes_Zhm3Boid__Shootintoground, 1, 0, "vw"},
    {"Zhm3Boid__Disableallbehaviors", ScriptThunk_Zhm3Boid__Disableallbehaviors, (void *)ScriptAdapter_Zhm3Boid__Disableallbehaviors, s_aTypes_Zhm3Boid__Disableallbehaviors, 1, 0, "vw"},
    {"Zhm3Boid__Updatelocalspace", ScriptThunk_Zhm3Boid__Updatelocalspace, (void *)ScriptAdapter_Zhm3Boid__Updatelocalspace, s_aTypes_Zhm3Boid__Updatelocalspace, 2, 0, "vww"},
    {"Zhm3Boid__Setminmaxspeed", ScriptThunk_Zhm3Boid__Setminmaxspeed, (void *)ScriptAdapter_Zhm3Boid__Setminmaxspeed, s_aTypes_Zhm3Boid__Setminmaxspeed, 3, 0, "vwff"},
    {"Zhm3Boid__Resetspeed", ScriptThunk_Zhm3Boid__Resetspeed, (void *)ScriptAdapter_Zhm3Boid__Resetspeed, s_aTypes_Zhm3Boid__Resetspeed, 1, 0, "vw"},
    {"Zhm3Boid__Setminmaxforce", ScriptThunk_Zhm3Boid__Setminmaxforce, (void *)ScriptAdapter_Zhm3Boid__Setminmaxforce, s_aTypes_Zhm3Boid__Setminmaxforce, 3, 0, "vwff"},
    {"Zhm3Boid__Setvisionrangeandangle", ScriptThunk_Zhm3Boid__Setvisionrangeandangle, (void *)ScriptAdapter_Zhm3Boid__Setvisionrangeandangle, s_aTypes_Zhm3Boid__Setvisionrangeandangle, 3, 0, "vwff"},
    {"Zhm3Boid__Applyconstantforce", ScriptThunk_Zhm3Boid__Applyconstantforce, (void *)ScriptAdapter_Zhm3Boid__Applyconstantforce, s_aTypes_Zhm3Boid__Applyconstantforce, 5, 0, "vwfffw"},
    {"Zhm3Boid__Enablebanking", ScriptThunk_Zhm3Boid__Enablebanking, (void *)ScriptAdapter_Zhm3Boid__Enablebanking, s_aTypes_Zhm3Boid__Enablebanking, 2, 0, "vww"},
    {"Zhm3Boid__Setforceconstraint", ScriptThunk_Zhm3Boid__Setforceconstraint, (void *)ScriptAdapter_Zhm3Boid__Setforceconstraint, s_aTypes_Zhm3Boid__Setforceconstraint, 4, 0, "vwfff"},
    {"Zhm3Boid__Enableseparation", ScriptThunk_Zhm3Boid__Enableseparation, (void *)ScriptAdapter_Zhm3Boid__Enableseparation, s_aTypes_Zhm3Boid__Enableseparation, 3, 0, "vwfw"},
    {"Zhm3Boid__Enablecohesion", ScriptThunk_Zhm3Boid__Enablecohesion, (void *)ScriptAdapter_Zhm3Boid__Enablecohesion, s_aTypes_Zhm3Boid__Enablecohesion, 2, 0, "vww"},
    {"Zhm3Boid__Enableallignment", ScriptThunk_Zhm3Boid__Enableallignment, (void *)ScriptAdapter_Zhm3Boid__Enableallignment, s_aTypes_Zhm3Boid__Enableallignment, 2, 0, "vww"},
    {"Zhm3Boid__Enableflee", ScriptThunk_Zhm3Boid__Enableflee, (void *)ScriptAdapter_Zhm3Boid__Enableflee, s_aTypes_Zhm3Boid__Enableflee, 4, 0, "vwwfw"},
    {"Zhm3Boid__Enablefall", ScriptThunk_Zhm3Boid__Enablefall, (void *)ScriptAdapter_Zhm3Boid__Enablefall, s_aTypes_Zhm3Boid__Enablefall, 5, 0, "vwfffw"},
    {"Zhm3Boid__Enablestayinbox", ScriptThunk_Zhm3Boid__Enablestayinbox, (void *)ScriptAdapter_Zhm3Boid__Enablestayinbox, s_aTypes_Zhm3Boid__Enablestayinbox, 3, 0, "vwww"},
    {"Zhm3Boid__Enablestayinspherepos", ScriptThunk_Zhm3Boid__Enablestayinspherepos, (void *)ScriptAdapter_Zhm3Boid__Enablestayinspherepos, s_aTypes_Zhm3Boid__Enablestayinspherepos, 4, 0, "vwpfw"},
    {"Zhm3Boid__Enablestayinsphere", ScriptThunk_Zhm3Boid__Enablestayinsphere, (void *)ScriptAdapter_Zhm3Boid__Enablestayinsphere, s_aTypes_Zhm3Boid__Enablestayinsphere, 4, 0, "vwwfw"},
    {"Zhm3Boid__Enablefollowwaypoints", ScriptThunk_Zhm3Boid__Enablefollowwaypoints, (void *)ScriptAdapter_Zhm3Boid__Enablefollowwaypoints, s_aTypes_Zhm3Boid__Enablefollowwaypoints, 5, 0, "vwwfww"},
    {"Zhm3Boid__Enablewander2D", ScriptThunk_Zhm3Boid__Enablewander2D, (void *)ScriptAdapter_Zhm3Boid__Enablewander2D, s_aTypes_Zhm3Boid__Enablewander2D, 6, 0, "vwffffw"},
    {"Zhm3Boid__Enableseekref", ScriptThunk_Zhm3Boid__Enableseekref, (void *)ScriptAdapter_Zhm3Boid__Enableseekref, s_aTypes_Zhm3Boid__Enableseekref, 3, 0, "vwww"},
    {"Zhm3Boid__Enableseekpos", ScriptThunk_Zhm3Boid__Enableseekpos, (void *)ScriptAdapter_Zhm3Boid__Enableseekpos, s_aTypes_Zhm3Boid__Enableseekpos, 3, 0, "vwpw"},
    {"Zhm3Boid__Enablefallbehavior", ScriptThunk_Zhm3Boid__Enablefallbehavior, (void *)ScriptAdapter_Zhm3Boid__Enablefallbehavior, s_aTypes_Zhm3Boid__Enablefallbehavior, 5, 0, "vwfffw"},
    {"Zhm3Boid__Setdragtarget", ScriptThunk_Zhm3Boid__Setdragtarget, (void *)ScriptAdapter_Zhm3Boid__Setdragtarget, s_aTypes_Zhm3Boid__Setdragtarget, 4, 0, "vwwwp"},
    {"Zhm3Boid__Releasedragtarget", ScriptThunk_Zhm3Boid__Releasedragtarget, (void *)ScriptAdapter_Zhm3Boid__Releasedragtarget, s_aTypes_Zhm3Boid__Releasedragtarget, 2, 0, "vww"},
    {"Zhm3Boid__Setpos", ScriptThunk_Zhm3Boid__Setpos, (void *)ScriptAdapter_Zhm3Boid__Setpos, s_aTypes_Zhm3Boid__Setpos, 4, 0, "vwfff"},
    {"Zhm3Boid__Setglobalbonescale", ScriptThunk_Zhm3Boid__Setglobalbonescale, (void *)ScriptAdapter_Zhm3Boid__Setglobalbonescale, s_aTypes_Zhm3Boid__Setglobalbonescale, 2, 0, "vwf"},
    {"Friskbox__Addguardtofriskbox", ScriptThunk_Friskbox__Addguardtofriskbox, (void *)ScriptAdapter_Friskbox__Addguardtofriskbox, s_aTypes_Friskbox__Addguardtofriskbox, 2, 0, "vww"},
    {"Friskbox__Removeguardfromfriskbox", ScriptThunk_Friskbox__Removeguardfromfriskbox, (void *)ScriptAdapter_Friskbox__Removeguardfromfriskbox, s_aTypes_Friskbox__Removeguardfromfriskbox, 2, 0, "vww"},
    {"Friskbox__Setenabled", ScriptThunk_Friskbox__Setenabled, (void *)ScriptAdapter_Friskbox__Setenabled, s_aTypes_Friskbox__Setenabled, 2, 0, "vww"},
    {"Friskbox__Isenabled", ScriptThunk_Friskbox__Isenabled, (void *)ScriptAdapter_Friskbox__Isenabled, s_aTypes_Friskbox__Isenabled, 1, 1, "ww"},
    {"Friskbox__Playfriskokanimmirrored", ScriptThunk_Friskbox__Playfriskokanimmirrored, (void *)ScriptAdapter_Friskbox__Playfriskokanimmirrored, s_aTypes_Friskbox__Playfriskokanimmirrored, 2, 1, "www"},
    {"Friskbox__Addsuitcase", ScriptThunk_Friskbox__Addsuitcase, (void *)ScriptAdapter_Friskbox__Addsuitcase, s_aTypes_Friskbox__Addsuitcase, 2, 0, "vww"},
    {"Friskbox__Removesuitcase", ScriptThunk_Friskbox__Removesuitcase, (void *)ScriptAdapter_Friskbox__Removesuitcase, s_aTypes_Friskbox__Removesuitcase, 2, 0, "vww"},
    {"Friskbox__Ishitmancarryingconfsuitcase", ScriptThunk_Friskbox__Ishitmancarryingconfsuitcase, (void *)ScriptAdapter_Friskbox__Ishitmancarryingconfsuitcase, s_aTypes_Friskbox__Ishitmancarryingconfsuitcase, 1, 1, "ww"},
    {"Friskbox__Setsuitcaseplaced", ScriptThunk_Friskbox__Setsuitcaseplaced, (void *)ScriptAdapter_Friskbox__Setsuitcaseplaced, s_aTypes_Friskbox__Setsuitcaseplaced, 2, 0, "vww"},
    {"Friskbox__Issurrendweaponenabled", ScriptThunk_Friskbox__Issurrendweaponenabled, (void *)ScriptAdapter_Friskbox__Issurrendweaponenabled, s_aTypes_Friskbox__Issurrendweaponenabled, 1, 1, "ww"},
    {"Friskbox__Canpickupweaponsitems", ScriptThunk_Friskbox__Canpickupweaponsitems, (void *)ScriptAdapter_Friskbox__Canpickupweaponsitems, s_aTypes_Friskbox__Canpickupweaponsitems, 1, 1, "ww"},
    {"Friskbox__Sethitmanssuitcasechecked", ScriptThunk_Friskbox__Sethitmanssuitcasechecked, (void *)ScriptAdapter_Friskbox__Sethitmanssuitcasechecked, s_aTypes_Friskbox__Sethitmanssuitcasechecked, 2, 0, "vww"},
    {"Osd__Addinfo", ScriptThunk_Osd__Addinfo, (void *)ScriptAdapter_Osd__Addinfo, s_aTypes_Osd__Addinfo, 2, 0, "vss"},
    {"Osd__Addtickoffmark", ScriptThunk_Osd__Addtickoffmark, (void *)ScriptAdapter_Osd__Addtickoffmark, s_aTypes_Osd__Addtickoffmark, 0, 0, "v"},
    {"Zhm3Securitycamera__Getfusebox", ScriptThunk_Zhm3Securitycamera__Getfusebox, (void *)ScriptAdapter_Zhm3Securitycamera__Getfusebox, s_aTypes_Zhm3Securitycamera__Getfusebox, 1, 1, "ww"},
    {"Zhm3Securitycamera__Getradiochannel", ScriptThunk_Zhm3Securitycamera__Getradiochannel, (void *)ScriptAdapter_Zhm3Securitycamera__Getradiochannel, s_aTypes_Zhm3Securitycamera__Getradiochannel, 1, 1, "ww"},
    {"Zhm3Securitycamera__Getfootpoint", ScriptThunk_Zhm3Securitycamera__Getfootpoint, (void *)ScriptAdapter_Zhm3Securitycamera__Getfootpoint, s_aTypes_Zhm3Securitycamera__Getfootpoint, 2, 0, "mw"},
    {"Poscontroller__Addactor", ScriptThunk_Poscontroller__Addactor, (void *)ScriptAdapter_Poscontroller__Addactor, s_aTypes_Poscontroller__Addactor, 2, 0, "vww"},
    {"Poscontroller__Removeactor", ScriptThunk_Poscontroller__Removeactor, (void *)ScriptAdapter_Poscontroller__Removeactor, s_aTypes_Poscontroller__Removeactor, 2, 0, "vww"},
    {"Poscontroller__Getposition", ScriptThunk_Poscontroller__Getposition, (void *)ScriptAdapter_Poscontroller__Getposition, s_aTypes_Poscontroller__Getposition, 3, 0, "mww"},
    {"M04Levelcontrol__Isglobeopen", ScriptThunk_M04Levelcontrol__Isglobeopen, (void *)ScriptAdapter_M04Levelcontrol__Isglobeopen, s_aTypes_M04Levelcontrol__Isglobeopen, 0, 1, "w"},
    {"M04Levelcontrol__Didhmtalktoagent", ScriptThunk_M04Levelcontrol__Didhmtalktoagent, (void *)ScriptAdapter_M04Levelcontrol__Didhmtalktoagent, s_aTypes_M04Levelcontrol__Didhmtalktoagent, 0, 1, "w"},
    {"M04Levelcontrol__Ishmashitman", ScriptThunk_M04Levelcontrol__Ishmashitman, (void *)ScriptAdapter_M04Levelcontrol__Ishmashitman, s_aTypes_M04Levelcontrol__Ishmashitman, 0, 1, "w"},
    {"M04Levelcontrol__Ishmasbodyguard", ScriptThunk_M04Levelcontrol__Ishmasbodyguard, (void *)ScriptAdapter_M04Levelcontrol__Ishmasbodyguard, s_aTypes_M04Levelcontrol__Ishmasbodyguard, 0, 1, "w"},
    {"M04Levelcontrol__Ishmaspatient", ScriptThunk_M04Levelcontrol__Ishmaspatient, (void *)ScriptAdapter_M04Levelcontrol__Ishmaspatient, s_aTypes_M04Levelcontrol__Ishmaspatient, 0, 1, "w"},
    {"M04Levelcontrol__Ishmasguard", ScriptThunk_M04Levelcontrol__Ishmasguard, (void *)ScriptAdapter_M04Levelcontrol__Ishmasguard, s_aTypes_M04Levelcontrol__Ishmasguard, 0, 1, "w"},
    {"M04Levelcontrol__Ishmaswarden", ScriptThunk_M04Levelcontrol__Ishmaswarden, (void *)ScriptAdapter_M04Levelcontrol__Ishmaswarden, s_aTypes_M04Levelcontrol__Ishmaswarden, 0, 1, "w"},
    {"M04Levelcontrol__Ishmastherapist", ScriptThunk_M04Levelcontrol__Ishmastherapist, (void *)ScriptAdapter_M04Levelcontrol__Ishmastherapist, s_aTypes_M04Levelcontrol__Ishmastherapist, 0, 1, "w"},
    {"M11Levelcontrol__Additemforcolicheck", ScriptThunk_M11Levelcontrol__Additemforcolicheck, (void *)ScriptAdapter_M11Levelcontrol__Additemforcolicheck, s_aTypes_M11Levelcontrol__Additemforcolicheck, 3, 0, "vwwf"},
    {"M11Levelcontrol__Removeitemforcolicheck", ScriptThunk_M11Levelcontrol__Removeitemforcolicheck, (void *)ScriptAdapter_M11Levelcontrol__Removeitemforcolicheck, s_aTypes_M11Levelcontrol__Removeitemforcolicheck, 1, 0, "vw"},
    {"M11Levelcontrol__Activatecoliforactor", ScriptThunk_M11Levelcontrol__Activatecoliforactor, (void *)ScriptAdapter_M11Levelcontrol__Activatecoliforactor, s_aTypes_M11Levelcontrol__Activatecoliforactor, 1, 0, "vw"},
    {"M11Levelcontrol__Deactivatecoliforactor", ScriptThunk_M11Levelcontrol__Deactivatecoliforactor, (void *)ScriptAdapter_M11Levelcontrol__Deactivatecoliforactor, s_aTypes_M11Levelcontrol__Deactivatecoliforactor, 1, 0, "vw"},
    {"M11Levelcontrol__Setarranger", ScriptThunk_M11Levelcontrol__Setarranger, (void *)ScriptAdapter_M11Levelcontrol__Setarranger, s_aTypes_M11Levelcontrol__Setarranger, 1, 0, "vw"},
    {"M11Levelcontrol__Setangel", ScriptThunk_M11Levelcontrol__Setangel, (void *)ScriptAdapter_M11Levelcontrol__Setangel, s_aTypes_M11Levelcontrol__Setangel, 1, 0, "vw"},
    {"M11Levelcontrol__Usecomputer", ScriptThunk_M11Levelcontrol__Usecomputer, (void *)ScriptAdapter_M11Levelcontrol__Usecomputer, s_aTypes_M11Levelcontrol__Usecomputer, 2, 0, "vww"},
    {"M11Levelcontrol__Throwknife", ScriptThunk_M11Levelcontrol__Throwknife, (void *)ScriptAdapter_M11Levelcontrol__Throwknife, s_aTypes_M11Levelcontrol__Throwknife, 1, 0, "vw"},
    {"M11Levelcontrol__Operateprojector", ScriptThunk_M11Levelcontrol__Operateprojector, (void *)ScriptAdapter_M11Levelcontrol__Operateprojector, s_aTypes_M11Levelcontrol__Operateprojector, 1, 0, "vw"},
    {"M11Levelcontrol__Startprojector", ScriptThunk_M11Levelcontrol__Startprojector, (void *)ScriptAdapter_M11Levelcontrol__Startprojector, s_aTypes_M11Levelcontrol__Startprojector, 1, 0, "vw"},
    {"M11Levelcontrol__Removefromwaterbox", ScriptThunk_M11Levelcontrol__Removefromwaterbox, (void *)ScriptAdapter_M11Levelcontrol__Removefromwaterbox, s_aTypes_M11Levelcontrol__Removefromwaterbox, 1, 0, "vw"},
    {"M11Levelcontrol__Karoketimeplayed", ScriptThunk_M11Levelcontrol__Karoketimeplayed, (void *)ScriptAdapter_M11Levelcontrol__Karoketimeplayed, s_aTypes_M11Levelcontrol__Karoketimeplayed, 0, 1, "f"},
    {"M11Levelcontrol__Disablecrowdframeupdate", ScriptThunk_M11Levelcontrol__Disablecrowdframeupdate, (void *)ScriptAdapter_M11Levelcontrol__Disablecrowdframeupdate, s_aTypes_M11Levelcontrol__Disablecrowdframeupdate, 1, 0, "vw"},
    {"M12Levelcontrol__Sionhighnoon", ScriptThunk_M12Levelcontrol__Sionhighnoon, (void *)ScriptAdapter_M12Levelcontrol__Sionhighnoon, s_aTypes_M12Levelcontrol__Sionhighnoon, 0, 0, "v"},
    {"M12Levelcontrol__Siafterhighnoon", ScriptThunk_M12Levelcontrol__Siafterhighnoon, (void *)ScriptAdapter_M12Levelcontrol__Siafterhighnoon, s_aTypes_M12Levelcontrol__Siafterhighnoon, 0, 0, "v"},
    {"M12Levelcontrol__Sihighnoonactive", ScriptThunk_M12Levelcontrol__Sihighnoonactive, (void *)ScriptAdapter_M12Levelcontrol__Sihighnoonactive, s_aTypes_M12Levelcontrol__Sihighnoonactive, 0, 1, "w"},
    {"M12Levelcontrol__Sihighnoonsilenced", ScriptThunk_M12Levelcontrol__Sihighnoonsilenced, (void *)ScriptAdapter_M12Levelcontrol__Sihighnoonsilenced, s_aTypes_M12Levelcontrol__Sihighnoonsilenced, 0, 1, "w"},
    {"M12Levelcontrol__Isweaponremotebomb", ScriptThunk_M12Levelcontrol__Isweaponremotebomb, (void *)ScriptAdapter_M12Levelcontrol__Isweaponremotebomb, s_aTypes_M12Levelcontrol__Isweaponremotebomb, 1, 1, "ww"},
    {"M12Levelcontrol__Displaybombhint", ScriptThunk_M12Levelcontrol__Displaybombhint, (void *)ScriptAdapter_M12Levelcontrol__Displaybombhint, s_aTypes_M12Levelcontrol__Displaybombhint, 0, 0, "v"},
    {"M12Levelcontrol__Moveobject", ScriptThunk_M12Levelcontrol__Moveobject, (void *)ScriptAdapter_M12Levelcontrol__Moveobject, s_aTypes_M12Levelcontrol__Moveobject, 5, 0, "vwwwff"},
    {"M12Levelcontrol__Disablehitmancontrols", ScriptThunk_M12Levelcontrol__Disablehitmancontrols, (void *)ScriptAdapter_M12Levelcontrol__Disablehitmancontrols, s_aTypes_M12Levelcontrol__Disablehitmancontrols, 1, 0, "vw"},
    {"M12Levelcontrol__Hitmanfallforward", ScriptThunk_M12Levelcontrol__Hitmanfallforward, (void *)ScriptAdapter_M12Levelcontrol__Hitmanfallforward, s_aTypes_M12Levelcontrol__Hitmanfallforward, 0, 0, "v"},
    {"Holevelcontrol__Hideoutcheckitem", ScriptThunk_Holevelcontrol__Hideoutcheckitem, (void *)ScriptAdapter_Holevelcontrol__Hideoutcheckitem, s_aTypes_Holevelcontrol__Hideoutcheckitem, 1, 1, "ww"},
    {"Holevelcontrol__Checkcustomweaponstate", ScriptThunk_Holevelcontrol__Checkcustomweaponstate, (void *)ScriptAdapter_Holevelcontrol__Checkcustomweaponstate, s_aTypes_Holevelcontrol__Checkcustomweaponstate, 1, 1, "ww"},
    {"Holevelcontrol__Showhappysubtitle", ScriptThunk_Holevelcontrol__Showhappysubtitle, (void *)ScriptAdapter_Holevelcontrol__Showhappysubtitle, s_aTypes_Holevelcontrol__Showhappysubtitle, 2, 0, "vsf"},
    {"Bloodtrail__Isbloodtrail", ScriptThunk_Bloodtrail__Isbloodtrail, (void *)ScriptAdapter_Bloodtrail__Isbloodtrail, s_aTypes_Bloodtrail__Isbloodtrail, 1, 1, "ww"},
    {"Bloodtrail__Getnexttrailpoint", ScriptThunk_Bloodtrail__Getnexttrailpoint, (void *)ScriptAdapter_Bloodtrail__Getnexttrailpoint, s_aTypes_Bloodtrail__Getnexttrailpoint, 1, 1, "ww"},
    {"Bloodtrail__Gettrailnumber", ScriptThunk_Bloodtrail__Gettrailnumber, (void *)ScriptAdapter_Bloodtrail__Gettrailnumber, s_aTypes_Bloodtrail__Gettrailnumber, 1, 1, "ww"},
    {"Bloodtrail__Deactivatetrail", ScriptThunk_Bloodtrail__Deactivatetrail, (void *)ScriptAdapter_Bloodtrail__Deactivatetrail, s_aTypes_Bloodtrail__Deactivatetrail, 1, 0, "vw"},
    {"Cigs__Getcig", ScriptThunk_Cigs__Getcig, (void *)ScriptAdapter_Cigs__Getcig, s_aTypes_Cigs__Getcig, 2, 1, "wwp"},
    {"Cigs__Freecig", ScriptThunk_Cigs__Freecig, (void *)ScriptAdapter_Cigs__Freecig, s_aTypes_Cigs__Freecig, 2, 0, "vww"},
    {"Zlist__Getrndref", ScriptThunk_Zlist__Getrndref, (void *)ScriptAdapter_Zlist__Getrndref, s_aTypes_Zlist__Getrndref, 1, 1, "ww"},
    {"Zlist__Getcount", ScriptThunk_Zlist__Getcount, (void *)ScriptAdapter_Zlist__Getcount, s_aTypes_Zlist__Getcount, 1, 1, "ww"},
    {"Zlist__Getref", ScriptThunk_Zlist__Getref, (void *)ScriptAdapter_Zlist__Getref, s_aTypes_Zlist__Getref, 2, 1, "www"},
    {"Zlist__Getindex", ScriptThunk_Zlist__Getindex, (void *)ScriptAdapter_Zlist__Getindex, s_aTypes_Zlist__Getindex, 2, 1, "www"},
    {"Zlist__Contains", ScriptThunk_Zlist__Contains, (void *)ScriptAdapter_Zlist__Contains, s_aTypes_Zlist__Contains, 2, 1, "www"},
    {"Zlist__Add", ScriptThunk_Zlist__Add, (void *)ScriptAdapter_Zlist__Add, s_aTypes_Zlist__Add, 2, 0, "vww"},
    {"Zlist__Remove", ScriptThunk_Zlist__Remove, (void *)ScriptAdapter_Zlist__Remove, s_aTypes_Zlist__Remove, 2, 0, "vww"},
    {"Zlist__Clear", ScriptThunk_Zlist__Clear, (void *)ScriptAdapter_Zlist__Clear, s_aTypes_Zlist__Clear, 1, 0, "vw"},
    {"Zlist__Sendeventtolist", ScriptThunk_Zlist__Sendeventtolist, (void *)ScriptAdapter_Zlist__Sendeventtolist, s_aTypes_Zlist__Sendeventtolist, 2, 0, "vwp"},
    {"Addlinedecay", ScriptThunk_Addlinedecay, (void *)ScriptAdapter_Addlinedecay, s_aTypes_Addlinedecay, 4, 0, "vppwf"},
    {"Addvectordecay", ScriptThunk_Addvectordecay, (void *)ScriptAdapter_Addvectordecay, s_aTypes_Addvectordecay, 5, 0, "vppfwf"},
    {"Debugfunctions__Displayscriptline", ScriptThunk_Debugfunctions__Displayscriptline, (void *)ScriptAdapter_Debugfunctions__Displayscriptline, s_aTypes_Debugfunctions__Displayscriptline, 3, 0, "vwww"},
    {"Debugfunctions__Displayscriptlinefrompos", ScriptThunk_Debugfunctions__Displayscriptlinefrompos, (void *)ScriptAdapter_Debugfunctions__Displayscriptlinefrompos, s_aTypes_Debugfunctions__Displayscriptlinefrompos, 3, 0, "vppw"},
    {"Debugfunctions__Displaypermanentscriptline", ScriptThunk_Debugfunctions__Displaypermanentscriptline, (void *)ScriptAdapter_Debugfunctions__Displaypermanentscriptline, s_aTypes_Debugfunctions__Displaypermanentscriptline, 3, 1, "wwww"},
    {"Debugfunctions__Displaypermanentscriptlinefrompos", ScriptThunk_Debugfunctions__Displaypermanentscriptlinefrompos, (void *)ScriptAdapter_Debugfunctions__Displaypermanentscriptlinefrompos, s_aTypes_Debugfunctions__Displaypermanentscriptlinefrompos, 3, 1, "wppw"},
    {"Debugfunctions__Modifypermanentscriptline", ScriptThunk_Debugfunctions__Modifypermanentscriptline, (void *)ScriptAdapter_Debugfunctions__Modifypermanentscriptline, s_aTypes_Debugfunctions__Modifypermanentscriptline, 4, 1, "wwwww"},
    {"Debugfunctions__Addpermanentscripttext", ScriptThunk_Debugfunctions__Addpermanentscripttext, (void *)ScriptAdapter_Debugfunctions__Addpermanentscripttext, s_aTypes_Debugfunctions__Addpermanentscripttext, 4, 1, "wwwwsv"},
    {"Physics__Releasebone", ScriptThunk_Physics__Releasebone, (void *)ScriptAdapter_Physics__Releasebone, s_aTypes_Physics__Releasebone, 3, 1, "wwpf"},
    {"Physics__Setvelocity", ScriptThunk_Physics__Setvelocity, (void *)ScriptAdapter_Physics__Setvelocity, s_aTypes_Physics__Setvelocity, 5, 1, "wwfffp"},
    {"Item__Attachrhand", ScriptThunk_Item__Attachrhand, (void *)ScriptAdapter_Item__Attachrhand, s_aTypes_Item__Attachrhand, 2, 1, "www"},
    {"Item__Attachlhand", ScriptThunk_Item__Attachlhand, (void *)ScriptAdapter_Item__Attachlhand, s_aTypes_Item__Attachlhand, 2, 1, "www"},
    {"Item__Detachrhand", ScriptThunk_Item__Detachrhand, (void *)ScriptAdapter_Item__Detachrhand, s_aTypes_Item__Detachrhand, 2, 1, "www"},
    {"Item__Detachlhand", ScriptThunk_Item__Detachlhand, (void *)ScriptAdapter_Item__Detachlhand, s_aTypes_Item__Detachlhand, 2, 1, "www"},
    {"Item__Resetedibleitem", ScriptThunk_Item__Resetedibleitem, (void *)ScriptAdapter_Item__Resetedibleitem, s_aTypes_Item__Resetedibleitem, 2, 0, "vwp"},
    {"Item__Getlhanditem", ScriptThunk_Item__Getlhanditem, (void *)ScriptAdapter_Item__Getlhanditem, s_aTypes_Item__Getlhanditem, 1, 1, "ww"},
    {"Item__Getrhanditem", ScriptThunk_Item__Getrhanditem, (void *)ScriptAdapter_Item__Getrhanditem, s_aTypes_Item__Getrhanditem, 1, 1, "ww"},
    {"Item__Enablepickup", ScriptThunk_Item__Enablepickup, (void *)ScriptAdapter_Item__Enablepickup, s_aTypes_Item__Enablepickup, 2, 0, "vww"},
    {"Item__Setowner", ScriptThunk_Item__Setowner, (void *)ScriptAdapter_Item__Setowner, s_aTypes_Item__Setowner, 2, 1, "www"},
    {"Item__Setownerparent", ScriptThunk_Item__Setownerparent, (void *)ScriptAdapter_Item__Setownerparent, s_aTypes_Item__Setownerparent, 3, 1, "wwww"},
    {"Item__Getparent", ScriptThunk_Item__Getparent, (void *)ScriptAdapter_Item__Getparent, s_aTypes_Item__Getparent, 1, 1, "ww"},
    {"Item__Getowner", ScriptThunk_Item__Getowner, (void *)ScriptAdapter_Item__Getowner, s_aTypes_Item__Getowner, 1, 1, "ww"},
    {"Item__Setitemstate", ScriptThunk_Item__Setitemstate, (void *)ScriptAdapter_Item__Setitemstate, s_aTypes_Item__Setitemstate, 2, 0, "vww"},
    {"Item__Getitemstate", ScriptThunk_Item__Getitemstate, (void *)ScriptAdapter_Item__Getitemstate, s_aTypes_Item__Getitemstate, 1, 1, "ww"},
    {"Item__Isitemhidden", ScriptThunk_Item__Isitemhidden, (void *)ScriptAdapter_Item__Isitemhidden, s_aTypes_Item__Isitemhidden, 1, 1, "ww"},
    {"Item__Isitemactive", ScriptThunk_Item__Isitemactive, (void *)ScriptAdapter_Item__Isitemactive, s_aTypes_Item__Isitemactive, 1, 1, "ww"},
    {"Item__Sliprighthanditem", ScriptThunk_Item__Sliprighthanditem, (void *)ScriptAdapter_Item__Sliprighthanditem, s_aTypes_Item__Sliprighthanditem, 1, 1, "ww"},
    {"Item__Sliprighthanditemnoevent", ScriptThunk_Item__Sliprighthanditemnoevent, (void *)ScriptAdapter_Item__Sliprighthanditemnoevent, s_aTypes_Item__Sliprighthanditemnoevent, 1, 1, "ww"},
    {"Item__Sliplefthanditem", ScriptThunk_Item__Sliplefthanditem, (void *)ScriptAdapter_Item__Sliplefthanditem, s_aTypes_Item__Sliplefthanditem, 1, 1, "ww"},
    {"Item__Sliplefthanditemnoevent", ScriptThunk_Item__Sliplefthanditemnoevent, (void *)ScriptAdapter_Item__Sliplefthanditemnoevent, s_aTypes_Item__Sliplefthanditemnoevent, 1, 1, "ww"},
    {"Item__Isitemcontainer", ScriptThunk_Item__Isitemcontainer, (void *)ScriptAdapter_Item__Isitemcontainer, s_aTypes_Item__Isitemcontainer, 1, 1, "ww"},
    {"Item__Insertitemincontainer", ScriptThunk_Item__Insertitemincontainer, (void *)ScriptAdapter_Item__Insertitemincontainer, s_aTypes_Item__Insertitemincontainer, 2, 0, "vww"},
    {"Item__Removeitemfromcontainer", ScriptThunk_Item__Removeitemfromcontainer, (void *)ScriptAdapter_Item__Removeitemfromcontainer, s_aTypes_Item__Removeitemfromcontainer, 2, 0, "vww"},
    {"Item__Putlhitemtopos", ScriptThunk_Item__Putlhitemtopos, (void *)ScriptAdapter_Item__Putlhitemtopos, s_aTypes_Item__Putlhitemtopos, 2, 1, "wwp"},
    {"Item__Putrhitemtopos", ScriptThunk_Item__Putrhitemtopos, (void *)ScriptAdapter_Item__Putrhitemtopos, s_aTypes_Item__Putrhitemtopos, 2, 1, "wwp"},
    {"Item__Containweapons", ScriptThunk_Item__Containweapons, (void *)ScriptAdapter_Item__Containweapons, s_aTypes_Item__Containweapons, 1, 1, "ww"},
    {"Item__Containmetallicweapons", ScriptThunk_Item__Containmetallicweapons, (void *)ScriptAdapter_Item__Containmetallicweapons, s_aTypes_Item__Containmetallicweapons, 1, 1, "ww"},
    {"Item__Iscontainerisempty", ScriptThunk_Item__Iscontainerisempty, (void *)ScriptAdapter_Item__Iscontainerisempty, s_aTypes_Item__Iscontainerisempty, 1, 1, "ww"},
    {"Item__Setvisibletonpcs", ScriptThunk_Item__Setvisibletonpcs, (void *)ScriptAdapter_Item__Setvisibletonpcs, s_aTypes_Item__Setvisibletonpcs, 2, 0, "vww"},
    {"Item__Iscontainercontainsitem", ScriptThunk_Item__Iscontainercontainsitem, (void *)ScriptAdapter_Item__Iscontainercontainsitem, s_aTypes_Item__Iscontainercontainsitem, 2, 1, "www"},
    {"Item__Getitemincontainer", ScriptThunk_Item__Getitemincontainer, (void *)ScriptAdapter_Item__Getitemincontainer, s_aTypes_Item__Getitemincontainer, 2, 1, "wws"},
    {"Item__Clearfooddrinkinfection", ScriptThunk_Item__Clearfooddrinkinfection, (void *)ScriptAdapter_Item__Clearfooddrinkinfection, s_aTypes_Item__Clearfooddrinkinfection, 1, 0, "vw"},
    {"Item__Getanim", ScriptThunk_Item__Getanim, (void *)ScriptAdapter_Item__Getanim, s_aTypes_Item__Getanim, 2, 1, "wws"},
    {"Item__Playanimsegment", ScriptThunk_Item__Playanimsegment, (void *)ScriptAdapter_Item__Playanimsegment, s_aTypes_Item__Playanimsegment, 6, 1, "wwwwfff"},
    {"Item__Useitemactivateanimation", ScriptThunk_Item__Useitemactivateanimation, (void *)ScriptAdapter_Item__Useitemactivateanimation, s_aTypes_Item__Useitemactivateanimation, 1, 1, "ww"},
    {"Item__Setforceunpickablebyhm", ScriptThunk_Item__Setforceunpickablebyhm, (void *)ScriptAdapter_Item__Setforceunpickablebyhm, s_aTypes_Item__Setforceunpickablebyhm, 2, 0, "vww"},
    {"Item__Getforceunpickablebyhm", ScriptThunk_Item__Getforceunpickablebyhm, (void *)ScriptAdapter_Item__Getforceunpickablebyhm, s_aTypes_Item__Getforceunpickablebyhm, 1, 1, "ww"},
    {"Item__Hideitem", ScriptThunk_Item__Hideitem, (void *)ScriptAdapter_Item__Hideitem, s_aTypes_Item__Hideitem, 1, 0, "vw"},
    {"Item__Showitem", ScriptThunk_Item__Showitem, (void *)ScriptAdapter_Item__Showitem, s_aTypes_Item__Showitem, 1, 0, "vw"},
    {"Item__Isitemlarge", ScriptThunk_Item__Isitemlarge, (void *)ScriptAdapter_Item__Isitemlarge, s_aTypes_Item__Isitemlarge, 1, 1, "ww"},
    {"Item__Isitemcigarette", ScriptThunk_Item__Isitemcigarette, (void *)ScriptAdapter_Item__Isitemcigarette, s_aTypes_Item__Isitemcigarette, 1, 1, "ww"},
    {"Item__Hastemplate", ScriptThunk_Item__Hastemplate, (void *)ScriptAdapter_Item__Hastemplate, s_aTypes_Item__Hastemplate, 2, 1, "www"},
    {"Item__Isitemontopofelevator", ScriptThunk_Item__Isitemontopofelevator, (void *)ScriptAdapter_Item__Isitemontopofelevator, s_aTypes_Item__Isitemontopofelevator, 1, 1, "ww"},
    {"Item__Setscale", ScriptThunk_Item__Setscale, (void *)ScriptAdapter_Item__Setscale, s_aTypes_Item__Setscale, 2, 0, "vwf"},
    {"Print", ScriptThunk_Print, (void *)ScriptAdapter_Print, s_aTypes_Print, 1, 0, "vsv"},
    {"Error", ScriptThunk_Error, (void *)ScriptAdapter_Error, s_aTypes_Error, 1, 0, "vsv"},
    {"Warning", ScriptThunk_Warning, (void *)ScriptAdapter_Warning, s_aTypes_Warning, 1, 0, "vsv"},
    {"Zscassert", ScriptThunk_Zscassert, (void *)ScriptAdapter_Zscassert, s_aTypes_Zscassert, 1, 0, "vw"},
    {"Engine__Random", ScriptThunk_Engine__Random, (void *)ScriptAdapter_Engine__Random, s_aTypes_Engine__Random, 0, 1, "f"},
    {"Engine__Randomrange", ScriptThunk_Engine__Randomrange, (void *)ScriptAdapter_Engine__Randomrange, s_aTypes_Engine__Randomrange, 2, 1, "www"},
    {"Engine__Gettime", ScriptThunk_Engine__Gettime, (void *)ScriptAdapter_Engine__Gettime, s_aTypes_Engine__Gettime, 0, 1, "f"},
    {"Engine__Getsceneval", ScriptThunk_Engine__Getsceneval, (void *)ScriptAdapter_Engine__Getsceneval, s_aTypes_Engine__Getsceneval, 1, 1, "ws"},
    {"Engine__Setsceneval", ScriptThunk_Engine__Setsceneval, (void *)ScriptAdapter_Engine__Setsceneval, s_aTypes_Engine__Setsceneval, 2, 0, "vsw"},
    {"Engine__Localeexists", ScriptThunk_Engine__Localeexists, (void *)ScriptAdapter_Engine__Localeexists, s_aTypes_Engine__Localeexists, 1, 1, "ws"},
    {"Engine__Isvalidvector", ScriptThunk_Engine__Isvalidvector, (void *)ScriptAdapter_Engine__Isvalidvector, s_aTypes_Engine__Isvalidvector, 1, 1, "wp"},
    {"Scene__Setobjectposition", ScriptThunk_Scene__Setobjectposition, (void *)ScriptAdapter_Scene__Setobjectposition, s_aTypes_Scene__Setobjectposition, 4, 0, "vwfff"},
    {"Scene__Setobjectpositionv3", ScriptThunk_Scene__Setobjectpositionv3, (void *)ScriptAdapter_Scene__Setobjectpositionv3, s_aTypes_Scene__Setobjectpositionv3, 2, 0, "vwp"},
    {"Scene__Getobjectposition", ScriptThunk_Scene__Getobjectposition, (void *)ScriptAdapter_Scene__Getobjectposition, s_aTypes_Scene__Getobjectposition, 2, 0, "mw"},
    {"Scene__Getgeomsinsidebox", ScriptThunk_Scene__Getgeomsinsidebox, (void *)ScriptAdapter_Scene__Getgeomsinsidebox, s_aTypes_Scene__Getgeomsinsidebox, 5, 1, "wwpwww"},
    {"Scene__Getactorsinbox", ScriptThunk_Scene__Getactorsinbox, (void *)ScriptAdapter_Scene__Getactorsinbox, s_aTypes_Scene__Getactorsinbox, 3, 1, "wwpw"},
    {"Scene__Isbox", ScriptThunk_Scene__Isbox, (void *)ScriptAdapter_Scene__Isbox, s_aTypes_Scene__Isbox, 1, 1, "ww"},
    {"Scene__Isposinsidebox", ScriptThunk_Scene__Isposinsidebox, (void *)ScriptAdapter_Scene__Isposinsidebox, s_aTypes_Scene__Isposinsidebox, 2, 1, "wwp"},
    {"Scene__Getposinbox", ScriptThunk_Scene__Getposinbox, (void *)ScriptAdapter_Scene__Getposinbox, s_aTypes_Scene__Getposinbox, 2, 0, "mw"},
    {"Scene__Setscale", ScriptThunk_Scene__Setscale, (void *)ScriptAdapter_Scene__Setscale, s_aTypes_Scene__Setscale, 4, 0, "vwfff"},
    {"Scene__Objecthascontroller", ScriptThunk_Scene__Objecthascontroller, (void *)ScriptAdapter_Scene__Objecthascontroller, s_aTypes_Scene__Objecthascontroller, 2, 1, "wws"},
    {"Scene__Getcontrolleronobject", ScriptThunk_Scene__Getcontrolleronobject, (void *)ScriptAdapter_Scene__Getcontrolleronobject, s_aTypes_Scene__Getcontrolleronobject, 2, 1, "wws"},
    {"Scene__Getdistancebetweenobjects", ScriptThunk_Scene__Getdistancebetweenobjects, (void *)ScriptAdapter_Scene__Getdistancebetweenobjects, s_aTypes_Scene__Getdistancebetweenobjects, 2, 1, "fww"},
    {"Scene__Getdistbetweenobjectandpos", ScriptThunk_Scene__Getdistbetweenobjectandpos, (void *)ScriptAdapter_Scene__Getdistbetweenobjectandpos, s_aTypes_Scene__Getdistbetweenobjectandpos, 2, 1, "fwp"},
    {"Scene__Getdistbetweenobjectandpos2D", ScriptThunk_Scene__Getdistbetweenobjectandpos2D, (void *)ScriptAdapter_Scene__Getdistbetweenobjectandpos2D, s_aTypes_Scene__Getdistbetweenobjectandpos2D, 2, 1, "fwp"},
    {"Scene__Getnumofaccessdenies", ScriptThunk_Scene__Getnumofaccessdenies, (void *)ScriptAdapter_Scene__Getnumofaccessdenies, s_aTypes_Scene__Getnumofaccessdenies, 2, 1, "www"},
    {"Scene__Makeinactive", ScriptThunk_Scene__Makeinactive, (void *)ScriptAdapter_Scene__Makeinactive, s_aTypes_Scene__Makeinactive, 1, 0, "vw"},
    {"Scene__Makeactive", ScriptThunk_Scene__Makeactive, (void *)ScriptAdapter_Scene__Makeactive, s_aTypes_Scene__Makeactive, 1, 0, "vw"},
    {"Scene__Getdoorstatus", ScriptThunk_Scene__Getdoorstatus, (void *)ScriptAdapter_Scene__Getdoorstatus, s_aTypes_Scene__Getdoorstatus, 1, 1, "ww"},
    {"Scene__Getparent", ScriptThunk_Scene__Getparent, (void *)ScriptAdapter_Scene__Getparent, s_aTypes_Scene__Getparent, 1, 1, "ww"},
    {"Scene__Isshattered", ScriptThunk_Scene__Isshattered, (void *)ScriptAdapter_Scene__Isshattered, s_aTypes_Scene__Isshattered, 1, 1, "ww"},
    {"Scene__Isground", ScriptThunk_Scene__Isground, (void *)ScriptAdapter_Scene__Isground, s_aTypes_Scene__Isground, 1, 1, "ww"},
    {"Scene__Setnoiselevel", ScriptThunk_Scene__Setnoiselevel, (void *)ScriptAdapter_Scene__Setnoiselevel, s_aTypes_Scene__Setnoiselevel, 2, 1, "www"},
    {"Scene__Getnoiselevel", ScriptThunk_Scene__Getnoiselevel, (void *)ScriptAdapter_Scene__Getnoiselevel, s_aTypes_Scene__Getnoiselevel, 1, 1, "ww"},
    {"Scene__Getisinoutsidelocation", ScriptThunk_Scene__Getisinoutsidelocation, (void *)ScriptAdapter_Scene__Getisinoutsidelocation, s_aTypes_Scene__Getisinoutsidelocation, 1, 1, "ww"},
    {"Audio__Playsound2D", ScriptThunk_Audio__Playsound2D, (void *)ScriptAdapter_Audio__Playsound2D, s_aTypes_Audio__Playsound2D, 1, 1, "ww"},
    {"Audio__Playsound3D", ScriptThunk_Audio__Playsound3D, (void *)ScriptAdapter_Audio__Playsound3D, s_aTypes_Audio__Playsound3D, 2, 1, "www"},
    {"Audio__Playlocaleresource2D", ScriptThunk_Audio__Playlocaleresource2D, (void *)ScriptAdapter_Audio__Playlocaleresource2D, s_aTypes_Audio__Playlocaleresource2D, 1, 1, "ws"},
    {"Audio__Getlocaleresource", ScriptThunk_Audio__Getlocaleresource, (void *)ScriptAdapter_Audio__Getlocaleresource, s_aTypes_Audio__Getlocaleresource, 1, 1, "ws"},
    {"Audio__Setnotifytarget", ScriptThunk_Audio__Setnotifytarget, (void *)ScriptAdapter_Audio__Setnotifytarget, s_aTypes_Audio__Setnotifytarget, 2, 0, "vww"},
    {"Audio__Getplayposition", ScriptThunk_Audio__Getplayposition, (void *)ScriptAdapter_Audio__Getplayposition, s_aTypes_Audio__Getplayposition, 1, 1, "fw"},
    {"Audio__Gettimeleft", ScriptThunk_Audio__Gettimeleft, (void *)ScriptAdapter_Audio__Gettimeleft, s_aTypes_Audio__Gettimeleft, 1, 1, "fw"},
    {"Audio__Stopsound", ScriptThunk_Audio__Stopsound, (void *)ScriptAdapter_Audio__Stopsound, s_aTypes_Audio__Stopsound, 1, 0, "vw"},
    {"Audio__Setvolume", ScriptThunk_Audio__Setvolume, (void *)ScriptAdapter_Audio__Setvolume, s_aTypes_Audio__Setvolume, 2, 0, "vwf"},
    {"Audio__Getsndobjsoundobjectref", ScriptThunk_Audio__Getsndobjsoundobjectref, (void *)ScriptAdapter_Audio__Getsndobjsoundobjectref, s_aTypes_Audio__Getsndobjsoundobjectref, 1, 1, "ww"},
    {"Audio__Setsoundobjectautodelete", ScriptThunk_Audio__Setsoundobjectautodelete, (void *)ScriptAdapter_Audio__Setsoundobjectautodelete, s_aTypes_Audio__Setsoundobjectautodelete, 2, 0, "vww"},
    {"Math__Vset", ScriptThunk_Math__Vset, (void *)ScriptAdapter_Math__Vset, s_aTypes_Math__Vset, 4, 0, "vpfff"},
    {"Math__Vcpy", ScriptThunk_Math__Vcpy, (void *)ScriptAdapter_Math__Vcpy, s_aTypes_Math__Vcpy, 2, 0, "vpp"},
    {"Math__Vscalar", ScriptThunk_Math__Vscalar, (void *)ScriptAdapter_Math__Vscalar, s_aTypes_Math__Vscalar, 3, 0, "vppf"},
    {"Math__Vaddscalar", ScriptThunk_Math__Vaddscalar, (void *)ScriptAdapter_Math__Vaddscalar, s_aTypes_Math__Vaddscalar, 4, 0, "vpppf"},
    {"Math__Vdist", ScriptThunk_Math__Vdist, (void *)ScriptAdapter_Math__Vdist, s_aTypes_Math__Vdist, 2, 1, "fpp"},
    {"Math__Vsub", ScriptThunk_Math__Vsub, (void *)ScriptAdapter_Math__Vsub, s_aTypes_Math__Vsub, 3, 0, "vppp"},
    {"Math__Vadd", ScriptThunk_Math__Vadd, (void *)ScriptAdapter_Math__Vadd, s_aTypes_Math__Vadd, 3, 0, "vppp"},
    {"Math__Vneg", ScriptThunk_Math__Vneg, (void *)ScriptAdapter_Math__Vneg, s_aTypes_Math__Vneg, 1, 0, "vp"},
    {"Math__Vreset", ScriptThunk_Math__Vreset, (void *)ScriptAdapter_Math__Vreset, s_aTypes_Math__Vreset, 1, 0, "vp"},
    {"Math__Vdot", ScriptThunk_Math__Vdot, (void *)ScriptAdapter_Math__Vdot, s_aTypes_Math__Vdot, 2, 1, "fpp"},
    {"Math__Vlen", ScriptThunk_Math__Vlen, (void *)ScriptAdapter_Math__Vlen, s_aTypes_Math__Vlen, 1, 1, "fp"},
    {"Math__Vnorm", ScriptThunk_Math__Vnorm, (void *)ScriptAdapter_Math__Vnorm, s_aTypes_Math__Vnorm, 1, 1, "fp"},
    {"Math__Vpul", ScriptThunk_Math__Vpul, (void *)ScriptAdapter_Math__Vpul, s_aTypes_Math__Vpul, 4, 0, "vpppf"},
    {"Math__Sqrt", ScriptThunk_Math__Sqrt, (void *)ScriptAdapter_Math__Sqrt, s_aTypes_Math__Sqrt, 1, 1, "ff"},
    {"Math__Vrot", ScriptThunk_Math__Vrot, (void *)ScriptAdapter_Math__Vrot, s_aTypes_Math__Vrot, 2, 0, "vpp"},
    {"Istring__Isnameequal", ScriptThunk_Istring__Isnameequal, (void *)ScriptAdapter_Istring__Isnameequal, s_aTypes_Istring__Isnameequal, 2, 1, "wws"},
    {"Istring__Isnamecontains", ScriptThunk_Istring__Isnamecontains, (void *)ScriptAdapter_Istring__Isnamecontains, s_aTypes_Istring__Isnamecontains, 2, 1, "wws"},
    {"Istring__Isempty", ScriptThunk_Istring__Isempty, (void *)ScriptAdapter_Istring__Isempty, s_aTypes_Istring__Isempty, 1, 1, "ws"},
    {"Pathfinder__Isvectinside", ScriptThunk_Pathfinder__Isvectinside, (void *)ScriptAdapter_Pathfinder__Isvectinside, s_aTypes_Pathfinder__Isvectinside, 1, 1, "wp"},
    {"Pathfinder__Isposinside", ScriptThunk_Pathfinder__Isposinside, (void *)ScriptAdapter_Pathfinder__Isposinside, s_aTypes_Pathfinder__Isposinside, 3, 1, "wfff"},
    {"Pathfinder__Getsearchposaroundpos", ScriptThunk_Pathfinder__Getsearchposaroundpos, (void *)ScriptAdapter_Pathfinder__Getsearchposaroundpos, s_aTypes_Pathfinder__Getsearchposaroundpos, 5, 0, "mpfww"},
    {"Pathfinder__Getposaroundpos", ScriptThunk_Pathfinder__Getposaroundpos, (void *)ScriptAdapter_Pathfinder__Getposaroundpos, s_aTypes_Pathfinder__Getposaroundpos, 3, 0, "mpf"},
    {"Pathfinder__Getentitypos", ScriptThunk_Pathfinder__Getentitypos, (void *)ScriptAdapter_Pathfinder__Getentitypos, s_aTypes_Pathfinder__Getentitypos, 2, 0, "mw"},
    {"Pathfinder__Getclosestwallpos", ScriptThunk_Pathfinder__Getclosestwallpos, (void *)ScriptAdapter_Pathfinder__Getclosestwallpos, s_aTypes_Pathfinder__Getclosestwallpos, 3, 0, "mwp"},
    {"Pathfinder__Teleportboid", ScriptThunk_Pathfinder__Teleportboid, (void *)ScriptAdapter_Pathfinder__Teleportboid, s_aTypes_Pathfinder__Teleportboid, 2, 0, "vwp"},
    {"Pathfinder__Iswallbetweenpoints", ScriptThunk_Pathfinder__Iswallbetweenpoints, (void *)ScriptAdapter_Pathfinder__Iswallbetweenpoints, s_aTypes_Pathfinder__Iswallbetweenpoints, 2, 1, "wpp"}
};

const int g_lScriptInterfaces = SCRIPT_INTERFACE_COUNT;
