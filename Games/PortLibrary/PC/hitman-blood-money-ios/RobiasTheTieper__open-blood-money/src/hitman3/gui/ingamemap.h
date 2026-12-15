#ifndef OPENBLOOD_INCLUDE_HITMAN3_GUI_INGAMEMAP_H
#define OPENBLOOD_INCLUDE_HITMAN3_GUI_INGAMEMAP_H

#include "openblood/engine_types.h"
#include "engine/serializerlib/ext_zmsg.h"
#include "engine/geomsbase/cbaseevent.h"
#include "engine/zwindows/winevent.h"
#include "openblood/crt.h"
class ZGEOM;
class ZGROUP;
class CMapIconDraw;
class ZCHAROBJ;
struct SSpriteArray;
struct SSpriteArrayElementRaw;
class ISerializerStream;
#include "engine/geomsbase/zpropertyinfo.h"
#include "engine/zstdlib/zrtstring.h"
#include "engine/zstdlib/zstackarray.h"
#include "engine/geomsextend/zitem.h"
#include "engine/geomsbase/zstdobj.h"
#include "engine/zstdlib/reftab.h"
#include "engine/system/actions_new.h"

// A map group links a world room group to its map group and display name.
struct SMapGroup {
    REF rWorldGroup;    // 0x00
    REF rMapGroup;      // 0x04
    const char *szName; // 0x08
    uint32 iIndex;      // 0x0c
};

enum EAnimMode {
    none = 0,
    scale = 1,
    jump = 2,
    alpha = 4,
    saturation = 8,
    big = 16,
    small = 32
};

enum EIconAlignment {
    center = 0,
    left = 1,
    right = 2,
    top = 3,
    bottom = 4,
    left_legend = 5
};

// One entry of the map icon sprite atlas: source rectangle, tint, animation and
// the highest difficulty level that still shows the icon.
struct SIconDef {
    int16 u;                 // 0x00
    int16 v;                 // 0x02
    int16 w;                 // 0x04
    int16 h;                 // 0x06
    uint32 iColor;           // 0x08
    EAnimMode eAnimMode;     // 0x0c
    bool bRotate;            // 0x10
    uint8 iMaxDifficulty;    // 0x11
    unsigned char unknown_012[0x2];
};

typedef char check_sicondef_size[(sizeof(SIconDef) == 0x14) ? 1 : -1];

struct SIconBase {
    REF rGeomObj;
    bool bVisible;
};

struct SIconInstance : SIconBase {
    uint32 iIconIndex;
};

// SMapText derives from SIconBase in the original and packs szText into its tail padding.
struct SMapText {
    SMapText() { memset(szText, 0, sizeof(szText)); }
    REF rGeomObj; // 0x00
    bool bVisible; // 0x04
    char szText[128]; // 0x05
    uint32 iColor; // 0x88
    EAnimMode eAnimMode; // 0x8c
    float fSize; // 0x90
    int8 iAlignment; // 0x94
    bool bRotate; // 0x95
    unsigned char unknown_096[0x2];
};

typedef char check_smaptext_size[(sizeof(void *) != 4 || (sizeof(SMapText) == 0x98)) ? 1 : -1];

// CBaseEvent<ZGEOM> adds 4 bytes after the 0x2c-byte ZEventBase header.
class CMapText : public CBaseEvent<ZGEOM> {
public:
    CMapText() {}
    virtual ~CMapText();
    const ZPropertyInfo &GetProperties() const;
    static ZPropertyInfo Info;
    void Init();
    void Init2();
    void End();
    bool PostLoad(ISerializerStream &stream);
    void LoadSave(ISerializerStream &stream, const bool bSaving);
    int32 Command(ZMSG Msg, void *pData);
    void Show(bool bShow);
    void SetColor(const uint32 &iColor);
    void GetColor(uint32 &iColor);
    void SetAnimation(const ZBitfield<EAnimMode> &eMode);
    void GetAnimation(ZBitfield<EAnimMode> &eMode);
    void SetLocaleId(const ZRTString &szText);
    void GetLocaleId(ZRTString &szText);
    void SetVisible(const bool &bVisible);
    void GetVisible(bool &bVisible);
    void SetRotate(const bool &bRotate);
    void GetRotate(bool &bRotate);
    void SetSize(const float &fSize);
    void GetSize(float &fSize);
    void SetAlignment(const EIconAlignment &eAlignment);
    void GetAlignment(EIconAlignment &EAlignment);
private:
    SMapText m_Instance; // 0x30
};

typedef char check_cmaptext_size[(sizeof(void *) != 4 || (sizeof(CMapText) == 0xc8)) ? 1 : -1];

class CMapObject : public CBaseEvent<ZGEOM> {
public:
    virtual ~CMapObject();
    enum EIconType {
        SewerHole = 0,
        Ladder = 1,
        InterestPoint = 2,
        PowerSwitch = 3,
        Elevator = 4,
        Vehicle = 5,
        StairsDown = 6,
        StairsUp = 7,
        ExitPoint = 8,
        Pickup = 9,
        Hitman = 10,
        Enemy = 11,
        Neutral = 12,
        Target = 13,
        None = 14,
        Animal = 15,
        EnemyDead = 16,
        NeutralDead = 17,
        TargetDead = 18,
        AnimalDead = 19,
        Police = 20,
        PoliceDead = 21,
        Helicopter = 22,
        VIP = 23,
        VIPDead = 24,
        Stairs = 25,
        ICA = 26,
        Guardquarters = 27,
        OptionalTarget = 28,
        DeadOptionalTarget = 29
    };
    const ZPropertyInfo &GetProperties() const;
    static ZPropertyInfo Info;
    static ZMessageResolver s_msgShowIcon;
    static ZMessageResolver s_msgDeactivateIcon;
    void Init();
    void Init2();
    void CopyData(ZEventBase *pSource);
    void LoadSave(ISerializerStream &stream, const bool bSaving);
    int32 Command(ZMSG Msg, void *pData);
    void Show(bool bShow);
    void SetIcon(const EIconType &eIcon);
    void GetIcon(EIconType &eIcon);
    void SetVisible(const bool &bVisible);
    void GetVisible(bool &bVisible);
private:
    SIconInstance m_Instance; // 0x30
};

typedef char check_cmapobject_size[(sizeof(void *) != 4 || (sizeof(CMapObject) == 0x3c)) ? 1 : -1];

class CMapGroup : public CBaseEvent<ZGROUP> {
    friend struct cProperties;
public:
    CMapGroup() { m_szName.m_StringObject = 0; }
    virtual ~CMapGroup();
    const ZPropertyInfo &GetProperties() const;
    static ZPropertyInfo Info;
    void Init2();
    void CopyData(ZEventBase *pSource);
    void End();
private:
    ZRTString m_szName; // 0x30
    REF m_rWorldGroup; // 0x34
};

typedef char check_cmapgroup_size[(sizeof(void *) != 4 || (sizeof(CMapGroup) == 0x38)) ? 1 : -1];

class CIngameMap : public CWinEvent<ZWINDOW> {
    friend struct cProperties;
public:
    CIngameMap();
    virtual ~CIngameMap();
    void CopyData(ZEventBase *pSource);
    virtual void PostInit();
    virtual void Init2();
    virtual bool PostLoad(ISerializerStream &stream);
    virtual bool OnCommand(uint32 iCommand);
    virtual bool OnKeyUp(uint32 lKey);
    virtual bool OnKeyDown(uint32 lKey);
    virtual bool OnWindowOpen(REF rPrev, bool bPush);
    virtual bool OnWindowClose(REF rPrev, bool bPop);
    void End();
    void GetLegendGroup(REF &legend_group);
    void SetLegendGroup(const REF &legend_group);
    virtual void AddMapGroup(REF rMapGroup, const char *szMapName, REF rWorldRoom);
    virtual void OpenMap();
    virtual void CloseMap();
    virtual void AddIcon(const SIconInstance *pIcon, bool bForceShow);
    virtual SIconInstance *GetIcon(REF rGeom);
    virtual void RemoveIcon(const SIconInstance *pIcon);
    virtual void AddText(const SMapText *pText);
    virtual void RemoveText(const SMapText *pText);
    virtual void NotifyUpdate(REF rObject);
    void LoadSave(ISerializerStream &stream, const bool bSaving);
    void LoadSaveSelfOnly(ISerializerStream &stream, bool bSaving);
    void ReassignCurrentMapAfterLoad();
    void ActivateIcons(bool bActivate);
    void InitZoomPanLimits();
    void SetCurrentMap(SMapGroup *pNewMapGroup, bool bLegend);
    const ZPropertyInfo &GetProperties() const;
    static ZPropertyInfo Info;
private:
    void FrameUpdate();
    void PositionUpdate();
    void CloseMapList();
    void OpenMapList();
    void ShowMouse(bool bShow);
    void HideAll();
    void InitMapButtons();
    void ScaleSubs();
    void UpdateMapPosition(float fx, float fy, float fScale, bool bResetMouse);
    void UpdateIconPositions(float fScale);
    bool IsIconVisible(const SIconBase *pIcon, SMapGroup *pCurrentMap);
    SMapGroup *FindMapGroup(ZGEOM *pObject);
    Action::ZHandle m_ahLegend;        // 0x030
    Action::ZHandle m_ahSelect;        // 0x03c
    Action::ZHandle m_ahCamLeft;       // 0x048
    Action::ZHandle m_ahCamRight;      // 0x054
    Action::ZHandle m_ahCamUp;         // 0x060
    Action::ZHandle m_ahCamDown;       // 0x06c
    Action::ZHandle m_ahMoveUp;        // 0x078
    Action::ZHandle m_ahMoveDown;      // 0x084
    Action::ZHandle m_ahPrev;          // 0x090
    Action::ZHandle m_ahNext;          // 0x09c
    Action::ZHandle m_ahMenu;          // 0x0a8
    Action::ZHandle m_ahMap;           // 0x0b4
    REF m_rBackgroundCamera;           // 0x0c0
    REF m_rMapCamera;                  // 0x0c4
    REF m_rOverlayCamera;              // 0x0c8
    REF m_rIconCamera;                 // 0x0cc
    REF m_rIconGroup;                  // 0x0d0
    REF m_rReferenceCamera;            // 0x0d4
    REF m_rZoomCursor;                 // 0x0d8
    REF m_rPanCursor;                  // 0x0dc
    REF m_rBackgroundGroup;            // 0x0e0
    REF m_rOverlayGroup;               // 0x0e4
    REF m_rZoomBox;                    // 0x0e8
    REF m_rSelectionList;              // 0x0ec
    REF m_rCurrentMapTitle;            // 0x0f0
    REF m_rLegendButton;               // 0x0f4
    REFTAB32 m_rtButtons;              // 0x0f8
    REF m_rCompass;                    // 0x1a4
    SMapGroup *m_pLegendGroup;         // 0x1a8
    REF m_rReferenceMap;               // 0x1ac
    REFTAB m_rtGroups;                 // 0x1b0
    int32 m_iCurrentMapIndexOffset;    // 0x1cc
    CMapIconDraw *m_pDraw;             // 0x1d0
    REFTAB m_rtIcons;                  // 0x1d4
    REFTAB m_rtTexts;                  // 0x1f0
    V2 m_v2MapPosition;                // 0x20c
    V2 m_v2MousePosition;              // 0x214
    V3 m_vOldCamPos;                   // 0x21c
    V3 m_vOldZoomBoxPos;               // 0x228
    V3 m_vZoomPanMin;                  // 0x234
    V3 m_vZoomPanMax;                  // 0x240
    M33 m_mBoxMat;                     // 0x24c
    float m_fZoomBoxStartScale;        // 0x270
    float m_fZoomBoxEndScale;          // 0x274
    float m_fCurrentScale;             // 0x278
    float m_fScalePul;                 // 0x27c
    V2 m_v2SubScale;                   // 0x280
    V2 m_v2MouseStartPosition;         // 0x288
    float m_fMouseDownTime;            // 0x290
    ZGROUP *m_pCurSniperOverlay;       // 0x294
    bool m_bMapListOpen;               // 0x298
    bool m_bShowingLegend;             // 0x299
    bool m_bScopecameraDeactivatedOnWindowOpen; // 0x29a
    bool m_bMouseInside;               // 0x29b
    bool m_bMouseMoving;               // 0x29c
    bool m_bLMouseDown;                // 0x29d
    bool m_bCrossHack;                 // 0x29e
    bool m_bWasEnable4_3CutOff;        // 0x29f
    bool m_bZoom_Pressed;              // 0x2a0
    bool m_bPan_Pressed;               // 0x2a1
    SREF m_sound_Moving;               // 0x2a4
    uint32 m_lRemMaxFrameInterval;     // 0x2a8
    SMapGroup *m_pCurrentMap;          // 0x2ac
    SMapGroup *m_pLastMap;             // 0x2b0
    REF m_rTmpMapGroup;                // 0x2b4
    REF m_rTmpWorldGroup;              // 0x2b8
    REF m_rHintObject;                 // 0x2bc
    TIMETYPE m_fHintTimeout;           // 0x2c0
};

typedef char check_cingamemap_size[(sizeof(void *) != 4 || (sizeof(CIngameMap) == 0x2c4)) ? 1 : -1];

namespace RTP { struct ZPropertyInfo; }
#include "engine/geomsbase/zgeomvalidator.h"
#include "engine/enginedata/enginedatabase.h"
#include "engine/zstdlib/zmath.h"

class ZGEOMCLASSINFO;
void ExchangeReftabWithData(ISerializerStream &stream, const bool bSaving, REFTAB *pReftab);
void InsertIcons(ZGROUP *pParent, const char *szText);
class ZDrawBuffer;
class ZCameraSpace;
extern ZEngineDataBase *g_pEngineData;
class CMapIconDraw : public ZSTDOBJ {
public:
    CMapIconDraw(const char *pName, ZBaseGeom *pBaseGeom) : ZSTDOBJ(pName, pBaseGeom) {
        g_pEngineData->GetSceneCom()->SetVal("rmapicondraw", GetRef(), CCOM_TYPE_GEOMREF);
    }
    virtual ~CMapIconDraw();
    virtual void LoadSave(ISerializerStream &stream, const bool bSaving);
    virtual const ZPropertyInfo &GetProperties() const;
    virtual TypeID GetObjectId() const;
    virtual void GetObjectIdAndMask(TypeID &id, TypeID &mask) const;
    virtual ZGEOMCLASSINFO *GetOldClassInfo() const;
    virtual void CalcCenSize();
    virtual bool WantDrawBufferControl();
    virtual bool DrawBufferViewUpdate(ZDrawBuffer *pDrawBuffer, ZCameraSpace *pCameraSpace);
    virtual void ClassInit();
    virtual void Draw(ZDrawBuffer *pDrawBuffer, ZCameraSpace *pCameraSpace);
    static ZGEOMCLASSINFO &m_OldClassInfo;
    static TypeID m_Id;
    static TypeID m_Mask;
    static ZPropertyInfo Info;
    void Clear();
    void GetTextObjects(REFTAB32 &text_objects);
    void SetTextObjects(const REFTAB32 &text_objects);
    struct SMatPos {
        V3 vPos; // 0x00
        M33 mPos; // 0x0c
    };
    struct SIconInfo {
        uint32 m_iIcon; // 0x00
        REF m_rBaseGeom; // 0x04
        SMatPos m_sLastPos; // 0x08
    };
    SIconInfo *AddIcon(uint32 iIcon, REF rBaseGeom);
    void AddText(const SMapText *pText);
    ZStackArray<256, SIconInfo> m_Icons; // 0x10
private:
    void CreateUV(SSpriteArrayElementRaw *pSprite, const float *m0, uint32 iIconIndex);
    void CalcAnimValues(const EAnimMode eFlags, float *pScale, float *pOffset, uint32 *pColor);
    void DrawIcons(ZDrawBuffer *pDrawBuffer, ZCameraSpace *pCameraSpace);
    void DrawText(ZDrawBuffer *pDrawBuffer, ZCameraSpace *pCameraSpace);
    float GetAnimTime(float fMin, float fMax, float fFreq);
    void AllocIconSprites();
    ZStackArray<32, SMapText> m_Texts; // 0x3814
    ZStackArray<32, ZCHAROBJ *> m_TextObjects; // 0x4b18
    uint32 *m_pPrims; // 0x4b9c
    SSpriteArray *m_pSpriteArrays; // 0x4ba0
    SSpriteArrayElementRaw *m_pSprites; // 0x4ba4
public:
    float m_fScale; // 0x4ba8
};

typedef char check_cmapicondraw_size[(sizeof(void *) != 4 || (sizeof(CMapIconDraw) == 0x4bac)) ? 1 : -1];

#endif
