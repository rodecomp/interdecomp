#include "RagnarokServer/InterServer/AsyncDBWork_GlobalDB/CGlobalDBThread.h"

#include "RagnarokServer/InterServer/AsyncDBWork_GlobalDB/CRequestDBWorkMessage.h"
#include "RagnarokServer/InterServer/AsyncDBWork_GlobalDB/CResponseDBWorkMessage.h"
#include "RagnarokServer/shared/N3MessageMgr.h"

class CGlobalDBManager : public N3Inter, public N3Object {
private:
  static CGlobalDBManager* m_cpSelf;

public:
  // INLINED
  static CGlobalDBManager* GetObj() {
    return m_cpSelf;
  }
};

// OFFSET: 0x00435FA8
// FUNCTION: fn_01827
CGlobalDBThread::CGlobalDBThread(const std::string in_ConnectStr, CRequestDBWorkMessage* in_cpRequest, CResponseDBWorkMessage* in_cpResponse)
    : N3Thread("CGlobalDBThread"), m_ConnectStr(in_ConnectStr), m_cpRequest(in_cpRequest), m_cpResponse(in_cpResponse),
      m_ConnectState(CONNECT_STATE_DISCONNECTED) {
  m_bOK = false;
  N3MessageMgr::GetObj()->Insert(this->GetMyID(), this);
  if (N3Thread::isOK())
    m_bOK = true;
}

// OFFSET: 0x00436090
// FUNCTION: fn_01828
CGlobalDBThread::~CGlobalDBThread() {
  N3MessageMgr::GetObj()->Remove(this->GetMyID(), this);
}

// OFFSET: 0x00436171
// FUNCTION: fn_01832
bool CGlobalDBThread::ProcessMessage() {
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

// OFFSET: 0x004361AB
// FUNCTION: fn_01833
void CGlobalDBThread::Connect() {
  if (m_ConnectState != CONNECT_STATE_DISCONNECTED)
    return;

  if (!m_ODBCCtrl.Connect(m_ConnectStr)) {
    m_ODBCCtrl.Disconnect();
    N3MessageMgr::GetObj()->Post(CGlobalDBManager::GetObj()->GetMyID(), N3MSGID(N3Object::GlobalDBMgr, 0), this->GetMyID(), 0);
  } else {
    m_ConnectState = CONNECT_STATE_CONNECTED;
    N3MessageMgr::GetObj()->Post(CGlobalDBManager::GetObj()->GetMyID(), N3MSGID(N3Object::GlobalDBMgr, 2), this->GetMyID(), 0);
  }
}

// OFFSET: 0x00436229
// FUNCTION: fn_01834
void CGlobalDBThread::PostThreadQuitMessage() {
  m_MessageQueue.Put(MSG_QUIT, 0, 0);
}

// OFFSET: 0x0043623B
// FUNCTION: fn_01835
unsigned int CGlobalDBThread::ThreadFunction() {
  while (true) {
    if (m_ConnectState != CONNECT_STATE_CONNECTED) {
      ::WaitForSingleObject(m_MessageQueue.GetSemaphoreHandle(), INFINITE);
      if (!this->ProcessMessage())
        return 0;
    } else {
      HANDLE handles[2] = {m_MessageQueue.GetSemaphoreHandle(), m_cpRequest->GetSemaphoreHandle()};
      DWORD result = ::WaitForMultipleObjects(2, handles, FALSE, INFINITE);
      if (result == WAIT_OBJECT_0) {
        if (!this->ProcessMessage())
          return 0;
      } else if (result == WAIT_OBJECT_0 + 1) {
        CGlobalDBWorkPtr work = m_cpRequest->Pop();
        if (work.Get() != NULL) {
          if (work.Get()->ExecQuery(m_ODBCCtrl) == 1) {
            m_ODBCCtrl.Disconnect();
            m_ConnectState = CONNECT_STATE_DISCONNECTED;
            N3MessageMgr::GetObj()->Post(CGlobalDBManager::GetObj()->GetMyID(), N3MSGID(N3Object::GlobalDBMgr, 1), this->GetMyID(), 0);
            m_cpRequest->Push(work);
          }
          m_cpRequest->Complete(work.Get()->m_nUnknown001C);
          m_cpResponse->Push(work);
        }
      }
    }
  }
}

// FOLDED: fn_00139
void CGlobalDBThread::Receive(const unsigned int in_Msg, const unsigned int in_wParam, const unsigned int in_lParam) {
  m_MessageQueue.Put(in_Msg, in_wParam, in_lParam);
}

