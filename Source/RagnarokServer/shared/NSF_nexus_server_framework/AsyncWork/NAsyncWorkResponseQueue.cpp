#include "RagnarokServer/shared/NSF_nexus_server_framework/AsyncWork/NAsyncWorkResponseQueue.h"

#include "RagnarokServer/shared/NSyncObject.h"

// OFFSET: 0x00462C16
// FUNCTION: fn_03241
NAsyncWorkResponseQueue::NAsyncWorkResponseQueue() {
  m_bOK = false;
  ::InitializeCriticalSection(&m_CS);
  m_bOK = true;
}

// OFFSET: 0x00462C5D
// FUNCTION: fn_03242
NAsyncWorkResponseQueue::~NAsyncWorkResponseQueue() {
  ::DeleteCriticalSection(&m_CS);
}

// OFFSET: 0x00462CD6
// FUNCTION: fn_03244
std::pair<bool, NAsyncWorkPtr> NAsyncWorkResponseQueue::Pop() {
  NSyncObject sync(m_CS);

  if (m_WorkList.empty())
    return std::make_pair(false, NAsyncWorkPtr(NULL, ""));

  NAsyncWorkPtr work(m_WorkList.front());
  m_WorkList.pop_front();
  return std::make_pair(true, work);
}

// OFFSET: 0x00462DB1
// FUNCTION: fn_03245
void NAsyncWorkResponseQueue::PushBack(const NAsyncWorkPtr& in_Work) {
  NSyncObject sync(m_CS);
  m_WorkList.push_back(in_Work);
}
