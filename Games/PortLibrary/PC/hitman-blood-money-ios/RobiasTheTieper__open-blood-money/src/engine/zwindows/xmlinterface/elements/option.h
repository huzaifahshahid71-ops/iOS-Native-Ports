#ifndef OPENBLOOD_INCLUDE_ENGINE_ZWINDOWS_XMLINTERFACE_ELEMENTS_OPTION_H
#define OPENBLOOD_INCLUDE_ENGINE_ZWINDOWS_XMLINTERFACE_ELEMENTS_OPTION_H

#include "engine/zwindows/xmlinterface/elements/navigator.h"

class IOptionsInterface {
public:
    virtual int GetOptionValue(const char *pszName, int iDefault) = 0;
    virtual void SetOptionValue(const char *pszName, int iValue, int iFlags) = 0;
    virtual void SaveOptions(int *piValues, int iFirst, int iCount) = 0;
    virtual void LoadOptions(const int *piValues, int iFirst, int iCount) = 0;
    virtual int GetSize() = 0;
    virtual void SetFeedback(bool bFeedback) = 0;
};

class ZOption : public IGUIElement {
public:
    ZOption();
    virtual int32 GetOptionValue();
    virtual void SetOptionValue(int32 iValue);
    virtual ZGUIElementLink Setup(float *v2Pos, ZResourceManager *pResourceManager, ZWINGROUP *pParent);
    virtual void Cancel();
    virtual void readParams(const char **atts, ZMenuElements *pMenuElements);

    void SetUpperBound(int32 iUpperBound) { m_iUpperBound = iUpperBound; }

protected:
    int32 m_iLowerBound;
    int32 m_iUpperBound;
    int32 m_iStep;
    int32 m_iBackup;
    bool m_bTakeFocus;
    int m_iOption;
    IOptionsInterface *m_pOptionInterface;
    zstring m_sOption;
};

typedef char check_zoption_size[(sizeof(void *) != 4 || (sizeof(ZOption) == 0x90)) ? 1 : -1];

#endif
