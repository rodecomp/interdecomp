#pragma once

#include <winsock2.h>
#include <windows.h>

#include "RagnarokServer/shared/N3Inter.h"
#include "RagnarokServer/shared/N3MessageQueue.h"
#include "RagnarokServer/shared/N3Object.h"
#include "RagnarokServer/shared/N3Thread.h"
#include "RagnarokServer/shared/NIPAddr.h"

class CMsvrAcceptThread : public N3Thread, public N3Inter, public N3Object {
private:
  enum {
    MSG_QUIT = N3MSGID(N3Object::CMsvrAcceptThread, 0),
  };

  static CMsvrAcceptThread* m_cpSelf;

  /* 0038 */ bool m_bOK;
  /* 003C */ N3MessageQueue m_MessageQueue;
  /* 0074 */ SOCKET m_ListenSocket;
  /* 0078 */ unsigned long m_IPAddr;
  /* 007C */ short m_Port;

public:
  static bool CreateInstance(NIPAddr in_IPAddr, const short in_Port);
  static void DestroyInstance();

  // INLINED
  static __forceinline CMsvrAcceptThread* GetObj() {
    return m_cpSelf;
  }
  // INLINED
  bool isOK() const {
    return m_bOK;
  }
  bool Begin();
  virtual void PostThreadQuitMessage();
  virtual void Receive(const unsigned int in_Msg, const unsigned int in_wParam, const unsigned int in_lParam);

private:
  CMsvrAcceptThread(const unsigned long in_IPAddr, const short in_Port);
  virtual ~CMsvrAcceptThread();

  bool Listen();
  void CloseListenSocket();
  virtual unsigned int ThreadFunction();
};

static_assert(sizeof(CMsvrAcceptThread) == 0x80, "");
