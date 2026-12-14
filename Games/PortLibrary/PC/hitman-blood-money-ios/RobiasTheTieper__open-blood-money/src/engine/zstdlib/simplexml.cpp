#include "engine/zstdlib/simplexml.h"
#include "openblood/crt.h"

namespace {

// 0x00119eb0: (anonymous namespace)::skip (128 bytes)
void skip(char *&p, char *pEnd) {
    while (p < pEnd && (*p <= ' ' || *p == '.' || *p == '-' || *p == '_' || *p == ':'))
        p++;
    if (p == pEnd)
        p = 0;
}

// 0x00119f30: (anonymous namespace)::getsym (252 bytes)
char *getsym(char *&p, char *pEnd) {
    char *pStart = p;
    if (*p++ == '"') {
        pStart = p;
        while (p < pEnd && *p != '"')
            p++;
    } else {
        while (p < pEnd && (isalnum(*p) || *p == '.' || *p == '-' || *p == '_' || *p == ':'))
            p++;
    }
    return p == pEnd ? 0 : pStart;
}

}

// 0x0011a02c: SimpleXML::printError (8 bytes)
SimpleXML::Types SimpleXML::printError(const char *message) {
    return XML_ERROR;
}

// 0x0011a034: SimpleXML::getElement (872 bytes)
SimpleXML::Types SimpleXML::getElement() {
    m_nAttributes = 0;
    m_Attributes[0] = 0;
    m_pTag = 0;
    char e;
    Types ret;
    skip(m_p, m_pEnd);
    if (!m_p)
        return XML_ENDOFDATA;

    if (m_p < m_pEnd + 3 && m_p[0] == '<' && m_p[1] == '!' && m_p[2] == '-' && m_p[3] == m_p[2]) {
        char *p = m_p;
        while (m_pStart + 2 < p && p < m_pEnd && !(*p == '>' && p[-1] == '-' && p[-2] == p[-1]))
            p++;
        if (p == m_pEnd)
            return printError("Missing end of comment");
        ret = XML_COMMENT;
        m_p = p + 1;
    } else {
        if (*m_p != '<')
            return printError("Invalid XML format");

        m_p++;

        if (*m_p == '/') {
            m_p++;
            m_pTag = getsym(m_p, m_pEnd);
            if (*m_p != '>')
                return printError("Missing '>'");
            *m_p++ = 0;
            ret = XML_END;
        } else {
            m_pTag = getsym(m_p, m_pEnd);
            if (!m_pTag)
                return printError("EOF in symbol");

            e = *m_p;
            *m_p++ = 0;

            if (e == '>')
                ret = XML_START;
            else if (e == '/') {
                if (*m_p++ != '>')
                    return printError("Missing '>'");
                ret = XML_STARTEND;
            } else {
                for (skip(m_p, m_pEnd); isalpha(*m_p); skip(m_p, m_pEnd)) {
                    char *pAttr;
                    char *pValue;
                    pAttr = getsym(m_p, m_pEnd);
                    skip(m_p, m_pEnd);
                    if (!m_p || *m_p != '=')
                        return printError("Missing '='");
                    *m_p++ = 0;
                    pValue = getsym(m_p, m_pEnd);
                    if (!m_p)
                        return printError("Attribute ");
                    *m_p++ = 0;
                    if (pAttr && pValue) {
                        if (m_nAttributes >= 99)
                            return printError("Attribute overflow");
                        m_Attributes[m_nAttributes++] = pAttr;
                        m_Attributes[m_nAttributes++] = pValue;
                        m_Attributes[m_nAttributes] = 0;
                    }
                }
                ret = XML_START;
                if (*m_p == '/') {
                    m_p++;
                    ret = XML_STARTEND;
                }
                if (*m_p++ != '>')
                    return printError("Missing '>'");
            }
        }
    }
    return ret;
}

// 0x0011a39c: SimpleXML::XML_Parse (164 bytes)
int SimpleXML::XML_Parse(char *buffer, int length, int isFinal) {
    m_pStart = buffer;
    m_pEnd = buffer + length;
    m_p = buffer;
    Types type;
    while ((type = getElement()) < XML_ERROR) {
        if (type == XML_START || type == XML_STARTEND) {
            startElement(m_pTag, m_Attributes);
        }
        if (type == XML_END || type == XML_STARTEND) {
            endElement(m_pTag);
        }
    }
    return type != XML_ERROR;
}

// 0x0011a440: SimpleXML::GetAttr (96 bytes)
const char *SimpleXML::GetAttr(const char **atts, const char *name) {
    for (int i = 0; atts[i]; i += 2) {
        if (!strcmp(atts[i], name)) {
            return atts[i + 1];
        }
    }
    return 0;
}

#if !defined(OPENBLOOD_TARGET_PS2)
void SimpleXML::startElement(const char *, const char **) {}
#endif
