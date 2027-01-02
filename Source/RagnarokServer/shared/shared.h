#pragma once

#include "RagnarokServer/shared/NFileLog.h"

class NTraceLog : public NFileLog {
private:
  static NTraceLog* m_cpSelf;
  /* 0834 */ bool m_bOK;

public:
  static bool CreateInstance();
  static void DestroyInstance();
  // INLINED
  static NTraceLog* GetObj() {
    return m_cpSelf;
  }
  // INLINED
  bool isOK() const {
    return m_bOK;
  }

private:
  NTraceLog();
  virtual ~NTraceLog();
};

static_assert(sizeof(NTraceLog) == 0x838, "");

extern void (*Trace)(const char* in_pFmt, ...);

void TraceO(const char* in_pFmt, ...);
void TraceF(const char* in_pFmt, ...);
void TraceN(const char* in_pFmt, ...);
void InitializeSharedLib(int in_InstallFilter, int in_TraceMode);
