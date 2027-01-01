#include "RagnarokServer/shared/NSF_nexus_server_framework/AsyncWork/NAsyncWorkMgr.h"

#include <new>

#include "RagnarokServer/shared/NSF_nexus_server_framework/AsyncWork/NAsyncWork.h"
#include "RagnarokServer/shared/NSF_nexus_server_framework/AsyncWork/NAsyncWorkRequestQueue.h"
#include "RagnarokServer/shared/NSF_nexus_server_framework/AsyncWork/NAsyncWorkResponseQueue.h"
#include "RagnarokServer/shared/NSF_nexus_server_framework/AsyncWork/NAsyncWorkThread.h"

// OFFSET: 0x0043E9BE
// FUNCTION: fn_02247
NAsyncWorkMgr::NAsyncWorkMgr(const unsigned int in_ThreadNum) : m_cpResponseQueue(NULL), m_ThreadNum(in_ThreadNum), m_cpRequestQueue(NULL) {
  m_bOK = false;
  if (!this->Init(in_ThreadNum))
    return;
  m_bOK = true;
}

// OFFSET: 0x0043EA4F
// FUNCTION: fn_02249
NAsyncWorkMgr::~NAsyncWorkMgr() {
  this->Destroy();
}

// OFFSET: 0x0043EAC3
// FUNCTION: fn_02251
bool NAsyncWorkMgr::Init(const unsigned int in_ThreadNum) {
  m_cpRequestQueue = new (std::nothrow) NAsyncWorkRequestQueue();
  if (m_cpRequestQueue == NULL)
    return false;
  if (!m_cpRequestQueue->isOK()) {
    delete m_cpRequestQueue;
    m_cpRequestQueue = NULL;
    return false;
  }

  m_cpResponseQueue = new (std::nothrow) NAsyncWorkResponseQueue();
  if (m_cpResponseQueue == NULL)
    return false;
  if (!m_cpResponseQueue->isOK()) {
    delete m_cpResponseQueue;
    m_cpResponseQueue = NULL;
    return false;
  }

  for (unsigned int i = 1; i <= in_ThreadNum; ++i) {
    NAsyncWorkThread* thread = new (std::nothrow) NAsyncWorkThread(m_cpRequestQueue, m_cpResponseQueue);
    if (thread == NULL)
      return false;
    if (!thread->isOK()) {
      delete thread;
      return false;
    }
    m_ThreadContainer.push_back(thread);
  }
  return true;
}

// OFFSET: 0x0043EBCC
// FUNCTION: fn_02252
void NAsyncWorkMgr::Destroy() {
  for (std::vector<NAsyncWorkThread*>::iterator itor = m_ThreadContainer.begin(); itor != m_ThreadContainer.end(); ++itor)
    (*itor)->End();
  for (std::vector<NAsyncWorkThread*>::iterator itor = m_ThreadContainer.begin(); itor != m_ThreadContainer.end(); ++itor)
    delete *itor;

  if (m_cpRequestQueue != NULL) {
    delete m_cpRequestQueue;
    m_cpRequestQueue = NULL;
  }
  if (m_cpResponseQueue != NULL) {
    delete m_cpResponseQueue;
    m_cpResponseQueue = NULL;
  }
}

// OFFSET: 0x0043EC2B
// FUNCTION: fn_02253
void NAsyncWorkMgr::Process(const unsigned int in_MaxCnt) {
  for (unsigned int i = 1; i <= in_MaxCnt; ++i) {
    std::pair<bool, NAsyncWorkPtr> ret = m_cpResponseQueue->Pop();
    if (!ret.first)
      break;
    if (ret.second.Get() == NULL)
      continue;
    ret.second.Get()->OnComplete();
  }
}

// OFFSET: 0x0043EC8D
// FUNCTION: fn_02254
void NAsyncWorkMgr::Request(const NAsyncWorkPtr& in_Work) {
  m_cpRequestQueue->PushBack(in_Work);
}

// OFFSET: 0x0043EC99
// FUNCTION: fn_02255
bool NAsyncWorkMgr::Start() {
  for (std::vector<NAsyncWorkThread*>::iterator itor = m_ThreadContainer.begin(); itor != m_ThreadContainer.end(); ++itor) {
    if (!(*itor)->Begin())
      return false;
  }
  return true;
}

// OFFSET: 0x0043ECBE
// FUNCTION: fn_02256
void NAsyncWorkMgr::Stop() {
  for (std::vector<NAsyncWorkThread*>::iterator itor = m_ThreadContainer.begin(); itor != m_ThreadContainer.end(); ++itor)
    (*itor)->End();
}
