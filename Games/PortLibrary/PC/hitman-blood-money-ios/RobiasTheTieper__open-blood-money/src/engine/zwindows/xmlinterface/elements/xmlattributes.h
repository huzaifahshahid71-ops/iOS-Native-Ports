#ifndef OPENBLOOD_INCLUDE_ENGINE_ZWINDOWS_XMLINTERFACE_ELEMENTS_XMLATTRIBUTES_H
#define OPENBLOOD_INCLUDE_ENGINE_ZWINDOWS_XMLINTERFACE_ELEMENTS_XMLATTRIBUTES_H

#include "openblood/engine_types.h"
#include "common/zstl/zstlstring.h"

const char *GetAttr(const char **atts, const char *name, bool bIgnoreCase);
bool ReadV2(V2 &v2, const char **atts, const char *pszAttributeName);
bool ReadFloat(float &fFloat, const char **atts, const char *pszAttributeName);
bool ReadInt(int32 &iInt, const char **atts, const char *pszAttributeName);
bool ReadText(char *pszString, const char *pszAttributeName, const char **atts);
bool ReadText(zstring &String, const char *pszAttributeName, const char **atts);
bool ReadBool(bool &bBool, const char **atts, const char *pszAttributeName, bool bIgnoreCase);

#endif
