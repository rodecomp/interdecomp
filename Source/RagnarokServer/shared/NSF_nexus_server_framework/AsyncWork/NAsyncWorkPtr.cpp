#include "RagnarokServer/shared/NSF_nexus_server_framework/AsyncWork/NAsyncWorkPtr.h"

#include "RagnarokServer/shared/NRecycleObjectPoolMgr.h"
#include "RagnarokServer/shared/NSF_nexus_server_framework/AsyncWork/NAsyncWork.h"

// OFFSET: 0x0043E8AE
// FUNCTION: fn_02243
NAsyncWorkPtr::NAsyncWorkPtr(const NAsyncWorkPtr& in_Work) : m_cpPool(in_Work.m_cpPool), m_cpWork(in_Work.m_cpWork) {
  in_Work.m_cpPool = NULL;
  in_Work.m_cpWork = NULL;
}

// OFFSET: 0x0043E8D4
// FUNCTION: fn_02244
NAsyncWorkPtr::NAsyncWorkPtr(NRecycleObjectPoolMgr* in_cpPool, std::string in_Name) : m_cpPool(in_cpPool), m_cpWork(NULL) {
  if (m_cpPool != NULL)
    m_cpWork = static_cast<NAsyncWork*>(m_cpPool->Alloc(in_Name));
}

// OFFSET: 0x0043E938
// FUNCTION: fn_02245
NAsyncWorkPtr::~NAsyncWorkPtr() {
  if (m_cpWork != NULL) {
    m_cpPool->Free(m_cpWork->fn_00205(), m_cpWork);
    m_cpWork = NULL;
  }
}
