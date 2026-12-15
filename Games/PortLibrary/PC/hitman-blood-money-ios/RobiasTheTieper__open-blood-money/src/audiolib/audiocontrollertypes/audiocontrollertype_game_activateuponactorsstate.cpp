#include "audiolib/audiocontrollertypes/audiocontrollertype_game_activateuponactorsstate.h"
#include "engine/audio/soundengine/sound.h"
#include "engine/geomsbase/zroom.h"
#include "engine/geomsbase/zgeom.h"
#include "engine/zstdlib/zbasegeom.h"
#include "engine/zstdlib/reftab.h"
#include "engine/system/poolallocreftab.h"
#include "engine/geomsextend/zactor.h"

// 0x0023a710: ZAudioControllerType<(ZAudioControllerTypes::EType)16>::ZPacked::IsActivatable (516 bytes)
bool ZAudioControllerType<ZAudioControllerTypes::Game_ActivateUponActorsState>::ZPacked::IsActivatable(ZROOM *_pRoom) const {
    if (_pRoom) {
        int iNumMatching = 0;
        ZPoolAllocRefTab *pGeoms = _pRoom->m_pDynamicGeoms;
        if (pGeoms) {
            RefRun RRun;
            pGeoms->RunInitNxtRef(&RRun);
            REF Ref = pGeoms->RunNxtRef(&RRun);
            while (RRun._RunPtr) {
                ZGEOM *pGeom = reinterpret_cast<ZBaseGeom *>(Ref)->m_pExtraGeom;
                ZActor *pActor = 0;
                if (IsGeomType<ZGROUP>(pGeom)) {
                    ZBaseGeom *pChild = static_cast<ZGROUP *>(pGeom)->m_pGroupFirst;
                    while (pChild) {
                        ZGEOM *pChildGeom = pChild->m_pExtraGeom;
                        if (IsGeomType<ZActor>(pChildGeom)) {
                            pActor = static_cast<ZActor *>(pChildGeom);
                            break;
                        }
                        pChild = pChild->Next();
                    }
                }
                if (pActor) {
                    bool bActorDead = pActor->GetActorState() == ZActor::ACTORSTATE_DEAD || pActor->GetActorState() == ZActor::ACTORSTATE_UNCONSCIOUS;
                    switch (ActorState) {
                    case ZActorState::Dead:
                        if (bActorDead) {
                            iNumMatching++;
                        }
                        break;
                    case ZActorState::Normal:
                        if (!pActor->IsScared()) {
                            if (!bActorDead) {
                                iNumMatching++;
                            }
                        }
                        break;
                    case ZActorState::Scared:
                        if (pActor->IsScared()) {
                            if (!bActorDead) {
                                iNumMatching++;
                            }
                        }
                        break;
                    }
                }
                Ref = pGeoms->RunNxtRef(&RRun);
            }
        }
        switch (ActivateWhen) {
        case ZCompare::Below:
            return iNumMatching < NumActors;
        case ZCompare::Equal:
            return iNumMatching == NumActors;
        case ZCompare::Above:
            return NumActors < iNumMatching;
        }
    }
    return false;
}

// 0x0023a914: ZAudioControllerType<(ZAudioControllerTypes::EType)16>::ZUpdater::PreInit (96 bytes)
void ZAudioControllerType<ZAudioControllerTypes::Game_ActivateUponActorsState>::ZUpdater::PreInit() {
    GetSoundObject().SoundCon &= ~SOUNDCON_AutoDelete;
    if (!static_cast<const ZPacked &>(GetPackedController()).IsActivatable(GetSoundObject().GetCurrentRoom())) {
        GetSoundObject().Stop();
    }
}

// 0x0023a974: ZAudioControllerType<(ZAudioControllerTypes::EType)16>::ZUpdater::Update (96 bytes)
void ZAudioControllerType<ZAudioControllerTypes::Game_ActivateUponActorsState>::ZUpdater::Update() {
    if (!static_cast<const ZPacked &>(GetPackedController()).IsActivatable(GetSoundObject().GetCurrentRoom())) {
        GetSoundObject().SetFadeOut(2.2f, 0.0f, 0.0f);
    } else {
        GetSoundObject().Start();
    }
}

// 0x00451118: ZAudioControllerType<(ZAudioControllerTypes::EType)16>::ZUpdater::~ZUpdater (40 bytes)
ZAudioControllerType<ZAudioControllerTypes::Game_ActivateUponActorsState>::ZUpdater::~ZUpdater() {}

