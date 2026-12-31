#include "RagnarokServer/shared/NRecycleObjectPoolMgr.h"

// OFFSET: 0x00455645
// FUNCTION: fn_02761
NRecycleObjectPoolMgr::NRecycleObjectPoolMgr() {
  m_bOK = true;
}

// OFFSET: 0x00455678
// FUNCTION: fn_02762
NRecycleObjectPoolMgr::~NRecycleObjectPoolMgr() {
}

// OFFSET: 0x004556E6
// FUNCTION: fn_02764
NRecycleObject* NRecycleObjectPoolMgr::Alloc(const std::string in_Name) {
  NRecycleObject* object = NULL;
  stdext::hash_map<std::string, NRecycleObjectPoolInter*>::iterator iter = m_PoolMap.find(in_Name);
  if (iter != m_PoolMap.end())
    object = iter->second->Alloc();
  return object;
}

// OFFSET: 0x00455730
// FUNCTION: fn_02765
bool NRecycleObjectPoolMgr::Free(const std::string in_Name, NRecycleObject* in_pObject) {
  bool result = false;
  stdext::hash_map<std::string, NRecycleObjectPoolInter*>::iterator iter = m_PoolMap.find(in_Name);
  if (iter != m_PoolMap.end())
    result = iter->second->Free(in_pObject);
  return result;
}
