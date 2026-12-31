#pragma once

#include <windows.h>
#include <map>

#include "RagnarokServer/NetLib/MemoryMgr.h"
#include "RagnarokServer/shared/N3Inter.h"
#include "RagnarokServer/shared/N3MessageQueue.h"
#include "RagnarokServer/shared/N3Object.h"

class CZsvr;

class CZServerMgr {
public:
  /* 0004 */ CMemoryMgr<CZsvr> m_zsvrMPool;
  /* 0028 */ CRITICAL_SECTION m_cs;
  /* 0040 */ int unknown_0040;
  /* 0044 */ int unknown_0044;
  /* 0048 */ std::map<int, CZsvr*> m_zsvrs;

  virtual ~CZServerMgr();
};

static_assert(sizeof(CZServerMgr) == 0x50, "");

class CZsvrMgr : public CZServerMgr, public N3Inter, public N3Object {
private:
  static CZsvrMgr* m_cpSelf;

public:
  static void DestroyInstance();
  // INLINED
  static CZsvrMgr* GetObj() {
    return m_cpSelf;
  }

private:
  /* 005C */ bool m_bOK;
  /* 0060 */ N3MessageQueue m_MessageQueue;

public:
  virtual ~CZsvrMgr();
  virtual void Receive(const unsigned int in_Msg, const unsigned int in_wParam, const unsigned int in_lParam);
};

static_assert(sizeof(CZsvrMgr) == 0x98, "");
