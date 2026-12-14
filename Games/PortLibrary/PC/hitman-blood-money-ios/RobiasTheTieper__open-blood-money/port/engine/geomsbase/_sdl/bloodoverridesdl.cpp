// The blood splatters' port behaviour, kept out of the game source (port/overrides.json,
// docs/development/port/overrides.md): the running blood spreads as far per second
// at any frame rate (docs/guide/frame-rate.md).
#include "engine/geomsextend/zfactoryproducer.h"
#include "openblood/replaceable.h"
#include "engine/geomsbase/zprojectmarks.h"
#include "engine/drawing/renderdrawbase.h"
#include "engine/fysix/fysix_vector.h"
#include "engine/system/debugbreak.h"
#include "engine/system/abs.h"
#include "engine/system/sysinterface.h"
#include "engine/enginedata/enginedatabase.h"
#include "engine/eventsbase/checkvisible.h"
#include "engine/eventsbase/coli.h"
#include "engine/serializerlib/serializerstream.h"
#include "engine/geomsbase/zroom.h"
#include "engine/globals/globals.h"
#include "engine/enginedata/gamedata.h"
#include "engine/drawing/old/zoldgeometrydecal.h"
#include "engine/drawing/zprimcontrolbase.h"
#include "engine/enginedata/geombuffer.h"
#include "engine/zstdlib/zbasegeom.h"
#include "engine/system/minmaxoperator.h"
#include "engine/zstdlib/zmath.h"
#include "engine/system/_sdl/frameratesdl.h"

// Port copy of ZBloodSplatters::ClassFrameUpdate (src/engine/geomsbase/zprojectmarks.cpp, 0x0018f3a8).
void ZBloodSplatters::ClassFrameUpdate()
{
    // Port: the running blood's slide decays by 0.99 every 1/30 s, as the PC
    // version decays it by pow(0.99, dt * 60) (PC 0x4f6090). The PS2 multiplies
    // it by 0.99 once a frame (ZBloodSplatters::CallBack), so above 30 frames a
    // second a pool stopped spreading sooner.
    m_fRunMarkMultiplier = PS2FrameDecay(0.99f);
    ZProjectMarks::ClassFrameUpdate();
    if (!m_bLoadedDecalsRestored)
        RestoreLoadedMarks();
}
