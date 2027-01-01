#pragma once

#define _NO_CRT_STDIO_INLINE
#include <cstdio>
#include <cstring>
#include <new>
#include <map>
#include <string>
#include <windows.h>
#include <sql.h>
#include <sqlext.h>
#include <cstdarg>
#include "RagnarokServer/InterServer/PartyDB.h"
#include "RagnarokServer/shared/NODBCSessionHandler.h"

namespace std {
struct _Mutex_count_pair {
  /* 0000 */ int _Count;

  _Mutex_count_pair() : _Count(0) {
  }
};
typedef pair<void* const, _Mutex_count_pair> MutexPair;
typedef _Tree_node<MutexPair, void*> MutexNode;
typedef _Tmap_traits<void*, _Mutex_count_pair, less<void*>, allocator<MutexPair>, 0> MutexTraits;
typedef _Tree_val<_Tree_simple_types<MutexPair> > MutexTreeVal;

template <>
template <>
MutexNode* _Tree_comp_alloc<MutexTraits>::_Buynode(const piecewise_construct_t&, tuple<void* const&>&&, tuple<>&&);
template <>
template <>
_Tree_iterator<MutexTreeVal> _Tree<MutexTraits>::_Insert_at(bool _Addleft, MutexNode* _Wherenode, MutexPair& _Val,
                                                            MutexNode* _Newnode);
template <>
template <>
_Tree_iterator<MutexTreeVal> _Tree<MutexTraits>::_Insert_hint(_Tree_const_iterator<MutexTreeVal> _Where,
                                                              MutexPair& _Val, MutexNode* _Newnode);

// OFFSET: 0x0040A775
// FUNCTION: fn_00475
template <>
template <>
MutexNode* _Tree_comp_alloc<MutexTraits>::_Buynode(const piecewise_construct_t& _Piecewise,
                                                  tuple<void* const&>&& _KeyTuple, tuple<>&& _ValueTuple) {
  MutexNode* _Pnode = _Buynode0();
  _Pnode->_Color = _Red;
  _Pnode->_Isnil = false;
  _TRY_BEGIN
  _Alnode_traits::construct(_Getal(), addressof(_Pnode->_Myval), _STD forward<const piecewise_construct_t&>(_Piecewise),
                            _STD forward<tuple<void* const&> >(_KeyTuple), _STD forward<tuple<> >(_ValueTuple));
  _CATCH_ALL
  _Freenode0(_Pnode);
  _RERAISE;
  _CATCH_END
  return (_Pnode);
}

// OFFSET: 0x0040A7CA
// FUNCTION: fn_00476
template <>
template <>
_Tree_iterator<MutexTreeVal> _Tree<MutexTraits>::_Insert_at(bool _Addleft, MutexNode* _Wherenode, MutexPair& _Val,
                                                            MutexNode* _Newnode) {
  MutexTreeVal& _My_data = this->_Get_data();
  if (max_size() - 1 <= _My_data._Mysize) {
    _Destroy_if_node(_Newnode);
    _Xlength_error("map/set<T> too long");
  }
  _Newnode = _Buy_if_not_node(_Newnode, _STD forward<MutexPair&>(_Val));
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
  for (MutexNode* _Pnode = _Newnode; _Pnode->_Parent->_Color == this->_Red;) {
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
  return (_Tree_iterator<MutexTreeVal>(_Newnode, addressof(_My_data)));
}

// OFFSET: 0x0040A8EF
// FUNCTION: fn_00477
template <>
template <>
_Tree_iterator<MutexTreeVal> _Tree<MutexTraits>::_Insert_hint(_Tree_const_iterator<MutexTreeVal> _Where,
                                                              MutexPair& _Val, MutexNode* _Newnode) {
  _Tree_const_iterator<MutexTreeVal> _Next;
  bool _Leftish = false;
  MutexTreeVal& _My_data = this->_Get_data();
  _TRY_BEGIN
  if (size() == 0) {
    return (_Insert_at(true, _My_data._Myhead, _STD forward<MutexPair&>(_Val), _Newnode));
  } else if (_Where == begin()) {
    if (_DEBUG_LT_PRED(this->_Getcomp(), this->_Kfn(_Val), this->_Key(_Where._Ptr))) {
      return (_Insert_at(true, _Where._Ptr, _STD forward<MutexPair&>(_Val), _Newnode));
    }
  } else if (_Where == end()) {
    if (_DEBUG_LT_PRED(this->_Getcomp(), this->_Key(_My_data._Rmost()), this->_Kfn(_Val))) {
      return (_Insert_at(false, _My_data._Rmost(), _STD forward<MutexPair&>(_Val), _Newnode));
    }
  } else if (_DEBUG_LT_PRED(this->_Getcomp(), this->_Kfn(_Val), this->_Key(_Where._Ptr)) &&
             _DEBUG_LT_PRED(this->_Getcomp(), this->_Key((--(_Next = _Where))._Ptr), this->_Kfn(_Val))) {
    if (_Next._Ptr->_Right->_Isnil) {
      return (_Insert_at(false, _Next._Ptr, _STD forward<MutexPair&>(_Val), _Newnode));
    } else {
      return (_Insert_at(true, _Where._Ptr, _STD forward<MutexPair&>(_Val), _Newnode));
    }
  } else if (_DEBUG_LT_PRED(this->_Getcomp(), this->_Key(_Where._Ptr), this->_Kfn(_Val)) &&
             (++(_Next = _Where) == end() || _DEBUG_LT_PRED(this->_Getcomp(), this->_Kfn(_Val), this->_Key(_Next._Ptr)))) {
    if (_Where._Ptr->_Right->_Isnil) {
      return (_Insert_at(false, _Where._Ptr, _STD forward<MutexPair&>(_Val), _Newnode));
    } else {
      return (_Insert_at(true, _Next._Ptr, _STD forward<MutexPair&>(_Val), _Newnode));
    }
  }
  _CATCH_ALL
  _Destroy_if_node(_Newnode);
  _RERAISE;
  _CATCH_END
  return (_Insert_nohint(_Leftish, _STD forward<MutexPair&>(_Val), _Newnode).first);
}

// OFFSET: 0x0040AAD2
// FUNCTION: fn_00479
template <>
template <>
pair<_Tree_iterator<MutexTreeVal>, bool> map<void*, _Mutex_count_pair>::_Try_emplace(void* const& _Keyval) {
  _Tree_iterator<MutexTreeVal> _Where = _Mybase::lower_bound(_Keyval);
  if (_Where == _Mybase::end() || _DEBUG_LT_PRED(_Mybase::_Getcomp(), _Keyval, _Mybase::_Key(_Where._Ptr)))
    return (pair<_Tree_iterator<MutexTreeVal>, bool>(
        _Mybase::emplace_hint(_Where, piecewise_construct, _STD forward_as_tuple(_Keyval), _STD forward_as_tuple()),
        true));
  else
    return (pair<_Tree_iterator<MutexTreeVal>, bool>(_Where, false));
}

}

