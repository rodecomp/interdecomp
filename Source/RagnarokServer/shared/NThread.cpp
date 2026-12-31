#include "RagnarokServer/shared/NThread.h"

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
