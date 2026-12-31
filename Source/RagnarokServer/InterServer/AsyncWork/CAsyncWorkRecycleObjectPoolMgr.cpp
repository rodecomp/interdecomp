#include "RagnarokServer/InterServer/AsyncWork/CAsyncWorkRecycleObjectPoolMgr.h"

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
