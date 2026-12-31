#pragma once

#include <map>
#include <queue>

class N2IDGenerator {
private:
  /* 0004 */ const unsigned short m_MinID;
  /* 0006 */ const unsigned short m_MaxID;
  /* 0008 */ const unsigned short m_Type;
  /* 000C */ std::queue<unsigned long> m_FreeIDQueue;
  /* 0020 */ std::map<unsigned long, bool> m_IDContainer;
  /* 0028 */ bool m_bOK;

public:
  N2IDGenerator(const unsigned short in_Type, const unsigned short in_MinID, const unsigned short in_MaxID);
  virtual ~N2IDGenerator();

  // INLINED
  bool isOK() const {
    return m_bOK;
  }
};

static_assert(sizeof(N2IDGenerator) == 0x2C, "");
