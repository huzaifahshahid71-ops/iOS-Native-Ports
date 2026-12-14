#ifndef OPENBLOOD_INCLUDE_ENGINE_ZSTDLIB_SIMPLEXML_H
#define OPENBLOOD_INCLUDE_ENGINE_ZSTDLIB_SIMPLEXML_H

class SimpleXML {
public:
    enum Types {
        XML_START = 0,
        XML_END = 1,
        XML_STARTEND = 2,
        XML_COMMENT = 3,
        XML_ERROR = 4,
        XML_ENDOFDATA = 5
    };

    SimpleXML() {}
    int XML_Parse(char *buffer, int length, int isFinal);
    int XML_GetCurrentLineNumber();
    int XML_GetErrorCode();
    const char *GetAttr(const char **atts, const char *name);
    virtual void startElement(const char *name, const char **atts);
    virtual void endElement(const char *name);

private:
    char *m_pStart;
    char *m_pEnd;
    char *m_p;
    int m_Len;
    char *m_pTag;
    int m_nAttributes;
    const char *m_Attributes[100];
    Types getElement();
    Types printError(const char *message);
};

typedef char check_simplexml_size[(sizeof(void *) != 4 || (sizeof(SimpleXML) == 0x1ac)) ? 1 : -1];

#endif
