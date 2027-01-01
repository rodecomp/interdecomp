#pragma once

#include <cstring>
#include "RagnarokServer/InterServer/AsyncWork/CAsyncWorkMgr.h"
#include "RagnarokServer/InterServer/Memorial_Dungeon/MemorialDungeonMgr.h"
#include "RagnarokServer/InterServer/PartyAsyncWork/CAsyncWorkDeleteGroup.h"
#include "RagnarokServer/InterServer/PartyAsyncWork/CAsyncWorkDeleteMember.h"
#include "RagnarokServer/InterServer/PartyAsyncWork/CAsyncWorkInsertMember.h"
#include "RagnarokServer/InterServer/PartyAsyncWork/CAsyncWorkUpdateGroupRole.h"
#include "RagnarokServer/InterServer/PartyDB.h"
#include "RagnarokServer/InterServer/PartyMgr.h"
#include "RagnarokServer/InterServer/UserMgr.h"

namespace std {
typedef pair<const unsigned long, CParty*> PartyMgrPair;
typedef _Tmap_traits<unsigned long, CParty*, less<unsigned long>, allocator<PartyMgrPair>, 0> PartyMgrTraits;

// OFFSET: 0x0040AC76
// FUNCTION: fn_00485
template <>
_Tree<PartyMgrTraits>::~_Tree() noexcept {
  _Tidy();
}
}

namespace std {
using _PartyTree = _Tree<_Tmap_traits<unsigned long, CParty*, less<unsigned long>, allocator<pair<const unsigned long, CParty*>>, false>>;

// OFFSET: 0x0040BB14
// FUNCTION: fn_00514
template <>
void _PartyTree::_Erase(
    _Tree_node<pair<const unsigned long, CParty*>, void*>* _Rootnode) {
  for (_Tree_node<pair<const unsigned long, CParty*>, void*>* _Pnode = _Rootnode; !_Pnode->_Isnil; _Rootnode = _Pnode) {
    _Erase(_Pnode->_Right);
    _Pnode = _Pnode->_Left;
    _Alnode& _Al = this->_Getal();
    _Alnode_traits::destroy(_Al, _STD addressof(_Rootnode->_Myval));
    _Node::_Freenode0(_Al, _Rootnode);
  }
}

// OFFSET: 0x0040BBEA
// FUNCTION: fn_00517
template <>
_PartyTree::iterator _PartyTree::erase(
    const_iterator _Where) {
  auto& _My_data = this->_Get_data();
  const_iterator _Successor = _Where;
  ++_Successor;
  _Nodeptr _Erasednode = _My_data._Extract(_Where);
  _Alnode& _Al = this->_Getal();
  _Alnode_traits::destroy(_Al, _STD addressof(_Erasednode->_Myval));
  _Node::_Freenode0(_Al, _Erasednode);
  return (iterator(_Successor._Ptr, _STD addressof(_My_data)));
}
// OFFSET: 0x0040BB4C
// FUNCTION: fn_00515
template <>
void _PartyTree::clear() noexcept {
  auto& _My_data = this->_Get_data();
  auto _Head = _My_data._Myhead;
  _Erase(_My_data._Root());
  _My_data._Root() = _Head;
  _My_data._Lmost() = _Head;
  _My_data._Rmost() = _Head;
  _My_data._Mysize = 0;
}
// OFFSET: 0x0040BB9D
// FUNCTION: fn_00516
template <>
_PartyTree::iterator _PartyTree::erase(
    const_iterator _First, const_iterator _Last) {
  if (_First == begin() && _Last == end()) {
    clear();
    return (begin());
  } else {
    while (_First != _Last)
      erase(_First++);
    return (iterator(_First._Ptr, _STD addressof(this->_Get_data())));
  }
}
}
