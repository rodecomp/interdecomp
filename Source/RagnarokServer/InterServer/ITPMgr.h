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
  /* 0004 */ std::map<int, ITPInfo*> m_itp;
  /* 000C */ std::map<std::string, int> m_itemName;
  /* 0014 */ std::map<std::string, int> m_effect;
  /* 001C */ std::map<int, std::vector<int>> m_combiItem;
  /* 0024 */ std::map<int, int> m_scrollItem;
  /* 002C */ std::map<int, std::string> m_combiItemName;

  CITPMgr();
  virtual ~CITPMgr();
};

static_assert(sizeof(CITPMgr) == 0x34, "");

extern CITPMgr g_itpMgr;
