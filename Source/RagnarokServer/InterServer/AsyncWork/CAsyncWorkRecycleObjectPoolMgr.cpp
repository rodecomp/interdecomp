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

// OFFSET: 0x0042A9C7
// FUNCTION: fn_01420
CAsyncWorkRecycleObjectPoolMgr::CAsyncWorkRecycleObjectPoolMgr() {
  m_bOK = false;
  if (!this->Create())
    return;
  m_bOK = true;
}

// OFFSET: 0x0042AE04
// FUNCTION: fn_01428
CAsyncWorkRecycleObjectPoolMgr::~CAsyncWorkRecycleObjectPoolMgr() {
  this->Destroy();
}

// OFFSET: 0x0042B3CC
// FUNCTION: fn_01445
bool CAsyncWorkRecycleObjectPoolMgr::Create() {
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
void CAsyncWorkRecycleObjectPoolMgr::Destroy() {
  for (stdext::hash_map<std::string, NRecycleObjectPoolInter*>::iterator iter = m_PoolMap.begin(); iter != m_PoolMap.end(); ++iter)
    delete iter->second;
}
