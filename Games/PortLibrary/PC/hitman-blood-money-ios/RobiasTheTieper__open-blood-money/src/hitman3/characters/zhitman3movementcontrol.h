#ifndef OPENBLOOD_INCLUDE_HITMAN3_CHARACTERS_ZHITMAN3MOVEMENTCONTROL_H
#define OPENBLOOD_INCLUDE_HITMAN3_CHARACTERS_ZHITMAN3MOVEMENTCONTROL_H

#include "openblood/engine_types.h"
#include "engine/geomsbase/zpropertyinfo.h"
#include "engine/serializerlib/rtp.h"

class ZHitman3;
class ZHM3MovementControl;
class IInputSerializerStream;
class IOutputSerializerStream;

typedef float *V2p;

class ZHitman3ControlBase {
public:
    ZHitman3ControlBase(ZHM3MovementControl *pControl);
    virtual void Update() = 0;
    virtual void Activate();
    virtual void SetHitmanMovementStatus();
    virtual void SetTurn(V2 &vTurn);
    virtual void SetTurnSpeed(float fTurnSpeed);
    virtual V2p GetMove();
    void SetMovementSpeedPrc(float fVal);
    virtual bool GetTurnHitmanFaceCameraDirection() const;
    virtual void GetCameraVector(V3 &v0);
    virtual void CalcSetMoveSpeedFromVect(M33 &m0, V3 &vRes, V2 &vMove);
    virtual void UpdateMovementSpeedMult();
    virtual float GetRecoilScaleX() const;
    virtual float GetRecoilScaleY() const;
    virtual void LoadObject(IInputSerializerStream &stream);
    virtual void SaveObject(IOutputSerializerStream &stream);
protected:
    V2 m_vMove;                                   // 0x004
    ZHM3MovementControl *m_pControl;              // 0x00c
};

class ZHitman3ControlMouseBase : public ZHitman3ControlBase {
public:
    ZHitman3ControlMouseBase(ZHM3MovementControl *pControl);
    virtual void Update();
    virtual void Activate();
    virtual void UpdateMovementSpeedMult();
private:
    int32 m_iMovementSpeedVal;                    // 0x010
    float m_fDesiredMovementSpeedPrc;             // 0x014
};

class ZHitman3ControlMouseStrafe : public ZHitman3ControlMouseBase {
public:
    ZHitman3ControlMouseStrafe(ZHM3MovementControl *pControl);
    virtual void Update();
    virtual void SetHitmanMovementStatus();
    virtual void GetCameraVector(V3 &v0);
    virtual void SetTurnSpeed(float fTurnSpeed);
    virtual float GetRecoilScaleX() const;
    virtual float GetRecoilScaleY() const;
    void UpdateTurn();
    void UpdateMovement();
};

class ZHitman3ControlTurnCalcFacingBase {
public:
    ZHitman3ControlTurnCalcFacingBase(ZHM3MovementControl *pControl);
    void CalcTurnSpeedFromVector(float *vTurnToVector, float fCosAngleConstraint);
    void SetupStrafeBitsTurnAround(V2 &vMove, V3 &vTurnTo);
private:
    ZHitman3 *m_pHitman;                          // 0x000
};

class ZHitman3ControlMouse : public ZHitman3ControlMouseBase, public ZHitman3ControlTurnCalcFacingBase {
public:
    ZHitman3ControlMouse(ZHM3MovementControl *pControl);
    virtual void Update();
    virtual void SetHitmanMovementStatus();
    virtual void SetTurn(V2 &vTurn);
    void UpdateTurn();
    void UpdateMovement();
    void SetHitmanMovementStatusStrafe();
    void SetHitmanMovementStatusNoTurnStrafeMode(V3 &v0);
    void SetHitmanMovementStatusStandStill();
private:
    float m_fStick1Length;                        // 0x01c
    float m_fStick1Angle;                         // 0x020
};

class ZHitman3ControlConsoleStrafe : public ZHitman3ControlBase {
public:
    ZHitman3ControlConsoleStrafe(ZHM3MovementControl *pControl);
    virtual void Update();
    virtual void GetCameraVector(V3 &v0);
    virtual void SetTurn(V2 &vTurn);
    void UpdateTurn();
    float GetMovementSpeedPrc();
    void UpdateMovement();
private:
    V2 m_vStick1;                                 // 0x010
    float m_fStick1Length;                        // 0x018
    float m_fStick1Angle;                         // 0x01c
    V2 m_vStick2;                                 // 0x020
    float m_fStick2Length;                        // 0x028
    float m_fStick2Angle;                         // 0x02c
};

class ZHitman3ControlConsole : public ZHitman3ControlBase, public ZHitman3ControlTurnCalcFacingBase {
public:
    ZHitman3ControlConsole(ZHM3MovementControl *pControl);
    virtual void Update();
    virtual void SetHitmanMovementStatus();
    virtual void SetTurn(V2 &vTurn);
    virtual void LoadObject(IInputSerializerStream &stream);
    virtual void SaveObject(IOutputSerializerStream &stream);
    void UpdateTurn();
    void UpdateMovement();
    float GetMovementSpeedPrc();
    void SetHitmanMovementStatusNoTurnStrafeMode(V3 &v0);
    void SetHitmanMovementStatusStrafe();
    void SetHitmanMovementStatusStandStill();
private:
    V2 m_vStick1;                                 // 0x014
    float m_fStick1Length;                        // 0x01c
    float m_fStick1Angle;                         // 0x020
    TIMETYPE m_fMovementStrafeTime;               // 0x024
};

class CEaseInOut : public RTP::cBase {
    friend struct cProperties;
public:
    CEaseInOut(float fValueOff, float fValueOn, float fDiff);
    virtual ~CEaseInOut();
    virtual void LoadObject(IInputSerializerStream &stream);
    virtual void SaveObject(IOutputSerializerStream &stream);
    void Reset();
    void Update();
    const ZPropertyInfo &GetProperties() const;
    static ZPropertyInfo Info;
    float GetValue() const { return m_fValue; }
    void SetActive(bool bActive) { m_bActive = bActive; }
private:
    float m_fValueOn;                             // 0x004
    float m_fValueOff;                            // 0x008
    float m_fDiff;                                // 0x00c
    float m_fValue;                               // 0x010
    bool m_bActive;                               // 0x014
};

typedef char check_zhitman3controlbase_size[(sizeof(void *) != 4 || (sizeof(ZHitman3ControlBase) == 0x10)) ? 1 : -1];
typedef char check_zhitman3controlmousebase_size[(sizeof(void *) != 4 || (sizeof(ZHitman3ControlMouseBase) == 0x18)) ? 1 : -1];
typedef char check_zhitman3controlmousestrafe_size[(sizeof(void *) != 4 || (sizeof(ZHitman3ControlMouseStrafe) == 0x18)) ? 1 : -1];
typedef char check_zhitman3controlconsolestrafe_size[(sizeof(void *) != 4 || (sizeof(ZHitman3ControlConsoleStrafe) == 0x30)) ? 1 : -1];
typedef char check_zhitman3controlmouse_size[(sizeof(void *) != 4 || (sizeof(ZHitman3ControlMouse) == 0x24)) ? 1 : -1];
typedef char check_zhitman3controlconsole_size[(sizeof(void *) != 4 || (sizeof(ZHitman3ControlConsole) == 0x28)) ? 1 : -1];
typedef char check_ceaseinout_size[(sizeof(void *) != 4 || (sizeof(CEaseInOut) == 0x18)) ? 1 : -1];

#endif
