#pragma once

#include <time.h>

class CFullDumpAnalysisHelper {
private:
  static CFullDumpAnalysisHelper* m_cpSelf;
  /* 0008 */ bool m_bOK;
  /* 000C */ int unknown_000C;
  /* 0010 */ tm m_LocalTime;
  /* 0038 */ time_t m_Time;
  /* 0040 */ unsigned long m_ProcessThreadID;

public:
  CFullDumpAnalysisHelper();
  virtual ~CFullDumpAnalysisHelper();

  static bool CreateInstance();
  static void DestroyInstance();
  // INLINED
  static CFullDumpAnalysisHelper* GetObj() {
    return m_cpSelf;
  }
  // INLINED
  bool isOK() const {
    return m_bOK;
  }
  // INLINED
  void SetProcessThreadID(const unsigned long in_ThreadID) {
    m_ProcessThreadID = in_ThreadID;
  }
  void fn_00304();
};

static_assert(sizeof(CFullDumpAnalysisHelper) == 0x48, "");
