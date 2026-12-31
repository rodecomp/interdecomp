#include "RagnarokServer/InterServer/AsyncWork/CAsyncWorkRecycleObjectPoolMgr.h"

#include "RagnarokServer/InterServer/AsyncWork/CAsyncWorkSample.h"
#include "RagnarokServer/InterServer/PartyAsyncWork/CAsyncWorkDeleteGroup.h"
#include "RagnarokServer/InterServer/PartyAsyncWork/CAsyncWorkDeleteMember.h"
#include "RagnarokServer/InterServer/PartyAsyncWork/CAsyncWorkInsertMember.h"
#include "RagnarokServer/InterServer/PartyAsyncWork/CAsyncWorkUpdateGroupRole.h"
#include "RagnarokServer/InterServer/PartyAsyncWork/CAsyncWorkUpdateMemberRole.h"
#include "RagnarokServer/InterServer/PartyAsyncWork/CAsyncWorkUpdatePartyMemberInfo.h"
#include "RagnarokServer/shared/NRecycleObjectPool.h"

template class NRecycleObjectPool<CAsyncWorkUpdatePartyMemberInfo>;
template class NRecycleObjectPool<CAsyncWorkUpdateMemberRole>;
template class NRecycleObjectPool<CAsyncWorkUpdateGroupRole>;
template class NRecycleObjectPool<CAsyncWorkSample>;
template class NRecycleObjectPool<CAsyncWorkInsertMember>;
template class NRecycleObjectPool<CAsyncWorkDeleteMember>;
template class NRecycleObjectPool<CAsyncWorkDeleteGroup>;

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

// OFFSET: 0x0042A9C7
// FUNCTION: fn_01420
CAsyncWorkRecycleObjectPoolMgr::CAsyncWorkRecycleObjectPoolMgr() {
  m_bOK = false;
  if (!this->fn_01445())
    return;
  m_bOK = true;
}

// OFFSET: 0x0042AE04
// FUNCTION: fn_01428
CAsyncWorkRecycleObjectPoolMgr::~CAsyncWorkRecycleObjectPoolMgr() {
  this->fn_01446();
}

// OFFSET: 0x0042B3CC
// FUNCTION: fn_01445
bool CAsyncWorkRecycleObjectPoolMgr::fn_01445() {
  if (!m_PoolMap.insert(std::make_pair(CAsyncWorkSample::m_cpWorkName, new (std::nothrow) NRecycleObjectPool<CAsyncWorkSample>(10))).second)
    return false;
  if (!m_PoolMap.insert(std::make_pair(CAsyncWorkInsertMember::m_cpWorkName, new (std::nothrow) NRecycleObjectPool<CAsyncWorkInsertMember>(10))).second)
    return false;
  if (!m_PoolMap.insert(std::make_pair(CAsyncWorkDeleteMember::m_cpWorkName, new (std::nothrow) NRecycleObjectPool<CAsyncWorkDeleteMember>(10))).second)
    return false;
  if (!m_PoolMap.insert(std::make_pair(CAsyncWorkDeleteGroup::m_cpWorkName, new (std::nothrow) NRecycleObjectPool<CAsyncWorkDeleteGroup>(10))).second)
    return false;
  if (!m_PoolMap.insert(std::make_pair(CAsyncWorkUpdateMemberRole::m_cpWorkName, new (std::nothrow) NRecycleObjectPool<CAsyncWorkUpdateMemberRole>(10))).second)
    return false;
  if (!m_PoolMap.insert(std::make_pair(CAsyncWorkUpdateGroupRole::m_cpWorkName, new (std::nothrow) NRecycleObjectPool<CAsyncWorkUpdateGroupRole>(10))).second)
    return false;
  if (!m_PoolMap
         .insert(std::make_pair(CAsyncWorkUpdatePartyMemberInfo::m_cpWorkName, new (std::nothrow) NRecycleObjectPool<CAsyncWorkUpdatePartyMemberInfo>(10)))
         .second)
    return false;
  return true;
}

// OFFSET: 0x0042B607
// FUNCTION: fn_01446
void CAsyncWorkRecycleObjectPoolMgr::fn_01446() {
  for (stdext::hash_map<std::string, NRecycleObjectPoolInter*>::iterator iter = m_PoolMap.begin(); iter != m_PoolMap.end(); ++iter)
    delete iter->second;
}
