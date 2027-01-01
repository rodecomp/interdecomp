#pragma once

#include "RagnarokServer/InterServer/ZServer.h"
#include <timeapi.h>
#include <cstddef>
#include <cstring>
#include <new>
#include <utility>
#include <vector>
#include "RagnarokServer/InterServer/IGuildMgr.h"
#include "RagnarokServer/InterServer/Ranking/CRankingMgr.h"
#include "RagnarokServer/InterServer/Statistics/MapStatisticLogMgr.h"
#include "RagnarokServer/InterServer/Statistics/ZSvrStatisticLogMgr.h"
#include "RagnarokServer/shared/CMapInfoMgr.h"
#include "RagnarokServer/shared/CServerInfoMgr.h"
#include "RagnarokServer/shared/NCriticalErrorLog.h"

namespace std {
typedef pair<const string, int> ZServerMapPair;
typedef _Tree_node<ZServerMapPair, void*> ZServerMapNode;
typedef _Tmap_traits<string, int, less<string>, allocator<ZServerMapPair>, false> ZServerMapTraits;
typedef _Tree_val<_Tree_simple_types<ZServerMapPair> > ZServerMapTreeVal;

// OFFSET: 0x0040CFE0
// FUNCTION: fn_00553
template <>
template <>
inline pair<string, int>::pair(string&& _Val1, int&& _Val2) noexcept : first(_STD forward<string>(_Val1)), second(_STD forward<int>(_Val2)) {
}

// OFFSET: 0x0040D31F
// FUNCTION: fn_00559
template <>
inline pair<string, int> make_pair(string&& _Val1, int&& _Val2) {
  return (pair<string, int>(_STD forward<string>(_Val1), _STD forward<int>(_Val2)));
}

// OFFSET: 0x0040D4D2
// FUNCTION: fn_00566
template <>
_Tree_comp_alloc<ZServerMapTraits>::~_Tree_comp_alloc() noexcept {
  _Freeheadnode(_Get_data()._Myhead);
}

// OFFSET: 0x0040D479
// FUNCTION: fn_00565
template <>
_Tree<ZServerMapTraits>::~_Tree() noexcept {
  _Tidy();
}

// OFFSET: 0x0040D37C
// FUNCTION: fn_00561
template <>
map<string, int>::map() : _Mybase(key_compare()) {
}

// OFFSET: 0x0040DEC7
// FUNCTION: fn_00599
template <>
void _Tree<ZServerMapTraits>::_Destroy_if_node(ZServerMapNode* _Newnode) {
  _Alnode& _Al = this->_Getal();
  _Alnode_traits::destroy(_Al, addressof(_Newnode->_Myval));
  ZServerMapNode::_Freenode0(_Al, _Newnode);
}

// OFFSET: 0x0040D083
// FUNCTION: fn_00555
template <>
template <>
_Tree_iterator<ZServerMapTreeVal> _Tree<ZServerMapTraits>::_Insert_at(bool _Addleft, ZServerMapNode* _Wherenode,
                                                                      const ZServerMapPair& _Val,
                                                                      ZServerMapNode* _Node) {
  ZServerMapTreeVal& _My_data = this->_Get_data();
  if (max_size() - 1 <= _My_data._Mysize) {
    _Destroy_if_node(_Node);
    _Xlength_error("map/set<T> too long");
  }
  ZServerMapNode* _Newnode = _Buy_if_not_node(_Node, _Val);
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
  for (ZServerMapNode* _Pnode = _Newnode; _Pnode->_Parent->_Color == this->_Red;) {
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
  return (_Tree_iterator<ZServerMapTreeVal>(_Newnode, addressof(_My_data)));
}

// OFFSET: 0x0040D1A8
// FUNCTION: fn_00556
template <>
template <>
pair<_Tree_iterator<ZServerMapTreeVal>, bool> _Tree<ZServerMapTraits>::_Insert_nohint(bool _Leftish,
                                                                                      const ZServerMapPair& _Val,
                                                                                      ZServerMapNode* _Newnode) {
  ZServerMapTreeVal& _My_data = this->_Get_data();
  _TRY_BEGIN
  ZServerMapNode* _Wherenode = _My_data._Myhead;
  ZServerMapNode* _Trynode = _Wherenode->_Parent;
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
  _Tree_iterator<ZServerMapTreeVal> _Where = _Tree_iterator<ZServerMapTreeVal>(_Wherenode, addressof(_My_data));
  if (!_Addleft) {
  } else if (_Where == begin()) {
    return (pair<_Tree_iterator<ZServerMapTreeVal>, bool>(_Insert_at(true, _Wherenode, _Val, _Newnode), true));
  } else {
    --_Where;
  }
  if (_DEBUG_LT_PRED(this->_Getcomp(), this->_Key(_Where._Ptr), this->_Kfn(_Val))) {
    return (pair<_Tree_iterator<ZServerMapTreeVal>, bool>(_Insert_at(_Addleft, _Wherenode, _Val, _Newnode), true));
  } else {
    _Destroy_if_node(_Newnode);
    return (pair<_Tree_iterator<ZServerMapTreeVal>, bool>(_Where, false));
  }
  _CATCH_ALL
  _Destroy_if_node(_Newnode);
  _RERAISE;
  _CATCH_END
}

// OFFSET: 0x0040DFA3
// FUNCTION: fn_00603
template <>
void allocator<ZServerMapNode>::deallocate(ZServerMapNode* _Ptr, size_t _Count) {
  _Deallocate<8, 0>(_Ptr, _Count * sizeof(ZServerMapNode));
}

// OFFSET: 0x0040DE27
// FUNCTION: fn_00597
template <>
ZServerMapNode* _Tree_comp_alloc<ZServerMapTraits>::_Buyheadnode() {
  _Alnode& _Al = _Getal();
  ZServerMapNode* _Pnode = _Al.allocate(1);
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

// OFFSET: 0x0040DE74
// FUNCTION: fn_00598
template <>
ZServerMapNode* _Tree_comp_alloc<ZServerMapTraits>::_Buynode0() {
  _Alnode& _Al = _Getal();
  ZServerMapNode* _Pnode = _Al.allocate(1);
  ZServerMapTreeVal& _My_data = _Get_data();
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

// OFFSET: 0x0040DEF4
// FUNCTION: fn_00600
template <>
void _Tree<ZServerMapTraits>::_Erase(ZServerMapNode* _Rootnode) {
  for (ZServerMapNode* _Pnode = _Rootnode; !_Pnode->_Isnil; _Rootnode = _Pnode) {
    _Erase(_Pnode->_Right);
    _Pnode = _Pnode->_Left;
    _Alnode& _Al = this->_Getal();
    _Alnode_traits::destroy(_Al, addressof(_Rootnode->_Myval));
    _Al.deallocate(_Rootnode, 1);
  }
}

// OFFSET: 0x0040DF3F
// FUNCTION: fn_00601
template <>
void _Tree_comp_alloc<ZServerMapTraits>::_Freenode0(ZServerMapNode* _Pnode) {
  ZServerMapNode::_Freenode0(_Getal(), _Pnode);
}

// OFFSET: 0x0040D033
// FUNCTION: fn_00554
template <>
template <>
inline ZServerMapNode* _Tree_comp_alloc<ZServerMapTraits>::_Buynode(pair<string, int>&& _Val) {
  ZServerMapNode* _Pnode = _Buynode0();
  _Pnode->_Color = _Red;
  _Pnode->_Isnil = false;
  _TRY_BEGIN
  _Alnode_traits::construct(_Getal(), addressof(_Pnode->_Myval), _STD forward<pair<string, int> >(_Val));
  _CATCH_ALL
  _Freenode0(_Pnode);
  _RERAISE;
  _CATCH_END
  return _Pnode;
}

// OFFSET: 0x0040D2F8
// FUNCTION: fn_00558
template <>
template <>
inline pair<_Tree_iterator<ZServerMapTreeVal>, bool> _Tree<ZServerMapTraits>::emplace(pair<string, int>&& _Val) {
  ZServerMapNode* _Newnode = this->_Buynode(_STD forward<pair<string, int> >(_Val));
  return (_Insert_nohint(false, _Newnode->_Myval, _Newnode));
}

// OFFSET: 0x0040DF52
// FUNCTION: fn_00602
template <>
void _Tree<ZServerMapTraits>::clear() noexcept {
  ZServerMapTreeVal& _My_data = this->_Get_data();
  ZServerMapNode* _Head = _My_data._Myhead;
  _Erase(_My_data._Root());
  _My_data._Root() = _Head;
  _My_data._Lmost() = _Head;
  _My_data._Rmost() = _Head;
  _My_data._Mysize = 0;
}

// OFFSET: 0x0040E006
// FUNCTION: fn_00605
template <>
_Tree<ZServerMapTraits>::iterator _Tree<ZServerMapTraits>::erase(const_iterator _Where) {
  auto& _My_data = this->_Get_data();
  const_iterator _Successor = _Where;
  ++_Successor;
  ZServerMapNode* _Erasednode = _My_data._Extract(_Where);
  _Alnode& _Al = this->_Getal();
  _Alnode_traits::destroy(_Al, addressof(_Erasednode->_Myval));
  _Al.deallocate(_Erasednode, 1);
  return iterator(_Successor._Ptr, addressof(_My_data));
}

// OFFSET: 0x0040DFB9
// FUNCTION: fn_00604
template <>
_Tree<ZServerMapTraits>::iterator _Tree<ZServerMapTraits>::erase(const_iterator _First, const_iterator _Last) {
  if (_First == begin() && _Last == end()) {
    clear();
    return begin();
  }
  while (_First != _Last) {
    erase(_First++);
  }
  return iterator(_First._Ptr, addressof(this->_Get_data()));
}

typedef pair<const int, CZServer*> ZServerPtrPair;
typedef _Tree_node<ZServerPtrPair, void*> ZServerPtrNode;
typedef _Tmap_traits<int, CZServer*, less<int>, allocator<ZServerPtrPair>, false> ZServerPtrTraits;
typedef _Tree_val<_Tree_simple_types<ZServerPtrPair> > ZServerPtrTreeVal;

// OFFSET: 0x0040E234
// FUNCTION: fn_00608
template <>
template <>
inline ZServerPtrNode* _Tree<ZServerPtrTraits>::_Lbound(const int& _Keyval) const {
  ZServerPtrNode* _Wherenode = this->_Get_data()._Myhead;
  ZServerPtrNode* _Pnode = _Wherenode->_Parent;
  while (!_Pnode->_Isnil) {
    if (_Compare(this->_Key(_Pnode), _Keyval)) {
      _Pnode = _Pnode->_Right;
    } else {
      _Wherenode = _Pnode;
      _Pnode = _Pnode->_Left;
    }
  }
  return _Wherenode;
}

// OFFSET: 0x0040E161
// FUNCTION: fn_00607
template <>
template <>
inline pair<_Tree_iterator<ZServerPtrTreeVal>, bool> _Tree<ZServerPtrTraits>::_Insert_nohint(bool _Leftish, ZServerPtrPair& _Val,
                                                                                             ZServerPtrNode* _Newnode) {
  auto& _My_data = this->_Get_data();
  _TRY_BEGIN
  ZServerPtrNode* _Wherenode = _My_data._Myhead;
  ZServerPtrNode* _Trynode = _Wherenode->_Parent;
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
    return (pair<iterator, bool>(_Insert_at(true, _Wherenode, _Val, _Newnode), true));
  } else {
    --_Where;
  }
  if (_DEBUG_LT_PRED(this->_Getcomp(), this->_Key(_Where._Ptr), this->_Kfn(_Val))) {
    return (pair<iterator, bool>(_Insert_at(_Addleft, _Wherenode, _Val, _Newnode), true));
  } else {
    _Destroy_if_node(_Newnode);
    return (pair<iterator, bool>(_Where, false));
  }
  _CATCH_ALL
  _Destroy_if_node(_Newnode);
  _RERAISE;
  _CATCH_END
}

// OFFSET: 0x0040E052
// FUNCTION: fn_00606
template <>
template <>
inline _Tree_iterator<ZServerPtrTreeVal> _Tree<ZServerPtrTraits>::_Insert_hint(_Tree_const_iterator<ZServerPtrTreeVal> _Where, ZServerPtrPair& _Val,
                                                                               ZServerPtrNode* _Newnode) {
  const_iterator _Next;
  bool _Leftish = false;
  auto& _My_data = this->_Get_data();
  _TRY_BEGIN
  if (size() == 0) {
    return (_Insert_at(true, _My_data._Myhead, _Val, _Newnode));
  } else if (_Where == begin()) {
    if (_DEBUG_LT_PRED(this->_Getcomp(), this->_Kfn(_Val), this->_Key(_Where._Ptr))) {
      return (_Insert_at(true, _Where._Ptr, _Val, _Newnode));
    }
  } else if (_Where == end()) {
    if (_DEBUG_LT_PRED(this->_Getcomp(), this->_Key(_My_data._Rmost()), this->_Kfn(_Val))) {
      return (_Insert_at(false, _My_data._Rmost(), _Val, _Newnode));
    }
  } else if (_DEBUG_LT_PRED(this->_Getcomp(), this->_Kfn(_Val), this->_Key(_Where._Ptr)) &&
             _DEBUG_LT_PRED(this->_Getcomp(), this->_Key((--(_Next = _Where))._Ptr), this->_Kfn(_Val))) {
    if (_Next._Ptr->_Right->_Isnil) {
      return (_Insert_at(false, _Next._Ptr, _Val, _Newnode));
    } else {
      return (_Insert_at(true, _Where._Ptr, _Val, _Newnode));
    }
  } else if (_DEBUG_LT_PRED(this->_Getcomp(), this->_Key(_Where._Ptr), this->_Kfn(_Val)) &&
             (++(_Next = _Where) == end() || _DEBUG_LT_PRED(this->_Getcomp(), this->_Kfn(_Val), this->_Key(_Next._Ptr)))) {
    if (_Where._Ptr->_Right->_Isnil) {
      return (_Insert_at(false, _Where._Ptr, _Val, _Newnode));
    } else {
      return (_Insert_at(true, _Next._Ptr, _Val, _Newnode));
    }
  }
  _CATCH_ALL
  _Destroy_if_node(_Newnode);
  _RERAISE;
  _CATCH_END
  return (_Insert_nohint(_Leftish, _Val, _Newnode).first);
}

// OFFSET: 0x0040E261
// FUNCTION: fn_00609
template <>
template <>
pair<_Tree_iterator<ZServerPtrTreeVal>, bool> map<int, CZServer*>::_Try_emplace(const int& _Keyval) {
  _Tree_iterator<ZServerPtrTreeVal> _Where = _Mybase::lower_bound(_Keyval);
  if (_Where == _Mybase::end() || _DEBUG_LT_PRED(_Mybase::_Getcomp(), _Keyval, _Mybase::_Key(_Where._Ptr))) {
    return (pair<_Tree_iterator<ZServerPtrTreeVal>, bool>(
        _Mybase::emplace_hint(_Where, piecewise_construct, _STD forward_as_tuple(_Keyval), _STD forward_as_tuple()), true));
  } else {
    return (pair<_Tree_iterator<ZServerPtrTreeVal>, bool>(_Where, false));
  }
}

struct _Mutex_count_pair {
  /* 0000 */ int _Count;

  _Mutex_count_pair() : _Count(0) {
  }
};
typedef pair<void* const, _Mutex_count_pair> ZServerMutexPair;
typedef _Tree_node<ZServerMutexPair, void*> ZServerMutexNode;
typedef _Tmap_traits<void*, _Mutex_count_pair, less<void*>, allocator<ZServerMutexPair>, false> ZServerMutexTraits;
typedef _Tree_val<_Tree_simple_types<ZServerMutexPair> > ZServerMutexTreeVal;

}

