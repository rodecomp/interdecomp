#include "RagnarokServer/shared/NThread.h"

#include <process.h>

// OFFSET: 0x00467404
// FUNCTION: fn_03409
NThread::NThread(const std::string in_Name) : m_State(STATE_NONE), m_Name(in_Name) {
  m_hThread = NULL;
  m_ThreadID = 0;
  m_bOK = true;
}

// OFFSET: 0x0046745C
// FUNCTION: fn_03410
NThread::~NThread() {
  this->End();
}

// FOLDED: fn_01997
void NThread::Resume() {
  if (m_State != STATE_SUSPEND)
    return;
  if (ResumeThread(m_hThread) != (DWORD)-1)
    m_State = STATE_RUN;
}

// OFFSET: 0x00467578
// FUNCTION: fn_03413
static void SetThreadName(DWORD in_ThreadID, const char* in_Name) {
#pragma pack(push, 8)
  struct THREADNAME_INFO {
    DWORD dwType;
    LPCSTR szName;
    DWORD dwThreadID;
    DWORD dwFlags;
  };
#pragma pack(pop)
  THREADNAME_INFO info;
  info.dwType = 0x1000;
  info.szName = in_Name;
  info.dwThreadID = in_ThreadID;
  info.dwFlags = 0;
  __try {
    RaiseException(0x406D1388, 0, sizeof(info) / sizeof(ULONG_PTR), (ULONG_PTR*)&info);
  } __except (EXCEPTION_EXECUTE_HANDLER) {
  }
}

// OFFSET: 0x004674D0
// FUNCTION: fn_04775
bool NThread::Begin() {
  if (m_hThread != NULL || m_State != STATE_NONE)
    return false;

  m_hThread = (HANDLE)_beginthreadex(NULL, 0, ThreadFunctionCaller, this, CREATE_SUSPENDED, (unsigned int*)&m_ThreadID);
  if (m_hThread == NULL)
    return false;

  ResumeThread(m_hThread);
  m_State = STATE_RUN;
  SetThreadName(m_ThreadID, m_Name.c_str());
  return true;
}

// OFFSET: 0x00467529
// FUNCTION: fn_03412
void NThread::End() {
  switch (m_State) {
  case STATE_NONE:
    return;
  case STATE_SUSPEND:
    this->Resume();
  case STATE_RUN:
    this->PostThreadQuitMessage();
    WaitForSingleObject(m_hThread, 3000);
  case STATE_END:
    if (m_hThread != NULL) {
      CloseHandle(m_hThread);
      m_hThread = NULL;
    }
    m_State = STATE_NONE;
    break;
  }
}

// OFFSET: 0x004675D1
// FUNCTION: fn_03414
unsigned int __stdcall NThread::ThreadFunctionCaller(void* in_pParam) {
  NThread* thread = static_cast<NThread*>(in_pParam);
  unsigned int result = thread->ThreadFunction();
  thread->m_State = STATE_END;
  return result;
}
