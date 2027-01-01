#pragma once

#include "RagnarokServer/shared/N2System/N2IDAllocator.h"
#include <new>
#include "RagnarokServer/shared/N2SyncObject.h"
#include "RagnarokServer/shared/N2System/N2IDGenerator.h"

namespace std {
using _IDTree = _Tree<_Tmap_traits<unsigned short, N2IDGenerator*, less<unsigned short>, allocator<pair<const unsigned short, N2IDGenerator*>>, false>>;

// OFFSET: 0x0045639C
// FUNCTION: fn_02804
template <>
template <>
_IDTree::_Nodeptr _IDTree::_Buynode<pair<unsigned short, N2IDGenerator*>>(pair<unsigned short, N2IDGenerator*>&& _Val) {
  _Nodeptr _Pnode = _Buynode0();
  _Pnode->_Color = _Red;
  _Pnode->_Isnil = false;
  _TRY_BEGIN
  _Alnode_traits::construct(_Getal(), _STD addressof(_Pnode->_Myval), _STD move(_Val));
  _CATCH_ALL
  _Freenode0(_Pnode);
  _RERAISE;
  _CATCH_END
  return (_Pnode);
}

// OFFSET: 0x004563F1
// FUNCTION: fn_02805
template <>
template <>
_IDTree::_Pairib _IDTree::_Insert_nohint<const pair<const unsigned short, N2IDGenerator*>&, _IDTree::_Nodeptr>(
    bool _Leftish, const pair<const unsigned short, N2IDGenerator*>& _Val, _Nodeptr _Newnode) {
  auto& _My_data = this->_Get_data();
  _TRY_BEGIN
  _Nodeptr _Wherenode = _My_data._Myhead;
  _Nodeptr _Trynode = _Wherenode->_Parent;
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
  {
    iterator _Where = iterator(_Wherenode, _STD addressof(_My_data));
    if (!_Addleft) {
    } else if (_Where == begin()) {
      return (_Pairib(_Insert_at(true, _Wherenode, _Val, _Newnode), true));
    } else {
      --_Where;
    }
    if (_DEBUG_LT_PRED(this->_Getcomp(), this->_Key(_Where._Ptr), this->_Kfn(_Val))) {
      return (_Pairib(_Insert_at(_Addleft, _Wherenode, _Val, _Newnode), true));
    } else {
      _Destroy_if_node(_Newnode);
      return (_Pairib(_Where, false));
    }
  }
  _CATCH_ALL
  _Destroy_if_node(_Newnode);
  _RERAISE;
  _CATCH_END
}

// OFFSET: 0x004564CB
// FUNCTION: fn_02806
template <>
template <>
_IDTree::_Nodeptr _IDTree::_Lbound<unsigned short>(const unsigned short& _Keyval) const {
  _Nodeptr _Wherenode = this->_Get_data()._Myhead;
  _Nodeptr _Pnode = _Wherenode->_Parent;
  while (!_Pnode->_Isnil) {
    if (_Compare(this->_Key(_Pnode), _Keyval)) {
      _Pnode = _Pnode->_Right;
    } else {
      _Wherenode = _Pnode;
      _Pnode = _Pnode->_Left;
    }
  }
  return (_Wherenode);
}

// OFFSET: 0x00456740
// FUNCTION: fn_02813
template <>
_IDTree::iterator _IDTree::find(const unsigned short& _Keyval) {
  iterator _Where = lower_bound(_Keyval);
  return (_Where == end() || _DEBUG_LT_PRED(this->_Getcomp(), _Keyval, this->_Key(_Where._Ptr)) ? end() : _Where);
}
}
