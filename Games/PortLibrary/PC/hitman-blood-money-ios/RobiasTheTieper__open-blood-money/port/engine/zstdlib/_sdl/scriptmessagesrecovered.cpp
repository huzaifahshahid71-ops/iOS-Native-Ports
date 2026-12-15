#include "engine/zstdlib/_sdl/scriptmessagessdl.h"
#include "hitman3/background/M02_PartyController.h"
#include "hitman3/background/itemwatch.h"
#include "hitman3/levelcontrol/levelcontrolm00.h"
#include "hitman3/background/lightswitch.h"
#include "hitman3/levelcontrol/levelcontrolm03.h"
#include "hitman3/levelcontrol/levelcontrolm05.h"
#include "hitman3/levelcontrol/levelcontrolm06.h"
#include "engine/zstdlib/zscriptc_messages.h"
#include "external/j/jamout_hitman3/scriptc/headers/messages/itemplaced.h"
#include "hitman3/background/doors.h"
#include "hitman3/background/firealarm.h"
#include "hitman3/characters/fightcontroller.h"
#include "openblood/crt.h"

// Layouts for the script messages whose host side holds a REF. A REF is
// pointer-sized on a 64-bit host and one word in the PS2 record, so without a
// layout both directions go wrong:
// - a host sender's record reaches the script raw, and every field after the
//   first REF is read four bytes early;
// - a script's record reaches a host receiver raw, and the receiver reads each
//   REF as eight bytes, the REF plus whatever the script's stack held after it.

typedef SItemWatchNotify zmsg_itemwatch;

typedef zmsg_m03_operastart zmsg_m03_startoperamusic;

// Messages whose whole payload is one REF.
static const SScriptMessageField s_aFields_ref[] = {
    { SCRIPT_FIELD_REF, 0, 0 },
};

static const SScriptMessageField s_aFields_itemwatch[] = {
    { SCRIPT_FIELD_REF, 0, offsetof(SItemWatchNotify, rWatcher) },
    { SCRIPT_FIELD_WORD, 4, offsetof(SItemWatchNotify, bPickedUp) },
};

static const SScriptMessageField s_aFields_fightcontroller_requestcoverfire[] = {
    { SCRIPT_FIELD_REF, 0, offsetof(zmsg_fightcontroller_requestcoverfire, rRequester) },
    { SCRIPT_FIELD_REF, 4, offsetof(zmsg_fightcontroller_requestcoverfire, rTarget) },
};

static const SScriptMessageField s_aFields_firealarm[] = {
    { SCRIPT_FIELD_BYTE, 0, offsetof(zmsg_firealarm, bstate) },
    { SCRIPT_FIELD_REF, 4, offsetof(zmsg_firealarm, rpanicarea) },
};

static const SScriptMessageField s_aFields_m00_itemwatch[] = {
    { SCRIPT_FIELD_REF, 0, offsetof(zmsg_m00_itemwatch, ritem) },
    { SCRIPT_FIELD_WORD, 4, offsetof(zmsg_m00_itemwatch, itype) },
};

static const SScriptMessageField s_aFields_itemplaced[] = {
    { SCRIPT_FIELD_REF, 0, offsetof(zmsg_itemplaced, ritem) },
    { SCRIPT_FIELD_REF, 4, offsetof(zmsg_itemplaced, rrig) },
};

static const SScriptMessageField s_aFields_m03_startoperamusic[] = {
    { SCRIPT_FIELD_BYTE, 0, offsetof(zmsg_m03_startoperamusic, bplayback) },
    { SCRIPT_FIELD_REF, 4, offsetof(zmsg_m03_startoperamusic, rsinger) },
    { SCRIPT_FIELD_REF, 8, offsetof(zmsg_m03_startoperamusic, rreceiver) },
};

static const SScriptMessageField s_aFields_m05_pourfluid[] = {
    { SCRIPT_FIELD_REF, 0, offsetof(zmsg_m05_pourfluid, rbottle) },
    { SCRIPT_FIELD_REF, 4, offsetof(zmsg_m05_pourfluid, robject) },
};

static const SScriptMessageField s_aFields_m06_playwalkiespeech[] = {
    { SCRIPT_FIELD_REF, 0, offsetof(zmsg_m06_playwalkiespeech, rcharacter) },
    { SCRIPT_FIELD_REF, 4, offsetof(zmsg_m06_playwalkiespeech, rcharacterwalkie) },
    { SCRIPT_FIELD_REF, 8, offsetof(zmsg_m06_playwalkiespeech, rwalkielist) },
    { SCRIPT_FIELD_STRING, 16, offsetof(zmsg_m06_playwalkiespeech, slocaleid) },
};

static const SScriptMessageField s_aFields_m06_raymondpos[] = {
    { SCRIPT_FIELD_WORD, 0, offsetof(zmsg_m06_raymondpos, lposenum) },
    { SCRIPT_FIELD_REF, 4, offsetof(zmsg_m06_raymondpos, rraymond) },
};

static const SScriptMessageField s_aFields_doorprotectopen[] = {
    { SCRIPT_FIELD_REF, 0, offsetof(zmsg_doorprotectopen, rBaseGeom) },
    { SCRIPT_FIELD_REF, 4, offsetof(zmsg_doorprotectopen, rOperator) },
};

static const SScriptMessageField s_aFields_evm02_partycontroller_init[] = {
    { SCRIPT_FIELD_BYTE, 0, offsetof(zmsg_evm02_partycontroller_init, bVip) },
    { SCRIPT_FIELD_REF, 4, offsetof(zmsg_evm02_partycontroller_init, rThis) },
};

static const SScriptMessageField s_aFields_evm02_walktoparty[] = {
    { SCRIPT_FIELD_REF, 0, offsetof(zmsg_evm02_walktoparty, rElevatorPier) },
    { SCRIPT_FIELD_REF, 4, offsetof(zmsg_evm02_walktoparty, rElevatorUpstairs) },
};

static const SScriptMessageField s_aFields_evm02_partydrink[] = {
    { SCRIPT_FIELD_BYTE, 0, offsetof(zmsg_evm02_partydrink, bOnPier) },
    { SCRIPT_FIELD_REF, 4, offsetof(zmsg_evm02_partydrink, rDrinkPos) },
    { SCRIPT_FIELD_LOOSE_REF, 8, offsetof(zmsg_evm02_partydrink, rGlass) },
    { SCRIPT_FIELD_LOOSE_REF, 12, offsetof(zmsg_evm02_partydrink, rBartender) },
};

static const SScriptMessageField s_aFields_evm02_party_talk[] = {
    { SCRIPT_FIELD_REF, 0, offsetof(zmsg_evm02_party_talk, rPartner) },
    { SCRIPT_FIELD_BYTE, 4, offsetof(zmsg_evm02_party_talk, bFemalePartner) },
};

#define LIGHTSWITCH_REF(field, offset) { SCRIPT_FIELD_REF, offset, offsetof(zmsg_levelctrl_lightswitchchanged, field) }
static const SScriptMessageField s_aFields_levelctrl_lightswitchchanged[] = {
    LIGHTSWITCH_REF(ractor1, 0x00),
    LIGHTSWITCH_REF(ractor2, 0x04),
    LIGHTSWITCH_REF(ractor3, 0x08),
    LIGHTSWITCH_REF(ractor4, 0x0c),
    LIGHTSWITCH_REF(ractor5, 0x10),
    LIGHTSWITCH_REF(ractor6, 0x14),
    LIGHTSWITCH_REF(ractor7, 0x18),
    LIGHTSWITCH_REF(ractor8, 0x1c),
    LIGHTSWITCH_REF(rswitch1, 0x20),
    LIGHTSWITCH_REF(rswitch2, 0x24),
    LIGHTSWITCH_REF(rswitch3, 0x28),
    LIGHTSWITCH_REF(rswitch4, 0x2c),
    LIGHTSWITCH_REF(rswitch5, 0x30),
    LIGHTSWITCH_REF(rswitch6, 0x34),
    LIGHTSWITCH_REF(rswitch7, 0x38),
    LIGHTSWITCH_REF(rswitch8, 0x3c),
    { SCRIPT_FIELD_WORD, 0x40, offsetof(zmsg_levelctrl_lightswitchchanged, istate) },
};
#undef LIGHTSWITCH_REF

#define REF_MESSAGE(name, msg) { name, msg, 4, sizeof(REF), 1, s_aFields_ref }
#define RECORD_MESSAGE(name, msg, guest_size) \
    { #name, msg, guest_size, sizeof(zmsg_##name), sizeof(s_aFields_##name) / sizeof(s_aFields_##name[0]), s_aFields_##name }

const SScriptMessageLayout g_aRecoveredScriptMessageLayouts[] = {
    REF_MESSAGE("cutsequence_startscene2", 0x80c),
    REF_MESSAGE("dinnerisserved", 0x810),
    REF_MESSAGE("removefromwaterbox", 0x811),
    REF_MESSAGE("hitmanchangeclothes", 0x81f),
    REF_MESSAGE("cutsequence_startscene", 0x820),
    REF_MESSAGE("characterkilled", 0x824),
    REF_MESSAGE("actorherocheckinsideenter", 0x839),
    REF_MESSAGE("friskaccessgranted", 0x847),
    REF_MESSAGE("subscribelightswitch", MSG_LightSwitchSubscribe),
    REF_MESSAGE("breakutilbox", 0x86b),
    REF_MESSAGE("utilboxrepaired", 0x86c),
    REF_MESSAGE("m00_cokeguardunconscious", 0x881),
    REF_MESSAGE("m00_cokeguardwakeup", 0x882),
    REF_MESSAGE("m00_sendacticaterecursive", 0x88b),
    REF_MESSAGE("m01_sendacticaterecursive", 0x892),
    REF_MESSAGE("m04_hitmanpickedupkeycard", 0x8a1),
    REF_MESSAGE("onformation", 0x8a4),
    REF_MESSAGE("m04_hitmanpickedupadmissionpaper", 0x8b2),
    REF_MESSAGE("m03_sendacticaterecursive", 0x8bc),
    REF_MESSAGE("m05_knockondoor", 0x8cf),
    REF_MESSAGE("m06_sendactivaterecursive", 0x8d2),
    REF_MESSAGE("m06_walkiespeechref", 0x8d5),
    REF_MESSAGE("m10_sendacticaterecursive", 0x8f5),
    REF_MESSAGE("m11_sendacticaterecursive", 0x8fb),
    REF_MESSAGE("m11_spittingperson", 0x8fc),
    REF_MESSAGE("evm11_startkaraoke", 0x8fd),
    REF_MESSAGE("m12_sendacticaterecursive", 0x911),
    REF_MESSAGE("m12_bombexploded", 0x912),
    REF_MESSAGE("hm3hitobject", 0x947),
    // A guard script asks a door to let it decide who may open it (doors.cpp
    // reads an SDoorProtect, one REF), and the party guests tell the party
    // controller they are done (M02_PartyController::Command reads a REF).
    REF_MESSAGE("doorprotect", 0x827),
    REF_MESSAGE("evm02_actionfinished", 0x9ac),
    RECORD_MESSAGE(itemwatch, MSG_ItemWatchNotify, 8),
    RECORD_MESSAGE(levelctrl_lightswitchchanged, 0x857, 68),
    RECORD_MESSAGE(firealarm, ZMSG_FireAlarm, 8),
    RECORD_MESSAGE(m00_itemwatch, 0x88c, 8),
    RECORD_MESSAGE(itemplaced, ZMSG_ItemPlaced, 8),
    RECORD_MESSAGE(m03_startoperamusic, 0x8b5, 12),
    RECORD_MESSAGE(m05_pourfluid, 0x8d0, 8),
    RECORD_MESSAGE(m06_playwalkiespeech, 0x8d4, 0x18),
    RECORD_MESSAGE(m06_raymondpos, 0x8d9, 8),
    RECORD_MESSAGE(fightcontroller_requestcoverfire, 0x94f, 8),
    RECORD_MESSAGE(doorprotectopen, 0x829, 8),
    RECORD_MESSAGE(evm02_partycontroller_init, 0x99f, 8),
    RECORD_MESSAGE(evm02_walktoparty, 0x9a0, 8),
    RECORD_MESSAGE(evm02_partydrink, 0x9a1, 16),
    RECORD_MESSAGE(evm02_party_talk, 0x9a6, 8),
};

#undef REF_MESSAGE
#undef RECORD_MESSAGE

const int g_lRecoveredScriptMessageLayoutCount =
    sizeof(g_aRecoveredScriptMessageLayouts) / sizeof(g_aRecoveredScriptMessageLayouts[0]);
