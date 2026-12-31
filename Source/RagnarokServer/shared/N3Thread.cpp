#include "RagnarokServer/shared/N3Thread.h"

#include <process.h>

// OFFSET: 0x00439E0D
// FUNCTION: fn_01992
N3Thread::N3Thread(const std::string in_Name) : m_State(STATE_NONE), m_Name(in_Name) {
  m_hThread = NULL;
  m_ThreadID = 0;
  m_bOK = true;
}

// OFFSET: 0x00439E65
// FUNCTION: fn_01993
N3Thread::~N3Thread() {
  this->End();
}

// OFFSET: 0x00439F7D
// FUNCTION: fn_01998
unsigned int __stdcall N3Thread::ThreadFunctionCaller(void* in_pParam) {
  return static_cast<N3Thread*>(in_pParam)->ThreadFunction();
}

// OFFSET: 0x00439F1B
// FUNCTION: fn_01996
void N3Thread::End() {
  switch (m_State) {
  case STATE_NONE:
    return;
  case STATE_SUSPEND:
    this->Resume();
  case STATE_RUN:
    this->PostThreadQuitMessage();
    WaitForSingleObject(m_hThread, 3000);
    CloseHandle(m_hThread);
    m_hThread = NULL;
    m_State = STATE_NONE;
    break;
  }
}

// OFFSET: 0x00439ED9
// FUNCTION: fn_01995
bool N3Thread::Begin() {
  if (m_hThread != NULL || m_State != STATE_NONE)
    return false;

  m_hThread = (HANDLE)_beginthreadex(NULL, 0, ThreadFunctionCaller, this, CREATE_SUSPENDED, (unsigned int*)&m_ThreadID);
  if (m_hThread == NULL)
    return false;

  ResumeThread(m_hThread);
  m_State = STATE_RUN;
  return true;
}

// OFFSET: 0x00439F5D
// FUNCTION: fn_01997
void N3Thread::Resume() {
  if (m_State != STATE_SUSPEND)
    return;
  if (ResumeThread(m_hThread) != (DWORD)-1)
    m_State = STATE_RUN;
}
