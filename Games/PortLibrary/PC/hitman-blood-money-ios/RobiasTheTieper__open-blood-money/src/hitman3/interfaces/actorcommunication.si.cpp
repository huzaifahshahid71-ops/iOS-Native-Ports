#include "hitman3/characters/actorcommunication.h"
#include "hitman3/levelcontrol/levelcontrolbase.h"
#include "engine/enginedata/eventbuffer.h"
#include "engine/globals/globals.h"
#include "engine/ScriptInterfaces/zscevent.h"

static inline ZActorCommunication *GetActorCommunication() {
    REF rActorCommunication = GetHM3GameData()->GetActorCommunication();
    return static_cast<ZActorCommunication *>(ZEventBuffer::Instance().ConvEventRefToPtr(rActorCommunication));
}

// 0x0040fc2c: Actorcommunication__Registerradiouser (104 bytes)
void Actorcommunication__Registerradiouser(REF rUser, int channel) {
    ZActorCommunication *pCommunication = GetActorCommunication();
    if (pCommunication)
        pCommunication->RegisterRadioUser(rUser, channel);
}

// 0x0040fc94: Actorcommunication__Sendradiomessage (100 bytes)
void Actorcommunication__Sendradiomessage(REF rSender, int channel, ZSC_EVENT r) {
    ZActorCommunication *pCommunication = GetActorCommunication();
    if (pCommunication)
        pCommunication->SendRadioMessage(rSender, channel, r.zmsg, r.pData);
}

// 0x0040fcf8: Actorcommunication__Sendradiomessagetoclosestn (116 bytes)
void Actorcommunication__Sendradiomessagetoclosestn(REF rSender, int channel, int n, ZSC_EVENT r) {
    ZActorCommunication *pCommunication = GetActorCommunication();
    if (pCommunication)
        pCommunication->SendRadioMessageToClosestN(rSender, channel, n, r.zmsg, r.pData);
}

// 0x0040fd6c: Actorcommunication__Sendradiomessagetoneedeforce (124 bytes)
void Actorcommunication__Sendradiomessagetoneedeforce(REF rSender, int channel, float force, ZSC_EVENT r) {
    ZActorCommunication *pCommunication = GetActorCommunication();
    if (pCommunication)
        pCommunication->SendRadioMessageToNeededForce(rSender, channel, force, r.zmsg, r.pData);
}

// 0x0040fde8: Actorcommunication__Sendrangedmessage (100 bytes)
void Actorcommunication__Sendrangedmessage(REF rSender, float range, ZSC_EVENT r) {
    ZActorCommunication *pCommunication = GetActorCommunication();
    if (pCommunication)
        pCommunication->SendRangedMessage(rSender, range, r.zmsg, r.pData);
}

// 0x0040fe4c: Actorcommunication__Sendglobalevent (84 bytes)
void Actorcommunication__Sendglobalevent(REF rSender, ZSC_EVENT r) {
    ZActorCommunication *pCommunication = GetActorCommunication();
    if (pCommunication)
        pCommunication->SendGlobalEvent(rSender, r.zmsg, r.pData);
}

// 0x0040fea0: Actorcommunication__Sendeventtoactorsinbox (88 bytes)
void Actorcommunication__Sendeventtoactorsinbox(REF rBox, ZSC_EVENT r) {
    if (GetActorCommunication() && rBox)
        ZActorCommunication::SendEventToActorsInBox(rBox, r.zmsg, r.pData);
}

// 0x0040fef8: Actorcommunication__Sendeventtoactorsinbox2 (88 bytes)
void Actorcommunication__Sendeventtoactorsinbox2(REF rBox, ZSC_EVENT r) {
    if (GetActorCommunication() && rBox)
        ZActorCommunication::SendEventToActorsInBox2(rBox, r.zmsg, r.pData);
}

