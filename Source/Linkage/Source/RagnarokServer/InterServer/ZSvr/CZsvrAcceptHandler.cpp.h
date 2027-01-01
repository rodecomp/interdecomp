#pragma once

#include "RagnarokServer/InterServer/ZSvr/CZsvrAcceptHandler.h"
#include <new>
#include "RagnarokServer/InterServer/ZSvr/CZsvrMgr.h"
#include "RagnarokServer/shared/CServerInfoMgr.h"

namespace std {
typedef _Tree_node<unsigned long, void*> _IpNode;
typedef _Tset_traits<unsigned long, less<unsigned long>, allocator<unsigned long>, false> _IpTraits;
typedef _Tree_val<_Tree_simple_types<unsigned long> > _IpTreeVal;

// OFFSET: 0x004049C4
// FUNCTION: fn_00213
template <>
_IpNode* _Tree_comp_alloc<_IpTraits>::_Buyheadnode() {
  _Alnode& _Al = _Getal();
  _IpNode* _Pnode = _Al.allocate(1);
  _TRY_BEGIN
  _Alnode_traits::construct(_Al, _STD addressof(_Pnode->_Left), _Pnode);
  _Alnode_traits::construct(_Al, _STD addressof(_Pnode->_Parent), _Pnode);
  _Alnode_traits::construct(_Al, _STD addressof(_Pnode->_Right), _Pnode);
  _CATCH_ALL
  _Al.deallocate(_Pnode, 1);
  _RERAISE;
  _CATCH_END
  _Pnode->_Color = _Black;
  _Pnode->_Isnil = true;
  return (_Pnode);
}

// OFFSET: 0x00404A67
// FUNCTION: fn_00215
template <>
_IpNode* _Tree_comp_alloc<_IpTraits>::_Buynode0() {
  _Alnode& _Al = _Getal();
  _IpNode* _Pnode = _Al.allocate(1);
  auto& _My_data = _Get_data();
  _TRY_BEGIN
  _Alnode_traits::construct(_Al, _STD addressof(_Pnode->_Left), _My_data._Myhead);
  _Alnode_traits::construct(_Al, _STD addressof(_Pnode->_Parent), _My_data._Myhead);
  _Alnode_traits::construct(_Al, _STD addressof(_Pnode->_Right), _My_data._Myhead);
  _CATCH_ALL
  _Al.deallocate(_Pnode, 1);
  _RERAISE;
  _CATCH_END
  return (_Pnode);
}

// OFFSET: 0x00404BB3
// FUNCTION: fn_00221
template <>
void _Tree_comp_alloc<_IpTraits>::_Freenode0(_IpNode* _Pnode) {
  _IpNode::_Freenode0(_Getal(), _Pnode);
}

// OFFSET: 0x00404B35
// FUNCTION: fn_00219
template <>
void _Tree<_IpTraits>::_Erase(_IpNode* _Rootnode) {
  for (_IpNode* _Pnode = _Rootnode; !_Pnode->_Isnil; _Rootnode = _Pnode) {
    _Erase(_Pnode->_Right);
    _Pnode = _Pnode->_Left;
    _Alnode& _Al = this->_Getal();
    _Alnode_traits::destroy(_Al, _STD addressof(_Rootnode->_Myval));
    _IpNode::_Freenode0(_Al, _Rootnode);
  }
}

// OFFSET: 0x00404FCB
// FUNCTION: fn_00236
template <>
void _Tree<_IpTraits>::clear() noexcept {
  auto& _My_data = this->_Get_data();
  auto _Head = _My_data._Myhead;
  _Erase(_My_data._Root());
  _My_data._Root() = _Head;
  _My_data._Lmost() = _Head;
  _My_data._Rmost() = _Head;
  _My_data._Mysize = 0;
}

// OFFSET: 0x0043238B
// FUNCTION: fn_01678
template <>
_Tree<_IpTraits>& _Tree<_IpTraits>::operator=(_Tree&& _Right) {
  if (this != _STD addressof(_Right)) {
    clear();
    this->_Move_alloc(_Right._Getal());
    this->_Getcomp() = _Right._Getcomp();
    _Assign_rv(_STD move(_Right), bool_constant<_Always_equal_after_move<_Alnode> >{});
  }
  return (*this);
}

template class _Tree_comp_alloc<_IpTraits>;

// OFFSET: 0x004037E4
// FUNCTION: fn_00152
template <>
template <>
inline _IpNode* _Tree<_IpTraits>::_Lbound(const unsigned long& _Keyval) const {
  _IpNode* _Wherenode = this->_Get_data()._Myhead;
  _IpNode* _Pnode = _Wherenode->_Parent;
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
}
