#pragma once

#include "RagnarokServer/InterServer/Memorial_Dungeon/MemorialDungeon.h"
#include <windows.h>
#include <ctime>
#include <list>
#include <tuple>
#include <utility>
#include "RagnarokServer/InterServer/Instant_Map/InstantMapMgr.h"
#include "RagnarokServer/InterServer/Memorial_Dungeon/MemorialDungeonConfig.h"
#include "RagnarokServer/InterServer/Memorial_Dungeon/MemorialDungeonDBLogMgr.h"
#include "RagnarokServer/InterServer/Memorial_Dungeon/MemorialDungeonFactorGenerator.h"
#include "RagnarokServer/InterServer/Memorial_Dungeon/MemorialDungeonMgr.h"
#include "RagnarokServer/InterServer/PartyMgr.h"
#include "RagnarokServer/shared/CMemorialDungeonFileLog.h"
#include "RagnarokServer/shared/MemorialDungeonName.h"
#include "RagnarokServer/shared/N3MessageMgr.h"
#include "RagnarokServer/shared/NCriticalErrorLog.h"

namespace std {
typedef pair<const unsigned int, int> MDTimerPair;
typedef _Tree_node<MDTimerPair, void*> MDTimerNode;
typedef _Tmap_traits<unsigned int, int, less<unsigned int>, allocator<MDTimerPair>, 1> MDTimerTraits;
typedef _Tree_val<_Tree_simple_types<MDTimerPair> > MDTimerTreeVal;
typedef pair<const unsigned long, CMemorialDungeon::CPlayer> MDPlayerPair;
typedef _Tree_node<MDPlayerPair, void*> MDPlayerNode;
typedef _Tmap_traits<unsigned long, CMemorialDungeon::CPlayer, less<unsigned long>, allocator<MDPlayerPair>, 0> MDPlayerTraits;
typedef _Tree_val<_Tree_simple_types<MDPlayerPair> > MDPlayerTreeVal;
typedef pair<const string, CMemorialDungeon::CMapInfo> MDMapPair;
typedef _Tree_node<MDMapPair, void*> MDMapNode;
typedef _Tmap_traits<string, CMemorialDungeon::CMapInfo, less<string>, allocator<MDMapPair>, 0> MDMapTraits;
typedef _Tree_val<_Tree_simple_types<MDMapPair> > MDMapTreeVal;

template <>
_Tree<MDMapTraits>::~_Tree() noexcept;
template <>
template <>
MDPlayerNode* _Tree_comp_alloc<MDPlayerTraits>::_Buynode(const MDPlayerPair& _Val);
template <>
template <>
MDMapNode* _Tree_comp_alloc<MDMapTraits>::_Buynode(const MDMapPair& _Val);
template <>
template <>
_Tree_iterator<MDTimerTreeVal> _Tree<MDTimerTraits>::_Insert_at(bool _Addleft, MDTimerNode* _Wherenode, const MDTimerPair& _Val, _Not_a_node_tag _Node);
template <>
template <>
_Tree_iterator<MDPlayerTreeVal> _Tree<MDPlayerTraits>::_Insert_at(bool _Addleft, MDPlayerNode* _Wherenode, const MDPlayerPair& _Val, _Not_a_node_tag _Node);
template <>
template <>
_Tree_iterator<MDMapTreeVal> _Tree<MDMapTraits>::_Insert_at(bool _Addleft, MDMapNode* _Wherenode, const MDMapPair& _Val, _Not_a_node_tag _Node);
template <>
template <>
MDTimerNode* _Tree_comp_alloc<MDTimerTraits>::_Buynode(const MDTimerPair& _Val);
template <>
template <>
pair<_Tree_iterator<MDPlayerTreeVal>, bool> _Tree<MDPlayerTraits>::_Insert_nohint(bool _Leftish, const MDPlayerPair& _Val, _Not_a_node_tag _Newnode);
template <>
template <>
pair<_Tree_iterator<MDTimerTreeVal>, bool> _Tree<MDTimerTraits>::_Insert_nohint(bool _Leftish, const MDTimerPair& _Val, _Not_a_node_tag _Newnode);

// OFFSET: 0x0042C4B6
// FUNCTION: fn_01489
template <>
template <>
MDMapPair::pair(string&& _Val1, CMemorialDungeon::CMapInfo&& _Val2) noexcept
    : first(forward<string>(_Val1)), second(forward<CMemorialDungeon::CMapInfo>(_Val2)) {
}

// OFFSET: 0x0042DC58
// FUNCTION: fn_01526
template <>
MDPlayerNode* _Tree_comp_alloc<MDPlayerTraits>::_Buynode0() {
  _Alnode& _Al = _Getal();
  MDPlayerNode* _Pnode = _Al.allocate(1);
  MDPlayerTreeVal& _My_data = _Get_data();
  _TRY_BEGIN
  _Alnode_traits::construct(_Al, addressof(_Pnode->_Left), _My_data._Myhead);
  _Alnode_traits::construct(_Al, addressof(_Pnode->_Parent), _My_data._Myhead);
  _Alnode_traits::construct(_Al, addressof(_Pnode->_Right), _My_data._Myhead);
  _CATCH_ALL
  _Al.deallocate(_Pnode, 1);
  _RERAISE;
  _CATCH_END
  return (_Pnode);
}

// OFFSET: 0x0042DCAB
// FUNCTION: fn_01527
template <>
void _Tree<MDPlayerTraits>::_Erase(MDPlayerNode* _Rootnode) {
  for (MDPlayerNode* _Pnode = _Rootnode; !_Pnode->_Isnil; _Rootnode = _Pnode) {
    _Erase(_Pnode->_Right);
    _Pnode = _Pnode->_Left;
    _Alnode& _Al = this->_Getal();
    _Alnode_traits::destroy(_Al, addressof(_Rootnode->_Myval));
    MDPlayerNode::_Freenode0(_Al, _Rootnode);
  }
}

// OFFSET: 0x0042DCED
// FUNCTION: fn_01528
template <>
void _Tree<MDMapTraits>::_Erase(MDMapNode* _Rootnode) {
  for (MDMapNode* _Pnode = _Rootnode; !_Pnode->_Isnil; _Rootnode = _Pnode) {
    _Erase(_Pnode->_Right);
    _Pnode = _Pnode->_Left;
    _Alnode& _Al = this->_Getal();
    _Alnode_traits::destroy(_Al, addressof(_Rootnode->_Myval));
    MDMapNode::_Freenode0(_Al, _Rootnode);
  }
}

// OFFSET: 0x0042DD38
// FUNCTION: fn_01529
template <>
void _Tree_comp_alloc<MDPlayerTraits>::_Freenode0(MDPlayerNode* _Pnode) {
  MDPlayerNode::_Freenode0(_Getal(), _Pnode);
}

// FOLDED: fn_01491
template <>
template <>
MDTimerNode* _Tree_comp_alloc<MDTimerTraits>::_Buynode(const MDTimerPair& _Val) {
  MDTimerNode* _Pnode = _Buynode0();
  _Pnode->_Color = _Red;
  _Pnode->_Isnil = false;
  _TRY_BEGIN
  _Alnode_traits::construct(_Getal(), addressof(_Pnode->_Myval), forward<const MDTimerPair&>(_Val));
  _CATCH_ALL
  _Freenode0(_Pnode);
  _RERAISE;
  _CATCH_END
  return _Pnode;
}

// OFFSET: 0x0042C724
// FUNCTION: fn_01494
template <>
template <>
_Tree_iterator<MDTimerTreeVal> _Tree<MDTimerTraits>::_Insert_at(bool _Addleft, MDTimerNode* _Wherenode, const MDTimerPair& _Val, _Not_a_node_tag _Node) {
  MDTimerTreeVal& _My_data = this->_Get_data();
  if (max_size() - 1 <= _My_data._Mysize) {
    _Destroy_if_node(_Node);
    _Xlength_error("map/set<T> too long");
  }
  MDTimerNode* _Newnode = _Buy_if_not_node(_Node, forward<const MDTimerPair&>(_Val));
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
  for (MDTimerNode* _Pnode = _Newnode; _Pnode->_Parent->_Color == this->_Red;) {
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
  return _Tree_iterator<MDTimerTreeVal>(_Newnode, addressof(_My_data));
}

// OFFSET: 0x0042C50F
// FUNCTION: fn_01490
template <>
template <>
MDPlayerNode* _Tree_comp_alloc<MDPlayerTraits>::_Buynode(const MDPlayerPair& _Val) {
  MDPlayerNode* _Pnode = _Buynode0();
  _Pnode->_Color = _Red;
  _Pnode->_Isnil = false;
  _TRY_BEGIN
  _Alnode_traits::construct(_Getal(), addressof(_Pnode->_Myval), forward<const MDPlayerPair&>(_Val));
  _CATCH_ALL
  _Freenode0(_Pnode);
  _RERAISE;
  _CATCH_END
  return _Pnode;
}

// OFFSET: 0x0042C602
// FUNCTION: fn_01493
template <>
template <>
_Tree_iterator<MDPlayerTreeVal> _Tree<MDPlayerTraits>::_Insert_at(bool _Addleft, MDPlayerNode* _Wherenode, const MDPlayerPair& _Val, _Not_a_node_tag _Node) {
  MDPlayerTreeVal& _My_data = this->_Get_data();
  if (max_size() - 1 <= _My_data._Mysize) {
    _Destroy_if_node(_Node);
    _Xlength_error("map/set<T> too long");
  }
  MDPlayerNode* _Newnode = _Buy_if_not_node(_Node, forward<const MDPlayerPair&>(_Val));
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
  for (MDPlayerNode* _Pnode = _Newnode; _Pnode->_Parent->_Color == this->_Red;) {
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
  return _Tree_iterator<MDPlayerTreeVal>(_Newnode, addressof(_My_data));
}

// OFFSET: 0x0042C5B2
// FUNCTION: fn_01492
template <>
template <>
MDMapNode* _Tree_comp_alloc<MDMapTraits>::_Buynode(const MDMapPair& _Val) {
  MDMapNode* _Pnode = _Buynode0();
  _Pnode->_Color = _Red;
  _Pnode->_Isnil = false;
  _TRY_BEGIN
  _Alnode_traits::construct(_Getal(), addressof(_Pnode->_Myval), forward<const MDMapPair&>(_Val));
  _CATCH_ALL
  _Freenode0(_Pnode);
  _RERAISE;
  _CATCH_END
  return _Pnode;
}

// OFFSET: 0x0042C846
// FUNCTION: fn_01495
template <>
template <>
_Tree_iterator<MDMapTreeVal> _Tree<MDMapTraits>::_Insert_at(bool _Addleft, MDMapNode* _Wherenode, const MDMapPair& _Val, _Not_a_node_tag _Node) {
  MDMapTreeVal& _My_data = this->_Get_data();
  if (max_size() - 1 <= _My_data._Mysize) {
    _Destroy_if_node(_Node);
    _Xlength_error("map/set<T> too long");
  }
  MDMapNode* _Newnode = _Buy_if_not_node(_Node, forward<const MDMapPair&>(_Val));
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
  for (MDMapNode* _Pnode = _Newnode; _Pnode->_Parent->_Color == this->_Red;) {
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
  return _Tree_iterator<MDMapTreeVal>(_Newnode, addressof(_My_data));
}

// OFFSET: 0x0042C968
// FUNCTION: fn_01497
template <>
template <>
pair<_Tree_iterator<MDPlayerTreeVal>, bool> _Tree<MDPlayerTraits>::_Insert_nohint(bool _Leftish, const MDPlayerPair& _Val, _Not_a_node_tag _Newnode) {
  MDPlayerTreeVal& _My_data = this->_Get_data();
  _TRY_BEGIN
  MDPlayerNode* _Wherenode = _My_data._Myhead;
  MDPlayerNode* _Trynode = _Wherenode->_Parent;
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
  _Tree_iterator<MDPlayerTreeVal> _Where = _Tree_iterator<MDPlayerTreeVal>(_Wherenode, addressof(_My_data));
  if (!_Addleft) {
  } else if (_Where == begin()) {
    return pair<_Tree_iterator<MDPlayerTreeVal>, bool>(_Insert_at(true, _Wherenode, forward<const MDPlayerPair&>(_Val), _Newnode), true);
  } else {
    --_Where;
  }
  if (_DEBUG_LT_PRED(this->_Getcomp(), this->_Key(_Where._Ptr), this->_Kfn(_Val))) {
    return pair<_Tree_iterator<MDPlayerTreeVal>, bool>(_Insert_at(_Addleft, _Wherenode, forward<const MDPlayerPair&>(_Val), _Newnode), true);
  } else {
    _Destroy_if_node(_Newnode);
    return pair<_Tree_iterator<MDPlayerTreeVal>, bool>(_Where, false);
  }
  _CATCH_ALL
  _Destroy_if_node(_Newnode);
  _RERAISE;
  _CATCH_END
}

// OFFSET: 0x0042CA20
// FUNCTION: fn_01498
template <>
template <>
pair<_Tree_iterator<MDTimerTreeVal>, bool> _Tree<MDTimerTraits>::_Insert_nohint(bool _Leftish, const MDTimerPair& _Val, _Not_a_node_tag _Newnode) {
  MDTimerTreeVal& _My_data = this->_Get_data();
  _TRY_BEGIN
  MDTimerNode* _Wherenode = _My_data._Myhead;
  MDTimerNode* _Trynode = _Wherenode->_Parent;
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
  return pair<_Tree_iterator<MDTimerTreeVal>, bool>(_Insert_at(_Addleft, _Wherenode, forward<const MDTimerPair&>(_Val), _Newnode), true);
  _CATCH_ALL
  _Destroy_if_node(_Newnode);
  _RERAISE;
  _CATCH_END
}

// OFFSET: 0x0042DD4B
// FUNCTION: fn_01530
template <>
void _Tree<MDPlayerTraits>::clear() noexcept {
  MDPlayerTreeVal& _My_data = this->_Get_data();
  MDPlayerNode* _Head = _My_data._Myhead;
  _Erase(_My_data._Root());
  _My_data._Root() = _Head;
  _My_data._Lmost() = _Head;
  _My_data._Rmost() = _Head;
  _My_data._Mysize = 0;
}

// OFFSET: 0x0042DE3A
// FUNCTION: fn_01533
template <>
_Tree<MDPlayerTraits>::iterator _Tree<MDPlayerTraits>::erase(const_iterator _Where) {
  auto& _My_data = this->_Get_data();
  const_iterator _Successor = _Where;
  ++_Successor;
  MDPlayerNode* _Erasednode = _My_data._Extract(_Where);
  _Alnode& _Al = this->_Getal();
  _Alnode_traits::destroy(_Al, addressof(_Erasednode->_Myval));
  MDPlayerNode::_Freenode0(_Al, _Erasednode);
  return iterator(_Successor._Ptr, addressof(_My_data));
}

// OFFSET: 0x0042DDED
// FUNCTION: fn_01532
template <>
_Tree<MDPlayerTraits>::iterator _Tree<MDPlayerTraits>::erase(const_iterator _First, const_iterator _Last) {
  if (_First == begin() && _Last == end()) {
    clear();
    return begin();
  }
  while (_First != _Last) {
    erase(_First++);
  }
  return iterator(_First._Ptr, addressof(this->_Get_data()));
}

// OFFSET: 0x0042DD9C
// FUNCTION: fn_01531
template <>
void _Tree<MDMapTraits>::clear() noexcept {
  MDMapTreeVal& _My_data = this->_Get_data();
  MDMapNode* _Head = _My_data._Myhead;
  _Erase(_My_data._Root());
  _My_data._Root() = _Head;
  _My_data._Lmost() = _Head;
  _My_data._Rmost() = _Head;
  _My_data._Mysize = 0;
}

// OFFSET: 0x0042DEC9
// FUNCTION: fn_01535
template <>
_Tree<MDMapTraits>::iterator _Tree<MDMapTraits>::erase(const_iterator _Where) {
  auto& _My_data = this->_Get_data();
  const_iterator _Successor = _Where;
  ++_Successor;
  MDMapNode* _Erasednode = _My_data._Extract(_Where);
  _Alnode& _Al = this->_Getal();
  _Alnode_traits::destroy(_Al, addressof(_Erasednode->_Myval));
  MDMapNode::_Freenode0(_Al, _Erasednode);
  return iterator(_Successor._Ptr, addressof(_My_data));
}

// OFFSET: 0x0042DE7C
// FUNCTION: fn_01534
template <>
_Tree<MDMapTraits>::iterator _Tree<MDMapTraits>::erase(const_iterator _First, const_iterator _Last) {
  if (_First == begin() && _Last == end()) {
    clear();
    return begin();
  }
  while (_First != _Last) {
    erase(_First++);
  }
  return iterator(_First._Ptr, addressof(this->_Get_data()));
}

// OFFSET: 0x0042CB99
// FUNCTION: fn_01501
template <>
map<string, CMemorialDungeon::CMapInfo>::map() : _Mybase(key_compare()) {
}

// OFFSET: 0x0042D000
// FUNCTION: fn_01505
template <>
_Tree<MDMapTraits>::~_Tree() noexcept {
  _Tidy();
}
}
