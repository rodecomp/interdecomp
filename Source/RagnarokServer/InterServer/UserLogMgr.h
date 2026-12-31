#pragma once

class CUserLogMgr {
public:
  /* 0004 */ int unknown_0004;

  CUserLogMgr();
  virtual ~CUserLogMgr();
};

static_assert(sizeof(CUserLogMgr) == 8, "");

extern CUserLogMgr g_userLogMgr;
