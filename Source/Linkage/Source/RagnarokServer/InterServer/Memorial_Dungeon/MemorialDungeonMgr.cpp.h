#pragma once

#include <winsock2.h>
#include <windows.h>
#include <timeapi.h>
#include <cstring>
#include <new>
#include <string>
#include <utility>
#include "RagnarokServer/InterServer/Memorial_Dungeon/MemorialDungeonConfig.h"
#include "RagnarokServer/InterServer/Memorial_Dungeon/MemorialDungeonDBLogMgr.h"
#include "RagnarokServer/InterServer/Memorial_Dungeon/MemorialDungeonFactorGenerator.h"
#include "RagnarokServer/InterServer/Memorial_Dungeon/MemorialDungeonMgr.h"
#include "RagnarokServer/InterServer/PartyMgr.h"
#include "RagnarokServer/InterServer/UserMgr.h"
#include "RagnarokServer/InterServer/ZSvr/CZsvrMgr.h"
#include "RagnarokServer/shared/CMapInfoMgr.h"
#include "RagnarokServer/shared/CMemorialDungeonFileLog.h"
#include "RagnarokServer/shared/CServerInfoMgr.h"
#include "RagnarokServer/shared/MemorialDungeonName.h"
#include "RagnarokServer/shared/N2System/N2IDAllocator.h"
#include "RagnarokServer/shared/N3MessageMgr.h"
#include "RagnarokServer/shared/NCriticalErrorLog.h"

namespace std {
typedef N2DualKeyMap<unsigned long, unsigned int, CMemorialDungeon*>::CObject MemorialDungeonObject;
typedef pair<const unsigned long, MemorialDungeonObject> MemorialDungeonPair;
typedef _Tree_node<MemorialDungeonPair, void*> MemorialDungeonNode;
typedef _Tmap_traits<unsigned long, MemorialDungeonObject, less<unsigned long>, allocator<MemorialDungeonPair>, 0> MemorialDungeonTraits;
typedef _Tree_val<_Tree_simple_types<MemorialDungeonPair> > MemorialDungeonTreeVal;
typedef N2DualKeyMap<unsigned long, unsigned long, CMemorialDungeonReservedPlayer>::CObject MemorialReservedObject;
typedef pair<const unsigned long, MemorialReservedObject> MemorialReservedPair;
typedef _Tree_node<MemorialReservedPair, void*> MemorialReservedNode;
typedef _Tmap_traits<unsigned long, MemorialReservedObject, less<unsigned long>, allocator<MemorialReservedPair>, 0> MemorialReservedTraits;
typedef pair<const unsigned int, unsigned long> MemorialDungeonKeyPair;
typedef _Tree_node<MemorialDungeonKeyPair, void*> MemorialDungeonKeyNode;
typedef _Tmap_traits<unsigned int, unsigned long, less<unsigned int>, allocator<MemorialDungeonKeyPair>, 0> MemorialDungeonKeyTraits;
typedef _Tree_val<_Tree_simple_types<MemorialDungeonKeyPair> > MemorialDungeonKeyTreeVal;
typedef _Tree_val<_Tree_simple_types<MemorialReservedPair> > MemorialReservedTreeVal;

template <>
MemorialReservedNode* _Tree_comp_alloc<MemorialReservedTraits>::_Buyheadnode();
template <>
MemorialReservedNode* _Tree_comp_alloc<MemorialReservedTraits>::_Buynode0();
template <>
void _Tree_comp_alloc<MemorialReservedTraits>::_Freenode0(MemorialReservedNode* _Pnode);
template <>
void _Tree<MemorialDungeonTraits>::_Destroy_if_node(MemorialDungeonNode* _Newnode);
template <>
void _Tree<MemorialDungeonTraits>::_Erase(MemorialDungeonNode* _Rootnode);
template <>
void _Tree<MemorialDungeonTraits>::clear() noexcept;
template <>
void _Tree<MemorialReservedTraits>::_Destroy_if_node(MemorialReservedNode* _Newnode);
template <>
void _Tree<MemorialReservedTraits>::_Erase(MemorialReservedNode* _Rootnode);
template <>
void _Tree<MemorialReservedTraits>::clear() noexcept;

template <>
map<unsigned long, MemorialDungeonObject>::map();
template <>
map<unsigned long, MemorialReservedObject>::map();
template <>
_Tree<MemorialDungeonTraits>::~_Tree() noexcept;
template <>
_Tree<MemorialReservedTraits>::~_Tree() noexcept;

// OFFSET: 0x0042E582
// FUNCTION: fn_01554
template <>
template <>
pair<const unsigned long, MemorialReservedObject>::pair(pair<unsigned long, MemorialReservedObject>&& _Right)
    : first(_STD move(_Right.first)), second(_STD move(_Right.second)) {
}

// OFFSET: 0x0042E5B4
// FUNCTION: fn_01555
template <>
template <>
MemorialDungeonNode* _Tree_comp_alloc<MemorialDungeonTraits>::_Buynode(pair<unsigned long, MemorialDungeonObject>&& _Val) {
  MemorialDungeonNode* _Pnode = _Buynode0();
  _Pnode->_Color = _Red;
  _Pnode->_Isnil = false;
  _TRY_BEGIN
  _Alnode_traits::construct(_Getal(), _STD addressof(_Pnode->_Myval),
                            _STD forward<pair<unsigned long, MemorialDungeonObject> >(_Val));
  _CATCH_ALL
  _Freenode0(_Pnode);
  _RERAISE;
  _CATCH_END
  return (_Pnode);
}

// OFFSET: 0x0042E604
// FUNCTION: fn_01556
template <>
template <>
MemorialReservedNode* _Tree_comp_alloc<MemorialReservedTraits>::_Buynode(pair<unsigned long, MemorialReservedObject>&& _Val) {
  MemorialReservedNode* _Pnode = _Buynode0();
  _Pnode->_Color = _Red;
  _Pnode->_Isnil = false;
  _TRY_BEGIN
  _Alnode_traits::construct(_Getal(), _STD addressof(_Pnode->_Myval),
                            _STD forward<pair<unsigned long, MemorialReservedObject> >(_Val));
  _CATCH_ALL
  _Freenode0(_Pnode);
  _RERAISE;
  _CATCH_END
  return (_Pnode);
}

// OFFSET: 0x0042E4A4
// FUNCTION: fn_01551
template <>
template <>
pair<unsigned long, MemorialDungeonObject>::pair(const unsigned long& _Val1, MemorialDungeonObject&& _Val2) noexcept
    : first(_STD forward<const unsigned long&>(_Val1)), second(_STD forward<MemorialDungeonObject>(_Val2)) {
}

// OFFSET: 0x0042E4FC
// FUNCTION: fn_01552
template <>
template <>
pair<unsigned long, MemorialReservedObject>::pair(const unsigned long& _Val1, MemorialReservedObject&& _Val2)
    : first(_STD forward<const unsigned long&>(_Val1)), second(_STD forward<MemorialReservedObject>(_Val2)) {
}

// OFFSET: 0x0042EA8A
// FUNCTION: fn_01563
template <>
pair<unsigned long, MemorialDungeonObject> make_pair(const unsigned long& _Val1, MemorialDungeonObject&& _Val2) {
  return (pair<unsigned long, MemorialDungeonObject>(_STD forward<const unsigned long&>(_Val1), _STD forward<MemorialDungeonObject>(_Val2)));
}

// OFFSET: 0x0042EABC
// FUNCTION: fn_01564
template <>
pair<unsigned long, MemorialReservedObject> make_pair(const unsigned long& _Val1, MemorialReservedObject&& _Val2) {
  return (pair<unsigned long, MemorialReservedObject>(_STD forward<const unsigned long&>(_Val1), _STD forward<MemorialReservedObject>(_Val2)));
}

// OFFSET: 0x00430AE7
// FUNCTION: fn_01614
template <>
MemorialReservedNode* _Tree_comp_alloc<MemorialReservedTraits>::_Buyheadnode() {
  _Alnode& _Al = _Getal();
  MemorialReservedNode* _Pnode = _Al.allocate(1);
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

template MemorialReservedNode* _Tree_comp_alloc<MemorialReservedTraits>::_Buyheadnode();

// OFFSET: 0x00430B37
// FUNCTION: fn_01615
template <>
MemorialReservedNode* _Tree_comp_alloc<MemorialReservedTraits>::_Buynode0() {
  _Alnode& _Al = _Getal();
  MemorialReservedNode* _Pnode = _Al.allocate(1);
  MemorialReservedTreeVal& _My_data = _Get_data();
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

// OFFSET: 0x00430C53
// FUNCTION: fn_01620
template <>
void _Tree_comp_alloc<MemorialReservedTraits>::_Freenode0(MemorialReservedNode* _Pnode) {
  MemorialReservedNode::_Freenode0(_Getal(), _Pnode);
}

// OFFSET: 0x00430BCE
// FUNCTION: fn_01618
template <>
void _Tree<MemorialDungeonTraits>::_Erase(MemorialDungeonNode* _Rootnode) {
  for (MemorialDungeonNode* _Pnode = _Rootnode; !_Pnode->_Isnil; _Rootnode = _Pnode) {
    _Erase(_Pnode->_Right);
    _Pnode = _Pnode->_Left;
    _Alnode& _Al = this->_Getal();
    _Alnode_traits::destroy(_Al, _STD addressof(_Rootnode->_Myval));
    MemorialDungeonNode::_Freenode0(_Al, _Rootnode);
  }
}

// OFFSET: 0x00430C9D
// FUNCTION: fn_01622
template <>
void _Tree<MemorialDungeonTraits>::clear() noexcept {
  MemorialDungeonTreeVal& _My_data = this->_Get_data();
  MemorialDungeonNode* _Head = _My_data._Myhead;
  _Erase(_My_data._Root());
  _My_data._Root() = _Head;
  _My_data._Lmost() = _Head;
  _My_data._Rmost() = _Head;
  _My_data._Mysize = 0;
}

// OFFSET: 0x00430EAC
// FUNCTION: fn_01628
template <>
_Tree<MemorialDungeonTraits>::iterator _Tree<MemorialDungeonTraits>::erase(const_iterator _Where) {
  MemorialDungeonTreeVal& _My_data = this->_Get_data();
  const_iterator _Successor = _Where;
  ++_Successor;
  MemorialDungeonNode* _Erasednode = _My_data._Extract(_Where);
  _Alnode& _Al = this->_Getal();
  _Alnode_traits::destroy(_Al, _STD addressof(_Erasednode->_Myval));
  MemorialDungeonNode::_Freenode0(_Al, _Erasednode);
  return (iterator(_Successor._Ptr, _STD addressof(_My_data)));
}

// OFFSET: 0x00430E5F
// FUNCTION: fn_01627
template <>
_Tree<MemorialDungeonTraits>::iterator _Tree<MemorialDungeonTraits>::erase(const_iterator _First, const_iterator _Last) {
  if (_First == begin() && _Last == end()) {
    clear();
    return (begin());
  }
  while (_First != _Last) {
    erase(_First++);
  }
  return (iterator(_First._Ptr, _STD addressof(this->_Get_data())));
}

// OFFSET: 0x00430BAD
// FUNCTION: fn_01617
template <>
void _Tree<MemorialReservedTraits>::_Destroy_if_node(MemorialReservedNode* _Newnode) {
  _Alnode& _Al = this->_Getal();
  _Alnode_traits::destroy(_Al, _STD addressof(_Newnode->_Myval));
  MemorialReservedNode::_Freenode0(_Al, _Newnode);
}

// OFFSET: 0x00430C10
// FUNCTION: fn_01619
template <>
void _Tree<MemorialReservedTraits>::_Erase(MemorialReservedNode* _Rootnode) {
  for (MemorialReservedNode* _Pnode = _Rootnode; !_Pnode->_Isnil; _Rootnode = _Pnode) {
    _Erase(_Pnode->_Right);
    _Pnode = _Pnode->_Left;
    _Alnode& _Al = this->_Getal();
    _Alnode_traits::destroy(_Al, _STD addressof(_Rootnode->_Myval));
    MemorialReservedNode::_Freenode0(_Al, _Rootnode);
  }
}

// OFFSET: 0x00430CEE
// FUNCTION: fn_01623
template <>
void _Tree<MemorialReservedTraits>::clear() noexcept {
  MemorialReservedTreeVal& _My_data = this->_Get_data();
  MemorialReservedNode* _Head = _My_data._Myhead;
  _Erase(_My_data._Root());
  _My_data._Root() = _Head;
  _My_data._Lmost() = _Head;
  _My_data._Rmost() = _Head;
  _My_data._Mysize = 0;
}

// OFFSET: 0x00430F3B
// FUNCTION: fn_01630
template <>
_Tree<MemorialReservedTraits>::iterator _Tree<MemorialReservedTraits>::erase(const_iterator _Where) {
  MemorialReservedTreeVal& _My_data = this->_Get_data();
  const_iterator _Successor = _Where;
  ++_Successor;
  MemorialReservedNode* _Erasednode = _My_data._Extract(_Where);
  _Alnode& _Al = this->_Getal();
  _Alnode_traits::destroy(_Al, _STD addressof(_Erasednode->_Myval));
  MemorialReservedNode::_Freenode0(_Al, _Erasednode);
  return (iterator(_Successor._Ptr, _STD addressof(_My_data)));
}

// OFFSET: 0x00430EEE
// FUNCTION: fn_01629
template <>
_Tree<MemorialReservedTraits>::iterator _Tree<MemorialReservedTraits>::erase(const_iterator _First, const_iterator _Last) {
  if (_First == begin() && _Last == end()) {
    clear();
    return (begin());
  }
  while (_First != _Last) {
    erase(_First++);
  }
  return (iterator(_First._Ptr, _STD addressof(this->_Get_data())));
}

// OFFSET: 0x00430B8D
// FUNCTION: fn_01616
template <>
void _Tree<MemorialDungeonTraits>::_Destroy_if_node(MemorialDungeonNode* _Newnode) {
  _Alnode& _Al = this->_Getal();
  _Alnode_traits::destroy(_Al, _STD addressof(_Newnode->_Myval));
  MemorialDungeonNode::_Freenode0(_Al, _Newnode);
}

// OFFSET: 0x0042E654
// FUNCTION: fn_01557
template <>
template <>
_Tree_iterator<MemorialDungeonTreeVal> _Tree<MemorialDungeonTraits>::_Insert_at(bool _Addleft, MemorialDungeonNode* _Wherenode, MemorialDungeonPair& _Val, MemorialDungeonNode* _Node) {
  MemorialDungeonTreeVal& _My_data = this->_Get_data();
  if (max_size() - 1 <= _My_data._Mysize) {
    _Destroy_if_node(_Node);
    _Xlength_error("map/set<T> too long");
  }
  MemorialDungeonNode* _Newnode = _Buy_if_not_node(_Node, _STD forward<MemorialDungeonPair&>(_Val));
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
  for (MemorialDungeonNode* _Pnode = _Newnode; _Pnode->_Parent->_Color == this->_Red;) {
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
  return (_Tree_iterator<MemorialDungeonTreeVal>(_Newnode, _STD addressof(_My_data)));
}

// OFFSET: 0x0042E779
// FUNCTION: fn_01558
template <>
template <>
_Tree_iterator<MemorialReservedTreeVal> _Tree<MemorialReservedTraits>::_Insert_at(bool _Addleft, MemorialReservedNode* _Wherenode, MemorialReservedPair& _Val, MemorialReservedNode* _Node) {
  MemorialReservedTreeVal& _My_data = this->_Get_data();
  if (max_size() - 1 <= _My_data._Mysize) {
    _Destroy_if_node(_Node);
    _Xlength_error("map/set<T> too long");
  }
  MemorialReservedNode* _Newnode = _Buy_if_not_node(_Node, _STD forward<MemorialReservedPair&>(_Val));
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
  for (MemorialReservedNode* _Pnode = _Newnode; _Pnode->_Parent->_Color == this->_Red;) {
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
  return (_Tree_iterator<MemorialReservedTreeVal>(_Newnode, _STD addressof(_My_data)));
}

// OFFSET: 0x0042E89E
// FUNCTION: fn_01559
template <>
template <>
pair<_Tree_iterator<MemorialDungeonTreeVal>, bool> _Tree<MemorialDungeonTraits>::_Insert_nohint(
    bool _Leftish, MemorialDungeonPair& _Val, MemorialDungeonNode* _Newnode) {
  MemorialDungeonTreeVal& _My_data = this->_Get_data();
  _TRY_BEGIN
  MemorialDungeonNode* _Wherenode = _My_data._Myhead;
  MemorialDungeonNode* _Trynode = _Wherenode->_Parent;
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
  if (this->_Multi) {
    return (pair<_Tree_iterator<MemorialDungeonTreeVal>, bool>(
        _Insert_at(_Addleft, _Wherenode, _STD forward<MemorialDungeonPair&>(_Val), _Newnode), true));
  } else {
    _Tree_iterator<MemorialDungeonTreeVal> _Where =
        _Tree_iterator<MemorialDungeonTreeVal>(_Wherenode, _STD addressof(_My_data));
    if (!_Addleft) {
    } else if (_Where == begin()) {
      return (pair<_Tree_iterator<MemorialDungeonTreeVal>, bool>(
          _Insert_at(true, _Wherenode, _STD forward<MemorialDungeonPair&>(_Val), _Newnode), true));
    } else {
      --_Where;
    }
    if (_DEBUG_LT_PRED(this->_Getcomp(), this->_Key(_Where._Ptr), this->_Kfn(_Val))) {
      return (pair<_Tree_iterator<MemorialDungeonTreeVal>, bool>(
          _Insert_at(_Addleft, _Wherenode, _STD forward<MemorialDungeonPair&>(_Val), _Newnode), true));
    } else {
      _Destroy_if_node(_Newnode);
      return (pair<_Tree_iterator<MemorialDungeonTreeVal>, bool>(_Where, false));
    }
  }
  _CATCH_ALL
  _Destroy_if_node(_Newnode);
  _RERAISE;
  _CATCH_END
}

// OFFSET: 0x0042E96D
// FUNCTION: fn_01560
template <>
template <>
pair<_Tree_iterator<MemorialReservedTreeVal>, bool> _Tree<MemorialReservedTraits>::_Insert_nohint(
    bool _Leftish, MemorialReservedPair& _Val, MemorialReservedNode* _Newnode) {
  MemorialReservedTreeVal& _My_data = this->_Get_data();
  _TRY_BEGIN
  MemorialReservedNode* _Wherenode = _My_data._Myhead;
  MemorialReservedNode* _Trynode = _Wherenode->_Parent;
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
  if (this->_Multi) {
    return (pair<_Tree_iterator<MemorialReservedTreeVal>, bool>(
        _Insert_at(_Addleft, _Wherenode, _STD forward<MemorialReservedPair&>(_Val), _Newnode), true));
  } else {
    _Tree_iterator<MemorialReservedTreeVal> _Where =
        _Tree_iterator<MemorialReservedTreeVal>(_Wherenode, _STD addressof(_My_data));
    if (!_Addleft) {
    } else if (_Where == begin()) {
      return (pair<_Tree_iterator<MemorialReservedTreeVal>, bool>(
          _Insert_at(true, _Wherenode, _STD forward<MemorialReservedPair&>(_Val), _Newnode), true));
    } else {
      --_Where;
    }
    if (_DEBUG_LT_PRED(this->_Getcomp(), this->_Key(_Where._Ptr), this->_Kfn(_Val))) {
      return (pair<_Tree_iterator<MemorialReservedTreeVal>, bool>(
          _Insert_at(_Addleft, _Wherenode, _STD forward<MemorialReservedPair&>(_Val), _Newnode), true));
    } else {
      _Destroy_if_node(_Newnode);
      return (pair<_Tree_iterator<MemorialReservedTreeVal>, bool>(_Where, false));
    }
  }
  _CATCH_ALL
  _Destroy_if_node(_Newnode);
  _RERAISE;
  _CATCH_END
}

// OFFSET: 0x0042EA3C
// FUNCTION: fn_01561
template <>
template <>
pair<_Tree_iterator<MemorialDungeonTreeVal>, bool> _Tree<MemorialDungeonTraits>::emplace(pair<unsigned long, MemorialDungeonObject>&& _Val) {
  MemorialDungeonNode* _Newnode = this->_Buynode(_STD forward<pair<unsigned long, MemorialDungeonObject> >(_Val));
  return (_Insert_nohint(false, _Newnode->_Myval, _Newnode));
}

// OFFSET: 0x0042EA63
// FUNCTION: fn_01562
template <>
template <>
pair<_Tree_iterator<MemorialReservedTreeVal>, bool> _Tree<MemorialReservedTraits>::emplace(pair<unsigned long, MemorialReservedObject>&& _Val) {
  MemorialReservedNode* _Newnode = this->_Buynode(_STD forward<pair<unsigned long, MemorialReservedObject> >(_Val));
  return (_Insert_nohint(false, _Newnode->_Myval, _Newnode));
}

// OFFSET: 0x0042EB5C
// FUNCTION: fn_01567
template <>
map<unsigned long, MemorialDungeonObject>::map() : _Mybase(key_compare()) {
}

// OFFSET: 0x0042EB87
// FUNCTION: fn_01568
template <>
map<unsigned long, MemorialReservedObject>::map() : _Mybase(key_compare()) {
}

// OFFSET: 0x0042EDEC
// FUNCTION: fn_01575
template <>
_Tree<MemorialDungeonTraits>::~_Tree() noexcept {
  _Tidy();
}

// OFFSET: 0x0042EE45
// FUNCTION: fn_01576
template <>
_Tree<MemorialReservedTraits>::~_Tree() noexcept {
  _Tidy();
}

}
