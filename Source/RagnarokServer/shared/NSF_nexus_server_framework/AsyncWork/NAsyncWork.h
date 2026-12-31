#pragma once

#include <string>

class NRecycleObject {
public:
  /* 0004 */ std::string m_name;

  virtual void Reset() = 0;
  virtual ~NRecycleObject();

  std::string fn_00205() const;
};

class NAsyncWork : public NRecycleObject {
private:
  /* 0020 */ unsigned long long m_Key;

public:
  virtual bool Process();
  virtual void fn_00038();

  // INLINED
  unsigned long long GetKey() const {
    return m_Key;
  }
};

static_assert(sizeof(NAsyncWork) == 0x28, "");
