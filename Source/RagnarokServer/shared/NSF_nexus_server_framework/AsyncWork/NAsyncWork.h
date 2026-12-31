#pragma once

#include <string>

class NRecycleObject {
public:
  /* 0004 */ std::string m_name;

  virtual void Reset() = 0;
  virtual ~NRecycleObject();
};

class NAsyncWork : public NRecycleObject {
private:
  /* 0020 */ unsigned long long m_Key;

public:
  virtual bool Process();

  // INLINED
  unsigned long long GetKey() const {
    return m_Key;
  }
};

static_assert(sizeof(NAsyncWork) == 0x28, "");
