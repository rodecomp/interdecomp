#include "RagnarokServer/shared/N2System/DBLog/N2DBLogThread.h"

// OFFSET: 0x004561DE
// FUNCTION: fn_02797
N2DBLogRequestQueue::N2DBLogRequestQueue() : m_hSemaphore(NULL) {
  m_bOK = false;
  ::InitializeCriticalSection(&m_CS);
  if (this->Init())
    m_bOK = true;
}

// OFFSET: 0x00456234
// FUNCTION: fn_02798
N2DBLogRequestQueue::~N2DBLogRequestQueue() {
  this->Destroy();
  ::DeleteCriticalSection(&m_CS);
}

// OFFSET: 0x004562B2
// FUNCTION: fn_02800
bool N2DBLogRequestQueue::Push(N2DBLog* in_pLog) {
  N2SyncObject sync(m_CS);

  std::list<N2DBLog*>::iterator iter = m_Queue.insert(m_Queue.end(), in_pLog);
  if (iter != m_Queue.end()) {
    ::ReleaseSemaphore(m_hSemaphore, 1, NULL);
    return true;
  }
  return false;
}

// OFFSET: 0x00456317
// FUNCTION: fn_02801
bool N2DBLogRequestQueue::Init() {
  m_hSemaphore = ::CreateSemaphoreA(NULL, 0, 0x7FFFFFFF, "");
  if (m_hSemaphore == NULL)
    return false;
  return true;
}

// OFFSET: 0x00456338
// FUNCTION: fn_02802
void N2DBLogRequestQueue::Destroy() {
  if (m_hSemaphore != NULL) {
    ::CloseHandle(m_hSemaphore);
    m_hSemaphore = NULL;
  }
}

// OFFSET: 0x00456350
// FUNCTION: fn_02803
N2DBLog* N2DBLogRequestQueue::fn_02803() {
  N2SyncObject sync(m_CS);

  if (m_Queue.empty())
    return NULL;

  N2DBLog* log = m_Queue.front();
  m_Queue.pop_front();
  return log;
}
