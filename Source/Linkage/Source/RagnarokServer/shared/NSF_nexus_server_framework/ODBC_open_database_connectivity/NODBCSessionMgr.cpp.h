#pragma once

#include "RagnarokServer/shared/NSF_nexus_server_framework/ODBC_open_database_connectivity/NODBCSessionMgr.h"
#include <stdio.h>
#include <string.h>
#include <algorithm>
#include <new>
#include "RagnarokServer/shared/N3MessageMgr.h"
#include "RagnarokServer/shared/N3SyncObject.h"
#include "RagnarokServer/shared/NSF_nexus_server_framework/ODBC_open_database_connectivity/NODBCSessionObject.h"
#include "RagnarokServer/shared/NSF_nexus_server_framework/ODBC_open_database_connectivity/NODBCSessionThread.h"

namespace std {
typedef pair<const string, NODBCSessionMgr::lcSession> _SessionPair;
typedef _List_simple_types<_SessionPair> _SessionListTypes;
typedef _List_val<_SessionListTypes> _SessionListVal;
typedef _List_buy<_SessionPair, allocator<_SessionPair>> _SessionListBuy;
typedef list<_SessionPair, allocator<_SessionPair>> _SessionList;

using _SessionHash = _Hash<stdext::_Hmap_traits<string, NODBCSessionMgr::lcSession, stdext::hash_compare<string, less<string>>, allocator<_SessionPair>, false>>;
typedef _Deque_alloc<_Deque_base_types<NODBCSessionObject*, allocator<NODBCSessionObject*>>> _SessionDequeAlloc;
typedef deque<NODBCSessionObject*, allocator<NODBCSessionObject*>> _SessionDeque;

// OFFSET: 0x00454345
// FUNCTION: fn_02708
template _SessionListBuy::~_List_buy();

// OFFSET: 0x00454EF0
// FUNCTION: fn_02731
template <>
void _List_buy<_SessionPair, allocator<_SessionPair>>::_Freenode(_Nodeptr _Pnode) {
  _Alnode& _Al = this->_Getal();
  _Alnode_traits::destroy(_Al, _STD addressof(_Pnode->_Myval));
  _Node::_Freenode0(_Al, _Pnode);
}

// OFFSET: 0x00454F6E
// FUNCTION: fn_02734
template <>
void _SessionList::clear() noexcept {
  _Nodeptr _Pnode = this->_Myhead()->_Next;
  this->_Myhead()->_Next = this->_Myhead();
  this->_Myhead()->_Prev = this->_Myhead();
  this->_Mysize() = 0;
  for (_Nodeptr _Pnext; _Pnode != this->_Myhead(); _Pnode = _Pnext) {
    _Pnext = _Pnode->_Next;
    this->_Freenode(_Pnode);
  }
}

// OFFSET: 0x004543C6
// FUNCTION: fn_02710
template <>
_SessionList::~list() noexcept {
  clear();
}

// OFFSET: 0x00454FC6
// FUNCTION: fn_02735
template <>
void allocator<_List_node<_SessionPair, void*>>::deallocate(_List_node<_SessionPair, void*>* _Ptr, size_t _Count) {
  _Deallocate<8, 0>(_Ptr, _Count * sizeof(_List_node<_SessionPair, void*>));
}

// OFFSET: 0x00454E3C
// FUNCTION: fn_02728
template <>
typename _List_alloc<_List_base_types<_SessionPair, allocator<_SessionPair>>>::_Nodeptr _List_alloc<_List_base_types<_SessionPair, allocator<_SessionPair>>>::_Buynode0(_Nodeptr _Next, _Nodeptr _Prev) {
  _Nodeptr _Pnode = _Getal().allocate(1);
  if (_Next == _Nodeptr()) {
    _Next = _Pnode;
    _Prev = _Pnode;
  }
  _Alnode& _Al = _Getal();
  _TRY_BEGIN
  _Alnode_traits::construct(_Al, _STD addressof(_Pnode->_Next), _Next);
  _Alnode_traits::construct(_Al, _STD addressof(_Pnode->_Prev), _Prev);
  _CATCH_ALL
  _Al.deallocate(_Pnode, 1);
  _RERAISE;
  _CATCH_END
  return (_Pnode);
}

// OFFSET: 0x00453D2F
// FUNCTION: fn_02690
template <>
template <>
_SessionPair::pair(const string& _Val1, const NODBCSessionMgr::lcSession& _Val2) : first(_Val1), second(_Val2) {
}

// OFFSET: 0x00453D00
// FUNCTION: fn_02689
template <>
template <>
_SessionListBuy::_List_buy(const allocator<_SessionPair>& _Al) : _Mybase(_STD forward<const allocator<_SessionPair>&>(_Al)) {
}

// OFFSET: 0x0045401B
// FUNCTION: fn_02700
template <>
_SessionHash::_Hash(const key_compare& _Parg, const allocator_type& _Al) : _Traitsobj(_Parg), _List(_Al), _Vec(static_cast<_Aliter>(_Al)) {
  _Max_bucket_size() = _Bucket_size;
  _Init();
}

// OFFSET: 0x00453D6D
// FUNCTION: fn_02691
template <>
template <>
_SessionDequeAlloc::_Deque_alloc(allocator<NODBCSessionObject*>&& _Al) : _Mypair(_One_then_variadic_args_t(), _STD forward<allocator<NODBCSessionObject*>>(_Al)) {
  _Alloc_proxy();
}

// OFFSET: 0x00453E16
// FUNCTION: fn_02694
template <>
template <>
void _SessionDeque::_Construct(_SessionDeque::const_iterator _First, _SessionDeque::const_iterator _Last) {
  _TRY_BEGIN
  for (; _First != _Last; ++_First) {
    emplace_back(*_First);
  }
  _CATCH_ALL
  _Tidy();
  _RERAISE;
  _CATCH_END
}

// OFFSET: 0x00454079
// FUNCTION: fn_02701
template <>
_SessionDeque::deque(const _SessionDeque& _Right) : _Mybase(_Alty_traits::select_on_container_copy_construction(_Right._Getal())) {
  _Construct(_Right.begin(), _Right.end());
}

// OFFSET: 0x00454F11
// FUNCTION: fn_02732
template <>
void _SessionList::_Incsize(size_type _Count) {
  if (max_size() - this->_Mysize() - 1 < _Count)
    _Xlength_error("list<T> too long");
  this->_Mysize() += _Count;
}

// OFFSET: 0x00455015
// FUNCTION: fn_02737
template <>
_SessionList::iterator _SessionList::erase(const_iterator _Where) {
  _Nodeptr _Pnode = _Unlinknode(_Where++);
  this->_Freenode(_Pnode);
  return (_Make_iter(_Where));
}

// OFFSET: 0x00454ED9
// FUNCTION: fn_02730
template <>
void _SessionHash::_Destroy_if_node(_Unchecked_iterator _Plist) {
  _List.erase(_Make_iter(_Plist));
}

// OFFSET: 0x00454FDF
// FUNCTION: fn_02736
template <>
_SessionHash::iterator _SessionHash::erase(const_iterator _Plist) {
  size_type _Bucket = _Hashval(_Plist->first);
  _Erase_bucket(_Make_iter(_Plist), _Bucket);
  return (_List.erase(_Plist));
}

// OFFSET: 0x00453FD4
// FUNCTION: fn_02698
template <>
template <>
_SessionHash::iterator _SessionHash::erase(_SessionHash::iterator _Plist) {
  return erase(const_iterator{_Plist});
}

// OFFSET: 0x00454F3C
// FUNCTION: fn_02733
template <>
void _SessionHash::_Reinsert() {
  _Unchecked_iterator _Last = _Unchecked_end();
  if (_Unchecked_begin() != _Last)
    for (--_Last;;) {
      _Unchecked_iterator _First = _Unchecked_begin();
      bool _Done = _First == _Last;
      _Insert(*_First, _First);
      if (_Done)
        break;
    }
}

// OFFSET: 0x00454E95
// FUNCTION: fn_02729
template <>
void _SessionHash::_Check_size() {
  if (max_load_factor() < load_factor()) {
    size_type _Newsize = bucket_count();
    if (_Newsize < 512)
      _Newsize *= 8;
    else if (_Newsize < _Vec.max_size() / 2)
      _Newsize *= 2;
    _Init(_Newsize);
    _Reinsert();
  }
}
// OFFSET: 0x00453DC3
// FUNCTION: fn_02693
template <>
template <>
_SessionListBuy::_Nodeptr _SessionListBuy::_Buynode<pair<string, NODBCSessionMgr::lcSession>>(_Nodeptr _Next, _Nodeptr _Prev, pair<string, NODBCSessionMgr::lcSession>&& _Val) {
  _Nodeptr _Pnode = this->_Buynode0(_Next, _Prev);
  _Alnode& _Al = this->_Getal();
  _TRY_BEGIN
  _Alnode_traits::construct(_Al, _STD addressof(_Pnode->_Myval), _STD forward<pair<string, NODBCSessionMgr::lcSession>>(_Val));
  _CATCH_ALL
  _Al.deallocate(_Pnode, 1);
  _RERAISE;
  _CATCH_END
  return (_Pnode);
}
// OFFSET: 0x00453F6C
// FUNCTION: fn_02696
template <>
template <>
void _SessionList::_Insert<pair<string, NODBCSessionMgr::lcSession>>(_Unchecked_const_iterator _Where, pair<string, NODBCSessionMgr::lcSession>&& _Val) {
  const _Nodeptr _Rightnode = _Where._Ptr;
  const _Nodeptr _Leftnode = _Rightnode->_Prev;
  const _Nodeptr _Newnode = this->_Buynode(_Rightnode, _Leftnode, _STD forward<pair<string, NODBCSessionMgr::lcSession>>(_Val));
  _Incsize(1);
  _Rightnode->_Prev = _Newnode;
  _Leftnode->_Next = _Newnode;
}
template class _List_alloc<_List_base_types<_SessionPair, allocator<_SessionPair>>>;
}

namespace stdext {
typedef hash_map<std::string, NODBCSessionMgr::lcSession> _SessionMap;

// OFFSET: 0x004540E1
// FUNCTION: fn_02702
template <>
_SessionMap::hash_map() : _Mybase(key_compare(), allocator_type()) {
}
}
