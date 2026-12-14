#ifndef OPENBLOOD_INCLUDE_COMMON_ZSTL_ZSTLTREE_H
#define OPENBLOOD_INCLUDE_COMMON_ZSTL_ZSTLTREE_H

#include "common/zstl/zstlrbtree.h"
#include "common/zstl/zstlvector.h"

namespace std {

template <class T1, class T2>
struct pair {
    typedef T1 first_type;
    typedef T2 second_type;
    T1 first;
    T2 second;
    pair() : first(T1()), second(T2()) {}
    pair(const T1 &__a, const T2 &__b) : first(__a), second(__b) {}
    template <class U1, class U2>
    pair(const pair<U1, U2> &__p) : first(__p.first), second(__p.second) {}
    pair(const pair<T1, T2> &__o) : first(__o.first), second(__o.second) {}
};

template <class T>
struct less {
    bool operator()(const T &__x, const T &__y) const { return __x < __y; }
};

template <class _Pair>
struct _Select1st {
    const typename _Pair::first_type &operator()(const _Pair &__x) const { return __x.first; }
};

template <class T>
struct _Rb_tree_node : public _Rb_tree_node_base {
    T _M_value_field; // 0x10
};

template <class T>
struct _Nonconst_traits {
    typedef T value_type;
    typedef T &reference;
    typedef T *pointer;
};

typedef _Rb_global<bool> _Rb_global_inst;

struct _Rb_tree_base_iterator {
    _Rb_tree_node_base *_M_node;
    bool operator==(const _Rb_tree_base_iterator &__y) const { return _M_node == __y._M_node; }
    bool operator!=(const _Rb_tree_base_iterator &__y) const { return _M_node != __y._M_node; }
};

template <class _Value, class _Traits>
struct _Rb_tree_iterator : public _Rb_tree_base_iterator {
    typedef _Value value_type;
    typedef typename _Traits::reference reference;
    typedef typename _Traits::pointer pointer;
    typedef _Rb_tree_iterator<_Value, _Traits> _Self;
    typedef _Rb_tree_node<_Value> *_Link_type;

    _Rb_tree_iterator() { _M_node = 0; }
    _Rb_tree_iterator(_Link_type __x) { _M_node = __x; }
    _Rb_tree_iterator(const _Rb_tree_iterator<_Value, _Nonconst_traits<_Value> > &__it) { _M_node = __it._M_node; }

    reference operator*() const { return _Link_type(_M_node)->_M_value_field; }
    pointer operator->() const { return &(operator*()); }

    _Self &operator++() {
        _M_node = _Rb_global_inst::_M_increment(_M_node);
        return *this;
    }
    _Self operator++(int) {
        _Self __tmp = *this;
        _M_node = _Rb_global_inst::_M_increment(_M_node);
        return __tmp;
    }
    _Self &operator--() {
        _M_node = _Rb_global_inst::_M_decrement(_M_node);
        return *this;
    }
    _Self operator--(int) {
        _Self __tmp = *this;
        _M_node = _Rb_global_inst::_M_decrement(_M_node);
        return __tmp;
    }
};

template <class T, class Alloc>
struct _Alloc_traits {
    typedef typename Alloc::template rebind<T>::other allocator_type;
};

template <class T, class U>
struct _Alloc_traits<T, allocator<U> > {
    typedef allocator<T> allocator_type;
};

template <class _Value, class T, class _MaybeReboundAlloc>
struct _STLP_alloc_proxy : public _MaybeReboundAlloc {
    _Value _M_data;
    _STLP_alloc_proxy(const _MaybeReboundAlloc &__a, _Value __p) : _MaybeReboundAlloc(__a), _M_data(__p) {}
};

template <class T, class Alloc>
struct _Rb_tree_base {
    typedef _Rb_tree_node<T> _Node;
    typedef typename _Alloc_traits<T, Alloc>::allocator_type allocator_type;
    typedef typename _Alloc_traits<_Node, Alloc>::allocator_type _M_node_allocator_type;

    _Rb_tree_base(const allocator_type &__a) : _M_header(_M_node_allocator_type(__a), 0) {
        _M_header._M_data = _M_header.allocate(1);
    }
    ~_Rb_tree_base() { _M_header.deallocate(_M_header._M_data, 1); }

    _STLP_alloc_proxy<_Node *, _Node, _M_node_allocator_type> _M_header; // 0x0
};

template <class _Key, class _Value, class _KeyOfValue, class _Compare, class _Alloc>
class _Rb_tree : public _Rb_tree_base<_Value, _Alloc> {
    typedef _Rb_tree_base<_Value, _Alloc> _Base;

protected:
    typedef _Rb_tree_node_base *_Base_ptr;
    typedef _Rb_tree_node<_Value> _Node;
    typedef bool _Color_type;

public:
    typedef _Key key_type;
    typedef _Value value_type;
    typedef value_type &reference;
    typedef _Rb_tree_node<_Value> *_Link_type;
    typedef unsigned int size_type;
    typedef typename _Base::allocator_type allocator_type;

protected:
    _Link_type _M_create_node(const value_type &__x) {
        _Link_type __tmp = this->_M_header.allocate(1);
        _Construct(&__tmp->_M_value_field, __x);
        return __tmp;
    }

    size_type _M_node_count; // 0x4
    _Compare _M_key_compare; // 0x8

    _Link_type &_M_root() const { return (_Link_type &)this->_M_header._M_data->_M_parent; }
    _Link_type &_M_leftmost() const { return (_Link_type &)this->_M_header._M_data->_M_left; }
    _Link_type &_M_rightmost() const { return (_Link_type &)this->_M_header._M_data->_M_right; }

    static _Link_type &_S_left(_Link_type __x) { return (_Link_type &)(__x->_M_left); }
    static _Link_type &_S_right(_Link_type __x) { return (_Link_type &)(__x->_M_right); }
    static _Link_type &_S_parent(_Link_type __x) { return (_Link_type &)(__x->_M_parent); }
    static reference _S_value(_Link_type __x) { return __x->_M_value_field; }
    static const _Key &_S_key(_Link_type __x) { return _KeyOfValue()(_S_value(__x)); }
    static _Color_type &_S_color(_Link_type __x) { return (_Color_type &)(__x->_M_color); }

    static _Link_type &_S_left(_Base_ptr __x) { return (_Link_type &)(__x->_M_left); }
    static _Link_type &_S_right(_Base_ptr __x) { return (_Link_type &)(__x->_M_right); }
    static _Link_type &_S_parent(_Base_ptr __x) { return (_Link_type &)(__x->_M_parent); }
    static reference _S_value(_Base_ptr __x) { return ((_Link_type)__x)->_M_value_field; }
    static const _Key &_S_key(_Base_ptr __x) { return _KeyOfValue()(_S_value(_Link_type(__x))); }
    static _Color_type &_S_color(_Base_ptr __x) { return (_Color_type &)(_Link_type(__x)->_M_color); }

public:
    typedef _Rb_tree_iterator<value_type, _Nonconst_traits<value_type> > iterator;

private:
    iterator _M_insert(_Base_ptr __x, _Base_ptr __y, const value_type &__v, _Base_ptr __w = 0);
    void _M_erase(_Link_type __x);

public:
    _Rb_tree(const _Compare &__comp, const allocator_type &__a)
        : _Rb_tree_base<_Value, _Alloc>(__a), _M_node_count(0), _M_key_compare(__comp) {
        _M_empty_initialize();
    }
    ~_Rb_tree() { clear(); }

private:
    void _M_empty_initialize() {
        _S_color(this->_M_header._M_data) = _S_rb_tree_red;
        _M_root() = 0;
        _M_leftmost() = this->_M_header._M_data;
        _M_rightmost() = this->_M_header._M_data;
    }

public:
    _Compare key_comp() const { return _M_key_compare; }
    iterator begin() { return iterator(_M_leftmost()); }
    iterator end() { return iterator(this->_M_header._M_data); }
    bool empty() const { return _M_node_count == 0; }
    size_type size() const { return _M_node_count; }

    pair<iterator, bool> insert_unique(const value_type &__x);
    iterator insert_unique(iterator __position, const value_type &__x);

    void clear() {
        if (_M_node_count != 0) {
            _M_erase(_M_root());
            _M_leftmost() = this->_M_header._M_data;
            _M_root() = 0;
            _M_rightmost() = this->_M_header._M_data;
            _M_node_count = 0;
        }
    }

    template <class _KT>
    iterator find(const _KT &__x) { return iterator(_M_find(__x)); }

private:
    template <class _KT>
    _Rb_tree_node<_Value> *_M_find(const _KT &__k) const {
        _Link_type __y = this->_M_header._M_data;
        _Link_type __x = _M_root();

        while (__x != 0)
            if (!_M_key_compare(_S_key(__x), __k))
                __y = __x, __x = _S_left(__x);
            else
                __x = _S_right(__x);
        if (__y == this->_M_header._M_data || _M_key_compare(__k, _S_key(__y)))
            __y = this->_M_header._M_data;
        return __y;
    }

    _Link_type _M_lower_bound(const key_type &__k) const {
        _Link_type __y = this->_M_header._M_data;
        _Link_type __x = _M_root();

        while (__x != 0)
            if (!_M_key_compare(_S_key(__x), __k))
                __y = __x, __x = _S_left(__x);
            else
                __x = _S_right(__x);

        return __y;
    }

public:
    iterator lower_bound(const key_type &__x) { return iterator(_M_lower_bound(__x)); }
};

template <class _Key, class _Value, class _KeyOfValue, class _Compare, class _Alloc>
typename _Rb_tree<_Key, _Value, _KeyOfValue, _Compare, _Alloc>::iterator
_Rb_tree<_Key, _Value, _KeyOfValue, _Compare, _Alloc>::_M_insert(_Rb_tree_node_base *__x_, _Rb_tree_node_base *__y_,
    const _Value &__v, _Rb_tree_node_base *__w_) {
    _Link_type __w = (_Link_type)__w_;
    _Link_type __x = (_Link_type)__x_;
    _Link_type __y = (_Link_type)__y_;
    _Link_type __z;

    if (__y == this->_M_header._M_data || (__w == 0 && (__x != 0 || _M_key_compare(_KeyOfValue()(__v), _S_key(__y))))) {
        __z = _M_create_node(__v);
        _S_left(__y) = __z;
        if (__y == this->_M_header._M_data) {
            _M_root() = __z;
            _M_rightmost() = __z;
        } else if (__y == _M_leftmost())
            _M_leftmost() = __z;
    } else {
        __z = _M_create_node(__v);
        _S_right(__y) = __z;
        if (__y == _M_rightmost())
            _M_rightmost() = __z;
    }
    _S_parent(__z) = __y;
    _S_left(__z) = 0;
    _S_right(__z) = 0;
    _Rb_global_inst::_Rebalance(__z, this->_M_header._M_data->_M_parent);
    ++_M_node_count;
    return iterator(__z);
}

template <class _Key, class _Value, class _KeyOfValue, class _Compare, class _Alloc>
pair<_Rb_tree_iterator<_Value, _Nonconst_traits<_Value> >, bool>
_Rb_tree<_Key, _Value, _KeyOfValue, _Compare, _Alloc>::insert_unique(const _Value &__v) {
    _Link_type __y = this->_M_header._M_data;
    _Link_type __x = _M_root();
    bool __comp = true;
    while (__x != 0) {
        __y = __x;
        __comp = _M_key_compare(_KeyOfValue()(__v), _S_key(__x));
        __x = __comp ? _S_left(__x) : _S_right(__x);
    }
    iterator __j = iterator(__y);
    if (__comp)
        if (__j == begin())
            return pair<iterator, bool>(_M_insert(__y, __y, __v), true);
        else
            --__j;
    if (_M_key_compare(_S_key(__j._M_node), _KeyOfValue()(__v)))
        return pair<iterator, bool>(_M_insert(__x, __y, __v), true);
    return pair<iterator, bool>(__j, false);
}

template <class _Key, class _Value, class _KeyOfValue, class _Compare, class _Alloc>
typename _Rb_tree<_Key, _Value, _KeyOfValue, _Compare, _Alloc>::iterator
_Rb_tree<_Key, _Value, _KeyOfValue, _Compare, _Alloc>::insert_unique(iterator __position, const _Value &__v) {
    if (__position._M_node == this->_M_header._M_data->_M_left) {
        if (size() <= 0)
            return insert_unique(__v).first;

        if (_M_key_compare(_KeyOfValue()(__v), _S_key(__position._M_node)))
            return _M_insert(__position._M_node, __position._M_node, __v);
        else {
            bool __comp_pos_v = _M_key_compare(_S_key(__position._M_node), _KeyOfValue()(__v));

            if (__comp_pos_v == false)
                return __position;

            iterator __after = __position;
            ++__after;

            if (__after._M_node == this->_M_header._M_data)
                return _M_insert(0, __position._M_node, __v, __position._M_node);

            if (_M_key_compare(_KeyOfValue()(__v), _S_key(__after._M_node))) {
                if (_S_right(__position._M_node) == 0)
                    return _M_insert(0, __position._M_node, __v, __position._M_node);
                else
                    return _M_insert(__after._M_node, __after._M_node, __v);
            } else {
                return insert_unique(__v).first;
            }
        }
    } else if (__position._M_node == this->_M_header._M_data) {
        if (_M_key_compare(_S_key(_M_rightmost()), _KeyOfValue()(__v)))
            return _M_insert(0, _M_rightmost(), __v, __position._M_node);
        else
            return insert_unique(__v).first;
    } else {
        iterator __before = __position;
        --__before;

        bool __comp_v_pos = _M_key_compare(_KeyOfValue()(__v), _S_key(__position._M_node));

        if (__comp_v_pos && _M_key_compare(_S_key(__before._M_node), _KeyOfValue()(__v))) {
            if (_S_right(__before._M_node) == 0)
                return _M_insert(0, __before._M_node, __v, __before._M_node);
            else
                return _M_insert(__position._M_node, __position._M_node, __v);
        } else {
            iterator __after = __position;
            ++__after;

            bool __comp_pos_v = !__comp_v_pos;
            if (!__comp_v_pos)
                __comp_pos_v = _M_key_compare(_S_key(__position._M_node), _KeyOfValue()(__v));

            if ((!__comp_v_pos) && __comp_pos_v && (__after._M_node == this->_M_header._M_data || _M_key_compare(_KeyOfValue()(__v), _S_key(__after._M_node)))) {
                if (_S_right(__position._M_node) == 0)
                    return _M_insert(0, __position._M_node, __v, __position._M_node);
                else
                    return _M_insert(__after._M_node, __after._M_node, __v);
            } else {
                if (__comp_v_pos == __comp_pos_v)
                    return __position;
                else
                    return insert_unique(__v).first;
            }
        }
    }
}

template <class _Key, class _Value, class _KeyOfValue, class _Compare, class _Alloc>
void _Rb_tree<_Key, _Value, _KeyOfValue, _Compare, _Alloc>::_M_erase(_Rb_tree_node<_Value> *__x) {
    while (__x != 0) {
        _M_erase(_S_right(__x));
        _Link_type __y = _S_left(__x);
        _Destroy(&__x->_M_value_field);
        this->_M_header.deallocate(__x, 1);
        __x = __y;
    }
}

template <class _Key, class _Tp, class _Compare = less<_Key>, class _Alloc = allocator<pair<const _Key, _Tp> > >
class map {
public:
    typedef _Key key_type;
    typedef pair<const _Key, _Tp> value_type;
    typedef _Rb_tree<key_type, value_type, _Select1st<value_type>, _Compare, _Alloc> _Rep_type;
    typedef typename _Rep_type::allocator_type allocator_type;
    typedef typename _Rep_type::iterator iterator;

    map() : _M_t(_Compare(), allocator_type()) {}

    _Compare key_comp() const { return _M_t.key_comp(); }
    iterator begin() { return _M_t.begin(); }
    iterator end() { return _M_t.end(); }
    bool empty() const { return _M_t.empty(); }
    unsigned int size() const { return _M_t.size(); }
    _Tp &operator[](const key_type &__k) {
        iterator __i = lower_bound(__k);
        if (__i == end() || key_comp()(__k, (*__i).first))
            __i = insert(__i, value_type(__k, _Tp()));
        return (*__i).second;
    }
    pair<iterator, bool> insert(const value_type &__x) { return _M_t.insert_unique(__x); }
    iterator insert(iterator position, const value_type &__x) { return _M_t.insert_unique(position, __x); }
    void clear() { _M_t.clear(); }
    iterator find(const key_type &__x) { return _M_t.find(__x); }
    iterator lower_bound(const key_type &__x) { return _M_t.lower_bound(__x); }

private:
    _Rep_type _M_t;
};

}

#endif
