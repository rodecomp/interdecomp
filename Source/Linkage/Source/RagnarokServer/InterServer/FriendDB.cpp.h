#pragma once

#include <windows.h>
#include <sql.h>
#include <sqlext.h>
#include <cstring>
#include <set>
#include <string>
#include "RagnarokServer/InterServer/FriendDB.h"
#include "RagnarokServer/InterServer/PartyDB.h"
#include "RagnarokServer/shared/NCriticalErrorLog.h"
#include "RagnarokServer/shared/NODBCSessionHandler.h"

namespace std {
typedef _Tset_traits<int, less<int>, allocator<int>, false> FriendGIDTraits;

template <>
template <>
_Tree<FriendGIDTraits>::_Pairib _Tree<FriendGIDTraits>::_Insert_nohint<int, _Not_a_node_tag>(bool _Leftish, int&& _Val, _Not_a_node_tag _Newnode);

// OFFSET: 0x004248F3
// FUNCTION: fn_01254
template <>
template <>
_Tree<FriendGIDTraits>::iterator _Tree<FriendGIDTraits>::_Insert_hint<int, _Not_a_node_tag>(const_iterator _Where, int&& _Val, _Not_a_node_tag _Newnode) {
  const_iterator _Next;
  bool _Leftish = false;
  auto& _My_data = this->_Get_data();
  _TRY_BEGIN
  if (size() == 0) {
    return (_Insert_at(true, _My_data._Myhead, _STD move(_Val), _Newnode));
  } else {
    if (_Where == begin()) {
      if (_DEBUG_LT_PRED(this->_Getcomp(), this->_Kfn(_Val), this->_Key(_Where._Ptr))) {
        return (_Insert_at(true, _Where._Ptr, _STD move(_Val), _Newnode));
      }
    } else if (_Where == end()) {
      if (_DEBUG_LT_PRED(this->_Getcomp(), this->_Key(_My_data._Rmost()), this->_Kfn(_Val))) {
        return (_Insert_at(false, _My_data._Rmost(), _STD move(_Val), _Newnode));
      }
    } else if (_DEBUG_LT_PRED(this->_Getcomp(), this->_Kfn(_Val), this->_Key(_Where._Ptr)) &&
               _DEBUG_LT_PRED(this->_Getcomp(), this->_Key((--(_Next = _Where))._Ptr), this->_Kfn(_Val))) {
      if (_Next._Ptr->_Right->_Isnil) {
        return (_Insert_at(false, _Next._Ptr, _STD move(_Val), _Newnode));
      } else {
        return (_Insert_at(true, _Where._Ptr, _STD move(_Val), _Newnode));
      }
    } else if (_DEBUG_LT_PRED(this->_Getcomp(), this->_Key(_Where._Ptr), this->_Kfn(_Val)) &&
               (++(_Next = _Where) == end() || _DEBUG_LT_PRED(this->_Getcomp(), this->_Kfn(_Val), this->_Key(_Next._Ptr)))) {
      if (_Where._Ptr->_Right->_Isnil) {
        return (_Insert_at(false, _Where._Ptr, _STD move(_Val), _Newnode));
      } else {
        return (_Insert_at(true, _Next._Ptr, _STD move(_Val), _Newnode));
      }
    }
  }
  _CATCH_ALL
  _Destroy_if_node(_Newnode);
  _RERAISE;
  _CATCH_END
  return (_Insert_nohint(_Leftish, _STD move(_Val), _Newnode).first);
}

// OFFSET: 0x004249F4
// FUNCTION: fn_01255
template <>
template <>
_Tree<FriendGIDTraits>::_Pairib _Tree<FriendGIDTraits>::_Insert_nohint<int, _Not_a_node_tag>(bool _Leftish, int&& _Val, _Not_a_node_tag _Newnode) {
  auto& _My_data = this->_Get_data();
  _TRY_BEGIN
  _Nodeptr _Wherenode = _My_data._Myhead;
  _Nodeptr _Trynode = _Wherenode->_Parent;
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
  {
    iterator _Where = iterator(_Wherenode, _STD addressof(_My_data));
    if (!_Addleft) {
    } else if (_Where == begin()) {
      return (_Pairib(_Insert_at(true, _Wherenode, _STD move(_Val), _Newnode), true));
    } else {
      --_Where;
    }
    if (_DEBUG_LT_PRED(this->_Getcomp(), this->_Key(_Where._Ptr), this->_Kfn(_Val))) {
      return (_Pairib(_Insert_at(_Addleft, _Wherenode, _STD move(_Val), _Newnode), true));
    } else {
      _Destroy_if_node(_Newnode);
      return (_Pairib(_Where, false));
    }
  }
  _CATCH_ALL
  _Destroy_if_node(_Newnode);
  _RERAISE;
  _CATCH_END
}
}
