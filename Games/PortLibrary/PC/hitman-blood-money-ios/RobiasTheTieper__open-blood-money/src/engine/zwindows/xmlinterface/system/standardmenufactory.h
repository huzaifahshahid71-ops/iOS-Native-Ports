#ifndef OPENBLOOD_INCLUDE_ENGINE_ZWINDOWS_XMLINTERFACE_SYSTEM_STANDARDMENUFACTORY_H
#define OPENBLOOD_INCLUDE_ENGINE_ZWINDOWS_XMLINTERFACE_SYSTEM_STANDARDMENUFACTORY_H

class ZListDataInterface;
class ITableDataInterface;
class IWindowInterface;
class IGUIElement;
class ZMenuElements;

struct IMenuFactoryInterface {
    virtual ZListDataInterface *GetListDataInterface(const char *pszName) = 0;
    virtual ITableDataInterface *GetTableDataInterface(const char *pszName) = 0;
    virtual IWindowInterface *WindowFactory(const char *pszType, ZMenuElements *pMenuElements) = 0;
    virtual IGUIElement *GUIElementFactory(const char *pszType) = 0;
};

struct ZStandardMenuFactory : public IMenuFactoryInterface {
    virtual ZListDataInterface *GetListDataInterface(const char *pszName);
    virtual ITableDataInterface *GetTableDataInterface(const char *pszName);
    virtual IWindowInterface *WindowFactory(const char *pszType, ZMenuElements *pMenuElements);
    virtual IGUIElement *GUIElementFactory(const char *pszType);
};

#endif
