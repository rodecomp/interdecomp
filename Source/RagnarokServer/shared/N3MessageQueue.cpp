#include "RagnarokServer/shared/N3MessageQueue.h"
#include "RagnarokServer/shared/N3SyncObject.h"

// OFFSET: 0x004380AF
// FUNCTION: fn_01930
N3MessageQueue::N3MessageQueue() : m_hSemaphore(NULL), m_bOK(false) {
  InitializeCriticalSection(&m_CS);
  m_hSemaphore = CreateSemaphoreA(NULL, 0, 0x7FFFFFFF, "");
  if (m_hSemaphore != NULL)
    m_bOK = true;
}

// OFFSET: 0x00438165
// FUNCTION: fn_01932
N3MessageQueue::~N3MessageQueue() {
  if (m_hSemaphore != NULL) {
    CloseHandle(m_hSemaphore);
    m_hSemaphore = NULL;
  }
  DeleteCriticalSection(&m_CS);
}

// OFFSET: 0x00438272
// FUNCTION: fn_01935
void N3MessageQueue::Put(const unsigned int in_Message, const unsigned int in_wParam, const unsigned int in_lParam) {
  N3SyncObject sync(m_CS);
  m_Queue.push_back(lcData(in_Message, in_wParam, in_lParam));
  ReleaseSemaphore(m_hSemaphore, 1, NULL);
}

// OFFSET: 0x004381F1
// FUNCTION: fn_01934
std::tr1::tuple<bool, const unsigned int, const unsigned int, const unsigned int> N3MessageQueue::Get() {
  N3SyncObject sync(m_CS);
  if (m_Queue.empty())
    return std::tr1::tuple<bool, const unsigned int, const unsigned int, const unsigned int>(false, 0, 0, 0);

  lcData data = m_Queue.front();
  m_Queue.pop_front();
  return std::tr1::tuple<bool, const unsigned int, const unsigned int, const unsigned int>(true, data.m_Message, data.m_wParam, data.m_lParam);
}
