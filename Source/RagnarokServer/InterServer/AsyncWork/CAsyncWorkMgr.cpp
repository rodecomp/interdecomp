#include "RagnarokServer/InterServer/AsyncWork/CAsyncWorkMgr.h"

#include <new>

#include "RagnarokServer/InterServer/AsyncWork/CAsyncWorkSample.h"

// GLOBAL: gl_00186
CAsyncWorkMgr* CAsyncWorkMgr::m_cpSelf = NULL;

// OFFSET: 0x0042A464
// FUNCTION: fn_01403
CAsyncWorkMgr::CAsyncWorkMgr(const unsigned int in_ThreadNum) : NAsyncWorkMgr(in_ThreadNum) {
  m_bOK = false;
  if (!this->Create())
    return;
  m_bOK = true;
}

// OFFSET: 0x0042A4B4
// FUNCTION: fn_01404
CAsyncWorkMgr::~CAsyncWorkMgr() {
}

// OFFSET: 0x0042A52A
// FUNCTION: fn_01406
void CAsyncWorkMgr::RequestSample() {
  NAsyncWorkPtr work(&m_RecycleObjectPoolMgr, CAsyncWorkSample::m_cpWorkName);
  CAsyncWorkSample* sample = static_cast<CAsyncWorkSample*>(work.Get());
  if (sample != NULL) {
    sample->Set();
    this->Request(work);
  }
}

// OFFSET: 0x0042A58F
// FUNCTION: fn_01407
bool CAsyncWorkMgr::CreateInstance(int in_ThreadNum) {
  if (m_cpSelf != NULL)
    return false;

  m_cpSelf = new (std::nothrow) CAsyncWorkMgr(in_ThreadNum);
  if (m_cpSelf == NULL)
    return false;

  if (!m_cpSelf->isOK()) {
    delete m_cpSelf;
    m_cpSelf = NULL;
    return false;
  }
  return true;
}

// OFFSET: 0x0042A5FD
// FUNCTION: fn_01408
void CAsyncWorkMgr::DestroyInstance() {
  if (m_cpSelf != NULL) {
    delete m_cpSelf;
    m_cpSelf = NULL;
  }
}
