#pragma once

#include "RagnarokServer/shared/NMessageQueue.h"
#include "RagnarokServer/shared/NObject.h"
#include "RagnarokServer/shared/NSF_nexus_server_framework/NInter.h"
#include "RagnarokServer/shared/NThread.h"

class NAsyncWorkRequestQueue;
class NAsyncWorkResponseQueue;

class NAsyncWorkThread : public NObject, public NInter, public NThread {
private:
  enum {
    MSG_QUIT = 0x50000,
  };

  /* 0038 */ bool m_bOK;
  /* 003C */ NMessageQueue m_MessageQueue;
  /* 0074 */ NAsyncWorkRequestQueue* m_cpRequestQueue;
  /* 0078 */ NAsyncWorkResponseQueue* m_cpResponseQueue;

public:
  NAsyncWorkThread(NAsyncWorkRequestQueue* in_cpRequestQueue, NAsyncWorkResponseQueue* in_cpResponseQueue);
  virtual ~NAsyncWorkThread();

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

static_assert(sizeof(NAsyncWorkThread) == 0x7C, "");
