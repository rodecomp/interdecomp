#include "RagnarokServer/shared/N2Thread.h"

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
