#include "RagnarokServer/shared/N2System/DBLog/N2DBLogThread.h"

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
