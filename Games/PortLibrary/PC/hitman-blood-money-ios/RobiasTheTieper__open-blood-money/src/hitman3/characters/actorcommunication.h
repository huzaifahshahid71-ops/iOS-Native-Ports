#ifndef OPENBLOOD_INCLUDE_HITMAN3_CHARACTERS_ACTORCOMMUNICATION_H
#define OPENBLOOD_INCLUDE_HITMAN3_CHARACTERS_ACTORCOMMUNICATION_H

#include "openblood/engine_types.h"
#include "engine/geomsbase/cbaseevent.h"
#include "engine/geomsbase/zpropertyinfo.h"

class ISerializerStream;
class ZBoxPrimitive;
class ZGEOM;
class ZLIST;

struct sRadioOwner {
    REF rUser;
    char iChannel;
};

enum {
    MAX_RADIO_USERS = 100
};

struct ZActorCommunicationLayoutCheck;

class ZActorCommunication : public CBaseEvent<ZBoxPrimitive> {
    friend struct cProperties;
    friend struct ZActorCommunicationLayoutCheck;

public:
    ZActorCommunication();
    virtual ~ZActorCommunication();
    virtual void PostSave(ISerializerStream &stream);
    virtual bool PostLoad(ISerializerStream &stream);
    virtual const ZPropertyInfo &GetProperties() const;
    virtual void Init();
    virtual void Init2();
    virtual void CopyData(ZEventBase *pSource);
    static ZPropertyInfo Info;
    void RegisterRadioUser(REF rUser, int channel);
    bool IsReceiverDead(ZGEOM *pGeom);
    void CalculateDistances(REF rSender, int channel, float *senderPos, float *distArray);
    void SendRadioMessage(REF rSender, int channel, unsigned short msg, void *pData);
    void SendRadioMessageToClosestN(REF rSender, int channel, int n, unsigned short msg, void *pData);
    float SendRadioMessageToNeededForce(REF rSender, int channel, float force, unsigned short msg, void *pData);
    void SendRangedMessage(REF rSender, float range, unsigned short msg, void *pData);
    void SendGlobalEvent(REF rSender, unsigned short msg, void *pData);
    static void SendEventToActorsInBox(REF rBox, unsigned short msg, void *pData);
    static void SendEventToActorsInBox2(REF rBox, unsigned short msg, void *pData);

private:
    sRadioOwner m_aRadioUsers[MAX_RADIO_USERS]; // 0x30
    int m_iNrOfRadioUsers;    // 0x350
    ZLIST *m_pActorList;    // 0x354
};

typedef char check_zactorcommunication_size[(sizeof(void *) != 4 || (sizeof(ZActorCommunication) == 0x358)) ? 1 : -1];

#if defined(OPENBLOOD_TARGET_PS2)
struct ZActorCommunicationLayoutCheck {
    typedef char check_zactorcommunication_radiousers_offset[((unsigned int)&(((ZActorCommunication *)0)->m_aRadioUsers) == 0x30) ? 1 : -1];
    typedef char check_zactorcommunication_nrofradiousers_offset[((unsigned int)&(((ZActorCommunication *)0)->m_iNrOfRadioUsers) == 0x350) ? 1 : -1];
    typedef char check_zactorcommunication_actorlist_offset[((unsigned int)&(((ZActorCommunication *)0)->m_pActorList) == 0x354) ? 1 : -1];
};
#endif

#endif
