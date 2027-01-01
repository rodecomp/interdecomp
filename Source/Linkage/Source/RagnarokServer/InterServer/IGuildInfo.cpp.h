#pragma once

#include <winsock2.h>
#include <windows.h>
#include <cstdlib>
#include <cstring>
#include <ctime>
#include <map>
#include <utility>
#include <vector>
#include "RagnarokServer/InterServer/ExpParameter.h"
#include "RagnarokServer/InterServer/GuildPacket.h"
#include "RagnarokServer/InterServer/IGuildInfo.h"
#include "RagnarokServer/InterServer/IGuildInfoDB.h"
#include "RagnarokServer/InterServer/IGuildMgr.h"
#include "RagnarokServer/InterServer/InterServer.h"
#include "RagnarokServer/InterServer/UserMgr.h"
#include "RagnarokServer/InterServer/ZSvr/CZsvrMgr.h"
#include "RagnarokServer/shared/NCriticalErrorLog.h"

namespace std {
typedef pair<const unsigned long, CIGuildInfo::JoinRequest> JoinRequestPair;
typedef _Tree_node<JoinRequestPair, void*> JoinRequestNode;
typedef _Tmap_traits<unsigned long, CIGuildInfo::JoinRequest, less<unsigned long>, allocator<JoinRequestPair>, 1>
    JoinRequestTraits;
typedef _Tree_val<_Tree_simple_types<JoinRequestPair> > JoinRequestTreeVal;
typedef pair<const unsigned long, CIGuildInfo::ZServerInfo> ZServerPair;
typedef _Tree_node<ZServerPair, void*> ZServerNode;
typedef _Tmap_traits<unsigned long, CIGuildInfo::ZServerInfo, less<unsigned long>, allocator<ZServerPair>, 0>
    ZServerTraits;
typedef _Tree_val<_Tree_simple_types<ZServerPair> > ZServerTreeVal;

template <>
template <>
JoinRequestNode* _Tree_comp_alloc<JoinRequestTraits>::_Buynode(const JoinRequestPair& _Val);
template <>
template <>
pair<_Tree_const_iterator<JoinRequestTreeVal>, _Tree_const_iterator<JoinRequestTreeVal> >
_Tree<JoinRequestTraits>::_Eqrange(const unsigned long& _Keyval) const;
template <>
template <>
_Tree_iterator<JoinRequestTreeVal> _Tree<JoinRequestTraits>::_Insert_at(
    bool _Addleft, JoinRequestNode* _Wherenode, const JoinRequestPair& _Val, _Not_a_node_tag _Node);
template <>
template <>
pair<_Tree_iterator<ZServerTreeVal>, bool> _Tree<ZServerTraits>::_Insert_nohint(
    bool _Leftish, const ZServerPair& _Val, _Not_a_node_tag _Newnode);
template <>
template <>
pair<_Tree_iterator<JoinRequestTreeVal>, bool> _Tree<JoinRequestTraits>::_Insert_nohint(
    bool _Leftish, const JoinRequestPair& _Val, _Not_a_node_tag _Newnode);

template <>
multimap<unsigned long, CIGuildInfo::JoinRequest>::multimap();
template <>
_Tree<JoinRequestTraits>::~_Tree() noexcept;
template <>
_Tree_comp_alloc<JoinRequestTraits>::~_Tree_comp_alloc() noexcept;

template <>
JoinRequestNode* _Tree_comp_alloc<JoinRequestTraits>::_Buyheadnode();
template <>
JoinRequestNode* _Tree_comp_alloc<JoinRequestTraits>::_Buynode0();
template <>
void _Tree<JoinRequestTraits>::_Erase(JoinRequestNode* _Rootnode);
template <>
void _Tree_comp_alloc<JoinRequestTraits>::_Freenode0(JoinRequestNode* _Pnode);
template <>
void _Tree<JoinRequestTraits>::clear() noexcept;
template <>
void allocator<JoinRequestNode>::deallocate(JoinRequestNode* _Ptr, size_t _Count);
template <>
_Tree<JoinRequestTraits>::iterator _Tree<JoinRequestTraits>::erase(const_iterator _First, const_iterator _Last);
template <>
_Tree<JoinRequestTraits>::iterator _Tree<JoinRequestTraits>::erase(const_iterator _Where);

// OFFSET: 0x0041BB37
// FUNCTION: fn_00994
template <>
JoinRequestNode* _Tree_comp_alloc<JoinRequestTraits>::_Buyheadnode() {
  _Alnode& _Al = _Getal();
  JoinRequestNode* _Pnode = _Al.allocate(1);
  _TRY_BEGIN
  _Alnode_traits::construct(_Al, addressof(_Pnode->_Left), _Pnode);
  _Alnode_traits::construct(_Al, addressof(_Pnode->_Parent), _Pnode);
  _Alnode_traits::construct(_Al, addressof(_Pnode->_Right), _Pnode);
  _CATCH_ALL
  _Al.deallocate(_Pnode, 1);
  _RERAISE;
  _CATCH_END
  _Pnode->_Color = _Black;
  _Pnode->_Isnil = true;
  return _Pnode;
}

// OFFSET: 0x0041BB84
// FUNCTION: fn_00995
template <>
JoinRequestNode* _Tree_comp_alloc<JoinRequestTraits>::_Buynode0() {
  _Alnode& _Al = _Getal();
  JoinRequestNode* _Pnode = _Al.allocate(1);
  JoinRequestTreeVal& _My_data = _Get_data();
  _TRY_BEGIN
  _Alnode_traits::construct(_Al, addressof(_Pnode->_Left), _My_data._Myhead);
  _Alnode_traits::construct(_Al, addressof(_Pnode->_Parent), _My_data._Myhead);
  _Alnode_traits::construct(_Al, addressof(_Pnode->_Right), _My_data._Myhead);
  _CATCH_ALL
  _Al.deallocate(_Pnode, 1);
  _RERAISE;
  _CATCH_END
  return _Pnode;
}

// OFFSET: 0x0041BBD7
// FUNCTION: fn_00996
template <>
void _Tree<JoinRequestTraits>::_Erase(JoinRequestNode* _Rootnode) {
  for (JoinRequestNode* _Pnode = _Rootnode; !_Pnode->_Isnil; _Rootnode = _Pnode) {
    _Erase(_Pnode->_Right);
    _Pnode = _Pnode->_Left;
    _Alnode& _Al = this->_Getal();
    _Alnode_traits::destroy(_Al, addressof(_Rootnode->_Myval));
    JoinRequestNode::_Freenode0(_Al, _Rootnode);
  }
}

// OFFSET: 0x0041BC0F
// FUNCTION: fn_00997
template <>
void _Tree_comp_alloc<JoinRequestTraits>::_Freenode0(JoinRequestNode* _Pnode) {
  JoinRequestNode::_Freenode0(_Getal(), _Pnode);
}

// OFFSET: 0x0041BC22
// FUNCTION: fn_00998
template <>
void _Tree<JoinRequestTraits>::clear() noexcept {
  JoinRequestTreeVal& _My_data = this->_Get_data();
  JoinRequestNode* _Head = _My_data._Myhead;
  _Erase(_My_data._Root());
  _My_data._Root() = _Head;
  _My_data._Lmost() = _Head;
  _My_data._Rmost() = _Head;
  _My_data._Mysize = 0;
}

// OFFSET: 0x0041BC73
// FUNCTION: fn_00999
template <>
void allocator<JoinRequestNode>::deallocate(JoinRequestNode* _Ptr, size_t _Count) {
  _Deallocate<8, 0>(_Ptr, _Count * sizeof(JoinRequestNode));
}

// OFFSET: 0x0041BC89
// FUNCTION: fn_01000
template <>
_Tree<JoinRequestTraits>::iterator _Tree<JoinRequestTraits>::erase(const_iterator _First, const_iterator _Last) {
  if (_First == begin() && _Last == end()) {
    clear();
    return begin();
  }
  while (_First != _Last) {
    erase(_First++);
  }
  return iterator(_First._Ptr, addressof(this->_Get_data()));
}

// OFFSET: 0x0041BCD6
// FUNCTION: fn_01001
template <>
_Tree<JoinRequestTraits>::iterator _Tree<JoinRequestTraits>::erase(const_iterator _Where) {
  auto& _My_data = this->_Get_data();
  const_iterator _Successor = _Where;
  ++_Successor;
  JoinRequestNode* _Erasednode = _My_data._Extract(_Where);
  _Alnode& _Al = this->_Getal();
  _Alnode_traits::destroy(_Al, addressof(_Erasednode->_Myval));
  JoinRequestNode::_Freenode0(_Al, _Erasednode);
  return iterator(_Successor._Ptr, addressof(_My_data));
}

// OFFSET: 0x004192EC
// FUNCTION: fn_00938
template <>
template <>
JoinRequestNode* _Tree_comp_alloc<JoinRequestTraits>::_Buynode(const JoinRequestPair& _Val) {
  JoinRequestNode* _Pnode = _Buynode0();
  _Pnode->_Color = _Red;
  _Pnode->_Isnil = false;
  _TRY_BEGIN
  _Alnode_traits::construct(_Getal(), addressof(_Pnode->_Myval), _STD forward<const JoinRequestPair&>(_Val));
  _CATCH_ALL
  _Freenode0(_Pnode);
  _RERAISE;
  _CATCH_END
  return (_Pnode);
}

// OFFSET: 0x00419336
// FUNCTION: fn_00939
template <>
template <>
pair<_Tree_const_iterator<JoinRequestTreeVal>, _Tree_const_iterator<JoinRequestTreeVal> >
_Tree<JoinRequestTraits>::_Eqrange(const unsigned long& _Keyval) const {
  const JoinRequestTreeVal& _My_data = this->_Get_data();
  JoinRequestNode* _Pnode = _My_data._Root();
  JoinRequestNode* _Lonode = _My_data._Myhead;
  JoinRequestNode* _Hinode = _My_data._Myhead;
  while (!_Pnode->_Isnil) {
    if (_DEBUG_LT_PRED(this->_Getcomp(), this->_Key(_Pnode), _Keyval)) {
      _Pnode = _Pnode->_Right;
    } else {
      if (_Hinode->_Isnil && _DEBUG_LT_PRED(this->_Getcomp(), _Keyval, this->_Key(_Pnode))) {
        _Hinode = _Pnode;
      }
      _Lonode = _Pnode;
      _Pnode = _Pnode->_Left;
    }
  }
  _Pnode = _Hinode->_Isnil ? _My_data._Root() : _Hinode->_Left;
  while (!_Pnode->_Isnil) {
    if (_DEBUG_LT_PRED(this->_Getcomp(), _Keyval, this->_Key(_Pnode))) {
      _Hinode = _Pnode;
      _Pnode = _Pnode->_Left;
    } else {
      _Pnode = _Pnode->_Right;
    }
  }
  _Tree_const_iterator<JoinRequestTreeVal> _First =
      _Tree_const_iterator<JoinRequestTreeVal>(_Lonode, addressof(_My_data));
  _Tree_const_iterator<JoinRequestTreeVal> _Last =
      _Tree_const_iterator<JoinRequestTreeVal>(_Hinode, addressof(_My_data));
  return (pair<_Tree_const_iterator<JoinRequestTreeVal>, _Tree_const_iterator<JoinRequestTreeVal> >(_First, _Last));
}

// OFFSET: 0x004193A3
// FUNCTION: fn_00940
template <>
template <>
_Tree_iterator<JoinRequestTreeVal> _Tree<JoinRequestTraits>::_Insert_at(
    bool _Addleft, JoinRequestNode* _Wherenode, const JoinRequestPair& _Val, _Not_a_node_tag _Node) {
  JoinRequestTreeVal& _My_data = this->_Get_data();
  if (max_size() - 1 <= _My_data._Mysize) {
    _Destroy_if_node(_Node);
    _Xlength_error("map/set<T> too long");
  }
  JoinRequestNode* _Newnode = _Buy_if_not_node(_Node, _STD forward<const JoinRequestPair&>(_Val));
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
  for (JoinRequestNode* _Pnode = _Newnode; _Pnode->_Parent->_Color == this->_Red;) {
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
  return (_Tree_iterator<JoinRequestTreeVal>(_Newnode, addressof(_My_data)));
}

// OFFSET: 0x004194C5
// FUNCTION: fn_00941
template <>
template <>
pair<_Tree_iterator<ZServerTreeVal>, bool> _Tree<ZServerTraits>::_Insert_nohint(
    bool _Leftish, const ZServerPair& _Val, _Not_a_node_tag _Newnode) {
  ZServerTreeVal& _My_data = this->_Get_data();
  _TRY_BEGIN
  ZServerNode* _Wherenode = _My_data._Myhead;
  ZServerNode* _Trynode = _Wherenode->_Parent;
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
  _Tree_iterator<ZServerTreeVal> _Where = _Tree_iterator<ZServerTreeVal>(_Wherenode, addressof(_My_data));
  if (!_Addleft) {
  } else if (_Where == begin()) {
    return (pair<_Tree_iterator<ZServerTreeVal>, bool>(
        _Insert_at(true, _Wherenode, _STD forward<const ZServerPair&>(_Val), _Newnode), true));
  } else {
    --_Where;
  }
  if (_DEBUG_LT_PRED(this->_Getcomp(), this->_Key(_Where._Ptr), this->_Kfn(_Val))) {
    return (pair<_Tree_iterator<ZServerTreeVal>, bool>(
        _Insert_at(_Addleft, _Wherenode, _STD forward<const ZServerPair&>(_Val), _Newnode), true));
  } else {
    _Destroy_if_node(_Newnode);
    return (pair<_Tree_iterator<ZServerTreeVal>, bool>(_Where, false));
  }
  _CATCH_ALL
  _Destroy_if_node(_Newnode);
  _RERAISE;
  _CATCH_END
}

// OFFSET: 0x0041957D
// FUNCTION: fn_00942
template <>
template <>
pair<_Tree_iterator<JoinRequestTreeVal>, bool> _Tree<JoinRequestTraits>::_Insert_nohint(
    bool _Leftish, const JoinRequestPair& _Val, _Not_a_node_tag _Newnode) {
  JoinRequestTreeVal& _My_data = this->_Get_data();
  _TRY_BEGIN
  JoinRequestNode* _Wherenode = _My_data._Myhead;
  JoinRequestNode* _Trynode = _Wherenode->_Parent;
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
  return (pair<_Tree_iterator<JoinRequestTreeVal>, bool>(
      _Insert_at(_Addleft, _Wherenode, _STD forward<const JoinRequestPair&>(_Val), _Newnode), true));
  _CATCH_ALL
  _Destroy_if_node(_Newnode);
  _RERAISE;
  _CATCH_END
}

// OFFSET: 0x004195FD
// FUNCTION: fn_00943
template <>
multimap<unsigned long, CIGuildInfo::JoinRequest>::multimap() : _Mybase(key_compare()) {
}

// OFFSET: 0x004196CF
// FUNCTION: fn_00946
template <>
_Tree<JoinRequestTraits>::~_Tree() noexcept {
  _Tidy();
}

// OFFSET: 0x00419728
// FUNCTION: fn_00947
template <>
_Tree_comp_alloc<JoinRequestTraits>::~_Tree_comp_alloc() noexcept {
  _Freeheadnode(_Get_data()._Myhead);
}

}
