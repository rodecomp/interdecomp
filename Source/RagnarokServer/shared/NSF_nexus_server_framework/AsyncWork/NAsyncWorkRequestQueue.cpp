#include "RagnarokServer/shared/NSF_nexus_server_framework/AsyncWork/NAsyncWorkRequestQueue.h"

#include "RagnarokServer/shared/NSF_nexus_server_framework/AsyncWork/NAsyncWork.h"
#include "RagnarokServer/shared/NSyncObject.h"

// OFFSET: 0x00462680
// FUNCTION: fn_03225
NAsyncWorkRequestQueue::NAsyncWorkRequestQueue() : m_WaitCnt(0), m_hSemaphore(NULL) {
  m_bOK = false;
  ::InitializeCriticalSection(&m_CS);
  m_hSemaphore = ::CreateSemaphoreA(NULL, 0, 0x7FFFFFFF, "");
  if (m_hSemaphore == NULL)
    return;
  m_bOK = true;
}

// OFFSET: 0x00462787
// FUNCTION: fn_03228
NAsyncWorkRequestQueue::~NAsyncWorkRequestQueue() {
  if (m_hSemaphore != NULL) {
    ::CloseHandle(m_hSemaphore);
    m_hSemaphore = NULL;
  }
  ::DeleteCriticalSection(&m_CS);
}

// OFFSET: 0x00462822
// FUNCTION: fn_03230
void NAsyncWorkRequestQueue::Complete(unsigned long long in_Key) {
  NSyncObject sync(m_CS);

  std::list<unsigned long long>::iterator itor = std::find(m_ProcessingKeyList.begin(), m_ProcessingKeyList.end(), in_Key);
  if (itor != m_ProcessingKeyList.end())
    m_ProcessingKeyList.erase(itor);

  if (m_WaitCnt > 0) {
    --m_WaitCnt;
    ::ReleaseSemaphore(m_hSemaphore, 1, NULL);
  }
}

// OFFSET: 0x0046289D
// FUNCTION: fn_03231
NAsyncWorkPtr NAsyncWorkRequestQueue::Pop() {
  NSyncObject sync(m_CS);

  if (m_WorkList.empty())
    return NAsyncWorkPtr(NULL, "");

  int cnt = 1;
  for (std::list<NAsyncWorkPtr>::iterator itor = m_WorkList.begin(); itor != m_WorkList.end() && cnt <= 40; ++itor, ++cnt) {
    unsigned long long key = itor->Get()->GetKey();
    if (!this->isProcessing(key)) {
      this->InsertProcessingKey(key);
      NAsyncWorkPtr work(*itor);
      m_WorkList.erase(itor);
      return work;
    }
  }

  ++m_WaitCnt;
  return NAsyncWorkPtr(NULL, "");
}

// OFFSET: 0x004629EA
// FUNCTION: fn_03232
void NAsyncWorkRequestQueue::PushBack(const NAsyncWorkPtr& in_Work) {
  NSyncObject sync(m_CS);
  m_WorkList.push_back(in_Work);
  ::ReleaseSemaphore(m_hSemaphore, 1, NULL);
}

// OFFSET: 0x00462A36
// FUNCTION: fn_03233
void NAsyncWorkRequestQueue::PushFront(const NAsyncWorkPtr& in_Work) {
  NSyncObject sync(m_CS);
  m_WorkList.push_front(in_Work);
  ::ReleaseSemaphore(m_hSemaphore, 1, NULL);
}
