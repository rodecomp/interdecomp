#include "RagnarokServer/shared/N2Thread.h"

#include <process.h>

// OFFSET: 0x0045108C
// FUNCTION: fn_02632
N2Thread::N2Thread(const std::string in_Name) : m_State(STATE_NONE), m_Name(in_Name) {
  m_hThread = NULL;
  m_ThreadID = 0;
  m_bOK = true;
}

// OFFSET: 0x004510E4
// FUNCTION: fn_02633
N2Thread::~N2Thread() {
  this->End();
}

// FOLDED: fn_01998
unsigned int __stdcall N2Thread::ThreadFunctionCaller(void* in_pParam) {
  return static_cast<N2Thread*>(in_pParam)->ThreadFunction();
}

// FOLDED: fn_01995
bool N2Thread::Begin() {
  if (m_hThread != NULL || m_State != STATE_NONE)
    return false;

  m_hThread = (HANDLE)_beginthreadex(NULL, 0, ThreadFunctionCaller, this, CREATE_SUSPENDED, (unsigned int*)&m_ThreadID);
  if (m_hThread == NULL)
    return false;

  ResumeThread(m_hThread);
  m_State = STATE_RUN;
  return true;
}

// FOLDED: fn_01997
void N2Thread::Resume() {
  if (m_State != STATE_SUSPEND)
    return;
  if (ResumeThread(m_hThread) != (DWORD)-1)
    m_State = STATE_RUN;
}

// OFFSET: 0x00451158
// FUNCTION: fn_02635
void N2Thread::End() {
  switch (m_State) {
  case STATE_NONE:
    return;
  case STATE_SUSPEND:
    this->Resume();
  case STATE_RUN:
    this->PostThreadQuitMessage();
    WaitForSingleObject(m_hThread, INFINITE);
    CloseHandle(m_hThread);
    m_hThread = NULL;
    m_State = STATE_NONE;
    break;
  }
}
