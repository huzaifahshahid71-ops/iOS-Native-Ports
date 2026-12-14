#ifndef OPENBLOOD_INCLUDE_ENGINE_ZWINDOWS_XMLINTERFACE_ELEMENTS_ELEMENTINTERFACE_H
#define OPENBLOOD_INCLUDE_ENGINE_ZWINDOWS_XMLINTERFACE_ELEMENTS_ELEMENTINTERFACE_H

#include "engine/zwindows/xmlinterface/system/resourcemanager.h"

// Name tables IGUIElement::readParams searches for the "Font" and "Alignment"
// attributes. The debug record keeps both as file-scope types of this unit.
struct SFontTypeName {
    ZResourceManager::EFontType eType;
    const char *pszName;
};

struct SAlignmentName {
    ZResourceManager::EAlignment eAlignment;
    const char *pszName;
};

#endif
