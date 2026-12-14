#include "engine/zstdlib/_sdl/scriptmessagessdl.h"
#include "external/j/jamout_hitman3/scriptc/headers/messages/accessdenied.h"
#include "external/j/jamout_hitman3/scriptc/headers/messages/accessgranted.h"
#include "external/j/jamout_hitman3/scriptc/headers/messages/audioevent.h"
#include "external/j/jamout_hitman3/scriptc/headers/messages/checkdistanceenter.h"
#include "external/j/jamout_hitman3/scriptc/headers/messages/checkdistanceleave.h"
#include "external/j/jamout_hitman3/scriptc/headers/messages/checkinsideenter.h"
#include "external/j/jamout_hitman3/scriptc/headers/messages/checkinsideleave.h"
#include "external/j/jamout_hitman3/scriptc/headers/messages/doorclose.h"
#include "external/j/jamout_hitman3/scriptc/headers/messages/dooropen.h"
#include "external/j/jamout_hitman3/scriptc/headers/messages/gqcoffertask.h"
#include "external/j/jamout_hitman3/scriptc/headers/messages/hm3underfire.h"
#include "external/j/jamout_hitman3/scriptc/headers/messages/initiatefrisk.h"
#include "external/j/jamout_hitman3/scriptc/headers/messages/invalidclothdenymsg.h"
#include "external/j/jamout_hitman3/scriptc/headers/messages/lightbroken.h"
#include "external/j/jamout_hitman3/scriptc/headers/messages/m04_settargetphoto.h"
#include "external/j/jamout_hitman3/scriptc/headers/messages/securitycamera_activate.h"
#include "external/j/jamout_hitman3/scriptc/headers/messages/securitycamera_deactivate.h"
#include "external/j/jamout_hitman3/scriptc/headers/messages/securitycamera_objectNotvisible.h"
#include "external/j/jamout_hitman3/scriptc/headers/messages/securitycamera_objectvisible.h"
#include "external/j/jamout_hitman3/scriptc/headers/messages/securitycamera_objectvisibleupdate.h"
#include "external/j/jamout_hitman3/scriptc/headers/messages/togglelightswitchonenterroom.h"
#include "hitman3/characters/damage.h"
#include "hitman3/characters/hm3actor.h"
#include "engine/eventsbase/zshotactivate.h"
#include "openblood/crt.h"

static const SScriptMessageField s_aFields_accessdenied[] = {
    { SCRIPT_FIELD_REF, 0, offsetof(zmsg_accessdenied, rdenytarget) },
};

static const SScriptMessageField s_aFields_accessgranted[] = {
    { SCRIPT_FIELD_REF, 0, offsetof(zmsg_accessgranted, raccessgrantedtarget) },
    { SCRIPT_FIELD_BYTE, 4, offsetof(zmsg_accessgranted, bperfectcloth) },
};

static const SScriptMessageField s_aFields_audioevent[] = {
    { SCRIPT_FIELD_WORD, 0, offsetof(zmsg_audioevent, levent) },
    { SCRIPT_FIELD_REF, 4, offsetof(zmsg_audioevent, rowner) },
    { SCRIPT_FIELD_REF, 8, offsetof(zmsg_audioevent, remitter) },
    { SCRIPT_FIELD_V3, 12, offsetof(zmsg_audioevent, vposition) },
};

static const SScriptMessageField s_aFields_checkdistanceenter[] = {
    { SCRIPT_FIELD_REF, 0, offsetof(zmsg_checkdistanceenter, robject) },
};

static const SScriptMessageField s_aFields_checkdistanceleave[] = {
    { SCRIPT_FIELD_REF, 0, offsetof(zmsg_checkdistanceleave, robject) },
};

static const SScriptMessageField s_aFields_checkinsideenter[] = {
    { SCRIPT_FIELD_REF, 0, offsetof(zmsg_checkinsideenter, rsender) },
    { SCRIPT_FIELD_REF, 4, offsetof(zmsg_checkinsideenter, ractor) },
};

static const SScriptMessageField s_aFields_checkinsideleave[] = {
    { SCRIPT_FIELD_REF, 0, offsetof(zmsg_checkinsideleave, rsender) },
    { SCRIPT_FIELD_REF, 4, offsetof(zmsg_checkinsideleave, ractor) },
};

static const SScriptMessageField s_aFields_doorclose[] = {
    { SCRIPT_FIELD_REF, 0, offsetof(zmsg_doorclose, roperator) },
};

static const SScriptMessageField s_aFields_dooropen[] = {
    { SCRIPT_FIELD_REF, 0, offsetof(zmsg_dooropen, roperator) },
};

static const SScriptMessageField s_aFields_gqcoffertask[] = {
    { SCRIPT_FIELD_WORD, 0, offsetof(zmsg_gqcoffertask, task) + offsetof(sGQCTask, type) },
    { SCRIPT_FIELD_REF, 4, offsetof(zmsg_gqcoffertask, task) + offsetof(sGQCTask, rtarget) },
};

static const SScriptMessageField s_aFields_hm3underfire[] = {
    { SCRIPT_FIELD_BYTE, 0, offsetof(zmsg_hm3underfire, btotheleft) },
    { SCRIPT_FIELD_REF, 4, offsetof(zmsg_hm3underfire, rattacker) },
    { SCRIPT_FIELD_REF, 8, offsetof(zmsg_hm3underfire, rweapon) },
    { SCRIPT_FIELD_WORD, 12, offsetof(zmsg_hm3underfire, x) },
    { SCRIPT_FIELD_WORD, 16, offsetof(zmsg_hm3underfire, y) },
    { SCRIPT_FIELD_WORD, 20, offsetof(zmsg_hm3underfire, z) },
    { SCRIPT_FIELD_WORD, 24, offsetof(zmsg_hm3underfire, dx) },
    { SCRIPT_FIELD_WORD, 28, offsetof(zmsg_hm3underfire, dy) },
    { SCRIPT_FIELD_WORD, 32, offsetof(zmsg_hm3underfire, dz) },
};

static const SScriptMessageField s_aFields_initiatefrisk[] = {
    { SCRIPT_FIELD_REF, 0, offsetof(zmsg_initiatefrisk, rfrisktarget) },
};

static const SScriptMessageField s_aFields_invalidclothdenymsg[] = {
    { SCRIPT_FIELD_REF, 0, offsetof(zmsg_invalidclothdenymsg, rdenytarget) },
};

static const SScriptMessageField s_aFields_lightbroken[] = {
    { SCRIPT_FIELD_REF, 0, offsetof(zmsg_lightbroken, rswitch) },
};

static const SScriptMessageField s_aFields_m04_settargetphoto[] = {
    { SCRIPT_FIELD_REF, 0, offsetof(zmsg_m04_settargetphoto, rpicture) },
};

static const SScriptMessageField s_aFields_securitycamera_activate[] = {
    { SCRIPT_FIELD_REF, 0, offsetof(zmsg_securitycamera_activate, camera) },
};

static const SScriptMessageField s_aFields_securitycamera_deactivate[] = {
    { SCRIPT_FIELD_REF, 0, offsetof(zmsg_securitycamera_deactivate, camera) },
};

static const SScriptMessageField s_aFields_securitycamera_objectnotvisible[] = {
    { SCRIPT_FIELD_REF, 0, offsetof(zmsg_securitycamera_objectnotvisible, camera) },
    { SCRIPT_FIELD_REF, 4, offsetof(zmsg_securitycamera_objectnotvisible, object) },
    { SCRIPT_FIELD_WORD, 8, offsetof(zmsg_securitycamera_objectnotvisible, data) },
    { SCRIPT_FIELD_WORD, 12, offsetof(zmsg_securitycamera_objectnotvisible, extradata) },
};

static const SScriptMessageField s_aFields_securitycamera_objectvisible[] = {
    { SCRIPT_FIELD_REF, 0, offsetof(zmsg_securitycamera_objectvisible, camera) },
    { SCRIPT_FIELD_REF, 4, offsetof(zmsg_securitycamera_objectvisible, object) },
    { SCRIPT_FIELD_WORD, 8, offsetof(zmsg_securitycamera_objectvisible, data) },
    { SCRIPT_FIELD_WORD, 12, offsetof(zmsg_securitycamera_objectvisible, extradata) },
};

static const SScriptMessageField s_aFields_securitycamera_objectvisibleupdate[] = {
    { SCRIPT_FIELD_REF, 0, offsetof(zmsg_securitycamera_objectvisibleupdate, camera) },
    { SCRIPT_FIELD_REF, 4, offsetof(zmsg_securitycamera_objectvisibleupdate, object) },
    { SCRIPT_FIELD_WORD, 8, offsetof(zmsg_securitycamera_objectvisibleupdate, data) },
    { SCRIPT_FIELD_WORD, 12, offsetof(zmsg_securitycamera_objectvisibleupdate, extradata) },
};

static const SScriptMessageField s_aFields_togglelightswitchonenterroom[] = {
    { SCRIPT_FIELD_REF, 0, offsetof(zmsg_togglelightswitchonenterroom, rswitch) },
};

// MSG_ActorDamage (0x921): six floats, the damage and owner, the hit animation
// name, three ints, the weapon and the animation mode. A script's
// ScriptActorDamage is 0x40 bytes: its REFs are 4 bytes and the name pointer 8,
// so the fields after the name sit 4 bytes later than in the PS2 record. The
// engine's struct widens the REFs as well, so both offsets are spelled out.
static const SScriptMessageField s_aFields_actordamage[] = {
    { SCRIPT_FIELD_WORD, 0x00, offsetof(zmsg_actordamage, vhitlocationx) },
    { SCRIPT_FIELD_WORD, 0x04, offsetof(zmsg_actordamage, vhitlocationy) },
    { SCRIPT_FIELD_WORD, 0x08, offsetof(zmsg_actordamage, vhitlocationz) },
    { SCRIPT_FIELD_WORD, 0x0c, offsetof(zmsg_actordamage, vhitdirectionx) },
    { SCRIPT_FIELD_WORD, 0x10, offsetof(zmsg_actordamage, vhitdirectiony) },
    { SCRIPT_FIELD_WORD, 0x14, offsetof(zmsg_actordamage, vhitdirectionz) },
    { SCRIPT_FIELD_WORD, 0x18, offsetof(zmsg_actordamage, idamage) },
    { SCRIPT_FIELD_REF, 0x1c, offsetof(zmsg_actordamage, rowner) },
    { SCRIPT_FIELD_STRING, 0x20, offsetof(zmsg_actordamage, shitanim) },
    { SCRIPT_FIELD_WORD, 0x28, offsetof(zmsg_actordamage, ihitlink) },
    { SCRIPT_FIELD_WORD, 0x2c, offsetof(zmsg_actordamage, idamagetype) },
    { SCRIPT_FIELD_WORD, 0x30, offsetof(zmsg_actordamage, ibigforce) },
    { SCRIPT_FIELD_REF, 0x34, offsetof(zmsg_actordamage, rweapon) },
    { SCRIPT_FIELD_WORD, 0x38, offsetof(zmsg_actordamage, ianimmode) },
};

// ProjectileHit (0x10): the shot's COLI, the shot's own REF, the weapon, its
// owner and template, and the travel range. The COLI is a host object the
// script can only hand to a thunk, so it travels as a handle.
static const SScriptMessageField s_aFields_projectilehit[] = {
    { SCRIPT_FIELD_HANDLE, 0x00, offsetof(SHitInfo, pColi) },
    { SCRIPT_FIELD_REF, 0x04, offsetof(SHitInfo, rShot) },
    { SCRIPT_FIELD_REF, 0x08, offsetof(SHitInfo, rWeapon) },
    { SCRIPT_FIELD_REF, 0x0c, offsetof(SHitInfo, rWeaponOwner) },
    { SCRIPT_FIELD_REF, 0x10, offsetof(SHitInfo, rWeaponTemplate) },
    { SCRIPT_FIELD_WORD, 0x14, offsetof(SHitInfo, fRange) },
};

// SHM3ProjectilePenetrate's layout with its base as a member: the same layout
// (the base is plain data, so no ABI puts the derived fields in its padding),
// but standard-layout, so offsetof is defined on it.
struct SProjectilePenetrateLayout {
    SProjectilePenetrate Base;
    int32 nHitCount;
    ZItemWeapon *pWeapon;
};
typedef char check_projectilepenetrate_layout[sizeof(SProjectilePenetrateLayout) == sizeof(SHM3ProjectilePenetrate) ? 1 : -1];

// CanPenetrate (0x4b): the weapon template, the projectile, the answer, the
// hit count and the weapon. The three pointers travel as handles.
static const SScriptMessageField s_aFields_canpenetrate[] = {
    { SCRIPT_FIELD_HANDLE, 0x00, offsetof(SProjectilePenetrateLayout, Base) + offsetof(SProjectilePenetrate, pWeaponTemplate) },
    { SCRIPT_FIELD_HANDLE, 0x04, offsetof(SProjectilePenetrateLayout, Base) + offsetof(SProjectilePenetrate, pProjectile) },
    { SCRIPT_FIELD_BYTE, 0x08, offsetof(SProjectilePenetrateLayout, Base) + offsetof(SProjectilePenetrate, bPenetrate) },
    { SCRIPT_FIELD_WORD, 0x0c, offsetof(SProjectilePenetrateLayout, nHitCount) },
    { SCRIPT_FIELD_HANDLE, 0x10, offsetof(SProjectilePenetrateLayout, pWeapon) },
};

// Action_GetActionList (0x1a): the host passes the address of an ActionArray*
// and the receiver fills it. A script reads the array through host thunks, so
// the pointer value travels as a handle.
static const SScriptMessageField s_aFields_actiongetactionlist[] = {
    { SCRIPT_FIELD_HANDLE, 0x00, 0 },
};

// BiteAttack (0x11) sends the whole ZHM3Damage: the hit information, the COLI
// it points at, and the damage scalars. The COLI record itself is host layout
// and is left zeroed; the hit record's COLI pointer travels as a handle.
static const SScriptMessageField s_aFields_biteattack[] = {
    { SCRIPT_FIELD_HANDLE, 0x00, offsetof(ZHM3Damage, HitInfo) + offsetof(SHitInfo, pColi) },
    { SCRIPT_FIELD_REF, 0x04, offsetof(ZHM3Damage, HitInfo) + offsetof(SHitInfo, rShot) },
    { SCRIPT_FIELD_REF, 0x08, offsetof(ZHM3Damage, HitInfo) + offsetof(SHitInfo, rWeapon) },
    { SCRIPT_FIELD_REF, 0x0c, offsetof(ZHM3Damage, HitInfo) + offsetof(SHitInfo, rWeaponOwner) },
    { SCRIPT_FIELD_REF, 0x10, offsetof(ZHM3Damage, HitInfo) + offsetof(SHitInfo, rWeaponTemplate) },
    { SCRIPT_FIELD_WORD, 0x14, offsetof(ZHM3Damage, HitInfo) + offsetof(SHitInfo, fRange) },
    { SCRIPT_FIELD_WORD, 0x80, offsetof(ZHM3Damage, m_eDamageType) },
    { SCRIPT_FIELD_BYTE, 0x84, offsetof(ZHM3Damage, m_bBigForce) },
    { SCRIPT_FIELD_WORD, 0x88, offsetof(ZHM3Damage, m_fBaseDamage) },
    { SCRIPT_FIELD_WORD, 0x8c, offsetof(ZHM3Damage, m_BodyPart) },
};

// ActorHurt (0x92f), sent to the disarmed actor by
// ZHitmanActionCloseCombatDisarmTarget::Terminate and ZHM3ActorActions: a
// pointer to the name of its post-stun animation, which the script passes to
// Zlink__Getanim. Without a layout the script received the low half of the
// host pointer.
static const SScriptMessageField s_aFields_actorhurt[] = {
    { SCRIPT_FIELD_STRING, 0, 0 },
};

static const SScriptMessageField s_aFields_showhint[] = {
    { SCRIPT_FIELD_REF, 0, 0 },
};

static const SScriptMessageField s_aFields_showtutorial[] = {
    { SCRIPT_FIELD_REF, 0, 0 },
};

const SScriptMessageLayout g_aScriptMessageLayouts[] = {
    { "actordamage", 0x921, 0x40, sizeof(zmsg_actordamage), 14, s_aFields_actordamage },
    { "action_getactionlist", 0x1a, 0x04, sizeof(void *), 1, s_aFields_actiongetactionlist },
    { "biteattack", 0x11, 0x90, sizeof(ZHM3Damage), 10, s_aFields_biteattack },
    { "projectilehit", 0x10, 0x18, sizeof(SHitInfo), 6, s_aFields_projectilehit },
    { "canpenetrate", 0x4b, 0x14, sizeof(SHM3ProjectilePenetrate), 5, s_aFields_canpenetrate },
    { "accessdenied", 0x0, 4, sizeof(zmsg_accessdenied), 1, s_aFields_accessdenied },
    { "accessgranted", 0x0, 8, sizeof(zmsg_accessgranted), 2, s_aFields_accessgranted },
    { "audioevent", 0x804, 24, sizeof(zmsg_audioevent), 4, s_aFields_audioevent },
    { "checkdistanceenter", 0x0, 4, sizeof(zmsg_checkdistanceenter), 1, s_aFields_checkdistanceenter },
    { "checkdistanceleave", 0x0, 4, sizeof(zmsg_checkdistanceleave), 1, s_aFields_checkdistanceleave },
    { "checkinsideenter", 0x831, 8, sizeof(zmsg_checkinsideenter), 2, s_aFields_checkinsideenter },
    { "checkinsideleave", 0x832, 8, sizeof(zmsg_checkinsideleave), 2, s_aFields_checkinsideleave },
    { "doorclose", 0x0, 4, sizeof(zmsg_doorclose), 1, s_aFields_doorclose },
    { "dooropen", 0x0, 4, sizeof(zmsg_dooropen), 1, s_aFields_dooropen },
    { "gqcoffertask", 0x0, 8, sizeof(zmsg_gqcoffertask), 2, s_aFields_gqcoffertask },
    { "hm3underfire", 0x923, 36, sizeof(zmsg_hm3underfire), 9, s_aFields_hm3underfire },
    { "initiatefrisk", 0x0, 4, sizeof(zmsg_initiatefrisk), 1, s_aFields_initiatefrisk },
    { "invalidclothdenymsg", 0x0, 4, sizeof(zmsg_invalidclothdenymsg), 1, s_aFields_invalidclothdenymsg },
    { "lightbroken", 0x85b, 4, sizeof(zmsg_lightbroken), 1, s_aFields_lightbroken },
    { "m04_settargetphoto", 0x0, 4, sizeof(zmsg_m04_settargetphoto), 1, s_aFields_m04_settargetphoto },
    { "securitycamera_activate", 0x817, 4, sizeof(zmsg_securitycamera_activate), 1, s_aFields_securitycamera_activate },
    { "securitycamera_deactivate", 0x818, 4, sizeof(zmsg_securitycamera_deactivate), 1, s_aFields_securitycamera_deactivate },
    { "securitycamera_objectnotvisible", 0x815, 16, sizeof(zmsg_securitycamera_objectnotvisible), 4, s_aFields_securitycamera_objectnotvisible },
    { "securitycamera_objectvisible", 0x814, 16, sizeof(zmsg_securitycamera_objectvisible), 4, s_aFields_securitycamera_objectvisible },
    { "securitycamera_objectvisibleupdate", 0x816, 16, sizeof(zmsg_securitycamera_objectvisibleupdate), 4, s_aFields_securitycamera_objectvisibleupdate },
    { "togglelightswitchonenterroom", 0x858, 4, sizeof(zmsg_togglelightswitchonenterroom), 1, s_aFields_togglelightswitchonenterroom },
    { "actorhurt", 0x92f, sizeof(const char *), sizeof(const char *), 1, s_aFields_actorhurt },
    { "showhint", 0, 4, sizeof(REF) * 1, 1, s_aFields_showhint },
    { "showtutorial", 0, 4, sizeof(REF) * 1, 1, s_aFields_showtutorial },
};

const int g_lScriptMessageLayoutCount = sizeof(g_aScriptMessageLayouts) / sizeof(g_aScriptMessageLayouts[0]);
