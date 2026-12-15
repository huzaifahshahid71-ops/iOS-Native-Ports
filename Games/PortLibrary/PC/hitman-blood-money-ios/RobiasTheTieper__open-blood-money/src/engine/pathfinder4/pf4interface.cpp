#include "engine/pathfinder4/pf4interface.h"
#include "engine/pathfinder4/pf4runtime.h"
#include "engine/serializerlib/serializerstream.h"
#include "engine/zstdlib/zmath.h"
#include "engine/fysix/fysix_vector.h"

enum { MAX_PATH_NODES = 199 };

template <>
void ISerializerStream::Exchange<short>(const char *name, short &data);

template <>
void ISerializerStream::Exchange<short>(ZToken token, short &data);

// 0x0016b5cc: PF4::CreatePathFinder (76 bytes)
PF4::ZInterface *PF4::CreatePathFinder(void *data) {
    PF4RunTime::ZData *pathFinder = new PF4RunTime::ZData;
    pathFinder->LoadDataBlock(data);
    return pathFinder;
}

// 0x0016b618: PF4::ZPath::ZPath (28 bytes)
PF4::ZPath::ZPath(ZDataRef *pathIdx, int maxSize) {
    m_PathIdx = pathIdx;
    m_iMaxSize = maxSize;
    m_Cost = 0;
    m_Size = 0;
    m_PathFinder = 0;
    m_CustomVertices = 0;
}

// 0x0016b634: PF4::ZPath::ZPath (28 bytes)
PF4::ZPath::ZPath() {
    m_PathIdx = 0;
    m_iMaxSize = 0;
    m_Cost = 0;
    m_Size = 0;
    m_PathFinder = 0;
    m_CustomVertices = 0;
}

// 0x0016b650: PF4::ZPath::~ZPath (8 bytes)
PF4::ZPath::~ZPath() {}

// 0x0016b658: PF4::ZPath::Clear (16 bytes)
void PF4::ZPath::Clear() {
    m_Size = 0;
    m_Cost = 0;
    m_CustomVertices = 0;
}

// 0x0016b668: PF4::ZPath::AddRef (196 bytes)
void PF4::ZPath::AddRef(ZDataRef ref) {
    if (m_Size == MAX_PATH_NODES)
        return;
    m_PathIdx[m_Size++] = ref;
    if (m_Size < 2)
        return;
    float vLast[3];
    float vPrevious[3];
    GetPosition(m_Size - 1, vLast);
    GetPosition(m_Size - 2, vPrevious);
    m_Cost += vdist(vLast, vPrevious);
}

// 0x0016b72c: PF4::ZPath::AddVertex (344 bytes)
PF4::ZDataRef PF4::ZPath::AddVertex(const float *vPos) {
    float *vertex = m_Vertices[m_CustomVertices];
    float x = vPos[0];
    float y = vPos[1];
    float z = vPos[2];
    vertex[0] = x;
    vertex[1] = y;
    vertex[2] = z;
    m_PathIdx[m_Size].SetCustom(m_CustomVertices, vPos[0], vPos[2]);
    m_CustomVertices++;
    int previousSize = m_Size++;
    if (m_Size >= 2) {
        float p1[3];
        float p2[3];
        GetPosition(previousSize, p1);
        GetPosition(m_Size - 2, p2);
        m_Cost += vdist(p1, p2);
    }
    ZDataRef ref;
    ref.SetCustom(m_CustomVertices - 1, vPos[0], vPos[2]);
    return ref;
}

// 0x0016b884: PF4::ZPath::GetAction (124 bytes)
PF4::EPathWayActions PF4::ZPath::GetAction(int i) const {
    const ZDataRef &ref = m_PathIdx[i];
    if (ref.Type() == eCustom)
        return PWA_DEFAULT;
    float vPos[3];
    float vNormal[3];
    EPathWayActions action;
    REF doorController;
    m_PathFinder->MapNodeIdx(ref, vPos, vNormal, action, doorController);
    return action;
}

// 0x0016b900: PF4::ZPath::GetNormal (124 bytes)
bool PF4::ZPath::GetNormal(int i, float *vNormal) const {
    const ZDataRef &ref = m_PathIdx[i];
    if (ref.Type() != eVertex)
        return false;
    float vPos[3];
    EPathWayActions action;
    REF doorController;
    m_PathFinder->MapNodeIdx(ref, vPos, vNormal, action, doorController);
    return true;
}

// 0x0016b97c: PF4::ZPath::GetPosition (228 bytes)
void PF4::ZPath::GetPosition(int i, float *vPos) const {
    const ZDataRef &ref = m_PathIdx[i];
    if (ref.Type() == eCustom) {
        const float *vertex = m_Vertices[ref.Id()];
        float x = vertex[0];
        float y = vertex[1];
        float z = vertex[2];
        vPos[0] = x;
        vPos[1] = y;
        vPos[2] = z;
    } else {
        float vNormal[3];
        EPathWayActions action;
        REF doorController;
        m_PathFinder->MapNodeIdx(ref, vPos, vNormal, action, doorController);
    }
    vPos[0] = m_PathIdx[i].m_Pos[0];
    vPos[2] = m_PathIdx[i].m_Pos[1];
}

// 0x0016ba60: PF4::ZPath::GetEndPosition (68 bytes)
void PF4::ZPath::GetEndPosition(float *vPos) const {
    vreset(vPos);
    if (m_Size > 0)
        GetPosition(m_Size - 1, vPos);
}

// 0x0016baa4: PF4::ZPath::CutAtDistance (544 bytes)
bool PF4::ZPath::CutAtDistance(float dist) {
    if (dist < 1.0f) {
        m_Size = 1;
        m_Cost = 0;
        return false;
    }
    if (m_Size < 2)
        return false;
    if (dist < 0) {
        m_Size = 2;
        m_PathIdx[m_Size - 1] = m_PathIdx[0];
        m_Cost = 0;
        return true;
    }
    if (m_Cost < dist)
        return false;
    int iCutAt = 0;
    while (GetDistanceFromStart(iCutAt) < dist)
        iCutAt++;
    if (GetAction(iCutAt) != PWA_DEFAULT) {
        m_Cost = GetDistanceFromStart(iCutAt - 1);
        m_Size = iCutAt;
        return true;
    }
    float delta[3];
    float p1[3];
    float p2[3];
    GetPosition(iCutAt, p1);
    GetPosition(iCutAt - 1, p2);
    vsub(delta, p1, p2);
    float remaining = dist - GetDistanceFromStart(iCutAt - 1);
    float segmentLength = GetDistanceFromStart(iCutAt);
    segmentLength -= GetDistanceFromStart(iCutAt - 1);
    float f = remaining / segmentLength - 1.0f;
    vaddscalar(m_Vertices[3], p1, delta, f);
    m_PathIdx[iCutAt].SetCustom(3, m_Vertices[3][0], m_Vertices[3][2]);
    m_Cost = dist;
    m_Size = iCutAt + 1;
    return true;
}

// 0x0016bcc4: PF4::ZPath::PositionAtDistance (416 bytes)
bool PF4::ZPath::PositionAtDistance(float dist, float *Pos) {
    if (m_Size < 2)
        return false;
    if (dist <= 0) {
        GetPosition(0, Pos);
        return true;
    }
    if (dist >= m_Cost) {
        GetPosition(getNodeCount() - 1, Pos);
        return true;
    }
    int iCutAt = 0;
    while (GetDistanceFromStart(iCutAt) < dist) {
        iCutAt++;
        if (iCutAt >= getNodeCount()) {
            GetPosition(getNodeCount() - 1, Pos);
            return true;
        }
    }
    float delta[3];
    float p1[3];
    float p2[3];
    GetPosition(iCutAt, p1);
    GetPosition(iCutAt - 1, p2);
    vsub(delta, p1, p2);
    float remaining = dist - GetDistanceFromStart(iCutAt - 1);
    float segmentLength = GetDistanceFromStart(iCutAt);
    segmentLength -= GetDistanceFromStart(iCutAt - 1);
    float f = remaining / segmentLength - 1.0f;
    vaddscalar(Pos, p1, delta, f);
    return true;
}

// 0x0016be64: PF4::ZPath::GetDistanceFromStart (152 bytes)
float PF4::ZPath::GetDistanceFromStart(int lVert) const {
    float distance = 0;
    for (int i = 0; i < lVert; i++) {
        float vFrom[3];
        float vTo[3];
        GetPosition(i, vFrom);
        GetPosition(i + 1, vTo);
        distance += vdist(vFrom, vTo);
    }
    return distance;
}

// 0x0016befc: PF4::ZPath::LoadSave (584 bytes)
void PF4::ZPath::LoadSave(ISerializerStream &stream, bool isSaving) {
    if (isSaving) {
        stream.ExchangeArray("m_Vertices0", m_Vertices[0], 3);
        stream.ExchangeArray("m_Vertices1", m_Vertices[1], 3);
        stream.ExchangeArray("m_Vertices2", m_Vertices[2], 3);
        stream.ExchangeArray("m_Vertices3", m_Vertices[3], 3);
        stream.Exchange("m_CustomVertices", m_CustomVertices);
        stream.Exchange("m_Size", m_Size);
        stream.Exchange("m_Cost", m_Cost);
        for (int i = 0; i < m_Size; i++)
            m_PathIdx[i].LoadSave(stream, isSaving);
    } else {
        ZDataRef tmpBuffer[200];
        ZPath tmpPath(tmpBuffer, 200);
        tmpPath.m_PathFinder = m_PathFinder;
        stream.ExchangeArray("m_Vertices0", tmpPath.m_Vertices[0], 3);
        stream.ExchangeArray("m_Vertices1", tmpPath.m_Vertices[1], 3);
        stream.ExchangeArray("m_Vertices2", tmpPath.m_Vertices[2], 3);
        stream.ExchangeArray("m_Vertices3", tmpPath.m_Vertices[3], 3);
        stream.Exchange("m_CustomVertices", tmpPath.m_CustomVertices);
        stream.Exchange("m_Size", tmpPath.m_Size);
        stream.Exchange("m_Cost", tmpPath.m_Cost);
        for (int i = 0; i < tmpPath.m_Size; i++)
            tmpPath.m_PathIdx[i].LoadSave(stream, isSaving);
        m_PathFinder->AllocateBufferPath(tmpPath, this);
        tmpPath.m_PathIdx = 0;
    }
}

// 0x0016c144: PF4::ZDataRef::LoadSave (200 bytes)
void PF4::ZDataRef::LoadSave(ISerializerStream &stream, bool isSaving) {
    int value = m_Id;
    stream.Exchange("m_Id", value);
    m_Id = value;
    value = m_Type;
    stream.Exchange("m_Type", value);
    m_Type = value;
    stream.ExchangeArray("m_Pos", m_Pos, 2);
}

// 0x0016c20c: PF4::ZLocation::LoadSave (176 bytes)
void PF4::ZLocation::LoadSave(ISerializerStream &stream, bool isSaving) {
    short value = m_Component;
    stream.Exchange("m_Component", value);
    m_Component = value;
    value = m_Graph;
    stream.Exchange("m_Graph", value);
    m_Graph = value;
    value = m_Inside;
    stream.Exchange("m_Inside", value);
    m_Inside = value;
    stream.ExchangeArray("m_vPos", m_vPos, 3);
}

// 0x0043f404: ISerializerStream::Exchange<short> (72 bytes)
template <>
void ISerializerStream::Exchange<short>(const char *name, short &data) {
    ZToken token;
    token = GetToken(name);
    Exchange(token, data);
}

// 0x0043f44c: ISerializerStream::Exchange<short> (100 bytes)
template <>
void ISerializerStream::Exchange<short>(ZToken token, short &data) {
    ExchangeHeader(token, PT_Int16);
    ExchangeData(data);
    ExchangeFooter(PT_Int16);
}

