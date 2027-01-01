#pragma once

#include <string>
#include "RagnarokServer/shared/NRecycleObject.h"

class NAsyncWork : public NRecycleObject {
protected:
  /* 0020 */ unsigned long long m_Key;

public:
  NAsyncWork(const std::string in_Name);
  // OFFSET: 0x00429717
  // FUNCTION: fn_01365
  virtual ~NAsyncWork() {
  }
  // OFFSET: 0x004299A2
  // FUNCTION: fn_01373
  virtual bool Process() {
    return false;
  }
  virtual void OnComplete();

  // INLINED
  unsigned long long GetKey() const {
    return m_Key;
  }
};

static_assert(sizeof(NAsyncWork) == 0x28, "");
