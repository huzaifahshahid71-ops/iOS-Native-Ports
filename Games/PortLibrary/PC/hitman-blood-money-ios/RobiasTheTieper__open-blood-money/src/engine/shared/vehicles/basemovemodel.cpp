#include "engine/shared/vehicles/basemovemodel.h"
#include "engine/serializerlib/serializerstream.h"

// 0x00261530: BaseMoveModel::BaseMoveModel (24 bytes)
BaseMoveModel::BaseMoveModel() {
    m_pVehicle = 0;
    m_bMoveWithPath = false;
}

// 0x00261548: BaseMoveModel::LoadSave (36 bytes)
void BaseMoveModel::LoadSave(ISerializerStream &stream, const bool) {
    stream.Exchange("m_bMoveWithPath", m_bMoveWithPath);
}

// 0x00452624: BaseMoveModel::InitDirPos (8 bytes)
void BaseMoveModel::InitDirPos(const float *, const float *) {}

