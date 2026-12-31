#pragma once

#include <windows.h>

class CMServerLog {
private:
  static CMServerLog* m_cpSelf;

  /* 0004 */ CRITICAL_SECTION m_CS;
  /* 001C */ bool m_bOK;
  /* 001D */ char m_fileName[260];

public:
  static bool CreateInstance();
  static void DestroyInstance();

  // INLINED
  static CMServerLog* GetObj() {
    return m_cpSelf;
  }

  CMServerLog();
  virtual ~CMServerLog();

  // INLINED
  bool isOK() const {
    return m_bOK;
  }
  void fn_00856(const char* format, ...);
};

static_assert(sizeof(CMServerLog) == 0x124, "");
