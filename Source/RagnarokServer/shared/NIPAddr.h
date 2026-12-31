#pragma once

#include <string>

class NIPAddr {
public:
  /* 0004 */ unsigned long m_IPAddr;

  NIPAddr(const unsigned long in_IPAddr);
  NIPAddr(std::string in_IPAddr);
  virtual ~NIPAddr();

  void Set(std::string in_IPAddr);
  // INLINED
  unsigned long GetIPAddr() const {
    return m_IPAddr;
  }
};
