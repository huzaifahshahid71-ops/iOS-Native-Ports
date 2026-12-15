#ifndef OPENBLOOD_INCLUDE_HITMAN3_CAMERA_HM3OVERLAYCAMERACLASS_H
#define OPENBLOOD_INCLUDE_HITMAN3_CAMERA_HM3OVERLAYCAMERACLASS_H

#include "openblood/engine_types.h"
#include "engine/geomsbase/zpropertyinfo.h"
#include "engine/geomsbase/zcamera.h"
#include "engine/geomsbase/zgroup.h"

namespace RTP { struct ZPropertyInfo; }
#include "engine/geomsbase/zgeomvalidator.h"

class ZGEOMCLASSINFO;
class ZGROUP;
class ZWINPIC;
class ZSaveGame;
class ZLoadGame;
class ZHM3Camera;
class ZHM3ScopeNumberDisplay;
class IView;

class ZHM3OverlayCameraClass : public ZCAMERA {
    friend struct cProperties;
public:
    enum EOverlayType {
        eNone = 0,
        eSniper = 1,
        eBinoculars = 2,
        eKeyhole = 3,
        eCloset = 4,
        eEventCameraOverlay = 5
    };

    enum EBorderType {
        eTop = 0,
        eLeft = 1
    };

    ZHM3OverlayCameraClass(const char *Name, ZBaseGeom *pBaseGeom);
    virtual ~ZHM3OverlayCameraClass();
    virtual void ClassInit();
    virtual void CopyData(const ZGEOM *pZSourceGeom);
    virtual void ClassFrameUpdate();
    virtual bool Save(ZSaveGame *pSaveGame);
    virtual bool Load(ZLoadGame *pLoadGame);
    void GetSniper(REF &ref);
    void GetBinoculars(REF &ref);
    void GetKeyhole(REF &ref);
    void GetEventCameraOverlay(REF &rRef);
    void GetCloset(REF &rRef);
    void GetObjectIdAndMask(TypeID &id, TypeID &mask) const;
    ZGEOMCLASSINFO *GetOldClassInfo() const;
    static ZGEOMCLASSINFO &m_OldClassInfo;
    TypeID GetObjectId() const;
    static TypeID m_Id;
    static TypeID m_Mask;
    const ZPropertyInfo &GetProperties() const;
    static ZPropertyInfo Info;
    bool PostLoad(ISerializerStream &stream);
    void ActivateOverlay(EOverlayType eType, IView *pView);
    void DeactivateOverlay(IView *pView);
    void SetViewSize(float fXMin, float fYMin, float fXMax, float fYMax);
    void UpdateBorder();
    void SetupTopLeftBorder(float fWidth, float fHeight);
    void HideTopLeftBorder(bool bHide);
    void SetBorderType(EBorderType eType) { m_eBorderType = eType; }
    bool HasShutter() const { return m_pShutter != 0; }
    bool IsZoomShutterActive() const { return m_bZoomShutterActive; }
    bool GetChangeFOV() { return m_iChangeFOVStatus == 1; }
    void StartZoomShutter();
    void EndZoomShutter();
    void UpdateShutter();
    void UpdateOverlayEaseIn();
    void UpdateOverlayBumpDistance();
    void UpdateRotateGroup();
    void UpdateDigits();
    void UpdateViewPosition(float *m0, float *p0);
    void SetSniper(const REF &ref);
    void SetActiveOverlay(ZGROUP *pOverlay) { m_pActiveOverlay = pOverlay; }
    void SetBinoculars(const REF &ref);
    void SetKeyhole(const REF &ref);
    void SetEventCameraOverlay(const REF &rRef);
    void SetCloset(const REF &rRef);
    void BumpDistanceToOverlay(float fDistance);
private:
    friend class ZHM3Camera;
    ZMSG m_msgGetFrameNr; // 0x18c
    ZMSG m_msgActivate; // 0x18e
    ZGROUP *m_pActiveOverlay; // 0x190
    bool m_bUseEaseIn; // 0x194
    float m_fOverlayDistance; // 0x198
    float m_fOverlayEaseInDistance; // 0x19c
    float m_fOverlayBumpDistance; // 0x1a0
    ZGROUP *m_pSniperOverlay; // 0x1a4
    ZGROUP *m_pKeyholeOverlay; // 0x1a8
    ZGROUP *m_pBinocularOverlay; // 0x1ac
    ZGROUP *m_pClosetOverlay; // 0x1b0
    ZGROUP *m_pEventCameraOverlay; // 0x1b4
    uint32 m_ViewSize[4]; // 0x1b8
    ZWINPIC *m_pBorderSeperator; // 0x1c8
    ZWINPIC *m_pBorderTopLeft; // 0x1cc
    ZWINPIC *m_pBorderBottomRight; // 0x1d0
    EBorderType m_eBorderType; // 0x1d4
    EOverlayType m_eCurrentOverLayType; // 0x1d8
    ZGROUP *m_pShutter; // 0x1dc
    ZGROUP *m_pSniperShutter; // 0x1e0
    ZGROUP *m_pRotateGroup; // 0x1e4
    ZHM3ScopeNumberDisplay *m_pDistanceDigitsGroup; // 0x1e8
    ZHM3ScopeNumberDisplay *m_pZoomDigitsGroup; // 0x1ec
    M33 m_mShutterOffset; // 0x1f0
    V3 m_vShutterOffset; // 0x214
    bool m_bZoomShutterActive; // 0x220
    int32 m_iChangeFOVStatus; // 0x224
};

typedef char check_zhm3overlaycameraclass_size[(sizeof(void *) != 4 || (sizeof(ZHM3OverlayCameraClass) == 0x228)) ? 1 : -1];

struct SSpriteArray;
struct SSpriteArrayElementRaw;

class ZHM3ScopeNumberDisplay : public ZGROUP {
public:
    ZHM3ScopeNumberDisplay(const char *pName, ZBaseGeom *pBaseGeom) : ZGROUP(pName, pBaseGeom) {}
    void GetObjectIdAndMask(TypeID &id, TypeID &mask) const;
    ZGEOMCLASSINFO *GetOldClassInfo() const;
    static ZGEOMCLASSINFO &m_OldClassInfo;
    TypeID GetObjectId() const;
    static TypeID m_Id;
    static TypeID m_Mask;
    const ZPropertyInfo &GetProperties() const;
    static ZPropertyInfo Info;
    virtual void ClassInit();
    bool WantDrawBufferControl();
    bool DrawBufferViewUpdate(ZDrawBuffer *pDrawBuffer, ZCameraSpace *pCameraSpace);
    void SetNumber(float fValue);
private:
    endian_uint32 *m_pPrims; // 0x4c
    SSpriteArray *m_pSpriteArrays; // 0x50
    SSpriteArrayElementRaw *m_pSprites; // 0x54
    uint32 m_iNumDigits; // 0x58
};

typedef char check_zhm3scopenumberdisplay_size[(sizeof(void *) != 4 || (sizeof(ZHM3ScopeNumberDisplay) == 0x5c)) ? 1 : -1];

#endif
