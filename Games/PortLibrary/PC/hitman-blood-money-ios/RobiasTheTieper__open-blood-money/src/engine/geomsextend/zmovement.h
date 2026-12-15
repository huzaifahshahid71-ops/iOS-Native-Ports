#ifndef OPENBLOOD_INCLUDE_ENGINE_GEOMSEXTEND_ZMOVEMENT_H
#define OPENBLOOD_INCLUDE_ENGINE_GEOMSEXTEND_ZMOVEMENT_H

#include "engine/animation/animation.h"
class ZLNKOBJ;

#include "openblood/engine_types.h"

class ZPlayer;
class ISerializerStream;
class IInputSerializerStream;
class IOutputSerializerStream;
struct ZSphereImpact;
class ZCollisionBox;
class ZSHAPE;
class ZLIST;

struct ZMovementBaseLayoutCheck;
struct ZMovementGuideLayoutCheck;

#include "engine/serializerlib/rtp.h"
#include "engine/geomsbase/zpropertyinfo.h"
#include "engine/enginedata/materialdescriptiondb.h"

enum ANIMTYPE {
    AT_NONE = 0,
    AT_FORWARD = 1,
    AT_BACKWARD = 2,
    AT_LEFT = 3,
    AT_RIGHT = 4,
    AT_FORWARDLEFT = 5,
    AT_FORWARDRIGHT = 6,
    AT_BACKWARDLEFT = 7,
    AT_BACKWARDRIGHT = 8,
    AT_AMBIENT = 9,
    AT_LAST_ITEM = 10
};

struct ZAnimVariationDefs {
    float m_fSpeed;                               // 0x00
    int32 m_lNrFrames;                            // 0x04
    V3 m_vCycleDir;                               // 0x08
    ZAnimVariationHandle m_AnimHandle;            // 0x14
    unsigned char unknown_016[2];
    Animation::Header *m_pLastAnimHeader;         // 0x18
    ZLNKOBJ *m_pLnkObj;                           // 0x1c

    ZAnimVariationDefs();
    void SetAnimHandle(ZLNKOBJ *pLnkObj, ZAnimVariationHandle ahandle);
    Animation::Header *GetCurrentAnimHeader() { return m_pLastAnimHeader; }
    void SetAnimProperties();
    float GetFramePrc(float fCurrentPrc);
    Animation::Header *GetActiveAnimHeader(ZLNKOBJ *pLnkObj, float fCurrentPrc);
};

typedef char check_zanimvariationdefs_size[(sizeof(void *) != 4 || (sizeof(ZAnimVariationDefs) == 0x20)) ? 1 : -1];

struct ZAnimVariationMoveset {
private:
    ZAnimVariationDefs *m_Anims[AT_LAST_ITEM]; // 0x00

public:
    ZAnimVariationMoveset();
    ZAnimVariationDefs *GetAnimVariationDefFromType(ANIMTYPE lType);
    void Add(ZAnimVariationDefs *pAnim, ANIMTYPE lType);
};

typedef char check_zanimvariationmoveset_size[(sizeof(void *) != 4 || (sizeof(ZAnimVariationMoveset) == 0x28)) ? 1 : -1];

namespace RTP { struct ZPropertyInfo; }
class ZMovementBase : public RTP::cBase {
    friend struct cProperties;
    friend struct ZMovementBaseLayoutCheck;
    friend class ZPlayer;

public:
    ZMovementBase(ZPlayer *pPlayer, uint32 lType);
    uint32 GetType() { return m_lType; }
    static ZPropertyInfo Info;
    void OverrideFrameTime(float fFrameTime, float fDeltaFrameTime);
    float FrameTime() const;
    float DeltaTime() const;

    virtual ~ZMovementBase();
    virtual bool PostLoad(ISerializerStream &stream);
    virtual bool PostProcess(uint32 filter, uint32 pass);
    virtual void LoadSave(ISerializerStream &stream, const bool bSaving);
    virtual void LoadObject(IInputSerializerStream &stream);
    virtual void SaveObject(IOutputSerializerStream &stream);
    virtual const ZPropertyInfo &GetProperties() const;
    virtual void ClassInit2();
    virtual bool TerminateControl(bool bForce);
    virtual bool WantControl(const float *m0, const float *p0, const float *vSpeed);
    virtual void GotControl();
    virtual void RemoveControl();
    virtual void Move(const float *mFrom, const float *vFrom, float *mTo, float *vTo, float *vSpeed);
    virtual void FrameUpdate();
    virtual void AnimEnd(Animation::ActiveAnimation *pBoneAnim);
    virtual void GetAnims();
    virtual float GetActiveAnim(Animation::Header **pAnim, const float *mFrom, const float *vFrom, const float *mTo, const float *vTo, int32 &iControl);
    virtual bool DisableUpperBody();
    virtual bool DisableHeadDirection();
    virtual float BlendInSpeed(const Animation::Header *pAnim);
    virtual Animation::Header *GetCurrentUBAnim(uint32 *pFrameControl);
    virtual void CalcNewSpeed(const float *m0, const float *p0, float *vSpeed, float *vAngleSpeed);
    virtual void CalcNewPosAndSpeed(const float *mFrom, const float *vFrom, float *mTo, float *vTo, float *vSpeed);
    virtual void AddGravityToSpeed(float *vSpeed, float fFramesPassed);
    virtual void CheckGroundContact(float fOldAnimPrc, float fAnimPrc);
    virtual bool CheckCollision(const float *mFrom, const float *vFrom, float *mTo, float *vTo, float *vSpeed) const;
    virtual bool CheckMovingSphereCollision(ZSphereImpact *pSphereImpact, const float *mFrom, const float *vFrom, float *mTo, float *vTo, float *vSpeed) const;
    virtual bool GetActiveAnimMovement(const float *mFrom, const float *vFrom, float *mTo, float *vTo) const;
    virtual Animation::Header *GetAnimHeaderFromVariation(ZAnimVariationHandle hAnimVariation);
    virtual void InitAnimGroundMovement(Animation::Header *pAnim, float fStartFrame);
    virtual void GetAnimGroundMovement(Animation::Header *pAnim, float fFrame, const float *mFrom, const float *vFrom, float *mTo, float *vTo, float *vSpeed, bool bMirror);
    virtual bool ChangeDimensions(float *vNewPosition, float *vNewDimensions, const float *vPosition, const float *vDimensions) const;

    ZAnimVariationHandle FindAnimHandle(const char *pSearchName) const;

private:
    static TAudioPropertyID m_MaterialProperty_Sound;
    M33 m_mGroundMovement;                   // 0x04
    V3 m_vGroundMovement;                    // 0x28
    float m_fGroundMovementLastFrame;        // 0x34

public:
    uint32 GetType() const { return m_lType; }

protected:
    ZPlayer *m_pPlayer;                      // 0x38
    ZCollisionBox *m_pCollisionBox;          // 0x3c
    float m_fAnimPrc;                        // 0x40
    uint32 m_lType;                          // 0x44
    float m_fFrameTime;                      // 0x48
    float m_fDeltaFrameTime;                 // 0x4c
    bool m_bPushOut;                         // 0x50
};

typedef char check_zmovementbase_size[(sizeof(void *) != 4 || (sizeof(ZMovementBase) == 0x54)) ? 1 : -1];
typedef char check_zmovementbase_align[(sizeof(void *) != 4 || (__alignof__(ZMovementBase) == 4)) ? 1 : -1];

// The pinned EE toolchain ships no <stddef.h>, so member offsets are checked
// with the standard null-object address idiom in compile-time array bounds.
#define OPENBLOOD_MEMBER_OFFSET(type, member) ((unsigned int)&(((type *)0)->member))
#if defined(OPENBLOOD_TARGET_PS2)
struct ZMovementBaseLayoutCheck {
    typedef char check_zmovementbase_ground_matrix_offset[(OPENBLOOD_MEMBER_OFFSET(ZMovementBase, m_mGroundMovement) == 0x04) ? 1 : -1];
    typedef char check_zmovementbase_ground_vector_offset[(OPENBLOOD_MEMBER_OFFSET(ZMovementBase, m_vGroundMovement) == 0x28) ? 1 : -1];
    typedef char check_zmovementbase_ground_last_frame_offset[(OPENBLOOD_MEMBER_OFFSET(ZMovementBase, m_fGroundMovementLastFrame) == 0x34) ? 1 : -1];
    typedef char check_zmovementbase_player_offset[(OPENBLOOD_MEMBER_OFFSET(ZMovementBase, m_pPlayer) == 0x38) ? 1 : -1];
    typedef char check_zmovementbase_collision_box_offset[(OPENBLOOD_MEMBER_OFFSET(ZMovementBase, m_pCollisionBox) == 0x3c) ? 1 : -1];
    typedef char check_zmovementbase_anim_prc_offset[(OPENBLOOD_MEMBER_OFFSET(ZMovementBase, m_fAnimPrc) == 0x40) ? 1 : -1];
    typedef char check_zmovementbase_type_offset[(OPENBLOOD_MEMBER_OFFSET(ZMovementBase, m_lType) == 0x44) ? 1 : -1];
    typedef char check_zmovementbase_frame_time_offset[(OPENBLOOD_MEMBER_OFFSET(ZMovementBase, m_fFrameTime) == 0x48) ? 1 : -1];
    typedef char check_zmovementbase_delta_frame_time_offset[(OPENBLOOD_MEMBER_OFFSET(ZMovementBase, m_fDeltaFrameTime) == 0x4c) ? 1 : -1];
    typedef char check_zmovementbase_push_out_offset[(OPENBLOOD_MEMBER_OFFSET(ZMovementBase, m_bPushOut) == 0x50) ? 1 : -1];
};
#endif
#undef OPENBLOOD_MEMBER_OFFSET

class ZMovementBaseMove : public ZMovementBase {
    friend struct cProperties;
public:
    ZMovementBaseMove(ZPlayer *pPlayer, uint32 lType);
    static ZPropertyInfo Info;

    virtual ~ZMovementBaseMove();
    virtual const ZPropertyInfo &GetProperties() const;
    virtual bool WantControl(const float *m0, const float *p0, const float *vSpeed);
    virtual void Move(const float *mFrom, const float *vFrom, float *mTo, float *vTo, float *vSpeed);
    virtual void GetAnims();
    virtual float GetActiveAnim(Animation::Header **pAnim, const float *mFrom, const float *vFrom, const float *mTo, const float *vTo, int32 &iControl);
    virtual void CalcNewSpeed(const float *m0, const float *p0, float *vSpeed, float *vAngleSpeed);
    virtual float CalcMovementAnimPrc(Animation::Header *pAnim, float *vCycleDir, const float *mFrom, const float *vFrom, const float *mTo, const float *vTo);
    virtual ZAnimVariationMoveset *GetActiveWalkDefsList();

protected:
    TIMETYPE m_ttRemoveControlTime;          // 0x54
    ZAnimVariationDefs *m_pCurrentSettings;  // 0x58
    ZAnimVariationMoveset m_NormalWalk; // 0x5c
    ZAnimVariationMoveset m_SneakWalk; // 0x84
    ZAnimVariationMoveset m_DragWalk; // 0xac
    ZAnimVariationDefs m_RunForward; // 0xd4
    ZAnimVariationDefs m_RunForwardLeft; // 0xf4
    ZAnimVariationDefs m_RunForwardRight; // 0x114
    ZAnimVariationDefs m_RunBackward; // 0x134
    ZAnimVariationDefs m_RunStairsUp; // 0x154
    ZAnimVariationDefs m_RunStairsDown; // 0x174
    ZAnimVariationDefs m_RunStop; // 0x194
    ZAnimVariationDefs m_WalkForward; // 0x1b4
    ZAnimVariationDefs m_WalkBackward; // 0x1d4
    ZAnimVariationDefs m_WalkLeft; // 0x1f4
    ZAnimVariationDefs m_WalkRight; // 0x214
    ZAnimVariationDefs m_WalkStairsUp; // 0x234
    ZAnimVariationDefs m_WalkStairsDown; // 0x254
    ZAnimVariationDefs m_TurnLeft; // 0x274
    ZAnimVariationDefs m_TurnRight; // 0x294
    ZAnimVariationDefs m_LeanForward; // 0x2b4
    ZAnimVariationDefs m_LeanBackward; // 0x2d4
    ZAnimVariationDefs m_LeanOutLeft; // 0x2f4
    ZAnimVariationDefs m_LeanOutRight; // 0x314
    ZAnimVariationDefs m_LeanOutLeftShoot; // 0x334
    ZAnimVariationDefs m_LeanOutRightShoot; // 0x354
    ZAnimVariationDefs m_WalkBackwardSlow; // 0x374
    ZAnimVariationDefs m_SneakForward; // 0x394
    ZAnimVariationDefs m_SneakBackward; // 0x3b4
    ZAnimVariationDefs m_SneakLeft; // 0x3d4
    ZAnimVariationDefs m_SneakRight; // 0x3f4
    ZAnimVariationDefs m_SneakTurnLeft; // 0x414
    ZAnimVariationDefs m_SneakTurnRight; // 0x434
    ZAnimVariationDefs m_DragForward; // 0x454
    ZAnimVariationDefs m_DragBackward; // 0x474
    ZAnimVariationDefs m_DragLeft; // 0x494
    ZAnimVariationDefs m_DragRight; // 0x4b4
};

class ZMovementStand : public ZMovementBase {
public:
    ZMovementStand(ZPlayer *pPlayer, uint32 lType);
    static ZPropertyInfo Info;

    virtual ~ZMovementStand();
    virtual const ZPropertyInfo &GetProperties() const;
    virtual void GetAnims();
    virtual float GetActiveAnim(Animation::Header **pAnim, const float *mFrom, const float *vFrom, const float *mTo, const float *vTo, int32 &iControl);

protected:
    ZAnimVariationDefs m_Stand;               // 0x54
    ZAnimVariationDefs m_AmbientStand;        // 0x74
    ZAnimVariationDefs m_DragAmbient;         // 0x94
    ZAnimVariationDefs m_SneakAmbient;        // 0xb4
};

typedef char check_zmovementstand_size[(sizeof(void *) != 4 || (sizeof(ZMovementStand) == 0xd4)) ? 1 : -1];

class ZMovementGuide : public ZMovementBaseMove {
    friend struct cProperties;
    friend struct ZMovementGuideLayoutCheck;

public:
    ZMovementGuide(ZPlayer *pPlayer, uint32 lType);
    static ZPropertyInfo Info;

    virtual ~ZMovementGuide();
    virtual const ZPropertyInfo &GetProperties() const;
    virtual void ClassInit2();
    virtual bool TerminateControl(bool bForce);
    virtual bool WantControl(const float *m0, const float *p0, const float *vSpeed);
    virtual void GotControl();
    virtual void Move(const float *mFrom, const float *vFrom, float *mTo, float *vTo, float *vSpeed);
    virtual void GetAnims();
    virtual float GetActiveAnim(Animation::Header **pAnim, const float *mFrom, const float *vFrom, const float *mTo, const float *vTo, int32 &iControl);
    virtual bool DisableUpperBody();
    virtual bool DisableHeadDirection();
    virtual void CalcNewSpeed(const float *m0, const float *p0, float *vSpeed, float *vAngleSpeed);
    void RunGuide(const float *vFrom, float *mTo, float *vTo, float *vSpeed);

protected:
    float m_fActiveGuideTime;                 // 0x4d4
    ZSHAPE *m_pActiveGuide;                   // 0x4d8
    ZLIST *m_pGuideList;                      // 0x4dc
    V3 m_vLadderTop;                          // 0x4e0
    V3 m_vOffset;                             // 0x4ec
    ZAnimVariationDefs m_ClimbLadder;         // 0x4f8
    float m_fLadderAnimPrc;                   // 0x518
    bool m_bOnLadder;                         // 0x51c
    bool m_bTurnOnExitRunning;                // 0x51d
    V3 m_vForward;                            // 0x520
    bool m_bLeftAsForward;                    // 0x52c
    bool m_bRightAsForward;                   // 0x52d
    bool m_bClimbOut;                         // 0x52e
    bool m_bRewersed;                         // 0x52f
};

typedef char check_zmovementbasemove_size[(sizeof(void *) != 4 || (sizeof(ZMovementBaseMove) == 0x4d4)) ? 1 : -1];
typedef char check_zmovementbasemove_align[(sizeof(void *) != 4 || (__alignof__(ZMovementBaseMove) == 4)) ? 1 : -1];
typedef char check_zmovementguide_size[(sizeof(void *) != 4 || (sizeof(ZMovementGuide) == 0x530)) ? 1 : -1];
typedef char check_zmovementguide_align[(sizeof(void *) != 4 || (__alignof__(ZMovementGuide) == 4)) ? 1 : -1];

#define OPENBLOOD_MEMBER_OFFSET(type, member) ((unsigned int)&(((type *)0)->member))
#if defined(OPENBLOOD_TARGET_PS2)
struct ZMovementGuideLayoutCheck {
    typedef char check_zmovementguide_active_guide_time_offset[(OPENBLOOD_MEMBER_OFFSET(ZMovementGuide, m_fActiveGuideTime) == 0x4d4) ? 1 : -1];
    typedef char check_zmovementguide_active_guide_offset[(OPENBLOOD_MEMBER_OFFSET(ZMovementGuide, m_pActiveGuide) == 0x4d8) ? 1 : -1];
    typedef char check_zmovementguide_guide_list_offset[(OPENBLOOD_MEMBER_OFFSET(ZMovementGuide, m_pGuideList) == 0x4dc) ? 1 : -1];
    typedef char check_zmovementguide_ladder_top_offset[(OPENBLOOD_MEMBER_OFFSET(ZMovementGuide, m_vLadderTop) == 0x4e0) ? 1 : -1];
    typedef char check_zmovementguide_offset_offset[(OPENBLOOD_MEMBER_OFFSET(ZMovementGuide, m_vOffset) == 0x4ec) ? 1 : -1];
    typedef char check_zmovementguide_ladder_anim_prc_offset[(OPENBLOOD_MEMBER_OFFSET(ZMovementGuide, m_fLadderAnimPrc) == 0x518) ? 1 : -1];
    typedef char check_zmovementguide_on_ladder_offset[(OPENBLOOD_MEMBER_OFFSET(ZMovementGuide, m_bOnLadder) == 0x51c) ? 1 : -1];
    typedef char check_zmovementguide_turn_on_exit_running_offset[(OPENBLOOD_MEMBER_OFFSET(ZMovementGuide, m_bTurnOnExitRunning) == 0x51d) ? 1 : -1];
    typedef char check_zmovementguide_forward_offset[(OPENBLOOD_MEMBER_OFFSET(ZMovementGuide, m_vForward) == 0x520) ? 1 : -1];
    typedef char check_zmovementguide_left_as_forward_offset[(OPENBLOOD_MEMBER_OFFSET(ZMovementGuide, m_bLeftAsForward) == 0x52c) ? 1 : -1];
    typedef char check_zmovementguide_right_as_forward_offset[(OPENBLOOD_MEMBER_OFFSET(ZMovementGuide, m_bRightAsForward) == 0x52d) ? 1 : -1];
    typedef char check_zmovementguide_climb_out_offset[(OPENBLOOD_MEMBER_OFFSET(ZMovementGuide, m_bClimbOut) == 0x52e) ? 1 : -1];
    typedef char check_zmovementguide_rewersed_offset[(OPENBLOOD_MEMBER_OFFSET(ZMovementGuide, m_bRewersed) == 0x52f) ? 1 : -1];
};
#endif
#undef OPENBLOOD_MEMBER_OFFSET

// ZMovementAnimation adds only the collision toggle to ZMovementBase. The
// debug type records it at 0x51, inside the base's tail padding; the original
// compiler reuses that padding for the derived member.
class ZMovementAnimation : public ZMovementBase {
    friend struct cProperties;
    friend struct ZMovementAnimationLayoutCheck;

public:
    ZMovementAnimation(ZPlayer *pPlayer, uint32 lType);
    static ZPropertyInfo Info;

    virtual const ZPropertyInfo &GetProperties() const;
    virtual bool WantControl(const float *m0, const float *p0, const float *vSpeed);
    virtual void Move(const float *mFrom, const float *vFrom, float *mTo, float *vTo, float *vSpeed);
    virtual float GetActiveAnim(Animation::Header **pAnim, const float *mFrom, const float *vFrom, const float *mTo, const float *vTo, int32 &iControl);
    virtual bool DisableHeadDirection();
    virtual bool GetCollision() const;

private:
    bool m_bCollision;                        // 0x51
};

typedef char check_zmovementanimation_size[(sizeof(void *) != 4 || (sizeof(ZMovementAnimation) == 0x54)) ? 1 : -1];
typedef char check_zmovementanimation_align[(sizeof(void *) != 4 || (__alignof__(ZMovementAnimation) == 4)) ? 1 : -1];

#define OPENBLOOD_MEMBER_OFFSET(type, member) ((unsigned int)&(((type *)0)->member))
#if defined(OPENBLOOD_TARGET_PS2)
struct ZMovementAnimationLayoutCheck {
    typedef char check_zmovementanimation_collision_offset[(OPENBLOOD_MEMBER_OFFSET(ZMovementAnimation, m_bCollision) == 0x51) ? 1 : -1];
};
#endif
#undef OPENBLOOD_MEMBER_OFFSET

#endif
