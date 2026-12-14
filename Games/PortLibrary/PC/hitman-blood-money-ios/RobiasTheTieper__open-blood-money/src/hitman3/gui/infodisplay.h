#ifndef OPENBLOOD_INCLUDE_HITMAN3_GUI_INFODISPLAY_H
#define OPENBLOOD_INCLUDE_HITMAN3_GUI_INFODISPLAY_H

#include "openblood/engine_types.h"
#include "engine/zwindows/winevent.h"
#include "common/zstl/zstlstring.h"
#include "engine/zstdlib/zstackarray.h"
#include "hitman3/gui/osdsound.h"
#include "hitman3/characters/hm3itemtype.h"

class ZCHAROBJ;
class ZWINPIC;

enum OSD_ELEMENT {
    OSDELEM_ACTIONDISPLAY = 0,
    OSDELEM_COMPASS = 1,
    OSDELEM_WEAPONDISPLAY = 2,
    OSDELEM_HEALTH = 3,
    OSDELEM_EXCLAMATIONMARK = 4,
    OSDELEM_HINT = 5,
    OSDELEM_ALL = 6
};

template <>
void CWinEvent<ZWINGROUP>::Init();

struct ZSimpleDisplayLayoutCheck;

#include "engine/geomsbase/zpropertyinfo.h"

namespace RTP { struct ZPropertyInfo; }
class ZSimpleDisplay : public CWinEvent<ZWINGROUP> {
    friend struct ZSimpleDisplayLayoutCheck;
    friend class ZInfoDisplay;

public:
    ZSimpleDisplay();
    virtual ~ZSimpleDisplay() {}
    virtual void Init2();
    virtual void LoadSave(ISerializerStream &stream, bool isSaving);
    void SetrTextOutline(const REF &ref);
    void SetrText(const REF &ref);
    void GetrText(REF &ref);
    void GetrTextOutline(REF &ref);
    const ZPropertyInfo &GetProperties() const;
    static ZPropertyInfo Info;
    void Init();
    void End();
    void CopyData(ZEventBase *pSource);
    virtual bool AllClear();
    virtual void SetModified(bool bModified);
    virtual void ChangeText(zstring szText, int32 iColor, float fTime);
    void FrameUpdate();
    bool UpdateFades(bool &bFadingIn, bool &bFadingOut, float &fDisplayTime, float &fShowTime, float &fTargetVisibility, float &fCurrentVisibility);
    void SetText(const char *pText, float fTime);
    void ClearText();
    void SetColor(int32 lColor);
    void Draw(ZDrawBuffer *pDrawBuffer, ZCameraSpace *pCameraSpace, const float *m0, const float *p0);

public:
    ZCHAROBJ *m_pCurrentTextFront;    // 0x30
    ZCHAROBJ *m_pCurrentTextOutline;  // 0x34
private:
    zstring m_szTargetText;           // 0x38
    int32 m_iTargetColor;             // 0x44
    float m_fTargetTime;              // 0x48
protected:
    REF m_rText;                      // 0x4c
    REF m_rTextOutline;               // 0x50
    REF m_rSymbol;                    // 0x54
protected:
    bool m_bAutoFadeout;              // 0x58
    unsigned char unknown_059[3];     // 0x59 alignment
protected:
    zstring m_sTotalString;           // 0x5c
private:
    REF m_rFont;                      // 0x68
    float m_fTargetVisibility;        // 0x6c
public:
    float m_fCurrentVisibility;       // 0x70
private:
    float m_fDisplayTime;             // 0x74
    float m_fShowTime;                // 0x78
    bool m_bShow;                     // 0x7c
    bool m_bFadingIn;                 // 0x7d
    bool m_bFadingOut;                // 0x7e
    bool m_bClearing;                 // 0x7f
};

typedef char check_zsimpledisplay_size[(sizeof(void *) != 4 || (sizeof(ZSimpleDisplay) == 0x80)) ? 1 : -1];
typedef char check_zsimpledisplay_align[(sizeof(void *) != 4 || (__alignof__(ZSimpleDisplay) == 4)) ? 1 : -1];
#if defined(OPENBLOOD_TARGET_PS2)
struct ZSimpleDisplayLayoutCheck {
    typedef char check_zsimpledisplay_front_offset[((unsigned int)&(((ZSimpleDisplay *)0)->m_pCurrentTextFront) == 0x30) ? 1 : -1];
    typedef char check_zsimpledisplay_symbol_offset[((unsigned int)&(((ZSimpleDisplay *)0)->m_rSymbol) == 0x54) ? 1 : -1];
};
#endif

class ZWeaponDisplay : public ZSimpleDisplay {
    friend struct cProperties;
public:
    ZWeaponDisplay();
    virtual ~ZWeaponDisplay();
    const ZPropertyInfo &GetProperties() const;
    static ZPropertyInfo Info;
    void PostInit();
    void CopyData(ZEventBase *pSource);
    void UpdateWeaponBullets(int32 lNumBullets, int32 lNumSpareBullets);
    void ClearWeapon();
    void FrameUpdate();
    void SetModified(bool bModified);
    void SetCurrentItem(EHM3ItemType itemType, bool bLarge);
    void Init2();
    void LoadSave(ISerializerStream &stream, const bool isSaving);
    void Draw(ZDrawBuffer *pDrawBuffer, ZCameraSpace *pCameraSpace, const float *m0, const float *p0);
private:
    REF m_rBulletInfo;                // 0x80
    REF m_rBulletInfoOutline;         // 0x84
    REF m_rItemFrameLarge;            // 0x88
    ZCHAROBJ *m_pBulletInfoFront;     // 0x8c
    ZCHAROBJ *m_pBulletInfoOutline;   // 0x90
    ZWINPIC *m_pItemFrameLarge;       // 0x94
    int32 m_lNumBullets;              // 0x98
    int32 m_lNumSpareBullets;         // 0x9c
    bool m_bShowWeapon;               // 0xa0
    bool m_bShowBulletInfo;           // 0xa1
    unsigned char unknown_0a2[2];
    float m_fBeltFeedAdd;             // 0xa4
};

typedef char check_zweapondisplay_size[(sizeof(void *) != 4 || (sizeof(ZWeaponDisplay) == 0xa8)) ? 1 : -1];

class ZInfoDisplay : public ZSimpleDisplay {
    friend struct cProperties;
public:
    friend class ZHM3InfoList;
    friend class ZHM3TrainingPrev;
    friend class ZHM3TrainingNext;
    friend class ZHM3TrainingInfo;
    enum eInfoType {
        IT_Info = 0,
        IT_Warning = 1,
        IT_Hint = 2,
        IT_Tickoff = 3
    };
    struct sInfoStruct {
        eInfoType eType;
        char pText[512];
        uint32 iSRef;
        OSD_ELEMENT eActiveOsdElement;
        float timeAdded;
    };
    ZInfoDisplay();
    virtual ~ZInfoDisplay();
    const ZPropertyInfo &GetProperties() const;
    static ZPropertyInfo Info;
    void AddInfo(const char *pText, float fTime, bool bShowExclamationMark);
    void AddWarning(const char *pText, float fTime, bool bShowExclamationMark);
    void AddHint(const char *pText, float fTime, bool bAddToQueue, OSD_ELEMENT eOsdElement, bool bShowExclamationMark, const char *pLocaleKey);
    void ShowTickoffMark(bool bShow, float fTime);
    void ShowExclamationMark(bool bShow, float fTime, bool bPIPSound);
    bool IsShowingText() { return m_bIsShowingText; }
    bool AllClear();
    void FrameUpdate();
    void Add(const char *pPreText, const char *pText, float fTime, eInfoType eType, OSD_ELEMENT eOsdElement, bool bShowExclamationMark, const char *pLocaleKey);
    void Init2();
    void LoadSave(ISerializerStream &stream, const bool isSaving);
    void Draw(ZDrawBuffer *pDrawBuffer, ZCameraSpace *pCameraSpace, const float *m0, const float *p0, char iParts);
private:
    const char *m_sInfoStr;           // 0x80
    const char *m_sWarningStr;        // 0x84
    const char *m_sHintStr;           // 0x88
    ZStackArrayInsert<30, sInfoStruct, TIMETYPE> m_InfoHistory; // 0x8c
    ZWINPIC *m_pSymbol;               // 0x3ee8
    ZWINPIC *m_pTickoffMark;          // 0x3eec
    bool m_bAddToQueue;               // 0x3ef0
    unsigned char unknown_3ef1[3];
    float m_fTickOffTargetVisibility; // 0x3ef4
    float m_fTickOffVisibility;       // 0x3ef8
    float m_fTickOffDisplayTime;      // 0x3efc
    float m_fTickOffShowTime;         // 0x3f00
    float m_fExclamationTargetVisibility; // 0x3f04
    float m_fExclamationVisibility;   // 0x3f08
    float m_fExclamationDisplayTime;  // 0x3f0c
    float m_fExclamationShowTime;     // 0x3f10
    bool m_bTickOffFadingIn;          // 0x3f14
    bool m_bTickOffFadingOut;         // 0x3f15
    bool m_bExclamationFadingIn;      // 0x3f16
    bool m_bExclamationFadingOut;     // 0x3f17
    bool m_bIsShowingText;            // 0x3f18
    unsigned char unknown_3f19[3];
    REF m_rSymbol;                    // 0x3f1c
    REF m_rTickoffMark;               // 0x3f20
};

typedef char check_zinfodisplay_size[(sizeof(void *) != 4 || (sizeof(ZInfoDisplay) == 0x3f24)) ? 1 : -1];

#endif
