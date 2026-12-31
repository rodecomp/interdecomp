#pragma once

#include <map>

class CExpParameter {
public:
  /* 0004 */ std::map<short, int> m_guildExpTable;

  CExpParameter();
  virtual ~CExpParameter();

  void LoadGuildExp();
  int GetGuildNextExp(short level);
  void fn_00919();
};

static_assert(sizeof(CExpParameter) == 0x0C, "");

extern const char* g_scriptDSN;
