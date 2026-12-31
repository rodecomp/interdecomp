#pragma once

#include <string>

class NAsyncWork;
class NRecycleObjectPoolMgr;

class NAsyncWorkPtr {
private:
  /* 0004 */ mutable NRecycleObjectPoolMgr* m_cpPool;
  /* 0008 */ mutable NAsyncWork* m_cpWork;

public:
  NAsyncWorkPtr(NRecycleObjectPoolMgr* in_cpPool, std::string in_Name);
  NAsyncWorkPtr(const NAsyncWorkPtr& in_Work);
  virtual ~NAsyncWorkPtr();

  // INLINED
  NAsyncWork* Get() const {
    return m_cpWork;
  }
};

static_assert(sizeof(NAsyncWorkPtr) == 0x0C, "");
