#include "RagnarokServer/shared/NMessageQueue.h"
#include "RagnarokServer/shared/NSyncObject.h"

// OFFSET: 0x004675EB
// FUNCTION: fn_03415
NMessageQueue::NMessageQueue() : m_hSemaphore(NULL), m_bOK(false) {
  InitializeCriticalSection(&m_CS);
  m_hSemaphore = CreateSemaphoreA(NULL, 0, 0x7FFFFFFF, "");
  if (m_hSemaphore != NULL)
    m_bOK = true;
}

// OFFSET: 0x0046764F
// FUNCTION: fn_03416
NMessageQueue::~NMessageQueue() {
  if (m_hSemaphore != NULL) {
    CloseHandle(m_hSemaphore);
    m_hSemaphore = NULL;
  }
  DeleteCriticalSection(&m_CS);
}

// OFFSET: 0x0046775C
// FUNCTION: fn_03419
void NMessageQueue::Put(const unsigned int in_Message, const unsigned int in_wParam, const unsigned int in_lParam) {
  NSyncObject sync(m_CS);
  m_Queue.push_back(lcData(in_Message, in_wParam, in_lParam));
  ReleaseSemaphore(m_hSemaphore, 1, NULL);
}

// OFFSET: 0x004676DB
// FUNCTION: fn_03418
std::tr1::tuple<bool, const unsigned int, const unsigned int, const unsigned int> NMessageQueue::Get() {
  NSyncObject sync(m_CS);
  if (m_Queue.empty())
    return std::tr1::tuple<bool, const unsigned int, const unsigned int, const unsigned int>(false, 0, 0, 0);

  lcData data = m_Queue.front();
  m_Queue.pop_front();
  return std::tr1::tuple<bool, const unsigned int, const unsigned int, const unsigned int>(true, data.m_Message, data.m_wParam, data.m_lParam);
}
