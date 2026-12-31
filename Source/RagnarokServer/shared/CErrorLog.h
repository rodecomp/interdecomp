#pragma once

#include <windows.h>

class CErrorLog {
private:
  /* 0004 */ CRITICAL_SECTION m_CS;

public:
  CErrorLog();
  virtual ~CErrorLog();

  void fn_02619(const char* ip);
};

static_assert(sizeof(CErrorLog) == 0x1C, "");
