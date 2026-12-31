#pragma once

#include "RagnarokServer/shared/NFileLog.h"

class CProgrammerSupportLog : public NFileLog {
private:
  static CProgrammerSupportLog* m_cpSelf;
  /* 0834 */ bool m_bOK;

public:
  static bool CreateInstance();
  static void DestroyInstance();
  // INLINED
  static CProgrammerSupportLog* GetObj() {
    return m_cpSelf;
  }
  // INLINED
  bool isOK() const {
    return m_bOK;
  }

private:
  CProgrammerSupportLog();
  virtual ~CProgrammerSupportLog();
};

static_assert(sizeof(CProgrammerSupportLog) == 0x838, "");
