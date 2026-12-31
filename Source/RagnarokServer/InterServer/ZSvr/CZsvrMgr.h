#pragma once

#include "RagnarokServer/InterServer/ZServerMgr.h"
#include "RagnarokServer/shared/N3Inter.h"
#include "RagnarokServer/shared/N3MessageQueue.h"
#include "RagnarokServer/shared/N3Object.h"

class CZsvrMgr : public CZServerMgr, public N3Inter, public N3Object {
private:
  static CZsvrMgr* m_cpSelf;

public:
  static bool CreateInstance();
  static void DestroyInstance();
  // INLINED
  static CZsvrMgr* GetObj() {
    return m_cpSelf;
  }

private:
  /* 005C */ bool m_bOK;
  /* 0060 */ N3MessageQueue m_MessageQueue;

  CZsvrMgr();

public:
  virtual ~CZsvrMgr();
  virtual void Receive(const unsigned int in_Msg, const unsigned int in_wParam, const unsigned int in_lParam);

  // INLINED
  bool isOK() const {
    return m_bOK;
  }
  void Disconnect(int zsid);
  void Process();
  void ProcessMessage();
};

static_assert(sizeof(CZsvrMgr) == 0x98, "");
