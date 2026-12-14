#ifndef OPENBLOOD_INCLUDE_COMMON_ZSTL_ZSTLSTRING_H
#define OPENBLOOD_INCLUDE_COMMON_ZSTL_ZSTLSTRING_H

#include "openblood/engine_types.h"
#include "libraries/STLport-4.6.1/stlport/stl/_iterator.h"
#include "libraries/STLport-4.6.1/stlport/stl/_algobase.h"
#include "openblood/crt.h"

void *operator new(size_t size);
void operator delete(void *address);

namespace std {

template <class T>
inline const T &min(const T &a, const T &b) {
    return b < a ? b : a;
}

template <class T>
inline const T &max(const T &a, const T &b) {
    return a < b ? b : a;
}

template <class T>
struct string_char_traits;

template <>
struct string_char_traits<char> {
    static void assign(char &c1, const char &c2) { c1 = c2; }
    static unsigned int length(const char *s) { return strlen(s); }
    static char *assign(char *p, const char *s, unsigned int n) {
        return static_cast<char *>(memmove(p, s, n)) + n;
    }
    static int compare(const char *s1, const char *s2, unsigned int n) { return memcmp(s1, s2, n); }
    static char *copy(char *p, const char *s, unsigned int n) {
        return static_cast<char *>(memmove(p, s, n)) + n;
    }
};

inline void _Destroy(char *, char *) {}

inline char *uninitialized_copy(const char *__first, const char *__last, char *__result) {
    return static_cast<char *>(__copy_trivial(__first, __last, __result));
}

template <class T>
class allocator {
public:
    allocator() {}
    allocator(const allocator &) {}
    template <class U>
    allocator(const allocator<U> &) {}
    ~allocator() {}
    static T *allocate(unsigned int n) {
        return n != 0 ? static_cast<T *>(::operator new(n * sizeof(T))) : 0;
    }
    void deallocate(T *p, unsigned int) {
        if (p) {
            ::operator delete(p);
        }
    }
};

template <class CharT, class Alloc>
struct _AllocProxy : public Alloc {
    _AllocProxy(CharT *data, const Alloc &a) : Alloc(a), m_pData(data) {}
    CharT *m_pData;
};

template <class CharT, class Alloc>
class _String_base {
public:
    void _M_throw_length_error() const;
    void _M_throw_out_of_range() const;

protected:
    _String_base(const Alloc &a, unsigned int n) : m_pStart(0), m_pFinish(0), m_EndOfStorage(0, a) {
        m_pStart = Alloc::allocate(n);
        m_pFinish = m_pStart;
        m_EndOfStorage.m_pData = m_pStart + n;
    }
    explicit _String_base(const Alloc &a) : m_pStart(0), m_pFinish(0), m_EndOfStorage(0, a) {}
    _String_base() : m_pStart(0), m_pFinish(0), m_EndOfStorage(0, Alloc()) {}
    ~_String_base() {
        _M_deallocate_block();
    }

    static unsigned int max_size() {
        return static_cast<unsigned int>(-1) / sizeof(CharT);
    }

    void _M_allocate_block(unsigned int n);

    void _M_deallocate_block() {
        m_EndOfStorage.deallocate(m_pStart, m_EndOfStorage.m_pData - m_pStart);
    }

    CharT *m_pStart; // 0x0
    CharT *m_pFinish; // 0x4
    _AllocProxy<CharT, Alloc> m_EndOfStorage; // 0x8
};

template <class CharT, class Traits, class Alloc>
class basic_string : public _String_base<CharT, Alloc> {
public:
    basic_string();
    basic_string(const basic_string &s);
    basic_string(const CharT *s, const Alloc &a = Alloc());
    basic_string(const basic_string &s, unsigned int pos, unsigned int n, const Alloc &a = Alloc())
        : _String_base<CharT, Alloc>(a) {
        if (pos > s.m_pFinish - s.m_pStart) {
            this->_M_throw_out_of_range();
        } else {
            _M_range_initialize(s.m_pStart + pos, s.m_pStart + pos + min(n, static_cast<unsigned int>(s.m_pFinish - s.m_pStart) - pos));
        }
    }
    basic_string(const CharT *s, unsigned int n, const Alloc &a = Alloc())
        : _String_base<CharT, Alloc>(a) {
        _M_range_initialize(s, s + n);
    }
    ~basic_string() {
        _Destroy(this->m_pStart, this->m_pFinish + 1);
    }

    basic_string &operator=(const basic_string &s) {
        if (&s != this) {
            assign(s.m_pStart, s.m_pFinish);
        }
        return *this;
    }

    basic_string &assign(CharT *first, CharT *last) {
        _M_assign(first, last);
        return *this;
    }

    template <class Iterator>
    basic_string &append(Iterator first, Iterator last, const forward_iterator_tag &);

    basic_string &insert(unsigned int __pos, const CharT *__s) {
        if (__pos > static_cast<unsigned int>(this->m_pFinish - this->m_pStart)) {
            this->_M_throw_out_of_range();
        }
        unsigned int __len = strlen(__s);
        if (static_cast<unsigned int>(this->m_pFinish - this->m_pStart) > max_size() - __len) {
            this->_M_throw_length_error();
        }
        insert(this->m_pStart + __pos, __s, __s + __len, forward_iterator_tag());
        return *this;
    }

    template <class Iterator>
    void insert(CharT *__position, Iterator __first, Iterator __last, const forward_iterator_tag &);

    basic_string &append(const CharT *first, const CharT *last) {
        return append(first, last, random_access_iterator_tag());
    }

    basic_string &append(const CharT *s) {
        return append(s, s + strlen(s));
    }

    basic_string &operator+=(const CharT *s) {
        return append(s);
    }

    template <class Iterator>
    basic_string &append(Iterator first, Iterator last) {
        return append(first, last, random_access_iterator_tag());
    }

    basic_string &append(const basic_string &s) {
        return append(s.m_pStart, s.m_pFinish);
    }

    basic_string &operator+=(const basic_string &s) {
        return append(s);
    }

    static unsigned int max_size() {
        return _String_base<CharT, Alloc>::max_size() - 1;
    }

    CharT &operator[](unsigned int n) { return this->m_pStart[n]; }
    const CharT &operator[](unsigned int n) const { return this->m_pStart[n]; }

    void erase(CharT *first, CharT *last) {
        if (first != last) {
            memmove(first, last, 1);
            this->m_pFinish = this->m_pFinish - (last - first);
        }
    }

    unsigned int size() const {
        return this->m_pFinish - this->m_pStart;
    }

    basic_string substr(unsigned int __pos = 0, unsigned int __n = static_cast<unsigned int>(-1)) const {
        if (__pos > size()) {
            this->_M_throw_out_of_range();
        }
        return basic_string(this->m_pStart + __pos, min(__n, size() - __pos));
    }

    unsigned int capacity() const {
        return (this->m_EndOfStorage.m_pData - this->m_pStart) - 1;
    }

    CharT *begin() { return this->m_pStart; }
    CharT *end() { return this->m_pFinish; }
    const CharT *begin() const { return this->m_pStart; }
    const CharT *end() const { return this->m_pFinish; }

    void reserve(unsigned int n);

    static int _M_compare(const CharT *__f1, const CharT *__l1, const CharT *__f2, const CharT *__l2) {
        const int __n1 = __l1 - __f1;
        const int __n2 = __l2 - __f2;
        const int cmp = Traits::compare(__f1, __f2, min(__n1, __n2));
        return cmp != 0 ? cmp : (__n1 < __n2 ? -1 : (__n1 > __n2 ? 1 : 0));
    }

    void push_back(CharT __c) {
        if (this->m_pFinish + 1 == this->m_EndOfStorage.m_pData) {
            reserve(size() + max(size(), 1u));
        }
        this->m_pFinish[1] = 0;
        Traits::assign(this->m_pFinish[0], __c);
        ++this->m_pFinish;
    }

    typedef std::reverse_iterator<CharT *> reverse_iterator;

    reverse_iterator rbegin() {
        return reverse_iterator(end());
    }

    reverse_iterator rend() {
        return reverse_iterator(begin());
    }

protected:
    void _M_assign(CharT *first, CharT *last) {
        CharT *pCur = this->m_pStart;
        for (; first != last && pCur != this->m_pFinish; ++first, ++pCur) {
            *pCur = *first;
        }
        if (first == last) {
            erase(pCur, this->m_pFinish);
        } else {
            append(first, last, forward_iterator_tag());
        }
    }

    void _M_construct_null(CharT *__p) { *__p = 0; }

    static CharT *_S_copy_chars(const CharT *first, const CharT *last, CharT *dest) {
        return last == first ? dest : static_cast<CharT *>(memmove(dest, first, last - first)) + (last - first);
    }

    void _M_range_initialize(const CharT *first, const CharT *last) {
        unsigned int n = last - first;
        this->_M_allocate_block(n + 1);
        this->m_pFinish = _S_copy_chars(first, last, this->m_pStart);
        *this->m_pFinish = 0;
    }
};

template <class CharT, class Traits, class Alloc>
inline bool operator<(const basic_string<CharT, Traits, Alloc> &__x, const basic_string<CharT, Traits, Alloc> &__y) {
    return basic_string<CharT, Traits, Alloc>::_M_compare(__x.begin(), __x.end(), __y.begin(), __y.end()) < 0;
}
}

typedef std::basic_string<char, std::string_char_traits<char>, std::allocator<char> > zstring_Base;

class zstring : public zstring_Base {
public:
    zstring();
    zstring(const zstring &rhs);
    zstring(const zstring_Base &rhs);
    zstring(const char *s);
    zstring(const zstring &rhs, unsigned int pos, unsigned int n);
    zstring(const char *s, unsigned int n);
    zstring &operator=(const zstring &rhs);
    void format(const char *fmt, ...);

    void clean() {
        if (m_pStart != m_pFinish) {
            *m_pStart = 0;
            m_pFinish = m_pStart;
        }
    }

    const char *c_str() const { return m_pStart; }
    char *begin() { return m_pStart; }
    char *end() { return m_pFinish; }
    unsigned int size() const { return m_pFinish - m_pStart; }
    bool empty() const { return size() == 0; }
    int compare(const zstring &s) const;
    bool operator==(const zstring &s) const { return compare(s) == 0; }
    int compare(const zstring &s, int n) const;
    void to_upper();
    static void CStrToUTF8(char *outStr, const char *asciiStr, int bufferSize);

private:
    static const unsigned char m_aToLower[256];
    static const unsigned char m_aToUpper[256];
};

int memicmp(const void *ptr1, const void *ptr2, int lLength);

typedef char check_zstring_size[(sizeof(void *) != 4 || (sizeof(zstring) == 0xc)) ? 1 : -1];
typedef char check_zstring_align[(sizeof(void *) != 4 || (__alignof__(zstring) == 4)) ? 1 : -1];

#endif
