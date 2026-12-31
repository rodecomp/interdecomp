#pragma once

#include "RagnarokServer/InterServer/AsyncWork/CAsyncWorkRecycleObjectPoolMgr.h"
#include "RagnarokServer/shared/NSF_nexus_server_framework/AsyncWork/NAsyncWorkMgr.h"
#include "RagnarokServer/shared/NSF_nexus_server_framework/AsyncWork/NAsyncWorkPtr.h"

class CAsyncWorkMgr : public NAsyncWorkMgr {
private:
  static CAsyncWorkMgr* m_cpSelf;

public:
  static bool CreateInstance(int in_ThreadNum);
  static void DestroyInstance();
  // INLINED
  static CAsyncWorkMgr* GetObj() {
    return m_cpSelf;
  }

private:
  /* 0020 */ bool m_bOK;
  /* 0024 */ CAsyncWorkRecycleObjectPoolMgr m_RecycleObjectPoolMgr;

  CAsyncWorkMgr(const unsigned int in_ThreadNum);
  virtual ~CAsyncWorkMgr();

  bool fn_01052();
  void fn_02254(const NAsyncWorkPtr& in_Work);

public:
  // INLINED
  bool isOK() const {
    return m_bOK;
  }
  // INLINED
  CAsyncWorkRecycleObjectPoolMgr* GetRecycleObjectPoolMgr() {
    return &m_RecycleObjectPoolMgr;
  }
  void fn_01406();
};

static_assert(sizeof(CAsyncWorkMgr) == 0x54, "");
