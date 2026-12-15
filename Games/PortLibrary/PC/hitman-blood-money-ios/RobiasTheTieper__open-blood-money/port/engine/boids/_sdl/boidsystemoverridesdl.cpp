#include "engine/boids/boidsystem/boidsystem.h"
#include "engine/debug/_sdl/debugserversdl.h"
#include "engine/system/sysinterface.h"

void ZBoidSystem::FrameUpdate()
{
    float timeStep = g_pSysInterface->DeltaFrameTime;
    if (timeStep != 0.0f && !DebugFreezeAi()) {
        int index;
        for (index = 0; index < static_cast<int>(m_pkBoids.size()); ++index)
            m_pkBoids[index]->FrameUpdate(m_pkBoids, timeStep);
        for (index = 0; index < static_cast<int>(m_pkBoids.size()); ++index)
            m_pkBoids[index]->Move(m_pkBoids, timeStep);
    }
}
