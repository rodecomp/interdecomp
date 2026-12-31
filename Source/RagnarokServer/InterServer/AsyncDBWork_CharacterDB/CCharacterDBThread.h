#pragma once

#include <string>

#include "RagnarokServer/shared/N3Inter.h"
#include "RagnarokServer/shared/N3MessageQueue.h"
#include "RagnarokServer/shared/N3ODBCCtrl.h"
#include "RagnarokServer/shared/N3Object.h"
#include "RagnarokServer/shared/N3Thread.h"

class CRequestCharacterDBWorkMessage;
class CResponseCharacterDBWorkMessage;

class CCharacterDBThread : public N3Thread, public N3Inter, public N3Object {
private:
  enum enumMessage {
    MSG_QUIT = N3MSGID(N3Object::CharacterWorkThread, 0),
    MSG_CONNECT = N3MSGID(N3Object::CharacterWorkThread, 1),
  };
  enum enumConnectState {
    CONNECT_STATE_CONNECTED = 0,
    CONNECT_STATE_DISCONNECTED = 1,
  };

  /* 0038 */ const std::string m_ConnectStr;
  /* 0050 */ N3ODBCCtrl m_ODBCCtrl;
  /* 0064 */ CRequestCharacterDBWorkMessage* m_cpRequest;
  /* 0068 */ CResponseCharacterDBWorkMessage* m_cpResponse;
  /* 006C */ N3MessageQueue m_MessageQueue;
  /* 00A4 */ bool m_bOK;
  /* 00A8 */ enumConnectState m_ConnectState;

public:
  CCharacterDBThread(const std::string in_ConnectStr, CRequestCharacterDBWorkMessage* in_cpRequest, CResponseCharacterDBWorkMessage* in_cpResponse);
  virtual ~CCharacterDBThread();

  // INLINED
  bool isOK() const {
    return m_bOK;
  }
  virtual void PostThreadQuitMessage();
  virtual void Receive(const unsigned int in_Msg, const unsigned int in_wParam, const unsigned int in_lParam);

private:
  virtual unsigned int ThreadFunction();
  bool ProcessMessage();
  void fn_00137();
};

static_assert(sizeof(CCharacterDBThread) == 0xAC, "");
