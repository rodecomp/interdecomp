#pragma once

#include <string>

class NRecycleObject {
public:
  /* 0004 */ std::string m_name;

  NRecycleObject(const std::string in_Name);
  virtual void Reset() = 0;
  // OFFSET: 0x00429766
  // FUNCTION: fn_01366
  virtual ~NRecycleObject() {
  }

  std::string fn_00205() const;
};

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
  virtual void fn_00038();

  // INLINED
  unsigned long long GetKey() const {
    return m_Key;
  }
};

static_assert(sizeof(NAsyncWork) == 0x28, "");
