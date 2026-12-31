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
