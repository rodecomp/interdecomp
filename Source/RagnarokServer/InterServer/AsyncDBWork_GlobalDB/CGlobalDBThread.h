#pragma once

#include <string>

#include "RagnarokServer/shared/N3Inter.h"
#include "RagnarokServer/shared/N3MessageQueue.h"
#include "RagnarokServer/shared/N3ODBCCtrl.h"
#include "RagnarokServer/shared/N3Object.h"
#include "RagnarokServer/shared/N3Thread.h"

class CRequestDBWorkMessage;
class CResponseDBWorkMessage;

class CGlobalDBThread : public N3Thread, public N3Inter, public N3Object {
private:
  enum enumMessage {
    MSG_QUIT = N3MSGID(N3Object::GlobalWorkThread, 0),
    MSG_CONNECT = N3MSGID(N3Object::GlobalWorkThread, 1),
  };
  enum enumConnectState {
    CONNECT_STATE_CONNECTED = 0,
    CONNECT_STATE_DISCONNECTED = 1,
  };

  /* 0038 */ const std::string m_ConnectStr;
  /* 0050 */ N3ODBCCtrl m_ODBCCtrl;
  /* 0064 */ CRequestDBWorkMessage* m_cpRequest;
  /* 0068 */ CResponseDBWorkMessage* m_cpResponse;
  /* 006C */ N3MessageQueue m_MessageQueue;
  /* 00A4 */ bool m_bOK;
  /* 00A8 */ enumConnectState m_ConnectState;

public:
  CGlobalDBThread(const std::string in_ConnectStr, CRequestDBWorkMessage* in_cpRequest, CResponseDBWorkMessage* in_cpResponse);
  virtual ~CGlobalDBThread();

  // INLINED
  bool isOK() const {
    return m_bOK;
  }
  virtual void PostThreadQuitMessage();
  virtual void Receive(const unsigned int in_Msg, const unsigned int in_wParam, const unsigned int in_lParam);

private:
  virtual unsigned int ThreadFunction();
  bool ProcessMessage();
  void fn_01833();
};

static_assert(sizeof(CGlobalDBThread) == 0xAC, "");
