#pragma once

#include <winsock2.h>
#include <windows.h>
#include <string.h>
#include <map>
#include <new>
#include <set>
#include <string>
#include <utility>
#include "RagnarokServer/InterServer/CEntryQueueMgr.h"
#include "RagnarokServer/InterServer/UserMgr.h"
#include "RagnarokServer/InterServer/ZSvr/CZsvrMgr.h"

namespace std {
typedef pair<const unsigned long, pair<unsigned long, string> > EntryQueueUserPair;
typedef _Tmap_traits<unsigned long, pair<unsigned long, string>, less<unsigned long>, allocator<EntryQueueUserPair>, false>
    EntryQueueUserTraits;
typedef _Tset_traits<string, less<string>, allocator<string>, false> BattleFieldMapTraits;

template <>
_Tree<EntryQueueUserTraits>::~_Tree() noexcept;
template <>
_Tree<BattleFieldMapTraits>::~_Tree() noexcept;
template <>
_Tree_comp_alloc<EntryQueueUserTraits>::~_Tree_comp_alloc() noexcept;
template <>
_Tree_comp_alloc<BattleFieldMapTraits>::~_Tree_comp_alloc() noexcept;

typedef _Tree_node<pair<const unsigned long, pair<unsigned long, string> >, void*> QueueUserNodeDecl;
typedef _Tree_node<string, void*> BattleMapNodeDecl;
template <>
void _Tree_comp_alloc<EntryQueueUserTraits>::_Freenode0(QueueUserNodeDecl* _Pnode);
template <>
void _Tree_comp_alloc<BattleFieldMapTraits>::_Freenode0(BattleMapNodeDecl* _Pnode);
template <>
QueueUserNodeDecl* _Tree_comp_alloc<EntryQueueUserTraits>::_Buynode0();
template <>
BattleMapNodeDecl* _Tree_comp_alloc<BattleFieldMapTraits>::_Buynode0();

typedef pair<unsigned long, string> QueueUserValue;
typedef pair<const unsigned long, QueueUserValue> QueueUserPair;
typedef _Tree_node<QueueUserPair, void*> QueueUserNode;
typedef _Tree_val<_Tree_simple_types<QueueUserPair> > QueueUserTreeVal;
typedef _Tree_node<string, void*> BattleMapNode;
typedef _Tree_val<_Tree_simple_types<string> > BattleMapTreeVal;

// OFFSET: 0x004220C2
// FUNCTION: fn_01150
template <>
template <>
QueueUserValue::pair(const unsigned long& _Val1, const string& _Val2) : first(_Val1), second(_Val2) {
}

// OFFSET: 0x004220FB
// FUNCTION: fn_01151
template <>
template <>
QueueUserNode* _Tree_comp_alloc<EntryQueueUserTraits>::_Buynode(QueueUserPair&& _Val) {
  QueueUserNode* _Pnode = _Buynode0();
  _Pnode->_Color = _Red;
  _Pnode->_Isnil = false;
  _TRY_BEGIN
  _Alnode_traits::construct(_Getal(), addressof(_Pnode->_Myval), _STD forward<QueueUserPair>(_Val));
  _CATCH_ALL
  _Freenode0(_Pnode);
  _RERAISE;
  _CATCH_END
  return (_Pnode);
}

// OFFSET: 0x0042214B
// FUNCTION: fn_01152
template <>
template <>
BattleMapNode* _Tree_comp_alloc<BattleFieldMapTraits>::_Buynode(string&& _Val) {
  BattleMapNode* _Pnode = _Buynode0();
  _Pnode->_Color = _Red;
  _Pnode->_Isnil = false;
  _TRY_BEGIN
  _Alnode_traits::construct(_Getal(), addressof(_Pnode->_Myval), _STD forward<string>(_Val));
  _CATCH_ALL
  _Freenode0(_Pnode);
  _RERAISE;
  _CATCH_END
  return (_Pnode);
}

// OFFSET: 0x0042219B
// FUNCTION: fn_01153
template <>
template <>
_Tree_iterator<QueueUserTreeVal> _Tree<EntryQueueUserTraits>::_Insert_at(bool _Addleft, QueueUserNode* _Wherenode,
                                                                    QueueUserPair&& _Val, _Not_a_node_tag _Node) {
  QueueUserTreeVal& _My_data = this->_Get_data();
  if (max_size() - 1 <= _My_data._Mysize) {
    _Destroy_if_node(_Node);
    _Xlength_error("map/set<T> too long");
  }
  QueueUserNode* _Newnode = _Buy_if_not_node(_Node, _STD forward<QueueUserPair>(_Val));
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
  for (QueueUserNode* _Pnode = _Newnode; _Pnode->_Parent->_Color == this->_Red;) {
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
  return (_Tree_iterator<QueueUserTreeVal>(_Newnode, addressof(_My_data)));
}

// OFFSET: 0x004222BD
// FUNCTION: fn_01154
template <>
template <>
_Tree_const_iterator<BattleMapTreeVal> _Tree<BattleFieldMapTraits>::_Insert_at(bool _Addleft, BattleMapNode* _Wherenode,
                                                                               string&& _Val, _Not_a_node_tag _Node) {
  BattleMapTreeVal& _My_data = this->_Get_data();
  if (max_size() - 1 <= _My_data._Mysize) {
    _Destroy_if_node(_Node);
    _Xlength_error("map/set<T> too long");
  }
  BattleMapNode* _Newnode = _Buy_if_not_node(_Node, _STD forward<string>(_Val));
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
  for (BattleMapNode* _Pnode = _Newnode; _Pnode->_Parent->_Color == this->_Red;) {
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
  return (_Tree_const_iterator<BattleMapTreeVal>(_Newnode, addressof(_My_data)));
}

// OFFSET: 0x004223DF
// FUNCTION: fn_01155
template <>
template <>
pair<_Tree_iterator<QueueUserTreeVal>, bool> _Tree<EntryQueueUserTraits>::_Insert_nohint(bool _Leftish, QueueUserPair&& _Val,
                                                                                    _Not_a_node_tag _Newnode) {
  QueueUserTreeVal& _My_data = this->_Get_data();
  _TRY_BEGIN
  QueueUserNode* _Wherenode = _My_data._Myhead;
  QueueUserNode* _Trynode = _Wherenode->_Parent;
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
  _Tree_iterator<QueueUserTreeVal> _Where = _Tree_iterator<QueueUserTreeVal>(_Wherenode, addressof(_My_data));
  if (!_Addleft) {
  } else if (_Where == begin()) {
    return (pair<_Tree_iterator<QueueUserTreeVal>, bool>(
        _Insert_at(true, _Wherenode, _STD forward<QueueUserPair>(_Val), _Newnode), true));
  } else {
    --_Where;
  }
  if (_DEBUG_LT_PRED(this->_Getcomp(), this->_Key(_Where._Ptr), this->_Kfn(_Val))) {
    return (pair<_Tree_iterator<QueueUserTreeVal>, bool>(
        _Insert_at(_Addleft, _Wherenode, _STD forward<QueueUserPair>(_Val), _Newnode), true));
  } else {
    _Destroy_if_node(_Newnode);
    return (pair<_Tree_iterator<QueueUserTreeVal>, bool>(_Where, false));
  }
  _CATCH_ALL
  _Destroy_if_node(_Newnode);
  _RERAISE;
  _CATCH_END
}

// OFFSET: 0x00422497
// FUNCTION: fn_01156
template <>
template <>
pair<_Tree_const_iterator<BattleMapTreeVal>, bool> _Tree<BattleFieldMapTraits>::_Insert_nohint(bool _Leftish, string&& _Val,
                                                                                               _Not_a_node_tag _Newnode) {
  BattleMapTreeVal& _My_data = this->_Get_data();
  _TRY_BEGIN
  BattleMapNode* _Wherenode = _My_data._Myhead;
  BattleMapNode* _Trynode = _Wherenode->_Parent;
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
  _Tree_const_iterator<BattleMapTreeVal> _Where = _Tree_const_iterator<BattleMapTreeVal>(_Wherenode, addressof(_My_data));
  if (!_Addleft) {
  } else if (_Where == begin()) {
    return (pair<_Tree_const_iterator<BattleMapTreeVal>, bool>(
        _Insert_at(true, _Wherenode, _STD forward<string>(_Val), _Newnode), true));
  } else {
    --_Where;
  }
  if (_DEBUG_LT_PRED(this->_Getcomp(), this->_Key(_Where._Ptr), this->_Kfn(_Val))) {
    return (pair<_Tree_const_iterator<BattleMapTreeVal>, bool>(
        _Insert_at(_Addleft, _Wherenode, _STD forward<string>(_Val), _Newnode), true));
  } else {
    _Destroy_if_node(_Newnode);
    return (pair<_Tree_const_iterator<BattleMapTreeVal>, bool>(_Where, false));
  }
  _CATCH_ALL
  _Destroy_if_node(_Newnode);
  _RERAISE;
  _CATCH_END
}

// OFFSET: 0x00422565
// FUNCTION: fn_01157
template <>
QueueUserValue make_pair(unsigned long& _Val1, string& _Val2) {
  return (QueueUserValue(_STD forward<unsigned long&>(_Val1), _STD forward<string&>(_Val2)));
}

// OFFSET: 0x00422597
// FUNCTION: fn_01158
template <>
map<unsigned long, QueueUserValue>::map() : _Mybase(key_compare()) {
}

// OFFSET: 0x00422666
// FUNCTION: fn_01161
template <>
set<string>::set() : _Mybase(key_compare()) {
}

// OFFSET: 0x004226E3
// FUNCTION: fn_01163
template <>
_Tree<EntryQueueUserTraits>::~_Tree() noexcept {
  _Tidy();
}

// OFFSET: 0x0042273C
// FUNCTION: fn_01164
template <>
_Tree<BattleFieldMapTraits>::~_Tree() noexcept {
  _Tidy();
}

// OFFSET: 0x00422795
// FUNCTION: fn_01165
template <>
_Tree_comp_alloc<EntryQueueUserTraits>::~_Tree_comp_alloc() noexcept {
  _Freeheadnode(_Get_data()._Myhead);
}

// OFFSET: 0x004227CF
// FUNCTION: fn_01166
template <>
_Tree_comp_alloc<BattleFieldMapTraits>::~_Tree_comp_alloc() noexcept {
  _Freeheadnode(_Get_data()._Myhead);
}

// OFFSET: 0x00423123
// FUNCTION: fn_01191
template <>
void allocator<QueueUserNode>::deallocate(QueueUserNode* _Ptr, size_t _Count) {
  _Deallocate<8, 0>(_Ptr, _Count * sizeof(QueueUserNode));
}

// OFFSET: 0x0042305B
// FUNCTION: fn_01187
template <>
void _Tree_comp_alloc<EntryQueueUserTraits>::_Freenode0(QueueUserNode* _Pnode) {
  QueueUserNode::_Freenode0(_Getal(), _Pnode);
}

// OFFSET: 0x0042306E
// FUNCTION: fn_01188
template <>
void _Tree_comp_alloc<BattleFieldMapTraits>::_Freenode0(BattleMapNode* _Pnode) {
  BattleMapNode::_Freenode0(_Getal(), _Pnode);
}

// OFFSET: 0x00422E9B
// FUNCTION: fn_01181
template <>
QueueUserNode* _Tree_comp_alloc<EntryQueueUserTraits>::_Buyheadnode() {
  _Alnode& _Al = _Getal();
  QueueUserNode* _Pnode = _Al.allocate(1);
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

// OFFSET: 0x00422EE8
// FUNCTION: fn_01182
template <>
BattleMapNode* _Tree_comp_alloc<BattleFieldMapTraits>::_Buyheadnode() {
  _Alnode& _Al = _Getal();
  BattleMapNode* _Pnode = _Al.allocate(1);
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

// OFFSET: 0x00422F35
// FUNCTION: fn_01183
template <>
QueueUserNode* _Tree_comp_alloc<EntryQueueUserTraits>::_Buynode0() {
  _Alnode& _Al = _Getal();
  QueueUserNode* _Pnode = _Al.allocate(1);
  QueueUserTreeVal& _My_data = _Get_data();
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

// OFFSET: 0x00422F88
// FUNCTION: fn_01184
template <>
BattleMapNode* _Tree_comp_alloc<BattleFieldMapTraits>::_Buynode0() {
  _Alnode& _Al = _Getal();
  BattleMapNode* _Pnode = _Al.allocate(1);
  BattleMapTreeVal& _My_data = _Get_data();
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

// OFFSET: 0x00422FDB
// FUNCTION: fn_01185
template <>
void _Tree<EntryQueueUserTraits>::_Erase(QueueUserNode* _Rootnode) {
  for (QueueUserNode* _Pnode = _Rootnode; !_Pnode->_Isnil; _Rootnode = _Pnode) {
    _Erase(_Pnode->_Right);
    _Pnode = _Pnode->_Left;
    _Alnode& _Al = this->_Getal();
    _Alnode_traits::destroy(_Al, addressof(_Rootnode->_Myval));
    QueueUserNode::_Freenode0(_Al, _Rootnode);
  }
}

// OFFSET: 0x0042301B
// FUNCTION: fn_01186
template <>
void _Tree<BattleFieldMapTraits>::_Erase(BattleMapNode* _Rootnode) {
  for (BattleMapNode* _Pnode = _Rootnode; !_Pnode->_Isnil; _Rootnode = _Pnode) {
    _Erase(_Pnode->_Right);
    _Pnode = _Pnode->_Left;
    _Alnode& _Al = this->_Getal();
    _Alnode_traits::destroy(_Al, addressof(_Rootnode->_Myval));
    BattleMapNode::_Freenode0(_Al, _Rootnode);
  }
}

// OFFSET: 0x00423081
// FUNCTION: fn_01189
template <>
void _Tree<EntryQueueUserTraits>::clear() noexcept {
  QueueUserTreeVal& _My_data = this->_Get_data();
  QueueUserNode* _Head = _My_data._Myhead;
  _Erase(_My_data._Root());
  _My_data._Root() = _Head;
  _My_data._Lmost() = _Head;
  _My_data._Rmost() = _Head;
  _My_data._Mysize = 0;
}

// OFFSET: 0x004230D2
// FUNCTION: fn_01190
template <>
void _Tree<BattleFieldMapTraits>::clear() noexcept {
  BattleMapTreeVal& _My_data = this->_Get_data();
  BattleMapNode* _Head = _My_data._Myhead;
  _Erase(_My_data._Root());
  _My_data._Root() = _Head;
  _My_data._Lmost() = _Head;
  _My_data._Rmost() = _Head;
  _My_data._Mysize = 0;
}

// OFFSET: 0x00423186
// FUNCTION: fn_01193
template <>
_Tree<EntryQueueUserTraits>::iterator _Tree<EntryQueueUserTraits>::erase(const_iterator _Where) {
  auto& _My_data = this->_Get_data();
  const_iterator _Successor = _Where;
  ++_Successor;
  QueueUserNode* _Erasednode = _My_data._Extract(_Where);
  _Alnode& _Al = this->_Getal();
  _Alnode_traits::destroy(_Al, addressof(_Erasednode->_Myval));
  QueueUserNode::_Freenode0(_Al, _Erasednode);
  return iterator(_Successor._Ptr, addressof(_My_data));
}

// OFFSET: 0x00423213
// FUNCTION: fn_01195
template <>
_Tree<BattleFieldMapTraits>::iterator _Tree<BattleFieldMapTraits>::erase(const_iterator _Where) {
  auto& _My_data = this->_Get_data();
  const_iterator _Successor = _Where;
  ++_Successor;
  BattleMapNode* _Erasednode = _My_data._Extract(_Where);
  _Alnode& _Al = this->_Getal();
  _Alnode_traits::destroy(_Al, addressof(_Erasednode->_Myval));
  BattleMapNode::_Freenode0(_Al, _Erasednode);
  return iterator(_Successor._Ptr, addressof(_My_data));
}

// OFFSET: 0x00423139
// FUNCTION: fn_01192
template <>
_Tree<EntryQueueUserTraits>::iterator _Tree<EntryQueueUserTraits>::erase(const_iterator _First, const_iterator _Last) {
  if (_First == begin() && _Last == end()) {
    clear();
    return begin();
  }
  while (_First != _Last) {
    erase(_First++);
  }
  return iterator(_First._Ptr, addressof(this->_Get_data()));
}

// OFFSET: 0x004231C6
// FUNCTION: fn_01194
template <>
_Tree<BattleFieldMapTraits>::iterator _Tree<BattleFieldMapTraits>::erase(const_iterator _First, const_iterator _Last) {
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
