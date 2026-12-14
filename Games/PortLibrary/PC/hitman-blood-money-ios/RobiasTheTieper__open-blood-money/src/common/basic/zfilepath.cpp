#include "common/basic/zfilepath.h"
#include "common/zstl/zstlstringimpl.h"
#include "openblood/crt.h"

// 0x0010aef4: ZFilePath::ZFilePath (28 bytes)
ZFilePath::ZFilePath() {
    SetValue("");
}

// 0x0010af10: ZFilePath::ZFilePath (20 bytes)
ZFilePath::ZFilePath(const char *path) {
    SetValue(path);
}

// 0x0010af24: ZFilePath::FileNamePart (396 bytes)
ZFilePath ZFilePath::FileNamePart(bool bNeedExtension) const {
    bool hasExtension = false;
    const char *filename = m_Value + strlen(m_Value);
    while (filename != m_Value) {
        if (*filename == '.') {
            hasExtension = true;
        } else if (*filename == '/') {
            ++filename;
            break;
        }
        --filename;
    }
    if (hasExtension) {
        ZFilePath result(filename);
        return result;
    }
    if (bNeedExtension) {
        ZFilePath result("");
        return result;
    }
    ZFilePath result(filename);
    return result;
}

// 0x0010b0b0: ZFilePath::WithoutExtension (192 bytes)
ZFilePath ZFilePath::WithoutExtension() const {
    char path[260];
    strcpy(path, m_Value);
    char *extension = path + strlen(path);
    while (extension != path) {
        if (*extension == '.') {
            *extension = 0;
            break;
        }
        if (*extension-- == '/') {
            break;
        }
    }
    ZFilePath result(path);
    return result;
}

// 0x0010b170: ZFilePath::IsEmpty (12 bytes)
bool ZFilePath::IsEmpty() const {
    return m_CharCount == 0;
}

// 0x0010b17c: ZFilePath::Append (208 bytes)
void ZFilePath::Append(const ZFilePath &path) {
    if (path.IsEmpty()) {
        return;
    }
    char *end = m_Value + m_CharCount;
    if (!IsEmpty() && end[-1] != '/') {
        *end++ = '/';
        ++m_CharCount;
    }
    if (path.m_CharCount && path.m_Value[0] == '/') {
        strcpy(end, path.m_Value + 1);
        m_CharCount += path.m_CharCount - 1;
    } else {
        strcpy(end, path.m_Value);
        m_CharCount += path.m_CharCount;
    }
}

// 0x0010b24c: ZFilePath::Clear (12 bytes)
void ZFilePath::Clear() {
    m_Value[0] = 0;
    m_CharCount = 0;
}

// 0x0010b258: ZFilePath::SetValue (92 bytes)
void ZFilePath::SetValue(const char *path) {
    char *q = m_Value;
    while (*path != 0) {
        if (*path == '\\') {
            *q = '/';
        } else {
            *q = *path;
        }
        ++path;
        ++q;
    }
    *q = 0;
    m_CharCount = q - m_Value;
}

// 0x004386a0: std::basic_string<char, std::string_char_traits<char>, std::allocator<char> >::basic_string (136 bytes)
template zstring_Base::basic_string(const zstring_Base &);

// 0x00438728: std::basic_string<char, std::string_char_traits<char>, std::allocator<char> >::reserve (208 bytes)
template void zstring_Base::reserve(unsigned int);

// 0x004387f8: std::basic_string<char, std::string_char_traits<char>, std::allocator<char> >::append<char const*> (404 bytes)
template zstring_Base &zstring_Base::append<const char *>(const char *, const char *, const std::forward_iterator_tag &);

// 0x0043898c: std::basic_string<char, std::string_char_traits<char>, std::allocator<char> >::~basic_string (44 bytes)
template zstring_Base::~basic_string();
