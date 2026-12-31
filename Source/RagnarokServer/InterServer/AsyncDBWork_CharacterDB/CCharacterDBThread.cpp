#include "RagnarokServer/InterServer/AsyncDBWork_CharacterDB/CCharacterDBThread.h"

#include "RagnarokServer/shared/N3MessageMgr.h"

// OFFSET: 0x00402F32
// FUNCTION: fn_00131
CCharacterDBThread::CCharacterDBThread(const std::string in_ConnectStr, CRequestCharacterDBWorkMessage* in_cpRequest,
                                       CResponseCharacterDBWorkMessage* in_cpResponse)
    : N3Thread("CCharacterDBThread"), m_ConnectStr(in_ConnectStr), m_cpRequest(in_cpRequest), m_cpResponse(in_cpResponse),
      m_ConnectState(CONNECT_STATE_DISCONNECTED) {
  m_bOK = false;
  N3MessageMgr::GetObj()->Insert(this->GetMyID(), this);
  if (N3Thread::isOK())
    m_bOK = true;
}

// OFFSET: 0x0040301A
// FUNCTION: fn_00132
CCharacterDBThread::~CCharacterDBThread() {
  N3MessageMgr::GetObj()->Remove(this->GetMyID(), this);
}

// OFFSET: 0x004030FB
// FUNCTION: fn_00136
bool CCharacterDBThread::ProcessMessage() {
  std::tr1::tuple<bool, const unsigned int, const unsigned int, const unsigned int> message = m_MessageQueue.Get();
  if (std::tr1::get<0>(message) == true) {
    switch (std::tr1::get<1>(message)) {
    case MSG_QUIT:
      return false;
    case MSG_CONNECT:
      this->fn_00137();
      break;
    }
  }
  return true;
}

// OFFSET: 0x004031B3
// FUNCTION: fn_00138
void CCharacterDBThread::PostThreadQuitMessage() {
  m_MessageQueue.Put(MSG_QUIT, 0, 0);
}

// OFFSET: 0x004031C5
// FUNCTION: fn_00139
void CCharacterDBThread::Receive(const unsigned int in_Msg, const unsigned int in_wParam, const unsigned int in_lParam) {
  m_MessageQueue.Put(in_Msg, in_wParam, in_lParam);
}
