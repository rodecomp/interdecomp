#pragma once

#include "RagnarokServer/InterServer/AsyncWork/CAsyncWorkRecycleObjectPoolMgr.h"
#include "RagnarokServer/InterServer/AsyncWork/CAsyncWorkSample.h"
#include "RagnarokServer/InterServer/PartyAsyncWork/CAsyncWorkDeleteGroup.h"
#include "RagnarokServer/InterServer/PartyAsyncWork/CAsyncWorkDeleteMember.h"
#include "RagnarokServer/InterServer/PartyAsyncWork/CAsyncWorkInsertMember.h"
#include "RagnarokServer/InterServer/PartyAsyncWork/CAsyncWorkUpdateGroupRole.h"
#include "RagnarokServer/InterServer/PartyAsyncWork/CAsyncWorkUpdateMemberRole.h"
#include "RagnarokServer/InterServer/PartyAsyncWork/CAsyncWorkUpdatePartyMemberInfo.h"
#include "RagnarokServer/shared/NRecycleObjectPool.h"

namespace std {
typedef pair<const string, NRecycleObjectPoolInter*> PoolMapPair;
typedef pair<const char*, NRecycleObjectPool<CAsyncWorkSample>*> SamplePoolPair;
typedef _List_node<PoolMapPair, void*> PoolMapNode;
typedef _List_buy<PoolMapPair, allocator<PoolMapPair> > PoolMapListBuy;
typedef list<PoolMapPair> PoolMapList;
typedef _Hash<stdext::_Hmap_traits<string, NRecycleObjectPoolInter*, stdext::hash_compare<string, less<string> >, allocator<PoolMapPair>, 0> > PoolMapHash;

// OFFSET: 0x0042A616
// FUNCTION: fn_01409
template <>
template <>
PoolMapPair::pair(SamplePoolPair&& _Right)
    : first(_STD forward<const char*>(_Right.first)), second(_STD forward<NRecycleObjectPool<CAsyncWorkSample>*>(_Right.second)) {
}

// OFFSET: 0x0042A649
// FUNCTION: fn_01410
template <>
template <>
PoolMapNode* PoolMapListBuy::_Buynode(PoolMapNode* _Next, PoolMapNode* _Prev, SamplePoolPair&& _Val) {
  PoolMapNode* _Pnode = this->_Buynode0(_Next, _Prev);
  _Alnode& _Al = this->_Getal();
  _TRY_BEGIN
  _Alnode_traits::construct(_Al, _STD addressof(_Pnode->_Myval), _STD forward<SamplePoolPair>(_Val));
  _CATCH_ALL
  _Al.deallocate(_Pnode, 1);
  _RERAISE;
  _CATCH_END
  return (_Pnode);
}

// OFFSET: 0x0042A69C
// FUNCTION: fn_01411
template <>
template <>
void PoolMapList::_Insert(_Unchecked_const_iterator _Where, SamplePoolPair&& _Val) {
  PoolMapNode* const _Rightnode = _Where._Ptr;
  PoolMapNode* const _Leftnode = _Rightnode->_Prev;
  PoolMapNode* const _Newnode = this->_Buynode(_Rightnode, _Leftnode, _STD forward<SamplePoolPair>(_Val));
  _Incsize(1);
  _Rightnode->_Prev = _Newnode;
  _Leftnode->_Next = _Newnode;
}

// OFFSET: 0x0042A6D0
// FUNCTION: fn_01412
template <>
template <>
pair<PoolMapHash::iterator, bool> PoolMapHash::emplace(SamplePoolPair&& _Val) {
  _List.emplace_front(_STD forward<SamplePoolPair>(_Val));
  return (_Insert(_List.front(), _Unchecked_begin()));
}

}
