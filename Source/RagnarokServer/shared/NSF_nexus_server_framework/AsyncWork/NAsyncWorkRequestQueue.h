#pragma once

#include <windows.h>
#include <algorithm>
#include <list>

#include "RagnarokServer/shared/NSF_nexus_server_framework/AsyncWork/NAsyncWorkPtr.h"

class NAsyncWorkRequestQueue {
private:
  /* 0004 */ std::list<NAsyncWorkPtr> m_WorkList;
  /* 000C */ std::list<unsigned long long> m_ProcessingKeyList;
  /* 0014 */ unsigned int m_WaitCnt;
  /* 0018 */ HANDLE m_hSemaphore;
  /* 001C */ CRITICAL_SECTION m_CS;
  /* 0034 */ bool m_bOK;

public:
  NAsyncWorkRequestQueue();
  virtual ~NAsyncWorkRequestQueue();

  // INLINED
  bool isOK() const {
    return m_bOK;
  }
  // INLINED
  HANDLE GetSemaphoreHandle() const {
    return m_hSemaphore;
  }
  void Complete(unsigned long long in_Key);
  NAsyncWorkPtr Pop();
  void PushBack(const NAsyncWorkPtr& in_Work);
  void PushFront(const NAsyncWorkPtr& in_Work);

private:
  // INLINED
  __forceinline bool isProcessing(unsigned long long in_Key) {
    return std::find(m_ProcessingKeyList.begin(), m_ProcessingKeyList.end(), in_Key) != m_ProcessingKeyList.end();
  }
  // INLINED
  void InsertProcessingKey(unsigned long long in_Key) {
    m_ProcessingKeyList.push_back(in_Key);
  }
};

static_assert(sizeof(NAsyncWorkRequestQueue) == 0x38, "");
