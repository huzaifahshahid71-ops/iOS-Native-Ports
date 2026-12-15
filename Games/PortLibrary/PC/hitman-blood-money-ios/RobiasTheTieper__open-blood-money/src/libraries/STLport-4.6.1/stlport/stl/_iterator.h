#ifndef OPENBLOOD_INCLUDE_LIBRARIES_STLPORT_4_6_1_STLPORT_STL__ITERATOR_H
#define OPENBLOOD_INCLUDE_LIBRARIES_STLPORT_4_6_1_STLPORT_STL__ITERATOR_H

#include "libraries/STLport-4.6.1/stlport/stl/_iterator_base.h"

namespace std {

template <class Iterator>
struct iterator_traits {
    typedef typename Iterator::value_type value_type;
    typedef typename Iterator::reference reference;
};

template <class T>
struct iterator_traits<T *> {
    typedef T value_type;
    typedef T &reference;
};

template <class Iterator>
class reverse_iterator {
public:
    typedef reverse_iterator<Iterator> self;

    Iterator current;

    reverse_iterator() {}
    explicit reverse_iterator(Iterator x) : current(x) {}
    reverse_iterator(const self &other) : current(other.current) {}

    Iterator base() const { return current; }

    typename iterator_traits<Iterator>::reference operator*() const {
        Iterator tmp = current;
        return *--tmp;
    }

    self &operator++() {
        --current;
        return *this;
    }

    self operator++(int) {
        self tmp = *this;
        --current;
        return tmp;
    }
};

template <class Iterator>
inline bool operator==(const reverse_iterator<Iterator> &a, const reverse_iterator<Iterator> &b) {
    return a.current == b.current;
}

template <class Iterator>
inline bool operator!=(const reverse_iterator<Iterator> &a, const reverse_iterator<Iterator> &b) {
    return a.current != b.current;
}

}

#endif
