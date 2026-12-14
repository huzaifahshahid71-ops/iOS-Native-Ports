#include "engine/ScriptInterfaces/math.si.h"
#include "engine/system/sqrt.h"
#include "engine/system/_ps2/dot.h"
#include "engine/zstdlib/zmath.h"

// 0x0026d8b4: Math__Vset (16 bytes)
void Math__Vset(v3 &v, float x, float y, float z) {
    v.x = x;
    v.y = y;
    v.z = z;
}

// 0x0026d8c4: Math__Vcpy (60 bytes)
void Math__Vcpy(v3 &dest, v3 src) {
    const float *source = &src.x;
    float *destination = &dest.x;
    v3copy(destination, source);
}

// 0x0026d900: Math__Vscalar (56 bytes)
void Math__Vscalar(v3 &vRes, v3 v1, float scale) {
    vscalar(&vRes.x, &v1.x, scale);
}

// 0x0026d938: Math__Vaddscalar (88 bytes)
void Math__Vaddscalar(v3 &vRes, v3 v1, v3 v2, float scale) {
    vaddscalar(&vRes.x, &v1.x, &v2.x, scale);
}

// 0x0026d990: Math__Vdist (88 bytes)
float Math__Vdist(v3 p1, v3 p2) {
    return vdist(&p1.x, &p2.x);
}

// 0x0026d9e8: Math__Vsub (108 bytes)
void Math__Vsub(v3 &vRes, v3 p1, v3 p2) {
    vRes.x = p1.x - p2.x;
    vRes.y = p1.y - p2.y;
    vRes.z = p1.z - p2.z;
}

// 0x0026da54: Math__Vadd (108 bytes)
void Math__Vadd(v3 &vRes, v3 p1, v3 p2) {
    vRes.x = p1.x + p2.x;
    vRes.y = p1.y + p2.y;
    vRes.z = p1.z + p2.z;
}

// 0x0026dac0: Math__Vneg (20 bytes)
void Math__Vneg(v3 &vRes) {
    vneg(&vRes.x);
}

// 0x0026dad4: Math__Vreset (20 bytes)
void Math__Vreset(v3 &vRes) {
    vRes.x = vRes.y = vRes.z = 0.0f;
}

// 0x0026dae8: Math__Vdot (96 bytes)
float Math__Vdot(v3 v1, v3 v2) {
    return ZDot(&v1.x, &v2.x);
}

// 0x0026db48: Math__Vlen (56 bytes)
float Math__Vlen(v3 vect) {
    return vlen(&vect.x);
}

// 0x0026db80: Math__Vnorm (20 bytes)
float Math__Vnorm(v3 &vect) {
    return vnorm(&vect.x);
}

// 0x0026db94: Math__Vpul (88 bytes)
void Math__Vpul(v3 &vres, v3 v0, v3 v1, float t) {
    vpul(&vres.x, &v0.x, &v1.x, t);
}

// 0x0026dbec: Math__Sqrt (12 bytes)
float Math__Sqrt(float x) {
    return ZSqrt(x);
}

// 0x0026dbf8: Math__Vrot (88 bytes)
void Math__Vrot(v3 &dir, v3 vAxis) {
    vscalar(&vAxis.x, 0.01745329f);
    vrot(&dir.x, &vAxis.x);
}

