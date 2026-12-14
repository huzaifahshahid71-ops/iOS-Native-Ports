#ifndef OPENBLOOD_INCLUDE_COMMON_ZSTL_ZSTLRBTREE_H
#define OPENBLOOD_INCLUDE_COMMON_ZSTL_ZSTLRBTREE_H

namespace std {

const bool _S_rb_tree_red = false;
const bool _S_rb_tree_black = true;

struct _Rb_tree_node_base {
    bool _M_color;                  // 0x00
    _Rb_tree_node_base *_M_parent;  // 0x04
    _Rb_tree_node_base *_M_left;    // 0x08
    _Rb_tree_node_base *_M_right;   // 0x0c
};

template <class _Dummy>
class _Rb_global {
public:
    static void _Rebalance(_Rb_tree_node_base *__x, _Rb_tree_node_base *&__root);
    static _Rb_tree_node_base *_M_increment(_Rb_tree_node_base *__node);
    static _Rb_tree_node_base *_M_decrement(_Rb_tree_node_base *__node);
    static void _Rotate_left(_Rb_tree_node_base *__x, _Rb_tree_node_base *&__root);
    static void _Rotate_right(_Rb_tree_node_base *__x, _Rb_tree_node_base *&__root);
};

}

#endif
