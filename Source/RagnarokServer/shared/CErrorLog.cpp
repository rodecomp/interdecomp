#include "RagnarokServer/shared/CErrorLog.h"

#include <stdio.h>

// OFFSET: 0x00450C66
// FUNCTION: fn_02616
CErrorLog::CErrorLog() {
  InitializeCriticalSection(&m_CS);
}

// OFFSET: 0x00450CDE
// FUNCTION: fn_02619
void CErrorLog::KillAllLog(const char* ip) {
  if (ip == NULL)
    return;

  EnterCriticalSection(&m_CS);
  FILE* fp = fopen("killall.log", "a");
  if (fp != NULL) {
    SYSTEMTIME st;
    GetLocalTime(&st);
    fprintf(fp, "Kill All Log : IP %s %u-%u-%u %u:%u \n", ip, st.wYear, st.wMonth, st.wDay, st.wHour, st.wMinute);
    fclose(fp);
  }
  LeaveCriticalSection(&m_CS);
}
