#include "RagnarokServer/InterServer/AsyncWork/CAsyncWorkRecycleObjectPoolMgr.h"

#include "RagnarokServer/InterServer/AsyncWork/CAsyncWorkSample.h"
#include "RagnarokServer/InterServer/PartyAsyncWork/CAsyncWorkDeleteGroup.h"
#include "RagnarokServer/InterServer/PartyAsyncWork/CAsyncWorkUpdateGroupRole.h"
#include "RagnarokServer/InterServer/PartyAsyncWork/CAsyncWorkUpdateMemberRole.h"
#include "RagnarokServer/InterServer/PartyAsyncWork/CAsyncWorkUpdatePartyMemberInfo.h"
#include "RagnarokServer/shared/NRecycleObjectPool.h"

template class NRecycleObjectPool<CAsyncWorkUpdatePartyMemberInfo>;
template class NRecycleObjectPool<CAsyncWorkUpdateMemberRole>;
template class NRecycleObjectPool<CAsyncWorkUpdateGroupRole>;
template class NRecycleObjectPool<CAsyncWorkSample>;
template class NRecycleObjectPool<CAsyncWorkDeleteGroup>;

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

// OFFSET: 0x0042B607
// FUNCTION: fn_01446
void CAsyncWorkRecycleObjectPoolMgr::fn_01446() {
  for (stdext::hash_map<std::string, NRecycleObjectPoolInter*>::iterator iter = m_PoolMap.begin(); iter != m_PoolMap.end(); ++iter)
    delete iter->second;
}
