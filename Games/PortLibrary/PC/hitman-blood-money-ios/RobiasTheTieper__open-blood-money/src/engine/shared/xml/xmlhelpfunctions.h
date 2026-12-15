#ifndef OPENBLOOD_INCLUDE_ENGINE_SHARED_XML_XMLHELPFUNCTIONS_H
#define OPENBLOOD_INCLUDE_ENGINE_SHARED_XML_XMLHELPFUNCTIONS_H

#include "openblood/engine_types.h"

class zstring;

const char *GetAttr(const char **atts, const char *name, bool bIgnoreCase);
bool ReadInt(int32 &iInt, const char **atts, const char *pszAttributeName);
bool ReadFloat(float &fFloat, const char **atts, const char *pszAttributeName);
bool ReadUIntHex(uint32 &iUInt, const char **atts, const char *pszAttributeName);
bool ReadBool(bool &bBool, const char **atts, const char *pszAttributeName, bool bIgnoreCase);
bool ReadText(char *pszString, const char *pszAttributeName, const char **atts);
bool ReadText(zstring &String, const char *pszAttributeName, const char **atts);
bool ReadAlignment(uint32 &iAlignment, const char **atts);
bool ReadActivateButton(int32 &iButton, const char **atts, const char *pszAttributeName);
bool ReadMoveButton(int32 &iButton, const char **atts, const char *pszAttributeName);

#endif
