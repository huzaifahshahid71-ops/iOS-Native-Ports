#ifndef OPENBLOOD_INCLUDE_COMMON_ZSTL_ZSTLSTRINGIMPL_H
#define OPENBLOOD_INCLUDE_COMMON_ZSTL_ZSTLSTRINGIMPL_H

#include "common/zstl/zstlstring.h"

template <class CharT, class Traits, class Alloc>
std::basic_string<CharT, Traits, Alloc>::basic_string() : _String_base<CharT, Alloc>(Alloc(), 8) {
    *this->m_pStart = 0;
}

template <class CharT, class Traits, class Alloc>
std::basic_string<CharT, Traits, Alloc>::basic_string(const basic_string &s) {
    _M_range_initialize(s.m_pStart, s.m_pFinish);
}

template <class CharT, class Alloc>
void std::_String_base<CharT, Alloc>::_M_allocate_block(unsigned int n) {
    if (n <= max_size() && n != 0) {
        m_pStart = Alloc::allocate(n);
        m_pFinish = m_pStart;
        m_EndOfStorage.m_pData = m_pStart + n;
    } else {
        _M_throw_length_error();
    }
}

template <class CharT, class Traits, class Alloc>
std::basic_string<CharT, Traits, Alloc>::basic_string(const CharT *s, const Alloc &a) : _String_base<CharT, Alloc>(a) {
    _M_range_initialize(s, s + strlen(s));
}

template <class CharT, class Traits, class Alloc>
void std::basic_string<CharT, Traits, Alloc>::reserve(unsigned int __res_arg) {
    if (__res_arg >= capacity()) {
        if (__res_arg > max_size())
            this->_M_throw_length_error();

        unsigned int __n = __res_arg + 1;
        CharT *__new_start = this->m_EndOfStorage.allocate(__n);
        CharT *__new_finish = __new_start;

        __new_finish = uninitialized_copy(this->m_pStart, this->m_pFinish, __new_start);
        _M_construct_null(__new_finish);

        _Destroy(this->m_pStart, this->m_pFinish + 1);
        this->_M_deallocate_block();
        this->m_pStart = __new_start;
        this->m_pFinish = __new_finish;
        this->m_EndOfStorage.m_pData = __new_start + __n;
    }
}

template <class CharT, class Traits, class Alloc>
template <class Iterator>
std::basic_string<CharT, Traits, Alloc> &std::basic_string<CharT, Traits, Alloc>::append(Iterator first, Iterator last, const forward_iterator_tag &) {
    if (first != last) {
        const unsigned int oldSize = this->m_pFinish - this->m_pStart;
        int n = last - first;
        if (static_cast<unsigned int>(n) > max_size() || oldSize > max_size() - static_cast<unsigned int>(n)) {
            this->_M_throw_length_error();
        }
        if (oldSize + n > this->m_EndOfStorage.m_pData - this->m_pStart - 1) {
            const unsigned int length = oldSize + max(oldSize, static_cast<unsigned int>(n)) + 1;
            CharT *newStart = Alloc::allocate(length);
            CharT *newFinish = _S_copy_chars(this->m_pStart, this->m_pFinish, newStart);
            newFinish = _S_copy_chars(first, last, newFinish);
            *newFinish = 0;
            this->_M_deallocate_block();
            this->m_pStart = newStart;
            this->m_pFinish = newFinish;
            this->m_EndOfStorage.m_pData = newStart + length;
        } else {
            Iterator second = first;
            ++second;
            _S_copy_chars(second, last, this->m_pFinish + 1);
            this->m_pFinish[n] = 0;
            *this->m_pFinish = *first;
            this->m_pFinish += n;
        }
    }
    return *this;
}

#endif
