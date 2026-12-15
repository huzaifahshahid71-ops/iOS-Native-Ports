#include "engine/startup/enginestaticnukes.h"
#include "engine/drawing/watermanager.h"
#include "engine/animation/animation.h"
#include "engine/geomsextend/zplayer.h"
#include "engine/fysix/shatter.h"
#include "engine/eventsbase/postfilter.h"
#include "engine/geomsextend/zitem.h"

// 0x00267c5c: EngineStaticNukes (60 bytes)
void EngineStaticNukes() {
    g_pWaterManager = 0;
    ZHumanState::NukeStaticData();
    NukeZPlayer();
    ZShatter::NukeIt();
    ZPostFilterEvent::m_pRevLookup = 0;
    ZItem::NukeIt();
}
