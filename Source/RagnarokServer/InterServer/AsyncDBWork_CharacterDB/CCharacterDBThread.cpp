#include "RagnarokServer/InterServer/AsyncDBWork_CharacterDB/CCharacterDBThread.h"

#include "RagnarokServer/InterServer/AsyncDBWork_CharacterDB/CCharacterDBManager.h"
#include "RagnarokServer/InterServer/AsyncDBWork_CharacterDB/CRequestCharacterDBWorkMessage.h"
#include "RagnarokServer/InterServer/AsyncDBWork_CharacterDB/CResponseCharacterDBWorkMessage.h"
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
      this->Connect();
      break;
    }
  }
  return true;
}

// OFFSET: 0x00403135
// FUNCTION: fn_00137
void CCharacterDBThread::Connect() {
  if (m_ConnectState != CONNECT_STATE_DISCONNECTED)
    return;

  if (!m_ODBCCtrl.Connect(m_ConnectStr)) {
    m_ODBCCtrl.Disconnect();
    N3MessageMgr::GetObj()->Post(CCharacterDBManager::GetObj()->GetMyID(), N3MSGID(N3Object::CharacterDBMgr, 0), this->GetMyID(), 0);
  } else {
    m_ConnectState = CONNECT_STATE_CONNECTED;
    N3MessageMgr::GetObj()->Post(CCharacterDBManager::GetObj()->GetMyID(), N3MSGID(N3Object::CharacterDBMgr, 2), this->GetMyID(), 0);
  }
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

// OFFSET: 0x004031DB
// FUNCTION: fn_00140
unsigned int CCharacterDBThread::ThreadFunction() {
  while (true) {
    if (m_ConnectState != CONNECT_STATE_CONNECTED) {
      ::WaitForSingleObject(m_MessageQueue.GetSemaphoreHandle(), INFINITE);
      if (!this->ProcessMessage())
        return 0;
    } else {
      HANDLE handles[2] = {m_MessageQueue.GetSemaphoreHandle(), m_cpRequest->GetSemaphoreHandle()};
      if (::WaitForMultipleObjects(2, handles, FALSE, INFINITE) == WAIT_OBJECT_0) {
        if (!this->ProcessMessage())
          return 0;
      } else {
        CCharacterDBWorkPtr work = m_cpRequest->Pop();
        if (work.Get() != NULL) {
          if (work.Get()->ExecQuery(m_ODBCCtrl) == 1) {
            m_ODBCCtrl.Disconnect();
            m_ConnectState = CONNECT_STATE_DISCONNECTED;
            N3MessageMgr::GetObj()->Post(CCharacterDBManager::GetObj()->GetMyID(), N3MSGID(N3Object::CharacterDBMgr, 1), this->GetMyID(), 0);
          }
          m_cpRequest->Complete(work.Get()->m_nUnknown001C);
          m_cpResponse->Push(work);
        }
      }
    }
  }
}
