#include "RagnarokServer/InterServer/AsyncDBWork_GlobalDB/CRecycleGlobalDBMgr.h"

#include "RagnarokServer/InterServer/AsyncDBWork_GlobalDB/CInsertNpcProvideExpInfo.h"
#include "RagnarokServer/InterServer/AsyncDBWork_GlobalDB/CUpdateNpcProvideExpInfo.h"

static_assert(sizeof(CRecycleObjectMemoryPool<CDeleteNpcProvideExpInfo>) == 0x38, "");

// OFFSET: 0x004364CC
// FUNCTION: fn_01840
CRecycleGlobalDBMgr::CRecycleGlobalDBMgr() {
  this->Init();
}

// OFFSET: 0x00436702
// FUNCTION: fn_01845
CRecycleGlobalDBMgr::~CRecycleGlobalDBMgr() {
}

// OFFSET: 0x004369E0
// FUNCTION: fn_01854
void CRecycleGlobalDBMgr::Init() {
  this->Insert("CInsertNpcProvideExpInfo", new CRecycleObjectMemoryPool<CInsertNpcProvideExpInfo>(0));
  this->Insert("CDeleteNpcProvideExpInfo", new CRecycleObjectMemoryPool<CDeleteNpcProvideExpInfo>(0));
  this->Insert("CUpdateNpcProvideExpInfo", new CRecycleObjectMemoryPool<CUpdateNpcProvideExpInfo>(0));
}
