#pragma once

#include <winsock2.h>
#include <windows.h>
#include <mmsyscom.h>
#include <timeapi.h>
#include <sql.h>
#include <sqlext.h>
#include <new>
#include <set>
#include <string>
#include <tuple>
#include <vector>
#include "RagnarokServer/InterServer/AsyncDBWork_GlobalDB/CInsertNpcProvideExpInfo.h"
#include "RagnarokServer/InterServer/AsyncDBWork_GlobalDB/CRecycleGlobalDBMgr.h"
#include "RagnarokServer/InterServer/AsyncDBWork_GlobalDB/CRequestDBWorkMessage.h"
#include "RagnarokServer/InterServer/AsyncDBWork_GlobalDB/CUpdateNpcProvideExpInfo.h"
#include "RagnarokServer/InterServer/CNpcProvideExpInfoMgr.h"
#include "RagnarokServer/InterServer/ZSvr/CZsvrMgr.h"
#include "RagnarokServer/shared/CServerInfoMgr.h"
#include "RagnarokServer/shared/N3DataTransferMgr.h"
#include "RagnarokServer/shared/N3MessageMgr.h"
#include "RagnarokServer/shared/NCriticalErrorLog.h"
#include "RagnarokServer/shared/NODBCSessionHandler.h"

namespace std {
typedef _Tree_node<CNpcProvideExpInfoMgr::lcInfo, void*> _InfoNode;
typedef _Tset_traits<CNpcProvideExpInfoMgr::lcInfo, less<CNpcProvideExpInfoMgr::lcInfo>, allocator<CNpcProvideExpInfoMgr::lcInfo>, true> _InfoTraits;
typedef _Tree_val<_Tree_simple_types<CNpcProvideExpInfoMgr::lcInfo> > _InfoTreeVal;

// OFFSET: 0x00415CC1
// FUNCTION: fn_00813
template <>
_Tree<_InfoTraits>::~_Tree() noexcept {
  _Tidy();
}

template <>
_InfoNode* _Tree_comp_alloc<_InfoTraits>::_Buynode0();
template <>
void _Tree_comp_alloc<_InfoTraits>::_Freenode0(_InfoNode*);

// OFFSET: 0x00415A07
// FUNCTION: fn_00807
template <>
template <>
_InfoNode* _Tree_comp_alloc<_InfoTraits>::_Buynode<CNpcProvideExpInfoMgr::lcInfo&>(CNpcProvideExpInfoMgr::lcInfo& _Val) {
  _InfoNode* _Pnode = _Buynode0();
  _Pnode->_Color = _Red;
  _Pnode->_Isnil = false;
  _TRY_BEGIN
  _Alnode_traits::construct(_Getal(), _STD addressof(_Pnode->_Myval), _STD forward<CNpcProvideExpInfoMgr::lcInfo&>(_Val));
  _CATCH_ALL
  _Freenode0(_Pnode);
  _RERAISE;
  _CATCH_END
  return (_Pnode);
}

// OFFSET: 0x00416703
// FUNCTION: fn_00832
template <>
_InfoNode* _Tree_comp_alloc<_InfoTraits>::_Buyheadnode() {
  _Alnode& _Al = _Getal();
  _InfoNode* _Pnode = _Al.allocate(1);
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

// OFFSET: 0x00416750
// FUNCTION: fn_00833
template <>
_InfoNode* _Tree_comp_alloc<_InfoTraits>::_Buynode0() {
  _Alnode& _Al = _Getal();
  _InfoNode* _Pnode = _Al.allocate(1);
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

// OFFSET: 0x00415BFB
// FUNCTION: fn_00810
template <>
multiset<CNpcProvideExpInfoMgr::lcInfo>::multiset() : _Mybase(key_compare()) {
}

// OFFSET: 0x004167A3
// FUNCTION: fn_00834
template <>
void _Tree<_InfoTraits>::_Erase(_InfoNode* _Rootnode) {
  for (_InfoNode* _Pnode = _Rootnode; !_Pnode->_Isnil; _Rootnode = _Pnode) {
    _Erase(_Pnode->_Right);
    _Pnode = _Pnode->_Left;
    _Alnode& _Al = this->_Getal();
    _Alnode_traits::destroy(_Al, _STD addressof(_Rootnode->_Myval));
    _InfoNode::_Freenode0(_Al, _Rootnode);
  }
}

// OFFSET: 0x004167DB
// FUNCTION: fn_00835
template <>
void _Tree_comp_alloc<_InfoTraits>::_Freenode0(_InfoNode* _Pnode) {
  _InfoNode::_Freenode0(_Getal(), _Pnode);
}

// OFFSET: 0x004167EE
// FUNCTION: fn_00836
template <>
void _Tree<_InfoTraits>::clear() noexcept {
  _InfoTreeVal& _My_data = this->_Get_data();
  _InfoNode* _Head = _My_data._Myhead;
  _Erase(_My_data._Root());
  _My_data._Root() = _Head;
  _My_data._Lmost() = _Head;
  _My_data._Rmost() = _Head;
  _My_data._Mysize = 0;
}

// OFFSET: 0x0041688C
// FUNCTION: fn_00838
template <>
_Tree<_InfoTraits>::iterator _Tree<_InfoTraits>::erase(const_iterator _Where) {
  auto& _My_data = this->_Get_data();
  const_iterator _Successor = _Where;
  ++_Successor;
  _InfoNode* _Erasednode = _My_data._Extract(_Where);
  _Alnode& _Al = this->_Getal();
  _Alnode_traits::destroy(_Al, addressof(_Erasednode->_Myval));
  _InfoNode::_Freenode0(_Al, _Erasednode);
  return iterator(_Successor._Ptr, addressof(_My_data));
}

// OFFSET: 0x0041683F
// FUNCTION: fn_00837
template <>
_Tree<_InfoTraits>::iterator _Tree<_InfoTraits>::erase(const_iterator _First, const_iterator _Last) {
  if (_First == begin() && _Last == end()) {
    clear();
    return begin();
  }
  while (_First != _Last) {
    erase(_First++);
  }
  return iterator(_First._Ptr, addressof(this->_Get_data()));
}
}
