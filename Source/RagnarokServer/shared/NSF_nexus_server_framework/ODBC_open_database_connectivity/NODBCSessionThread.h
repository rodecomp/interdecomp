#pragma once

#include "RagnarokServer/shared/N3Inter.h"
#include "RagnarokServer/shared/N3MessageQueue.h"
#include "RagnarokServer/shared/N3Object.h"
#include "RagnarokServer/shared/N3Thread.h"

class NODBCSessionThread : public N3Object, public N3Thread, public N3Inter {
public:
  enum {
    MSG_QUIT = N3MSGID(114, 0),
    MSG_REQUEST_CONNECT = N3MSGID(114, 1),
  };

private:
  /* 0038 */ bool m_bOK;
  /* 003C */ N3MessageQueue m_MessageQueue;

public:
  NODBCSessionThread();
  virtual ~NODBCSessionThread();

  // INLINED
  bool isOK() const {
    return m_bOK;
  }
  bool Begin();
  void End();
  virtual void PostThreadQuitMessage();
  virtual void Receive(const unsigned int in_Msg, const unsigned int in_wParam, const unsigned int in_lParam);

private:
  virtual unsigned int ThreadFunction();
};

static_assert(sizeof(NODBCSessionThread) == 0x74, "");
