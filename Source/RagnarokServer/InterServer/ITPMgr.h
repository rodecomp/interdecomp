#pragma once

#include <map>
#include <string>
#include <vector>

struct ITPInfo {
  /* 0000 */ unsigned char unknown_0000[0x48];
};

static_assert(sizeof(ITPInfo) == 0x48, "");

class CITPMgr {
public:
  /* 0004 */ std::map<int, ITPInfo*> unknown_0004;
  /* 000C */ std::map<std::string, int> unknown_000C;
  /* 0014 */ std::map<std::string, int> unknown_0014;
  /* 001C */ std::map<int, std::vector<int>> unknown_001C;
  /* 0024 */ std::map<int, int> unknown_0024;
  /* 002C */ std::map<int, std::string> unknown_002C;

  CITPMgr();
  virtual ~CITPMgr();
};

static_assert(sizeof(CITPMgr) == 0x34, "");

extern CITPMgr g_itpMgr;
