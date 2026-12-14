#if defined(OPENBLOOD_TARGET_PS2)

__asm__(
    ".text\n"
    ".set push\n"
    ".set noat\n"
    ".set noreorder\n"
    ".globl ParticleCalc\n"
    ".type ParticleCalc, @function\n"
    "ParticleCalc:\n"
    "    lui $8, 0x40E0\n"
    "    lui $9, 0x4580\n"
    "    lui $10, 0x4422\n"
    "    mtc1 $8, $f4\n"
    "    ori $10, $10, 0xF983\n"
    "    mtc1 $9, $f5\n"
    "    mtc1 $10, $f6\n"
    "    sll $10, $6, 5\n"
    "    addu $15, $10, $5\n"
    "    sd $7, 0x0($15)\n"
    "    addiu $15, $15, 0x8\n"
    "spriteloop:\n"
    "    lwc1 $f0, 0x18($4)\n"
    "    lwc1 $f1, 0x1C($4)\n"
    "    lwc1 $f7, 0x20($4)\n"
    "    lwu $8, 0x0($4)\n"
    "    lwu $9, 0x4($4)\n"
    "    sub.s $f2, $f1, $f0\n"
    "    mul.s $f7, $f7, $f6\n"
    "    lwu $10, 0x8($4)\n"
    "    lwu $11, 0xC($4)\n"
    "    lwu $12, 0x10($4)\n"
    "    mul.s $f2, $f2, $f5\n"
    "    cvt.w.s $f7, $f7\n"
    "    lwu $13, 0x14($4)\n"
    "    pref 0x00, 0x40($4)\n"
    "    sw $8, 0x0($5)\n"
    "    sw $9, 0x4($5)\n"
    "    div.s $f2, $f4, $f2\n"
    "    mfc1 $8, $f7\n"
    "    sw $10, 0x8($5)\n"
    "    swc1 $f0, 0xC($5)\n"
    "    andi $8, $8, 0xFFF\n"
    "    sw $11, 0x10($5)\n"
    "    addiu $4, $4, 0x2C\n"
    "    sh $8, 0x0($15)\n"
    "    addiu $6, $6, -0x1\n"
    "    sw $12, 0x14($5)\n"
    "    addiu $15, $15, 0x2\n"
    "    sw $13, 0x18($5)\n"
    "    addiu $5, $5, 0x20\n"
    "    bnez $6, spriteloop\n"
    "    swc1 $f2, -0x4($5)\n"
    "clear:\n"
    "    andi $8, $15, 0xF\n"
    "    nop\n"
    "    beqz $8, done\n"
    "    nop\n"
    "    nop\n"
    "    sh $0, 0x0($15)\n"
    "    b clear\n"
    "    addiu $15, $15, 0x2\n"
    "done:\n"
    "    jr $31\n"
    "    daddu $2, $4, $0\n"
    ".size ParticleCalc, . - ParticleCalc\n"
    ".set pop\n");

#else

#include "engine/geomsbase/zparticle.h"
#include "engine/drawing/old/particle_asmps2.h"

static const float PARTICLE_TIME_UNITS = 4096.0f;
static const float PARTICLE_ANGLE_UNITS = 651.8986f;

union UFloatBits {
    float fValue;
    uint32 lBits;
};

static float RoundTowardZero(double fExact) {
    UFloatBits Result;
    Result.fValue = static_cast<float>(fExact);
    double fMagnitude = fExact < 0.0 ? -fExact : fExact;
    double fRounded = Result.fValue < 0.0f ? -Result.fValue : Result.fValue;
    if (fRounded > fMagnitude)
        Result.lBits--;
    return Result.fValue;
}

static float ColorRate(const SSpriteArrayElementParticle *pSprite) {
    float fLifeSpan = RoundTowardZero(static_cast<double>(pSprite->fEndTime) - pSprite->fStartTime);
    return RoundTowardZero(PARTICLE_COLOR_SEGMENTS / (static_cast<double>(fLifeSpan) * PARTICLE_TIME_UNITS));
}

static int16 StartAngle(const SSpriteArrayElementParticle *pSprite) {
    int32 lAngle = static_cast<int32>(RoundTowardZero(static_cast<double>(pSprite->fStartAngle) * PARTICLE_ANGLE_UNITS));
    return static_cast<int16>(lAngle & PARTICLE_ANGLE_MASK);
}

extern "C" const SSpriteArrayElementParticle *ParticleCalc(const SSpriteArrayElementParticle *pSprites, void *pDest,
    uint32 lNrSprites, uint64 lExtraUnpack) {
    SParticleVU1 *pRecords = static_cast<SParticleVU1 *>(pDest);
    uint64 *pUnpack = reinterpret_cast<uint64 *>(pRecords + lNrSprites);
    *pUnpack = lExtraUnpack;
    int16 *pAngles = reinterpret_cast<int16 *>(pUnpack + 1);
    for (uint32 i = 0; i != lNrSprites; i++) {
        const SSpriteArrayElementParticle *pSprite = &pSprites[i];
        SParticleVU1 *pRecord = &pRecords[i];
        for (uint32 c = 0; c != 3; c++) {
            pRecord->vC1[c] = pSprite->vC1[c];
            pRecord->vC2[c] = pSprite->vC2[c];
        }
        pRecord->fStartTime = pSprite->fStartTime;
        pRecord->fColorRate = ColorRate(pSprite);
        *pAngles++ = StartAngle(pSprite);
    }
    while (reinterpret_cast<uintptr>(pAngles) & 15)
        *pAngles++ = 0;
    return pSprites + lNrSprites;
}

#endif
