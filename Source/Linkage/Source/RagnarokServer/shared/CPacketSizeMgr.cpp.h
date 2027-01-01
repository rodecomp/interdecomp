#pragma once

#include "RagnarokServer/shared/CPacketSizeMgr.h"

namespace std {
typedef pair<const int, CPacketSizeMgr::PacketSize> PacketSizePair;
typedef _Tree_node<PacketSizePair, void*> PacketSizeNode;
typedef _Tmap_traits<int, CPacketSizeMgr::PacketSize, less<int>, allocator<PacketSizePair>, 0> PacketSizeTraits;
typedef _Tree_val<_Tree_simple_types<PacketSizePair> > PacketSizeTreeVal;

// OFFSET: 0x00447635
// FUNCTION: fn_02598
template <>
_Tree<PacketSizeTraits>::~_Tree() noexcept {
  _Tidy();
}

// OFFSET: 0x004509A7
// FUNCTION: fn_02606
template <>
void _Tree<PacketSizeTraits>::_Erase(PacketSizeNode* _Rootnode) {
  for (PacketSizeNode* _Pnode = _Rootnode; !_Pnode->_Isnil; _Rootnode = _Pnode) {
    _Erase(_Pnode->_Right);
    _Pnode = _Pnode->_Left;
    _Alnode& _Al = this->_Getal();
    _Alnode_traits::destroy(_Al, addressof(_Rootnode->_Myval));
    PacketSizeNode::_Freenode0(_Al, _Rootnode);
  }
}

// OFFSET: 0x004509DF
// FUNCTION: fn_02607
template <>
void _Tree<PacketSizeTraits>::clear() noexcept {
  PacketSizeTreeVal& _My_data = this->_Get_data();
  PacketSizeNode* _Head = _My_data._Myhead;
  _Erase(_My_data._Root());
  _My_data._Root() = _Head;
  _My_data._Lmost() = _Head;
  _My_data._Rmost() = _Head;
  _My_data._Mysize = 0;
}

// OFFSET: 0x00450A7D
// FUNCTION: fn_02609
template <>
_Tree<PacketSizeTraits>::iterator _Tree<PacketSizeTraits>::erase(const_iterator _Where) {
  auto& _My_data = this->_Get_data();
  const_iterator _Next = _Where;
  ++_Next;
  PacketSizeNode* _Erasednode = _My_data._Extract(_Where);
  _Alnode& _Al = this->_Getal();
  _Alnode_traits::destroy(_Al, addressof(_Erasednode->_Myval));
  PacketSizeNode::_Freenode0(_Al, _Erasednode);
  return iterator(_Next._Ptr, addressof(_My_data));
}

// OFFSET: 0x00450A30
// FUNCTION: fn_02608
template <>
_Tree<PacketSizeTraits>::iterator _Tree<PacketSizeTraits>::erase(const_iterator _First, const_iterator _Last) {
  if (_First == begin() && _Last == end()) {
    clear();
    return begin();
  }
  while (_First != _Last) {
    erase(_First++);
  }
  return iterator(_First._Ptr, addressof(this->_Get_data()));
}

// OFFSET: 0x00447388
// FUNCTION: fn_02593
template <>
template <>
PacketSizeNode* _Tree_comp_alloc<PacketSizeTraits>::_Buynode<pair<int, CPacketSizeMgr::PacketSize>>(
    pair<int, CPacketSizeMgr::PacketSize>&& _Val) {
  PacketSizeNode* _Pnode = _Buynode0();
  _Pnode->_Color = _Red;
  _Pnode->_Isnil = false;
  _TRY_BEGIN
  _Alnode_traits::construct(_Getal(), addressof(_Pnode->_Myval), forward<pair<int, CPacketSizeMgr::PacketSize>>(_Val));
  _CATCH_ALL
  _Freenode0(_Pnode);
  _RERAISE;
  _CATCH_END
  return _Pnode;
}

// OFFSET: 0x004473DE
// FUNCTION: fn_02594
template <>
template <>
_Tree_iterator<PacketSizeTreeVal> _Tree<PacketSizeTraits>::_Insert_at<PacketSizePair&, PacketSizeNode*>(
    bool _Addleft, PacketSizeNode* _Wherenode, PacketSizePair& _Val, PacketSizeNode* _Node) {
  PacketSizeTreeVal& _My_data = this->_Get_data();
  if (max_size() - 1 <= _My_data._Mysize) {
    _Destroy_if_node(_Node);
    _Xlength_error("map/set<T> too long");
  }
  PacketSizeNode* _Newnode = _Buy_if_not_node(_Node, forward<PacketSizePair&>(_Val));
  ++_My_data._Mysize;
  _Newnode->_Parent = _Wherenode;
  if (_Wherenode == _My_data._Myhead) {
    _My_data._Root() = _Newnode;
    _My_data._Lmost() = _Newnode;
    _My_data._Rmost() = _Newnode;
  } else if (_Addleft) {
    _Wherenode->_Left = _Newnode;
    if (_Wherenode == _My_data._Lmost()) {
      _My_data._Lmost() = _Newnode;
    }
  } else {
    _Wherenode->_Right = _Newnode;
    if (_Wherenode == _My_data._Rmost()) {
      _My_data._Rmost() = _Newnode;
    }
  }
  for (PacketSizeNode* _Pnode = _Newnode; _Pnode->_Parent->_Color == this->_Red;) {
    if (_Pnode->_Parent == _Pnode->_Parent->_Parent->_Left) {
      _Wherenode = _Pnode->_Parent->_Parent->_Right;
      if (_Wherenode->_Color == this->_Red) {
        _Pnode->_Parent->_Color = this->_Black;
        _Wherenode->_Color = this->_Black;
        _Pnode->_Parent->_Parent->_Color = this->_Red;
        _Pnode = _Pnode->_Parent->_Parent;
      } else {
        if (_Pnode == _Pnode->_Parent->_Right) {
          _Pnode = _Pnode->_Parent;
          _My_data._Lrotate(_Pnode);
        }
        _Pnode->_Parent->_Color = this->_Black;
        _Pnode->_Parent->_Parent->_Color = this->_Red;
        _My_data._Rrotate(_Pnode->_Parent->_Parent);
      }
    } else {
      _Wherenode = _Pnode->_Parent->_Parent->_Left;
      if (_Wherenode->_Color == this->_Red) {
        _Pnode->_Parent->_Color = this->_Black;
        _Wherenode->_Color = this->_Black;
        _Pnode->_Parent->_Parent->_Color = this->_Red;
        _Pnode = _Pnode->_Parent->_Parent;
      } else {
        if (_Pnode == _Pnode->_Parent->_Left) {
          _Pnode = _Pnode->_Parent;
          _My_data._Rrotate(_Pnode);
        }
        _Pnode->_Parent->_Color = this->_Black;
        _Pnode->_Parent->_Parent->_Color = this->_Red;
        _My_data._Lrotate(_Pnode->_Parent->_Parent);
      }
    }
  }
  _My_data._Root()->_Color = this->_Black;
  return _Tree_iterator<PacketSizeTreeVal>(_Newnode, addressof(_My_data));
}

// OFFSET: 0x00447503
// FUNCTION: fn_02595
template <>
template <>
pair<_Tree_iterator<PacketSizeTreeVal>, bool> _Tree<PacketSizeTraits>::_Insert_nohint<PacketSizePair&, PacketSizeNode*>(
    bool _Leftish, PacketSizePair& _Val, PacketSizeNode* _Newnode) {
  PacketSizeTreeVal& _My_data = this->_Get_data();
  _TRY_BEGIN
  PacketSizeNode* _Wherenode = _My_data._Myhead;
  PacketSizeNode* _Trynode = _Wherenode->_Parent;
  bool _Addleft = true;
  while (!_Trynode->_Isnil) {
    _Wherenode = _Trynode;
    if (_Leftish) {
      _Addleft = !_DEBUG_LT_PRED(this->_Getcomp(), this->_Key(_Trynode), this->_Kfn(_Val));
    } else {
      _Addleft = _DEBUG_LT_PRED(this->_Getcomp(), this->_Kfn(_Val), this->_Key(_Trynode));
    }
    _Trynode = _Addleft ? _Trynode->_Left : _Trynode->_Right;
  }
  iterator _Where = iterator(_Wherenode, addressof(_My_data));
  if (!_Addleft) {
  } else if (_Where == begin()) {
    return _Pairib(_Insert_at(true, _Wherenode, forward<PacketSizePair&>(_Val), _Newnode), true);
  } else {
    --_Where;
  }
  if (_DEBUG_LT_PRED(this->_Getcomp(), this->_Key(_Where._Ptr), this->_Kfn(_Val))) {
    return _Pairib(_Insert_at(_Addleft, _Wherenode, forward<PacketSizePair&>(_Val), _Newnode), true);
  }
  _Destroy_if_node(_Newnode);
  return _Pairib(_Where, false);
  _CATCH_ALL
  _Destroy_if_node(_Newnode);
  _RERAISE;
  _CATCH_END
}

// OFFSET: 0x004475D6
// FUNCTION: fn_02596
template <>
map<int, CPacketSizeMgr::PacketSize>::map() : _Mybase(key_compare()) {
}

}
