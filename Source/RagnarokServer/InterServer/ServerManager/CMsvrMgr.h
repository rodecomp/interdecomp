#pragma once

#include "RagnarokServer/NetLib/AsyncStream.h"
#include "RagnarokServer/InterServer/MClientMgr.h"
#include "RagnarokServer/shared/N3Inter.h"
#include "RagnarokServer/shared/N3MessageQueue.h"
#include "RagnarokServer/shared/N3Object.h"

class CMsvrMgr : public CMClientMgr, public N3Inter, public N3Object {
private:
  static CMsvrMgr* m_cpSelf;

public:
  static bool CreateInstance();
  static void DestroyInstance();
  // INLINED
  static CMsvrMgr* GetObj() {
    return m_cpSelf;
  }

private:
  /* 0058 */ bool m_bOK;
  /* 005C */ N3MessageQueue m_MessageQueue;

  CMsvrMgr();

public:
  virtual ~CMsvrMgr();
  virtual void Receive(const unsigned int in_Msg, const unsigned int in_wParam, const unsigned int in_lParam);

  // INLINED
  bool isOK() const {
    return m_bOK;
  }
  void Disconnect(int clientId);
  int GetClientCount();
  void ProcessMessage();
  void Process();
};

static_assert(sizeof(CMsvrMgr) == 0x94, "");

extern unsigned int g_msvrClientCount;
