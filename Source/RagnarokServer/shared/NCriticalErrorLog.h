#pragma once

#include "RagnarokServer/shared/NFileLog.h"

class NCriticalErrorLog : public NFileLog {
private:
  static NCriticalErrorLog* m_cpSelf;
  /* 0834 */ bool m_bOK;

public:
  static bool CreateInstance();
  static void DestroyInstance();
  // INLINED
  static NCriticalErrorLog* GetObj() {
    return m_cpSelf;
  }
  // INLINED
  bool isOK() const {
    return m_bOK;
  }

private:
  NCriticalErrorLog();
  virtual ~NCriticalErrorLog();
};

static_assert(sizeof(NCriticalErrorLog) == 0x838, "");
