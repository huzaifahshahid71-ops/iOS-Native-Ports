#ifndef OPENBLOOD_INCLUDE_LIBRARIES_STLPORT_4_6_1_STLPORT_STL__ITERATOR_BASE_H
#define OPENBLOOD_INCLUDE_LIBRARIES_STLPORT_4_6_1_STLPORT_STL__ITERATOR_BASE_H

namespace std {

struct forward_iterator_tag {};
struct bidirectional_iterator_tag : forward_iterator_tag {};
struct random_access_iterator_tag : bidirectional_iterator_tag {};

}

#endif
