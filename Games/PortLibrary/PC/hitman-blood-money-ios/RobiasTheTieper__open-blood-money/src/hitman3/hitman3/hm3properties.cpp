#include "engine/system/debugbreak.h"
#include "openblood/refcast.h"
#include "engine/geomsbase/zgeom.h"
#include "hitman3/hitman3/hm3properties.h"
#include "hitman3/gui/ingamemap.h"
#include "hitman3/background/doors.h"
#include "engine/geomsextend/waterbox.h"
#include "engine/geomsbase/zparticleemitter.h"
#include "engine/geomsbase/zroom.h"
#include "engine/geomsbase/zlist.h"
#include "engine/geomsbase/zshape.h"
#include "hitman3/characters/hm3actor.h"
#include "engine/enginedata/enginedatabase.h"
#include "engine/zwindows/interface.h"
#include "hitman3/background/furniture.h"
#include "engine/geomsbase/zcamera.h"
#include "hitman3/camera/hm3camera.h"
#include "engine/zwindows/zbutton.h"
#include "hitman3/background/securityzone.h"
#include "engine/geomsbase/zrawdata.h"
#include "hitman3/background/elevator.h"
#include "engine/audio/sounddefowner.h"
#include "hitman3/characters/actorcommunication.h"
#include "engine/eventsbase/action.h"
#include "hitman3/characters/guardquartercontroller.h"
#include "engine/geomsextend/allocmany.h"
#include "hitman3/camera/hm3overlaycameraclass.h"
#include "engine/enginedata/zserializable.h"
#include "hitman3/camera/hm3cameracoli.h"
#include "hitman3/camera/hm3cameraspring.h"
#include "hitman3/camera/hm3cameraclass.h"
#include "hitman3/background/FormationController.h"
#include "hitman3/background/securitymonitor.h"
#include "hitman3/background/clothbundle.h"
#include "hitman3/background/M02_PartyController.h"
#include "engine/eventsbase/cutsequence.h"
#include "engine/eventsbase/audio/audio_set3dmusic.h"
#include "engine/eventsbase/cutsequence2.h"
#include "engine/eventsbase/eventsbase.h"
#include "engine/eventsbase/stdrouts.h"
#include "engine/eventsbase/zshotactivate.h"
#include "engine/fysix/shatter.h"
#include "engine/geomsbase/zboneparticle.h"
#include "engine/geomsbase/zbound.h"
#include "engine/geomsbase/zgroup.h"
#include "engine/geomsbase/zinstance.h"
#include "engine/geomsbase/zlight.h"
#include "engine/geomsbase/zparticle.h"
#include "engine/geomsbase/zpathgroup.h"
#include "engine/geomsbase/zpicobj.h"
#include "engine/geomsbase/ztrianglelist.h"
#include "engine/geomsextend/scatterobj.h"
#include "engine/geomsextend/shadowmesh.h"
#include "engine/geomsextend/skipsavegroup.h"
#include "engine/geomsextend/zactionarbiter.h"
#include "engine/geomsextend/zctrliklnkobj.h"
#include "engine/geomsextend/zlnkobj.h"
#include "engine/geomsextend/zmovement.h"
#include "engine/shared/vehicles/zboat.h"
#include "engine/shared/vehicles/zdriving.h"
#include "engine/shared/vehicles/zsailing.h"
#include "engine/shared/vehicles/zvehicle.h"
#include "engine/zwindows/editcontrol.h"
#include "engine/zwindows/wingfx.h"
#include "engine/zwindows/xmlinterface/system/addresourcesfrontend.h"
#include "engine/zwindows/zcontrol.h"
#include "engine/zwindows/zextcharobj.h"
#include "engine/zwindows/zpanel.h"
#include "engine/zwindows/zscrollarea.h"
#include "hitman3/background/Cigs.h"
#include "hitman3/background/hm3lights.h"
#include "hitman3/background/humanflow.h"
#include "hitman3/background/wantedposter.h"
#include "hitman3/background/zelevatorbound.h"
#include "hitman3/characters/hm3items.h"
#include "hitman3/characters/hm3weapons.h"
#include "hitman3/characters/hm3weaponupgradecontrol.h"
#include "hitman3/characters/zhitman3movement.h"
#include "hitman3/gui/gfxhandler_hitman3.h"
#include "hitman3/gui/gui.h"
#include "hitman3/gui/infodisplay.h"
#include "hitman3/levelcontrol/levelcontrolbase.h"
#include "engine/geomsextend/ziklnkobj.h"
#include "openblood/crt.h"
#include "hitman3/background/bodycontainer.h"
#include "engine/eventsbase/checkinside.h"
#include "hitman3/background/FireWork.h"
#include "hitman3/background/keycardreader.h"
#include "hitman3/gui/mainmenu.h"
#include "hitman3/background/metaldetector.h"
#include "engine/fysix/rigidbody.h"
#include "engine/eventsbase/teleportlist.h"
#include "engine/geomsbase/z2dobj.h"
#include "hitman3/gui/ingamemenus.h"
#include "hitman3/background/actiontoggle.h"
#include "engine/eventsbase/zanimsequence.h"
#include "engine/eventsbase/audio/audio_playsound.h"
#include "engine/geomsbase/zprojectmarks.h"
#include "hitman3/background/zbloodtrail.h"
#include "hitman3/background/bodybagbox.h"
#include "hitman3/background/checkdistance.h"
#include "hitman3/background/checkinsideroom.h"
#include "engine/fysix/cloth.h"
#include "hitman3/background/collisiondamage.h"
#include "engine/geomsbase/zcubegrid.h"
#include "engine/geomsbase/zdummy.h"
#include "engine/geomsbase/zdummyarrow.h"
#include "engine/geomsbase/zdummycylinder.h"
#include "engine/geomsbase/zenvironment.h"
#include "engine/geomsbase/envsampler.h"
#include "hitman3/characters/fightcontroller.h"
#include "engine/eventsbase/zgeomparticle.h"
#include "engine/eventsbase/zgeomspawn.h"
#include "hitman3/characters/hitmananim.h"
#include "hitman3/characters/hm3boid.h"
#include "hitman3/background/combineitems.h"
#include "hitman3/background/hm3coverlist.h"
#include "hitman3/gui/menu/system/hm3openmenu.h"
#include "hitman3/background/interestpoint.h"
#include "hitman3/background/itemwatch.h"
#include "engine/zwindows/kerningfont.h"
#include "hitman3/background/lightflicker.h"
#include "engine/geomsextend/zlightoverlay.h"
#include "hitman3/background/lightswitch.h"
#include "engine/eventsbase/zmatposanim.h"
#include "hitman3/background/mirrorintact.h"
#include "engine/eventsbase/moveto.h"
#include "hitman3/background/objectmover.h"
#include "engine/zwindows/xmlinterface/system/openmenu.h"
#include "engine/eventsbase/zparamanim.h"
#include "engine/geomsbase/zparticlebox.h"
#include "hitman3/characters/pathfollower.h"
#include "engine/fysix/physicseffect.h"
#include "engine/fysix/physicslinkage.h"
#include "hitman3/background/placebomb.h"
#include "hitman3/background/placeitemtopos.h"
#include "engine/fysix/plant.h"
#include "engine/eventsbase/zprojectile.h"
#include "engine/eventsbase/relaymessage.h"
#include "engine/eventsbase/scriptc.h"
#include "hitman3/background/securitycamera.h"
#include "engine/eventsbase/selectnotify.h"
#include "engine/geomsbase/shadowmeshobj.h"
#include "engine/zwindows/zsimplehtml.h"
#include "engine/zwindows/zslider.h"
#include "engine/eventsbase/audio/soundlimiter.h"
#include "engine/eventsbase/movingsound.h"
#include "engine/eventsbase/soundnotify.h"
#include "engine/eventsbase/repositionsound.h"
#include "engine/eventsbase/audio/soundspline.h"
#include "hitman3/gui/spritecreator.h"
#include "engine/geomsextend/bonesclass.h"
#include "hitman3/gui/statisticsscreen.h"
#include "hitman3/background/triggerline.h"
#include "engine/zwindows/zttfont.h"
#include "hitman3/background/usepoint.h"
#include "hitman3/background/vcr.h"
#include "engine/eventsbase/zvertanim.h"
#include "engine/rendervideo/video.h"
#include "hitman3/background/wheelchairlock.h"
#include "engine/zwindows/xmlinterface/system/xmlguisystem.h"
#include "hitman3/background/zonecontrol.h"
#include "engine/eventsbase/audio/sourcegroup.h"
#include "engine/geomsbase/zprimitive.h"
#include "hitman3/levelcontrol/levelcontrolm12.h"
#include "hitman3/characters/zhitman3.h"
#include "hitman3/background/hm3hmas.h"
#include "engine/zwindows/zwinpic.h"
#include "hitman3/characters/hm3actorproperties.h"
#include "engine/eventsbase/audio/audio_attachtogeom.h"
#include "hitman3/characters/hm3weaponupgrade.h"
#include "hitman3/levelcontrol/levelcontrolm10.h"
#include "engine/geomsbase/ZPathfinderDoorMarker.h"
#include "engine/geomsbase/zsndobj.h"
#include "hitman3/background/actorherocheckinside.h"
#include "engine/eventsbase/ztextureanim.h"
#include "engine/geomsextend/zplayer.h"
#include "hitman3/background/FriskBox.h"
#include "hitman3/background/M02_JacuzziShooter.h"
#include "hitman3/levelcontrol/levelcontrolm03.h"
#include "hitman3/background/inventory.h"
#include "hitman3/characters/hm3accessory.h"
#include "engine/geomsbase/zstdobj.h"
#include "hitman3/levelcontrol/levelcontrolm04.h"
#include "hitman3/gui/newspapermissingcable.h"
#include "engine/geomsextend/zitem.h"
#include "hitman3/camera/hm3dialogcam.h"
#include "hitman3/background/knifethrower.h"
#include "engine/geomsextend/zlnkwhands.h"
#include "hitman3/levelcontrol/levelcontrolm01.h"
#include "hitman3/levelcontrol/levelcontrolm00.h"
#include "engine/eventsbase/postfilter.h"
#include "hitman3/gui/newspapermissingcontroller.h"
#include "engine/fysix/physicsbasedanimated.h"
#include "engine/shared/vehicles/zcar.h"
#include "engine/eventsbase/zattachgeomtobone.h"
#include "hitman3/levelcontrol/levelcontrolm11.h"
#include "engine/geomsextend/zactor.h"
#include "hitman3/levelcontrol/levelcontrolm05.h"
#include "hitman3/levelcontrol/levelcontrolhideout.h"
#include "hitman3/camera/hm3camerabullet.h"
#include "hitman3/characters/zhitman3movementcontrol.h"
#include "hitman3/background/eventcameraatgeom.h"
#include "hitman3/background/clothtracker.h"
#include "engine/geomsbase/ztreegroup.h"
#include "hitman3/background/hitmanguide.h"
#include "hitman3/characters/hm3dialogcontrol.h"
#include "hitman3/camera/hm3cameraconsole.h"
#include "engine/eventsbase/audio/audio_definitions.h"
#include "hitman3/levelcontrol/levelcontrolm08.h"
#include "hitman3/levelcontrol/levelcontrolm09.h"
#include "engine/geomsbase/zloader_sequence_setup.h"
#include "hitman3/background/firealarm.h"
#include "hitman3/background/explosioncontroller.h"
#include "hitman3/levelcontrol/levelcontrolm07.h"
#include "engine/zwindows/zlineobj.h"
#include "engine/camera/zbasecamera.h"
#include "hitman3/levelcontrol/levelcontrolm13.h"
#include "hitman3/levelcontrol/levelcontrolm06.h"
#include "hitman3/background/affectedbylightswitch.h"
#include "hitman3/camera/hm3camerascope.h"
#include "hitman3/levelcontrol/levelcontrolm02.h"
#include "engine/geomsbase/baseevent.h"
#include "hitman3/background/checkinsidemulti.h"
#include "hitman3/background/m13poscontroller.h"
#include "hitman3/camera/hm3camerabinocular.h"
#include "hitman3/camera/hm3cameraobservation.h"
#include "engine/zwindows/winsys.h"
#include "hitman3/camera/hm3camera1stperson.h"
#include "hitman3/gui/osd.h"
#include "hitman3/camera/hm3camerabase.h"
#include "hitman3/camera/hm3camerapositional.h"
#include "hitman3/camera/hm3cameraeventcameraclass.h"
#include "engine/zwindows/zwindow.h"
#include "engine/eventsbase/audio/soundsplinefollow.h"
#include "engine/eventsbase/checkvisible.h"
#include "engine/geomsextend/editorspline.h"
#include "engine/eventsbase/discomove.h"
#include "engine/eventsbase/audio/soundvolumetricsource.h"
#include "engine/eventsbase/audio/soundvolumetricrandom.h"
#include "hitman3/hitman3/cproperties.h"

template <> void ISerializerStream::Exchange<ZBitfield<WEAPONOPERATION> >(const char *name, ZBitfield<WEAPONOPERATION> &data);
template <> void ISerializerStream::Exchange<ZBitfield<EAnimMode> >(const char *name, ZBitfield<EAnimMode> &data);
template <> void ISerializerStream::Exchange<ZBitfield<ITEMSTATE> >(const char *name, ZBitfield<ITEMSTATE> &data);
template <> void ISerializerStream::Exchange<ZBitfield<ESecurityZone> >(const char *name, ZBitfield<ESecurityZone> &data);

template <class T>
ZEnumInfo &GetEnumInfo();

template <>
void ISerializerStream::Exchange<ZHM3CameraColi>(ZToken token, ZHM3CameraColi &data);
template <>
void ISerializerStream::Exchange<ZHM3CameraColi>(const char *name, ZHM3CameraColi &data);
template <>
void ISerializerStream::Exchange<ZHM3CameraSpring>(ZToken token, ZHM3CameraSpring &data);
template <>
void ISerializerStream::Exchange<ZHM3CameraSpring>(const char *name, ZHM3CameraSpring &data);
template <>
void ISerializerStream::Exchange<CRequestElevatorManager>(ZToken token, CRequestElevatorManager &data);
template <>
void ISerializerStream::Exchange<CRequestElevatorManager>(const char *name, CRequestElevatorManager &data);

class ZEnumInfo;
template <class T> ZEnumInfo &GetEnumInfo();

namespace RTP {

void LoadSerializable(ZSerializableBase &serializable, const ZPropertyInfo &properties, ISerializerStream &stream);
void SaveSerializable(ZSerializableBase &serializable, const ZPropertyInfo &properties, ISerializerStream &stream);

template <>
struct Exchanger<ZSDOwner> {
    static void Load(ISerializerStream &stream, const char *name, ZSDOwner &owner) {
        stream.Exchange(name, owner.m_iSoundDefinitionIndex);
    }
    static void Save(ISerializerStream &stream, const char *name, ZSDOwner &owner) {
        stream.Exchange(name, owner.m_iSoundDefinitionIndex);
    }
};

template <>
struct Exchanger<ZGEOMREF> {
    static void Load(ISerializerStream &stream, const char *name, REF &ref);
};

template <class T>
void ZDataProperty<T>::Load(ZDataProperty<T> &self, ISerializerStream &stream, ZSerializableBase &object) {
    stream.Exchange(self.m_Node.m_Name, object.*self.m_Offset);
}

template <class T>
void ZDataProperty<T>::Save(ZDataProperty<T> &self, ISerializerStream &stream, ZSerializableBase &object) {
    stream.Exchange(self.m_Node.m_Name, object.*self.m_Offset);
}

template <class T>
void ZVirtualProperty<T>::Load(ZVirtualProperty<T> &self, ISerializerStream &stream, ZSerializableBase &object) {
    const char *name = self.m_Node.m_Name;
    T value;
    stream.Exchange(name, value);
    (object.*self.m_Set)(value);
}

template <class T>
void ZVirtualProperty<T>::Save(ZVirtualProperty<T> &self, ISerializerStream &stream, ZSerializableBase &object) {
    T value;
    (object.*self.m_Get)(value);
    stream.Exchange(self.m_Node.m_Name, value);
}

template <class T>
void ZDataProperty<T *>::Save(ZDataProperty<T *> &self, ISerializerStream &stream, ZSerializableBase &object) {
    const char *name = self.m_Node.m_Name;
    T *target = object.*self.m_Offset;
    REF ref;
    if (target) {
        ref = target->GetRef();
    } else {
        ref = 0;
    }
    stream.Exchange(name, ref);
}

template <class T>
void ZDataProperty<T *>::Load(ZDataProperty<T *> &self, ISerializerStream &stream, ZSerializableBase &object) {
    const char *name = self.m_Node.m_Name;
    T **target = &(object.*self.m_Offset);
    REF ref;
    bool bSavedGame = stream.IsSavedGame();
    if (bSavedGame) {
        stream.Exchange(name, ref);
    } else {
        const char *path;
        stream.Exchange(name, path);
        ref = g_pEngineData->GetREFByName(path);
    }
    *target = static_cast<T *>(ZGEOM::RefToPtr(ref));
}

template <class T, int N>
void ZVirtualProperty<T[N]>::Load(ZVirtualProperty<T[N]> &self, ISerializerStream &stream, ZSerializableBase &object) {
    T value[N];
    const char *name = self.m_Node.m_Name;
    stream.BeginArray(stream.GetToken(name), N);
    for (uint32 i = 0; i < N; i++) {
        stream.Exchange(name, value[i]);
    }
    stream.EndArray();
    (object.*self.m_Set)(value);
}

template <class T, int N>
void ZVirtualProperty<T[N]>::Save(ZVirtualProperty<T[N]> &self, ISerializerStream &stream, ZSerializableBase &object) {
    T value[N];
    (object.*self.m_Get)(value);
    const char *name = self.m_Node.m_Name;
    stream.BeginArray(stream.GetToken(name), N);
    for (uint32 i = 0; i < N; i++) {
        stream.Exchange(name, value[i]);
    }
    stream.EndArray();
}

template <class T, int N>
void ZDataProperty<T *[N]>::Save(ZDataProperty<T *[N]> &self, ISerializerStream &stream, ZSerializableBase &object) {
    const char *name = self.m_Node.m_Name;
    T **targets = object.*self.m_Offset;
    stream.BeginArray(stream.GetToken(name), N);
    for (uint32 i = 0; i < N; i++) {
        REF ref;
        if (targets[i]) {
            ref = targets[i]->GetRef();
        } else {
            ref = 0;
        }
        stream.Exchange(name, ref);
    }
    stream.EndArray();
}

template <class T, int N>
void ZDataProperty<T *[N]>::Load(ZDataProperty<T *[N]> &self, ISerializerStream &stream, ZSerializableBase &object) {
    const char *name = self.m_Node.m_Name;
    T **targets = object.*self.m_Offset;
    stream.BeginArray(stream.GetToken(name), N);
    for (uint32 i = 0; i < N; i++) {
        REF ref;
        bool bSavedGame = stream.IsSavedGame();
        if (bSavedGame) {
            stream.Exchange(name, ref);
        } else {
            Exchanger<ZGEOMREF>::Load(stream, name, ref);
        }
        targets[i] = static_cast<T *>(ZGEOM::RefToPtr(ref));
    }
    stream.EndArray();
}

template <class T>
void ZVirtualEnumProperty<T>::Load(ZVirtualEnumProperty<T> &self, ISerializerStream &stream, ZSerializableBase &object) {
    const char *name = self.m_Node.m_Name;
    const ZEnumInfo &enumInfo = *self.m_EnumInfo;
    T value;
    stream.ExchangeEnum(stream.GetToken(name), &value, 1, enumInfo);
    (object.*self.m_Set)(value);
}

template <class T>
void ZVirtualEnumProperty<T>::Save(ZVirtualEnumProperty<T> &self, ISerializerStream &stream, ZSerializableBase &object) {
    T value;
    (object.*self.m_Get)(value);
    const ZEnumInfo &enumInfo = *self.m_EnumInfo;
    stream.ExchangeEnum(stream.GetToken(self.m_Node.m_Name), &value, 1, enumInfo);
}

template <int N, class T>
void Exchanger<ZStackArray<N, T> >::Load(ISerializerStream &stream, const char *, ZStackArray<N, T> &data) {
    uint32 size;
    stream.ExchangeContainer(ZToken::Void, size);
    data.m_lNrEntries = size;
    for (uint32 i = 0; i < size; i++) {
        stream.Exchange(static_cast<const char *>(0), data.m_Array[i]);
    }
}

template <int N, class T>
void Exchanger<ZStackArray<N, T> >::Save(ISerializerStream &stream, const char *, ZStackArray<N, T> &data) {
    ZToken token = ZToken::Void;
    uint32 size = data.m_lNrEntries;
    stream.ExchangeContainer(token, size);
    for (uint32 i = 0; i < size; i++) {
        stream.Exchange(static_cast<const char *>(0), data.m_Array[i]);
    }
}

template <class T, int N, int M>
void ZDataProperty<T[N][M]>::Load(ZDataProperty<T[N][M]> &self, ISerializerStream &stream, ZSerializableBase &object) {
    const char *name = self.m_Node.m_Name;
    T *elements = (object.*self.m_Offset)[0];
    stream.BeginArray(stream.GetToken(name), N * M);
    for (uint32 i = 0; i < N * M; i++) {
        stream.Exchange(name, elements[i]);
    }
    stream.EndArray();
}

template <class T, int N, int M>
void ZDataProperty<T[N][M]>::Save(ZDataProperty<T[N][M]> &self, ISerializerStream &stream, ZSerializableBase &object) {
    const char *name = self.m_Node.m_Name;
    T *elements = (object.*self.m_Offset)[0];
    stream.BeginArray(stream.GetToken(name), N * M);
    for (uint32 i = 0; i < N * M; i++) {
        stream.Exchange(name, elements[i]);
    }
    stream.EndArray();
}

template <class T, int N>
void ZDataProperty<T[N]>::Load(ZDataProperty<T[N]> &self, ISerializerStream &stream, ZSerializableBase &object) {
    const char *name = self.m_Node.m_Name;
    T *elements = object.*self.m_Offset;
    stream.BeginArray(stream.GetToken(name), N);
    for (uint32 i = 0; i < N; i++) {
        stream.Exchange(name, elements[i]);
    }
    stream.EndArray();
}

template <class T, int N>
void ZDataProperty<T[N]>::Save(ZDataProperty<T[N]> &self, ISerializerStream &stream, ZSerializableBase &object) {
    const char *name = self.m_Node.m_Name;
    T *elements = object.*self.m_Offset;
    stream.BeginArray(stream.GetToken(name), N);
    for (uint32 i = 0; i < N; i++) {
        stream.Exchange(name, elements[i]);
    }
    stream.EndArray();
}

}

template <>
void RTP::Exchanger<ZBaseGeom *>::Load(ISerializerStream &, const char *, ZBaseGeom *&);
template <>
void RTP::Exchanger<ZBaseGeom *>::Save(ISerializerStream &, const char *, ZBaseGeom *&);
template <>
void RTP::Exchanger<ZStackArray<20, unsigned int> >::Save(ISerializerStream &, const char *, ZStackArray<20, unsigned int> &);
template <>
void RTP::Exchanger<ZStackArray<5, float> >::Save(ISerializerStream &, const char *, ZStackArray<5, float> &);
template <>
void RTP::Exchanger<ZStackArray<10, sConfiscatedSuitcase> >::Save(ISerializerStream &, const char *, ZStackArray<10, sConfiscatedSuitcase> &);
template <>
void RTP::Exchanger<ZStackArray<10, sConfiscatedSuitcase> >::Load(ISerializerStream &, const char *, ZStackArray<10, sConfiscatedSuitcase> &);
template <>
void RTP::Exchanger<ZStackArray<64, sElevCell> >::Save(ISerializerStream &, const char *, ZStackArray<64, sElevCell> &);
template <>
void RTP::Exchanger<ZStackArray<64, sElevCell> >::Load(ISerializerStream &, const char *, ZStackArray<64, sElevCell> &);
template <>
void RTP::Exchanger<ZStackArray<3, ZHM3ItemBomb *> >::Save(ISerializerStream &, const char *, ZStackArray<3, ZHM3ItemBomb *> &);
template <>
void RTP::Exchanger<ZStackArray<3, ZHM3ItemBomb *> >::Load(ISerializerStream &, const char *, ZStackArray<3, ZHM3ItemBomb *> &);
template <>
void RTP::Exchanger<ZStackArray<10, sFollower> >::Save(ISerializerStream &, const char *, ZStackArray<10, sFollower> &);
template <>
void RTP::Exchanger<ZStackArray<10, sFollower> >::Load(ISerializerStream &, const char *, ZStackArray<10, sFollower> &);
template <>
void RTP::Exchanger<ZStackArray<10, SDualWeapons> >::Save(ISerializerStream &, const char *, ZStackArray<10, SDualWeapons> &);
template <>
void RTP::Exchanger<ZStackArray<10, SDualWeapons> >::Load(ISerializerStream &, const char *, ZStackArray<10, SDualWeapons> &);
template <>
void RTP::Exchanger<ZStackArray<50, sRequest> >::Save(ISerializerStream &, const char *, ZStackArray<50, sRequest> &);
template <>
void RTP::Exchanger<ZStackArray<50, sRequest> >::Load(ISerializerStream &, const char *, ZStackArray<50, sRequest> &);
template <>
void RTP::Exchanger<ZSimpleArray<ZCutSequenceListSequence> >::Load(ISerializerStream &, const char *, ZSimpleArray<ZCutSequenceListSequence> &);
template <>
void RTP::Exchanger<ZSimpleArray<ZCutSequenceListSequence> >::Save(ISerializerStream &, const char *, ZSimpleArray<ZCutSequenceListSequence> &);
template <>
void RTP::Exchanger<ZArray<SPartyEntity> >::Load(ISerializerStream &, const char *, ZArray<SPartyEntity> &);
template <>
void RTP::Exchanger<ZArray<SPartyEntity> >::Save(ISerializerStream &, const char *, ZArray<SPartyEntity> &);
template <>
void RTP::Exchanger<ZArray<SPartyWaypoint> >::Load(ISerializerStream &, const char *, ZArray<SPartyWaypoint> &);
template <>
void RTP::Exchanger<ZArray<SPartyWaypoint> >::Save(ISerializerStream &, const char *, ZArray<SPartyWaypoint> &);
template <>
void RTP::Exchanger<REFTAB>::Load(ISerializerStream &, const char *, REFTAB &);
template <>
void RTP::Exchanger<REFTAB>::Save(ISerializerStream &, const char *, REFTAB &);
template <>
void RTP::Exchanger<REFTAB *>::Load(ISerializerStream &, const char *, REFTAB *&);
template <>
void RTP::Exchanger<REFTAB *>::Save(ISerializerStream &, const char *, REFTAB *&);

// 0x003db1ac: GetEnumInfo<ITEMSTATE> (12 bytes)
template <>
ZEnumInfo &GetEnumInfo<ITEMSTATE>() {
    return cProperties::NamespaceItem_1597;
}

// 0x003db1b8: GetEnumInfo<WEAPONOPERATION> (12 bytes)
template <>
ZEnumInfo &GetEnumInfo<WEAPONOPERATION>() {
    return cProperties::NamespaceItem_1616;
}

// 0x003db1c4: GetEnumInfo<ESecurityZone> (12 bytes)
template <>
ZEnumInfo &GetEnumInfo<ESecurityZone>() {
    return cProperties::NamespaceItem_2042;
}

// 0x003db1d0: GetEnumInfo<EAnimMode> (12 bytes)
template <>
ZEnumInfo &GetEnumInfo<EAnimMode>() {
    return cProperties::NamespaceItem_2949;
}

// 0x0046c288: RTP::ZDataProperty<ZGEOMREF>::Load (128 bytes)
template <>
void RTP::ZDataProperty<ZGEOMREF>::Load(ZDataProperty<ZGEOMREF> &self, ISerializerStream &stream, ZSerializableBase &object) {
    const char *name = self.m_Node.m_Name;
    REF *target = &(object.*self.m_Offset);
    bool bSavedGame = stream.IsSavedGame();
    if (bSavedGame) {
        stream.Exchange(name, *target);
    } else {
        const char *path;
        stream.Exchange(name, path);
        *target = g_pEngineData->GetREFByName(path);
    }
}

// 0x0046c308: RTP::ZDataProperty<ZGEOMREF>::Save (84 bytes)
template <>
void RTP::ZDataProperty<ZGEOMREF>::Save(ZDataProperty<ZGEOMREF> &self, ISerializerStream &stream, ZSerializableBase &object) {
    const char *name = self.m_Node.m_Name;
    REF *target = &(object.*self.m_Offset);
    bool bSavedGame = stream.IsSavedGame();
    if (bSavedGame) {
        stream.Exchange(name, *target);
    } else {
        ZDebugBreak();
    }
}

// 0x0046c35c: RTP::ZVirtualProperty<ZGEOMREF>::Load (200 bytes)
void RTP::ZVirtualProperty<ZGEOMREF>::Load(ZVirtualProperty<ZGEOMREF> &self, ISerializerStream &stream, ZSerializableBase &object) {
    const char *name = self.m_Node.m_Name;
    REF ref;
    bool bSavedGame = stream.IsSavedGame();
    if (bSavedGame) {
        stream.Exchange(name, ref);
    } else {
        const char *path;
        stream.Exchange(name, path);
        ref = g_pEngineData->GetREFByName(path);
    }
    (object.*self.m_Set)(ref);
}

// 0x0046c424: RTP::ZVirtualProperty<ZGEOMREF>::Save (176 bytes)
void RTP::ZVirtualProperty<ZGEOMREF>::Save(ZVirtualProperty<ZGEOMREF> &self, ISerializerStream &stream, ZSerializableBase &object) {
    REF ref;
    (object.*self.m_Get)(ref);
    const char *name = self.m_Node.m_Name;
    bool bSavedGame = stream.IsSavedGame();
    if (bSavedGame) {
        stream.Exchange(name, ref);
    } else {
        ZDebugBreak();
    }
}

// 0x0046c4d4: RTP::ZDataProperty<Animation::Header*>::Load (140 bytes)
template <>
void RTP::ZDataProperty<Animation::Header *>::Load(ZDataProperty<Animation::Header *> &self, ISerializerStream &stream, ZSerializableBase &object) {
    const char *name = self.m_Node.m_Name;
    Animation::Header **target = &(object.*self.m_Offset);
    REF ref;
    bool bSavedGame = stream.IsSavedGame();
    if (bSavedGame) {
        stream.Exchange(name, ref);
    } else {
        const char *path;
        stream.Exchange(name, path);
        ref = g_pEngineData->GetREFByName(path);
    }
    *target = Animation::Header::RefToPtr(ref);
}

// 0x0046c560: RTP::ZDataProperty<Animation::Header*>::Save (100 bytes)
template void RTP::ZDataProperty<Animation::Header *>::Save(ZDataProperty<Animation::Header *> &, ISerializerStream &, ZSerializableBase &);

// 0x0046c5c4: RTP::ZDataProperty<int [21]>::Load (172 bytes)
template void RTP::ZDataProperty<int[21]>::Load(ZDataProperty<int[21]> &, ISerializerStream &, ZSerializableBase &);

// 0x0046c670: RTP::ZDataProperty<int [21]>::Save (172 bytes)
template void RTP::ZDataProperty<int[21]>::Save(ZDataProperty<int[21]> &, ISerializerStream &, ZSerializableBase &);

// 0x0046c71c: RTP::ZDataProperty<TIMETYPE>::Load (40 bytes)
template <>
void RTP::ZDataProperty<TIMETYPE>::Load(ZDataProperty<TIMETYPE> &self, ISerializerStream &stream, ZSerializableBase &object) {
    stream.Exchange(self.m_Node.m_Name, (object.*self.m_Offset).secs);
}

// 0x0046c744: RTP::ZDataProperty<TIMETYPE>::Save (40 bytes)
template <>
void RTP::ZDataProperty<TIMETYPE>::Save(ZDataProperty<TIMETYPE> &self, ISerializerStream &stream, ZSerializableBase &object) {
    stream.Exchange(self.m_Node.m_Name, (object.*self.m_Offset).secs);
}

// 0x0046c76c: RTP::ZVirtualEnumProperty<EBoundingBox>::Load (184 bytes)
template void RTP::ZVirtualEnumProperty<EBoundingBox>::Load(ZVirtualEnumProperty<EBoundingBox> &, ISerializerStream &, ZSerializableBase &);

// 0x0046c824: RTP::ZVirtualEnumProperty<EBoundingBox>::Save (164 bytes)
template void RTP::ZVirtualEnumProperty<EBoundingBox>::Save(ZVirtualEnumProperty<EBoundingBox> &, ISerializerStream &, ZSerializableBase &);

// 0x0046c8c8: RTP::ZVirtualEnumProperty<ZWINOBJ::EAlignment>::Load (184 bytes)
template void RTP::ZVirtualEnumProperty<ZWINOBJ::EAlignment>::Load(ZVirtualEnumProperty<ZWINOBJ::EAlignment> &, ISerializerStream &, ZSerializableBase &);

// 0x0046c980: RTP::ZVirtualEnumProperty<ZWINOBJ::EAlignment>::Save (164 bytes)
template void RTP::ZVirtualEnumProperty<ZWINOBJ::EAlignment>::Save(ZVirtualEnumProperty<ZWINOBJ::EAlignment> &, ISerializerStream &, ZSerializableBase &);

// 0x0046ca24: RTP::ZDataProperty<int [3]>::Load (172 bytes)
template void RTP::ZDataProperty<int[3]>::Load(ZDataProperty<int[3]> &, ISerializerStream &, ZSerializableBase &);

// 0x0046cad0: RTP::ZDataProperty<int [3]>::Save (172 bytes)
template void RTP::ZDataProperty<int[3]>::Save(ZDataProperty<int[3]> &, ISerializerStream &, ZSerializableBase &);

// 0x0046cb7c: RTP::ZVirtualProperty<int [3]>::Load (256 bytes)
template void RTP::ZVirtualProperty<int[3]>::Load(ZVirtualProperty<int[3]> &, ISerializerStream &, ZSerializableBase &);

// 0x0046cc7c: RTP::ZVirtualProperty<int [3]>::Save (236 bytes)
template void RTP::ZVirtualProperty<int[3]>::Save(ZVirtualProperty<int[3]> &, ISerializerStream &, ZSerializableBase &);

// 0x0046cd68: RTP::ZDataProperty<ZGROUP*>::Load (140 bytes)
template void RTP::ZDataProperty<ZGROUP *>::Load(ZDataProperty<ZGROUP *> &, ISerializerStream &, ZSerializableBase &);

// 0x0046cdf4: RTP::ZDataProperty<ZGROUP*>::Save (100 bytes)
template void RTP::ZDataProperty<ZGROUP *>::Save(ZDataProperty<ZGROUP *> &, ISerializerStream &, ZSerializableBase &);

// 0x0046ce58: RTP::ZDataProperty<ZStackArray<5, float> >::Load (40 bytes)
template <>
void RTP::ZDataProperty<ZStackArray<5, float> >::Load(ZDataProperty<ZStackArray<5, float> > &self, ISerializerStream &stream, ZSerializableBase &object) {
    Exchanger<ZStackArray<5, float> >::Load(stream, self.m_Node.m_Name, object.*self.m_Offset);
}

// 0x0046ce80: RTP::ZDataProperty<ZStackArray<5, float> >::Save (40 bytes)
template <>
void RTP::ZDataProperty<ZStackArray<5, float> >::Save(ZDataProperty<ZStackArray<5, float> > &self, ISerializerStream &stream, ZSerializableBase &object) {
    Exchanger<ZStackArray<5, float> >::Save(stream, self.m_Node.m_Name, object.*self.m_Offset);
}

// 0x0046cea8: RTP::ZDataProperty<char>::Load (40 bytes)
template void RTP::ZDataProperty<char>::Load(ZDataProperty<char> &, ISerializerStream &, ZSerializableBase &);

// 0x0046ced0: RTP::ZDataProperty<char>::Save (40 bytes)
template void RTP::ZDataProperty<char>::Save(ZDataProperty<char> &, ISerializerStream &, ZSerializableBase &);

// 0x0046cef8: RTP::ZDataProperty<ZGEOM* [10]>::Load (232 bytes)
template void RTP::ZDataProperty<ZGEOM *[10]>::Load(ZDataProperty<ZGEOM *[10]> &, ISerializerStream &, ZSerializableBase &);

// 0x0046cfe0: RTP::ZDataProperty<ZGEOM* [10]>::Save (204 bytes)
template void RTP::ZDataProperty<ZGEOM*[10]>::Save(ZDataProperty<ZGEOM*[10]> &, ISerializerStream &, ZSerializableBase &);

// 0x0046d0ac: RTP::ZDataProperty<ZHM3ItemWeapon* [28]>::Load (232 bytes)
template void RTP::ZDataProperty<ZHM3ItemWeapon *[28]>::Load(ZDataProperty<ZHM3ItemWeapon *[28]> &, ISerializerStream &, ZSerializableBase &);

// 0x0046d194: RTP::ZDataProperty<ZHM3ItemWeapon* [28]>::Save (204 bytes)
template void RTP::ZDataProperty<ZHM3ItemWeapon*[28]>::Save(ZDataProperty<ZHM3ItemWeapon*[28]> &, ISerializerStream &, ZSerializableBase &);

// 0x0046d260: RTP::ZDataProperty<ZFurniture::ZBits>::Load (48 bytes)
template <>
void RTP::ZDataProperty<ZFurniture::ZBits>::Load(ZDataProperty<ZFurniture::ZBits> &self, ISerializerStream &stream, ZSerializableBase &object) {
    LoadSerializable(object.*self.m_Offset, ZFurniture::ZBits::Info, stream);
}

// 0x0046d290: RTP::ZDataProperty<ZFurniture::ZBits>::Save (48 bytes)
template <>
void RTP::ZDataProperty<ZFurniture::ZBits>::Save(ZDataProperty<ZFurniture::ZBits> &self, ISerializerStream &stream, ZSerializableBase &object) {
    SaveSerializable(object.*self.m_Offset, ZFurniture::ZBits::Info, stream);
}

// 0x0046d2c0: RTP::ZDataProperty<ZPostFilterAnimEvent::FrameInfo>::Load (48 bytes)
template <>
void RTP::ZDataProperty<ZPostFilterAnimEvent::FrameInfo>::Load(ZDataProperty<ZPostFilterAnimEvent::FrameInfo> &self, ISerializerStream &stream, ZSerializableBase &object) {
    LoadSerializable(object.*self.m_Offset, ZPostFilterAnimEvent::FrameInfo::Info, stream);
}

// 0x0046d2f0: RTP::ZDataProperty<ZPostFilterAnimEvent::FrameInfo>::Save (48 bytes)
template <>
void RTP::ZDataProperty<ZPostFilterAnimEvent::FrameInfo>::Save(ZDataProperty<ZPostFilterAnimEvent::FrameInfo> &self, ISerializerStream &stream, ZSerializableBase &object) {
    SaveSerializable(object.*self.m_Offset, ZPostFilterAnimEvent::FrameInfo::Info, stream);
}

// 0x0046d320: RTP::ZDataProperty<float [4]>::Load (172 bytes)
template void RTP::ZDataProperty<float[4]>::Load(ZDataProperty<float[4]> &, ISerializerStream &, ZSerializableBase &);

// 0x0046d3cc: RTP::ZDataProperty<float [4]>::Save (172 bytes)
template void RTP::ZDataProperty<float[4]>::Save(ZDataProperty<float[4]> &, ISerializerStream &, ZSerializableBase &);

// 0x0046d478: RTP::ZDataProperty<ZHM3CameraColi>::Load (40 bytes)
template void RTP::ZDataProperty<ZHM3CameraColi>::Load(ZDataProperty<ZHM3CameraColi> &, ISerializerStream &, ZSerializableBase &);

// 0x0046d4a0: RTP::ZDataProperty<ZHM3CameraColi>::Save (40 bytes)
template void RTP::ZDataProperty<ZHM3CameraColi>::Save(ZDataProperty<ZHM3CameraColi> &, ISerializerStream &, ZSerializableBase &);

// 0x0046d4c8: RTP::ZDataProperty<ZParticleEmitter*>::Load (140 bytes)
template void RTP::ZDataProperty<ZParticleEmitter *>::Load(ZDataProperty<ZParticleEmitter *> &, ISerializerStream &, ZSerializableBase &);

// 0x0046d554: RTP::ZDataProperty<ZParticleEmitter*>::Save (100 bytes)
template void RTP::ZDataProperty<ZParticleEmitter*>::Save(ZDataProperty<ZParticleEmitter*> &, ISerializerStream &, ZSerializableBase &);

// 0x0046d5b8: RTP::ZDataProperty<float>::Load (40 bytes)
template void RTP::ZDataProperty<float>::Load(ZDataProperty<float> &, ISerializerStream &, ZSerializableBase &);

// 0x0046d5e0: RTP::ZDataProperty<float>::Save (40 bytes)
template void RTP::ZDataProperty<float>::Save(ZDataProperty<float> &, ISerializerStream &, ZSerializableBase &);

// 0x0046d608: RTP::ZVirtualProperty<float>::Load (136 bytes)
template void RTP::ZVirtualProperty<float>::Load(ZVirtualProperty<float> &, ISerializerStream &, ZSerializableBase &);

// 0x0046d690: RTP::ZVirtualProperty<float>::Save (132 bytes)
template void RTP::ZVirtualProperty<float>::Save(ZVirtualProperty<float> &, ISerializerStream &, ZSerializableBase &);

// 0x0046d714: RTP::ZDataProperty<ZIKLNKOBJ*>::Load (140 bytes)
template void RTP::ZDataProperty<ZIKLNKOBJ *>::Load(ZDataProperty<ZIKLNKOBJ *> &, ISerializerStream &, ZSerializableBase &);

// 0x0046d7a0: RTP::ZDataProperty<ZIKLNKOBJ*>::Save (100 bytes)
template void RTP::ZDataProperty<ZIKLNKOBJ *>::Save(ZDataProperty<ZIKLNKOBJ *> &, ISerializerStream &, ZSerializableBase &);

// 0x0046d804: RTP::ZDataProperty<float [2][3]>::Load (172 bytes)
template void RTP::ZDataProperty<float[2][3]>::Load(ZDataProperty<float[2][3]> &, ISerializerStream &, ZSerializableBase &);

// 0x0046d8b0: RTP::ZDataProperty<float [2][3]>::Save (172 bytes)
template void RTP::ZDataProperty<float[2][3]>::Save(ZDataProperty<float[2][3]> &, ISerializerStream &, ZSerializableBase &);

// 0x0046d95c: RTP::ZDataProperty<ZSTDOBJ*>::Load (140 bytes)
template void RTP::ZDataProperty<ZSTDOBJ *>::Load(ZDataProperty<ZSTDOBJ *> &, ISerializerStream &, ZSerializableBase &);

// 0x0046d9e8: RTP::ZDataProperty<ZSTDOBJ*>::Save (100 bytes)
template void RTP::ZDataProperty<ZSTDOBJ *>::Save(ZDataProperty<ZSTDOBJ *> &, ISerializerStream &, ZSerializableBase &);

// 0x0046da4c: RTP::ZDataProperty<SMonSeerInfo [32]>::Load (160 bytes)
template <>
void RTP::ZDataProperty<SMonSeerInfo[32]>::Load(ZDataProperty<SMonSeerInfo[32]> &self, ISerializerStream &stream, ZSerializableBase &object) {
    const char *name = self.m_Node.m_Name;
    SMonSeerInfo *data = object.*self.m_Offset;
    stream.BeginArray(stream.GetToken(name), 32);
    for (uint32 c = 0; c < 32; c++) {
        LoadSerializable(data[c], SMonSeerInfo::Info, stream);
    }
    stream.EndArray();
}

// 0x0046daec: RTP::ZDataProperty<SMonSeerInfo [32]>::Save (160 bytes)
template <>
void RTP::ZDataProperty<SMonSeerInfo[32]>::Save(ZDataProperty<SMonSeerInfo[32]> &self, ISerializerStream &stream, ZSerializableBase &object) {
    const char *name = self.m_Node.m_Name;
    SMonSeerInfo *data = object.*self.m_Offset;
    stream.BeginArray(stream.GetToken(name), 32);
    for (uint32 c = 0; c < 32; c++) {
        SaveSerializable(data[c], SMonSeerInfo::Info, stream);
    }
    stream.EndArray();
}

// 0x0046db8c: RTP::ZDataProperty<ZROOM*>::Load (140 bytes)
template void RTP::ZDataProperty<ZROOM *>::Load(ZDataProperty<ZROOM *> &, ISerializerStream &, ZSerializableBase &);

// 0x0046dc18: RTP::ZDataProperty<ZROOM*>::Save (100 bytes)
template void RTP::ZDataProperty<ZROOM*>::Save(ZDataProperty<ZROOM*> &, ISerializerStream &, ZSerializableBase &);

// 0x0046dc7c: RTP::ZDataProperty<ZRTString>::Load (40 bytes)
template <>
void RTP::ZDataProperty<ZRTString>::Load(ZDataProperty<ZRTString> &self, ISerializerStream &stream, ZSerializableBase &object) {
    LoadConstString(stream, self.m_Node.m_Name, object.*self.m_Offset);
}

// 0x0046dca4: RTP::ZDataProperty<ZRTString>::Save (40 bytes)
template <>
void RTP::ZDataProperty<ZRTString>::Save(ZDataProperty<ZRTString> &self, ISerializerStream &stream, ZSerializableBase &object) {
    SaveConstString(stream, self.m_Node.m_Name, object.*self.m_Offset);
}

// 0x0046dccc: RTP::ZVirtualProperty<ZRTString>::Load (216 bytes)
template <>
void RTP::ZVirtualProperty<ZRTString>::Load(ZVirtualProperty<ZRTString> &self, ISerializerStream &stream, ZSerializableBase &object) {
    const char *name = self.m_Node.m_Name;
    ZRTString value;
    LoadConstString(stream, name, value);
    (object.*self.m_Set)(value);
}
// 0x0046dda4: RTP::ZVirtualProperty<ZRTString>::Save (212 bytes)
template <>
void RTP::ZVirtualProperty<ZRTString>::Save(ZVirtualProperty<ZRTString> &self, ISerializerStream &stream, ZSerializableBase &object) {
    ZRTString value;
    (object.*self.m_Get)(value);
    SaveConstString(stream, self.m_Node.m_Name, value);
}
// 0x0046de78: RTP::ZDataProperty<float [3]>::Load (172 bytes)
template void RTP::ZDataProperty<float[3]>::Load(ZDataProperty<float[3]> &, ISerializerStream &, ZSerializableBase &);

// 0x0046df24: RTP::ZDataProperty<float [3]>::Save (172 bytes)
template void RTP::ZDataProperty<float[3]>::Save(ZDataProperty<float[3]> &, ISerializerStream &, ZSerializableBase &);

// 0x0046dfd0: RTP::ZDataProperty<ZBaseGeom* [30]>::Load (240 bytes)
template <>
void RTP::ZDataProperty<ZBaseGeom *[30]>::Load(ZDataProperty<ZBaseGeom *[30]> &self, ISerializerStream &stream, ZSerializableBase &object) {
    const char *name = self.m_Node.m_Name;
    ZBaseGeom **targets = object.*self.m_Offset;
    stream.BeginArray(stream.GetToken(name), 30);
    for (uint32 i = 0; i < 30; i++) {
        REF ref;
        bool bSavedGame = stream.IsSavedGame();
        if (bSavedGame) {
            stream.Exchange(name, ref);
        } else {
            Exchanger<ZGEOMREF>::Load(stream, name, ref);
        }
        targets[i] = ZGeomBuffer::m_Instance->GeomRefToBasePtr(ref);
    }
    stream.EndArray();
}

// 0x0046e0c0: RTP::ZDataProperty<ZBaseGeom* [30]>::Save (208 bytes)
template <>
void RTP::ZDataProperty<ZBaseGeom *[30]>::Save(ZDataProperty<ZBaseGeom *[30]> &self, ISerializerStream &stream, ZSerializableBase &object) {
    const char *name = self.m_Node.m_Name;
    ZBaseGeom **targets = object.*self.m_Offset;
    stream.BeginArray(stream.GetToken(name), 30);
    for (uint32 i = 0; i < 30; i++) {
        REF ref;
        if (targets[i]) {
            ref = ZGeomBuffer::m_Instance->GeomPtrToRef(targets[i]);
        } else {
            ref = 0;
        }
        stream.Exchange(name, ref);
    }
    stream.EndArray();
}

// 0x0046e190: RTP::ZDataProperty<ZCOLOR>::Load (40 bytes)
template void RTP::ZDataProperty<ZCOLOR>::Load(ZDataProperty<ZCOLOR> &, ISerializerStream &, ZSerializableBase &);

// 0x0046e1b8: RTP::ZDataProperty<ZCOLOR>::Save (40 bytes)
template void RTP::ZDataProperty<ZCOLOR>::Save(ZDataProperty<ZCOLOR> &, ISerializerStream &, ZSerializableBase &);

// 0x0046e1e0: RTP::ZVirtualProperty<ZCOLOR>::Load (136 bytes)
void RTP::ZVirtualProperty<ZCOLOR>::Load(ZVirtualProperty<ZCOLOR> &self, ISerializerStream &stream, ZSerializableBase &object) {
    const char *name = self.m_Node.m_Name;
    uint32 value;
    stream.Exchange(name, value);
    (object.*self.m_Set)(value);
}

// 0x0046e268: RTP::ZVirtualProperty<ZCOLOR>::Save (132 bytes)
void RTP::ZVirtualProperty<ZCOLOR>::Save(ZVirtualProperty<ZCOLOR> &self, ISerializerStream &stream, ZSerializableBase &object) {
    uint32 value;
    (object.*self.m_Get)(value);
    stream.Exchange(self.m_Node.m_Name, value);
}

// 0x0046e2ec: RTP::ZDataProperty<ZTypedef<int, EHardTypedef_TEnumID> >::Load (40 bytes)
template <>
void RTP::ZDataProperty<ZTypedef<int, EHardTypedef_TEnumID> >::Load(ZDataProperty<ZTypedef<int, EHardTypedef_TEnumID> > &self, ISerializerStream &stream, ZSerializableBase &object) {
    stream.Exchange(self.m_Node.m_Name, (object.*self.m_Offset).Value());
}

// 0x0046e314: RTP::ZDataProperty<ZTypedef<int, EHardTypedef_TEnumID> >::Save (40 bytes)
template <>
void RTP::ZDataProperty<ZTypedef<int, EHardTypedef_TEnumID> >::Save(ZDataProperty<ZTypedef<int, EHardTypedef_TEnumID> > &self, ISerializerStream &stream, ZSerializableBase &object) {
    stream.Exchange(self.m_Node.m_Name, (object.*self.m_Offset).Value());
}

// 0x0046e33c: RTP::ZDataProperty<ZStackArray<50, sRequest> >::Load (40 bytes)
template <>
void RTP::ZDataProperty<ZStackArray<50, sRequest> >::Load(ZDataProperty<ZStackArray<50, sRequest> > &self, ISerializerStream &stream, ZSerializableBase &object) {
    Exchanger<ZStackArray<50, sRequest> >::Load(stream, self.m_Node.m_Name, object.*self.m_Offset);
}

// 0x0046e364: RTP::ZDataProperty<ZStackArray<50, sRequest> >::Save (40 bytes)
template <>
void RTP::ZDataProperty<ZStackArray<50, sRequest> >::Save(ZDataProperty<ZStackArray<50, sRequest> > &self, ISerializerStream &stream, ZSerializableBase &object) {
    Exchanger<ZStackArray<50, sRequest> >::Save(stream, self.m_Node.m_Name, object.*self.m_Offset);
}

// 0x0046e38c: RTP::ZDataProperty<ZArray<SPartyEntity> >::Load (40 bytes)
template <>
void RTP::ZDataProperty<ZArray<SPartyEntity> >::Load(ZDataProperty<ZArray<SPartyEntity> > &self, ISerializerStream &stream, ZSerializableBase &object) {
    Exchanger<ZArray<SPartyEntity> >::Load(stream, self.m_Node.m_Name, object.*self.m_Offset);
}

// 0x0046e3b4: RTP::ZDataProperty<ZArray<SPartyEntity> >::Save (40 bytes)
template <>
void RTP::ZDataProperty<ZArray<SPartyEntity> >::Save(ZDataProperty<ZArray<SPartyEntity> > &self, ISerializerStream &stream, ZSerializableBase &object) {
    Exchanger<ZArray<SPartyEntity> >::Save(stream, self.m_Node.m_Name, object.*self.m_Offset);
}

// 0x0046e3dc: RTP::ZDataProperty<unsigned int>::Load (40 bytes)
template void RTP::ZDataProperty<unsigned int>::Load(ZDataProperty<unsigned int> &, ISerializerStream &, ZSerializableBase &);

// 0x0046e404: RTP::ZDataProperty<unsigned int>::Save (40 bytes)
template void RTP::ZDataProperty<unsigned int>::Save(ZDataProperty<unsigned int> &, ISerializerStream &, ZSerializableBase &);

// 0x0046e42c: RTP::ZVirtualEnumProperty<ZWINOBJ::EType>::Load (184 bytes)
template void RTP::ZVirtualEnumProperty<ZWINOBJ::EType>::Load(ZVirtualEnumProperty<ZWINOBJ::EType> &, ISerializerStream &, ZSerializableBase &);

// 0x0046e4e4: RTP::ZVirtualEnumProperty<ZWINOBJ::EType>::Save (164 bytes)
template void RTP::ZVirtualEnumProperty<ZWINOBJ::EType>::Save(ZVirtualEnumProperty<ZWINOBJ::EType> &, ISerializerStream &, ZSerializableBase &);

// 0x0046e588: RTP::ZDataProperty<int>::Load (40 bytes)
template void RTP::ZDataProperty<int>::Load(ZDataProperty<int> &, ISerializerStream &, ZSerializableBase &);

// 0x0046e5b0: RTP::ZDataProperty<int>::Save (40 bytes)
template void RTP::ZDataProperty<int>::Save(ZDataProperty<int> &, ISerializerStream &, ZSerializableBase &);

// 0x0046e5d8: RTP::ZVirtualProperty<int>::Load (136 bytes)
template void RTP::ZVirtualProperty<int>::Load(ZVirtualProperty<int> &, ISerializerStream &, ZSerializableBase &);

// 0x0046e660: RTP::ZVirtualProperty<int>::Save (132 bytes)
template void RTP::ZVirtualProperty<int>::Save(ZVirtualProperty<int> &, ISerializerStream &, ZSerializableBase &);

// 0x0046e6e4: RTP::ZVirtualProperty<float [4]>::Load (256 bytes)
template void RTP::ZVirtualProperty<float[4]>::Load(ZVirtualProperty<float[4]> &, ISerializerStream &, ZSerializableBase &);

// 0x0046e7e4: RTP::ZVirtualProperty<float [4]>::Save (236 bytes)
template void RTP::ZVirtualProperty<float[4]>::Save(ZVirtualProperty<float[4]> &, ISerializerStream &, ZSerializableBase &);

// 0x0046e8d0: RTP::ZDataProperty<ZHM3CameraSpring>::Load (40 bytes)
template void RTP::ZDataProperty<ZHM3CameraSpring>::Load(ZDataProperty<ZHM3CameraSpring> &, ISerializerStream &, ZSerializableBase &);

// 0x0046e8f8: RTP::ZDataProperty<ZHM3CameraSpring>::Save (40 bytes)
template void RTP::ZDataProperty<ZHM3CameraSpring>::Save(ZDataProperty<ZHM3CameraSpring> &, ISerializerStream &, ZSerializableBase &);

// 0x0046e920: RTP::ZVirtualEnumProperty<CMapObject::EIconType>::Load (184 bytes)
template void RTP::ZVirtualEnumProperty<CMapObject::EIconType>::Load(ZVirtualEnumProperty<CMapObject::EIconType> &, ISerializerStream &, ZSerializableBase &);

// 0x0046e9d8: RTP::ZVirtualEnumProperty<CMapObject::EIconType>::Save (164 bytes)
template void RTP::ZVirtualEnumProperty<CMapObject::EIconType>::Save(ZVirtualEnumProperty<CMapObject::EIconType> &, ISerializerStream &, ZSerializableBase &);

// 0x0046ea7c: RTP::ZDataProperty<unsigned int [32]>::Load (172 bytes)
template void RTP::ZDataProperty<unsigned int[32]>::Load(ZDataProperty<unsigned int[32]> &, ISerializerStream &, ZSerializableBase &);

// 0x0046eb28: RTP::ZDataProperty<unsigned int [32]>::Save (172 bytes)
template void RTP::ZDataProperty<unsigned int[32]>::Save(ZDataProperty<unsigned int[32]> &, ISerializerStream &, ZSerializableBase &);

// 0x0046ebd4: RTP::ZDataProperty<unsigned int [4]>::Load (172 bytes)
template void RTP::ZDataProperty<unsigned int[4]>::Load(ZDataProperty<unsigned int[4]> &, ISerializerStream &, ZSerializableBase &);

// 0x0046ec80: RTP::ZDataProperty<unsigned int [4]>::Save (172 bytes)
template void RTP::ZDataProperty<unsigned int[4]>::Save(ZDataProperty<unsigned int[4]> &, ISerializerStream &, ZSerializableBase &);

// 0x0046ed2c: RTP::ZVirtualEnumProperty<ZWINOBJ::EDrawMode>::Load (184 bytes)
template void RTP::ZVirtualEnumProperty<ZWINOBJ::EDrawMode>::Load(ZVirtualEnumProperty<ZWINOBJ::EDrawMode> &, ISerializerStream &, ZSerializableBase &);

// 0x0046ede4: RTP::ZVirtualEnumProperty<ZWINOBJ::EDrawMode>::Save (164 bytes)
template void RTP::ZVirtualEnumProperty<ZWINOBJ::EDrawMode>::Save(ZVirtualEnumProperty<ZWINOBJ::EDrawMode> &, ISerializerStream &, ZSerializableBase &);

// 0x0046ee88: RTP::ZDataProperty<sRequest>::Load (48 bytes)
template <>
void RTP::ZDataProperty<sRequest>::Load(ZDataProperty<sRequest> &self, ISerializerStream &stream, ZSerializableBase &object) {
    LoadSerializable(object.*self.m_Offset, sRequest::Info, stream);
}

// 0x0046eeb8: RTP::ZDataProperty<sRequest>::Save (48 bytes)
template <>
void RTP::ZDataProperty<sRequest>::Save(ZDataProperty<sRequest> &self, ISerializerStream &stream, ZSerializableBase &object) {
    SaveSerializable(object.*self.m_Offset, sRequest::Info, stream);
}

// 0x0046eee8: RTP::ZDataProperty<ZHM3WeaponsControl::WeaponInfo>::Load (48 bytes)
template <>
void RTP::ZDataProperty<ZHM3WeaponsControl::WeaponInfo>::Load(ZDataProperty<ZHM3WeaponsControl::WeaponInfo> &self, ISerializerStream &stream, ZSerializableBase &object) {
    LoadSerializable(object.*self.m_Offset, ZHM3WeaponsControl::WeaponInfo::Info, stream);
}

// 0x0046ef18: RTP::ZDataProperty<ZHM3WeaponsControl::WeaponInfo>::Save (48 bytes)
template <>
void RTP::ZDataProperty<ZHM3WeaponsControl::WeaponInfo>::Save(ZDataProperty<ZHM3WeaponsControl::WeaponInfo> &self, ISerializerStream &stream, ZSerializableBase &object) {
    SaveSerializable(object.*self.m_Offset, ZHM3WeaponsControl::WeaponInfo::Info, stream);
}

// 0x0046ef48: RTP::ZDataProperty<ZHM3ItemWeapon*>::Load (140 bytes)
template void RTP::ZDataProperty<ZHM3ItemWeapon *>::Load(ZDataProperty<ZHM3ItemWeapon *> &, ISerializerStream &, ZSerializableBase &);

// 0x0046efd4: RTP::ZDataProperty<ZHM3ItemWeapon*>::Save (100 bytes)
template void RTP::ZDataProperty<ZHM3ItemWeapon *>::Save(ZDataProperty<ZHM3ItemWeapon *> &, ISerializerStream &, ZSerializableBase &);

// 0x0046f038: RTP::ZDataProperty<ZStackArray<3, ZHM3ItemBomb*> >::Load (40 bytes)
template <>
void RTP::ZDataProperty<ZStackArray<3, ZHM3ItemBomb*> >::Load(ZDataProperty<ZStackArray<3, ZHM3ItemBomb*> > &self, ISerializerStream &stream, ZSerializableBase &object) {
    Exchanger<ZStackArray<3, ZHM3ItemBomb*> >::Load(stream, self.m_Node.m_Name, object.*self.m_Offset);
}

// 0x0046f060: RTP::ZDataProperty<ZStackArray<3, ZHM3ItemBomb*> >::Save (40 bytes)
template <>
void RTP::ZDataProperty<ZStackArray<3, ZHM3ItemBomb*> >::Save(ZDataProperty<ZStackArray<3, ZHM3ItemBomb*> > &self, ISerializerStream &stream, ZSerializableBase &object) {
    Exchanger<ZStackArray<3, ZHM3ItemBomb*> >::Save(stream, self.m_Node.m_Name, object.*self.m_Offset);
}

// 0x0046f088: RTP::ZDataProperty<ZLIST*>::Load (140 bytes)
template void RTP::ZDataProperty<ZLIST *>::Load(ZDataProperty<ZLIST *> &, ISerializerStream &, ZSerializableBase &);

// 0x0046f114: RTP::ZDataProperty<ZLIST*>::Save (100 bytes)
template void RTP::ZDataProperty<ZLIST*>::Save(ZDataProperty<ZLIST*> &, ISerializerStream &, ZSerializableBase &);

// 0x0046f178: RTP::ZDataProperty<ZHM3ScopeNumberDisplay*>::Load (140 bytes)
template void RTP::ZDataProperty<ZHM3ScopeNumberDisplay *>::Load(ZDataProperty<ZHM3ScopeNumberDisplay *> &, ISerializerStream &, ZSerializableBase &);

// 0x0046f204: RTP::ZDataProperty<ZHM3ScopeNumberDisplay*>::Save (100 bytes)
template void RTP::ZDataProperty<ZHM3ScopeNumberDisplay *>::Save(ZDataProperty<ZHM3ScopeNumberDisplay *> &, ISerializerStream &, ZSerializableBase &);

// 0x0046f268: RTP::ZVirtualEnumProperty<ZPostFilterPriority>::Load (184 bytes)
template void RTP::ZVirtualEnumProperty<ZPostFilterPriority>::Load(ZVirtualEnumProperty<ZPostFilterPriority> &, ISerializerStream &, ZSerializableBase &);

// 0x0046f320: RTP::ZVirtualEnumProperty<ZPostFilterPriority>::Save (164 bytes)
template void RTP::ZVirtualEnumProperty<ZPostFilterPriority>::Save(ZVirtualEnumProperty<ZPostFilterPriority> &, ISerializerStream &, ZSerializableBase &);

// 0x0046f3c4: RTP::ZDataProperty<ZArray<SPartyWaypoint> >::Load (40 bytes)
template <>
void RTP::ZDataProperty<ZArray<SPartyWaypoint> >::Load(ZDataProperty<ZArray<SPartyWaypoint> > &self, ISerializerStream &stream, ZSerializableBase &object) {
    Exchanger<ZArray<SPartyWaypoint> >::Load(stream, self.m_Node.m_Name, object.*self.m_Offset);
}

// 0x0046f3ec: RTP::ZDataProperty<ZArray<SPartyWaypoint> >::Save (40 bytes)
template <>
void RTP::ZDataProperty<ZArray<SPartyWaypoint> >::Save(ZDataProperty<ZArray<SPartyWaypoint> > &self, ISerializerStream &stream, ZSerializableBase &object) {
    Exchanger<ZArray<SPartyWaypoint> >::Save(stream, self.m_Node.m_Name, object.*self.m_Offset);
}

// 0x0046f414: RTP::ZDataProperty<unsigned short>::Load (40 bytes)
template void RTP::ZDataProperty<unsigned short>::Load(ZDataProperty<unsigned short> &, ISerializerStream &, ZSerializableBase &);

// 0x0046f43c: RTP::ZDataProperty<unsigned short>::Save (40 bytes)
template void RTP::ZDataProperty<unsigned short>::Save(ZDataProperty<unsigned short> &, ISerializerStream &, ZSerializableBase &);

// 0x0046f464: RTP::ZDataProperty<ZMsg>::Load (40 bytes)
template <>
void RTP::ZDataProperty<ZMsg>::Load(ZDataProperty<ZMsg> &self, ISerializerStream &stream, ZSerializableBase &object) {
    Exchanger<ZMsg>::Load(stream, self.m_Node.m_Name, object.*self.m_Offset);
}

// 0x0046f48c: RTP::ZDataProperty<ZMsg>::Save (96 bytes)
template <>
void RTP::ZDataProperty<ZMsg>::Save(ZDataProperty<ZMsg> &self, ISerializerStream &stream, ZSerializableBase &object) {
    const char *name = self.m_Node.m_Name;
    uint16 *target = &(object.*self.m_Offset);
    bool bLevelFile = ((1 << stream.GetContent()) >> ISerializerStream::CONTENT_LevelFile) & 1;
    bool bSavedGame = stream.IsSavedGame();
    if (bLevelFile) {
        ZDebugBreak();
    } else if (bSavedGame) {
        stream.Exchange(name, *target);
    }
}

// 0x0046f4ec: RTP::ZDataProperty<ZStackArray<10, SDualWeapons> >::Load (40 bytes)
template <>
void RTP::ZDataProperty<ZStackArray<10, SDualWeapons> >::Load(ZDataProperty<ZStackArray<10, SDualWeapons> > &self, ISerializerStream &stream, ZSerializableBase &object) {
    Exchanger<ZStackArray<10, SDualWeapons> >::Load(stream, self.m_Node.m_Name, object.*self.m_Offset);
}

// 0x0046f514: RTP::ZDataProperty<ZStackArray<10, SDualWeapons> >::Save (40 bytes)
template <>
void RTP::ZDataProperty<ZStackArray<10, SDualWeapons> >::Save(ZDataProperty<ZStackArray<10, SDualWeapons> > &self, ISerializerStream &stream, ZSerializableBase &object) {
    Exchanger<ZStackArray<10, SDualWeapons> >::Save(stream, self.m_Node.m_Name, object.*self.m_Offset);
}

// 0x0046f53c: RTP::ZDataProperty<ZStackArray<10, sFollower> >::Load (40 bytes)
template <>
void RTP::ZDataProperty<ZStackArray<10, sFollower> >::Load(ZDataProperty<ZStackArray<10, sFollower> > &self, ISerializerStream &stream, ZSerializableBase &object) {
    Exchanger<ZStackArray<10, sFollower> >::Load(stream, self.m_Node.m_Name, object.*self.m_Offset);
}

// 0x0046f564: RTP::ZDataProperty<ZStackArray<10, sFollower> >::Save (40 bytes)
template <>
void RTP::ZDataProperty<ZStackArray<10, sFollower> >::Save(ZDataProperty<ZStackArray<10, sFollower> > &self, ISerializerStream &stream, ZSerializableBase &object) {
    Exchanger<ZStackArray<10, sFollower> >::Save(stream, self.m_Node.m_Name, object.*self.m_Offset);
}

// 0x0046f58c: RTP::ZDataProperty<ZAllocMany*>::Load (140 bytes)
template void RTP::ZDataProperty<ZAllocMany*>::Load(ZDataProperty<ZAllocMany*> &, ISerializerStream &, ZSerializableBase &);

// 0x0046f618: RTP::ZDataProperty<ZAllocMany*>::Save (100 bytes)
template void RTP::ZDataProperty<ZAllocMany*>::Save(ZDataProperty<ZAllocMany*> &, ISerializerStream &, ZSerializableBase &);

// 0x0046f67c: RTP::ZDataProperty<ZBitfield<WEAPONOPERATION> >::Load (40 bytes)
template void RTP::ZDataProperty<ZBitfield<WEAPONOPERATION> >::Load(ZDataProperty<ZBitfield<WEAPONOPERATION> > &, ISerializerStream &, ZSerializableBase &);

// 0x0046f6a4: RTP::ZDataProperty<ZBitfield<WEAPONOPERATION> >::Save (40 bytes)
template void RTP::ZDataProperty<ZBitfield<WEAPONOPERATION> >::Save(ZDataProperty<ZBitfield<WEAPONOPERATION> > &, ISerializerStream &, ZSerializableBase &);

// 0x0046f6cc: RTP::ZDataProperty<unsigned char>::Load (40 bytes)
template void RTP::ZDataProperty<unsigned char>::Load(ZDataProperty<unsigned char> &, ISerializerStream &, ZSerializableBase &);

// 0x0046f6f4: RTP::ZDataProperty<unsigned char>::Save (40 bytes)
template void RTP::ZDataProperty<unsigned char>::Save(ZDataProperty<unsigned char> &, ISerializerStream &, ZSerializableBase &);

// 0x0046f71c: RTP::ZDataProperty<ZMESHVARIANT>::Load (40 bytes)
template void RTP::ZDataProperty<ZMESHVARIANT>::Load(ZDataProperty<ZMESHVARIANT> &, ISerializerStream &, ZSerializableBase &);

// 0x0046f744: RTP::ZDataProperty<ZMESHVARIANT>::Save (40 bytes)
template void RTP::ZDataProperty<ZMESHVARIANT>::Save(ZDataProperty<ZMESHVARIANT> &, ISerializerStream &, ZSerializableBase &);

// 0x0046f76c: RTP::ZDataProperty<CRequestElevatorManager>::Load (40 bytes)
template void RTP::ZDataProperty<CRequestElevatorManager>::Load(ZDataProperty<CRequestElevatorManager> &, ISerializerStream &, ZSerializableBase &);

// 0x0046f794: RTP::ZDataProperty<CRequestElevatorManager>::Save (40 bytes)
template void RTP::ZDataProperty<CRequestElevatorManager>::Save(ZDataProperty<CRequestElevatorManager> &, ISerializerStream &, ZSerializableBase &);

// 0x0046f7bc: RTP::ZDataProperty<short>::Load (40 bytes)
template void RTP::ZDataProperty<short>::Load(ZDataProperty<short> &, ISerializerStream &, ZSerializableBase &);

// 0x0046f7e4: RTP::ZDataProperty<short>::Save (40 bytes)
template void RTP::ZDataProperty<short>::Save(ZDataProperty<short> &, ISerializerStream &, ZSerializableBase &);

// 0x0046f80c: RTP::ZDataProperty<REFTAB*>::Load (40 bytes)
template <>
void RTP::ZDataProperty<REFTAB*>::Load(ZDataProperty<REFTAB*> &self, ISerializerStream &stream, ZSerializableBase &object) {
    Exchanger<REFTAB*>::Load(stream, self.m_Node.m_Name, object.*self.m_Offset);
}

// 0x0046f834: RTP::ZDataProperty<REFTAB*>::Save (40 bytes)
template <>
void RTP::ZDataProperty<REFTAB*>::Save(ZDataProperty<REFTAB*> &self, ISerializerStream &stream, ZSerializableBase &object) {
    Exchanger<REFTAB*>::Save(stream, self.m_Node.m_Name, object.*self.m_Offset);
}

// 0x0046f85c: RTP::ZVirtualEnumProperty<ZCamAspectParms>::Load (184 bytes)
template void RTP::ZVirtualEnumProperty<ZCamAspectParms>::Load(ZVirtualEnumProperty<ZCamAspectParms> &, ISerializerStream &, ZSerializableBase &);

// 0x0046f914: RTP::ZVirtualEnumProperty<ZCamAspectParms>::Save (164 bytes)
template void RTP::ZVirtualEnumProperty<ZCamAspectParms>::Save(ZVirtualEnumProperty<ZCamAspectParms> &, ISerializerStream &, ZSerializableBase &);

// 0x0046f9b8: RTP::ZDataProperty<ZStackArray<64, sElevCell> >::Load (40 bytes)
template <>
void RTP::ZDataProperty<ZStackArray<64, sElevCell> >::Load(ZDataProperty<ZStackArray<64, sElevCell> > &self, ISerializerStream &stream, ZSerializableBase &object) {
    Exchanger<ZStackArray<64, sElevCell> >::Load(stream, self.m_Node.m_Name, object.*self.m_Offset);
}

// 0x0046f9e0: RTP::ZDataProperty<ZStackArray<64, sElevCell> >::Save (40 bytes)
template <>
void RTP::ZDataProperty<ZStackArray<64, sElevCell> >::Save(ZDataProperty<ZStackArray<64, sElevCell> > &self, ISerializerStream &stream, ZSerializableBase &object) {
    Exchanger<ZStackArray<64, sElevCell> >::Save(stream, self.m_Node.m_Name, object.*self.m_Offset);
}

// 0x0046fa08: RTP::ZDataProperty<ZGEOM*>::Load (140 bytes)
template void RTP::ZDataProperty<ZGEOM *>::Load(ZDataProperty<ZGEOM *> &, ISerializerStream &, ZSerializableBase &);

// 0x0046fa94: RTP::ZDataProperty<ZGEOM*>::Save (100 bytes)
template void RTP::ZDataProperty<ZGEOM *>::Save(ZDataProperty<ZGEOM *> &, ISerializerStream &, ZSerializableBase &);

// 0x0046faf8: RTP::ZDataProperty<ZANIM>::Load (40 bytes)
template <>
void RTP::ZDataProperty<ZANIM>::Load(ZDataProperty<ZANIM> &self, ISerializerStream &stream, ZSerializableBase &object) {
    LoadConstString(stream, self.m_Node.m_Name, object.*self.m_Offset);
}

// 0x0046fb20: RTP::ZDataProperty<ZANIM>::Save (40 bytes)
template <>
void RTP::ZDataProperty<ZANIM>::Save(ZDataProperty<ZANIM> &self, ISerializerStream &stream, ZSerializableBase &object) {
    SaveConstString(stream, self.m_Node.m_Name, object.*self.m_Offset);
}

// 0x0046fb48: RTP::ZVirtualProperty<ZANIM>::Load (216 bytes)
void RTP::ZVirtualProperty<ZANIM>::Load(ZVirtualProperty<ZANIM> &self, ISerializerStream &stream, ZSerializableBase &object) {
    ZRTString data;
    const char *name = self.m_Node.m_Name;
    LoadConstString(stream, name, data);
    (object.*self.m_Set)(data);
}

// 0x0046fc20: RTP::ZVirtualProperty<ZANIM>::Save (212 bytes)
void RTP::ZVirtualProperty<ZANIM>::Save(ZVirtualProperty<ZANIM> &self, ISerializerStream &stream, ZSerializableBase &object) {
    ZRTString data;
    (object.*self.m_Get)(data);
    SaveConstString(stream, self.m_Node.m_Name, data);
}

// 0x0046fcf4: RTP::ZDataProperty<ZHM3Actor* [3]>::Load (232 bytes)
template void RTP::ZDataProperty<ZHM3Actor *[3]>::Load(ZDataProperty<ZHM3Actor *[3]> &, ISerializerStream &, ZSerializableBase &);

// 0x0046fddc: RTP::ZDataProperty<ZHM3Actor* [3]>::Save (204 bytes)
template void RTP::ZDataProperty<ZHM3Actor*[3]>::Save(ZDataProperty<ZHM3Actor*[3]> &, ISerializerStream &, ZSerializableBase &);

// 0x0046fea8: RTP::ZDataProperty<ZSDOwner>::Load (40 bytes)
template <>
void RTP::ZDataProperty<ZSDOwner>::Load(ZDataProperty<ZSDOwner> &self, ISerializerStream &stream, ZSerializableBase &object) {
    Exchanger<ZSDOwner>::Load(stream, self.m_Node.m_Name, object.*self.m_Offset);
}

// 0x0046fed0: RTP::ZDataProperty<ZSDOwner>::Save (40 bytes)
template <>
void RTP::ZDataProperty<ZSDOwner>::Save(ZDataProperty<ZSDOwner> &self, ISerializerStream &stream, ZSerializableBase &object) {
    Exchanger<ZSDOwner>::Save(stream, self.m_Node.m_Name, object.*self.m_Offset);
}

// 0x0046fef8: RTP::ZVirtualEnumProperty<EInitialDoorState>::Load (184 bytes)
template void RTP::ZVirtualEnumProperty<EInitialDoorState>::Load(ZVirtualEnumProperty<EInitialDoorState> &, ISerializerStream &, ZSerializableBase &);

// 0x0046ffb0: RTP::ZVirtualEnumProperty<EInitialDoorState>::Save (164 bytes)
template void RTP::ZVirtualEnumProperty<EInitialDoorState>::Save(ZVirtualEnumProperty<EInitialDoorState> &, ISerializerStream &, ZSerializableBase &);

// 0x00470054: RTP::ZDataProperty<unsigned int [2]>::Load (172 bytes)
template void RTP::ZDataProperty<unsigned int[2]>::Load(ZDataProperty<unsigned int[2]> &, ISerializerStream &, ZSerializableBase &);

// 0x00470100: RTP::ZDataProperty<unsigned int [2]>::Save (172 bytes)
template void RTP::ZDataProperty<unsigned int[2]>::Save(ZDataProperty<unsigned int[2]> &, ISerializerStream &, ZSerializableBase &);

// 0x004701ac: RTP::ZDataProperty<ZLNKWHANDS*>::Load (140 bytes)
template void RTP::ZDataProperty<ZLNKWHANDS *>::Load(ZDataProperty<ZLNKWHANDS *> &, ISerializerStream &, ZSerializableBase &);

// 0x00470238: RTP::ZDataProperty<ZLNKWHANDS*>::Save (100 bytes)
template void RTP::ZDataProperty<ZLNKWHANDS *>::Save(ZDataProperty<ZLNKWHANDS *> &, ISerializerStream &, ZSerializableBase &);

// 0x0047029c: RTP::ZVirtualEnumProperty<EInitialState>::Load (184 bytes)
template void RTP::ZVirtualEnumProperty<EInitialState>::Load(ZVirtualEnumProperty<EInitialState> &, ISerializerStream &, ZSerializableBase &);

// 0x00470354: RTP::ZVirtualEnumProperty<EInitialState>::Save (164 bytes)
template void RTP::ZVirtualEnumProperty<EInitialState>::Save(ZVirtualEnumProperty<EInitialState> &, ISerializerStream &, ZSerializableBase &);

// 0x004703f8: RTP::ZDataProperty<unsigned int [15]>::Load (172 bytes)
template void RTP::ZDataProperty<unsigned int[15]>::Load(ZDataProperty<unsigned int[15]> &, ISerializerStream &, ZSerializableBase &);

// 0x004704a4: RTP::ZDataProperty<unsigned int [15]>::Save (172 bytes)
template void RTP::ZDataProperty<unsigned int[15]>::Save(ZDataProperty<unsigned int[15]> &, ISerializerStream &, ZSerializableBase &);

// 0x00470550: RTP::ZDataProperty<ZPlayer*>::Load (140 bytes)
template void RTP::ZDataProperty<ZPlayer *>::Load(ZDataProperty<ZPlayer *> &, ISerializerStream &, ZSerializableBase &);

// 0x004705dc: RTP::ZDataProperty<ZPlayer*>::Save (100 bytes)
template void RTP::ZDataProperty<ZPlayer *>::Save(ZDataProperty<ZPlayer *> &, ISerializerStream &, ZSerializableBase &);

// 0x00470640: RTP::ZDataProperty<ZStackArray<20, unsigned int> >::Load (40 bytes)
template <>
void RTP::ZDataProperty<ZStackArray<20, unsigned int> >::Load(ZDataProperty<ZStackArray<20, unsigned int> > &self, ISerializerStream &stream, ZSerializableBase &object) {
    Exchanger<ZStackArray<20, unsigned int> >::Load(stream, self.m_Node.m_Name, object.*self.m_Offset);
}

// 0x00470668: RTP::ZDataProperty<ZStackArray<20, unsigned int> >::Save (40 bytes)
template <>
void RTP::ZDataProperty<ZStackArray<20, unsigned int> >::Save(ZDataProperty<ZStackArray<20, unsigned int> > &self, ISerializerStream &stream, ZSerializableBase &object) {
    Exchanger<ZStackArray<20, unsigned int> >::Save(stream, self.m_Node.m_Name, object.*self.m_Offset);
}

// 0x00470690: RTP::ZDataProperty<SAccessoryGeom [3]>::Load (164 bytes)
template <>
void RTP::ZDataProperty<SAccessoryGeom[3]>::Load(ZDataProperty<SAccessoryGeom[3]> &self, ISerializerStream &stream, ZSerializableBase &object) {
    const char *name = self.m_Node.m_Name;
    SAccessoryGeom *data = object.*self.m_Offset;
    stream.BeginArray(stream.GetToken(name), 3);
    for (uint32 c = 0; c < 3; c++) {
        LoadSerializable(data[c], SAccessoryGeom::Info, stream);
    }
    stream.EndArray();
}

// 0x00470734: RTP::ZDataProperty<SAccessoryGeom [3]>::Save (164 bytes)
template <>
void RTP::ZDataProperty<SAccessoryGeom[3]>::Save(ZDataProperty<SAccessoryGeom[3]> &self, ISerializerStream &stream, ZSerializableBase &object) {
    const char *name = self.m_Node.m_Name;
    SAccessoryGeom *data = object.*self.m_Offset;
    stream.BeginArray(stream.GetToken(name), 3);
    for (uint32 c = 0; c < 3; c++) {
        SaveSerializable(data[c], SAccessoryGeom::Info, stream);
    }
    stream.EndArray();
}

// 0x004707d8: RTP::ZDataProperty<ZWeaponStorage*>::Load (148 bytes)
template <>
void RTP::ZDataProperty<ZWeaponStorage *>::Load(ZDataProperty<ZWeaponStorage *> &self, ISerializerStream &stream, ZSerializableBase &object) {
    const char *name = self.m_Node.m_Name;
    ZWeaponStorage **target = &(object.*self.m_Offset);
    REF ref;
    bool bSavedGame = stream.IsSavedGame();
    if (bSavedGame) {
        stream.Exchange(name, ref);
    } else {
        const char *path;
        stream.Exchange(name, path);
        ref = g_pEngineData->GetREFByName(path);
    }
    *target = static_cast<ZWeaponStorage *>(ZEventBuffer::Instance().ConvEventRefToPtr(ref));
}

// 0x0047086c: RTP::ZDataProperty<ZWeaponStorage*>::Save (72 bytes)
template <>
void RTP::ZDataProperty<ZWeaponStorage *>::Save(ZDataProperty<ZWeaponStorage *> &self, ISerializerStream &stream, ZSerializableBase &object) {
    const char *name = self.m_Node.m_Name;
    ZWeaponStorage *target = object.*self.m_Offset;
    REF ref;
    if (target) {
        ref = target->m_Ref;
    } else {
        ref = 0;
    }
    stream.Exchange(name, ref);
}

// 0x004708b4: RTP::ZDataProperty<ZGEOMREF [6]>::Load (172 bytes)
template <>
void RTP::ZDataProperty<ZGEOMREF[6]>::Load(ZDataProperty<ZGEOMREF[6]> &self, ISerializerStream &stream, ZSerializableBase &object) {
    const char *name = self.m_Node.m_Name;
    REF *elements = object.*self.m_Offset;
    stream.BeginArray(stream.GetToken(name), 6);
    for (uint32 i = 0; i < 6; i++) {
        stream.Exchange(name, elements[i]);
    }
    stream.EndArray();
}

// 0x00470960: RTP::ZDataProperty<ZGEOMREF [6]>::Save (172 bytes)
template <>
void RTP::ZDataProperty<ZGEOMREF[6]>::Save(ZDataProperty<ZGEOMREF[6]> &self, ISerializerStream &stream, ZSerializableBase &object) {
    const char *name = self.m_Node.m_Name;
    REF *elements = object.*self.m_Offset;
    stream.BeginArray(stream.GetToken(name), 6);
    for (uint32 i = 0; i < 6; i++) {
        stream.Exchange(name, elements[i]);
    }
    stream.EndArray();
}

// 0x00470a0c: RTP::ZDataProperty<ZItem*>::Load (140 bytes)
template void RTP::ZDataProperty<ZItem *>::Load(ZDataProperty<ZItem *> &, ISerializerStream &, ZSerializableBase &);

// 0x00470a98: RTP::ZDataProperty<ZItem*>::Save (100 bytes)
template void RTP::ZDataProperty<ZItem *>::Save(ZDataProperty<ZItem *> &, ISerializerStream &, ZSerializableBase &);

// 0x00470afc: RTP::ZDataProperty<ZBaseGeom* [2]>::Load (172 bytes)
template <>
void RTP::ZDataProperty<ZBaseGeom *[2]>::Load(ZDataProperty<ZBaseGeom *[2]> &self, ISerializerStream &stream, ZSerializableBase &object) {
    const char *name = self.m_Node.m_Name;
    ZBaseGeom **targets = object.*self.m_Offset;
    stream.BeginArray(stream.GetToken(name), 2);
    for (uint32 i = 0; i < 2; i++) {
        Exchanger<ZBaseGeom *>::Load(stream, name, targets[i]);
    }
    stream.EndArray();
}

// 0x00470ba8: RTP::ZDataProperty<ZBaseGeom* [2]>::Save (172 bytes)
template <>
void RTP::ZDataProperty<ZBaseGeom *[2]>::Save(ZDataProperty<ZBaseGeom *[2]> &self, ISerializerStream &stream, ZSerializableBase &object) {
    const char *name = self.m_Node.m_Name;
    ZBaseGeom **targets = object.*self.m_Offset;
    stream.BeginArray(stream.GetToken(name), 2);
    for (uint32 i = 0; i < 2; i++) {
        Exchanger<ZBaseGeom *>::Save(stream, name, targets[i]);
    }
    stream.EndArray();
}

// 0x00470c54: RTP::ZDataProperty<bool>::Load (40 bytes)
template void RTP::ZDataProperty<bool>::Load(ZDataProperty<bool> &, ISerializerStream &, ZSerializableBase &);

// 0x00470c7c: RTP::ZDataProperty<bool>::Save (40 bytes)
template void RTP::ZDataProperty<bool>::Save(ZDataProperty<bool> &, ISerializerStream &, ZSerializableBase &);

// 0x00470ca4: RTP::ZVirtualProperty<bool>::Load (136 bytes)
template void RTP::ZVirtualProperty<bool>::Load(ZVirtualProperty<bool> &, ISerializerStream &, ZSerializableBase &);

// 0x00470d2c: RTP::ZVirtualProperty<bool>::Save (132 bytes)
template void RTP::ZVirtualProperty<bool>::Save(ZVirtualProperty<bool> &, ISerializerStream &, ZSerializableBase &);

// 0x00470db0: RTP::ZVirtualEnumProperty<ESecurityZone_PATCH>::Load (184 bytes)
template void RTP::ZVirtualEnumProperty<ESecurityZone_PATCH>::Load(ZVirtualEnumProperty<ESecurityZone_PATCH> &, ISerializerStream &, ZSerializableBase &);

// 0x00470e68: RTP::ZVirtualEnumProperty<ESecurityZone_PATCH>::Save (164 bytes)
template void RTP::ZVirtualEnumProperty<ESecurityZone_PATCH>::Save(ZVirtualEnumProperty<ESecurityZone_PATCH> &, ISerializerStream &, ZSerializableBase &);

// 0x00470f0c: RTP::ZDataProperty<ZHM3ItemContainer*>::Load (140 bytes)
template void RTP::ZDataProperty<ZHM3ItemContainer *>::Load(ZDataProperty<ZHM3ItemContainer *> &, ISerializerStream &, ZSerializableBase &);

// 0x00470f98: RTP::ZDataProperty<ZHM3ItemContainer*>::Save (100 bytes)
template void RTP::ZDataProperty<ZHM3ItemContainer *>::Save(ZDataProperty<ZHM3ItemContainer *> &, ISerializerStream &, ZSerializableBase &);

// 0x00470ffc: RTP::ZDataProperty<ZHM3ItemTemplateWeapon*>::Load (140 bytes)
template void RTP::ZDataProperty<ZHM3ItemTemplateWeapon *>::Load(ZDataProperty<ZHM3ItemTemplateWeapon *> &, ISerializerStream &, ZSerializableBase &);

// 0x00471088: RTP::ZDataProperty<ZHM3ItemTemplateWeapon*>::Save (100 bytes)
template void RTP::ZDataProperty<ZHM3ItemTemplateWeapon *>::Save(ZDataProperty<ZHM3ItemTemplateWeapon *> &, ISerializerStream &, ZSerializableBase &);

// 0x004710ec: RTP::ZVirtualProperty<float [3]>::Load (256 bytes)
template void RTP::ZVirtualProperty<float[3]>::Load(ZVirtualProperty<float[3]> &, ISerializerStream &, ZSerializableBase &);

// 0x004711ec: RTP::ZVirtualProperty<float [3]>::Save (236 bytes)
template void RTP::ZVirtualProperty<float[3]>::Save(ZVirtualProperty<float[3]> &, ISerializerStream &, ZSerializableBase &);

// 0x004712d8: RTP::ZDataProperty<float [9]>::Load (172 bytes)
template void RTP::ZDataProperty<float[9]>::Load(ZDataProperty<float[9]> &, ISerializerStream &, ZSerializableBase &);

// 0x00471384: RTP::ZDataProperty<float [9]>::Save (172 bytes)
template void RTP::ZDataProperty<float[9]>::Save(ZDataProperty<float[9]> &, ISerializerStream &, ZSerializableBase &);

// 0x00471430: RTP::ZVirtualProperty<float [9]>::Load (256 bytes)
template void RTP::ZVirtualProperty<float[9]>::Load(ZVirtualProperty<float[9]> &, ISerializerStream &, ZSerializableBase &);

// 0x00471530: RTP::ZVirtualProperty<float [9]>::Save (236 bytes)
template void RTP::ZVirtualProperty<float[9]>::Save(ZVirtualProperty<float[9]> &, ISerializerStream &, ZSerializableBase &);

// 0x0047161c: RTP::ZDataProperty<REFTAB>::Load (40 bytes)
template <>
void RTP::ZDataProperty<REFTAB>::Load(ZDataProperty<REFTAB> &self, ISerializerStream &stream, ZSerializableBase &object) {
    Exchanger<REFTAB>::Load(stream, self.m_Node.m_Name, object.*self.m_Offset);
}

// 0x00471644: RTP::ZDataProperty<REFTAB>::Save (40 bytes)
template <>
void RTP::ZDataProperty<REFTAB>::Save(ZDataProperty<REFTAB> &self, ISerializerStream &stream, ZSerializableBase &object) {
    Exchanger<REFTAB>::Save(stream, self.m_Node.m_Name, object.*self.m_Offset);
}

// 0x0047166c: RTP::ZDataProperty<ZHM3Item* [3]>::Load (232 bytes)
template void RTP::ZDataProperty<ZHM3Item *[3]>::Load(ZDataProperty<ZHM3Item *[3]> &, ISerializerStream &, ZSerializableBase &);

// 0x00471754: RTP::ZDataProperty<ZHM3Item* [3]>::Save (204 bytes)
template void RTP::ZDataProperty<ZHM3Item*[3]>::Save(ZDataProperty<ZHM3Item*[3]> &, ISerializerStream &, ZSerializableBase &);

// 0x00471820: RTP::ZVirtualProperty<ZBitfield<EAnimMode> >::Load (140 bytes)
template void RTP::ZVirtualProperty<ZBitfield<EAnimMode> >::Load(ZVirtualProperty<ZBitfield<EAnimMode> > &, ISerializerStream &, ZSerializableBase &);

// 0x004718ac: RTP::ZVirtualProperty<ZBitfield<EAnimMode> >::Save (136 bytes)
template void RTP::ZVirtualProperty<ZBitfield<EAnimMode> >::Save(ZVirtualProperty<ZBitfield<EAnimMode> > &, ISerializerStream &, ZSerializableBase &);

// 0x00471934: RTP::ZDataProperty<ZStackArray<10, sConfiscatedSuitcase> >::Load (40 bytes)
template <>
void RTP::ZDataProperty<ZStackArray<10, sConfiscatedSuitcase> >::Load(ZDataProperty<ZStackArray<10, sConfiscatedSuitcase> > &self, ISerializerStream &stream, ZSerializableBase &object) {
    Exchanger<ZStackArray<10, sConfiscatedSuitcase> >::Load(stream, self.m_Node.m_Name, object.*self.m_Offset);
}

// 0x0047195c: RTP::ZDataProperty<ZStackArray<10, sConfiscatedSuitcase> >::Save (40 bytes)
template <>
void RTP::ZDataProperty<ZStackArray<10, sConfiscatedSuitcase> >::Save(ZDataProperty<ZStackArray<10, sConfiscatedSuitcase> > &self, ISerializerStream &stream, ZSerializableBase &object) {
    Exchanger<ZStackArray<10, sConfiscatedSuitcase> >::Save(stream, self.m_Node.m_Name, object.*self.m_Offset);
}

// 0x00471984: RTP::ZVirtualEnumProperty<EIconAlignment>::Load (184 bytes)
template void RTP::ZVirtualEnumProperty<EIconAlignment>::Load(ZVirtualEnumProperty<EIconAlignment> &, ISerializerStream &, ZSerializableBase &);

// 0x00471a3c: RTP::ZVirtualEnumProperty<EIconAlignment>::Save (164 bytes)
template void RTP::ZVirtualEnumProperty<EIconAlignment>::Save(ZVirtualEnumProperty<EIconAlignment> &, ISerializerStream &, ZSerializableBase &);

// 0x00471ae0: RTP::ZDataProperty<REFTAB32>::Load (40 bytes)
template <>
void RTP::ZDataProperty<REFTAB32>::Load(ZDataProperty<REFTAB32> &self, ISerializerStream &stream, ZSerializableBase &object) {
    Exchanger<REFTAB>::Load(stream, self.m_Node.m_Name, object.*self.m_Offset);
}

// 0x00471b08: RTP::ZDataProperty<REFTAB32>::Save (40 bytes)
template <>
void RTP::ZDataProperty<REFTAB32>::Save(ZDataProperty<REFTAB32> &self, ISerializerStream &stream, ZSerializableBase &object) {
    Exchanger<REFTAB>::Save(stream, self.m_Node.m_Name, object.*self.m_Offset);
}

// 0x00471b30: RTP::ZVirtualProperty<REFTAB32>::Load (160 bytes)
template<> void RTP::ZVirtualProperty<REFTAB32>::Load(ZVirtualProperty<REFTAB32> &self, ISerializerStream &stream, ZSerializableBase &object) {
    REFTAB32 data;
    const char *name = self.m_Node.m_Name;
    Exchanger<REFTAB>::Load(stream, name, data);
    (object.*self.m_Set)(data);
}

// 0x00471bd0: RTP::ZVirtualProperty<REFTAB32>::Save (160 bytes)
template<> void RTP::ZVirtualProperty<REFTAB32>::Save(ZVirtualProperty<REFTAB32> &self, ISerializerStream &stream, ZSerializableBase &object) {
    REFTAB32 data;
    (object.*self.m_Get)(data);
    Exchanger<REFTAB>::Save(stream, self.m_Node.m_Name, data);
}

// 0x00471c70: RTP::ZDataProperty<ZHM3HmAs*>::Load (140 bytes)
template void RTP::ZDataProperty<ZHM3HmAs *>::Load(ZDataProperty<ZHM3HmAs *> &, ISerializerStream &, ZSerializableBase &);

// 0x00471cfc: RTP::ZDataProperty<ZHM3HmAs*>::Save (100 bytes)
template void RTP::ZDataProperty<ZHM3HmAs*>::Save(ZDataProperty<ZHM3HmAs*> &, ISerializerStream &, ZSerializableBase &);

// 0x00471d60: RTP::ZDataProperty<ZLNKOBJ*>::Load (140 bytes)
template void RTP::ZDataProperty<ZLNKOBJ *>::Load(ZDataProperty<ZLNKOBJ *> &, ISerializerStream &, ZSerializableBase &);

// 0x00471dec: RTP::ZDataProperty<ZLNKOBJ*>::Save (100 bytes)
template void RTP::ZDataProperty<ZLNKOBJ *>::Save(ZDataProperty<ZLNKOBJ *> &, ISerializerStream &, ZSerializableBase &);

// 0x00471e50: RTP::ZDataProperty<float [8][4]>::Load (172 bytes)
template void RTP::ZDataProperty<float[8][4]>::Load(ZDataProperty<float[8][4]> &, ISerializerStream &, ZSerializableBase &);

// 0x00471efc: RTP::ZDataProperty<float [8][4]>::Save (172 bytes)
template void RTP::ZDataProperty<float[8][4]>::Save(ZDataProperty<float[8][4]> &, ISerializerStream &, ZSerializableBase &);

// 0x00471fa8: RTP::ZDataProperty<ZHM3Actor*>::Load (140 bytes)
template void RTP::ZDataProperty<ZHM3Actor *>::Load(ZDataProperty<ZHM3Actor *> &, ISerializerStream &, ZSerializableBase &);

// 0x00472034: RTP::ZDataProperty<ZHM3Actor*>::Save (100 bytes)
template void RTP::ZDataProperty<ZHM3Actor*>::Save(ZDataProperty<ZHM3Actor*> &, ISerializerStream &, ZSerializableBase &);

// 0x00472098: RTP::ZDataProperty<ZActorCommunication*>::Load (148 bytes)
template <>
void RTP::ZDataProperty<ZActorCommunication *>::Load(ZDataProperty<ZActorCommunication *> &self, ISerializerStream &stream, ZSerializableBase &object) {
    const char *name = self.m_Node.m_Name;
    ZActorCommunication **target = &(object.*self.m_Offset);
    REF ref;
    bool bSavedGame = stream.IsSavedGame();
    if (bSavedGame) {
        stream.Exchange(name, ref);
    } else {
        const char *path;
        stream.Exchange(name, path);
        ref = g_pEngineData->GetREFByName(path);
    }
    *target = static_cast<ZActorCommunication *>(ZEventBuffer::Instance().ConvEventRefToPtr(ref));
}

// 0x0047212c: RTP::ZDataProperty<ZActorCommunication*>::Save (72 bytes)
template <>
void RTP::ZDataProperty<ZActorCommunication *>::Save(ZDataProperty<ZActorCommunication *> &self, ISerializerStream &stream, ZSerializableBase &object) {
    const char *name = self.m_Node.m_Name;
    ZActorCommunication *target = object.*self.m_Offset;
    REF ref;
    if (target) {
        ref = target->m_Ref;
    } else {
        ref = 0;
    }
    stream.Exchange(name, ref);
}

// 0x00472174: RTP::ZDataProperty<unsigned int [64]>::Load (172 bytes)
template void RTP::ZDataProperty<unsigned int[64]>::Load(ZDataProperty<unsigned int[64]> &, ISerializerStream &, ZSerializableBase &);

// 0x00472220: RTP::ZDataProperty<unsigned int [64]>::Save (172 bytes)
template void RTP::ZDataProperty<unsigned int[64]>::Save(ZDataProperty<unsigned int[64]> &, ISerializerStream &, ZSerializableBase &);

// 0x004722cc: RTP::ZDataProperty<ZSHAPE*>::Load (140 bytes)
template void RTP::ZDataProperty<ZSHAPE *>::Load(ZDataProperty<ZSHAPE *> &, ISerializerStream &, ZSerializableBase &);

// 0x00472358: RTP::ZDataProperty<ZSHAPE*>::Save (100 bytes)
template void RTP::ZDataProperty<ZSHAPE*>::Save(ZDataProperty<ZSHAPE*> &, ISerializerStream &, ZSerializableBase &);

// 0x004723bc: RTP::ZDataProperty<float [2]>::Load (172 bytes)
template void RTP::ZDataProperty<float[2]>::Load(ZDataProperty<float[2]> &, ISerializerStream &, ZSerializableBase &);

// 0x00472468: RTP::ZDataProperty<float [2]>::Save (172 bytes)
template void RTP::ZDataProperty<float[2]>::Save(ZDataProperty<float[2]> &, ISerializerStream &, ZSerializableBase &);

// 0x00472514: RTP::ZDataProperty<ZAUDIOREF>::Load (40 bytes)
template void RTP::ZDataProperty<ZAUDIOREF>::Load(ZDataProperty<ZAUDIOREF> &, ISerializerStream &, ZSerializableBase &);

// 0x0047253c: RTP::ZDataProperty<ZAUDIOREF>::Save (40 bytes)
template void RTP::ZDataProperty<ZAUDIOREF>::Save(ZDataProperty<ZAUDIOREF> &, ISerializerStream &, ZSerializableBase &);

// 0x00472564: RTP::ZDataProperty<ZItemTemplateWeapon*>::Load (140 bytes)
template void RTP::ZDataProperty<ZItemTemplateWeapon *>::Load(ZDataProperty<ZItemTemplateWeapon *> &, ISerializerStream &, ZSerializableBase &);

// 0x004725f0: RTP::ZDataProperty<ZItemTemplateWeapon*>::Save (100 bytes)
template void RTP::ZDataProperty<ZItemTemplateWeapon *>::Save(ZDataProperty<ZItemTemplateWeapon *> &, ISerializerStream &, ZSerializableBase &);

// 0x00472654: RTP::ZDataProperty<float [12]>::Load (172 bytes)
template void RTP::ZDataProperty<float[12]>::Load(ZDataProperty<float[12]> &, ISerializerStream &, ZSerializableBase &);

// 0x00472700: RTP::ZDataProperty<float [12]>::Save (172 bytes)
template void RTP::ZDataProperty<float[12]>::Save(ZDataProperty<float[12]> &, ISerializerStream &, ZSerializableBase &);

// 0x004727ac: RTP::ZDataProperty<unsigned int [128]>::Load (172 bytes)
template void RTP::ZDataProperty<unsigned int[128]>::Load(ZDataProperty<unsigned int[128]> &, ISerializerStream &, ZSerializableBase &);

// 0x00472858: RTP::ZDataProperty<unsigned int [128]>::Save (172 bytes)
template void RTP::ZDataProperty<unsigned int[128]>::Save(ZDataProperty<unsigned int[128]> &, ISerializerStream &, ZSerializableBase &);

// 0x00472904: RTP::ZDataProperty<ZRawData>::Load (172 bytes)
template <>
void RTP::ZDataProperty<ZRawData>::Load(ZDataProperty<ZRawData> &self, ISerializerStream &stream, ZSerializableBase &object) {
    ZRawData *target = &(object.*self.m_Offset);
    uint32 size;
    stream.ExchangeContainer(stream.GetToken(self.m_Node.m_Name), size);
    target->m_Size = size;
    if (size) {
        target->m_Data = new char[size];
    } else {
        target->m_Data = 0;
    }
    if (size) {
        stream.ExchangeRaw(ZToken::Void, target->m_Data, size);
    }
}

// 0x004729b0: RTP::ZDataProperty<ZRawData>::Save (12 bytes)
template <>
void RTP::ZDataProperty<ZRawData>::Save(ZDataProperty<ZRawData> &, ISerializerStream &, ZSerializableBase &) {
    ZDebugBreak();
}

// 0x004729bc: RTP::ZVirtualProperty<ZRawData>::Load (260 bytes)
template <>
void RTP::ZVirtualProperty<ZRawData>::Load(ZVirtualProperty<ZRawData> &self, ISerializerStream &stream, ZSerializableBase &object) {
    ZRawData data;
    const char *name = self.m_Node.m_Name;
    uint32 size;
    stream.ExchangeContainer(stream.GetToken(name), size);
    data.m_Size = size;
    if (size) {
        data.m_Data = new char[size];
    } else {
        data.m_Data = 0;
    }
    if (size) {
        stream.ExchangeRaw(ZToken::Void, data.m_Data, size);
    }
    (object.*self.m_Set)(data);
}

// 0x00472ac0: RTP::ZVirtualProperty<ZRawData>::Save (108 bytes)
template <>
void RTP::ZVirtualProperty<ZRawData>::Save(ZVirtualProperty<ZRawData> &self, ISerializerStream &, ZSerializableBase &object) {
    ZRawData value;
    (object.*self.m_Get)(value);
    ZDebugBreak();
}

// 0x00472b2c: RTP::ZDataProperty<ZAnimVariationHandle>::Load (64 bytes)
template <>
void RTP::ZDataProperty<ZAnimVariationHandle>::Load(ZDataProperty<ZAnimVariationHandle> &self, ISerializerStream &stream, ZSerializableBase &object) {
    ZAnimVariationHandle &handle = object.*self.m_Offset;
    uint16 index;
    stream.Exchange(self.m_Node.m_Name, index);
    handle.iIndex = index;
}

// 0x00472b6c: RTP::ZDataProperty<ZAnimVariationHandle>::Save (100 bytes)
template <>
void RTP::ZDataProperty<ZAnimVariationHandle>::Save(ZDataProperty<ZAnimVariationHandle> &self, ISerializerStream &stream, ZSerializableBase &object) {
    const char *name = self.m_Node.m_Name;
    ZAnimVariationHandle &handle = object.*self.m_Offset;
    bool bSavedGame = stream.IsSavedGame();
    if (bSavedGame) {
        uint16 index = handle.iIndex;
        stream.Exchange(name, index);
    } else {
        ZDebugBreak();
    }
}

// 0x00472bd0: RTP::ZDataProperty<ZAction*>::Load (148 bytes)
template <>
void RTP::ZDataProperty<ZAction *>::Load(ZDataProperty<ZAction *> &self, ISerializerStream &stream, ZSerializableBase &object) {
    const char *name = self.m_Node.m_Name;
    ZAction **target = &(object.*self.m_Offset);
    REF ref;
    bool bSavedGame = stream.IsSavedGame();
    if (bSavedGame) {
        stream.Exchange(name, ref);
    } else {
        const char *path;
        stream.Exchange(name, path);
        ref = g_pEngineData->GetREFByName(path);
    }
    *target = static_cast<ZAction *>(ZEventBuffer::Instance().ConvEventRefToPtr(ref));
}

// 0x00472c64: RTP::ZDataProperty<ZAction*>::Save (72 bytes)
template <>
void RTP::ZDataProperty<ZAction *>::Save(ZDataProperty<ZAction *> &self, ISerializerStream &stream, ZSerializableBase &object) {
    const char *name = self.m_Node.m_Name;
    ZAction *target = object.*self.m_Offset;
    REF ref;
    if (target) {
        ref = target->m_Ref;
    } else {
        ref = 0;
    }
    stream.Exchange(name, ref);
}

// 0x00472cac: RTP::ZVirtualProperty<unsigned int>::Load (136 bytes)
template void RTP::ZVirtualProperty<unsigned int>::Load(ZVirtualProperty<unsigned int> &, ISerializerStream &, ZSerializableBase &);

// 0x00472d34: RTP::ZVirtualProperty<unsigned int>::Save (132 bytes)
template void RTP::ZVirtualProperty<unsigned int>::Save(ZVirtualProperty<unsigned int> &, ISerializerStream &, ZSerializableBase &);

// 0x00472db8: RTP::ZDataProperty<ZBitfield<ITEMSTATE> >::Load (40 bytes)
template void RTP::ZDataProperty<ZBitfield<ITEMSTATE> >::Load(ZDataProperty<ZBitfield<ITEMSTATE> > &, ISerializerStream &, ZSerializableBase &);

// 0x00472de0: RTP::ZDataProperty<ZBitfield<ITEMSTATE> >::Save (40 bytes)
template void RTP::ZDataProperty<ZBitfield<ITEMSTATE> >::Save(ZDataProperty<ZBitfield<ITEMSTATE> > &, ISerializerStream &, ZSerializableBase &);

// 0x00472e08: RTP::ZDataProperty<ZFILENAME>::Load (40 bytes)
template <>
void RTP::ZDataProperty<ZFILENAME>::Load(ZDataProperty<ZFILENAME> &self, ISerializerStream &stream, ZSerializableBase &object) {
    LoadConstString(stream, self.m_Node.m_Name, object.*self.m_Offset);
}

// 0x00472e30: RTP::ZDataProperty<ZFILENAME>::Save (40 bytes)
template <>
void RTP::ZDataProperty<ZFILENAME>::Save(ZDataProperty<ZFILENAME> &self, ISerializerStream &stream, ZSerializableBase &object) {
    SaveConstString(stream, self.m_Node.m_Name, object.*self.m_Offset);
}

// 0x00472e58: RTP::ZVirtualProperty<ZFILENAME>::Load (216 bytes)
void RTP::ZVirtualProperty<ZFILENAME>::Load(ZVirtualProperty<ZFILENAME> &self, ISerializerStream &stream, ZSerializableBase &object) {
    ZRTString data;
    const char *name = self.m_Node.m_Name;
    LoadConstString(stream, name, data);
    (object.*self.m_Set)(data);
}

// 0x00472f30: RTP::ZVirtualProperty<ZFILENAME>::Save (212 bytes)
void RTP::ZVirtualProperty<ZFILENAME>::Save(ZVirtualProperty<ZFILENAME> &self, ISerializerStream &stream, ZSerializableBase &object) {
    ZRTString data;
    (object.*self.m_Get)(data);
    SaveConstString(stream, self.m_Node.m_Name, data);
}

// 0x00473004: RTP::ZDataProperty<ZBitfield<ESecurityZone> >::Load (40 bytes)
template void RTP::ZDataProperty<ZBitfield<ESecurityZone> >::Load(ZDataProperty<ZBitfield<ESecurityZone> > &, ISerializerStream &, ZSerializableBase &);

// 0x0047302c: RTP::ZDataProperty<ZBitfield<ESecurityZone> >::Save (40 bytes)
template void RTP::ZDataProperty<ZBitfield<ESecurityZone> >::Save(ZDataProperty<ZBitfield<ESecurityZone> > &, ISerializerStream &, ZSerializableBase &);

// 0x00473054: RTP::ZDataProperty<ZSimpleArray<ZCutSequenceListSequence> >::Load (40 bytes)
template <>
void RTP::ZDataProperty<ZSimpleArray<ZCutSequenceListSequence> >::Load(ZDataProperty<ZSimpleArray<ZCutSequenceListSequence> > &self, ISerializerStream &stream, ZSerializableBase &object) {
    Exchanger<ZSimpleArray<ZCutSequenceListSequence> >::Load(stream, self.m_Node.m_Name, object.*self.m_Offset);
}

// 0x0047307c: RTP::ZDataProperty<ZSimpleArray<ZCutSequenceListSequence> >::Save (40 bytes)
template <>
void RTP::ZDataProperty<ZSimpleArray<ZCutSequenceListSequence> >::Save(ZDataProperty<ZSimpleArray<ZCutSequenceListSequence> > &self, ISerializerStream &stream, ZSerializableBase &object) {
    Exchanger<ZSimpleArray<ZCutSequenceListSequence> >::Save(stream, self.m_Node.m_Name, object.*self.m_Offset);
}

// 0x004730a4: RTP::ZDataProperty<ZBaseGeom*>::Load (148 bytes)
template <>
void RTP::ZDataProperty<ZBaseGeom *>::Load(ZDataProperty<ZBaseGeom *> &self, ISerializerStream &stream, ZSerializableBase &object) {
    const char *name = self.m_Node.m_Name;
    ZBaseGeom **target = &(object.*self.m_Offset);
    REF ref;
    bool bSavedGame = stream.IsSavedGame();
    if (bSavedGame) {
        stream.Exchange(name, ref);
    } else {
        const char *path;
        stream.Exchange(name, path);
        ref = g_pEngineData->GetREFByName(path);
    }
    *target = ZGeomBuffer::m_Instance->GeomRefToBasePtr(ref);
}

// 0x00473138: RTP::ZDataProperty<ZBaseGeom*>::Save (104 bytes)
template <>
void RTP::ZDataProperty<ZBaseGeom *>::Save(ZDataProperty<ZBaseGeom *> &self, ISerializerStream &stream, ZSerializableBase &object) {
    const char *name = self.m_Node.m_Name;
    ZBaseGeom *baseGeom = object.*self.m_Offset;
    REF ref;
    if (baseGeom) {
        ref = ZGeomBuffer::m_Instance->GeomPtrToRef(baseGeom);
    } else {
        ref = 0;
    }
    stream.Exchange(name, ref);
}

// 0x004731a0: RTP::ZDataProperty<ZGEOMREF [64]>::Load (172 bytes)
template <>
void RTP::ZDataProperty<ZGEOMREF[64]>::Load(ZDataProperty<ZGEOMREF[64]> &self, ISerializerStream &stream, ZSerializableBase &object) {
    const char *name = self.m_Node.m_Name;
    REF *elements = object.*self.m_Offset;
    stream.BeginArray(stream.GetToken(name), 64);
    for (uint32 i = 0; i < 64; i++) {
        stream.Exchange(name, elements[i]);
    }
    stream.EndArray();
}

// 0x0047324c: RTP::ZDataProperty<ZGEOMREF [64]>::Save (172 bytes)
template <>
void RTP::ZDataProperty<ZGEOMREF[64]>::Save(ZDataProperty<ZGEOMREF[64]> &self, ISerializerStream &stream, ZSerializableBase &object) {
    const char *name = self.m_Node.m_Name;
    REF *elements = object.*self.m_Offset;
    stream.BeginArray(stream.GetToken(name), 64);
    for (uint32 i = 0; i < 64; i++) {
        stream.Exchange(name, elements[i]);
    }
    stream.EndArray();
}

// 0x004732f8: RTP::Exchanger<ZStackArray<5, float> >::Load (132 bytes)
template void RTP::Exchanger<ZStackArray<5, float> >::Load(ISerializerStream &, const char *, ZStackArray<5, float> &);

// 0x0047337c: RTP::Exchanger<ZStackArray<5, float> >::Save (148 bytes)
template <>
void RTP::Exchanger<ZStackArray<5, float> >::Save(ISerializerStream &stream, const char *, ZStackArray<5, float> &data) {
    ZToken token = ZToken::Void;
    uint32 size = data.m_lNrEntries;
    stream.ExchangeContainer(token, size);
    for (uint32 i = 0; i < size; i++) {
        stream.Exchange(static_cast<const char *>(0), data.m_Array[i]);
    }
}

// 0x00473410: ISerializerStream::Exchange<ZHM3CameraColi> (72 bytes)
template <>
void ISerializerStream::Exchange<ZHM3CameraColi>(const char *name, ZHM3CameraColi &data) {
    ZToken token;
    token = GetToken(name);
    Exchange(token, data);
}

// 0x00473458: RTP::Exchanger<ZStackArray<50, sRequest> >::Load (144 bytes)
template <>
void RTP::Exchanger<ZStackArray<50, sRequest> >::Load(ISerializerStream &stream, const char *, ZStackArray<50, sRequest> &data) {
    uint32 size;
    stream.ExchangeContainer(ZToken::Void, size);
    data.m_lNrEntries = size;
    for (uint32 i = 0; i < size; i++) {
        LoadSerializable(data.m_Array[i], sRequest::Info, stream);
    }
}

// 0x004734e8: RTP::Exchanger<ZStackArray<50, sRequest> >::Save (148 bytes)
template <>
void RTP::Exchanger<ZStackArray<50, sRequest> >::Save(ISerializerStream &stream, const char *, ZStackArray<50, sRequest> &data) {
    ZToken token = ZToken::Void;
    uint32 size = data.m_lNrEntries;
    stream.ExchangeContainer(token, size);
    for (uint32 i = 0; i < size; i++) {
        SaveSerializable(data.m_Array[i], sRequest::Info, stream);
    }
}

// 0x0047357c: RTP::Exchanger<ZArray<SPartyEntity> >::Load (220 bytes)
template <>
void RTP::Exchanger<ZArray<SPartyEntity> >::Load(ISerializerStream &stream, const char *, ZArray<SPartyEntity> &data) {
    uint32 size;
    stream.ExchangeContainer(ZToken::Void, size);
    const uint32 nrEntries = size;
    data.Cleanup();
    data.Setup(nrEntries);
    for (uint32 i = 0; i < size; i++) {
        LoadSerializable(data.Get(i), SPartyEntity::Info, stream);
    }
}

// 0x00473658: RTP::Exchanger<ZArray<SPartyEntity> >::Save (204 bytes)
template <>
void RTP::Exchanger<ZArray<SPartyEntity> >::Save(ISerializerStream &stream, const char *, ZArray<SPartyEntity> &data) {
    ZToken token = ZToken::Void;
    uint32 size = data.GetSize();
    stream.ExchangeContainer(token, size);
    for (uint32 i = 0; i < size; i++) {
        SaveSerializable(data.Get(i), SPartyEntity::Info, stream);
    }
}

// 0x00473724: ISerializerStream::Exchange<ZHM3CameraSpring> (72 bytes)
template <>
void ISerializerStream::Exchange<ZHM3CameraSpring>(const char *name, ZHM3CameraSpring &data) {
    ZToken token;
    token = GetToken(name);
    Exchange(token, data);
}

// 0x0047376c: RTP::Exchanger<ZStackArray<3, ZHM3ItemBomb*> >::Load (224 bytes)
template <>
void RTP::Exchanger<ZStackArray<3, ZHM3ItemBomb *> >::Load(ISerializerStream &stream, const char *, ZStackArray<3, ZHM3ItemBomb *> &data) {
    uint32 size;
    stream.ExchangeContainer(ZToken::Void, size);
    data.m_lNrEntries = size;
    for (uint32 i = 0; i < size; i++) {
        REF ref;
        bool bSavedGame = stream.IsSavedGame();
        if (bSavedGame) {
            stream.Exchange(static_cast<const char *>(0), ref);
        } else {
            const char *path;
            stream.Exchange(static_cast<const char *>(0), path);
            ref = g_pEngineData->GetREFByName(path);
        }
        data.m_Array[i] = static_cast<ZHM3ItemBomb *>(ZGEOM::RefToPtr(ref));
    }
}

// 0x0047384c: RTP::Exchanger<ZStackArray<3, ZHM3ItemBomb*> >::Save (180 bytes)
template <>
void RTP::Exchanger<ZStackArray<3, ZHM3ItemBomb *> >::Save(ISerializerStream &stream, const char *, ZStackArray<3, ZHM3ItemBomb *> &data) {
    ZToken token = ZToken::Void;
    uint32 size = data.m_lNrEntries;
    stream.ExchangeContainer(token, size);
    for (uint32 i = 0; i < size; i++) {
        REF ref;
        if (data.m_Array[i]) {
            ref = data.m_Array[i]->GetRef();
        } else {
            ref = 0;
        }
        stream.Exchange(static_cast<const char *>(0), ref);
    }
}

// 0x00473900: RTP::Exchanger<ZArray<SPartyWaypoint> >::Load (220 bytes)
template <>
void RTP::Exchanger<ZArray<SPartyWaypoint> >::Load(ISerializerStream &stream, const char *, ZArray<SPartyWaypoint> &data) {
    uint32 size;
    stream.ExchangeContainer(ZToken::Void, size);
    const uint32 nrEntries = size;
    data.Cleanup();
    data.Setup(nrEntries);
    for (uint32 i = 0; i < size; i++) {
        LoadSerializable(data.Get(i), SPartyWaypoint::Info, stream);
    }
}

// 0x004739dc: RTP::Exchanger<ZArray<SPartyWaypoint> >::Save (204 bytes)
template <>
void RTP::Exchanger<ZArray<SPartyWaypoint> >::Save(ISerializerStream &stream, const char *, ZArray<SPartyWaypoint> &data) {
    ZToken token = ZToken::Void;
    uint32 size = data.GetSize();
    stream.ExchangeContainer(token, size);
    for (uint32 i = 0; i < size; i++) {
        SaveSerializable(data.Get(i), SPartyWaypoint::Info, stream);
    }
}

// 0x00473aa8: RTP::Exchanger<ZStackArray<10, SDualWeapons> >::Load (144 bytes)
template <>
void RTP::Exchanger<ZStackArray<10, SDualWeapons> >::Load(ISerializerStream &stream, const char *, ZStackArray<10, SDualWeapons> &data) {
    uint32 size;
    stream.ExchangeContainer(ZToken::Void, size);
    data.m_lNrEntries = size;
    for (uint32 i = 0; i < size; i++) {
        LoadSerializable(data.m_Array[i], SDualWeapons::Info, stream);
    }
}

// 0x00473b38: RTP::Exchanger<ZStackArray<10, SDualWeapons> >::Save (148 bytes)
template <>
void RTP::Exchanger<ZStackArray<10, SDualWeapons> >::Save(ISerializerStream &stream, const char *, ZStackArray<10, SDualWeapons> &data) {
    ZToken token = ZToken::Void;
    uint32 size = data.m_lNrEntries;
    stream.ExchangeContainer(token, size);
    for (uint32 i = 0; i < size; i++) {
        SaveSerializable(data.m_Array[i], SDualWeapons::Info, stream);
    }
}

// 0x00473bcc: RTP::Exchanger<ZStackArray<10, sFollower> >::Load (144 bytes)
template <>
void RTP::Exchanger<ZStackArray<10, sFollower> >::Load(ISerializerStream &stream, const char *, ZStackArray<10, sFollower> &data) {
    uint32 size;
    stream.ExchangeContainer(ZToken::Void, size);
    data.m_lNrEntries = size;
    for (uint32 i = 0; i < size; i++) {
        LoadSerializable(data.m_Array[i], sFollower::Info, stream);
    }
}

// 0x00473c5c: RTP::Exchanger<ZStackArray<10, sFollower> >::Save (148 bytes)
template <>
void RTP::Exchanger<ZStackArray<10, sFollower> >::Save(ISerializerStream &stream, const char *, ZStackArray<10, sFollower> &data) {
    ZToken token = ZToken::Void;
    uint32 size = data.m_lNrEntries;
    stream.ExchangeContainer(token, size);
    for (uint32 i = 0; i < size; i++) {
        SaveSerializable(data.m_Array[i], sFollower::Info, stream);
    }
}

// 0x00473cf0: ISerializerStream::Exchange<ZBitfield<WEAPONOPERATION> > (92 bytes)
template <>
void ISerializerStream::Exchange<ZBitfield<WEAPONOPERATION> >(const char *name, ZBitfield<WEAPONOPERATION> &data) {
    ZToken token;
    token = GetToken(name);
    ExchangeBitfield(token, data, GetEnumInfo<WEAPONOPERATION>());
}

// 0x00473d4c: ISerializerStream::Exchange<CRequestElevatorManager> (72 bytes)
template <>
void ISerializerStream::Exchange<CRequestElevatorManager>(const char *name, CRequestElevatorManager &data) {
    ZToken token;
    token = GetToken(name);
    Exchange(token, data);
}

// 0x00473d94: RTP::Exchanger<ZStackArray<64, sElevCell> >::Load (136 bytes)
template <>
void RTP::Exchanger<ZStackArray<64, sElevCell> >::Load(ISerializerStream &stream, const char *, ZStackArray<64, sElevCell> &data) {
    uint32 size;
    stream.ExchangeContainer(ZToken::Void, size);
    data.m_lNrEntries = size;
    for (uint32 i = 0; i < size; i++) {
        LoadSerializable(data.m_Array[i], sElevCell::Info, stream);
    }
}

// 0x00473e1c: RTP::Exchanger<ZStackArray<64, sElevCell> >::Save (152 bytes)
template <>
void RTP::Exchanger<ZStackArray<64, sElevCell> >::Save(ISerializerStream &stream, const char *, ZStackArray<64, sElevCell> &data) {
    ZToken token = ZToken::Void;
    uint32 size = data.m_lNrEntries;
    stream.ExchangeContainer(token, size);
    for (uint32 i = 0; i < size; i++) {
        SaveSerializable(data.m_Array[i], sElevCell::Info, stream);
    }
}

// 0x00473eb4: RTP::Exchanger<ZStackArray<20, unsigned int> >::Load (132 bytes)
template void RTP::Exchanger<ZStackArray<20, unsigned int> >::Load(ISerializerStream &, const char *, ZStackArray<20, unsigned int> &);

// 0x00473f38: RTP::Exchanger<ZStackArray<20, unsigned int> >::Save (148 bytes)
template <>
void RTP::Exchanger<ZStackArray<20, unsigned int> >::Save(ISerializerStream &stream, const char *, ZStackArray<20, unsigned int> &data) {
    ZToken token = ZToken::Void;
    uint32 size = data.m_lNrEntries;
    stream.ExchangeContainer(token, size);
    for (uint32 i = 0; i < size; i++) {
        stream.Exchange(static_cast<const char *>(0), data.m_Array[i]);
    }
}

// 0x00473fcc: ISerializerStream::Exchange<ZBitfield<EAnimMode> > (92 bytes)
template <>
void ISerializerStream::Exchange<ZBitfield<EAnimMode> >(const char *name, ZBitfield<EAnimMode> &data) {
    ZToken token;
    token = GetToken(name);
    ExchangeBitfield(token, data, GetEnumInfo<EAnimMode>());
}

// 0x00474028: RTP::Exchanger<ZStackArray<10, sConfiscatedSuitcase> >::Load (144 bytes)
template <>
void RTP::Exchanger<ZStackArray<10, sConfiscatedSuitcase> >::Load(ISerializerStream &stream, const char *, ZStackArray<10, sConfiscatedSuitcase> &data) {
    uint32 size;
    stream.ExchangeContainer(ZToken::Void, size);
    data.m_lNrEntries = size;
    for (uint32 i = 0; i < size; i++) {
        LoadSerializable(data.m_Array[i], sConfiscatedSuitcase::Info, stream);
    }
}

// 0x004740b8: RTP::Exchanger<ZStackArray<10, sConfiscatedSuitcase> >::Save (148 bytes)
template <>
void RTP::Exchanger<ZStackArray<10, sConfiscatedSuitcase> >::Save(ISerializerStream &stream, const char *, ZStackArray<10, sConfiscatedSuitcase> &data) {
    ZToken token = ZToken::Void;
    uint32 size = data.m_lNrEntries;
    stream.ExchangeContainer(token, size);
    for (uint32 i = 0; i < size; i++) {
        SaveSerializable(data.m_Array[i], sConfiscatedSuitcase::Info, stream);
    }
}

// 0x0047414c: ISerializerStream::Exchange<ZBitfield<ITEMSTATE> > (92 bytes)
template <>
void ISerializerStream::Exchange<ZBitfield<ITEMSTATE> >(const char *name, ZBitfield<ITEMSTATE> &data) {
    ZToken token;
    token = GetToken(name);
    ExchangeBitfield(token, data, GetEnumInfo<ITEMSTATE>());
}

// 0x004741a8: ISerializerStream::Exchange<ZBitfield<ESecurityZone> > (92 bytes)
template <>
void ISerializerStream::Exchange<ZBitfield<ESecurityZone> >(const char *name, ZBitfield<ESecurityZone> &data) {
    ZToken token;
    token = GetToken(name);
    ExchangeBitfield(token, data, GetEnumInfo<ESecurityZone>());
}

// 0x00474204: RTP::Exchanger<ZSimpleArray<ZCutSequenceListSequence> >::Load (148 bytes)
template <>
void RTP::Exchanger<ZSimpleArray<ZCutSequenceListSequence> >::Load(ISerializerStream &stream, const char *, ZSimpleArray<ZCutSequenceListSequence> &data) {
    uint32 size;
    stream.ExchangeContainer(ZToken::Void, size);
    data.Reset(size);
    for (uint32 i = 0; i < size; i++) {
        LoadSerializable(data.Begin()[i], ZCutSequenceListSequence::Info, stream);
    }
}

// 0x00474298: RTP::Exchanger<ZSimpleArray<ZCutSequenceListSequence> >::Save (144 bytes)
template <>
void RTP::Exchanger<ZSimpleArray<ZCutSequenceListSequence> >::Save(ISerializerStream &stream, const char *, ZSimpleArray<ZCutSequenceListSequence> &data) {
    ZToken token = ZToken::Void;
    uint32 size = data.GetSize();
    stream.ExchangeContainer(token, size);
    for (uint32 i = 0; i < size; i++) {
        SaveSerializable(data.Begin()[i], ZCutSequenceListSequence::Info, stream);
    }
}

// 0x00474328: ISerializerStream::Exchange<ZHM3CameraColi> (100 bytes)
template <>
void ISerializerStream::Exchange<ZHM3CameraColi>(ZToken token, ZHM3CameraColi &data) {
    ExchangeHeader(token, PT_Object);
    ExchangeData(data);
    ExchangeFooter(PT_Object);
}

// 0x0047438c: ISerializerStream::Exchange<ZHM3CameraSpring> (100 bytes)
template <>
void ISerializerStream::Exchange<ZHM3CameraSpring>(ZToken token, ZHM3CameraSpring &data) {
    ExchangeHeader(token, PT_Object);
    ExchangeData(data);
    ExchangeFooter(PT_Object);
}

// 0x004743f0: ISerializerStream::Exchange<CRequestElevatorManager> (100 bytes)
template <>
void ISerializerStream::Exchange<CRequestElevatorManager>(ZToken token, CRequestElevatorManager &data) {
    ExchangeHeader(token, PT_Object);
    ExchangeData(data);
    ExchangeFooter(PT_Object);
}

// 0x00474454: ZHM3ItemTemplateWeapon::GetClipParticle (12 bytes)
void ZHM3ItemTemplateWeapon::GetClipParticle(REF &rRef) {
    ZDebugBreak();
}

// 0x00474460: ZHM3ItemTemplateWeapon::SetClipParticle (44 bytes)
void ZHM3ItemTemplateWeapon::SetClipParticle(const REF &rRef) {
    m_pClipParticleControl = static_cast<ZHM3ClipParticleControl *>(ZGEOM::RefToPtr(rRef));
}

// 0x0047448c: ZHM3ItemTemplateWeapon::GetFireShellParticle (12 bytes)
void ZHM3ItemTemplateWeapon::GetFireShellParticle(REF &rRef) {
    ZDebugBreak();
}

// 0x00474498: ZHM3ItemTemplateWeapon::SetFireShellParticle (44 bytes)
void ZHM3ItemTemplateWeapon::SetFireShellParticle(const REF &rRef) {
    m_pFireShellParticleControl = static_cast<ZHM3ClipParticleControl *>(ZGEOM::RefToPtr(rRef));
}

// 0x004744c4: ZHM3ItemWeaponCustomTemplate::GetLargeClipParticle (12 bytes)
void ZHM3ItemWeaponCustomTemplate::GetLargeClipParticle(REF &rRef) {
    ZDebugBreak();
}

// 0x004744d0: ZHM3ItemWeaponCustomTemplate::SetLargeClipParticle (44 bytes)
void ZHM3ItemWeaponCustomTemplate::SetLargeClipParticle(const REF &rRef) {
    m_pLargeClipParticleControl = static_cast<ZHM3ClipParticleControl *>(ZGEOM::RefToPtr(rRef));
}

// 0x004744fc: ZHM3ItemWeaponCustomTemplate::GetShellParticle (12 bytes)
void ZHM3ItemWeaponCustomTemplate::GetShellParticle(REF &rRef) {
    ZDebugBreak();
}

// 0x00474508: ZHM3ItemWeaponCustomTemplate::SetShellParticle (44 bytes)
void ZHM3ItemWeaponCustomTemplate::SetShellParticle(const REF &rRef) {
    m_pShellParticleControl = static_cast<ZHM3ClipParticleControl *>(ZGEOM::RefToPtr(rRef));
}

// 0x00474534: ZHM3WeaponScope::GetScopeOverlay (12 bytes)
void ZHM3WeaponScope::GetScopeOverlay(REF &rRef) {
    ZDebugBreak();
}

// 0x00474540: ZHM3WeaponScope::SetScopeOverlay (44 bytes)
void ZHM3WeaponScope::SetScopeOverlay(const REF &rRef) {
    m_pScopeOverlay = ref_cast<ZGROUP>(rRef);
}

// 0x0047456c: ZHM3WeaponScope::GetUpgradeScopeOverlay1 (12 bytes)
void ZHM3WeaponScope::GetUpgradeScopeOverlay1(REF &rRef) {
    ZDebugBreak();
}

// 0x00474578: ZHM3WeaponScope::SetUpgradeScopeOverlay1 (44 bytes)
void ZHM3WeaponScope::SetUpgradeScopeOverlay1(const REF &rRef) {
    m_pUpgradeScopeOverlay1 = ref_cast<ZGROUP>(rRef);
}

// 0x004745a4: ZHM3WeaponScope::GetUpgradeScopeOverlay2 (12 bytes)
void ZHM3WeaponScope::GetUpgradeScopeOverlay2(REF &rRef) {
    ZDebugBreak();
}

// 0x004745b0: ZHM3WeaponScope::SetUpgradeScopeOverlay2 (44 bytes)
void ZHM3WeaponScope::SetUpgradeScopeOverlay2(const REF &rRef) {
    m_pUpgradeScopeOverlay2 = ref_cast<ZGROUP>(rRef);
}

// 0x004745dc: ZHM3WeaponScope::GetRedDotSightScopeOverlay (12 bytes)
void ZHM3WeaponScope::GetRedDotSightScopeOverlay(REF &rRef) {
    ZDebugBreak();
}

// 0x004745e8: ZHM3WeaponScope::SetRedDotSightScopeOverlay (44 bytes)
void ZHM3WeaponScope::SetRedDotSightScopeOverlay(const REF &rRef) {
    m_pRedDotSightOverlay = ref_cast<ZGROUP>(rRef);
}

// 0x00474614: ZFriskBox::GetscaleX (12 bytes)
void ZFriskBox::GetscaleX(float &v) {
    v = m_vScale[0];
}

// 0x00474620: ZFriskBox::SetscaleX (12 bytes)
void ZFriskBox::SetscaleX(const float &v) {
    m_vScale[0] = v;
}

// 0x0047462c: ZFriskBox::GetscaleY (12 bytes)
void ZFriskBox::GetscaleY(float &v) {
    v = m_vScale[1];
}

// 0x00474638: ZFriskBox::SetscaleY (12 bytes)
void ZFriskBox::SetscaleY(const float &v) {
    m_vScale[1] = v;
}

// 0x00474644: ZFriskBox::GetscaleZ (12 bytes)
void ZFriskBox::GetscaleZ(float &v) {
    v = m_vScale[2];
}

// 0x00474650: ZFriskBox::SetscaleZ (12 bytes)
void ZFriskBox::SetscaleZ(const float &v) {
    m_vScale[2] = v;
}

// 0x0047465c: ZFriskBox::GetEnableSurrendWeapon (20 bytes)
void ZFriskBox::GetEnableSurrendWeapon(bool &b) {
    b = m_bEnableSurrendWeapon;
}

// 0x00474670: ZFriskBox::SetEnableSurrendWeapon (36 bytes)
void ZFriskBox::SetEnableSurrendWeapon(const bool &b) {
    m_bEnableSurrendWeapon = b;
}

// 0x00474694: ZFriskBox::GetEnablePickupWeaponsItems (20 bytes)
void ZFriskBox::GetEnablePickupWeaponsItems(bool &b) {
    b = m_bEnablePickupWeaponsItems;
}

// 0x004746a8: ZFriskBox::SetEnablePickupWeaponsItems (36 bytes)
void ZFriskBox::SetEnablePickupWeaponsItems(const bool &b) {
    m_bEnablePickupWeaponsItems = b;
}

// 0x004746cc: RTP::Exchanger<REFTAB>::Save (264 bytes)
template <>
void RTP::Exchanger<REFTAB>::Save(ISerializerStream &stream, const char *name, REFTAB &reftab) {
    bool bSavedGame = stream.IsSavedGame();
    if (bSavedGame) {
        uint32 size = reftab.Count();
        ZToken token = stream.GetToken(name);
        stream.ExchangeContainer(token, size);
        const uint32 item_size = reftab.GetEleSize() * sizeof(REF);
        RefRun run;
        reftab.RunInitNxtRef(&run);
        REF *item_ptr = reftab.RunNxtRefPtr(&run);
        while (item_ptr != 0) {
            stream.ExchangeRaw(ZToken::Void, item_ptr, item_size);
            item_ptr = reftab.RunNxtRefPtr(&run);
        }
    } else {
        ZDebugBreak();
    }
}

// 0x004747d4: RTP::Exchanger<REFTAB>::Load (400 bytes)
template <>
void RTP::Exchanger<REFTAB>::Load(ISerializerStream &stream, const char *name, REFTAB &reftab) {
    uint32 size;
    ZToken token = stream.GetToken(name);
    stream.ExchangeContainer(token, size);
    reftab.Clear();
    bool bSavedGame = stream.IsSavedGame();
    if (bSavedGame) {
        const uint32 item_size = reftab.GetEleSize() * sizeof(REF);
        uint8 item[item_size];
        uint32 i = size;
        for (i--; i != static_cast<uint32>(-1); i--) {
            REF *item_ptr = reftab.Add(0) - 1;
            stream.ExchangeRaw(ZToken::Void, item_ptr, item_size);
        }
    } else {
        uint32 i = size;
        for (i--; i != static_cast<uint32>(-1); i--) {
            const char *id;
            stream.Exchange(ZToken::Void, id);
            reftab.Add(g_pEngineData->GetREFByName(id));
        }
    }
}

// 0x00474964: RTP::Exchanger<REFTAB*>::Save (372 bytes)
template <>
void RTP::Exchanger<REFTAB *>::Save(ISerializerStream &stream, const char *name, REFTAB *&reftab) {
    bool bSavedGame = stream.IsSavedGame();
    if (bSavedGame) {
        uint32 size;
        if (reftab) {
            size = reftab->Count();
        } else {
            size = 0;
        }
        ZToken token = stream.GetToken(name);
        uint32 &sizeRef = size;
        stream.ExchangeContainer(token, sizeRef);
        if (size == 0) {
            return;
        }
        uint32 pool_size = reftab->PoolSize();
        stream.Exchange("PoolSize", pool_size);
        uint32 item_size = reftab->GetEleSize();
        stream.Exchange("ItemSize", item_size);
        item_size *= sizeof(REF);
        RefRun run;
        if (reftab) {
            reftab->RunInitNxtRef(&run);
            REF *item_ptr = reftab->RunNxtRefPtr(&run);
            while (item_ptr != 0) {
                stream.ExchangeRaw(ZToken::Void, item_ptr, item_size);
                item_ptr = reftab->RunNxtRefPtr(&run);
            }
        }
    } else {
        ZDebugBreak();
    }
}

// 0x00474ad8: RTP::Exchanger<REFTAB*>::Load (456 bytes)
template <>
void RTP::Exchanger<REFTAB *>::Load(ISerializerStream &stream, const char *name, REFTAB *&reftab) {
    uint32 size;
    ZToken token = stream.GetToken(name);
    stream.ExchangeContainer(token, size);
    if (reftab) {
        delete reftab;
    }
    if (size != 0) {
        if (stream.IsSavedGame()) {
            uint32 pool_size;
            stream.Exchange("PoolSize", pool_size);
            uint32 item_size;
            stream.Exchange("ItemSize", item_size);
            reftab = new REFTAB(pool_size, item_size - 1);
            item_size *= sizeof(REF);
            uint32 i = size;
            for (i--; i != static_cast<uint32>(-1); i--) {
                REF *item_ptr = reftab->Add(0) - 1;
                stream.ExchangeRaw(ZToken::Void, item_ptr, item_size);
            }
        } else {
            reftab = new REFTAB(size, 0);
            uint32 i = size;
            for (i--; i != static_cast<uint32>(-1); i--) {
                const char *id;
                stream.Exchange(ZToken::Void, id);
                reftab->Add(g_pEngineData->GetREFByName(id));
            }
        }
    } else {
        reftab = 0;
    }
}

// 0x00474ca0: RTP::Exchanger<ZGEOMREF>::Load (100 bytes)
void RTP::Exchanger<ZGEOMREF>::Load(ISerializerStream &stream, const char *name, REF &ref) {
    bool bSavedGame = stream.IsSavedGame();
    if (bSavedGame) {
        stream.Exchange(name, ref);
    } else {
        const char *path;
        stream.Exchange(name, path);
        ref = g_pEngineData->GetREFByName(path);
    }
}

// 0x00474d04: RTP::Exchanger<ZMsg>::Load (168 bytes)
void RTP::Exchanger<ZMsg>::Load(ISerializerStream &stream, const char *name, uint16 &msg) {
    bool bLevelFile = ((1 << stream.GetContent()) >> ISerializerStream::CONTENT_LevelFile) & 1;
    bool bSavedGame = stream.IsSavedGame();
    if (bLevelFile) {
        const char *text;
        stream.Exchange(name, text);
        if (*text) {
            msg = g_pEngineData->RegisterZMsg(text, 0, 0, 0);
        } else {
            msg = 0;
        }
    } else if (bSavedGame) {
        stream.Exchange(name, msg);
    }
}

// 0x00474dac: ZBoxPrimitive::GetscaleX (12 bytes)
void ZBoxPrimitive::GetscaleX(float &v) {
    v = m_vScale[0];
}

// 0x00474db8: ZBoxPrimitive::SetscaleX (12 bytes)
void ZBoxPrimitive::SetscaleX(const float &v) {
    m_vScale[0] = v;
}

// 0x00474dc4: ZBoxPrimitive::GetscaleY (12 bytes)
void ZBoxPrimitive::GetscaleY(float &v) {
    v = m_vScale[1];
}

// 0x00474dd0: ZBoxPrimitive::SetscaleY (12 bytes)
void ZBoxPrimitive::SetscaleY(const float &v) {
    m_vScale[1] = v;
}

// 0x00474ddc: ZBoxPrimitive::GetscaleZ (12 bytes)
void ZBoxPrimitive::GetscaleZ(float &v) {
    v = m_vScale[2];
}

// 0x00474de8: ZBoxPrimitive::SetscaleZ (12 bytes)
void ZBoxPrimitive::SetscaleZ(const float &v) {
    m_vScale[2] = v;
}

// 0x00474df4: ZParticleEmitter::GetbGlobal (16 bytes)
void ZParticleEmitter::GetbGlobal(bool &b) {
    b = m_bGlobal;
}

// 0x00474e04: ZParticleEmitter::GetbHide (20 bytes)
void ZParticleEmitter::GetbHide(bool &b) {
    b = m_bHide;
}

// 0x00474e18: ZParticleEmitter::GetbLighting (20 bytes)
void ZParticleEmitter::GetbLighting(bool &b) {
    b = m_bLighting;
}

// 0x00474e2c: ZParticleEmitter::GetbAutoStart (20 bytes)
void ZParticleEmitter::GetbAutoStart(bool &b) {
    b = m_bAutoStart;
}

// 0x00474e40: ZParticleEmitter::GetbDeactivate (20 bytes)
void ZParticleEmitter::GetbDeactivate(bool &b) {
    b = m_bDeactivate;
}

// 0x00474e54: ZParticleEmitter::SetbGlobal (32 bytes)
void ZParticleEmitter::SetbGlobal(const bool &b) {
    m_bGlobal = b;
}

// 0x00474e74: ZParticleEmitter::SetbHide (36 bytes)
void ZParticleEmitter::SetbHide(const bool &b) {
    m_bHide = b;
}

// 0x00474e98: ZParticleEmitter::SetbLighting (36 bytes)
void ZParticleEmitter::SetbLighting(const bool &b) {
    m_bLighting = b;
}

// 0x00474ebc: ZParticleEmitter::SetbAutoStart (36 bytes)
void ZParticleEmitter::SetbAutoStart(const bool &b) {
    m_bAutoStart = b;
}

// 0x00474ee0: ZParticleEmitter::SetbDeactivate (36 bytes)
void ZParticleEmitter::SetbDeactivate(const bool &b) {
    m_bDeactivate = b;
}

// 0x00474f04: ZHM3Camera::GetScopeCameraClassGeom (12 bytes)
void ZHM3Camera::GetScopeCameraClassGeom(REF &rRef) {
    ZDebugBreak();
}

template <>
ZHM3CameraClassBase *ref_cast<ZHM3CameraClassBase>(REF ref);

// 0x00474f10: ZHM3Camera::SetScopeCameraClassGeom (44 bytes)
void ZHM3Camera::SetScopeCameraClassGeom(const REF &rRef) {
    m_pScopeCameraClassGeom = ref_cast<ZHM3CameraClassBase>(rRef);
}

// 0x00474f3c: CMapObject::SetIcon (12 bytes)
void CMapObject::SetIcon(const EIconType &eIcon) {
    m_Instance.iIconIndex = eIcon;
}

// 0x00474f48: CMapObject::GetIcon (12 bytes)
void CMapObject::GetIcon(EIconType &eIcon) {
    eIcon = static_cast<EIconType>(m_Instance.iIconIndex);
}

// 0x00474f54: CMapObject::SetVisible (12 bytes)
void CMapObject::SetVisible(const bool &bVisible) {
    m_Instance.bVisible = bVisible;
}

// 0x00474f60: CMapObject::GetVisible (12 bytes)
void CMapObject::GetVisible(bool &bVisible) {
    bVisible = m_Instance.bVisible;
}

// 0x00474f6c: CMapText::SetColor (12 bytes)
void CMapText::SetColor(const uint32 &iColor) {
    m_Instance.iColor = iColor;
}

// 0x00474f78: CMapText::GetColor (12 bytes)
void CMapText::GetColor(uint32 &iColor) {
    ZDebugBreak();
}

// 0x00474f84: CMapText::SetAnimation (12 bytes)
void CMapText::SetAnimation(const ZBitfield<EAnimMode> &eMode) {
    m_Instance.eAnimMode = static_cast<EAnimMode>(eMode.GetBitfield());
}

// 0x00474f90: CMapText::GetAnimation (12 bytes)
void CMapText::GetAnimation(ZBitfield<EAnimMode> &eMode) {
    ZDebugBreak();
}

// 0x00474f9c: CMapText::SetLocaleId (36 bytes)
void CMapText::SetLocaleId(const ZRTString &szText) {
    strcpy(m_Instance.szText, szText);
}

// 0x00474fc0: CMapText::GetLocaleId (12 bytes)
void CMapText::GetLocaleId(ZRTString &szText) {
    ZDebugBreak();
}

// 0x00474fcc: CMapText::SetVisible (12 bytes)
void CMapText::SetVisible(const bool &bVisible) {
    m_Instance.bVisible = bVisible;
}

// 0x00474fd8: CMapText::GetVisible (12 bytes)
void CMapText::GetVisible(bool &bVisible) {
    ZDebugBreak();
}

// 0x00474fe4: CMapText::SetRotate (12 bytes)
void CMapText::SetRotate(const bool &bRotate) {
    m_Instance.bRotate = bRotate;
}

// 0x00474ff0: CMapText::GetRotate (12 bytes)
void CMapText::GetRotate(bool &bRotate) {
    ZDebugBreak();
}

// 0x00474ffc: CMapText::SetSize (28 bytes)
void CMapText::SetSize(const float &fSize) {
    m_Instance.fSize = fSize * 0.01f;
}

// 0x00475018: CMapText::GetSize (12 bytes)
void CMapText::GetSize(float &fSize) {
    ZDebugBreak();
}

// 0x00475024: CMapText::SetAlignment (12 bytes)
void CMapText::SetAlignment(const EIconAlignment &eAlignment) {
    m_Instance.iAlignment = eAlignment;
}

// 0x00475030: CMapText::GetAlignment (12 bytes)
void CMapText::GetAlignment(EIconAlignment &EAlignment) {
    ZDebugBreak();
}

// 0x0047503c: ZEditorSpline::SetDebugObject (8 bytes)
void ZEditorSpline::SetDebugObject(const REF &rObj) {}

// 0x00475044: ZEditorSpline::GetDebugObject (8 bytes)
void ZEditorSpline::GetDebugObject(REF &rObj) {}

// 0x0047504c: ZSoundVolumetricSource::GetscaleX (12 bytes)
void ZSoundVolumetricSource::GetscaleX(float &v) {
    v = m_vSize[0];
}

// 0x00475058: ZSoundVolumetricSource::SetscaleX (12 bytes)
void ZSoundVolumetricSource::SetscaleX(const float &v) {
    m_vSize[0] = v;
}

// 0x00475064: ZSoundVolumetricSource::GetscaleY (12 bytes)
void ZSoundVolumetricSource::GetscaleY(float &v) {
    v = m_vSize[1];
}

// 0x00475070: ZSoundVolumetricSource::SetscaleY (12 bytes)
void ZSoundVolumetricSource::SetscaleY(const float &v) {
    m_vSize[1] = v;
}

// 0x0047507c: ZSoundVolumetricSource::GetscaleZ (12 bytes)
void ZSoundVolumetricSource::GetscaleZ(float &v) {
    v = m_vSize[2];
}

// 0x00475088: ZSoundVolumetricSource::SetscaleZ (12 bytes)
void ZSoundVolumetricSource::SetscaleZ(const float &v) {
    m_vSize[2] = v;
}

// 0x00475094: CDoor::SetAutoClose (36 bytes)
void CDoor::SetAutoClose(const bool &bValue) {
    flags.m_bAutoClose = bValue;
}

// 0x004750b8: CDoor::GetAutoClose (20 bytes)
void CDoor::GetAutoClose(bool &bValue) {
    bValue = flags.m_bAutoClose;
}

// 0x004750cc: CDoor::SetHideAction (36 bytes)
void CDoor::SetHideAction(const bool &bValue) {
    flags.m_bHideAction = bValue;
}

// 0x004750f0: CDoor::GetHideAction (20 bytes)
void CDoor::GetHideAction(bool &bValue) {
    bValue = flags.m_bHideAction;
}

// 0x00475104: CDoor::SetIgnoreBlockObj (36 bytes)
void CDoor::SetIgnoreBlockObj(const bool &bValue) {
    flags.m_bIgnoreBlockingObject = bValue;
}

// 0x00475128: CDoor::GetIgnoreBlockObj (20 bytes)
void CDoor::GetIgnoreBlockObj(bool &bValue) {
    bValue = flags.m_bIgnoreBlockingObject;
}

// 0x0047513c: CDoor::SetSyncSound (36 bytes)
void CDoor::SetSyncSound(const bool &bValue) {
    flags.m_bSyncSoundWithAnim = bValue;
}

// 0x00475160: CDoor::GetSyncSound (20 bytes)
void CDoor::GetSyncSound(bool &bValue) {
    bValue = flags.m_bSyncSoundWithAnim;
}

// 0x00475174: CDoor::SetKeyHole (36 bytes)
void CDoor::SetKeyHole(const bool &bValue) {
    flags.m_bKeyHole = bValue;
}

// 0x00475198: CDoor::GetKeyHole (20 bytes)
void CDoor::GetKeyHole(bool &bValue) {
    bValue = flags.m_bKeyHole;
}

// 0x004751ac: CMultiDoor::SetAutoClose (36 bytes)
void CMultiDoor::SetAutoClose(const bool &bValue) {
    flags.m_bAutoClose = bValue;
}

// 0x004751d0: CMultiDoor::GetAutoClose (20 bytes)
void CMultiDoor::GetAutoClose(bool &bValue) {
    bValue = flags.m_bAutoClose;
}

// 0x004751e4: CMultiDoor::SetHideAction (36 bytes)
void CMultiDoor::SetHideAction(const bool &bValue) {
    flags.m_bHideAction = bValue;
}

// 0x00475208: CMultiDoor::GetHideAction (20 bytes)
void CMultiDoor::GetHideAction(bool &bValue) {
    bValue = flags.m_bHideAction;
}

// 0x0047521c: CMultiDoor::SetIgnoreBlockObj (36 bytes)
void CMultiDoor::SetIgnoreBlockObj(const bool &bValue) {
    flags.m_bIgnoreBlockingObject = bValue;
}

// 0x00475240: CMultiDoor::GetIgnoreBlockObj (20 bytes)
void CMultiDoor::GetIgnoreBlockObj(bool &bValue) {
    bValue = flags.m_bIgnoreBlockingObject;
}

// 0x00475254: CMultiDoor::SetSyncSound (36 bytes)
void CMultiDoor::SetSyncSound(const bool &bValue) {
    flags.m_bSyncSoundWithAnim = bValue;
}

// 0x00475278: CMultiDoor::GetSyncSound (20 bytes)
void CMultiDoor::GetSyncSound(bool &bValue) {
    bValue = flags.m_bSyncSoundWithAnim;
}

// 0x0047528c: CMultiDoor::SetKeyHole (36 bytes)
void CMultiDoor::SetKeyHole(const bool &bValue) {
    flags.m_bKeyHole = bValue;
}

// 0x004752b0: CMultiDoor::GetKeyHole (20 bytes)
void CMultiDoor::GetKeyHole(bool &bValue) {
    bValue = flags.m_bKeyHole;
}

// 0x004752c4: ZSoundVolumetricRandom::GetscaleX (12 bytes)
void ZSoundVolumetricRandom::GetscaleX(float &v) {
    v = m_vSize[0];
}

// 0x004752d0: ZSoundVolumetricRandom::SetscaleX (12 bytes)
void ZSoundVolumetricRandom::SetscaleX(const float &v) {
    m_vSize[0] = v;
}

// 0x004752dc: ZSoundVolumetricRandom::GetscaleY (12 bytes)
void ZSoundVolumetricRandom::GetscaleY(float &v) {
    v = m_vSize[1];
}

// 0x004752e8: ZSoundVolumetricRandom::SetscaleY (12 bytes)
void ZSoundVolumetricRandom::SetscaleY(const float &v) {
    m_vSize[1] = v;
}

// 0x004752f4: ZSoundVolumetricRandom::GetscaleZ (12 bytes)
void ZSoundVolumetricRandom::GetscaleZ(float &v) {
    v = m_vSize[2];
}

// 0x00475300: ZSoundVolumetricRandom::SetscaleZ (12 bytes)
void ZSoundVolumetricRandom::SetscaleZ(const float &v) {
    m_vSize[2] = v;
}

// 0x0047530c: ZDiscoMove::GetXSpeed1 (12 bytes)
void ZDiscoMove::GetXSpeed1(float &v) {
    v = m_vXSinSpeed[0];
}

// 0x00475318: ZDiscoMove::SetXSpeed1 (12 bytes)
void ZDiscoMove::SetXSpeed1(const float &v) {
    m_vXSinSpeed[0] = v;
}

// 0x00475324: ZDiscoMove::GetXSpeed2 (12 bytes)
void ZDiscoMove::GetXSpeed2(float &v) {
    v = m_vXSinSpeed[1];
}

// 0x00475330: ZDiscoMove::SetXSpeed2 (12 bytes)
void ZDiscoMove::SetXSpeed2(const float &v) {
    m_vXSinSpeed[1] = v;
}

// 0x0047533c: ZDiscoMove::GetYSpeed1 (12 bytes)
void ZDiscoMove::GetYSpeed1(float &v) {
    v = m_vYSinSpeed[0];
}

// 0x00475348: ZDiscoMove::SetYSpeed1 (12 bytes)
void ZDiscoMove::SetYSpeed1(const float &v) {
    m_vYSinSpeed[0] = v;
}

// 0x00475354: ZDiscoMove::GetYSpeed2 (12 bytes)
void ZDiscoMove::GetYSpeed2(float &v) {
    v = m_vYSinSpeed[1];
}

// 0x00475360: ZDiscoMove::SetYSpeed2 (12 bytes)
void ZDiscoMove::SetYSpeed2(const float &v) {
    m_vYSinSpeed[1] = v;
}

// 0x0047536c: ZDiscoMove::GetZSpeed1 (12 bytes)
void ZDiscoMove::GetZSpeed1(float &v) {
    v = m_vZSinSpeed[0];
}

// 0x00475378: ZDiscoMove::SetZSpeed1 (12 bytes)
void ZDiscoMove::SetZSpeed1(const float &v) {
    m_vZSinSpeed[0] = v;
}

// 0x00475384: ZDiscoMove::GetZSpeed2 (12 bytes)
void ZDiscoMove::GetZSpeed2(float &v) {
    v = m_vZSinSpeed[1];
}

// 0x00475390: ZDiscoMove::SetZSpeed2 (12 bytes)
void ZDiscoMove::SetZSpeed2(const float &v) {
    m_vZSinSpeed[1] = v;
}

// 0x0047539c: ZDiscoMove::GetXMax (12 bytes)
void ZDiscoMove::GetXMax(float &v) {
    v = m_vMax[0];
}

// 0x004753a8: ZDiscoMove::SetXMax (12 bytes)
void ZDiscoMove::SetXMax(const float &v) {
    m_vMax[0] = v;
}

// 0x004753b4: ZDiscoMove::GetYMax (12 bytes)
void ZDiscoMove::GetYMax(float &v) {
    v = m_vMax[1];
}

// 0x004753c0: ZDiscoMove::SetYMax (12 bytes)
void ZDiscoMove::SetYMax(const float &v) {
    m_vMax[1] = v;
}

// 0x004753cc: ZDiscoMove::GetZMax (12 bytes)
void ZDiscoMove::GetZMax(float &v) {
    v = m_vMax[2];
}

// 0x004753d8: ZDiscoMove::SetZMax (12 bytes)
void ZDiscoMove::SetZMax(const float &v) {
    m_vMax[2] = v;
}

template<> ZHM3CameraClassBase *geom_cast<ZHM3CameraClassBase>(ZGEOM *pObj);

// 0x004753e4: ref_cast<ZHM3CameraClassBase> (32 bytes)
template<> ZHM3CameraClassBase *ref_cast<ZHM3CameraClassBase>(REF ref) {
    return geom_cast<ZHM3CameraClassBase>(ZGEOM::RefToPtr(ref));
}

// 0x00475404: RTP::Exchanger<ZBaseGeom*>::Load (124 bytes)
template <>
void RTP::Exchanger<ZBaseGeom *>::Load(ISerializerStream &stream, const char *name, ZBaseGeom *&data) {
    REF ref;
    bool bSavedGame = stream.IsSavedGame();
    if (bSavedGame) {
        stream.Exchange(name, ref);
    } else {
        const char *path;
        stream.Exchange(name, path);
        ref = g_pEngineData->GetREFByName(path);
    }
    data = ZGeomBuffer::m_Instance->GeomRefToBasePtr(ref);
}

// 0x00475480: RTP::Exchanger<ZBaseGeom*>::Save (96 bytes)
template <>
void RTP::Exchanger<ZBaseGeom *>::Save(ISerializerStream &stream, const char *name, ZBaseGeom *&data) {
    REF ref;
    if (data) {
        ref = ZGeomBuffer::m_Instance->GeomPtrToRef(data);
    } else {
        ref = 0;
    }
    stream.Exchange(name, ref);
}

// 0x004754e0: geom_cast<ZHM3CameraClassBase> (88 bytes)
template<> ZHM3CameraClassBase *geom_cast<ZHM3CameraClassBase>(ZGEOM *pObj) {
    if (pObj && IsGeomType<ZHM3CameraClassBase>(pObj))
        return static_cast<ZHM3CameraClassBase *>(pObj);
    return 0;
}

using namespace RTP;

tVirtualTable<ZEnumProperty> VirtualTable_EP = { &ZEnumProperty::Load, &ZEnumProperty::Save };
tVirtualTable<ZDataProperty<ZGEOMREF> > VirtualTable_DP__5 = { &ZDataProperty<ZGEOMREF>::Load, &ZDataProperty<ZGEOMREF>::Save };
tVirtualTable<ZVirtualProperty<ZGEOMREF> > VirtualTable_VP__5 = { &ZVirtualProperty<ZGEOMREF>::Load, &ZVirtualProperty<ZGEOMREF>::Save };
tVirtualTable<ZDataProperty<Animation::Header *> > VirtualTable_DP__129 = { &ZDataProperty<Animation::Header *>::Load, &ZDataProperty<Animation::Header *>::Save };
tVirtualTable<ZDataProperty<int[21]> > VirtualTable_DP__191 = { &ZDataProperty<int[21]>::Load, &ZDataProperty<int[21]>::Save };
tVirtualTable<ZDataProperty<TIMETYPE> > VirtualTable_DP__17 = { &ZDataProperty<TIMETYPE>::Load, &ZDataProperty<TIMETYPE>::Save };
tVirtualTable<ZVirtualEnumProperty<EBoundingBox> > VirtualTable_VP__197 = { &ZVirtualEnumProperty<EBoundingBox>::Load, &ZVirtualEnumProperty<EBoundingBox>::Save };
tVirtualTable<ZVirtualEnumProperty<ZWINOBJ::EAlignment> > VirtualTable_VP__147 = { &ZVirtualEnumProperty<ZWINOBJ::EAlignment>::Load, &ZVirtualEnumProperty<ZWINOBJ::EAlignment>::Save };
tVirtualTable<ZDataProperty<int[3]> > VirtualTable_DP__58 = { &ZDataProperty<int[3]>::Load, &ZDataProperty<int[3]>::Save };
tVirtualTable<ZVirtualProperty<int[3]> > VirtualTable_VP__58 = { &ZVirtualProperty<int[3]>::Load, &ZVirtualProperty<int[3]>::Save };
tVirtualTable<ZDataProperty<ZGROUP *> > VirtualTable_DP__75 = { &ZDataProperty<ZGROUP *>::Load, &ZDataProperty<ZGROUP *>::Save };
tVirtualTable<ZDataProperty<ZStackArray<5, float> > > VirtualTable_DP__171 = { &ZDataProperty<ZStackArray<5, float> >::Load, &ZDataProperty<ZStackArray<5, float> >::Save };
tVirtualTable<ZDataProperty<char> > VirtualTable_DP__189 = { &ZDataProperty<char>::Load, &ZDataProperty<char>::Save };
tVirtualTable<ZDataProperty<ZGEOM *[10]> > VirtualTable_DP__201 = { &ZDataProperty<ZGEOM *[10]>::Load, &ZDataProperty<ZGEOM *[10]>::Save };
tVirtualTable<ZDataProperty<ZHM3ItemWeapon *[28]> > VirtualTable_DP__202 = { &ZDataProperty<ZHM3ItemWeapon *[28]>::Load, &ZDataProperty<ZHM3ItemWeapon *[28]>::Save };
tVirtualTable<ZDataProperty<ZFurniture::ZBits> > VirtualTable_DP__144 = { &ZDataProperty<ZFurniture::ZBits>::Load, &ZDataProperty<ZFurniture::ZBits>::Save };
tVirtualTable<ZDataProperty<ZPostFilterAnimEvent::FrameInfo> > VirtualTable_DP__141 = { &ZDataProperty<ZPostFilterAnimEvent::FrameInfo>::Load, &ZDataProperty<ZPostFilterAnimEvent::FrameInfo>::Save };
tVirtualTable<ZDataProperty<float[4]> > VirtualTable_DP__130 = { &ZDataProperty<float[4]>::Load, &ZDataProperty<float[4]>::Save };
tVirtualTable<ZDataProperty<ZHM3CameraColi> > VirtualTable_DP__168 = { &ZDataProperty<ZHM3CameraColi>::Load, &ZDataProperty<ZHM3CameraColi>::Save };
tVirtualTable<ZDataProperty<ZParticleEmitter *> > VirtualTable_DP__131 = { &ZDataProperty<ZParticleEmitter *>::Load, &ZDataProperty<ZParticleEmitter *>::Save };
tVirtualTable<ZDataProperty<float> > VirtualTable_DP__11 = { &ZDataProperty<float>::Load, &ZDataProperty<float>::Save };
tVirtualTable<ZVirtualProperty<float> > VirtualTable_VP__11 = { &ZVirtualProperty<float>::Load, &ZVirtualProperty<float>::Save };
tVirtualTable<ZDataProperty<Animation::Header *> > VirtualTable_DP__94 = { &ZDataProperty<Animation::Header *>::Load, &ZDataProperty<Animation::Header *>::Save };
tVirtualTable<ZDataProperty<ZIKLNKOBJ *> > VirtualTable_DP__49 = { &ZDataProperty<ZIKLNKOBJ *>::Load, &ZDataProperty<ZIKLNKOBJ *>::Save };
tVirtualTable<ZDataProperty<float> > VirtualTable_DP__69 = { &ZDataProperty<float>::Load, &ZDataProperty<float>::Save };
tVirtualTable<ZDataProperty<float[2][3]> > VirtualTable_DP__93 = { &ZDataProperty<float[2][3]>::Load, &ZDataProperty<float[2][3]>::Save };
tVirtualTable<ZDataProperty<ZSTDOBJ *> > VirtualTable_DP__126 = { &ZDataProperty<ZSTDOBJ *>::Load, &ZDataProperty<ZSTDOBJ *>::Save };
tVirtualTable<ZDataProperty<SMonSeerInfo[32]> > VirtualTable_DP__190 = { &ZDataProperty<SMonSeerInfo[32]>::Load, &ZDataProperty<SMonSeerInfo[32]>::Save };
tVirtualTable<ZDataProperty<ZROOM *> > VirtualTable_DP__81 = { &ZDataProperty<ZROOM *>::Load, &ZDataProperty<ZROOM *>::Save };
tVirtualTable<ZDataProperty<ZRTString> > VirtualTable_DP__16 = { &ZDataProperty<ZRTString>::Load, &ZDataProperty<ZRTString>::Save };
tVirtualTable<ZVirtualProperty<ZRTString> > VirtualTable_VP__16 = { &ZVirtualProperty<ZRTString>::Load, &ZVirtualProperty<ZRTString>::Save };
tVirtualTable<ZDataProperty<float[3]> > VirtualTable_DP__153 = { &ZDataProperty<float[3]>::Load, &ZDataProperty<float[3]>::Save };
tVirtualTable<ZDataProperty<ZBaseGeom *[30]> > VirtualTable_DP__164 = { &ZDataProperty<ZBaseGeom *[30]>::Load, &ZDataProperty<ZBaseGeom *[30]>::Save };
tVirtualTable<ZDataProperty<ZCOLOR> > VirtualTable_DP__2 = { &ZDataProperty<ZCOLOR>::Load, &ZDataProperty<ZCOLOR>::Save };
tVirtualTable<ZVirtualProperty<ZCOLOR> > VirtualTable_VP__2 = { &ZVirtualProperty<ZCOLOR>::Load, &ZVirtualProperty<ZCOLOR>::Save };
tVirtualTable<ZDataProperty<ZTypedef<int, EHardTypedef_TEnumID> > > VirtualTable_DP__27 = { &ZDataProperty<ZTypedef<int, EHardTypedef_TEnumID> >::Load, &ZDataProperty<ZTypedef<int, EHardTypedef_TEnumID> >::Save };
tVirtualTable<ZDataProperty<ZStackArray<50, sRequest> > > VirtualTable_DP__37 = { &ZDataProperty<ZStackArray<50, sRequest> >::Load, &ZDataProperty<ZStackArray<50, sRequest> >::Save };
tVirtualTable<ZDataProperty<ZArray<SPartyEntity> > > VirtualTable_DP__209 = { &ZDataProperty<ZArray<SPartyEntity> >::Load, &ZDataProperty<ZArray<SPartyEntity> >::Save };
tVirtualTable<ZDataProperty<unsigned int> > VirtualTable_DP__26 = { &ZDataProperty<unsigned int>::Load, &ZDataProperty<unsigned int>::Save };
tVirtualTable<ZVirtualEnumProperty<ZWINOBJ::EType> > VirtualTable_VP__149 = { &ZVirtualEnumProperty<ZWINOBJ::EType>::Load, &ZVirtualEnumProperty<ZWINOBJ::EType>::Save };
tVirtualTable<ZDataProperty<int> > VirtualTable_DP__7 = { &ZDataProperty<int>::Load, &ZDataProperty<int>::Save };
tVirtualTable<ZVirtualProperty<int> > VirtualTable_VP__7 = { &ZVirtualProperty<int>::Load, &ZVirtualProperty<int>::Save };
tVirtualTable<ZDataProperty<float[4]> > VirtualTable_DP__83 = { &ZDataProperty<float[4]>::Load, &ZDataProperty<float[4]>::Save };
tVirtualTable<ZVirtualProperty<float[4]> > VirtualTable_VP__83 = { &ZVirtualProperty<float[4]>::Load, &ZVirtualProperty<float[4]>::Save };
tVirtualTable<ZDataProperty<ZHM3CameraSpring> > VirtualTable_DP__169 = { &ZDataProperty<ZHM3CameraSpring>::Load, &ZDataProperty<ZHM3CameraSpring>::Save };
tVirtualTable<ZDataProperty<ZStackArray<5, float> > > VirtualTable_DP__170 = { &ZDataProperty<ZStackArray<5, float> >::Load, &ZDataProperty<ZStackArray<5, float> >::Save };
tVirtualTable<ZVirtualEnumProperty<CMapObject::EIconType> > VirtualTable_VP__172 = { &ZVirtualEnumProperty<CMapObject::EIconType>::Load, &ZVirtualEnumProperty<CMapObject::EIconType>::Save };
tVirtualTable<ZDataProperty<unsigned int[32]> > VirtualTable_DP__63 = { &ZDataProperty<unsigned int[32]>::Load, &ZDataProperty<unsigned int[32]>::Save };
tVirtualTable<ZDataProperty<unsigned int[4]> > VirtualTable_DP__29 = { &ZDataProperty<unsigned int[4]>::Load, &ZDataProperty<unsigned int[4]>::Save };
tVirtualTable<ZVirtualEnumProperty<ZWINOBJ::EDrawMode> > VirtualTable_VP__148 = { &ZVirtualEnumProperty<ZWINOBJ::EDrawMode>::Load, &ZVirtualEnumProperty<ZWINOBJ::EDrawMode>::Save };
tVirtualTable<ZDataProperty<sRequest> > VirtualTable_DP__38 = { &ZDataProperty<sRequest>::Load, &ZDataProperty<sRequest>::Save };
tVirtualTable<ZDataProperty<ZHM3WeaponsControl::WeaponInfo> > VirtualTable_DP__178 = { &ZDataProperty<ZHM3WeaponsControl::WeaponInfo>::Load, &ZDataProperty<ZHM3WeaponsControl::WeaponInfo>::Save };
tVirtualTable<ZDataProperty<ZHM3ItemWeapon *> > VirtualTable_DP__127 = { &ZDataProperty<ZHM3ItemWeapon *>::Load, &ZDataProperty<ZHM3ItemWeapon *>::Save };
tVirtualTable<ZDataProperty<ZStackArray<3, ZHM3ItemBomb *> > > VirtualTable_DP__182 = { &ZDataProperty<ZStackArray<3, ZHM3ItemBomb *> >::Load, &ZDataProperty<ZStackArray<3, ZHM3ItemBomb *> >::Save };
tVirtualTable<ZDataProperty<ZLIST *> > VirtualTable_DP__65 = { &ZDataProperty<ZLIST *>::Load, &ZDataProperty<ZLIST *>::Save };
tVirtualTable<ZDataProperty<ZHM3ScopeNumberDisplay *> > VirtualTable_DP__78 = { &ZDataProperty<ZHM3ScopeNumberDisplay *>::Load, &ZDataProperty<ZHM3ScopeNumberDisplay *>::Save };
tVirtualTable<ZVirtualEnumProperty<ZPostFilterPriority> > VirtualTable_VP__137 = { &ZVirtualEnumProperty<ZPostFilterPriority>::Load, &ZVirtualEnumProperty<ZPostFilterPriority>::Save };
tVirtualTable<ZDataProperty<ZArray<SPartyWaypoint> > > VirtualTable_DP__210 = { &ZDataProperty<ZArray<SPartyWaypoint> >::Load, &ZDataProperty<ZArray<SPartyWaypoint> >::Save };
tVirtualTable<ZDataProperty<unsigned short> > VirtualTable_DP__140 = { &ZDataProperty<unsigned short>::Load, &ZDataProperty<unsigned short>::Save };
tVirtualTable<ZDataProperty<ZMsg> > VirtualTable_DP__15 = { &ZDataProperty<ZMsg>::Load, &ZDataProperty<ZMsg>::Save };
tVirtualTable<ZDataProperty<ZStackArray<10, SDualWeapons> > > VirtualTable_DP__179 = { &ZDataProperty<ZStackArray<10, SDualWeapons> >::Load, &ZDataProperty<ZStackArray<10, SDualWeapons> >::Save };
tVirtualTable<ZDataProperty<ZStackArray<10, sFollower> > > VirtualTable_DP__68 = { &ZDataProperty<ZStackArray<10, sFollower> >::Load, &ZDataProperty<ZStackArray<10, sFollower> >::Save };
tVirtualTable<ZDataProperty<ZAllocMany *> > VirtualTable_DP__185 = { &ZDataProperty<ZAllocMany *>::Load, &ZDataProperty<ZAllocMany *>::Save };
tVirtualTable<ZDataProperty<ZBitfield<WEAPONOPERATION> > > VirtualTable_DP__118 = { &ZDataProperty<ZBitfield<WEAPONOPERATION> >::Load, &ZDataProperty<ZBitfield<WEAPONOPERATION> >::Save };
tVirtualTable<ZDataProperty<unsigned char> > VirtualTable_DP__35 = { &ZDataProperty<unsigned char>::Load, &ZDataProperty<unsigned char>::Save };
tVirtualTable<ZDataProperty<ZMESHVARIANT> > VirtualTable_DP__194 = { &ZDataProperty<ZMESHVARIANT>::Load, &ZDataProperty<ZMESHVARIANT>::Save };
tVirtualTable<ZDataProperty<CRequestElevatorManager> > VirtualTable_DP__41 = { &ZDataProperty<CRequestElevatorManager>::Load, &ZDataProperty<CRequestElevatorManager>::Save };
tVirtualTable<ZDataProperty<short> > VirtualTable_DP__13 = { &ZDataProperty<short>::Load, &ZDataProperty<short>::Save };
tVirtualTable<ZDataProperty<REFTAB *> > VirtualTable_DP__36 = { &ZDataProperty<REFTAB *>::Load, &ZDataProperty<REFTAB *>::Save };
tVirtualTable<ZDataProperty<unsigned int[32]> > VirtualTable_DP__62 = { &ZDataProperty<unsigned int[32]>::Load, &ZDataProperty<unsigned int[32]>::Save };
tVirtualTable<ZVirtualEnumProperty<ZCamAspectParms> > VirtualTable_VP__82 = { &ZVirtualEnumProperty<ZCamAspectParms>::Load, &ZVirtualEnumProperty<ZCamAspectParms>::Save };
tVirtualTable<ZDataProperty<ZStackArray<64, sElevCell> > > VirtualTable_DP__42 = { &ZDataProperty<ZStackArray<64, sElevCell> >::Load, &ZDataProperty<ZStackArray<64, sElevCell> >::Save };
tVirtualTable<ZDataProperty<char> > VirtualTable_DP__74 = { &ZDataProperty<char>::Load, &ZDataProperty<char>::Save };
tVirtualTable<ZDataProperty<ZGEOM *> > VirtualTable_DP__18 = { &ZDataProperty<ZGEOM *>::Load, &ZDataProperty<ZGEOM *>::Save };
tVirtualTable<ZDataProperty<ZANIM> > VirtualTable_DP__196 = { &ZDataProperty<ZANIM>::Load, &ZDataProperty<ZANIM>::Save };
tVirtualTable<ZVirtualProperty<ZANIM> > VirtualTable_VP__196 = { &ZVirtualProperty<ZANIM>::Load, &ZVirtualProperty<ZANIM>::Save };
tVirtualTable<ZDataProperty<ZHM3Actor *[3]> > VirtualTable_DP__152 = { &ZDataProperty<ZHM3Actor *[3]>::Load, &ZDataProperty<ZHM3Actor *[3]>::Save };
tVirtualTable<ZDataProperty<ZSDOwner> > VirtualTable_DP__19 = { &ZDataProperty<ZSDOwner>::Load, &ZDataProperty<ZSDOwner>::Save };
tVirtualTable<ZVirtualEnumProperty<EInitialDoorState> > VirtualTable_VP__108 = { &ZVirtualEnumProperty<EInitialDoorState>::Load, &ZVirtualEnumProperty<EInitialDoorState>::Save };
tVirtualTable<ZDataProperty<unsigned int[2]> > VirtualTable_DP__176 = { &ZDataProperty<unsigned int[2]>::Load, &ZDataProperty<unsigned int[2]>::Save };
tVirtualTable<ZDataProperty<ZLNKWHANDS *> > VirtualTable_DP__167 = { &ZDataProperty<ZLNKWHANDS *>::Load, &ZDataProperty<ZLNKWHANDS *>::Save };
tVirtualTable<ZDataProperty<int> > VirtualTable_DP__224 = { &ZDataProperty<int>::Load, &ZDataProperty<int>::Save };
tVirtualTable<ZVirtualEnumProperty<EInitialState> > VirtualTable_VP__124 = { &ZVirtualEnumProperty<EInitialState>::Load, &ZVirtualEnumProperty<EInitialState>::Save };
tVirtualTable<ZDataProperty<unsigned int[15]> > VirtualTable_DP__181 = { &ZDataProperty<unsigned int[15]>::Load, &ZDataProperty<unsigned int[15]>::Save };
tVirtualTable<ZDataProperty<ZPlayer *> > VirtualTable_DP__225 = { &ZDataProperty<ZPlayer *>::Load, &ZDataProperty<ZPlayer *>::Save };
tVirtualTable<ZDataProperty<ZStackArray<20, unsigned int> > > VirtualTable_DP__163 = { &ZDataProperty<ZStackArray<20, unsigned int> >::Load, &ZDataProperty<ZStackArray<20, unsigned int> >::Save };
tVirtualTable<ZDataProperty<SAccessoryGeom[3]> > VirtualTable_DP__177 = { &ZDataProperty<SAccessoryGeom[3]>::Load, &ZDataProperty<SAccessoryGeom[3]>::Save };
tVirtualTable<ZDataProperty<ZWeaponStorage *> > VirtualTable_DP__204 = { &ZDataProperty<ZWeaponStorage *>::Load, &ZDataProperty<ZWeaponStorage *>::Save };
tVirtualTable<ZDataProperty<ZGEOMREF[6]> > VirtualTable_DP__200 = { &ZDataProperty<ZGEOMREF[6]>::Load, &ZDataProperty<ZGEOMREF[6]>::Save };
tVirtualTable<ZDataProperty<ZItem *> > VirtualTable_DP__53 = { &ZDataProperty<ZItem *>::Load, &ZDataProperty<ZItem *>::Save };
tVirtualTable<ZDataProperty<ZBaseGeom *[2]> > VirtualTable_DP__79 = { &ZDataProperty<ZBaseGeom *[2]>::Load, &ZDataProperty<ZBaseGeom *[2]>::Save };
tVirtualTable<ZDataProperty<bool> > VirtualTable_DP__1 = { &ZDataProperty<bool>::Load, &ZDataProperty<bool>::Save };
tVirtualTable<ZVirtualProperty<bool> > VirtualTable_VP__1 = { &ZVirtualProperty<bool>::Load, &ZVirtualProperty<bool>::Save };
tVirtualTable<ZVirtualEnumProperty<ESecurityZone_PATCH> > VirtualTable_VP__10 = { &ZVirtualEnumProperty<ESecurityZone_PATCH>::Load, &ZVirtualEnumProperty<ESecurityZone_PATCH>::Save };
tVirtualTable<ZDataProperty<ZHM3ItemContainer *> > VirtualTable_DP__180 = { &ZDataProperty<ZHM3ItemContainer *>::Load, &ZDataProperty<ZHM3ItemContainer *>::Save };
tVirtualTable<ZDataProperty<ZHM3ItemTemplateWeapon *> > VirtualTable_DP__175 = { &ZDataProperty<ZHM3ItemTemplateWeapon *>::Load, &ZDataProperty<ZHM3ItemTemplateWeapon *>::Save };
tVirtualTable<ZVirtualProperty<float[3]> > VirtualTable_VP__99 = { &ZVirtualProperty<float[3]>::Load, &ZVirtualProperty<float[3]>::Save };
tVirtualTable<ZDataProperty<float[9]> > VirtualTable_DP__30 = { &ZDataProperty<float[9]>::Load, &ZDataProperty<float[9]>::Save };
tVirtualTable<ZVirtualProperty<float[9]> > VirtualTable_VP__30 = { &ZVirtualProperty<float[9]>::Load, &ZVirtualProperty<float[9]>::Save };
tVirtualTable<ZDataProperty<REFTAB> > VirtualTable_DP__3 = { &ZDataProperty<REFTAB>::Load, &ZDataProperty<REFTAB>::Save };
tVirtualTable<ZDataProperty<ZHM3Item *[3]> > VirtualTable_DP__151 = { &ZDataProperty<ZHM3Item *[3]>::Load, &ZDataProperty<ZHM3Item *[3]>::Save };
tVirtualTable<ZVirtualProperty<ZBitfield<EAnimMode> > > VirtualTable_VP__173 = { &ZVirtualProperty<ZBitfield<EAnimMode> >::Load, &ZVirtualProperty<ZBitfield<EAnimMode> >::Save };
tVirtualTable<ZDataProperty<ZStackArray<10, sConfiscatedSuitcase> > > VirtualTable_DP__70 = { &ZDataProperty<ZStackArray<10, sConfiscatedSuitcase> >::Load, &ZDataProperty<ZStackArray<10, sConfiscatedSuitcase> >::Save };
tVirtualTable<ZVirtualEnumProperty<EIconAlignment> > VirtualTable_VP__174 = { &ZVirtualEnumProperty<EIconAlignment>::Load, &ZVirtualEnumProperty<EIconAlignment>::Save };
tVirtualTable<ZDataProperty<unsigned int[32]> > VirtualTable_DP__61 = { &ZDataProperty<unsigned int[32]>::Load, &ZDataProperty<unsigned int[32]>::Save };
tVirtualTable<ZDataProperty<REFTAB32> > VirtualTable_DP__4 = { &ZDataProperty<REFTAB32>::Load, &ZDataProperty<REFTAB32>::Save };
tVirtualTable<ZVirtualProperty<REFTAB32> > VirtualTable_VP__4 = { &ZVirtualProperty<REFTAB32>::Load, &ZVirtualProperty<REFTAB32>::Save };
tVirtualTable<ZDataProperty<ZHM3HmAs *> > VirtualTable_DP__128 = { &ZDataProperty<ZHM3HmAs *>::Load, &ZDataProperty<ZHM3HmAs *>::Save };
tVirtualTable<ZDataProperty<ZLNKOBJ *> > VirtualTable_DP__20 = { &ZDataProperty<ZLNKOBJ *>::Load, &ZDataProperty<ZLNKOBJ *>::Save };
tVirtualTable<ZDataProperty<float[8][4]> > VirtualTable_DP__34 = { &ZDataProperty<float[8][4]>::Load, &ZDataProperty<float[8][4]>::Save };
tVirtualTable<ZDataProperty<ZHM3Actor *> > VirtualTable_DP__92 = { &ZDataProperty<ZHM3Actor *>::Load, &ZDataProperty<ZHM3Actor *>::Save };
tVirtualTable<ZDataProperty<ZActorCommunication *> > VirtualTable_DP__219 = { &ZDataProperty<ZActorCommunication *>::Load, &ZDataProperty<ZActorCommunication *>::Save };
tVirtualTable<ZDataProperty<unsigned int[64]> > VirtualTable_DP__60 = { &ZDataProperty<unsigned int[64]>::Load, &ZDataProperty<unsigned int[64]>::Save };
tVirtualTable<ZDataProperty<Animation::Header *> > VirtualTable_DP__21 = { &ZDataProperty<Animation::Header *>::Load, &ZDataProperty<Animation::Header *>::Save };
tVirtualTable<ZDataProperty<ZSHAPE *> > VirtualTable_DP__226 = { &ZDataProperty<ZSHAPE *>::Load, &ZDataProperty<ZSHAPE *>::Save };
tVirtualTable<ZDataProperty<float[2]> > VirtualTable_DP__80 = { &ZDataProperty<float[2]>::Load, &ZDataProperty<float[2]>::Save };
tVirtualTable<ZDataProperty<ZAUDIOREF> > VirtualTable_DP__22 = { &ZDataProperty<ZAUDIOREF>::Load, &ZDataProperty<ZAUDIOREF>::Save };
tVirtualTable<ZDataProperty<int> > VirtualTable_DP__14 = { &ZDataProperty<int>::Load, &ZDataProperty<int>::Save };
tVirtualTable<ZVirtualProperty<int> > VirtualTable_VP__14 = { &ZVirtualProperty<int>::Load, &ZVirtualProperty<int>::Save };
tVirtualTable<ZDataProperty<ZItemTemplateWeapon *> > VirtualTable_DP__28 = { &ZDataProperty<ZItemTemplateWeapon *>::Load, &ZDataProperty<ZItemTemplateWeapon *>::Save };
tVirtualTable<ZDataProperty<float[4]> > VirtualTable_DP__25 = { &ZDataProperty<float[4]>::Load, &ZDataProperty<float[4]>::Save };
tVirtualTable<ZDataProperty<float[12]> > VirtualTable_DP__72 = { &ZDataProperty<float[12]>::Load, &ZDataProperty<float[12]>::Save };
tVirtualTable<ZDataProperty<unsigned int[128]> > VirtualTable_DP__192 = { &ZDataProperty<unsigned int[128]>::Load, &ZDataProperty<unsigned int[128]>::Save };
tVirtualTable<ZDataProperty<ZRawData> > VirtualTable_DP__46 = { &ZDataProperty<ZRawData>::Load, &ZDataProperty<ZRawData>::Save };
tVirtualTable<ZVirtualProperty<ZRawData> > VirtualTable_VP__46 = { &ZVirtualProperty<ZRawData>::Load, &ZVirtualProperty<ZRawData>::Save };
tVirtualTable<ZDataProperty<float[3]> > VirtualTable_DP__12 = { &ZDataProperty<float[3]>::Load, &ZDataProperty<float[3]>::Save };
tVirtualTable<ZVirtualProperty<float[3]> > VirtualTable_VP__12 = { &ZVirtualProperty<float[3]>::Load, &ZVirtualProperty<float[3]>::Save };
tVirtualTable<ZDataProperty<ZAnimVariationHandle> > VirtualTable_DP__132 = { &ZDataProperty<ZAnimVariationHandle>::Load, &ZDataProperty<ZAnimVariationHandle>::Save };
tVirtualTable<ZDataProperty<ZAction *> > VirtualTable_DP__40 = { &ZDataProperty<ZAction *>::Load, &ZDataProperty<ZAction *>::Save };
tVirtualTable<ZDataProperty<unsigned int> > VirtualTable_DP__6 = { &ZDataProperty<unsigned int>::Load, &ZDataProperty<unsigned int>::Save };
tVirtualTable<ZVirtualProperty<unsigned int> > VirtualTable_VP__6 = { &ZVirtualProperty<unsigned int>::Load, &ZVirtualProperty<unsigned int>::Save };
tVirtualTable<ZDataProperty<ZBitfield<ITEMSTATE> > > VirtualTable_DP__122 = { &ZDataProperty<ZBitfield<ITEMSTATE> >::Load, &ZDataProperty<ZBitfield<ITEMSTATE> >::Save };
tVirtualTable<ZDataProperty<unsigned char> > VirtualTable_DP__195 = { &ZDataProperty<unsigned char>::Load, &ZDataProperty<unsigned char>::Save };
tVirtualTable<ZDataProperty<ZFILENAME> > VirtualTable_DP__33 = { &ZDataProperty<ZFILENAME>::Load, &ZDataProperty<ZFILENAME>::Save };
tVirtualTable<ZVirtualProperty<ZFILENAME> > VirtualTable_VP__33 = { &ZVirtualProperty<ZFILENAME>::Load, &ZVirtualProperty<ZFILENAME>::Save };
tVirtualTable<ZDataProperty<ZBitfield<ESecurityZone> > > VirtualTable_DP__9 = { &ZDataProperty<ZBitfield<ESecurityZone> >::Load, &ZDataProperty<ZBitfield<ESecurityZone> >::Save };
tVirtualTable<ZDataProperty<ZSimpleArray<ZCutSequenceListSequence> > > VirtualTable_DP__218 = { &ZDataProperty<ZSimpleArray<ZCutSequenceListSequence> >::Load, &ZDataProperty<ZSimpleArray<ZCutSequenceListSequence> >::Save };
tVirtualTable<ZDataProperty<ZBaseGeom *> > VirtualTable_DP__165 = { &ZDataProperty<ZBaseGeom *>::Load, &ZDataProperty<ZBaseGeom *>::Save };
tVirtualTable<ZDataProperty<ZGEOMREF[64]> > VirtualTable_DP__199 = { &ZDataProperty<ZGEOMREF[64]>::Load, &ZDataProperty<ZGEOMREF[64]>::Save };

ZPropertyInfo ZENVIRONMENT::Info = { &cProperties::NamespaceItem_3.m_Node, &ZLIGHT::Info, 0 };
ZVirtualProperty<bool> cProperties::NamespaceItem_3 = {
    { &NamespaceItem_4.m_Node, 0, FILTER_LevelFile }, &VirtualTable_VP__1,
    static_cast<void (ZSerializableBase::*)(bool &)>(&ZENVIRONMENT::GetAmbientEnable),
    static_cast<void (ZSerializableBase::*)(const bool &)>(&ZENVIRONMENT::SetAmbientEnable)
};
ZVirtualProperty<bool> cProperties::NamespaceItem_4 = {
    { &NamespaceItem_5.m_Node, 0, FILTER_LevelFile }, &VirtualTable_VP__1,
    static_cast<void (ZSerializableBase::*)(bool &)>(&ZENVIRONMENT::_GetCharacterLight),
    static_cast<void (ZSerializableBase::*)(const bool &)>(&ZENVIRONMENT::_SetCharacterLight)
};
ZVirtualProperty<bool> cProperties::NamespaceItem_5 = {
    { &NamespaceItem_6.m_Node, 0, FILTER_LevelFile }, &VirtualTable_VP__1,
    static_cast<void (ZSerializableBase::*)(bool &)>(&ZENVIRONMENT::_GetCharacterShadow),
    static_cast<void (ZSerializableBase::*)(const bool &)>(&ZENVIRONMENT::_SetCharacterShadow)
};
ZVirtualProperty<bool> cProperties::NamespaceItem_6 = {
    { &NamespaceItem_7.m_Node, 0, FILTER_LevelFile }, &VirtualTable_VP__1,
    static_cast<void (ZSerializableBase::*)(bool &)>(&ZENVIRONMENT::GetFogEnable),
    static_cast<void (ZSerializableBase::*)(const bool &)>(&ZENVIRONMENT::SetFogEnable)
};
ZDataProperty<ZCOLOR> cProperties::NamespaceItem_7 = { { &NamespaceItem_8.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__2, static_cast<uint32 ZSerializableBase::*>(&ZENVIRONMENT::m_OnColor) };
ZDataProperty<ZCOLOR> cProperties::NamespaceItem_8 = { { &NamespaceItem_9.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__2, static_cast<uint32 ZSerializableBase::*>(&ZENVIRONMENT::m_OnBackColor) };
ZDataProperty<ZCOLOR> cProperties::NamespaceItem_9 = { { &NamespaceItem_10.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__2, static_cast<uint32 ZSerializableBase::*>(&ZENVIRONMENT::m_OffColor) };
ZDataProperty<ZCOLOR> cProperties::NamespaceItem_10 = { { 0, 0, FILTER_LevelFile }, &VirtualTable_DP__2, static_cast<uint32 ZSerializableBase::*>(&ZENVIRONMENT::m_OffBackColor) };

ZPropertyInfo ZAudioSourceGroup::Info = { &cProperties::NamespaceItem_12.m_Node, &ZEventBase::Info, 0 };
ZDataProperty<bool> cProperties::NamespaceItem_12 = { { &NamespaceItem_13.m_Node, 0, FILTER_LevelFile | FILTER_SavedGame }, &VirtualTable_DP__1, static_cast<bool ZSerializableBase::*>(&ZAudioSourceGroup::m_bLinkSources) };
ZDataProperty<REFTAB> cProperties::NamespaceItem_13 = { { 0, 0, FILTER_LevelFile | FILTER_SavedGame }, &VirtualTable_DP__3, static_cast<REFTAB ZSerializableBase::*>(&ZAudioSourceGroup::m_Sources) };

ZPropertyInfo ZLIST::Info = { &cProperties::NamespaceItem_16.m_Node, &ZGEOM::Info, 0 };
ZVirtualProperty<REFTAB32> cProperties::NamespaceItem_16 = {
    { 0, 0, FILTER_LevelFile | FILTER_SavedGame }, &VirtualTable_VP__4,
    static_cast<void (ZSerializableBase::*)(REFTAB32 &)>(&ZLIST::GetGeomList),
    static_cast<void (ZSerializableBase::*)(const REFTAB32 &)>(&ZLIST::SetGeomList)
};

ZPropertyInfo ZDriving::Info = { 0, &ZVehicle::Info, 0 };

ZPropertyInfo ZCONTROL::Info = { &cProperties::NamespaceItem_24.m_Node, &ZWINGROUP::Info, 0 };
ZDataProperty<ZGEOMREF> cProperties::NamespaceItem_24 = { { &NamespaceItem_25.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__5, static_cast<REF ZSerializableBase::*>(&ZCONTROL::m_rOwner) };
ZDataProperty<unsigned int> cProperties::NamespaceItem_25 = { { &NamespaceItem_26.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__6, static_cast<unsigned int ZSerializableBase::*>(&ZCONTROL::m_dwShortcut) };
ZDataProperty<int> cProperties::NamespaceItem_26 = { { &NamespaceItem_27.m_Node, 0, FILTER_LevelFile | FILTER_SavedGame }, &VirtualTable_DP__7, static_cast<int ZSerializableBase::*>(&ZCONTROL::m_dwId) };
ZDataProperty<unsigned int> cProperties::NamespaceItem_27 = { { &NamespaceItem_28.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__6, static_cast<unsigned int ZSerializableBase::*>(&ZCONTROL::m_dwControlStyle) };
ZDataProperty<unsigned int> cProperties::NamespaceItem_28 = { { &NamespaceItem_29.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__6, static_cast<unsigned int ZSerializableBase::*>(&ZCONTROL::m_dwControlState) };
ZDataProperty<unsigned int> cProperties::NamespaceItem_29 = { { &NamespaceItem_30.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__6, static_cast<unsigned int ZSerializableBase::*>(&ZCONTROL::m_dwStates) };
ZDataProperty<ZGEOMREF> cProperties::NamespaceItem_30 = { { &NamespaceItem_31.m_Node, 0, FILTER_LevelFile | FILTER_SavedGame }, &VirtualTable_DP__5, static_cast<REF ZSerializableBase::*>(&ZCONTROL::m_rLeftControl) };
ZDataProperty<ZGEOMREF> cProperties::NamespaceItem_31 = { { &NamespaceItem_32.m_Node, 0, FILTER_LevelFile | FILTER_SavedGame }, &VirtualTable_DP__5, static_cast<REF ZSerializableBase::*>(&ZCONTROL::m_rRightControl) };
ZDataProperty<ZGEOMREF> cProperties::NamespaceItem_32 = { { &NamespaceItem_33.m_Node, 0, FILTER_LevelFile | FILTER_SavedGame }, &VirtualTable_DP__5, static_cast<REF ZSerializableBase::*>(&ZCONTROL::m_rUpControl) };
ZDataProperty<ZGEOMREF> cProperties::NamespaceItem_33 = { { &NamespaceItem_34.m_Node, 0, FILTER_LevelFile | FILTER_SavedGame }, &VirtualTable_DP__5, static_cast<REF ZSerializableBase::*>(&ZCONTROL::m_rDownControl) };
ZDataProperty<bool> cProperties::NamespaceItem_34 = { { &NamespaceItem_35.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__1, static_cast<bool ZSerializableBase::*>(&ZCONTROL::m_bNotifyControl) };
ZDataProperty<bool> cProperties::NamespaceItem_35 = { { &NamespaceItem_36.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__1, static_cast<bool ZSerializableBase::*>(&ZCONTROL::m_bTextControl) };
ZDataProperty<unsigned int> cProperties::NamespaceItem_36 = { { &NamespaceItem_37.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__6, static_cast<unsigned int ZSerializableBase::*>(&ZCONTROL::m_dwNormalColor) };
ZDataProperty<unsigned int> cProperties::NamespaceItem_37 = { { &NamespaceItem_38.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__6, static_cast<unsigned int ZSerializableBase::*>(&ZCONTROL::m_dwHoverColor) };
ZDataProperty<unsigned int> cProperties::NamespaceItem_38 = { { &NamespaceItem_39.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__6, static_cast<unsigned int ZSerializableBase::*>(&ZCONTROL::m_dwFocusColor) };
ZDataProperty<unsigned int> cProperties::NamespaceItem_39 = { { &NamespaceItem_40.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__6, static_cast<unsigned int ZSerializableBase::*>(&ZCONTROL::m_dwPushColor) };
ZDataProperty<unsigned int> cProperties::NamespaceItem_40 = { { &NamespaceItem_41.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__6, static_cast<unsigned int ZSerializableBase::*>(&ZCONTROL::m_dwDisabledColor) };
ZDataProperty<unsigned int> cProperties::NamespaceItem_41 = { { &NamespaceItem_42.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__6, static_cast<unsigned int ZSerializableBase::*>(&ZCONTROL::m_dwCheckColor) };
ZVirtualProperty<bool> cProperties::NamespaceItem_42 = {
    { &NamespaceItem_43.m_Node, 0, FILTER_LevelFile }, &VirtualTable_VP__1,
    static_cast<void (ZSerializableBase::*)(bool &)>(&ZCONTROL::GetDisabled),
    static_cast<void (ZSerializableBase::*)(const bool &)>(&ZCONTROL::SetDisabled)
};
ZVirtualProperty<bool> cProperties::NamespaceItem_43 = {
    { 0, 0, FILTER_LevelFile }, &VirtualTable_VP__1,
    static_cast<void (ZSerializableBase::*)(bool &)>(&ZCONTROL::GetVisible),
    static_cast<void (ZSerializableBase::*)(const bool &)>(&ZCONTROL::SetVisible)
};

ZPropertyInfo ZScrollbar::Info = { 0, &ZCONTROL::Info, 0 };

ZPropertyInfo ZZoneControl::Info = { &cProperties::NamespaceItem_59.m_Node, &ZEventBase::Info, 0 };
ZDataProperty<ZBitfield<ESecurityZone> > cProperties::NamespaceItem_59 = { { &NamespaceItem_60.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__9, static_cast<ZBitfield<ESecurityZone> ZSerializableBase::*>(&ZZoneControl::m_eZone) };
ZVirtualEnumProperty<ESecurityZone_PATCH> cProperties::NamespaceItem_60 = {
    { &NamespaceItem_61.m_Node, 0, FILTER_LevelFile }, &VirtualTable_VP__10,
    static_cast<void (ZSerializableBase::*)(ESecurityZone_PATCH &)>(static_cast<void (ZZoneControl::*)(ESecurityZone_PATCH &)>(&ZZoneControl::GetZone)),
    static_cast<void (ZSerializableBase::*)(const ESecurityZone_PATCH &)>(&ZZoneControl::SetZone),
    &NamespaceItem_2043
};
ZDataProperty<REFTAB> cProperties::NamespaceItem_61 = { { 0, 0, FILTER_LevelFile }, &VirtualTable_DP__3, static_cast<REFTAB ZSerializableBase::*>(&ZZoneControl::m_Rooms) };

ZPropertyInfo ZBoxPrimitive::Info = { &cProperties::NamespaceItem_63.m_Node, &ZSTDOBJ::Info, 0 };
ZVirtualProperty<float> cProperties::NamespaceItem_63 = {
    { &NamespaceItem_64.m_Node, 0, FILTER_LevelFile | FILTER_SimpleRepack }, &VirtualTable_VP__11,
    static_cast<void (ZSerializableBase::*)(float &)>(&ZBoxPrimitive::GetscaleX),
    static_cast<void (ZSerializableBase::*)(const float &)>(&ZBoxPrimitive::SetscaleX)
};
ZVirtualProperty<float> cProperties::NamespaceItem_64 = {
    { &NamespaceItem_65.m_Node, 0, FILTER_LevelFile | FILTER_SimpleRepack }, &VirtualTable_VP__11,
    static_cast<void (ZSerializableBase::*)(float &)>(&ZBoxPrimitive::GetscaleY),
    static_cast<void (ZSerializableBase::*)(const float &)>(&ZBoxPrimitive::SetscaleY)
};
ZVirtualProperty<float> cProperties::NamespaceItem_65 = {
    { 0, 0, FILTER_LevelFile | FILTER_SimpleRepack }, &VirtualTable_VP__11,
    static_cast<void (ZSerializableBase::*)(float &)>(&ZBoxPrimitive::GetscaleZ),
    static_cast<void (ZSerializableBase::*)(const float &)>(&ZBoxPrimitive::SetscaleZ)
};

ZPropertyInfo ZIKLNKOBJ::Info = { 0, &ZLNKOBJ::Info, 0 };

ZPropertyInfo ZParticleEmitter::Info = { &cProperties::NamespaceItem_75.m_Node, &ZSTDOBJ::Info, 0 };
ZDataProperty<float[3]> cProperties::NamespaceItem_75 = { { &NamespaceItem_76.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__12, static_cast<float (ZSerializableBase::*)[3]>(&ZParticleEmitter::m_vRandomPosition) };
ZDataProperty<short> cProperties::NamespaceItem_76 = { { &NamespaceItem_77.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__13, static_cast<short ZSerializableBase::*>(&ZParticleEmitter::m_lNumParticlesPerEmit) };
ZDataProperty<float[3]> cProperties::NamespaceItem_77 = { { &NamespaceItem_78.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__12, static_cast<float (ZSerializableBase::*)[3]>(&ZParticleEmitter::m_vRandomRotation) };
ZDataProperty<float> cProperties::NamespaceItem_78 = { { &NamespaceItem_79.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__11, static_cast<float ZSerializableBase::*>(&ZParticleEmitter::m_fInterval) };
ZDataProperty<float> cProperties::NamespaceItem_79 = { { &NamespaceItem_80.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__11, static_cast<float ZSerializableBase::*>(&ZParticleEmitter::m_fDeactivate) };
ZDataProperty<float> cProperties::NamespaceItem_80 = { { &NamespaceItem_81.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__11, static_cast<float ZSerializableBase::*>(&ZParticleEmitter::m_fInnerConeAngle) };
ZDataProperty<float> cProperties::NamespaceItem_81 = { { &NamespaceItem_82.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__11, static_cast<float ZSerializableBase::*>(&ZParticleEmitter::m_fOuterConeAngle) };
ZDataProperty<float[3]> cProperties::NamespaceItem_82 = { { &NamespaceItem_83.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__12, static_cast<float (ZSerializableBase::*)[3]>(&ZParticleEmitter::m_vSpeed) };
ZDataProperty<float> cProperties::NamespaceItem_83 = { { &NamespaceItem_84.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__11, static_cast<float ZSerializableBase::*>(&ZParticleEmitter::m_fSpeedVariation) };
ZDataProperty<float> cProperties::NamespaceItem_84 = { { &NamespaceItem_85.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__11, static_cast<float ZSerializableBase::*>(&ZParticleEmitter::m_fSpeedInherit) };
ZDataProperty<float> cProperties::NamespaceItem_85 = { { &NamespaceItem_86.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__11, static_cast<float ZSerializableBase::*>(&ZParticleEmitter::m_fStartDelay) };
ZDataProperty<ZGEOMREF> cProperties::NamespaceItem_86 = { { &NamespaceItem_87.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__5, static_cast<REF ZSerializableBase::*>(&ZParticleEmitter::m_rParticleTemplate) };
ZDataProperty<unsigned int> cProperties::NamespaceItem_87 = { { &NamespaceItem_88.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__6, static_cast<unsigned int ZSerializableBase::*>(&ZParticleEmitter::m_iAnimOffsetEPS) };
ZDataProperty<unsigned int> cProperties::NamespaceItem_88 = { { &NamespaceItem_89.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__6, static_cast<unsigned int ZSerializableBase::*>(&ZParticleEmitter::m_iAnimOffsetSpeed) };
ZDataProperty<bool> cProperties::NamespaceItem_89 = { { &NamespaceItem_90.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__1, static_cast<bool ZSerializableBase::*>(&ZParticleEmitter::m_bLoop) };
ZDataProperty<float> cProperties::NamespaceItem_90 = { { &NamespaceItem_91.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__11, static_cast<float ZSerializableBase::*>(&ZParticleEmitter::m_fLoopInterval) };
ZDataProperty<int> cProperties::NamespaceItem_91 = { { &NamespaceItem_92.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__14, static_cast<int ZSerializableBase::*>(&ZParticleEmitter::m_iLoopCount) };
ZDataProperty<bool> cProperties::NamespaceItem_92 = { { &NamespaceItem_93.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__1, static_cast<bool ZSerializableBase::*>(&ZParticleEmitter::m_bExpandBounds) };
ZDataProperty<bool> cProperties::NamespaceItem_93 = { { &NamespaceItem_94.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__1, static_cast<bool ZSerializableBase::*>(&ZParticleEmitter::m_bSquareSpread) };
ZDataProperty<ZMsg> cProperties::NamespaceItem_94 = { { &NamespaceItem_95.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__15, static_cast<ZMSG ZSerializableBase::*>(&ZParticleEmitter::m_msgActivate) };
ZVirtualProperty<bool> cProperties::NamespaceItem_95 = {
    { &NamespaceItem_96.m_Node, 0, FILTER_LevelFile }, &VirtualTable_VP__1,
    static_cast<void (ZSerializableBase::*)(bool &)>(&ZParticleEmitter::GetbGlobal),
    static_cast<void (ZSerializableBase::*)(const bool &)>(&ZParticleEmitter::SetbGlobal)
};
ZVirtualProperty<bool> cProperties::NamespaceItem_96 = {
    { &NamespaceItem_97.m_Node, 0, FILTER_LevelFile }, &VirtualTable_VP__1,
    static_cast<void (ZSerializableBase::*)(bool &)>(&ZParticleEmitter::GetbHide),
    static_cast<void (ZSerializableBase::*)(const bool &)>(&ZParticleEmitter::SetbHide)
};
ZVirtualProperty<bool> cProperties::NamespaceItem_97 = {
    { &NamespaceItem_98.m_Node, 0, FILTER_LevelFile }, &VirtualTable_VP__1,
    static_cast<void (ZSerializableBase::*)(bool &)>(&ZParticleEmitter::GetbLighting),
    static_cast<void (ZSerializableBase::*)(const bool &)>(&ZParticleEmitter::SetbLighting)
};
ZVirtualProperty<bool> cProperties::NamespaceItem_98 = {
    { &NamespaceItem_99.m_Node, 0, FILTER_LevelFile }, &VirtualTable_VP__1,
    static_cast<void (ZSerializableBase::*)(bool &)>(&ZParticleEmitter::GetbAutoStart),
    static_cast<void (ZSerializableBase::*)(const bool &)>(&ZParticleEmitter::SetbAutoStart)
};
ZVirtualProperty<bool> cProperties::NamespaceItem_99 = {
    { &NamespaceItem_100.m_Node, 0, FILTER_LevelFile }, &VirtualTable_VP__1,
    static_cast<void (ZSerializableBase::*)(bool &)>(&ZParticleEmitter::GetbDeactivate),
    static_cast<void (ZSerializableBase::*)(const bool &)>(&ZParticleEmitter::SetbDeactivate)
};
ZVirtualProperty<ZRTString> cProperties::NamespaceItem_100 = {
    { &NamespaceItem_101.m_Node, 0, FILTER_LevelFile }, &VirtualTable_VP__16,
    static_cast<void (ZSerializableBase::*)(ZRTString &)>(&ZParticleEmitter::GetszParticleTemplateName),
    static_cast<void (ZSerializableBase::*)(const ZRTString &)>(&ZParticleEmitter::SetszParticleTemplateName)
};
ZDataProperty<TIMETYPE> cProperties::NamespaceItem_101 = { { &NamespaceItem_102.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__17, static_cast<TIMETYPE ZSerializableBase::*>(&ZParticleEmitter::m_ttActivationTime) };
ZDataProperty<TIMETYPE> cProperties::NamespaceItem_102 = { { &NamespaceItem_103.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__17, static_cast<TIMETYPE ZSerializableBase::*>(&ZParticleEmitter::m_ttLastEmitterTime) };
ZDataProperty<float[3]> cProperties::NamespaceItem_103 = { { &NamespaceItem_104.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__12, static_cast<float (ZSerializableBase::*)[3]>(&ZParticleEmitter::m_vExplosionSplash) };
ZDataProperty<ZGEOMREF> cProperties::NamespaceItem_104 = { { &NamespaceItem_105.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__5, static_cast<REF ZSerializableBase::*>(&ZParticleEmitter::m_rParticleController) };
ZDataProperty<unsigned int> cProperties::NamespaceItem_105 = { { &NamespaceItem_106.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__6, static_cast<unsigned int ZSerializableBase::*>(&ZParticleEmitter::m_lParticleControllerIndex) };
ZDataProperty<float[3]> cProperties::NamespaceItem_106 = { { &NamespaceItem_107.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__12, static_cast<float (ZSerializableBase::*)[3]>(&ZParticleEmitter::m_vOldParticlePos) };
ZDataProperty<float> cProperties::NamespaceItem_107 = { { 0, 0, FILTER_SavedGame }, &VirtualTable_DP__11, static_cast<float ZSerializableBase::*>(&ZParticleEmitter::m_fTotalLifeTime) };

ZPropertyInfo ZActivateOnSpaceDebug::Info = { 0, &ZEventBase::Info, 0 };

ZPropertyInfo ZHM3LevelControlM12::Info = { &cProperties::NamespaceItem_110.m_Node, &ZHM3LevelControl::Info, 0 };
ZDataProperty<ZGEOMREF> cProperties::NamespaceItem_110 = { { &NamespaceItem_111.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__5, static_cast<REF ZSerializableBase::*>(&ZHM3LevelControlM12::m_rMrX) };
ZDataProperty<ZGEOMREF> cProperties::NamespaceItem_111 = { { &NamespaceItem_112.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__5, static_cast<REF ZSerializableBase::*>(&ZHM3LevelControlM12::m_rAlbino) };
ZDataProperty<ZGEOMREF> cProperties::NamespaceItem_112 = { { &NamespaceItem_113.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__5, static_cast<REF ZSerializableBase::*>(&ZHM3LevelControlM12::m_rAlbinoVictim) };
ZDataProperty<ZGEOMREF> cProperties::NamespaceItem_113 = { { &NamespaceItem_114.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__5, static_cast<REF ZSerializableBase::*>(&ZHM3LevelControlM12::m_rMontre) };
ZDataProperty<ZGEOMREF> cProperties::NamespaceItem_114 = { { &NamespaceItem_115.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__5, static_cast<REF ZSerializableBase::*>(&ZHM3LevelControlM12::m_rMontreAlarm) };
ZDataProperty<ZGEOMREF> cProperties::NamespaceItem_115 = { { &NamespaceItem_116.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__5, static_cast<REF ZSerializableBase::*>(&ZHM3LevelControlM12::m_rCheckInsideMontre) };
ZDataProperty<ZGEOMREF> cProperties::NamespaceItem_116 = { { &NamespaceItem_117.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__5, static_cast<REF ZSerializableBase::*>(&ZHM3LevelControlM12::m_rCheckInsideEntrance) };
ZDataProperty<ZGEOMREF> cProperties::NamespaceItem_117 = { { &NamespaceItem_118.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__5, static_cast<REF ZSerializableBase::*>(&ZHM3LevelControlM12::m_rCheckInsideEntranceTop) };
ZDataProperty<ZGEOMREF> cProperties::NamespaceItem_118 = { { &NamespaceItem_119.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__5, static_cast<REF ZSerializableBase::*>(&ZHM3LevelControlM12::m_rMoveObject) };
ZDataProperty<float[3]> cProperties::NamespaceItem_119 = { { &NamespaceItem_120.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__12, static_cast<float (ZSerializableBase::*)[3]>(&ZHM3LevelControlM12::m_vMoveTo) };
ZDataProperty<float[3]> cProperties::NamespaceItem_120 = { { &NamespaceItem_121.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__12, static_cast<float (ZSerializableBase::*)[3]>(&ZHM3LevelControlM12::m_vMoveFrom) };
ZDataProperty<float> cProperties::NamespaceItem_121 = { { &NamespaceItem_122.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__11, static_cast<float ZSerializableBase::*>(&ZHM3LevelControlM12::m_fMoveTime) };
ZDataProperty<float> cProperties::NamespaceItem_122 = { { &NamespaceItem_123.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__11, static_cast<float ZSerializableBase::*>(&ZHM3LevelControlM12::m_fMoveStartTime) };
ZDataProperty<float> cProperties::NamespaceItem_123 = { { &NamespaceItem_124.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__11, static_cast<float ZSerializableBase::*>(&ZHM3LevelControlM12::m_fXrayYOffset) };
ZDataProperty<bool> cProperties::NamespaceItem_124 = { { &NamespaceItem_125.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__1, static_cast<bool ZSerializableBase::*>(&ZHM3LevelControlM12::m_bHighNoonActive) };
ZDataProperty<bool> cProperties::NamespaceItem_125 = { { &NamespaceItem_126.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__1, static_cast<bool ZSerializableBase::*>(&ZHM3LevelControlM12::m_bHighNoonSilenced) };
ZDataProperty<ZGEOM *> cProperties::NamespaceItem_126 = { { &NamespaceItem_127.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__18, static_cast<ZGEOM *ZSerializableBase::*>(&ZHM3LevelControlM12::m_pCamera) };
ZDataProperty<ZGEOM *> cProperties::NamespaceItem_127 = { { &NamespaceItem_128.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__18, static_cast<ZGEOM *ZSerializableBase::*>(&ZHM3LevelControlM12::m_pCameraFlash) };
ZDataProperty<REFTAB32> cProperties::NamespaceItem_128 = { { &NamespaceItem_129.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__4, static_cast<REFTAB32 ZSerializableBase::*>(&ZHM3LevelControlM12::m_BeginningItems) };
ZDataProperty<REFTAB32> cProperties::NamespaceItem_129 = { { &NamespaceItem_130.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__4, static_cast<REFTAB32 ZSerializableBase::*>(&ZHM3LevelControlM12::m_rtClothlist) };
ZDataProperty<ZSDOwner> cProperties::NamespaceItem_130 = { { &NamespaceItem_131.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__19, static_cast<ZSDOwner ZSerializableBase::*>(&ZHM3LevelControlM12::m_Music) };
ZDataProperty<ZGEOMREF> cProperties::NamespaceItem_131 = { { &NamespaceItem_132.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__5, static_cast<REF ZSerializableBase::*>(&ZHM3LevelControlM12::m_rSecurityDevice) };
ZDataProperty<REFTAB32> cProperties::NamespaceItem_132 = { { &NamespaceItem_133.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__4, static_cast<REFTAB32 ZSerializableBase::*>(&ZHM3LevelControlM12::m_rtSuitcaseBoxes) };
ZDataProperty<ZGEOMREF> cProperties::NamespaceItem_133 = { { 0, 0, FILTER_LevelFile }, &VirtualTable_DP__5, static_cast<REF ZSerializableBase::*>(&ZHM3LevelControlM12::m_rWaterSplashParticleSystem) };

ZPropertyInfo ZHM3WeaponsControl::WeaponInfo::Info = { &cProperties::NamespaceItem_136.m_Node, 0, 0 };
ZDataProperty<ZLNKOBJ *> cProperties::NamespaceItem_136 = { { &NamespaceItem_137.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__20, static_cast<ZLNKOBJ *ZSerializableBase::*>(&ZHM3WeaponsControl::WeaponInfo::m_pGround) };
ZDataProperty<Animation::Header *> cProperties::NamespaceItem_137 = { { &NamespaceItem_138.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__21, static_cast<Animation::Header *ZSerializableBase::*>(&ZHM3WeaponsControl::WeaponInfo::m_pAnimReloadWeapon) };
ZDataProperty<Animation::Header *> cProperties::NamespaceItem_138 = { { &NamespaceItem_139.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__21, static_cast<Animation::Header *ZSerializableBase::*>(&ZHM3WeaponsControl::WeaponInfo::m_pAnimChamberWeapon) };
ZDataProperty<Animation::Header *> cProperties::NamespaceItem_139 = { { 0, 0, FILTER_SavedGame }, &VirtualTable_DP__21, static_cast<Animation::Header *ZSerializableBase::*>(&ZHM3WeaponsControl::WeaponInfo::m_pAnimReloadOneHand) };

ZPropertyInfo CCheckInside::Info = { &cProperties::NamespaceItem_142.m_Node, &ZEventBase::Info, 0 };
ZDataProperty<ZGEOMREF> cProperties::NamespaceItem_142 = { { &NamespaceItem_143.m_Node, 0, FILTER_LevelFile | FILTER_SimpleRepack }, &VirtualTable_DP__5, static_cast<REF ZSerializableBase::*>(&CCheckInside::m_TrackObj) };
ZDataProperty<ZGEOMREF> cProperties::NamespaceItem_143 = { { &NamespaceItem_144.m_Node, 0, FILTER_LevelFile | FILTER_SimpleRepack }, &VirtualTable_DP__5, static_cast<REF ZSerializableBase::*>(&CCheckInside::m_TargetObj) };
ZDataProperty<ZMsg> cProperties::NamespaceItem_144 = { { &NamespaceItem_145.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__15, static_cast<ZMSG ZSerializableBase::*>(&CCheckInside::m_msgEnter) };
ZDataProperty<ZMsg> cProperties::NamespaceItem_145 = { { &NamespaceItem_146.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__15, static_cast<ZMSG ZSerializableBase::*>(&CCheckInside::m_msgLeave) };
ZDataProperty<bool> cProperties::NamespaceItem_146 = { { &NamespaceItem_147.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__1, static_cast<bool ZSerializableBase::*>(&CCheckInside::m_bHide) };
ZDataProperty<bool> cProperties::NamespaceItem_147 = { { &NamespaceItem_148.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__1, static_cast<bool ZSerializableBase::*>(&CCheckInside::m_bUseCameraObject) };
ZDataProperty<bool> cProperties::NamespaceItem_148 = { { &NamespaceItem_149.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__1, static_cast<bool ZSerializableBase::*>(&CCheckInside::m_bListBroadCast) };
ZDataProperty<bool> cProperties::NamespaceItem_149 = { { &NamespaceItem_150.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__1, static_cast<bool ZSerializableBase::*>(&CCheckInside::m_bOneShot) };
ZDataProperty<bool> cProperties::NamespaceItem_150 = { { &NamespaceItem_151.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__1, static_cast<bool ZSerializableBase::*>(&CCheckInside::m_bSendLeaveOnStart) };
ZDataProperty<bool> cProperties::NamespaceItem_151 = { { &NamespaceItem_152.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__1, static_cast<bool ZSerializableBase::*>(&CCheckInside::m_bIsInside) };
ZDataProperty<bool> cProperties::NamespaceItem_152 = { { 0, 0, FILTER_SavedGame }, &VirtualTable_DP__1, static_cast<bool ZSerializableBase::*>(&CCheckInside::m_bFirstUpdate) };
ZEnumEntry cProperties::NamespaceItem_159_eQualityBad = { 0, eQualityBad, "eQualityBad" };
ZEnumEntry cProperties::NamespaceItem_159_eQualityGood = { &NamespaceItem_159_eQualityBad, eQualityGood, "eQualityGood" };
ZEnumEntry cProperties::NamespaceItem_159_eQualitySuper = { &NamespaceItem_159_eQualityGood, eQualitySuper, "eQualitySuper" };
ZEnumEntry cProperties::NamespaceItem_159_eQualityPerfect = { &NamespaceItem_159_eQualitySuper, eQualityPerfect, "eQualityPerfect" };
ZEnumEntry cProperties::NamespaceItem_159_eQualityHitman = { &NamespaceItem_159_eQualityPerfect, eQualityHitman, "eQualityHitman" };
ZEnumInfo cProperties::NamespaceItem_159 = { &NamespaceItem_159_eQualityHitman, "EDressQuality", 4 };

ZPropertyInfo ZHM3HmAs::Info = { &cProperties::NamespaceItem_161.m_Node, &ZGROUP::Info, 0 };
ZDataProperty<ZGEOMREF> cProperties::NamespaceItem_161 = { { &NamespaceItem_162.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__5, static_cast<REF ZSerializableBase::*>(&ZHM3HmAs::m_rClothBundleGroup) };
ZDataProperty<ZAUDIOREF> cProperties::NamespaceItem_162 = { { &NamespaceItem_163.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__22, static_cast<uint32 ZSerializableBase::*>(&ZHM3HmAs::m_FootwearMaterial) };
ZDataProperty<REFTAB> cProperties::NamespaceItem_163 = { { &NamespaceItem_164.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__3, static_cast<REFTAB ZSerializableBase::*>(&ZHM3HmAs::m_rtWeaponsAllowed) };
ZEnumProperty cProperties::NamespaceItem_164 = { { &NamespaceItem_165.m_Node, 0, FILTER_LevelFile }, &VirtualTable_EP, reinterpret_cast<EnumValue ZSerializableBase::*>(&ZHM3HmAs::m_eDressQuality), &NamespaceItem_159 };
ZDataProperty<ZBitfield<ESecurityZone> > cProperties::NamespaceItem_165 = { { &NamespaceItem_166.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__9, static_cast<ZBitfield<ESecurityZone> ZSerializableBase::*>(&ZHM3HmAs::m_AllowedZones) };
ZDataProperty<REFTAB> cProperties::NamespaceItem_166 = { { &NamespaceItem_167.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__3, static_cast<REFTAB ZSerializableBase::*>(&ZHM3HmAs::m_rtItemContainerAllowed) };
ZDataProperty<int> cProperties::NamespaceItem_167 = { { &NamespaceItem_168.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__7, static_cast<int ZSerializableBase::*>(&ZHM3HmAs::m_iDisguiseGroup) };
ZDataProperty<bool> cProperties::NamespaceItem_168 = { { &NamespaceItem_169.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__1, static_cast<bool ZSerializableBase::*>(&ZHM3HmAs::m_bMayUseLadders) };
ZDataProperty<ZRTString> cProperties::NamespaceItem_169 = { { 0, 0, FILTER_LevelFile }, &VirtualTable_DP__16, static_cast<ZRTString ZSerializableBase::*>(&ZHM3HmAs::ExtraOptionName) };

ZPropertyInfo ZWINPIC::Info = { &cProperties::NamespaceItem_171.m_Node, &ZWINOBJ::Info, 0 };
ZDataProperty<unsigned int> cProperties::NamespaceItem_171 = { { &NamespaceItem_172.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__6, static_cast<unsigned int ZSerializableBase::*>(&ZWINPIC::m_iOriginalSizeX) };
ZDataProperty<unsigned int> cProperties::NamespaceItem_172 = { { &NamespaceItem_173.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__6, static_cast<unsigned int ZSerializableBase::*>(&ZWINPIC::m_iOriginalSizeY) };
ZVirtualProperty<unsigned int> cProperties::NamespaceItem_173 = {
    { &NamespaceItem_176.m_Node, 0, FILTER_LevelFile }, &VirtualTable_VP__6,
    static_cast<void (ZSerializableBase::*)(unsigned int &)>(&ZWINPIC::GetPicResourcePrim),
    static_cast<void (ZSerializableBase::*)(const unsigned int &)>(&ZWINPIC::SetPicResourcePrim)
};
ZDataProperty<unsigned int> cProperties::NamespaceItem_176 = { { &NamespaceItem_177.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__6, static_cast<unsigned int ZSerializableBase::*>(&ZWINPIC::m_dwModifications) };
ZDataProperty<float[4]> cProperties::NamespaceItem_177 = { { 0, 0, FILTER_SavedGame }, &VirtualTable_DP__25, static_cast<float (ZSerializableBase::*)[4]>(&ZWINPIC::m_v4UVModified) };

ZPropertyInfo ZAudio_PlaySound::Info = { &cProperties::NamespaceItem_179.m_Node, &ZEventBase::Info, 0 };
ZDataProperty<ZAUDIOREF> cProperties::NamespaceItem_179 = { { &NamespaceItem_180.m_Node, 0, FILTER_LevelFile | FILTER_SavedGame }, &VirtualTable_DP__22, static_cast<uint32 ZSerializableBase::*>(&ZAudio_PlaySound::m_iSound) };
ZDataProperty<ZMsg> cProperties::NamespaceItem_180 = { { &NamespaceItem_181.m_Node, 0, FILTER_LevelFile | FILTER_SavedGame }, &VirtualTable_DP__15, static_cast<ZMSG ZSerializableBase::*>(&ZAudio_PlaySound::m_ActivateMessage) };
ZDataProperty<ZMsg> cProperties::NamespaceItem_181 = { { &NamespaceItem_182.m_Node, 0, FILTER_LevelFile | FILTER_SavedGame }, &VirtualTable_DP__15, static_cast<ZMSG ZSerializableBase::*>(&ZAudio_PlaySound::m_DeactivateMessage) };
ZDataProperty<unsigned int> cProperties::NamespaceItem_182 = { { 0, 0, FILTER_SavedGame }, &VirtualTable_DP__26, static_cast<unsigned int ZSerializableBase::*>(&ZAudio_PlaySound::m_rSoundObject) };

ZPropertyInfo ZProjectileBase::Info = { &cProperties::NamespaceItem_191.m_Node, &ZEventBase::Info, 0 };
ZDataProperty<bool> cProperties::NamespaceItem_191 = { { &NamespaceItem_192.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__1, static_cast<bool ZSerializableBase::*>(&ZProjectileBase::m_bOwnerIsPlayer) };
ZDataProperty<ZGEOMREF> cProperties::NamespaceItem_192 = { { &NamespaceItem_193.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__5, static_cast<REF ZSerializableBase::*>(&ZProjectileBase::m_rWeaponOwner) };
ZDataProperty<ZGEOMREF> cProperties::NamespaceItem_193 = { { &NamespaceItem_194.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__5, static_cast<REF ZSerializableBase::*>(&ZProjectileBase::m_rWeapon) };
ZDataProperty<ZTypedef<int, EHardTypedef_TEnumID> > cProperties::NamespaceItem_194 = { { &NamespaceItem_195.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__27, static_cast<ZTypedef<int, EHardTypedef_TEnumID> ZSerializableBase::*>(&ZProjectileBase::m_eAmmoMaterialEnumId) };
ZDataProperty<ZItemTemplateWeapon *> cProperties::NamespaceItem_195 = { { &NamespaceItem_196.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__28, static_cast<ZItemTemplateWeapon *ZSerializableBase::*>(&ZProjectileBase::m_pWeaponTemplate) };
ZDataProperty<unsigned int> cProperties::NamespaceItem_196 = { { 0, 0, FILTER_SavedGame }, &VirtualTable_DP__6, static_cast<unsigned int ZSerializableBase::*>(&ZProjectileBase::m_lStatusFlag) };

ZPropertyInfo ZProjectile::Info = { &cProperties::NamespaceItem_198.m_Node, &ZProjectileBase::Info, 0 };
ZDataProperty<ZGEOMREF> cProperties::NamespaceItem_198 = { { &NamespaceItem_199.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__5, static_cast<REF ZSerializableBase::*>(&ZProjectile::m_rFlyBySound) };
ZDataProperty<float> cProperties::NamespaceItem_199 = { { &NamespaceItem_200.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__11, static_cast<float ZSerializableBase::*>(&ZProjectile::m_fMetersPerSecond) };
ZDataProperty<float> cProperties::NamespaceItem_200 = { { &NamespaceItem_201.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__11, static_cast<float ZSerializableBase::*>(&ZProjectile::m_fTravelDistance) };
ZDataProperty<float> cProperties::NamespaceItem_201 = { { &NamespaceItem_202.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__11, static_cast<float ZSerializableBase::*>(&ZProjectile::m_fMaxTravelDistance) };
ZDataProperty<ZGEOMREF> cProperties::NamespaceItem_202 = { { &NamespaceItem_203.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__5, static_cast<REF ZSerializableBase::*>(&ZProjectile::m_rLastRefHit) };
ZDataProperty<float> cProperties::NamespaceItem_203 = { { &NamespaceItem_204.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__11, static_cast<float ZSerializableBase::*>(&ZProjectile::m_fRemFrameTime) };
ZDataProperty<float[3]> cProperties::NamespaceItem_204 = { { &NamespaceItem_205.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__12, static_cast<float (ZSerializableBase::*)[3]>(&ZProjectile::m_vOrigin) };
ZDataProperty<int> cProperties::NamespaceItem_205 = { { &NamespaceItem_206.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__14, static_cast<int ZSerializableBase::*>(&ZProjectile::m_nHitCount) };
ZVirtualProperty<bool> cProperties::NamespaceItem_206 = {
    { &NamespaceItem_207.m_Node, 0, FILTER_LevelFile }, &VirtualTable_VP__1,
    static_cast<void (ZSerializableBase::*)(bool &)>(&ZProjectile::GetbCanPenetrate),
    static_cast<void (ZSerializableBase::*)(const bool &)>(&ZProjectile::SetbCanPenetrate)
};
ZDataProperty<unsigned int> cProperties::NamespaceItem_207 = { { 0, 0, FILTER_SavedGame }, &VirtualTable_DP__6, static_cast<unsigned int ZSerializableBase::*>(&ZProjectile::m_lStatusFlag) };

ZPropertyInfo ZProjectileBallistic::Info = { &cProperties::NamespaceItem_209.m_Node, &ZProjectileBase::Info, 0 };
ZDataProperty<float> cProperties::NamespaceItem_209 = { { &NamespaceItem_210.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__11, static_cast<float ZSerializableBase::*>(&ZProjectileBallistic::m_fTimer) };
ZDataProperty<bool> cProperties::NamespaceItem_210 = { { &NamespaceItem_211.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__1, static_cast<bool ZSerializableBase::*>(&ZProjectileBallistic::m_bDeactivate) };
ZDataProperty<float> cProperties::NamespaceItem_211 = { { &NamespaceItem_212.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__11, static_cast<float ZSerializableBase::*>(&ZProjectileBallistic::m_fActivationTime) };
ZDataProperty<float> cProperties::NamespaceItem_212 = { { &NamespaceItem_213.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__11, static_cast<float ZSerializableBase::*>(&ZProjectileBallistic::m_fLastHitTime) };
ZDataProperty<float[3]> cProperties::NamespaceItem_213 = { { 0, 0, FILTER_SavedGame }, &VirtualTable_DP__12, static_cast<float (ZSerializableBase::*)[3]>(&ZProjectileBallistic::m_vColiNormal) };

ZPropertyInfo CLightOnOff::Info = { 0, &ZEventBase::Info, 0 };

ZPropertyInfo ZHM3CameraClassBase::Info = { &cProperties::NamespaceItem_219.m_Node, &ZCAMERA::Info, 0 };
ZDataProperty<unsigned int[4]> cProperties::NamespaceItem_219 = { { &NamespaceItem_220.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__29, static_cast<unsigned int (ZSerializableBase::*)[4]>(&ZHM3CameraClassBase::m_ViewPort) };
ZDataProperty<float> cProperties::NamespaceItem_220 = { { 0, 0, FILTER_SavedGame }, &VirtualTable_DP__11, static_cast<float ZSerializableBase::*>(&ZHM3CameraClassBase::m_fOrigFOV) };

ZPropertyInfo ZHM3CameraClass::Info = { 0, &ZHM3CameraClassBase::Info, 0 };

ZPropertyInfo CGfxHandlerHitman3::Info = { 0, &ZWinGfxHandler::Info, 0 };

ZPropertyInfo ZHM3Button::Info = { 0, &ZBUTTON::Info, 0 };

ZPropertyInfo ZObjectMover::Info = { &cProperties::NamespaceItem_232.m_Node, &ZEventBase::Info, 0 };
ZDataProperty<REFTAB> cProperties::NamespaceItem_232 = { { &NamespaceItem_233.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__3, static_cast<REFTAB ZSerializableBase::*>(&ZObjectMover::m_rtWaypoints) };
ZDataProperty<float> cProperties::NamespaceItem_233 = { { &NamespaceItem_234.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__11, static_cast<float ZSerializableBase::*>(&ZObjectMover::m_fUnitPerSec) };
ZDataProperty<bool> cProperties::NamespaceItem_234 = { { &NamespaceItem_235.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__1, static_cast<bool ZSerializableBase::*>(&ZObjectMover::m_bActivateEffect) };
ZDataProperty<ZGEOMREF> cProperties::NamespaceItem_235 = { { &NamespaceItem_236.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__5, static_cast<REF ZSerializableBase::*>(&ZObjectMover::m_rEffectGroup) };
ZDataProperty<ZGEOMREF> cProperties::NamespaceItem_236 = { { &NamespaceItem_237.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__5, static_cast<REF ZSerializableBase::*>(&ZObjectMover::m_rItemOwner) };
ZDataProperty<ZGEOMREF> cProperties::NamespaceItem_237 = { { &NamespaceItem_238.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__5, static_cast<REF ZSerializableBase::*>(&ZObjectMover::m_currentWaypoint) };
ZDataProperty<int> cProperties::NamespaceItem_238 = { { &NamespaceItem_239.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__14, static_cast<int ZSerializableBase::*>(&ZObjectMover::m_iWaypointIndex) };
ZDataProperty<bool> cProperties::NamespaceItem_239 = { { &NamespaceItem_240.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__1, static_cast<bool ZSerializableBase::*>(&ZObjectMover::m_bRunning) };
ZDataProperty<bool> cProperties::NamespaceItem_240 = { { &NamespaceItem_241.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__1, static_cast<bool ZSerializableBase::*>(&ZObjectMover::m_bEnoughWaypoints) };
ZDataProperty<bool> cProperties::NamespaceItem_241 = { { &NamespaceItem_242.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__1, static_cast<bool ZSerializableBase::*>(&ZObjectMover::m_bEffectPlayed) };
ZDataProperty<float[3]> cProperties::NamespaceItem_242 = { { &NamespaceItem_243.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__12, static_cast<float (ZSerializableBase::*)[3]>(&ZObjectMover::m_WaypointPos) };
ZDataProperty<float[9]> cProperties::NamespaceItem_243 = { { &NamespaceItem_244.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__30, static_cast<float (ZSerializableBase::*)[9]>(&ZObjectMover::m_WaypointMatrix) };
ZDataProperty<float[9]> cProperties::NamespaceItem_244 = { { &NamespaceItem_245.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__30, static_cast<float (ZSerializableBase::*)[9]>(&ZObjectMover::m_currentMatrix) };
ZDataProperty<float[3]> cProperties::NamespaceItem_245 = { { &NamespaceItem_246.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__12, static_cast<float (ZSerializableBase::*)[3]>(&ZObjectMover::m_currentPosition) };
ZDataProperty<float[3]> cProperties::NamespaceItem_246 = { { &NamespaceItem_247.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__12, static_cast<float (ZSerializableBase::*)[3]>(&ZObjectMover::m_vMoveVector) };
ZDataProperty<float[3]> cProperties::NamespaceItem_247 = { { &NamespaceItem_248.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__12, static_cast<float (ZSerializableBase::*)[3]>(&ZObjectMover::m_vUnitVector) };
ZDataProperty<float> cProperties::NamespaceItem_248 = { { 0, 0, FILTER_SavedGame }, &VirtualTable_DP__11, static_cast<float ZSerializableBase::*>(&ZObjectMover::m_fRemainingDistance) };

ZPropertyInfo ZVideoPlayer::Info = { &cProperties::NamespaceItem_254.m_Node, &ZEventBase::Info, 0 };
ZEnumEntry cProperties::NamespaceItem_252_FULL = { 0, FULL, "FULL" };
ZEnumEntry cProperties::NamespaceItem_252_KEEPASPECT = { &NamespaceItem_252_FULL, KEEPASPECT, "KEEPASPECT" };
ZEnumEntry cProperties::NamespaceItem_252_FREE = { &NamespaceItem_252_KEEPASPECT, FREE, "FREE" };
ZEnumInfo cProperties::NamespaceItem_252 = { &NamespaceItem_252_FREE, "eDisplayMode", 4 };
ZEnumEntry cProperties::NamespaceItem_253_NO = { 0, NO, "NO" };
ZEnumEntry cProperties::NamespaceItem_253_BEFORE = { &NamespaceItem_253_NO, BEFORE, "BEFORE" };
ZEnumEntry cProperties::NamespaceItem_253_AFTER = { &NamespaceItem_253_BEFORE, AFTER, "AFTER" };
ZEnumEntry cProperties::NamespaceItem_253_BOTH = { &NamespaceItem_253_AFTER, BOTH, "BOTH" };
ZEnumInfo cProperties::NamespaceItem_253 = { &NamespaceItem_253_BOTH, "EDisableRender", 4 };
ZDataProperty<ZRTString> cProperties::NamespaceItem_254 = { { &NamespaceItem_255.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__16, static_cast<ZRTString ZSerializableBase::*>(&ZVideoPlayer::m_pszFilename) };
ZDataProperty<bool> cProperties::NamespaceItem_255 = { { &NamespaceItem_256.m_Node, 0, FILTER_LevelFile | FILTER_SavedGame }, &VirtualTable_DP__1, static_cast<bool ZSerializableBase::*>(&ZVideoPlayer::m_bAutoStart) };
ZDataProperty<bool> cProperties::NamespaceItem_256 = { { &NamespaceItem_257.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__1, static_cast<bool ZSerializableBase::*>(&ZVideoPlayer::m_bLoop) };
ZDataProperty<ZRTString> cProperties::NamespaceItem_257 = { { &NamespaceItem_258.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__16, static_cast<ZRTString ZSerializableBase::*>(&ZVideoPlayer::m_pszPushSceneOnEnd) };
ZEnumProperty cProperties::NamespaceItem_258 = { { &NamespaceItem_259.m_Node, 0, FILTER_LevelFile }, &VirtualTable_EP, reinterpret_cast<EnumValue ZSerializableBase::*>(&ZVideoPlayer::DisplayMode), &NamespaceItem_252 };
ZDataProperty<float> cProperties::NamespaceItem_259 = { { &NamespaceItem_260.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__11, static_cast<float ZSerializableBase::*>(&ZVideoPlayer::m_fXFactor) };
ZDataProperty<float> cProperties::NamespaceItem_260 = { { &NamespaceItem_261.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__11, static_cast<float ZSerializableBase::*>(&ZVideoPlayer::m_fYFactor) };
ZDataProperty<bool> cProperties::NamespaceItem_261 = { { &NamespaceItem_262.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__1, static_cast<bool ZSerializableBase::*>(&ZVideoPlayer::m_bMustFinish) };
ZDataProperty<ZGEOMREF> cProperties::NamespaceItem_262 = { { &NamespaceItem_263.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__5, static_cast<REF ZSerializableBase::*>(&ZVideoPlayer::m_rEndMessageTarget) };
ZDataProperty<ZMsg> cProperties::NamespaceItem_263 = { { &NamespaceItem_264.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__15, static_cast<ZMSG ZSerializableBase::*>(&ZVideoPlayer::m_msgEndMessage) };
ZDataProperty<ZRTString> cProperties::NamespaceItem_264 = { { &NamespaceItem_265.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__16, static_cast<ZRTString ZSerializableBase::*>(&ZVideoPlayer::m_sSubtitleFolder) };
ZEnumProperty cProperties::NamespaceItem_265 = { { 0, 0, FILTER_LevelFile }, &VirtualTable_EP, reinterpret_cast<EnumValue ZSerializableBase::*>(&ZVideoPlayer::m_eDisableRender), &NamespaceItem_253 };

ZPropertyInfo ZSHADOWMESHOBJ::Info = { &cProperties::NamespaceItem_268.m_Node, &ZSTDOBJ::Info, 0 };
ZDataProperty<int> cProperties::NamespaceItem_268 = { { &NamespaceItem_269.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__14, static_cast<int ZSerializableBase::*>(&ZSHADOWMESHOBJ::m_iFlags) };
ZDataProperty<ZGEOMREF> cProperties::NamespaceItem_269 = { { 0, 0, FILTER_LevelFile }, &VirtualTable_DP__5, static_cast<REF ZSerializableBase::*>(&ZSHADOWMESHOBJ::m_rLight) };

ZPropertyInfo ZScrollArea::Info = { 0, &ZCONTROL::Info, 0 };

ZPropertyInfo ZLightSwitch::Info = { &cProperties::NamespaceItem_287.m_Node, &ZEventBase::Info, 0 };
ZDataProperty<ZAUDIOREF> cProperties::NamespaceItem_287 = { { &NamespaceItem_288.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__22, static_cast<uint32 ZSerializableBase::*>(&ZLightSwitch::m_rSwitchSound) };
ZDataProperty<REFTAB> cProperties::NamespaceItem_288 = { { &NamespaceItem_289.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__3, static_cast<REFTAB ZSerializableBase::*>(&ZLightSwitch::m_AffectedRooms) };
ZDataProperty<bool> cProperties::NamespaceItem_289 = { { &NamespaceItem_290.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__1, static_cast<bool ZSerializableBase::*>(&ZLightSwitch::m_bInitiallyOn) };
ZDataProperty<REFTAB> cProperties::NamespaceItem_290 = { { &NamespaceItem_291.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__3, static_cast<REFTAB ZSerializableBase::*>(&ZLightSwitch::m_OnGeoms) };
ZDataProperty<REFTAB> cProperties::NamespaceItem_291 = { { &NamespaceItem_292.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__3, static_cast<REFTAB ZSerializableBase::*>(&ZLightSwitch::m_OffGeoms) };
ZDataProperty<bool> cProperties::NamespaceItem_292 = { { &NamespaceItem_293.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__1, static_cast<bool ZSerializableBase::*>(&ZLightSwitch::m_bState) };
ZDataProperty<bool> cProperties::NamespaceItem_293 = { { &NamespaceItem_294.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__1, static_cast<bool ZSerializableBase::*>(&ZLightSwitch::m_bAllBroken) };
ZDataProperty<bool> cProperties::NamespaceItem_294 = { { &NamespaceItem_295.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__1, static_cast<bool ZSerializableBase::*>(&ZLightSwitch::m_bMainPower) };
ZDataProperty<REFTAB> cProperties::NamespaceItem_295 = { { &NamespaceItem_296.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__3, static_cast<REFTAB ZSerializableBase::*>(&ZLightSwitch::m_Subscribers) };
ZDataProperty<float> cProperties::NamespaceItem_296 = { { 0, 0, FILTER_SavedGame }, &VirtualTable_DP__11, static_cast<float ZSerializableBase::*>(&ZLightSwitch::m_fDelay) };

ZPropertyInfo ZParticleTemplate::Info = { &cProperties::NamespaceItem_299.m_Node, &ZSTDOBJ::Info, 0 };
ZDataProperty<float[3]> cProperties::NamespaceItem_299 = { { &NamespaceItem_300.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__12, static_cast<float (ZSerializableBase::*)[3]>(&ZParticleTemplate::m_vGravity) };
ZDataProperty<float> cProperties::NamespaceItem_300 = { { &NamespaceItem_301.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__11, static_cast<float ZSerializableBase::*>(&ZParticleTemplate::m_fFriction) };
ZDataProperty<float> cProperties::NamespaceItem_301 = { { &NamespaceItem_302.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__11, static_cast<float ZSerializableBase::*>(&ZParticleTemplate::m_fMaxAge) };
ZDataProperty<float> cProperties::NamespaceItem_302 = { { &NamespaceItem_303.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__11, static_cast<float ZSerializableBase::*>(&ZParticleTemplate::m_fAgeVariation) };
ZDataProperty<float> cProperties::NamespaceItem_303 = { { &NamespaceItem_304.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__11, static_cast<float ZSerializableBase::*>(&ZParticleTemplate::m_fScale) };
ZDataProperty<float> cProperties::NamespaceItem_304 = { { &NamespaceItem_305.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__11, static_cast<float ZSerializableBase::*>(&ZParticleTemplate::m_fScaleVariation) };
ZDataProperty<float> cProperties::NamespaceItem_305 = { { &NamespaceItem_306.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__11, static_cast<float ZSerializableBase::*>(&ZParticleTemplate::m_fScaleVel) };
ZDataProperty<float> cProperties::NamespaceItem_306 = { { &NamespaceItem_307.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__11, static_cast<float ZSerializableBase::*>(&ZParticleTemplate::m_fScaleAcc) };
ZDataProperty<float> cProperties::NamespaceItem_307 = { { &NamespaceItem_308.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__11, static_cast<float ZSerializableBase::*>(&ZParticleTemplate::m_fAngleSpeed) };
ZDataProperty<float> cProperties::NamespaceItem_308 = { { &NamespaceItem_309.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__11, static_cast<float ZSerializableBase::*>(&ZParticleTemplate::m_fAngleSpeedVel) };
ZDataProperty<float> cProperties::NamespaceItem_309 = { { &NamespaceItem_310.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__11, static_cast<float ZSerializableBase::*>(&ZParticleTemplate::m_fAngleSpeedAcc) };
ZDataProperty<bool> cProperties::NamespaceItem_310 = { { &NamespaceItem_311.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__1, static_cast<bool ZSerializableBase::*>(&ZParticleTemplate::m_bRandomStartAngle) };
ZDataProperty<bool> cProperties::NamespaceItem_311 = { { &NamespaceItem_312.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__1, static_cast<bool ZSerializableBase::*>(&ZParticleTemplate::m_bAlignWithEmitterDir) };
ZDataProperty<bool> cProperties::NamespaceItem_312 = { { &NamespaceItem_313.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__1, static_cast<bool ZSerializableBase::*>(&ZParticleTemplate::m_bAlignWithParticleDir) };
ZDataProperty<float> cProperties::NamespaceItem_313 = { { &NamespaceItem_314.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__11, static_cast<float ZSerializableBase::*>(&ZParticleTemplate::m_fAngleStart) };
ZDataProperty<float> cProperties::NamespaceItem_314 = { { &NamespaceItem_315.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__11, static_cast<float ZSerializableBase::*>(&ZParticleTemplate::m_fMotionStretch) };
ZDataProperty<float[3]> cProperties::NamespaceItem_315 = { { &NamespaceItem_316.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__12, static_cast<float (ZSerializableBase::*)[3]>(&ZParticleTemplate::m_vWindSpeed) };
ZDataProperty<float> cProperties::NamespaceItem_316 = { { &NamespaceItem_317.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__11, static_cast<float ZSerializableBase::*>(&ZParticleTemplate::m_fWindForce) };
ZDataProperty<float> cProperties::NamespaceItem_317 = { { &NamespaceItem_318.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__11, static_cast<float ZSerializableBase::*>(&ZParticleTemplate::m_fCollisionRate) };
ZDataProperty<float> cProperties::NamespaceItem_318 = { { &NamespaceItem_319.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__11, static_cast<float ZSerializableBase::*>(&ZParticleTemplate::m_fRestitutionFactor) };
ZDataProperty<int> cProperties::NamespaceItem_319 = { { &NamespaceItem_320.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__7, static_cast<int ZSerializableBase::*>(&ZParticleTemplate::m_lColorRepeat) };
ZDataProperty<bool> cProperties::NamespaceItem_320 = { { &NamespaceItem_321.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__1, static_cast<bool ZSerializableBase::*>(&ZParticleTemplate::m_bFake3dRotation) };
ZDataProperty<bool> cProperties::NamespaceItem_321 = { { &NamespaceItem_322.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__1, static_cast<bool ZSerializableBase::*>(&ZParticleTemplate::m_bRandomTrajectoryEnvelope) };
ZDataProperty<bool> cProperties::NamespaceItem_322 = { { &NamespaceItem_323.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__1, static_cast<bool ZSerializableBase::*>(&ZParticleTemplate::m_bRandomRotationDir) };
ZDataProperty<ZGEOMREF> cProperties::NamespaceItem_323 = { { &NamespaceItem_324.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__5, static_cast<REF ZSerializableBase::*>(&ZParticleTemplate::m_rNextTemplate) };
ZDataProperty<unsigned int> cProperties::NamespaceItem_324 = { { &NamespaceItem_325.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__6, static_cast<unsigned int ZSerializableBase::*>(&ZParticleTemplate::m_lPrimsTable) };
ZDataProperty<ZFILENAME> cProperties::NamespaceItem_325 = { { &NamespaceItem_326.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__33, static_cast<ZRTString ZSerializableBase::*>(&ZParticleTemplate::m_pszFileName) };
ZDataProperty<ZRTString> cProperties::NamespaceItem_326 = { { &NamespaceItem_327.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__16, static_cast<ZRTString ZSerializableBase::*>(&ZParticleTemplate::m_szNextTemplateName) };
ZDataProperty<float> cProperties::NamespaceItem_327 = { { &NamespaceItem_328.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__11, static_cast<float ZSerializableBase::*>(&ZParticleTemplate::m_fChanceTransfer) };
ZDataProperty<float[8][4]> cProperties::NamespaceItem_328 = { { 0, 0, FILTER_LevelFile }, &VirtualTable_DP__34, static_cast<float (ZSerializableBase::*)[8][4]>(&ZParticleTemplate::m_vColorKeys) };

ZPropertyInfo ZParticleController::Info = { 0, &ZSTDOBJ::Info, 0 };

ZPropertyInfo ZStartAnim::Info = { &cProperties::NamespaceItem_340.m_Node, &ZEventBase::Info, 0 };
ZDataProperty<ZGEOMREF> cProperties::NamespaceItem_340 = { { &NamespaceItem_341.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__5, static_cast<REF ZSerializableBase::*>(&ZStartAnim::m_rStartPos) };
ZDataProperty<ZRTString> cProperties::NamespaceItem_341 = { { &NamespaceItem_342.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__16, static_cast<ZRTString ZSerializableBase::*>(&ZStartAnim::m_pszName) };
ZDataProperty<bool> cProperties::NamespaceItem_342 = { { &NamespaceItem_343.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__1, static_cast<bool ZSerializableBase::*>(&ZStartAnim::m_bUseAnimHandle) };
ZDataProperty<float> cProperties::NamespaceItem_343 = { { 0, 0, FILTER_LevelFile }, &VirtualTable_DP__11, static_cast<float ZSerializableBase::*>(&ZStartAnim::m_fSpeed) };

ZPropertyInfo ZToggleStart::Info = { &cProperties::NamespaceItem_345.m_Node, &ZEventBase::Info, 0 };
ZDataProperty<int> cProperties::NamespaceItem_345 = { { &NamespaceItem_346.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__7, static_cast<int ZSerializableBase::*>(&ZToggleStart::m_dwKey) };
ZVirtualProperty<REFTAB32> cProperties::NamespaceItem_346 = {
    { 0, 0, FILTER_LevelFile }, &VirtualTable_VP__4,
    static_cast<void (ZSerializableBase::*)(REFTAB32 &)>(&ZToggleStart::GetStartPoses),
    static_cast<void (ZSerializableBase::*)(const REFTAB32 &)>(&ZToggleStart::SetStartPoses)
};

ZPropertyInfo ZShatter::Info = { &cProperties::NamespaceItem_350.m_Node, &ZEventBase::Info, 0 };
ZDataProperty<unsigned char> cProperties::NamespaceItem_350 = { { &NamespaceItem_351.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__35, static_cast<unsigned char ZSerializableBase::*>(&ZShatter::m_Status) };
ZDataProperty<ZGEOMREF> cProperties::NamespaceItem_351 = { { &NamespaceItem_352.m_Node, 0, FILTER_LevelFile | FILTER_SavedGame }, &VirtualTable_DP__5, static_cast<REF ZSerializableBase::*>(&ZShatter::m_rShardsGroup) };
ZVirtualProperty<REFTAB32> cProperties::NamespaceItem_352 = {
    { &NamespaceItem_353.m_Node, 0, FILTER_LevelFile }, &VirtualTable_VP__4,
    static_cast<void (ZSerializableBase::*)(REFTAB32 &)>(&ZShatter::GetRemovals),
    static_cast<void (ZSerializableBase::*)(const REFTAB32 &)>(&ZShatter::SetRemovals)
};
ZVirtualProperty<REFTAB32> cProperties::NamespaceItem_353 = {
    { &NamespaceItem_354.m_Node, 0, FILTER_LevelFile }, &VirtualTable_VP__4,
    static_cast<void (ZSerializableBase::*)(REFTAB32 &)>(&ZShatter::GetRemains),
    static_cast<void (ZSerializableBase::*)(const REFTAB32 &)>(&ZShatter::SetRemains)
};
ZVirtualProperty<bool> cProperties::NamespaceItem_354 = {
    { &NamespaceItem_355.m_Node, 0, FILTER_LevelFile }, &VirtualTable_VP__1,
    static_cast<void (ZSerializableBase::*)(bool &)>(&ZShatter::GetAlignPivot),
    static_cast<void (ZSerializableBase::*)(const bool &)>(&ZShatter::SetAlignPivot)
};
ZDataProperty<ZAUDIOREF> cProperties::NamespaceItem_355 = { { &NamespaceItem_356.m_Node, 0, FILTER_LevelFile | FILTER_SavedGame }, &VirtualTable_DP__22, static_cast<uint32 ZSerializableBase::*>(&ZShatter::m_rSound) };
ZDataProperty<ZAUDIOREF> cProperties::NamespaceItem_356 = { { &NamespaceItem_357.m_Node, 0, FILTER_LevelFile | FILTER_SavedGame }, &VirtualTable_DP__22, static_cast<uint32 ZSerializableBase::*>(&ZShatter::m_rMaterial) };
ZDataProperty<ZAUDIOREF> cProperties::NamespaceItem_357 = { { &NamespaceItem_358.m_Node, 0, FILTER_LevelFile | FILTER_SavedGame }, &VirtualTable_DP__22, static_cast<uint32 ZSerializableBase::*>(&ZShatter::m_rShardMaterial) };
ZDataProperty<float> cProperties::NamespaceItem_358 = { { &NamespaceItem_359.m_Node, 0, FILTER_LevelFile | FILTER_SavedGame }, &VirtualTable_DP__11, static_cast<float ZSerializableBase::*>(&ZShatter::m_fEnergy) };
ZVirtualProperty<bool> cProperties::NamespaceItem_359 = {
    { &NamespaceItem_360.m_Node, 0, FILTER_LevelFile }, &VirtualTable_VP__1,
    static_cast<void (ZSerializableBase::*)(bool &)>(&ZShatter::GetProjectileHit),
    static_cast<void (ZSerializableBase::*)(const bool &)>(&ZShatter::SetProjectileHit)
};
ZVirtualProperty<bool> cProperties::NamespaceItem_360 = {
    { &NamespaceItem_361.m_Node, 0, FILTER_LevelFile }, &VirtualTable_VP__1,
    static_cast<void (ZSerializableBase::*)(bool &)>(&ZShatter::GetFrozen),
    static_cast<void (ZSerializableBase::*)(const bool &)>(&ZShatter::SetFrozen)
};
ZVirtualProperty<bool> cProperties::NamespaceItem_361 = {
    { 0, 0, FILTER_LevelFile }, &VirtualTable_VP__1,
    static_cast<void (ZSerializableBase::*)(bool &)>(&ZShatter::GetVital),
    static_cast<void (ZSerializableBase::*)(const bool &)>(&ZShatter::SetVital)
};

ZPropertyInfo ZRoomShatterList::Info = { 0, &ZEventBase::Info, 0 };

ZPropertyInfo ZActionMenu::Info = { &cProperties::NamespaceItem_375.m_Node, &ZEventBase::Info, 0 };
ZDataProperty<ZGEOMREF> cProperties::NamespaceItem_375 = { { &NamespaceItem_376.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__5, static_cast<REF ZSerializableBase::*>(&ZActionMenu::m_rMoreSymbol) };
ZDataProperty<ZGEOMREF> cProperties::NamespaceItem_376 = { { &NamespaceItem_377.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__5, static_cast<REF ZSerializableBase::*>(&ZActionMenu::m_rFocusBar) };
ZDataProperty<ZGEOMREF> cProperties::NamespaceItem_377 = { { &NamespaceItem_378.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__5, static_cast<REF ZSerializableBase::*>(&ZActionMenu::m_rButtonSymbol) };
ZDataProperty<ZGEOMREF> cProperties::NamespaceItem_378 = { { &NamespaceItem_379.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__5, static_cast<REF ZSerializableBase::*>(&ZActionMenu::m_rBigButtonSymbol_PcOnly) };
ZDataProperty<ZGEOMREF> cProperties::NamespaceItem_379 = { { &NamespaceItem_380.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__5, static_cast<REF ZSerializableBase::*>(&ZActionMenu::m_rButtonSymbolChar_PcOnly) };
ZDataProperty<ZGEOMREF> cProperties::NamespaceItem_380 = { { &NamespaceItem_381.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__5, static_cast<REF ZSerializableBase::*>(&ZActionMenu::m_rButtonSymbolChar_PcOnlyOutline) };
ZDataProperty<float> cProperties::NamespaceItem_381 = { { &NamespaceItem_382.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__11, static_cast<float ZSerializableBase::*>(&ZActionMenu::m_fXPos) };
ZDataProperty<float> cProperties::NamespaceItem_382 = { { &NamespaceItem_383.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__11, static_cast<float ZSerializableBase::*>(&ZActionMenu::m_fYPos) };
ZDataProperty<ZGEOMREF> cProperties::NamespaceItem_383 = { { 0, 0, FILTER_LevelFile }, &VirtualTable_DP__5, static_cast<REF ZSerializableBase::*>(&ZActionMenu::m_rActiveLineObjectsGroup) };

ZPropertyInfo ZPickupMenu::Info = { &cProperties::NamespaceItem_385.m_Node, &ZEventBase::Info, 0 };
ZDataProperty<ZGEOMREF> cProperties::NamespaceItem_385 = { { &NamespaceItem_386.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__5, static_cast<REF ZSerializableBase::*>(&ZPickupMenu::m_rMoreSymbol) };
ZDataProperty<ZGEOMREF> cProperties::NamespaceItem_386 = { { &NamespaceItem_387.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__5, static_cast<REF ZSerializableBase::*>(&ZPickupMenu::m_rFocusBar) };
ZDataProperty<ZGEOMREF> cProperties::NamespaceItem_387 = { { &NamespaceItem_388.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__5, static_cast<REF ZSerializableBase::*>(&ZPickupMenu::m_rButtonSymbol) };
ZDataProperty<ZGEOMREF> cProperties::NamespaceItem_388 = { { &NamespaceItem_389.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__5, static_cast<REF ZSerializableBase::*>(&ZPickupMenu::m_rBigButtonSymbol_PcOnly) };
ZDataProperty<ZGEOMREF> cProperties::NamespaceItem_389 = { { &NamespaceItem_390.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__5, static_cast<REF ZSerializableBase::*>(&ZPickupMenu::m_rButtonSymbolChar_PcOnly) };
ZDataProperty<ZGEOMREF> cProperties::NamespaceItem_390 = { { &NamespaceItem_391.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__5, static_cast<REF ZSerializableBase::*>(&ZPickupMenu::m_rButtonSymbolChar_PcOnlyOutline) };
ZDataProperty<float> cProperties::NamespaceItem_391 = { { &NamespaceItem_392.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__11, static_cast<float ZSerializableBase::*>(&ZPickupMenu::m_fXPos) };
ZDataProperty<float> cProperties::NamespaceItem_392 = { { &NamespaceItem_393.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__11, static_cast<float ZSerializableBase::*>(&ZPickupMenu::m_fYPos) };
ZDataProperty<ZGEOMREF> cProperties::NamespaceItem_393 = { { 0, 0, FILTER_LevelFile }, &VirtualTable_DP__5, static_cast<REF ZSerializableBase::*>(&ZPickupMenu::m_rActiveLineObjectsGroup) };

ZPropertyInfo ZDropDisplay::Info = { &cProperties::NamespaceItem_395.m_Node, &ZEventBase::Info, 0 };
ZDataProperty<ZGEOMREF> cProperties::NamespaceItem_395 = { { &NamespaceItem_396.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__5, static_cast<REF ZSerializableBase::*>(&ZDropDisplay::m_rText) };
ZDataProperty<ZGEOMREF> cProperties::NamespaceItem_396 = { { &NamespaceItem_397.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__5, static_cast<REF ZSerializableBase::*>(&ZDropDisplay::m_rTextOutline) };
ZDataProperty<ZGEOMREF> cProperties::NamespaceItem_397 = { { &NamespaceItem_398.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__5, static_cast<REF ZSerializableBase::*>(&ZDropDisplay::m_rFocusBar) };
ZDataProperty<ZGEOMREF> cProperties::NamespaceItem_398 = { { &NamespaceItem_399.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__5, static_cast<REF ZSerializableBase::*>(&ZDropDisplay::m_rButtonSymbol) };
ZDataProperty<ZGEOMREF> cProperties::NamespaceItem_399 = { { &NamespaceItem_400.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__5, static_cast<REF ZSerializableBase::*>(&ZDropDisplay::m_rBigButtonSymbol_PcOnly) };
ZDataProperty<ZGEOMREF> cProperties::NamespaceItem_400 = { { &NamespaceItem_401.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__5, static_cast<REF ZSerializableBase::*>(&ZDropDisplay::m_rButtonSymbolChar_PcOnly) };
ZDataProperty<ZGEOMREF> cProperties::NamespaceItem_401 = { { &NamespaceItem_402.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__5, static_cast<REF ZSerializableBase::*>(&ZDropDisplay::m_rButtonSymbolChar_PcOnlyOutline) };
ZDataProperty<float> cProperties::NamespaceItem_402 = { { &NamespaceItem_403.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__11, static_cast<float ZSerializableBase::*>(&ZDropDisplay::m_fXPos) };
ZDataProperty<float> cProperties::NamespaceItem_403 = { { 0, 0, FILTER_LevelFile }, &VirtualTable_DP__11, static_cast<float ZSerializableBase::*>(&ZDropDisplay::m_fYPos) };

ZPropertyInfo ZContainerMenu::Info = { &cProperties::NamespaceItem_406.m_Node, &ZEventBase::Info, 0 };
ZDataProperty<float> cProperties::NamespaceItem_406 = { { &NamespaceItem_407.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__11, static_cast<float ZSerializableBase::*>(&ZContainerMenu::m_fXPos) };
ZDataProperty<float> cProperties::NamespaceItem_407 = { { &NamespaceItem_408.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__11, static_cast<float ZSerializableBase::*>(&ZContainerMenu::m_fYPos) };
ZDataProperty<ZGEOMREF> cProperties::NamespaceItem_408 = { { &NamespaceItem_409.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__5, static_cast<REF ZSerializableBase::*>(&ZContainerMenu::m_rFocusBar) };
ZDataProperty<ZGEOMREF> cProperties::NamespaceItem_409 = { { 0, 0, FILTER_LevelFile }, &VirtualTable_DP__5, static_cast<REF ZSerializableBase::*>(&ZContainerMenu::m_rActiveLineObjectsGroup) };

ZPropertyInfo ZMoveTo::Info = { &cProperties::NamespaceItem_411.m_Node, &ZEventBase::Info, 0 };
ZDataProperty<ZGEOMREF> cProperties::NamespaceItem_411 = { { 0, 0, FILTER_LevelFile | FILTER_SavedGame }, &VirtualTable_DP__5, static_cast<REF ZSerializableBase::*>(&ZMoveTo::m_rGroup) };

ZPropertyInfo ZHM3ActorProperties::Info = { &cProperties::NamespaceItem_431.m_Node, &ZSTDOBJ::Info, 0 };
ZDataProperty<REFTAB *> cProperties::NamespaceItem_431 = { { &NamespaceItem_432.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__36, static_cast<REFTAB *ZSerializableBase::*>(&ZHM3ActorProperties::m_prtKnownHitmanAses) };
ZDataProperty<float> cProperties::NamespaceItem_432 = { { &NamespaceItem_433.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__11, static_cast<float ZSerializableBase::*>(&ZHM3ActorProperties::m_fRecognizeSpeedKnown) };
ZDataProperty<int> cProperties::NamespaceItem_433 = { { &NamespaceItem_434.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__14, static_cast<int ZSerializableBase::*>(&ZHM3ActorProperties::m_iForgetTime) };
ZDataProperty<float> cProperties::NamespaceItem_434 = { { &NamespaceItem_435.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__11, static_cast<float ZSerializableBase::*>(&ZHM3ActorProperties::m_fInspectionDistMin) };
ZDataProperty<float> cProperties::NamespaceItem_435 = { { 0, 0, FILTER_LevelFile }, &VirtualTable_DP__11, static_cast<float ZSerializableBase::*>(&ZHM3ActorProperties::m_fInspectionDistMax) };

ZPropertyInfo ZAudio_AttachToGeom::Info = { &cProperties::NamespaceItem_437.m_Node, &ZEventBase::Info, 0 };
ZDataProperty<ZAUDIOREF> cProperties::NamespaceItem_437 = { { 0, 0, FILTER_LevelFile | FILTER_SavedGame }, &VirtualTable_DP__22, static_cast<uint32 ZSerializableBase::*>(&ZAudio_AttachToGeom::m_iAudioPointer) };

ZPropertyInfo ZBloodTrail::Info = { &cProperties::NamespaceItem_439.m_Node, &ZSTDOBJ::Info, 0 };
ZDataProperty<int> cProperties::NamespaceItem_439 = { { &NamespaceItem_440.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__7, static_cast<int ZSerializableBase::*>(&ZBloodTrail::m_iTrailIndex) };
ZDataProperty<int> cProperties::NamespaceItem_440 = { { &NamespaceItem_441.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__7, static_cast<int ZSerializableBase::*>(&ZBloodTrail::m_iElementNr) };
ZDataProperty<bool> cProperties::NamespaceItem_441 = { { 0, 0, FILTER_SavedGame }, &VirtualTable_DP__1, static_cast<bool ZSerializableBase::*>(&ZBloodTrail::m_bIsRegistered) };
ZEnumEntry cProperties::NamespaceItem_445_ES_STOPPED = { 0, ES_STOPPED, "ES_STOPPED" };
ZEnumEntry cProperties::NamespaceItem_445_ES_MOVING_UP = { &NamespaceItem_445_ES_STOPPED, ES_MOVING_UP, "ES_MOVING_UP" };
ZEnumEntry cProperties::NamespaceItem_445_ES_MOVING_DOWN = { &NamespaceItem_445_ES_MOVING_UP, ES_MOVING_DOWN, "ES_MOVING_DOWN" };
ZEnumEntry cProperties::NamespaceItem_445_ES_WAITING = { &NamespaceItem_445_ES_MOVING_DOWN, ES_WAITING, "ES_WAITING" };
ZEnumEntry cProperties::NamespaceItem_445_ES_PAUSED = { &NamespaceItem_445_ES_WAITING, ES_PAUSED, "ES_PAUSED" };
ZEnumEntry cProperties::NamespaceItem_445_ES_ARRIVED = { &NamespaceItem_445_ES_PAUSED, ES_ARRIVED, "ES_ARRIVED" };
ZEnumEntry cProperties::NamespaceItem_445_ES_NOTINIT = { &NamespaceItem_445_ES_ARRIVED, ES_NOTINIT, "ES_NOTINIT" };
ZEnumEntry cProperties::NamespaceItem_445_ES_INITFOOD = { &NamespaceItem_445_ES_NOTINIT, ES_INITFOOD, "ES_INITFOOD" };
ZEnumInfo cProperties::NamespaceItem_445 = { &NamespaceItem_445_ES_INITFOOD, "EELEVATORSTATE", 4 };
ZEnumEntry cProperties::NamespaceItem_446_E_NORMAL = { 0, E_NORMAL, "E_NORMAL" };
ZEnumEntry cProperties::NamespaceItem_446_E_FOODELEVATOR = { &NamespaceItem_446_E_NORMAL, E_FOODELEVATOR, "E_FOODELEVATOR" };
ZEnumInfo cProperties::NamespaceItem_446 = { &NamespaceItem_446_E_FOODELEVATOR, "EElevatorType", 4 };

ZPropertyInfo sRequest::Info = { &cProperties::NamespaceItem_451.m_Node, 0, 0 };
ZDataProperty<ZGEOMREF> cProperties::NamespaceItem_451 = { { &NamespaceItem_452.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__5, static_cast<REF ZSerializableBase::*>(&sRequest::rRequester) };
ZDataProperty<ZGEOMREF> cProperties::NamespaceItem_452 = { { &NamespaceItem_453.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__5, static_cast<REF ZSerializableBase::*>(&sRequest::rTargetFloor) };
ZDataProperty<int> cProperties::NamespaceItem_453 = { { 0, 0, FILTER_SavedGame }, &VirtualTable_DP__14, static_cast<int ZSerializableBase::*>(&sRequest::nDirection) };

ZPropertyInfo CRequestElevatorManager::Info = { &cProperties::NamespaceItem_455.m_Node, &RTP::cBase::Info, 0 };
ZDataProperty<ZStackArray<50, sRequest> > cProperties::NamespaceItem_455 = { { &NamespaceItem_456.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__37, static_cast<ZStackArray<50, sRequest> ZSerializableBase::*>(&CRequestElevatorManager::m_RequestArray) };
ZDataProperty<sRequest> cProperties::NamespaceItem_456 = { { &NamespaceItem_457.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__38, static_cast<sRequest ZSerializableBase::*>(&CRequestElevatorManager::m_sHitmanRequest) };
ZDataProperty<ZGEOMREF> cProperties::NamespaceItem_457 = { { 0, 0, FILTER_SavedGame }, &VirtualTable_DP__5, static_cast<REF ZSerializableBase::*>(&CRequestElevatorManager::m_rElevatorHouse) };

ZPropertyInfo sElevCell::Info = { &cProperties::NamespaceItem_459.m_Node, 0, 0 };
ZDataProperty<float[3]> cProperties::NamespaceItem_459 = { { &NamespaceItem_460.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__12, static_cast<float (ZSerializableBase::*)[3]>(&sElevCell::vCenter) };
ZDataProperty<bool> cProperties::NamespaceItem_460 = { { &NamespaceItem_461.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__1, static_cast<bool ZSerializableBase::*>(&sElevCell::bReserved) };
ZDataProperty<bool> cProperties::NamespaceItem_461 = { { 0, 0, FILTER_SavedGame }, &VirtualTable_DP__1, static_cast<bool ZSerializableBase::*>(&sElevCell::bOccupied) };

ZPropertyInfo CElevatorHouse::Info = { &cProperties::NamespaceItem_463.m_Node, &ZEventBase::Info, 0 };
ZDataProperty<float> cProperties::NamespaceItem_463 = { { &NamespaceItem_464.m_Node, 0, FILTER_LevelFile | FILTER_SavedGame }, &VirtualTable_DP__11, static_cast<float ZSerializableBase::*>(&CElevatorHouse::m_fSpeed) };
ZDataProperty<int> cProperties::NamespaceItem_464 = { { &NamespaceItem_465.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__7, static_cast<int ZSerializableBase::*>(&CElevatorHouse::m_iShortDistance) };
ZDataProperty<REFTAB> cProperties::NamespaceItem_465 = { { &NamespaceItem_466.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__3, static_cast<REFTAB ZSerializableBase::*>(&CElevatorHouse::m_Doors) };
ZDataProperty<REFTAB> cProperties::NamespaceItem_466 = { { &NamespaceItem_467.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__3, static_cast<REFTAB ZSerializableBase::*>(&CElevatorHouse::m_Buttons) };
ZDataProperty<ZMsg> cProperties::NamespaceItem_467 = { { &NamespaceItem_468.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__15, static_cast<ZMSG ZSerializableBase::*>(&CElevatorHouse::m_dwMoveToMsg) };
ZDataProperty<ZMsg> cProperties::NamespaceItem_468 = { { &NamespaceItem_469.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__15, static_cast<ZMSG ZSerializableBase::*>(&CElevatorHouse::m_dwStopMsg) };
ZDataProperty<ZAUDIOREF> cProperties::NamespaceItem_469 = { { &NamespaceItem_470.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__22, static_cast<uint32 ZSerializableBase::*>(&CElevatorHouse::m_iStartSound) };
ZDataProperty<ZAUDIOREF> cProperties::NamespaceItem_470 = { { &NamespaceItem_471.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__22, static_cast<uint32 ZSerializableBase::*>(&CElevatorHouse::m_iMovingSound) };
ZDataProperty<ZAUDIOREF> cProperties::NamespaceItem_471 = { { &NamespaceItem_472.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__22, static_cast<uint32 ZSerializableBase::*>(&CElevatorHouse::m_iStopSound) };
ZDataProperty<ZGEOMREF> cProperties::NamespaceItem_472 = { { &NamespaceItem_473.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__5, static_cast<REF ZSerializableBase::*>(&CElevatorHouse::m_rSoundEmitter) };
ZEnumProperty cProperties::NamespaceItem_473 = { { &NamespaceItem_474.m_Node, 0, FILTER_LevelFile }, &VirtualTable_EP, reinterpret_cast<EnumValue ZSerializableBase::*>(&CElevatorHouse::m_eElevatorType), &NamespaceItem_446 };
ZDataProperty<float> cProperties::NamespaceItem_474 = { { &NamespaceItem_475.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__11, static_cast<float ZSerializableBase::*>(&CElevatorHouse::m_fWaitTime) };
ZDataProperty<ZGEOMREF> cProperties::NamespaceItem_475 = { { &NamespaceItem_476.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__5, static_cast<REF ZSerializableBase::*>(&CElevatorHouse::m_rMovingSound) };
ZDataProperty<REFTAB> cProperties::NamespaceItem_476 = { { &NamespaceItem_477.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__3, static_cast<REFTAB ZSerializableBase::*>(&CElevatorHouse::m_rtObservers) };
ZDataProperty<ZGEOMREF> cProperties::NamespaceItem_477 = { { &NamespaceItem_478.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__5, static_cast<REF ZSerializableBase::*>(&CElevatorHouse::m_rHiddenPanelAction) };
ZDataProperty<ZGEOMREF> cProperties::NamespaceItem_478 = { { &NamespaceItem_479.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__5, static_cast<REF ZSerializableBase::*>(&CElevatorHouse::m_rMoveToLocation) };
ZDataProperty<float[3]> cProperties::NamespaceItem_479 = { { &NamespaceItem_480.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__12, static_cast<float (ZSerializableBase::*)[3]>(&CElevatorHouse::m_vDestination) };
ZDataProperty<ZAction *> cProperties::NamespaceItem_480 = { { &NamespaceItem_481.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__40, static_cast<ZAction *ZSerializableBase::*>(&CElevatorHouse::m_pAction) };
ZDataProperty<CRequestElevatorManager> cProperties::NamespaceItem_481 = { { &NamespaceItem_482.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__41, static_cast<CRequestElevatorManager ZSerializableBase::*>(&CElevatorHouse::m_ReqManager) };
ZDataProperty<sRequest> cProperties::NamespaceItem_482 = { { &NamespaceItem_483.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__38, static_cast<sRequest ZSerializableBase::*>(&CElevatorHouse::m_CurrentRequest) };
ZDataProperty<TIMETYPE> cProperties::NamespaceItem_483 = { { &NamespaceItem_484.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__17, static_cast<TIMETYPE ZSerializableBase::*>(&CElevatorHouse::m_tWaitStart) };
ZDataProperty<ZStackArray<64, sElevCell> > cProperties::NamespaceItem_484 = { { &NamespaceItem_485.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__42, static_cast<ZStackArray<64, sElevCell> ZSerializableBase::*>(&CElevatorHouse::m_sCells) };
ZDataProperty<int> cProperties::NamespaceItem_485 = { { &NamespaceItem_486.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__14, static_cast<int ZSerializableBase::*>(&CElevatorHouse::m_nHatchCellIdx) };
ZDataProperty<float> cProperties::NamespaceItem_486 = { { &NamespaceItem_487.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__11, static_cast<float ZSerializableBase::*>(&CElevatorHouse::m_fPivotFloorDelta) };
ZDataProperty<bool> cProperties::NamespaceItem_487 = { { &NamespaceItem_488.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__1, static_cast<bool ZSerializableBase::*>(&CElevatorHouse::m_bSlowDownBump) };
ZDataProperty<ZGEOMREF> cProperties::NamespaceItem_488 = { { &NamespaceItem_489.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__5, static_cast<REF ZSerializableBase::*>(&CElevatorHouse::rActorRequester) };
ZDataProperty<ZGEOMREF> cProperties::NamespaceItem_489 = { { &NamespaceItem_490.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__5, static_cast<REF ZSerializableBase::*>(&CElevatorHouse::rRequestedFloor) };
ZDataProperty<float> cProperties::NamespaceItem_490 = { { &NamespaceItem_491.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__11, static_cast<float ZSerializableBase::*>(&CElevatorHouse::m_fDeltaY) };
ZEnumProperty cProperties::NamespaceItem_491 = { { &NamespaceItem_492.m_Node, 0, FILTER_SavedGame }, &VirtualTable_EP, reinterpret_cast<EnumValue ZSerializableBase::*>(&CElevatorHouse::m_eState), &NamespaceItem_445 };
ZEnumProperty cProperties::NamespaceItem_492 = { { &NamespaceItem_493.m_Node, 0, FILTER_SavedGame }, &VirtualTable_EP, reinterpret_cast<EnumValue ZSerializableBase::*>(&CElevatorHouse::m_eTmpState), &NamespaceItem_445 };
ZDataProperty<bool> cProperties::NamespaceItem_493 = { { 0, 0, FILTER_SavedGame }, &VirtualTable_DP__1, static_cast<bool ZSerializableBase::*>(&CElevatorHouse::m_bActive) };

ZPropertyInfo CElevatorButton::Info = { &cProperties::NamespaceItem_495.m_Node, &ZEventBase::Info, 0 };
ZDataProperty<ZMsg> cProperties::NamespaceItem_495 = { { &NamespaceItem_496.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__15, static_cast<ZMSG ZSerializableBase::*>(&CElevatorButton::m_dwCallMsg) };
ZDataProperty<ZAUDIOREF> cProperties::NamespaceItem_496 = { { &NamespaceItem_497.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__22, static_cast<uint32 ZSerializableBase::*>(&CElevatorButton::m_rClickSound) };
ZDataProperty<ZGEOMREF> cProperties::NamespaceItem_497 = { { &NamespaceItem_498.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__5, static_cast<REF ZSerializableBase::*>(&CElevatorButton::m_rTarget) };
ZDataProperty<ZGEOMREF> cProperties::NamespaceItem_498 = { { &NamespaceItem_499.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__5, static_cast<REF ZSerializableBase::*>(&CElevatorButton::m_rElevatorHouse) };
ZDataProperty<ZAction *> cProperties::NamespaceItem_499 = { { 0, 0, FILTER_SavedGame }, &VirtualTable_DP__40, static_cast<ZAction *ZSerializableBase::*>(&CElevatorButton::m_pDefaultAction) };

ZPropertyInfo CElevatorPanel::Info = { &cProperties::NamespaceItem_501.m_Node, &ZEventBase::Info, 0 };
ZDataProperty<ZAUDIOREF> cProperties::NamespaceItem_501 = { { &NamespaceItem_502.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__22, static_cast<uint32 ZSerializableBase::*>(&CElevatorPanel::m_rClickSound) };
ZVirtualProperty<ZGEOMREF> cProperties::NamespaceItem_502 = {
    { &NamespaceItem_503.m_Node, 0, FILTER_LevelFile }, &VirtualTable_VP__5,
    static_cast<void (ZSerializableBase::*)(REF &)>(&CElevatorPanel::GetTargets),
    static_cast<void (ZSerializableBase::*)(const REF &)>(&CElevatorPanel::SetTargets)
};
ZDataProperty<ZGEOMREF> cProperties::NamespaceItem_503 = { { &NamespaceItem_504.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__5, static_cast<REF ZSerializableBase::*>(&CElevatorPanel::m_rElevatorHouse) };
ZDataProperty<ZMsg> cProperties::NamespaceItem_504 = { { 0, 0, FILTER_LevelFile }, &VirtualTable_DP__15, static_cast<ZMSG ZSerializableBase::*>(&CElevatorPanel::m_msgCallElevator) };

ZPropertyInfo CElevatorTarget::Info = { &cProperties::NamespaceItem_506.m_Node, &ZEventBase::Info, 0 };
ZDataProperty<ZRTString> cProperties::NamespaceItem_506 = { { 0, 0, FILTER_LevelFile }, &VirtualTable_DP__16, static_cast<ZRTString ZSerializableBase::*>(&CElevatorTarget::m_szName) };

ZPropertyInfo CElevatorShaft::Info = { &cProperties::NamespaceItem_508.m_Node, &ZEventBase::Info, 0 };
ZDataProperty<ZGEOMREF> cProperties::NamespaceItem_508 = { { 0, 0, FILTER_SavedGame }, &VirtualTable_DP__5, static_cast<REF ZSerializableBase::*>(&CElevatorShaft::m_rElevatorHouse) };

ZPropertyInfo ZPICOBJ::Info = { 0, &ZSTDOBJ::Info, 0 };
ZEnumEntry cProperties::NamespaceItem_531_STATE_OPEN = { 0, STATE_OPEN, "STATE_OPEN" };
ZEnumEntry cProperties::NamespaceItem_531_STATE_CLOSE = { &NamespaceItem_531_STATE_OPEN, STATE_CLOSE, "STATE_CLOSE" };
ZEnumEntry cProperties::NamespaceItem_531_STATE_OPENING = { &NamespaceItem_531_STATE_CLOSE, STATE_OPENING, "STATE_OPENING" };
ZEnumEntry cProperties::NamespaceItem_531_STATE_CLOSING = { &NamespaceItem_531_STATE_OPENING, STATE_CLOSING, "STATE_CLOSING" };
ZEnumInfo cProperties::NamespaceItem_531 = { &NamespaceItem_531_STATE_CLOSING, "eBCState", 4 };
ZEnumEntry cProperties::NamespaceItem_532_BC_CRATE = { 0, BC_CRATE, "BC_CRATE" };
ZEnumEntry cProperties::NamespaceItem_532_BC_DUMPSTER = { &NamespaceItem_532_BC_CRATE, BC_DUMPSTER, "BC_DUMPSTER" };
ZEnumEntry cProperties::NamespaceItem_532_BC_GARBAGETRUCK = { &NamespaceItem_532_BC_DUMPSTER, BC_GARBAGETRUCK, "BC_GARBAGETRUCK" };
ZEnumInfo cProperties::NamespaceItem_532 = { &NamespaceItem_532_BC_GARBAGETRUCK, "eBCType", 4 };

ZPropertyInfo CBodyContainer::Info = { &cProperties::NamespaceItem_535.m_Node, &ZEventBase::Info, 0 };
ZEnumProperty cProperties::NamespaceItem_535 = { { &NamespaceItem_536.m_Node, 0, FILTER_SavedGame }, &VirtualTable_EP, reinterpret_cast<EnumValue ZSerializableBase::*>(&CBodyContainer::m_eState), &NamespaceItem_531 };
ZEnumProperty cProperties::NamespaceItem_536 = { { &NamespaceItem_537.m_Node, 0, FILTER_LevelFile }, &VirtualTable_EP, reinterpret_cast<EnumValue ZSerializableBase::*>(&CBodyContainer::m_eType), &NamespaceItem_532 };
ZDataProperty<ZAction *> cProperties::NamespaceItem_537 = { { &NamespaceItem_538.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__40, static_cast<ZAction *ZSerializableBase::*>(&CBodyContainer::m_pAction) };
ZDataProperty<ZGEOMREF> cProperties::NamespaceItem_538 = { { &NamespaceItem_539.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__5, static_cast<REF ZSerializableBase::*>(&CBodyContainer::m_rContainedBody) };
ZDataProperty<ZAUDIOREF> cProperties::NamespaceItem_539 = { { &NamespaceItem_540.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__22, static_cast<uint32 ZSerializableBase::*>(&CBodyContainer::m_sndOpen) };
ZDataProperty<ZAUDIOREF> cProperties::NamespaceItem_540 = { { &NamespaceItem_541.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__22, static_cast<uint32 ZSerializableBase::*>(&CBodyContainer::m_sndOpened) };
ZDataProperty<ZAUDIOREF> cProperties::NamespaceItem_541 = { { &NamespaceItem_542.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__22, static_cast<uint32 ZSerializableBase::*>(&CBodyContainer::m_sndClose) };
ZDataProperty<ZAUDIOREF> cProperties::NamespaceItem_542 = { { &NamespaceItem_543.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__22, static_cast<uint32 ZSerializableBase::*>(&CBodyContainer::m_sndClosed) };
ZDataProperty<ZGEOMREF> cProperties::NamespaceItem_543 = { { &NamespaceItem_544.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__5, static_cast<REF ZSerializableBase::*>(&CBodyContainer::m_rDoor) };
ZDataProperty<ZGEOMREF> cProperties::NamespaceItem_544 = { { &NamespaceItem_545.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__5, static_cast<REF ZSerializableBase::*>(&CBodyContainer::m_rOperatePoint) };
ZDataProperty<float> cProperties::NamespaceItem_545 = { { &NamespaceItem_546.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__11, static_cast<float ZSerializableBase::*>(&CBodyContainer::m_fAnimTime) };
ZEnumProperty cProperties::NamespaceItem_546 = { { &NamespaceItem_547.m_Node, 0, FILTER_LevelFile }, &VirtualTable_EP, reinterpret_cast<EnumValue ZSerializableBase::*>(&CBodyContainer::m_eInitialState), &NamespaceItem_531 };
ZDataProperty<bool> cProperties::NamespaceItem_547 = { { &NamespaceItem_548.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__1, static_cast<bool ZSerializableBase::*>(&CBodyContainer::m_bRemoveBodies) };
ZDataProperty<float> cProperties::NamespaceItem_548 = { { 0, 0, FILTER_SavedGame }, &VirtualTable_DP__11, static_cast<float ZSerializableBase::*>(&CBodyContainer::m_fOpenTime) };

ZPropertyInfo ZPlaceBomb::Info = { &cProperties::NamespaceItem_551.m_Node, &ZEventBase::Info, 0 };
ZEnumEntry cProperties::NamespaceItem_550_PLACEITEMTYPE_BOMB = { 0, PLACEITEMTYPE_BOMB, "PLACEITEMTYPE_BOMB" };
ZEnumEntry cProperties::NamespaceItem_550_PLACEITEMTYPE_SUITCASE = { &NamespaceItem_550_PLACEITEMTYPE_BOMB, PLACEITEMTYPE_SUITCASE, "PLACEITEMTYPE_SUITCASE" };
ZEnumInfo cProperties::NamespaceItem_550 = { &NamespaceItem_550_PLACEITEMTYPE_SUITCASE, "EPlaceItemType", 4 };
ZDataProperty<REFTAB> cProperties::NamespaceItem_551 = { { &NamespaceItem_552.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__3, static_cast<REFTAB ZSerializableBase::*>(&ZPlaceBomb::m_AffectedGeoms) };
ZDataProperty<ZGEOMREF> cProperties::NamespaceItem_552 = { { &NamespaceItem_553.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__5, static_cast<REF ZSerializableBase::*>(&ZPlaceBomb::m_rRigGeom) };
ZEnumProperty cProperties::NamespaceItem_553 = { { &NamespaceItem_554.m_Node, 0, FILTER_LevelFile }, &VirtualTable_EP, reinterpret_cast<EnumValue ZSerializableBase::*>(&ZPlaceBomb::m_iItemType), &NamespaceItem_550 };
ZDataProperty<bool> cProperties::NamespaceItem_554 = { { &NamespaceItem_555.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__1, static_cast<bool ZSerializableBase::*>(&ZPlaceBomb::m_bPickupable) };
ZDataProperty<ZAction *> cProperties::NamespaceItem_555 = { { &NamespaceItem_556.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__40, static_cast<ZAction *ZSerializableBase::*>(&ZPlaceBomb::m_pAction) };
ZDataProperty<ZItem *> cProperties::NamespaceItem_556 = { { 0, 0, FILTER_SavedGame }, &VirtualTable_DP__53, static_cast<ZItem *ZSerializableBase::*>(&ZPlaceBomb::m_pItem) };

ZPropertyInfo ZHM3WeaponUpgradeWeapon::Info = { &cProperties::NamespaceItem_559.m_Node, &ZGROUP::Info, 0 };
ZDataProperty<REFTAB *> cProperties::NamespaceItem_559 = { { 0, 0, FILTER_LevelFile }, &VirtualTable_DP__36, static_cast<REFTAB *ZSerializableBase::*>(&ZHM3WeaponUpgradeWeapon::m_pDefaultBones) };

ZPropertyInfo ZHM3WeaponUpgrade::Info = { &cProperties::NamespaceItem_561.m_Node, &ZSTDOBJ::Info, 0 };
ZDataProperty<float> cProperties::NamespaceItem_561 = { { &NamespaceItem_562.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__11, static_cast<float ZSerializableBase::*>(&ZHM3WeaponUpgrade::m_fCost) };
ZEnumProperty cProperties::NamespaceItem_562 = { { &NamespaceItem_563.m_Node, 0, FILTER_LevelFile }, &VirtualTable_EP, reinterpret_cast<EnumValue ZSerializableBase::*>(&ZHM3WeaponUpgrade::m_eType), &NamespaceItem_2807 };
ZDataProperty<REFTAB *> cProperties::NamespaceItem_563 = { { &NamespaceItem_564.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__36, static_cast<REFTAB *ZSerializableBase::*>(&ZHM3WeaponUpgrade::m_pRequires) };
ZDataProperty<REFTAB *> cProperties::NamespaceItem_564 = { { &NamespaceItem_565.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__36, static_cast<REFTAB *ZSerializableBase::*>(&ZHM3WeaponUpgrade::m_pExcludes) };
ZDataProperty<REFTAB *> cProperties::NamespaceItem_565 = { { &NamespaceItem_566.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__36, static_cast<REFTAB *ZSerializableBase::*>(&ZHM3WeaponUpgrade::m_BoneIncludes) };
ZDataProperty<REFTAB *> cProperties::NamespaceItem_566 = { { &NamespaceItem_567.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__36, static_cast<REFTAB *ZSerializableBase::*>(&ZHM3WeaponUpgrade::m_BoneExcludes) };
ZEnumProperty cProperties::NamespaceItem_567 = { { 0, 0, FILTER_LevelFile }, &VirtualTable_EP, reinterpret_cast<EnumValue ZSerializableBase::*>(&ZHM3WeaponUpgrade::m_eTier), &NamespaceItem_3362 };

ZPropertyInfo ZHM3WeaponUpgradeProperty::Info = { &cProperties::NamespaceItem_571.m_Node, &ZEventBase::Info, 0 };
ZEnumEntry cProperties::NamespaceItem_569_ePTNearDamage = { 0, ePTNearDamage, "ePTNearDamage" };
ZEnumEntry cProperties::NamespaceItem_569_ePTFarDamage = { &NamespaceItem_569_ePTNearDamage, ePTFarDamage, "ePTFarDamage" };
ZEnumEntry cProperties::NamespaceItem_569_ePTDamageMultiplier = { &NamespaceItem_569_ePTFarDamage, ePTDamageMultiplier, "ePTDamageMultiplier" };
ZEnumEntry cProperties::NamespaceItem_569_ePTNearRange = { &NamespaceItem_569_ePTDamageMultiplier, ePTNearRange, "ePTNearRange" };
ZEnumEntry cProperties::NamespaceItem_569_ePTFarRange = { &NamespaceItem_569_ePTNearRange, ePTFarRange, "ePTFarRange" };
ZEnumEntry cProperties::NamespaceItem_569_ePTImpact = { &NamespaceItem_569_ePTFarRange, ePTImpact, "ePTImpact" };
ZEnumEntry cProperties::NamespaceItem_569_ePTRecoilX = { &NamespaceItem_569_ePTImpact, ePTRecoilX, "ePTRecoilX" };
ZEnumEntry cProperties::NamespaceItem_569_ePTRecoilY = { &NamespaceItem_569_ePTRecoilX, ePTRecoilY, "ePTRecoilY" };
ZEnumEntry cProperties::NamespaceItem_569_ePTRecoilXY = { &NamespaceItem_569_ePTRecoilY, ePTRecoilXY, "ePTRecoilXY" };
ZEnumEntry cProperties::NamespaceItem_569_ePTPrecisionDeg = { &NamespaceItem_569_ePTRecoilXY, ePTPrecisionDeg, "ePTPrecisionDeg" };
ZEnumEntry cProperties::NamespaceItem_569_ePTMuzzleVelocity = { &NamespaceItem_569_ePTPrecisionDeg, ePTMuzzleVelocity, "ePTMuzzleVelocity" };
ZEnumEntry cProperties::NamespaceItem_569_ePTProjectilesPerMagazine = { &NamespaceItem_569_ePTMuzzleVelocity, ePTProjectilesPerMagazine, "ePTProjectilesPerMagazine" };
ZEnumEntry cProperties::NamespaceItem_569_ePTShotsPerMinute = { &NamespaceItem_569_ePTProjectilesPerMagazine, ePTShotsPerMinute, "ePTShotsPerMinute" };
ZEnumInfo cProperties::NamespaceItem_569 = { &NamespaceItem_569_ePTShotsPerMinute, "EPropertyType", 4 };
ZEnumEntry cProperties::NamespaceItem_570_ePFSetValue = { 0, ePFSetValue, "ePFSetValue" };
ZEnumEntry cProperties::NamespaceItem_570_ePFAddValue = { &NamespaceItem_570_ePFSetValue, ePFAddValue, "ePFAddValue" };
ZEnumEntry cProperties::NamespaceItem_570_ePFSubValue = { &NamespaceItem_570_ePFAddValue, ePFSubValue, "ePFSubValue" };
ZEnumEntry cProperties::NamespaceItem_570_ePFMultValue = { &NamespaceItem_570_ePFSubValue, ePFMultValue, "ePFMultValue" };
ZEnumEntry cProperties::NamespaceItem_570_ePFDivValue = { &NamespaceItem_570_ePFMultValue, ePFDivValue, "ePFDivValue" };
ZEnumEntry cProperties::NamespaceItem_570_ePFMaxValue = { &NamespaceItem_570_ePFDivValue, ePFMaxValue, "ePFMaxValue" };
ZEnumEntry cProperties::NamespaceItem_570_ePFMinValue = { &NamespaceItem_570_ePFMaxValue, ePFMinValue, "ePFMinValue" };
ZEnumEntry cProperties::NamespaceItem_570_ePFIncAbsValue = { &NamespaceItem_570_ePFMinValue, ePFIncAbsValue, "ePFIncAbsValue" };
ZEnumEntry cProperties::NamespaceItem_570_ePFDecAbsValue = { &NamespaceItem_570_ePFIncAbsValue, ePFDecAbsValue, "ePFDecAbsValue" };
ZEnumInfo cProperties::NamespaceItem_570 = { &NamespaceItem_570_ePFDecAbsValue, "EPropertyFunc", 4 };
ZEnumProperty cProperties::NamespaceItem_571 = { { &NamespaceItem_572.m_Node, 0, FILTER_LevelFile }, &VirtualTable_EP, reinterpret_cast<EnumValue ZSerializableBase::*>(&ZHM3WeaponUpgradeProperty::m_eProperty), &NamespaceItem_569 };
ZEnumProperty cProperties::NamespaceItem_572 = { { &NamespaceItem_573.m_Node, 0, FILTER_LevelFile }, &VirtualTable_EP, reinterpret_cast<EnumValue ZSerializableBase::*>(&ZHM3WeaponUpgradeProperty::m_ePropertyFunc), &NamespaceItem_570 };
ZDataProperty<float> cProperties::NamespaceItem_573 = { { 0, 0, FILTER_LevelFile }, &VirtualTable_DP__11, static_cast<float ZSerializableBase::*>(&ZHM3WeaponUpgradeProperty::m_fValue) };

ZPropertyInfo ZHM3WeaponUpgradeGeom::Info = { &cProperties::NamespaceItem_575.m_Node, &ZSTDOBJ::Info, 0 };
ZEnumProperty cProperties::NamespaceItem_575 = { { 0, 0, FILTER_LevelFile }, &VirtualTable_EP, reinterpret_cast<EnumValue ZSerializableBase::*>(&ZHM3WeaponUpgradeGeom::m_eType), &NamespaceItem_2807 };

ZPropertyInfo ZPANEL::Info = { 0, &ZWINGROUP::Info, 0 };

ZPropertyInfo ZFRAME::Info = { &cProperties::NamespaceItem_579.m_Node, &ZWINOBJ::Info, 0 };
ZDataProperty<int> cProperties::NamespaceItem_579 = { { &NamespaceItem_580.m_Node, 0, FILTER_LevelFile | FILTER_SavedGame }, &VirtualTable_DP__7, static_cast<int ZSerializableBase::*>(&ZFRAME::m_lWidth) };
ZDataProperty<int> cProperties::NamespaceItem_580 = { { &NamespaceItem_581.m_Node, 0, FILTER_LevelFile | FILTER_SavedGame }, &VirtualTable_DP__7, static_cast<int ZSerializableBase::*>(&ZFRAME::m_lHeight) };
ZVirtualProperty<REFTAB32> cProperties::NamespaceItem_581 = {
    { 0, 0, FILTER_LevelFile }, &VirtualTable_VP__4,
    static_cast<void (ZSerializableBase::*)(REFTAB32 &)>(&ZFRAME::GetPieces),
    static_cast<void (ZSerializableBase::*)(const REFTAB32 &)>(&ZFRAME::SetPieces)
};

ZPropertyInfo ZCUSTOMFRAME::Info = { &cProperties::NamespaceItem_583.m_Node, &ZFRAME::Info, 0 };
ZDataProperty<int[3]> cProperties::NamespaceItem_583 = { { &NamespaceItem_584.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__58, static_cast<int (ZSerializableBase::*)[3]>(&ZCUSTOMFRAME::m_aWidths) };
ZDataProperty<int[3]> cProperties::NamespaceItem_584 = { { 0, 0, FILTER_LevelFile }, &VirtualTable_DP__58, static_cast<int (ZSerializableBase::*)[3]>(&ZCUSTOMFRAME::m_aHeights) };

ZPropertyInfo ZTriggerLine::Info = { &cProperties::NamespaceItem_589.m_Node, &ZEventBase::Info, 0 };
ZDataProperty<ZGEOMREF> cProperties::NamespaceItem_589 = { { &NamespaceItem_590.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__5, static_cast<REF ZSerializableBase::*>(&ZTriggerLine::m_rReceiver) };
ZDataProperty<ZMsg> cProperties::NamespaceItem_590 = { { &NamespaceItem_591.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__15, static_cast<ZMSG ZSerializableBase::*>(&ZTriggerLine::m_msgTrigger) };
ZDataProperty<float> cProperties::NamespaceItem_591 = { { &NamespaceItem_592.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__11, static_cast<float ZSerializableBase::*>(&ZTriggerLine::m_fLength) };
ZDataProperty<float[3]> cProperties::NamespaceItem_592 = { { &NamespaceItem_593.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__12, static_cast<float (ZSerializableBase::*)[3]>(&ZTriggerLine::m_vPos) };
ZDataProperty<float[3]> cProperties::NamespaceItem_593 = { { &NamespaceItem_594.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__12, static_cast<float (ZSerializableBase::*)[3]>(&ZTriggerLine::m_vDir) };
ZDataProperty<float> cProperties::NamespaceItem_594 = { { &NamespaceItem_595.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__11, static_cast<float ZSerializableBase::*>(&ZTriggerLine::m_fActivateTime) };
ZDataProperty<bool> cProperties::NamespaceItem_595 = { { 0, 0, FILTER_SavedGame }, &VirtualTable_DP__1, static_cast<bool ZSerializableBase::*>(&ZTriggerLine::m_bActive) };

ZPropertyInfo ZHM3LevelControlM10::Info = { &cProperties::NamespaceItem_597.m_Node, &ZHM3LevelControl::Info, 0 };
ZDataProperty<REFTAB32> cProperties::NamespaceItem_597 = { { &NamespaceItem_598.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__4, static_cast<REFTAB32 ZSerializableBase::*>(&ZHM3LevelControlM10::m_BeginningItems) };
ZDataProperty<REFTAB32> cProperties::NamespaceItem_598 = { { &NamespaceItem_599.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__4, static_cast<REFTAB32 ZSerializableBase::*>(&ZHM3LevelControlM10::m_rtClothlist) };
ZDataProperty<ZSDOwner> cProperties::NamespaceItem_599 = { { &NamespaceItem_600.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__19, static_cast<ZSDOwner ZSerializableBase::*>(&ZHM3LevelControlM10::m_Music) };
ZDataProperty<ZGEOMREF> cProperties::NamespaceItem_600 = { { &NamespaceItem_601.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__5, static_cast<REF ZSerializableBase::*>(&ZHM3LevelControlM10::m_rSecurityDevice) };
ZDataProperty<REFTAB32> cProperties::NamespaceItem_601 = { { &NamespaceItem_602.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__4, static_cast<REFTAB32 ZSerializableBase::*>(&ZHM3LevelControlM10::m_rtSuitcaseBoxes) };
ZDataProperty<ZGEOMREF> cProperties::NamespaceItem_602 = { { &NamespaceItem_603.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__5, static_cast<REF ZSerializableBase::*>(&ZHM3LevelControlM10::m_rWaterSplashParticleSystem) };
ZDataProperty<ZGEOMREF> cProperties::NamespaceItem_603 = { { &NamespaceItem_604.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__5, static_cast<REF ZSerializableBase::*>(&ZHM3LevelControlM10::m_r7thFloorBox) };
ZDataProperty<ZGEOMREF> cProperties::NamespaceItem_604 = { { &NamespaceItem_605.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__5, static_cast<REF ZSerializableBase::*>(&ZHM3LevelControlM10::m_r8thFloorBox) };
ZDataProperty<ZGEOMREF> cProperties::NamespaceItem_605 = { { &NamespaceItem_606.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__5, static_cast<REF ZSerializableBase::*>(&ZHM3LevelControlM10::m_r7thFloorEmergencySwitch) };
ZDataProperty<ZGEOMREF> cProperties::NamespaceItem_606 = { { &NamespaceItem_607.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__5, static_cast<REF ZSerializableBase::*>(&ZHM3LevelControlM10::m_r8thFloorEmergencySwitch) };
ZDataProperty<ZGEOMREF> cProperties::NamespaceItem_607 = { { &NamespaceItem_608.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__5, static_cast<REF ZSerializableBase::*>(&ZHM3LevelControlM10::m_r7thFloorFireAlarm) };
ZDataProperty<ZGEOMREF> cProperties::NamespaceItem_608 = { { &NamespaceItem_609.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__5, static_cast<REF ZSerializableBase::*>(&ZHM3LevelControlM10::m_r8thFloorFireAlarm) };
ZDataProperty<ZGEOMREF> cProperties::NamespaceItem_609 = { { 0, 0, FILTER_LevelFile }, &VirtualTable_DP__5, static_cast<REF ZSerializableBase::*>(&ZHM3LevelControlM10::m_rSuitcase_Diamonds) };

ZPropertyInfo ZPathfinderDoorMarker::Info = { &cProperties::NamespaceItem_612.m_Node, &ZSTDOBJ::Info, 0 };
ZDataProperty<float[3]> cProperties::NamespaceItem_612 = { { 0, 0, FILTER_LevelFile }, &VirtualTable_DP__12, static_cast<float (ZSerializableBase::*)[3]>(&ZPathfinderDoorMarker::m_vScale) };

ZPropertyInfo ZActionArbiter::Info = { 0, &ZLIST::Info, 0 };

ZPropertyInfo ZSNDOBJ::Info = { &cProperties::NamespaceItem_630.m_Node, &ZSTDOBJ::Info, 0 };
ZDataProperty<ZAUDIOREF> cProperties::NamespaceItem_630 = { { &NamespaceItem_631.m_Node, 0, FILTER_LevelFile | FILTER_SavedGame }, &VirtualTable_DP__22, static_cast<uint32 ZSerializableBase::*>(&ZSNDOBJ::m_AudioRef) };
ZDataProperty<unsigned int> cProperties::NamespaceItem_631 = { { &NamespaceItem_632.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__26, static_cast<unsigned int ZSerializableBase::*>(&ZSNDOBJ::m_rZSoundRef) };
ZDataProperty<bool> cProperties::NamespaceItem_632 = { { &NamespaceItem_633.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__1, static_cast<bool ZSerializableBase::*>(&ZSNDOBJ::m_bPlayable) };
ZDataProperty<bool> cProperties::NamespaceItem_633 = { { 0, 0, FILTER_SavedGame }, &VirtualTable_DP__1, static_cast<bool ZSerializableBase::*>(&ZSNDOBJ::m_bActive) };

ZPropertyInfo ZBulletMarks::Info = { &cProperties::NamespaceItem_643.m_Node, &ZSTDOBJ::Info, 0 };
ZDataProperty<unsigned int> cProperties::NamespaceItem_643 = { { &NamespaceItem_644.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__6, static_cast<unsigned int ZSerializableBase::*>(&ZBulletMarks::m_lMaxNrMarks) };
ZDataProperty<float> cProperties::NamespaceItem_644 = { { &NamespaceItem_645.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__11, static_cast<float ZSerializableBase::*>(&ZBulletMarks::m_fFade) };
ZDataProperty<float> cProperties::NamespaceItem_645 = { { &NamespaceItem_646.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__11, static_cast<float ZSerializableBase::*>(&ZBulletMarks::m_fRemove) };
ZDataProperty<bool> cProperties::NamespaceItem_646 = { { &NamespaceItem_647.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__1, static_cast<bool ZSerializableBase::*>(&ZBulletMarks::m_bMakeVisible) };
ZDataProperty<float> cProperties::NamespaceItem_647 = { { &NamespaceItem_648.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__11, static_cast<float ZSerializableBase::*>(&ZBulletMarks::m_fTimeBetweenVisibleMarks) };
ZDataProperty<float> cProperties::NamespaceItem_648 = { { &NamespaceItem_649.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__11, static_cast<float ZSerializableBase::*>(&ZBulletMarks::m_fMinDistBetweenSeeables) };
ZDataProperty<unsigned int[64]> cProperties::NamespaceItem_649 = { { 0, 0, FILTER_LevelFile }, &VirtualTable_DP__60, static_cast<unsigned int (ZSerializableBase::*)[64]>(&ZBulletMarks::m_PreCalcPrims) };

ZPropertyInfo ZBloodSplatters::Info = { &cProperties::NamespaceItem_652.m_Node, &ZSTDOBJ::Info, 0 };
ZDataProperty<unsigned int> cProperties::NamespaceItem_652 = { { &NamespaceItem_653.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__6, static_cast<unsigned int ZSerializableBase::*>(&ZBloodSplatters::m_lMaxNrMarks) };
ZDataProperty<float> cProperties::NamespaceItem_653 = { { &NamespaceItem_654.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__11, static_cast<float ZSerializableBase::*>(&ZBloodSplatters::m_fFade) };
ZDataProperty<float> cProperties::NamespaceItem_654 = { { &NamespaceItem_655.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__11, static_cast<float ZSerializableBase::*>(&ZBloodSplatters::m_fRemove) };
ZDataProperty<unsigned int[32]> cProperties::NamespaceItem_655 = { { &NamespaceItem_656.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__61, static_cast<unsigned int (ZSerializableBase::*)[32]>(&ZBloodSplatters::m_PreCalcPrims) };
ZDataProperty<bool> cProperties::NamespaceItem_656 = { { &NamespaceItem_657.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__1, static_cast<bool ZSerializableBase::*>(&ZBloodSplatters::m_bMakeVisible) };
ZDataProperty<float> cProperties::NamespaceItem_657 = { { &NamespaceItem_658.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__11, static_cast<float ZSerializableBase::*>(&ZBloodSplatters::m_fTimeBetweenVisibleMarks) };
ZDataProperty<float> cProperties::NamespaceItem_658 = { { 0, 0, FILTER_LevelFile }, &VirtualTable_DP__11, static_cast<float ZSerializableBase::*>(&ZBloodSplatters::m_fMinDistBetweenSeeables) };

ZPropertyInfo ZBloodStains::Info = { &cProperties::NamespaceItem_661.m_Node, &ZSTDOBJ::Info, 0 };
ZDataProperty<unsigned int> cProperties::NamespaceItem_661 = { { &NamespaceItem_662.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__6, static_cast<unsigned int ZSerializableBase::*>(&ZBloodStains::m_lMaxNrMarks) };
ZDataProperty<float> cProperties::NamespaceItem_662 = { { &NamespaceItem_663.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__11, static_cast<float ZSerializableBase::*>(&ZBloodStains::m_fFade) };
ZDataProperty<float> cProperties::NamespaceItem_663 = { { &NamespaceItem_664.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__11, static_cast<float ZSerializableBase::*>(&ZBloodStains::m_fRemove) };
ZDataProperty<unsigned int[32]> cProperties::NamespaceItem_664 = { { &NamespaceItem_665.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__62, static_cast<unsigned int (ZSerializableBase::*)[32]>(&ZBloodStains::m_PreCalcPrims) };
ZDataProperty<bool> cProperties::NamespaceItem_665 = { { &NamespaceItem_666.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__1, static_cast<bool ZSerializableBase::*>(&ZBloodStains::m_bMakeVisible) };
ZDataProperty<float> cProperties::NamespaceItem_666 = { { &NamespaceItem_667.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__11, static_cast<float ZSerializableBase::*>(&ZBloodStains::m_fTimeBetweenVisibleMarks) };
ZDataProperty<float> cProperties::NamespaceItem_667 = { { 0, 0, FILTER_LevelFile }, &VirtualTable_DP__11, static_cast<float ZSerializableBase::*>(&ZBloodStains::m_fMinDistBetweenSeeables) };

ZPropertyInfo ZBloodTrails::Info = { &cProperties::NamespaceItem_669.m_Node, &ZSTDOBJ::Info, 0 };
ZDataProperty<unsigned int> cProperties::NamespaceItem_669 = { { &NamespaceItem_670.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__6, static_cast<unsigned int ZSerializableBase::*>(&ZBloodTrails::m_lMaxNrMarks) };
ZDataProperty<float> cProperties::NamespaceItem_670 = { { &NamespaceItem_671.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__11, static_cast<float ZSerializableBase::*>(&ZBloodTrails::m_fFade) };
ZDataProperty<float> cProperties::NamespaceItem_671 = { { &NamespaceItem_672.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__11, static_cast<float ZSerializableBase::*>(&ZBloodTrails::m_fRemove) };
ZDataProperty<unsigned int[32]> cProperties::NamespaceItem_672 = { { &NamespaceItem_673.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__63, static_cast<unsigned int (ZSerializableBase::*)[32]>(&ZBloodTrails::m_PreCalcPrims) };
ZDataProperty<bool> cProperties::NamespaceItem_673 = { { &NamespaceItem_674.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__1, static_cast<bool ZSerializableBase::*>(&ZBloodTrails::m_bMakeVisible) };
ZDataProperty<float> cProperties::NamespaceItem_674 = { { &NamespaceItem_675.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__11, static_cast<float ZSerializableBase::*>(&ZBloodTrails::m_fTimeBetweenVisibleMarks) };
ZDataProperty<float> cProperties::NamespaceItem_675 = { { 0, 0, FILTER_LevelFile }, &VirtualTable_DP__11, static_cast<float ZSerializableBase::*>(&ZBloodTrails::m_fMinDistBetweenSeeables) };

ZPropertyInfo ZEnvSampler::Info = { &cProperties::NamespaceItem_678.m_Node, &ZSTDOBJ::Info, 0 };
ZEnumEntry cProperties::NamespaceItem_677_UF_ONCE = { 0, UF_ONCE, "UF_ONCE" };
ZEnumEntry cProperties::NamespaceItem_677_UF_SLOW = { &NamespaceItem_677_UF_ONCE, UF_SLOW, "UF_SLOW" };
ZEnumEntry cProperties::NamespaceItem_677_UF_FAST = { &NamespaceItem_677_UF_SLOW, UF_FAST, "UF_FAST" };
ZEnumInfo cProperties::NamespaceItem_677 = { &NamespaceItem_677_UF_FAST, "UPDATE_FREQUENCY", 4 };
ZDataProperty<unsigned int> cProperties::NamespaceItem_678 = { { &NamespaceItem_679.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__6, static_cast<unsigned int ZSerializableBase::*>(&ZEnvSampler::m_lIdentifier) };
ZDataProperty<float> cProperties::NamespaceItem_679 = { { &NamespaceItem_680.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__11, static_cast<float ZSerializableBase::*>(&ZEnvSampler::m_fCameraFar) };
ZDataProperty<float> cProperties::NamespaceItem_680 = { { &NamespaceItem_681.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__11, static_cast<float ZSerializableBase::*>(&ZEnvSampler::m_fFogNear) };
ZDataProperty<float> cProperties::NamespaceItem_681 = { { &NamespaceItem_682.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__11, static_cast<float ZSerializableBase::*>(&ZEnvSampler::m_fFogFar) };
ZDataProperty<ZCOLOR> cProperties::NamespaceItem_682 = { { &NamespaceItem_683.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__2, static_cast<uint32 ZSerializableBase::*>(&ZEnvSampler::m_lFogColor) };
ZEnumProperty cProperties::NamespaceItem_683 = { { &NamespaceItem_684.m_Node, 0, FILTER_LevelFile }, &VirtualTable_EP, reinterpret_cast<EnumValue ZSerializableBase::*>(&ZEnvSampler::m_eUpdateFrequency), &NamespaceItem_677 };
ZDataProperty<bool> cProperties::NamespaceItem_684 = { { 0, 0, FILTER_LevelFile }, &VirtualTable_DP__1, static_cast<bool ZSerializableBase::*>(&ZEnvSampler::m_bCurrentRoomOnly) };

ZPropertyInfo ZBoat::Info = { 0, &ZSailing::Info, 0 };

ZPropertyInfo ZBOUND::Info = { 0, &ZSTDOBJ::Info, 0 };

ZPropertyInfo ZActorHeroCheckInside::Info = { &cProperties::NamespaceItem_726.m_Node, &ZEventBase::Info, 0 };
ZDataProperty<ZGEOMREF> cProperties::NamespaceItem_726 = { { 0, 0, FILTER_LevelFile }, &VirtualTable_DP__5, static_cast<REF ZSerializableBase::*>(&ZActorHeroCheckInside::m_rReceiver) };
ZEnumEntry cProperties::NamespaceItem_728_LOOPING = { 0, LOOPING, "LOOPING" };
ZEnumEntry cProperties::NamespaceItem_728_PINGPONG = { &NamespaceItem_728_LOOPING, PINGPONG, "PINGPONG" };
ZEnumEntry cProperties::NamespaceItem_728_RANDOM = { &NamespaceItem_728_PINGPONG, RANDOM, "RANDOM" };
ZEnumEntry cProperties::NamespaceItem_728_ONEWAY = { &NamespaceItem_728_RANDOM, ONEWAY, "ONEWAY" };
ZEnumInfo cProperties::NamespaceItem_728 = { &NamespaceItem_728_ONEWAY, "ePathType", 4 };

ZPropertyInfo ZPathFollower::Info = { &cProperties::NamespaceItem_730.m_Node, &ZEventBase::Info, 0 };
ZDataProperty<REFTAB> cProperties::NamespaceItem_730 = { { &NamespaceItem_731.m_Node, 0, FILTER_LevelFile | FILTER_SavedGame }, &VirtualTable_DP__3, static_cast<REFTAB ZSerializableBase::*>(&ZPathFollower::m_WayPointLists) };
ZDataProperty<ZLIST *> cProperties::NamespaceItem_731 = { { &NamespaceItem_732.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__65, static_cast<ZLIST *ZSerializableBase::*>(&ZPathFollower::m_pCurrentList) };
ZDataProperty<int> cProperties::NamespaceItem_732 = { { &NamespaceItem_733.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__14, static_cast<int ZSerializableBase::*>(&ZPathFollower::m_iNrOfPoints) };
ZEnumProperty cProperties::NamespaceItem_733 = { { &NamespaceItem_734.m_Node, 0, FILTER_LevelFile | FILTER_SavedGame }, &VirtualTable_EP, reinterpret_cast<EnumValue ZSerializableBase::*>(&ZPathFollower::m_eType), &NamespaceItem_728 };
ZDataProperty<bool> cProperties::NamespaceItem_734 = { { &NamespaceItem_735.m_Node, 0, FILTER_LevelFile | FILTER_SavedGame }, &VirtualTable_DP__1, static_cast<bool ZSerializableBase::*>(&ZPathFollower::m_bUseWalk) };
ZDataProperty<bool> cProperties::NamespaceItem_735 = { { &NamespaceItem_736.m_Node, 0, FILTER_LevelFile | FILTER_SavedGame }, &VirtualTable_DP__1, static_cast<bool ZSerializableBase::*>(&ZPathFollower::m_bUseClosestOnStart) };
ZDataProperty<bool> cProperties::NamespaceItem_736 = { { &NamespaceItem_737.m_Node, 0, FILTER_LevelFile | FILTER_SavedGame }, &VirtualTable_DP__1, static_cast<bool ZSerializableBase::*>(&ZPathFollower::m_bPlayAnimsWhileWalking) };
ZDataProperty<int> cProperties::NamespaceItem_737 = { { &NamespaceItem_738.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__14, static_cast<int ZSerializableBase::*>(&ZPathFollower::m_iDirection) };
ZDataProperty<int> cProperties::NamespaceItem_738 = { { &NamespaceItem_739.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__14, static_cast<int ZSerializableBase::*>(&ZPathFollower::m_iCurrentWayPointIndx) };
ZDataProperty<bool> cProperties::NamespaceItem_739 = { { 0, 0, FILTER_SavedGame }, &VirtualTable_DP__1, static_cast<bool ZSerializableBase::*>(&ZPathFollower::m_bPathFollowerIsValid) };

ZPropertyInfo sFollower::Info = { &cProperties::NamespaceItem_750.m_Node, 0, 0 };
ZDataProperty<ZGEOMREF> cProperties::NamespaceItem_750 = { { &NamespaceItem_751.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__5, static_cast<REF ZSerializableBase::*>(&sFollower::rActor) };
ZDataProperty<float[3]> cProperties::NamespaceItem_751 = { { &NamespaceItem_752.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__12, static_cast<float (ZSerializableBase::*)[3]>(&sFollower::vRelPos) };
ZDataProperty<float[3]> cProperties::NamespaceItem_752 = { { &NamespaceItem_753.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__12, static_cast<float (ZSerializableBase::*)[3]>(&sFollower::vNextPos) };
ZDataProperty<bool> cProperties::NamespaceItem_753 = { { &NamespaceItem_754.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__1, static_cast<bool ZSerializableBase::*>(&sFollower::bPosFixed) };
ZDataProperty<TIMETYPE> cProperties::NamespaceItem_754 = { { &NamespaceItem_755.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__17, static_cast<TIMETYPE ZSerializableBase::*>(&sFollower::lastUpdateTime) };
ZDataProperty<bool> cProperties::NamespaceItem_755 = { { 0, 0, FILTER_SavedGame }, &VirtualTable_DP__1, static_cast<bool ZSerializableBase::*>(&sFollower::bIsOnFormation) };
ZEnumEntry cProperties::NamespaceItem_757_eArrow = { 0, eArrow, "eArrow" };
ZEnumEntry cProperties::NamespaceItem_757_eColumn = { &NamespaceItem_757_eArrow, eColumn, "eColumn" };
ZEnumEntry cProperties::NamespaceItem_757_eInveseArrow = { &NamespaceItem_757_eColumn, eInveseArrow, "eInveseArrow" };
ZEnumInfo cProperties::NamespaceItem_757 = { &NamespaceItem_757_eInveseArrow, "eFormation", 4 };

ZPropertyInfo CFormationController::Info = { &cProperties::NamespaceItem_759.m_Node, &ZEventBase::Info, 0 };
ZVirtualProperty<REFTAB32> cProperties::NamespaceItem_759 = {
    { &NamespaceItem_760.m_Node, 0, FILTER_LevelFile }, &VirtualTable_VP__4,
    static_cast<void (ZSerializableBase::*)(REFTAB32 &)>(&CFormationController::GetFollowers),
    static_cast<void (ZSerializableBase::*)(const REFTAB32 &)>(&CFormationController::SetFollowers)
};
ZEnumProperty cProperties::NamespaceItem_760 = { { &NamespaceItem_761.m_Node, 0, FILTER_LevelFile }, &VirtualTable_EP, reinterpret_cast<EnumValue ZSerializableBase::*>(&CFormationController::m_Formation), &NamespaceItem_757 };
ZDataProperty<float> cProperties::NamespaceItem_761 = { { &NamespaceItem_762.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__11, static_cast<float ZSerializableBase::*>(&CFormationController::m_fDeltaX) };
ZDataProperty<float> cProperties::NamespaceItem_762 = { { &NamespaceItem_763.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__11, static_cast<float ZSerializableBase::*>(&CFormationController::m_fDeltaZ) };
ZDataProperty<bool> cProperties::NamespaceItem_763 = { { &NamespaceItem_764.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__1, static_cast<bool ZSerializableBase::*>(&CFormationController::m_bWaitForReadyFormation) };
ZDataProperty<bool> cProperties::NamespaceItem_764 = { { &NamespaceItem_765.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__1, static_cast<bool ZSerializableBase::*>(&CFormationController::m_bFormationInitialized) };
ZDataProperty<bool> cProperties::NamespaceItem_765 = { { &NamespaceItem_766.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__1, static_cast<bool ZSerializableBase::*>(&CFormationController::m_bStartToMoveSent) };
ZDataProperty<ZStackArray<10, sFollower> > cProperties::NamespaceItem_766 = { { 0, 0, FILTER_SavedGame }, &VirtualTable_DP__68, static_cast<ZStackArray<10, sFollower> ZSerializableBase::*>(&CFormationController::m_Followers) };

ZPropertyInfo ZPlant::Info = { &cProperties::NamespaceItem_779.m_Node, &ZCloth::Info, 0 };
ZDataProperty<float> cProperties::NamespaceItem_779 = { { &NamespaceItem_780.m_Node, 0, FILTER_LevelFile | FILTER_SavedGame }, &VirtualTable_DP__11, static_cast<float ZSerializableBase::*>(&ZPlant::m_fCurvature) };
ZVirtualProperty<unsigned int> cProperties::NamespaceItem_780 = {
    { 0, 0, FILTER_LevelFile }, &VirtualTable_VP__6,
    static_cast<void (ZSerializableBase::*)(unsigned int &)>(&ZPlant::GetTensionConstraints),
    static_cast<void (ZSerializableBase::*)(const unsigned int &)>(&ZPlant::SetTensionConstraints)
};

ZPropertyInfo ZTextureAnim::Info = { &cProperties::NamespaceItem_784.m_Node, &ZEventBase::Info, 0 };
ZDataProperty<float> cProperties::NamespaceItem_784 = { { &NamespaceItem_785.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__11, static_cast<float ZSerializableBase::*>(&ZTextureAnim::m_fFPS) };
ZDataProperty<float> cProperties::NamespaceItem_785 = { { 0, 0, FILTER_SavedGame }, &VirtualTable_DP__11, static_cast<float ZSerializableBase::*>(&ZTextureAnim::m_fFrameNr) };

ZPropertyInfo ZPlayer::Info = { &cProperties::NamespaceItem_788.m_Node, &ZLNKWHANDS::Info, 0 };
ZDataProperty<bool> cProperties::NamespaceItem_788 = { { &NamespaceItem_789.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__1, static_cast<bool ZSerializableBase::*>(&ZPlayer::m_bReady) };
ZDataProperty<ZGEOMREF> cProperties::NamespaceItem_789 = { { &NamespaceItem_790.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__5, static_cast<REF ZSerializableBase::*>(&ZPlayer::m_rDragTarget) };
ZDataProperty<int> cProperties::NamespaceItem_790 = { { &NamespaceItem_791.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__7, static_cast<int ZSerializableBase::*>(&ZPlayer::m_CurrentStatus) };
ZDataProperty<int> cProperties::NamespaceItem_791 = { { &NamespaceItem_792.m_Node, 0, FILTER_LevelFile | FILTER_SavedGame }, &VirtualTable_DP__7, static_cast<int ZSerializableBase::*>(&ZPlayer::m_iPlayerNum) };
ZDataProperty<float> cProperties::NamespaceItem_792 = { { &NamespaceItem_793.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__11, static_cast<float ZSerializableBase::*>(&ZPlayer::m_fRemLastAnimStartTime) };
ZDataProperty<bool> cProperties::NamespaceItem_793 = { { &NamespaceItem_794.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__1, static_cast<bool ZSerializableBase::*>(&ZPlayer::m_bGroundContact) };
ZDataProperty<float[3]> cProperties::NamespaceItem_794 = { { &NamespaceItem_795.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__12, static_cast<float (ZSerializableBase::*)[3]>(&ZPlayer::m_vGravity) };
ZDataProperty<float[3]> cProperties::NamespaceItem_795 = { { &NamespaceItem_796.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__12, static_cast<float (ZSerializableBase::*)[3]>(&ZPlayer::m_vCenterSize) };
ZDataProperty<float[3]> cProperties::NamespaceItem_796 = { { &NamespaceItem_797.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__12, static_cast<float (ZSerializableBase::*)[3]>(&ZPlayer::m_vCenterSpeed) };
ZDataProperty<float> cProperties::NamespaceItem_797 = { { &NamespaceItem_798.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__11, static_cast<float ZSerializableBase::*>(&ZPlayer::m_fSpeed) };
ZDataProperty<float> cProperties::NamespaceItem_798 = { { &NamespaceItem_799.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__69, static_cast<float ZSerializableBase::*>(&ZPlayer::m_fCenterHeight) };
ZDataProperty<int> cProperties::NamespaceItem_799 = { { &NamespaceItem_800.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__7, static_cast<int ZSerializableBase::*>(&ZPlayer::m_lControlsLockCount) };
ZDataProperty<bool> cProperties::NamespaceItem_800 = { { &NamespaceItem_801.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__1, static_cast<bool ZSerializableBase::*>(&ZPlayer::m_bBreathe_Inhale) };
ZDataProperty<float> cProperties::NamespaceItem_801 = { { &NamespaceItem_802.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__11, static_cast<float ZSerializableBase::*>(&ZPlayer::m_fBreathe_Interval) };
ZDataProperty<float> cProperties::NamespaceItem_802 = { { &NamespaceItem_803.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__11, static_cast<float ZSerializableBase::*>(&ZPlayer::m_fBreathe_Intensity) };
ZDataProperty<float> cProperties::NamespaceItem_803 = { { &NamespaceItem_804.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__11, static_cast<float ZSerializableBase::*>(&ZPlayer::m_fBreathe_WantedIntensity) };
ZDataProperty<unsigned int> cProperties::NamespaceItem_804 = { { &NamespaceItem_805.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__6, static_cast<unsigned int ZSerializableBase::*>(&ZPlayer::m_lHighestMovementType) };
ZDataProperty<float[9]> cProperties::NamespaceItem_805 = { { &NamespaceItem_806.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__30, static_cast<float (ZSerializableBase::*)[9]>(&ZPlayer::m_mPrevContact) };
ZDataProperty<float[3]> cProperties::NamespaceItem_806 = { { &NamespaceItem_807.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__12, static_cast<float (ZSerializableBase::*)[3]>(&ZPlayer::m_vPrevContact) };
ZDataProperty<float[9]> cProperties::NamespaceItem_807 = { { &NamespaceItem_808.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__30, static_cast<float (ZSerializableBase::*)[9]>(&ZPlayer::m_mPushBoxMatrixFrom) };
ZDataProperty<float[3]> cProperties::NamespaceItem_808 = { { &NamespaceItem_809.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__12, static_cast<float (ZSerializableBase::*)[3]>(&ZPlayer::m_vPushBoxPositionFrom) };
ZDataProperty<float[9]> cProperties::NamespaceItem_809 = { { &NamespaceItem_810.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__30, static_cast<float (ZSerializableBase::*)[9]>(&ZPlayer::m_mPushBoxMatrixTo) };
ZDataProperty<float[3]> cProperties::NamespaceItem_810 = { { &NamespaceItem_811.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__12, static_cast<float (ZSerializableBase::*)[3]>(&ZPlayer::m_vPushBoxPositionTo) };
ZDataProperty<float[3]> cProperties::NamespaceItem_811 = { { &NamespaceItem_812.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__12, static_cast<float (ZSerializableBase::*)[3]>(&ZPlayer::m_vPushBoxSize) };
ZDataProperty<bool> cProperties::NamespaceItem_812 = { { &NamespaceItem_813.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__1, static_cast<bool ZSerializableBase::*>(&ZPlayer::m_bPushBox) };
ZDataProperty<float> cProperties::NamespaceItem_813 = { { &NamespaceItem_814.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__11, static_cast<float ZSerializableBase::*>(&ZPlayer::m_fLastUpdateTime) };
ZDataProperty<float[3]> cProperties::NamespaceItem_814 = { { &NamespaceItem_815.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__12, static_cast<float (ZSerializableBase::*)[3]>(&ZPlayer::m_RealPos) };
ZDataProperty<bool> cProperties::NamespaceItem_815 = { { &NamespaceItem_816.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__1, static_cast<bool ZSerializableBase::*>(&ZPlayer::m_RealPosSet) };
ZDataProperty<ZGEOMREF> cProperties::NamespaceItem_816 = { { &NamespaceItem_817.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__5, static_cast<REF ZSerializableBase::*>(&ZPlayer::m_rRemContactGeom) };
ZDataProperty<float[9]> cProperties::NamespaceItem_817 = { { &NamespaceItem_818.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__30, static_cast<float (ZSerializableBase::*)[9]>(&ZPlayer::m_mRemPush) };
ZDataProperty<float[3]> cProperties::NamespaceItem_818 = { { &NamespaceItem_819.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__12, static_cast<float (ZSerializableBase::*)[3]>(&ZPlayer::m_vRemPush) };
ZDataProperty<bool> cProperties::NamespaceItem_819 = { { &NamespaceItem_820.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__1, static_cast<bool ZSerializableBase::*>(&ZPlayer::m_bT1Disabled) };
ZDataProperty<bool> cProperties::NamespaceItem_820 = { { &NamespaceItem_821.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__1, static_cast<bool ZSerializableBase::*>(&ZPlayer::m_bCollisionEnabled) };
ZDataProperty<bool> cProperties::NamespaceItem_821 = { { &NamespaceItem_822.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__1, static_cast<bool ZSerializableBase::*>(&ZPlayer::m_bControlsEnabled) };
ZDataProperty<bool> cProperties::NamespaceItem_822 = { { &NamespaceItem_823.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__1, static_cast<bool ZSerializableBase::*>(&ZPlayer::m_bDisplayCollisionsBounds) };
ZDataProperty<int> cProperties::NamespaceItem_823 = { { &NamespaceItem_824.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__7, static_cast<int ZSerializableBase::*>(&ZPlayer::m_lCollisionLockCount) };
ZDataProperty<int> cProperties::NamespaceItem_824 = { { &NamespaceItem_825.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__7, static_cast<int ZSerializableBase::*>(&ZPlayer::m_lPushPopStateLockCount) };
ZDataProperty<float> cProperties::NamespaceItem_825 = { { &NamespaceItem_826.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__11, static_cast<float ZSerializableBase::*>(&ZPlayer::m_fLastAnimPrc) };
ZDataProperty<bool> cProperties::NamespaceItem_826 = { { 0, 0, FILTER_SavedGame }, &VirtualTable_DP__1, static_cast<bool ZSerializableBase::*>(&ZPlayer::m_bControlGotDisabled) };

ZPropertyInfo ZPATHGROUP::Info = { 0, &ZGROUP::Info, 0 };
ZEnumEntry cProperties::NamespaceItem_828_eFriskOp_Attack = { 0, eFriskOp_Attack, "eFriskOp_Attack" };
ZEnumEntry cProperties::NamespaceItem_828_eFriskOp_DefendAreaNormal = { &NamespaceItem_828_eFriskOp_Attack, eFriskOp_DefendAreaNormal, "eFriskOp_DefendAreaNormal" };
ZEnumEntry cProperties::NamespaceItem_828_eFriskOp_DefendAreaAggressive = { &NamespaceItem_828_eFriskOp_DefendAreaNormal, eFriskOp_DefendAreaAggressive, "eFriskOp_DefendAreaAggressive" };
ZEnumEntry cProperties::NamespaceItem_828_eFriskOp_TakeWeapons = { &NamespaceItem_828_eFriskOp_DefendAreaAggressive, eFriskOp_TakeWeapons, "eFriskOp_TakeWeapons" };
ZEnumInfo cProperties::NamespaceItem_828 = { &NamespaceItem_828_eFriskOp_TakeWeapons, "EFriskOp", 4 };

ZPropertyInfo sConfiscatedSuitcase::Info = { &cProperties::NamespaceItem_830.m_Node, 0, 0 };
ZDataProperty<float[3]> cProperties::NamespaceItem_830 = { { &NamespaceItem_831.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__12, static_cast<float (ZSerializableBase::*)[3]>(&sConfiscatedSuitcase::vSuitcaseSafePos) };
ZDataProperty<ZGEOMREF> cProperties::NamespaceItem_831 = { { &NamespaceItem_832.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__5, static_cast<REF ZSerializableBase::*>(&sConfiscatedSuitcase::rSuitcase) };
ZDataProperty<bool> cProperties::NamespaceItem_832 = { { &NamespaceItem_833.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__1, static_cast<bool ZSerializableBase::*>(&sConfiscatedSuitcase::bPlaced) };
ZDataProperty<float> cProperties::NamespaceItem_833 = { { 0, 0, FILTER_LevelFile }, &VirtualTable_DP__11, static_cast<float ZSerializableBase::*>(&sConfiscatedSuitcase::fAddTime) };

ZPropertyInfo ZFriskBox::Info = { &cProperties::NamespaceItem_835.m_Node, &ZSTDOBJ::Info, 0 };
ZVirtualProperty<float> cProperties::NamespaceItem_835 = {
    { &NamespaceItem_836.m_Node, 0, FILTER_LevelFile }, &VirtualTable_VP__11,
    static_cast<void (ZSerializableBase::*)(float &)>(&ZFriskBox::GetscaleX),
    static_cast<void (ZSerializableBase::*)(const float &)>(&ZFriskBox::SetscaleX)
};
ZVirtualProperty<float> cProperties::NamespaceItem_836 = {
    { &NamespaceItem_837.m_Node, 0, FILTER_LevelFile }, &VirtualTable_VP__11,
    static_cast<void (ZSerializableBase::*)(float &)>(&ZFriskBox::GetscaleY),
    static_cast<void (ZSerializableBase::*)(const float &)>(&ZFriskBox::SetscaleY)
};
ZVirtualProperty<float> cProperties::NamespaceItem_837 = {
    { &NamespaceItem_838.m_Node, 0, FILTER_LevelFile }, &VirtualTable_VP__11,
    static_cast<void (ZSerializableBase::*)(float &)>(&ZFriskBox::GetscaleZ),
    static_cast<void (ZSerializableBase::*)(const float &)>(&ZFriskBox::SetscaleZ)
};
ZVirtualProperty<bool> cProperties::NamespaceItem_838 = {
    { &NamespaceItem_839.m_Node, 0, FILTER_LevelFile }, &VirtualTable_VP__1,
    static_cast<void (ZSerializableBase::*)(bool &)>(&ZFriskBox::GetEnableSurrendWeapon),
    static_cast<void (ZSerializableBase::*)(const bool &)>(&ZFriskBox::SetEnableSurrendWeapon)
};
ZVirtualProperty<bool> cProperties::NamespaceItem_839 = {
    { &NamespaceItem_840.m_Node, 0, FILTER_LevelFile }, &VirtualTable_VP__1,
    static_cast<void (ZSerializableBase::*)(bool &)>(&ZFriskBox::GetEnablePickupWeaponsItems),
    static_cast<void (ZSerializableBase::*)(const bool &)>(&ZFriskBox::SetEnablePickupWeaponsItems)
};
ZDataProperty<float> cProperties::NamespaceItem_840 = { { &NamespaceItem_841.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__11, static_cast<float ZSerializableBase::*>(&ZFriskBox::m_vXOOffset) };
ZDataProperty<float> cProperties::NamespaceItem_841 = { { &NamespaceItem_842.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__11, static_cast<float ZSerializableBase::*>(&ZFriskBox::m_vZOOffset) };
ZDataProperty<float> cProperties::NamespaceItem_842 = { { &NamespaceItem_843.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__11, static_cast<float ZSerializableBase::*>(&ZFriskBox::m_vX1OOffset) };
ZDataProperty<REFTAB> cProperties::NamespaceItem_843 = { { &NamespaceItem_844.m_Node, 0, FILTER_LevelFile | FILTER_SavedGame }, &VirtualTable_DP__3, static_cast<REFTAB ZSerializableBase::*>(&ZFriskBox::m_rGuards) };
ZDataProperty<REFTAB> cProperties::NamespaceItem_844 = { { &NamespaceItem_845.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__3, static_cast<REFTAB ZSerializableBase::*>(&ZFriskBox::m_rPerfectHMAs) };
ZDataProperty<REFTAB> cProperties::NamespaceItem_845 = { { &NamespaceItem_846.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__3, static_cast<REFTAB ZSerializableBase::*>(&ZFriskBox::m_rForbiddenHMAs) };
ZDataProperty<REFTAB> cProperties::NamespaceItem_846 = { { &NamespaceItem_847.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__3, static_cast<REFTAB ZSerializableBase::*>(&ZFriskBox::m_rModifiableHMAs) };
ZDataProperty<REFTAB> cProperties::NamespaceItem_847 = { { &NamespaceItem_848.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__3, static_cast<REFTAB ZSerializableBase::*>(&ZFriskBox::m_rGuardPoints) };
ZDataProperty<REFTAB> cProperties::NamespaceItem_848 = { { &NamespaceItem_849.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__3, static_cast<REFTAB ZSerializableBase::*>(&ZFriskBox::m_rIgnoredWeapons) };
ZDataProperty<ZGEOMREF> cProperties::NamespaceItem_849 = { { &NamespaceItem_850.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__5, static_cast<REF ZSerializableBase::*>(&ZFriskBox::m_rProtectedDoor) };
ZDataProperty<ZStackArray<10, sConfiscatedSuitcase> > cProperties::NamespaceItem_850 = { { &NamespaceItem_851.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__70, static_cast<ZStackArray<10, sConfiscatedSuitcase> ZSerializableBase::*>(&ZFriskBox::m_AConfSuitCases) };
ZDataProperty<REFTAB> cProperties::NamespaceItem_851 = { { &NamespaceItem_852.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__3, static_cast<REFTAB ZSerializableBase::*>(&ZFriskBox::m_rClothBundleTracker) };
ZDataProperty<float[3]> cProperties::NamespaceItem_852 = { { &NamespaceItem_853.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__12, static_cast<float (ZSerializableBase::*)[3]>(&ZFriskBox::m_vScale) };
ZEnumProperty cProperties::NamespaceItem_853 = { { 0, 0, FILTER_LevelFile }, &VirtualTable_EP, reinterpret_cast<EnumValue ZSerializableBase::*>(&ZFriskBox::m_eOperation), &NamespaceItem_828 };

ZPropertyInfo ZModifiableCloth::Info = { &cProperties::NamespaceItem_855.m_Node, &ZSTDOBJ::Info, 0 };
ZDataProperty<ZGEOMREF> cProperties::NamespaceItem_855 = { { &NamespaceItem_856.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__5, static_cast<REF ZSerializableBase::*>(&ZModifiableCloth::m_rHMAs) };
ZDataProperty<ZGEOMREF> cProperties::NamespaceItem_856 = { { &NamespaceItem_857.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__5, static_cast<REF ZSerializableBase::*>(&ZModifiableCloth::m_rInventoryItem) };
ZDataProperty<ZGEOMREF> cProperties::NamespaceItem_857 = { { &NamespaceItem_858.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__5, static_cast<REF ZSerializableBase::*>(&ZModifiableCloth::m_rHeadWear) };
ZDataProperty<ZGEOMREF> cProperties::NamespaceItem_858 = { { &NamespaceItem_859.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__5, static_cast<REF ZSerializableBase::*>(&ZModifiableCloth::m_rAttachedBodyItem) };
ZDataProperty<ZLIST *> cProperties::NamespaceItem_859 = { { &NamespaceItem_860.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__65, static_cast<ZLIST *ZSerializableBase::*>(&ZModifiableCloth::m_pAccessoryItemsList) };
ZDataProperty<ZGEOMREF> cProperties::NamespaceItem_860 = { { &NamespaceItem_861.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__5, static_cast<REF ZSerializableBase::*>(&ZModifiableCloth::m_rInvalidatingItem) };
ZDataProperty<bool> cProperties::NamespaceItem_861 = { { 0, 0, FILTER_LevelFile }, &VirtualTable_DP__1, static_cast<bool ZSerializableBase::*>(&ZModifiableCloth::m_bGetFrisked) };

ZPropertyInfo CMetalDetectorAudioDef::Info = { &cProperties::NamespaceItem_863.m_Node, &ZEventBase::Info, 0 };
ZDataProperty<ZAUDIOREF> cProperties::NamespaceItem_863 = { { &NamespaceItem_864.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__22, static_cast<uint32 ZSerializableBase::*>(&CMetalDetectorAudioDef::m_iScannerLoop) };
ZDataProperty<ZAUDIOREF> cProperties::NamespaceItem_864 = { { 0, 0, FILTER_LevelFile }, &VirtualTable_DP__22, static_cast<uint32 ZSerializableBase::*>(&CMetalDetectorAudioDef::m_iWeaponFound) };

ZPropertyInfo ZCTRLIKLNKOBJ::Info = { 0, &ZIKLNKOBJ::Info, 0 };

ZPropertyInfo ZPhysicsLinkage::Info = { &cProperties::NamespaceItem_871.m_Node, &ZEventBase::Info, 0 };
ZDataProperty<ZGEOMREF> cProperties::NamespaceItem_871 = { { &NamespaceItem_872.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__5, static_cast<REF ZSerializableBase::*>(&ZPhysicsLinkage::m_verify) };
ZDataProperty<ZRTString> cProperties::NamespaceItem_872 = { { 0, 0, FILTER_LevelFile }, &VirtualTable_DP__16, static_cast<ZRTString ZSerializableBase::*>(&ZPhysicsLinkage::m_sName) };

ZPropertyInfo ZM02_JacuzziShooter::Info = { &cProperties::NamespaceItem_879.m_Node, &ZEventBase::Info, 0 };
ZDataProperty<float> cProperties::NamespaceItem_879 = { { &NamespaceItem_880.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__11, static_cast<float ZSerializableBase::*>(&ZM02_JacuzziShooter::m_fTimeRemaining) };
ZDataProperty<REFTAB> cProperties::NamespaceItem_880 = { { &NamespaceItem_881.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__3, static_cast<REFTAB ZSerializableBase::*>(&ZM02_JacuzziShooter::m_rtActorsToRagdoll) };
ZDataProperty<REFTAB> cProperties::NamespaceItem_881 = { { &NamespaceItem_882.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__3, static_cast<REFTAB ZSerializableBase::*>(&ZM02_JacuzziShooter::m_rtWaterGeoms) };
ZDataProperty<ZGEOMREF> cProperties::NamespaceItem_882 = { { &NamespaceItem_883.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__5, static_cast<REF ZSerializableBase::*>(&ZM02_JacuzziShooter::m_rEffectGroup) };
ZDataProperty<ZGEOMREF> cProperties::NamespaceItem_883 = { { &NamespaceItem_884.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__5, static_cast<REF ZSerializableBase::*>(&ZM02_JacuzziShooter::m_rBox) };
ZDataProperty<bool> cProperties::NamespaceItem_884 = { { 0, 0, FILTER_SavedGame }, &VirtualTable_DP__1, static_cast<bool ZSerializableBase::*>(&ZM02_JacuzziShooter::m_bWaterboxRemoved) };

ZPropertyInfo ZSimpleDisplay::Info = { 0, &ZEventBase::Info, 0 };

ZPropertyInfo ZWeaponDisplay::Info = { &cProperties::NamespaceItem_892.m_Node, &ZSimpleDisplay::Info, 0 };
ZDataProperty<ZGEOMREF> cProperties::NamespaceItem_892 = { { &NamespaceItem_893.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__5, static_cast<REF ZSerializableBase::*>(&ZWeaponDisplay::m_rBulletInfo) };
ZDataProperty<ZGEOMREF> cProperties::NamespaceItem_893 = { { &NamespaceItem_894.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__5, static_cast<REF ZSerializableBase::*>(&ZWeaponDisplay::m_rBulletInfoOutline) };
ZDataProperty<ZGEOMREF> cProperties::NamespaceItem_894 = { { &NamespaceItem_895.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__5, static_cast<REF ZSerializableBase::*>(&ZWeaponDisplay::m_rItemFrameLarge) };
ZDataProperty<bool> cProperties::NamespaceItem_895 = { { &NamespaceItem_896.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__1, static_cast<bool ZSerializableBase::*>(&ZWeaponDisplay::m_bShowWeapon) };
ZDataProperty<bool> cProperties::NamespaceItem_896 = { { &NamespaceItem_897.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__1, static_cast<bool ZSerializableBase::*>(&ZWeaponDisplay::m_bShowBulletInfo) };
ZDataProperty<float> cProperties::NamespaceItem_897 = { { &NamespaceItem_898.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__11, static_cast<float ZSerializableBase::*>(&ZWeaponDisplay::m_fBeltFeedAdd) };
ZVirtualProperty<ZGEOMREF> cProperties::NamespaceItem_898 = {
    { &NamespaceItem_899.m_Node, 0, FILTER_LevelFile }, &VirtualTable_VP__5,
    static_cast<void (ZSerializableBase::*)(REF &)>(&ZWeaponDisplay::GetrText),
    static_cast<void (ZSerializableBase::*)(const REF &)>(&ZWeaponDisplay::SetrText)
};
ZVirtualProperty<ZGEOMREF> cProperties::NamespaceItem_899 = {
    { 0, 0, FILTER_LevelFile }, &VirtualTable_VP__5,
    static_cast<void (ZSerializableBase::*)(REF &)>(&ZWeaponDisplay::GetrTextOutline),
    static_cast<void (ZSerializableBase::*)(const REF &)>(&ZWeaponDisplay::SetrTextOutline)
};

ZPropertyInfo ZInfoDisplay::Info = { &cProperties::NamespaceItem_903.m_Node, &ZSimpleDisplay::Info, 0 };
ZDataProperty<bool> cProperties::NamespaceItem_903 = { { &NamespaceItem_904.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__1, static_cast<bool ZSerializableBase::*>(&ZInfoDisplay::m_bAddToQueue) };
ZDataProperty<float> cProperties::NamespaceItem_904 = { { &NamespaceItem_905.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__11, static_cast<float ZSerializableBase::*>(&ZInfoDisplay::m_fTickOffTargetVisibility) };
ZDataProperty<float> cProperties::NamespaceItem_905 = { { &NamespaceItem_906.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__11, static_cast<float ZSerializableBase::*>(&ZInfoDisplay::m_fTickOffVisibility) };
ZDataProperty<float> cProperties::NamespaceItem_906 = { { &NamespaceItem_907.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__11, static_cast<float ZSerializableBase::*>(&ZInfoDisplay::m_fTickOffDisplayTime) };
ZDataProperty<float> cProperties::NamespaceItem_907 = { { &NamespaceItem_908.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__11, static_cast<float ZSerializableBase::*>(&ZInfoDisplay::m_fTickOffShowTime) };
ZDataProperty<float> cProperties::NamespaceItem_908 = { { &NamespaceItem_909.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__11, static_cast<float ZSerializableBase::*>(&ZInfoDisplay::m_fExclamationTargetVisibility) };
ZDataProperty<float> cProperties::NamespaceItem_909 = { { &NamespaceItem_910.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__11, static_cast<float ZSerializableBase::*>(&ZInfoDisplay::m_fExclamationVisibility) };
ZDataProperty<float> cProperties::NamespaceItem_910 = { { &NamespaceItem_911.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__11, static_cast<float ZSerializableBase::*>(&ZInfoDisplay::m_fExclamationDisplayTime) };
ZDataProperty<float> cProperties::NamespaceItem_911 = { { &NamespaceItem_912.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__11, static_cast<float ZSerializableBase::*>(&ZInfoDisplay::m_fExclamationShowTime) };
ZDataProperty<bool> cProperties::NamespaceItem_912 = { { &NamespaceItem_913.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__1, static_cast<bool ZSerializableBase::*>(&ZInfoDisplay::m_bTickOffFadingIn) };
ZDataProperty<bool> cProperties::NamespaceItem_913 = { { &NamespaceItem_914.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__1, static_cast<bool ZSerializableBase::*>(&ZInfoDisplay::m_bTickOffFadingOut) };
ZDataProperty<bool> cProperties::NamespaceItem_914 = { { &NamespaceItem_915.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__1, static_cast<bool ZSerializableBase::*>(&ZInfoDisplay::m_bExclamationFadingIn) };
ZDataProperty<bool> cProperties::NamespaceItem_915 = { { &NamespaceItem_916.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__1, static_cast<bool ZSerializableBase::*>(&ZInfoDisplay::m_bExclamationFadingOut) };
ZDataProperty<bool> cProperties::NamespaceItem_916 = { { &NamespaceItem_917.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__1, static_cast<bool ZSerializableBase::*>(&ZInfoDisplay::m_bIsShowingText) };
ZDataProperty<ZGEOMREF> cProperties::NamespaceItem_917 = { { &NamespaceItem_918.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__5, static_cast<REF ZSerializableBase::*>(&ZInfoDisplay::m_rSymbol) };
ZDataProperty<ZGEOMREF> cProperties::NamespaceItem_918 = { { &NamespaceItem_919.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__5, static_cast<REF ZSerializableBase::*>(&ZInfoDisplay::m_rTickoffMark) };
ZVirtualProperty<ZGEOMREF> cProperties::NamespaceItem_919 = {
    { &NamespaceItem_920.m_Node, 0, FILTER_LevelFile }, &VirtualTable_VP__5,
    static_cast<void (ZSerializableBase::*)(REF &)>(&ZInfoDisplay::GetrText),
    static_cast<void (ZSerializableBase::*)(const REF &)>(&ZInfoDisplay::SetrText)
};
ZVirtualProperty<ZGEOMREF> cProperties::NamespaceItem_920 = {
    { 0, 0, FILTER_LevelFile }, &VirtualTable_VP__5,
    static_cast<void (ZSerializableBase::*)(REF &)>(&ZInfoDisplay::GetrTextOutline),
    static_cast<void (ZSerializableBase::*)(const REF &)>(&ZInfoDisplay::SetrTextOutline)
};

ZPropertyInfo ZHM3LevelControlM03::Info = { &cProperties::NamespaceItem_923.m_Node, &ZHM3LevelControl::Info, 0 };
ZDataProperty<REFTAB32> cProperties::NamespaceItem_923 = { { &NamespaceItem_924.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__4, static_cast<REFTAB32 ZSerializableBase::*>(&ZHM3LevelControlM03::m_BeginningItems) };
ZDataProperty<REFTAB32> cProperties::NamespaceItem_924 = { { &NamespaceItem_925.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__4, static_cast<REFTAB32 ZSerializableBase::*>(&ZHM3LevelControlM03::m_rtClothlist) };
ZDataProperty<ZSDOwner> cProperties::NamespaceItem_925 = { { &NamespaceItem_926.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__19, static_cast<ZSDOwner ZSerializableBase::*>(&ZHM3LevelControlM03::m_Music) };
ZDataProperty<ZGEOMREF> cProperties::NamespaceItem_926 = { { &NamespaceItem_927.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__5, static_cast<REF ZSerializableBase::*>(&ZHM3LevelControlM03::m_rSecurityDevice) };
ZDataProperty<REFTAB32> cProperties::NamespaceItem_927 = { { &NamespaceItem_928.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__4, static_cast<REFTAB32 ZSerializableBase::*>(&ZHM3LevelControlM03::m_rtSuitcaseBoxes) };
ZDataProperty<ZGEOMREF> cProperties::NamespaceItem_928 = { { &NamespaceItem_929.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__5, static_cast<REF ZSerializableBase::*>(&ZHM3LevelControlM03::m_rWaterSplashParticleSystem) };
ZDataProperty<ZGEOMREF> cProperties::NamespaceItem_929 = { { &NamespaceItem_930.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__5, static_cast<REF ZSerializableBase::*>(&ZHM3LevelControlM03::m_rChandelierDebris) };
ZDataProperty<ZGEOMREF> cProperties::NamespaceItem_930 = { { &NamespaceItem_931.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__5, static_cast<REF ZSerializableBase::*>(&ZHM3LevelControlM03::m_rMauserClothes) };
ZDataProperty<ZGEOMREF> cProperties::NamespaceItem_931 = { { &NamespaceItem_932.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__5, static_cast<REF ZSerializableBase::*>(&ZHM3LevelControlM03::m_rBoxHitmanBomb1) };
ZDataProperty<ZGEOMREF> cProperties::NamespaceItem_932 = { { &NamespaceItem_933.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__5, static_cast<REF ZSerializableBase::*>(&ZHM3LevelControlM03::m_rBoxHitmanBomb2) };
ZDataProperty<REFTAB> cProperties::NamespaceItem_933 = { { &NamespaceItem_934.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__3, static_cast<REFTAB ZSerializableBase::*>(&ZHM3LevelControlM03::m_rtFightRats) };
ZDataProperty<REFTAB> cProperties::NamespaceItem_934 = { { &NamespaceItem_935.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__3, static_cast<REFTAB ZSerializableBase::*>(&ZHM3LevelControlM03::m_rtFightRatsGloves) };
ZDataProperty<REFTAB> cProperties::NamespaceItem_935 = { { &NamespaceItem_936.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__3, static_cast<REFTAB ZSerializableBase::*>(&ZHM3LevelControlM03::m_rtPokerRats) };
ZDataProperty<REFTAB> cProperties::NamespaceItem_936 = { { &NamespaceItem_937.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__3, static_cast<REFTAB ZSerializableBase::*>(&ZHM3LevelControlM03::m_rtPokerRatsCards) };
ZDataProperty<REFTAB> cProperties::NamespaceItem_937 = { { &NamespaceItem_938.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__3, static_cast<REFTAB ZSerializableBase::*>(&ZHM3LevelControlM03::m_rtPokerRatsHats) };
ZDataProperty<REFTAB> cProperties::NamespaceItem_938 = { { &NamespaceItem_939.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__3, static_cast<REFTAB ZSerializableBase::*>(&ZHM3LevelControlM03::m_rtPokerRatsCigars) };
ZDataProperty<REFTAB> cProperties::NamespaceItem_939 = { { &NamespaceItem_940.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__3, static_cast<REFTAB ZSerializableBase::*>(&ZHM3LevelControlM03::m_rtWaitressRats) };
ZDataProperty<REFTAB> cProperties::NamespaceItem_940 = { { &NamespaceItem_941.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__3, static_cast<REFTAB ZSerializableBase::*>(&ZHM3LevelControlM03::m_rtWaitressRatsTrays) };
ZDataProperty<ZGEOMREF> cProperties::NamespaceItem_941 = { { &NamespaceItem_942.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__5, static_cast<REF ZSerializableBase::*>(&ZHM3LevelControlM03::m_rOperaSinger) };
ZDataProperty<ZGEOMREF> cProperties::NamespaceItem_942 = { { &NamespaceItem_943.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__5, static_cast<REF ZSerializableBase::*>(&ZHM3LevelControlM03::m_rAmbassador) };
ZDataProperty<ZGEOM *> cProperties::NamespaceItem_943 = { { &NamespaceItem_944.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__18, static_cast<ZGEOM *ZSerializableBase::*>(&ZHM3LevelControlM03::m_pCamera) };
ZDataProperty<ZGEOM *> cProperties::NamespaceItem_944 = { { &NamespaceItem_945.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__18, static_cast<ZGEOM *ZSerializableBase::*>(&ZHM3LevelControlM03::m_pCameraFlash) };
ZDataProperty<bool> cProperties::NamespaceItem_945 = { { &NamespaceItem_946.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__1, static_cast<bool ZSerializableBase::*>(&ZHM3LevelControlM03::m_bIgnoreWeapons) };
ZDataProperty<bool> cProperties::NamespaceItem_946 = { { &NamespaceItem_947.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__1, static_cast<bool ZSerializableBase::*>(&ZHM3LevelControlM03::m_bHitmanInRatRoom) };
ZDataProperty<char> cProperties::NamespaceItem_947 = { { 0, 0, FILTER_SavedGame }, &VirtualTable_DP__74, static_cast<char ZSerializableBase::*>(&ZHM3LevelControlM03::m_iBombAddedToHitmanGeomNumber) };

ZPropertyInfo ZAudio_Set3DMusic::Info = { 0, &ZEventBase::Info, 0 };

ZPropertyInfo ZHM3OverlayCameraClass::Info = { &cProperties::NamespaceItem_960.m_Node, &ZCAMERA::Info, 0 };
ZEnumEntry cProperties::NamespaceItem_958_eNone = { 0, ZHM3OverlayCameraClass::eNone, "eNone" };
ZEnumEntry cProperties::NamespaceItem_958_eSniper = { &NamespaceItem_958_eNone, ZHM3OverlayCameraClass::eSniper, "eSniper" };
ZEnumEntry cProperties::NamespaceItem_958_eBinoculars = { &NamespaceItem_958_eSniper, ZHM3OverlayCameraClass::eBinoculars, "eBinoculars" };
ZEnumEntry cProperties::NamespaceItem_958_eKeyhole = { &NamespaceItem_958_eBinoculars, ZHM3OverlayCameraClass::eKeyhole, "eKeyhole" };
ZEnumEntry cProperties::NamespaceItem_958_eCloset = { &NamespaceItem_958_eKeyhole, ZHM3OverlayCameraClass::eCloset, "eCloset" };
ZEnumEntry cProperties::NamespaceItem_958_eEventCameraOverlay = { &NamespaceItem_958_eCloset, ZHM3OverlayCameraClass::eEventCameraOverlay, "eEventCameraOverlay" };
ZEnumInfo cProperties::NamespaceItem_958 = { &NamespaceItem_958_eEventCameraOverlay, "EOverlayType", 4 };
ZEnumEntry cProperties::NamespaceItem_959_eTop = { 0, ZHM3OverlayCameraClass::eTop, "eTop" };
ZEnumEntry cProperties::NamespaceItem_959_eLeft = { &NamespaceItem_959_eTop, ZHM3OverlayCameraClass::eLeft, "eLeft" };
ZEnumInfo cProperties::NamespaceItem_959 = { &NamespaceItem_959_eLeft, "EBorderType", 4 };
ZDataProperty<ZGROUP *> cProperties::NamespaceItem_960 = { { &NamespaceItem_961.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__75, static_cast<ZGROUP *ZSerializableBase::*>(&ZHM3OverlayCameraClass::m_pActiveOverlay) };
ZDataProperty<bool> cProperties::NamespaceItem_961 = { { &NamespaceItem_962.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__1, static_cast<bool ZSerializableBase::*>(&ZHM3OverlayCameraClass::m_bUseEaseIn) };
ZDataProperty<float> cProperties::NamespaceItem_962 = { { &NamespaceItem_963.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__11, static_cast<float ZSerializableBase::*>(&ZHM3OverlayCameraClass::m_fOverlayDistance) };
ZDataProperty<float> cProperties::NamespaceItem_963 = { { &NamespaceItem_964.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__11, static_cast<float ZSerializableBase::*>(&ZHM3OverlayCameraClass::m_fOverlayEaseInDistance) };
ZDataProperty<float> cProperties::NamespaceItem_964 = { { &NamespaceItem_965.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__11, static_cast<float ZSerializableBase::*>(&ZHM3OverlayCameraClass::m_fOverlayBumpDistance) };
ZDataProperty<unsigned int[4]> cProperties::NamespaceItem_965 = { { &NamespaceItem_966.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__29, static_cast<unsigned int (ZSerializableBase::*)[4]>(&ZHM3OverlayCameraClass::m_ViewSize) };
ZEnumProperty cProperties::NamespaceItem_966 = { { &NamespaceItem_967.m_Node, 0, FILTER_SavedGame }, &VirtualTable_EP, reinterpret_cast<EnumValue ZSerializableBase::*>(&ZHM3OverlayCameraClass::m_eBorderType), &NamespaceItem_959 };
ZEnumProperty cProperties::NamespaceItem_967 = { { &NamespaceItem_968.m_Node, 0, FILTER_SavedGame }, &VirtualTable_EP, reinterpret_cast<EnumValue ZSerializableBase::*>(&ZHM3OverlayCameraClass::m_eCurrentOverLayType), &NamespaceItem_958 };
ZDataProperty<ZGROUP *> cProperties::NamespaceItem_968 = { { &NamespaceItem_969.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__75, static_cast<ZGROUP *ZSerializableBase::*>(&ZHM3OverlayCameraClass::m_pShutter) };
ZDataProperty<ZGROUP *> cProperties::NamespaceItem_969 = { { &NamespaceItem_970.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__75, static_cast<ZGROUP *ZSerializableBase::*>(&ZHM3OverlayCameraClass::m_pSniperShutter) };
ZDataProperty<ZGROUP *> cProperties::NamespaceItem_970 = { { &NamespaceItem_971.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__75, static_cast<ZGROUP *ZSerializableBase::*>(&ZHM3OverlayCameraClass::m_pRotateGroup) };
ZDataProperty<ZHM3ScopeNumberDisplay *> cProperties::NamespaceItem_971 = { { &NamespaceItem_972.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__78, static_cast<ZHM3ScopeNumberDisplay *ZSerializableBase::*>(&ZHM3OverlayCameraClass::m_pDistanceDigitsGroup) };
ZDataProperty<ZHM3ScopeNumberDisplay *> cProperties::NamespaceItem_972 = { { &NamespaceItem_973.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__78, static_cast<ZHM3ScopeNumberDisplay *ZSerializableBase::*>(&ZHM3OverlayCameraClass::m_pZoomDigitsGroup) };
ZDataProperty<float[9]> cProperties::NamespaceItem_973 = { { &NamespaceItem_974.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__30, static_cast<float (ZSerializableBase::*)[9]>(&ZHM3OverlayCameraClass::m_mShutterOffset) };
ZDataProperty<float[3]> cProperties::NamespaceItem_974 = { { &NamespaceItem_975.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__12, static_cast<float (ZSerializableBase::*)[3]>(&ZHM3OverlayCameraClass::m_vShutterOffset) };
ZDataProperty<bool> cProperties::NamespaceItem_975 = { { &NamespaceItem_976.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__1, static_cast<bool ZSerializableBase::*>(&ZHM3OverlayCameraClass::m_bZoomShutterActive) };
ZDataProperty<int> cProperties::NamespaceItem_976 = { { &NamespaceItem_977.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__7, static_cast<int ZSerializableBase::*>(&ZHM3OverlayCameraClass::m_iChangeFOVStatus) };
ZVirtualProperty<ZGEOMREF> cProperties::NamespaceItem_977 = {
    { &NamespaceItem_978.m_Node, 0, FILTER_LevelFile }, &VirtualTable_VP__5,
    static_cast<void (ZSerializableBase::*)(REF &)>(&ZHM3OverlayCameraClass::GetBinoculars),
    static_cast<void (ZSerializableBase::*)(const REF &)>(&ZHM3OverlayCameraClass::SetBinoculars)
};
ZVirtualProperty<ZGEOMREF> cProperties::NamespaceItem_978 = {
    { &NamespaceItem_979.m_Node, 0, FILTER_LevelFile }, &VirtualTable_VP__5,
    static_cast<void (ZSerializableBase::*)(REF &)>(&ZHM3OverlayCameraClass::GetKeyhole),
    static_cast<void (ZSerializableBase::*)(const REF &)>(&ZHM3OverlayCameraClass::SetKeyhole)
};
ZVirtualProperty<ZGEOMREF> cProperties::NamespaceItem_979 = {
    { &NamespaceItem_980.m_Node, 0, FILTER_LevelFile }, &VirtualTable_VP__5,
    static_cast<void (ZSerializableBase::*)(REF &)>(&ZHM3OverlayCameraClass::GetSniper),
    static_cast<void (ZSerializableBase::*)(const REF &)>(&ZHM3OverlayCameraClass::SetSniper)
};
ZVirtualProperty<ZGEOMREF> cProperties::NamespaceItem_980 = {
    { &NamespaceItem_981.m_Node, 0, FILTER_LevelFile }, &VirtualTable_VP__5,
    static_cast<void (ZSerializableBase::*)(REF &)>(&ZHM3OverlayCameraClass::GetEventCameraOverlay),
    static_cast<void (ZSerializableBase::*)(const REF &)>(&ZHM3OverlayCameraClass::SetEventCameraOverlay)
};
ZVirtualProperty<ZGEOMREF> cProperties::NamespaceItem_981 = {
    { 0, 0, FILTER_LevelFile }, &VirtualTable_VP__5,
    static_cast<void (ZSerializableBase::*)(REF &)>(&ZHM3OverlayCameraClass::GetCloset),
    static_cast<void (ZSerializableBase::*)(const REF &)>(&ZHM3OverlayCameraClass::SetCloset)
};

ZPropertyInfo ZHM3ScopeNumberDisplay::Info = { 0, &ZGROUP::Info, 0 };

ZPropertyInfo CTelePortList::Info = { &cProperties::NamespaceItem_984.m_Node, &ZEventBase::Info, 0 };
ZDataProperty<int> cProperties::NamespaceItem_984 = { { &NamespaceItem_985.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__7, static_cast<int ZSerializableBase::*>(&CTelePortList::m_iCurPos) };
ZDataProperty<unsigned int> cProperties::NamespaceItem_985 = { { &NamespaceItem_986.m_Node, 0, FILTER_LevelFile | FILTER_SavedGame }, &VirtualTable_DP__6, static_cast<unsigned int ZSerializableBase::*>(&CTelePortList::m_iKey) };
ZDataProperty<ZGEOMREF> cProperties::NamespaceItem_986 = { { 0, 0, FILTER_LevelFile | FILTER_SavedGame }, &VirtualTable_DP__5, static_cast<REF ZSerializableBase::*>(&CTelePortList::m_rObject) };
ZEnumEntry cProperties::NamespaceItem_990_CAMERA_ASPECT_NORMAL = { 0, CAMERA_ASPECT_NORMAL, "CAMERA_ASPECT_NORMAL" };
ZEnumEntry cProperties::NamespaceItem_990_CAMERA_ASPECT_WIDESCREEN = { &NamespaceItem_990_CAMERA_ASPECT_NORMAL, CAMERA_ASPECT_WIDESCREEN, "CAMERA_ASPECT_WIDESCREEN" };
ZEnumEntry cProperties::NamespaceItem_990_CAMERA_ASPECT_PANAVISION = { &NamespaceItem_990_CAMERA_ASPECT_WIDESCREEN, CAMERA_ASPECT_PANAVISION, "CAMERA_ASPECT_PANAVISION" };
ZEnumEntry cProperties::NamespaceItem_990_CAMERA_ASPECT_FORCE_4_3 = { &NamespaceItem_990_CAMERA_ASPECT_PANAVISION, CAMERA_ASPECT_FORCE_4_3, "CAMERA_ASPECT_FORCE_4_3" };
ZEnumInfo cProperties::NamespaceItem_990 = { &NamespaceItem_990_CAMERA_ASPECT_FORCE_4_3, "ZCamAspectParms", 4 };

ZPropertyInfo ZCAMERA::Info = { &cProperties::NamespaceItem_992.m_Node, &ZGEOM::Info, 0 };
ZDataProperty<ZBaseGeom *[2]> cProperties::NamespaceItem_992 = { { &NamespaceItem_993.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__79, static_cast<ZBaseGeom * (ZSerializableBase::*)[2]>(&ZCAMERA::m_AlwaysDrawGeoms) };
ZDataProperty<unsigned int> cProperties::NamespaceItem_993 = { { &NamespaceItem_994.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__6, static_cast<unsigned int ZSerializableBase::*>(&ZCAMERA::m_lNrAlwaysDrawGeoms) };
ZDataProperty<int> cProperties::NamespaceItem_994 = { { &NamespaceItem_995.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__7, static_cast<int ZSerializableBase::*>(&ZCAMERA::CameraType) };
ZDataProperty<float[3]> cProperties::NamespaceItem_995 = { { &NamespaceItem_996.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__12, static_cast<float (ZSerializableBase::*)[3]>(&ZCAMERA::m_vScale) };
ZDataProperty<int> cProperties::NamespaceItem_996 = { { &NamespaceItem_997.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__7, static_cast<int ZSerializableBase::*>(&ZCAMERA::CameraCon) };
ZDataProperty<int> cProperties::NamespaceItem_997 = { { &NamespaceItem_998.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__7, static_cast<int ZSerializableBase::*>(&ZCAMERA::CameraListPri) };
ZDataProperty<float[2]> cProperties::NamespaceItem_998 = { { &NamespaceItem_999.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__80, static_cast<float (ZSerializableBase::*)[2]>(&ZCAMERA::ScrSize) };
ZDataProperty<float> cProperties::NamespaceItem_999 = { { &NamespaceItem_1000.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__69, static_cast<float ZSerializableBase::*>(&ZCAMERA::Pers) };
ZDataProperty<float> cProperties::NamespaceItem_1000 = { { &NamespaceItem_1001.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__69, static_cast<float ZSerializableBase::*>(&ZCAMERA::FOVFirstPerson) };
ZDataProperty<float> cProperties::NamespaceItem_1001 = { { &NamespaceItem_1002.m_Node, 0, FILTER_LevelFile | FILTER_SavedGame }, &VirtualTable_DP__69, static_cast<float ZSerializableBase::*>(&ZCAMERA::m_TargetLen) };
ZDataProperty<float> cProperties::NamespaceItem_1002 = { { &NamespaceItem_1003.m_Node, 0, FILTER_LevelFile | FILTER_SavedGame }, &VirtualTable_DP__69, static_cast<float ZSerializableBase::*>(&ZCAMERA::Near) };
ZDataProperty<float> cProperties::NamespaceItem_1003 = { { &NamespaceItem_1004.m_Node, 0, FILTER_LevelFile | FILTER_SavedGame }, &VirtualTable_DP__69, static_cast<float ZSerializableBase::*>(&ZCAMERA::Far) };
ZDataProperty<unsigned int> cProperties::NamespaceItem_1004 = { { &NamespaceItem_1005.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__6, static_cast<unsigned int ZSerializableBase::*>(&ZCAMERA::BackCol) };
ZDataProperty<unsigned int> cProperties::NamespaceItem_1005 = { { &NamespaceItem_1006.m_Node, 0, FILTER_LevelFile | FILTER_SavedGame }, &VirtualTable_DP__6, static_cast<unsigned int ZSerializableBase::*>(&ZCAMERA::m_uBorderColor) };
ZDataProperty<float> cProperties::NamespaceItem_1006 = { { &NamespaceItem_1007.m_Node, 0, FILTER_LevelFile | FILTER_SavedGame }, &VirtualTable_DP__11, static_cast<float ZSerializableBase::*>(&ZCAMERA::m_fFogNear) };
ZDataProperty<float> cProperties::NamespaceItem_1007 = { { &NamespaceItem_1008.m_Node, 0, FILTER_LevelFile | FILTER_SavedGame }, &VirtualTable_DP__11, static_cast<float ZSerializableBase::*>(&ZCAMERA::m_fFogFar) };
ZDataProperty<ZROOM *> cProperties::NamespaceItem_1008 = { { &NamespaceItem_1009.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__81, static_cast<ZROOM *ZSerializableBase::*>(&ZCAMERA::m_pCurrentRoom) };
ZDataProperty<ZGEOMREF> cProperties::NamespaceItem_1009 = { { &NamespaceItem_1012.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__5, static_cast<REF ZSerializableBase::*>(&ZCAMERA::m_rCameraRoot) };
ZVirtualEnumProperty<ZCamAspectParms> cProperties::NamespaceItem_1012 = {
    { &NamespaceItem_1013.m_Node, 0, FILTER_LevelFile }, &VirtualTable_VP__82,
    static_cast<void (ZSerializableBase::*)(ZCamAspectParms &)>(&ZCAMERA::GetAspect),
    static_cast<void (ZSerializableBase::*)(const ZCamAspectParms &)>(&ZCAMERA::SetAspect),
    &NamespaceItem_990
};
ZVirtualProperty<bool> cProperties::NamespaceItem_1013 = {
    { &NamespaceItem_1014.m_Node, 0, FILTER_LevelFile }, &VirtualTable_VP__1,
    static_cast<void (ZSerializableBase::*)(bool &)>(&ZCAMERA::GetDisableGates),
    static_cast<void (ZSerializableBase::*)(const bool &)>(&ZCAMERA::SetDisableGates)
};
ZVirtualProperty<bool> cProperties::NamespaceItem_1014 = {
    { &NamespaceItem_1015.m_Node, 0, FILTER_LevelFile }, &VirtualTable_VP__1,
    static_cast<void (ZSerializableBase::*)(bool &)>(&ZCAMERA::GetFogEnabled),
    static_cast<void (ZSerializableBase::*)(const bool &)>(&ZCAMERA::SetFogEnabled)
};
ZVirtualProperty<float> cProperties::NamespaceItem_1015 = {
    { &NamespaceItem_1016.m_Node, 0, FILTER_LevelFile }, &VirtualTable_VP__11,
    static_cast<void (ZSerializableBase::*)(float &)>(&ZCAMERA::GetFOVProperty),
    static_cast<void (ZSerializableBase::*)(const float &)>(&ZCAMERA::SetFOVProperty)
};
ZVirtualProperty<float[4]> cProperties::NamespaceItem_1016 = {
    { &NamespaceItem_1017.m_Node, 0, FILTER_LevelFile }, &VirtualTable_VP__83,
    static_cast<void (ZSerializableBase::*)(float (&)[4])>(&ZCAMERA::GetWinPos),
    static_cast<void (ZSerializableBase::*)(const float (&)[4])>(&ZCAMERA::SetWinPos)
};
ZVirtualProperty<int> cProperties::NamespaceItem_1017 = {
    { &NamespaceItem_1018.m_Node, 0, FILTER_LevelFile }, &VirtualTable_VP__7,
    static_cast<void (ZSerializableBase::*)(int &)>(&ZCAMERA::GetTargetSubWindow),
    static_cast<void (ZSerializableBase::*)(const int &)>(&ZCAMERA::SetTargetSubWindow)
};
ZVirtualProperty<int> cProperties::NamespaceItem_1018 = {
    { &NamespaceItem_1019.m_Node, 0, FILTER_LevelFile }, &VirtualTable_VP__7,
    static_cast<void (ZSerializableBase::*)(int &)>(&ZCAMERA::GetWindowListPri),
    static_cast<void (ZSerializableBase::*)(const int &)>(&ZCAMERA::SetWindowListPri)
};
ZVirtualProperty<int[3]> cProperties::NamespaceItem_1019 = {
    { &NamespaceItem_1020.m_Node, 0, FILTER_LevelFile }, &VirtualTable_VP__58,
    static_cast<void (ZSerializableBase::*)(int (&)[3])>(&ZCAMERA::GetBackColProperty),
    static_cast<void (ZSerializableBase::*)(const int (&)[3])>(&ZCAMERA::SetBackColProperty)
};
ZDataProperty<float[4]> cProperties::NamespaceItem_1020 = { { &NamespaceItem_1021.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__83, static_cast<float (ZSerializableBase::*)[4]>(&ZCAMERA::m_fViewport) };
ZDataProperty<float> cProperties::NamespaceItem_1021 = { { &NamespaceItem_1022.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__11, static_cast<float ZSerializableBase::*>(&ZCAMERA::m_fViewAspect) };
ZDataProperty<float> cProperties::NamespaceItem_1022 = { { &NamespaceItem_1023.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__11, static_cast<float ZSerializableBase::*>(&ZCAMERA::m_fLightMultiplier) };
ZDataProperty<float> cProperties::NamespaceItem_1023 = { { &NamespaceItem_1024.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__11, static_cast<float ZSerializableBase::*>(&ZCAMERA::m_fOldLightMultiplier) };
ZDataProperty<ZROOM *> cProperties::NamespaceItem_1024 = { { &NamespaceItem_1025.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__81, static_cast<ZROOM *ZSerializableBase::*>(&ZCAMERA::m_pCurrentRoomHint) };
ZDataProperty<bool> cProperties::NamespaceItem_1025 = { { 0, 0, FILTER_SavedGame }, &VirtualTable_DP__1, static_cast<bool ZSerializableBase::*>(&ZCAMERA::m_bWideScreen) };

ZPropertyInfo CInventory::Info = { &cProperties::NamespaceItem_1027.m_Node, &ZEventBase::Info, 0 };
ZDataProperty<ZGEOMREF> cProperties::NamespaceItem_1027 = { { &NamespaceItem_1028.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__5, static_cast<REF ZSerializableBase::*>(&CInventory::m_rCUI) };
ZDataProperty<REFTAB> cProperties::NamespaceItem_1028 = { { &NamespaceItem_1029.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__3, static_cast<REFTAB ZSerializableBase::*>(&CInventory::m_StartInventory) };
ZDataProperty<REFTAB32> cProperties::NamespaceItem_1029 = { { &NamespaceItem_1030.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__4, static_cast<REFTAB32 ZSerializableBase::*>(&CInventory::m_Inventory) };
ZDataProperty<REFTAB32> cProperties::NamespaceItem_1030 = { { 0, 0, FILTER_SavedGame }, &VirtualTable_DP__4, static_cast<REFTAB32 ZSerializableBase::*>(&CInventory::m_TakeActions) };

ZPropertyInfo ZTTFONT::Info = { &cProperties::NamespaceItem_1084.m_Node, &ZFONT::Info, 0 };
ZVirtualProperty<unsigned int> cProperties::NamespaceItem_1084 = {
    { 0, 0, FILTER_LevelFile | FILTER_SavedGame }, &VirtualTable_VP__6,
    static_cast<void (ZSerializableBase::*)(unsigned int &)>(&ZTTFONT::GetDataHandle),
    static_cast<void (ZSerializableBase::*)(const unsigned int &)>(&ZTTFONT::SetDataHandle)
};

ZPropertyInfo ZHM3CoverList::Info = { &cProperties::NamespaceItem_1101.m_Node, &ZEventBase::Info, 0 };
ZDataProperty<int> cProperties::NamespaceItem_1101 = { { 0, 0, FILTER_SavedGame }, &VirtualTable_DP__14, static_cast<int ZSerializableBase::*>(&ZHM3CoverList::m_iUpdateCounter) };

ZPropertyInfo ZSHAPE::Info = { 0, &ZGEOM::Info, 0 };

ZPropertyInfo ZGui::Info = { 0, &ZSTDOBJ::Info, 0 };

ZPropertyInfo ZHM3AccessoryGeom::Info = { &cProperties::NamespaceItem_1120.m_Node, &ZLNKOBJ::Info, 0 };
ZDataProperty<bool> cProperties::NamespaceItem_1120 = { { 0, 0, FILTER_SavedGame }, &VirtualTable_DP__1, static_cast<bool ZSerializableBase::*>(&ZHM3AccessoryGeom::m_bOnHitman) };

ZPropertyInfo ZHM3MovementBaseMove::Info = { 0, &ZMovementBaseMove::Info, 0 };

ZPropertyInfo ZHM3MovementPrimaryMove::Info = { &cProperties::NamespaceItem_1132.m_Node, &ZHM3MovementBaseMove::Info, 0 };
ZEnumEntry cProperties::NamespaceItem_1131_eNormal = { 0, ZHM3MovementPrimaryMove::eNormal, "eNormal" };
ZEnumEntry cProperties::NamespaceItem_1131_eStandToCrouchTransition = { &NamespaceItem_1131_eNormal, ZHM3MovementPrimaryMove::eStandToCrouchTransition, "eStandToCrouchTransition" };
ZEnumEntry cProperties::NamespaceItem_1131_eCrouchToStandTransition = { &NamespaceItem_1131_eStandToCrouchTransition, ZHM3MovementPrimaryMove::eCrouchToStandTransition, "eCrouchToStandTransition" };
ZEnumEntry cProperties::NamespaceItem_1131_eRunStopForward = { &NamespaceItem_1131_eCrouchToStandTransition, ZHM3MovementPrimaryMove::eRunStopForward, "eRunStopForward" };
ZEnumEntry cProperties::NamespaceItem_1131_eRunStartForward = { &NamespaceItem_1131_eRunStopForward, ZHM3MovementPrimaryMove::eRunStartForward, "eRunStartForward" };
ZEnumEntry cProperties::NamespaceItem_1131_eRunStartBackward = { &NamespaceItem_1131_eRunStartForward, ZHM3MovementPrimaryMove::eRunStartBackward, "eRunStartBackward" };
ZEnumEntry cProperties::NamespaceItem_1131_eRunStartLeft = { &NamespaceItem_1131_eRunStartBackward, ZHM3MovementPrimaryMove::eRunStartLeft, "eRunStartLeft" };
ZEnumEntry cProperties::NamespaceItem_1131_eRunStartRight = { &NamespaceItem_1131_eRunStartLeft, ZHM3MovementPrimaryMove::eRunStartRight, "eRunStartRight" };
ZEnumEntry cProperties::NamespaceItem_1131_eSneakStartForward = { &NamespaceItem_1131_eRunStartRight, ZHM3MovementPrimaryMove::eSneakStartForward, "eSneakStartForward" };
ZEnumEntry cProperties::NamespaceItem_1131_eSneakStartBackward = { &NamespaceItem_1131_eSneakStartForward, ZHM3MovementPrimaryMove::eSneakStartBackward, "eSneakStartBackward" };
ZEnumEntry cProperties::NamespaceItem_1131_eAlignForward = { &NamespaceItem_1131_eSneakStartBackward, ZHM3MovementPrimaryMove::eAlignForward, "eAlignForward" };
ZEnumEntry cProperties::NamespaceItem_1131_eAlignLeft = { &NamespaceItem_1131_eAlignForward, ZHM3MovementPrimaryMove::eAlignLeft, "eAlignLeft" };
ZEnumEntry cProperties::NamespaceItem_1131_eAlignRight = { &NamespaceItem_1131_eAlignLeft, ZHM3MovementPrimaryMove::eAlignRight, "eAlignRight" };
ZEnumEntry cProperties::NamespaceItem_1131_eAlignBack = { &NamespaceItem_1131_eAlignRight, ZHM3MovementPrimaryMove::eAlignBack, "eAlignBack" };
ZEnumEntry cProperties::NamespaceItem_1131_eDragStartForward = { &NamespaceItem_1131_eAlignBack, ZHM3MovementPrimaryMove::eDragStartForward, "eDragStartForward" };
ZEnumInfo cProperties::NamespaceItem_1131 = { &NamespaceItem_1131_eDragStartForward, "EMovementMode", 4 };
ZDataProperty<unsigned int> cProperties::NamespaceItem_1132 = { { &NamespaceItem_1133.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__6, static_cast<unsigned int ZSerializableBase::*>(&ZHM3MovementPrimaryMove::m_lLastStatus) };
ZDataProperty<int> cProperties::NamespaceItem_1133 = { { &NamespaceItem_1134.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__7, static_cast<int ZSerializableBase::*>(&ZHM3MovementPrimaryMove::m_iGetActiveAnimIdx) };
ZDataProperty<float> cProperties::NamespaceItem_1134 = { { &NamespaceItem_1135.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__11, static_cast<float ZSerializableBase::*>(&ZHM3MovementPrimaryMove::m_fAnimPrc2) };
ZDataProperty<float> cProperties::NamespaceItem_1135 = { { &NamespaceItem_1136.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__11, static_cast<float ZSerializableBase::*>(&ZHM3MovementPrimaryMove::m_fAlignMoveFrame) };
ZDataProperty<float> cProperties::NamespaceItem_1136 = { { &NamespaceItem_1137.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__11, static_cast<float ZSerializableBase::*>(&ZHM3MovementPrimaryMove::m_fBanking) };
ZEnumProperty cProperties::NamespaceItem_1137 = { { &NamespaceItem_1138.m_Node, 0, FILTER_SavedGame }, &VirtualTable_EP, reinterpret_cast<EnumValue ZSerializableBase::*>(&ZHM3MovementPrimaryMove::m_eMovementMode), &NamespaceItem_1131 };
ZDataProperty<unsigned int> cProperties::NamespaceItem_1138 = { { &NamespaceItem_1139.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__6, static_cast<unsigned int ZSerializableBase::*>(&ZHM3MovementPrimaryMove::m_lCurrentStatus) };
ZDataProperty<unsigned int> cProperties::NamespaceItem_1139 = { { &NamespaceItem_1140.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__6, static_cast<unsigned int ZSerializableBase::*>(&ZHM3MovementPrimaryMove::m_lCurrentStatusExtended) };
ZDataProperty<float[3]> cProperties::NamespaceItem_1140 = { { &NamespaceItem_1141.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__12, static_cast<float (ZSerializableBase::*)[3]>(&ZHM3MovementPrimaryMove::m_vMoveSpeed) };
ZDataProperty<float> cProperties::NamespaceItem_1141 = { { &NamespaceItem_1142.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__11, static_cast<float ZSerializableBase::*>(&ZHM3MovementPrimaryMove::m_fMovementSpeedPrc) };
ZDataProperty<float[3]> cProperties::NamespaceItem_1142 = { { &NamespaceItem_1143.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__12, static_cast<float (ZSerializableBase::*)[3]>(&ZHM3MovementPrimaryMove::m_vAlignAngleTurnSpeed) };
ZDataProperty<bool> cProperties::NamespaceItem_1143 = { { &NamespaceItem_1144.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__1, static_cast<bool ZSerializableBase::*>(&ZHM3MovementPrimaryMove::m_bShootPoseActive) };
ZDataProperty<bool> cProperties::NamespaceItem_1144 = { { &NamespaceItem_1145.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__1, static_cast<bool ZSerializableBase::*>(&ZHM3MovementPrimaryMove::m_bMoveBlocked) };
ZDataProperty<bool> cProperties::NamespaceItem_1145 = { { &NamespaceItem_1146.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__1, static_cast<bool ZSerializableBase::*>(&ZHM3MovementPrimaryMove::m_bMirrorAnimation) };
ZDataProperty<bool> cProperties::NamespaceItem_1146 = { { &NamespaceItem_1147.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__1, static_cast<bool ZSerializableBase::*>(&ZHM3MovementPrimaryMove::m_bSetZeroPrc) };
ZDataProperty<TIMETYPE> cProperties::NamespaceItem_1147 = { { &NamespaceItem_1148.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__17, static_cast<TIMETYPE ZSerializableBase::*>(&ZHM3MovementPrimaryMove::m_ttLastStandStillTime) };
ZDataProperty<TIMETYPE> cProperties::NamespaceItem_1148 = { { &NamespaceItem_1149.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__17, static_cast<TIMETYPE ZSerializableBase::*>(&ZHM3MovementPrimaryMove::m_ttAlignStartTime) };
ZDataProperty<TIMETYPE> cProperties::NamespaceItem_1149 = { { &NamespaceItem_1150.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__17, static_cast<TIMETYPE ZSerializableBase::*>(&ZHM3MovementPrimaryMove::m_ttLastNoMotion) };
ZDataProperty<TIMETYPE> cProperties::NamespaceItem_1150 = { { &NamespaceItem_1151.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__17, static_cast<TIMETYPE ZSerializableBase::*>(&ZHM3MovementPrimaryMove::m_ttShootPoseStopTime) };
ZDataProperty<TIMETYPE> cProperties::NamespaceItem_1151 = { { &NamespaceItem_1152.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__17, static_cast<TIMETYPE ZSerializableBase::*>(&ZHM3MovementPrimaryMove::m_ttMoveNotBlocked) };
ZDataProperty<TIMETYPE> cProperties::NamespaceItem_1152 = { { 0, 0, FILTER_SavedGame }, &VirtualTable_DP__17, static_cast<TIMETYPE ZSerializableBase::*>(&ZHM3MovementPrimaryMove::m_ttTriggerMotionFromMotionless) };

ZPropertyInfo ZHM3MovementFall::Info = { &cProperties::NamespaceItem_1155.m_Node, &ZHM3MovementBaseMove::Info, 0 };
ZDataProperty<float> cProperties::NamespaceItem_1155 = { { &NamespaceItem_1156.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__11, static_cast<float ZSerializableBase::*>(&ZHM3MovementFall::m_fDamagePerMeter) };
ZDataProperty<bool> cProperties::NamespaceItem_1156 = { { &NamespaceItem_1157.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__1, static_cast<bool ZSerializableBase::*>(&ZHM3MovementFall::m_bHasControl) };
ZDataProperty<bool> cProperties::NamespaceItem_1157 = { { &NamespaceItem_1158.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__1, static_cast<bool ZSerializableBase::*>(&ZHM3MovementFall::m_bFalling) };
ZDataProperty<bool> cProperties::NamespaceItem_1158 = { { &NamespaceItem_1159.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__1, static_cast<bool ZSerializableBase::*>(&ZHM3MovementFall::m_bLanding) };
ZDataProperty<float> cProperties::NamespaceItem_1159 = { { &NamespaceItem_1160.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__11, static_cast<float ZSerializableBase::*>(&ZHM3MovementFall::m_fHeight) };
ZDataProperty<TIMETYPE> cProperties::NamespaceItem_1160 = { { &NamespaceItem_1161.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__17, static_cast<TIMETYPE ZSerializableBase::*>(&ZHM3MovementFall::m_fFallingTime) };
ZDataProperty<TIMETYPE> cProperties::NamespaceItem_1161 = { { &NamespaceItem_1162.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__17, static_cast<TIMETYPE ZSerializableBase::*>(&ZHM3MovementFall::m_fLandingTime) };
ZDataProperty<float[3]> cProperties::NamespaceItem_1162 = { { &NamespaceItem_1163.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__12, static_cast<float (ZSerializableBase::*)[3]>(&ZHM3MovementFall::m_vInitialMomentum) };
ZDataProperty<float> cProperties::NamespaceItem_1163 = { { &NamespaceItem_1164.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__11, static_cast<float ZSerializableBase::*>(&ZHM3MovementFall::m_fDamage) };
ZDataProperty<bool> cProperties::NamespaceItem_1164 = { { 0, 0, FILTER_SavedGame }, &VirtualTable_DP__1, static_cast<bool ZSerializableBase::*>(&ZHM3MovementFall::m_bHMisGoingToDie) };

ZPropertyInfo ZHM3MovementGuide::Info = { &cProperties::NamespaceItem_1166.m_Node, &ZMovementGuide::Info, 0 };
ZDataProperty<bool> cProperties::NamespaceItem_1166 = { { 0, 0, FILTER_SavedGame }, &VirtualTable_DP__1, static_cast<bool ZSerializableBase::*>(&ZHM3MovementGuide::m_bLastWantControl) };

ZPropertyInfo ZHM3MovementGuideToMatPos::Info = { 0, &ZMovementBase::Info, 0 };

ZPropertyInfo ZHM3MovementHumanShield::Info = { &cProperties::NamespaceItem_1170.m_Node, &ZHM3MovementBaseMove::Info, 0 };
ZDataProperty<ZHM3Actor *> cProperties::NamespaceItem_1170 = { { &NamespaceItem_1171.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__92, static_cast<ZHM3Actor *ZSerializableBase::*>(&ZHM3MovementHumanShield::m_pTarget) };
ZDataProperty<float> cProperties::NamespaceItem_1171 = { { &NamespaceItem_1172.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__11, static_cast<float ZSerializableBase::*>(&ZHM3MovementHumanShield::m_fAmbientAnimPrc) };
ZDataProperty<float> cProperties::NamespaceItem_1172 = { { &NamespaceItem_1173.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__11, static_cast<float ZSerializableBase::*>(&ZHM3MovementHumanShield::m_fTargetAnimPrc) };
ZDataProperty<bool> cProperties::NamespaceItem_1173 = { { &NamespaceItem_1174.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__1, static_cast<bool ZSerializableBase::*>(&ZHM3MovementHumanShield::m_bCenterHitmanToCamera) };
ZDataProperty<bool> cProperties::NamespaceItem_1174 = { { &NamespaceItem_1175.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__1, static_cast<bool ZSerializableBase::*>(&ZHM3MovementHumanShield::m_bTerminateResumeFromZombieState) };
ZDataProperty<bool> cProperties::NamespaceItem_1175 = { { 0, 0, FILTER_SavedGame }, &VirtualTable_DP__1, static_cast<bool ZSerializableBase::*>(&ZHM3MovementHumanShield::bReloadActive) };

ZPropertyInfo ZHM3MovementClimbWall::Info = { &cProperties::NamespaceItem_1180.m_Node, &ZHM3MovementBaseMove::Info, 0 };
ZDataProperty<float[3]> cProperties::NamespaceItem_1180 = { { &NamespaceItem_1181.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__12, static_cast<float (ZSerializableBase::*)[3]>(&ZHM3MovementClimbWall::m_vCurrentGuidePos) };
ZDataProperty<float[9]> cProperties::NamespaceItem_1181 = { { &NamespaceItem_1182.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__30, static_cast<float (ZSerializableBase::*)[9]>(&ZHM3MovementClimbWall::m_mMountDismountMat) };
ZDataProperty<float[3]> cProperties::NamespaceItem_1182 = { { 0, 0, FILTER_SavedGame }, &VirtualTable_DP__12, static_cast<float (ZSerializableBase::*)[3]>(&ZHM3MovementClimbWall::m_vMountDismountPos) };

ZPropertyInfo ZHM3MovementHugWall::Info = { &cProperties::NamespaceItem_1185.m_Node, &ZHM3MovementBaseMove::Info, 0 };
ZDataProperty<float> cProperties::NamespaceItem_1185 = { { &NamespaceItem_1186.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__11, static_cast<float ZSerializableBase::*>(&ZHM3MovementHugWall::m_fAnimPrcAmbient) };
ZDataProperty<float> cProperties::NamespaceItem_1186 = { { &NamespaceItem_1187.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__11, static_cast<float ZSerializableBase::*>(&ZHM3MovementHugWall::m_fDismountNoReturn) };
ZDataProperty<bool> cProperties::NamespaceItem_1187 = { { &NamespaceItem_1188.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__1, static_cast<bool ZSerializableBase::*>(&ZHM3MovementHugWall::m_bDismountHalfway) };
ZDataProperty<bool> cProperties::NamespaceItem_1188 = { { 0, 0, FILTER_SavedGame }, &VirtualTable_DP__1, static_cast<bool ZSerializableBase::*>(&ZHM3MovementHugWall::m_bIsMoving) };

ZPropertyInfo ZHM3MovementClimbBox::Info = { &cProperties::NamespaceItem_1190.m_Node, &ZHM3MovementBaseMove::Info, 0 };
ZDataProperty<bool> cProperties::NamespaceItem_1190 = { { &NamespaceItem_1191.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__1, static_cast<bool ZSerializableBase::*>(&ZHM3MovementClimbBox::m_bActive) };
ZDataProperty<int> cProperties::NamespaceItem_1191 = { { 0, 0, FILTER_SavedGame }, &VirtualTable_DP__7, static_cast<int ZSerializableBase::*>(&ZHM3MovementClimbBox::m_iActiveAnimSequenceId) };

ZPropertyInfo ZHM3MovementPassObstacle::Info = { &cProperties::NamespaceItem_1193.m_Node, &ZHM3MovementBaseMove::Info, 0 };
ZDataProperty<bool> cProperties::NamespaceItem_1193 = { { &NamespaceItem_1194.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__1, static_cast<bool ZSerializableBase::*>(&ZHM3MovementPassObstacle::m_bActive) };
ZDataProperty<Animation::Header *> cProperties::NamespaceItem_1194 = { { &NamespaceItem_1195.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__21, static_cast<Animation::Header *ZSerializableBase::*>(&ZHM3MovementPassObstacle::m_pAnim) };
ZDataProperty<int> cProperties::NamespaceItem_1195 = { { 0, 0, FILTER_SavedGame }, &VirtualTable_DP__7, static_cast<int ZSerializableBase::*>(&ZHM3MovementPassObstacle::m_iActiveAnimSequenceId) };

ZPropertyInfo ZHM3MovementClimbThroughWindow::Info = { &cProperties::NamespaceItem_1198.m_Node, &ZHM3MovementBaseMove::Info, 0 };
ZDataProperty<float> cProperties::NamespaceItem_1198 = { { &NamespaceItem_1199.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__11, static_cast<float ZSerializableBase::*>(&ZHM3MovementClimbThroughWindow::m_fAlignPrc) };
ZDataProperty<float[9]> cProperties::NamespaceItem_1199 = { { &NamespaceItem_1200.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__30, static_cast<float (ZSerializableBase::*)[9]>(&ZHM3MovementClimbThroughWindow::m_mStart) };
ZDataProperty<float[3]> cProperties::NamespaceItem_1200 = { { &NamespaceItem_1201.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__12, static_cast<float (ZSerializableBase::*)[3]>(&ZHM3MovementClimbThroughWindow::m_vStart) };
ZDataProperty<float[9]> cProperties::NamespaceItem_1201 = { { &NamespaceItem_1202.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__30, static_cast<float (ZSerializableBase::*)[9]>(&ZHM3MovementClimbThroughWindow::m_mWindowMat) };
ZDataProperty<float[3]> cProperties::NamespaceItem_1202 = { { &NamespaceItem_1203.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__12, static_cast<float (ZSerializableBase::*)[3]>(&ZHM3MovementClimbThroughWindow::m_vWindowPos) };
ZDataProperty<float[3]> cProperties::NamespaceItem_1203 = { { &NamespaceItem_1204.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__12, static_cast<float (ZSerializableBase::*)[3]>(&ZHM3MovementClimbThroughWindow::m_vCameraPos1) };
ZDataProperty<float[3]> cProperties::NamespaceItem_1204 = { { &NamespaceItem_1205.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__12, static_cast<float (ZSerializableBase::*)[3]>(&ZHM3MovementClimbThroughWindow::m_vCameraPos2) };
ZDataProperty<bool> cProperties::NamespaceItem_1205 = { { &NamespaceItem_1206.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__1, static_cast<bool ZSerializableBase::*>(&ZHM3MovementClimbThroughWindow::m_bPlayAnimMirrored) };
ZDataProperty<Animation::Header *> cProperties::NamespaceItem_1206 = { { &NamespaceItem_1207.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__21, static_cast<Animation::Header *ZSerializableBase::*>(&ZHM3MovementClimbThroughWindow::m_pAnim) };
ZDataProperty<float[9]> cProperties::NamespaceItem_1207 = { { &NamespaceItem_1208.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__30, static_cast<float (ZSerializableBase::*)[9]>(&ZHM3MovementClimbThroughWindow::m_mLedge) };
ZDataProperty<float> cProperties::NamespaceItem_1208 = { { 0, 0, FILTER_SavedGame }, &VirtualTable_DP__11, static_cast<float ZSerializableBase::*>(&ZHM3MovementClimbThroughWindow::m_fAnimPrc) };

ZPropertyInfo ZHM3MovementScaleWall::Info = { &cProperties::NamespaceItem_1211.m_Node, &ZHM3MovementBaseMove::Info, 0 };
ZDataProperty<float> cProperties::NamespaceItem_1211 = { { &NamespaceItem_1212.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__11, static_cast<float ZSerializableBase::*>(&ZHM3MovementScaleWall::m_fGuideTriggerHeight) };
ZDataProperty<float[3]> cProperties::NamespaceItem_1212 = { { &NamespaceItem_1213.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__12, static_cast<float (ZSerializableBase::*)[3]>(&ZHM3MovementScaleWall::m_vAnimDest) };
ZDataProperty<float[9]> cProperties::NamespaceItem_1213 = { { &NamespaceItem_1214.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__30, static_cast<float (ZSerializableBase::*)[9]>(&ZHM3MovementScaleWall::m_mAnimDest) };
ZDataProperty<float> cProperties::NamespaceItem_1214 = { { &NamespaceItem_1215.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__11, static_cast<float ZSerializableBase::*>(&ZHM3MovementScaleWall::m_fAnimDestFrame) };
ZDataProperty<Animation::Header *> cProperties::NamespaceItem_1215 = { { 0, 0, FILTER_SavedGame }, &VirtualTable_DP__21, static_cast<Animation::Header *ZSerializableBase::*>(&ZHM3MovementScaleWall::m_pAnim) };

ZPropertyInfo ZHM3MovementClimbVerticalLine::Info = { &cProperties::NamespaceItem_1218.m_Node, &ZHM3MovementBaseMove::Info, 0 };
ZDataProperty<float[3]> cProperties::NamespaceItem_1218 = { { &NamespaceItem_1219.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__12, static_cast<float (ZSerializableBase::*)[3]>(&ZHM3MovementClimbVerticalLine::m_vMountDismountPos) };
ZDataProperty<float[3]> cProperties::NamespaceItem_1219 = { { &NamespaceItem_1220.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__12, static_cast<float (ZSerializableBase::*)[3]>(&ZHM3MovementClimbVerticalLine::m_vMountDismountVect) };
ZDataProperty<float> cProperties::NamespaceItem_1220 = { { &NamespaceItem_1221.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__11, static_cast<float ZSerializableBase::*>(&ZHM3MovementClimbVerticalLine::m_fMountDismountAnimPrc) };
ZDataProperty<float> cProperties::NamespaceItem_1221 = { { &NamespaceItem_1222.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__11, static_cast<float ZSerializableBase::*>(&ZHM3MovementClimbVerticalLine::m_fClimbPrc) };
ZDataProperty<float> cProperties::NamespaceItem_1222 = { { &NamespaceItem_1223.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__11, static_cast<float ZSerializableBase::*>(&ZHM3MovementClimbVerticalLine::m_fCompleteAnimPrc) };
ZDataProperty<Animation::Header *> cProperties::NamespaceItem_1223 = { { 0, 0, FILTER_SavedGame }, &VirtualTable_DP__21, static_cast<Animation::Header *ZSerializableBase::*>(&ZHM3MovementClimbVerticalLine::m_pAnim) };

ZPropertyInfo ZHM3MovementClimbLadder::Info = { &cProperties::NamespaceItem_1225.m_Node, &ZHM3MovementClimbVerticalLine::Info, 0 };
ZDataProperty<float> cProperties::NamespaceItem_1225 = { { &NamespaceItem_1226.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__11, static_cast<float ZSerializableBase::*>(&ZHM3MovementClimbLadder::m_fAmbientAnimPrc) };
ZDataProperty<int> cProperties::NamespaceItem_1226 = { { &NamespaceItem_1227.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__7, static_cast<int ZSerializableBase::*>(&ZHM3MovementClimbLadder::m_iRestSequenceNr) };
ZDataProperty<bool> cProperties::NamespaceItem_1227 = { { &NamespaceItem_1228.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__1, static_cast<bool ZSerializableBase::*>(&ZHM3MovementClimbLadder::m_bSetContactMaterial) };
ZDataProperty<bool> cProperties::NamespaceItem_1228 = { { 0, 0, FILTER_SavedGame }, &VirtualTable_DP__1, static_cast<bool ZSerializableBase::*>(&ZHM3MovementClimbLadder::m_bWasInMap) };

ZPropertyInfo ZHM3MovementClimbDrainPipe::Info = { &cProperties::NamespaceItem_1230.m_Node, &ZHM3MovementClimbVerticalLine::Info, 0 };
ZDataProperty<bool> cProperties::NamespaceItem_1230 = { { &NamespaceItem_1231.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__1, static_cast<bool ZSerializableBase::*>(&ZHM3MovementClimbDrainPipe::m_bDismountToLedge) };
ZDataProperty<int> cProperties::NamespaceItem_1231 = { { 0, 0, FILTER_SavedGame }, &VirtualTable_DP__7, static_cast<int ZSerializableBase::*>(&ZHM3MovementClimbDrainPipe::m_iRestSequenceNr) };

ZPropertyInfo ZHM3MovementJumpBalcony::Info = { &cProperties::NamespaceItem_1233.m_Node, &ZHM3MovementBaseMove::Info, 0 };
ZDataProperty<float[9]> cProperties::NamespaceItem_1233 = { { &NamespaceItem_1234.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__30, static_cast<float (ZSerializableBase::*)[9]>(&ZHM3MovementJumpBalcony::m_mBalcony) };
ZDataProperty<float[3]> cProperties::NamespaceItem_1234 = { { &NamespaceItem_1235.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__12, static_cast<float (ZSerializableBase::*)[3]>(&ZHM3MovementJumpBalcony::m_vBalcony) };
ZDataProperty<float[3]> cProperties::NamespaceItem_1235 = { { &NamespaceItem_1236.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__12, static_cast<float (ZSerializableBase::*)[3]>(&ZHM3MovementJumpBalcony::m_vCameraPos1) };
ZDataProperty<float[3]> cProperties::NamespaceItem_1236 = { { &NamespaceItem_1237.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__12, static_cast<float (ZSerializableBase::*)[3]>(&ZHM3MovementJumpBalcony::m_vCameraPos2) };
ZDataProperty<bool> cProperties::NamespaceItem_1237 = { { &NamespaceItem_1238.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__1, static_cast<bool ZSerializableBase::*>(&ZHM3MovementJumpBalcony::m_bForward) };
ZDataProperty<bool> cProperties::NamespaceItem_1238 = { { &NamespaceItem_1239.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__1, static_cast<bool ZSerializableBase::*>(&ZHM3MovementJumpBalcony::m_bInitial1stPerson) };
ZDataProperty<int> cProperties::NamespaceItem_1239 = { { &NamespaceItem_1240.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__7, static_cast<int ZSerializableBase::*>(&ZHM3MovementJumpBalcony::m_iCameraCount) };
ZDataProperty<float> cProperties::NamespaceItem_1240 = { { &NamespaceItem_1241.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__11, static_cast<float ZSerializableBase::*>(&ZHM3MovementJumpBalcony::m_fContactFrame) };
ZDataProperty<float> cProperties::NamespaceItem_1241 = { { &NamespaceItem_1242.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__11, static_cast<float ZSerializableBase::*>(&ZHM3MovementJumpBalcony::m_fContactFramePrc) };
ZDataProperty<float> cProperties::NamespaceItem_1242 = { { &NamespaceItem_1243.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__11, static_cast<float ZSerializableBase::*>(&ZHM3MovementJumpBalcony::m_fNoReturnFramePrc) };
ZDataProperty<Animation::Header *> cProperties::NamespaceItem_1243 = { { 0, 0, FILTER_SavedGame }, &VirtualTable_DP__21, static_cast<Animation::Header *ZSerializableBase::*>(&ZHM3MovementJumpBalcony::m_pAnim) };

ZPropertyInfo ZHM3MovementDead::Info = { &cProperties::NamespaceItem_1245.m_Node, &ZMovementBase::Info, 0 };
ZDataProperty<float[2][3]> cProperties::NamespaceItem_1245 = { { &NamespaceItem_1246.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__93, static_cast<float (ZSerializableBase::*)[2][3]>(&ZHM3MovementDead::m_RagdollPositions) };
ZDataProperty<int> cProperties::NamespaceItem_1246 = { { 0, 0, FILTER_SavedGame }, &VirtualTable_DP__7, static_cast<int ZSerializableBase::*>(&ZHM3MovementDead::m_iRagdollPositions) };

ZPropertyInfo ZHM3MovementKillTargetAnimLineup::Info = { &cProperties::NamespaceItem_1249.m_Node, &ZHM3MovementBaseMove::Info, 0 };
ZDataProperty<bool> cProperties::NamespaceItem_1249 = { { &NamespaceItem_1250.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__1, static_cast<bool ZSerializableBase::*>(&ZHM3MovementKillTargetAnimLineup::m_bActive) };
ZDataProperty<bool> cProperties::NamespaceItem_1250 = { { &NamespaceItem_1251.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__1, static_cast<bool ZSerializableBase::*>(&ZHM3MovementKillTargetAnimLineup::m_bRagdollReleased) };
ZDataProperty<bool> cProperties::NamespaceItem_1251 = { { &NamespaceItem_1252.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__1, static_cast<bool ZSerializableBase::*>(&ZHM3MovementKillTargetAnimLineup::m_bForceTargetRagdoll) };
ZDataProperty<ZHM3Actor *> cProperties::NamespaceItem_1252 = { { &NamespaceItem_1253.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__92, static_cast<ZHM3Actor *ZSerializableBase::*>(&ZHM3MovementKillTargetAnimLineup::m_pTarget) };
ZDataProperty<Animation::Header *> cProperties::NamespaceItem_1253 = { { &NamespaceItem_1254.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__21, static_cast<Animation::Header *ZSerializableBase::*>(&ZHM3MovementKillTargetAnimLineup::m_pAnim) };
ZDataProperty<Animation::Header *> cProperties::NamespaceItem_1254 = { { &NamespaceItem_1255.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__21, static_cast<Animation::Header *ZSerializableBase::*>(&ZHM3MovementKillTargetAnimLineup::m_pAnimTarget) };
ZDataProperty<TIMETYPE> cProperties::NamespaceItem_1255 = { { &NamespaceItem_1256.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__17, static_cast<TIMETYPE ZSerializableBase::*>(&ZHM3MovementKillTargetAnimLineup::m_ttSafeStrangleStartTime) };
ZDataProperty<TIMETYPE> cProperties::NamespaceItem_1256 = { { &NamespaceItem_1257.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__17, static_cast<TIMETYPE ZSerializableBase::*>(&ZHM3MovementKillTargetAnimLineup::m_ttSafeStrangeEndTime) };
ZDataProperty<TIMETYPE> cProperties::NamespaceItem_1257 = { { &NamespaceItem_1258.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__17, static_cast<TIMETYPE ZSerializableBase::*>(&ZHM3MovementKillTargetAnimLineup::m_ttTargetRagdollTime) };
ZDataProperty<bool> cProperties::NamespaceItem_1258 = { { &NamespaceItem_1259.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__1, static_cast<bool ZSerializableBase::*>(&ZHM3MovementKillTargetAnimLineup::m_bUseHitmanTargetAlign) };
ZDataProperty<bool> cProperties::NamespaceItem_1259 = { { &NamespaceItem_1260.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__1, static_cast<bool ZSerializableBase::*>(&ZHM3MovementKillTargetAnimLineup::m_bAlignTargetToHitman) };
ZDataProperty<bool> cProperties::NamespaceItem_1260 = { { &NamespaceItem_1261.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__1, static_cast<bool ZSerializableBase::*>(&ZHM3MovementKillTargetAnimLineup::m_bMoveAlignTargetToHitman) };
ZDataProperty<bool> cProperties::NamespaceItem_1261 = { { &NamespaceItem_1262.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__1, static_cast<bool ZSerializableBase::*>(&ZHM3MovementKillTargetAnimLineup::m_bKillTarget) };
ZDataProperty<bool> cProperties::NamespaceItem_1262 = { { &NamespaceItem_1263.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__1, static_cast<bool ZSerializableBase::*>(&ZHM3MovementKillTargetAnimLineup::m_bUnconsciousInsteadOfKill) };
ZDataProperty<bool> cProperties::NamespaceItem_1263 = { { &NamespaceItem_1264.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__1, static_cast<bool ZSerializableBase::*>(&ZHM3MovementKillTargetAnimLineup::m_bCheckForDistToAlignPos) };
ZDataProperty<bool> cProperties::NamespaceItem_1264 = { { &NamespaceItem_1265.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__1, static_cast<bool ZSerializableBase::*>(&ZHM3MovementKillTargetAnimLineup::m_bForce3rdPersonOnEnter) };
ZDataProperty<float> cProperties::NamespaceItem_1265 = { { &NamespaceItem_1266.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__11, static_cast<float ZSerializableBase::*>(&ZHM3MovementKillTargetAnimLineup::m_fHitmanAlignPrc) };
ZDataProperty<float> cProperties::NamespaceItem_1266 = { { &NamespaceItem_1267.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__11, static_cast<float ZSerializableBase::*>(&ZHM3MovementKillTargetAnimLineup::m_fTargetAlignPrc) };
ZDataProperty<float> cProperties::NamespaceItem_1267 = { { &NamespaceItem_1268.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__11, static_cast<float ZSerializableBase::*>(&ZHM3MovementKillTargetAnimLineup::m_fAlignEndKey) };
ZDataProperty<float> cProperties::NamespaceItem_1268 = { { &NamespaceItem_1269.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__11, static_cast<float ZSerializableBase::*>(&ZHM3MovementKillTargetAnimLineup::m_fDistToAlignPos) };
ZDataProperty<bool> cProperties::NamespaceItem_1269 = { { &NamespaceItem_1270.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__1, static_cast<bool ZSerializableBase::*>(&ZHM3MovementKillTargetAnimLineup::m_bNailVicitmAss) };
ZDataProperty<float> cProperties::NamespaceItem_1270 = { { &NamespaceItem_1271.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__11, static_cast<float ZSerializableBase::*>(&ZHM3MovementKillTargetAnimLineup::m_fNailingTime) };
ZDataProperty<bool> cProperties::NamespaceItem_1271 = { { &NamespaceItem_1272.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__1, static_cast<bool ZSerializableBase::*>(&ZHM3MovementKillTargetAnimLineup::m_bCalc) };
ZDataProperty<float[3]> cProperties::NamespaceItem_1272 = { { &NamespaceItem_1273.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__12, static_cast<float (ZSerializableBase::*)[3]>(&ZHM3MovementKillTargetAnimLineup::mp0) };
ZDataProperty<float[3]> cProperties::NamespaceItem_1273 = { { &NamespaceItem_1274.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__12, static_cast<float (ZSerializableBase::*)[3]>(&ZHM3MovementKillTargetAnimLineup::mp1) };
ZDataProperty<float[3]> cProperties::NamespaceItem_1274 = { { &NamespaceItem_1275.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__12, static_cast<float (ZSerializableBase::*)[3]>(&ZHM3MovementKillTargetAnimLineup::mp2) };
ZDataProperty<float[3]> cProperties::NamespaceItem_1275 = { { &NamespaceItem_1276.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__12, static_cast<float (ZSerializableBase::*)[3]>(&ZHM3MovementKillTargetAnimLineup::mp3) };
ZDataProperty<float[9]> cProperties::NamespaceItem_1276 = { { &NamespaceItem_1277.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__30, static_cast<float (ZSerializableBase::*)[9]>(&ZHM3MovementKillTargetAnimLineup::m_mAlign) };
ZDataProperty<float[3]> cProperties::NamespaceItem_1277 = { { &NamespaceItem_1278.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__12, static_cast<float (ZSerializableBase::*)[3]>(&ZHM3MovementKillTargetAnimLineup::m_vAlign) };
ZDataProperty<float[3]> cProperties::NamespaceItem_1278 = { { &NamespaceItem_1279.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__12, static_cast<float (ZSerializableBase::*)[3]>(&ZHM3MovementKillTargetAnimLineup::m_vOldPelvisPos) };
ZDataProperty<bool> cProperties::NamespaceItem_1279 = { { &NamespaceItem_1280.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__1, static_cast<bool ZSerializableBase::*>(&ZHM3MovementKillTargetAnimLineup::m_bKillSoundPlayed) };
ZDataProperty<float> cProperties::NamespaceItem_1280 = { { &NamespaceItem_1281.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__11, static_cast<float ZSerializableBase::*>(&ZHM3MovementKillTargetAnimLineup::m_fSoundStartFrame) };
ZDataProperty<ZGEOMREF> cProperties::NamespaceItem_1281 = { { &NamespaceItem_1282.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__5, static_cast<REF ZSerializableBase::*>(&ZHM3MovementKillTargetAnimLineup::m_rWeaponTemplate) };
ZDataProperty<int> cProperties::NamespaceItem_1282 = { { &NamespaceItem_1283.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__14, static_cast<int ZSerializableBase::*>(&ZHM3MovementKillTargetAnimLineup::m_eBloodSpurtBone) };
ZDataProperty<int> cProperties::NamespaceItem_1283 = { { &NamespaceItem_1284.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__14, static_cast<int ZSerializableBase::*>(&ZHM3MovementKillTargetAnimLineup::m_eBloodSpurtType) };
ZDataProperty<float> cProperties::NamespaceItem_1284 = { { &NamespaceItem_1285.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__11, static_cast<float ZSerializableBase::*>(&ZHM3MovementKillTargetAnimLineup::m_fBloodStartFrame) };
ZDataProperty<float[3]> cProperties::NamespaceItem_1285 = { { 0, 0, FILTER_SavedGame }, &VirtualTable_DP__12, static_cast<float (ZSerializableBase::*)[3]>(&ZHM3MovementKillTargetAnimLineup::m_vBloodSpurtDir) };

ZPropertyInfo ZHM3MovementCutsequence::Info = { 0, &ZMovementBase::Info, 0 };

ZPropertyInfo ZHM3MovementDialog::Info = { 0, &ZMovementStand::Info, 0 };

ZPropertyInfo ZHM3MovementOnTable::Info = { &cProperties::NamespaceItem_1289.m_Node, &ZHM3MovementBaseMove::Info, 0 };
ZDataProperty<ZGEOM *> cProperties::NamespaceItem_1289 = { { &NamespaceItem_1290.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__18, static_cast<ZGEOM *ZSerializableBase::*>(&ZHM3MovementOnTable::m_pBed) };
ZDataProperty<int> cProperties::NamespaceItem_1290 = { { &NamespaceItem_1291.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__14, static_cast<int ZSerializableBase::*>(&ZHM3MovementOnTable::m_iCurrentlevel) };
ZDataProperty<Animation::Header *> cProperties::NamespaceItem_1291 = { { &NamespaceItem_1292.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__94, static_cast<Animation::Header *ZSerializableBase::*>(&ZHM3MovementOnTable::m_pDeadAnim) };
ZDataProperty<bool> cProperties::NamespaceItem_1292 = { { &NamespaceItem_1293.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__1, static_cast<bool ZSerializableBase::*>(&ZHM3MovementOnTable::m_bDone) };
ZDataProperty<bool> cProperties::NamespaceItem_1293 = { { &NamespaceItem_1294.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__1, static_cast<bool ZSerializableBase::*>(&ZHM3MovementOnTable::m_bGettingUp) };
ZDataProperty<bool> cProperties::NamespaceItem_1294 = { { &NamespaceItem_1295.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__1, static_cast<bool ZSerializableBase::*>(&ZHM3MovementOnTable::m_bMadeVisible) };
ZDataProperty<bool> cProperties::NamespaceItem_1295 = { { 0, 0, FILTER_SavedGame }, &VirtualTable_DP__1, static_cast<bool ZSerializableBase::*>(&ZHM3MovementOnTable::m_bHumanShieldGetup) };

ZPropertyInfo ZSTDOBJ::Info = { &cProperties::NamespaceItem_1334.m_Node, &ZGEOM::Info, 0 };
ZVirtualProperty<bool> cProperties::NamespaceItem_1334 = {
    { 0, 0, FILTER_LevelFile | FILTER_SavedGame }, &VirtualTable_VP__1,
    static_cast<void (ZSerializableBase::*)(bool &)>(&ZSTDOBJ::GetInvisible),
    static_cast<void (ZSerializableBase::*)(const bool &)>(&ZSTDOBJ::SetInvisible)
};

ZPropertyInfo ZLightFlicker::Info = { &cProperties::NamespaceItem_1353.m_Node, &ZEventBase::Info, 0 };
ZDataProperty<ZAUDIOREF> cProperties::NamespaceItem_1353 = { { &NamespaceItem_1354.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__22, static_cast<uint32 ZSerializableBase::*>(&ZLightFlicker::m_rSound) };
ZDataProperty<REFTAB> cProperties::NamespaceItem_1354 = { { &NamespaceItem_1355.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__3, static_cast<REFTAB ZSerializableBase::*>(&ZLightFlicker::m_OnGeoms) };
ZDataProperty<REFTAB> cProperties::NamespaceItem_1355 = { { &NamespaceItem_1356.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__3, static_cast<REFTAB ZSerializableBase::*>(&ZLightFlicker::m_OffGeoms) };
ZDataProperty<float> cProperties::NamespaceItem_1356 = { { &NamespaceItem_1357.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__11, static_cast<float ZSerializableBase::*>(&ZLightFlicker::m_fOnTime) };
ZDataProperty<float> cProperties::NamespaceItem_1357 = { { &NamespaceItem_1358.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__11, static_cast<float ZSerializableBase::*>(&ZLightFlicker::m_fOffTime) };
ZDataProperty<unsigned char> cProperties::NamespaceItem_1358 = { { &NamespaceItem_1359.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__35, static_cast<unsigned char ZSerializableBase::*>(&ZLightFlicker::m_iFlickerTime) };
ZDataProperty<bool> cProperties::NamespaceItem_1359 = { { &NamespaceItem_1360.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__1, static_cast<bool ZSerializableBase::*>(&ZLightFlicker::m_bState) };
ZDataProperty<float> cProperties::NamespaceItem_1360 = { { &NamespaceItem_1361.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__11, static_cast<float ZSerializableBase::*>(&ZLightFlicker::m_fDelay) };
ZDataProperty<float> cProperties::NamespaceItem_1361 = { { 0, 0, FILTER_SavedGame }, &VirtualTable_DP__11, static_cast<float ZSerializableBase::*>(&ZLightFlicker::m_fTimeCounter) };

ZPropertyInfo ZHM3OpenMenu::Info = { &cProperties::NamespaceItem_1363.m_Node, &ZEventBase::Info, 0 };
ZVirtualProperty<ZRTString> cProperties::NamespaceItem_1363 = {
    { &NamespaceItem_1364.m_Node, 0, FILTER_LevelFile }, &VirtualTable_VP__16,
    static_cast<void (ZSerializableBase::*)(ZRTString &)>(&ZHM3OpenMenu::GetMenuName),
    static_cast<void (ZSerializableBase::*)(const ZRTString &)>(&ZHM3OpenMenu::SetMenuName)
};
ZDataProperty<bool> cProperties::NamespaceItem_1364 = { { &NamespaceItem_1365.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__1, static_cast<bool ZSerializableBase::*>(&ZHM3OpenMenu::m_bAddZWindowsToView) };
ZDataProperty<ZSDOwner> cProperties::NamespaceItem_1365 = { { &NamespaceItem_1366.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__19, static_cast<ZSDOwner ZSerializableBase::*>(&ZHM3OpenMenu::m_SoundDef) };
ZDataProperty<ZMsg> cProperties::NamespaceItem_1366 = { { &NamespaceItem_1367.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__15, static_cast<ZMSG ZSerializableBase::*>(&ZHM3OpenMenu::m_msgOpenMessage) };
ZDataProperty<ZGEOMREF> cProperties::NamespaceItem_1367 = { { 0, 0, FILTER_LevelFile }, &VirtualTable_DP__5, static_cast<REF ZSerializableBase::*>(&ZHM3OpenMenu::m_rStartMovie) };

ZPropertyInfo Z2DOBJ::Info = { &cProperties::NamespaceItem_1373.m_Node, &ZSTDOBJ::Info, 0 };
ZDataProperty<bool> cProperties::NamespaceItem_1373 = { { 0, 0, FILTER_LevelFile | FILTER_SavedGame }, &VirtualTable_DP__1, static_cast<bool ZSerializableBase::*>(&Z2DOBJ::m_bRollAlign) };

ZPropertyInfo ZWaterBox::Info = { &cProperties::NamespaceItem_1375.m_Node, &ZBoxPrimitive::Info, 0 };
ZDataProperty<REFTAB32> cProperties::NamespaceItem_1375 = { { &NamespaceItem_1376.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__4, static_cast<REFTAB32 ZSerializableBase::*>(&ZWaterBox::m_Geoms) };
ZDataProperty<float[3]> cProperties::NamespaceItem_1376 = { { 0, 0, FILTER_LevelFile | FILTER_SavedGame | FILTER_SimpleRepack }, &VirtualTable_DP__12, static_cast<float (ZSerializableBase::*)[3]>(&ZWaterBox::m_vCurrent) };
ZEnumEntry cProperties::NamespaceItem_1391_eANormal = { 0, eANormal, "eANormal" };
ZEnumEntry cProperties::NamespaceItem_1391_eAFakeDeath = { &NamespaceItem_1391_eANormal, eAFakeDeath, "eAFakeDeath" };
ZEnumEntry cProperties::NamespaceItem_1391_eAInTheMorgue = { &NamespaceItem_1391_eAFakeDeath, eAInTheMorgue, "eAInTheMorgue" };
ZEnumEntry cProperties::NamespaceItem_1391_eARevived = { &NamespaceItem_1391_eAInTheMorgue, eARevived, "eARevived" };
ZEnumEntry cProperties::NamespaceItem_1391_eADead = { &NamespaceItem_1391_eARevived, eADead, "eADead" };
ZEnumInfo cProperties::NamespaceItem_1391 = { &NamespaceItem_1391_eADead, "eAgentSmithState", 4 };
ZEnumEntry cProperties::NamespaceItem_1392_eClosed = { 0, eClosed, "eClosed" };
ZEnumEntry cProperties::NamespaceItem_1392_eOpened = { &NamespaceItem_1392_eClosed, eOpened, "eOpened" };
ZEnumEntry cProperties::NamespaceItem_1392_eOpening = { &NamespaceItem_1392_eOpened, eOpening, "eOpening" };
ZEnumEntry cProperties::NamespaceItem_1392_eClosing = { &NamespaceItem_1392_eOpening, eClosing, "eClosing" };
ZEnumInfo cProperties::NamespaceItem_1392 = { &NamespaceItem_1392_eClosing, "eGlobeLidState", 4 };

ZPropertyInfo ZHM3LevelControlM04::Info = { &cProperties::NamespaceItem_1394.m_Node, &ZHM3LevelControl::Info, 0 };
ZDataProperty<REFTAB> cProperties::NamespaceItem_1394 = { { &NamespaceItem_1395.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__3, static_cast<REFTAB ZSerializableBase::*>(&ZHM3LevelControlM04::m_rTargets) };
ZDataProperty<ZGEOMREF> cProperties::NamespaceItem_1395 = { { &NamespaceItem_1396.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__5, static_cast<REF ZSerializableBase::*>(&ZHM3LevelControlM04::m_rReceptionNurse) };
ZDataProperty<ZGEOMREF> cProperties::NamespaceItem_1396 = { { &NamespaceItem_1397.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__5, static_cast<REF ZSerializableBase::*>(&ZHM3LevelControlM04::m_rMetalDoorGuard) };
ZDataProperty<ZGEOMREF> cProperties::NamespaceItem_1397 = { { &NamespaceItem_1398.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__5, static_cast<REF ZSerializableBase::*>(&ZHM3LevelControlM04::m_rAgentSmith) };
ZDataProperty<REFTAB> cProperties::NamespaceItem_1398 = { { &NamespaceItem_1399.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__3, static_cast<REFTAB ZSerializableBase::*>(&ZHM3LevelControlM04::m_rTargetPhotos) };
ZDataProperty<ZGEOMREF> cProperties::NamespaceItem_1399 = { { &NamespaceItem_1400.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__5, static_cast<REF ZSerializableBase::*>(&ZHM3LevelControlM04::m_rSpecWarden) };
ZDataProperty<ZGEOMREF> cProperties::NamespaceItem_1400 = { { &NamespaceItem_1401.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__5, static_cast<REF ZSerializableBase::*>(&ZHM3LevelControlM04::m_rHospitalBed) };
ZDataProperty<ZGEOMREF> cProperties::NamespaceItem_1401 = { { &NamespaceItem_1402.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__5, static_cast<REF ZSerializableBase::*>(&ZHM3LevelControlM04::m_rCellDoor) };
ZDataProperty<ZGEOMREF> cProperties::NamespaceItem_1402 = { { &NamespaceItem_1403.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__5, static_cast<REF ZSerializableBase::*>(&ZHM3LevelControlM04::m_rElevDoor) };
ZDataProperty<ZGEOMREF> cProperties::NamespaceItem_1403 = { { &NamespaceItem_1404.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__5, static_cast<REF ZSerializableBase::*>(&ZHM3LevelControlM04::m_rPathToMorgueSpline) };
ZDataProperty<ZGEOMREF> cProperties::NamespaceItem_1404 = { { &NamespaceItem_1405.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__5, static_cast<REF ZSerializableBase::*>(&ZHM3LevelControlM04::m_rGlobe) };
ZDataProperty<ZAUDIOREF> cProperties::NamespaceItem_1405 = { { &NamespaceItem_1406.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__22, static_cast<uint32 ZSerializableBase::*>(&ZHM3LevelControlM04::m_rGlobeOpenSound) };
ZDataProperty<ZAUDIOREF> cProperties::NamespaceItem_1406 = { { &NamespaceItem_1407.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__22, static_cast<uint32 ZSerializableBase::*>(&ZHM3LevelControlM04::m_rGlobeCloseSound) };
ZDataProperty<ZGEOMREF> cProperties::NamespaceItem_1407 = { { &NamespaceItem_1408.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__5, static_cast<REF ZSerializableBase::*>(&ZHM3LevelControlM04::m_rDumbBell) };
ZDataProperty<ZGEOMREF> cProperties::NamespaceItem_1408 = { { &NamespaceItem_1409.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__5, static_cast<REF ZSerializableBase::*>(&ZHM3LevelControlM04::m_rActionEscape) };
ZDataProperty<ZGEOMREF> cProperties::NamespaceItem_1409 = { { &NamespaceItem_1410.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__5, static_cast<REF ZSerializableBase::*>(&ZHM3LevelControlM04::m_rLockerBox) };
ZDataProperty<ZGEOMREF> cProperties::NamespaceItem_1410 = { { &NamespaceItem_1411.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__5, static_cast<REF ZSerializableBase::*>(&ZHM3LevelControlM04::m_rGasTank) };
ZDataProperty<ZGEOMREF> cProperties::NamespaceItem_1411 = { { &NamespaceItem_1412.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__5, static_cast<REF ZSerializableBase::*>(&ZHM3LevelControlM04::m_rBalconyGuy) };
ZDataProperty<ZGEOMREF> cProperties::NamespaceItem_1412 = { { &NamespaceItem_1413.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__5, static_cast<REF ZSerializableBase::*>(&ZHM3LevelControlM04::m_rMobilePhone) };
ZDataProperty<ZGEOMREF> cProperties::NamespaceItem_1413 = { { &NamespaceItem_1414.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__5, static_cast<REF ZSerializableBase::*>(&ZHM3LevelControlM04::m_rsGasTankSound) };
ZDataProperty<REFTAB32> cProperties::NamespaceItem_1414 = { { &NamespaceItem_1415.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__4, static_cast<REFTAB32 ZSerializableBase::*>(&ZHM3LevelControlM04::m_BeginningItems) };
ZDataProperty<REFTAB32> cProperties::NamespaceItem_1415 = { { &NamespaceItem_1416.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__4, static_cast<REFTAB32 ZSerializableBase::*>(&ZHM3LevelControlM04::m_rtClothlist) };
ZDataProperty<ZSDOwner> cProperties::NamespaceItem_1416 = { { &NamespaceItem_1417.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__19, static_cast<ZSDOwner ZSerializableBase::*>(&ZHM3LevelControlM04::m_Music) };
ZDataProperty<ZGEOMREF> cProperties::NamespaceItem_1417 = { { &NamespaceItem_1418.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__5, static_cast<REF ZSerializableBase::*>(&ZHM3LevelControlM04::m_rSecurityDevice) };
ZDataProperty<REFTAB32> cProperties::NamespaceItem_1418 = { { &NamespaceItem_1419.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__4, static_cast<REFTAB32 ZSerializableBase::*>(&ZHM3LevelControlM04::m_rtSuitcaseBoxes) };
ZDataProperty<ZGEOMREF> cProperties::NamespaceItem_1419 = { { &NamespaceItem_1420.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__5, static_cast<REF ZSerializableBase::*>(&ZHM3LevelControlM04::m_rWaterSplashParticleSystem) };
ZDataProperty<REFTAB> cProperties::NamespaceItem_1420 = { { &NamespaceItem_1421.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__3, static_cast<REFTAB ZSerializableBase::*>(&ZHM3LevelControlM04::m_bHMasBodyguardClothes) };
ZDataProperty<REFTAB> cProperties::NamespaceItem_1421 = { { &NamespaceItem_1422.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__3, static_cast<REFTAB ZSerializableBase::*>(&ZHM3LevelControlM04::m_bHMasPatientClothes) };
ZDataProperty<REFTAB> cProperties::NamespaceItem_1422 = { { &NamespaceItem_1423.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__3, static_cast<REFTAB ZSerializableBase::*>(&ZHM3LevelControlM04::m_bHMasGuardClothes) };
ZDataProperty<REFTAB> cProperties::NamespaceItem_1423 = { { &NamespaceItem_1424.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__3, static_cast<REFTAB ZSerializableBase::*>(&ZHM3LevelControlM04::m_bHMasWardenClothes) };
ZDataProperty<REFTAB> cProperties::NamespaceItem_1424 = { { &NamespaceItem_1425.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__3, static_cast<REFTAB ZSerializableBase::*>(&ZHM3LevelControlM04::m_bHMasTherapistClothes) };
ZDataProperty<ZGEOMREF> cProperties::NamespaceItem_1425 = { { &NamespaceItem_1426.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__5, static_cast<REF ZSerializableBase::*>(&ZHM3LevelControlM04::m_rFinalTargetRef) };
ZDataProperty<ZGEOMREF> cProperties::NamespaceItem_1426 = { { &NamespaceItem_1427.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__5, static_cast<REF ZSerializableBase::*>(&ZHM3LevelControlM04::m_rFinalTargetPhoto) };
ZDataProperty<ZGEOMREF> cProperties::NamespaceItem_1427 = { { &NamespaceItem_1428.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__5, static_cast<REF ZSerializableBase::*>(&ZHM3LevelControlM04::m_rOptTarget1) };
ZDataProperty<ZGEOMREF> cProperties::NamespaceItem_1428 = { { &NamespaceItem_1429.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__5, static_cast<REF ZSerializableBase::*>(&ZHM3LevelControlM04::m_rOptTarget2) };
ZEnumProperty cProperties::NamespaceItem_1429 = { { &NamespaceItem_1430.m_Node, 0, FILTER_SavedGame }, &VirtualTable_EP, reinterpret_cast<EnumValue ZSerializableBase::*>(&ZHM3LevelControlM04::m_eAgentState), &NamespaceItem_1391 };
ZDataProperty<ZGEOMREF> cProperties::NamespaceItem_1430 = { { &NamespaceItem_1431.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__5, static_cast<REF ZSerializableBase::*>(&ZHM3LevelControlM04::m_rAgentAction) };
ZEnumProperty cProperties::NamespaceItem_1431 = { { &NamespaceItem_1432.m_Node, 0, FILTER_SavedGame }, &VirtualTable_EP, reinterpret_cast<EnumValue ZSerializableBase::*>(&ZHM3LevelControlM04::m_eGlobeLidState), &NamespaceItem_1392 };
ZDataProperty<ZGEOMREF> cProperties::NamespaceItem_1432 = { { &NamespaceItem_1433.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__5, static_cast<REF ZSerializableBase::*>(&ZHM3LevelControlM04::m_rGlobeAction) };
ZDataProperty<ZGEOMREF> cProperties::NamespaceItem_1433 = { { &NamespaceItem_1434.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__5, static_cast<REF ZSerializableBase::*>(&ZHM3LevelControlM04::m_rGasAction) };
ZDataProperty<ZGEOMREF> cProperties::NamespaceItem_1434 = { { &NamespaceItem_1435.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__5, static_cast<REF ZSerializableBase::*>(&ZHM3LevelControlM04::m_rDumbBellAction) };
ZDataProperty<int> cProperties::NamespaceItem_1435 = { { 0, 0, FILTER_SavedGame }, &VirtualTable_DP__14, static_cast<int ZSerializableBase::*>(&ZHM3LevelControlM04::m_iHitmanInMedWing) };
ZEnumEntry cProperties::NamespaceItem_1436_DT_NORMAL = { 0, DT_NORMAL, "DT_NORMAL" };
ZEnumEntry cProperties::NamespaceItem_1436_DT_MATPOSANIM = { &NamespaceItem_1436_DT_NORMAL, DT_MATPOSANIM, "DT_MATPOSANIM" };
ZEnumEntry cProperties::NamespaceItem_1436_DT_VERTANIM = { &NamespaceItem_1436_DT_MATPOSANIM, DT_VERTANIM, "DT_VERTANIM" };
ZEnumInfo cProperties::NamespaceItem_1436 = { &NamespaceItem_1436_DT_VERTANIM, "EDoorType", 4 };
ZEnumEntry cProperties::NamespaceItem_1437_IDS_CLOSED = { 0, IDS_CLOSED, "IDS_CLOSED" };
ZEnumEntry cProperties::NamespaceItem_1437_IDS_OPEN = { &NamespaceItem_1437_IDS_CLOSED, IDS_OPEN, "IDS_OPEN" };
ZEnumEntry cProperties::NamespaceItem_1437_IDS_LOCKED = { &NamespaceItem_1437_IDS_OPEN, IDS_LOCKED, "IDS_LOCKED" };
ZEnumInfo cProperties::NamespaceItem_1437 = { &NamespaceItem_1437_IDS_LOCKED, "EInitialDoorState", 4 };
ZEnumEntry cProperties::NamespaceItem_1438_AWAY = { 0, AWAY, "AWAY" };
ZEnumEntry cProperties::NamespaceItem_1438_TOWARDS = { &NamespaceItem_1438_AWAY, TOWARDS, "TOWARDS" };
ZEnumEntry cProperties::NamespaceItem_1438__IN = { &NamespaceItem_1438_TOWARDS, _IN, "_IN" };
ZEnumEntry cProperties::NamespaceItem_1438__OUT = { &NamespaceItem_1438__IN, _OUT, "_OUT" };
ZEnumInfo cProperties::NamespaceItem_1438 = { &NamespaceItem_1438__OUT, "EOpenDirection", 4 };
ZEnumEntry cProperties::NamespaceItem_1439_IMPOSSIBLE = { 0, IMPOSSIBLE, "IMPOSSIBLE" };
ZEnumEntry cProperties::NamespaceItem_1439_HARD = { &NamespaceItem_1439_IMPOSSIBLE, HARD, "HARD" };
ZEnumEntry cProperties::NamespaceItem_1439_EASY = { &NamespaceItem_1439_HARD, EASY, "EASY" };
ZEnumInfo cProperties::NamespaceItem_1439 = { &NamespaceItem_1439_EASY, "ELockPickable", 4 };
ZEnumEntry cProperties::NamespaceItem_1440_NOTHING = { 0, NOTHING, "NOTHING" };
ZEnumEntry cProperties::NamespaceItem_1440_OPEN = { &NamespaceItem_1440_NOTHING, OPEN, "OPEN" };
ZEnumEntry cProperties::NamespaceItem_1440_UNLOCK = { &NamespaceItem_1440_OPEN, UNLOCK, "UNLOCK" };
ZEnumInfo cProperties::NamespaceItem_1440 = { &NamespaceItem_1440_UNLOCK, "EShotResponse", 4 };
ZEnumEntry cProperties::NamespaceItem_1441_PNOTHING = { 0, PNOTHING, "PNOTHING" };
ZEnumEntry cProperties::NamespaceItem_1441_PALL = { &NamespaceItem_1441_PNOTHING, PALL, "PALL" };
ZEnumEntry cProperties::NamespaceItem_1441_PUPGRADEDAMMO = { &NamespaceItem_1441_PALL, PUPGRADEDAMMO, "PUPGRADEDAMMO" };
ZEnumInfo cProperties::NamespaceItem_1441 = { &NamespaceItem_1441_PUPGRADEDAMMO, "EPenetrableBy", 4 };
ZEnumEntry cProperties::NamespaceItem_1443_SERIAL = { 0, SERIAL, "SERIAL" };
ZEnumEntry cProperties::NamespaceItem_1443_PARALLEL = { &NamespaceItem_1443_SERIAL, PARALLEL, "PARALLEL" };
ZEnumEntry cProperties::NamespaceItem_1443_SSOPEN = { &NamespaceItem_1443_PARALLEL, SSOPEN, "SSOPEN" };
ZEnumEntry cProperties::NamespaceItem_1443_SSCLOSE = { &NamespaceItem_1443_SSOPEN, SSCLOSE, "SSCLOSE" };
ZEnumEntry cProperties::NamespaceItem_1443_SSDEFAULT = { &NamespaceItem_1443_SSCLOSE, SSDEFAULT, "SSDEFAULT" };
ZEnumInfo cProperties::NamespaceItem_1443 = { &NamespaceItem_1443_SSDEFAULT, "ESoundState", 4 };

ZPropertyInfo ZWindowNormal::Info = { &cProperties::NamespaceItem_1453.m_Node, &ZEventBase::Info, 0 };
ZDataProperty<bool> cProperties::NamespaceItem_1453 = { { 0, 0, FILTER_LevelFile }, &VirtualTable_DP__1, static_cast<bool ZSerializableBase::*>(&ZWindowNormal::m_bClosed) };

ZPropertyInfo CDoor::Info = { &cProperties::NamespaceItem_1457.m_Node, &ZEventBase::Info, 0 };
ZVirtualEnumProperty<EInitialDoorState> cProperties::NamespaceItem_1457 = {
    { &NamespaceItem_1458.m_Node, 0, FILTER_LevelFile }, &VirtualTable_VP__108,
    static_cast<void (ZSerializableBase::*)(EInitialDoorState &)>(static_cast<void (CDoor::*)(EInitialDoorState &)>(&CDoor::GetInitialState)),
    static_cast<void (ZSerializableBase::*)(const EInitialDoorState &)>(static_cast<void (CDoor::*)(const EInitialDoorState &)>(&CDoor::SetInitialState)),
    &NamespaceItem_1437
};
ZVirtualProperty<bool> cProperties::NamespaceItem_1458 = {
    { &NamespaceItem_1459.m_Node, 0, FILTER_LevelFile }, &VirtualTable_VP__1,
    static_cast<void (ZSerializableBase::*)(bool &)>(&CDoor::GetAutoClose),
    static_cast<void (ZSerializableBase::*)(const bool &)>(&CDoor::SetAutoClose)
};
ZVirtualProperty<bool> cProperties::NamespaceItem_1459 = {
    { &NamespaceItem_1460.m_Node, 0, FILTER_LevelFile }, &VirtualTable_VP__1,
    static_cast<void (ZSerializableBase::*)(bool &)>(&CDoor::GetHideAction),
    static_cast<void (ZSerializableBase::*)(const bool &)>(&CDoor::SetHideAction)
};
ZVirtualProperty<bool> cProperties::NamespaceItem_1460 = {
    { &NamespaceItem_1461.m_Node, 0, FILTER_LevelFile }, &VirtualTable_VP__1,
    static_cast<void (ZSerializableBase::*)(bool &)>(&CDoor::GetIgnoreBlockObj),
    static_cast<void (ZSerializableBase::*)(const bool &)>(&CDoor::SetIgnoreBlockObj)
};
ZVirtualProperty<bool> cProperties::NamespaceItem_1461 = {
    { &NamespaceItem_1462.m_Node, 0, FILTER_LevelFile }, &VirtualTable_VP__1,
    static_cast<void (ZSerializableBase::*)(bool &)>(&CDoor::GetSyncSound),
    static_cast<void (ZSerializableBase::*)(const bool &)>(&CDoor::SetSyncSound)
};
ZVirtualProperty<bool> cProperties::NamespaceItem_1462 = {
    { &NamespaceItem_1463.m_Node, 0, FILTER_LevelFile }, &VirtualTable_VP__1,
    static_cast<void (ZSerializableBase::*)(bool &)>(&CDoor::GetKeyHole),
    static_cast<void (ZSerializableBase::*)(const bool &)>(&CDoor::SetKeyHole)
};
ZDataProperty<bool> cProperties::NamespaceItem_1463 = { { &NamespaceItem_1464.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__1, static_cast<bool ZSerializableBase::*>(static_cast<bool CDoor::*>(&CDoor::m_bNotifyGate)) };
ZEnumProperty cProperties::NamespaceItem_1464 = { { &NamespaceItem_1465.m_Node, 0, FILTER_LevelFile }, &VirtualTable_EP, reinterpret_cast<EnumValue ZSerializableBase::*>(static_cast<EOpenDirection ZSerializableBase::*>(static_cast<EOpenDirection CDoor::*>(&CDoor::m_eOpenDirection))), &NamespaceItem_1438 };
ZDataProperty<ZAUDIOREF> cProperties::NamespaceItem_1465 = { { &NamespaceItem_1466.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__22, static_cast<uint32 ZSerializableBase::*>(static_cast<uint32 CDoor::*>(&CDoor::m_sndOpen)) };
ZDataProperty<ZAUDIOREF> cProperties::NamespaceItem_1466 = { { &NamespaceItem_1467.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__22, static_cast<uint32 ZSerializableBase::*>(static_cast<uint32 CDoor::*>(&CDoor::m_sndClose)) };
ZDataProperty<ZRTString> cProperties::NamespaceItem_1467 = { { &NamespaceItem_1468.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__16, static_cast<ZRTString ZSerializableBase::*>(static_cast<ZRTString CDoor::*>(&CDoor::m_szKeyCard)) };
ZEnumProperty cProperties::NamespaceItem_1468 = { { &NamespaceItem_1469.m_Node, 0, FILTER_LevelFile }, &VirtualTable_EP, reinterpret_cast<EnumValue ZSerializableBase::*>(static_cast<ELockPickable ZSerializableBase::*>(static_cast<ELockPickable CDoor::*>(&CDoor::m_eLockPickable))), &NamespaceItem_1439 };
ZEnumProperty cProperties::NamespaceItem_1469 = { { &NamespaceItem_1470.m_Node, 0, FILTER_LevelFile }, &VirtualTable_EP, reinterpret_cast<EnumValue ZSerializableBase::*>(static_cast<EShotResponse ZSerializableBase::*>(static_cast<EShotResponse CDoor::*>(&CDoor::m_eShotResponse))), &NamespaceItem_1440 };
ZDataProperty<ZAUDIOREF> cProperties::NamespaceItem_1470 = { { &NamespaceItem_1471.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__22, static_cast<uint32 ZSerializableBase::*>(static_cast<uint32 CDoor::*>(&CDoor::m_sndClosed)) };
ZDataProperty<ZAUDIOREF> cProperties::NamespaceItem_1471 = { { &NamespaceItem_1472.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__22, static_cast<uint32 ZSerializableBase::*>(static_cast<uint32 CDoor::*>(&CDoor::m_sndOpened)) };
ZDataProperty<ZAUDIOREF> cProperties::NamespaceItem_1472 = { { &NamespaceItem_1473.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__22, static_cast<uint32 ZSerializableBase::*>(static_cast<uint32 CDoor::*>(&CDoor::m_sndOpenLoop)) };
ZDataProperty<ZAUDIOREF> cProperties::NamespaceItem_1473 = { { &NamespaceItem_1474.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__22, static_cast<uint32 ZSerializableBase::*>(static_cast<uint32 CDoor::*>(&CDoor::m_sndCloseLoop)) };
ZEnumProperty cProperties::NamespaceItem_1474 = { { &NamespaceItem_1475.m_Node, 0, FILTER_LevelFile }, &VirtualTable_EP, reinterpret_cast<EnumValue ZSerializableBase::*>(static_cast<ESoundState ZSerializableBase::*>(static_cast<ESoundState CDoor::*>(&CDoor::m_eStartSoundState))), &NamespaceItem_1443 };
ZEnumProperty cProperties::NamespaceItem_1475 = { { &NamespaceItem_1476.m_Node, 0, FILTER_LevelFile }, &VirtualTable_EP, reinterpret_cast<EnumValue ZSerializableBase::*>(static_cast<ESoundState ZSerializableBase::*>(static_cast<ESoundState CDoor::*>(&CDoor::m_eStopSoundState))), &NamespaceItem_1443 };
ZEnumProperty cProperties::NamespaceItem_1476 = { { &NamespaceItem_1477.m_Node, 0, FILTER_LevelFile }, &VirtualTable_EP, reinterpret_cast<EnumValue ZSerializableBase::*>(static_cast<EDoorType ZSerializableBase::*>(static_cast<EDoorType CDoor::*>(&CDoor::m_eDoorType))), &NamespaceItem_1436 };
ZDataProperty<float> cProperties::NamespaceItem_1477 = { { &NamespaceItem_1478.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__11, static_cast<float ZSerializableBase::*>(static_cast<float CDoor::*>(&CDoor::m_fSoundInsulation)) };
ZDataProperty<ZAction *> cProperties::NamespaceItem_1478 = { { &NamespaceItem_1479.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__40, static_cast<ZAction *ZSerializableBase::*>(static_cast<ZAction *CDoor::*>(&CDoor::m_pAction)) };
ZDataProperty<REFTAB *> cProperties::NamespaceItem_1479 = { { &NamespaceItem_1483.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__36, static_cast<REFTAB *ZSerializableBase::*>(static_cast<REFTAB *CDoor::*>(&CDoor::m_pProtectors)) };
ZEnumProperty cProperties::NamespaceItem_1483 = { { 0, 0, FILTER_LevelFile }, &VirtualTable_EP, reinterpret_cast<EnumValue ZSerializableBase::*>(static_cast<EPenetrableBy ZSerializableBase::*>(static_cast<EPenetrableBy CDoor::*>(&CDoor::m_ePenetrableBy))), &NamespaceItem_1441 };

ZPropertyInfo CMultiDoor::Info = { &cProperties::NamespaceItem_1485.m_Node, &ZEventBase::Info, 0 };
ZVirtualEnumProperty<EInitialDoorState> cProperties::NamespaceItem_1485 = {
    { &NamespaceItem_1486.m_Node, 0, FILTER_LevelFile }, &VirtualTable_VP__108,
    static_cast<void (ZSerializableBase::*)(EInitialDoorState &)>(static_cast<void (CMultiDoor::*)(EInitialDoorState &)>(&CMultiDoor::GetInitialState)),
    static_cast<void (ZSerializableBase::*)(const EInitialDoorState &)>(static_cast<void (CMultiDoor::*)(const EInitialDoorState &)>(&CMultiDoor::SetInitialState)),
    &NamespaceItem_1437
};
ZVirtualProperty<bool> cProperties::NamespaceItem_1486 = {
    { &NamespaceItem_1487.m_Node, 0, FILTER_LevelFile }, &VirtualTable_VP__1,
    static_cast<void (ZSerializableBase::*)(bool &)>(&CMultiDoor::GetAutoClose),
    static_cast<void (ZSerializableBase::*)(const bool &)>(&CMultiDoor::SetAutoClose)
};
ZVirtualProperty<bool> cProperties::NamespaceItem_1487 = {
    { &NamespaceItem_1488.m_Node, 0, FILTER_LevelFile }, &VirtualTable_VP__1,
    static_cast<void (ZSerializableBase::*)(bool &)>(&CMultiDoor::GetHideAction),
    static_cast<void (ZSerializableBase::*)(const bool &)>(&CMultiDoor::SetHideAction)
};
ZVirtualProperty<bool> cProperties::NamespaceItem_1488 = {
    { &NamespaceItem_1489.m_Node, 0, FILTER_LevelFile }, &VirtualTable_VP__1,
    static_cast<void (ZSerializableBase::*)(bool &)>(&CMultiDoor::GetIgnoreBlockObj),
    static_cast<void (ZSerializableBase::*)(const bool &)>(&CMultiDoor::SetIgnoreBlockObj)
};
ZVirtualProperty<bool> cProperties::NamespaceItem_1489 = {
    { &NamespaceItem_1490.m_Node, 0, FILTER_LevelFile }, &VirtualTable_VP__1,
    static_cast<void (ZSerializableBase::*)(bool &)>(&CMultiDoor::GetSyncSound),
    static_cast<void (ZSerializableBase::*)(const bool &)>(&CMultiDoor::SetSyncSound)
};
ZVirtualProperty<bool> cProperties::NamespaceItem_1490 = {
    { &NamespaceItem_1491.m_Node, 0, FILTER_LevelFile }, &VirtualTable_VP__1,
    static_cast<void (ZSerializableBase::*)(bool &)>(&CMultiDoor::GetKeyHole),
    static_cast<void (ZSerializableBase::*)(const bool &)>(&CMultiDoor::SetKeyHole)
};
ZDataProperty<bool> cProperties::NamespaceItem_1491 = { { &NamespaceItem_1492.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__1, static_cast<bool ZSerializableBase::*>(static_cast<bool CMultiDoor::*>(&CMultiDoor::m_bNotifyGate)) };
ZEnumProperty cProperties::NamespaceItem_1492 = { { &NamespaceItem_1493.m_Node, 0, FILTER_LevelFile }, &VirtualTable_EP, reinterpret_cast<EnumValue ZSerializableBase::*>(static_cast<EOpenDirection ZSerializableBase::*>(static_cast<EOpenDirection CMultiDoor::*>(&CMultiDoor::m_eOpenDirection))), &NamespaceItem_1438 };
ZDataProperty<ZAUDIOREF> cProperties::NamespaceItem_1493 = { { &NamespaceItem_1494.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__22, static_cast<uint32 ZSerializableBase::*>(static_cast<uint32 CMultiDoor::*>(&CMultiDoor::m_sndOpen)) };
ZDataProperty<ZAUDIOREF> cProperties::NamespaceItem_1494 = { { &NamespaceItem_1495.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__22, static_cast<uint32 ZSerializableBase::*>(static_cast<uint32 CMultiDoor::*>(&CMultiDoor::m_sndClose)) };
ZDataProperty<ZRTString> cProperties::NamespaceItem_1495 = { { &NamespaceItem_1496.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__16, static_cast<ZRTString ZSerializableBase::*>(static_cast<ZRTString CMultiDoor::*>(&CMultiDoor::m_szKeyCard)) };
ZEnumProperty cProperties::NamespaceItem_1496 = { { &NamespaceItem_1497.m_Node, 0, FILTER_LevelFile }, &VirtualTable_EP, reinterpret_cast<EnumValue ZSerializableBase::*>(static_cast<ELockPickable ZSerializableBase::*>(static_cast<ELockPickable CMultiDoor::*>(&CMultiDoor::m_eLockPickable))), &NamespaceItem_1439 };
ZEnumProperty cProperties::NamespaceItem_1497 = { { &NamespaceItem_1498.m_Node, 0, FILTER_LevelFile }, &VirtualTable_EP, reinterpret_cast<EnumValue ZSerializableBase::*>(static_cast<EShotResponse ZSerializableBase::*>(static_cast<EShotResponse CMultiDoor::*>(&CMultiDoor::m_eShotResponse))), &NamespaceItem_1440 };
ZDataProperty<ZAUDIOREF> cProperties::NamespaceItem_1498 = { { &NamespaceItem_1499.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__22, static_cast<uint32 ZSerializableBase::*>(static_cast<uint32 CMultiDoor::*>(&CMultiDoor::m_sndClosed)) };
ZDataProperty<ZAUDIOREF> cProperties::NamespaceItem_1499 = { { &NamespaceItem_1500.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__22, static_cast<uint32 ZSerializableBase::*>(static_cast<uint32 CMultiDoor::*>(&CMultiDoor::m_sndOpened)) };
ZDataProperty<ZAUDIOREF> cProperties::NamespaceItem_1500 = { { &NamespaceItem_1501.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__22, static_cast<uint32 ZSerializableBase::*>(static_cast<uint32 CMultiDoor::*>(&CMultiDoor::m_sndOpenLoop)) };
ZDataProperty<ZAUDIOREF> cProperties::NamespaceItem_1501 = { { &NamespaceItem_1502.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__22, static_cast<uint32 ZSerializableBase::*>(static_cast<uint32 CMultiDoor::*>(&CMultiDoor::m_sndCloseLoop)) };
ZEnumProperty cProperties::NamespaceItem_1502 = { { &NamespaceItem_1503.m_Node, 0, FILTER_LevelFile }, &VirtualTable_EP, reinterpret_cast<EnumValue ZSerializableBase::*>(static_cast<ESoundState ZSerializableBase::*>(static_cast<ESoundState CMultiDoor::*>(&CMultiDoor::m_eStartSoundState))), &NamespaceItem_1443 };
ZEnumProperty cProperties::NamespaceItem_1503 = { { &NamespaceItem_1504.m_Node, 0, FILTER_LevelFile }, &VirtualTable_EP, reinterpret_cast<EnumValue ZSerializableBase::*>(static_cast<ESoundState ZSerializableBase::*>(static_cast<ESoundState CMultiDoor::*>(&CMultiDoor::m_eStopSoundState))), &NamespaceItem_1443 };
ZEnumProperty cProperties::NamespaceItem_1504 = { { &NamespaceItem_1505.m_Node, 0, FILTER_LevelFile }, &VirtualTable_EP, reinterpret_cast<EnumValue ZSerializableBase::*>(static_cast<EDoorType ZSerializableBase::*>(static_cast<EDoorType CMultiDoor::*>(&CMultiDoor::m_eDoorType))), &NamespaceItem_1436 };
ZDataProperty<float> cProperties::NamespaceItem_1505 = { { &NamespaceItem_1506.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__11, static_cast<float ZSerializableBase::*>(static_cast<float CMultiDoor::*>(&CMultiDoor::m_fSoundInsulation)) };
ZDataProperty<ZAction *> cProperties::NamespaceItem_1506 = { { &NamespaceItem_1507.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__40, static_cast<ZAction *ZSerializableBase::*>(static_cast<ZAction *CMultiDoor::*>(&CMultiDoor::m_pAction)) };
ZDataProperty<REFTAB *> cProperties::NamespaceItem_1507 = { { &NamespaceItem_1510.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__36, static_cast<REFTAB *ZSerializableBase::*>(static_cast<REFTAB *CMultiDoor::*>(&CMultiDoor::m_pProtectors)) };
ZEnumProperty cProperties::NamespaceItem_1510 = { { 0, 0, FILTER_LevelFile }, &VirtualTable_EP, reinterpret_cast<EnumValue ZSerializableBase::*>(static_cast<EPenetrableBy ZSerializableBase::*>(static_cast<EPenetrableBy CMultiDoor::*>(&CMultiDoor::m_ePenetrableBy))), &NamespaceItem_1441 };

ZPropertyInfo ZNewsPaperMissingCable::Info = { &cProperties::NamespaceItem_1595.m_Node, &ZEventBase::Info, 0 };
ZDataProperty<ZGEOMREF> cProperties::NamespaceItem_1595 = { { &NamespaceItem_1596.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__5, static_cast<REF ZSerializableBase::*>(&ZNewsPaperMissingCable::m_rCustomFrame) };
ZDataProperty<ZGEOMREF> cProperties::NamespaceItem_1596 = { { 0, 0, FILTER_LevelFile }, &VirtualTable_DP__5, static_cast<REF ZSerializableBase::*>(&ZNewsPaperMissingCable::m_rButtonText) };
ZEnumEntry cProperties::NamespaceItem_1597_IS_NORMAL = { 0, IS_NORMAL, "IS_NORMAL" };
ZEnumEntry cProperties::NamespaceItem_1597_IS_HIDE = { &NamespaceItem_1597_IS_NORMAL, IS_HIDE, "IS_HIDE" };
ZEnumEntry cProperties::NamespaceItem_1597_IS_SHOW = { &NamespaceItem_1597_IS_HIDE, IS_SHOW, "IS_SHOW" };
ZEnumEntry cProperties::NamespaceItem_1597_IS_ACTIVATE = { &NamespaceItem_1597_IS_SHOW, IS_ACTIVATE, "IS_ACTIVATE" };
ZEnumEntry cProperties::NamespaceItem_1597_IS_ACTIVATE2 = { &NamespaceItem_1597_IS_ACTIVATE, IS_ACTIVATE2, "IS_ACTIVATE2" };
ZEnumEntry cProperties::NamespaceItem_1597_IS_EXTRA1 = { &NamespaceItem_1597_IS_ACTIVATE2, IS_EXTRA1, "IS_EXTRA1" };
ZEnumEntry cProperties::NamespaceItem_1597_IS_EXTRA2 = { &NamespaceItem_1597_IS_EXTRA1, IS_EXTRA2, "IS_EXTRA2" };
ZEnumEntry cProperties::NamespaceItem_1597_IS_LASTITEM = { &NamespaceItem_1597_IS_EXTRA2, IS_LASTITEM, "IS_LASTITEM" };
ZEnumEntry cProperties::NamespaceItem_1597_IS_FORCE32 = { &NamespaceItem_1597_IS_LASTITEM, IS_FORCE32, "IS_FORCE32" };
ZEnumInfo cProperties::NamespaceItem_1597 = { &NamespaceItem_1597_IS_FORCE32, "ITEMSTATE", 4 };
ZEnumEntry cProperties::NamespaceItem_1598_IH_NONE = { 0, IH_NONE, "IH_NONE" };
ZEnumEntry cProperties::NamespaceItem_1598_IH_ONEHANDED = { &NamespaceItem_1598_IH_NONE, IH_ONEHANDED, "IH_ONEHANDED" };
ZEnumEntry cProperties::NamespaceItem_1598_IH_TWOHANDED = { &NamespaceItem_1598_IH_ONEHANDED, IH_TWOHANDED, "IH_TWOHANDED" };
ZEnumEntry cProperties::NamespaceItem_1598_IH_FORCE32 = { &NamespaceItem_1598_IH_TWOHANDED, IH_FORCE32, "IH_FORCE32" };
ZEnumInfo cProperties::NamespaceItem_1598 = { &NamespaceItem_1598_IH_FORCE32, "ITEMHANDS", 4 };
ZEnumEntry cProperties::NamespaceItem_1599_ITEMSIZE_SMALL = { 0, ITEMSIZE_SMALL, "ITEMSIZE_SMALL" };
ZEnumEntry cProperties::NamespaceItem_1599_ITEMSIZE_LARGE = { &NamespaceItem_1599_ITEMSIZE_SMALL, ITEMSIZE_LARGE, "ITEMSIZE_LARGE" };
ZEnumEntry cProperties::NamespaceItem_1599_ITEMSIZE_FORCE32 = { &NamespaceItem_1599_ITEMSIZE_LARGE, ITEMSIZE_FORCE32, "ITEMSIZE_FORCE32" };
ZEnumInfo cProperties::NamespaceItem_1599 = { &NamespaceItem_1599_ITEMSIZE_FORCE32, "ITEMSIZE", 4 };

ZPropertyInfo ZItemTemplate::Info = { &cProperties::NamespaceItem_1601.m_Node, &ZGROUP::Info, 0 };
ZEnumProperty cProperties::NamespaceItem_1601 = { { &NamespaceItem_1602.m_Node, 0, FILTER_LevelFile }, &VirtualTable_EP, reinterpret_cast<EnumValue ZSerializableBase::*>(&ZItemTemplate::m_eItemHands), &NamespaceItem_1598 };
ZEnumProperty cProperties::NamespaceItem_1602 = { { &NamespaceItem_1603.m_Node, 0, FILTER_LevelFile }, &VirtualTable_EP, reinterpret_cast<EnumValue ZSerializableBase::*>(&ZItemTemplate::m_eItemSize), &NamespaceItem_1599 };
ZDataProperty<bool> cProperties::NamespaceItem_1603 = { { &NamespaceItem_1604.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__1, static_cast<bool ZSerializableBase::*>(&ZItemTemplate::m_bIsVisibleToNPCs) };
ZDataProperty<REFTAB *> cProperties::NamespaceItem_1604 = { { &NamespaceItem_1605.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__36, static_cast<REFTAB *ZSerializableBase::*>(&ZItemTemplate::m_pStates) };
ZDataProperty<ZAUDIOREF> cProperties::NamespaceItem_1605 = { { &NamespaceItem_1606.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__22, static_cast<uint32 ZSerializableBase::*>(&ZItemTemplate::m_rMaterial) };
ZDataProperty<bool> cProperties::NamespaceItem_1606 = { { 0, 0, FILTER_LevelFile }, &VirtualTable_DP__1, static_cast<bool ZSerializableBase::*>(&ZItemTemplate::m_bSendImpactEvent) };

ZPropertyInfo ZItem::Info = { &cProperties::NamespaceItem_1608.m_Node, &ZGROUP::Info, 0 };
ZEnumProperty cProperties::NamespaceItem_1608 = { { &NamespaceItem_1609.m_Node, 0, FILTER_SavedGame }, &VirtualTable_EP, reinterpret_cast<EnumValue ZSerializableBase::*>(&ZItem::m_lCurrentState), &NamespaceItem_1597 };
ZDataProperty<ZGEOMREF> cProperties::NamespaceItem_1609 = { { &NamespaceItem_1610.m_Node, 0, FILTER_LevelFile | FILTER_SavedGame }, &VirtualTable_DP__5, static_cast<REF ZSerializableBase::*>(&ZItem::m_rItemTemplate) };
ZDataProperty<bool> cProperties::NamespaceItem_1610 = { { &NamespaceItem_1611.m_Node, 0, FILTER_LevelFile | FILTER_SavedGame }, &VirtualTable_DP__1, static_cast<bool ZSerializableBase::*>(&ZItem::m_bVisibleToNPCs) };
ZDataProperty<ZGEOMREF> cProperties::NamespaceItem_1611 = { { &NamespaceItem_1612.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__5, static_cast<REF ZSerializableBase::*>(&ZItem::m_rItemOwner) };
ZDataProperty<ZGEOMREF> cProperties::NamespaceItem_1612 = { { &NamespaceItem_1613.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__5, static_cast<REF ZSerializableBase::*>(&ZItem::m_rMain) };
ZDataProperty<unsigned int> cProperties::NamespaceItem_1613 = { { &NamespaceItem_1614.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__6, static_cast<unsigned int ZSerializableBase::*>(&ZItem::m_iVisionID) };
ZDataProperty<float> cProperties::NamespaceItem_1614 = { { &NamespaceItem_1615.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__11, static_cast<float ZSerializableBase::*>(&ZItem::m_fLastUpdatedPosition) };
ZDataProperty<unsigned char> cProperties::NamespaceItem_1615 = { { 0, 0, FILTER_SavedGame }, &VirtualTable_DP__35, static_cast<unsigned char ZSerializableBase::*>(&ZItem::m_bInMotion) };
ZEnumEntry cProperties::NamespaceItem_1616_WO_MANUAL = { 0, WO_MANUAL, "WO_MANUAL" };
ZEnumEntry cProperties::NamespaceItem_1616_WO_SEMIAUTO = { &NamespaceItem_1616_WO_MANUAL, WO_SEMIAUTO, "WO_SEMIAUTO" };
ZEnumEntry cProperties::NamespaceItem_1616_WO_FULLAUTO = { &NamespaceItem_1616_WO_SEMIAUTO, WO_FULLAUTO, "WO_FULLAUTO" };
ZEnumEntry cProperties::NamespaceItem_1616_WO_FULLAUTO3 = { &NamespaceItem_1616_WO_FULLAUTO, WO_FULLAUTO3, "WO_FULLAUTO3" };
ZEnumEntry cProperties::NamespaceItem_1616_WO_FORCE32 = { &NamespaceItem_1616_WO_FULLAUTO3, WO_FORCE32, "WO_FORCE32" };
ZEnumInfo cProperties::NamespaceItem_1616 = { &NamespaceItem_1616_WO_FORCE32, "WEAPONOPERATION", 4 };
ZEnumEntry cProperties::NamespaceItem_1617_WT_PISTOL = { 0, WT_PISTOL, "WT_PISTOL" };
ZEnumEntry cProperties::NamespaceItem_1617_WT_REVOLVER = { &NamespaceItem_1617_WT_PISTOL, WT_REVOLVER, "WT_REVOLVER" };
ZEnumEntry cProperties::NamespaceItem_1617_WT_SUBMACHINEGUN = { &NamespaceItem_1617_WT_REVOLVER, WT_SUBMACHINEGUN, "WT_SUBMACHINEGUN" };
ZEnumEntry cProperties::NamespaceItem_1617_WT_MACHINEGUN = { &NamespaceItem_1617_WT_SUBMACHINEGUN, WT_MACHINEGUN, "WT_MACHINEGUN" };
ZEnumEntry cProperties::NamespaceItem_1617_WT_RIFLE = { &NamespaceItem_1617_WT_MACHINEGUN, WT_RIFLE, "WT_RIFLE" };
ZEnumEntry cProperties::NamespaceItem_1617_WT_PUMPGUN = { &NamespaceItem_1617_WT_RIFLE, WT_PUMPGUN, "WT_PUMPGUN" };
ZEnumEntry cProperties::NamespaceItem_1617_WT_SHOTGUN = { &NamespaceItem_1617_WT_PUMPGUN, WT_SHOTGUN, "WT_SHOTGUN" };
ZEnumEntry cProperties::NamespaceItem_1617_WT_ROCKETLAUNCHER = { &NamespaceItem_1617_WT_SHOTGUN, WT_ROCKETLAUNCHER, "WT_ROCKETLAUNCHER" };
ZEnumEntry cProperties::NamespaceItem_1617_WT_KNIFE = { &NamespaceItem_1617_WT_ROCKETLAUNCHER, WT_KNIFE, "WT_KNIFE" };
ZEnumEntry cProperties::NamespaceItem_1617_WT_PIANO = { &NamespaceItem_1617_WT_KNIFE, WT_PIANO, "WT_PIANO" };
ZEnumEntry cProperties::NamespaceItem_1617_WT_OTHER = { &NamespaceItem_1617_WT_PIANO, WT_OTHER, "WT_OTHER" };
ZEnumEntry cProperties::NamespaceItem_1617_WT_GRENADE = { &NamespaceItem_1617_WT_OTHER, WT_GRENADE, "WT_GRENADE" };
ZEnumEntry cProperties::NamespaceItem_1617_WT_MOLOTOV = { &NamespaceItem_1617_WT_GRENADE, WT_MOLOTOV, "WT_MOLOTOV" };
ZEnumEntry cProperties::NamespaceItem_1617_WT_CLOSECOMBAT = { &NamespaceItem_1617_WT_MOLOTOV, WT_CLOSECOMBAT, "WT_CLOSECOMBAT" };
ZEnumEntry cProperties::NamespaceItem_1617_WT_FORCE32 = { &NamespaceItem_1617_WT_CLOSECOMBAT, WT_FORCE32, "WT_FORCE32" };
ZEnumInfo cProperties::NamespaceItem_1617 = { &NamespaceItem_1617_WT_FORCE32, "WEAPONTYPE", 4 };

ZPropertyInfo ZItemTemplateWeapon::Info = { &cProperties::NamespaceItem_1619.m_Node, &ZItemTemplate::Info, 0 };
ZDataProperty<ZSDOwner> cProperties::NamespaceItem_1619 = { { &NamespaceItem_1620.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__19, static_cast<ZSDOwner ZSerializableBase::*>(&ZItemTemplateWeapon::m_SoundDef) };
ZDataProperty<ZBitfield<WEAPONOPERATION> > cProperties::NamespaceItem_1620 = { { &NamespaceItem_1621.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__118, static_cast<ZBitfield<WEAPONOPERATION> ZSerializableBase::*>(&ZItemTemplateWeapon::m_WeaponOperations) };
ZEnumProperty cProperties::NamespaceItem_1621 = { { &NamespaceItem_1622.m_Node, 0, FILTER_LevelFile }, &VirtualTable_EP, reinterpret_cast<EnumValue ZSerializableBase::*>(&ZItemTemplateWeapon::m_eWeaponType), &NamespaceItem_1617 };
ZDataProperty<REFTAB> cProperties::NamespaceItem_1622 = { { &NamespaceItem_1623.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__3, static_cast<REFTAB ZSerializableBase::*>(&ZItemTemplateWeapon::m_AmmoTemplate) };
ZDataProperty<float> cProperties::NamespaceItem_1623 = { { &NamespaceItem_1624.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__11, static_cast<float ZSerializableBase::*>(&ZItemTemplateWeapon::m_fMuzzleVelocity) };
ZDataProperty<float> cProperties::NamespaceItem_1624 = { { &NamespaceItem_1625.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__11, static_cast<float ZSerializableBase::*>(&ZItemTemplateWeapon::m_fPrecisionDeg) };
ZDataProperty<float> cProperties::NamespaceItem_1625 = { { &NamespaceItem_1626.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__11, static_cast<float ZSerializableBase::*>(&ZItemTemplateWeapon::m_fNearRange) };
ZDataProperty<float> cProperties::NamespaceItem_1626 = { { &NamespaceItem_1627.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__11, static_cast<float ZSerializableBase::*>(&ZItemTemplateWeapon::m_fFarRange) };
ZDataProperty<float> cProperties::NamespaceItem_1627 = { { &NamespaceItem_1628.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__11, static_cast<float ZSerializableBase::*>(&ZItemTemplateWeapon::m_fDamageMultiplier) };
ZDataProperty<float> cProperties::NamespaceItem_1628 = { { &NamespaceItem_1629.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__11, static_cast<float ZSerializableBase::*>(&ZItemTemplateWeapon::m_fImpact) };
ZDataProperty<float> cProperties::NamespaceItem_1629 = { { &NamespaceItem_1630.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__11, static_cast<float ZSerializableBase::*>(&ZItemTemplateWeapon::m_fTimeBetweenShot) };
ZDataProperty<bool> cProperties::NamespaceItem_1630 = { { &NamespaceItem_1631.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__1, static_cast<bool ZSerializableBase::*>(&ZItemTemplateWeapon::m_bCanFireProjectiles) };
ZDataProperty<bool> cProperties::NamespaceItem_1631 = { { &NamespaceItem_1632.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__1, static_cast<bool ZSerializableBase::*>(&ZItemTemplateWeapon::m_bCanHaveMagazines) };
ZDataProperty<bool> cProperties::NamespaceItem_1632 = { { &NamespaceItem_1633.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__1, static_cast<bool ZSerializableBase::*>(&ZItemTemplateWeapon::m_bSniperMode) };
ZDataProperty<REFTAB> cProperties::NamespaceItem_1633 = { { &NamespaceItem_1634.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__3, static_cast<REFTAB ZSerializableBase::*>(&ZItemTemplateWeapon::m_WeaponParts) };
ZDataProperty<ZGEOMREF> cProperties::NamespaceItem_1634 = { { &NamespaceItem_1635.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__5, static_cast<REF ZSerializableBase::*>(&ZItemTemplateWeapon::m_rWeaponFlash) };
ZDataProperty<unsigned int> cProperties::NamespaceItem_1635 = { { &NamespaceItem_1636.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__6, static_cast<unsigned int ZSerializableBase::*>(&ZItemTemplateWeapon::m_lNumInstances) };
ZDataProperty<float> cProperties::NamespaceItem_1636 = { { 0, 0, FILTER_LevelFile }, &VirtualTable_DP__11, static_cast<float ZSerializableBase::*>(&ZItemTemplateWeapon::m_fCartridgeSpeed) };

ZPropertyInfo ZItemWeapon::Info = { &cProperties::NamespaceItem_1638.m_Node, &ZItem::Info, 0 };
ZDataProperty<float[3]> cProperties::NamespaceItem_1638 = { { &NamespaceItem_1639.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__12, static_cast<float (ZSerializableBase::*)[3]>(&ZItemWeapon::m_vTarget) };
ZDataProperty<ZGEOMREF> cProperties::NamespaceItem_1639 = { { &NamespaceItem_1640.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__5, static_cast<REF ZSerializableBase::*>(&ZItemWeapon::m_rAmmoTemplate) };
ZDataProperty<int> cProperties::NamespaceItem_1640 = { { &NamespaceItem_1641.m_Node, 0, FILTER_LevelFile | FILTER_SavedGame }, &VirtualTable_DP__7, static_cast<int ZSerializableBase::*>(&ZItemWeapon::m_lProjectilesInMagazine) };
ZDataProperty<bool> cProperties::NamespaceItem_1641 = { { &NamespaceItem_1642.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__1, static_cast<bool ZSerializableBase::*>(&ZItemWeapon::m_bBulletInChamber) };
ZDataProperty<int> cProperties::NamespaceItem_1642 = { { &NamespaceItem_1643.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__7, static_cast<int ZSerializableBase::*>(&ZItemWeapon::m_lBurstCount) };
ZDataProperty<bool> cProperties::NamespaceItem_1643 = { { &NamespaceItem_1644.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__1, static_cast<bool ZSerializableBase::*>(&ZItemWeapon::m_bRequestFireRelease) };
ZDataProperty<bool> cProperties::NamespaceItem_1644 = { { &NamespaceItem_1645.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__1, static_cast<bool ZSerializableBase::*>(&ZItemWeapon::m_bReloading) };
ZDataProperty<bool> cProperties::NamespaceItem_1645 = { { &NamespaceItem_1646.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__1, static_cast<bool ZSerializableBase::*>(&ZItemWeapon::m_bChambering) };
ZDataProperty<bool> cProperties::NamespaceItem_1646 = { { &NamespaceItem_1647.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__1, static_cast<bool ZSerializableBase::*>(&ZItemWeapon::m_bTriggerHeld) };
ZEnumProperty cProperties::NamespaceItem_1647 = { { &NamespaceItem_1648.m_Node, 0, FILTER_SavedGame }, &VirtualTable_EP, reinterpret_cast<EnumValue ZSerializableBase::*>(&ZItemWeapon::m_eWeaponOperation), &NamespaceItem_1616 };
ZDataProperty<REFTAB *> cProperties::NamespaceItem_1648 = { { &NamespaceItem_1649.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__36, static_cast<REFTAB *ZSerializableBase::*>(&ZItemWeapon::m_prtWeaponParts) };
ZDataProperty<ZGEOMREF> cProperties::NamespaceItem_1649 = { { &NamespaceItem_1650.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__5, static_cast<REF ZSerializableBase::*>(&ZItemWeapon::m_rMuzzleLight) };
ZDataProperty<ZGEOMREF> cProperties::NamespaceItem_1650 = { { &NamespaceItem_1651.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__5, static_cast<REF ZSerializableBase::*>(&ZItemWeapon::m_rSlide) };
ZDataProperty<ZGEOMREF> cProperties::NamespaceItem_1651 = { { &NamespaceItem_1652.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__5, static_cast<REF ZSerializableBase::*>(&ZItemWeapon::m_rClip) };
ZDataProperty<bool> cProperties::NamespaceItem_1652 = { { &NamespaceItem_1653.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__1, static_cast<bool ZSerializableBase::*>(&ZItemWeapon::m_bUseBulletsFromMagazine) };
ZDataProperty<bool> cProperties::NamespaceItem_1653 = { { 0, 0, FILTER_SavedGame }, &VirtualTable_DP__1, static_cast<bool ZSerializableBase::*>(&ZItemWeapon::m_bWantSoundEvent) };

ZPropertyInfo ZItemTemplateAmmo::Info = { &cProperties::NamespaceItem_1657.m_Node, &ZItemTemplate::Info, 0 };
ZEnumEntry cProperties::NamespaceItem_1656_LETHAL = { 0, LETHAL, "LETHAL" };
ZEnumEntry cProperties::NamespaceItem_1656_TRANQUILIZING = { &NamespaceItem_1656_LETHAL, TRANQUILIZING, "TRANQUILIZING" };
ZEnumInfo cProperties::NamespaceItem_1656 = { &NamespaceItem_1656_TRANQUILIZING, "eDamageType", 4 };
ZDataProperty<int> cProperties::NamespaceItem_1657 = { { &NamespaceItem_1658.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__7, static_cast<int ZSerializableBase::*>(&ZItemTemplateAmmo::m_lProjectilesPerMagazine) };
ZDataProperty<int> cProperties::NamespaceItem_1658 = { { &NamespaceItem_1659.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__7, static_cast<int ZSerializableBase::*>(&ZItemTemplateAmmo::m_lProjectilesPerShot) };
ZDataProperty<float> cProperties::NamespaceItem_1659 = { { &NamespaceItem_1660.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__11, static_cast<float ZSerializableBase::*>(&ZItemTemplateAmmo::m_fNearDamage) };
ZDataProperty<float> cProperties::NamespaceItem_1660 = { { &NamespaceItem_1661.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__11, static_cast<float ZSerializableBase::*>(&ZItemTemplateAmmo::m_fFarDamage) };
ZDataProperty<bool> cProperties::NamespaceItem_1661 = { { &NamespaceItem_1662.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__1, static_cast<bool ZSerializableBase::*>(&ZItemTemplateAmmo::m_bSplashDamage) };
ZDataProperty<bool> cProperties::NamespaceItem_1662 = { { &NamespaceItem_1663.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__1, static_cast<bool ZSerializableBase::*>(&ZItemTemplateAmmo::m_bUseImpactSound) };
ZDataProperty<ZGEOMREF> cProperties::NamespaceItem_1663 = { { &NamespaceItem_1664.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__5, static_cast<REF ZSerializableBase::*>(&ZItemTemplateAmmo::m_rProjectile) };
ZDataProperty<ZGEOMREF> cProperties::NamespaceItem_1664 = { { &NamespaceItem_1665.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__5, static_cast<REF ZSerializableBase::*>(&ZItemTemplateAmmo::m_rCartridge) };
ZEnumProperty cProperties::NamespaceItem_1665 = { { &NamespaceItem_1666.m_Node, 0, FILTER_LevelFile }, &VirtualTable_EP, reinterpret_cast<EnumValue ZSerializableBase::*>(&ZItemTemplateAmmo::m_eDamageType), &NamespaceItem_1656 };
ZDataProperty<unsigned int> cProperties::NamespaceItem_1666 = { { 0, 0, FILTER_SavedGame }, &VirtualTable_DP__6, static_cast<unsigned int ZSerializableBase::*>(&ZItemTemplateAmmo::m_lProjectileCurrent) };

ZPropertyInfo ZItemAmmo::Info = { &cProperties::NamespaceItem_1668.m_Node, &ZItem::Info, 0 };
ZDataProperty<int> cProperties::NamespaceItem_1668 = { { 0, 0, FILTER_LevelFile | FILTER_SavedGame }, &VirtualTable_DP__7, static_cast<int ZSerializableBase::*>(&ZItemAmmo::m_lNrProjectiles) };

ZPropertyInfo ZItemTemplateContainer::Info = { &cProperties::NamespaceItem_1670.m_Node, &ZItemTemplate::Info, 0 };
ZDataProperty<REFTAB> cProperties::NamespaceItem_1670 = { { &NamespaceItem_1671.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__3, static_cast<REFTAB ZSerializableBase::*>(&ZItemTemplateContainer::m_ValidItems) };
ZDataProperty<int> cProperties::NamespaceItem_1671 = { { &NamespaceItem_1672.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__14, static_cast<int ZSerializableBase::*>(&ZItemTemplateContainer::m_iMaxNumOfItems) };
ZDataProperty<bool> cProperties::NamespaceItem_1672 = { { 0, 0, FILTER_LevelFile }, &VirtualTable_DP__1, static_cast<bool ZSerializableBase::*>(&ZItemTemplateContainer::m_bHideItem) };

ZPropertyInfo ZItemContainer::Info = { &cProperties::NamespaceItem_1674.m_Node, &ZItem::Info, 0 };
ZDataProperty<ZAction *> cProperties::NamespaceItem_1674 = { { &NamespaceItem_1675.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__40, static_cast<ZAction *ZSerializableBase::*>(&ZItemContainer::m_pActionPlaceItem) };
ZDataProperty<REFTAB *> cProperties::NamespaceItem_1675 = { { 0, 0, FILTER_LevelFile | FILTER_SavedGame }, &VirtualTable_DP__36, static_cast<REFTAB *ZSerializableBase::*>(&ZItemContainer::m_prtContainedItems) };

ZPropertyInfo ZItemState::Info = { &cProperties::NamespaceItem_1678.m_Node, &ZEventBase::Info, 0 };
ZEnumEntry cProperties::NamespaceItem_1677_ID_ITEM = { 0, ID_ITEM, "ID_ITEM" };
ZEnumEntry cProperties::NamespaceItem_1677_ID_PARENT = { &NamespaceItem_1677_ID_ITEM, ID_PARENT, "ID_PARENT" };
ZEnumEntry cProperties::NamespaceItem_1677_ID_OWNER = { &NamespaceItem_1677_ID_PARENT, ID_OWNER, "ID_OWNER" };
ZEnumEntry cProperties::NamespaceItem_1677_ID_ROOT = { &NamespaceItem_1677_ID_OWNER, ID_ROOT, "ID_ROOT" };
ZEnumEntry cProperties::NamespaceItem_1677_ID_FORCE32 = { &NamespaceItem_1677_ID_ROOT, ID_FORCE32, "ID_FORCE32" };
ZEnumInfo cProperties::NamespaceItem_1677 = { &NamespaceItem_1677_ID_FORCE32, "ITEMDEST", 4 };
ZDataProperty<ZBitfield<ITEMSTATE> > cProperties::NamespaceItem_1678 = { { &NamespaceItem_1679.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__122, static_cast<ZBitfield<ITEMSTATE> ZSerializableBase::*>(&ZItemState::m_lStateBits) };
ZDataProperty<bool> cProperties::NamespaceItem_1679 = { { &NamespaceItem_1680.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__1, static_cast<bool ZSerializableBase::*>(&ZItemState::m_bIsMain) };
ZEnumProperty cProperties::NamespaceItem_1680 = { { &NamespaceItem_1681.m_Node, 0, FILTER_LevelFile }, &VirtualTable_EP, reinterpret_cast<EnumValue ZSerializableBase::*>(&ZItemState::m_lDestination), &NamespaceItem_1677 };
ZDataProperty<float> cProperties::NamespaceItem_1681 = { { &NamespaceItem_1682.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__69, static_cast<float ZSerializableBase::*>(&ZItemState::m_fActivateDelay) };
ZDataProperty<float> cProperties::NamespaceItem_1682 = { { &NamespaceItem_1683.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__69, static_cast<float ZSerializableBase::*>(&ZItemState::m_fDeactivateTime) };
ZDataProperty<bool> cProperties::NamespaceItem_1683 = { { &NamespaceItem_1684.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__1, static_cast<bool ZSerializableBase::*>(&ZItemState::m_bReuseStateGeom) };
ZDataProperty<bool> cProperties::NamespaceItem_1684 = { { &NamespaceItem_1685.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__1, static_cast<bool ZSerializableBase::*>(&ZItemState::m_bAutoRemove) };
ZDataProperty<ZRTString> cProperties::NamespaceItem_1685 = { { &NamespaceItem_1686.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__16, static_cast<ZRTString ZSerializableBase::*>(&ZItemState::m_sAnimName) };
ZDataProperty<ZGEOMREF> cProperties::NamespaceItem_1686 = { { &NamespaceItem_1687.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__5, static_cast<REF ZSerializableBase::*>(&ZItemState::m_rUseGeom) };
ZDataProperty<bool> cProperties::NamespaceItem_1687 = { { 0, 0, FILTER_LevelFile }, &VirtualTable_DP__1, static_cast<bool ZSerializableBase::*>(&ZItemState::m_bOnlyVisible) };

ZPropertyInfo ZItemStateProjectile::Info = { &cProperties::NamespaceItem_1689.m_Node, &ZEventBase::Info, 0 };
ZDataProperty<ZBitfield<ITEMSTATE> > cProperties::NamespaceItem_1689 = { { &NamespaceItem_1690.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__122, static_cast<ZBitfield<ITEMSTATE> ZSerializableBase::*>(&ZItemStateProjectile::m_lStateBits) };
ZDataProperty<bool> cProperties::NamespaceItem_1690 = { { &NamespaceItem_1691.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__1, static_cast<bool ZSerializableBase::*>(&ZItemStateProjectile::m_bIsMain) };
ZEnumProperty cProperties::NamespaceItem_1691 = { { &NamespaceItem_1692.m_Node, 0, FILTER_LevelFile }, &VirtualTable_EP, reinterpret_cast<EnumValue ZSerializableBase::*>(&ZItemStateProjectile::m_lDestination), &NamespaceItem_1677 };
ZDataProperty<float> cProperties::NamespaceItem_1692 = { { &NamespaceItem_1693.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__69, static_cast<float ZSerializableBase::*>(&ZItemStateProjectile::m_fActivateDelay) };
ZDataProperty<float> cProperties::NamespaceItem_1693 = { { &NamespaceItem_1694.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__69, static_cast<float ZSerializableBase::*>(&ZItemStateProjectile::m_fDeactivateTime) };
ZDataProperty<bool> cProperties::NamespaceItem_1694 = { { &NamespaceItem_1695.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__1, static_cast<bool ZSerializableBase::*>(&ZItemStateProjectile::m_bReuseStateGeom) };
ZDataProperty<bool> cProperties::NamespaceItem_1695 = { { &NamespaceItem_1696.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__1, static_cast<bool ZSerializableBase::*>(&ZItemStateProjectile::m_bAutoRemove) };
ZDataProperty<ZRTString> cProperties::NamespaceItem_1696 = { { &NamespaceItem_1697.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__16, static_cast<ZRTString ZSerializableBase::*>(&ZItemStateProjectile::m_sAnimName) };
ZDataProperty<ZGEOMREF> cProperties::NamespaceItem_1697 = { { &NamespaceItem_1698.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__5, static_cast<REF ZSerializableBase::*>(&ZItemStateProjectile::m_rUseGeom) };
ZDataProperty<bool> cProperties::NamespaceItem_1698 = { { 0, 0, FILTER_LevelFile }, &VirtualTable_DP__1, static_cast<bool ZSerializableBase::*>(&ZItemStateProjectile::m_bOnlyVisible) };

ZPropertyInfo ZWeaponTest::Info = { &cProperties::NamespaceItem_1711.m_Node, &ZEventBase::Info, 0 };
ZDataProperty<ZGEOMREF> cProperties::NamespaceItem_1711 = { { 0, 0, FILTER_LevelFile }, &VirtualTable_DP__5, static_cast<REF ZSerializableBase::*>(&ZWeaponTest::m_rWeaponsGroup) };

ZPropertyInfo ZHM3CameraDialog::Info = { &cProperties::NamespaceItem_1713.m_Node, &ZHM3CameraBase::Info, 0 };
ZDataProperty<bool> cProperties::NamespaceItem_1713 = { { &NamespaceItem_1714.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__1, static_cast<bool ZSerializableBase::*>(&ZHM3CameraDialog::m_bActive) };
ZDataProperty<ZGEOMREF> cProperties::NamespaceItem_1714 = { { &NamespaceItem_1715.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__5, static_cast<REF ZSerializableBase::*>(&ZHM3CameraDialog::m_rObj1) };
ZDataProperty<ZGEOMREF> cProperties::NamespaceItem_1715 = { { &NamespaceItem_1716.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__5, static_cast<REF ZSerializableBase::*>(&ZHM3CameraDialog::m_rObj2) };
ZDataProperty<float[3]> cProperties::NamespaceItem_1716 = { { &NamespaceItem_1717.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__12, static_cast<float (ZSerializableBase::*)[3]>(&ZHM3CameraDialog::m_vCamGoal) };
ZDataProperty<float[3]> cProperties::NamespaceItem_1717 = { { &NamespaceItem_1718.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__12, static_cast<float (ZSerializableBase::*)[3]>(&ZHM3CameraDialog::m_vCamTargGoal) };
ZDataProperty<float[3]> cProperties::NamespaceItem_1718 = { { &NamespaceItem_1719.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__12, static_cast<float (ZSerializableBase::*)[3]>(&ZHM3CameraDialog::m_vCamCurr) };
ZDataProperty<float[3]> cProperties::NamespaceItem_1719 = { { &NamespaceItem_1720.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__12, static_cast<float (ZSerializableBase::*)[3]>(&ZHM3CameraDialog::m_vCamTargCurr) };
ZDataProperty<float[9]> cProperties::NamespaceItem_1720 = { { &NamespaceItem_1721.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__30, static_cast<float (ZSerializableBase::*)[9]>(&ZHM3CameraDialog::m_mCamera1) };
ZDataProperty<float[9]> cProperties::NamespaceItem_1721 = { { &NamespaceItem_1722.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__30, static_cast<float (ZSerializableBase::*)[9]>(&ZHM3CameraDialog::m_mCamera2) };
ZDataProperty<float[3]> cProperties::NamespaceItem_1722 = { { &NamespaceItem_1723.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__12, static_cast<float (ZSerializableBase::*)[3]>(&ZHM3CameraDialog::m_vCamera1) };
ZDataProperty<float[3]> cProperties::NamespaceItem_1723 = { { &NamespaceItem_1724.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__12, static_cast<float (ZSerializableBase::*)[3]>(&ZHM3CameraDialog::m_vCamera2) };
ZDataProperty<float> cProperties::NamespaceItem_1724 = { { &NamespaceItem_1725.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__11, static_cast<float ZSerializableBase::*>(&ZHM3CameraDialog::m_t1) };
ZDataProperty<float> cProperties::NamespaceItem_1725 = { { &NamespaceItem_1726.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__11, static_cast<float ZSerializableBase::*>(&ZHM3CameraDialog::m_t2) };
ZDataProperty<float> cProperties::NamespaceItem_1726 = { { &NamespaceItem_1727.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__11, static_cast<float ZSerializableBase::*>(&ZHM3CameraDialog::m_t3) };
ZDataProperty<float> cProperties::NamespaceItem_1727 = { { 0, 0, FILTER_SavedGame }, &VirtualTable_DP__11, static_cast<float ZSerializableBase::*>(&ZHM3CameraDialog::m_t4) };
ZEnumEntry cProperties::NamespaceItem_1728_ZBT_NORMAL = { 0, ZBT_NORMAL, "ZBT_NORMAL" };
ZEnumEntry cProperties::NamespaceItem_1728_ZBT_CHECKBUTTON = { &NamespaceItem_1728_ZBT_NORMAL, ZBT_CHECKBUTTON, "ZBT_CHECKBUTTON" };
ZEnumInfo cProperties::NamespaceItem_1728 = { &NamespaceItem_1728_ZBT_CHECKBUTTON, "_ButtonTypes", 4 };
ZEnumEntry cProperties::NamespaceItem_1729_INST_NORMAL = { 0, INST_NORMAL, "INST_NORMAL" };
ZEnumEntry cProperties::NamespaceItem_1729_INST_PUSHED = { &NamespaceItem_1729_INST_NORMAL, INST_PUSHED, "INST_PUSHED" };
ZEnumInfo cProperties::NamespaceItem_1729 = { &NamespaceItem_1729_INST_PUSHED, "EInitialState", 4 };

ZPropertyInfo ZBUTTON::Info = { &cProperties::NamespaceItem_1731.m_Node, &ZCONTROL::Info, 0 };
ZVirtualEnumProperty<EInitialState> cProperties::NamespaceItem_1731 = {
    { &NamespaceItem_1732.m_Node, 0, FILTER_LevelFile }, &VirtualTable_VP__124,
    static_cast<void (ZSerializableBase::*)(EInitialState &)>(&ZBUTTON::GetInitialState),
    static_cast<void (ZSerializableBase::*)(const EInitialState &)>(&ZBUTTON::SetInitialState),
    &NamespaceItem_1729
};
ZEnumProperty cProperties::NamespaceItem_1732 = { { 0, 0, FILTER_LevelFile }, &VirtualTable_EP, reinterpret_cast<EnumValue ZSerializableBase::*>(&ZBUTTON::m_dwButtonType), &NamespaceItem_1728 };

ZPropertyInfo ZKnifeThrower::Info = { &cProperties::NamespaceItem_1734.m_Node, &ZEventBase::Info, 0 };
ZDataProperty<float[3]> cProperties::NamespaceItem_1734 = { { &NamespaceItem_1735.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__12, static_cast<float (ZSerializableBase::*)[3]>(&ZKnifeThrower::m_vDirection) };
ZDataProperty<ZGEOMREF> cProperties::NamespaceItem_1735 = { { &NamespaceItem_1736.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__5, static_cast<REF ZSerializableBase::*>(&ZKnifeThrower::m_rOwner) };
ZDataProperty<float> cProperties::NamespaceItem_1736 = { { &NamespaceItem_1737.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__11, static_cast<float ZSerializableBase::*>(&ZKnifeThrower::m_fMoveAngle) };
ZDataProperty<float> cProperties::NamespaceItem_1737 = { { &NamespaceItem_1738.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__11, static_cast<float ZSerializableBase::*>(&ZKnifeThrower::m_fMoveStep) };
ZDataProperty<float[3]> cProperties::NamespaceItem_1738 = { { &NamespaceItem_1739.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__12, static_cast<float (ZSerializableBase::*)[3]>(&ZKnifeThrower::m_vTarget) };
ZDataProperty<float[3]> cProperties::NamespaceItem_1739 = { { &NamespaceItem_1740.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__12, static_cast<float (ZSerializableBase::*)[3]>(&ZKnifeThrower::m_vStartPos) };
ZDataProperty<unsigned char> cProperties::NamespaceItem_1740 = { { &NamespaceItem_1741.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__35, static_cast<unsigned char ZSerializableBase::*>(&ZKnifeThrower::m_iSpinAxis) };
ZDataProperty<ZSTDOBJ *> cProperties::NamespaceItem_1741 = { { 0, 0, FILTER_SavedGame }, &VirtualTable_DP__126, static_cast<ZSTDOBJ *ZSerializableBase::*>(&ZKnifeThrower::m_pCrowd) };

ZPropertyInfo ZHM3Actor::Info = { &cProperties::NamespaceItem_1752.m_Node, &ZActor::Info, 0 };
ZDataProperty<ZGEOMREF> cProperties::NamespaceItem_1752 = { { &NamespaceItem_1753.m_Node, 0, FILTER_LevelFile | FILTER_SavedGame }, &VirtualTable_DP__5, static_cast<REF ZSerializableBase::*>(&ZHM3Actor::m_rHitmanAs) };
ZDataProperty<ZGEOMREF> cProperties::NamespaceItem_1753 = { { &NamespaceItem_1754.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__5, static_cast<REF ZSerializableBase::*>(&ZHM3Actor::m_rWeapon) };
ZDataProperty<ZGEOMREF> cProperties::NamespaceItem_1754 = { { &NamespaceItem_1755.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__5, static_cast<REF ZSerializableBase::*>(&ZHM3Actor::m_rWeaponTemplate) };
ZDataProperty<bool> cProperties::NamespaceItem_1755 = { { &NamespaceItem_1756.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__1, static_cast<bool ZSerializableBase::*>(&ZHM3Actor::m_bIsInOutsideLocation) };
ZDataProperty<bool> cProperties::NamespaceItem_1756 = { { &NamespaceItem_1757.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__1, static_cast<bool ZSerializableBase::*>(&ZHM3Actor::m_bIsInWater) };
ZDataProperty<ZHM3ItemWeapon *> cProperties::NamespaceItem_1757 = { { &NamespaceItem_1758.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__127, static_cast<ZHM3ItemWeapon *ZSerializableBase::*>(&ZHM3Actor::m_pLastDamageFromWeapon) };
ZDataProperty<ZGEOMREF> cProperties::NamespaceItem_1758 = { { &NamespaceItem_1759.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__5, static_cast<REF ZSerializableBase::*>(&ZHM3Actor::m_rDragTarget) };
ZDataProperty<ZIKLNKOBJ *> cProperties::NamespaceItem_1759 = { { &NamespaceItem_1760.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__49, static_cast<ZIKLNKOBJ *ZSerializableBase::*>(&ZHM3Actor::m_pDragPerson) };
ZDataProperty<char> cProperties::NamespaceItem_1760 = { { &NamespaceItem_1761.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__74, static_cast<char ZSerializableBase::*>(&ZHM3Actor::m_iDragBone) };
ZDataProperty<char> cProperties::NamespaceItem_1761 = { { &NamespaceItem_1762.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__74, static_cast<char ZSerializableBase::*>(&ZHM3Actor::m_iDragParticle) };
ZDataProperty<float> cProperties::NamespaceItem_1762 = { { &NamespaceItem_1763.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__11, static_cast<float ZSerializableBase::*>(&ZHM3Actor::m_fStartingHitpoints) };
ZDataProperty<float> cProperties::NamespaceItem_1763 = { { &NamespaceItem_1764.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__11, static_cast<float ZSerializableBase::*>(&ZHM3Actor::m_fHitpoints) };
ZVirtualProperty<unsigned int> cProperties::NamespaceItem_1764 = {
    { &NamespaceItem_1765.m_Node, 0, FILTER_LevelFile }, &VirtualTable_VP__6,
    static_cast<void (ZSerializableBase::*)(unsigned int &)>(&ZHM3Actor::GetOverrideHitpoints),
    static_cast<void (ZSerializableBase::*)(const unsigned int &)>(&ZHM3Actor::SetOverrideHitpoints)
};
ZDataProperty<float> cProperties::NamespaceItem_1765 = { { &NamespaceItem_1766.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__11, static_cast<float ZSerializableBase::*>(&ZHM3Actor::m_fTension) };
ZDataProperty<bool> cProperties::NamespaceItem_1766 = { { &NamespaceItem_1767.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__1, static_cast<bool ZSerializableBase::*>(&ZHM3Actor::m_bDecayTension) };
ZDataProperty<float> cProperties::NamespaceItem_1767 = { { &NamespaceItem_1768.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__11, static_cast<float ZSerializableBase::*>(&ZHM3Actor::m_fRelaxedVisionRange) };
ZDataProperty<float> cProperties::NamespaceItem_1768 = { { &NamespaceItem_1769.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__11, static_cast<float ZSerializableBase::*>(&ZHM3Actor::m_fRelaxedFOV) };
ZDataProperty<float> cProperties::NamespaceItem_1769 = { { &NamespaceItem_1770.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__11, static_cast<float ZSerializableBase::*>(&ZHM3Actor::m_fAlertVisionRange) };
ZDataProperty<float> cProperties::NamespaceItem_1770 = { { &NamespaceItem_1771.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__11, static_cast<float ZSerializableBase::*>(&ZHM3Actor::m_fAlertFOV) };
ZDataProperty<ZHM3HmAs *> cProperties::NamespaceItem_1771 = { { &NamespaceItem_1772.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__128, static_cast<ZHM3HmAs *ZSerializableBase::*>(&ZHM3Actor::m_pSuspectedSuit) };
ZDataProperty<unsigned int> cProperties::NamespaceItem_1772 = { { &NamespaceItem_1773.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__6, static_cast<unsigned int ZSerializableBase::*>(&ZHM3Actor::m_lOriginalVariantId) };
ZDataProperty<unsigned int> cProperties::NamespaceItem_1773 = { { &NamespaceItem_1774.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__6, static_cast<unsigned int ZSerializableBase::*>(&ZHM3Actor::m_lOriginalPrim) };
ZDataProperty<float> cProperties::NamespaceItem_1774 = { { &NamespaceItem_1775.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__11, static_cast<float ZSerializableBase::*>(&ZHM3Actor::m_fHunger) };
ZDataProperty<float> cProperties::NamespaceItem_1775 = { { &NamespaceItem_1776.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__11, static_cast<float ZSerializableBase::*>(&ZHM3Actor::m_fHungerTime) };
ZDataProperty<float> cProperties::NamespaceItem_1776 = { { &NamespaceItem_1777.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__11, static_cast<float ZSerializableBase::*>(&ZHM3Actor::m_fThirst) };
ZDataProperty<float> cProperties::NamespaceItem_1777 = { { &NamespaceItem_1778.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__11, static_cast<float ZSerializableBase::*>(&ZHM3Actor::m_fThirstTime) };
ZDataProperty<float> cProperties::NamespaceItem_1778 = { { &NamespaceItem_1779.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__11, static_cast<float ZSerializableBase::*>(&ZHM3Actor::m_fToilet) };
ZDataProperty<float> cProperties::NamespaceItem_1779 = { { &NamespaceItem_1780.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__11, static_cast<float ZSerializableBase::*>(&ZHM3Actor::m_fToiletTime) };
ZDataProperty<float> cProperties::NamespaceItem_1780 = { { &NamespaceItem_1781.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__11, static_cast<float ZSerializableBase::*>(&ZHM3Actor::m_fInterest) };
ZDataProperty<float> cProperties::NamespaceItem_1781 = { { &NamespaceItem_1782.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__11, static_cast<float ZSerializableBase::*>(&ZHM3Actor::m_fInterestTime) };
ZDataProperty<float[3]> cProperties::NamespaceItem_1782 = { { &NamespaceItem_1783.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__12, static_cast<float (ZSerializableBase::*)[3]>(&ZHM3Actor::m_vLastHitPos) };
ZDataProperty<float[3]> cProperties::NamespaceItem_1783 = { { &NamespaceItem_1784.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__12, static_cast<float (ZSerializableBase::*)[3]>(&ZHM3Actor::m_vLastHitDir) };
ZDataProperty<float> cProperties::NamespaceItem_1784 = { { &NamespaceItem_1785.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__11, static_cast<float ZSerializableBase::*>(&ZHM3Actor::m_fLastHitForce) };
ZDataProperty<TIMETYPE> cProperties::NamespaceItem_1785 = { { &NamespaceItem_1786.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__17, static_cast<TIMETYPE ZSerializableBase::*>(&ZHM3Actor::m_tBeganSeeingHitman) };
ZDataProperty<TIMETYPE> cProperties::NamespaceItem_1786 = { { &NamespaceItem_1787.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__17, static_cast<TIMETYPE ZSerializableBase::*>(&ZHM3Actor::m_tBeganSeeingHitmanRunning) };
ZDataProperty<TIMETYPE> cProperties::NamespaceItem_1787 = { { &NamespaceItem_1788.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__17, static_cast<TIMETYPE ZSerializableBase::*>(&ZHM3Actor::m_tFriskBoxIntrusionStartTime) };
ZDataProperty<TIMETYPE> cProperties::NamespaceItem_1788 = { { &NamespaceItem_1789.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__17, static_cast<TIMETYPE ZSerializableBase::*>(&ZHM3Actor::m_tBeganSeeingHitmanStealthy) };
ZDataProperty<ZGEOMREF> cProperties::NamespaceItem_1789 = { { &NamespaceItem_1790.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__5, static_cast<REF ZSerializableBase::*>(&ZHM3Actor::m_rActorProperties) };
ZDataProperty<Animation::Header *> cProperties::NamespaceItem_1790 = { { &NamespaceItem_1791.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__129, static_cast<Animation::Header *ZSerializableBase::*>(&ZHM3Actor::m_pScriptUbAnim) };
ZDataProperty<Animation::Header *> cProperties::NamespaceItem_1791 = { { &NamespaceItem_1792.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__129, static_cast<Animation::Header *ZSerializableBase::*>(&ZHM3Actor::m_pSpecialPushAnim) };
ZDataProperty<float> cProperties::NamespaceItem_1792 = { { &NamespaceItem_1794.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__11, static_cast<float ZSerializableBase::*>(&ZHM3Actor::m_fBaseForce) };
ZDataProperty<unsigned char> cProperties::NamespaceItem_1794 = { { &NamespaceItem_1795.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__35, static_cast<unsigned char ZSerializableBase::*>(&ZHM3Actor::m_iMaxBody) };
ZDataProperty<unsigned char> cProperties::NamespaceItem_1795 = { { &NamespaceItem_1796.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__35, static_cast<unsigned char ZSerializableBase::*>(&ZHM3Actor::m_iStoreBody) };
ZDataProperty<ZROOM *> cProperties::NamespaceItem_1796 = { { &NamespaceItem_1797.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__81, static_cast<ZROOM *ZSerializableBase::*>(&ZHM3Actor::m_pCurrentRoom) };
ZDataProperty<unsigned char> cProperties::NamespaceItem_1797 = { { &NamespaceItem_1798.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__35, static_cast<unsigned char ZSerializableBase::*>(&ZHM3Actor::m_Mood) };
ZDataProperty<float> cProperties::NamespaceItem_1798 = { { &NamespaceItem_1800.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__11, static_cast<float ZSerializableBase::*>(&ZHM3Actor::m_MoodScale) };
ZDataProperty<ZGEOM *> cProperties::NamespaceItem_1800 = { { &NamespaceItem_1801.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__18, static_cast<ZGEOM *ZSerializableBase::*>(&ZHM3Actor::m_pChair) };
ZDataProperty<float[4]> cProperties::NamespaceItem_1801 = { { &NamespaceItem_1802.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__130, static_cast<float (ZSerializableBase::*)[4]>(&ZHM3Actor::m_qUseFurniture) };
ZDataProperty<float[3]> cProperties::NamespaceItem_1802 = { { &NamespaceItem_1804.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__12, static_cast<float (ZSerializableBase::*)[3]>(&ZHM3Actor::m_vUseFurniture) };
ZDataProperty<bool> cProperties::NamespaceItem_1804 = { { &NamespaceItem_1805.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__1, static_cast<bool ZSerializableBase::*>(&ZHM3Actor::m_bOnScreenLastFrame) };
ZDataProperty<float> cProperties::NamespaceItem_1805 = { { &NamespaceItem_1806.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__11, static_cast<float ZSerializableBase::*>(&ZHM3Actor::m_fLeaveScreenTime) };
ZDataProperty<ZParticleEmitter *> cProperties::NamespaceItem_1806 = { { &NamespaceItem_1807.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__131, static_cast<ZParticleEmitter *ZSerializableBase::*>(&ZHM3Actor::m_pBreathEmitter) };
ZDataProperty<REFTAB *> cProperties::NamespaceItem_1807 = { { &NamespaceItem_1808.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__36, static_cast<REFTAB *ZSerializableBase::*>(&ZHM3Actor::m_pMouthEmitters) };
ZDataProperty<float> cProperties::NamespaceItem_1808 = { { &NamespaceItem_1809.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__11, static_cast<float ZSerializableBase::*>(&ZHM3Actor::m_fTimeSinceLastOneliner) };
ZDataProperty<bool> cProperties::NamespaceItem_1809 = { { &NamespaceItem_1810.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__1, static_cast<bool ZSerializableBase::*>(&ZHM3Actor::m_bBlinkingDisabled) };
ZDataProperty<bool> cProperties::NamespaceItem_1810 = { { &NamespaceItem_1811.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__1, static_cast<bool ZSerializableBase::*>(&ZHM3Actor::m_bUBHoldAnimsEnabled) };
ZDataProperty<ZGEOMREF> cProperties::NamespaceItem_1811 = { { &NamespaceItem_1812.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__5, static_cast<REF ZSerializableBase::*>(&ZHM3Actor::m_rContainingElevator) };
ZDataProperty<ZGEOMREF> cProperties::NamespaceItem_1812 = { { &NamespaceItem_1813.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__5, static_cast<REF ZSerializableBase::*>(&ZHM3Actor::m_rOldParent) };
ZDataProperty<int> cProperties::NamespaceItem_1813 = { { &NamespaceItem_1814.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__14, static_cast<int ZSerializableBase::*>(&ZHM3Actor::m_iNumVariants) };
ZDataProperty<float> cProperties::NamespaceItem_1814 = { { &NamespaceItem_1815.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__11, static_cast<float ZSerializableBase::*>(&ZHM3Actor::m_fLastClothActionStatusChange) };
ZDataProperty<float> cProperties::NamespaceItem_1815 = { { 0, 0, FILTER_SavedGame }, &VirtualTable_DP__11, static_cast<float ZSerializableBase::*>(&ZHM3Actor::m_fLastDragActionStatusChange) };

ZPropertyInfo ZVehicle::Info = { &cProperties::NamespaceItem_1818.m_Node, &ZLinkBase::Info, 0 };
ZDataProperty<ZSDOwner> cProperties::NamespaceItem_1818 = { { &NamespaceItem_1819.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__19, static_cast<ZSDOwner ZSerializableBase::*>(&ZVehicle::m_SoundDef) };
ZDataProperty<float[9]> cProperties::NamespaceItem_1819 = { { &NamespaceItem_1820.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__30, static_cast<float (ZSerializableBase::*)[9]>(&ZVehicle::m_mRootMat) };
ZDataProperty<float[3]> cProperties::NamespaceItem_1820 = { { &NamespaceItem_1821.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__12, static_cast<float (ZSerializableBase::*)[3]>(&ZVehicle::m_vRootPos) };
ZDataProperty<float[9]> cProperties::NamespaceItem_1821 = { { &NamespaceItem_1822.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__30, static_cast<float (ZSerializableBase::*)[9]>(&ZVehicle::m_mPreRootMat) };
ZDataProperty<float[3]> cProperties::NamespaceItem_1822 = { { &NamespaceItem_1823.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__12, static_cast<float (ZSerializableBase::*)[3]>(&ZVehicle::m_vPreRootPos) };
ZDataProperty<float[9]> cProperties::NamespaceItem_1823 = { { &NamespaceItem_1824.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__30, static_cast<float (ZSerializableBase::*)[9]>(&ZVehicle::m_mInitialRootMat) };
ZDataProperty<float[3]> cProperties::NamespaceItem_1824 = { { &NamespaceItem_1825.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__12, static_cast<float (ZSerializableBase::*)[3]>(&ZVehicle::m_vInitialRootPos) };
ZDataProperty<ZGEOMREF> cProperties::NamespaceItem_1825 = { { 0, 0, FILTER_SavedGame }, &VirtualTable_DP__5, static_cast<REF ZSerializableBase::*>(&ZVehicle::m_rPFGeom) };

ZPropertyInfo ZSkipSaveGroup::Info = { 0, &ZGROUP::Info, 0 };

ZPropertyInfo ZLNKWHANDS::Info = { &cProperties::NamespaceItem_1839.m_Node, &ZCTRLIKLNKOBJ::Info, 0 };
ZDataProperty<ZSDOwner> cProperties::NamespaceItem_1839 = { { &NamespaceItem_1840.m_Node, 0, FILTER_LevelFile | FILTER_SavedGame }, &VirtualTable_DP__19, static_cast<ZSDOwner ZSerializableBase::*>(&ZLNKWHANDS::m_SoundDef) };
ZDataProperty<ZSDOwner> cProperties::NamespaceItem_1840 = { { &NamespaceItem_1841.m_Node, 0, FILTER_LevelFile | FILTER_SavedGame }, &VirtualTable_DP__19, static_cast<ZSDOwner ZSerializableBase::*>(&ZLNKWHANDS::m_MaterialDef) };
ZDataProperty<float> cProperties::NamespaceItem_1841 = { { &NamespaceItem_1842.m_Node, 0, FILTER_LevelFile | FILTER_SavedGame }, &VirtualTable_DP__11, static_cast<float ZSerializableBase::*>(&ZLNKWHANDS::m_fActorPitch) };
ZDataProperty<ZAnimVariationHandle> cProperties::NamespaceItem_1842 = { { &NamespaceItem_1843.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__132, static_cast<ZAnimVariationHandle ZSerializableBase::*>(&ZLNKWHANDS::m_pReloadRevolverLeft) };
ZDataProperty<ZAnimVariationHandle> cProperties::NamespaceItem_1843 = { { &NamespaceItem_1844.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__132, static_cast<ZAnimVariationHandle ZSerializableBase::*>(&ZLNKWHANDS::m_pReloadRevolverRight) };
ZDataProperty<ZAnimVariationHandle> cProperties::NamespaceItem_1844 = { { &NamespaceItem_1845.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__132, static_cast<ZAnimVariationHandle ZSerializableBase::*>(&ZLNKWHANDS::m_pReloadPistolRight) };
ZDataProperty<ZAnimVariationHandle> cProperties::NamespaceItem_1845 = { { &NamespaceItem_1846.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__132, static_cast<ZAnimVariationHandle ZSerializableBase::*>(&ZLNKWHANDS::m_pReloadRifle) };
ZDataProperty<ZAnimVariationHandle> cProperties::NamespaceItem_1846 = { { &NamespaceItem_1847.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__132, static_cast<ZAnimVariationHandle ZSerializableBase::*>(&ZLNKWHANDS::m_pReloadSubMachineGunRight) };
ZDataProperty<ZAnimVariationHandle> cProperties::NamespaceItem_1847 = { { &NamespaceItem_1848.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__132, static_cast<ZAnimVariationHandle ZSerializableBase::*>(&ZLNKWHANDS::m_pReloadShotgun) };
ZDataProperty<ZAnimVariationHandle> cProperties::NamespaceItem_1848 = { { &NamespaceItem_1849.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__132, static_cast<ZAnimVariationHandle ZSerializableBase::*>(&ZLNKWHANDS::m_pReloadPumpgun) };
ZDataProperty<ZAnimVariationHandle> cProperties::NamespaceItem_1849 = { { &NamespaceItem_1850.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__132, static_cast<ZAnimVariationHandle ZSerializableBase::*>(&ZLNKWHANDS::m_pReloadRPG) };
ZDataProperty<ZAnimVariationHandle> cProperties::NamespaceItem_1850 = { { 0, 0, FILTER_SavedGame }, &VirtualTable_DP__132, static_cast<ZAnimVariationHandle ZSerializableBase::*>(&ZLNKWHANDS::m_pReloadGunOneHand) };

ZPropertyInfo ZHM3LevelControlM01::Info = { &cProperties::NamespaceItem_1852.m_Node, &ZHM3LevelControl::Info, 0 };
ZDataProperty<bool> cProperties::NamespaceItem_1852 = { { &NamespaceItem_1853.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__1, static_cast<bool ZSerializableBase::*>(&ZHM3LevelControlM01::m_bDonKilled) };
ZDataProperty<bool> cProperties::NamespaceItem_1853 = { { &NamespaceItem_1854.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__1, static_cast<bool ZSerializableBase::*>(&ZHM3LevelControlM01::m_bAllTargetsDead) };
ZDataProperty<REFTAB32> cProperties::NamespaceItem_1854 = { { &NamespaceItem_1855.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__4, static_cast<REFTAB32 ZSerializableBase::*>(&ZHM3LevelControlM01::m_BeginningItems) };
ZDataProperty<REFTAB32> cProperties::NamespaceItem_1855 = { { &NamespaceItem_1856.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__4, static_cast<REFTAB32 ZSerializableBase::*>(&ZHM3LevelControlM01::m_rtClothlist) };
ZDataProperty<ZSDOwner> cProperties::NamespaceItem_1856 = { { &NamespaceItem_1857.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__19, static_cast<ZSDOwner ZSerializableBase::*>(&ZHM3LevelControlM01::m_Music) };
ZDataProperty<ZGEOMREF> cProperties::NamespaceItem_1857 = { { &NamespaceItem_1858.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__5, static_cast<REF ZSerializableBase::*>(&ZHM3LevelControlM01::m_rSecurityDevice) };
ZDataProperty<REFTAB32> cProperties::NamespaceItem_1858 = { { &NamespaceItem_1859.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__4, static_cast<REFTAB32 ZSerializableBase::*>(&ZHM3LevelControlM01::m_rtSuitcaseBoxes) };
ZDataProperty<ZGEOMREF> cProperties::NamespaceItem_1859 = { { &NamespaceItem_1860.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__5, static_cast<REF ZSerializableBase::*>(&ZHM3LevelControlM01::m_rGuardHouseGuard) };
ZDataProperty<ZGEOMREF> cProperties::NamespaceItem_1860 = { { 0, 0, FILTER_LevelFile }, &VirtualTable_DP__5, static_cast<REF ZSerializableBase::*>(&ZHM3LevelControlM01::m_rWaterSplashParticleSystem) };

ZPropertyInfo ZMatPosAnim::Info = { &cProperties::NamespaceItem_1864.m_Node, &ZEventBase::Info, 0 };
ZEnumEntry cProperties::NamespaceItem_1863_eNeutral__ = { 0, ZMatPosAnim::eNeutral__, "eNeutral__" };
ZEnumEntry cProperties::NamespaceItem_1863_eRandom__ = { &NamespaceItem_1863_eNeutral__, ZMatPosAnim::eRandom__, "eRandom__" };
ZEnumEntry cProperties::NamespaceItem_1863_eSiblingSharedRandom__ = { &NamespaceItem_1863_eRandom__, ZMatPosAnim::eSiblingSharedRandom__, "eSiblingSharedRandom__" };
ZEnumInfo cProperties::NamespaceItem_1863 = { &NamespaceItem_1863_eSiblingSharedRandom__, "EPhase", 4 };
ZDataProperty<ZMsg> cProperties::NamespaceItem_1864 = { { &NamespaceItem_1865.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__15, static_cast<ZMSG ZSerializableBase::*>(&ZMatPosAnim::m_msgActivate) };
ZDataProperty<float[3]> cProperties::NamespaceItem_1865 = { { &NamespaceItem_1866.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__12, static_cast<float (ZSerializableBase::*)[3]>(&ZMatPosAnim::m_vOffset) };
ZDataProperty<float[3]> cProperties::NamespaceItem_1866 = { { &NamespaceItem_1867.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__12, static_cast<float (ZSerializableBase::*)[3]>(&ZMatPosAnim::m_vRelativeOffset) };
ZDataProperty<float[9]> cProperties::NamespaceItem_1867 = { { &NamespaceItem_1868.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__30, static_cast<float (ZSerializableBase::*)[9]>(&ZMatPosAnim::m_mOffset) };
ZDataProperty<bool> cProperties::NamespaceItem_1868 = { { &NamespaceItem_1869.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__1, static_cast<bool ZSerializableBase::*>(&ZMatPosAnim::m_bDelete) };
ZDataProperty<bool> cProperties::NamespaceItem_1869 = { { &NamespaceItem_1870.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__1, static_cast<bool ZSerializableBase::*>(&ZMatPosAnim::m_bDeactivate) };
ZDataProperty<bool> cProperties::NamespaceItem_1870 = { { &NamespaceItem_1871.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__1, static_cast<bool ZSerializableBase::*>(&ZMatPosAnim::m_bDeleteEmptyParent) };
ZDataProperty<bool> cProperties::NamespaceItem_1871 = { { &NamespaceItem_1872.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__1, static_cast<bool ZSerializableBase::*>(&ZMatPosAnim::m_bRunOffScreen) };
ZDataProperty<bool> cProperties::NamespaceItem_1872 = { { &NamespaceItem_1873.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__1, static_cast<bool ZSerializableBase::*>(&ZMatPosAnim::m_bRotFix) };
ZDataProperty<bool> cProperties::NamespaceItem_1873 = { { &NamespaceItem_1874.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__1, static_cast<bool ZSerializableBase::*>(&ZMatPosAnim::m_bLoop) };
ZDataProperty<bool> cProperties::NamespaceItem_1874 = { { &NamespaceItem_1875.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__1, static_cast<bool ZSerializableBase::*>(&ZMatPosAnim::m_bGetMatPos) };
ZDataProperty<bool> cProperties::NamespaceItem_1875 = { { &NamespaceItem_1876.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__1, static_cast<bool ZSerializableBase::*>(&ZMatPosAnim::m_bRelative) };
ZDataProperty<bool> cProperties::NamespaceItem_1876 = { { &NamespaceItem_1877.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__1, static_cast<bool ZSerializableBase::*>(&ZMatPosAnim::m_bAutoStart) };
ZDataProperty<bool> cProperties::NamespaceItem_1877 = { { &NamespaceItem_1878.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__1, static_cast<bool ZSerializableBase::*>(&ZMatPosAnim::m_bActive) };
ZDataProperty<float[9]> cProperties::NamespaceItem_1878 = { { &NamespaceItem_1879.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__30, static_cast<float (ZSerializableBase::*)[9]>(&ZMatPosAnim::m_mRotMat) };
ZDataProperty<TIMETYPE> cProperties::NamespaceItem_1879 = { { &NamespaceItem_1880.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__17, static_cast<TIMETYPE ZSerializableBase::*>(&ZMatPosAnim::m_fStopTime) };
ZDataProperty<float> cProperties::NamespaceItem_1880 = { { &NamespaceItem_1881.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__11, static_cast<float ZSerializableBase::*>(&ZMatPosAnim::m_fElapsedTime) };
ZDataProperty<float> cProperties::NamespaceItem_1881 = { { &NamespaceItem_1882.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__11, static_cast<float ZSerializableBase::*>(&ZMatPosAnim::m_fMaxKeyDistOnCam) };
ZDataProperty<float> cProperties::NamespaceItem_1882 = { { &NamespaceItem_1883.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__69, static_cast<float ZSerializableBase::*>(&ZMatPosAnim::m_fFPS) };
ZDataProperty<int> cProperties::NamespaceItem_1883 = { { &NamespaceItem_1884.m_Node, 0, FILTER_LevelFile | FILTER_SavedGame }, &VirtualTable_DP__7, static_cast<int ZSerializableBase::*>(&ZMatPosAnim::m_lFrameStart) };
ZDataProperty<int> cProperties::NamespaceItem_1884 = { { &NamespaceItem_1885.m_Node, 0, FILTER_LevelFile | FILTER_SavedGame }, &VirtualTable_DP__7, static_cast<int ZSerializableBase::*>(&ZMatPosAnim::m_lFrameEnd) };
ZEnumProperty cProperties::NamespaceItem_1885 = { { 0, 0, FILTER_LevelFile }, &VirtualTable_EP, reinterpret_cast<EnumValue ZSerializableBase::*>(&ZMatPosAnim::m_Phase), &NamespaceItem_1863 };

ZPropertyInfo ZInterestPoint::Info = { &cProperties::NamespaceItem_1890.m_Node, &ZEventBase::Info, 0 };
ZEnumEntry cProperties::NamespaceItem_1887_FOOD = { 0, FOOD, "FOOD" };
ZEnumEntry cProperties::NamespaceItem_1887_DRINK = { &NamespaceItem_1887_FOOD, DRINK, "DRINK" };
ZEnumEntry cProperties::NamespaceItem_1887_TOILET = { &NamespaceItem_1887_DRINK, TOILET, "TOILET" };
ZEnumEntry cProperties::NamespaceItem_1887_INTERESTING = { &NamespaceItem_1887_TOILET, INTERESTING, "INTERESTING" };
ZEnumInfo cProperties::NamespaceItem_1887 = { &NamespaceItem_1887_INTERESTING, "eInterestType", 4 };
ZEnumEntry cProperties::NamespaceItem_1888_IL_Neutral = { 0, ZInterestPoint::IL_Neutral, "IL_Neutral" };
ZEnumEntry cProperties::NamespaceItem_1888_IL_Interesting = { &NamespaceItem_1888_IL_Neutral, ZInterestPoint::IL_Interesting, "IL_Interesting" };
ZEnumEntry cProperties::NamespaceItem_1888_IL_Strange = { &NamespaceItem_1888_IL_Interesting, ZInterestPoint::IL_Strange, "IL_Strange" };
ZEnumEntry cProperties::NamespaceItem_1888_IL_Suspicious = { &NamespaceItem_1888_IL_Strange, ZInterestPoint::IL_Suspicious, "IL_Suspicious" };
ZEnumInfo cProperties::NamespaceItem_1888 = { &NamespaceItem_1888_IL_Suspicious, "eInterestLevel", 4 };
ZEnumEntry cProperties::NamespaceItem_1889_False = { 0, False, "False" };
ZEnumEntry cProperties::NamespaceItem_1889_True = { &NamespaceItem_1889_False, True, "True" };
ZEnumInfo cProperties::NamespaceItem_1889 = { &NamespaceItem_1889_True, "eStartActivated", 4 };
ZDataProperty<float> cProperties::NamespaceItem_1890 = { { &NamespaceItem_1891.m_Node, 0, FILTER_LevelFile | FILTER_SavedGame }, &VirtualTable_DP__11, static_cast<float ZSerializableBase::*>(&ZInterestPoint::m_fRadius) };
ZDataProperty<float> cProperties::NamespaceItem_1891 = { { &NamespaceItem_1892.m_Node, 0, FILTER_LevelFile | FILTER_SavedGame }, &VirtualTable_DP__11, static_cast<float ZSerializableBase::*>(&ZInterestPoint::m_fTriggerProbability) };
ZEnumProperty cProperties::NamespaceItem_1892 = { { &NamespaceItem_1893.m_Node, 0, FILTER_LevelFile }, &VirtualTable_EP, reinterpret_cast<EnumValue ZSerializableBase::*>(&ZInterestPoint::m_eInterestlevel), &NamespaceItem_1888 };
ZEnumProperty cProperties::NamespaceItem_1893 = { { &NamespaceItem_1894.m_Node, 0, FILTER_LevelFile }, &VirtualTable_EP, reinterpret_cast<EnumValue ZSerializableBase::*>(&ZInterestPoint::m_iType), &NamespaceItem_1887 };
ZDataProperty<unsigned int> cProperties::NamespaceItem_1894 = { { &NamespaceItem_1895.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__6, static_cast<unsigned int ZSerializableBase::*>(&ZInterestPoint::m_iEveryNthFrame) };
ZEnumProperty cProperties::NamespaceItem_1895 = { { 0, 0, FILTER_LevelFile }, &VirtualTable_EP, reinterpret_cast<EnumValue ZSerializableBase::*>(&ZInterestPoint::m_bRunning), &NamespaceItem_1889 };

ZPropertyInfo ZHM3LevelControlM00::Info = { &cProperties::NamespaceItem_1897.m_Node, &ZHM3LevelControl::Info, 0 };
ZDataProperty<bool> cProperties::NamespaceItem_1897 = { { &NamespaceItem_1898.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__1, static_cast<bool ZSerializableBase::*>(&ZHM3LevelControlM00::m_bSwingKingDead) };
ZDataProperty<REFTAB> cProperties::NamespaceItem_1898 = { { &NamespaceItem_1899.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__3, static_cast<REFTAB ZSerializableBase::*>(&ZHM3LevelControlM00::m_lBurn) };
ZDataProperty<REFTAB> cProperties::NamespaceItem_1899 = { { &NamespaceItem_1900.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__3, static_cast<REFTAB ZSerializableBase::*>(&ZHM3LevelControlM00::m_lBurnFireEmitters) };
ZDataProperty<REFTAB> cProperties::NamespaceItem_1900 = { { &NamespaceItem_1901.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__3, static_cast<REFTAB ZSerializableBase::*>(&ZHM3LevelControlM00::m_lBurnSmokeEmitters) };
ZDataProperty<ZGEOMREF> cProperties::NamespaceItem_1901 = { { &NamespaceItem_1902.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__5, static_cast<REF ZSerializableBase::*>(&ZHM3LevelControlM00::m_rGasolineEmitter) };
ZDataProperty<ZGEOMREF> cProperties::NamespaceItem_1902 = { { &NamespaceItem_1903.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__5, static_cast<REF ZSerializableBase::*>(&ZHM3LevelControlM00::m_rGasolineCan) };
ZDataProperty<bool> cProperties::NamespaceItem_1903 = { { &NamespaceItem_1904.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__1, static_cast<bool ZSerializableBase::*>(&ZHM3LevelControlM00::m_bBurnLawyer) };
ZDataProperty<bool> cProperties::NamespaceItem_1904 = { { &NamespaceItem_1905.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__1, static_cast<bool ZSerializableBase::*>(&ZHM3LevelControlM00::m_bWaitForForcedBriefingClosed) };
ZDataProperty<float> cProperties::NamespaceItem_1905 = { { &NamespaceItem_1906.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__11, static_cast<float ZSerializableBase::*>(&ZHM3LevelControlM00::m_fTimeEmitBurnLawyer) };
ZDataProperty<float> cProperties::NamespaceItem_1906 = { { &NamespaceItem_1907.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__11, static_cast<float ZSerializableBase::*>(&ZHM3LevelControlM00::m_fTimeBurnLawyer) };
ZDataProperty<float> cProperties::NamespaceItem_1907 = { { &NamespaceItem_1908.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__11, static_cast<float ZSerializableBase::*>(&ZHM3LevelControlM00::m_fNewEmitTime) };
ZDataProperty<float> cProperties::NamespaceItem_1908 = { { &NamespaceItem_1909.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__11, static_cast<float ZSerializableBase::*>(&ZHM3LevelControlM00::m_fTimeSmokeLawyer) };
ZDataProperty<ZGEOMREF> cProperties::NamespaceItem_1909 = { { &NamespaceItem_1910.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__5, static_cast<REF ZSerializableBase::*>(&ZHM3LevelControlM00::m_rLawyer) };
ZDataProperty<ZGEOMREF> cProperties::NamespaceItem_1910 = { { &NamespaceItem_1911.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__5, static_cast<REF ZSerializableBase::*>(&ZHM3LevelControlM00::m_rLawyerBurnedModel) };
ZDataProperty<ZGEOMREF> cProperties::NamespaceItem_1911 = { { &NamespaceItem_1912.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__5, static_cast<REF ZSerializableBase::*>(&ZHM3LevelControlM00::m_rActionEscape) };
ZDataProperty<ZGEOMREF> cProperties::NamespaceItem_1912 = { { &NamespaceItem_1913.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__5, static_cast<REF ZSerializableBase::*>(&ZHM3LevelControlM00::m_rElephant) };
ZDataProperty<ZGEOMREF> cProperties::NamespaceItem_1913 = { { &NamespaceItem_1914.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__5, static_cast<REF ZSerializableBase::*>(&ZHM3LevelControlM00::m_rElephantBurned) };
ZDataProperty<REFTAB32> cProperties::NamespaceItem_1914 = { { &NamespaceItem_1915.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__4, static_cast<REFTAB32 ZSerializableBase::*>(&ZHM3LevelControlM00::m_BeginningItems) };
ZDataProperty<ZSDOwner> cProperties::NamespaceItem_1915 = { { &NamespaceItem_1916.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__19, static_cast<ZSDOwner ZSerializableBase::*>(&ZHM3LevelControlM00::m_Music) };
ZDataProperty<REFTAB32> cProperties::NamespaceItem_1916 = { { &NamespaceItem_1917.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__4, static_cast<REFTAB32 ZSerializableBase::*>(&ZHM3LevelControlM00::m_rtClothlist) };
ZDataProperty<ZGEOMREF> cProperties::NamespaceItem_1917 = { { &NamespaceItem_1918.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__5, static_cast<REF ZSerializableBase::*>(&ZHM3LevelControlM00::m_rSecurityDevice) };
ZDataProperty<REFTAB32> cProperties::NamespaceItem_1918 = { { &NamespaceItem_1919.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__4, static_cast<REFTAB32 ZSerializableBase::*>(&ZHM3LevelControlM00::m_rtSuitcaseBoxes) };
ZDataProperty<ZGEOMREF> cProperties::NamespaceItem_1919 = { { &NamespaceItem_1920.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__5, static_cast<REF ZSerializableBase::*>(&ZHM3LevelControlM00::m_rWaterSplashParticleSystem) };
ZDataProperty<ZGEOMREF> cProperties::NamespaceItem_1920 = { { &NamespaceItem_1921.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__5, static_cast<REF ZSerializableBase::*>(&ZHM3LevelControlM00::m_rChemist) };
ZDataProperty<ZGEOMREF> cProperties::NamespaceItem_1921 = { { &NamespaceItem_1922.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__5, static_cast<REF ZSerializableBase::*>(&ZHM3LevelControlM00::m_rFactoryRoom) };
ZDataProperty<ZGEOMREF> cProperties::NamespaceItem_1922 = { { &NamespaceItem_1923.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__5, static_cast<REF ZSerializableBase::*>(&ZHM3LevelControlM00::m_rCrateBakingSoda) };
ZDataProperty<ZGEOMREF> cProperties::NamespaceItem_1923 = { { &NamespaceItem_1924.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__5, static_cast<REF ZSerializableBase::*>(&ZHM3LevelControlM00::m_rTestingRoomDoor1) };
ZDataProperty<ZGEOMREF> cProperties::NamespaceItem_1924 = { { &NamespaceItem_1925.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__5, static_cast<REF ZSerializableBase::*>(&ZHM3LevelControlM00::m_rTestingRoomDoor2) };
ZDataProperty<ZGEOMREF> cProperties::NamespaceItem_1925 = { { 0, 0, FILTER_LevelFile }, &VirtualTable_DP__5, static_cast<REF ZSerializableBase::*>(&ZHM3LevelControlM00::m_rHMPositionAfterGateCut) };

ZPropertyInfo ZEditControl::Info = { 0, &ZCONTROL::Info, 0 };

ZPropertyInfo ZVCR::Info = { &cProperties::NamespaceItem_1937.m_Node, &ZEventBase::Info, 0 };
ZDataProperty<ZAction *> cProperties::NamespaceItem_1937 = { { 0, 0, FILTER_SavedGame }, &VirtualTable_DP__40, static_cast<ZAction *ZSerializableBase::*>(&ZVCR::m_pAction) };
ZEnumEntry cProperties::NamespaceItem_1955_SCENE = { 0, SCENE, "SCENE" };
ZEnumEntry cProperties::NamespaceItem_1955_SCENEEFFECT = { &NamespaceItem_1955_SCENE, SCENEEFFECT, "SCENEEFFECT" };
ZEnumEntry cProperties::NamespaceItem_1955_CAMERA = { &NamespaceItem_1955_SCENEEFFECT, CAMERA, "CAMERA" };
ZEnumEntry cProperties::NamespaceItem_1955_CAMERAEFFECT = { &NamespaceItem_1955_CAMERA, CAMERAEFFECT, "CAMERAEFFECT" };
ZEnumInfo cProperties::NamespaceItem_1955 = { &NamespaceItem_1955_CAMERAEFFECT, "ZPostFilterPriority", 4 };

ZPropertyInfo ZPostFilterEvent::Info = { &cProperties::NamespaceItem_1958.m_Node, &ZEventBase::Info, 0 };
ZVirtualProperty<unsigned int> cProperties::NamespaceItem_1958 = {
    { 0, 0, FILTER_LevelFile }, &VirtualTable_VP__6,
    static_cast<void (ZSerializableBase::*)(unsigned int &)>(&ZPostFilterEvent::GetiPrim),
    static_cast<void (ZSerializableBase::*)(const unsigned int &)>(&ZPostFilterEvent::SetiPrim)
};

ZPropertyInfo ZPostFilterSetEvent::Info = { &cProperties::NamespaceItem_1961.m_Node, &ZEventBase::Info, 0 };
ZDataProperty<ZGEOMREF> cProperties::NamespaceItem_1961 = { { &NamespaceItem_1962.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__5, static_cast<REF ZSerializableBase::*>(&ZPostFilterSetEvent::m_rPostFilter) };
ZVirtualEnumProperty<ZPostFilterPriority> cProperties::NamespaceItem_1962 = {
    { &NamespaceItem_1963.m_Node, 0, FILTER_LevelFile }, &VirtualTable_VP__137,
    static_cast<void (ZSerializableBase::*)(ZPostFilterPriority &)>(&ZPostFilterSetEvent::GetPriority),
    static_cast<void (ZSerializableBase::*)(const ZPostFilterPriority &)>(static_cast<void (ZPostFilterSetEvent::*)(const ZPostFilterPriority &)>(&ZPostFilterSetEvent::SetPriority)),
    &NamespaceItem_1955
};
ZVirtualProperty<float> cProperties::NamespaceItem_1963 = {
    { &NamespaceItem_1964.m_Node, 0, FILTER_LevelFile }, &VirtualTable_VP__11,
    static_cast<void (ZSerializableBase::*)(float &)>(&ZPostFilterSetEvent::GetfBlend),
    static_cast<void (ZSerializableBase::*)(const float &)>(&ZPostFilterSetEvent::SetfBlend)
};
ZVirtualProperty<float> cProperties::NamespaceItem_1964 = {
    { &NamespaceItem_1965.m_Node, 0, FILTER_LevelFile }, &VirtualTable_VP__11,
    static_cast<void (ZSerializableBase::*)(float &)>(&ZPostFilterSetEvent::GetfPriorityBlend),
    static_cast<void (ZSerializableBase::*)(const float &)>(&ZPostFilterSetEvent::SetfPriorityBlend)
};
ZVirtualProperty<int> cProperties::NamespaceItem_1965 = {
    { 0, 0, FILTER_LevelFile }, &VirtualTable_VP__14,
    static_cast<void (ZSerializableBase::*)(int &)>(&ZPostFilterSetEvent::GetiPrim),
    static_cast<void (ZSerializableBase::*)(const int &)>(&ZPostFilterSetEvent::SetiPrim)
};

ZPropertyInfo ZPostFilterBoxEvent::Info = { &cProperties::NamespaceItem_1978.m_Node, &ZEventBase::Info, 0 };
ZEnumEntry cProperties::NamespaceItem_1977_SCENE = { 0, ZPostFilterBoxEvent::SCENE, "SCENE" };
ZEnumEntry cProperties::NamespaceItem_1977_SCENEEFFECT = { &NamespaceItem_1977_SCENE, ZPostFilterBoxEvent::SCENEEFFECT, "SCENEEFFECT" };
ZEnumEntry cProperties::NamespaceItem_1977_CAMERA = { &NamespaceItem_1977_SCENEEFFECT, ZPostFilterBoxEvent::CAMERA, "CAMERA" };
ZEnumEntry cProperties::NamespaceItem_1977_CAMERAEFFECT = { &NamespaceItem_1977_CAMERA, ZPostFilterBoxEvent::CAMERAEFFECT, "CAMERAEFFECT" };
ZEnumInfo cProperties::NamespaceItem_1977 = { &NamespaceItem_1977_CAMERAEFFECT, "EPriority", 4 };
ZDataProperty<ZGEOMREF> cProperties::NamespaceItem_1978 = { { &NamespaceItem_1979.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__5, static_cast<REF ZSerializableBase::*>(&ZPostFilterBoxEvent::m_rPostFilter) };
ZDataProperty<ZGEOMREF> cProperties::NamespaceItem_1979 = { { &NamespaceItem_1980.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__5, static_cast<REF ZSerializableBase::*>(&ZPostFilterBoxEvent::m_rReferenceObject) };
ZDataProperty<float[3]> cProperties::NamespaceItem_1980 = { { &NamespaceItem_1981.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__12, static_cast<float (ZSerializableBase::*)[3]>(&ZPostFilterBoxEvent::m_vOuterSize) };
ZDataProperty<ZRTString> cProperties::NamespaceItem_1981 = { { &NamespaceItem_1982.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__16, static_cast<ZRTString ZSerializableBase::*>(&ZPostFilterBoxEvent::m_rPostfilterName) };
ZEnumProperty cProperties::NamespaceItem_1982 = { { &NamespaceItem_1983.m_Node, 0, FILTER_LevelFile }, &VirtualTable_EP, reinterpret_cast<EnumValue ZSerializableBase::*>(&ZPostFilterBoxEvent::m_ePriority), &NamespaceItem_1977 };
ZDataProperty<bool> cProperties::NamespaceItem_1983 = { { &NamespaceItem_1984.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__1, static_cast<bool ZSerializableBase::*>(&ZPostFilterBoxEvent::m_bBuf1Enabled) };
ZDataProperty<bool> cProperties::NamespaceItem_1984 = { { &NamespaceItem_1985.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__1, static_cast<bool ZSerializableBase::*>(&ZPostFilterBoxEvent::m_bBuf2Enabled) };
ZDataProperty<bool> cProperties::NamespaceItem_1985 = { { &NamespaceItem_1986.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__1, static_cast<bool ZSerializableBase::*>(&ZPostFilterBoxEvent::m_bZEnabled) };
ZDataProperty<bool> cProperties::NamespaceItem_1986 = { { &NamespaceItem_1987.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__1, static_cast<bool ZSerializableBase::*>(&ZPostFilterBoxEvent::m_bLastEnabled) };
ZDataProperty<bool> cProperties::NamespaceItem_1987 = { { &NamespaceItem_1988.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__1, static_cast<bool ZSerializableBase::*>(&ZPostFilterBoxEvent::m_bFinishEnabled) };
ZDataProperty<bool> cProperties::NamespaceItem_1988 = { { &NamespaceItem_1989.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__1, static_cast<bool ZSerializableBase::*>(&ZPostFilterBoxEvent::m_bOffsetEnabled) };
ZDataProperty<bool> cProperties::NamespaceItem_1989 = { { &NamespaceItem_1990.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__1, static_cast<bool ZSerializableBase::*>(&ZPostFilterBoxEvent::m_bNoiseEnabled) };
ZDataProperty<bool> cProperties::NamespaceItem_1990 = { { &NamespaceItem_1991.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__1, static_cast<bool ZSerializableBase::*>(&ZPostFilterBoxEvent::m_bBloomEnabled) };
ZDataProperty<int> cProperties::NamespaceItem_1991 = { { 0, 0, FILTER_LevelFile }, &VirtualTable_DP__7, static_cast<int ZSerializableBase::*>(&ZPostFilterBoxEvent::m_lDefaultPalette) };

ZPropertyInfo ZPostFilterAnimEvent::Info = { &cProperties::NamespaceItem_2004.m_Node, &ZEventBase::Info, 0 };
ZEnumEntry cProperties::NamespaceItem_2002_SCENE = { 0, ZPostFilterAnimEvent::SCENE, "SCENE" };
ZEnumEntry cProperties::NamespaceItem_2002_SCENEEFFECT = { &NamespaceItem_2002_SCENE, ZPostFilterAnimEvent::SCENEEFFECT, "SCENEEFFECT" };
ZEnumEntry cProperties::NamespaceItem_2002_CAMERA = { &NamespaceItem_2002_SCENEEFFECT, ZPostFilterAnimEvent::CAMERA, "CAMERA" };
ZEnumEntry cProperties::NamespaceItem_2002_CAMERAEFFECT = { &NamespaceItem_2002_CAMERA, ZPostFilterAnimEvent::CAMERAEFFECT, "CAMERAEFFECT" };
ZEnumInfo cProperties::NamespaceItem_2002 = { &NamespaceItem_2002_CAMERAEFFECT, "EPriority", 4 };
ZDataProperty<ZGEOMREF> cProperties::NamespaceItem_2004 = { { &NamespaceItem_2005.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__5, static_cast<REF ZSerializableBase::*>(&ZPostFilterAnimEvent::m_rPostFilter) };
ZDataProperty<ZRTString> cProperties::NamespaceItem_2005 = { { &NamespaceItem_2006.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__16, static_cast<ZRTString ZSerializableBase::*>(&ZPostFilterAnimEvent::m_szPostFilters) };
ZEnumProperty cProperties::NamespaceItem_2006 = { { &NamespaceItem_2007.m_Node, 0, FILTER_LevelFile }, &VirtualTable_EP, reinterpret_cast<EnumValue ZSerializableBase::*>(&ZPostFilterAnimEvent::m_ePriorityEd), &NamespaceItem_2002 };
ZDataProperty<bool> cProperties::NamespaceItem_2007 = { { &NamespaceItem_2008.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__1, static_cast<bool ZSerializableBase::*>(&ZPostFilterAnimEvent::m_bAutoStart) };
ZDataProperty<bool> cProperties::NamespaceItem_2008 = { { &NamespaceItem_2009.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__1, static_cast<bool ZSerializableBase::*>(&ZPostFilterAnimEvent::m_bLoop) };
ZDataProperty<bool> cProperties::NamespaceItem_2009 = { { &NamespaceItem_2010.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__1, static_cast<bool ZSerializableBase::*>(&ZPostFilterAnimEvent::m_bDelete) };
ZDataProperty<float> cProperties::NamespaceItem_2010 = { { &NamespaceItem_2011.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__11, static_cast<float ZSerializableBase::*>(&ZPostFilterAnimEvent::m_fFPS) };
ZDataProperty<ZMsg> cProperties::NamespaceItem_2011 = { { &NamespaceItem_2012.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__15, static_cast<ZMSG ZSerializableBase::*>(&ZPostFilterAnimEvent::m_msgActivate) };
ZDataProperty<int> cProperties::NamespaceItem_2012 = { { &NamespaceItem_2019.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__7, static_cast<int ZSerializableBase::*>(&ZPostFilterAnimEvent::m_lFilterFrames) };

ZPropertyInfo ZPostFilterAnimEvent::FrameInfo::Info = { &cProperties::NamespaceItem_2014.m_Node, 0, 0 };
ZDataProperty<TIMETYPE> cProperties::NamespaceItem_2014 = { { &NamespaceItem_2015.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__17, static_cast<TIMETYPE ZSerializableBase::*>(&ZPostFilterAnimEvent::FrameInfo::m_tStartFrame) };
ZDataProperty<unsigned short> cProperties::NamespaceItem_2015 = { { &NamespaceItem_2016.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__140, static_cast<unsigned short ZSerializableBase::*>(&ZPostFilterAnimEvent::FrameInfo::m_iFrame) };
ZDataProperty<unsigned short> cProperties::NamespaceItem_2016 = { { &NamespaceItem_2017.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__140, static_cast<unsigned short ZSerializableBase::*>(&ZPostFilterAnimEvent::FrameInfo::m_iLastFrame) };
ZDataProperty<float> cProperties::NamespaceItem_2017 = { { &NamespaceItem_2018.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__11, static_cast<float ZSerializableBase::*>(&ZPostFilterAnimEvent::FrameInfo::m_fCurFrame) };
ZDataProperty<bool> cProperties::NamespaceItem_2018 = { { 0, 0, FILTER_LevelFile }, &VirtualTable_DP__1, static_cast<bool ZSerializableBase::*>(&ZPostFilterAnimEvent::FrameInfo::m_bLooped) };
ZDataProperty<ZPostFilterAnimEvent::FrameInfo> cProperties::NamespaceItem_2019 = { { &NamespaceItem_2020.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__141, static_cast<ZPostFilterAnimEvent::FrameInfo ZSerializableBase::*>(&ZPostFilterAnimEvent::m_Buf1) };
ZDataProperty<ZPostFilterAnimEvent::FrameInfo> cProperties::NamespaceItem_2020 = { { &NamespaceItem_2021.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__141, static_cast<ZPostFilterAnimEvent::FrameInfo ZSerializableBase::*>(&ZPostFilterAnimEvent::m_Buf2) };
ZDataProperty<ZPostFilterAnimEvent::FrameInfo> cProperties::NamespaceItem_2021 = { { &NamespaceItem_2022.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__141, static_cast<ZPostFilterAnimEvent::FrameInfo ZSerializableBase::*>(&ZPostFilterAnimEvent::m_Last) };
ZDataProperty<ZPostFilterAnimEvent::FrameInfo> cProperties::NamespaceItem_2022 = { { &NamespaceItem_2023.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__141, static_cast<ZPostFilterAnimEvent::FrameInfo ZSerializableBase::*>(&ZPostFilterAnimEvent::m_Finish) };
ZDataProperty<ZPostFilterAnimEvent::FrameInfo> cProperties::NamespaceItem_2023 = { { &NamespaceItem_2024.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__141, static_cast<ZPostFilterAnimEvent::FrameInfo ZSerializableBase::*>(&ZPostFilterAnimEvent::m_Depth) };
ZDataProperty<ZPostFilterAnimEvent::FrameInfo> cProperties::NamespaceItem_2024 = { { &NamespaceItem_2025.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__141, static_cast<ZPostFilterAnimEvent::FrameInfo ZSerializableBase::*>(&ZPostFilterAnimEvent::m_ColorOffsets) };
ZDataProperty<ZPostFilterAnimEvent::FrameInfo> cProperties::NamespaceItem_2025 = { { &NamespaceItem_2026.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__141, static_cast<ZPostFilterAnimEvent::FrameInfo ZSerializableBase::*>(&ZPostFilterAnimEvent::m_Noise) };
ZDataProperty<ZPostFilterAnimEvent::FrameInfo> cProperties::NamespaceItem_2026 = { { 0, 0, FILTER_SavedGame }, &VirtualTable_DP__141, static_cast<ZPostFilterAnimEvent::FrameInfo ZSerializableBase::*>(&ZPostFilterAnimEvent::m_Bloom) };

ZPropertyInfo ZPostFilterCollectionEvent::Info = { &cProperties::NamespaceItem_2028.m_Node, &ZEventBase::Info, 0 };
ZDataProperty<ZGEOMREF> cProperties::NamespaceItem_2028 = { { &NamespaceItem_2029.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__5, static_cast<REF ZSerializableBase::*>(&ZPostFilterCollectionEvent::m_rPostFilter) };
ZDataProperty<ZRTString> cProperties::NamespaceItem_2029 = { { &NamespaceItem_2030.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__16, static_cast<ZRTString ZSerializableBase::*>(&ZPostFilterCollectionEvent::m_szPostFilters) };
ZDataProperty<int> cProperties::NamespaceItem_2030 = { { 0, 0, FILTER_LevelFile }, &VirtualTable_DP__7, static_cast<int ZSerializableBase::*>(&ZPostFilterCollectionEvent::m_PrimIndex) };

ZPropertyInfo ZCutSequencePostFilterCollectionEvent::Info = { &cProperties::NamespaceItem_2032.m_Node, &ZEventBase::Info, 0 };
ZDataProperty<int> cProperties::NamespaceItem_2032 = { { 0, 0, FILTER_LevelFile }, &VirtualTable_DP__7, static_cast<int ZSerializableBase::*>(&ZCutSequencePostFilterCollectionEvent::m_PrimIndex) };

ZPropertyInfo ZNewsPaperMissingController::Info = { &cProperties::NamespaceItem_2035.m_Node, &ZEventBase::Info, 0 };
ZDataProperty<ZGEOMREF> cProperties::NamespaceItem_2035 = { { 0, 0, FILTER_LevelFile }, &VirtualTable_DP__5, static_cast<REF ZSerializableBase::*>(&ZNewsPaperMissingController::m_rCustomFrame) };

ZPropertyInfo ZFONT::Info = { 0, &ZWINOBJ::Info, 0 };
ZEnumEntry cProperties::NamespaceItem_2042_eZoneUNDEFINED = { 0, eZoneUNDEFINED, "eZoneUNDEFINED" };
ZEnumEntry cProperties::NamespaceItem_2042_eZone1 = { &NamespaceItem_2042_eZoneUNDEFINED, eZone1, "eZone1" };
ZEnumEntry cProperties::NamespaceItem_2042_eZone2 = { &NamespaceItem_2042_eZone1, eZone2, "eZone2" };
ZEnumEntry cProperties::NamespaceItem_2042_eZone2A = { &NamespaceItem_2042_eZone2, eZone2A, "eZone2A" };
ZEnumEntry cProperties::NamespaceItem_2042_eZone2B = { &NamespaceItem_2042_eZone2A, eZone2B, "eZone2B" };
ZEnumEntry cProperties::NamespaceItem_2042_eZone3 = { &NamespaceItem_2042_eZone2B, eZone3, "eZone3" };
ZEnumEntry cProperties::NamespaceItem_2042_eZone3A = { &NamespaceItem_2042_eZone3, eZone3A, "eZone3A" };
ZEnumEntry cProperties::NamespaceItem_2042_eZone3B = { &NamespaceItem_2042_eZone3A, eZone3B, "eZone3B" };
ZEnumEntry cProperties::NamespaceItem_2042_eZoneMegaForbidden = { &NamespaceItem_2042_eZone3B, eZoneMegaForbidden, "eZoneMegaForbidden" };
ZEnumInfo cProperties::NamespaceItem_2042 = { &NamespaceItem_2042_eZoneMegaForbidden, "ESecurityZone", 4 };
ZEnumEntry cProperties::NamespaceItem_2043_eZoneUNDEFINED_PATCH = { 0, eZoneUNDEFINED_PATCH, "eZoneUNDEFINED_PATCH" };
ZEnumEntry cProperties::NamespaceItem_2043_eZone1_PATCH = { &NamespaceItem_2043_eZoneUNDEFINED_PATCH, eZone1_PATCH, "eZone1_PATCH" };
ZEnumEntry cProperties::NamespaceItem_2043_eZone2_PATCH = { &NamespaceItem_2043_eZone1_PATCH, eZone2_PATCH, "eZone2_PATCH" };
ZEnumEntry cProperties::NamespaceItem_2043_eZone2A_PATCH = { &NamespaceItem_2043_eZone2_PATCH, eZone2A_PATCH, "eZone2A_PATCH" };
ZEnumEntry cProperties::NamespaceItem_2043_eZone2B_PATCH = { &NamespaceItem_2043_eZone2A_PATCH, eZone2B_PATCH, "eZone2B_PATCH" };
ZEnumEntry cProperties::NamespaceItem_2043_eZone3_PATCH = { &NamespaceItem_2043_eZone2B_PATCH, eZone3_PATCH, "eZone3_PATCH" };
ZEnumEntry cProperties::NamespaceItem_2043_eZone3A_PATCH = { &NamespaceItem_2043_eZone3_PATCH, eZone3A_PATCH, "eZone3A_PATCH" };
ZEnumEntry cProperties::NamespaceItem_2043_eZone3B_PATCH = { &NamespaceItem_2043_eZone3A_PATCH, eZone3B_PATCH, "eZone3B_PATCH" };
ZEnumEntry cProperties::NamespaceItem_2043_eZoneMegaForbidden_PATCH = { &NamespaceItem_2043_eZone3B_PATCH, eZoneMegaForbidden_PATCH, "eZoneMegaForbidden_PATCH" };
ZEnumInfo cProperties::NamespaceItem_2043 = { &NamespaceItem_2043_eZoneMegaForbidden_PATCH, "ESecurityZone_PATCH", 4 };

ZPropertyInfo ZSecurityZone::Info = { &cProperties::NamespaceItem_2045.m_Node, &ZEventBase::Info, 0 };
ZDataProperty<bool> cProperties::NamespaceItem_2045 = { { &NamespaceItem_2046.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__1, static_cast<bool ZSerializableBase::*>(&ZSecurityZone::m_bLastCheck) };
ZDataProperty<ZBitfield<ESecurityZone> > cProperties::NamespaceItem_2046 = { { &NamespaceItem_2047.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__9, static_cast<ZBitfield<ESecurityZone> ZSerializableBase::*>(&ZSecurityZone::m_eZone) };
ZDataProperty<bool> cProperties::NamespaceItem_2047 = { { &NamespaceItem_2048.m_Node, 0, FILTER_LevelFile | FILTER_SavedGame }, &VirtualTable_DP__1, static_cast<bool ZSerializableBase::*>(&ZSecurityZone::m_bInvalidLeave) };
ZVirtualEnumProperty<ESecurityZone_PATCH> cProperties::NamespaceItem_2048 = {
    { 0, 0, FILTER_LevelFile }, &VirtualTable_VP__10,
    static_cast<void (ZSerializableBase::*)(ESecurityZone_PATCH &)>(static_cast<void (ZSecurityZone::*)(ESecurityZone_PATCH &)>(&ZSecurityZone::GetZone)),
    static_cast<void (ZSerializableBase::*)(const ESecurityZone_PATCH &)>(&ZSecurityZone::SetZone),
    &NamespaceItem_2043
};

ZPropertyInfo ZPlaceItemToPos::Info = { &cProperties::NamespaceItem_2064.m_Node, &ZEventBase::Info, 0 };
ZDataProperty<REFTAB> cProperties::NamespaceItem_2064 = { { &NamespaceItem_2065.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__3, static_cast<REFTAB ZSerializableBase::*>(&ZPlaceItemToPos::m_TargetGeoms) };
ZDataProperty<ZGEOMREF> cProperties::NamespaceItem_2065 = { { &NamespaceItem_2066.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__5, static_cast<REF ZSerializableBase::*>(&ZPlaceItemToPos::m_rItem) };
ZDataProperty<ZGEOMREF> cProperties::NamespaceItem_2066 = { { &NamespaceItem_2067.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__5, static_cast<REF ZSerializableBase::*>(&ZPlaceItemToPos::m_rItemTemplate) };
ZDataProperty<ZAction *> cProperties::NamespaceItem_2067 = { { &NamespaceItem_2068.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__40, static_cast<ZAction *ZSerializableBase::*>(&ZPlaceItemToPos::m_pAction) };
ZDataProperty<bool> cProperties::NamespaceItem_2068 = { { 0, 0, FILTER_LevelFile }, &VirtualTable_DP__1, static_cast<bool ZSerializableBase::*>(&ZPlaceItemToPos::m_bPickupable) };

ZPropertyInfo ZSoundVolumetricRandom::Info = { &cProperties::NamespaceItem_2070.m_Node, &ZEventBase::Info, 0 };
ZVirtualProperty<float> cProperties::NamespaceItem_2070 = {
    { &NamespaceItem_2071.m_Node, 0, FILTER_LevelFile | FILTER_SavedGame }, &VirtualTable_VP__11,
    static_cast<void (ZSerializableBase::*)(float &)>(&ZSoundVolumetricRandom::GetscaleX),
    static_cast<void (ZSerializableBase::*)(const float &)>(&ZSoundVolumetricRandom::SetscaleX)
};
ZVirtualProperty<float> cProperties::NamespaceItem_2071 = {
    { &NamespaceItem_2072.m_Node, 0, FILTER_LevelFile | FILTER_SavedGame }, &VirtualTable_VP__11,
    static_cast<void (ZSerializableBase::*)(float &)>(&ZSoundVolumetricRandom::GetscaleY),
    static_cast<void (ZSerializableBase::*)(const float &)>(&ZSoundVolumetricRandom::SetscaleY)
};
ZVirtualProperty<float> cProperties::NamespaceItem_2072 = {
    { 0, 0, FILTER_LevelFile | FILTER_SavedGame }, &VirtualTable_VP__11,
    static_cast<void (ZSerializableBase::*)(float &)>(&ZSoundVolumetricRandom::GetscaleZ),
    static_cast<void (ZSerializableBase::*)(const float &)>(&ZSoundVolumetricRandom::SetscaleZ)
};

ZPropertyInfo ZPhysicsBasedAnimated::Info = { &cProperties::NamespaceItem_2079.m_Node, &ZEventBase::Info, 0 };
ZDataProperty<unsigned char> cProperties::NamespaceItem_2079 = { { &NamespaceItem_2080.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__35, static_cast<unsigned char ZSerializableBase::*>(&ZPhysicsBasedAnimated::m_Status) };
ZVirtualProperty<bool> cProperties::NamespaceItem_2080 = {
    { &NamespaceItem_2081.m_Node, 0, FILTER_LevelFile }, &VirtualTable_VP__1,
    static_cast<void (ZSerializableBase::*)(bool &)>(&ZPhysicsBasedAnimated::GetAwake),
    static_cast<void (ZSerializableBase::*)(const bool &)>(&ZPhysicsBasedAnimated::SetAwake)
};
ZVirtualProperty<bool> cProperties::NamespaceItem_2081 = {
    { &NamespaceItem_2082.m_Node, 0, FILTER_LevelFile }, &VirtualTable_VP__1,
    static_cast<void (ZSerializableBase::*)(bool &)>(&ZPhysicsBasedAnimated::GetProjectileHit),
    static_cast<void (ZSerializableBase::*)(const bool &)>(&ZPhysicsBasedAnimated::SetProjectileHit)
};
ZVirtualProperty<bool> cProperties::NamespaceItem_2082 = {
    { &NamespaceItem_2083.m_Node, 0, FILTER_LevelFile }, &VirtualTable_VP__1,
    static_cast<void (ZSerializableBase::*)(bool &)>(&ZPhysicsBasedAnimated::GetHeroCollision),
    static_cast<void (ZSerializableBase::*)(const bool &)>(&ZPhysicsBasedAnimated::SetHeroCollision)
};
ZDataProperty<ZSDOwner> cProperties::NamespaceItem_2083 = { { &NamespaceItem_2084.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__19, static_cast<ZSDOwner ZSerializableBase::*>(&ZPhysicsBasedAnimated::m_SoundDef) };
ZDataProperty<unsigned short> cProperties::NamespaceItem_2084 = { { &NamespaceItem_2085.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__140, static_cast<unsigned short ZSerializableBase::*>(&ZPhysicsBasedAnimated::m_wSystem) };
ZDataProperty<unsigned short> cProperties::NamespaceItem_2085 = { { 0, 0, FILTER_LevelFile }, &VirtualTable_DP__140, static_cast<unsigned short ZSerializableBase::*>(&ZPhysicsBasedAnimated::m_wBody) };

ZPropertyInfo ZCar::Info = { &cProperties::NamespaceItem_2089.m_Node, &ZDriving::Info, 0 };
ZDataProperty<float[3]> cProperties::NamespaceItem_2089 = { { &NamespaceItem_2090.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__12, static_cast<float (ZSerializableBase::*)[3]>(&ZCar::m_vInitialPos) };
ZDataProperty<float[9]> cProperties::NamespaceItem_2090 = { { 0, 0, FILTER_SavedGame }, &VirtualTable_DP__30, static_cast<float (ZSerializableBase::*)[9]>(&ZCar::m_mInitialMat) };

ZPropertyInfo ZAttachGeomToBone::Info = { &cProperties::NamespaceItem_2093.m_Node, &ZEventBase::Info, 0 };
ZEnumEntry cProperties::NamespaceItem_2092_NA = { 0, NA, "NA" };
ZEnumEntry cProperties::NamespaceItem_2092_GROUND = { &NamespaceItem_2092_NA, GROUND, "GROUND" };
ZEnumEntry cProperties::NamespaceItem_2092_PELVIS = { &NamespaceItem_2092_GROUND, PELVIS, "PELVIS" };
ZEnumEntry cProperties::NamespaceItem_2092_SPINE = { &NamespaceItem_2092_PELVIS, SPINE, "SPINE" };
ZEnumEntry cProperties::NamespaceItem_2092_SPINE_1 = { &NamespaceItem_2092_SPINE, SPINE_1, "SPINE_1" };
ZEnumEntry cProperties::NamespaceItem_2092_SPINE_2 = { &NamespaceItem_2092_SPINE_1, SPINE_2, "SPINE_2" };
ZEnumEntry cProperties::NamespaceItem_2092_NECK = { &NamespaceItem_2092_SPINE_2, NECK, "NECK" };
ZEnumEntry cProperties::NamespaceItem_2092_HEAD = { &NamespaceItem_2092_NECK, HEAD, "HEAD" };
ZEnumEntry cProperties::NamespaceItem_2092_PONYTAIL = { &NamespaceItem_2092_HEAD, PONYTAIL, "PONYTAIL" };
ZEnumEntry cProperties::NamespaceItem_2092_LEFT_THIGH = { &NamespaceItem_2092_PONYTAIL, LEFT_THIGH, "LEFT_THIGH" };
ZEnumEntry cProperties::NamespaceItem_2092_LEFT_CALF = { &NamespaceItem_2092_LEFT_THIGH, LEFT_CALF, "LEFT_CALF" };
ZEnumEntry cProperties::NamespaceItem_2092_LEFT_FOOT = { &NamespaceItem_2092_LEFT_CALF, LEFT_FOOT, "LEFT_FOOT" };
ZEnumEntry cProperties::NamespaceItem_2092_LEFT_TOE = { &NamespaceItem_2092_LEFT_FOOT, LEFT_TOE, "LEFT_TOE" };
ZEnumEntry cProperties::NamespaceItem_2092_RIGHT_THIGH = { &NamespaceItem_2092_LEFT_TOE, RIGHT_THIGH, "RIGHT_THIGH" };
ZEnumEntry cProperties::NamespaceItem_2092_RIGHT_CALF = { &NamespaceItem_2092_RIGHT_THIGH, RIGHT_CALF, "RIGHT_CALF" };
ZEnumEntry cProperties::NamespaceItem_2092_RIGHT_FOOT = { &NamespaceItem_2092_RIGHT_CALF, RIGHT_FOOT, "RIGHT_FOOT" };
ZEnumEntry cProperties::NamespaceItem_2092_RIGHT_TOE = { &NamespaceItem_2092_RIGHT_FOOT, RIGHT_TOE, "RIGHT_TOE" };
ZEnumEntry cProperties::NamespaceItem_2092_LEFT_CLAVICLE = { &NamespaceItem_2092_RIGHT_TOE, LEFT_CLAVICLE, "LEFT_CLAVICLE" };
ZEnumEntry cProperties::NamespaceItem_2092_LEFT_UPPER_ARM = { &NamespaceItem_2092_LEFT_CLAVICLE, LEFT_UPPER_ARM, "LEFT_UPPER_ARM" };
ZEnumEntry cProperties::NamespaceItem_2092_LEFT_FOREARM = { &NamespaceItem_2092_LEFT_UPPER_ARM, LEFT_FOREARM, "LEFT_FOREARM" };
ZEnumEntry cProperties::NamespaceItem_2092_LEFT_HAND = { &NamespaceItem_2092_LEFT_FOREARM, LEFT_HAND, "LEFT_HAND" };
ZEnumEntry cProperties::NamespaceItem_2092_LEFT_FINGER_0 = { &NamespaceItem_2092_LEFT_HAND, LEFT_FINGER_0, "LEFT_FINGER_0" };
ZEnumEntry cProperties::NamespaceItem_2092_RIGHT_CLAVICLE = { &NamespaceItem_2092_LEFT_FINGER_0, RIGHT_CLAVICLE, "RIGHT_CLAVICLE" };
ZEnumEntry cProperties::NamespaceItem_2092_RIGHT_UPPER_ARM = { &NamespaceItem_2092_RIGHT_CLAVICLE, RIGHT_UPPER_ARM, "RIGHT_UPPER_ARM" };
ZEnumEntry cProperties::NamespaceItem_2092_RIGHT_FOREARM = { &NamespaceItem_2092_RIGHT_UPPER_ARM, RIGHT_FOREARM, "RIGHT_FOREARM" };
ZEnumEntry cProperties::NamespaceItem_2092_RIGHT_HAND = { &NamespaceItem_2092_RIGHT_FOREARM, RIGHT_HAND, "RIGHT_HAND" };
ZEnumEntry cProperties::NamespaceItem_2092_RIGHT_FINGER_0 = { &NamespaceItem_2092_RIGHT_HAND, RIGHT_FINGER_0, "RIGHT_FINGER_0" };
ZEnumEntry cProperties::NamespaceItem_2092_RIGHT_FINGER_0_1 = { &NamespaceItem_2092_RIGHT_FINGER_0, RIGHT_FINGER_0_1, "RIGHT_FINGER_0_1" };
ZEnumEntry cProperties::NamespaceItem_2092_RIGHT_FINGER_0_2 = { &NamespaceItem_2092_RIGHT_FINGER_0_1, RIGHT_FINGER_0_2, "RIGHT_FINGER_0_2" };
ZEnumEntry cProperties::NamespaceItem_2092_RIGHT_FINGER_0_3 = { &NamespaceItem_2092_RIGHT_FINGER_0_2, RIGHT_FINGER_0_3, "RIGHT_FINGER_0_3" };
ZEnumEntry cProperties::NamespaceItem_2092_RIGHT_FINGER_0_4 = { &NamespaceItem_2092_RIGHT_FINGER_0_3, RIGHT_FINGER_0_4, "RIGHT_FINGER_0_4" };
ZEnumEntry cProperties::NamespaceItem_2092_RIGHT_HAND_ATTACHER = { &NamespaceItem_2092_RIGHT_FINGER_0_4, RIGHT_HAND_ATTACHER, "RIGHT_HAND_ATTACHER" };
ZEnumEntry cProperties::NamespaceItem_2092_LEFT_HAND_ATTACHER = { &NamespaceItem_2092_RIGHT_HAND_ATTACHER, LEFT_HAND_ATTACHER, "LEFT_HAND_ATTACHER" };
ZEnumEntry cProperties::NamespaceItem_2092_FREE_ATTACHER = { &NamespaceItem_2092_LEFT_HAND_ATTACHER, FREE_ATTACHER, "FREE_ATTACHER" };
ZEnumInfo cProperties::NamespaceItem_2092 = { &NamespaceItem_2092_FREE_ATTACHER, "eBoneID", 4 };
ZDataProperty<ZGEOMREF> cProperties::NamespaceItem_2093 = { { &NamespaceItem_2094.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__5, static_cast<REF ZSerializableBase::*>(&ZAttachGeomToBone::m_rGeomToAttach) };
ZEnumProperty cProperties::NamespaceItem_2094 = { { &NamespaceItem_2095.m_Node, 0, FILTER_LevelFile }, &VirtualTable_EP, reinterpret_cast<EnumValue ZSerializableBase::*>(&ZAttachGeomToBone::m_lBoneId), &NamespaceItem_2092 };
ZDataProperty<bool> cProperties::NamespaceItem_2095 = { { &NamespaceItem_2096.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__1, static_cast<bool ZSerializableBase::*>(&ZAttachGeomToBone::m_bOwnerDraw) };
ZDataProperty<bool> cProperties::NamespaceItem_2096 = { { 0, 0, FILTER_SavedGame }, &VirtualTable_DP__1, static_cast<bool ZSerializableBase::*>(&ZAttachGeomToBone::m_bAttached) };

ZPropertyInfo ZFurniture::Info = { &cProperties::NamespaceItem_2106.m_Node, &ZEventBase::Info, 0 };
ZEnumEntry cProperties::NamespaceItem_2100_CHAIR = { 0, CHAIR, "CHAIR" };
ZEnumEntry cProperties::NamespaceItem_2100_MOVEABLECHAIR = { &NamespaceItem_2100_CHAIR, MOVEABLECHAIR, "MOVEABLECHAIR" };
ZEnumEntry cProperties::NamespaceItem_2100_BARCHAIR = { &NamespaceItem_2100_MOVEABLECHAIR, BARCHAIR, "BARCHAIR" };
ZEnumEntry cProperties::NamespaceItem_2100_SOFA_2PERS = { &NamespaceItem_2100_BARCHAIR, SOFA_2PERS, "SOFA_2PERS" };
ZEnumEntry cProperties::NamespaceItem_2100_SOFA_3PERS = { &NamespaceItem_2100_SOFA_2PERS, SOFA_3PERS, "SOFA_3PERS" };
ZEnumEntry cProperties::NamespaceItem_2100_BED = { &NamespaceItem_2100_SOFA_3PERS, BED, "BED" };
ZEnumInfo cProperties::NamespaceItem_2100 = { &NamespaceItem_2100_BED, "EFurnitureType", 4 };

ZPropertyInfo ZFurniture::ZBits::Info = { &cProperties::NamespaceItem_2102.m_Node, 0, 0 };
ZDataProperty<bool> cProperties::NamespaceItem_2102 = { { &NamespaceItem_2103.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__1, static_cast<bool ZSerializableBase::*>(&ZFurniture::ZBits::bPulledIn) };
ZDataProperty<bool> cProperties::NamespaceItem_2103 = { { &NamespaceItem_2104.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__1, static_cast<bool ZSerializableBase::*>(&ZFurniture::ZBits::bSofaLeftSideUser) };
ZDataProperty<bool> cProperties::NamespaceItem_2104 = { { &NamespaceItem_2105.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__1, static_cast<bool ZSerializableBase::*>(&ZFurniture::ZBits::bSofaRightSideUser) };
ZDataProperty<bool> cProperties::NamespaceItem_2105 = { { 0, 0, FILTER_SavedGame }, &VirtualTable_DP__1, static_cast<bool ZSerializableBase::*>(&ZFurniture::ZBits::bSofaCenterSideUser) };
ZEnumProperty cProperties::NamespaceItem_2106 = { { &NamespaceItem_2107.m_Node, 0, FILTER_LevelFile }, &VirtualTable_EP, reinterpret_cast<EnumValue ZSerializableBase::*>(&ZFurniture::m_iType), &NamespaceItem_2100 };
ZDataProperty<unsigned char> cProperties::NamespaceItem_2107 = { { &NamespaceItem_2108.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__35, static_cast<unsigned char ZSerializableBase::*>(&ZFurniture::m_iNumUsers) };
ZDataProperty<ZFurniture::ZBits> cProperties::NamespaceItem_2108 = { { 0, 0, FILTER_SavedGame }, &VirtualTable_DP__144, static_cast<ZFurniture::ZBits ZSerializableBase::*>(&ZFurniture::m_Bits) };

ZPropertyInfo ZROOM::Info = { &cProperties::NamespaceItem_2123.m_Node, &ZTreeGroup::Info, 0 };
ZDataProperty<unsigned int> cProperties::NamespaceItem_2123 = { { &NamespaceItem_2125.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__6, static_cast<unsigned int ZSerializableBase::*>(&ZROOM::m_lNrExits) };
ZDataProperty<unsigned char> cProperties::NamespaceItem_2125 = { { &NamespaceItem_2126.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__35, static_cast<unsigned char ZSerializableBase::*>(&ZROOM::m_lNrNeighborRooms) };
ZDataProperty<int> cProperties::NamespaceItem_2126 = { { &NamespaceItem_2127.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__7, static_cast<int ZSerializableBase::*>(&ZROOM::m_lSoundGraphId) };
ZDataProperty<ZAUDIOREF> cProperties::NamespaceItem_2127 = { { &NamespaceItem_2128.m_Node, 0, FILTER_LevelFile | FILTER_SavedGame }, &VirtualTable_DP__22, static_cast<uint32 ZSerializableBase::*>(&ZROOM::m_dwRoomRef) };
ZDataProperty<unsigned int> cProperties::NamespaceItem_2128 = { { &NamespaceItem_2129.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__6, static_cast<unsigned int ZSerializableBase::*>(&ZROOM::m_iLastVisibleFrameCount) };
ZDataProperty<unsigned int> cProperties::NamespaceItem_2129 = { { &NamespaceItem_2130.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__6, static_cast<unsigned int ZSerializableBase::*>(&ZROOM::m_iLightState) };
ZDataProperty<REFTAB> cProperties::NamespaceItem_2130 = { { &NamespaceItem_2131.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__3, static_cast<REFTAB ZSerializableBase::*>(&ZROOM::m_LightSwitches) };
ZDataProperty<REFTAB> cProperties::NamespaceItem_2131 = { { &NamespaceItem_2132.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__3, static_cast<REFTAB ZSerializableBase::*>(&ZROOM::m_FurnitureList) };
ZDataProperty<REFTAB *> cProperties::NamespaceItem_2132 = { { &NamespaceItem_2133.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__36, static_cast<REFTAB *ZSerializableBase::*>(&ZROOM::m_pActorsAwareOfBrokenLight) };
ZDataProperty<unsigned int> cProperties::NamespaceItem_2133 = { { &NamespaceItem_2134.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__6, static_cast<unsigned int ZSerializableBase::*>(&ZROOM::m_lRoomControl) };
ZDataProperty<unsigned int> cProperties::NamespaceItem_2134 = { { &NamespaceItem_2138.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__6, static_cast<unsigned int ZSerializableBase::*>(&ZROOM::m_lMusicId) };
ZEnumEntry cProperties::NamespaceItem_2135_eSuperQuiet = { 0, eSuperQuiet, "eSuperQuiet" };
ZEnumEntry cProperties::NamespaceItem_2135_eQuiet = { &NamespaceItem_2135_eSuperQuiet, eQuiet, "eQuiet" };
ZEnumEntry cProperties::NamespaceItem_2135_eNormal = { &NamespaceItem_2135_eQuiet, eNormal, "eNormal" };
ZEnumEntry cProperties::NamespaceItem_2135_eNoisy = { &NamespaceItem_2135_eNormal, eNoisy, "eNoisy" };
ZEnumEntry cProperties::NamespaceItem_2135_eVeryNoisy = { &NamespaceItem_2135_eNoisy, eVeryNoisy, "eVeryNoisy" };
ZEnumEntry cProperties::NamespaceItem_2135_eNoEvents = { &NamespaceItem_2135_eVeryNoisy, eNoEvents, "eNoEvents" };
ZEnumInfo cProperties::NamespaceItem_2135 = { &NamespaceItem_2135_eNoEvents, "ENoiseLevel", 4 };
ZEnumEntry cProperties::NamespaceItem_2136_eUNDEFINED = { 0, eUNDEFINED, "eUNDEFINED" };
ZEnumEntry cProperties::NamespaceItem_2136_eOUTSIDE = { &NamespaceItem_2136_eUNDEFINED, eOUTSIDE, "eOUTSIDE" };
ZEnumEntry cProperties::NamespaceItem_2136_eINSIDE = { &NamespaceItem_2136_eOUTSIDE, eINSIDE, "eINSIDE" };
ZEnumEntry cProperties::NamespaceItem_2136_eBOTH = { &NamespaceItem_2136_eINSIDE, eBOTH, "eBOTH" };
ZEnumInfo cProperties::NamespaceItem_2136 = { &NamespaceItem_2136_eBOTH, "ELocation", 4 };
ZEnumProperty cProperties::NamespaceItem_2138 = { { &NamespaceItem_2139.m_Node, 0, FILTER_LevelFile }, &VirtualTable_EP, reinterpret_cast<EnumValue ZSerializableBase::*>(&ZROOM::m_eNoiseLevel), &NamespaceItem_2135 };
ZEnumProperty cProperties::NamespaceItem_2139 = { { &NamespaceItem_2140.m_Node, 0, FILTER_LevelFile | FILTER_SavedGame }, &VirtualTable_EP, reinterpret_cast<EnumValue ZSerializableBase::*>(&ZROOM::m_eLocationState), &NamespaceItem_2136 };
ZDataProperty<ZRawData> cProperties::NamespaceItem_2140 = { { &NamespaceItem_2141.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__46, static_cast<ZRawData ZSerializableBase::*>(&ZROOM::m_StaticShadowSampleData) };
ZVirtualProperty<bool> cProperties::NamespaceItem_2141 = {
    { &NamespaceItem_2142.m_Node, 0, FILTER_LevelFile }, &VirtualTable_VP__1,
    static_cast<void (ZSerializableBase::*)(bool &)>(&ZROOM::GetNotInRoomTree),
    static_cast<void (ZSerializableBase::*)(const bool &)>(&ZROOM::SetNotInRoomTree)
};
ZVirtualProperty<bool> cProperties::NamespaceItem_2142 = {
    { &NamespaceItem_2143.m_Node, 0, FILTER_LevelFile }, &VirtualTable_VP__1,
    static_cast<void (ZSerializableBase::*)(bool &)>(&ZROOM::GetDisableAudiEvt),
    static_cast<void (ZSerializableBase::*)(const bool &)>(&ZROOM::SetDisableAudiEvt)
};
ZVirtualProperty<int> cProperties::NamespaceItem_2143 = {
    { &NamespaceItem_2144.m_Node, 0, FILTER_LevelFile }, &VirtualTable_VP__14,
    static_cast<void (ZSerializableBase::*)(int &)>(&ZROOM::GetExitsOffset),
    static_cast<void (ZSerializableBase::*)(const int &)>(&ZROOM::SetExitsOffset)
};
ZVirtualProperty<int> cProperties::NamespaceItem_2144 = {
    { &NamespaceItem_2145.m_Node, 0, FILTER_LevelFile }, &VirtualTable_VP__14,
    static_cast<void (ZSerializableBase::*)(int &)>(&ZROOM::GetNeighborsOffset),
    static_cast<void (ZSerializableBase::*)(const int &)>(&ZROOM::SetNeighborsOffset)
};
ZVirtualProperty<ZGEOMREF> cProperties::NamespaceItem_2145 = {
    { &NamespaceItem_2146.m_Node, 0, FILTER_LevelFile }, &VirtualTable_VP__5,
    static_cast<void (ZSerializableBase::*)(REF &)>(&ZROOM::GetEnvironmentLight),
    static_cast<void (ZSerializableBase::*)(const REF &)>(&ZROOM::SetEnvironmentLight)
};
ZDataProperty<float[3]> cProperties::NamespaceItem_2146 = { { 0, 0, FILTER_LevelFile }, &VirtualTable_DP__12, static_cast<float (ZSerializableBase::*)[3]>(&ZROOM::m_vWind) };

ZPropertyInfo ZBackdrop::Info = { &cProperties::NamespaceItem_2148.m_Node, &ZROOM::Info, 0 };
ZVirtualProperty<REFTAB32> cProperties::NamespaceItem_2148 = {
    { 0, 0, FILTER_LevelFile }, &VirtualTable_VP__4,
    static_cast<void (ZSerializableBase::*)(REFTAB32 &)>(&ZBackdrop::GetGeomList),
    static_cast<void (ZSerializableBase::*)(const REFTAB32 &)>(&ZBackdrop::SetGeomList)
};

ZPropertyInfo ZDiscoMove::Info = { &cProperties::NamespaceItem_2150.m_Node, &ZEventBase::Info, 0 };
ZVirtualProperty<float> cProperties::NamespaceItem_2150 = {
    { &NamespaceItem_2151.m_Node, 0, FILTER_LevelFile | FILTER_SavedGame }, &VirtualTable_VP__11,
    static_cast<void (ZSerializableBase::*)(float &)>(&ZDiscoMove::GetXSpeed1),
    static_cast<void (ZSerializableBase::*)(const float &)>(&ZDiscoMove::SetXSpeed1)
};
ZVirtualProperty<float> cProperties::NamespaceItem_2151 = {
    { &NamespaceItem_2152.m_Node, 0, FILTER_LevelFile | FILTER_SavedGame }, &VirtualTable_VP__11,
    static_cast<void (ZSerializableBase::*)(float &)>(&ZDiscoMove::GetXSpeed2),
    static_cast<void (ZSerializableBase::*)(const float &)>(&ZDiscoMove::SetXSpeed2)
};
ZVirtualProperty<float> cProperties::NamespaceItem_2152 = {
    { &NamespaceItem_2153.m_Node, 0, FILTER_LevelFile | FILTER_SavedGame }, &VirtualTable_VP__11,
    static_cast<void (ZSerializableBase::*)(float &)>(&ZDiscoMove::GetYSpeed1),
    static_cast<void (ZSerializableBase::*)(const float &)>(&ZDiscoMove::SetYSpeed1)
};
ZVirtualProperty<float> cProperties::NamespaceItem_2153 = {
    { &NamespaceItem_2154.m_Node, 0, FILTER_LevelFile | FILTER_SavedGame }, &VirtualTable_VP__11,
    static_cast<void (ZSerializableBase::*)(float &)>(&ZDiscoMove::GetYSpeed2),
    static_cast<void (ZSerializableBase::*)(const float &)>(&ZDiscoMove::SetYSpeed2)
};
ZVirtualProperty<float> cProperties::NamespaceItem_2154 = {
    { &NamespaceItem_2155.m_Node, 0, FILTER_LevelFile | FILTER_SavedGame }, &VirtualTable_VP__11,
    static_cast<void (ZSerializableBase::*)(float &)>(&ZDiscoMove::GetZSpeed1),
    static_cast<void (ZSerializableBase::*)(const float &)>(&ZDiscoMove::SetZSpeed1)
};
ZVirtualProperty<float> cProperties::NamespaceItem_2155 = {
    { &NamespaceItem_2156.m_Node, 0, FILTER_LevelFile | FILTER_SavedGame }, &VirtualTable_VP__11,
    static_cast<void (ZSerializableBase::*)(float &)>(&ZDiscoMove::GetZSpeed2),
    static_cast<void (ZSerializableBase::*)(const float &)>(&ZDiscoMove::SetZSpeed2)
};
ZVirtualProperty<float> cProperties::NamespaceItem_2156 = {
    { &NamespaceItem_2157.m_Node, 0, FILTER_LevelFile | FILTER_SavedGame }, &VirtualTable_VP__11,
    static_cast<void (ZSerializableBase::*)(float &)>(&ZDiscoMove::GetXMax),
    static_cast<void (ZSerializableBase::*)(const float &)>(&ZDiscoMove::SetXMax)
};
ZVirtualProperty<float> cProperties::NamespaceItem_2157 = {
    { &NamespaceItem_2158.m_Node, 0, FILTER_LevelFile | FILTER_SavedGame }, &VirtualTable_VP__11,
    static_cast<void (ZSerializableBase::*)(float &)>(&ZDiscoMove::GetYMax),
    static_cast<void (ZSerializableBase::*)(const float &)>(&ZDiscoMove::SetYMax)
};
ZVirtualProperty<float> cProperties::NamespaceItem_2158 = {
    { &NamespaceItem_2159.m_Node, 0, FILTER_LevelFile | FILTER_SavedGame }, &VirtualTable_VP__11,
    static_cast<void (ZSerializableBase::*)(float &)>(&ZDiscoMove::GetZMax),
    static_cast<void (ZSerializableBase::*)(const float &)>(&ZDiscoMove::SetZMax)
};
ZDataProperty<bool> cProperties::NamespaceItem_2159 = { { &NamespaceItem_2160.m_Node, 0, FILTER_LevelFile | FILTER_SavedGame }, &VirtualTable_DP__1, static_cast<bool ZSerializableBase::*>(&ZDiscoMove::m_bHeadZ) };
ZDataProperty<ZGEOMREF> cProperties::NamespaceItem_2160 = { { 0, 0, FILTER_LevelFile | FILTER_SavedGame }, &VirtualTable_DP__5, static_cast<REF ZSerializableBase::*>(&ZDiscoMove::m_rTrackTo) };

ZPropertyInfo ZScatterObj::Info = { 0, &ZSTDOBJ::Info, 0 };

ZPropertyInfo ZWINGROUP::Info = { 0, &ZGROUP::Info, 0 };

ZPropertyInfo ZWINOBJ::Info = { &cProperties::NamespaceItem_2314.m_Node, &ZSTDOBJ::Info, 0 };
ZEnumEntry cProperties::NamespaceItem_2311_TYPE_Normal = { 0, ZWINOBJ::TYPE_Normal, "TYPE_Normal" };
ZEnumEntry cProperties::NamespaceItem_2311_TYPE_Pushed = { &NamespaceItem_2311_TYPE_Normal, ZWINOBJ::TYPE_Pushed, "TYPE_Pushed" };
ZEnumEntry cProperties::NamespaceItem_2311_TYPE_Hover = { &NamespaceItem_2311_TYPE_Pushed, ZWINOBJ::TYPE_Hover, "TYPE_Hover" };
ZEnumEntry cProperties::NamespaceItem_2311_TYPE_Focused = { &NamespaceItem_2311_TYPE_Hover, ZWINOBJ::TYPE_Focused, "TYPE_Focused" };
ZEnumEntry cProperties::NamespaceItem_2311_TYPE_Checked = { &NamespaceItem_2311_TYPE_Focused, ZWINOBJ::TYPE_Checked, "TYPE_Checked" };
ZEnumEntry cProperties::NamespaceItem_2311_TYPE_Disabled = { &NamespaceItem_2311_TYPE_Checked, ZWINOBJ::TYPE_Disabled, "TYPE_Disabled" };
ZEnumEntry cProperties::NamespaceItem_2311_TYPE_Invisible = { &NamespaceItem_2311_TYPE_Disabled, ZWINOBJ::TYPE_Invisible, "TYPE_Invisible" };
ZEnumEntry cProperties::NamespaceItem_2311_TYPE_Background = { &NamespaceItem_2311_TYPE_Invisible, ZWINOBJ::TYPE_Background, "TYPE_Background" };
ZEnumInfo cProperties::NamespaceItem_2311 = { &NamespaceItem_2311_TYPE_Background, "EType", 4 };
ZEnumEntry cProperties::NamespaceItem_2312_DRAWMODE_NORMAL = { 0, ZWINOBJ::DRAWMODE_NORMAL, "DRAWMODE_NORMAL" };
ZEnumEntry cProperties::NamespaceItem_2312_DRAWMODE_ADD = { &NamespaceItem_2312_DRAWMODE_NORMAL, ZWINOBJ::DRAWMODE_ADD, "DRAWMODE_ADD" };
ZEnumEntry cProperties::NamespaceItem_2312_DRAWMODE_SUB = { &NamespaceItem_2312_DRAWMODE_ADD, ZWINOBJ::DRAWMODE_SUB, "DRAWMODE_SUB" };
ZEnumEntry cProperties::NamespaceItem_2312_DRAWMODE_TRANS = { &NamespaceItem_2312_DRAWMODE_SUB, ZWINOBJ::DRAWMODE_TRANS, "DRAWMODE_TRANS" };
ZEnumEntry cProperties::NamespaceItem_2312_DRAWMODE_MUL = { &NamespaceItem_2312_DRAWMODE_TRANS, ZWINOBJ::DRAWMODE_MUL, "DRAWMODE_MUL" };
ZEnumEntry cProperties::NamespaceItem_2312_DRAWMODE_OPACITY = { &NamespaceItem_2312_DRAWMODE_MUL, ZWINOBJ::DRAWMODE_OPACITY, "DRAWMODE_OPACITY" };
ZEnumEntry cProperties::NamespaceItem_2312_DRAWMODE_HARDOPACITY = { &NamespaceItem_2312_DRAWMODE_OPACITY, ZWINOBJ::DRAWMODE_HARDOPACITY, "DRAWMODE_HARDOPACITY" };
ZEnumInfo cProperties::NamespaceItem_2312 = { &NamespaceItem_2312_DRAWMODE_HARDOPACITY, "EDrawMode", 4 };
ZEnumEntry cProperties::NamespaceItem_2313_ALIGNMENT_Top_Left = { 0, ZWINOBJ::ALIGNMENT_Top_Left, "ALIGNMENT_Top_Left" };
ZEnumEntry cProperties::NamespaceItem_2313_ALIGNMENT_Top_Right = { &NamespaceItem_2313_ALIGNMENT_Top_Left, ZWINOBJ::ALIGNMENT_Top_Right, "ALIGNMENT_Top_Right" };
ZEnumEntry cProperties::NamespaceItem_2313_ALIGNMENT_Top_Center = { &NamespaceItem_2313_ALIGNMENT_Top_Right, ZWINOBJ::ALIGNMENT_Top_Center, "ALIGNMENT_Top_Center" };
ZEnumEntry cProperties::NamespaceItem_2313_ALIGNMENT_Bottom_Left = { &NamespaceItem_2313_ALIGNMENT_Top_Center, ZWINOBJ::ALIGNMENT_Bottom_Left, "ALIGNMENT_Bottom_Left" };
ZEnumEntry cProperties::NamespaceItem_2313_ALIGNMENT_Bottom_Right = { &NamespaceItem_2313_ALIGNMENT_Bottom_Left, ZWINOBJ::ALIGNMENT_Bottom_Right, "ALIGNMENT_Bottom_Right" };
ZEnumEntry cProperties::NamespaceItem_2313_ALIGNMENT_Bottom_Center = { &NamespaceItem_2313_ALIGNMENT_Bottom_Right, ZWINOBJ::ALIGNMENT_Bottom_Center, "ALIGNMENT_Bottom_Center" };
ZEnumEntry cProperties::NamespaceItem_2313_ALIGNMENT_Middle_Left = { &NamespaceItem_2313_ALIGNMENT_Bottom_Center, ZWINOBJ::ALIGNMENT_Middle_Left, "ALIGNMENT_Middle_Left" };
ZEnumEntry cProperties::NamespaceItem_2313_ALIGNMENT_Middle_Right = { &NamespaceItem_2313_ALIGNMENT_Middle_Left, ZWINOBJ::ALIGNMENT_Middle_Right, "ALIGNMENT_Middle_Right" };
ZEnumEntry cProperties::NamespaceItem_2313_ALIGNMENT_Middle_Center = { &NamespaceItem_2313_ALIGNMENT_Middle_Right, ZWINOBJ::ALIGNMENT_Middle_Center, "ALIGNMENT_Middle_Center" };
ZEnumEntry cProperties::NamespaceItem_2313_ALIGNMENT_Left = { &NamespaceItem_2313_ALIGNMENT_Middle_Center, ZWINOBJ::ALIGNMENT_Left, "ALIGNMENT_Left" };
ZEnumEntry cProperties::NamespaceItem_2313_ALIGNMENT_Right = { &NamespaceItem_2313_ALIGNMENT_Left, ZWINOBJ::ALIGNMENT_Right, "ALIGNMENT_Right" };
ZEnumEntry cProperties::NamespaceItem_2313_ALIGNMENT_Center = { &NamespaceItem_2313_ALIGNMENT_Right, ZWINOBJ::ALIGNMENT_Center, "ALIGNMENT_Center" };
ZEnumEntry cProperties::NamespaceItem_2313_ALIGNMENT_Top = { &NamespaceItem_2313_ALIGNMENT_Center, ZWINOBJ::ALIGNMENT_Top, "ALIGNMENT_Top" };
ZEnumEntry cProperties::NamespaceItem_2313_ALIGNMENT_Bottom = { &NamespaceItem_2313_ALIGNMENT_Top, ZWINOBJ::ALIGNMENT_Bottom, "ALIGNMENT_Bottom" };
ZEnumEntry cProperties::NamespaceItem_2313_ALIGNMENT_Middle = { &NamespaceItem_2313_ALIGNMENT_Bottom, ZWINOBJ::ALIGNMENT_Middle, "ALIGNMENT_Middle" };
ZEnumEntry cProperties::NamespaceItem_2313_ALIGNMENT_None = { &NamespaceItem_2313_ALIGNMENT_Middle, ZWINOBJ::ALIGNMENT_None, "ALIGNMENT_None" };
ZEnumInfo cProperties::NamespaceItem_2313 = { &NamespaceItem_2313_ALIGNMENT_None, "EAlignment", 4 };
ZDataProperty<unsigned int> cProperties::NamespaceItem_2314 = { { &NamespaceItem_2315.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__6, static_cast<unsigned int ZSerializableBase::*>(&ZWINOBJ::m_dwFaceColor) };
ZDataProperty<unsigned int> cProperties::NamespaceItem_2315 = { { &NamespaceItem_2316.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__6, static_cast<unsigned int ZSerializableBase::*>(&ZWINOBJ::m_dwDrawMode) };
ZDataProperty<float[2]> cProperties::NamespaceItem_2316 = { { &NamespaceItem_2317.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__80, static_cast<float (ZSerializableBase::*)[2]>(&ZWINOBJ::m_v2Scale) };
ZDataProperty<float[2]> cProperties::NamespaceItem_2317 = { { &NamespaceItem_2318.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__80, static_cast<float (ZSerializableBase::*)[2]>(&ZWINOBJ::m_vAlignmentOffset) };
ZDataProperty<unsigned char> cProperties::NamespaceItem_2318 = { { &NamespaceItem_2319.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__35, static_cast<unsigned char ZSerializableBase::*>(&ZWINOBJ::m_dwAlignment) };
ZDataProperty<unsigned char> cProperties::NamespaceItem_2319 = { { &NamespaceItem_2320.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__35, static_cast<unsigned char ZSerializableBase::*>(&ZWINOBJ::m_dwType) };
ZDataProperty<unsigned char> cProperties::NamespaceItem_2320 = { { &NamespaceItem_2321.m_Node, 0, FILTER_LevelFile | FILTER_SavedGame }, &VirtualTable_DP__35, static_cast<unsigned char ZSerializableBase::*>(&ZWINOBJ::m_dwAmount) };
ZDataProperty<unsigned char> cProperties::NamespaceItem_2321 = { { &NamespaceItem_2322.m_Node, 0, FILTER_LevelFile | FILTER_SavedGame }, &VirtualTable_DP__35, static_cast<unsigned char ZSerializableBase::*>(&ZWINOBJ::m_iPriority) };
ZVirtualEnumProperty<ZWINOBJ::EAlignment> cProperties::NamespaceItem_2322 = {
    { &NamespaceItem_2323.m_Node, 0, FILTER_LevelFile }, &VirtualTable_VP__147,
    static_cast<void (ZSerializableBase::*)(ZWINOBJ::EAlignment &)>(&ZWINOBJ::_GetAlignment),
    static_cast<void (ZSerializableBase::*)(const ZWINOBJ::EAlignment &)>(&ZWINOBJ::_SetAlignment),
    &NamespaceItem_2313
};
ZVirtualEnumProperty<ZWINOBJ::EDrawMode> cProperties::NamespaceItem_2323 = {
    { &NamespaceItem_2324.m_Node, 0, FILTER_LevelFile }, &VirtualTable_VP__148,
    static_cast<void (ZSerializableBase::*)(ZWINOBJ::EDrawMode &)>(&ZWINOBJ::_GetDrawMode),
    static_cast<void (ZSerializableBase::*)(const ZWINOBJ::EDrawMode &)>(&ZWINOBJ::_SetDrawMode),
    &NamespaceItem_2312
};
ZVirtualEnumProperty<ZWINOBJ::EType> cProperties::NamespaceItem_2324 = {
    { 0, 0, FILTER_LevelFile }, &VirtualTable_VP__149,
    static_cast<void (ZSerializableBase::*)(ZWINOBJ::EType &)>(&ZWINOBJ::_GetType),
    static_cast<void (ZSerializableBase::*)(const ZWINOBJ::EType &)>(&ZWINOBJ::_SetType),
    &NamespaceItem_2311
};

ZPropertyInfo ZWINOBJSPRITEHOLDER::Info = { 0, &ZLIST::Info, 0 };

ZPropertyInfo ZCHAROBJ::Info = { &cProperties::NamespaceItem_2327.m_Node, &ZWINOBJ::Info, 0 };
ZDataProperty<char> cProperties::NamespaceItem_2327 = { { &NamespaceItem_2328.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__74, static_cast<char ZSerializableBase::*>(&ZCHAROBJ::m_iLineSpacing) };
ZDataProperty<ZRTString> cProperties::NamespaceItem_2328 = { { &NamespaceItem_2329.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__16, static_cast<ZRTString ZSerializableBase::*>(&ZCHAROBJ::m_szTextPtr) };
ZDataProperty<ZRTString> cProperties::NamespaceItem_2329 = { { &NamespaceItem_2330.m_Node, 0, FILTER_LevelFile | FILTER_SavedGame }, &VirtualTable_DP__16, static_cast<ZRTString ZSerializableBase::*>(&ZCHAROBJ::m_szStringId) };
ZDataProperty<char> cProperties::NamespaceItem_2330 = { { &NamespaceItem_2331.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__74, static_cast<char ZSerializableBase::*>(&ZCHAROBJ::m_iTabSize) };
ZDataProperty<char> cProperties::NamespaceItem_2331 = { { &NamespaceItem_2332.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__74, static_cast<char ZSerializableBase::*>(&ZCHAROBJ::m_iMonoSpaceSize) };
ZDataProperty<char> cProperties::NamespaceItem_2332 = { { &NamespaceItem_2333.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__74, static_cast<char ZSerializableBase::*>(&ZCHAROBJ::m_iSpacingAdd) };
ZVirtualProperty<ZGEOMREF> cProperties::NamespaceItem_2333 = {
    { &NamespaceItem_2334.m_Node, 0, FILTER_LevelFile }, &VirtualTable_VP__5,
    static_cast<void (ZSerializableBase::*)(REF &)>(&ZCHAROBJ::_GetFont),
    static_cast<void (ZSerializableBase::*)(const REF &)>(&ZCHAROBJ::_SetFont)
};
ZVirtualProperty<float[3]> cProperties::NamespaceItem_2334 = {
    { 0, 0, FILTER_LevelFile }, &VirtualTable_VP__99,
    static_cast<void (ZSerializableBase::*)(float (&)[3])>(&ZCHAROBJ::_GetColor),
    static_cast<void (ZSerializableBase::*)(const float (&)[3])>(&ZCHAROBJ::_SetColor)
};

ZPropertyInfo CMetalDetector::Info = { &cProperties::NamespaceItem_2336.m_Node, &ZEventBase::Info, 0 };
ZDataProperty<REFTAB> cProperties::NamespaceItem_2336 = { { &NamespaceItem_2337.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__3, static_cast<REFTAB ZSerializableBase::*>(&CMetalDetector::m_rtTargets) };
ZDataProperty<ZAUDIOREF> cProperties::NamespaceItem_2337 = { { &NamespaceItem_2338.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__22, static_cast<uint32 ZSerializableBase::*>(&CMetalDetector::m_rSnd) };
ZDataProperty<REFTAB> cProperties::NamespaceItem_2338 = { { &NamespaceItem_2339.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__3, static_cast<REFTAB ZSerializableBase::*>(&CMetalDetector::m_rIgnoredHMAs) };
ZDataProperty<REFTAB> cProperties::NamespaceItem_2339 = { { &NamespaceItem_2340.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__3, static_cast<REFTAB ZSerializableBase::*>(&CMetalDetector::m_rIgnoredWeapons) };
ZDataProperty<REFTAB> cProperties::NamespaceItem_2340 = { { &NamespaceItem_2341.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__3, static_cast<REFTAB ZSerializableBase::*>(&CMetalDetector::m_rtMetalItems) };
ZDataProperty<bool> cProperties::NamespaceItem_2341 = { { 0, 0, FILTER_SavedGame }, &VirtualTable_DP__1, static_cast<bool ZSerializableBase::*>(&CMetalDetector::m_bInside) };

ZPropertyInfo ZSailing::Info = { 0, &ZVehicle::Info, 0 };

ZPropertyInfo CMainMenu::Info = { &cProperties::NamespaceItem_2354.m_Node, &ZEventBase::Info, 0 };
ZDataProperty<REFTAB> cProperties::NamespaceItem_2354 = { { &NamespaceItem_2355.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__3, static_cast<REFTAB ZSerializableBase::*>(&CMainMenu::m_rtCameras) };
ZDataProperty<ZGEOMREF> cProperties::NamespaceItem_2355 = { { &NamespaceItem_2356.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__5, static_cast<REF ZSerializableBase::*>(&CMainMenu::m_rScopeCamera) };
ZDataProperty<ZGEOMREF> cProperties::NamespaceItem_2356 = { { &NamespaceItem_2357.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__5, static_cast<REF ZSerializableBase::*>(&CMainMenu::m_rScopeGroup) };
ZDataProperty<REFTAB> cProperties::NamespaceItem_2357 = { { &NamespaceItem_2358.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__3, static_cast<REFTAB ZSerializableBase::*>(&CMainMenu::m_rtTargets) };
ZDataProperty<REFTAB> cProperties::NamespaceItem_2358 = { { &NamespaceItem_2359.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__3, static_cast<REFTAB ZSerializableBase::*>(&CMainMenu::m_rtOverlays) };
ZDataProperty<ZGEOMREF> cProperties::NamespaceItem_2359 = { { &NamespaceItem_2360.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__5, static_cast<REF ZSerializableBase::*>(&CMainMenu::m_rLogoCamera) };
ZDataProperty<ZGEOMREF> cProperties::NamespaceItem_2360 = { { 0, 0, FILTER_LevelFile }, &VirtualTable_DP__5, static_cast<REF ZSerializableBase::*>(&CMainMenu::m_rLogoGroup) };

ZPropertyInfo ZSTDOBJPRIO::Info = { &cProperties::NamespaceItem_2362.m_Node, &ZSTDOBJ::Info, 0 };
ZDataProperty<unsigned char> cProperties::NamespaceItem_2362 = { { 0, 0, FILTER_LevelFile | FILTER_SavedGame }, &VirtualTable_DP__35, static_cast<unsigned char ZSerializableBase::*>(&ZSTDOBJPRIO::m_iDrawPriority) };

ZPropertyInfo ZFadeFullScreen::Info = { 0, &ZSTDOBJ::Info, 0 };

ZPropertyInfo ZCutSequenceCamera::Info = { &cProperties::NamespaceItem_2373.m_Node, &ZEventBase::Info, 0 };
ZDataProperty<bool> cProperties::NamespaceItem_2373 = { { 0, 0, FILTER_LevelFile }, &VirtualTable_DP__1, static_cast<bool ZSerializableBase::*>(&ZCutSequenceCamera::m_bMustFinish) };

ZPropertyInfo ZCutSequencePlayer::Info = { &cProperties::NamespaceItem_2375.m_Node, &ZEventBase::Info, 0 };
ZDataProperty<bool> cProperties::NamespaceItem_2375 = { { &NamespaceItem_2376.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__1, static_cast<bool ZSerializableBase::*>(&ZCutSequencePlayer::m_bAutoStart) };
ZDataProperty<ZAUDIOREF> cProperties::NamespaceItem_2376 = { { 0, 0, FILTER_LevelFile }, &VirtualTable_DP__22, static_cast<uint32 ZSerializableBase::*>(&ZCutSequencePlayer::m_rSoundIndex) };
ZEnumEntry cProperties::NamespaceItem_2377_GD_PARENT = { 0, GD_PARENT, "GD_PARENT" };
ZEnumEntry cProperties::NamespaceItem_2377_GD_OWNER = { &NamespaceItem_2377_GD_PARENT, GD_OWNER, "GD_OWNER" };
ZEnumEntry cProperties::NamespaceItem_2377_GD_ROOT = { &NamespaceItem_2377_GD_OWNER, GD_ROOT, "GD_ROOT" };
ZEnumInfo cProperties::NamespaceItem_2377 = { &NamespaceItem_2377_GD_ROOT, "GEOMDEST", 4 };

ZPropertyInfo ZGeomSpawn::Info = { &cProperties::NamespaceItem_2379.m_Node, &ZEventBase::Info, 0 };
ZDataProperty<ZGEOMREF> cProperties::NamespaceItem_2379 = { { &NamespaceItem_2380.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__5, static_cast<REF ZSerializableBase::*>(&ZGeomSpawn::m_rSpawn) };
ZEnumProperty cProperties::NamespaceItem_2380 = { { &NamespaceItem_2381.m_Node, 0, FILTER_LevelFile }, &VirtualTable_EP, reinterpret_cast<EnumValue ZSerializableBase::*>(&ZGeomSpawn::m_lDestination), &NamespaceItem_2377 };
ZDataProperty<ZMsg> cProperties::NamespaceItem_2381 = { { &NamespaceItem_2382.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__15, static_cast<ZMSG ZSerializableBase::*>(&ZGeomSpawn::m_msgActivate) };
ZDataProperty<float> cProperties::NamespaceItem_2382 = { { &NamespaceItem_2383.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__69, static_cast<float ZSerializableBase::*>(&ZGeomSpawn::m_fDelay) };
ZDataProperty<float> cProperties::NamespaceItem_2383 = { { &NamespaceItem_2384.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__69, static_cast<float ZSerializableBase::*>(&ZGeomSpawn::m_fDeactivateTime) };
ZDataProperty<bool> cProperties::NamespaceItem_2384 = { { &NamespaceItem_2385.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__1, static_cast<bool ZSerializableBase::*>(&ZGeomSpawn::m_bCheckVisible) };
ZDataProperty<float[3]> cProperties::NamespaceItem_2385 = { { &NamespaceItem_2386.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__12, static_cast<float (ZSerializableBase::*)[3]>(&ZGeomSpawn::m_vRandomDirection) };
ZDataProperty<float[3]> cProperties::NamespaceItem_2386 = { { 0, 0, FILTER_LevelFile }, &VirtualTable_DP__12, static_cast<float (ZSerializableBase::*)[3]>(&ZGeomSpawn::m_vRandomPosition) };

ZPropertyInfo ZAnimSequence::Info = { &cProperties::NamespaceItem_2389.m_Node, &ZEventBase::Info, 0 };
ZDataProperty<ZMsg> cProperties::NamespaceItem_2389 = { { &NamespaceItem_2390.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__15, static_cast<ZMSG ZSerializableBase::*>(&ZAnimSequence::m_msgActivate) };
ZDataProperty<REFTAB> cProperties::NamespaceItem_2390 = { { &NamespaceItem_2391.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__3, static_cast<REFTAB ZSerializableBase::*>(&ZAnimSequence::m_ObjectsPre) };
ZDataProperty<REFTAB> cProperties::NamespaceItem_2391 = { { &NamespaceItem_2392.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__3, static_cast<REFTAB ZSerializableBase::*>(&ZAnimSequence::m_ObjectsRun) };
ZDataProperty<REFTAB> cProperties::NamespaceItem_2392 = { { &NamespaceItem_2393.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__3, static_cast<REFTAB ZSerializableBase::*>(&ZAnimSequence::m_ObjectsPost) };
ZDataProperty<ZGEOMREF> cProperties::NamespaceItem_2393 = { { &NamespaceItem_2394.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__5, static_cast<REF ZSerializableBase::*>(&ZAnimSequence::m_rOriginalAlign) };
ZDataProperty<ZGEOMREF> cProperties::NamespaceItem_2394 = { { &NamespaceItem_2395.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__5, static_cast<REF ZSerializableBase::*>(&ZAnimSequence::m_rSequenceAlign) };
ZDataProperty<float> cProperties::NamespaceItem_2395 = { { &NamespaceItem_2396.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__11, static_cast<float ZSerializableBase::*>(&ZAnimSequence::m_fRunningTime) };
ZDataProperty<bool> cProperties::NamespaceItem_2396 = { { 0, 0, FILTER_LevelFile }, &VirtualTable_DP__1, static_cast<bool ZSerializableBase::*>(&ZAnimSequence::m_bDuplicate) };

ZPropertyInfo ZHM3LevelControlM11::Info = { &cProperties::NamespaceItem_2404.m_Node, &ZHM3LevelControl::Info, 0 };
ZDataProperty<REFTAB32> cProperties::NamespaceItem_2404 = { { &NamespaceItem_2405.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__4, static_cast<REFTAB32 ZSerializableBase::*>(&ZHM3LevelControlM11::m_BeginningItems) };
ZDataProperty<REFTAB32> cProperties::NamespaceItem_2405 = { { &NamespaceItem_2406.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__4, static_cast<REFTAB32 ZSerializableBase::*>(&ZHM3LevelControlM11::m_rtClothlist) };
ZDataProperty<ZSDOwner> cProperties::NamespaceItem_2406 = { { &NamespaceItem_2407.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__19, static_cast<ZSDOwner ZSerializableBase::*>(&ZHM3LevelControlM11::m_Music) };
ZDataProperty<ZGEOMREF> cProperties::NamespaceItem_2407 = { { &NamespaceItem_2408.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__5, static_cast<REF ZSerializableBase::*>(&ZHM3LevelControlM11::m_rSecurityDevice) };
ZDataProperty<REFTAB32> cProperties::NamespaceItem_2408 = { { &NamespaceItem_2409.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__4, static_cast<REFTAB32 ZSerializableBase::*>(&ZHM3LevelControlM11::m_rtSuitcaseBoxes) };
ZDataProperty<ZGEOMREF> cProperties::NamespaceItem_2409 = { { &NamespaceItem_2410.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__5, static_cast<REF ZSerializableBase::*>(&ZHM3LevelControlM11::m_rWaterSplashParticleSystem) };
ZDataProperty<REFTAB> cProperties::NamespaceItem_2410 = { { &NamespaceItem_2411.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__3, static_cast<REFTAB ZSerializableBase::*>(&ZHM3LevelControlM11::m_lNoDisarm) };
ZDataProperty<ZGEOMREF> cProperties::NamespaceItem_2411 = { { &NamespaceItem_2412.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__5, static_cast<REF ZSerializableBase::*>(&ZHM3LevelControlM11::m_rBarfingGuy) };
ZDataProperty<ZGEOMREF> cProperties::NamespaceItem_2412 = { { &NamespaceItem_2413.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__5, static_cast<REF ZSerializableBase::*>(&ZHM3LevelControlM11::m_rPartyGirlArranger) };
ZDataProperty<ZGEOMREF> cProperties::NamespaceItem_2413 = { { &NamespaceItem_2414.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__5, static_cast<REF ZSerializableBase::*>(&ZHM3LevelControlM11::m_rArrangerSword1) };
ZDataProperty<ZGEOMREF> cProperties::NamespaceItem_2414 = { { &NamespaceItem_2415.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__5, static_cast<REF ZSerializableBase::*>(&ZHM3LevelControlM11::m_rArrangerSword3) };
ZDataProperty<REFTAB> cProperties::NamespaceItem_2415 = { { &NamespaceItem_2416.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__3, static_cast<REFTAB ZSerializableBase::*>(&ZHM3LevelControlM11::m_lPuke) };
ZDataProperty<REFTAB> cProperties::NamespaceItem_2416 = { { &NamespaceItem_2417.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__3, static_cast<REFTAB ZSerializableBase::*>(&ZHM3LevelControlM11::m_lBurn) };
ZDataProperty<ZGEOMREF> cProperties::NamespaceItem_2417 = { { &NamespaceItem_2418.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__5, static_cast<REF ZSerializableBase::*>(&ZHM3LevelControlM11::m_rSpitDrink) };
ZDataProperty<ZGEOMREF> cProperties::NamespaceItem_2418 = { { &NamespaceItem_2419.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__5, static_cast<REF ZSerializableBase::*>(&ZHM3LevelControlM11::m_rProjectorFilmRollTop) };
ZDataProperty<ZGEOMREF> cProperties::NamespaceItem_2419 = { { &NamespaceItem_2420.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__5, static_cast<REF ZSerializableBase::*>(&ZHM3LevelControlM11::m_rProjectorFilmRollBottom) };
ZDataProperty<ZGEOMREF> cProperties::NamespaceItem_2420 = { { &NamespaceItem_2421.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__5, static_cast<REF ZSerializableBase::*>(&ZHM3LevelControlM11::m_rEatingShark) };
ZDataProperty<ZGEOMREF> cProperties::NamespaceItem_2421 = { { &NamespaceItem_2422.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__5, static_cast<REF ZSerializableBase::*>(&ZHM3LevelControlM11::m_rWaterBox) };
ZDataProperty<ZGEOMREF> cProperties::NamespaceItem_2422 = { { &NamespaceItem_2423.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__5, static_cast<REF ZSerializableBase::*>(&ZHM3LevelControlM11::m_rHeavenMusic) };
ZDataProperty<ZGEOMREF> cProperties::NamespaceItem_2423 = { { &NamespaceItem_2424.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__5, static_cast<REF ZSerializableBase::*>(&ZHM3LevelControlM11::m_rHellMusic) };
ZDataProperty<ZGEOMREF> cProperties::NamespaceItem_2424 = { { &NamespaceItem_2425.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__5, static_cast<REF ZSerializableBase::*>(&ZHM3LevelControlM11::m_rKaraokeMusic) };
ZDataProperty<ZGEOMREF> cProperties::NamespaceItem_2425 = { { &NamespaceItem_2426.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__5, static_cast<REF ZSerializableBase::*>(&ZHM3LevelControlM11::m_rKaraokeVoice) };
ZDataProperty<ZGEOMREF> cProperties::NamespaceItem_2426 = { { &NamespaceItem_2427.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__5, static_cast<REF ZSerializableBase::*>(&ZHM3LevelControlM11::m_rHackValidHitmanPos) };
ZDataProperty<bool> cProperties::NamespaceItem_2427 = { { &NamespaceItem_2428.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__1, static_cast<bool ZSerializableBase::*>(&ZHM3LevelControlM11::m_bKaraokeMusicPlaying) };
ZDataProperty<bool> cProperties::NamespaceItem_2428 = { { &NamespaceItem_2429.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__1, static_cast<bool ZSerializableBase::*>(&ZHM3LevelControlM11::m_bKaraokeVoicePlaying) };
ZDataProperty<bool> cProperties::NamespaceItem_2429 = { { &NamespaceItem_2430.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__1, static_cast<bool ZSerializableBase::*>(&ZHM3LevelControlM11::m_bColiCheckArranger) };
ZDataProperty<bool> cProperties::NamespaceItem_2430 = { { &NamespaceItem_2431.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__1, static_cast<bool ZSerializableBase::*>(&ZHM3LevelControlM11::m_bColiCheckAngel) };
ZDataProperty<ZHM3Actor *> cProperties::NamespaceItem_2431 = { { &NamespaceItem_2432.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__92, static_cast<ZHM3Actor *ZSerializableBase::*>(&ZHM3LevelControlM11::m_pArranger) };
ZDataProperty<ZHM3Actor *> cProperties::NamespaceItem_2432 = { { &NamespaceItem_2433.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__92, static_cast<ZHM3Actor *ZSerializableBase::*>(&ZHM3LevelControlM11::m_pAngel) };
ZDataProperty<ZHM3Item *[3]> cProperties::NamespaceItem_2433 = { { &NamespaceItem_2434.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__151, static_cast<ZHM3Item * (ZSerializableBase::*)[3]>(&ZHM3LevelControlM11::m_pColiCheckItem) };
ZDataProperty<ZHM3Actor *[3]> cProperties::NamespaceItem_2434 = { { &NamespaceItem_2435.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__152, static_cast<ZHM3Actor * (ZSerializableBase::*)[3]>(&ZHM3LevelControlM11::m_pColiCheckActor) };
ZDataProperty<float[3]> cProperties::NamespaceItem_2435 = { { &NamespaceItem_2436.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__153, static_cast<float (ZSerializableBase::*)[3]>(&ZHM3LevelControlM11::m_fColiCheckLength) };
ZDataProperty<float> cProperties::NamespaceItem_2436 = { { &NamespaceItem_2437.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__11, static_cast<float ZSerializableBase::*>(&ZHM3LevelControlM11::m_fTimeNoDamage) };
ZDataProperty<float> cProperties::NamespaceItem_2437 = { { &NamespaceItem_2438.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__11, static_cast<float ZSerializableBase::*>(&ZHM3LevelControlM11::m_fWaterBoxSendTime) };
ZDataProperty<bool> cProperties::NamespaceItem_2438 = { { &NamespaceItem_2439.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__1, static_cast<bool ZSerializableBase::*>(&ZHM3LevelControlM11::m_bBurnArranger) };
ZDataProperty<float> cProperties::NamespaceItem_2439 = { { &NamespaceItem_2440.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__11, static_cast<float ZSerializableBase::*>(&ZHM3LevelControlM11::m_fTimeBurnArranger) };
ZDataProperty<ZGEOMREF> cProperties::NamespaceItem_2440 = { { &NamespaceItem_2441.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__5, static_cast<REF ZSerializableBase::*>(&ZHM3LevelControlM11::m_rSpittingPerson) };
ZDataProperty<bool> cProperties::NamespaceItem_2441 = { { &NamespaceItem_2442.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__1, static_cast<bool ZSerializableBase::*>(&ZHM3LevelControlM11::m_bProjectorRunning) };
ZDataProperty<unsigned int> cProperties::NamespaceItem_2442 = { { &NamespaceItem_2443.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__26, static_cast<unsigned int ZSerializableBase::*>(&ZHM3LevelControlM11::m_rKaraokeVocals) };
ZDataProperty<ZGEOMREF> cProperties::NamespaceItem_2443 = { { &NamespaceItem_2444.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__5, static_cast<REF ZSerializableBase::*>(&ZHM3LevelControlM11::m_rKaraokeSinger) };
ZDataProperty<float> cProperties::NamespaceItem_2444 = { { &NamespaceItem_2445.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__11, static_cast<float ZSerializableBase::*>(&ZHM3LevelControlM11::m_TimeKaraokeStarted) };
ZDataProperty<ZGEOMREF> cProperties::NamespaceItem_2445 = { { 0, 0, FILTER_SavedGame }, &VirtualTable_DP__5, static_cast<REF ZSerializableBase::*>(&ZHM3LevelControlM11::m_rCrowdController) };
ZEnumEntry cProperties::NamespaceItem_2452_COVERBOX = { 0, COVERBOX, "COVERBOX" };
ZEnumEntry cProperties::NamespaceItem_2452_COVERCYLINDER = { &NamespaceItem_2452_COVERBOX, COVERCYLINDER, "COVERCYLINDER" };
ZEnumInfo cProperties::NamespaceItem_2452 = { &NamespaceItem_2452_COVERCYLINDER, "eType", 4 };

ZPropertyInfo ZDummy::Info = { &cProperties::NamespaceItem_2454.m_Node, &ZSTDOBJ::Info, 0 };
ZDataProperty<float[3]> cProperties::NamespaceItem_2454 = { { &NamespaceItem_2455.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__12, static_cast<float (ZSerializableBase::*)[3]>(&ZDummy::m_vDimensions) };
ZEnumProperty cProperties::NamespaceItem_2455 = { { 0, 0, FILTER_LevelFile }, &VirtualTable_EP, reinterpret_cast<EnumValue ZSerializableBase::*>(&ZDummy::m_Type), &NamespaceItem_2452 };

ZPropertyInfo ZDummyArrow::Info = { &cProperties::NamespaceItem_2457.m_Node, &ZSTDOBJ::Info, 0 };
ZEnumProperty cProperties::NamespaceItem_2457 = { { 0, 0, FILTER_LevelFile }, &VirtualTable_EP, reinterpret_cast<EnumValue ZSerializableBase::*>(&ZDummyArrow::m_Type), &NamespaceItem_2452 };

ZPropertyInfo ZDummyCylinder::Info = { &cProperties::NamespaceItem_2459.m_Node, &ZSTDOBJ::Info, 0 };
ZDataProperty<float> cProperties::NamespaceItem_2459 = { { &NamespaceItem_2460.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__11, static_cast<float ZSerializableBase::*>(&ZDummyCylinder::m_Height) };
ZDataProperty<float> cProperties::NamespaceItem_2460 = { { &NamespaceItem_2461.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__11, static_cast<float ZSerializableBase::*>(&ZDummyCylinder::m_Radius) };
ZEnumProperty cProperties::NamespaceItem_2461 = { { 0, 0, FILTER_LevelFile }, &VirtualTable_EP, reinterpret_cast<EnumValue ZSerializableBase::*>(&ZDummyCylinder::m_Type), &NamespaceItem_2452 };

ZPropertyInfo ZKerningFont::Info = { &cProperties::NamespaceItem_2468.m_Node, &ZTTFONT::Info, 0 };
ZDataProperty<int> cProperties::NamespaceItem_2468 = { { 0, 0, FILTER_LevelFile }, &VirtualTable_DP__7, static_cast<int ZSerializableBase::*>(&ZKerningFont::m_iExtraKerning) };

ZPropertyInfo ZShadowMesh::Info = { 0, &ZSTDOBJ::Info, 0 };

ZPropertyInfo ZCloth::Info = { &cProperties::NamespaceItem_2476.m_Node, &ZSTDOBJ::Info, 0 };
ZEnumEntry cProperties::NamespaceItem_2474_NONE = { 0, ZCloth::NONE, "NONE" };
ZEnumEntry cProperties::NamespaceItem_2474_HERO = { &NamespaceItem_2474_NONE, ZCloth::HERO, "HERO" };
ZEnumEntry cProperties::NamespaceItem_2474_ALL = { &NamespaceItem_2474_HERO, ZCloth::ALL, "ALL" };
ZEnumInfo cProperties::NamespaceItem_2474 = { &NamespaceItem_2474_ALL, "ActorCollisionType", 4 };
ZEnumEntry cProperties::NamespaceItem_2475_NO = { 0, ZCloth::NO, "NO" };
ZEnumEntry cProperties::NamespaceItem_2475_STATIC = { &NamespaceItem_2475_NO, ZCloth::STATIC, "STATIC" };
ZEnumEntry cProperties::NamespaceItem_2475_PERLIN = { &NamespaceItem_2475_STATIC, ZCloth::PERLIN, "PERLIN" };
ZEnumEntry cProperties::NamespaceItem_2475_MOVEMENTBASED = { &NamespaceItem_2475_PERLIN, ZCloth::MOVEMENTBASED, "MOVEMENTBASED" };
ZEnumInfo cProperties::NamespaceItem_2475 = { &NamespaceItem_2475_MOVEMENTBASED, "WindType", 4 };
ZDataProperty<unsigned int> cProperties::NamespaceItem_2476 = { { &NamespaceItem_2477.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__6, static_cast<unsigned int ZSerializableBase::*>(&ZCloth::m_iIterations) };
ZDataProperty<unsigned int> cProperties::NamespaceItem_2477 = { { &NamespaceItem_2478.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__6, static_cast<unsigned int ZSerializableBase::*>(&ZCloth::m_iMaxNrVisible) };
ZEnumProperty cProperties::NamespaceItem_2478 = { { &NamespaceItem_2479.m_Node, 0, FILTER_LevelFile }, &VirtualTable_EP, reinterpret_cast<EnumValue ZSerializableBase::*>(&ZCloth::m_iActorCollision), &NamespaceItem_2474 };
ZEnumProperty cProperties::NamespaceItem_2479 = { { &NamespaceItem_2480.m_Node, 0, FILTER_LevelFile }, &VirtualTable_EP, reinterpret_cast<EnumValue ZSerializableBase::*>(&ZCloth::m_iUseWind), &NamespaceItem_2475 };
ZDataProperty<float[3]> cProperties::NamespaceItem_2480 = { { &NamespaceItem_2481.m_Node, 0, FILTER_LevelFile | FILTER_SavedGame }, &VirtualTable_DP__12, static_cast<float (ZSerializableBase::*)[3]>(&ZCloth::m_WindSpeed) };
ZDataProperty<float> cProperties::NamespaceItem_2481 = { { &NamespaceItem_2482.m_Node, 0, FILTER_LevelFile | FILTER_SavedGame }, &VirtualTable_DP__11, static_cast<float ZSerializableBase::*>(&ZCloth::m_fElasticity) };
ZDataProperty<float> cProperties::NamespaceItem_2482 = { { &NamespaceItem_2483.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__11, static_cast<float ZSerializableBase::*>(&ZCloth::m_fGravity) };
ZDataProperty<float> cProperties::NamespaceItem_2483 = { { &NamespaceItem_2484.m_Node, 0, FILTER_LevelFile | FILTER_SavedGame }, &VirtualTable_DP__11, static_cast<float ZSerializableBase::*>(&ZCloth::m_fDamping) };
ZVirtualProperty<REFTAB32> cProperties::NamespaceItem_2484 = {
    { &NamespaceItem_2485.m_Node, 0, FILTER_LevelFile }, &VirtualTable_VP__4,
    static_cast<void (ZSerializableBase::*)(REFTAB32 &)>(&ZCloth::GetAnchorBoxes),
    static_cast<void (ZSerializableBase::*)(const REFTAB32 &)>(&ZCloth::SetAnchorBoxes)
};
ZVirtualProperty<REFTAB32> cProperties::NamespaceItem_2485 = {
    { &NamespaceItem_2486.m_Node, 0, FILTER_LevelFile }, &VirtualTable_VP__4,
    static_cast<void (ZSerializableBase::*)(REFTAB32 &)>(&ZCloth::GetCollisionPlanes),
    static_cast<void (ZSerializableBase::*)(const REFTAB32 &)>(&ZCloth::SetCollisionPlanes)
};
ZVirtualProperty<unsigned int> cProperties::NamespaceItem_2486 = {
    { &NamespaceItem_2487.m_Node, 0, FILTER_LevelFile }, &VirtualTable_VP__6,
    static_cast<void (ZSerializableBase::*)(unsigned int &)>(&ZCloth::GetClothConstraints),
    static_cast<void (ZSerializableBase::*)(const unsigned int &)>(&ZCloth::SetClothConstraints)
};
ZDataProperty<float[3]> cProperties::NamespaceItem_2487 = { { 0, 0, FILTER_SavedGame }, &VirtualTable_DP__12, static_cast<float (ZSerializableBase::*)[3]>(&ZCloth::m_OldPosition) };

ZPropertyInfo ZTie::Info = { &cProperties::NamespaceItem_2489.m_Node, &ZCloth::Info, 0 };
ZDataProperty<bool> cProperties::NamespaceItem_2489 = { { &NamespaceItem_2490.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__1, static_cast<bool ZSerializableBase::*>(&ZTie::m_bHidden) };
ZDataProperty<bool> cProperties::NamespaceItem_2490 = { { 0, 0, FILTER_SavedGame }, &VirtualTable_DP__1, static_cast<bool ZSerializableBase::*>(&ZTie::m_bHiddenInMirror) };
ZEnumEntry cProperties::NamespaceItem_2492_eDoor = { 0, eDoor, "eDoor" };
ZEnumEntry cProperties::NamespaceItem_2492_eElevator = { &NamespaceItem_2492_eDoor, eElevator, "eElevator" };
ZEnumInfo cProperties::NamespaceItem_2492 = { &NamespaceItem_2492_eElevator, "eControlledObjecttype", 4 };

ZPropertyInfo CKeycardReader::Info = { &cProperties::NamespaceItem_2495.m_Node, &ZEventBase::Info, 0 };
ZDataProperty<ZAction *> cProperties::NamespaceItem_2495 = { { &NamespaceItem_2496.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__40, static_cast<ZAction *ZSerializableBase::*>(&CKeycardReader::m_pAction) };
ZDataProperty<ZGEOMREF> cProperties::NamespaceItem_2496 = { { &NamespaceItem_2497.m_Node, 0, FILTER_LevelFile | FILTER_SavedGame }, &VirtualTable_DP__5, static_cast<REF ZSerializableBase::*>(&CKeycardReader::m_rControlledObject) };
ZDataProperty<ZRTString> cProperties::NamespaceItem_2497 = { { &NamespaceItem_2498.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__16, static_cast<ZRTString ZSerializableBase::*>(&CKeycardReader::m_szKeyCardTemplates) };
ZDataProperty<ZRTString> cProperties::NamespaceItem_2498 = { { &NamespaceItem_2499.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__16, static_cast<ZRTString ZSerializableBase::*>(&CKeycardReader::m_szKeyCard) };
ZDataProperty<ZMsg> cProperties::NamespaceItem_2499 = { { &NamespaceItem_2500.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__15, static_cast<ZMSG ZSerializableBase::*>(&CKeycardReader::m_msgObjectActivator) };
ZDataProperty<ZAUDIOREF> cProperties::NamespaceItem_2500 = { { &NamespaceItem_2501.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__22, static_cast<uint32 ZSerializableBase::*>(&CKeycardReader::m_sValidCardSound) };
ZDataProperty<ZAUDIOREF> cProperties::NamespaceItem_2501 = { { &NamespaceItem_2502.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__22, static_cast<uint32 ZSerializableBase::*>(&CKeycardReader::m_sInvalidCardSound) };
ZDataProperty<REFTAB> cProperties::NamespaceItem_2502 = { { &NamespaceItem_2503.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__3, static_cast<REFTAB ZSerializableBase::*>(&CKeycardReader::m_rValidKeyCardTemplates) };
ZDataProperty<REFTAB> cProperties::NamespaceItem_2503 = { { &NamespaceItem_2504.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__3, static_cast<REFTAB ZSerializableBase::*>(&CKeycardReader::m_rValidKeycardItems) };
ZDataProperty<bool> cProperties::NamespaceItem_2504 = { { &NamespaceItem_2505.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__1, static_cast<bool ZSerializableBase::*>(&CKeycardReader::m_bElevRequested) };
ZDataProperty<bool> cProperties::NamespaceItem_2505 = { { &NamespaceItem_2506.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__1, static_cast<bool ZSerializableBase::*>(&CKeycardReader::m_bUseLnkAction) };
ZEnumProperty cProperties::NamespaceItem_2506 = { { 0, 0, FILTER_SavedGame }, &VirtualTable_EP, reinterpret_cast<EnumValue ZSerializableBase::*>(&CKeycardReader::m_eObjectType), &NamespaceItem_2492 };

ZPropertyInfo ZActor::Info = { &cProperties::NamespaceItem_2517.m_Node, &ZLNKWHANDS::Info, 0 };
ZDataProperty<REFTAB *> cProperties::NamespaceItem_2517 = { { 0, 0, FILTER_LevelFile }, &VirtualTable_DP__36, static_cast<REFTAB *ZSerializableBase::*>(&ZActor::m_pAudibleRoomList) };
ZEnumEntry cProperties::NamespaceItem_2519_eGClosed = { 0, eGClosed, "eGClosed" };
ZEnumEntry cProperties::NamespaceItem_2519_eGOpened = { &NamespaceItem_2519_eGClosed, eGOpened, "eGOpened" };
ZEnumEntry cProperties::NamespaceItem_2519_eGOpening = { &NamespaceItem_2519_eGOpened, eGOpening, "eGOpening" };
ZEnumEntry cProperties::NamespaceItem_2519_eGClosing = { &NamespaceItem_2519_eGOpening, eGClosing, "eGClosing" };
ZEnumInfo cProperties::NamespaceItem_2519 = { &NamespaceItem_2519_eGClosing, "eGarageState", 4 };

ZPropertyInfo ZHM3LevelControlM05::Info = { &cProperties::NamespaceItem_2521.m_Node, &ZHM3LevelControl::Info, 0 };
ZDataProperty<REFTAB32> cProperties::NamespaceItem_2521 = { { &NamespaceItem_2522.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__4, static_cast<REFTAB32 ZSerializableBase::*>(&ZHM3LevelControlM05::m_BeginningItems) };
ZDataProperty<REFTAB32> cProperties::NamespaceItem_2522 = { { &NamespaceItem_2523.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__4, static_cast<REFTAB32 ZSerializableBase::*>(&ZHM3LevelControlM05::m_rtClothlist) };
ZDataProperty<ZSDOwner> cProperties::NamespaceItem_2523 = { { &NamespaceItem_2524.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__19, static_cast<ZSDOwner ZSerializableBase::*>(&ZHM3LevelControlM05::m_Music) };
ZDataProperty<ZGEOMREF> cProperties::NamespaceItem_2524 = { { &NamespaceItem_2525.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__5, static_cast<REF ZSerializableBase::*>(&ZHM3LevelControlM05::m_rSecurityDevice) };
ZDataProperty<REFTAB32> cProperties::NamespaceItem_2525 = { { &NamespaceItem_2526.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__4, static_cast<REFTAB32 ZSerializableBase::*>(&ZHM3LevelControlM05::m_rtSuitcaseBoxes) };
ZDataProperty<ZGEOMREF> cProperties::NamespaceItem_2526 = { { &NamespaceItem_2527.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__5, static_cast<REF ZSerializableBase::*>(&ZHM3LevelControlM05::m_rWaterSplashParticleSystem) };
ZDataProperty<REFTAB> cProperties::NamespaceItem_2527 = { { &NamespaceItem_2528.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__3, static_cast<REFTAB ZSerializableBase::*>(&ZHM3LevelControlM05::m_lBurn) };
ZDataProperty<REFTAB> cProperties::NamespaceItem_2528 = { { &NamespaceItem_2529.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__3, static_cast<REFTAB ZSerializableBase::*>(&ZHM3LevelControlM05::m_lBurnFireEmitters) };
ZDataProperty<REFTAB> cProperties::NamespaceItem_2529 = { { &NamespaceItem_2530.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__3, static_cast<REFTAB ZSerializableBase::*>(&ZHM3LevelControlM05::m_lBurnSmokeEmitters) };
ZDataProperty<ZGEOMREF> cProperties::NamespaceItem_2530 = { { &NamespaceItem_2531.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__5, static_cast<REF ZSerializableBase::*>(&ZHM3LevelControlM05::m_rCameraGuard01) };
ZDataProperty<ZGEOMREF> cProperties::NamespaceItem_2531 = { { &NamespaceItem_2532.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__5, static_cast<REF ZSerializableBase::*>(&ZHM3LevelControlM05::m_rCameraGuard02) };
ZDataProperty<ZGEOMREF> cProperties::NamespaceItem_2532 = { { &NamespaceItem_2533.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__5, static_cast<REF ZSerializableBase::*>(&ZHM3LevelControlM05::m_rCaterer) };
ZDataProperty<ZGEOMREF> cProperties::NamespaceItem_2533 = { { &NamespaceItem_2534.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__5, static_cast<REF ZSerializableBase::*>(&ZHM3LevelControlM05::m_rWitness) };
ZDataProperty<ZGEOMREF> cProperties::NamespaceItem_2534 = { { &NamespaceItem_2535.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__5, static_cast<REF ZSerializableBase::*>(&ZHM3LevelControlM05::m_rWitnessWife) };
ZDataProperty<ZGEOMREF> cProperties::NamespaceItem_2535 = { { &NamespaceItem_2536.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__5, static_cast<REF ZSerializableBase::*>(&ZHM3LevelControlM05::m_rWifeBurnedModel) };
ZDataProperty<ZGEOMREF> cProperties::NamespaceItem_2536 = { { &NamespaceItem_2537.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__5, static_cast<REF ZSerializableBase::*>(&ZHM3LevelControlM05::m_rBBQ) };
ZDataProperty<ZGEOMREF> cProperties::NamespaceItem_2537 = { { &NamespaceItem_2538.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__5, static_cast<REF ZSerializableBase::*>(&ZHM3LevelControlM05::m_rGarageDoor) };
ZDataProperty<ZGEOMREF> cProperties::NamespaceItem_2538 = { { &NamespaceItem_2539.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__5, static_cast<REF ZSerializableBase::*>(&ZHM3LevelControlM05::m_rGarageDoorActionArea) };
ZDataProperty<ZGEOMREF> cProperties::NamespaceItem_2539 = { { &NamespaceItem_2540.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__5, static_cast<REF ZSerializableBase::*>(&ZHM3LevelControlM05::m_rExitBox) };
ZDataProperty<ZGEOMREF> cProperties::NamespaceItem_2540 = { { &NamespaceItem_2541.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__5, static_cast<REF ZSerializableBase::*>(&ZHM3LevelControlM05::m_rDonutCrate) };
ZDataProperty<ZGEOMREF> cProperties::NamespaceItem_2541 = { { &NamespaceItem_2542.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__5, static_cast<REF ZSerializableBase::*>(&ZHM3LevelControlM05::m_rDonutHack) };
ZDataProperty<ZGEOMREF> cProperties::NamespaceItem_2542 = { { &NamespaceItem_2543.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__5, static_cast<REF ZSerializableBase::*>(&ZHM3LevelControlM05::m_rAirgun) };
ZDataProperty<ZGEOMREF> cProperties::NamespaceItem_2543 = { { &NamespaceItem_2544.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__5, static_cast<REF ZSerializableBase::*>(&ZHM3LevelControlM05::m_rDarts) };
ZDataProperty<ZGEOMREF> cProperties::NamespaceItem_2544 = { { &NamespaceItem_2545.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__5, static_cast<REF ZSerializableBase::*>(&ZHM3LevelControlM05::m_rGarageDoorSound) };
ZDataProperty<ZGEOMREF> cProperties::NamespaceItem_2545 = { { &NamespaceItem_2546.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__5, static_cast<REF ZSerializableBase::*>(&ZHM3LevelControlM05::m_rGaragePathfinderExitBox) };
ZEnumProperty cProperties::NamespaceItem_2546 = { { &NamespaceItem_2547.m_Node, 0, FILTER_SavedGame }, &VirtualTable_EP, reinterpret_cast<EnumValue ZSerializableBase::*>(&ZHM3LevelControlM05::m_eState), &NamespaceItem_2519 };
ZDataProperty<bool> cProperties::NamespaceItem_2547 = { { &NamespaceItem_2548.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__1, static_cast<bool ZSerializableBase::*>(&ZHM3LevelControlM05::m_bBurnWife) };
ZDataProperty<float> cProperties::NamespaceItem_2548 = { { &NamespaceItem_2549.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__11, static_cast<float ZSerializableBase::*>(&ZHM3LevelControlM05::m_fTimeSmokeWife) };
ZDataProperty<float> cProperties::NamespaceItem_2549 = { { &NamespaceItem_2550.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__11, static_cast<float ZSerializableBase::*>(&ZHM3LevelControlM05::m_fTimeBurnWife) };
ZDataProperty<float> cProperties::NamespaceItem_2550 = { { &NamespaceItem_2551.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__11, static_cast<float ZSerializableBase::*>(&ZHM3LevelControlM05::m_fTimeEmitBurnWife) };
ZDataProperty<float> cProperties::NamespaceItem_2551 = { { &NamespaceItem_2552.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__11, static_cast<float ZSerializableBase::*>(&ZHM3LevelControlM05::m_fNewEmitTime) };
ZDataProperty<bool> cProperties::NamespaceItem_2552 = { { 0, 0, FILTER_SavedGame }, &VirtualTable_DP__1, static_cast<bool ZSerializableBase::*>(&ZHM3LevelControlM05::m_bNecklacePickedUp) };

ZPropertyInfo ZHM3LevelControlHideout::Info = { &cProperties::NamespaceItem_2554.m_Node, &ZEventBase::Info, 0 };
ZDataProperty<REFTAB32> cProperties::NamespaceItem_2554 = { { &NamespaceItem_2555.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__4, static_cast<REFTAB32 ZSerializableBase::*>(&ZHM3LevelControlHideout::m_BeginningItems) };
ZDataProperty<REFTAB32> cProperties::NamespaceItem_2555 = { { &NamespaceItem_2556.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__4, static_cast<REFTAB32 ZSerializableBase::*>(&ZHM3LevelControlHideout::m_rtClothlist) };
ZDataProperty<ZSDOwner> cProperties::NamespaceItem_2556 = { { &NamespaceItem_2557.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__19, static_cast<ZSDOwner ZSerializableBase::*>(&ZHM3LevelControlHideout::m_Music) };
ZDataProperty<ZGEOMREF> cProperties::NamespaceItem_2557 = { { &NamespaceItem_2558.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__5, static_cast<REF ZSerializableBase::*>(&ZHM3LevelControlHideout::m_rSecurityDevice) };
ZDataProperty<REFTAB32> cProperties::NamespaceItem_2558 = { { &NamespaceItem_2559.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__4, static_cast<REFTAB32 ZSerializableBase::*>(&ZHM3LevelControlHideout::m_rtSuitcaseBoxes) };
ZDataProperty<ZGEOMREF> cProperties::NamespaceItem_2559 = { { 0, 0, FILTER_LevelFile }, &VirtualTable_DP__5, static_cast<REF ZSerializableBase::*>(&ZHM3LevelControlHideout::m_rWaterSplashParticleSystem) };

ZPropertyInfo ZCigs::Info = { 0, &ZAllocMany::Info, 0 };

ZPropertyInfo ZRequireMatPosSpeed::Info = { &cProperties::NamespaceItem_2570.m_Node, &ZEventBase::Info, 0 };
ZDataProperty<float[3]> cProperties::NamespaceItem_2570 = { { &NamespaceItem_2571.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__12, static_cast<float (ZSerializableBase::*)[3]>(&ZRequireMatPosSpeed::m_vRandomDirection) };
ZDataProperty<float[3]> cProperties::NamespaceItem_2571 = { { &NamespaceItem_2572.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__12, static_cast<float (ZSerializableBase::*)[3]>(&ZRequireMatPosSpeed::m_vRandomPosition) };
ZDataProperty<float[3]> cProperties::NamespaceItem_2572 = { { &NamespaceItem_2573.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__12, static_cast<float (ZSerializableBase::*)[3]>(&ZRequireMatPosSpeed::m_vRotationSpeed) };
ZDataProperty<float[3]> cProperties::NamespaceItem_2573 = { { &NamespaceItem_2574.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__12, static_cast<float (ZSerializableBase::*)[3]>(&ZRequireMatPosSpeed::m_vRotationSpeedMultiplier) };
ZDataProperty<float[3]> cProperties::NamespaceItem_2574 = { { 0, 0, FILTER_LevelFile }, &VirtualTable_DP__12, static_cast<float (ZSerializableBase::*)[3]>(&ZRequireMatPosSpeed::m_vSpeed) };

ZPropertyInfo ZGeomParticle::Info = { &cProperties::NamespaceItem_2576.m_Node, &ZEventBase::Info, 0 };
ZDataProperty<float> cProperties::NamespaceItem_2576 = { { &NamespaceItem_2577.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__69, static_cast<float ZSerializableBase::*>(&ZGeomParticle::m_fTime) };
ZDataProperty<bool> cProperties::NamespaceItem_2577 = { { &NamespaceItem_2578.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__1, static_cast<bool ZSerializableBase::*>(&ZGeomParticle::m_bColi) };
ZDataProperty<bool> cProperties::NamespaceItem_2578 = { { &NamespaceItem_2579.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__1, static_cast<bool ZSerializableBase::*>(&ZGeomParticle::m_bMatrixAllign) };
ZDataProperty<float[3]> cProperties::NamespaceItem_2579 = { { &NamespaceItem_2580.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__12, static_cast<float (ZSerializableBase::*)[3]>(&ZGeomParticle::m_vSpeed) };
ZDataProperty<float[3]> cProperties::NamespaceItem_2580 = { { &NamespaceItem_2581.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__12, static_cast<float (ZSerializableBase::*)[3]>(&ZGeomParticle::m_vGravity) };
ZDataProperty<float> cProperties::NamespaceItem_2581 = { { &NamespaceItem_2582.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__69, static_cast<float ZSerializableBase::*>(&ZGeomParticle::m_fDrag) };
ZDataProperty<float> cProperties::NamespaceItem_2582 = { { &NamespaceItem_2583.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__69, static_cast<float ZSerializableBase::*>(&ZGeomParticle::m_fFriction) };
ZDataProperty<float> cProperties::NamespaceItem_2583 = { { &NamespaceItem_2584.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__69, static_cast<float ZSerializableBase::*>(&ZGeomParticle::m_fElasticity) };
ZDataProperty<int> cProperties::NamespaceItem_2584 = { { &NamespaceItem_2585.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__7, static_cast<int ZSerializableBase::*>(&ZGeomParticle::m_lRecursion) };
ZDataProperty<bool> cProperties::NamespaceItem_2585 = { { &NamespaceItem_2586.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__1, static_cast<bool ZSerializableBase::*>(&ZGeomParticle::m_bDeleteEmptyParent) };
ZDataProperty<bool> cProperties::NamespaceItem_2586 = { { &NamespaceItem_2587.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__1, static_cast<bool ZSerializableBase::*>(&ZGeomParticle::m_bDeactivate) };
ZDataProperty<ZAUDIOREF> cProperties::NamespaceItem_2587 = { { &NamespaceItem_2588.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__22, static_cast<uint32 ZSerializableBase::*>(&ZGeomParticle::m_rImpactSound) };
ZDataProperty<ZAUDIOREF> cProperties::NamespaceItem_2588 = { { &NamespaceItem_2589.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__22, static_cast<uint32 ZSerializableBase::*>(&ZGeomParticle::m_rMaterial) };
ZDataProperty<bool> cProperties::NamespaceItem_2589 = { { 0, 0, FILTER_LevelFile }, &VirtualTable_DP__1, static_cast<bool ZSerializableBase::*>(&ZGeomParticle::m_bRandomDirection) };

ZPropertyInfo ZWheelChairLock::Info = { &cProperties::NamespaceItem_2597.m_Node, &ZEventBase::Info, 0 };
ZDataProperty<ZGEOMREF> cProperties::NamespaceItem_2597 = { { 0, 0, FILTER_LevelFile }, &VirtualTable_DP__5, static_cast<REF ZSerializableBase::*>(&ZWheelChairLock::m_rActor) };

ZPropertyInfo ZHM3CameraBullet::Info = { &cProperties::NamespaceItem_2600.m_Node, &ZHM3CameraBase::Info, 0 };
ZDataProperty<ZGEOMREF> cProperties::NamespaceItem_2600 = { { &NamespaceItem_2601.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__5, static_cast<REF ZSerializableBase::*>(&ZHM3CameraBullet::m_rBullet) };
ZDataProperty<float[3]> cProperties::NamespaceItem_2601 = { { &NamespaceItem_2602.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__12, static_cast<float (ZSerializableBase::*)[3]>(&ZHM3CameraBullet::m_vOldPos) };
ZDataProperty<float> cProperties::NamespaceItem_2602 = { { &NamespaceItem_2603.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__11, static_cast<float ZSerializableBase::*>(&ZHM3CameraBullet::m_fOldTimeMultiplier) };
ZDataProperty<TIMETYPE> cProperties::NamespaceItem_2603 = { { 0, 0, FILTER_SavedGame }, &VirtualTable_DP__17, static_cast<TIMETYPE ZSerializableBase::*>(&ZHM3CameraBullet::m_fStartTime) };

ZPropertyInfo CEaseInOut::Info = { &cProperties::NamespaceItem_2614.m_Node, &RTP::cBase::Info, 0 };
ZDataProperty<float> cProperties::NamespaceItem_2614 = { { &NamespaceItem_2615.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__11, static_cast<float ZSerializableBase::*>(&CEaseInOut::m_fValueOn) };
ZDataProperty<float> cProperties::NamespaceItem_2615 = { { &NamespaceItem_2616.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__11, static_cast<float ZSerializableBase::*>(&CEaseInOut::m_fValueOff) };
ZDataProperty<float> cProperties::NamespaceItem_2616 = { { &NamespaceItem_2617.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__11, static_cast<float ZSerializableBase::*>(&CEaseInOut::m_fDiff) };
ZDataProperty<float> cProperties::NamespaceItem_2617 = { { &NamespaceItem_2618.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__11, static_cast<float ZSerializableBase::*>(&CEaseInOut::m_fValue) };
ZDataProperty<bool> cProperties::NamespaceItem_2618 = { { 0, 0, FILTER_SavedGame }, &VirtualTable_DP__1, static_cast<bool ZSerializableBase::*>(&CEaseInOut::m_bActive) };

ZPropertyInfo ZEventCameraAtGeom::Info = { &cProperties::NamespaceItem_2621.m_Node, &ZEventBase::Info, 0 };
ZDataProperty<ZGEOMREF> cProperties::NamespaceItem_2621 = { { &NamespaceItem_2622.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__5, static_cast<REF ZSerializableBase::*>(&ZEventCameraAtGeom::m_rAttachToGeom) };
ZDataProperty<ZGEOMREF> cProperties::NamespaceItem_2622 = { { &NamespaceItem_2623.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__5, static_cast<REF ZSerializableBase::*>(&ZEventCameraAtGeom::m_rLookAtGeom) };
ZDataProperty<int> cProperties::NamespaceItem_2623 = { { &NamespaceItem_2624.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__14, static_cast<int ZSerializableBase::*>(&ZEventCameraAtGeom::m_iTime) };
ZDataProperty<float> cProperties::NamespaceItem_2624 = { { &NamespaceItem_2625.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__11, static_cast<float ZSerializableBase::*>(&ZEventCameraAtGeom::m_fTimeOutCounter) };
ZDataProperty<int> cProperties::NamespaceItem_2625 = { { 0, 0, FILTER_SavedGame }, &VirtualTable_DP__7, static_cast<int ZSerializableBase::*>(&ZEventCameraAtGeom::m_iEventId) };

ZPropertyInfo ZClothTracker::Info = { &cProperties::NamespaceItem_2636.m_Node, &ZEventBase::Info, 0 };
ZDataProperty<float> cProperties::NamespaceItem_2636 = { { &NamespaceItem_2637.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__11, static_cast<float ZSerializableBase::*>(&ZClothTracker::m_fInspectTime) };
ZDataProperty<float> cProperties::NamespaceItem_2637 = { { &NamespaceItem_2638.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__11, static_cast<float ZSerializableBase::*>(&ZClothTracker::m_fDiffSpeedMult) };
ZDataProperty<int> cProperties::NamespaceItem_2638 = { { 0, 0, FILTER_SavedGame }, &VirtualTable_DP__14, static_cast<int ZSerializableBase::*>(&ZClothTracker::m_iCurrInspectCloth) };

ZPropertyInfo ZExtCharObj::Info = { 0, &ZCHAROBJ::Info, 0 };

ZPropertyInfo ZTemplate::Info = { 0, &ZGROUP::Info, 0 };

ZPropertyInfo ZInstance::Info = { 0, &ZGROUP::Info, 0 };

ZPropertyInfo ZMirrorIntact::Info = { &cProperties::NamespaceItem_2644.m_Node, &CCheckInside::Info, 0 };
ZDataProperty<ZGEOMREF> cProperties::NamespaceItem_2644 = { { &NamespaceItem_2645.m_Node, 0, FILTER_LevelFile | FILTER_SimpleRepack }, &VirtualTable_DP__5, static_cast<REF ZSerializableBase::*>(&ZMirrorIntact::m_rMirror) };
ZDataProperty<bool> cProperties::NamespaceItem_2645 = { { &NamespaceItem_2646.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__1, static_cast<bool ZSerializableBase::*>(&ZMirrorIntact::m_bMirrorBroken) };
ZDataProperty<bool> cProperties::NamespaceItem_2646 = { { 0, 0, FILTER_SavedGame }, &VirtualTable_DP__1, static_cast<bool ZSerializableBase::*>(&ZMirrorIntact::m_bHaveShotActivate) };

ZPropertyInfo ZHM3ItemTemplate::Info = { &cProperties::NamespaceItem_2664.m_Node, &ZItemTemplate::Info, 0 };
ZDataProperty<ZRTString> cProperties::NamespaceItem_2664 = { { &NamespaceItem_2665.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__16, static_cast<ZRTString ZSerializableBase::*>(&ZHM3ItemTemplate::m_szHM3NormalHoldAnim) };
ZDataProperty<ZRTString> cProperties::NamespaceItem_2665 = { { &NamespaceItem_2666.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__16, static_cast<ZRTString ZSerializableBase::*>(&ZHM3ItemTemplate::m_szHM3RunHoldAnim) };
ZDataProperty<ZRTString> cProperties::NamespaceItem_2666 = { { &NamespaceItem_2667.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__16, static_cast<ZRTString ZSerializableBase::*>(&ZHM3ItemTemplate::m_szActorHoldAnim) };
ZDataProperty<int> cProperties::NamespaceItem_2667 = { { &NamespaceItem_2668.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__14, static_cast<int ZSerializableBase::*>(&ZHM3ItemTemplate::m_nHM3NormalHoldAnimIdx) };
ZDataProperty<int> cProperties::NamespaceItem_2668 = { { &NamespaceItem_2669.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__14, static_cast<int ZSerializableBase::*>(&ZHM3ItemTemplate::m_nHM3RunHoldAnimIdx) };
ZDataProperty<int> cProperties::NamespaceItem_2669 = { { &NamespaceItem_2670.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__14, static_cast<int ZSerializableBase::*>(&ZHM3ItemTemplate::m_nActorHoldAnimIdx) };
ZDataProperty<unsigned char> cProperties::NamespaceItem_2670 = { { &NamespaceItem_2671.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__35, static_cast<unsigned char ZSerializableBase::*>(&ZHM3ItemTemplate::m_iNumBites) };
ZDataProperty<bool> cProperties::NamespaceItem_2671 = { { &NamespaceItem_2672.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__1, static_cast<bool ZSerializableBase::*>(&ZHM3ItemTemplate::m_bDrinkable) };
ZDataProperty<bool> cProperties::NamespaceItem_2672 = { { 0, 0, FILTER_LevelFile }, &VirtualTable_DP__1, static_cast<bool ZSerializableBase::*>(&ZHM3ItemTemplate::m_bEdible) };

ZPropertyInfo ZHM3Item::Info = { &cProperties::NamespaceItem_2676.m_Node, &ZItem::Info, 0 };
ZDataProperty<unsigned int> cProperties::NamespaceItem_2676 = { { &NamespaceItem_2677.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__6, static_cast<unsigned int ZSerializableBase::*>(&ZHM3Item::m_iNumBitesRemoved) };
ZDataProperty<bool> cProperties::NamespaceItem_2677 = { { &NamespaceItem_2679.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__1, static_cast<bool ZSerializableBase::*>(&ZHM3Item::m_bForceUnpickable) };
ZVirtualProperty<bool> cProperties::NamespaceItem_2679 = {
    { &NamespaceItem_2680.m_Node, 0, FILTER_LevelFile | FILTER_SavedGame }, &VirtualTable_VP__1,
    static_cast<void (ZSerializableBase::*)(bool &)>(&ZHM3Item::GetPropertyAnasteticInfected),
    static_cast<void (ZSerializableBase::*)(const bool &)>(&ZHM3Item::SetPropertyAnasteticInfected)
};
ZVirtualProperty<bool> cProperties::NamespaceItem_2680 = {
    { &NamespaceItem_2681.m_Node, 0, FILTER_LevelFile | FILTER_SavedGame }, &VirtualTable_VP__1,
    static_cast<void (ZSerializableBase::*)(bool &)>(&ZHM3Item::GetPropertyPoisonInfected),
    static_cast<void (ZSerializableBase::*)(const bool &)>(&ZHM3Item::SetPropertyPoisonInfected)
};
ZVirtualProperty<bool> cProperties::NamespaceItem_2681 = {
    { 0, 0, FILTER_LevelFile | FILTER_SavedGame }, &VirtualTable_VP__1,
    static_cast<void (ZSerializableBase::*)(bool &)>(&ZHM3Item::GetPropertyAphrodiciacInfected),
    static_cast<void (ZSerializableBase::*)(const bool &)>(&ZHM3Item::SetPropertyAphrodiciacInfected)
};

ZPropertyInfo ZHM3ItemTemplateContainer::Info = { &cProperties::NamespaceItem_2685.m_Node, &ZItemTemplateContainer::Info, 0 };
ZDataProperty<ZRTString> cProperties::NamespaceItem_2685 = { { &NamespaceItem_2686.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__16, static_cast<ZRTString ZSerializableBase::*>(&ZHM3ItemTemplateContainer::m_szHM3NormalHoldAnim) };
ZDataProperty<ZRTString> cProperties::NamespaceItem_2686 = { { &NamespaceItem_2687.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__16, static_cast<ZRTString ZSerializableBase::*>(&ZHM3ItemTemplateContainer::m_szHM3RunHoldAnim) };
ZDataProperty<ZRTString> cProperties::NamespaceItem_2687 = { { &NamespaceItem_2688.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__16, static_cast<ZRTString ZSerializableBase::*>(&ZHM3ItemTemplateContainer::m_szActorHoldAnim) };
ZDataProperty<int> cProperties::NamespaceItem_2688 = { { &NamespaceItem_2689.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__14, static_cast<int ZSerializableBase::*>(&ZHM3ItemTemplateContainer::m_nHM3NormalHoldAnimIdx) };
ZDataProperty<int> cProperties::NamespaceItem_2689 = { { &NamespaceItem_2690.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__14, static_cast<int ZSerializableBase::*>(&ZHM3ItemTemplateContainer::m_nHM3RunHoldAnimIdx) };
ZDataProperty<int> cProperties::NamespaceItem_2690 = { { 0, 0, FILTER_SavedGame }, &VirtualTable_DP__14, static_cast<int ZSerializableBase::*>(&ZHM3ItemTemplateContainer::m_nActorHoldAnimIdx) };

ZPropertyInfo ZHM3ItemContainer::Info = { &cProperties::NamespaceItem_2692.m_Node, &ZItemContainer::Info, 0 };
ZDataProperty<bool> cProperties::NamespaceItem_2692 = { { 0, 0, FILTER_LevelFile | FILTER_SavedGame }, &VirtualTable_DP__1, static_cast<bool ZSerializableBase::*>(&ZHM3ItemContainer::m_bForceUnpickable) };

ZPropertyInfo ZHM3ItemTemplateWeapon::Info = { &cProperties::NamespaceItem_2697.m_Node, &ZItemTemplateWeapon::Info, 0 };
ZEnumEntry cProperties::NamespaceItem_2694_eNoRandom = { 0, ZHM3ItemTemplateWeapon::eNoRandom, "eNoRandom" };
ZEnumEntry cProperties::NamespaceItem_2694_eXRandom = { &NamespaceItem_2694_eNoRandom, ZHM3ItemTemplateWeapon::eXRandom, "eXRandom" };
ZEnumEntry cProperties::NamespaceItem_2694_eYRandom = { &NamespaceItem_2694_eXRandom, ZHM3ItemTemplateWeapon::eYRandom, "eYRandom" };
ZEnumEntry cProperties::NamespaceItem_2694_eXYRandom = { &NamespaceItem_2694_eYRandom, ZHM3ItemTemplateWeapon::eXYRandom, "eXYRandom" };
ZEnumInfo cProperties::NamespaceItem_2694 = { &NamespaceItem_2694_eXYRandom, "EHM3RecoilRandom", 4 };
ZEnumEntry cProperties::NamespaceItem_2695_eNoScope = { 0, ZHM3ItemTemplateWeapon::eNoScope, "eNoScope" };
ZEnumEntry cProperties::NamespaceItem_2695_eNormal = { &NamespaceItem_2695_eNoScope, ZHM3ItemTemplateWeapon::eNormal, "eNormal" };
ZEnumEntry cProperties::NamespaceItem_2695_eHiTech = { &NamespaceItem_2695_eNormal, ZHM3ItemTemplateWeapon::eHiTech, "eHiTech" };
ZEnumInfo cProperties::NamespaceItem_2695 = { &NamespaceItem_2695_eHiTech, "EHM3WeaponScope", 4 };
ZEnumEntry cProperties::NamespaceItem_2696_eNotSilent = { 0, ZHM3ItemTemplateWeapon::eNotSilent, "eNotSilent" };
ZEnumEntry cProperties::NamespaceItem_2696_eSilentLowVelocityAmmo = { &NamespaceItem_2696_eNotSilent, ZHM3ItemTemplateWeapon::eSilentLowVelocityAmmo, "eSilentLowVelocityAmmo" };
ZEnumEntry cProperties::NamespaceItem_2696_eSilentUpTo20 = { &NamespaceItem_2696_eSilentLowVelocityAmmo, ZHM3ItemTemplateWeapon::eSilentUpTo20, "eSilentUpTo20" };
ZEnumEntry cProperties::NamespaceItem_2696_eSilentOver20 = { &NamespaceItem_2696_eSilentUpTo20, ZHM3ItemTemplateWeapon::eSilentOver20, "eSilentOver20" };
ZEnumEntry cProperties::NamespaceItem_2696_eSilentWithNoEvent = { &NamespaceItem_2696_eSilentOver20, ZHM3ItemTemplateWeapon::eSilentWithNoEvent, "eSilentWithNoEvent" };
ZEnumInfo cProperties::NamespaceItem_2696 = { &NamespaceItem_2696_eSilentWithNoEvent, "ESilencerType", 4 };
ZEnumProperty cProperties::NamespaceItem_2697 = { { &NamespaceItem_2698.m_Node, 0, FILTER_LevelFile | FILTER_SavedGame }, &VirtualTable_EP, reinterpret_cast<EnumValue ZSerializableBase::*>(&ZHM3ItemTemplateWeapon::m_eHM3RecoilRandom), &NamespaceItem_2694 };
ZDataProperty<float> cProperties::NamespaceItem_2698 = { { &NamespaceItem_2699.m_Node, 0, FILTER_LevelFile | FILTER_SavedGame }, &VirtualTable_DP__11, static_cast<float ZSerializableBase::*>(&ZHM3ItemTemplateWeapon::m_fRecoilStrengthX) };
ZDataProperty<float> cProperties::NamespaceItem_2699 = { { &NamespaceItem_2700.m_Node, 0, FILTER_LevelFile | FILTER_SavedGame }, &VirtualTable_DP__11, static_cast<float ZSerializableBase::*>(&ZHM3ItemTemplateWeapon::m_fRecoilStrengthY) };
ZEnumProperty cProperties::NamespaceItem_2700 = { { &NamespaceItem_2701.m_Node, 0, FILTER_LevelFile | FILTER_SavedGame }, &VirtualTable_EP, reinterpret_cast<EnumValue ZSerializableBase::*>(&ZHM3ItemTemplateWeapon::m_eScope), &NamespaceItem_2695 };
ZDataProperty<ZRTString> cProperties::NamespaceItem_2701 = { { &NamespaceItem_2702.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__16, static_cast<ZRTString ZSerializableBase::*>(&ZHM3ItemTemplateWeapon::m_pAnimNameActorReload) };
ZDataProperty<ZRTString> cProperties::NamespaceItem_2702 = { { &NamespaceItem_2703.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__16, static_cast<ZRTString ZSerializableBase::*>(&ZHM3ItemTemplateWeapon::m_pAnimNameActorChamber) };
ZDataProperty<ZRTString> cProperties::NamespaceItem_2703 = { { &NamespaceItem_2704.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__16, static_cast<ZRTString ZSerializableBase::*>(&ZHM3ItemTemplateWeapon::m_pAnimName1stPersonAim) };
ZDataProperty<ZRTString> cProperties::NamespaceItem_2704 = { { &NamespaceItem_2705.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__16, static_cast<ZRTString ZSerializableBase::*>(&ZHM3ItemTemplateWeapon::m_pAnimName1stPersonRecoil) };
ZDataProperty<float> cProperties::NamespaceItem_2705 = { { &NamespaceItem_2706.m_Node, 0, FILTER_LevelFile | FILTER_SavedGame }, &VirtualTable_DP__11, static_cast<float ZSerializableBase::*>(&ZHM3ItemTemplateWeapon::RecognitionDistance) };
ZDataProperty<float> cProperties::NamespaceItem_2706 = { { &NamespaceItem_2707.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__11, static_cast<float ZSerializableBase::*>(&ZHM3ItemTemplateWeapon::m_PelvisUpDown) };
ZDataProperty<float> cProperties::NamespaceItem_2707 = { { &NamespaceItem_2708.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__11, static_cast<float ZSerializableBase::*>(&ZHM3ItemTemplateWeapon::m_PelvisFrontBack) };
ZDataProperty<float> cProperties::NamespaceItem_2708 = { { &NamespaceItem_2709.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__11, static_cast<float ZSerializableBase::*>(&ZHM3ItemTemplateWeapon::m_PelvisLeftRight) };
ZVirtualProperty<ZGEOMREF> cProperties::NamespaceItem_2709 = {
    { &NamespaceItem_2710.m_Node, 0, FILTER_LevelFile }, &VirtualTable_VP__5,
    static_cast<void (ZSerializableBase::*)(REF &)>(&ZHM3ItemTemplateWeapon::GetClipParticle),
    static_cast<void (ZSerializableBase::*)(const REF &)>(&ZHM3ItemTemplateWeapon::SetClipParticle)
};
ZVirtualProperty<ZGEOMREF> cProperties::NamespaceItem_2710 = {
    { &NamespaceItem_2711.m_Node, 0, FILTER_LevelFile }, &VirtualTable_VP__5,
    static_cast<void (ZSerializableBase::*)(REF &)>(&ZHM3ItemTemplateWeapon::GetFireShellParticle),
    static_cast<void (ZSerializableBase::*)(const REF &)>(&ZHM3ItemTemplateWeapon::SetFireShellParticle)
};
ZEnumProperty cProperties::NamespaceItem_2711 = { { 0, 0, FILTER_LevelFile | FILTER_SavedGame }, &VirtualTable_EP, reinterpret_cast<EnumValue ZSerializableBase::*>(&ZHM3ItemTemplateWeapon::m_eSilencerType), &NamespaceItem_2696 };

ZPropertyInfo ZHM3ItemWeapon::Info = { &cProperties::NamespaceItem_2713.m_Node, &ZItemWeapon::Info, 0 };
ZDataProperty<float> cProperties::NamespaceItem_2713 = { { &NamespaceItem_2714.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__11, static_cast<float ZSerializableBase::*>(&ZHM3ItemWeapon::m_fRecoilDamping) };
ZDataProperty<float> cProperties::NamespaceItem_2714 = { { &NamespaceItem_2715.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__11, static_cast<float ZSerializableBase::*>(&ZHM3ItemWeapon::m_fRecoilShotImpact) };
ZDataProperty<float> cProperties::NamespaceItem_2715 = { { &NamespaceItem_2716.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__11, static_cast<float ZSerializableBase::*>(&ZHM3ItemWeapon::m_fRecoilMasterValue) };
ZDataProperty<int> cProperties::NamespaceItem_2716 = { { &NamespaceItem_2717.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__7, static_cast<int ZSerializableBase::*>(&ZHM3ItemWeapon::m_iClipBoneNr) };
ZDataProperty<int> cProperties::NamespaceItem_2717 = { { &NamespaceItem_2718.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__7, static_cast<int ZSerializableBase::*>(&ZHM3ItemWeapon::m_nCurFrame) };
ZDataProperty<float[3]> cProperties::NamespaceItem_2718 = { { &NamespaceItem_2719.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__12, static_cast<float (ZSerializableBase::*)[3]>(&ZHM3ItemWeapon::m_vClipPosOld) };
ZDataProperty<bool> cProperties::NamespaceItem_2719 = { { &NamespaceItem_2720.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__1, static_cast<bool ZSerializableBase::*>(&ZHM3ItemWeapon::m_bDualWeapon) };
ZDataProperty<bool> cProperties::NamespaceItem_2720 = { { &NamespaceItem_2721.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__1, static_cast<bool ZSerializableBase::*>(&ZHM3ItemWeapon::m_bBeingReloaded) };
ZDataProperty<bool> cProperties::NamespaceItem_2721 = { { &NamespaceItem_2722.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__1, static_cast<bool ZSerializableBase::*>(&ZHM3ItemWeapon::m_bSixShooter) };
ZDataProperty<unsigned int> cProperties::NamespaceItem_2722 = { { 0, 0, FILTER_SavedGame }, &VirtualTable_DP__26, static_cast<unsigned int ZSerializableBase::*>(&ZHM3ItemWeapon::m_rCurrentSound) };

ZPropertyInfo ZHM3ItemWeaponCustomTemplate::Info = { &cProperties::NamespaceItem_2728.m_Node, &ZHM3ItemTemplateWeapon::Info, 0 };
ZDataProperty<REFTAB *> cProperties::NamespaceItem_2728 = { { &NamespaceItem_2729.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__36, static_cast<REFTAB *ZSerializableBase::*>(&ZHM3ItemWeaponCustomTemplate::m_pUpgrades) };
ZVirtualProperty<ZGEOMREF> cProperties::NamespaceItem_2729 = {
    { &NamespaceItem_2730.m_Node, 0, FILTER_LevelFile }, &VirtualTable_VP__5,
    static_cast<void (ZSerializableBase::*)(REF &)>(&ZHM3ItemWeaponCustomTemplate::GetLargeClipParticle),
    static_cast<void (ZSerializableBase::*)(const REF &)>(&ZHM3ItemWeaponCustomTemplate::SetLargeClipParticle)
};
ZVirtualProperty<ZGEOMREF> cProperties::NamespaceItem_2730 = {
    { 0, 0, FILTER_LevelFile }, &VirtualTable_VP__5,
    static_cast<void (ZSerializableBase::*)(REF &)>(&ZHM3ItemWeaponCustomTemplate::GetShellParticle),
    static_cast<void (ZSerializableBase::*)(const REF &)>(&ZHM3ItemWeaponCustomTemplate::SetShellParticle)
};

ZPropertyInfo ZHM3ItemWeaponCustom::Info = { &cProperties::NamespaceItem_2732.m_Node, &ZHM3ItemWeapon::Info, 0 };
ZDataProperty<ZStackArray<20, unsigned int> > cProperties::NamespaceItem_2732 = { { &NamespaceItem_2733.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__163, static_cast<ZStackArray<20, unsigned int> ZSerializableBase::*>(&ZHM3ItemWeaponCustom::m_VisibleBones) };
ZDataProperty<int> cProperties::NamespaceItem_2733 = { { 0, 0, FILTER_SavedGame }, &VirtualTable_DP__7, static_cast<int ZSerializableBase::*>(&ZHM3ItemWeaponCustom::m_nNumOfReloads) };

ZPropertyInfo ZHM3ItemTemplateAmmo::Info = { 0, &ZItemTemplateAmmo::Info, 0 };

ZPropertyInfo ZHM3ItemAmmo::Info = { 0, &ZItemAmmo::Info, 0 };

ZPropertyInfo ZHM3ItemTemplateAmmoCustom::Info = { &cProperties::NamespaceItem_2738.m_Node, &ZHM3ItemTemplateAmmo::Info, 0 };
ZDataProperty<bool> cProperties::NamespaceItem_2738 = { { 0, 0, FILTER_SavedGame }, &VirtualTable_DP__1, static_cast<bool ZSerializableBase::*>(&ZHM3ItemTemplateAmmoCustom::m_bCanPenetrate) };

ZPropertyInfo ZHM3ItemTemplateBomb::Info = { &cProperties::NamespaceItem_2740.m_Node, &ZHM3ItemTemplateWeapon::Info, 0 };
ZDataProperty<float> cProperties::NamespaceItem_2740 = { { &NamespaceItem_2741.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__11, static_cast<float ZSerializableBase::*>(&ZHM3ItemTemplateBomb::m_fMaxDamage) };
ZDataProperty<float> cProperties::NamespaceItem_2741 = { { &NamespaceItem_2742.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__11, static_cast<float ZSerializableBase::*>(&ZHM3ItemTemplateBomb::m_fMaxDamageRange) };
ZDataProperty<float> cProperties::NamespaceItem_2742 = { { &NamespaceItem_2743.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__11, static_cast<float ZSerializableBase::*>(&ZHM3ItemTemplateBomb::m_fMaxRange) };
ZDataProperty<float> cProperties::NamespaceItem_2743 = { { &NamespaceItem_2744.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__11, static_cast<float ZSerializableBase::*>(&ZHM3ItemTemplateBomb::m_fExplodeTimer) };
ZVirtualProperty<ZGEOMREF> cProperties::NamespaceItem_2744 = {
    { 0, 0, FILTER_LevelFile }, &VirtualTable_VP__5,
    static_cast<void (ZSerializableBase::*)(REF &)>(&ZHM3ItemTemplateBomb::GetEffect),
    static_cast<void (ZSerializableBase::*)(const REF &)>(&ZHM3ItemTemplateBomb::SetEffect)
};

ZPropertyInfo ZHM3ItemBomb::Info = { &cProperties::NamespaceItem_2746.m_Node, &ZHM3ItemWeapon::Info, 0 };
ZDataProperty<bool> cProperties::NamespaceItem_2746 = { { &NamespaceItem_2747.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__1, static_cast<bool ZSerializableBase::*>(&ZHM3ItemBomb::m_bExploded) };
ZDataProperty<bool> cProperties::NamespaceItem_2747 = { { &NamespaceItem_2748.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__1, static_cast<bool ZSerializableBase::*>(&ZHM3ItemBomb::m_bExploding) };
ZDataProperty<bool> cProperties::NamespaceItem_2748 = { { &NamespaceItem_2749.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__1, static_cast<bool ZSerializableBase::*>(&ZHM3ItemBomb::m_bTimerActivated) };
ZDataProperty<unsigned int> cProperties::NamespaceItem_2749 = { { &NamespaceItem_2750.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__6, static_cast<unsigned int ZSerializableBase::*>(&ZHM3ItemBomb::m_iNumberOfTargets) };
ZDataProperty<ZBaseGeom *[30]> cProperties::NamespaceItem_2750 = { { &NamespaceItem_2751.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__164, static_cast<ZBaseGeom * (ZSerializableBase::*)[30]>(&ZHM3ItemBomb::m_pTargets) };
ZDataProperty<unsigned int> cProperties::NamespaceItem_2751 = { { &NamespaceItem_2752.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__6, static_cast<unsigned int ZSerializableBase::*>(&ZHM3ItemBomb::m_iTargetCheck) };
ZDataProperty<TIMETYPE> cProperties::NamespaceItem_2752 = { { &NamespaceItem_2753.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__17, static_cast<TIMETYPE ZSerializableBase::*>(&ZHM3ItemBomb::m_ttTimeToExplode) };
ZDataProperty<unsigned int> cProperties::NamespaceItem_2753 = { { &NamespaceItem_2754.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__6, static_cast<unsigned int ZSerializableBase::*>(&ZHM3ItemBomb::m_iNumberOfLines) };
ZDataProperty<REFTAB32> cProperties::NamespaceItem_2754 = { { &NamespaceItem_2755.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__4, static_cast<REFTAB32 ZSerializableBase::*>(&ZHM3ItemBomb::m_Lines) };
ZDataProperty<ZGEOM *> cProperties::NamespaceItem_2755 = { { &NamespaceItem_2756.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__18, static_cast<ZGEOM *ZSerializableBase::*>(&ZHM3ItemBomb::m_pPlaceBombActionGeom) };
ZDataProperty<unsigned int> cProperties::NamespaceItem_2756 = { { &NamespaceItem_2757.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__6, static_cast<unsigned int ZSerializableBase::*>(&ZHM3ItemBomb::m_nTopEvCamId) };
ZDataProperty<TIMETYPE> cProperties::NamespaceItem_2757 = { { 0, 0, FILTER_SavedGame }, &VirtualTable_DP__17, static_cast<TIMETYPE ZSerializableBase::*>(&ZHM3ItemBomb::m_ttTopViewCamStartTime) };

ZPropertyInfo ZHM3ClipParticleControl::Info = { &cProperties::NamespaceItem_2759.m_Node, &ZAllocMany::Info, 0 };
ZDataProperty<unsigned int> cProperties::NamespaceItem_2759 = { { 0, 0, FILTER_SavedGame }, &VirtualTable_DP__6, static_cast<unsigned int ZSerializableBase::*>(&ZHM3ClipParticleControl::m_iClipNr) };

ZPropertyInfo ZHM3WeaponScope::Info = { &cProperties::NamespaceItem_2761.m_Node, &ZEventBase::Info, 0 };
ZVirtualProperty<ZGEOMREF> cProperties::NamespaceItem_2761 = {
    { &NamespaceItem_2762.m_Node, 0, FILTER_LevelFile }, &VirtualTable_VP__5,
    static_cast<void (ZSerializableBase::*)(REF &)>(static_cast<void (ZHM3WeaponScope::*)(REF &)>(&ZHM3WeaponScope::GetScopeOverlay)),
    static_cast<void (ZSerializableBase::*)(const REF &)>(&ZHM3WeaponScope::SetScopeOverlay)
};
ZVirtualProperty<ZGEOMREF> cProperties::NamespaceItem_2762 = {
    { &NamespaceItem_2763.m_Node, 0, FILTER_LevelFile }, &VirtualTable_VP__5,
    static_cast<void (ZSerializableBase::*)(REF &)>(static_cast<void (ZHM3WeaponScope::*)(REF &)>(&ZHM3WeaponScope::GetUpgradeScopeOverlay1)),
    static_cast<void (ZSerializableBase::*)(const REF &)>(&ZHM3WeaponScope::SetUpgradeScopeOverlay1)
};
ZVirtualProperty<ZGEOMREF> cProperties::NamespaceItem_2763 = {
    { &NamespaceItem_2764.m_Node, 0, FILTER_LevelFile }, &VirtualTable_VP__5,
    static_cast<void (ZSerializableBase::*)(REF &)>(static_cast<void (ZHM3WeaponScope::*)(REF &)>(&ZHM3WeaponScope::GetUpgradeScopeOverlay2)),
    static_cast<void (ZSerializableBase::*)(const REF &)>(&ZHM3WeaponScope::SetUpgradeScopeOverlay2)
};
ZVirtualProperty<ZGEOMREF> cProperties::NamespaceItem_2764 = {
    { 0, 0, FILTER_LevelFile }, &VirtualTable_VP__5,
    static_cast<void (ZSerializableBase::*)(REF &)>(static_cast<void (ZHM3WeaponScope::*)(REF &)>(&ZHM3WeaponScope::GetRedDotSightScopeOverlay)),
    static_cast<void (ZSerializableBase::*)(const REF &)>(&ZHM3WeaponScope::SetRedDotSightScopeOverlay)
};

ZPropertyInfo ZHM3ScopeDescriptor::Info = { &cProperties::NamespaceItem_2766.m_Node, &ZEventBase::Info, 0 };
ZDataProperty<float> cProperties::NamespaceItem_2766 = { { &NamespaceItem_2767.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__11, static_cast<float ZSerializableBase::*>(&ZHM3ScopeDescriptor::m_fViewport1X) };
ZDataProperty<float> cProperties::NamespaceItem_2767 = { { &NamespaceItem_2768.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__11, static_cast<float ZSerializableBase::*>(&ZHM3ScopeDescriptor::m_fViewport1Y) };
ZDataProperty<float> cProperties::NamespaceItem_2768 = { { &NamespaceItem_2769.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__11, static_cast<float ZSerializableBase::*>(&ZHM3ScopeDescriptor::m_fViewport2X) };
ZDataProperty<float> cProperties::NamespaceItem_2769 = { { &NamespaceItem_2770.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__11, static_cast<float ZSerializableBase::*>(&ZHM3ScopeDescriptor::m_fViewport2Y) };
ZDataProperty<bool> cProperties::NamespaceItem_2770 = { { &NamespaceItem_2771.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__1, static_cast<bool ZSerializableBase::*>(&ZHM3ScopeDescriptor::m_bUseCenterCamera) };
ZDataProperty<int> cProperties::NamespaceItem_2771 = { { 0, 0, FILTER_LevelFile }, &VirtualTable_DP__14, static_cast<int ZSerializableBase::*>(&ZHM3ScopeDescriptor::m_nZoomLevel) };

ZPropertyInfo ZHM3Camera::Info = { &cProperties::NamespaceItem_2779.m_Node, &ZEventBase::Info, 0 };
ZDataProperty<bool> cProperties::NamespaceItem_2779 = { { &NamespaceItem_2780.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__1, static_cast<bool ZSerializableBase::*>(&ZHM3Camera::m_bActive) };
ZDataProperty<bool> cProperties::NamespaceItem_2780 = { { &NamespaceItem_2781.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__1, static_cast<bool ZSerializableBase::*>(&ZHM3Camera::m_bDisableCameraPositionUpdate) };
ZDataProperty<unsigned int> cProperties::NamespaceItem_2781 = { { &NamespaceItem_2782.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__6, static_cast<unsigned int ZSerializableBase::*>(&ZHM3Camera::m_iCameraBoneAnimId) };
ZDataProperty<ZGEOMREF> cProperties::NamespaceItem_2782 = { { &NamespaceItem_2783.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__5, static_cast<REF ZSerializableBase::*>(&ZHM3Camera::m_rLastLHandItem) };
ZDataProperty<ZGEOM *> cProperties::NamespaceItem_2783 = { { &NamespaceItem_2784.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__18, static_cast<ZGEOM *ZSerializableBase::*>(&ZHM3Camera::m_pNotifyGeomOnExit) };
ZDataProperty<ZBaseGeom *> cProperties::NamespaceItem_2784 = { { &NamespaceItem_2785.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__165, static_cast<ZBaseGeom *ZSerializableBase::*>(&ZHM3Camera::m_pCameraAddAlwaysDrawGeom) };
ZDataProperty<float> cProperties::NamespaceItem_2785 = { { &NamespaceItem_2786.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__11, static_cast<float ZSerializableBase::*>(&ZHM3Camera::m_fEnableInventoryTime) };
ZVirtualProperty<ZGEOMREF> cProperties::NamespaceItem_2786 = {
    { &NamespaceItem_2787.m_Node, 0, FILTER_LevelFile }, &VirtualTable_VP__5,
    static_cast<void (ZSerializableBase::*)(REF &)>(&ZHM3Camera::_GetOverlayCamera),
    static_cast<void (ZSerializableBase::*)(const REF &)>(&ZHM3Camera::_SetOverlayCamera)
};
ZVirtualProperty<ZGEOMREF> cProperties::NamespaceItem_2787 = {
    { 0, 0, FILTER_LevelFile }, &VirtualTable_VP__5,
    static_cast<void (ZSerializableBase::*)(REF &)>(static_cast<void (ZHM3Camera::*)(REF &)>(&ZHM3Camera::GetScopeCameraClassGeom)),
    static_cast<void (ZSerializableBase::*)(const REF &)>(&ZHM3Camera::SetScopeCameraClassGeom)
};

ZPropertyInfo ZTreeGroup::Info = { &cProperties::NamespaceItem_2789.m_Node, &ZGROUP::Info, 0 };
ZVirtualProperty<bool> cProperties::NamespaceItem_2789 = {
    { &NamespaceItem_2790.m_Node, 0, FILTER_LevelFile }, &VirtualTable_VP__1,
    static_cast<void (ZSerializableBase::*)(bool &)>(&ZTreeGroup::GetDynamicContainer),
    static_cast<void (ZSerializableBase::*)(const bool &)>(&ZTreeGroup::SetDynamicContainer)
};
ZVirtualProperty<bool> cProperties::NamespaceItem_2790 = {
    { &NamespaceItem_2791.m_Node, 0, FILTER_LevelFile }, &VirtualTable_VP__1,
    static_cast<void (ZSerializableBase::*)(bool &)>(&ZTreeGroup::GetPrivate),
    static_cast<void (ZSerializableBase::*)(const bool &)>(&ZTreeGroup::SetPrivate)
};
ZVirtualProperty<bool> cProperties::NamespaceItem_2791 = {
    { 0, 0, FILTER_LevelFile }, &VirtualTable_VP__1,
    static_cast<void (ZSerializableBase::*)(bool &)>(&ZTreeGroup::GetStaticContainer),
    static_cast<void (ZSerializableBase::*)(const bool &)>(&ZTreeGroup::SetStaticContainer)
};
ZEnumEntry cProperties::NamespaceItem_2807_UT_Dummy = { 0, UT_Dummy, "UT_Dummy" };
ZEnumEntry cProperties::NamespaceItem_2807_UT_AmmoACP = { &NamespaceItem_2807_UT_Dummy, UT_AmmoACP, "UT_AmmoACP" };
ZEnumEntry cProperties::NamespaceItem_2807_UT_AmmoArmorPiercing = { &NamespaceItem_2807_UT_AmmoACP, UT_AmmoArmorPiercing, "UT_AmmoArmorPiercing" };
ZEnumEntry cProperties::NamespaceItem_2807_UT_Ammo127mm = { &NamespaceItem_2807_UT_AmmoArmorPiercing, UT_Ammo127mm, "UT_Ammo127mm" };
ZEnumEntry cProperties::NamespaceItem_2807_UT_AmmoMagnum = { &NamespaceItem_2807_UT_Ammo127mm, UT_AmmoMagnum, "UT_AmmoMagnum" };
ZEnumEntry cProperties::NamespaceItem_2807_UT_AmmoFlechetteSlugs = { &NamespaceItem_2807_UT_AmmoMagnum, UT_AmmoFlechetteSlugs, "UT_AmmoFlechetteSlugs" };
ZEnumEntry cProperties::NamespaceItem_2807_UT_AmmoGaugesSlugs = { &NamespaceItem_2807_UT_AmmoFlechetteSlugs, UT_AmmoGaugesSlugs, "UT_AmmoGaugesSlugs" };
ZEnumEntry cProperties::NamespaceItem_2807_UT_AmmoLowVelocity = { &NamespaceItem_2807_UT_AmmoGaugesSlugs, UT_AmmoLowVelocity, "UT_AmmoLowVelocity" };
ZEnumEntry cProperties::NamespaceItem_2807_UT_Magazine = { &NamespaceItem_2807_UT_AmmoLowVelocity, UT_Magazine, "UT_Magazine" };
ZEnumEntry cProperties::NamespaceItem_2807_UT_Silencer1 = { &NamespaceItem_2807_UT_Magazine, UT_Silencer1, "UT_Silencer1" };
ZEnumEntry cProperties::NamespaceItem_2807_UT_Silencer2 = { &NamespaceItem_2807_UT_Silencer1, UT_Silencer2, "UT_Silencer2" };
ZEnumEntry cProperties::NamespaceItem_2807_UT_LaserSight = { &NamespaceItem_2807_UT_Silencer2, UT_LaserSight, "UT_LaserSight" };
ZEnumEntry cProperties::NamespaceItem_2807_UT_DualAction = { &NamespaceItem_2807_UT_LaserSight, UT_DualAction, "UT_DualAction" };
ZEnumEntry cProperties::NamespaceItem_2807_UT_DualActionAuto = { &NamespaceItem_2807_UT_DualAction, UT_DualActionAuto, "UT_DualActionAuto" };
ZEnumEntry cProperties::NamespaceItem_2807_UT_DoubleCapMag = { &NamespaceItem_2807_UT_DualActionAuto, UT_DoubleCapMag, "UT_DoubleCapMag" };
ZEnumEntry cProperties::NamespaceItem_2807_UT_FullAuto = { &NamespaceItem_2807_UT_DoubleCapMag, UT_FullAuto, "UT_FullAuto" };
ZEnumEntry cProperties::NamespaceItem_2807_UT_ReloadBoost = { &NamespaceItem_2807_UT_FullAuto, UT_ReloadBoost, "UT_ReloadBoost" };
ZEnumEntry cProperties::NamespaceItem_2807_UT_BeltFeeding = { &NamespaceItem_2807_UT_ReloadBoost, UT_BeltFeeding, "UT_BeltFeeding" };
ZEnumEntry cProperties::NamespaceItem_2807_UT_BiPod = { &NamespaceItem_2807_UT_BeltFeeding, UT_BiPod, "UT_BiPod" };
ZEnumEntry cProperties::NamespaceItem_2807_UT_ScopeType1 = { &NamespaceItem_2807_UT_BiPod, UT_ScopeType1, "UT_ScopeType1" };
ZEnumEntry cProperties::NamespaceItem_2807_UT_ScopeType2 = { &NamespaceItem_2807_UT_ScopeType1, UT_ScopeType2, "UT_ScopeType2" };
ZEnumEntry cProperties::NamespaceItem_2807_UT_ScopeType3 = { &NamespaceItem_2807_UT_ScopeType2, UT_ScopeType3, "UT_ScopeType3" };
ZEnumEntry cProperties::NamespaceItem_2807_UT_NightVision = { &NamespaceItem_2807_UT_ScopeType3, UT_NightVision, "UT_NightVision" };
ZEnumEntry cProperties::NamespaceItem_2807_UT_Lightweight = { &NamespaceItem_2807_UT_NightVision, UT_Lightweight, "UT_Lightweight" };
ZEnumEntry cProperties::NamespaceItem_2807_UT_DefaultAmmo = { &NamespaceItem_2807_UT_Lightweight, UT_DefaultAmmo, "UT_DefaultAmmo" };
ZEnumEntry cProperties::NamespaceItem_2807_UT_DefaultNoScope = { &NamespaceItem_2807_UT_DefaultAmmo, UT_DefaultNoScope, "UT_DefaultNoScope" };
ZEnumEntry cProperties::NamespaceItem_2807_UT_DefaultBarrel = { &NamespaceItem_2807_UT_DefaultNoScope, UT_DefaultBarrel, "UT_DefaultBarrel" };
ZEnumEntry cProperties::NamespaceItem_2807_UT_DefaultMagazine = { &NamespaceItem_2807_UT_DefaultBarrel, UT_DefaultMagazine, "UT_DefaultMagazine" };
ZEnumEntry cProperties::NamespaceItem_2807_UT_RailMount = { &NamespaceItem_2807_UT_DefaultMagazine, UT_RailMount, "UT_RailMount" };
ZEnumEntry cProperties::NamespaceItem_2807_UT_CarbonBarrel = { &NamespaceItem_2807_UT_RailMount, UT_CarbonBarrel, "UT_CarbonBarrel" };
ZEnumEntry cProperties::NamespaceItem_2807_UT_Buttstock = { &NamespaceItem_2807_UT_CarbonBarrel, UT_Buttstock, "UT_Buttstock" };
ZEnumEntry cProperties::NamespaceItem_2807_UT_Suitcase = { &NamespaceItem_2807_UT_Buttstock, UT_Suitcase, "UT_Suitcase" };
ZEnumEntry cProperties::NamespaceItem_2807_UT_DefaultButtStock = { &NamespaceItem_2807_UT_Suitcase, UT_DefaultButtStock, "UT_DefaultButtStock" };
ZEnumEntry cProperties::NamespaceItem_2807_UT_DefaultGrip = { &NamespaceItem_2807_UT_DefaultButtStock, UT_DefaultGrip, "UT_DefaultGrip" };
ZEnumEntry cProperties::NamespaceItem_2807_UT_DefaultHandguard = { &NamespaceItem_2807_UT_DefaultGrip, UT_DefaultHandguard, "UT_DefaultHandguard" };
ZEnumEntry cProperties::NamespaceItem_2807_UT_DefaultHandle = { &NamespaceItem_2807_UT_DefaultHandguard, UT_DefaultHandle, "UT_DefaultHandle" };
ZEnumEntry cProperties::NamespaceItem_2807_UT_DefaultSight = { &NamespaceItem_2807_UT_DefaultHandle, UT_DefaultSight, "UT_DefaultSight" };
ZEnumEntry cProperties::NamespaceItem_2807_UT_BoltAction = { &NamespaceItem_2807_UT_DefaultSight, UT_BoltAction, "UT_BoltAction" };
ZEnumEntry cProperties::NamespaceItem_2807_UT_RedDotSight = { &NamespaceItem_2807_UT_BoltAction, UT_RedDotSight, "UT_RedDotSight" };
ZEnumEntry cProperties::NamespaceItem_2807_UT_ShortBarrel = { &NamespaceItem_2807_UT_RedDotSight, UT_ShortBarrel, "UT_ShortBarrel" };
ZEnumEntry cProperties::NamespaceItem_2807_UT_PistolGrip = { &NamespaceItem_2807_UT_ShortBarrel, UT_PistolGrip, "UT_PistolGrip" };
ZEnumEntry cProperties::NamespaceItem_2807_UT_HandGuard = { &NamespaceItem_2807_UT_PistolGrip, UT_HandGuard, "UT_HandGuard" };
ZEnumEntry cProperties::NamespaceItem_2807_UT_RapidFire = { &NamespaceItem_2807_UT_HandGuard, UT_RapidFire, "UT_RapidFire" };
ZEnumEntry cProperties::NamespaceItem_2807_UT_LongSlide = { &NamespaceItem_2807_UT_RapidFire, UT_LongSlide, "UT_LongSlide" };
ZEnumEntry cProperties::NamespaceItem_2807_UT_ClipX2 = { &NamespaceItem_2807_UT_LongSlide, UT_ClipX2, "UT_ClipX2" };
ZEnumEntry cProperties::NamespaceItem_2807_UT_ClipX3 = { &NamespaceItem_2807_UT_ClipX2, UT_ClipX3, "UT_ClipX3" };
ZEnumEntry cProperties::NamespaceItem_2807_UT_ClipX4 = { &NamespaceItem_2807_UT_ClipX3, UT_ClipX4, "UT_ClipX4" };
ZEnumEntry cProperties::NamespaceItem_2807_UT_NumUpgradeTypes = { &NamespaceItem_2807_UT_ClipX4, UT_NumUpgradeTypes, "UT_NumUpgradeTypes" };
ZEnumInfo cProperties::NamespaceItem_2807 = { &NamespaceItem_2807_UT_NumUpgradeTypes, "EUpgradeType", 4 };

ZPropertyInfo ZHM3HitmanMovementGuide::Info = { &cProperties::NamespaceItem_2813.m_Node, &ZSTDOBJ::Info, 0 };
ZEnumEntry cProperties::NamespaceItem_2811_eClimbWall = { 0, ZHM3HitmanMovementGuide::eClimbWall, "eClimbWall" };
ZEnumEntry cProperties::NamespaceItem_2811_eLedge = { &NamespaceItem_2811_eClimbWall, ZHM3HitmanMovementGuide::eLedge, "eLedge" };
ZEnumEntry cProperties::NamespaceItem_2811_eClimbBox = { &NamespaceItem_2811_eLedge, ZHM3HitmanMovementGuide::eClimbBox, "eClimbBox" };
ZEnumEntry cProperties::NamespaceItem_2811_ePassObstacle = { &NamespaceItem_2811_eClimbBox, ZHM3HitmanMovementGuide::ePassObstacle, "ePassObstacle" };
ZEnumEntry cProperties::NamespaceItem_2811_eWindow = { &NamespaceItem_2811_ePassObstacle, ZHM3HitmanMovementGuide::eWindow, "eWindow" };
ZEnumEntry cProperties::NamespaceItem_2811_eScaleWall = { &NamespaceItem_2811_eWindow, ZHM3HitmanMovementGuide::eScaleWall, "eScaleWall" };
ZEnumEntry cProperties::NamespaceItem_2811_eLadder = { &NamespaceItem_2811_eScaleWall, ZHM3HitmanMovementGuide::eLadder, "eLadder" };
ZEnumEntry cProperties::NamespaceItem_2811_eDrainPipe = { &NamespaceItem_2811_eLadder, ZHM3HitmanMovementGuide::eDrainPipe, "eDrainPipe" };
ZEnumEntry cProperties::NamespaceItem_2811_eJumpBalcony = { &NamespaceItem_2811_eDrainPipe, ZHM3HitmanMovementGuide::eJumpBalcony, "eJumpBalcony" };
ZEnumEntry cProperties::NamespaceItem_2811_eNoGuide = { &NamespaceItem_2811_eJumpBalcony, ZHM3HitmanMovementGuide::eNoGuide, "eNoGuide" };
ZEnumEntry cProperties::NamespaceItem_2811_eAnyGuide = { &NamespaceItem_2811_eNoGuide, ZHM3HitmanMovementGuide::eAnyGuide, "eAnyGuide" };
ZEnumInfo cProperties::NamespaceItem_2811 = { &NamespaceItem_2811_eAnyGuide, "EHM3GuideType", 4 };
ZEnumProperty cProperties::NamespaceItem_2813 = { { &NamespaceItem_2814.m_Node, 0, FILTER_LevelFile }, &VirtualTable_EP, reinterpret_cast<EnumValue ZSerializableBase::*>(&ZHM3HitmanMovementGuide::m_eGuideType), &NamespaceItem_2811 };
ZDataProperty<float[12]> cProperties::NamespaceItem_2814 = { { 0, 0, FILTER_LevelFile }, &VirtualTable_DP__72, static_cast<float (ZSerializableBase::*)[12]>(&ZHM3HitmanMovementGuide::m_Vertices) };

ZPropertyInfo ZXMLGUISystem::Info = { &cProperties::NamespaceItem_2824.m_Node, &ZEventBase::Info, 0 };
ZVirtualProperty<ZGEOMREF> cProperties::NamespaceItem_2824 = {
    { &NamespaceItem_2825.m_Node, 0, FILTER_LevelFile }, &VirtualTable_VP__5,
    static_cast<void (ZSerializableBase::*)(REF &)>(&ZXMLGUISystem::GetResources),
    static_cast<void (ZSerializableBase::*)(const REF &)>(&ZXMLGUISystem::SetResources)
};
ZVirtualProperty<ZGEOMREF> cProperties::NamespaceItem_2825 = {
    { 0, 0, FILTER_LevelFile }, &VirtualTable_VP__5,
    static_cast<void (ZSerializableBase::*)(REF &)>(&ZXMLGUISystem::GetFont),
    static_cast<void (ZSerializableBase::*)(const REF &)>(&ZXMLGUISystem::SetFont)
};

ZPropertyInfo ZELEVATORBOUND::Info = { 0, &ZSTDOBJ::Info, 0 };

ZPropertyInfo ZHM3DialogControl::Info = { &cProperties::NamespaceItem_2842.m_Node, &ZEventBase::Info, 0 };
ZDataProperty<ZLNKWHANDS *> cProperties::NamespaceItem_2842 = { { &NamespaceItem_2843.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__167, static_cast<ZLNKWHANDS *ZSerializableBase::*>(&ZHM3DialogControl::m_pActor1) };
ZDataProperty<ZLNKWHANDS *> cProperties::NamespaceItem_2843 = { { &NamespaceItem_2844.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__167, static_cast<ZLNKWHANDS *ZSerializableBase::*>(&ZHM3DialogControl::m_pActor2) };
ZDataProperty<ZLNKWHANDS *> cProperties::NamespaceItem_2844 = { { &NamespaceItem_2845.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__167, static_cast<ZLNKWHANDS *ZSerializableBase::*>(&ZHM3DialogControl::m_pCurrSpeaker) };
ZDataProperty<ZRTString> cProperties::NamespaceItem_2845 = { { &NamespaceItem_2846.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__16, static_cast<ZRTString ZSerializableBase::*>(&ZHM3DialogControl::m_szPostfix1) };
ZDataProperty<ZRTString> cProperties::NamespaceItem_2846 = { { &NamespaceItem_2847.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__16, static_cast<ZRTString ZSerializableBase::*>(&ZHM3DialogControl::m_szPostfix2) };
ZDataProperty<ZRTString> cProperties::NamespaceItem_2847 = { { &NamespaceItem_2848.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__16, static_cast<ZRTString ZSerializableBase::*>(&ZHM3DialogControl::m_szPrefix) };
ZDataProperty<int> cProperties::NamespaceItem_2848 = { { &NamespaceItem_2849.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__14, static_cast<int ZSerializableBase::*>(&ZHM3DialogControl::m_iCounter) };
ZDataProperty<float> cProperties::NamespaceItem_2849 = { { &NamespaceItem_2850.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__11, static_cast<float ZSerializableBase::*>(&ZHM3DialogControl::m_fDialogTimer) };
ZDataProperty<unsigned int> cProperties::NamespaceItem_2850 = { { &NamespaceItem_2851.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__26, static_cast<unsigned int ZSerializableBase::*>(&ZHM3DialogControl::m_AudioEffect_InCutsequence) };
ZDataProperty<float[3]> cProperties::NamespaceItem_2851 = { { 0, 0, FILTER_SavedGame }, &VirtualTable_DP__12, static_cast<float (ZSerializableBase::*)[3]>(&ZHM3DialogControl::m_vHMPosition) };

ZPropertyInfo ZHM3WeaponUpgradeControl::Info = { 0, &ZGROUP::Info, 0 };

ZPropertyInfo ZHM3CameraConsole::Info = { &cProperties::NamespaceItem_2858.m_Node, &ZHM3CameraBase::Info, 0 };
ZDataProperty<ZHM3CameraColi> cProperties::NamespaceItem_2858 = { { &NamespaceItem_2859.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__168, static_cast<ZHM3CameraColi ZSerializableBase::*>(&ZHM3CameraConsole::m_CamColi) };
ZDataProperty<ZHM3CameraSpring> cProperties::NamespaceItem_2859 = { { &NamespaceItem_2860.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__169, static_cast<ZHM3CameraSpring ZSerializableBase::*>(&ZHM3CameraConsole::m_CamSpring) };
ZDataProperty<float[3]> cProperties::NamespaceItem_2860 = { { &NamespaceItem_2861.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__12, static_cast<float (ZSerializableBase::*)[3]>(&ZHM3CameraConsole::m_vFocalPoint) };
ZDataProperty<float[3]> cProperties::NamespaceItem_2861 = { { &NamespaceItem_2862.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__12, static_cast<float (ZSerializableBase::*)[3]>(&ZHM3CameraConsole::m_vWantedMovementGuideFocalPosOffset) };
ZDataProperty<float> cProperties::NamespaceItem_2862 = { { &NamespaceItem_2863.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__11, static_cast<float ZSerializableBase::*>(&ZHM3CameraConsole::m_fDistFromFocalV) };
ZDataProperty<float> cProperties::NamespaceItem_2863 = { { &NamespaceItem_2864.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__11, static_cast<float ZSerializableBase::*>(&ZHM3CameraConsole::m_fDistFromFocalH) };
ZDataProperty<float> cProperties::NamespaceItem_2864 = { { &NamespaceItem_2865.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__11, static_cast<float ZSerializableBase::*>(&ZHM3CameraConsole::m_fDistPrcFromFocalCurrent) };
ZDataProperty<float> cProperties::NamespaceItem_2865 = { { &NamespaceItem_2866.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__11, static_cast<float ZSerializableBase::*>(&ZHM3CameraConsole::m_fCurrentCameraDist) };
ZDataProperty<float> cProperties::NamespaceItem_2866 = { { &NamespaceItem_2867.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__11, static_cast<float ZSerializableBase::*>(&ZHM3CameraConsole::m_fMovementGuideFocalPointPrc) };
ZDataProperty<bool> cProperties::NamespaceItem_2867 = { { &NamespaceItem_2868.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__1, static_cast<bool ZSerializableBase::*>(&ZHM3CameraConsole::m_bVerticalSpringActive) };
ZDataProperty<bool> cProperties::NamespaceItem_2868 = { { &NamespaceItem_2869.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__1, static_cast<bool ZSerializableBase::*>(&ZHM3CameraConsole::m_bActivated) };
ZDataProperty<ZStackArray<5, float> > cProperties::NamespaceItem_2869 = { { &NamespaceItem_2870.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__170, static_cast<ZStackArray<5, float> ZSerializableBase::*>(&ZHM3CameraConsole::m_DesiredFocalDistPrc) };
ZDataProperty<ZStackArray<5, float> > cProperties::NamespaceItem_2870 = { { 0, 0, FILTER_SavedGame }, &VirtualTable_DP__171, static_cast<ZStackArray<5, float> ZSerializableBase::*>(&ZHM3CameraConsole::m_DesiredCameraDist) };

ZPropertyInfo ZHM3LevelCamAngles::Info = { &cProperties::NamespaceItem_2872.m_Node, &ZEventBase::Info, 0 };
ZDataProperty<bool> cProperties::NamespaceItem_2872 = { { &NamespaceItem_2873.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__1, static_cast<bool ZSerializableBase::*>(&ZHM3LevelCamAngles::m_bM00AngleSet) };
ZDataProperty<float> cProperties::NamespaceItem_2873 = { { &NamespaceItem_2874.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__11, static_cast<float ZSerializableBase::*>(&ZHM3LevelCamAngles::m_fM00Pitch) };
ZDataProperty<float> cProperties::NamespaceItem_2874 = { { &NamespaceItem_2875.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__11, static_cast<float ZSerializableBase::*>(&ZHM3LevelCamAngles::m_fM00Yaw) };
ZDataProperty<bool> cProperties::NamespaceItem_2875 = { { &NamespaceItem_2876.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__1, static_cast<bool ZSerializableBase::*>(&ZHM3LevelCamAngles::m_bM01AngleSet) };
ZDataProperty<float> cProperties::NamespaceItem_2876 = { { &NamespaceItem_2877.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__11, static_cast<float ZSerializableBase::*>(&ZHM3LevelCamAngles::m_fM01Pitch) };
ZDataProperty<float> cProperties::NamespaceItem_2877 = { { &NamespaceItem_2878.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__11, static_cast<float ZSerializableBase::*>(&ZHM3LevelCamAngles::m_fM01Yaw) };
ZDataProperty<bool> cProperties::NamespaceItem_2878 = { { &NamespaceItem_2879.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__1, static_cast<bool ZSerializableBase::*>(&ZHM3LevelCamAngles::m_bM02AngleSet) };
ZDataProperty<float> cProperties::NamespaceItem_2879 = { { &NamespaceItem_2880.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__11, static_cast<float ZSerializableBase::*>(&ZHM3LevelCamAngles::m_fM02Pitch) };
ZDataProperty<float> cProperties::NamespaceItem_2880 = { { &NamespaceItem_2881.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__11, static_cast<float ZSerializableBase::*>(&ZHM3LevelCamAngles::m_fM02Yaw) };
ZDataProperty<bool> cProperties::NamespaceItem_2881 = { { &NamespaceItem_2882.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__1, static_cast<bool ZSerializableBase::*>(&ZHM3LevelCamAngles::m_bM03AngleSet) };
ZDataProperty<float> cProperties::NamespaceItem_2882 = { { &NamespaceItem_2883.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__11, static_cast<float ZSerializableBase::*>(&ZHM3LevelCamAngles::m_fM03Pitch) };
ZDataProperty<float> cProperties::NamespaceItem_2883 = { { &NamespaceItem_2884.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__11, static_cast<float ZSerializableBase::*>(&ZHM3LevelCamAngles::m_fM03Yaw) };
ZDataProperty<bool> cProperties::NamespaceItem_2884 = { { &NamespaceItem_2885.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__1, static_cast<bool ZSerializableBase::*>(&ZHM3LevelCamAngles::m_bM04AngleSet) };
ZDataProperty<float> cProperties::NamespaceItem_2885 = { { &NamespaceItem_2886.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__11, static_cast<float ZSerializableBase::*>(&ZHM3LevelCamAngles::m_fM04Pitch) };
ZDataProperty<float> cProperties::NamespaceItem_2886 = { { &NamespaceItem_2887.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__11, static_cast<float ZSerializableBase::*>(&ZHM3LevelCamAngles::m_fM04Yaw) };
ZDataProperty<bool> cProperties::NamespaceItem_2887 = { { &NamespaceItem_2888.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__1, static_cast<bool ZSerializableBase::*>(&ZHM3LevelCamAngles::m_bM05AngleSet) };
ZDataProperty<float> cProperties::NamespaceItem_2888 = { { &NamespaceItem_2889.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__11, static_cast<float ZSerializableBase::*>(&ZHM3LevelCamAngles::m_fM05Pitch) };
ZDataProperty<float> cProperties::NamespaceItem_2889 = { { &NamespaceItem_2890.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__11, static_cast<float ZSerializableBase::*>(&ZHM3LevelCamAngles::m_fM05Yaw) };
ZDataProperty<bool> cProperties::NamespaceItem_2890 = { { &NamespaceItem_2891.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__1, static_cast<bool ZSerializableBase::*>(&ZHM3LevelCamAngles::m_bM06AngleSet) };
ZDataProperty<float> cProperties::NamespaceItem_2891 = { { &NamespaceItem_2892.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__11, static_cast<float ZSerializableBase::*>(&ZHM3LevelCamAngles::m_fM06Pitch) };
ZDataProperty<float> cProperties::NamespaceItem_2892 = { { &NamespaceItem_2893.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__11, static_cast<float ZSerializableBase::*>(&ZHM3LevelCamAngles::m_fM06Yaw) };
ZDataProperty<bool> cProperties::NamespaceItem_2893 = { { &NamespaceItem_2894.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__1, static_cast<bool ZSerializableBase::*>(&ZHM3LevelCamAngles::m_bM08AngleSet) };
ZDataProperty<float> cProperties::NamespaceItem_2894 = { { &NamespaceItem_2895.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__11, static_cast<float ZSerializableBase::*>(&ZHM3LevelCamAngles::m_fM08Pitch) };
ZDataProperty<float> cProperties::NamespaceItem_2895 = { { &NamespaceItem_2896.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__11, static_cast<float ZSerializableBase::*>(&ZHM3LevelCamAngles::m_fM08Yaw) };
ZDataProperty<bool> cProperties::NamespaceItem_2896 = { { &NamespaceItem_2897.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__1, static_cast<bool ZSerializableBase::*>(&ZHM3LevelCamAngles::m_bM09AngleSet) };
ZDataProperty<float> cProperties::NamespaceItem_2897 = { { &NamespaceItem_2898.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__11, static_cast<float ZSerializableBase::*>(&ZHM3LevelCamAngles::m_fM09Pitch) };
ZDataProperty<float> cProperties::NamespaceItem_2898 = { { &NamespaceItem_2899.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__11, static_cast<float ZSerializableBase::*>(&ZHM3LevelCamAngles::m_fM09Yaw) };
ZDataProperty<bool> cProperties::NamespaceItem_2899 = { { &NamespaceItem_2900.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__1, static_cast<bool ZSerializableBase::*>(&ZHM3LevelCamAngles::m_bM10AngleSet) };
ZDataProperty<float> cProperties::NamespaceItem_2900 = { { &NamespaceItem_2901.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__11, static_cast<float ZSerializableBase::*>(&ZHM3LevelCamAngles::m_fM10Pitch) };
ZDataProperty<float> cProperties::NamespaceItem_2901 = { { &NamespaceItem_2902.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__11, static_cast<float ZSerializableBase::*>(&ZHM3LevelCamAngles::m_fM10Yaw) };
ZDataProperty<bool> cProperties::NamespaceItem_2902 = { { &NamespaceItem_2903.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__1, static_cast<bool ZSerializableBase::*>(&ZHM3LevelCamAngles::m_bM11AngleSet) };
ZDataProperty<float> cProperties::NamespaceItem_2903 = { { &NamespaceItem_2904.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__11, static_cast<float ZSerializableBase::*>(&ZHM3LevelCamAngles::m_fM11Pitch) };
ZDataProperty<float> cProperties::NamespaceItem_2904 = { { &NamespaceItem_2905.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__11, static_cast<float ZSerializableBase::*>(&ZHM3LevelCamAngles::m_fM11Yaw) };
ZDataProperty<bool> cProperties::NamespaceItem_2905 = { { &NamespaceItem_2906.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__1, static_cast<bool ZSerializableBase::*>(&ZHM3LevelCamAngles::m_bM12AngleSet) };
ZDataProperty<float> cProperties::NamespaceItem_2906 = { { &NamespaceItem_2907.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__11, static_cast<float ZSerializableBase::*>(&ZHM3LevelCamAngles::m_fM12Pitch) };
ZDataProperty<float> cProperties::NamespaceItem_2907 = { { &NamespaceItem_2908.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__11, static_cast<float ZSerializableBase::*>(&ZHM3LevelCamAngles::m_fM12Yaw) };
ZDataProperty<bool> cProperties::NamespaceItem_2908 = { { &NamespaceItem_2909.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__1, static_cast<bool ZSerializableBase::*>(&ZHM3LevelCamAngles::m_bM13AngleSet) };
ZDataProperty<float> cProperties::NamespaceItem_2909 = { { &NamespaceItem_2910.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__11, static_cast<float ZSerializableBase::*>(&ZHM3LevelCamAngles::m_fM13Pitch) };
ZDataProperty<float> cProperties::NamespaceItem_2910 = { { 0, 0, FILTER_LevelFile }, &VirtualTable_DP__11, static_cast<float ZSerializableBase::*>(&ZHM3LevelCamAngles::m_fM13Yaw) };

ZPropertyInfo ZAudio_Definitions::Info = { &cProperties::NamespaceItem_2913.m_Node, &ZEventBase::Info, 0 };
ZDataProperty<ZSDOwner> cProperties::NamespaceItem_2913 = { { &NamespaceItem_2914.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__19, static_cast<ZSDOwner ZSerializableBase::*>(&ZAudio_Definitions::m_SoundDef_Effects) };
ZDataProperty<ZSDOwner> cProperties::NamespaceItem_2914 = { { 0, 0, FILTER_LevelFile }, &VirtualTable_DP__19, static_cast<ZSDOwner ZSerializableBase::*>(&ZAudio_Definitions::m_SoundDef_OSD) };

ZPropertyInfo ZLinkBase::Info = { 0, &ZLNKOBJ::Info, 0 };

ZPropertyInfo ZHM3LevelControlM08::Info = { &cProperties::NamespaceItem_2918.m_Node, &ZHM3LevelControl::Info, 0 };
ZDataProperty<ZGEOMREF> cProperties::NamespaceItem_2918 = { { &NamespaceItem_2919.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__5, static_cast<REF ZSerializableBase::*>(&ZHM3LevelControlM08::m_rPowerboxGuard) };
ZDataProperty<ZGEOMREF> cProperties::NamespaceItem_2919 = { { &NamespaceItem_2920.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__5, static_cast<REF ZSerializableBase::*>(&ZHM3LevelControlM08::m_rRightSidePiston) };
ZDataProperty<ZGEOMREF> cProperties::NamespaceItem_2920 = { { &NamespaceItem_2921.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__5, static_cast<REF ZSerializableBase::*>(&ZHM3LevelControlM08::m_rRightSidePlejelstang) };
ZDataProperty<ZGEOMREF> cProperties::NamespaceItem_2921 = { { &NamespaceItem_2922.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__5, static_cast<REF ZSerializableBase::*>(&ZHM3LevelControlM08::m_rRightSideValveStick) };
ZDataProperty<REFTAB> cProperties::NamespaceItem_2922 = { { &NamespaceItem_2923.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__3, static_cast<REFTAB ZSerializableBase::*>(&ZHM3LevelControlM08::m_pRightSidePropellarObjects) };
ZDataProperty<ZGEOMREF> cProperties::NamespaceItem_2923 = { { &NamespaceItem_2924.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__5, static_cast<REF ZSerializableBase::*>(&ZHM3LevelControlM08::m_rDeathBox1) };
ZDataProperty<ZGEOMREF> cProperties::NamespaceItem_2924 = { { &NamespaceItem_2925.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__5, static_cast<REF ZSerializableBase::*>(&ZHM3LevelControlM08::m_rDeathBox2) };
ZDataProperty<ZGEOMREF> cProperties::NamespaceItem_2925 = { { &NamespaceItem_2926.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__5, static_cast<REF ZSerializableBase::*>(&ZHM3LevelControlM08::m_rLeftSidePiston) };
ZDataProperty<ZGEOMREF> cProperties::NamespaceItem_2926 = { { &NamespaceItem_2927.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__5, static_cast<REF ZSerializableBase::*>(&ZHM3LevelControlM08::m_rLeftSidePlejelstang) };
ZDataProperty<ZGEOMREF> cProperties::NamespaceItem_2927 = { { &NamespaceItem_2928.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__5, static_cast<REF ZSerializableBase::*>(&ZHM3LevelControlM08::m_rLeftSideValveStick) };
ZDataProperty<REFTAB> cProperties::NamespaceItem_2928 = { { &NamespaceItem_2929.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__3, static_cast<REFTAB ZSerializableBase::*>(&ZHM3LevelControlM08::m_pLeftSidePropellarObjects) };
ZDataProperty<ZGEOMREF> cProperties::NamespaceItem_2929 = { { &NamespaceItem_2930.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__5, static_cast<REF ZSerializableBase::*>(&ZHM3LevelControlM08::m_rLeftPartitlesystem1) };
ZDataProperty<ZGEOMREF> cProperties::NamespaceItem_2930 = { { &NamespaceItem_2931.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__5, static_cast<REF ZSerializableBase::*>(&ZHM3LevelControlM08::m_rCake) };
ZDataProperty<ZGEOMREF> cProperties::NamespaceItem_2931 = { { &NamespaceItem_2932.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__5, static_cast<REF ZSerializableBase::*>(&ZHM3LevelControlM08::m_rCakeHack) };
ZDataProperty<ZGEOMREF> cProperties::NamespaceItem_2932 = { { &NamespaceItem_2933.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__5, static_cast<REF ZSerializableBase::*>(&ZHM3LevelControlM08::m_rUtilBoxControlledThings) };
ZDataProperty<ZGEOMREF> cProperties::NamespaceItem_2933 = { { &NamespaceItem_2934.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__5, static_cast<REF ZSerializableBase::*>(&ZHM3LevelControlM08::m_rFoodCycleController) };
ZDataProperty<ZGEOMREF> cProperties::NamespaceItem_2934 = { { &NamespaceItem_2935.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__5, static_cast<REF ZSerializableBase::*>(&ZHM3LevelControlM08::m_rBuffetOne) };
ZDataProperty<ZGEOMREF> cProperties::NamespaceItem_2935 = { { &NamespaceItem_2936.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__5, static_cast<REF ZSerializableBase::*>(&ZHM3LevelControlM08::m_rBuffetTwo) };
ZDataProperty<ZGEOMREF> cProperties::NamespaceItem_2936 = { { &NamespaceItem_2937.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__5, static_cast<REF ZSerializableBase::*>(&ZHM3LevelControlM08::m_rCakeGoesHere) };
ZDataProperty<ZGEOMREF> cProperties::NamespaceItem_2937 = { { &NamespaceItem_2938.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__5, static_cast<REF ZSerializableBase::*>(&ZHM3LevelControlM08::m_rBoss) };
ZDataProperty<REFTAB32> cProperties::NamespaceItem_2938 = { { &NamespaceItem_2939.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__4, static_cast<REFTAB32 ZSerializableBase::*>(&ZHM3LevelControlM08::m_BeginningItems) };
ZDataProperty<REFTAB32> cProperties::NamespaceItem_2939 = { { &NamespaceItem_2940.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__4, static_cast<REFTAB32 ZSerializableBase::*>(&ZHM3LevelControlM08::m_rtClothlist) };
ZDataProperty<ZSDOwner> cProperties::NamespaceItem_2940 = { { &NamespaceItem_2941.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__19, static_cast<ZSDOwner ZSerializableBase::*>(&ZHM3LevelControlM08::m_Music) };
ZDataProperty<ZGEOMREF> cProperties::NamespaceItem_2941 = { { &NamespaceItem_2942.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__5, static_cast<REF ZSerializableBase::*>(&ZHM3LevelControlM08::m_rSecurityDevice) };
ZDataProperty<REFTAB32> cProperties::NamespaceItem_2942 = { { &NamespaceItem_2943.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__4, static_cast<REFTAB32 ZSerializableBase::*>(&ZHM3LevelControlM08::m_rtSuitcaseBoxes) };
ZDataProperty<ZGEOMREF> cProperties::NamespaceItem_2943 = { { 0, 0, FILTER_LevelFile }, &VirtualTable_DP__5, static_cast<REF ZSerializableBase::*>(&ZHM3LevelControlM08::m_rWaterSplashParticleSystem) };

ZPropertyInfo CMapGroup::Info = { &cProperties::NamespaceItem_2946.m_Node, &ZEventBase::Info, 0 };
ZDataProperty<ZRTString> cProperties::NamespaceItem_2946 = { { &NamespaceItem_2947.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__16, static_cast<ZRTString ZSerializableBase::*>(&CMapGroup::m_szName) };
ZDataProperty<ZGEOMREF> cProperties::NamespaceItem_2947 = { { 0, 0, FILTER_LevelFile }, &VirtualTable_DP__5, static_cast<REF ZSerializableBase::*>(&CMapGroup::m_rWorldGroup) };
ZEnumEntry cProperties::NamespaceItem_2949_none = { 0, none, "none" };
ZEnumEntry cProperties::NamespaceItem_2949_scale = { &NamespaceItem_2949_none, scale, "scale" };
ZEnumEntry cProperties::NamespaceItem_2949_jump = { &NamespaceItem_2949_scale, jump, "jump" };
ZEnumEntry cProperties::NamespaceItem_2949_alpha = { &NamespaceItem_2949_jump, alpha, "alpha" };
ZEnumEntry cProperties::NamespaceItem_2949_saturation = { &NamespaceItem_2949_alpha, saturation, "saturation" };
ZEnumEntry cProperties::NamespaceItem_2949_big = { &NamespaceItem_2949_saturation, big, "big" };
ZEnumEntry cProperties::NamespaceItem_2949_small = { &NamespaceItem_2949_big, small, "small" };
ZEnumInfo cProperties::NamespaceItem_2949 = { &NamespaceItem_2949_small, "EAnimMode", 4 };
ZEnumEntry cProperties::NamespaceItem_2950_center = { 0, center, "center" };
ZEnumEntry cProperties::NamespaceItem_2950_left = { &NamespaceItem_2950_center, left, "left" };
ZEnumEntry cProperties::NamespaceItem_2950_right = { &NamespaceItem_2950_left, right, "right" };
ZEnumEntry cProperties::NamespaceItem_2950_top = { &NamespaceItem_2950_right, top, "top" };
ZEnumEntry cProperties::NamespaceItem_2950_bottom = { &NamespaceItem_2950_top, bottom, "bottom" };
ZEnumEntry cProperties::NamespaceItem_2950_left_legend = { &NamespaceItem_2950_bottom, left_legend, "left_legend" };
ZEnumInfo cProperties::NamespaceItem_2950 = { &NamespaceItem_2950_left_legend, "EIconAlignment", 4 };

ZPropertyInfo CMapIconDraw::Info = { &cProperties::NamespaceItem_2958.m_Node, &ZSTDOBJ::Info, 0 };
ZVirtualProperty<REFTAB32> cProperties::NamespaceItem_2958 = {
    { 0, 0, FILTER_LevelFile }, &VirtualTable_VP__4,
    static_cast<void (ZSerializableBase::*)(REFTAB32 &)>(&CMapIconDraw::GetTextObjects),
    static_cast<void (ZSerializableBase::*)(const REFTAB32 &)>(&CMapIconDraw::SetTextObjects)
};

ZPropertyInfo CIngameMap::Info = { &cProperties::NamespaceItem_2961.m_Node, &ZEventBase::Info, 0 };
ZDataProperty<ZGEOMREF> cProperties::NamespaceItem_2961 = { { &NamespaceItem_2962.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__5, static_cast<REF ZSerializableBase::*>(&CIngameMap::m_rBackgroundCamera) };
ZDataProperty<ZGEOMREF> cProperties::NamespaceItem_2962 = { { &NamespaceItem_2963.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__5, static_cast<REF ZSerializableBase::*>(&CIngameMap::m_rMapCamera) };
ZDataProperty<ZGEOMREF> cProperties::NamespaceItem_2963 = { { &NamespaceItem_2964.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__5, static_cast<REF ZSerializableBase::*>(&CIngameMap::m_rOverlayCamera) };
ZDataProperty<ZGEOMREF> cProperties::NamespaceItem_2964 = { { &NamespaceItem_2965.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__5, static_cast<REF ZSerializableBase::*>(&CIngameMap::m_rIconCamera) };
ZDataProperty<ZGEOMREF> cProperties::NamespaceItem_2965 = { { &NamespaceItem_2966.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__5, static_cast<REF ZSerializableBase::*>(&CIngameMap::m_rIconGroup) };
ZDataProperty<ZGEOMREF> cProperties::NamespaceItem_2966 = { { &NamespaceItem_2967.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__5, static_cast<REF ZSerializableBase::*>(&CIngameMap::m_rReferenceCamera) };
ZDataProperty<ZGEOMREF> cProperties::NamespaceItem_2967 = { { &NamespaceItem_2968.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__5, static_cast<REF ZSerializableBase::*>(&CIngameMap::m_rZoomCursor) };
ZDataProperty<ZGEOMREF> cProperties::NamespaceItem_2968 = { { &NamespaceItem_2969.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__5, static_cast<REF ZSerializableBase::*>(&CIngameMap::m_rPanCursor) };
ZDataProperty<ZGEOMREF> cProperties::NamespaceItem_2969 = { { &NamespaceItem_2970.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__5, static_cast<REF ZSerializableBase::*>(&CIngameMap::m_rBackgroundGroup) };
ZDataProperty<ZGEOMREF> cProperties::NamespaceItem_2970 = { { &NamespaceItem_2971.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__5, static_cast<REF ZSerializableBase::*>(&CIngameMap::m_rOverlayGroup) };
ZDataProperty<ZGEOMREF> cProperties::NamespaceItem_2971 = { { &NamespaceItem_2972.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__5, static_cast<REF ZSerializableBase::*>(&CIngameMap::m_rZoomBox) };
ZDataProperty<ZGEOMREF> cProperties::NamespaceItem_2972 = { { &NamespaceItem_2973.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__5, static_cast<REF ZSerializableBase::*>(&CIngameMap::m_rSelectionList) };
ZDataProperty<ZGEOMREF> cProperties::NamespaceItem_2973 = { { &NamespaceItem_2974.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__5, static_cast<REF ZSerializableBase::*>(&CIngameMap::m_rCurrentMapTitle) };
ZDataProperty<ZGEOMREF> cProperties::NamespaceItem_2974 = { { &NamespaceItem_2975.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__5, static_cast<REF ZSerializableBase::*>(&CIngameMap::m_rLegendButton) };
ZDataProperty<REFTAB32> cProperties::NamespaceItem_2975 = { { &NamespaceItem_2976.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__4, static_cast<REFTAB32 ZSerializableBase::*>(&CIngameMap::m_rtButtons) };
ZDataProperty<ZGEOMREF> cProperties::NamespaceItem_2976 = { { &NamespaceItem_2977.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__5, static_cast<REF ZSerializableBase::*>(&CIngameMap::m_rCompass) };
ZVirtualProperty<ZGEOMREF> cProperties::NamespaceItem_2977 = {
    { &NamespaceItem_2983.m_Node, 0, FILTER_LevelFile }, &VirtualTable_VP__5,
    static_cast<void (ZSerializableBase::*)(REF &)>(&CIngameMap::GetLegendGroup),
    static_cast<void (ZSerializableBase::*)(const REF &)>(&CIngameMap::SetLegendGroup)
};
ZDataProperty<int> cProperties::NamespaceItem_2983 = { { &NamespaceItem_2984.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__7, static_cast<int ZSerializableBase::*>(&CIngameMap::m_iCurrentMapIndexOffset) };
ZDataProperty<REFTAB> cProperties::NamespaceItem_2984 = { { &NamespaceItem_2985.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__3, static_cast<REFTAB ZSerializableBase::*>(&CIngameMap::m_rtIcons) };
ZDataProperty<REFTAB> cProperties::NamespaceItem_2985 = { { &NamespaceItem_2986.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__3, static_cast<REFTAB ZSerializableBase::*>(&CIngameMap::m_rtTexts) };
ZDataProperty<float[2]> cProperties::NamespaceItem_2986 = { { &NamespaceItem_2987.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__80, static_cast<float (ZSerializableBase::*)[2]>(&CIngameMap::m_v2MapPosition) };
ZDataProperty<float[2]> cProperties::NamespaceItem_2987 = { { &NamespaceItem_2988.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__80, static_cast<float (ZSerializableBase::*)[2]>(&CIngameMap::m_v2MousePosition) };
ZDataProperty<float[3]> cProperties::NamespaceItem_2988 = { { &NamespaceItem_2989.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__12, static_cast<float (ZSerializableBase::*)[3]>(&CIngameMap::m_vOldCamPos) };
ZDataProperty<float[3]> cProperties::NamespaceItem_2989 = { { &NamespaceItem_2990.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__12, static_cast<float (ZSerializableBase::*)[3]>(&CIngameMap::m_vOldZoomBoxPos) };
ZDataProperty<float[9]> cProperties::NamespaceItem_2990 = { { &NamespaceItem_2991.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__30, static_cast<float (ZSerializableBase::*)[9]>(&CIngameMap::m_mBoxMat) };
ZDataProperty<float> cProperties::NamespaceItem_2991 = { { &NamespaceItem_2992.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__11, static_cast<float ZSerializableBase::*>(&CIngameMap::m_fZoomBoxStartScale) };
ZDataProperty<float> cProperties::NamespaceItem_2992 = { { &NamespaceItem_2993.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__11, static_cast<float ZSerializableBase::*>(&CIngameMap::m_fZoomBoxEndScale) };
ZDataProperty<float> cProperties::NamespaceItem_2993 = { { &NamespaceItem_2994.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__11, static_cast<float ZSerializableBase::*>(&CIngameMap::m_fCurrentScale) };
ZDataProperty<float> cProperties::NamespaceItem_2994 = { { &NamespaceItem_2995.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__11, static_cast<float ZSerializableBase::*>(&CIngameMap::m_fScalePul) };
ZDataProperty<float[2]> cProperties::NamespaceItem_2995 = { { &NamespaceItem_2996.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__80, static_cast<float (ZSerializableBase::*)[2]>(&CIngameMap::m_v2SubScale) };
ZDataProperty<float[2]> cProperties::NamespaceItem_2996 = { { &NamespaceItem_2997.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__80, static_cast<float (ZSerializableBase::*)[2]>(&CIngameMap::m_v2MouseStartPosition) };
ZDataProperty<float> cProperties::NamespaceItem_2997 = { { &NamespaceItem_2998.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__11, static_cast<float ZSerializableBase::*>(&CIngameMap::m_fMouseDownTime) };
ZDataProperty<ZGROUP *> cProperties::NamespaceItem_2998 = { { 0, 0, FILTER_SavedGame }, &VirtualTable_DP__75, static_cast<ZGROUP *ZSerializableBase::*>(&CIngameMap::m_pCurSniperOverlay) };

ZPropertyInfo CMapObject::Info = { &cProperties::NamespaceItem_3001.m_Node, &ZEventBase::Info, 0 };
ZEnumEntry cProperties::NamespaceItem_3000_SewerHole = { 0, CMapObject::SewerHole, "SewerHole" };
ZEnumEntry cProperties::NamespaceItem_3000_Ladder = { &NamespaceItem_3000_SewerHole, CMapObject::Ladder, "Ladder" };
ZEnumEntry cProperties::NamespaceItem_3000_InterestPoint = { &NamespaceItem_3000_Ladder, CMapObject::InterestPoint, "InterestPoint" };
ZEnumEntry cProperties::NamespaceItem_3000_PowerSwitch = { &NamespaceItem_3000_InterestPoint, CMapObject::PowerSwitch, "PowerSwitch" };
ZEnumEntry cProperties::NamespaceItem_3000_Elevator = { &NamespaceItem_3000_PowerSwitch, CMapObject::Elevator, "Elevator" };
ZEnumEntry cProperties::NamespaceItem_3000_Vehicle = { &NamespaceItem_3000_Elevator, CMapObject::Vehicle, "Vehicle" };
ZEnumEntry cProperties::NamespaceItem_3000_StairsDown = { &NamespaceItem_3000_Vehicle, CMapObject::StairsDown, "StairsDown" };
ZEnumEntry cProperties::NamespaceItem_3000_StairsUp = { &NamespaceItem_3000_StairsDown, CMapObject::StairsUp, "StairsUp" };
ZEnumEntry cProperties::NamespaceItem_3000_ExitPoint = { &NamespaceItem_3000_StairsUp, CMapObject::ExitPoint, "ExitPoint" };
ZEnumEntry cProperties::NamespaceItem_3000_Pickup = { &NamespaceItem_3000_ExitPoint, CMapObject::Pickup, "Pickup" };
ZEnumEntry cProperties::NamespaceItem_3000_Hitman = { &NamespaceItem_3000_Pickup, CMapObject::Hitman, "Hitman" };
ZEnumEntry cProperties::NamespaceItem_3000_Enemy = { &NamespaceItem_3000_Hitman, CMapObject::Enemy, "Enemy" };
ZEnumEntry cProperties::NamespaceItem_3000_Neutral = { &NamespaceItem_3000_Enemy, CMapObject::Neutral, "Neutral" };
ZEnumEntry cProperties::NamespaceItem_3000_Target = { &NamespaceItem_3000_Neutral, CMapObject::Target, "Target" };
ZEnumEntry cProperties::NamespaceItem_3000_None = { &NamespaceItem_3000_Target, CMapObject::None, "None" };
ZEnumEntry cProperties::NamespaceItem_3000_Animal = { &NamespaceItem_3000_None, CMapObject::Animal, "Animal" };
ZEnumEntry cProperties::NamespaceItem_3000_EnemyDead = { &NamespaceItem_3000_Animal, CMapObject::EnemyDead, "EnemyDead" };
ZEnumEntry cProperties::NamespaceItem_3000_NeutralDead = { &NamespaceItem_3000_EnemyDead, CMapObject::NeutralDead, "NeutralDead" };
ZEnumEntry cProperties::NamespaceItem_3000_TargetDead = { &NamespaceItem_3000_NeutralDead, CMapObject::TargetDead, "TargetDead" };
ZEnumEntry cProperties::NamespaceItem_3000_AnimalDead = { &NamespaceItem_3000_TargetDead, CMapObject::AnimalDead, "AnimalDead" };
ZEnumEntry cProperties::NamespaceItem_3000_Police = { &NamespaceItem_3000_AnimalDead, CMapObject::Police, "Police" };
ZEnumEntry cProperties::NamespaceItem_3000_PoliceDead = { &NamespaceItem_3000_Police, CMapObject::PoliceDead, "PoliceDead" };
ZEnumEntry cProperties::NamespaceItem_3000_Helicopter = { &NamespaceItem_3000_PoliceDead, CMapObject::Helicopter, "Helicopter" };
ZEnumEntry cProperties::NamespaceItem_3000_VIP = { &NamespaceItem_3000_Helicopter, CMapObject::VIP, "VIP" };
ZEnumEntry cProperties::NamespaceItem_3000_VIPDead = { &NamespaceItem_3000_VIP, CMapObject::VIPDead, "VIPDead" };
ZEnumEntry cProperties::NamespaceItem_3000_Stairs = { &NamespaceItem_3000_VIPDead, CMapObject::Stairs, "Stairs" };
ZEnumEntry cProperties::NamespaceItem_3000_ICA = { &NamespaceItem_3000_Stairs, CMapObject::ICA, "ICA" };
ZEnumEntry cProperties::NamespaceItem_3000_Guardquarters = { &NamespaceItem_3000_ICA, CMapObject::Guardquarters, "Guardquarters" };
ZEnumEntry cProperties::NamespaceItem_3000_OptionalTarget = { &NamespaceItem_3000_Guardquarters, CMapObject::OptionalTarget, "OptionalTarget" };
ZEnumEntry cProperties::NamespaceItem_3000_DeadOptionalTarget = { &NamespaceItem_3000_OptionalTarget, CMapObject::DeadOptionalTarget, "DeadOptionalTarget" };
ZEnumInfo cProperties::NamespaceItem_3000 = { &NamespaceItem_3000_DeadOptionalTarget, "EIconType", 4 };
ZVirtualEnumProperty<CMapObject::EIconType> cProperties::NamespaceItem_3001 = {
    { &NamespaceItem_3002.m_Node, 0, FILTER_LevelFile }, &VirtualTable_VP__172,
    static_cast<void (ZSerializableBase::*)(CMapObject::EIconType &)>(&CMapObject::GetIcon),
    static_cast<void (ZSerializableBase::*)(const CMapObject::EIconType &)>(&CMapObject::SetIcon),
    &NamespaceItem_3000
};
ZVirtualProperty<bool> cProperties::NamespaceItem_3002 = {
    { 0, 0, FILTER_LevelFile }, &VirtualTable_VP__1,
    static_cast<void (ZSerializableBase::*)(bool &)>(&CMapObject::GetVisible),
    static_cast<void (ZSerializableBase::*)(const bool &)>(&CMapObject::SetVisible)
};

ZPropertyInfo CMapText::Info = { &cProperties::NamespaceItem_3004.m_Node, &ZEventBase::Info, 0 };
ZVirtualProperty<ZCOLOR> cProperties::NamespaceItem_3004 = {
    { &NamespaceItem_3005.m_Node, 0, FILTER_LevelFile }, &VirtualTable_VP__2,
    static_cast<void (ZSerializableBase::*)(uint32 &)>(&CMapText::GetColor),
    static_cast<void (ZSerializableBase::*)(const uint32 &)>(&CMapText::SetColor)
};
ZVirtualProperty<ZBitfield<EAnimMode> > cProperties::NamespaceItem_3005 = {
    { &NamespaceItem_3006.m_Node, 0, FILTER_LevelFile }, &VirtualTable_VP__173,
    static_cast<void (ZSerializableBase::*)(ZBitfield<EAnimMode> &)>(&CMapText::GetAnimation),
    static_cast<void (ZSerializableBase::*)(const ZBitfield<EAnimMode> &)>(&CMapText::SetAnimation)
};
ZVirtualProperty<ZRTString> cProperties::NamespaceItem_3006 = {
    { &NamespaceItem_3007.m_Node, 0, FILTER_LevelFile }, &VirtualTable_VP__16,
    static_cast<void (ZSerializableBase::*)(ZRTString &)>(&CMapText::GetLocaleId),
    static_cast<void (ZSerializableBase::*)(const ZRTString &)>(&CMapText::SetLocaleId)
};
ZVirtualProperty<bool> cProperties::NamespaceItem_3007 = {
    { &NamespaceItem_3008.m_Node, 0, FILTER_LevelFile }, &VirtualTable_VP__1,
    static_cast<void (ZSerializableBase::*)(bool &)>(&CMapText::GetVisible),
    static_cast<void (ZSerializableBase::*)(const bool &)>(&CMapText::SetVisible)
};
ZVirtualProperty<bool> cProperties::NamespaceItem_3008 = {
    { &NamespaceItem_3009.m_Node, 0, FILTER_LevelFile }, &VirtualTable_VP__1,
    static_cast<void (ZSerializableBase::*)(bool &)>(&CMapText::GetRotate),
    static_cast<void (ZSerializableBase::*)(const bool &)>(&CMapText::SetRotate)
};
ZVirtualProperty<float> cProperties::NamespaceItem_3009 = {
    { &NamespaceItem_3010.m_Node, 0, FILTER_LevelFile }, &VirtualTable_VP__11,
    static_cast<void (ZSerializableBase::*)(float &)>(&CMapText::GetSize),
    static_cast<void (ZSerializableBase::*)(const float &)>(&CMapText::SetSize)
};
ZVirtualEnumProperty<EIconAlignment> cProperties::NamespaceItem_3010 = {
    { 0, 0, FILTER_LevelFile }, &VirtualTable_VP__174,
    static_cast<void (ZSerializableBase::*)(EIconAlignment &)>(&CMapText::GetAlignment),
    static_cast<void (ZSerializableBase::*)(const EIconAlignment &)>(&CMapText::SetAlignment),
    &NamespaceItem_2950
};

ZPropertyInfo ZHM3CameraColi::Info = { &cProperties::NamespaceItem_3013.m_Node, &RTP::cBase::Info, 0 };
ZDataProperty<float> cProperties::NamespaceItem_3013 = { { &NamespaceItem_3014.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__11, static_cast<float ZSerializableBase::*>(&ZHM3CameraColi::m_fColiLengthTimed) };
ZDataProperty<TIMETYPE> cProperties::NamespaceItem_3014 = { { 0, 0, FILTER_SavedGame }, &VirtualTable_DP__17, static_cast<TIMETYPE ZSerializableBase::*>(&ZHM3CameraColi::m_fColiLengthTime) };

ZPropertyInfo SDualWeapons::Info = { &cProperties::NamespaceItem_3020.m_Node, 0, 0 };
ZDataProperty<ZHM3ItemTemplateWeapon *> cProperties::NamespaceItem_3020 = { { &NamespaceItem_3021.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__175, static_cast<ZHM3ItemTemplateWeapon *ZSerializableBase::*>(&SDualWeapons::m_pTemplate) };
ZDataProperty<ZHM3ItemWeapon *> cProperties::NamespaceItem_3021 = { { &NamespaceItem_3022.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__127, static_cast<ZHM3ItemWeapon *ZSerializableBase::*>(&SDualWeapons::m_pRight) };
ZDataProperty<ZHM3ItemWeapon *> cProperties::NamespaceItem_3022 = { { &NamespaceItem_3023.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__127, static_cast<ZHM3ItemWeapon *ZSerializableBase::*>(&SDualWeapons::m_pLeft) };
ZDataProperty<int> cProperties::NamespaceItem_3023 = { { &NamespaceItem_3024.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__7, static_cast<int ZSerializableBase::*>(&SDualWeapons::m_nRightAmmo) };
ZDataProperty<int> cProperties::NamespaceItem_3024 = { { 0, 0, FILTER_SavedGame }, &VirtualTable_DP__7, static_cast<int ZSerializableBase::*>(&SDualWeapons::m_nLeftAmmo) };
ZEnumEntry cProperties::NamespaceItem_3027_eHideNone = { 0, eHideNone, "eHideNone" };
ZEnumEntry cProperties::NamespaceItem_3027_eHideFront = { &NamespaceItem_3027_eHideNone, eHideFront, "eHideFront" };
ZEnumEntry cProperties::NamespaceItem_3027_eHideBehind = { &NamespaceItem_3027_eHideFront, eHideBehind, "eHideBehind" };
ZEnumEntry cProperties::NamespaceItem_3027_eHideSide = { &NamespaceItem_3027_eHideBehind, eHideSide, "eHideSide" };
ZEnumInfo cProperties::NamespaceItem_3027 = { &NamespaceItem_3027_eHideSide, "eHideStuffState", 4 };

ZPropertyInfo ZHitman3::Info = { &cProperties::NamespaceItem_3029.m_Node, &ZPlayer::Info, 0 };
ZDataProperty<unsigned int> cProperties::NamespaceItem_3029 = { { &NamespaceItem_3030.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__6, static_cast<unsigned int ZSerializableBase::*>(&ZHitman3::m_CurrentStatusExtended) };
ZDataProperty<unsigned int> cProperties::NamespaceItem_3030 = { { &NamespaceItem_3031.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__6, static_cast<unsigned int ZSerializableBase::*>(&ZHitman3::m_LastStatusExtended) };
ZDataProperty<unsigned int> cProperties::NamespaceItem_3031 = { { &NamespaceItem_3032.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__6, static_cast<unsigned int ZSerializableBase::*>(&ZHitman3::m_LastStatus) };
ZDataProperty<bool> cProperties::NamespaceItem_3032 = { { &NamespaceItem_3033.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__1, static_cast<bool ZSerializableBase::*>(&ZHitman3::m_bFakeScopeMode) };
ZDataProperty<ZGEOMREF> cProperties::NamespaceItem_3033 = { { &NamespaceItem_3034.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__5, static_cast<REF ZSerializableBase::*>(&ZHitman3::m_rThis) };
ZDataProperty<bool> cProperties::NamespaceItem_3034 = { { &NamespaceItem_3035.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__1, static_cast<bool ZSerializableBase::*>(&ZHitman3::bSwapBack) };
ZDataProperty<unsigned int[2]> cProperties::NamespaceItem_3035 = { { &NamespaceItem_3036.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__176, static_cast<unsigned int (ZSerializableBase::*)[2]>(&ZHitman3::m_iObjectVisibleFlags) };
ZDataProperty<unsigned int[2]> cProperties::NamespaceItem_3036 = { { &NamespaceItem_3037.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__176, static_cast<unsigned int (ZSerializableBase::*)[2]>(&ZHitman3::m_iLastObjectVisibleFlags) };
ZDataProperty<float> cProperties::NamespaceItem_3037 = { { &NamespaceItem_3038.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__11, static_cast<float ZSerializableBase::*>(&ZHitman3::m_fMapClosedTime) };
ZDataProperty<TIMETYPE> cProperties::NamespaceItem_3038 = { { &NamespaceItem_3039.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__17, static_cast<TIMETYPE ZSerializableBase::*>(&ZHitman3::m_ttDamageGraceTime) };
ZDataProperty<TIMETYPE> cProperties::NamespaceItem_3039 = { { &NamespaceItem_3040.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__17, static_cast<TIMETYPE ZSerializableBase::*>(&ZHitman3::m_ttDeathCutsequenceTime) };
ZDataProperty<TIMETYPE> cProperties::NamespaceItem_3040 = { { &NamespaceItem_3041.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__17, static_cast<TIMETYPE ZSerializableBase::*>(&ZHitman3::m_ttCrouchSneakStartTime) };
ZDataProperty<TIMETYPE> cProperties::NamespaceItem_3041 = { { &NamespaceItem_3042.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__17, static_cast<TIMETYPE ZSerializableBase::*>(&ZHitman3::m_ttLastHitAnimTime) };
ZDataProperty<TIMETYPE> cProperties::NamespaceItem_3042 = { { &NamespaceItem_3043.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__17, static_cast<TIMETYPE ZSerializableBase::*>(&ZHitman3::m_ttLastUpdateActionControl) };
ZDataProperty<float> cProperties::NamespaceItem_3043 = { { &NamespaceItem_3044.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__11, static_cast<float ZSerializableBase::*>(&ZHitman3::m_fTurnSpeed) };
ZDataProperty<float> cProperties::NamespaceItem_3044 = { { &NamespaceItem_3045.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__11, static_cast<float ZSerializableBase::*>(&ZHitman3::m_fHitpoints) };
ZDataProperty<float> cProperties::NamespaceItem_3045 = { { &NamespaceItem_3046.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__11, static_cast<float ZSerializableBase::*>(&ZHitman3::m_fHitpointsMax) };
ZDataProperty<float> cProperties::NamespaceItem_3046 = { { &NamespaceItem_3047.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__11, static_cast<float ZSerializableBase::*>(&ZHitman3::m_fAdrenalineHitpoints) };
ZDataProperty<float> cProperties::NamespaceItem_3047 = { { &NamespaceItem_3048.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__11, static_cast<float ZSerializableBase::*>(&ZHitman3::m_fAdrenalineTimer) };
ZDataProperty<bool> cProperties::NamespaceItem_3048 = { { &NamespaceItem_3049.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__1, static_cast<bool ZSerializableBase::*>(&ZHitman3::m_bPostInit) };
ZDataProperty<unsigned int> cProperties::NamespaceItem_3049 = { { &NamespaceItem_3050.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__6, static_cast<unsigned int ZSerializableBase::*>(&ZHitman3::m_iKnifeCount) };
ZDataProperty<unsigned int> cProperties::NamespaceItem_3050 = { { &NamespaceItem_3051.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__6, static_cast<unsigned int ZSerializableBase::*>(&ZHitman3::m_iStrangleCount) };
ZDataProperty<float> cProperties::NamespaceItem_3051 = { { &NamespaceItem_3052.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__11, static_cast<float ZSerializableBase::*>(&ZHitman3::m_fFallingDamageMultiplier) };
ZDataProperty<float> cProperties::NamespaceItem_3052 = { { &NamespaceItem_3053.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__11, static_cast<float ZSerializableBase::*>(&ZHitman3::m_fLockPickTimeMultiplier) };
ZDataProperty<int> cProperties::NamespaceItem_3053 = { { &NamespaceItem_3054.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__14, static_cast<int ZSerializableBase::*>(&ZHitman3::m_iHitmanHitpoints) };
ZDataProperty<bool> cProperties::NamespaceItem_3054 = { { &NamespaceItem_3055.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__1, static_cast<bool ZSerializableBase::*>(&ZHitman3::m_bAllowHeadShotsAgainstHitman) };
ZDataProperty<ZHM3HmAs *> cProperties::NamespaceItem_3055 = { { &NamespaceItem_3056.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__128, static_cast<ZHM3HmAs *ZSerializableBase::*>(&ZHitman3::m_pCurrentSuit) };
ZDataProperty<SAccessoryGeom[3]> cProperties::NamespaceItem_3056 = { { &NamespaceItem_3057.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__177, static_cast<SAccessoryGeom (ZSerializableBase::*)[3]>(&ZHitman3::m_aAccessoryGeoms) };
ZDataProperty<char> cProperties::NamespaceItem_3057 = { { &NamespaceItem_3058.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__74, static_cast<char ZSerializableBase::*>(&ZHitman3::m_iNumAccessoryGeoms) };
ZDataProperty<char> cProperties::NamespaceItem_3058 = { { &NamespaceItem_3059.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__74, static_cast<char ZSerializableBase::*>(&ZHitman3::m_iOnFirstPersonModeForceThirdPersonModeCount) };
ZDataProperty<ZHM3Actor *> cProperties::NamespaceItem_3059 = { { &NamespaceItem_3060.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__92, static_cast<ZHM3Actor *ZSerializableBase::*>(&ZHitman3::m_pEscort) };
ZDataProperty<bool> cProperties::NamespaceItem_3060 = { { &NamespaceItem_3061.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__1, static_cast<bool ZSerializableBase::*>(&ZHitman3::m_bFireTargetCallBackWait) };
ZDataProperty<bool> cProperties::NamespaceItem_3061 = { { &NamespaceItem_3062.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__1, static_cast<bool ZSerializableBase::*>(&ZHitman3::m_bUseItemUBAnim) };
ZDataProperty<bool> cProperties::NamespaceItem_3062 = { { &NamespaceItem_3063.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__1, static_cast<bool ZSerializableBase::*>(&ZHitman3::m_bOneHandReloading) };
ZDataProperty<bool> cProperties::NamespaceItem_3063 = { { &NamespaceItem_3064.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__1, static_cast<bool ZSerializableBase::*>(&ZHitman3::m_bReloadIng) };
ZDataProperty<ZHM3WeaponsControl::WeaponInfo> cProperties::NamespaceItem_3064 = { { &NamespaceItem_3065.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__178, static_cast<ZHM3WeaponsControl::WeaponInfo ZSerializableBase::*>(static_cast<ZHM3WeaponsControl::WeaponInfo ZHitman3::*>(&ZHitman3::m_RHandWeaponInfo)) };
ZDataProperty<ZHM3WeaponsControl::WeaponInfo> cProperties::NamespaceItem_3065 = { { &NamespaceItem_3068.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__178, static_cast<ZHM3WeaponsControl::WeaponInfo ZSerializableBase::*>(static_cast<ZHM3WeaponsControl::WeaponInfo ZHitman3::*>(&ZHitman3::m_LHandWeaponInfo)) };
ZDataProperty<bool> cProperties::NamespaceItem_3068 = { { &NamespaceItem_3069.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__1, static_cast<bool ZSerializableBase::*>(&ZHitman3::m_bLastCutsequence) };
ZDataProperty<bool> cProperties::NamespaceItem_3069 = { { &NamespaceItem_3070.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__1, static_cast<bool ZSerializableBase::*>(&ZHitman3::m_bVisibleToCameraUpdate) };
ZDataProperty<bool> cProperties::NamespaceItem_3070 = { { &NamespaceItem_3071.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__1, static_cast<bool ZSerializableBase::*>(&ZHitman3::m_bFirstPersonModeBones) };
ZDataProperty<bool> cProperties::NamespaceItem_3071 = { { &NamespaceItem_3072.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__1, static_cast<bool ZSerializableBase::*>(&ZHitman3::m_bCameraToggleAllowed) };
ZDataProperty<ZHM3Actor *> cProperties::NamespaceItem_3072 = { { &NamespaceItem_3073.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__92, static_cast<ZHM3Actor *ZSerializableBase::*>(&ZHitman3::m_pHumanShieldTarget) };
ZDataProperty<ZHM3Actor *> cProperties::NamespaceItem_3073 = { { &NamespaceItem_3074.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__92, static_cast<ZHM3Actor *ZSerializableBase::*>(&ZHitman3::m_pCurrentVictim) };
ZDataProperty<ZHM3ItemWeapon *> cProperties::NamespaceItem_3074 = { { &NamespaceItem_3075.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__127, static_cast<ZHM3ItemWeapon *ZSerializableBase::*>(&ZHitman3::m_pDualWeaponsPickupItem) };
ZDataProperty<ZStackArray<10, SDualWeapons> > cProperties::NamespaceItem_3075 = { { &NamespaceItem_3076.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__179, static_cast<ZStackArray<10, SDualWeapons> ZSerializableBase::*>(&ZHitman3::m_DualWeaponsTemplateList) };
ZDataProperty<bool> cProperties::NamespaceItem_3076 = { { &NamespaceItem_3077.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__1, static_cast<bool ZSerializableBase::*>(&ZHitman3::m_bSuitcasePackUnpackActive) };
ZDataProperty<bool> cProperties::NamespaceItem_3077 = { { &NamespaceItem_3078.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__1, static_cast<bool ZSerializableBase::*>(&ZHitman3::m_bSuitcasePackUnpackInitialPosReached) };
ZDataProperty<ZHM3ItemWeapon *> cProperties::NamespaceItem_3078 = { { &NamespaceItem_3079.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__127, static_cast<ZHM3ItemWeapon *ZSerializableBase::*>(&ZHitman3::m_pSuitcasePackUnpackItemSniper) };
ZDataProperty<ZHM3ItemContainer *> cProperties::NamespaceItem_3079 = { { &NamespaceItem_3080.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__180, static_cast<ZHM3ItemContainer *ZSerializableBase::*>(&ZHitman3::m_pSuitcasePackUnpackItemSuitcase) };
ZDataProperty<bool> cProperties::NamespaceItem_3080 = { { &NamespaceItem_3081.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__1, static_cast<bool ZSerializableBase::*>(&ZHitman3::m_bPackSuitcase) };
ZDataProperty<unsigned int[15]> cProperties::NamespaceItem_3081 = { { &NamespaceItem_3082.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__181, static_cast<unsigned int (ZSerializableBase::*)[15]>(&ZHitman3::m_CurrentStatusBuffer) };
ZDataProperty<unsigned int[15]> cProperties::NamespaceItem_3082 = { { &NamespaceItem_3083.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__181, static_cast<unsigned int (ZSerializableBase::*)[15]>(&ZHitman3::m_CurrentStatusExtendedBuffer) };
ZDataProperty<ZGROUP *> cProperties::NamespaceItem_3083 = { { &NamespaceItem_3084.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__75, static_cast<ZGROUP *ZSerializableBase::*>(&ZHitman3::m_pSuitcaseUnpackSniper) };
ZDataProperty<ZGROUP *> cProperties::NamespaceItem_3084 = { { &NamespaceItem_3085.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__75, static_cast<ZGROUP *ZSerializableBase::*>(&ZHitman3::m_pSuitcasePackSniper) };
ZDataProperty<ZGROUP *> cProperties::NamespaceItem_3085 = { { &NamespaceItem_3086.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__75, static_cast<ZGROUP *ZSerializableBase::*>(&ZHitman3::m_pPackFlightCase) };
ZDataProperty<ZGROUP *> cProperties::NamespaceItem_3086 = { { &NamespaceItem_3087.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__75, static_cast<ZGROUP *ZSerializableBase::*>(&ZHitman3::m_pUnPackFlightCase) };
ZDataProperty<TIMETYPE> cProperties::NamespaceItem_3087 = { { &NamespaceItem_3088.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__17, static_cast<TIMETYPE ZSerializableBase::*>(&ZHitman3::m_ttStartBreathTime) };
ZDataProperty<float> cProperties::NamespaceItem_3088 = { { &NamespaceItem_3089.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__11, static_cast<float ZSerializableBase::*>(&ZHitman3::m_fBreathTime) };
ZDataProperty<bool> cProperties::NamespaceItem_3089 = { { &NamespaceItem_3090.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__1, static_cast<bool ZSerializableBase::*>(&ZHitman3::m_bBreathIn) };
ZDataProperty<ZParticleEmitter *> cProperties::NamespaceItem_3090 = { { &NamespaceItem_3091.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__131, static_cast<ZParticleEmitter *ZSerializableBase::*>(&ZHitman3::m_pBreathEmitter) };
ZDataProperty<bool> cProperties::NamespaceItem_3091 = { { &NamespaceItem_3092.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__1, static_cast<bool ZSerializableBase::*>(&ZHitman3::m_bIsInOutsideLocation) };
ZDataProperty<ZStackArray<3, ZHM3ItemBomb *> > cProperties::NamespaceItem_3092 = { { &NamespaceItem_3093.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__182, static_cast<ZStackArray<3, ZHM3ItemBomb *> ZSerializableBase::*>(&ZHitman3::m_PlantedBombs) };
ZDataProperty<ZGEOM *> cProperties::NamespaceItem_3093 = { { &NamespaceItem_3094.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__18, static_cast<ZGEOM *ZSerializableBase::*>(&ZHitman3::m_pLastPlaceBombGeom) };
ZDataProperty<ZROOM *> cProperties::NamespaceItem_3094 = { { &NamespaceItem_3095.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__81, static_cast<ZROOM *ZSerializableBase::*>(&ZHitman3::m_pCurrentRoom) };
ZDataProperty<bool> cProperties::NamespaceItem_3095 = { { &NamespaceItem_3096.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__1, static_cast<bool ZSerializableBase::*>(&ZHitman3::m_bZoneClear) };
ZDataProperty<bool> cProperties::NamespaceItem_3096 = { { &NamespaceItem_3097.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__1, static_cast<bool ZSerializableBase::*>(&ZHitman3::m_bRequestZoneValidate) };
ZDataProperty<ZGEOM *> cProperties::NamespaceItem_3097 = { { &NamespaceItem_3098.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__18, static_cast<ZGEOM *ZSerializableBase::*>(&ZHitman3::m_pRequiredHeadwear) };
ZDataProperty<ZGEOM *> cProperties::NamespaceItem_3098 = { { &NamespaceItem_3099.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__18, static_cast<ZGEOM *ZSerializableBase::*>(&ZHitman3::m_pRequiredAttachedItem) };
ZDataProperty<ZGEOM *> cProperties::NamespaceItem_3099 = { { &NamespaceItem_3100.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__18, static_cast<ZGEOM *ZSerializableBase::*>(&ZHitman3::m_pZoneControl) };
ZDataProperty<ZROOM *> cProperties::NamespaceItem_3100 = { { &NamespaceItem_3101.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__81, static_cast<ZROOM *ZSerializableBase::*>(&ZHitman3::m_pBackdropRoom) };
ZDataProperty<ZGEOM *> cProperties::NamespaceItem_3101 = { { &NamespaceItem_3102.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__18, static_cast<ZGEOM *ZSerializableBase::*>(&ZHitman3::m_pChuteColiGeom) };
ZDataProperty<ZGEOM *> cProperties::NamespaceItem_3102 = { { &NamespaceItem_3103.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__18, static_cast<ZGEOM *ZSerializableBase::*>(&ZHitman3::m_pBedGeom) };
ZDataProperty<ZGEOM *> cProperties::NamespaceItem_3103 = { { &NamespaceItem_3104.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__18, static_cast<ZGEOM *ZSerializableBase::*>(&ZHitman3::m_pCloset) };
ZDataProperty<float[3]> cProperties::NamespaceItem_3104 = { { &NamespaceItem_3105.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__12, static_cast<float (ZSerializableBase::*)[3]>(&ZHitman3::m_vLastValidPFPos) };
ZDataProperty<bool> cProperties::NamespaceItem_3105 = { { &NamespaceItem_3106.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__1, static_cast<bool ZSerializableBase::*>(&ZHitman3::m_bIsInValidComponent) };
ZDataProperty<ZGEOM *> cProperties::NamespaceItem_3106 = { { &NamespaceItem_3107.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__18, static_cast<ZGEOM *ZSerializableBase::*>(&ZHitman3::m_pLastDoor) };
ZDataProperty<float[3]> cProperties::NamespaceItem_3107 = { { &NamespaceItem_3108.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__12, static_cast<float (ZSerializableBase::*)[3]>(&ZHitman3::m_ActorAimPoint) };
ZDataProperty<float[3]> cProperties::NamespaceItem_3108 = { { &NamespaceItem_3109.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__12, static_cast<float (ZSerializableBase::*)[3]>(&ZHitman3::m_ActorAimOffset) };
ZDataProperty<float> cProperties::NamespaceItem_3109 = { { &NamespaceItem_3110.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__11, static_cast<float ZSerializableBase::*>(&ZHitman3::m_fLightMultiplier) };
ZDataProperty<float> cProperties::NamespaceItem_3110 = { { &NamespaceItem_3111.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__11, static_cast<float ZSerializableBase::*>(&ZHitman3::m_fVisionRangeMultiplier) };
ZDataProperty<ZGEOM *> cProperties::NamespaceItem_3111 = { { &NamespaceItem_3112.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__18, static_cast<ZGEOM *ZSerializableBase::*>(&ZHitman3::m_pPickLockDoor) };
ZDataProperty<bool> cProperties::NamespaceItem_3112 = { { &NamespaceItem_3113.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__1, static_cast<bool ZSerializableBase::*>(&ZHitman3::m_bRightDualWeaponUnequipInProgress) };
ZDataProperty<bool> cProperties::NamespaceItem_3113 = { { &NamespaceItem_3114.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__1, static_cast<bool ZSerializableBase::*>(&ZHitman3::m_bLeftDualWeaponUnequipInProgress) };
ZDataProperty<bool> cProperties::NamespaceItem_3114 = { { &NamespaceItem_3115.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__1, static_cast<bool ZSerializableBase::*>(&ZHitman3::m_BloodTrailStartFlag) };
ZDataProperty<float[3]> cProperties::NamespaceItem_3115 = { { &NamespaceItem_3116.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__12, static_cast<float (ZSerializableBase::*)[3]>(&ZHitman3::m_BloodTrailStartPos) };
ZDataProperty<TIMETYPE> cProperties::NamespaceItem_3116 = { { &NamespaceItem_3117.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__17, static_cast<TIMETYPE ZSerializableBase::*>(&ZHitman3::m_LastUpdateBloodTrails) };
ZDataProperty<float> cProperties::NamespaceItem_3117 = { { &NamespaceItem_3118.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__11, static_cast<float ZSerializableBase::*>(&ZHitman3::m_NextWaitTimeBloodTrails) };
ZDataProperty<int> cProperties::NamespaceItem_3118 = { { &NamespaceItem_3119.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__14, static_cast<int ZSerializableBase::*>(&ZHitman3::m_iNumTrailsInCurrentTrail) };
ZDataProperty<float> cProperties::NamespaceItem_3119 = { { &NamespaceItem_3120.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__11, static_cast<float ZSerializableBase::*>(&ZHitman3::m_fCurrentTrailSize) };
ZDataProperty<bool> cProperties::NamespaceItem_3120 = { { &NamespaceItem_3121.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__1, static_cast<bool ZSerializableBase::*>(&ZHitman3::m_bHMIsOnTopOfElevator) };
ZDataProperty<float> cProperties::NamespaceItem_3121 = { { &NamespaceItem_3122.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__11, static_cast<float ZSerializableBase::*>(&ZHitman3::m_fOldMovePoolWeight) };
ZDataProperty<ZGROUP *> cProperties::NamespaceItem_3122 = { { &NamespaceItem_3123.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__75, static_cast<ZGROUP *ZSerializableBase::*>(&ZHitman3::m_pHitmanDeathSequenceIngame) };
ZDataProperty<bool> cProperties::NamespaceItem_3123 = { { &NamespaceItem_3124.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__1, static_cast<bool ZSerializableBase::*>(&ZHitman3::m_bControlUseOneAloneDisabled) };
ZDataProperty<bool> cProperties::NamespaceItem_3124 = { { &NamespaceItem_3125.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__1, static_cast<bool ZSerializableBase::*>(&ZHitman3::m_bEnableControlUseOneAloneNextFrame) };
ZDataProperty<float[3]> cProperties::NamespaceItem_3125 = { { &NamespaceItem_3126.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__12, static_cast<float (ZSerializableBase::*)[3]>(&ZHitman3::m_vForceDragpos) };
ZDataProperty<bool> cProperties::NamespaceItem_3126 = { { &NamespaceItem_3127.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__1, static_cast<bool ZSerializableBase::*>(&ZHitman3::m_bLandingOnLedge) };
ZDataProperty<bool> cProperties::NamespaceItem_3127 = { { &NamespaceItem_3128.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__1, static_cast<bool ZSerializableBase::*>(&ZHitman3::m_bTighteningFiberWire) };
ZDataProperty<bool> cProperties::NamespaceItem_3128 = { { &NamespaceItem_3129.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__1, static_cast<bool ZSerializableBase::*>(&ZHitman3::m_bMountingWallFromBelow) };
ZDataProperty<bool> cProperties::NamespaceItem_3129 = { { &NamespaceItem_3130.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__1, static_cast<bool ZSerializableBase::*>(&ZHitman3::m_bAutoCrouchWhenTighteningFiberWire) };
ZDataProperty<float> cProperties::NamespaceItem_3130 = { { &NamespaceItem_3131.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__11, static_cast<float ZSerializableBase::*>(&ZHitman3::m_fLastHeadShotTime) };
ZEnumProperty cProperties::NamespaceItem_3131 = { { &NamespaceItem_3132.m_Node, 0, FILTER_SavedGame }, &VirtualTable_EP, reinterpret_cast<EnumValue ZSerializableBase::*>(&ZHitman3::m_eHideState), &NamespaceItem_3027 };
ZEnumProperty cProperties::NamespaceItem_3132 = { { &NamespaceItem_3133.m_Node, 0, FILTER_SavedGame }, &VirtualTable_EP, reinterpret_cast<EnumValue ZSerializableBase::*>(&ZHitman3::m_eHideAnimState), &NamespaceItem_3027 };
ZDataProperty<float> cProperties::NamespaceItem_3133 = { { 0, 0, FILTER_SavedGame }, &VirtualTable_DP__11, static_cast<float ZSerializableBase::*>(&ZHitman3::fLastTransTime) };

ZPropertyInfo ZTimeMultEffectControl::Info = { &cProperties::NamespaceItem_3135.m_Node, &RTP::cBase::Info, 0 };
ZDataProperty<float> cProperties::NamespaceItem_3135 = { { &NamespaceItem_3136.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__11, static_cast<float ZSerializableBase::*>(&ZTimeMultEffectControl::m_fOriginalTimeMult) };
ZDataProperty<float> cProperties::NamespaceItem_3136 = { { &NamespaceItem_3137.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__11, static_cast<float ZSerializableBase::*>(&ZTimeMultEffectControl::m_fWantedTimeMult) };
ZDataProperty<float> cProperties::NamespaceItem_3137 = { { &NamespaceItem_3138.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__11, static_cast<float ZSerializableBase::*>(&ZTimeMultEffectControl::m_fCurrentTimeMult) };
ZDataProperty<TIMETYPE> cProperties::NamespaceItem_3138 = { { &NamespaceItem_3139.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__17, static_cast<TIMETYPE ZSerializableBase::*>(&ZTimeMultEffectControl::m_ttEaseInStartTime) };
ZDataProperty<TIMETYPE> cProperties::NamespaceItem_3139 = { { &NamespaceItem_3140.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__17, static_cast<TIMETYPE ZSerializableBase::*>(&ZTimeMultEffectControl::m_ttEaseInEndTime) };
ZDataProperty<TIMETYPE> cProperties::NamespaceItem_3140 = { { &NamespaceItem_3141.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__17, static_cast<TIMETYPE ZSerializableBase::*>(&ZTimeMultEffectControl::m_ttEaseOutEndTime) };
ZDataProperty<bool> cProperties::NamespaceItem_3141 = { { 0, 0, FILTER_SavedGame }, &VirtualTable_DP__1, static_cast<bool ZSerializableBase::*>(&ZTimeMultEffectControl::m_bActive) };

ZPropertyInfo ZHM3LevelControlM09::Info = { &cProperties::NamespaceItem_3148.m_Node, &ZHM3LevelControl::Info, 0 };
ZDataProperty<REFTAB32> cProperties::NamespaceItem_3148 = { { &NamespaceItem_3149.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__4, static_cast<REFTAB32 ZSerializableBase::*>(&ZHM3LevelControlM09::m_BeginningItems) };
ZDataProperty<REFTAB32> cProperties::NamespaceItem_3149 = { { &NamespaceItem_3150.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__4, static_cast<REFTAB32 ZSerializableBase::*>(&ZHM3LevelControlM09::m_rtClothlist) };
ZDataProperty<ZSDOwner> cProperties::NamespaceItem_3150 = { { &NamespaceItem_3151.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__19, static_cast<ZSDOwner ZSerializableBase::*>(&ZHM3LevelControlM09::m_Music) };
ZDataProperty<ZGEOMREF> cProperties::NamespaceItem_3151 = { { &NamespaceItem_3152.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__5, static_cast<REF ZSerializableBase::*>(&ZHM3LevelControlM09::m_rSecurityDevice) };
ZDataProperty<REFTAB32> cProperties::NamespaceItem_3152 = { { &NamespaceItem_3153.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__4, static_cast<REFTAB32 ZSerializableBase::*>(&ZHM3LevelControlM09::m_rtSuitcaseBoxes) };
ZDataProperty<ZGEOMREF> cProperties::NamespaceItem_3153 = { { &NamespaceItem_3154.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__5, static_cast<REF ZSerializableBase::*>(&ZHM3LevelControlM09::m_rWaterSplashParticleSystem) };
ZDataProperty<ZGEOMREF> cProperties::NamespaceItem_3154 = { { &NamespaceItem_3155.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__5, static_cast<REF ZSerializableBase::*>(&ZHM3LevelControlM09::m_rFuseBox01) };
ZDataProperty<ZGEOMREF> cProperties::NamespaceItem_3155 = { { &NamespaceItem_3156.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__5, static_cast<REF ZSerializableBase::*>(&ZHM3LevelControlM09::m_rFuseBoxGuard01) };
ZDataProperty<REFTAB> cProperties::NamespaceItem_3156 = { { &NamespaceItem_3157.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__3, static_cast<REFTAB ZSerializableBase::*>(&ZHM3LevelControlM09::m_rtAlligators) };
ZDataProperty<ZGEOMREF> cProperties::NamespaceItem_3157 = { { &NamespaceItem_3158.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__5, static_cast<REF ZSerializableBase::*>(&ZHM3LevelControlM09::m_rWaterBox) };
ZDataProperty<bool> cProperties::NamespaceItem_3158 = { { &NamespaceItem_3159.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__1, static_cast<bool ZSerializableBase::*>(&ZHM3LevelControlM09::m_bIsGroomOnBandstand) };
ZDataProperty<float> cProperties::NamespaceItem_3159 = { { &NamespaceItem_3160.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__11, static_cast<float ZSerializableBase::*>(&ZHM3LevelControlM09::m_fWaterBoxSendTime) };
ZDataProperty<REFTAB> cProperties::NamespaceItem_3160 = { { &NamespaceItem_3161.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__3, static_cast<REFTAB ZSerializableBase::*>(&ZHM3LevelControlM09::m_rtNoobs) };
ZDataProperty<bool> cProperties::NamespaceItem_3161 = { { &NamespaceItem_3162.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__1, static_cast<bool ZSerializableBase::*>(&ZHM3LevelControlM09::m_bNoobsDone) };
ZDataProperty<ZAUDIOREF> cProperties::NamespaceItem_3162 = { { &NamespaceItem_3163.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__22, static_cast<uint32 ZSerializableBase::*>(&ZHM3LevelControlM09::m_rSoundBoatArrive) };
ZDataProperty<bool> cProperties::NamespaceItem_3163 = { { &NamespaceItem_3164.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__1, static_cast<bool ZSerializableBase::*>(&ZHM3LevelControlM09::m_bBoatArriveDone) };
ZDataProperty<REFTAB> cProperties::NamespaceItem_3164 = { { &NamespaceItem_3165.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__3, static_cast<REFTAB ZSerializableBase::*>(&ZHM3LevelControlM09::m_rtFemaleDancers) };
ZDataProperty<bool> cProperties::NamespaceItem_3165 = { { &NamespaceItem_3166.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__1, static_cast<bool ZSerializableBase::*>(&ZHM3LevelControlM09::m_bCanHitmanDance) };
ZDataProperty<bool> cProperties::NamespaceItem_3166 = { { &NamespaceItem_3167.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__1, static_cast<bool ZSerializableBase::*>(&ZHM3LevelControlM09::m_bDancing) };
ZDataProperty<float> cProperties::NamespaceItem_3167 = { { &NamespaceItem_3168.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__11, static_cast<float ZSerializableBase::*>(&ZHM3LevelControlM09::m_fDanceWaitTimer) };
ZDataProperty<ZGEOMREF> cProperties::NamespaceItem_3168 = { { 0, 0, FILTER_SavedGame }, &VirtualTable_DP__5, static_cast<REF ZSerializableBase::*>(&ZHM3LevelControlM09::m_rDancePartner) };

ZPropertyInfo ZSoundSpline::Info = { &cProperties::NamespaceItem_3171.m_Node, &ZEventBase::Info, 0 };
ZDataProperty<REFTAB> cProperties::NamespaceItem_3171 = { { &NamespaceItem_3172.m_Node, 0, FILTER_LevelFile | FILTER_SavedGame }, &VirtualTable_DP__3, static_cast<REFTAB ZSerializableBase::*>(&ZSoundSpline::m_PathSet) };
ZDataProperty<float> cProperties::NamespaceItem_3172 = { { &NamespaceItem_3173.m_Node, 0, FILTER_LevelFile | FILTER_SavedGame }, &VirtualTable_DP__11, static_cast<float ZSerializableBase::*>(&ZSoundSpline::m_fSourceLength) };
ZDataProperty<float> cProperties::NamespaceItem_3173 = { { &NamespaceItem_3174.m_Node, 0, FILTER_LevelFile | FILTER_SavedGame }, &VirtualTable_DP__11, static_cast<float ZSerializableBase::*>(&ZSoundSpline::m_fRolloffFactor) };
ZDataProperty<float> cProperties::NamespaceItem_3174 = { { &NamespaceItem_3175.m_Node, 0, FILTER_LevelFile | FILTER_SavedGame }, &VirtualTable_DP__11, static_cast<float ZSerializableBase::*>(&ZSoundSpline::m_fPanFactor) };
ZDataProperty<float> cProperties::NamespaceItem_3175 = { { 0, 0, FILTER_LevelFile | FILTER_SavedGame }, &VirtualTable_DP__11, static_cast<float ZSerializableBase::*>(&ZSoundSpline::m_fMaxDist) };

ZPropertyInfo ZLoader_Sequence_Setup::Info = { &cProperties::NamespaceItem_3177.m_Node, &ZSTDOBJ::Info, 0 };
ZDataProperty<ZFILENAME> cProperties::NamespaceItem_3177 = { { &NamespaceItem_3178.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__33, static_cast<ZRTString ZSerializableBase::*>(&ZLoader_Sequence_Setup::m_Loader_Script_File) };
ZDataProperty<REFTAB32> cProperties::NamespaceItem_3178 = { { 0, 0, FILTER_LevelFile }, &VirtualTable_DP__4, static_cast<REFTAB32 ZSerializableBase::*>(&ZLoader_Sequence_Setup::m_Pictures) };

ZPropertyInfo ZRelayMessage::Info = { &cProperties::NamespaceItem_3189.m_Node, &ZEventBase::Info, 0 };
ZDataProperty<ZMsg> cProperties::NamespaceItem_3189 = { { &NamespaceItem_3190.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__15, static_cast<ZMSG ZSerializableBase::*>(&ZRelayMessage::m_msgIn) };
ZDataProperty<ZMsg> cProperties::NamespaceItem_3190 = { { &NamespaceItem_3191.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__15, static_cast<ZMSG ZSerializableBase::*>(&ZRelayMessage::m_msgOut) };
ZDataProperty<ZGEOMREF> cProperties::NamespaceItem_3191 = { { &NamespaceItem_3192.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__5, static_cast<REF ZSerializableBase::*>(&ZRelayMessage::m_rReceiver) };
ZDataProperty<bool> cProperties::NamespaceItem_3192 = { { 0, 0, FILTER_LevelFile }, &VirtualTable_DP__1, static_cast<bool ZSerializableBase::*>(&ZRelayMessage::m_bSendRecursive) };

ZPropertyInfo ZRelayMessageList::Info = { &cProperties::NamespaceItem_3194.m_Node, &ZEventBase::Info, 0 };
ZDataProperty<ZMsg> cProperties::NamespaceItem_3194 = { { &NamespaceItem_3195.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__15, static_cast<ZMSG ZSerializableBase::*>(&ZRelayMessageList::m_msgIn) };
ZDataProperty<ZMsg> cProperties::NamespaceItem_3195 = { { &NamespaceItem_3196.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__15, static_cast<ZMSG ZSerializableBase::*>(&ZRelayMessageList::m_msgOut) };
ZDataProperty<REFTAB> cProperties::NamespaceItem_3196 = { { &NamespaceItem_3197.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__3, static_cast<REFTAB ZSerializableBase::*>(&ZRelayMessageList::m_Receivers) };
ZDataProperty<float> cProperties::NamespaceItem_3197 = { { &NamespaceItem_3198.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__11, static_cast<float ZSerializableBase::*>(&ZRelayMessageList::m_fTimeDelay) };
ZDataProperty<float> cProperties::NamespaceItem_3198 = { { 0, 0, FILTER_SavedGame }, &VirtualTable_DP__11, static_cast<float ZSerializableBase::*>(&ZRelayMessageList::m_fActivationTime) };

ZPropertyInfo ZPhysicsEffect::Info = { &cProperties::NamespaceItem_3204.m_Node, &ZEventBase::Info, 0 };
ZEnumEntry cProperties::NamespaceItem_3203_CONSTANT = { 0, CONSTANT, "CONSTANT" };
ZEnumEntry cProperties::NamespaceItem_3203_RANDOM_LINEAR = { &NamespaceItem_3203_CONSTANT, RANDOM_LINEAR, "RANDOM_LINEAR" };
ZEnumEntry cProperties::NamespaceItem_3203_RANDOM_SQUARED = { &NamespaceItem_3203_RANDOM_LINEAR, RANDOM_SQUARED, "RANDOM_SQUARED" };
ZEnumInfo cProperties::NamespaceItem_3203 = { &NamespaceItem_3203_RANDOM_SQUARED, "Strength", 4 };
ZDataProperty<bool> cProperties::NamespaceItem_3204 = { { &NamespaceItem_3205.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__1, static_cast<bool ZSerializableBase::*>(&ZPhysicsEffect::m_bActive) };
ZDataProperty<float[3]> cProperties::NamespaceItem_3205 = { { &NamespaceItem_3206.m_Node, 0, FILTER_LevelFile | FILTER_SavedGame }, &VirtualTable_DP__12, static_cast<float (ZSerializableBase::*)[3]>(&ZPhysicsEffect::m_WindSpeed) };
ZEnumProperty cProperties::NamespaceItem_3206 = { { &NamespaceItem_3207.m_Node, 0, FILTER_LevelFile | FILTER_SavedGame }, &VirtualTable_EP, reinterpret_cast<EnumValue ZSerializableBase::*>(&ZPhysicsEffect::m_Strength), &NamespaceItem_3203 };
ZDataProperty<float> cProperties::NamespaceItem_3207 = { { 0, 0, FILTER_LevelFile | FILTER_SavedGame }, &VirtualTable_DP__11, static_cast<float ZSerializableBase::*>(&ZPhysicsEffect::m_fBlow) };

ZPropertyInfo ZFireAlarm::Info = { &cProperties::NamespaceItem_3209.m_Node, &ZEventBase::Info, 0 };
ZDataProperty<ZGEOMREF> cProperties::NamespaceItem_3209 = { { &NamespaceItem_3210.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__5, static_cast<REF ZSerializableBase::*>(&ZFireAlarm::m_rAlarmArea) };
ZDataProperty<ZGEOMREF> cProperties::NamespaceItem_3210 = { { &NamespaceItem_3211.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__5, static_cast<REF ZSerializableBase::*>(&ZFireAlarm::m_rPanicArea) };
ZDataProperty<int> cProperties::NamespaceItem_3211 = { { &NamespaceItem_3212.m_Node, 0, FILTER_LevelFile | FILTER_SavedGame }, &VirtualTable_DP__14, static_cast<int ZSerializableBase::*>(&ZFireAlarm::m_iTime) };
ZDataProperty<float> cProperties::NamespaceItem_3212 = { { 0, 0, FILTER_SavedGame }, &VirtualTable_DP__11, static_cast<float ZSerializableBase::*>(&ZFireAlarm::m_fTimeOutCounter) };

ZPropertyInfo CExplosionController::Info = { &cProperties::NamespaceItem_3215.m_Node, &ZEventBase::Info, 0 };
ZDataProperty<float> cProperties::NamespaceItem_3215 = { { &NamespaceItem_3216.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__11, static_cast<float ZSerializableBase::*>(&CExplosionController::m_fMaxDamage) };
ZDataProperty<float> cProperties::NamespaceItem_3216 = { { &NamespaceItem_3217.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__11, static_cast<float ZSerializableBase::*>(&CExplosionController::m_fMaxDamageRange) };
ZDataProperty<float> cProperties::NamespaceItem_3217 = { { &NamespaceItem_3218.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__11, static_cast<float ZSerializableBase::*>(&CExplosionController::m_fMaxRange) };
ZDataProperty<ZGEOMREF> cProperties::NamespaceItem_3218 = { { &NamespaceItem_3219.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__5, static_cast<REF ZSerializableBase::*>(&CExplosionController::m_rEffectGroup) };
ZDataProperty<ZGEOMREF> cProperties::NamespaceItem_3219 = { { &NamespaceItem_3220.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__5, static_cast<REF ZSerializableBase::*>(&CExplosionController::m_rExplodedGeom) };
ZDataProperty<REFTAB> cProperties::NamespaceItem_3220 = { { &NamespaceItem_3221.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__3, static_cast<REFTAB ZSerializableBase::*>(&CExplosionController::m_rAfterEffectGeomsToActivate) };
ZDataProperty<REFTAB> cProperties::NamespaceItem_3221 = { { &NamespaceItem_3222.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__3, static_cast<REFTAB ZSerializableBase::*>(&CExplosionController::m_rAfterEffectGeomsToInactivate) };
ZDataProperty<float> cProperties::NamespaceItem_3222 = { { &NamespaceItem_3223.m_Node, 0, FILTER_LevelFile | FILTER_SavedGame }, &VirtualTable_DP__11, static_cast<float ZSerializableBase::*>(&CExplosionController::m_fHitPoints) };
ZDataProperty<ZMsg> cProperties::NamespaceItem_3223 = { { 0, 0, FILTER_LevelFile }, &VirtualTable_DP__15, static_cast<ZMSG ZSerializableBase::*>(&CExplosionController::m_msgDirectActivationMessage) };

ZPropertyInfo ZHM3CameraSpring::Info = { &cProperties::NamespaceItem_3225.m_Node, &RTP::cBase::Info, 0 };
ZDataProperty<float> cProperties::NamespaceItem_3225 = { { &NamespaceItem_3226.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__11, static_cast<float ZSerializableBase::*>(&ZHM3CameraSpring::m_fCurLen) };
ZDataProperty<float> cProperties::NamespaceItem_3226 = { { &NamespaceItem_3227.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__11, static_cast<float ZSerializableBase::*>(&ZHM3CameraSpring::m_fRestLen) };
ZDataProperty<float> cProperties::NamespaceItem_3227 = { { &NamespaceItem_3228.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__11, static_cast<float ZSerializableBase::*>(&ZHM3CameraSpring::m_fPreLen) };
ZDataProperty<float> cProperties::NamespaceItem_3228 = { { &NamespaceItem_3229.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__11, static_cast<float ZSerializableBase::*>(&ZHM3CameraSpring::m_fSpd) };
ZDataProperty<float> cProperties::NamespaceItem_3229 = { { &NamespaceItem_3230.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__11, static_cast<float ZSerializableBase::*>(&ZHM3CameraSpring::m_fK) };
ZDataProperty<float> cProperties::NamespaceItem_3230 = { { &NamespaceItem_3231.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__11, static_cast<float ZSerializableBase::*>(&ZHM3CameraSpring::m_fD) };
ZDataProperty<TIMETYPE> cProperties::NamespaceItem_3231 = { { &NamespaceItem_3232.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__17, static_cast<TIMETYPE ZSerializableBase::*>(&ZHM3CameraSpring::m_ttLastUpdate) };
ZDataProperty<float[3]> cProperties::NamespaceItem_3232 = { { 0, 0, FILTER_SavedGame }, &VirtualTable_DP__12, static_cast<float (ZSerializableBase::*)[3]>(&ZHM3CameraSpring::m_vPos) };

ZPropertyInfo ZAllocMany::Info = { &cProperties::NamespaceItem_3237.m_Node, &ZGROUP::Info, 0 };
ZDataProperty<short> cProperties::NamespaceItem_3237 = { { &NamespaceItem_3238.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__13, static_cast<short ZSerializableBase::*>(&ZAllocMany::m_iNumObjects) };
ZDataProperty<short> cProperties::NamespaceItem_3238 = { { &NamespaceItem_3239.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__13, static_cast<short ZSerializableBase::*>(&ZAllocMany::m_iNumFree) };
ZDataProperty<short> cProperties::NamespaceItem_3239 = { { &NamespaceItem_3240.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__13, static_cast<short ZSerializableBase::*>(&ZAllocMany::m_iFreeIndex) };
ZDataProperty<bool> cProperties::NamespaceItem_3240 = { { &NamespaceItem_3241.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__1, static_cast<bool ZSerializableBase::*>(&ZAllocMany::m_bNeedClean) };
ZDataProperty<ZAllocMany *> cProperties::NamespaceItem_3241 = { { &NamespaceItem_3242.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__185, static_cast<ZAllocMany *ZSerializableBase::*>(&ZAllocMany::m_pOriginal) };
ZDataProperty<ZMsg> cProperties::NamespaceItem_3242 = { { &NamespaceItem_3243.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__15, static_cast<ZMSG ZSerializableBase::*>(&ZAllocMany::m_msgActivate) };
ZDataProperty<bool> cProperties::NamespaceItem_3243 = { { &NamespaceItem_3244.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__1, static_cast<bool ZSerializableBase::*>(&ZAllocMany::m_bClone) };
ZDataProperty<ZGEOMREF> cProperties::NamespaceItem_3244 = { { &NamespaceItem_3245.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__5, static_cast<REF ZSerializableBase::*>(&ZAllocMany::m_rCloneGroup) };
ZDataProperty<bool> cProperties::NamespaceItem_3245 = { { 0, 0, FILTER_SavedGame }, &VirtualTable_DP__1, static_cast<bool ZSerializableBase::*>(&ZAllocMany::m_bInitClones) };

ZPropertyInfo CTimeOutDelete::Info = { &cProperties::NamespaceItem_3248.m_Node, &ZEventBase::Info, 0 };
ZEnumEntry cProperties::NamespaceItem_3247_TO_DEACTIVATE = { 0, TO_DEACTIVATE, "TO_DEACTIVATE" };
ZEnumEntry cProperties::NamespaceItem_3247_TO_DELETE = { &NamespaceItem_3247_TO_DEACTIVATE, TO_DELETE, "TO_DELETE" };
ZEnumInfo cProperties::NamespaceItem_3247 = { &NamespaceItem_3247_TO_DELETE, "EOperation", 4 };
ZDataProperty<float> cProperties::NamespaceItem_3248 = { { &NamespaceItem_3249.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__11, static_cast<float ZSerializableBase::*>(&CTimeOutDelete::m_fTimeOut) };
ZDataProperty<ZMsg> cProperties::NamespaceItem_3249 = { { &NamespaceItem_3250.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__15, static_cast<ZMSG ZSerializableBase::*>(&CTimeOutDelete::m_msgActivate) };
ZDataProperty<bool> cProperties::NamespaceItem_3250 = { { &NamespaceItem_3251.m_Node, 0, FILTER_LevelFile | FILTER_SavedGame }, &VirtualTable_DP__1, static_cast<bool ZSerializableBase::*>(&CTimeOutDelete::m_bAutoStart) };
ZEnumProperty cProperties::NamespaceItem_3251 = { { &NamespaceItem_3252.m_Node, 0, FILTER_LevelFile }, &VirtualTable_EP, reinterpret_cast<EnumValue ZSerializableBase::*>(&CTimeOutDelete::m_eOperation), &NamespaceItem_3247 };
ZDataProperty<TIMETYPE> cProperties::NamespaceItem_3252 = { { 0, 0, FILTER_SavedGame }, &VirtualTable_DP__17, static_cast<TIMETYPE ZSerializableBase::*>(&CTimeOutDelete::m_fEndTime) };

ZPropertyInfo ZScriptC::Info = { &cProperties::NamespaceItem_3272.m_Node, &ZEventBase::Info, 0 };
ZVirtualProperty<ZRTString> cProperties::NamespaceItem_3272 = {
    { 0, 0, FILTER_LevelFile | FILTER_SimpleRepack }, &VirtualTable_VP__16,
    static_cast<void (ZSerializableBase::*)(ZRTString &)>(&ZScriptC::GetName),
    static_cast<void (ZSerializableBase::*)(const ZRTString &)>(&ZScriptC::SetName)
};

ZPropertyInfo ZHM3LevelControlM07::Info = { &cProperties::NamespaceItem_3275.m_Node, &ZHM3LevelControl::Info, 0 };
ZDataProperty<REFTAB32> cProperties::NamespaceItem_3275 = { { &NamespaceItem_3276.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__4, static_cast<REFTAB32 ZSerializableBase::*>(&ZHM3LevelControlM07::m_BeginningItems) };
ZDataProperty<REFTAB32> cProperties::NamespaceItem_3276 = { { &NamespaceItem_3277.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__4, static_cast<REFTAB32 ZSerializableBase::*>(&ZHM3LevelControlM07::m_rtClothlist) };
ZDataProperty<ZSDOwner> cProperties::NamespaceItem_3277 = { { &NamespaceItem_3278.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__19, static_cast<ZSDOwner ZSerializableBase::*>(&ZHM3LevelControlM07::m_Music) };
ZDataProperty<ZGEOMREF> cProperties::NamespaceItem_3278 = { { &NamespaceItem_3279.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__5, static_cast<REF ZSerializableBase::*>(&ZHM3LevelControlM07::m_rSecurityDevice) };
ZDataProperty<REFTAB32> cProperties::NamespaceItem_3279 = { { &NamespaceItem_3280.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__4, static_cast<REFTAB32 ZSerializableBase::*>(&ZHM3LevelControlM07::m_rtSuitcaseBoxes) };
ZDataProperty<ZGEOMREF> cProperties::NamespaceItem_3280 = { { 0, 0, FILTER_LevelFile }, &VirtualTable_DP__5, static_cast<REF ZSerializableBase::*>(&ZHM3LevelControlM07::m_rWaterSplashParticleSystem) };

ZPropertyInfo ZWinGfxHandler::Info = { 0, &ZWINGROUP::Info, 0 };

ZPropertyInfo ZVertAnim::Info = { &cProperties::NamespaceItem_3308.m_Node, &ZEventBase::Info, 0 };
ZEnumEntry cProperties::NamespaceItem_3307_eNeutral_ = { 0, ZVertAnim::eNeutral_, "eNeutral_" };
ZEnumEntry cProperties::NamespaceItem_3307_eRandom_ = { &NamespaceItem_3307_eNeutral_, ZVertAnim::eRandom_, "eRandom_" };
ZEnumEntry cProperties::NamespaceItem_3307_eSiblingSharedRandom_ = { &NamespaceItem_3307_eRandom_, ZVertAnim::eSiblingSharedRandom_, "eSiblingSharedRandom_" };
ZEnumInfo cProperties::NamespaceItem_3307 = { &NamespaceItem_3307_eSiblingSharedRandom_, "EPhase", 4 };
ZDataProperty<ZMsg> cProperties::NamespaceItem_3308 = { { &NamespaceItem_3309.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__15, static_cast<ZMSG ZSerializableBase::*>(&ZVertAnim::m_msgActivate) };
ZDataProperty<float> cProperties::NamespaceItem_3309 = { { &NamespaceItem_3310.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__11, static_cast<float ZSerializableBase::*>(&ZVertAnim::m_fFrameNr) };
ZDataProperty<unsigned int> cProperties::NamespaceItem_3310 = { { &NamespaceItem_3311.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__6, static_cast<unsigned int ZSerializableBase::*>(&ZVertAnim::m_lFrameStart) };
ZDataProperty<unsigned int> cProperties::NamespaceItem_3311 = { { &NamespaceItem_3312.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__6, static_cast<unsigned int ZSerializableBase::*>(&ZVertAnim::m_lFrameEnd) };
ZDataProperty<float> cProperties::NamespaceItem_3312 = { { &NamespaceItem_3313.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__11, static_cast<float ZSerializableBase::*>(&ZVertAnim::m_fFPS) };
ZDataProperty<bool> cProperties::NamespaceItem_3313 = { { &NamespaceItem_3314.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__1, static_cast<bool ZSerializableBase::*>(&ZVertAnim::m_bRunOffScreen) };
ZDataProperty<bool> cProperties::NamespaceItem_3314 = { { &NamespaceItem_3315.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__1, static_cast<bool ZSerializableBase::*>(&ZVertAnim::m_bForceUpdate) };
ZDataProperty<bool> cProperties::NamespaceItem_3315 = { { &NamespaceItem_3316.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__1, static_cast<bool ZSerializableBase::*>(&ZVertAnim::m_bDelete) };
ZDataProperty<bool> cProperties::NamespaceItem_3316 = { { &NamespaceItem_3317.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__1, static_cast<bool ZSerializableBase::*>(&ZVertAnim::m_bDeleteEmptyParent) };
ZDataProperty<bool> cProperties::NamespaceItem_3317 = { { &NamespaceItem_3318.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__1, static_cast<bool ZSerializableBase::*>(&ZVertAnim::m_bDeactivate) };
ZDataProperty<bool> cProperties::NamespaceItem_3318 = { { &NamespaceItem_3319.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__1, static_cast<bool ZSerializableBase::*>(&ZVertAnim::m_bLoop) };
ZDataProperty<bool> cProperties::NamespaceItem_3319 = { { &NamespaceItem_3320.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__1, static_cast<bool ZSerializableBase::*>(&ZVertAnim::m_bAutoStart) };
ZEnumProperty cProperties::NamespaceItem_3320 = { { 0, 0, FILTER_LevelFile }, &VirtualTable_EP, reinterpret_cast<EnumValue ZSerializableBase::*>(&ZVertAnim::m_Phase), &NamespaceItem_3307 };

ZPropertyInfo ZUsePoint::Info = { &cProperties::NamespaceItem_3322.m_Node, &ZSTDOBJ::Info, 0 };
ZDataProperty<float> cProperties::NamespaceItem_3322 = { { &NamespaceItem_3323.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__11, static_cast<float ZSerializableBase::*>(&ZUsePoint::m_fProbability) };
ZDataProperty<bool> cProperties::NamespaceItem_3323 = { { &NamespaceItem_3324.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__1, static_cast<bool ZSerializableBase::*>(&ZUsePoint::m_bLocked) };
ZDataProperty<ZGEOMREF> cProperties::NamespaceItem_3324 = { { 0, 0, FILTER_LevelFile }, &VirtualTable_DP__5, static_cast<REF ZSerializableBase::*>(&ZUsePoint::m_rRelocBox) };

ZPropertyInfo ZHM3CombineItems::Info = { &cProperties::NamespaceItem_3326.m_Node, &ZGROUP::Info, 0 };
ZDataProperty<int> cProperties::NamespaceItem_3326 = { { &NamespaceItem_3327.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__7, static_cast<int ZSerializableBase::*>(&ZHM3CombineItems::m_iAllocNumber) };
ZDataProperty<int> cProperties::NamespaceItem_3327 = { { &NamespaceItem_3328.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__7, static_cast<int ZSerializableBase::*>(&ZHM3CombineItems::m_iSpawnedNumber) };
ZDataProperty<bool> cProperties::NamespaceItem_3328 = { { &NamespaceItem_3329.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__1, static_cast<bool ZSerializableBase::*>(&ZHM3CombineItems::m_bSpawnInInventory) };
ZDataProperty<ZGEOMREF> cProperties::NamespaceItem_3329 = { { &NamespaceItem_3330.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__5, static_cast<REF ZSerializableBase::*>(&ZHM3CombineItems::m_rCombine1) };
ZDataProperty<ZGEOMREF> cProperties::NamespaceItem_3330 = { { 0, 0, FILTER_LevelFile }, &VirtualTable_DP__5, static_cast<REF ZSerializableBase::*>(&ZHM3CombineItems::m_rCombine2) };
ZEnumEntry cProperties::NamespaceItem_3331_AT_PICKUP = { 0, AT_PICKUP, "AT_PICKUP" };
ZEnumEntry cProperties::NamespaceItem_3331_AT_BUTTON = { &NamespaceItem_3331_AT_PICKUP, AT_BUTTON, "AT_BUTTON" };
ZEnumEntry cProperties::NamespaceItem_3331_AT_OPENDOOR = { &NamespaceItem_3331_AT_BUTTON, AT_OPENDOOR, "AT_OPENDOOR" };
ZEnumEntry cProperties::NamespaceItem_3331_AT_CLOSEDOOR = { &NamespaceItem_3331_AT_OPENDOOR, AT_CLOSEDOOR, "AT_CLOSEDOOR" };
ZEnumEntry cProperties::NamespaceItem_3331_AT_CLOTHES = { &NamespaceItem_3331_AT_CLOSEDOOR, AT_CLOTHES, "AT_CLOTHES" };
ZEnumEntry cProperties::NamespaceItem_3331_AT_DIALOG = { &NamespaceItem_3331_AT_CLOTHES, AT_DIALOG, "AT_DIALOG" };
ZEnumEntry cProperties::NamespaceItem_3331_AT_GENERIC = { &NamespaceItem_3331_AT_DIALOG, AT_GENERIC, "AT_GENERIC" };
ZEnumEntry cProperties::NamespaceItem_3331_AT_PLACEITEM = { &NamespaceItem_3331_AT_GENERIC, AT_PLACEITEM, "AT_PLACEITEM" };
ZEnumEntry cProperties::NamespaceItem_3331_AT_ALWAYSINRANGE = { &NamespaceItem_3331_AT_PLACEITEM, AT_ALWAYSINRANGE, "AT_ALWAYSINRANGE" };
ZEnumEntry cProperties::NamespaceItem_3331_AT_DRAG = { &NamespaceItem_3331_AT_ALWAYSINRANGE, AT_DRAG, "AT_DRAG" };
ZEnumEntry cProperties::NamespaceItem_3331_AT_PICKDOOR = { &NamespaceItem_3331_AT_DRAG, AT_PICKDOOR, "AT_PICKDOOR" };
ZEnumEntry cProperties::NamespaceItem_3331_AT_PEEKHOLE = { &NamespaceItem_3331_AT_PICKDOOR, AT_PEEKHOLE, "AT_PEEKHOLE" };
ZEnumEntry cProperties::NamespaceItem_3331_AT_DROPBODY = { &NamespaceItem_3331_AT_PEEKHOLE, AT_DROPBODY, "AT_DROPBODY" };
ZEnumEntry cProperties::NamespaceItem_3331_AT_CLIMBWINDOW = { &NamespaceItem_3331_AT_DROPBODY, AT_CLIMBWINDOW, "AT_CLIMBWINDOW" };
ZEnumEntry cProperties::NamespaceItem_3331_AT_CLIMBWALL = { &NamespaceItem_3331_AT_CLIMBWINDOW, AT_CLIMBWALL, "AT_CLIMBWALL" };
ZEnumEntry cProperties::NamespaceItem_3331_AT_HIDECLOSET = { &NamespaceItem_3331_AT_CLIMBWALL, AT_HIDECLOSET, "AT_HIDECLOSET" };
ZEnumEntry cProperties::NamespaceItem_3331_AT_GRAB = { &NamespaceItem_3331_AT_HIDECLOSET, AT_GRAB, "AT_GRAB" };
ZEnumEntry cProperties::NamespaceItem_3331_AT_RELEASE = { &NamespaceItem_3331_AT_GRAB, AT_RELEASE, "AT_RELEASE" };
ZEnumEntry cProperties::NamespaceItem_3331_AT_PUTITEMELEVATOR = { &NamespaceItem_3331_AT_RELEASE, AT_PUTITEMELEVATOR, "AT_PUTITEMELEVATOR" };
ZEnumEntry cProperties::NamespaceItem_3331_AT_JUMPBALCONY = { &NamespaceItem_3331_AT_PUTITEMELEVATOR, AT_JUMPBALCONY, "AT_JUMPBALCONY" };
ZEnumEntry cProperties::NamespaceItem_3331_AT_PLACEBOMB = { &NamespaceItem_3331_AT_JUMPBALCONY, AT_PLACEBOMB, "AT_PLACEBOMB" };
ZEnumEntry cProperties::NamespaceItem_3331_AT_ACTIONKILL = { &NamespaceItem_3331_AT_PLACEBOMB, AT_ACTIONKILL, "AT_ACTIONKILL" };
ZEnumEntry cProperties::NamespaceItem_3331_AT_USESWITCH = { &NamespaceItem_3331_AT_ACTIONKILL, AT_USESWITCH, "AT_USESWITCH" };
ZEnumEntry cProperties::NamespaceItem_3331_AT_HIDEBODYTABLE = { &NamespaceItem_3331_AT_USESWITCH, AT_HIDEBODYTABLE, "AT_HIDEBODYTABLE" };
ZEnumEntry cProperties::NamespaceItem_3331_AT_OPENLID = { &NamespaceItem_3331_AT_HIDEBODYTABLE, AT_OPENLID, "AT_OPENLID" };
ZEnumEntry cProperties::NamespaceItem_3331_AT_CLOSELID = { &NamespaceItem_3331_AT_OPENLID, AT_CLOSELID, "AT_CLOSELID" };
ZEnumEntry cProperties::NamespaceItem_3331_AT_RETRIEVEITEM = { &NamespaceItem_3331_AT_CLOSELID, AT_RETRIEVEITEM, "AT_RETRIEVEITEM" };
ZEnumEntry cProperties::NamespaceItem_3331_AT_PLACE_NOINIT = { &NamespaceItem_3331_AT_RETRIEVEITEM, AT_PLACE_NOINIT, "AT_PLACE_NOINIT" };
ZEnumEntry cProperties::NamespaceItem_3331_AT_PICKUP_NOINIT = { &NamespaceItem_3331_AT_PLACE_NOINIT, AT_PICKUP_NOINIT, "AT_PICKUP_NOINIT" };
ZEnumEntry cProperties::NamespaceItem_3331_AT_OPERATEDOOR = { &NamespaceItem_3331_AT_PICKUP_NOINIT, AT_OPERATEDOOR, "AT_OPERATEDOOR" };
ZEnumEntry cProperties::NamespaceItem_3331_AT_BODYCONTAINER = { &NamespaceItem_3331_AT_OPERATEDOOR, AT_BODYCONTAINER, "AT_BODYCONTAINER" };
ZEnumEntry cProperties::NamespaceItem_3331_AT_USEKEYCARD = { &NamespaceItem_3331_AT_BODYCONTAINER, AT_USEKEYCARD, "AT_USEKEYCARD" };
ZEnumEntry cProperties::NamespaceItem_3331_AT_CLIMBHATCH = { &NamespaceItem_3331_AT_USEKEYCARD, AT_CLIMBHATCH, "AT_CLIMBHATCH" };
ZEnumEntry cProperties::NamespaceItem_3331_AT_STRANGELINELEVATOR = { &NamespaceItem_3331_AT_CLIMBHATCH, AT_STRANGELINELEVATOR, "AT_STRANGELINELEVATOR" };
ZEnumEntry cProperties::NamespaceItem_3331_AT_ELEVATORBUTTON = { &NamespaceItem_3331_AT_STRANGELINELEVATOR, AT_ELEVATORBUTTON, "AT_ELEVATORBUTTON" };
ZEnumEntry cProperties::NamespaceItem_3331_AT_PLACEITEMTOPOS = { &NamespaceItem_3331_AT_ELEVATORBUTTON, AT_PLACEITEMTOPOS, "AT_PLACEITEMTOPOS" };
ZEnumEntry cProperties::NamespaceItem_3331_AT_HMUSEWEAPONSTORAGE = { &NamespaceItem_3331_AT_PLACEITEMTOPOS, AT_HMUSEWEAPONSTORAGE, "AT_HMUSEWEAPONSTORAGE" };
ZEnumEntry cProperties::NamespaceItem_3331_AT_BREAKUTILBOX = { &NamespaceItem_3331_AT_HMUSEWEAPONSTORAGE, AT_BREAKUTILBOX, "AT_BREAKUTILBOX" };
ZEnumEntry cProperties::NamespaceItem_3331_AT_USELIGHTSWITCH = { &NamespaceItem_3331_AT_BREAKUTILBOX, AT_USELIGHTSWITCH, "AT_USELIGHTSWITCH" };
ZEnumEntry cProperties::NamespaceItem_3331_AT_USEFIREALARM = { &NamespaceItem_3331_AT_USELIGHTSWITCH, AT_USEFIREALARM, "AT_USEFIREALARM" };
ZEnumEntry cProperties::NamespaceItem_3331_AT_SURRENDWEAPON = { &NamespaceItem_3331_AT_USEFIREALARM, AT_SURRENDWEAPON, "AT_SURRENDWEAPON" };
ZEnumEntry cProperties::NamespaceItem_3331_AT_STEALTAPE = { &NamespaceItem_3331_AT_SURRENDWEAPON, AT_STEALTAPE, "AT_STEALTAPE" };
ZEnumEntry cProperties::NamespaceItem_3331_AT_LAST = { &NamespaceItem_3331_AT_STEALTAPE, AT_LAST, "AT_LAST" };
ZEnumInfo cProperties::NamespaceItem_3331 = { &NamespaceItem_3331_AT_LAST, "EActionType", 4 };

ZPropertyInfo ZMsgForward::Info = { &cProperties::NamespaceItem_3333.m_Node, &ZEventBase::Info, 0 };
ZDataProperty<ZGEOMREF> cProperties::NamespaceItem_3333 = { { &NamespaceItem_3334.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__5, static_cast<REF ZSerializableBase::*>(&ZMsgForward::m_rReceiver) };
ZDataProperty<ZMsg> cProperties::NamespaceItem_3334 = { { 0, 0, FILTER_LevelFile }, &VirtualTable_DP__15, static_cast<ZMSG ZSerializableBase::*>(&ZMsgForward::m_msgFilter) };

ZPropertyInfo ZActionController::Info = { 0, &ZEventBase::Info, 0 };

ZPropertyInfo ZAction::Info = { &cProperties::NamespaceItem_3339.m_Node, &ZEventBase::Info, 0 };
ZVirtualProperty<ZRTString> cProperties::NamespaceItem_3339 = {
    { &NamespaceItem_3340.m_Node, 0, FILTER_LevelFile }, &VirtualTable_VP__16,
    static_cast<void (ZSerializableBase::*)(ZRTString &)>(static_cast<void (ZAction::*)(ZRTString &)>(&ZAction::GetActionName)),
    static_cast<void (ZSerializableBase::*)(const ZRTString &)>(&ZAction::SetActionName)
};
ZVirtualProperty<bool> cProperties::NamespaceItem_3340 = {
    { &NamespaceItem_3341.m_Node, 0, FILTER_LevelFile }, &VirtualTable_VP__1,
    static_cast<void (ZSerializableBase::*)(bool &)>(&ZAction::GetVisible),
    static_cast<void (ZSerializableBase::*)(const bool &)>(&ZAction::SetVisible)
};
ZEnumProperty cProperties::NamespaceItem_3341 = { { &NamespaceItem_3342.m_Node, 0, FILTER_LevelFile | FILTER_SavedGame }, &VirtualTable_EP, reinterpret_cast<EnumValue ZSerializableBase::*>(&ZAction::m_eType), &NamespaceItem_3331 };
ZDataProperty<ZMsg> cProperties::NamespaceItem_3342 = { { &NamespaceItem_3343.m_Node, 0, FILTER_LevelFile | FILTER_SavedGame }, &VirtualTable_DP__15, static_cast<ZMSG ZSerializableBase::*>(&ZAction::m_msgMessage) };
ZDataProperty<ZGEOMREF> cProperties::NamespaceItem_3343 = { { &NamespaceItem_3344.m_Node, 0, FILTER_LevelFile | FILTER_SavedGame }, &VirtualTable_DP__5, static_cast<REF ZSerializableBase::*>(&ZAction::m_rReceiver) };
ZDataProperty<int> cProperties::NamespaceItem_3344 = { { &NamespaceItem_3345.m_Node, 0, FILTER_LevelFile | FILTER_SavedGame }, &VirtualTable_DP__7, static_cast<int ZSerializableBase::*>(&ZAction::m_lPriority) };
ZDataProperty<int> cProperties::NamespaceItem_3345 = { { &NamespaceItem_3346.m_Node, 0, FILTER_LevelFile | FILTER_SavedGame }, &VirtualTable_DP__7, static_cast<int ZSerializableBase::*>(&ZAction::m_lRange) };
ZDataProperty<bool> cProperties::NamespaceItem_3346 = { { &NamespaceItem_3347.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__1, static_cast<bool ZSerializableBase::*>(&ZAction::m_bHitmanReceiver) };
ZDataProperty<unsigned int> cProperties::NamespaceItem_3347 = { { &NamespaceItem_3348.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__6, static_cast<unsigned int ZSerializableBase::*>(&ZAction::m_lActionControl) };
ZDataProperty<ZMsg> cProperties::NamespaceItem_3348 = { { &NamespaceItem_3349.m_Node, 0, FILTER_LevelFile | FILTER_SavedGame }, &VirtualTable_DP__15, static_cast<ZMSG ZSerializableBase::*>(&ZAction::m_msgActionHide) };
ZDataProperty<ZMsg> cProperties::NamespaceItem_3349 = { { &NamespaceItem_3350.m_Node, 0, FILTER_LevelFile | FILTER_SavedGame }, &VirtualTable_DP__15, static_cast<ZMSG ZSerializableBase::*>(&ZAction::m_msgActionShow) };
ZDataProperty<ZRTString> cProperties::NamespaceItem_3350 = { { &NamespaceItem_3351.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__16, static_cast<ZRTString ZSerializableBase::*>(&ZAction::m_szOriginalString) };
ZDataProperty<ZRTString> cProperties::NamespaceItem_3351 = { { &NamespaceItem_3352.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__16, static_cast<ZRTString ZSerializableBase::*>(&ZAction::m_szActionName) };
ZDataProperty<ZGEOMREF> cProperties::NamespaceItem_3352 = { { 0, 0, FILTER_LevelFile | FILTER_SavedGame }, &VirtualTable_DP__5, static_cast<REF ZSerializableBase::*>(&ZAction::UserData) };

ZPropertyInfo SMonSeerInfo::Info = { &cProperties::NamespaceItem_3355.m_Node, 0, 0 };
ZDataProperty<char> cProperties::NamespaceItem_3355 = { { 0, 0, FILTER_SavedGame }, &VirtualTable_DP__189, static_cast<char ZSerializableBase::*>(&SMonSeerInfo::flags) };

ZPropertyInfo ZSecurityMonitor::Info = { &cProperties::NamespaceItem_3357.m_Node, &ZEventBase::Info, 0 };
ZDataProperty<REFTAB> cProperties::NamespaceItem_3357 = { { &NamespaceItem_3358.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__3, static_cast<REFTAB ZSerializableBase::*>(&ZSecurityMonitor::m_rtObservers) };
ZDataProperty<REFTAB> cProperties::NamespaceItem_3358 = { { &NamespaceItem_3359.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__3, static_cast<REFTAB ZSerializableBase::*>(&ZSecurityMonitor::m_rtCameras) };
ZDataProperty<bool> cProperties::NamespaceItem_3359 = { { &NamespaceItem_3360.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__1, static_cast<bool ZSerializableBase::*>(&ZSecurityMonitor::m_bActive) };
ZDataProperty<bool> cProperties::NamespaceItem_3360 = { { &NamespaceItem_3361.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__1, static_cast<bool ZSerializableBase::*>(&ZSecurityMonitor::m_bHitmanVisible) };
ZDataProperty<SMonSeerInfo[32]> cProperties::NamespaceItem_3361 = { { 0, 0, FILTER_SavedGame }, &VirtualTable_DP__190, static_cast<SMonSeerInfo (ZSerializableBase::*)[32]>(&ZSecurityMonitor::m_ObserverInfos) };
ZEnumEntry cProperties::NamespaceItem_3362_UPGRADE_TIER1 = { 0, UPGRADE_TIER1, "UPGRADE_TIER1" };
ZEnumEntry cProperties::NamespaceItem_3362_UPGRADE_TIER2 = { &NamespaceItem_3362_UPGRADE_TIER1, UPGRADE_TIER2, "UPGRADE_TIER2" };
ZEnumEntry cProperties::NamespaceItem_3362_UPGRADE_TIER3 = { &NamespaceItem_3362_UPGRADE_TIER2, UPGRADE_TIER3, "UPGRADE_TIER3" };
ZEnumEntry cProperties::NamespaceItem_3362_UPGRADE_TIER4 = { &NamespaceItem_3362_UPGRADE_TIER3, UPGRADE_TIER4, "UPGRADE_TIER4" };
ZEnumEntry cProperties::NamespaceItem_3362_UPGRADE_TIER5 = { &NamespaceItem_3362_UPGRADE_TIER4, UPGRADE_TIER5, "UPGRADE_TIER5" };
ZEnumInfo cProperties::NamespaceItem_3362 = { &NamespaceItem_3362_UPGRADE_TIER5, "EUpgradeTier", 4 };

ZPropertyInfo ZSoundReposition::Info = { &cProperties::NamespaceItem_3376.m_Node, &ZEventBase::Info, 0 };
ZDataProperty<float> cProperties::NamespaceItem_3376 = { { &NamespaceItem_3377.m_Node, 0, FILTER_LevelFile | FILTER_SavedGame }, &VirtualTable_DP__11, static_cast<float ZSerializableBase::*>(&ZSoundReposition::m_Stay_Min) };
ZDataProperty<float> cProperties::NamespaceItem_3377 = { { &NamespaceItem_3378.m_Node, 0, FILTER_LevelFile | FILTER_SavedGame }, &VirtualTable_DP__11, static_cast<float ZSerializableBase::*>(&ZSoundReposition::m_Stay_Max) };
ZDataProperty<REFTAB32> cProperties::NamespaceItem_3378 = { { 0, 0, FILTER_LevelFile | FILTER_SavedGame }, &VirtualTable_DP__4, static_cast<REFTAB32 ZSerializableBase::*>(&ZSoundReposition::m_lPlaces) };

ZPropertyInfo ZLightOverlay::Info = { &cProperties::NamespaceItem_3385.m_Node, &ZSTDOBJ::Info, 0 };
ZDataProperty<float> cProperties::NamespaceItem_3385 = { { &NamespaceItem_3386.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__11, static_cast<float ZSerializableBase::*>(&ZLightOverlay::m_fFallOff) };
ZDataProperty<float> cProperties::NamespaceItem_3386 = { { &NamespaceItem_3387.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__11, static_cast<float ZSerializableBase::*>(&ZLightOverlay::m_fFlare0Depth) };
ZDataProperty<float> cProperties::NamespaceItem_3387 = { { &NamespaceItem_3388.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__11, static_cast<float ZSerializableBase::*>(&ZLightOverlay::m_fFlare0Size) };
ZDataProperty<float> cProperties::NamespaceItem_3388 = { { &NamespaceItem_3389.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__11, static_cast<float ZSerializableBase::*>(&ZLightOverlay::m_fFlare1Depth) };
ZDataProperty<float> cProperties::NamespaceItem_3389 = { { &NamespaceItem_3390.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__11, static_cast<float ZSerializableBase::*>(&ZLightOverlay::m_fFlare1Size) };
ZDataProperty<float> cProperties::NamespaceItem_3390 = { { &NamespaceItem_3391.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__11, static_cast<float ZSerializableBase::*>(&ZLightOverlay::m_fFlare2Depth) };
ZDataProperty<float> cProperties::NamespaceItem_3391 = { { &NamespaceItem_3392.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__11, static_cast<float ZSerializableBase::*>(&ZLightOverlay::m_fFlare2Size) };
ZDataProperty<float> cProperties::NamespaceItem_3392 = { { &NamespaceItem_3393.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__11, static_cast<float ZSerializableBase::*>(&ZLightOverlay::m_fFlare3Depth) };
ZDataProperty<float> cProperties::NamespaceItem_3393 = { { &NamespaceItem_3394.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__11, static_cast<float ZSerializableBase::*>(&ZLightOverlay::m_fFlare3Size) };
ZDataProperty<float> cProperties::NamespaceItem_3394 = { { &NamespaceItem_3395.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__11, static_cast<float ZSerializableBase::*>(&ZLightOverlay::m_fFlare4Depth) };
ZDataProperty<float> cProperties::NamespaceItem_3395 = { { &NamespaceItem_3396.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__11, static_cast<float ZSerializableBase::*>(&ZLightOverlay::m_fFlare4Size) };
ZDataProperty<float> cProperties::NamespaceItem_3396 = { { &NamespaceItem_3397.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__11, static_cast<float ZSerializableBase::*>(&ZLightOverlay::m_fFlare5Depth) };
ZDataProperty<float> cProperties::NamespaceItem_3397 = { { &NamespaceItem_3398.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__11, static_cast<float ZSerializableBase::*>(&ZLightOverlay::m_fFlare5Size) };
ZDataProperty<float> cProperties::NamespaceItem_3398 = { { &NamespaceItem_3399.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__11, static_cast<float ZSerializableBase::*>(&ZLightOverlay::m_fHotSpot) };
ZDataProperty<float> cProperties::NamespaceItem_3399 = { { &NamespaceItem_3400.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__11, static_cast<float ZSerializableBase::*>(&ZLightOverlay::m_fRadius) };
ZDataProperty<int> cProperties::NamespaceItem_3400 = { { &NamespaceItem_3401.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__14, static_cast<int ZSerializableBase::*>(&ZLightOverlay::m_lNrCheckLines) };
ZDataProperty<int[21]> cProperties::NamespaceItem_3401 = { { &NamespaceItem_3402.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__191, static_cast<int (ZSerializableBase::*)[21]>(&ZLightOverlay::m_pFlareInstances) };
ZDataProperty<ZFILENAME> cProperties::NamespaceItem_3402 = { { &NamespaceItem_3403.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__33, static_cast<ZRTString ZSerializableBase::*>(&ZLightOverlay::m_FeedBack) };
ZDataProperty<ZFILENAME> cProperties::NamespaceItem_3403 = { { &NamespaceItem_3404.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__33, static_cast<ZRTString ZSerializableBase::*>(&ZLightOverlay::m_Flare0) };
ZDataProperty<ZFILENAME> cProperties::NamespaceItem_3404 = { { &NamespaceItem_3405.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__33, static_cast<ZRTString ZSerializableBase::*>(&ZLightOverlay::m_Flare1) };
ZDataProperty<ZFILENAME> cProperties::NamespaceItem_3405 = { { &NamespaceItem_3406.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__33, static_cast<ZRTString ZSerializableBase::*>(&ZLightOverlay::m_Flare2) };
ZDataProperty<ZFILENAME> cProperties::NamespaceItem_3406 = { { &NamespaceItem_3407.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__33, static_cast<ZRTString ZSerializableBase::*>(&ZLightOverlay::m_Flare3) };
ZDataProperty<ZFILENAME> cProperties::NamespaceItem_3407 = { { &NamespaceItem_3408.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__33, static_cast<ZRTString ZSerializableBase::*>(&ZLightOverlay::m_Flare4) };
ZDataProperty<ZFILENAME> cProperties::NamespaceItem_3408 = { { 0, 0, FILTER_LevelFile }, &VirtualTable_DP__33, static_cast<ZRTString ZSerializableBase::*>(&ZLightOverlay::m_Flare5) };

ZPropertyInfo ZLINEOBJ::Info = { &cProperties::NamespaceItem_3410.m_Node, &ZExtCharObj::Info, 0 };
ZDataProperty<int> cProperties::NamespaceItem_3410 = { { 0, 0, FILTER_LevelFile }, &VirtualTable_DP__7, static_cast<int ZSerializableBase::*>(&ZLINEOBJ::m_iWidth) };

ZPropertyInfo ZBaseCamera::Info = { &cProperties::NamespaceItem_3417.m_Node, &ZEventBase::Info, 0 };
ZDataProperty<bool> cProperties::NamespaceItem_3417 = { { &NamespaceItem_3418.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__1, static_cast<bool ZSerializableBase::*>(&ZBaseCamera::m_bActivated) };
ZDataProperty<bool> cProperties::NamespaceItem_3418 = { { &NamespaceItem_3419.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__1, static_cast<bool ZSerializableBase::*>(&ZBaseCamera::m_bEnabled) };
ZDataProperty<bool> cProperties::NamespaceItem_3419 = { { &NamespaceItem_3420.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__1, static_cast<bool ZSerializableBase::*>(&ZBaseCamera::m_bAlignment) };
ZDataProperty<bool> cProperties::NamespaceItem_3420 = { { &NamespaceItem_3421.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__1, static_cast<bool ZSerializableBase::*>(&ZBaseCamera::m_KeyConOn) };
ZDataProperty<float> cProperties::NamespaceItem_3421 = { { &NamespaceItem_3422.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__11, static_cast<float ZSerializableBase::*>(&ZBaseCamera::m_fCameraRotSpeed) };
ZDataProperty<float> cProperties::NamespaceItem_3422 = { { &NamespaceItem_3423.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__11, static_cast<float ZSerializableBase::*>(&ZBaseCamera::m_fCameraMoveSpeed) };
ZDataProperty<ZGEOMREF> cProperties::NamespaceItem_3423 = { { 0, 0, FILTER_SavedGame }, &VirtualTable_DP__5, static_cast<REF ZSerializableBase::*>(&ZBaseCamera::m_rFollowGeom) };

ZPropertyInfo ZOpenMenu::Info = { &cProperties::NamespaceItem_3425.m_Node, &ZEventBase::Info, 0 };
ZVirtualProperty<ZRTString> cProperties::NamespaceItem_3425 = {
    { &NamespaceItem_3426.m_Node, 0, FILTER_LevelFile }, &VirtualTable_VP__16,
    static_cast<void (ZSerializableBase::*)(ZRTString &)>(&ZOpenMenu::GetMenuName),
    static_cast<void (ZSerializableBase::*)(const ZRTString &)>(&ZOpenMenu::SetMenuName)
};
ZDataProperty<bool> cProperties::NamespaceItem_3426 = { { &NamespaceItem_3427.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__1, static_cast<bool ZSerializableBase::*>(&ZOpenMenu::m_bAddZWindowsToView) };
ZDataProperty<ZSDOwner> cProperties::NamespaceItem_3427 = { { &NamespaceItem_3428.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__19, static_cast<ZSDOwner ZSerializableBase::*>(&ZOpenMenu::m_SoundDef) };
ZDataProperty<ZMsg> cProperties::NamespaceItem_3428 = { { 0, 0, FILTER_LevelFile }, &VirtualTable_DP__15, static_cast<ZMSG ZSerializableBase::*>(&ZOpenMenu::m_msgOpenMessage) };

ZPropertyInfo ZLNKOBJ::Info = { &cProperties::NamespaceItem_3454.m_Node, &ZSTDOBJ::Info, 0 };
ZDataProperty<int> cProperties::NamespaceItem_3454 = { { &NamespaceItem_3455.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__7, static_cast<int ZSerializableBase::*>(&ZLNKOBJ::m_pMotions2BoneCount) };
ZDataProperty<ZMESHVARIANT> cProperties::NamespaceItem_3455 = { { &NamespaceItem_3457.m_Node, 0, FILTER_LevelFile | FILTER_SavedGame }, &VirtualTable_DP__194, static_cast<uint32 ZSerializableBase::*>(&ZLNKOBJ::m_lVariantId) };
ZDataProperty<ZAUDIOREF> cProperties::NamespaceItem_3457 = { { &NamespaceItem_3458.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__22, static_cast<uint32 ZSerializableBase::*>(&ZLNKOBJ::m_SoundMappingMaterial) };
ZDataProperty<unsigned char> cProperties::NamespaceItem_3458 = { { &NamespaceItem_3459.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__195, static_cast<unsigned char ZSerializableBase::*>(&ZLNKOBJ::m_iVisionID) };
ZDataProperty<ZANIM> cProperties::NamespaceItem_3459 = { { &NamespaceItem_3460.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__196, static_cast<ZRTString ZSerializableBase::*>(&ZLNKOBJ::animCollectionName) };
ZDataProperty<bool> cProperties::NamespaceItem_3460 = { { &NamespaceItem_3461.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__1, static_cast<bool ZSerializableBase::*>(&ZLNKOBJ::m_bCutSequence) };
ZDataProperty<bool> cProperties::NamespaceItem_3461 = { { &NamespaceItem_3462.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__1, static_cast<bool ZSerializableBase::*>(&ZLNKOBJ::m_bHideInThisView) };
ZDataProperty<ZLNKOBJ *> cProperties::NamespaceItem_3462 = { { &NamespaceItem_3463.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__20, static_cast<ZLNKOBJ *ZSerializableBase::*>(&ZLNKOBJ::m_pAttachedTo) };
ZVirtualProperty<ZANIM> cProperties::NamespaceItem_3463 = {
    { 0, 0, FILTER_LevelFile }, &VirtualTable_VP__196,
    static_cast<void (ZSerializableBase::*)(ZRTString &)>(&ZLNKOBJ::GetAnimCollectionProperty),
    static_cast<void (ZSerializableBase::*)(const ZRTString &)>(&ZLNKOBJ::SetAnimCollectionProperty)
};

ZPropertyInfo ZSpeedTestLnkObj::Info = { 0, &ZLNKOBJ::Info, 0 };

ZPropertyInfo ZCastLnkObj::Info = { 0, &ZLNKOBJ::Info, 0 };

ZPropertyInfo ZHM3LevelControlM13::Info = { &cProperties::NamespaceItem_3472.m_Node, &ZHM3LevelControl::Info, 0 };
ZDataProperty<REFTAB32> cProperties::NamespaceItem_3472 = { { &NamespaceItem_3473.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__4, static_cast<REFTAB32 ZSerializableBase::*>(&ZHM3LevelControlM13::m_BeginningItems) };
ZDataProperty<REFTAB32> cProperties::NamespaceItem_3473 = { { &NamespaceItem_3474.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__4, static_cast<REFTAB32 ZSerializableBase::*>(&ZHM3LevelControlM13::m_rtClothlist) };
ZDataProperty<ZSDOwner> cProperties::NamespaceItem_3474 = { { &NamespaceItem_3475.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__19, static_cast<ZSDOwner ZSerializableBase::*>(&ZHM3LevelControlM13::m_Music) };
ZDataProperty<ZGEOMREF> cProperties::NamespaceItem_3475 = { { &NamespaceItem_3476.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__5, static_cast<REF ZSerializableBase::*>(&ZHM3LevelControlM13::m_rSecurityDevice) };
ZDataProperty<REFTAB32> cProperties::NamespaceItem_3476 = { { &NamespaceItem_3477.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__4, static_cast<REFTAB32 ZSerializableBase::*>(&ZHM3LevelControlM13::m_rtSuitcaseBoxes) };
ZDataProperty<ZGEOMREF> cProperties::NamespaceItem_3477 = { { &NamespaceItem_3478.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__5, static_cast<REF ZSerializableBase::*>(&ZHM3LevelControlM13::m_rWaterSplashParticleSystem) };
ZDataProperty<ZGEOMREF> cProperties::NamespaceItem_3478 = { { &NamespaceItem_3479.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__5, static_cast<REF ZSerializableBase::*>(&ZHM3LevelControlM13::m_rTable) };
ZDataProperty<ZGEOMREF> cProperties::NamespaceItem_3479 = { { &NamespaceItem_3480.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__5, static_cast<REF ZSerializableBase::*>(&ZHM3LevelControlM13::m_rTrapDoor) };
ZDataProperty<bool> cProperties::NamespaceItem_3480 = { { &NamespaceItem_3481.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__1, static_cast<bool ZSerializableBase::*>(&ZHM3LevelControlM13::m_bFirstFrame) };
ZDataProperty<bool> cProperties::NamespaceItem_3481 = { { &NamespaceItem_3482.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__1, static_cast<bool ZSerializableBase::*>(&ZHM3LevelControlM13::m_bHitmanRevived) };
ZDataProperty<bool> cProperties::NamespaceItem_3482 = { { &NamespaceItem_3483.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__1, static_cast<bool ZSerializableBase::*>(&ZHM3LevelControlM13::m_bHitmanLeftTable) };
ZDataProperty<float> cProperties::NamespaceItem_3483 = { { &NamespaceItem_3484.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__11, static_cast<float ZSerializableBase::*>(&ZHM3LevelControlM13::m_fLeftTableTime) };
ZDataProperty<float> cProperties::NamespaceItem_3484 = { { &NamespaceItem_3485.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__11, static_cast<float ZSerializableBase::*>(&ZHM3LevelControlM13::m_fLastHeartBeat) };
ZDataProperty<ZAUDIOREF> cProperties::NamespaceItem_3485 = { { &NamespaceItem_3486.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__22, static_cast<uint32 ZSerializableBase::*>(&ZHM3LevelControlM13::m_sndHeartBeat) };
ZDataProperty<float> cProperties::NamespaceItem_3486 = { { &NamespaceItem_3487.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__11, static_cast<float ZSerializableBase::*>(&ZHM3LevelControlM13::m_fHeartBeatBoost) };
ZDataProperty<float[3]> cProperties::NamespaceItem_3487 = { { &NamespaceItem_3488.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__12, static_cast<float (ZSerializableBase::*)[3]>(&ZHM3LevelControlM13::m_vOldDir) };
ZDataProperty<ZGEOMREF> cProperties::NamespaceItem_3488 = { { &NamespaceItem_3489.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__5, static_cast<REF ZSerializableBase::*>(&ZHM3LevelControlM13::m_rWheelChairGuy) };
ZDataProperty<ZGEOMREF> cProperties::NamespaceItem_3489 = { { &NamespaceItem_3490.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__5, static_cast<REF ZSerializableBase::*>(&ZHM3LevelControlM13::m_rJournalist) };
ZDataProperty<ZGEOMREF> cProperties::NamespaceItem_3490 = { { &NamespaceItem_3491.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__5, static_cast<REF ZSerializableBase::*>(&ZHM3LevelControlM13::m_rLimoDriver) };
ZDataProperty<ZGEOMREF> cProperties::NamespaceItem_3491 = { { &NamespaceItem_3492.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__5, static_cast<REF ZSerializableBase::*>(&ZHM3LevelControlM13::m_rPriest) };
ZDataProperty<ZGEOMREF> cProperties::NamespaceItem_3492 = { { &NamespaceItem_3493.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__5, static_cast<REF ZSerializableBase::*>(&ZHM3LevelControlM13::m_rEndCut) };
ZDataProperty<ZGEOMREF> cProperties::NamespaceItem_3493 = { { &NamespaceItem_3494.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__5, static_cast<REF ZSerializableBase::*>(&ZHM3LevelControlM13::m_rOutroMovie) };
ZDataProperty<bool> cProperties::NamespaceItem_3494 = { { &NamespaceItem_3495.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__1, static_cast<bool ZSerializableBase::*>(&ZHM3LevelControlM13::m_bTriggerHumanShield) };
ZDataProperty<int> cProperties::NamespaceItem_3495 = { { &NamespaceItem_3496.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__14, static_cast<int ZSerializableBase::*>(&ZHM3LevelControlM13::m_iDeathToll) };
ZDataProperty<float> cProperties::NamespaceItem_3496 = { { &NamespaceItem_3497.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__11, static_cast<float ZSerializableBase::*>(&ZHM3LevelControlM13::m_fLevelCompleteTime) };
ZDataProperty<bool> cProperties::NamespaceItem_3497 = { { 0, 0, FILTER_SavedGame }, &VirtualTable_DP__1, static_cast<bool ZSerializableBase::*>(&ZHM3LevelControlM13::m_bTableMoving) };

ZPropertyInfo SAccessoryGeom::Info = { &cProperties::NamespaceItem_3505.m_Node, 0, 0 };
ZDataProperty<ZGEOMREF> cProperties::NamespaceItem_3505 = { { &NamespaceItem_3506.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__5, static_cast<REF ZSerializableBase::*>(&SAccessoryGeom::rGeom) };
ZDataProperty<unsigned int> cProperties::NamespaceItem_3506 = { { 0, 0, FILTER_SavedGame }, &VirtualTable_DP__6, static_cast<unsigned int ZSerializableBase::*>(&SAccessoryGeom::iBoneId) };

ZPropertyInfo ZHM3ClothBundle::Info = { &cProperties::NamespaceItem_3508.m_Node, &ZSTDOBJ::Info, 0 };
ZDataProperty<ZGEOMREF> cProperties::NamespaceItem_3508 = { { &NamespaceItem_3509.m_Node, 0, FILTER_LevelFile | FILTER_SavedGame }, &VirtualTable_DP__5, static_cast<REF ZSerializableBase::*>(&ZHM3ClothBundle::m_rHitmanAs) };
ZDataProperty<bool> cProperties::NamespaceItem_3509 = { { &NamespaceItem_3510.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__1, static_cast<bool ZSerializableBase::*>(&ZHM3ClothBundle::m_bBloody) };
ZDataProperty<ZGEOMREF> cProperties::NamespaceItem_3510 = { { &NamespaceItem_3511.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__5, static_cast<REF ZSerializableBase::*>(&ZHM3ClothBundle::m_rOriginalParent) };
ZDataProperty<ZGEOMREF> cProperties::NamespaceItem_3511 = { { &NamespaceItem_3512.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__5, static_cast<REF ZSerializableBase::*>(&ZHM3ClothBundle::m_rContainingElevator) };
ZDataProperty<ZGEOMREF> cProperties::NamespaceItem_3512 = { { &NamespaceItem_3513.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__5, static_cast<REF ZSerializableBase::*>(&ZHM3ClothBundle::m_rAction) };
ZDataProperty<SAccessoryGeom[3]> cProperties::NamespaceItem_3513 = { { &NamespaceItem_3514.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__177, static_cast<SAccessoryGeom (ZSerializableBase::*)[3]>(&ZHM3ClothBundle::m_aAccessoryGeoms) };
ZDataProperty<char> cProperties::NamespaceItem_3514 = { { 0, 0, FILTER_SavedGame }, &VirtualTable_DP__74, static_cast<char ZSerializableBase::*>(&ZHM3ClothBundle::m_iNumAccessoryGeoms) };

ZPropertyInfo ZSoundNotify::Info = { &cProperties::NamespaceItem_3517.m_Node, &ZEventBase::Info, 0 };
ZDataProperty<ZGEOMREF> cProperties::NamespaceItem_3517 = { { &NamespaceItem_3518.m_Node, 0, FILTER_LevelFile | FILTER_SavedGame }, &VirtualTable_DP__5, static_cast<REF ZSerializableBase::*>(&ZSoundNotify::m_rTargetObj) };
ZDataProperty<ZMsg> cProperties::NamespaceItem_3518 = { { &NamespaceItem_3519.m_Node, 0, FILTER_LevelFile | FILTER_SavedGame }, &VirtualTable_DP__15, static_cast<ZMSG ZSerializableBase::*>(&ZSoundNotify::m_msgNotify) };
ZDataProperty<float> cProperties::NamespaceItem_3519 = { { 0, 0, FILTER_LevelFile | FILTER_SavedGame }, &VirtualTable_DP__11, static_cast<float ZSerializableBase::*>(&ZSoundNotify::m_fDuration) };
ZEnumEntry cProperties::NamespaceItem_3525_BOUNDING_Static = { 0, BOUNDING_Static, "BOUNDING_Static" };
ZEnumEntry cProperties::NamespaceItem_3525_BOUNDING_Dynamic = { &NamespaceItem_3525_BOUNDING_Static, BOUNDING_Dynamic, "BOUNDING_Dynamic" };
ZEnumEntry cProperties::NamespaceItem_3525_BOUNDING_DynamicAutoAssign = { &NamespaceItem_3525_BOUNDING_Dynamic, BOUNDING_DynamicAutoAssign, "BOUNDING_DynamicAutoAssign" };
ZEnumInfo cProperties::NamespaceItem_3525 = { &NamespaceItem_3525_BOUNDING_DynamicAutoAssign, "EBoundingBox", 4 };

ZPropertyInfo ZGEOM::Info = { &cProperties::NamespaceItem_3529.m_Node, &RTP::cBase::Info, 0 };
ZVirtualEnumProperty<EBoundingBox> cProperties::NamespaceItem_3529 = {
    { &NamespaceItem_3530.m_Node, 0, FILTER_LevelFile }, &VirtualTable_VP__197,
    static_cast<void (ZSerializableBase::*)(EBoundingBox &)>(&ZGEOM::GetBoundingBox),
    static_cast<void (ZSerializableBase::*)(const EBoundingBox &)>(&ZGEOM::SetBoundingBox),
    &NamespaceItem_3525
};
ZVirtualProperty<float[9]> cProperties::NamespaceItem_3530 = {
    { &NamespaceItem_3531.m_Node, 0, FILTER_LevelFile | FILTER_SimpleRepack }, &VirtualTable_VP__30,
    static_cast<void (ZSerializableBase::*)(float (&)[9])>(&ZGEOM::GetMatrix),
    static_cast<void (ZSerializableBase::*)(const float (&)[9])>(&ZGEOM::SetMatrix)
};
ZVirtualProperty<float[3]> cProperties::NamespaceItem_3531 = {
    { &NamespaceItem_3532.m_Node, 0, FILTER_LevelFile | FILTER_SimpleRepack }, &VirtualTable_VP__12,
    static_cast<void (ZSerializableBase::*)(float (&)[3])>(&ZGEOM::GetPosition),
    static_cast<void (ZSerializableBase::*)(const float (&)[3])>(&ZGEOM::SetPosition)
};
ZVirtualProperty<bool> cProperties::NamespaceItem_3532 = {
    { &NamespaceItem_3533.m_Node, 0, FILTER_LevelFile }, &VirtualTable_VP__1,
    static_cast<void (ZSerializableBase::*)(bool &)>(&ZGEOM::GetInactive),
    static_cast<void (ZSerializableBase::*)(const bool &)>(&ZGEOM::SetInactive)
};
ZVirtualProperty<unsigned int> cProperties::NamespaceItem_3533 = {
    { 0, 0, FILTER_LevelFile }, &VirtualTable_VP__6,
    static_cast<void (ZSerializableBase::*)(unsigned int &)>(&ZGEOM::GetPrim),
    static_cast<void (ZSerializableBase::*)(const unsigned int &)>(&ZGEOM::SetPrim)
};

ZPropertyInfo ZBloodSpray::Info = { 0, &ZSTDOBJ::Info, 0 };

ZPropertyInfo ZMotionBlur::Info = { 0, &ZSTDOBJ::Info, 0 };

ZPropertyInfo ZActionToggle::Info = { &cProperties::NamespaceItem_3545.m_Node, &ZEventBase::Info, 0 };
ZDataProperty<ZRTString> cProperties::NamespaceItem_3545 = { { &NamespaceItem_3546.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__16, static_cast<ZRTString ZSerializableBase::*>(&ZActionToggle::m_sActionName1) };
ZDataProperty<ZRTString> cProperties::NamespaceItem_3546 = { { &NamespaceItem_3547.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__16, static_cast<ZRTString ZSerializableBase::*>(&ZActionToggle::m_sActionName2) };
ZDataProperty<ZMsg> cProperties::NamespaceItem_3547 = { { &NamespaceItem_3548.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__15, static_cast<ZMSG ZSerializableBase::*>(&ZActionToggle::m_msg1) };
ZDataProperty<ZMsg> cProperties::NamespaceItem_3548 = { { &NamespaceItem_3549.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__15, static_cast<ZMSG ZSerializableBase::*>(&ZActionToggle::m_msg2) };
ZDataProperty<float> cProperties::NamespaceItem_3549 = { { &NamespaceItem_3550.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__11, static_cast<float ZSerializableBase::*>(&ZActionToggle::m_fDelay) };
ZDataProperty<ZAction *> cProperties::NamespaceItem_3550 = { { &NamespaceItem_3551.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__40, static_cast<ZAction *ZSerializableBase::*>(&ZActionToggle::m_pAction) };
ZDataProperty<bool> cProperties::NamespaceItem_3551 = { { &NamespaceItem_3552.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__1, static_cast<bool ZSerializableBase::*>(&ZActionToggle::m_bAction1Active) };
ZDataProperty<float> cProperties::NamespaceItem_3552 = { { &NamespaceItem_3553.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__11, static_cast<float ZSerializableBase::*>(&ZActionToggle::m_fToggleTime) };
ZDataProperty<ZGEOMREF> cProperties::NamespaceItem_3553 = { { 0, 0, FILTER_LevelFile }, &VirtualTable_DP__5, static_cast<REF ZSerializableBase::*>(&ZActionToggle::m_rReceiver) };

ZPropertyInfo CFireworkGroupController::Info = { &cProperties::NamespaceItem_3555.m_Node, &ZEventBase::Info, 0 };
ZDataProperty<float> cProperties::NamespaceItem_3555 = { { &NamespaceItem_3556.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__11, static_cast<float ZSerializableBase::*>(&CFireworkGroupController::m_fActivationPeriod) };
ZDataProperty<bool> cProperties::NamespaceItem_3556 = { { &NamespaceItem_3557.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__1, static_cast<bool ZSerializableBase::*>(&CFireworkGroupController::m_bRunAtStartup) };
ZDataProperty<bool> cProperties::NamespaceItem_3557 = { { &NamespaceItem_3558.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__1, static_cast<bool ZSerializableBase::*>(&CFireworkGroupController::m_bFirstRun) };
ZDataProperty<float> cProperties::NamespaceItem_3558 = { { 0, 0, FILTER_SavedGame }, &VirtualTable_DP__11, static_cast<float ZSerializableBase::*>(&CFireworkGroupController::m_fLastActivationTime) };

ZPropertyInfo CFireworkBox::Info = { &cProperties::NamespaceItem_3560.m_Node, &ZEventBase::Info, 0 };
ZDataProperty<ZGEOMREF> cProperties::NamespaceItem_3560 = { { &NamespaceItem_3561.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__5, static_cast<REF ZSerializableBase::*>(&CFireworkBox::m_rVisibilityBox) };
ZDataProperty<ZGEOMREF> cProperties::NamespaceItem_3561 = { { &NamespaceItem_3562.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__5, static_cast<REF ZSerializableBase::*>(&CFireworkBox::m_rFireWorkEffectGroup) };
ZDataProperty<float> cProperties::NamespaceItem_3562 = { { &NamespaceItem_3563.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__11, static_cast<float ZSerializableBase::*>(&CFireworkBox::m_fActivationPeriod) };
ZDataProperty<int> cProperties::NamespaceItem_3563 = { { &NamespaceItem_3564.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__14, static_cast<int ZSerializableBase::*>(&CFireworkBox::m_nNumbeOfShots) };
ZDataProperty<float> cProperties::NamespaceItem_3564 = { { &NamespaceItem_3565.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__11, static_cast<float ZSerializableBase::*>(&CFireworkBox::m_fConeAngle) };
ZDataProperty<float> cProperties::NamespaceItem_3565 = { { &NamespaceItem_3566.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__11, static_cast<float ZSerializableBase::*>(&CFireworkBox::m_fRandomHeight) };
ZDataProperty<bool> cProperties::NamespaceItem_3566 = { { &NamespaceItem_3567.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__1, static_cast<bool ZSerializableBase::*>(&CFireworkBox::m_bShootAtActivation) };
ZDataProperty<int> cProperties::NamespaceItem_3567 = { { &NamespaceItem_3568.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__14, static_cast<int ZSerializableBase::*>(&CFireworkBox::m_nShotCounter) };
ZDataProperty<float> cProperties::NamespaceItem_3568 = { { 0, 0, FILTER_SavedGame }, &VirtualTable_DP__11, static_cast<float ZSerializableBase::*>(&CFireworkBox::m_fLastActivationTime) };

ZPropertyInfo ZHM3Boid::Info = { &cProperties::NamespaceItem_3572.m_Node, &ZIKLNKOBJ::Info, 0 };
ZDataProperty<float> cProperties::NamespaceItem_3572 = { { &NamespaceItem_3573.m_Node, 0, FILTER_LevelFile | FILTER_SavedGame }, &VirtualTable_DP__11, static_cast<float ZSerializableBase::*>(&ZHM3Boid::m_fSpeed) };
ZDataProperty<float> cProperties::NamespaceItem_3573 = { { &NamespaceItem_3574.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__11, static_cast<float ZSerializableBase::*>(&ZHM3Boid::m_fMinSpeed) };
ZDataProperty<float> cProperties::NamespaceItem_3574 = { { &NamespaceItem_3575.m_Node, 0, FILTER_LevelFile | FILTER_SavedGame }, &VirtualTable_DP__11, static_cast<float ZSerializableBase::*>(&ZHM3Boid::m_fMaxSpeed) };
ZDataProperty<float> cProperties::NamespaceItem_3575 = { { &NamespaceItem_3576.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__11, static_cast<float ZSerializableBase::*>(&ZHM3Boid::m_fMinForce) };
ZDataProperty<float> cProperties::NamespaceItem_3576 = { { &NamespaceItem_3577.m_Node, 0, FILTER_LevelFile | FILTER_SavedGame }, &VirtualTable_DP__11, static_cast<float ZSerializableBase::*>(&ZHM3Boid::m_fMaxForce) };
ZDataProperty<float> cProperties::NamespaceItem_3577 = { { &NamespaceItem_3578.m_Node, 0, FILTER_LevelFile | FILTER_SavedGame }, &VirtualTable_DP__11, static_cast<float ZSerializableBase::*>(&ZHM3Boid::m_fMass) };
ZDataProperty<ZGEOMREF> cProperties::NamespaceItem_3578 = { { &NamespaceItem_3579.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__5, static_cast<REF ZSerializableBase::*>(&ZHM3Boid::m_rBoidList) };
ZDataProperty<ZAUDIOREF> cProperties::NamespaceItem_3579 = { { &NamespaceItem_3580.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__22, static_cast<uint32 ZSerializableBase::*>(&ZHM3Boid::m_rSoundSet) };
ZDataProperty<ZLIST *> cProperties::NamespaceItem_3580 = { { &NamespaceItem_3581.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__65, static_cast<ZLIST *ZSerializableBase::*>(&ZHM3Boid::m_pBoidList) };
ZDataProperty<ZGROUP *> cProperties::NamespaceItem_3581 = { { &NamespaceItem_3582.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__75, static_cast<ZGROUP *ZSerializableBase::*>(&ZHM3Boid::m_pGroup) };
ZDataProperty<float[3]> cProperties::NamespaceItem_3582 = { { &NamespaceItem_3583.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__12, static_cast<float (ZSerializableBase::*)[3]>(&ZHM3Boid::m_vPos) };
ZDataProperty<float[3]> cProperties::NamespaceItem_3583 = { { &NamespaceItem_3584.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__12, static_cast<float (ZSerializableBase::*)[3]>(&ZHM3Boid::m_vOldPos) };
ZDataProperty<float[9]> cProperties::NamespaceItem_3584 = { { &NamespaceItem_3585.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__30, static_cast<float (ZSerializableBase::*)[9]>(&ZHM3Boid::m_mMat) };
ZDataProperty<float> cProperties::NamespaceItem_3585 = { { &NamespaceItem_3586.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__11, static_cast<float ZSerializableBase::*>(&ZHM3Boid::m_fSize) };
ZDataProperty<float[3]> cProperties::NamespaceItem_3586 = { { &NamespaceItem_3587.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__12, static_cast<float (ZSerializableBase::*)[3]>(&ZHM3Boid::m_vVelocity) };
ZDataProperty<float[3]> cProperties::NamespaceItem_3587 = { { &NamespaceItem_3588.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__12, static_cast<float (ZSerializableBase::*)[3]>(&ZHM3Boid::m_vFacing) };
ZDataProperty<float[3]> cProperties::NamespaceItem_3588 = { { &NamespaceItem_3589.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__12, static_cast<float (ZSerializableBase::*)[3]>(&ZHM3Boid::m_vForce) };
ZDataProperty<float[3]> cProperties::NamespaceItem_3589 = { { &NamespaceItem_3590.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__12, static_cast<float (ZSerializableBase::*)[3]>(&ZHM3Boid::m_vOldForce) };
ZDataProperty<float[3]> cProperties::NamespaceItem_3590 = { { &NamespaceItem_3591.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__12, static_cast<float (ZSerializableBase::*)[3]>(&ZHM3Boid::m_vForceConstraint) };
ZDataProperty<float[3]> cProperties::NamespaceItem_3591 = { { &NamespaceItem_3592.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__12, static_cast<float (ZSerializableBase::*)[3]>(&ZHM3Boid::m_vConstForce) };
ZDataProperty<float[3]> cProperties::NamespaceItem_3592 = { { &NamespaceItem_3593.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__12, static_cast<float (ZSerializableBase::*)[3]>(&ZHM3Boid::m_vBankingGoal) };
ZDataProperty<float> cProperties::NamespaceItem_3593 = { { &NamespaceItem_3594.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__11, static_cast<float ZSerializableBase::*>(&ZHM3Boid::m_fVisionRange) };
ZDataProperty<float> cProperties::NamespaceItem_3594 = { { &NamespaceItem_3595.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__11, static_cast<float ZSerializableBase::*>(&ZHM3Boid::m_fVisionAngle) };
ZDataProperty<float> cProperties::NamespaceItem_3595 = { { &NamespaceItem_3596.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__11, static_cast<float ZSerializableBase::*>(&ZHM3Boid::m_fCosVisionAngle) };
ZDataProperty<float> cProperties::NamespaceItem_3596 = { { &NamespaceItem_3597.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__11, static_cast<float ZSerializableBase::*>(&ZHM3Boid::m_fFleeThreshold) };
ZDataProperty<ZGEOM *> cProperties::NamespaceItem_3597 = { { &NamespaceItem_3598.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__18, static_cast<ZGEOM *ZSerializableBase::*>(&ZHM3Boid::m_pFleeTarget) };
ZDataProperty<float> cProperties::NamespaceItem_3598 = { { &NamespaceItem_3599.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__11, static_cast<float ZSerializableBase::*>(&ZHM3Boid::m_fTheta) };
ZDataProperty<float> cProperties::NamespaceItem_3599 = { { &NamespaceItem_3600.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__11, static_cast<float ZSerializableBase::*>(&ZHM3Boid::m_fDTheta) };
ZDataProperty<float> cProperties::NamespaceItem_3600 = { { &NamespaceItem_3601.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__11, static_cast<float ZSerializableBase::*>(&ZHM3Boid::m_fWanderRadius) };
ZDataProperty<float> cProperties::NamespaceItem_3601 = { { &NamespaceItem_3602.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__11, static_cast<float ZSerializableBase::*>(&ZHM3Boid::m_fWanderOffsetZ) };
ZDataProperty<float> cProperties::NamespaceItem_3602 = { { &NamespaceItem_3603.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__11, static_cast<float ZSerializableBase::*>(&ZHM3Boid::m_fWanderOffsetX) };
ZDataProperty<float> cProperties::NamespaceItem_3603 = { { &NamespaceItem_3604.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__11, static_cast<float ZSerializableBase::*>(&ZHM3Boid::m_fSeparationDistance) };
ZDataProperty<float[3]> cProperties::NamespaceItem_3604 = { { &NamespaceItem_3605.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__12, static_cast<float (ZSerializableBase::*)[3]>(&ZHM3Boid::m_vGravity) };
ZDataProperty<ZGEOM *> cProperties::NamespaceItem_3605 = { { &NamespaceItem_3606.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__18, static_cast<ZGEOM *ZSerializableBase::*>(&ZHM3Boid::m_pBox) };
ZDataProperty<float[3]> cProperties::NamespaceItem_3606 = { { &NamespaceItem_3607.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__12, static_cast<float (ZSerializableBase::*)[3]>(&ZHM3Boid::m_vBoxSize) };
ZDataProperty<float[3]> cProperties::NamespaceItem_3607 = { { &NamespaceItem_3608.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__12, static_cast<float (ZSerializableBase::*)[3]>(&ZHM3Boid::m_vWallMemory) };
ZDataProperty<unsigned char> cProperties::NamespaceItem_3608 = { { &NamespaceItem_3609.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__35, static_cast<unsigned char ZSerializableBase::*>(&ZHM3Boid::m_iWallDecay) };
ZDataProperty<float[9]> cProperties::NamespaceItem_3609 = { { &NamespaceItem_3610.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__30, static_cast<float (ZSerializableBase::*)[9]>(&ZHM3Boid::m_mBoxMat) };
ZDataProperty<ZLIST *> cProperties::NamespaceItem_3610 = { { &NamespaceItem_3611.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__65, static_cast<ZLIST *ZSerializableBase::*>(&ZHM3Boid::m_pWpList) };
ZDataProperty<ZGEOM *> cProperties::NamespaceItem_3611 = { { &NamespaceItem_3612.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__18, static_cast<ZGEOM *ZSerializableBase::*>(&ZHM3Boid::m_pTargetWp) };
ZDataProperty<float[3]> cProperties::NamespaceItem_3612 = { { &NamespaceItem_3613.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__12, static_cast<float (ZSerializableBase::*)[3]>(&ZHM3Boid::m_vWPPos) };
ZDataProperty<float> cProperties::NamespaceItem_3613 = { { &NamespaceItem_3614.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__11, static_cast<float ZSerializableBase::*>(&ZHM3Boid::m_fSwitchDist) };
ZDataProperty<unsigned char> cProperties::NamespaceItem_3614 = { { &NamespaceItem_3615.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__35, static_cast<unsigned char ZSerializableBase::*>(&ZHM3Boid::m_iMode) };
ZDataProperty<unsigned char> cProperties::NamespaceItem_3615 = { { &NamespaceItem_3616.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__35, static_cast<unsigned char ZSerializableBase::*>(&ZHM3Boid::m_iCurrentIndx) };
ZDataProperty<char> cProperties::NamespaceItem_3616 = { { &NamespaceItem_3617.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__74, static_cast<char ZSerializableBase::*>(&ZHM3Boid::m_iPathIncrementor) };
ZDataProperty<unsigned char> cProperties::NamespaceItem_3617 = { { &NamespaceItem_3618.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__35, static_cast<unsigned char ZSerializableBase::*>(&ZHM3Boid::m_iNrOfWps) };
ZDataProperty<ZGEOM *> cProperties::NamespaceItem_3618 = { { &NamespaceItem_3619.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__18, static_cast<ZGEOM *ZSerializableBase::*>(&ZHM3Boid::m_pSeekTarget) };
ZDataProperty<float[3]> cProperties::NamespaceItem_3619 = { { &NamespaceItem_3620.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__12, static_cast<float (ZSerializableBase::*)[3]>(&ZHM3Boid::m_vSeekPos) };
ZDataProperty<ZGEOM *> cProperties::NamespaceItem_3620 = { { &NamespaceItem_3621.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__18, static_cast<ZGEOM *ZSerializableBase::*>(&ZHM3Boid::m_pSphere) };
ZDataProperty<float[3]> cProperties::NamespaceItem_3621 = { { &NamespaceItem_3622.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__12, static_cast<float (ZSerializableBase::*)[3]>(&ZHM3Boid::m_vSpherePos) };
ZDataProperty<float> cProperties::NamespaceItem_3622 = { { &NamespaceItem_3623.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__11, static_cast<float ZSerializableBase::*>(&ZHM3Boid::m_fRadius) };
ZDataProperty<float[3]> cProperties::NamespaceItem_3623 = { { &NamespaceItem_3624.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__12, static_cast<float (ZSerializableBase::*)[3]>(&ZHM3Boid::m_vSphereMemory) };
ZDataProperty<ZIKLNKOBJ *> cProperties::NamespaceItem_3624 = { { &NamespaceItem_3625.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__49, static_cast<ZIKLNKOBJ *ZSerializableBase::*>(&ZHM3Boid::m_pDragTarget) };
ZDataProperty<float[3]> cProperties::NamespaceItem_3625 = { { &NamespaceItem_3626.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__12, static_cast<float (ZSerializableBase::*)[3]>(&ZHM3Boid::m_vDragOffset) };
ZDataProperty<unsigned char> cProperties::NamespaceItem_3626 = { { 0, 0, FILTER_SavedGame }, &VirtualTable_DP__35, static_cast<unsigned char ZSerializableBase::*>(&ZHM3Boid::m_iDragBone) };

ZPropertyInfo ZWantedPoster::Info = { 0, &ZSTDOBJ::Info, 0 };

ZPropertyInfo ZHM3LevelControlM06::Info = { &cProperties::NamespaceItem_3643.m_Node, &ZHM3LevelControl::Info, 0 };
ZDataProperty<bool> cProperties::NamespaceItem_3643 = { { &NamespaceItem_3644.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__1, static_cast<bool ZSerializableBase::*>(&ZHM3LevelControlM06::m_bSniperRifleInCurrentRoom) };
ZDataProperty<bool> cProperties::NamespaceItem_3644 = { { &NamespaceItem_3645.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__1, static_cast<bool ZSerializableBase::*>(&ZHM3LevelControlM06::m_bTargetInSight) };
ZDataProperty<bool> cProperties::NamespaceItem_3645 = { { &NamespaceItem_3646.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__1, static_cast<bool ZSerializableBase::*>(&ZHM3LevelControlM06::m_bAssassinInMeeting) };
ZDataProperty<REFTAB32> cProperties::NamespaceItem_3646 = { { &NamespaceItem_3647.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__4, static_cast<REFTAB32 ZSerializableBase::*>(&ZHM3LevelControlM06::m_BeginningItems) };
ZDataProperty<REFTAB32> cProperties::NamespaceItem_3647 = { { &NamespaceItem_3648.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__4, static_cast<REFTAB32 ZSerializableBase::*>(&ZHM3LevelControlM06::m_rtClothlist) };
ZDataProperty<ZSDOwner> cProperties::NamespaceItem_3648 = { { &NamespaceItem_3649.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__19, static_cast<ZSDOwner ZSerializableBase::*>(&ZHM3LevelControlM06::m_Music) };
ZDataProperty<ZGEOMREF> cProperties::NamespaceItem_3649 = { { &NamespaceItem_3650.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__5, static_cast<REF ZSerializableBase::*>(&ZHM3LevelControlM06::m_rSecurityDevice) };
ZDataProperty<REFTAB32> cProperties::NamespaceItem_3650 = { { &NamespaceItem_3651.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__4, static_cast<REFTAB32 ZSerializableBase::*>(&ZHM3LevelControlM06::m_rtSuitcaseBoxes) };
ZDataProperty<ZGEOMREF> cProperties::NamespaceItem_3651 = { { &NamespaceItem_3652.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__5, static_cast<REF ZSerializableBase::*>(&ZHM3LevelControlM06::m_rWaterSplashParticleSystem) };
ZDataProperty<ZGEOMREF> cProperties::NamespaceItem_3652 = { { &NamespaceItem_3653.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__5, static_cast<REF ZSerializableBase::*>(&ZHM3LevelControlM06::m_rLeader) };
ZDataProperty<ZGEOMREF> cProperties::NamespaceItem_3653 = { { &NamespaceItem_3654.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__5, static_cast<REF ZSerializableBase::*>(&ZHM3LevelControlM06::m_rRaymond) };
ZDataProperty<ZGEOMREF> cProperties::NamespaceItem_3654 = { { &NamespaceItem_3655.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__5, static_cast<REF ZSerializableBase::*>(&ZHM3LevelControlM06::m_rAngelina) };
ZDataProperty<ZGEOMREF> cProperties::NamespaceItem_3655 = { { &NamespaceItem_3656.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__5, static_cast<REF ZSerializableBase::*>(&ZHM3LevelControlM06::m_rBarfingGuy) };
ZDataProperty<REFTAB> cProperties::NamespaceItem_3656 = { { &NamespaceItem_3657.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__3, static_cast<REFTAB ZSerializableBase::*>(&ZHM3LevelControlM06::m_lPuke) };
ZDataProperty<ZAUDIOREF> cProperties::NamespaceItem_3657 = { { &NamespaceItem_3658.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__22, static_cast<uint32 ZSerializableBase::*>(&ZHM3LevelControlM06::m_lWalkieStaticResource) };
ZDataProperty<ZGEOMREF> cProperties::NamespaceItem_3658 = { { &NamespaceItem_3659.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__5, static_cast<REF ZSerializableBase::*>(&ZHM3LevelControlM06::m_rFloatPolitician) };
ZDataProperty<REFTAB32> cProperties::NamespaceItem_3659 = { { &NamespaceItem_3660.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__4, static_cast<REFTAB32 ZSerializableBase::*>(&ZHM3LevelControlM06::m_rtFloatActors) };
ZDataProperty<REFTAB32> cProperties::NamespaceItem_3660 = { { &NamespaceItem_3661.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__4, static_cast<REFTAB32 ZSerializableBase::*>(&ZHM3LevelControlM06::m_rtFloatActorsPos) };
ZDataProperty<ZGEOMREF> cProperties::NamespaceItem_3661 = { { &NamespaceItem_3662.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__5, static_cast<REF ZSerializableBase::*>(&ZHM3LevelControlM06::m_rRaymondRifle) };
ZDataProperty<ZGEOMREF> cProperties::NamespaceItem_3662 = { { &NamespaceItem_3663.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__5, static_cast<REF ZSerializableBase::*>(&ZHM3LevelControlM06::m_rBluesRoom) };
ZDataProperty<ZGEOMREF> cProperties::NamespaceItem_3663 = { { &NamespaceItem_3664.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__5, static_cast<REF ZSerializableBase::*>(&ZHM3LevelControlM06::m_rRockRoom) };
ZDataProperty<ZGEOMREF> cProperties::NamespaceItem_3664 = { { &NamespaceItem_3665.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__5, static_cast<REF ZSerializableBase::*>(&ZHM3LevelControlM06::m_rRockRoom2) };
ZDataProperty<ZGEOMREF> cProperties::NamespaceItem_3665 = { { &NamespaceItem_3666.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__5, static_cast<REF ZSerializableBase::*>(&ZHM3LevelControlM06::m_rSalsaRoom) };
ZDataProperty<TIMETYPE> cProperties::NamespaceItem_3666 = { { &NamespaceItem_3667.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__17, static_cast<TIMETYPE ZSerializableBase::*>(&ZHM3LevelControlM06::m_ttLastMoveTime) };
ZDataProperty<bool> cProperties::NamespaceItem_3667 = { { &NamespaceItem_3668.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__1, static_cast<bool ZSerializableBase::*>(&ZHM3LevelControlM06::m_bDancing) };
ZDataProperty<bool> cProperties::NamespaceItem_3668 = { { 0, 0, FILTER_SavedGame }, &VirtualTable_DP__1, static_cast<bool ZSerializableBase::*>(&ZHM3LevelControlM06::m_bFloatsMoving) };

ZPropertyInfo ZAffectedByLightSwitch::Info = { &cProperties::NamespaceItem_3670.m_Node, &ZEventBase::Info, 0 };
ZDataProperty<REFTAB> cProperties::NamespaceItem_3670 = { { &NamespaceItem_3671.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__3, static_cast<REFTAB ZSerializableBase::*>(&ZAffectedByLightSwitch::m_OnGeoms) };
ZDataProperty<REFTAB> cProperties::NamespaceItem_3671 = { { &NamespaceItem_3672.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__3, static_cast<REFTAB ZSerializableBase::*>(&ZAffectedByLightSwitch::m_OffGeoms) };
ZDataProperty<bool> cProperties::NamespaceItem_3672 = { { 0, 0, FILTER_SavedGame }, &VirtualTable_DP__1, static_cast<bool ZSerializableBase::*>(&ZAffectedByLightSwitch::m_bState) };

ZPropertyInfo ZBodyBagBox::Info = { &cProperties::NamespaceItem_3674.m_Node, &ZSTDOBJ::Info, 0 };
ZDataProperty<int> cProperties::NamespaceItem_3674 = { { 0, 0, FILTER_LevelFile }, &VirtualTable_DP__14, static_cast<int ZSerializableBase::*>(&ZBodyBagBox::m_iCapacity) };

ZPropertyInfo ZHM3LevelControl::Info = { &cProperties::NamespaceItem_3678.m_Node, &ZEventBase::Info, 0 };
ZDataProperty<float> cProperties::NamespaceItem_3678 = { { &NamespaceItem_3679.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__11, static_cast<float ZSerializableBase::*>(&ZHM3LevelControl::m_fHitmanDiedAt) };
ZDataProperty<ZGEOMREF[64]> cProperties::NamespaceItem_3679 = { { &NamespaceItem_3680.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__199, static_cast<REF (ZSerializableBase::*)[64]>(&ZHM3LevelControl::m_pDisguisesUsed) };
ZDataProperty<int> cProperties::NamespaceItem_3680 = { { &NamespaceItem_3681.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__14, static_cast<int ZSerializableBase::*>(&ZHM3LevelControl::m_iNumDisguisesUsed) };
ZDataProperty<bool> cProperties::NamespaceItem_3681 = { { &NamespaceItem_3682.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__1, static_cast<bool ZSerializableBase::*>(&ZHM3LevelControl::m_bTapeStolen) };
ZDataProperty<unsigned int> cProperties::NamespaceItem_3682 = { { &NamespaceItem_3683.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__6, static_cast<unsigned int ZSerializableBase::*>(&ZHM3LevelControl::m_iCustomWeaponsStart) };
ZDataProperty<unsigned int> cProperties::NamespaceItem_3683 = { { &NamespaceItem_3684.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__6, static_cast<unsigned int ZSerializableBase::*>(&ZHM3LevelControl::m_iActorCount) };
ZDataProperty<ZGEOMREF[6]> cProperties::NamespaceItem_3684 = { { &NamespaceItem_3685.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__200, static_cast<REF (ZSerializableBase::*)[6]>(&ZHM3LevelControl::m_arTargets) };
ZDataProperty<ZGEOMREF[6]> cProperties::NamespaceItem_3685 = { { &NamespaceItem_3686.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__200, static_cast<REF (ZSerializableBase::*)[6]>(&ZHM3LevelControl::m_arTargetsKilledWith) };
ZDataProperty<REFTAB> cProperties::NamespaceItem_3686 = { { &NamespaceItem_3687.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__3, static_cast<REFTAB ZSerializableBase::*>(&ZHM3LevelControl::m_HarmedCharacters) };
ZDataProperty<REFTAB32> cProperties::NamespaceItem_3687 = { { &NamespaceItem_3688.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__4, static_cast<REFTAB32 ZSerializableBase::*>(&ZHM3LevelControl::m_rtAudioPauseObjects) };
ZDataProperty<TIMETYPE> cProperties::NamespaceItem_3688 = { { &NamespaceItem_3689.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__17, static_cast<TIMETYPE ZSerializableBase::*>(&ZHM3LevelControl::m_fTimeSinceLastOneliner) };
ZDataProperty<int> cProperties::NamespaceItem_3689 = { { &NamespaceItem_3690.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__7, static_cast<int ZSerializableBase::*>(&ZHM3LevelControl::m_lObjectiveHiddenFlags) };
ZDataProperty<int> cProperties::NamespaceItem_3690 = { { &NamespaceItem_3691.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__7, static_cast<int ZSerializableBase::*>(&ZHM3LevelControl::m_lObjectiveCompletedFlags) };
ZDataProperty<bool> cProperties::NamespaceItem_3691 = { { &NamespaceItem_3692.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__1, static_cast<bool ZSerializableBase::*>(&ZHM3LevelControl::m_bShowNotoriety) };
ZDataProperty<int> cProperties::NamespaceItem_3692 = { { &NamespaceItem_3693.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__7, static_cast<int ZSerializableBase::*>(&ZHM3LevelControl::m_iSyringeUsed_HeartAttack) };
ZDataProperty<int> cProperties::NamespaceItem_3693 = { { &NamespaceItem_3694.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__7, static_cast<int ZSerializableBase::*>(&ZHM3LevelControl::m_iSyringeUsed_Poison) };
ZDataProperty<int> cProperties::NamespaceItem_3694 = { { &NamespaceItem_3695.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__7, static_cast<int ZSerializableBase::*>(&ZHM3LevelControl::m_iSyringeUsed_Anastetic) };
ZDataProperty<REFTAB32> cProperties::NamespaceItem_3695 = { { &NamespaceItem_3696.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__4, static_cast<REFTAB32 ZSerializableBase::*>(&ZHM3LevelControl::m_BeginningItems) };
ZDataProperty<REFTAB32> cProperties::NamespaceItem_3696 = { { &NamespaceItem_3697.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__4, static_cast<REFTAB32 ZSerializableBase::*>(&ZHM3LevelControl::m_rtClothlist) };
ZDataProperty<REFTAB32> cProperties::NamespaceItem_3697 = { { &NamespaceItem_3698.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__4, static_cast<REFTAB32 ZSerializableBase::*>(&ZHM3LevelControl::m_rtWitnesses) };
ZDataProperty<ZGEOMREF> cProperties::NamespaceItem_3698 = { { &NamespaceItem_3699.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__5, static_cast<REF ZSerializableBase::*>(&ZHM3LevelControl::m_rSecurityDevice) };
ZDataProperty<REFTAB32> cProperties::NamespaceItem_3699 = { { &NamespaceItem_3700.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__4, static_cast<REFTAB32 ZSerializableBase::*>(&ZHM3LevelControl::m_rtSuitcaseBoxes) };
ZDataProperty<ZGEOMREF> cProperties::NamespaceItem_3700 = { { &NamespaceItem_3701.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__5, static_cast<REF ZSerializableBase::*>(&ZHM3LevelControl::m_rBreathEmitter) };
ZDataProperty<ZGEOMREF> cProperties::NamespaceItem_3701 = { { 0, 0, FILTER_LevelFile }, &VirtualTable_DP__5, static_cast<REF ZSerializableBase::*>(&ZHM3LevelControl::m_rWaterSplashParticleSystem) };

ZPropertyInfo ZNotorietyPapers::Info = { 0, &ZEventBase::Info, 0 };

ZPropertyInfo ZPostMissionPF::Info = { 0, &ZEventBase::Info, 0 };

ZPropertyInfo ZHM3CameraScope::Info = { &cProperties::NamespaceItem_3705.m_Node, &ZHM3Camera1stPerson::Info, 0 };
ZDataProperty<float[4]> cProperties::NamespaceItem_3705 = { { &NamespaceItem_3706.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__83, static_cast<float (ZSerializableBase::*)[4]>(&ZHM3CameraScope::m_fFOV) };
ZDataProperty<int> cProperties::NamespaceItem_3706 = { { &NamespaceItem_3707.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__7, static_cast<int ZSerializableBase::*>(&ZHM3CameraScope::m_iCurrentFOV) };
ZDataProperty<bool> cProperties::NamespaceItem_3707 = { { &NamespaceItem_3708.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__1, static_cast<bool ZSerializableBase::*>(&ZHM3CameraScope::m_bScopeShutterActive) };
ZDataProperty<bool> cProperties::NamespaceItem_3708 = { { &NamespaceItem_3709.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__1, static_cast<bool ZSerializableBase::*>(&ZHM3CameraScope::m_bUseCenterCamera) };
ZDataProperty<float[4]> cProperties::NamespaceItem_3709 = { { &NamespaceItem_3710.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__83, static_cast<float (ZSerializableBase::*)[4]>(&ZHM3CameraScope::m_fViewport) };
ZDataProperty<float> cProperties::NamespaceItem_3710 = { { &NamespaceItem_3711.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__11, static_cast<float ZSerializableBase::*>(&ZHM3CameraScope::m_fOldFOV) };
ZDataProperty<float> cProperties::NamespaceItem_3711 = { { &NamespaceItem_3712.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__11, static_cast<float ZSerializableBase::*>(&ZHM3CameraScope::m_fOldNear) };
ZDataProperty<int> cProperties::NamespaceItem_3712 = { { &NamespaceItem_3713.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__7, static_cast<int ZSerializableBase::*>(&ZHM3CameraScope::m_iOldCameraCon) };
ZDataProperty<float> cProperties::NamespaceItem_3713 = { { &NamespaceItem_3714.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__11, static_cast<float ZSerializableBase::*>(&ZHM3CameraScope::m_fPerturbationValue) };
ZDataProperty<float> cProperties::NamespaceItem_3714 = { { &NamespaceItem_3715.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__11, static_cast<float ZSerializableBase::*>(&ZHM3CameraScope::m_fPerturbationSpeed) };
ZDataProperty<float> cProperties::NamespaceItem_3715 = { { &NamespaceItem_3716.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__11, static_cast<float ZSerializableBase::*>(&ZHM3CameraScope::m_fPerturbationValueDecreaseSpeed) };
ZDataProperty<float> cProperties::NamespaceItem_3716 = { { &NamespaceItem_3717.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__11, static_cast<float ZSerializableBase::*>(&ZHM3CameraScope::m_fPertubarionSteadiness) };
ZDataProperty<int> cProperties::NamespaceItem_3717 = { { &NamespaceItem_3718.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__7, static_cast<int ZSerializableBase::*>(&ZHM3CameraScope::m_iMaxZoom) };
ZDataProperty<float> cProperties::NamespaceItem_3718 = { { &NamespaceItem_3719.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__11, static_cast<float ZSerializableBase::*>(&ZHM3CameraScope::m_fZoomLevel) };
ZDataProperty<float> cProperties::NamespaceItem_3719 = { { &NamespaceItem_3720.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__11, static_cast<float ZSerializableBase::*>(&ZHM3CameraScope::m_fLastZoomChange) };
ZDataProperty<unsigned int> cProperties::NamespaceItem_3720 = { { &NamespaceItem_3721.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__26, static_cast<unsigned int ZSerializableBase::*>(&ZHM3CameraScope::m_SoundObject_InView) };
ZDataProperty<float> cProperties::NamespaceItem_3721 = { { 0, 0, FILTER_SavedGame }, &VirtualTable_DP__11, static_cast<float ZSerializableBase::*>(&ZHM3CameraScope::m_fActivationTime) };

ZPropertyInfo ZHM3LevelControlM02::Info = { &cProperties::NamespaceItem_3724.m_Node, &ZHM3LevelControl::Info, 0 };
ZDataProperty<REFTAB32> cProperties::NamespaceItem_3724 = { { &NamespaceItem_3725.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__4, static_cast<REFTAB32 ZSerializableBase::*>(&ZHM3LevelControlM02::m_BeginningItems) };
ZDataProperty<REFTAB32> cProperties::NamespaceItem_3725 = { { &NamespaceItem_3726.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__4, static_cast<REFTAB32 ZSerializableBase::*>(&ZHM3LevelControlM02::m_rtClothlist) };
ZDataProperty<ZSDOwner> cProperties::NamespaceItem_3726 = { { &NamespaceItem_3727.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__19, static_cast<ZSDOwner ZSerializableBase::*>(&ZHM3LevelControlM02::m_Music) };
ZDataProperty<ZGEOMREF> cProperties::NamespaceItem_3727 = { { &NamespaceItem_3728.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__5, static_cast<REF ZSerializableBase::*>(&ZHM3LevelControlM02::m_rSecurityDevice) };
ZDataProperty<REFTAB32> cProperties::NamespaceItem_3728 = { { &NamespaceItem_3729.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__4, static_cast<REFTAB32 ZSerializableBase::*>(&ZHM3LevelControlM02::m_rtSuitcaseBoxes) };
ZDataProperty<ZGEOMREF> cProperties::NamespaceItem_3729 = { { &NamespaceItem_3730.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__5, static_cast<REF ZSerializableBase::*>(&ZHM3LevelControlM02::m_rBreathEmitter) };
ZDataProperty<ZGEOMREF> cProperties::NamespaceItem_3730 = { { &NamespaceItem_3731.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__5, static_cast<REF ZSerializableBase::*>(&ZHM3LevelControlM02::m_rWaterSplashParticleSystem) };
ZDataProperty<ZGEOMREF> cProperties::NamespaceItem_3731 = { { &NamespaceItem_3732.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__5, static_cast<REF ZSerializableBase::*>(&ZHM3LevelControlM02::m_rLaserBeamCheckInside) };
ZDataProperty<ZGEOMREF> cProperties::NamespaceItem_3732 = { { &NamespaceItem_3733.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__5, static_cast<REF ZSerializableBase::*>(&ZHM3LevelControlM02::m_rGovernorSon) };
ZDataProperty<ZGEOMREF> cProperties::NamespaceItem_3733 = { { &NamespaceItem_3734.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__5, static_cast<REF ZSerializableBase::*>(&ZHM3LevelControlM02::m_rSlapGirl) };
ZDataProperty<ZGEOMREF> cProperties::NamespaceItem_3734 = { { &NamespaceItem_3735.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__5, static_cast<REF ZSerializableBase::*>(&ZHM3LevelControlM02::m_rGovSonDrink) };
ZDataProperty<ZGEOMREF> cProperties::NamespaceItem_3735 = { { &NamespaceItem_3736.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__5, static_cast<REF ZSerializableBase::*>(&ZHM3LevelControlM02::m_rAphrodisiac) };
ZDataProperty<ZGEOMREF> cProperties::NamespaceItem_3736 = { { &NamespaceItem_3737.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__5, static_cast<REF ZSerializableBase::*>(&ZHM3LevelControlM02::m_rlvlctrl2) };
ZDataProperty<ZGEOMREF> cProperties::NamespaceItem_3737 = { { &NamespaceItem_3738.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__5, static_cast<REF ZSerializableBase::*>(&ZHM3LevelControlM02::m_rBottleChampagne) };
ZDataProperty<ZGEOMREF> cProperties::NamespaceItem_3738 = { { &NamespaceItem_3739.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__5, static_cast<REF ZSerializableBase::*>(&ZHM3LevelControlM02::m_rVIPDrink) };
ZDataProperty<ZGEOMREF> cProperties::NamespaceItem_3739 = { { &NamespaceItem_3740.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__5, static_cast<REF ZSerializableBase::*>(&ZHM3LevelControlM02::m_rVIPGuest) };
ZDataProperty<ZGEOMREF> cProperties::NamespaceItem_3740 = { { &NamespaceItem_3741.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__5, static_cast<REF ZSerializableBase::*>(&ZHM3LevelControlM02::m_rStaffFuseboxGuard) };
ZDataProperty<ZGEOMREF> cProperties::NamespaceItem_3741 = { { &NamespaceItem_3742.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__5, static_cast<REF ZSerializableBase::*>(&ZHM3LevelControlM02::m_rJacuzziGirl1) };
ZDataProperty<ZGEOMREF> cProperties::NamespaceItem_3742 = { { &NamespaceItem_3743.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__5, static_cast<REF ZSerializableBase::*>(&ZHM3LevelControlM02::m_rJacuzziGirl2) };
ZDataProperty<ZGEOMREF> cProperties::NamespaceItem_3743 = { { &NamespaceItem_3744.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__5, static_cast<REF ZSerializableBase::*>(&ZHM3LevelControlM02::m_rJacuzziGirl3) };
ZDataProperty<ZGEOMREF> cProperties::NamespaceItem_3744 = { { &NamespaceItem_3745.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__5, static_cast<REF ZSerializableBase::*>(&ZHM3LevelControlM02::m_rWaiter) };
ZDataProperty<ZGEOMREF> cProperties::NamespaceItem_3745 = { { &NamespaceItem_3746.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__5, static_cast<REF ZSerializableBase::*>(&ZHM3LevelControlM02::m_rExitBoxPier) };
ZDataProperty<ZGEOMREF> cProperties::NamespaceItem_3746 = { { &NamespaceItem_3747.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__5, static_cast<REF ZSerializableBase::*>(&ZHM3LevelControlM02::m_rExitBoxHelipad) };
ZDataProperty<ZGEOMREF> cProperties::NamespaceItem_3747 = { { &NamespaceItem_3748.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__5, static_cast<REF ZSerializableBase::*>(&ZHM3LevelControlM02::m_rPilot) };
ZDataProperty<ZGEOMREF> cProperties::NamespaceItem_3748 = { { &NamespaceItem_3749.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__5, static_cast<REF ZSerializableBase::*>(&ZHM3LevelControlM02::m_rPianoBartender) };
ZDataProperty<ZGEOMREF> cProperties::NamespaceItem_3749 = { { &NamespaceItem_3750.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__5, static_cast<REF ZSerializableBase::*>(&ZHM3LevelControlM02::m_rPornBoss) };
ZDataProperty<ZGEOMREF> cProperties::NamespaceItem_3750 = { { &NamespaceItem_3751.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__5, static_cast<REF ZSerializableBase::*>(&ZHM3LevelControlM02::m_rPoisonGlassAction) };
ZDataProperty<ZGEOMREF> cProperties::NamespaceItem_3751 = { { &NamespaceItem_3752.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__5, static_cast<REF ZSerializableBase::*>(&ZHM3LevelControlM02::m_rJacuzziWaterBox) };
ZDataProperty<ZGEOMREF> cProperties::NamespaceItem_3752 = { { &NamespaceItem_3753.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__5, static_cast<REF ZSerializableBase::*>(&ZHM3LevelControlM02::m_rEscapeVideoPlayer) };
ZDataProperty<ZGEOMREF> cProperties::NamespaceItem_3753 = { { &NamespaceItem_3754.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__5, static_cast<REF ZSerializableBase::*>(&ZHM3LevelControlM02::m_rJacuzziPathfinderCutout) };
ZDataProperty<bool> cProperties::NamespaceItem_3754 = { { &NamespaceItem_3755.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__1, static_cast<bool ZSerializableBase::*>(&ZHM3LevelControlM02::m_bPornBossDead) };
ZDataProperty<bool> cProperties::NamespaceItem_3755 = { { &NamespaceItem_3756.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__1, static_cast<bool ZSerializableBase::*>(&ZHM3LevelControlM02::m_bGovenorSonDead) };
ZDataProperty<bool> cProperties::NamespaceItem_3756 = { { &NamespaceItem_3757.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__1, static_cast<bool ZSerializableBase::*>(&ZHM3LevelControlM02::m_bVideoTapeRetrieved) };
ZDataProperty<bool> cProperties::NamespaceItem_3757 = { { &NamespaceItem_3758.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__1, static_cast<bool ZSerializableBase::*>(&ZHM3LevelControlM02::m_bHeliKeyRetrieved) };
ZDataProperty<bool> cProperties::NamespaceItem_3758 = { { 0, 0, FILTER_SavedGame }, &VirtualTable_DP__1, static_cast<bool ZSerializableBase::*>(&ZHM3LevelControlM02::m_bAphroUsed) };

ZPropertyInfo ZParticleBox::Info = { &cProperties::NamespaceItem_3762.m_Node, &ZSTDOBJ::Info, 0 };
ZDataProperty<float> cProperties::NamespaceItem_3762 = { { &NamespaceItem_3763.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__11, static_cast<float ZSerializableBase::*>(&ZParticleBox::m_fDirectionScale) };
ZDataProperty<float[3]> cProperties::NamespaceItem_3763 = { { &NamespaceItem_3764.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__12, static_cast<float (ZSerializableBase::*)[3]>(&ZParticleBox::m_vSize) };
ZDataProperty<unsigned int> cProperties::NamespaceItem_3764 = { { &NamespaceItem_3765.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__6, static_cast<unsigned int ZSerializableBase::*>(&ZParticleBox::m_lNrParticles) };
ZDataProperty<float> cProperties::NamespaceItem_3765 = { { &NamespaceItem_3766.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__11, static_cast<float ZSerializableBase::*>(&ZParticleBox::m_fParticleSize) };
ZDataProperty<float> cProperties::NamespaceItem_3766 = { { &NamespaceItem_3767.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__11, static_cast<float ZSerializableBase::*>(&ZParticleBox::m_fParticleDepth) };
ZDataProperty<unsigned int> cProperties::NamespaceItem_3767 = { { &NamespaceItem_3768.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__6, static_cast<unsigned int ZSerializableBase::*>(&ZParticleBox::m_lParticlePrim) };
ZDataProperty<float[3]> cProperties::NamespaceItem_3768 = { { &NamespaceItem_3769.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__12, static_cast<float (ZSerializableBase::*)[3]>(&ZParticleBox::m_vSpawnMul) };
ZDataProperty<float[3]> cProperties::NamespaceItem_3769 = { { 0, 0, FILTER_LevelFile }, &VirtualTable_DP__12, static_cast<float (ZSerializableBase::*)[3]>(&ZParticleBox::m_vSpawnAdd) };

ZPropertyInfo ZCubeGridParticles::Info = { &cProperties::NamespaceItem_3772.m_Node, &ZCubeGrid::Info, 0 };
ZDataProperty<unsigned int> cProperties::NamespaceItem_3772 = { { &NamespaceItem_3773.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__6, static_cast<unsigned int ZSerializableBase::*>(&ZCubeGridParticles::m_lColorAlpha) };
ZDataProperty<unsigned int> cProperties::NamespaceItem_3773 = { { &NamespaceItem_3774.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__6, static_cast<unsigned int ZSerializableBase::*>(&ZCubeGridParticles::m_lColor) };
ZDataProperty<ZGEOMREF> cProperties::NamespaceItem_3774 = { { 0, 0, FILTER_LevelFile }, &VirtualTable_DP__5, static_cast<REF ZSerializableBase::*>(&ZCubeGridParticles::m_rParticleBox) };

ZPropertyInfo ZEventBase::Info = { &cProperties::NamespaceItem_3781.m_Node, &RTP::cBase::Info, 0 };
ZDataProperty<float> cProperties::NamespaceItem_3781 = { { &NamespaceItem_3782.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__11, static_cast<float ZSerializableBase::*>(&ZEventBase::m_TimerInterval) };
ZDataProperty<TIMETYPE> cProperties::NamespaceItem_3782 = { { &NamespaceItem_3783.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__17, static_cast<TIMETYPE ZSerializableBase::*>(&ZEventBase::m_fTimePassed) };
ZDataProperty<unsigned int> cProperties::NamespaceItem_3783 = { { &NamespaceItem_3784.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__6, static_cast<unsigned int ZSerializableBase::*>(&ZEventBase::m_lRoutCases) };
ZDataProperty<unsigned char> cProperties::NamespaceItem_3784 = { { 0, 0, FILTER_SavedGame }, &VirtualTable_DP__35, static_cast<unsigned char ZSerializableBase::*>(&ZEventBase::m_ClassCall) };

ZPropertyInfo HM3CheckInsideMulti::Info = { &cProperties::NamespaceItem_3797.m_Node, &ZEventBase::Info, 0 };
ZDataProperty<REFTAB> cProperties::NamespaceItem_3797 = { { &NamespaceItem_3798.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__3, static_cast<REFTAB ZSerializableBase::*>(&HM3CheckInsideMulti::m_ActorList) };
ZDataProperty<ZGEOMREF> cProperties::NamespaceItem_3798 = { { &NamespaceItem_3799.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__5, static_cast<REF ZSerializableBase::*>(&HM3CheckInsideMulti::m_rReceiver) };
ZDataProperty<ZMsg> cProperties::NamespaceItem_3799 = { { &NamespaceItem_3800.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__15, static_cast<ZMSG ZSerializableBase::*>(&HM3CheckInsideMulti::m_msgEnter) };
ZDataProperty<ZMsg> cProperties::NamespaceItem_3800 = { { &NamespaceItem_3801.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__15, static_cast<ZMSG ZSerializableBase::*>(&HM3CheckInsideMulti::m_msgLeave) };
ZDataProperty<bool> cProperties::NamespaceItem_3801 = { { &NamespaceItem_3802.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__1, static_cast<bool ZSerializableBase::*>(&HM3CheckInsideMulti::m_bHide) };
ZDataProperty<bool> cProperties::NamespaceItem_3802 = { { &NamespaceItem_3803.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__1, static_cast<bool ZSerializableBase::*>(&HM3CheckInsideMulti::m_bSendToTrackObjs) };
ZDataProperty<int> cProperties::NamespaceItem_3803 = { { &NamespaceItem_3804.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__7, static_cast<int ZSerializableBase::*>(&HM3CheckInsideMulti::m_nInside) };
ZDataProperty<bool> cProperties::NamespaceItem_3804 = { { 0, 0, FILTER_SavedGame }, &VirtualTable_DP__1, static_cast<bool ZSerializableBase::*>(&HM3CheckInsideMulti::m_bActive) };

ZPropertyInfo ZM13PosController::Info = { &cProperties::NamespaceItem_3809.m_Node, &ZEventBase::Info, 0 };
ZDataProperty<ZGEOM *[10]> cProperties::NamespaceItem_3809 = { { &NamespaceItem_3810.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__201, static_cast<ZGEOM * (ZSerializableBase::*)[10]>(&ZM13PosController::m_aActors) };
ZDataProperty<int> cProperties::NamespaceItem_3810 = { { 0, 0, FILTER_SavedGame }, &VirtualTable_DP__14, static_cast<int ZSerializableBase::*>(&ZM13PosController::m_iNrOfActors) };

ZPropertyInfo ZSIMPLEHTML::Info = { &cProperties::NamespaceItem_3819.m_Node, &ZCHAROBJ::Info, 0 };
ZVirtualProperty<REFTAB32> cProperties::NamespaceItem_3819 = {
    { 0, 0, FILTER_LevelFile }, &VirtualTable_VP__4,
    static_cast<void (ZSerializableBase::*)(REFTAB32 &)>(&ZSIMPLEHTML::GetFonts),
    static_cast<void (ZSerializableBase::*)(const REFTAB32 &)>(&ZSIMPLEHTML::SetFonts)
};

ZPropertyInfo ZHM3CameraBinocular::Info = { &cProperties::NamespaceItem_3821.m_Node, &ZHM3Camera1stPerson::Info, 0 };
ZDataProperty<bool> cProperties::NamespaceItem_3821 = { { &NamespaceItem_3822.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__1, static_cast<bool ZSerializableBase::*>(&ZHM3CameraBinocular::m_bUseCenterCamera) };
ZDataProperty<float[4]> cProperties::NamespaceItem_3822 = { { &NamespaceItem_3823.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__83, static_cast<float (ZSerializableBase::*)[4]>(&ZHM3CameraBinocular::m_fViewport) };
ZDataProperty<float> cProperties::NamespaceItem_3823 = { { &NamespaceItem_3824.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__11, static_cast<float ZSerializableBase::*>(&ZHM3CameraBinocular::m_fOldNear) };
ZDataProperty<int> cProperties::NamespaceItem_3824 = { { &NamespaceItem_3825.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__7, static_cast<int ZSerializableBase::*>(&ZHM3CameraBinocular::m_iOldCameraCon) };
ZDataProperty<float> cProperties::NamespaceItem_3825 = { { &NamespaceItem_3826.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__11, static_cast<float ZSerializableBase::*>(&ZHM3CameraBinocular::m_fPerturbationValue) };
ZDataProperty<float> cProperties::NamespaceItem_3826 = { { &NamespaceItem_3827.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__11, static_cast<float ZSerializableBase::*>(&ZHM3CameraBinocular::m_fPerturbationSpeed) };
ZDataProperty<float> cProperties::NamespaceItem_3827 = { { &NamespaceItem_3828.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__11, static_cast<float ZSerializableBase::*>(&ZHM3CameraBinocular::m_fPerturbationValueDecreaseSpeed) };
ZDataProperty<float> cProperties::NamespaceItem_3828 = { { &NamespaceItem_3829.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__11, static_cast<float ZSerializableBase::*>(&ZHM3CameraBinocular::m_fPertubarionSteadiness) };
ZDataProperty<int> cProperties::NamespaceItem_3829 = { { &NamespaceItem_3830.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__7, static_cast<int ZSerializableBase::*>(&ZHM3CameraBinocular::m_iMaxZoom) };
ZDataProperty<float> cProperties::NamespaceItem_3830 = { { &NamespaceItem_3831.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__11, static_cast<float ZSerializableBase::*>(&ZHM3CameraBinocular::m_fOldFOV) };
ZDataProperty<float> cProperties::NamespaceItem_3831 = { { &NamespaceItem_3832.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__11, static_cast<float ZSerializableBase::*>(&ZHM3CameraBinocular::m_fCurrentFOV) };
ZDataProperty<float> cProperties::NamespaceItem_3832 = { { &NamespaceItem_3833.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__11, static_cast<float ZSerializableBase::*>(&ZHM3CameraBinocular::m_fDeltaFOV) };
ZDataProperty<float> cProperties::NamespaceItem_3833 = { { &NamespaceItem_3834.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__11, static_cast<float ZSerializableBase::*>(&ZHM3CameraBinocular::m_fMinFOV) };
ZDataProperty<float> cProperties::NamespaceItem_3834 = { { &NamespaceItem_3835.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__11, static_cast<float ZSerializableBase::*>(&ZHM3CameraBinocular::m_fMaxFOV) };
ZDataProperty<unsigned int> cProperties::NamespaceItem_3835 = { { &NamespaceItem_3836.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__26, static_cast<unsigned int ZSerializableBase::*>(&ZHM3CameraBinocular::m_SoundObject_InView) };
ZDataProperty<unsigned int> cProperties::NamespaceItem_3836 = { { &NamespaceItem_3837.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__26, static_cast<unsigned int ZSerializableBase::*>(&ZHM3CameraBinocular::m_SoundObject_ZoomIn) };
ZDataProperty<unsigned int> cProperties::NamespaceItem_3837 = { { &NamespaceItem_3838.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__26, static_cast<unsigned int ZSerializableBase::*>(&ZHM3CameraBinocular::m_SoundObject_ZoomOut) };
ZDataProperty<float> cProperties::NamespaceItem_3838 = { { 0, 0, FILTER_SavedGame }, &VirtualTable_DP__11, static_cast<float ZSerializableBase::*>(&ZHM3CameraBinocular::m_fActivationTime) };

ZPropertyInfo ZSoundVolumetricSource::Info = { &cProperties::NamespaceItem_3842.m_Node, &ZEventBase::Info, 0 };
ZVirtualProperty<float> cProperties::NamespaceItem_3842 = {
    { &NamespaceItem_3843.m_Node, 0, FILTER_LevelFile | FILTER_SavedGame }, &VirtualTable_VP__11,
    static_cast<void (ZSerializableBase::*)(float &)>(&ZSoundVolumetricSource::GetscaleX),
    static_cast<void (ZSerializableBase::*)(const float &)>(&ZSoundVolumetricSource::SetscaleX)
};
ZVirtualProperty<float> cProperties::NamespaceItem_3843 = {
    { &NamespaceItem_3844.m_Node, 0, FILTER_LevelFile | FILTER_SavedGame }, &VirtualTable_VP__11,
    static_cast<void (ZSerializableBase::*)(float &)>(&ZSoundVolumetricSource::GetscaleY),
    static_cast<void (ZSerializableBase::*)(const float &)>(&ZSoundVolumetricSource::SetscaleY)
};
ZVirtualProperty<float> cProperties::NamespaceItem_3844 = {
    { &NamespaceItem_3845.m_Node, 0, FILTER_LevelFile | FILTER_SavedGame }, &VirtualTable_VP__11,
    static_cast<void (ZSerializableBase::*)(float &)>(&ZSoundVolumetricSource::GetscaleZ),
    static_cast<void (ZSerializableBase::*)(const float &)>(&ZSoundVolumetricSource::SetscaleZ)
};
ZDataProperty<bool> cProperties::NamespaceItem_3845 = { { &NamespaceItem_3846.m_Node, 0, FILTER_LevelFile | FILTER_SavedGame }, &VirtualTable_DP__1, static_cast<bool ZSerializableBase::*>(&ZSoundVolumetricSource::m_bSoundInside) };
ZDataProperty<float> cProperties::NamespaceItem_3846 = { { &NamespaceItem_3847.m_Node, 0, FILTER_LevelFile | FILTER_SavedGame }, &VirtualTable_DP__11, static_cast<float ZSerializableBase::*>(&ZSoundVolumetricSource::m_fAttenuationInside) };
ZDataProperty<float> cProperties::NamespaceItem_3847 = { { &NamespaceItem_3848.m_Node, 0, FILTER_LevelFile | FILTER_SavedGame }, &VirtualTable_DP__11, static_cast<float ZSerializableBase::*>(&ZSoundVolumetricSource::m_fVolumeChangeTime) };
ZDataProperty<float> cProperties::NamespaceItem_3848 = { { &NamespaceItem_3849.m_Node, 0, FILTER_LevelFile | FILTER_SavedGame }, &VirtualTable_DP__11, static_cast<float ZSerializableBase::*>(&ZSoundVolumetricSource::m_fMinDist) };
ZDataProperty<float> cProperties::NamespaceItem_3849 = { { &NamespaceItem_3850.m_Node, 0, FILTER_LevelFile | FILTER_SavedGame }, &VirtualTable_DP__11, static_cast<float ZSerializableBase::*>(&ZSoundVolumetricSource::m_fRolloffFactor) };
ZDataProperty<float> cProperties::NamespaceItem_3850 = { { &NamespaceItem_3851.m_Node, 0, FILTER_LevelFile | FILTER_SavedGame }, &VirtualTable_DP__11, static_cast<float ZSerializableBase::*>(&ZSoundVolumetricSource::m_fPanFactor) };
ZDataProperty<float> cProperties::NamespaceItem_3851 = { { &NamespaceItem_3852.m_Node, 0, FILTER_LevelFile | FILTER_SavedGame }, &VirtualTable_DP__11, static_cast<float ZSerializableBase::*>(&ZSoundVolumetricSource::m_fMaxDist) };
ZDataProperty<bool> cProperties::NamespaceItem_3852 = { { 0, 0, FILTER_LevelFile | FILTER_SavedGame }, &VirtualTable_DP__1, static_cast<bool ZSerializableBase::*>(&ZSoundVolumetricSource::m_bPersistent) };

ZPropertyInfo ZSoundMove::Info = { &cProperties::NamespaceItem_3855.m_Node, &ZEventBase::Info, 0 };
ZDataProperty<float[3]> cProperties::NamespaceItem_3855 = { { &NamespaceItem_3856.m_Node, 0, FILTER_LevelFile | FILTER_SavedGame }, &VirtualTable_DP__12, static_cast<float (ZSerializableBase::*)[3]>(&ZSoundMove::m_vSoundPos) };
ZDataProperty<float[3]> cProperties::NamespaceItem_3856 = { { &NamespaceItem_3857.m_Node, 0, FILTER_LevelFile | FILTER_SavedGame }, &VirtualTable_DP__12, static_cast<float (ZSerializableBase::*)[3]>(&ZSoundMove::m_vSoundEndPos) };
ZDataProperty<float[3]> cProperties::NamespaceItem_3857 = { { &NamespaceItem_3858.m_Node, 0, FILTER_LevelFile | FILTER_SavedGame }, &VirtualTable_DP__12, static_cast<float (ZSerializableBase::*)[3]>(&ZSoundMove::m_vSoundDir) };
ZDataProperty<float> cProperties::NamespaceItem_3858 = { { &NamespaceItem_3859.m_Node, 0, FILTER_LevelFile | FILTER_SavedGame }, &VirtualTable_DP__11, static_cast<float ZSerializableBase::*>(&ZSoundMove::m_fSoundSpeed) };
ZDataProperty<float> cProperties::NamespaceItem_3859 = { { &NamespaceItem_3860.m_Node, 0, FILTER_LevelFile | FILTER_SavedGame }, &VirtualTable_DP__11, static_cast<float ZSerializableBase::*>(&ZSoundMove::PreviousTime) };
ZDataProperty<REFTAB32> cProperties::NamespaceItem_3860 = { { &NamespaceItem_3861.m_Node, 0, FILTER_LevelFile | FILTER_SavedGame }, &VirtualTable_DP__4, static_cast<REFTAB32 ZSerializableBase::*>(&ZSoundMove::m_lPlaces) };
ZDataProperty<unsigned int> cProperties::NamespaceItem_3861 = { { &NamespaceItem_3862.m_Node, 0, FILTER_LevelFile | FILTER_SavedGame }, &VirtualTable_DP__6, static_cast<unsigned int ZSerializableBase::*>(&ZSoundMove::m_iPlacesCount) };
ZDataProperty<unsigned int> cProperties::NamespaceItem_3862 = { { 0, 0, FILTER_LevelFile | FILTER_SavedGame }, &VirtualTable_DP__6, static_cast<unsigned int ZSerializableBase::*>(&ZSoundMove::m_iNumber) };

ZPropertyInfo ZHitmanAnim::Info = { &cProperties::NamespaceItem_3869.m_Node, &ZSTDOBJ::Info, 0 };
ZDataProperty<ZANIM> cProperties::NamespaceItem_3869 = { { 0, 0, FILTER_LevelFile }, &VirtualTable_DP__196, static_cast<ZRTString ZSerializableBase::*>(&ZHitmanAnim::m_pHMAnimFileName) };

ZPropertyInfo ZWeaponStorage::Info = { &cProperties::NamespaceItem_3875.m_Node, &ZEventBase::Info, 0 };
ZDataProperty<int> cProperties::NamespaceItem_3875 = { { &NamespaceItem_3876.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__14, static_cast<int ZSerializableBase::*>(&ZWeaponStorage::m_iNrOfRiflesInBox) };
ZDataProperty<int> cProperties::NamespaceItem_3876 = { { &NamespaceItem_3877.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__14, static_cast<int ZSerializableBase::*>(&ZWeaponStorage::m_iNrOfPistolsInBox) };
ZDataProperty<ZHM3ItemWeapon *[28]> cProperties::NamespaceItem_3877 = { { &NamespaceItem_3878.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__202, static_cast<ZHM3ItemWeapon * (ZSerializableBase::*)[28]>(&ZWeaponStorage::m_aWeapons) };
ZDataProperty<ZGEOMREF> cProperties::NamespaceItem_3878 = { { 0, 0, FILTER_LevelFile }, &VirtualTable_DP__5, static_cast<REF ZSerializableBase::*>(&ZWeaponStorage::m_rUsePos) };

ZPropertyInfo ZHitmanWeaponStorage::Info = { &cProperties::NamespaceItem_3882.m_Node, &ZEventBase::Info, 0 };
ZEnumEntry cProperties::NamespaceItem_3880_NORMAL = { 0, NORMAL, "NORMAL" };
ZEnumEntry cProperties::NamespaceItem_3880_SMUGGLE = { &NamespaceItem_3880_NORMAL, SMUGGLE, "SMUGGLE" };
ZEnumInfo cProperties::NamespaceItem_3880 = { &NamespaceItem_3880_SMUGGLE, "eBoxType", 4 };
ZEnumProperty cProperties::NamespaceItem_3882 = { { &NamespaceItem_3883.m_Node, 0, FILTER_LevelFile }, &VirtualTable_EP, reinterpret_cast<EnumValue ZSerializableBase::*>(&ZHitmanWeaponStorage::m_eType), &NamespaceItem_3880 };
ZDataProperty<int> cProperties::NamespaceItem_3883 = { { &NamespaceItem_3884.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__14, static_cast<int ZSerializableBase::*>(&ZHitmanWeaponStorage::m_iNrOfRiflesInBox) };
ZDataProperty<int> cProperties::NamespaceItem_3884 = { { &NamespaceItem_3885.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__14, static_cast<int ZSerializableBase::*>(&ZHitmanWeaponStorage::m_iNrOfPistolsInBox) };
ZDataProperty<ZHM3ItemWeapon *[28]> cProperties::NamespaceItem_3885 = { { &NamespaceItem_3886.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__202, static_cast<ZHM3ItemWeapon * (ZSerializableBase::*)[28]>(&ZHitmanWeaponStorage::m_aWeapons) };
ZDataProperty<float> cProperties::NamespaceItem_3886 = { { 0, 0, FILTER_SavedGame }, &VirtualTable_DP__11, static_cast<float ZSerializableBase::*>(&ZHitmanWeaponStorage::m_fAllowUpdateStorageTime) };

ZPropertyInfo ZGuardQuarterController::Info = { &cProperties::NamespaceItem_3888.m_Node, &ZEventBase::Info, 0 };
ZDataProperty<REFTAB32> cProperties::NamespaceItem_3888 = { { &NamespaceItem_3889.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__4, static_cast<REFTAB32 ZSerializableBase::*>(&ZGuardQuarterController::m_rGuards) };
ZDataProperty<char> cProperties::NamespaceItem_3889 = { { &NamespaceItem_3890.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__74, static_cast<char ZSerializableBase::*>(&ZGuardQuarterController::m_iAvailableGuards) };
ZDataProperty<char> cProperties::NamespaceItem_3890 = { { &NamespaceItem_3891.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__74, static_cast<char ZSerializableBase::*>(&ZGuardQuarterController::m_iNrOfGuards) };
ZDataProperty<bool> cProperties::NamespaceItem_3891 = { { &NamespaceItem_3892.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__1, static_cast<bool ZSerializableBase::*>(&ZGuardQuarterController::m_bTaskAccepted) };
ZDataProperty<ZGEOMREF> cProperties::NamespaceItem_3892 = { { &NamespaceItem_3893.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__5, static_cast<REF ZSerializableBase::*>(&ZGuardQuarterController::m_rWeaponStorage) };
ZDataProperty<ZWeaponStorage *> cProperties::NamespaceItem_3893 = { { 0, 0, FILTER_SavedGame }, &VirtualTable_DP__204, static_cast<ZWeaponStorage *ZSerializableBase::*>(&ZGuardQuarterController::m_pWeaponStorage) };

ZPropertyInfo ZHM3CameraObservation::Info = { &cProperties::NamespaceItem_3897.m_Node, &ZHM3CameraBase::Info, 0 };
ZDataProperty<float[3]> cProperties::NamespaceItem_3897 = { { &NamespaceItem_3898.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__12, static_cast<float (ZSerializableBase::*)[3]>(&ZHM3CameraObservation::m_vObservationPos) };
ZDataProperty<float[9]> cProperties::NamespaceItem_3898 = { { &NamespaceItem_3899.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__30, static_cast<float (ZSerializableBase::*)[9]>(&ZHM3CameraObservation::m_mObservationMat) };
ZDataProperty<float> cProperties::NamespaceItem_3899 = { { &NamespaceItem_3900.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__11, static_cast<float ZSerializableBase::*>(&ZHM3CameraObservation::m_fMinPitch) };
ZDataProperty<float> cProperties::NamespaceItem_3900 = { { &NamespaceItem_3901.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__11, static_cast<float ZSerializableBase::*>(&ZHM3CameraObservation::m_fMaxPitch) };
ZDataProperty<float> cProperties::NamespaceItem_3901 = { { &NamespaceItem_3902.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__11, static_cast<float ZSerializableBase::*>(&ZHM3CameraObservation::m_fMinYaw) };
ZDataProperty<float> cProperties::NamespaceItem_3902 = { { &NamespaceItem_3903.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__11, static_cast<float ZSerializableBase::*>(&ZHM3CameraObservation::m_fMaxYaw) };
ZDataProperty<unsigned int> cProperties::NamespaceItem_3903 = { { 0, 0, FILTER_SavedGame }, &VirtualTable_DP__26, static_cast<unsigned int ZSerializableBase::*>(&ZHM3CameraObservation::m_SoundObject_InView) };

ZPropertyInfo ZShotActivate::Info = { &cProperties::NamespaceItem_3910.m_Node, &ZEventBase::Info, 0 };
ZDataProperty<bool> cProperties::NamespaceItem_3910 = { { &NamespaceItem_3911.m_Node, 0, FILTER_LevelFile | FILTER_SavedGame }, &VirtualTable_DP__1, static_cast<bool ZSerializableBase::*>(&ZShotActivate::m_bDoneOnce) };
ZDataProperty<ZGEOMREF> cProperties::NamespaceItem_3911 = { { &NamespaceItem_3912.m_Node, 0, FILTER_LevelFile | FILTER_SavedGame }, &VirtualTable_DP__5, static_cast<REF ZSerializableBase::*>(&ZShotActivate::m_rNotifyDuplicateGeom) };
ZDataProperty<unsigned char> cProperties::NamespaceItem_3912 = { { &NamespaceItem_3913.m_Node, 0, FILTER_LevelFile | FILTER_SavedGame }, &VirtualTable_DP__35, static_cast<unsigned char ZSerializableBase::*>(&ZShotActivate::m_iExplosionSplashDelayed) };
ZVirtualProperty<REFTAB32> cProperties::NamespaceItem_3913 = {
    { &NamespaceItem_3914.m_Node, 0, FILTER_LevelFile }, &VirtualTable_VP__4,
    static_cast<void (ZSerializableBase::*)(REFTAB32 &)>(&ZShotActivate::GetrtActivate),
    static_cast<void (ZSerializableBase::*)(const REFTAB32 &)>(&ZShotActivate::SetrtActivate)
};
ZVirtualProperty<REFTAB32> cProperties::NamespaceItem_3914 = {
    { &NamespaceItem_3915.m_Node, 0, FILTER_LevelFile }, &VirtualTable_VP__4,
    static_cast<void (ZSerializableBase::*)(REFTAB32 &)>(&ZShotActivate::GetrtDelete),
    static_cast<void (ZSerializableBase::*)(const REFTAB32 &)>(&ZShotActivate::SetrtDelete)
};
ZDataProperty<float> cProperties::NamespaceItem_3915 = { { &NamespaceItem_3916.m_Node, 0, FILTER_LevelFile | FILTER_SavedGame }, &VirtualTable_DP__11, static_cast<float ZSerializableBase::*>(&ZShotActivate::m_fHitpoints) };
ZDataProperty<float> cProperties::NamespaceItem_3916 = { { 0, 0, FILTER_LevelFile }, &VirtualTable_DP__11, static_cast<float ZSerializableBase::*>(&ZShotActivate::m_fDamageThreshold) };

ZPropertyInfo ZRoomShotActivateList::Info = { 0, &ZEventBase::Info, 0 };

ZPropertyInfo ZShotPenetrate::Info = { 0, &ZEventBase::Info, 0 };

ZPropertyInfo ZFiberWire::Info = { &cProperties::NamespaceItem_3921.m_Node, &ZSTDOBJ::Info, 0 };
ZEnumEntry cProperties::NamespaceItem_3920_FW_HANDLE_RIGHT = { 0, FW_HANDLE_RIGHT, "FW_HANDLE_RIGHT" };
ZEnumEntry cProperties::NamespaceItem_3920_FW_HANDLE_LEFT = { &NamespaceItem_3920_FW_HANDLE_RIGHT, FW_HANDLE_LEFT, "FW_HANDLE_LEFT" };
ZEnumEntry cProperties::NamespaceItem_3920_FW_WIRE = { &NamespaceItem_3920_FW_HANDLE_LEFT, FW_WIRE, "FW_WIRE" };
ZEnumInfo cProperties::NamespaceItem_3920 = { &NamespaceItem_3920_FW_WIRE, "FIBERWIRETYPE", 4 };
ZDataProperty<bool> cProperties::NamespaceItem_3921 = { { &NamespaceItem_3922.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__1, static_cast<bool ZSerializableBase::*>(&ZFiberWire::m_bActive) };
ZEnumProperty cProperties::NamespaceItem_3922 = { { 0, 0, FILTER_LevelFile | FILTER_SavedGame }, &VirtualTable_EP, reinterpret_cast<EnumValue ZSerializableBase::*>(&ZFiberWire::m_iType), &NamespaceItem_3920 };

ZPropertyInfo ZLaserAim::Info = { 0, &ZSTDOBJ::Info, 0 };

ZPropertyInfo ZHFlowObstacle::Info = { &cProperties::NamespaceItem_3942.m_Node, &ZSTDOBJ::Info, 0 };
ZDataProperty<float> cProperties::NamespaceItem_3942 = { { 0, 0, FILTER_LevelFile }, &VirtualTable_DP__11, static_cast<float ZSerializableBase::*>(&ZHFlowObstacle::m_fRadius) };

ZPropertyInfo ZHFlowAccessory::Info = { &cProperties::NamespaceItem_3944.m_Node, &ZLNKOBJ::Info, 0 };
ZDataProperty<bool> cProperties::NamespaceItem_3944 = { { &NamespaceItem_3945.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__1, static_cast<bool ZSerializableBase::*>(&ZHFlowAccessory::m_bOnlyPrimNeeded) };
ZDataProperty<ZRTString> cProperties::NamespaceItem_3945 = { { 0, 0, FILTER_LevelFile }, &VirtualTable_DP__16, static_cast<ZRTString ZSerializableBase::*>(&ZHFlowAccessory::m_pszBoneName) };

ZPropertyInfo ZHFlow::Info = { &cProperties::NamespaceItem_3948.m_Node, &ZSTDOBJ::Info, 0 };
ZDataProperty<float> cProperties::NamespaceItem_3948 = { { &NamespaceItem_3949.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__11, static_cast<float ZSerializableBase::*>(&ZHFlow::m_fSizeX) };
ZDataProperty<float> cProperties::NamespaceItem_3949 = { { &NamespaceItem_3950.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__11, static_cast<float ZSerializableBase::*>(&ZHFlow::m_fSizeY) };
ZVirtualProperty<ZFILENAME> cProperties::NamespaceItem_3950 = {
    { &NamespaceItem_3951.m_Node, 0, FILTER_LevelFile }, &VirtualTable_VP__33,
    static_cast<void (ZSerializableBase::*)(ZRTString &)>(&ZHFlow::GetFlowPictureProperty),
    static_cast<void (ZSerializableBase::*)(const ZRTString &)>(&ZHFlow::SetFlowPictureProperty)
};
ZVirtualProperty<int> cProperties::NamespaceItem_3951 = {
    { &NamespaceItem_3952.m_Node, 0, FILTER_LevelFile }, &VirtualTable_VP__14,
    static_cast<void (ZSerializableBase::*)(int &)>(&ZHFlow::GetFlowDataOffset),
    static_cast<void (ZSerializableBase::*)(const int &)>(&ZHFlow::SetFlowDataOffset)
};
ZDataProperty<bool> cProperties::NamespaceItem_3952 = { { &NamespaceItem_3953.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__1, static_cast<bool ZSerializableBase::*>(&ZHFlow::m_bLightDoubleResolution) };
ZDataProperty<float> cProperties::NamespaceItem_3953 = { { &NamespaceItem_3954.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__11, static_cast<float ZSerializableBase::*>(&ZHFlow::m_fLightMultiplier) };
ZVirtualProperty<REFTAB32> cProperties::NamespaceItem_3954 = {
    { &NamespaceItem_3955.m_Node, 0, FILTER_LevelFile | FILTER_SavedGame }, &VirtualTable_VP__4,
    static_cast<void (ZSerializableBase::*)(REFTAB32 &)>(&ZHFlow::GetInstanceObjects),
    static_cast<void (ZSerializableBase::*)(const REFTAB32 &)>(&ZHFlow::SetInstanceObjects)
};
ZVirtualProperty<REFTAB32> cProperties::NamespaceItem_3955 = {
    { &NamespaceItem_3956.m_Node, 0, FILTER_LevelFile | FILTER_SavedGame }, &VirtualTable_VP__4,
    static_cast<void (ZSerializableBase::*)(REFTAB32 &)>(&ZHFlow::GetLightList),
    static_cast<void (ZSerializableBase::*)(const REFTAB32 &)>(&ZHFlow::SetLightList)
};
ZVirtualProperty<REFTAB32> cProperties::NamespaceItem_3956 = {
    { &NamespaceItem_3957.m_Node, 0, FILTER_LevelFile | FILTER_SavedGame }, &VirtualTable_VP__4,
    static_cast<void (ZSerializableBase::*)(REFTAB32 &)>(&ZHFlow::GetStaticBoxList),
    static_cast<void (ZSerializableBase::*)(const REFTAB32 &)>(&ZHFlow::SetStaticBoxList)
};
ZVirtualProperty<REFTAB32> cProperties::NamespaceItem_3957 = {
    { &NamespaceItem_3958.m_Node, 0, FILTER_LevelFile | FILTER_SavedGame }, &VirtualTable_VP__4,
    static_cast<void (ZSerializableBase::*)(REFTAB32 &)>(&ZHFlow::GetMovingBoxList),
    static_cast<void (ZSerializableBase::*)(const REFTAB32 &)>(&ZHFlow::SetMovingBoxList)
};
ZVirtualProperty<REFTAB32> cProperties::NamespaceItem_3958 = {
    { &NamespaceItem_3959.m_Node, 0, FILTER_LevelFile | FILTER_SavedGame }, &VirtualTable_VP__4,
    static_cast<void (ZSerializableBase::*)(REFTAB32 &)>(&ZHFlow::GetObstaclesList),
    static_cast<void (ZSerializableBase::*)(const REFTAB32 &)>(&ZHFlow::SetObstaclesList)
};
ZDataProperty<unsigned int> cProperties::NamespaceItem_3959 = { { 0, 0, FILTER_LevelFile }, &VirtualTable_DP__6, static_cast<unsigned int ZSerializableBase::*>(&ZHFlow::m_lNumFlowInstances) };

ZPropertyInfo ZHFlowLnkObj::Info = { &cProperties::NamespaceItem_3983.m_Node, &ZLNKOBJ::Info, 0 };
ZVirtualProperty<ZFILENAME> cProperties::NamespaceItem_3983 = {
    { &NamespaceItem_3984.m_Node, 0, FILTER_LevelFile }, &VirtualTable_VP__33,
    static_cast<void (ZSerializableBase::*)(ZRTString &)>(&ZHFlowLnkObj::GetRawAnimFileProperty),
    static_cast<void (ZSerializableBase::*)(const ZRTString &)>(&ZHFlowLnkObj::SetRawAnimFileProperty)
};
ZVirtualProperty<int> cProperties::NamespaceItem_3984 = {
    { &NamespaceItem_3987.m_Node, 0, FILTER_LevelFile }, &VirtualTable_VP__14,
    static_cast<void (ZSerializableBase::*)(int &)>(&ZHFlowLnkObj::GetSetupOffset),
    static_cast<void (ZSerializableBase::*)(const int &)>(&ZHFlowLnkObj::SetSetupOffset)
};
ZVirtualProperty<int> cProperties::NamespaceItem_3987 = {
    { &NamespaceItem_3988.m_Node, 0, FILTER_LevelFile }, &VirtualTable_VP__14,
    static_cast<void (ZSerializableBase::*)(int &)>(&ZHFlowLnkObj::GetRawBonesDataOffset),
    static_cast<void (ZSerializableBase::*)(const int &)>(&ZHFlowLnkObj::SetRawBonesDataOffset)
};
ZVirtualProperty<REFTAB32> cProperties::NamespaceItem_3988 = {
    { &NamespaceItem_3989.m_Node, 0, FILTER_LevelFile }, &VirtualTable_VP__4,
    static_cast<void (ZSerializableBase::*)(REFTAB32 &)>(&ZHFlowLnkObj::GetLODGeomList),
    static_cast<void (ZSerializableBase::*)(const REFTAB32 &)>(&ZHFlowLnkObj::SetLODGeomList)
};
ZVirtualProperty<REFTAB32> cProperties::NamespaceItem_3989 = {
    { &NamespaceItem_3990.m_Node, 0, FILTER_LevelFile }, &VirtualTable_VP__4,
    static_cast<void (ZSerializableBase::*)(REFTAB32 &)>(&ZHFlowLnkObj::GetAccessoriesList),
    static_cast<void (ZSerializableBase::*)(const REFTAB32 &)>(&ZHFlowLnkObj::SetAccessoriesList)
};
ZDataProperty<bool> cProperties::NamespaceItem_3990 = { { 0, 0, FILTER_LevelFile }, &VirtualTable_DP__1, static_cast<bool ZSerializableBase::*>(&ZHFlowLnkObj::m_bOnlyPrimNeeded) };

ZPropertyInfo ZMardiGrassFloat::Info = { &cProperties::NamespaceItem_3996.m_Node, &ZGROUP::Info, 0 };
ZDataProperty<float> cProperties::NamespaceItem_3996 = { { &NamespaceItem_3997.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__11, static_cast<float ZSerializableBase::*>(&ZMardiGrassFloat::m_fWidth) };
ZDataProperty<float> cProperties::NamespaceItem_3997 = { { &NamespaceItem_3998.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__11, static_cast<float ZSerializableBase::*>(&ZMardiGrassFloat::m_fLength) };
ZVirtualProperty<REFTAB32> cProperties::NamespaceItem_3998 = {
    { &NamespaceItem_3999.m_Node, 0, FILTER_LevelFile | FILTER_SavedGame }, &VirtualTable_VP__4,
    static_cast<void (ZSerializableBase::*)(REFTAB32 &)>(&ZMardiGrassFloat::GetCornersList),
    static_cast<void (ZSerializableBase::*)(const REFTAB32 &)>(&ZMardiGrassFloat::SetCornersList)
};
ZDataProperty<ZGEOMREF> cProperties::NamespaceItem_3999 = { { &NamespaceItem_4000.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__5, static_cast<REF ZSerializableBase::*>(&ZMardiGrassFloat::m_rObstacleBase) };
ZDataProperty<float[9]> cProperties::NamespaceItem_4000 = { { &NamespaceItem_4001.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__30, static_cast<float (ZSerializableBase::*)[9]>(&ZMardiGrassFloat::m_mTrackerPosition) };
ZDataProperty<float[3]> cProperties::NamespaceItem_4001 = { { &NamespaceItem_4002.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__12, static_cast<float (ZSerializableBase::*)[3]>(&ZMardiGrassFloat::m_vTrackerPosition) };
ZDataProperty<unsigned int> cProperties::NamespaceItem_4002 = { { &NamespaceItem_4003.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__6, static_cast<unsigned int ZSerializableBase::*>(&ZMardiGrassFloat::m_lNextCorner) };
ZDataProperty<float[9]> cProperties::NamespaceItem_4003 = { { &NamespaceItem_4004.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__30, static_cast<float (ZSerializableBase::*)[9]>(&ZMardiGrassFloat::m_mPosition) };
ZDataProperty<float[3]> cProperties::NamespaceItem_4004 = { { 0, 0, FILTER_SavedGame }, &VirtualTable_DP__12, static_cast<float (ZSerializableBase::*)[3]>(&ZMardiGrassFloat::m_vPosition) };

ZPropertyInfo ZMardiGrassHFlow::Info = { &cProperties::NamespaceItem_4006.m_Node, &ZHFlow::Info, 0 };
ZVirtualProperty<REFTAB32> cProperties::NamespaceItem_4006 = {
    { 0, 0, FILTER_LevelFile | FILTER_SavedGame }, &VirtualTable_VP__4,
    static_cast<void (ZSerializableBase::*)(REFTAB32 &)>(&ZMardiGrassHFlow::GetFloatList),
    static_cast<void (ZSerializableBase::*)(const REFTAB32 &)>(&ZMardiGrassHFlow::SetFloatList)
};

ZPropertyInfo ZHFlowM11::Info = { 0, &ZHFlow::Info, 0 };
ZEnumEntry cProperties::NamespaceItem_4016_CS_OFFLINE = { 0, CS_OFFLINE, "CS_OFFLINE" };
ZEnumEntry cProperties::NamespaceItem_4016_CS_TURNING = { &NamespaceItem_4016_CS_OFFLINE, CS_TURNING, "CS_TURNING" };
ZEnumEntry cProperties::NamespaceItem_4016_CS_WAIT = { &NamespaceItem_4016_CS_TURNING, CS_WAIT, "CS_WAIT" };
ZEnumInfo cProperties::NamespaceItem_4016 = { &NamespaceItem_4016_CS_WAIT, "eCameraState", 4 };

ZPropertyInfo ZSecurityCamera::Info = { &cProperties::NamespaceItem_4018.m_Node, &ZEventBase::Info, 0 };
ZDataProperty<float> cProperties::NamespaceItem_4018 = { { &NamespaceItem_4019.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__11, static_cast<float ZSerializableBase::*>(&ZSecurityCamera::m_fTurnRange) };
ZDataProperty<float> cProperties::NamespaceItem_4019 = { { &NamespaceItem_4020.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__11, static_cast<float ZSerializableBase::*>(&ZSecurityCamera::m_fTurnTime) };
ZDataProperty<float> cProperties::NamespaceItem_4020 = { { &NamespaceItem_4021.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__11, static_cast<float ZSerializableBase::*>(&ZSecurityCamera::m_fWaitTime) };
ZDataProperty<float> cProperties::NamespaceItem_4021 = { { &NamespaceItem_4022.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__11, static_cast<float ZSerializableBase::*>(&ZSecurityCamera::m_fStartDelay) };
ZDataProperty<float> cProperties::NamespaceItem_4022 = { { &NamespaceItem_4023.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__11, static_cast<float ZSerializableBase::*>(&ZSecurityCamera::m_fRange) };
ZDataProperty<float> cProperties::NamespaceItem_4023 = { { &NamespaceItem_4024.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__11, static_cast<float ZSerializableBase::*>(&ZSecurityCamera::m_fFOV) };
ZDataProperty<float> cProperties::NamespaceItem_4024 = { { &NamespaceItem_4025.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__11, static_cast<float ZSerializableBase::*>(&ZSecurityCamera::m_fTiltAngle) };
ZDataProperty<float> cProperties::NamespaceItem_4025 = { { &NamespaceItem_4026.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__11, static_cast<float ZSerializableBase::*>(&ZSecurityCamera::m_fHeadingAngle) };
ZDataProperty<int> cProperties::NamespaceItem_4026 = { { &NamespaceItem_4027.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__14, static_cast<int ZSerializableBase::*>(&ZSecurityCamera::m_iRadioChannel) };
ZDataProperty<ZGEOMREF> cProperties::NamespaceItem_4027 = { { &NamespaceItem_4028.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__5, static_cast<REF ZSerializableBase::*>(&ZSecurityCamera::m_rHeadObject) };
ZDataProperty<ZGEOMREF> cProperties::NamespaceItem_4028 = { { &NamespaceItem_4029.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__5, static_cast<REF ZSerializableBase::*>(&ZSecurityCamera::m_rLEDObject) };
ZDataProperty<ZGEOMREF> cProperties::NamespaceItem_4029 = { { &NamespaceItem_4030.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__5, static_cast<REF ZSerializableBase::*>(&ZSecurityCamera::m_rFuseBox) };
ZDataProperty<ZGEOMREF> cProperties::NamespaceItem_4030 = { { &NamespaceItem_4031.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__5, static_cast<REF ZSerializableBase::*>(&ZSecurityCamera::m_rSound) };
ZDataProperty<ZGEOMREF> cProperties::NamespaceItem_4031 = { { &NamespaceItem_4032.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__5, static_cast<REF ZSerializableBase::*>(&ZSecurityCamera::m_rSound_PIP) };
ZEnumProperty cProperties::NamespaceItem_4032 = { { &NamespaceItem_4033.m_Node, 0, FILTER_SavedGame }, &VirtualTable_EP, reinterpret_cast<EnumValue ZSerializableBase::*>(&ZSecurityCamera::m_eCurrentState), &NamespaceItem_4016 };
ZDataProperty<float> cProperties::NamespaceItem_4033 = { { &NamespaceItem_4034.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__11, static_cast<float ZSerializableBase::*>(&ZSecurityCamera::m_fCurrentAngle) };
ZDataProperty<float> cProperties::NamespaceItem_4034 = { { &NamespaceItem_4035.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__11, static_cast<float ZSerializableBase::*>(&ZSecurityCamera::m_fWaitStart) };
ZDataProperty<float> cProperties::NamespaceItem_4035 = { { &NamespaceItem_4037.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__11, static_cast<float ZSerializableBase::*>(&ZSecurityCamera::m_fCamDir) };
ZDataProperty<unsigned int> cProperties::NamespaceItem_4037 = { { &NamespaceItem_4038.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__6, static_cast<unsigned int ZSerializableBase::*>(&ZSecurityCamera::m_iMaxBody) };
ZDataProperty<unsigned int> cProperties::NamespaceItem_4038 = { { &NamespaceItem_4039.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__6, static_cast<unsigned int ZSerializableBase::*>(&ZSecurityCamera::m_iStoreBody) };
ZDataProperty<float> cProperties::NamespaceItem_4039 = { { 0, 0, FILTER_SavedGame }, &VirtualTable_DP__11, static_cast<float ZSerializableBase::*>(&ZSecurityCamera::m_ttLastPictureInPictureActivateTime) };

ZPropertyInfo ZStatisticsTest::Info = { &cProperties::NamespaceItem_4041.m_Node, &ZEventBase::Info, 0 };
ZDataProperty<ZGEOMREF> cProperties::NamespaceItem_4041 = { { &NamespaceItem_4042.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__5, static_cast<REF ZSerializableBase::*>(&ZStatisticsTest::m_rZoomGroup) };
ZDataProperty<ZGEOMREF> cProperties::NamespaceItem_4042 = { { &NamespaceItem_4043.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__5, static_cast<REF ZSerializableBase::*>(&ZStatisticsTest::m_rOverlayGroup) };
ZDataProperty<ZGEOMREF> cProperties::NamespaceItem_4043 = { { &NamespaceItem_4044.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__5, static_cast<REF ZSerializableBase::*>(&ZStatisticsTest::m_rOverlayCamera) };
ZDataProperty<ZGEOMREF> cProperties::NamespaceItem_4044 = { { &NamespaceItem_4045.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__5, static_cast<REF ZSerializableBase::*>(&ZStatisticsTest::m_rClearGroup) };
ZDataProperty<ZGEOMREF> cProperties::NamespaceItem_4045 = { { &NamespaceItem_4046.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__5, static_cast<REF ZSerializableBase::*>(&ZStatisticsTest::m_rClearCamera) };
ZDataProperty<ZGEOMREF> cProperties::NamespaceItem_4046 = { { 0, 0, FILTER_LevelFile }, &VirtualTable_DP__5, static_cast<REF ZSerializableBase::*>(&ZStatisticsTest::m_rSplashWindow) };

ZPropertyInfo ZItemWatch::Info = { &cProperties::NamespaceItem_4048.m_Node, &ZEventBase::Info, 0 };
ZDataProperty<REFTAB> cProperties::NamespaceItem_4048 = { { 0, 0, FILTER_LevelFile | FILTER_SavedGame }, &VirtualTable_DP__3, static_cast<REFTAB ZSerializableBase::*>(&ZItemWatch::m_Receivers) };

ZPropertyInfo ZCubeGrid::Info = { &cProperties::NamespaceItem_4064.m_Node, &ZSTDOBJ::Info, 0 };
ZVirtualProperty<ZRawData> cProperties::NamespaceItem_4064 = {
    { 0, 0, FILTER_LevelFile }, &VirtualTable_VP__46,
    static_cast<void (ZSerializableBase::*)(ZRawData &)>(&ZCubeGrid::GetSubBoxes),
    static_cast<void (ZSerializableBase::*)(const ZRawData &)>(&ZCubeGrid::SetSubBoxes)
};

ZPropertyInfo ZWINDOWS::Info = { &cProperties::NamespaceItem_4066.m_Node, &ZWINGROUP::Info, 0 };
ZDataProperty<ZGEOMREF> cProperties::NamespaceItem_4066 = { { &NamespaceItem_4067.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__5, static_cast<REF ZSerializableBase::*>(&ZWINDOWS::m_rMouse) };
ZDataProperty<bool> cProperties::NamespaceItem_4067 = { { &NamespaceItem_4068.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__1, static_cast<bool ZSerializableBase::*>(&ZWINDOWS::m_bUseZBuffer) };
ZDataProperty<bool> cProperties::NamespaceItem_4068 = { { &NamespaceItem_4069.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__1, static_cast<bool ZSerializableBase::*>(&ZWINDOWS::m_bClearScreen) };
ZVirtualProperty<ZGEOMREF> cProperties::NamespaceItem_4069 = {
    { &NamespaceItem_4070.m_Node, 0, FILTER_LevelFile }, &VirtualTable_VP__5,
    static_cast<void (ZSerializableBase::*)(REF &)>(static_cast<void (ZWINDOWS::*)(REF &)>(&ZWINDOWS::GetMainCamera)),
    static_cast<void (ZSerializableBase::*)(const REF &)>(&ZWINDOWS::SetMainCamera)
};
ZVirtualProperty<ZGEOMREF> cProperties::NamespaceItem_4070 = {
    { 0, 0, FILTER_LevelFile }, &VirtualTable_VP__5,
    static_cast<void (ZSerializableBase::*)(REF &)>(static_cast<void (ZWINDOWS::*)(REF &)>(&ZWINDOWS::GetGfxHandler)),
    static_cast<void (ZSerializableBase::*)(const REF &)>(static_cast<void (ZWINDOWS::*)(const REF &)>(&ZWINDOWS::SetGfxHandler))
};
ZEnumEntry cProperties::NamespaceItem_4076_eParty_Guest = { 0, eParty_Guest, "eParty_Guest" };
ZEnumEntry cProperties::NamespaceItem_4076_eParty_VIPGuest = { &NamespaceItem_4076_eParty_Guest, eParty_VIPGuest, "eParty_VIPGuest" };
ZEnumEntry cProperties::NamespaceItem_4076_eParty_Girl = { &NamespaceItem_4076_eParty_VIPGuest, eParty_Girl, "eParty_Girl" };
ZEnumEntry cProperties::NamespaceItem_4076_eParty_Hitman = { &NamespaceItem_4076_eParty_Girl, eParty_Hitman, "eParty_Hitman" };
ZEnumInfo cProperties::NamespaceItem_4076 = { &NamespaceItem_4076_eParty_Hitman, "EPartyEntityType", 4 };
ZEnumEntry cProperties::NamespaceItem_4077_eParty_WAITFORCOMMAND = { 0, eParty_WAITFORCOMMAND, "eParty_WAITFORCOMMAND" };
ZEnumEntry cProperties::NamespaceItem_4077_ePreParty_Wait = { &NamespaceItem_4077_eParty_WAITFORCOMMAND, ePreParty_Wait, "ePreParty_Wait" };
ZEnumEntry cProperties::NamespaceItem_4077_ePreParty_Drink = { &NamespaceItem_4077_ePreParty_Wait, ePreParty_Drink, "ePreParty_Drink" };
ZEnumEntry cProperties::NamespaceItem_4077_eMoveToParty = { &NamespaceItem_4077_ePreParty_Drink, eMoveToParty, "eMoveToParty" };
ZEnumEntry cProperties::NamespaceItem_4077_eParty_Idle_Stand = { &NamespaceItem_4077_eMoveToParty, eParty_Idle_Stand, "eParty_Idle_Stand" };
ZEnumEntry cProperties::NamespaceItem_4077_eParty_Idle_VIPStand = { &NamespaceItem_4077_eParty_Idle_Stand, eParty_Idle_VIPStand, "eParty_Idle_VIPStand" };
ZEnumEntry cProperties::NamespaceItem_4077_eParty_Idle_Sit = { &NamespaceItem_4077_eParty_Idle_VIPStand, eParty_Idle_Sit, "eParty_Idle_Sit" };
ZEnumEntry cProperties::NamespaceItem_4077_eParty_Idle_VIPSit = { &NamespaceItem_4077_eParty_Idle_Sit, eParty_Idle_VIPSit, "eParty_Idle_VIPSit" };
ZEnumEntry cProperties::NamespaceItem_4077_eParty_Idle_Smoke = { &NamespaceItem_4077_eParty_Idle_VIPSit, eParty_Idle_Smoke, "eParty_Idle_Smoke" };
ZEnumEntry cProperties::NamespaceItem_4077_eParty_Idle_SlapGirl = { &NamespaceItem_4077_eParty_Idle_Smoke, eParty_Idle_SlapGirl, "eParty_Idle_SlapGirl" };
ZEnumEntry cProperties::NamespaceItem_4077_eParty_Drink = { &NamespaceItem_4077_eParty_Idle_SlapGirl, eParty_Drink, "eParty_Drink" };
ZEnumEntry cProperties::NamespaceItem_4077_eParty_Toilet = { &NamespaceItem_4077_eParty_Drink, eParty_Toilet, "eParty_Toilet" };
ZEnumEntry cProperties::NamespaceItem_4077_eParty_VIPToilet = { &NamespaceItem_4077_eParty_Toilet, eParty_VIPToilet, "eParty_VIPToilet" };
ZEnumEntry cProperties::NamespaceItem_4077_eParty_Talk = { &NamespaceItem_4077_eParty_VIPToilet, eParty_Talk, "eParty_Talk" };
ZEnumEntry cProperties::NamespaceItem_4077_eParty_TalkToHitman = { &NamespaceItem_4077_eParty_Talk, eParty_TalkToHitman, "eParty_TalkToHitman" };
ZEnumEntry cProperties::NamespaceItem_4077_eParty_Lapdance = { &NamespaceItem_4077_eParty_TalkToHitman, eParty_Lapdance, "eParty_Lapdance" };
ZEnumEntry cProperties::NamespaceItem_4077_eParty_Fight = { &NamespaceItem_4077_eParty_Lapdance, eParty_Fight, "eParty_Fight" };
ZEnumInfo cProperties::NamespaceItem_4077 = { &NamespaceItem_4077_eParty_Fight, "EPartyAction", 4 };

ZPropertyInfo SPartyEntity::Info = { &cProperties::NamespaceItem_4080.m_Node, 0, 0 };
ZDataProperty<ZGEOMREF> cProperties::NamespaceItem_4080 = { { &NamespaceItem_4081.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__5, static_cast<REF ZSerializableBase::*>(&SPartyEntity::rMyRef) };
ZEnumProperty cProperties::NamespaceItem_4081 = { { &NamespaceItem_4082.m_Node, 0, FILTER_SavedGame }, &VirtualTable_EP, reinterpret_cast<EnumValue ZSerializableBase::*>(&SPartyEntity::eEntity), &NamespaceItem_4076 };
ZEnumProperty cProperties::NamespaceItem_4082 = { { &NamespaceItem_4083.m_Node, 0, FILTER_SavedGame }, &VirtualTable_EP, reinterpret_cast<EnumValue ZSerializableBase::*>(&SPartyEntity::eAction), &NamespaceItem_4077 };
ZDataProperty<float> cProperties::NamespaceItem_4083 = { { &NamespaceItem_4084.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__11, static_cast<float ZSerializableBase::*>(&SPartyEntity::fNeed_Drink) };
ZDataProperty<float> cProperties::NamespaceItem_4084 = { { &NamespaceItem_4085.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__11, static_cast<float ZSerializableBase::*>(&SPartyEntity::fNeed_Smoke) };
ZDataProperty<float> cProperties::NamespaceItem_4085 = { { &NamespaceItem_4086.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__11, static_cast<float ZSerializableBase::*>(&SPartyEntity::fNeed_Piss) };
ZDataProperty<float> cProperties::NamespaceItem_4086 = { { &NamespaceItem_4087.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__11, static_cast<float ZSerializableBase::*>(&SPartyEntity::fNeed_Horny) };
ZDataProperty<float> cProperties::NamespaceItem_4087 = { { &NamespaceItem_4088.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__11, static_cast<float ZSerializableBase::*>(&SPartyEntity::fNeed_Agression) };
ZDataProperty<float> cProperties::NamespaceItem_4088 = { { &NamespaceItem_4089.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__11, static_cast<float ZSerializableBase::*>(&SPartyEntity::fNeed_Talk) };
ZDataProperty<int> cProperties::NamespaceItem_4089 = { { 0, 0, FILTER_SavedGame }, &VirtualTable_DP__14, static_cast<int ZSerializableBase::*>(&SPartyEntity::iNum_DrinksToConsume) };

ZPropertyInfo SPartyWaypoint::Info = { &cProperties::NamespaceItem_4091.m_Node, 0, 0 };
ZDataProperty<ZGEOMREF> cProperties::NamespaceItem_4091 = { { &NamespaceItem_4092.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__5, static_cast<REF ZSerializableBase::*>(&SPartyWaypoint::rMyRef) };
ZEnumProperty cProperties::NamespaceItem_4092 = { { 0, 0, FILTER_SavedGame }, &VirtualTable_EP, reinterpret_cast<EnumValue ZSerializableBase::*>(&SPartyWaypoint::eWPType), &NamespaceItem_4077 };

ZPropertyInfo ZM02_PartyController::Info = { &cProperties::NamespaceItem_4094.m_Node, &ZEventBase::Info, 0 };
ZDataProperty<REFTAB> cProperties::NamespaceItem_4094 = { { &NamespaceItem_4095.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__3, static_cast<REFTAB ZSerializableBase::*>(&ZM02_PartyController::m_rtPartyGirls) };
ZDataProperty<REFTAB> cProperties::NamespaceItem_4095 = { { &NamespaceItem_4096.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__3, static_cast<REFTAB ZSerializableBase::*>(&ZM02_PartyController::m_rtSmokePoses) };
ZDataProperty<REFTAB> cProperties::NamespaceItem_4096 = { { &NamespaceItem_4097.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__3, static_cast<REFTAB ZSerializableBase::*>(&ZM02_PartyController::m_rtSlapPoses) };
ZDataProperty<REFTAB> cProperties::NamespaceItem_4097 = { { &NamespaceItem_4098.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__3, static_cast<REFTAB ZSerializableBase::*>(&ZM02_PartyController::m_rtGuests) };
ZDataProperty<REFTAB> cProperties::NamespaceItem_4098 = { { &NamespaceItem_4099.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__3, static_cast<REFTAB ZSerializableBase::*>(&ZM02_PartyController::m_rtGuestsAtParty) };
ZDataProperty<REFTAB> cProperties::NamespaceItem_4099 = { { &NamespaceItem_4100.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__3, static_cast<REFTAB ZSerializableBase::*>(&ZM02_PartyController::m_rtChairs) };
ZDataProperty<REFTAB> cProperties::NamespaceItem_4100 = { { &NamespaceItem_4101.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__3, static_cast<REFTAB ZSerializableBase::*>(&ZM02_PartyController::m_rtToilets) };
ZDataProperty<REFTAB> cProperties::NamespaceItem_4101 = { { &NamespaceItem_4102.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__3, static_cast<REFTAB ZSerializableBase::*>(&ZM02_PartyController::m_rtIdleStandPoses) };
ZDataProperty<REFTAB> cProperties::NamespaceItem_4102 = { { &NamespaceItem_4103.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__3, static_cast<REFTAB ZSerializableBase::*>(&ZM02_PartyController::m_rtVIPGuests) };
ZDataProperty<REFTAB> cProperties::NamespaceItem_4103 = { { &NamespaceItem_4104.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__3, static_cast<REFTAB ZSerializableBase::*>(&ZM02_PartyController::m_rtVIPGuestsAtParty) };
ZDataProperty<REFTAB> cProperties::NamespaceItem_4104 = { { &NamespaceItem_4105.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__3, static_cast<REFTAB ZSerializableBase::*>(&ZM02_PartyController::m_rtVIPChairs) };
ZDataProperty<REFTAB> cProperties::NamespaceItem_4105 = { { &NamespaceItem_4106.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__3, static_cast<REFTAB ZSerializableBase::*>(&ZM02_PartyController::m_rtVIPToilets) };
ZDataProperty<REFTAB> cProperties::NamespaceItem_4106 = { { &NamespaceItem_4107.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__3, static_cast<REFTAB ZSerializableBase::*>(&ZM02_PartyController::m_rtIdleVIPStandPoses) };
ZDataProperty<REFTAB> cProperties::NamespaceItem_4107 = { { &NamespaceItem_4108.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__3, static_cast<REFTAB ZSerializableBase::*>(&ZM02_PartyController::m_rtLapdancePoses) };
ZDataProperty<ZGEOMREF> cProperties::NamespaceItem_4108 = { { &NamespaceItem_4109.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__5, static_cast<REF ZSerializableBase::*>(&ZM02_PartyController::m_rBarPos) };
ZDataProperty<ZGEOMREF> cProperties::NamespaceItem_4109 = { { &NamespaceItem_4110.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__5, static_cast<REF ZSerializableBase::*>(&ZM02_PartyController::m_rBartender) };
ZDataProperty<ZGEOMREF> cProperties::NamespaceItem_4110 = { { &NamespaceItem_4111.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__5, static_cast<REF ZSerializableBase::*>(&ZM02_PartyController::m_rPierDrinkPos) };
ZDataProperty<ZGEOMREF> cProperties::NamespaceItem_4111 = { { &NamespaceItem_4112.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__5, static_cast<REF ZSerializableBase::*>(&ZM02_PartyController::m_rPierDrinkGlass) };
ZDataProperty<ZGEOMREF> cProperties::NamespaceItem_4112 = { { &NamespaceItem_4113.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__5, static_cast<REF ZSerializableBase::*>(&ZM02_PartyController::m_rElevatorPos_1) };
ZDataProperty<ZGEOMREF> cProperties::NamespaceItem_4113 = { { &NamespaceItem_4114.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__5, static_cast<REF ZSerializableBase::*>(&ZM02_PartyController::m_rElevatorPos_2) };
ZDataProperty<float> cProperties::NamespaceItem_4114 = { { &NamespaceItem_4115.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__11, static_cast<float ZSerializableBase::*>(&ZM02_PartyController::m_fTimer_Needs) };
ZDataProperty<float> cProperties::NamespaceItem_4115 = { { &NamespaceItem_4116.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__11, static_cast<float ZSerializableBase::*>(&ZM02_PartyController::m_fTimer_Distance) };
ZDataProperty<float> cProperties::NamespaceItem_4116 = { { &NamespaceItem_4117.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__11, static_cast<float ZSerializableBase::*>(&ZM02_PartyController::m_fTimer_Control) };
ZDataProperty<float> cProperties::NamespaceItem_4117 = { { &NamespaceItem_4118.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__11, static_cast<float ZSerializableBase::*>(&ZM02_PartyController::m_fTimer_RemoveDead) };
ZDataProperty<float> cProperties::NamespaceItem_4118 = { { &NamespaceItem_4119.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__11, static_cast<float ZSerializableBase::*>(&ZM02_PartyController::m_fTimer_Init) };
ZDataProperty<ZArray<SPartyEntity> > cProperties::NamespaceItem_4119 = { { &NamespaceItem_4120.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__209, static_cast<ZArray<SPartyEntity> ZSerializableBase::*>(&ZM02_PartyController::m_PartyEntities) };
ZDataProperty<ZArray<SPartyWaypoint> > cProperties::NamespaceItem_4120 = { { 0, 0, FILTER_SavedGame }, &VirtualTable_DP__210, static_cast<ZArray<SPartyWaypoint> ZSerializableBase::*>(&ZM02_PartyController::m_PartyWaypoints) };

ZPropertyInfo ZLIGHT::Info = { &cProperties::NamespaceItem_4122.m_Node, &ZGEOM::Info, 0 };
ZDataProperty<unsigned int> cProperties::NamespaceItem_4122 = { { &NamespaceItem_4125.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__6, static_cast<unsigned int ZSerializableBase::*>(&ZLIGHT::m_lLightCon) };
ZVirtualProperty<bool> cProperties::NamespaceItem_4125 = {
    { &NamespaceItem_4126.m_Node, 0, FILTER_LevelFile }, &VirtualTable_VP__1,
    static_cast<void (ZSerializableBase::*)(bool &)>(&ZLIGHT::GetParentBound),
    static_cast<void (ZSerializableBase::*)(const bool &)>(&ZLIGHT::SetParentBound)
};
ZVirtualProperty<REFTAB32> cProperties::NamespaceItem_4126 = {
    { &NamespaceItem_4127.m_Node, 0, FILTER_LevelFile }, &VirtualTable_VP__4,
    static_cast<void (ZSerializableBase::*)(REFTAB32 &)>(&ZLIGHT::GetExcludeList),
    static_cast<void (ZSerializableBase::*)(const REFTAB32 &)>(&ZLIGHT::SetExcludeList)
};
ZVirtualProperty<REFTAB32> cProperties::NamespaceItem_4127 = {
    { 0, 0, FILTER_LevelFile }, &VirtualTable_VP__4,
    static_cast<void (ZSerializableBase::*)(REFTAB32 &)>(&ZLIGHT::GetStaticShadowList),
    static_cast<void (ZSerializableBase::*)(const REFTAB32 &)>(&ZLIGHT::SetStaticShadowList)
};

ZPropertyInfo ZSPOTLIGHT::Info = { 0, &ZLIGHT::Info, 0 };

ZPropertyInfo ZSPOTLIGHTSQUARE::Info = { 0, &ZLIGHT::Info, 0 };

ZPropertyInfo ZOMNILIGHT::Info = { 0, &ZLIGHT::Info, 0 };

ZPropertyInfo ZUSERLIGHT::Info = { 0, &ZLIGHT::Info, 0 };

ZPropertyInfo ZGateLightOmni::Info = { &cProperties::NamespaceItem_4145.m_Node, &ZOMNILIGHT::Info, 0 };
ZEnumEntry cProperties::NamespaceItem_4143_CLONES = { 0, ZGateLightOmni::CLONES, "CLONES" };
ZEnumEntry cProperties::NamespaceItem_4143_AIMATGATES = { &NamespaceItem_4143_CLONES, ZGateLightOmni::AIMATGATES, "AIMATGATES" };
ZEnumInfo cProperties::NamespaceItem_4143 = { &NamespaceItem_4143_AIMATGATES, "EType", 4 };
ZEnumEntry cProperties::NamespaceItem_4144_EXCLUDE = { 0, ZGateLightOmni::EXCLUDE, "EXCLUDE" };
ZEnumEntry cProperties::NamespaceItem_4144_INCLUDE = { &NamespaceItem_4144_EXCLUDE, ZGateLightOmni::INCLUDE, "INCLUDE" };
ZEnumInfo cProperties::NamespaceItem_4144 = { &NamespaceItem_4144_INCLUDE, "EFilterType", 4 };
ZEnumProperty cProperties::NamespaceItem_4145 = { { &NamespaceItem_4146.m_Node, 0, FILTER_LevelFile }, &VirtualTable_EP, reinterpret_cast<EnumValue ZSerializableBase::*>(&ZGateLightOmni::m_lType), &NamespaceItem_4143 };
ZDataProperty<REFTAB> cProperties::NamespaceItem_4146 = { { &NamespaceItem_4147.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__3, static_cast<REFTAB ZSerializableBase::*>(&ZGateLightOmni::m_RoomsFilter) };
ZEnumProperty cProperties::NamespaceItem_4147 = { { &NamespaceItem_4148.m_Node, 0, FILTER_LevelFile }, &VirtualTable_EP, reinterpret_cast<EnumValue ZSerializableBase::*>(&ZGateLightOmni::m_lFilterType), &NamespaceItem_4144 };
ZDataProperty<REFTAB> cProperties::NamespaceItem_4148 = { { &NamespaceItem_4149.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__3, static_cast<REFTAB ZSerializableBase::*>(&ZGateLightOmni::m_Slaves) };
ZDataProperty<REFTAB> cProperties::NamespaceItem_4149 = { { 0, 0, FILTER_LevelFile }, &VirtualTable_DP__3, static_cast<REFTAB ZSerializableBase::*>(&ZGateLightOmni::m_Gates) };

ZPropertyInfo ZGateLightSpot::Info = { &cProperties::NamespaceItem_4153.m_Node, &ZSPOTLIGHT::Info, 0 };
ZEnumEntry cProperties::NamespaceItem_4151_CLONES = { 0, ZGateLightSpot::CLONES, "CLONES" };
ZEnumInfo cProperties::NamespaceItem_4151 = { &NamespaceItem_4151_CLONES, "EType", 4 };
ZEnumEntry cProperties::NamespaceItem_4152_EXCLUDE = { 0, ZGateLightSpot::EXCLUDE, "EXCLUDE" };
ZEnumEntry cProperties::NamespaceItem_4152_INCLUDE = { &NamespaceItem_4152_EXCLUDE, ZGateLightSpot::INCLUDE, "INCLUDE" };
ZEnumInfo cProperties::NamespaceItem_4152 = { &NamespaceItem_4152_INCLUDE, "EFilterType", 4 };
ZEnumProperty cProperties::NamespaceItem_4153 = { { &NamespaceItem_4154.m_Node, 0, FILTER_LevelFile }, &VirtualTable_EP, reinterpret_cast<EnumValue ZSerializableBase::*>(&ZGateLightSpot::m_lType), &NamespaceItem_4151 };
ZDataProperty<REFTAB> cProperties::NamespaceItem_4154 = { { &NamespaceItem_4155.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__3, static_cast<REFTAB ZSerializableBase::*>(&ZGateLightSpot::m_RoomsFilter) };
ZEnumProperty cProperties::NamespaceItem_4155 = { { &NamespaceItem_4156.m_Node, 0, FILTER_LevelFile }, &VirtualTable_EP, reinterpret_cast<EnumValue ZSerializableBase::*>(&ZGateLightSpot::m_lFilterType), &NamespaceItem_4152 };
ZDataProperty<REFTAB> cProperties::NamespaceItem_4156 = { { 0, 0, FILTER_LevelFile }, &VirtualTable_DP__3, static_cast<REFTAB ZSerializableBase::*>(&ZGateLightSpot::m_Slaves) };

ZPropertyInfo ZGateLightSpotSquare::Info = { &cProperties::NamespaceItem_4160.m_Node, &ZSPOTLIGHTSQUARE::Info, 0 };
ZEnumEntry cProperties::NamespaceItem_4158_CLONES = { 0, ZGateLightSpotSquare::CLONES, "CLONES" };
ZEnumInfo cProperties::NamespaceItem_4158 = { &NamespaceItem_4158_CLONES, "EType", 4 };
ZEnumEntry cProperties::NamespaceItem_4159_EXCLUDE = { 0, ZGateLightSpotSquare::EXCLUDE, "EXCLUDE" };
ZEnumEntry cProperties::NamespaceItem_4159_INCLUDE = { &NamespaceItem_4159_EXCLUDE, ZGateLightSpotSquare::INCLUDE, "INCLUDE" };
ZEnumInfo cProperties::NamespaceItem_4159 = { &NamespaceItem_4159_INCLUDE, "EFilterType", 4 };
ZEnumProperty cProperties::NamespaceItem_4160 = { { &NamespaceItem_4161.m_Node, 0, FILTER_LevelFile }, &VirtualTable_EP, reinterpret_cast<EnumValue ZSerializableBase::*>(&ZGateLightSpotSquare::m_lType), &NamespaceItem_4158 };
ZDataProperty<REFTAB> cProperties::NamespaceItem_4161 = { { &NamespaceItem_4162.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__3, static_cast<REFTAB ZSerializableBase::*>(&ZGateLightSpotSquare::m_RoomsFilter) };
ZEnumProperty cProperties::NamespaceItem_4162 = { { &NamespaceItem_4163.m_Node, 0, FILTER_LevelFile }, &VirtualTable_EP, reinterpret_cast<EnumValue ZSerializableBase::*>(&ZGateLightSpotSquare::m_lFilterType), &NamespaceItem_4159 };
ZDataProperty<REFTAB> cProperties::NamespaceItem_4163 = { { 0, 0, FILTER_LevelFile }, &VirtualTable_DP__3, static_cast<REFTAB ZSerializableBase::*>(&ZGateLightSpotSquare::m_Slaves) };

ZPropertyInfo CCutSequence::Info = { &cProperties::NamespaceItem_4165.m_Node, &ZEventBase::Info, 0 };
ZDataProperty<float> cProperties::NamespaceItem_4165 = { { &NamespaceItem_4166.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__11, static_cast<float ZSerializableBase::*>(&CCutSequence::m_SequenceData_fStart) };
ZDataProperty<float> cProperties::NamespaceItem_4166 = { { &NamespaceItem_4167.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__11, static_cast<float ZSerializableBase::*>(&CCutSequence::m_SequenceData_fEnd) };
ZDataProperty<bool> cProperties::NamespaceItem_4167 = { { 0, 0, FILTER_LevelFile }, &VirtualTable_DP__1, static_cast<bool ZSerializableBase::*>(&CCutSequence::m_SequenceData_bResetStateAfterCut) };

ZPropertyInfo ZCutSequenceListSequence::Info = { &cProperties::NamespaceItem_4169.m_Node, 0, 0 };
ZDataProperty<bool> cProperties::NamespaceItem_4169 = { { &NamespaceItem_4170.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__1, static_cast<bool ZSerializableBase::*>(&ZCutSequenceListSequence::Start) };
ZDataProperty<bool> cProperties::NamespaceItem_4170 = { { 0, 0, FILTER_LevelFile }, &VirtualTable_DP__1, static_cast<bool ZSerializableBase::*>(&ZCutSequenceListSequence::Stop) };

ZPropertyInfo CCutSequenceList::Info = { &cProperties::NamespaceItem_4172.m_Node, &ZEventBase::Info, 0 };
ZDataProperty<ZGEOMREF> cProperties::NamespaceItem_4172 = { { &NamespaceItem_4173.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__5, static_cast<REF ZSerializableBase::*>(&CCutSequenceList::m_rPositionObject) };
ZDataProperty<ZSimpleArray<ZCutSequenceListSequence> > cProperties::NamespaceItem_4173 = { { &NamespaceItem_4174.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__218, static_cast<ZSimpleArray<ZCutSequenceListSequence> ZSerializableBase::*>(&CCutSequenceList::m_Sequence) };
ZDataProperty<bool> cProperties::NamespaceItem_4174 = { { &NamespaceItem_4175.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__1, static_cast<bool ZSerializableBase::*>(&CCutSequenceList::m_bForceNoCopy) };
ZDataProperty<bool> cProperties::NamespaceItem_4175 = { { &NamespaceItem_4176.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__1, static_cast<bool ZSerializableBase::*>(&CCutSequenceList::m_bFullScreen) };
ZDataProperty<bool> cProperties::NamespaceItem_4176 = { { &NamespaceItem_4177.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__1, static_cast<bool ZSerializableBase::*>(&CCutSequenceList::m_bMustFinish) };
ZDataProperty<bool> cProperties::NamespaceItem_4177 = { { &NamespaceItem_4178.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__1, static_cast<bool ZSerializableBase::*>(&CCutSequenceList::m_bCreateParentGroups) };
ZDataProperty<bool> cProperties::NamespaceItem_4178 = { { &NamespaceItem_4179.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__1, static_cast<bool ZSerializableBase::*>(&CCutSequenceList::m_bUseSWLight) };
ZDataProperty<float> cProperties::NamespaceItem_4179 = { { 0, 0, FILTER_LevelFile }, &VirtualTable_DP__11, static_cast<float ZSerializableBase::*>(&CCutSequenceList::m_fPS2LightMultiplier) };

ZPropertyInfo CCutSequenceInfo::Info = { &cProperties::NamespaceItem_4181.m_Node, &ZEventBase::Info, 0 };
ZDataProperty<ZRTString> cProperties::NamespaceItem_4181 = { { &NamespaceItem_4182.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__16, static_cast<ZRTString ZSerializableBase::*>(&CCutSequenceInfo::m_pObject) };
ZDataProperty<ZGEOMREF> cProperties::NamespaceItem_4182 = { { &NamespaceItem_4183.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__5, static_cast<REF ZSerializableBase::*>(&CCutSequenceInfo::m_rPosition) };
ZDataProperty<REFTAB32> cProperties::NamespaceItem_4183 = { { &NamespaceItem_4184.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__4, static_cast<REFTAB32 ZSerializableBase::*>(&CCutSequenceInfo::m_rtPositions) };
ZDataProperty<ZRTString> cProperties::NamespaceItem_4184 = { { &NamespaceItem_4185.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__16, static_cast<ZRTString ZSerializableBase::*>(&CCutSequenceInfo::m_pAnimations) };
ZDataProperty<float> cProperties::NamespaceItem_4185 = { { &NamespaceItem_4186.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__11, static_cast<float ZSerializableBase::*>(&CCutSequenceInfo::m_fFrameStart) };
ZDataProperty<float> cProperties::NamespaceItem_4186 = { { &NamespaceItem_4187.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__11, static_cast<float ZSerializableBase::*>(&CCutSequenceInfo::m_fFrameEnd) };
ZDataProperty<ZGEOMREF> cProperties::NamespaceItem_4187 = { { &NamespaceItem_4188.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__5, static_cast<REF ZSerializableBase::*>(&CCutSequenceInfo::m_rItem) };
ZDataProperty<bool> cProperties::NamespaceItem_4188 = { { &NamespaceItem_4189.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__1, static_cast<bool ZSerializableBase::*>(&CCutSequenceInfo::m_bDead) };
ZDataProperty<bool> cProperties::NamespaceItem_4189 = { { &NamespaceItem_4190.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__1, static_cast<bool ZSerializableBase::*>(&CCutSequenceInfo::m_bKeepPosAfterCut) };
ZDataProperty<bool> cProperties::NamespaceItem_4190 = { { 0, 0, FILTER_LevelFile }, &VirtualTable_DP__1, static_cast<bool ZSerializableBase::*>(&CCutSequenceInfo::m_bHideObjsInHands) };

ZPropertyInfo CCutSequenceObjects::Info = { 0, &ZEventBase::Info, 0 };

ZPropertyInfo CCutSequenceObject::Info = { &cProperties::NamespaceItem_4193.m_Node, &ZEventBase::Info, 0 };
ZDataProperty<ZGEOMREF> cProperties::NamespaceItem_4193 = { { &NamespaceItem_4194.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__5, static_cast<REF ZSerializableBase::*>(&CCutSequenceObject::m_rCutGeom) };
ZDataProperty<ZGEOMREF> cProperties::NamespaceItem_4194 = { { 0, 0, FILTER_LevelFile }, &VirtualTable_DP__5, static_cast<REF ZSerializableBase::*>(&CCutSequenceObject::m_rRootGeom) };

ZPropertyInfo CCutSequenceEvent::Info = { &cProperties::NamespaceItem_4196.m_Node, &ZEventBase::Info, 0 };
ZDataProperty<int> cProperties::NamespaceItem_4196 = { { 0, 0, FILTER_LevelFile | FILTER_SavedGame }, &VirtualTable_DP__7, static_cast<int ZSerializableBase::*>(&CCutSequenceEvent::m_iFrameNr) };

ZPropertyInfo CCutSequenceCommand::Info = { &cProperties::NamespaceItem_4198.m_Node, &CCutSequenceEvent::Info, 0 };
ZDataProperty<ZMsg> cProperties::NamespaceItem_4198 = { { &NamespaceItem_4199.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__15, static_cast<ZMSG ZSerializableBase::*>(&CCutSequenceCommand::m_msgMessage) };
ZDataProperty<ZGEOMREF> cProperties::NamespaceItem_4199 = { { &NamespaceItem_4200.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__5, static_cast<REF ZSerializableBase::*>(&CCutSequenceCommand::m_rReceiver) };
ZDataProperty<ZRTString> cProperties::NamespaceItem_4200 = { { &NamespaceItem_4201.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__16, static_cast<ZRTString ZSerializableBase::*>(&CCutSequenceCommand::m_sReceiver) };
ZDataProperty<ZRTString> cProperties::NamespaceItem_4201 = { { &NamespaceItem_4202.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__16, static_cast<ZRTString ZSerializableBase::*>(&CCutSequenceCommand::m_sZDefineReceiver) };
ZDataProperty<int> cProperties::NamespaceItem_4202 = { { 0, 0, FILTER_LevelFile }, &VirtualTable_DP__7, static_cast<int ZSerializableBase::*>(&CCutSequenceCommand::m_lParameter) };

ZPropertyInfo CCutSequenceShowHide::Info = { &cProperties::NamespaceItem_4204.m_Node, &CCutSequenceEvent::Info, 0 };
ZDataProperty<ZGEOMREF> cProperties::NamespaceItem_4204 = { { &NamespaceItem_4205.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__5, static_cast<REF ZSerializableBase::*>(&CCutSequenceShowHide::m_rObject) };
ZDataProperty<bool> cProperties::NamespaceItem_4205 = { { &NamespaceItem_4206.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__1, static_cast<bool ZSerializableBase::*>(&CCutSequenceShowHide::m_bHide) };
ZDataProperty<ZRTString> cProperties::NamespaceItem_4206 = { { 0, 0, FILTER_LevelFile }, &VirtualTable_DP__16, static_cast<ZRTString ZSerializableBase::*>(&CCutSequenceShowHide::m_sObject) };

ZPropertyInfo CCutsequenceShowSubtitle::Info = { &cProperties::NamespaceItem_4208.m_Node, &CCutSequenceEvent::Info, 0 };
ZDataProperty<ZRTString> cProperties::NamespaceItem_4208 = { { &NamespaceItem_4209.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__16, static_cast<ZRTString ZSerializableBase::*>(&CCutsequenceShowSubtitle::m_sLocalePath) };
ZDataProperty<int> cProperties::NamespaceItem_4209 = { { 0, 0, FILTER_LevelFile }, &VirtualTable_DP__7, static_cast<int ZSerializableBase::*>(&CCutsequenceShowSubtitle::m_iDuration) };

ZPropertyInfo CCutSequenceProxy::Info = { &cProperties::NamespaceItem_4211.m_Node, &ZEventBase::Info, 0 };
ZDataProperty<ZGEOMREF> cProperties::NamespaceItem_4211 = { { 0, 0, FILTER_LevelFile }, &VirtualTable_DP__5, static_cast<REF ZSerializableBase::*>(&CCutSequenceProxy::m_rCutSequence) };

ZPropertyInfo CCutSequenceMove::Info = { &cProperties::NamespaceItem_4213.m_Node, &ZEventBase::Info, 0 };
ZDataProperty<ZGEOMREF> cProperties::NamespaceItem_4213 = { { 0, 0, FILTER_LevelFile }, &VirtualTable_DP__5, static_cast<REF ZSerializableBase::*>(&CCutSequenceMove::m_rCutSequenceZip) };

ZPropertyInfo ZCutSeqDeleteObj::Info = { &cProperties::NamespaceItem_4216.m_Node, &ZEventBase::Info, 0 };
ZDataProperty<bool> cProperties::NamespaceItem_4216 = { { 0, 0, FILTER_LevelFile }, &VirtualTable_DP__1, static_cast<bool ZSerializableBase::*>(&ZCutSeqDeleteObj::m_bDelete) };

ZPropertyInfo CExternCutSequenceCommand::Info = { &cProperties::NamespaceItem_4218.m_Node, &ZEventBase::Info, 0 };
ZDataProperty<ZGEOMREF> cProperties::NamespaceItem_4218 = { { &NamespaceItem_4219.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__5, static_cast<REF ZSerializableBase::*>(&CExternCutSequenceCommand::m_rCutsequenceList) };
ZDataProperty<ZMsg> cProperties::NamespaceItem_4219 = { { &NamespaceItem_4220.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__15, static_cast<ZMSG ZSerializableBase::*>(&CExternCutSequenceCommand::m_msgMessage) };
ZDataProperty<ZGEOMREF> cProperties::NamespaceItem_4220 = { { &NamespaceItem_4221.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__5, static_cast<REF ZSerializableBase::*>(&CExternCutSequenceCommand::m_rReceiver) };
ZDataProperty<ZRTString> cProperties::NamespaceItem_4221 = { { &NamespaceItem_4222.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__16, static_cast<ZRTString ZSerializableBase::*>(&CExternCutSequenceCommand::m_sReceiver) };
ZDataProperty<ZRTString> cProperties::NamespaceItem_4222 = { { &NamespaceItem_4223.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__16, static_cast<ZRTString ZSerializableBase::*>(&CExternCutSequenceCommand::m_sZDefineReceiver) };
ZDataProperty<int> cProperties::NamespaceItem_4223 = { { 0, 0, FILTER_LevelFile }, &VirtualTable_DP__7, static_cast<int ZSerializableBase::*>(&CExternCutSequenceCommand::m_lParameter) };

ZPropertyInfo ZCutSeqBlood::Info = { 0, &ZEventBase::Info, 0 };

ZPropertyInfo ZCutPushSceneOnKeyStart::Info = { &cProperties::NamespaceItem_4227.m_Node, &ZEventBase::Info, 0 };
ZDataProperty<ZRTString> cProperties::NamespaceItem_4227 = { { 0, 0, FILTER_LevelFile }, &VirtualTable_DP__16, static_cast<ZRTString ZSerializableBase::*>(&ZCutPushSceneOnKeyStart::m_szSceneName) };

ZPropertyInfo ZFightController::Info = { &cProperties::NamespaceItem_4232.m_Node, &ZEventBase::Info, 0 };
ZDataProperty<float> cProperties::NamespaceItem_4232 = { { &NamespaceItem_4233.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__11, static_cast<float ZSerializableBase::*>(&ZFightController::m_fTensionCapTime) };
ZDataProperty<ZActorCommunication *> cProperties::NamespaceItem_4233 = { { &NamespaceItem_4234.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__219, static_cast<ZActorCommunication *ZSerializableBase::*>(&ZFightController::pRadio) };
ZDataProperty<int> cProperties::NamespaceItem_4234 = { { &NamespaceItem_4235.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__14, static_cast<int ZSerializableBase::*>(&ZFightController::iNrOfEngagedActors) };
ZDataProperty<float> cProperties::NamespaceItem_4235 = { { 0, 0, FILTER_SavedGame }, &VirtualTable_DP__11, static_cast<float ZSerializableBase::*>(&ZFightController::m_fLastRequestAssistanceTime) };

ZPropertyInfo ZActorCommunication::Info = { &cProperties::NamespaceItem_4238.m_Node, &ZEventBase::Info, 0 };
ZDataProperty<int> cProperties::NamespaceItem_4238 = { { 0, 0, FILTER_SavedGame }, &VirtualTable_DP__14, static_cast<int ZSerializableBase::*>(&ZActorCommunication::m_iNrOfRadioUsers) };

ZPropertyInfo ZParamAnim::Info = { &cProperties::NamespaceItem_4241.m_Node, &ZEventBase::Info, 0 };
ZEnumEntry cProperties::NamespaceItem_4240_eNeutral = { 0, ZParamAnim::eNeutral, "eNeutral" };
ZEnumEntry cProperties::NamespaceItem_4240_eRandom = { &NamespaceItem_4240_eNeutral, ZParamAnim::eRandom, "eRandom" };
ZEnumEntry cProperties::NamespaceItem_4240_eSiblingSharedRandom = { &NamespaceItem_4240_eRandom, ZParamAnim::eSiblingSharedRandom, "eSiblingSharedRandom" };
ZEnumInfo cProperties::NamespaceItem_4240 = { &NamespaceItem_4240_eSiblingSharedRandom, "EPhase", 4 };
ZDataProperty<bool> cProperties::NamespaceItem_4241 = { { &NamespaceItem_4242.m_Node, 0, FILTER_LevelFile | FILTER_SavedGame }, &VirtualTable_DP__1, static_cast<bool ZSerializableBase::*>(&ZParamAnim::m_bDelete) };
ZDataProperty<TIMETYPE> cProperties::NamespaceItem_4242 = { { &NamespaceItem_4243.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__17, static_cast<TIMETYPE ZSerializableBase::*>(&ZParamAnim::m_dPauseTime) };
ZDataProperty<TIMETYPE> cProperties::NamespaceItem_4243 = { { &NamespaceItem_4244.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__17, static_cast<TIMETYPE ZSerializableBase::*>(&ZParamAnim::m_dStartTime) };
ZDataProperty<float> cProperties::NamespaceItem_4244 = { { &NamespaceItem_4245.m_Node, 0, FILTER_LevelFile | FILTER_SavedGame }, &VirtualTable_DP__11, static_cast<float ZSerializableBase::*>(&ZParamAnim::m_fStartFrameTime) };
ZDataProperty<float> cProperties::NamespaceItem_4245 = { { &NamespaceItem_4246.m_Node, 0, FILTER_LevelFile | FILTER_SavedGame }, &VirtualTable_DP__11, static_cast<float ZSerializableBase::*>(&ZParamAnim::m_fEndFrameTime) };
ZDataProperty<ZMsg> cProperties::NamespaceItem_4246 = { { &NamespaceItem_4247.m_Node, 0, FILTER_LevelFile | FILTER_SavedGame }, &VirtualTable_DP__15, static_cast<ZMSG ZSerializableBase::*>(&ZParamAnim::m_msgActivate) };
ZDataProperty<bool> cProperties::NamespaceItem_4247 = { { &NamespaceItem_4248.m_Node, 0, FILTER_LevelFile | FILTER_SavedGame }, &VirtualTable_DP__1, static_cast<bool ZSerializableBase::*>(&ZParamAnim::m_bRunOffScreen) };
ZDataProperty<bool> cProperties::NamespaceItem_4248 = { { &NamespaceItem_4249.m_Node, 0, FILTER_LevelFile | FILTER_SavedGame }, &VirtualTable_DP__1, static_cast<bool ZSerializableBase::*>(&ZParamAnim::m_bLoop) };
ZDataProperty<float> cProperties::NamespaceItem_4249 = { { &NamespaceItem_4250.m_Node, 0, FILTER_LevelFile | FILTER_SavedGame }, &VirtualTable_DP__69, static_cast<float ZSerializableBase::*>(&ZParamAnim::m_fFPS) };
ZEnumProperty cProperties::NamespaceItem_4250 = { { 0, 0, FILTER_LevelFile | FILTER_SavedGame }, &VirtualTable_EP, reinterpret_cast<EnumValue ZSerializableBase::*>(&ZParamAnim::m_Phase), &NamespaceItem_4240 };

ZPropertyInfo ZSlider::Info = { &cProperties::NamespaceItem_4252.m_Node, &ZCONTROL::Info, 0 };
ZDataProperty<int> cProperties::NamespaceItem_4252 = { { &NamespaceItem_4253.m_Node, 0, FILTER_LevelFile | FILTER_SavedGame }, &VirtualTable_DP__7, static_cast<int ZSerializableBase::*>(&ZSlider::m_dwMin) };
ZDataProperty<int> cProperties::NamespaceItem_4253 = { { &NamespaceItem_4254.m_Node, 0, FILTER_LevelFile | FILTER_SavedGame }, &VirtualTable_DP__7, static_cast<int ZSerializableBase::*>(&ZSlider::m_dwMax) };
ZDataProperty<int> cProperties::NamespaceItem_4254 = { { &NamespaceItem_4255.m_Node, 0, FILTER_LevelFile | FILTER_SavedGame }, &VirtualTable_DP__7, static_cast<int ZSerializableBase::*>(&ZSlider::m_dwSteps) };
ZDataProperty<int> cProperties::NamespaceItem_4255 = { { &NamespaceItem_4256.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__7, static_cast<int ZSerializableBase::*>(&ZSlider::m_dwButtonWidth) };
ZDataProperty<float> cProperties::NamespaceItem_4256 = { { &NamespaceItem_4257.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__11, static_cast<float ZSerializableBase::*>(&ZSlider::m_fStepSize) };
ZDataProperty<float> cProperties::NamespaceItem_4257 = { { &NamespaceItem_4258.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__11, static_cast<float ZSerializableBase::*>(&ZSlider::m_fSlidePos) };
ZDataProperty<float> cProperties::NamespaceItem_4258 = { { &NamespaceItem_4259.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__11, static_cast<float ZSerializableBase::*>(&ZSlider::m_fSlideSize) };
ZDataProperty<ZGEOMREF> cProperties::NamespaceItem_4259 = { { &NamespaceItem_4260.m_Node, 0, FILTER_LevelFile | FILTER_SavedGame }, &VirtualTable_DP__5, static_cast<REF ZSerializableBase::*>(&ZSlider::m_rButton) };
ZDataProperty<ZGEOMREF> cProperties::NamespaceItem_4260 = { { &NamespaceItem_4261.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__5, static_cast<REF ZSerializableBase::*>(&ZSlider::m_rBackGround) };
ZDataProperty<REFTAB> cProperties::NamespaceItem_4261 = { { &NamespaceItem_4262.m_Node, 0, FILTER_LevelFile | FILTER_SavedGame }, &VirtualTable_DP__3, static_cast<REFTAB ZSerializableBase::*>(&ZSlider::m_rtExtraText) };
ZDataProperty<float> cProperties::NamespaceItem_4262 = { { &NamespaceItem_4263.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__11, static_cast<float ZSerializableBase::*>(&ZSlider::m_fMousePos) };
ZVirtualProperty<int> cProperties::NamespaceItem_4263 = {
    { 0, 0, FILTER_LevelFile }, &VirtualTable_VP__7,
    static_cast<void (ZSerializableBase::*)(int &)>(&ZSlider::GetWidth),
    static_cast<void (ZSerializableBase::*)(const int &)>(&ZSlider::SetWidth)
};

ZPropertyInfo ZAddResourcesFrontend::Info = { 0, &ZEventBase::Info, 0 };

ZPropertyInfo ZAddResourcesBriefing::Info = { 0, &ZEventBase::Info, 0 };

ZPropertyInfo ZScrollTexture::Info = { 0, &ZEventBase::Info, 0 };

ZPropertyInfo ZSpin::Info = { &cProperties::NamespaceItem_4276.m_Node, &ZEventBase::Info, 0 };
ZDataProperty<float[3]> cProperties::NamespaceItem_4276 = { { &NamespaceItem_4277.m_Node, 0, FILTER_LevelFile | FILTER_SavedGame }, &VirtualTable_DP__12, static_cast<float (ZSerializableBase::*)[3]>(&ZSpin::m_vSpeed) };
ZDataProperty<bool> cProperties::NamespaceItem_4277 = { { &NamespaceItem_4278.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__1, static_cast<bool ZSerializableBase::*>(&ZSpin::m_bSpinDown) };
ZDataProperty<bool> cProperties::NamespaceItem_4278 = { { &NamespaceItem_4279.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__1, static_cast<bool ZSerializableBase::*>(&ZSpin::m_bSpinUp) };
ZDataProperty<bool> cProperties::NamespaceItem_4279 = { { &NamespaceItem_4280.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__1, static_cast<bool ZSerializableBase::*>(&ZSpin::m_bIdioticDesignOfItems) };
ZDataProperty<TIMETYPE> cProperties::NamespaceItem_4280 = { { &NamespaceItem_4281.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__17, static_cast<TIMETYPE ZSerializableBase::*>(&ZSpin::m_fSpinDownBeginTime) };
ZVirtualProperty<bool> cProperties::NamespaceItem_4281 = {
    { 0, 0, FILTER_LevelFile }, &VirtualTable_VP__1,
    static_cast<void (ZSerializableBase::*)(bool &)>(&ZSpin::GetStartSpinning),
    static_cast<void (ZSerializableBase::*)(const bool &)>(&ZSpin::SetStartSpinning)
};

ZPropertyInfo ZSetZDefine::Info = { &cProperties::NamespaceItem_4295.m_Node, &ZEventBase::Info, 0 };
ZDataProperty<bool> cProperties::NamespaceItem_4295 = { { &NamespaceItem_4296.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__1, static_cast<bool ZSerializableBase::*>(&ZSetZDefine::m_bUseParent) };
ZDataProperty<ZRTString> cProperties::NamespaceItem_4296 = { { 0, 0, FILTER_LevelFile }, &VirtualTable_DP__16, static_cast<ZRTString ZSerializableBase::*>(&ZSetZDefine::m_pszOptionalName) };

ZPropertyInfo CRegisterSceneValName::Info = { &cProperties::NamespaceItem_4298.m_Node, &ZEventBase::Info, 0 };
ZVirtualProperty<ZRTString> cProperties::NamespaceItem_4298 = {
    { 0, 0, FILTER_LevelFile }, &VirtualTable_VP__16,
    static_cast<void (ZSerializableBase::*)(ZRTString &)>(&CRegisterSceneValName::GetName),
    static_cast<void (ZSerializableBase::*)(const ZRTString &)>(&CRegisterSceneValName::SetName)
};

ZPropertyInfo CCameraFog::Info = { &cProperties::NamespaceItem_4300.m_Node, &ZEventBase::Info, 0 };
ZDataProperty<ZGEOMREF> cProperties::NamespaceItem_4300 = { { 0, 0, FILTER_LevelFile }, &VirtualTable_DP__5, static_cast<REF ZSerializableBase::*>(&CCameraFog::m_rCamera) };

ZPropertyInfo ZHM3Camera1stPerson::Info = { &cProperties::NamespaceItem_4302.m_Node, &ZHM3CameraBase::Info, 0 };
ZDataProperty<bool> cProperties::NamespaceItem_4302 = { { 0, 0, FILTER_SavedGame }, &VirtualTable_DP__1, static_cast<bool ZSerializableBase::*>(&ZHM3Camera1stPerson::m_bActivated) };

ZPropertyInfo ZMusicLocations::Info = { &cProperties::NamespaceItem_4307.m_Node, &ZEventBase::Info, 0 };
ZDataProperty<REFTAB32> cProperties::NamespaceItem_4307 = { { &NamespaceItem_4308.m_Node, 0, FILTER_LevelFile | FILTER_SavedGame }, &VirtualTable_DP__4, static_cast<REFTAB32 ZSerializableBase::*>(&ZMusicLocations::m_rtRooms) };
ZDataProperty<unsigned int> cProperties::NamespaceItem_4308 = { { &NamespaceItem_4309.m_Node, 0, FILTER_LevelFile | FILTER_SavedGame }, &VirtualTable_DP__6, static_cast<unsigned int ZSerializableBase::*>(&ZMusicLocations::m_lLocationId) };
ZDataProperty<REFTAB *> cProperties::NamespaceItem_4309 = { { &NamespaceItem_4310.m_Node, 0, FILTER_LevelFile | FILTER_SavedGame }, &VirtualTable_DP__36, static_cast<REFTAB *ZSerializableBase::*>(&ZMusicLocations::m_pAreas) };
ZDataProperty<bool> cProperties::NamespaceItem_4310 = { { 0, 0, FILTER_SavedGame }, &VirtualTable_DP__1, static_cast<bool ZSerializableBase::*>(&ZMusicLocations::m_bIsInside) };

ZPropertyInfo ZAdoptVisibility::Info = { &cProperties::NamespaceItem_4312.m_Node, &ZEventBase::Info, 0 };
ZDataProperty<REFTAB32> cProperties::NamespaceItem_4312 = { { 0, 0, FILTER_LevelFile }, &VirtualTable_DP__4, static_cast<REFTAB32 ZSerializableBase::*>(&ZAdoptVisibility::m_rtRooms) };

ZPropertyInfo ZPreviewCamera::Info = { 0, &ZEventBase::Info, 0 };

ZPropertyInfo ZGROUP::Info = { &cProperties::NamespaceItem_4317.m_Node, &ZGEOM::Info, 0 };
ZDataProperty<float> cProperties::NamespaceItem_4317 = { { &NamespaceItem_4320.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__11, static_cast<float ZSerializableBase::*>(&ZGROUP::m_fPFResMultiplier) };
ZVirtualProperty<bool> cProperties::NamespaceItem_4320 = {
    { &NamespaceItem_4321.m_Node, 0, FILTER_LevelFile }, &VirtualTable_VP__1,
    static_cast<void (ZSerializableBase::*)(bool &)>(&ZGROUP::GetLightShinesIn),
    static_cast<void (ZSerializableBase::*)(const bool &)>(&ZGROUP::SetLightShinesIn)
};
ZVirtualProperty<bool> cProperties::NamespaceItem_4321 = {
    { 0, 0, FILTER_LevelFile }, &VirtualTable_VP__1,
    static_cast<void (ZSerializableBase::*)(bool &)>(&ZGROUP::GetLightShinesOut),
    static_cast<void (ZSerializableBase::*)(const bool &)>(&ZGROUP::SetLightShinesOut)
};

ZPropertyInfo ZEditorGroup::Info = { 0, &ZGROUP::Info, 0 };

ZPropertyInfo ZEditorSpline::Info = { &cProperties::NamespaceItem_4326.m_Node, &ZSTDOBJ::Info, 0 };
ZVirtualProperty<ZRawData> cProperties::NamespaceItem_4326 = {
    { &NamespaceItem_4327.m_Node, 0, FILTER_LevelFile | FILTER_SimpleRepack }, &VirtualTable_VP__46,
    static_cast<void (ZSerializableBase::*)(ZRawData &)>(&ZEditorSpline::GetPointData),
    static_cast<void (ZSerializableBase::*)(const ZRawData &)>(&ZEditorSpline::SetPointData)
};
ZVirtualProperty<ZGEOMREF> cProperties::NamespaceItem_4327 = {
    { 0, 0, FILTER_LevelFile }, &VirtualTable_VP__5,
    static_cast<void (ZSerializableBase::*)(REF &)>(&ZEditorSpline::GetDebugObject),
    static_cast<void (ZSerializableBase::*)(const REF &)>(&ZEditorSpline::SetDebugObject)
};

ZPropertyInfo ZCheckInsideRoom::Info = { &cProperties::NamespaceItem_4336.m_Node, &ZEventBase::Info, 0 };
ZDataProperty<REFTAB> cProperties::NamespaceItem_4336 = { { &NamespaceItem_4337.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__3, static_cast<REFTAB ZSerializableBase::*>(&ZCheckInsideRoom::m_rtRooms) };
ZDataProperty<ZGEOMREF> cProperties::NamespaceItem_4337 = { { &NamespaceItem_4338.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__5, static_cast<REF ZSerializableBase::*>(&ZCheckInsideRoom::m_rTrackObj) };
ZDataProperty<REFTAB> cProperties::NamespaceItem_4338 = { { &NamespaceItem_4339.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__3, static_cast<REFTAB ZSerializableBase::*>(&ZCheckInsideRoom::m_rtTargets) };
ZDataProperty<ZMsg> cProperties::NamespaceItem_4339 = { { &NamespaceItem_4340.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__15, static_cast<ZMSG ZSerializableBase::*>(&ZCheckInsideRoom::m_msgEnter) };
ZDataProperty<ZMsg> cProperties::NamespaceItem_4340 = { { &NamespaceItem_4341.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__15, static_cast<ZMSG ZSerializableBase::*>(&ZCheckInsideRoom::m_msgLeave) };
ZDataProperty<ZROOM *> cProperties::NamespaceItem_4341 = { { &NamespaceItem_4342.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__81, static_cast<ZROOM *ZSerializableBase::*>(&ZCheckInsideRoom::m_pOldRoom) };
ZDataProperty<bool> cProperties::NamespaceItem_4342 = { { 0, 0, FILTER_SavedGame }, &VirtualTable_DP__1, static_cast<bool ZSerializableBase::*>(&ZCheckInsideRoom::m_bTrackObjectInMonitoredRoom) };

ZPropertyInfo ZOSD::Info = { &cProperties::NamespaceItem_4346.m_Node, &ZSTDOBJ::Info, 0 };
ZDataProperty<bool> cProperties::NamespaceItem_4346 = { { &NamespaceItem_4347.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__1, static_cast<bool ZSerializableBase::*>(&ZOSD::m_bM13OnlyHealth) };
ZDataProperty<ZGEOMREF> cProperties::NamespaceItem_4347 = { { &NamespaceItem_4348.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__5, static_cast<REF ZSerializableBase::*>(&ZOSD::m_rSubtitles) };
ZDataProperty<ZGEOMREF> cProperties::NamespaceItem_4348 = { { &NamespaceItem_4349.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__5, static_cast<REF ZSerializableBase::*>(&ZOSD::m_rSubtitlesOutline) };
ZDataProperty<ZGEOMREF> cProperties::NamespaceItem_4349 = { { &NamespaceItem_4350.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__5, static_cast<REF ZSerializableBase::*>(&ZOSD::m_rCrosshairs) };
ZDataProperty<float[3]> cProperties::NamespaceItem_4350 = { { &NamespaceItem_4351.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__12, static_cast<float (ZSerializableBase::*)[3]>(&ZOSD::m_pWeaponPos) };
ZDataProperty<float[3]> cProperties::NamespaceItem_4351 = { { &NamespaceItem_4352.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__12, static_cast<float (ZSerializableBase::*)[3]>(&ZOSD::m_pWeaponSymbolPos) };
ZDataProperty<ZGEOMREF> cProperties::NamespaceItem_4352 = { { &NamespaceItem_4353.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__5, static_cast<REF ZSerializableBase::*>(&ZOSD::m_rWeaponDisplay) };
ZDataProperty<bool> cProperties::NamespaceItem_4353 = { { &NamespaceItem_4354.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__1, static_cast<bool ZSerializableBase::*>(&ZOSD::m_bItemPickedUp) };
ZDataProperty<int> cProperties::NamespaceItem_4354 = { { &NamespaceItem_4355.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__224, static_cast<int ZSerializableBase::*>(&ZOSD::m_currentWeaponSID) };
ZDataProperty<ZGEOMREF> cProperties::NamespaceItem_4355 = { { &NamespaceItem_4356.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__5, static_cast<REF ZSerializableBase::*>(&ZOSD::m_rInfoDisplay) };
ZDataProperty<float> cProperties::NamespaceItem_4356 = { { &NamespaceItem_4357.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__11, static_cast<float ZSerializableBase::*>(&ZOSD::m_fCurrentHitpointsFactor) };
ZDataProperty<ZGEOMREF> cProperties::NamespaceItem_4357 = { { &NamespaceItem_4358.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__5, static_cast<REF ZSerializableBase::*>(&ZOSD::m_rHealthFrame) };
ZDataProperty<ZGEOMREF> cProperties::NamespaceItem_4358 = { { &NamespaceItem_4359.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__5, static_cast<REF ZSerializableBase::*>(&ZOSD::m_rCompassMarker) };
ZDataProperty<ZGEOMREF> cProperties::NamespaceItem_4359 = { { &NamespaceItem_4360.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__5, static_cast<REF ZSerializableBase::*>(&ZOSD::m_rNorth) };
ZDataProperty<ZGEOMREF> cProperties::NamespaceItem_4360 = { { &NamespaceItem_4361.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__5, static_cast<REF ZSerializableBase::*>(&ZOSD::m_rSouth) };
ZDataProperty<ZGEOMREF> cProperties::NamespaceItem_4361 = { { &NamespaceItem_4362.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__5, static_cast<REF ZSerializableBase::*>(&ZOSD::m_rEast) };
ZDataProperty<ZGEOMREF> cProperties::NamespaceItem_4362 = { { &NamespaceItem_4363.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__5, static_cast<REF ZSerializableBase::*>(&ZOSD::m_rWest) };
ZDataProperty<ZGEOMREF> cProperties::NamespaceItem_4363 = { { &NamespaceItem_4364.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__5, static_cast<REF ZSerializableBase::*>(&ZOSD::m_rNorthOutline) };
ZDataProperty<ZGEOMREF> cProperties::NamespaceItem_4364 = { { &NamespaceItem_4365.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__5, static_cast<REF ZSerializableBase::*>(&ZOSD::m_rSouthOutline) };
ZDataProperty<ZGEOMREF> cProperties::NamespaceItem_4365 = { { &NamespaceItem_4366.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__5, static_cast<REF ZSerializableBase::*>(&ZOSD::m_rEastOutline) };
ZDataProperty<ZGEOMREF> cProperties::NamespaceItem_4366 = { { &NamespaceItem_4367.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__5, static_cast<REF ZSerializableBase::*>(&ZOSD::m_rWestOutline) };
ZDataProperty<bool> cProperties::NamespaceItem_4367 = { { &NamespaceItem_4368.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__1, static_cast<bool ZSerializableBase::*>(&ZOSD::m_bClampTension) };
ZDataProperty<float> cProperties::NamespaceItem_4368 = { { &NamespaceItem_4369.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__11, static_cast<float ZSerializableBase::*>(&ZOSD::m_fCurrentTense) };
ZDataProperty<float> cProperties::NamespaceItem_4369 = { { &NamespaceItem_4370.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__11, static_cast<float ZSerializableBase::*>(&ZOSD::m_fTenseGoal) };
ZDataProperty<bool> cProperties::NamespaceItem_4370 = { { &NamespaceItem_4371.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__1, static_cast<bool ZSerializableBase::*>(&ZOSD::m_bDecayTension) };
ZDataProperty<float> cProperties::NamespaceItem_4371 = { { &NamespaceItem_4372.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__11, static_cast<float ZSerializableBase::*>(&ZOSD::m_fDisguiseValueGoal) };
ZDataProperty<float> cProperties::NamespaceItem_4372 = { { &NamespaceItem_4373.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__11, static_cast<float ZSerializableBase::*>(&ZOSD::m_fCurrentDisguiseValue) };
ZDataProperty<float> cProperties::NamespaceItem_4373 = { { &NamespaceItem_4374.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__11, static_cast<float ZSerializableBase::*>(&ZOSD::m_fVisibilityValueGoal) };
ZDataProperty<float> cProperties::NamespaceItem_4374 = { { &NamespaceItem_4375.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__11, static_cast<float ZSerializableBase::*>(&ZOSD::m_fCurrentVisibilityValue) };
ZDataProperty<ZGEOMREF> cProperties::NamespaceItem_4375 = { { &NamespaceItem_4376.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__5, static_cast<REF ZSerializableBase::*>(&ZOSD::m_rMap) };
ZDataProperty<ZGEOMREF> cProperties::NamespaceItem_4376 = { { &NamespaceItem_4377.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__5, static_cast<REF ZSerializableBase::*>(&ZOSD::m_rCheatsMenu) };
ZDataProperty<ZGEOMREF> cProperties::NamespaceItem_4377 = { { &NamespaceItem_4378.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__5, static_cast<REF ZSerializableBase::*>(&ZOSD::m_rPickupMenu) };
ZDataProperty<ZGEOMREF> cProperties::NamespaceItem_4378 = { { &NamespaceItem_4379.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__5, static_cast<REF ZSerializableBase::*>(&ZOSD::m_rDropDisplay) };
ZDataProperty<ZGEOMREF> cProperties::NamespaceItem_4379 = { { &NamespaceItem_4380.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__5, static_cast<REF ZSerializableBase::*>(&ZOSD::m_rActionMenu) };
ZDataProperty<ZGEOMREF> cProperties::NamespaceItem_4380 = { { &NamespaceItem_4381.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__5, static_cast<REF ZSerializableBase::*>(&ZOSD::m_rContainerMenu) };
ZDataProperty<ZSDOwner> cProperties::NamespaceItem_4381 = { { &NamespaceItem_4382.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__19, static_cast<ZSDOwner ZSerializableBase::*>(&ZOSD::m_SoundDef) };
ZDataProperty<unsigned int[128]> cProperties::NamespaceItem_4382 = { { 0, 0, FILTER_LevelFile }, &VirtualTable_DP__192, static_cast<unsigned int (ZSerializableBase::*)[128]>(&ZOSD::m_aiTextureIds) };

ZPropertyInfo ZSelectNotify::Info = { &cProperties::NamespaceItem_4398.m_Node, &ZEventBase::Info, 0 };
ZDataProperty<int> cProperties::NamespaceItem_4398 = { { &NamespaceItem_4399.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__7, static_cast<int ZSerializableBase::*>(&ZSelectNotify::m_lCurSelectNr) };
ZDataProperty<ZGEOMREF> cProperties::NamespaceItem_4399 = { { 0, 0, FILTER_SavedGame }, &VirtualTable_DP__5, static_cast<REF ZSerializableBase::*>(&ZSelectNotify::m_rCurSel) };

ZPropertyInfo ZTriangleList::Info = { 0, &ZSTDOBJ::Info, 0 };

ZPropertyInfo ZSoundLimiter::Info = { &cProperties::NamespaceItem_4414.m_Node, &ZEventBase::Info, 0 };
ZDataProperty<REFTAB *> cProperties::NamespaceItem_4414 = { { &NamespaceItem_4415.m_Node, 0, FILTER_LevelFile | FILTER_SavedGame }, &VirtualTable_DP__36, static_cast<REFTAB *ZSerializableBase::*>(&ZSoundLimiter::m_rPlayList) };
ZDataProperty<REFTAB *> cProperties::NamespaceItem_4415 = { { &NamespaceItem_4416.m_Node, 0, FILTER_LevelFile | FILTER_SavedGame }, &VirtualTable_DP__36, static_cast<REFTAB *ZSerializableBase::*>(&ZSoundLimiter::m_rSilenceList) };
ZDataProperty<bool> cProperties::NamespaceItem_4416 = { { 0, 0, FILTER_LevelFile | FILTER_SavedGame }, &VirtualTable_DP__1, static_cast<bool ZSerializableBase::*>(&ZSoundLimiter::m_bDisableSoundGraph) };

ZPropertyInfo ZSoundLimiterFade::Info = { &cProperties::NamespaceItem_4418.m_Node, &ZEventBase::Info, 0 };
ZDataProperty<REFTAB *> cProperties::NamespaceItem_4418 = { { &NamespaceItem_4419.m_Node, 0, FILTER_LevelFile | FILTER_SavedGame }, &VirtualTable_DP__36, static_cast<REFTAB *ZSerializableBase::*>(&ZSoundLimiterFade::m_rPlayList) };
ZDataProperty<REFTAB *> cProperties::NamespaceItem_4419 = { { &NamespaceItem_4420.m_Node, 0, FILTER_LevelFile | FILTER_SavedGame }, &VirtualTable_DP__36, static_cast<REFTAB *ZSerializableBase::*>(&ZSoundLimiterFade::m_rSilenceList) };
ZDataProperty<float> cProperties::NamespaceItem_4420 = { { &NamespaceItem_4421.m_Node, 0, FILTER_LevelFile | FILTER_SavedGame }, &VirtualTable_DP__11, static_cast<float ZSerializableBase::*>(&ZSoundLimiterFade::m_fFadeInTime) };
ZDataProperty<float> cProperties::NamespaceItem_4421 = { { &NamespaceItem_4422.m_Node, 0, FILTER_LevelFile | FILTER_SavedGame }, &VirtualTable_DP__11, static_cast<float ZSerializableBase::*>(&ZSoundLimiterFade::m_fFadeOutTime) };
ZDataProperty<bool> cProperties::NamespaceItem_4422 = { { &NamespaceItem_4423.m_Node, 0, FILTER_LevelFile | FILTER_SavedGame }, &VirtualTable_DP__1, static_cast<bool ZSerializableBase::*>(&ZSoundLimiterFade::m_bUseHm3Hack) };
ZDataProperty<float> cProperties::NamespaceItem_4423 = { { &NamespaceItem_4424.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__11, static_cast<float ZSerializableBase::*>(&ZSoundLimiterFade::m_fVolume) };
ZDataProperty<bool> cProperties::NamespaceItem_4424 = { { &NamespaceItem_4425.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__1, static_cast<bool ZSerializableBase::*>(&ZSoundLimiterFade::m_bResultLast) };
ZDataProperty<bool> cProperties::NamespaceItem_4425 = { { &NamespaceItem_4426.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__1, static_cast<bool ZSerializableBase::*>(&ZSoundLimiterFade::m_bRunning) };
ZDataProperty<bool> cProperties::NamespaceItem_4426 = { { &NamespaceItem_4427.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__1, static_cast<bool ZSerializableBase::*>(&ZSoundLimiterFade::m_bRoomBasedOnly) };
ZDataProperty<bool> cProperties::NamespaceItem_4427 = { { &NamespaceItem_4428.m_Node, 0, FILTER_LevelFile | FILTER_SavedGame }, &VirtualTable_DP__1, static_cast<bool ZSerializableBase::*>(&ZSoundLimiterFade::m_bDisableSoundGraph) };
ZDataProperty<ZROOM *> cProperties::NamespaceItem_4428 = { { &NamespaceItem_4429.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__81, static_cast<ZROOM *ZSerializableBase::*>(&ZSoundLimiterFade::m_pRoom) };
ZDataProperty<ZROOM *> cProperties::NamespaceItem_4429 = { { 0, 0, FILTER_SavedGame }, &VirtualTable_DP__81, static_cast<ZROOM *ZSerializableBase::*>(&ZSoundLimiterFade::m_pLastRoom) };

ZPropertyInfo ZCheckDistance::Info = { &cProperties::NamespaceItem_4442.m_Node, &ZEventBase::Info, 0 };
ZDataProperty<REFTAB> cProperties::NamespaceItem_4442 = { { &NamespaceItem_4443.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__3, static_cast<REFTAB ZSerializableBase::*>(&ZCheckDistance::m_TrackedObjects) };
ZDataProperty<float> cProperties::NamespaceItem_4443 = { { &NamespaceItem_4444.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__11, static_cast<float ZSerializableBase::*>(&ZCheckDistance::m_fXZDistance) };
ZDataProperty<float> cProperties::NamespaceItem_4444 = { { &NamespaceItem_4445.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__11, static_cast<float ZSerializableBase::*>(&ZCheckDistance::m_fYDistance) };
ZDataProperty<int> cProperties::NamespaceItem_4445 = { { &NamespaceItem_4446.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__7, static_cast<int ZSerializableBase::*>(&ZCheckDistance::m_nInside) };
ZDataProperty<bool> cProperties::NamespaceItem_4446 = { { 0, 0, FILTER_SavedGame }, &VirtualTable_DP__1, static_cast<bool ZSerializableBase::*>(&ZCheckDistance::m_bActive) };

ZPropertyInfo CRigidBody::Info = { &cProperties::NamespaceItem_4454.m_Node, &ZEventBase::Info, 0 };
ZDataProperty<float[9]> cProperties::NamespaceItem_4454 = { { &NamespaceItem_4455.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__30, static_cast<float (ZSerializableBase::*)[9]>(&CRigidBody::m_QMat) };
ZDataProperty<float[3]> cProperties::NamespaceItem_4455 = { { &NamespaceItem_4456.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__12, static_cast<float (ZSerializableBase::*)[3]>(&CRigidBody::m_QPos) };
ZDataProperty<float[3]> cProperties::NamespaceItem_4456 = { { &NamespaceItem_4457.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__12, static_cast<float (ZSerializableBase::*)[3]>(&CRigidBody::m_OldPos) };
ZDataProperty<unsigned short> cProperties::NamespaceItem_4457 = { { &NamespaceItem_4458.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__140, static_cast<unsigned short ZSerializableBase::*>(&CRigidBody::m_nTimeOut) };
ZDataProperty<float> cProperties::NamespaceItem_4458 = { { &NamespaceItem_4459.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__11, static_cast<float ZSerializableBase::*>(&CRigidBody::m_fThreshold) };
ZDataProperty<float> cProperties::NamespaceItem_4459 = { { &NamespaceItem_4460.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__11, static_cast<float ZSerializableBase::*>(&CRigidBody::m_fLastNrg) };
ZDataProperty<TIMETYPE> cProperties::NamespaceItem_4460 = { { &NamespaceItem_4461.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__17, static_cast<TIMETYPE ZSerializableBase::*>(&CRigidBody::m_fLastHitTime) };
ZDataProperty<unsigned short> cProperties::NamespaceItem_4461 = { { &NamespaceItem_4462.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__140, static_cast<unsigned short ZSerializableBase::*>(&CRigidBody::m_iImpactNum) };
ZVirtualProperty<bool> cProperties::NamespaceItem_4462 = {
    { &NamespaceItem_4463.m_Node, 0, FILTER_LevelFile }, &VirtualTable_VP__1,
    static_cast<void (ZSerializableBase::*)(bool &)>(&CRigidBody::GetRemoveAfterUse),
    static_cast<void (ZSerializableBase::*)(const bool &)>(&CRigidBody::SetRemoveAfterUse)
};
ZDataProperty<ZAUDIOREF> cProperties::NamespaceItem_4463 = { { &NamespaceItem_4464.m_Node, 0, FILTER_LevelFile | FILTER_SavedGame }, &VirtualTable_DP__22, static_cast<uint32 ZSerializableBase::*>(&CRigidBody::m_rMaterial) };
ZVirtualProperty<bool> cProperties::NamespaceItem_4464 = {
    { &NamespaceItem_4466.m_Node, 0, FILTER_LevelFile }, &VirtualTable_VP__1,
    static_cast<void (ZSerializableBase::*)(bool &)>(&CRigidBody::GetFrozen),
    static_cast<void (ZSerializableBase::*)(const bool &)>(&CRigidBody::SetFrozen)
};
ZDataProperty<unsigned char> cProperties::NamespaceItem_4466 = { { &NamespaceItem_4467.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__35, static_cast<unsigned char ZSerializableBase::*>(&CRigidBody::m_Status) };
ZDataProperty<ZGEOMREF> cProperties::NamespaceItem_4467 = { { &NamespaceItem_4468.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__5, static_cast<REF ZSerializableBase::*>(&CRigidBody::m_rContainingElevator) };
ZDataProperty<bool> cProperties::NamespaceItem_4468 = { { 0, 0, FILTER_SavedGame }, &VirtualTable_DP__1, static_cast<bool ZSerializableBase::*>(&CRigidBody::m_bDoNotAddSoundEvent) };

ZPropertyInfo ZHM3CameraBase::Info = { &cProperties::NamespaceItem_4477.m_Node, &RTP::cBase::Info, 0 };
ZDataProperty<float[3]> cProperties::NamespaceItem_4477 = { { &NamespaceItem_4478.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__12, static_cast<float (ZSerializableBase::*)[3]>(&ZHM3CameraBase::m_vPoseOffset) };
ZDataProperty<float> cProperties::NamespaceItem_4478 = { { &NamespaceItem_4479.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__11, static_cast<float ZSerializableBase::*>(static_cast<float ZHM3CameraBase::*>(&ZHM3CameraBase::m_fAngleYaw)) };
ZDataProperty<float> cProperties::NamespaceItem_4479 = { { &NamespaceItem_4480.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__11, static_cast<float ZSerializableBase::*>(static_cast<float ZHM3CameraBase::*>(&ZHM3CameraBase::m_fAnglePitch)) };
ZDataProperty<float> cProperties::NamespaceItem_4480 = { { 0, 0, FILTER_SavedGame }, &VirtualTable_DP__11, static_cast<float ZSerializableBase::*>(static_cast<float ZHM3CameraBase::*>(&ZHM3CameraBase::m_fAngleRoll)) };

ZPropertyInfo ZSpriteCreator::Info = { &cProperties::NamespaceItem_4488.m_Node, &ZSTDOBJ::Info, 0 };
ZDataProperty<unsigned int[128]> cProperties::NamespaceItem_4488 = { { 0, 0, FILTER_LevelFile }, &VirtualTable_DP__192, static_cast<unsigned int (ZSerializableBase::*)[128]>(&ZSpriteCreator::m_aiTextureIds) };

ZPropertyInfo ZHM3CameraPositional::Info = { &cProperties::NamespaceItem_4492.m_Node, &ZHM3CameraBase::Info, 0 };
ZDataProperty<ZGEOM *> cProperties::NamespaceItem_4492 = { { &NamespaceItem_4493.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__18, static_cast<ZGEOM *ZSerializableBase::*>(&ZHM3CameraPositional::m_pPositionGeom) };
ZDataProperty<ZGEOM *> cProperties::NamespaceItem_4493 = { { &NamespaceItem_4494.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__18, static_cast<ZGEOM *ZSerializableBase::*>(&ZHM3CameraPositional::m_pFocusGeom) };
ZDataProperty<int> cProperties::NamespaceItem_4494 = { { &NamespaceItem_4495.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__7, static_cast<int ZSerializableBase::*>(&ZHM3CameraPositional::m_iBoneId) };
ZDataProperty<float[3]> cProperties::NamespaceItem_4495 = { { &NamespaceItem_4496.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__12, static_cast<float (ZSerializableBase::*)[3]>(&ZHM3CameraPositional::m_vPosition) };
ZDataProperty<float[3]> cProperties::NamespaceItem_4496 = { { &NamespaceItem_4497.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__12, static_cast<float (ZSerializableBase::*)[3]>(&ZHM3CameraPositional::m_vFocus) };
ZDataProperty<float[9]> cProperties::NamespaceItem_4497 = { { &NamespaceItem_4498.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__30, static_cast<float (ZSerializableBase::*)[9]>(&ZHM3CameraPositional::m_mCameraOld) };
ZDataProperty<float[3]> cProperties::NamespaceItem_4498 = { { &NamespaceItem_4499.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__12, static_cast<float (ZSerializableBase::*)[3]>(&ZHM3CameraPositional::m_vCameraOld) };
ZDataProperty<ZHM3CameraSpring> cProperties::NamespaceItem_4499 = { { &NamespaceItem_4500.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__169, static_cast<ZHM3CameraSpring ZSerializableBase::*>(&ZHM3CameraPositional::m_CamSpring) };
ZDataProperty<ZHM3CameraColi> cProperties::NamespaceItem_4500 = { { &NamespaceItem_4501.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__168, static_cast<ZHM3CameraColi ZSerializableBase::*>(&ZHM3CameraPositional::m_CamColi) };
ZDataProperty<bool> cProperties::NamespaceItem_4501 = { { &NamespaceItem_4502.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__1, static_cast<bool ZSerializableBase::*>(&ZHM3CameraPositional::m_bCameraActive) };
ZDataProperty<bool> cProperties::NamespaceItem_4502 = { { 0, 0, FILTER_SavedGame }, &VirtualTable_DP__1, static_cast<bool ZSerializableBase::*>(&ZHM3CameraPositional::m_bColiActive) };

ZPropertyInfo ZMovementBase::Info = { &cProperties::NamespaceItem_4508.m_Node, &RTP::cBase::Info, 0 };
ZDataProperty<float[9]> cProperties::NamespaceItem_4508 = { { &NamespaceItem_4509.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__30, static_cast<float (ZSerializableBase::*)[9]>(&ZMovementBase::m_mGroundMovement) };
ZDataProperty<float[3]> cProperties::NamespaceItem_4509 = { { &NamespaceItem_4510.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__12, static_cast<float (ZSerializableBase::*)[3]>(&ZMovementBase::m_vGroundMovement) };
ZDataProperty<float> cProperties::NamespaceItem_4510 = { { &NamespaceItem_4511.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__11, static_cast<float ZSerializableBase::*>(&ZMovementBase::m_fGroundMovementLastFrame) };
ZDataProperty<ZPlayer *> cProperties::NamespaceItem_4511 = { { &NamespaceItem_4512.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__225, static_cast<ZPlayer *ZSerializableBase::*>(&ZMovementBase::m_pPlayer) };
ZDataProperty<float> cProperties::NamespaceItem_4512 = { { &NamespaceItem_4513.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__11, static_cast<float ZSerializableBase::*>(&ZMovementBase::m_fAnimPrc) };
ZDataProperty<unsigned int> cProperties::NamespaceItem_4513 = { { &NamespaceItem_4514.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__6, static_cast<unsigned int ZSerializableBase::*>(&ZMovementBase::m_lType) };
ZDataProperty<float> cProperties::NamespaceItem_4514 = { { &NamespaceItem_4515.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__11, static_cast<float ZSerializableBase::*>(&ZMovementBase::m_fFrameTime) };
ZDataProperty<float> cProperties::NamespaceItem_4515 = { { &NamespaceItem_4516.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__11, static_cast<float ZSerializableBase::*>(&ZMovementBase::m_fDeltaFrameTime) };
ZDataProperty<bool> cProperties::NamespaceItem_4516 = { { 0, 0, FILTER_SavedGame }, &VirtualTable_DP__1, static_cast<bool ZSerializableBase::*>(&ZMovementBase::m_bPushOut) };

ZPropertyInfo ZMovementStand::Info = { 0, &ZMovementBase::Info, 0 };

ZPropertyInfo ZMovementBaseMove::Info = { &cProperties::NamespaceItem_4519.m_Node, &ZMovementBase::Info, 0 };
ZDataProperty<TIMETYPE> cProperties::NamespaceItem_4519 = { { 0, 0, FILTER_SavedGame }, &VirtualTable_DP__17, static_cast<TIMETYPE ZSerializableBase::*>(&ZMovementBaseMove::m_ttRemoveControlTime) };

ZPropertyInfo ZMovementGuide::Info = { &cProperties::NamespaceItem_4521.m_Node, &ZMovementBaseMove::Info, 0 };
ZDataProperty<float> cProperties::NamespaceItem_4521 = { { &NamespaceItem_4522.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__11, static_cast<float ZSerializableBase::*>(&ZMovementGuide::m_fActiveGuideTime) };
ZDataProperty<ZSHAPE *> cProperties::NamespaceItem_4522 = { { &NamespaceItem_4523.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__226, static_cast<ZSHAPE *ZSerializableBase::*>(&ZMovementGuide::m_pActiveGuide) };
ZDataProperty<ZLIST *> cProperties::NamespaceItem_4523 = { { &NamespaceItem_4524.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__65, static_cast<ZLIST *ZSerializableBase::*>(&ZMovementGuide::m_pGuideList) };
ZDataProperty<float[3]> cProperties::NamespaceItem_4524 = { { &NamespaceItem_4525.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__12, static_cast<float (ZSerializableBase::*)[3]>(&ZMovementGuide::m_vLadderTop) };
ZDataProperty<float[3]> cProperties::NamespaceItem_4525 = { { &NamespaceItem_4526.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__12, static_cast<float (ZSerializableBase::*)[3]>(&ZMovementGuide::m_vOffset) };
ZDataProperty<float> cProperties::NamespaceItem_4526 = { { &NamespaceItem_4527.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__11, static_cast<float ZSerializableBase::*>(&ZMovementGuide::m_fLadderAnimPrc) };
ZDataProperty<bool> cProperties::NamespaceItem_4527 = { { &NamespaceItem_4528.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__1, static_cast<bool ZSerializableBase::*>(&ZMovementGuide::m_bOnLadder) };
ZDataProperty<bool> cProperties::NamespaceItem_4528 = { { &NamespaceItem_4529.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__1, static_cast<bool ZSerializableBase::*>(&ZMovementGuide::m_bTurnOnExitRunning) };
ZDataProperty<float[3]> cProperties::NamespaceItem_4529 = { { &NamespaceItem_4530.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__12, static_cast<float (ZSerializableBase::*)[3]>(&ZMovementGuide::m_vForward) };
ZDataProperty<bool> cProperties::NamespaceItem_4530 = { { &NamespaceItem_4531.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__1, static_cast<bool ZSerializableBase::*>(&ZMovementGuide::m_bLeftAsForward) };
ZDataProperty<bool> cProperties::NamespaceItem_4531 = { { &NamespaceItem_4532.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__1, static_cast<bool ZSerializableBase::*>(&ZMovementGuide::m_bRightAsForward) };
ZDataProperty<bool> cProperties::NamespaceItem_4532 = { { &NamespaceItem_4533.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__1, static_cast<bool ZSerializableBase::*>(&ZMovementGuide::m_bClimbOut) };
ZDataProperty<bool> cProperties::NamespaceItem_4533 = { { 0, 0, FILTER_SavedGame }, &VirtualTable_DP__1, static_cast<bool ZSerializableBase::*>(&ZMovementGuide::m_bRewersed) };

ZPropertyInfo ZMovementAnimation::Info = { &cProperties::NamespaceItem_4535.m_Node, &ZMovementBase::Info, 0 };
ZDataProperty<bool> cProperties::NamespaceItem_4535 = { { 0, 0, FILTER_SavedGame }, &VirtualTable_DP__1, static_cast<bool ZSerializableBase::*>(&ZMovementAnimation::m_bCollision) };

ZPropertyInfo ZCollisionDamage::Info = { &cProperties::NamespaceItem_4538.m_Node, &ZEventBase::Info, 0 };
ZDataProperty<float> cProperties::NamespaceItem_4538 = { { &NamespaceItem_4539.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__11, static_cast<float ZSerializableBase::*>(&ZCollisionDamage::m_fBaseDamage) };
ZDataProperty<float> cProperties::NamespaceItem_4539 = { { &NamespaceItem_4540.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__11, static_cast<float ZSerializableBase::*>(&ZCollisionDamage::m_fSpeedDamage) };
ZDataProperty<bool> cProperties::NamespaceItem_4540 = { { 0, 0, FILTER_LevelFile }, &VirtualTable_DP__1, static_cast<bool ZSerializableBase::*>(&ZCollisionDamage::m_bStartActivated) };

ZPropertyInfo ZHM3CameraEventCameraClass::Info = { &cProperties::NamespaceItem_4545.m_Node, &ZHM3CameraClass::Info, 0 };
ZDataProperty<bool> cProperties::NamespaceItem_4545 = { { &NamespaceItem_4546.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__1, static_cast<bool ZSerializableBase::*>(&ZHM3CameraEventCameraClass::m_bActive) };
ZDataProperty<bool> cProperties::NamespaceItem_4546 = { { &NamespaceItem_4547.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__1, static_cast<bool ZSerializableBase::*>(&ZHM3CameraEventCameraClass::m_bEnabled) };
ZDataProperty<int> cProperties::NamespaceItem_4547 = { { &NamespaceItem_4548.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__7, static_cast<int ZSerializableBase::*>(&ZHM3CameraEventCameraClass::m_iEventId) };
ZDataProperty<unsigned int[4]> cProperties::NamespaceItem_4548 = { { &NamespaceItem_4549.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__29, static_cast<unsigned int (ZSerializableBase::*)[4]>(&ZHM3CameraEventCameraClass::m_ViewPort) };
ZDataProperty<TIMETYPE> cProperties::NamespaceItem_4549 = { { &NamespaceItem_4550.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__17, static_cast<TIMETYPE ZSerializableBase::*>(&ZHM3CameraEventCameraClass::m_ttActivateTime) };
ZDataProperty<TIMETYPE> cProperties::NamespaceItem_4550 = { { &NamespaceItem_4551.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__17, static_cast<TIMETYPE ZSerializableBase::*>(&ZHM3CameraEventCameraClass::m_ttDeactivateTime) };
ZDataProperty<float> cProperties::NamespaceItem_4551 = { { &NamespaceItem_4552.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__11, static_cast<float ZSerializableBase::*>(&ZHM3CameraEventCameraClass::m_fCurrentDist) };
ZDataProperty<float> cProperties::NamespaceItem_4552 = { { &NamespaceItem_4553.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__11, static_cast<float ZSerializableBase::*>(&ZHM3CameraEventCameraClass::m_fXMinVal) };
ZDataProperty<float> cProperties::NamespaceItem_4553 = { { &NamespaceItem_4554.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__11, static_cast<float ZSerializableBase::*>(&ZHM3CameraEventCameraClass::m_fYMinVal) };
ZDataProperty<float> cProperties::NamespaceItem_4554 = { { &NamespaceItem_4555.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__11, static_cast<float ZSerializableBase::*>(&ZHM3CameraEventCameraClass::m_fXMaxVal) };
ZDataProperty<float> cProperties::NamespaceItem_4555 = { { &NamespaceItem_4556.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__11, static_cast<float ZSerializableBase::*>(&ZHM3CameraEventCameraClass::m_fYMaxVal) };
ZDataProperty<float> cProperties::NamespaceItem_4556 = { { &NamespaceItem_4557.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__11, static_cast<float ZSerializableBase::*>(&ZHM3CameraEventCameraClass::m_fPrc) };
ZDataProperty<bool> cProperties::NamespaceItem_4557 = { { &NamespaceItem_4558.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__1, static_cast<bool ZSerializableBase::*>(&ZHM3CameraEventCameraClass::m_bSecOverlay) };
ZDataProperty<unsigned int[4]> cProperties::NamespaceItem_4558 = { { &NamespaceItem_4559.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__29, static_cast<unsigned int (ZSerializableBase::*)[4]>(&ZHM3CameraEventCameraClass::mScissor) };
ZVirtualProperty<ZGEOMREF> cProperties::NamespaceItem_4559 = {
    { 0, 0, FILTER_LevelFile }, &VirtualTable_VP__5,
    static_cast<void (ZSerializableBase::*)(REF &)>(&ZHM3CameraEventCameraClass::GetOverlayCamera),
    static_cast<void (ZSerializableBase::*)(const REF &)>(&ZHM3CameraEventCameraClass::SetOverlayCamera)
};

ZPropertyInfo ZWINDOW::Info = { &cProperties::NamespaceItem_4561.m_Node, &ZWINGROUP::Info, 0 };
ZDataProperty<ZGEOMREF> cProperties::NamespaceItem_4561 = { { &NamespaceItem_4562.m_Node, 0, FILTER_LevelFile }, &VirtualTable_DP__5, static_cast<REF ZSerializableBase::*>(&ZWINDOW::m_rDefaultFocus) };
ZDataProperty<ZGEOMREF> cProperties::NamespaceItem_4562 = { { 0, 0, FILTER_LevelFile }, &VirtualTable_DP__5, static_cast<REF ZSerializableBase::*>(&ZWINDOW::m_rWindows) };

ZPropertyInfo ZSoundSplineFollow::Info = { &cProperties::NamespaceItem_4578.m_Node, &ZEventBase::Info, 0 };
ZEnumEntry cProperties::NamespaceItem_4577_LOOPING = { 0, ZSoundSplineFollow::LOOPING, "LOOPING" };
ZEnumEntry cProperties::NamespaceItem_4577_PINGPONG = { &NamespaceItem_4577_LOOPING, ZSoundSplineFollow::PINGPONG, "PINGPONG" };
ZEnumEntry cProperties::NamespaceItem_4577_RANDOM = { &NamespaceItem_4577_PINGPONG, ZSoundSplineFollow::RANDOM, "RANDOM" };
ZEnumEntry cProperties::NamespaceItem_4577_RANDOM_AND_MOVE = { &NamespaceItem_4577_RANDOM, ZSoundSplineFollow::RANDOM_AND_MOVE, "RANDOM_AND_MOVE" };
ZEnumInfo cProperties::NamespaceItem_4577 = { &NamespaceItem_4577_RANDOM_AND_MOVE, "eType", 4 };
ZDataProperty<ZGEOMREF> cProperties::NamespaceItem_4578 = { { &NamespaceItem_4579.m_Node, 0, FILTER_LevelFile | FILTER_SavedGame }, &VirtualTable_DP__5, static_cast<REF ZSerializableBase::*>(&ZSoundSplineFollow::m_rPath) };
ZEnumProperty cProperties::NamespaceItem_4579 = { { &NamespaceItem_4580.m_Node, 0, FILTER_LevelFile | FILTER_SavedGame }, &VirtualTable_EP, reinterpret_cast<EnumValue ZSerializableBase::*>(&ZSoundSplineFollow::m_eType), &NamespaceItem_4577 };
ZDataProperty<float> cProperties::NamespaceItem_4580 = { { &NamespaceItem_4581.m_Node, 0, FILTER_LevelFile | FILTER_SavedGame }, &VirtualTable_DP__11, static_cast<float ZSerializableBase::*>(&ZSoundSplineFollow::m_fSpeed) };
ZDataProperty<int> cProperties::NamespaceItem_4581 = { { &NamespaceItem_4582.m_Node, 0, FILTER_LevelFile | FILTER_SavedGame }, &VirtualTable_DP__7, static_cast<int ZSerializableBase::*>(&ZSoundSplineFollow::m_lPoints) };
ZDataProperty<bool> cProperties::NamespaceItem_4582 = { { 0, 0, FILTER_LevelFile | FILTER_SavedGame }, &VirtualTable_DP__1, static_cast<bool ZSerializableBase::*>(&ZSoundSplineFollow::m_bMoveVirtual) };

ZPropertyInfo ZCheckVisible::Info = { &cProperties::NamespaceItem_4610.m_Node, &ZEventBase::Info, 0 };
ZDataProperty<float> cProperties::NamespaceItem_4610 = { { &NamespaceItem_4611.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__11, static_cast<float ZSerializableBase::*>(&ZCheckVisible::m_fVisionDistMultiplier) };
ZDataProperty<unsigned int> cProperties::NamespaceItem_4611 = { { &NamespaceItem_4612.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__6, static_cast<unsigned int ZSerializableBase::*>(&ZCheckVisible::m_iNumSeers) };
ZDataProperty<unsigned int> cProperties::NamespaceItem_4612 = { { &NamespaceItem_4613.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__6, static_cast<unsigned int ZSerializableBase::*>(&ZCheckVisible::m_iNumSeeables) };
ZDataProperty<short> cProperties::NamespaceItem_4613 = { { &NamespaceItem_4614.m_Node, 0, FILTER_SavedGame }, &VirtualTable_DP__13, static_cast<short ZSerializableBase::*>(&ZCheckVisible::m_iHighestSeeableDecalID) };
ZDataProperty<float> cProperties::NamespaceItem_4614 = { { 0, 0, FILTER_SavedGame }, &VirtualTable_DP__11, static_cast<float ZSerializableBase::*>(&ZCheckVisible::m_fDeltaTimeFraction) };
