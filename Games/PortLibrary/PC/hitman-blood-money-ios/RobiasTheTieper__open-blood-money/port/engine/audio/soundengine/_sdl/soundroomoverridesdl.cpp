// The sound objects' port behaviour for the PC version's fixes (Settings().bPcFixes,
// pc_fixes; docs/guide/enhancements.md, docs/development/pc-differences/README.md#classification).
// Kept out of the game source (port/overrides.json, docs/development/port/overrides.md).
#include "engine/audio/soundengine/sound.h"
#include "engine/collision/old/zcollisionbaseold.h"
#include "engine/geomsbase/zroom.h"
#include "engine/zstdlib/zmath.h"
#include "engine/fysix/fysix_vector.h"
#include "engine/system/_sdl/settingssdl.h"

// Port copy of 0x001952b4: ZSoundObject::GetCurrentRoom (244 bytes) (src/engine/geomsbase/zsndobj.cpp)
ZROOM *ZSoundObject::GetCurrentRoom()
{
    V3 vPos;
    V3 vSize;
    M33 mRot;

    mreset(mRot);
    vcopy(vPos, m_vPosition);
    if (Settings().bPcFixes) {
        // Port: the PC version (0x004f9410) builds the query box's rotation
        // from the orientation with createmat. The PS2 copies nine floats
        // starting at the three-float m_vOrientation, so the last two rows are
        // the bits of m_pPoseData, m_pGroup, m_rGeomRef, m_rParent, m_rMaster
        // and m_lKey; in the 64-bit port they are other bits again.
        createmat(mRot, m_vOrientation, 0);
    } else {
        // The reference copies a nine-float rotation block starting at the
        // orientation vector.
        mcpy(mRot, m_vOrientation);
    }
    zmath::vset(vSize, 1.0f, 1.0f, 1.0f);
    ZROOM *pInnerRoomList[4] = { 0, 0, 0, 0 };
    uint32 lNrInnerRooms = ZCollisionBase::s_pCollisionBase->GetInnerRoomsLst(
        pInnerRoomList, pInnerRoomList + 4, mRot, vPos, vSize, false);
    ZROOM *pRoom = pInnerRoomList[0];
    if (lNrInnerRooms >= 2) {
        if (pRoom && IsGeomType<ZBackdrop>(pRoom))
            pRoom = pInnerRoomList[1];
    }
    return pRoom;
}
