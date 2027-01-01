#include "RagnarokServer/shared/Client.h"

// OFFSET: 0x00445F95
// FUNCTION: fn_02550
CClient::CClient() {
  m_count = 0;
  m_stream = NULL;
  ::InitializeCriticalSection(&m_cs);
  m_time = 0;
}

// OFFSET: 0x00445FB8
// FUNCTION: fn_02551
CClient::~CClient() {
  ::DeleteCriticalSection(&m_cs);
}

// OFFSET: 0x00446019
// FUNCTION: fn_02553
void CClient::AddErrorCnt(const char* fileName, int line, unsigned long in_Cnt, unsigned long in_Time) {
  ::EnterCriticalSection(&m_cs);
  if (m_count < 4) {
    m_count += in_Cnt;
    m_time = in_Time;
  }
  ::LeaveCriticalSection(&m_cs);
}
