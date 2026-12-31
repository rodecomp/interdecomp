#pragma once

#include <map>

class CExpParameter {
public:
  /* 0004 */ std::map<short, int> m_guildExpTable;

  CExpParameter();
  virtual ~CExpParameter();

  int GetGuildNextExp(short level);
};

static_assert(sizeof(CExpParameter) == 0x0C, "");
