#pragma once

#include <winsock2.h>
#include <windows.h>
#include <cstring>
#include "RagnarokServer/InterServer/CClanMgr.h"
#include "RagnarokServer/InterServer/FriendDB.h"
#include "RagnarokServer/InterServer/IGuildMgr.h"
#include "RagnarokServer/InterServer/InterServer.h"
#include "RagnarokServer/InterServer/PartyMgr.h"
#include "RagnarokServer/InterServer/UserMgr.h"
#include "RagnarokServer/InterServer/ZSvr/CZsvrMgr.h"
#include "RagnarokServer/shared/NCriticalErrorLog.h"

namespace std {
typedef pair<const string, CUserData*> UserNamePair;
typedef _Tree_node<UserNamePair, void*> UserNameNode;
typedef _Tmap_traits<string, CUserData*, less<string>, allocator<UserNamePair>, 0> UserNameTraits;

template <>
template <>
UserNameNode* _Tree<UserNameTraits>::_Lbound(const string& _Keyval) const;

// OFFSET: 0x00408BF5
// FUNCTION: fn_00409
template <>
template <>
UserNameNode* _Tree<UserNameTraits>::_Lbound(const string& _Keyval) const {
  UserNameNode* _Wherenode = this->_Get_data()._Myhead;
  UserNameNode* _Pnode = _Wherenode->_Parent;
  while (!_Pnode->_Isnil) {
    if (_Compare(this->_Key(_Pnode), _Keyval)) {
      _Pnode = _Pnode->_Right;
    } else {
      _Wherenode = _Pnode;
      _Pnode = _Pnode->_Left;
    }
  }
  return (_Wherenode);
}

typedef _Tmap_traits<unsigned long, CUserData*, less<unsigned long>, allocator<pair<const unsigned long, CUserData*> >, 0> UserAIDTraits;

// OFFSET: 0x004295A1
// FUNCTION: fn_01360
template <>
_Tree<UserAIDTraits>::iterator _Tree<UserAIDTraits>::find(const unsigned long& _Keyval) {
  iterator _Where = lower_bound(_Keyval);
  return (_Where == end() || _DEBUG_LT_PRED(this->_Getcomp(), _Keyval, this->_Key(_Where._Ptr)) ? end() : _Where);
}

// OFFSET: 0x004051F4
// FUNCTION: fn_00246
template <>
void deque<CUserData*>::push_back(CUserData* const& _Val) {
  this->_Orphan_all();
  _PUSH_BACK_BEGIN;
  _Alty_traits::construct(this->_Getal(), _Unfancy(this->_Map()[_Block] + _Newoff % _DEQUESIZ), _Val);
  _PUSH_BACK_END;
}
}
