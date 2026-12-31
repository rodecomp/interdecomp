#include "RagnarokServer/InterServer/AsyncDBWork_GlobalDB/CGlobalDBThread.h"

#include "RagnarokServer/InterServer/AsyncDBWork_GlobalDB/CRequestDBWorkMessage.h"
#include "RagnarokServer/InterServer/AsyncDBWork_GlobalDB/CResponseDBWorkMessage.h"
#include "RagnarokServer/shared/N3MessageMgr.h"

class CGlobalDBManager : public N3Object {
public:
  static CGlobalDBManager* m_cpSelf;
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
      this->fn_01833();
      break;
    }
  }
  return true;
}

// OFFSET: 0x00436229
// FUNCTION: fn_01834
void CGlobalDBThread::PostThreadQuitMessage() {
  m_MessageQueue.Put(MSG_QUIT, 0, 0);
}

// FOLDED: fn_00139
void CGlobalDBThread::Receive(const unsigned int in_Msg, const unsigned int in_wParam, const unsigned int in_lParam) {
  m_MessageQueue.Put(in_Msg, in_wParam, in_lParam);
}

