#pragma once

#include <windows.h>
#include <list>
#include <utility>

#include "RagnarokServer/shared/NSF_nexus_server_framework/AsyncWork/NAsyncWorkPtr.h"

class NAsyncWorkResponseQueue {
private:
  /* 0004 */ std::list<NAsyncWorkPtr> m_WorkList;
  /* 000C */ CRITICAL_SECTION m_CS;
  /* 0024 */ bool m_bOK;

public:
  NAsyncWorkResponseQueue();
  virtual ~NAsyncWorkResponseQueue();

  // INLINED
  bool isOK() const {
    return m_bOK;
  }
  std::pair<bool, NAsyncWorkPtr> Pop();
  void PushBack(const NAsyncWorkPtr& in_Work);
};

static_assert(sizeof(NAsyncWorkResponseQueue) == 0x28, "");
