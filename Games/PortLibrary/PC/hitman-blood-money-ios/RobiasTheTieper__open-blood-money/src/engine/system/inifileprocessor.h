#ifndef OPENBLOOD_INCLUDE_ENGINE_SYSTEM_INIFILEPROCESSOR_H
#define OPENBLOOD_INCLUDE_ENGINE_SYSTEM_INIFILEPROCESSOR_H

struct MYSTR;

class ZIniFileParserSimple {
public:
    ZIniFileParserSimple();
    ~ZIniFileParserSimple();
    MYSTR ProcessCmdLine(const char *szCmdLine);
    bool ParseIniFile(char *pszFileData);
};

#endif
