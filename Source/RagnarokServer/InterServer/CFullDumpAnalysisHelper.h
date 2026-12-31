#pragma once

#include <time.h>

class CFullDumpAnalysisHelper {
private:
  /* 0008 */ bool m_bOK;
  /* 000C */ int unknown_000C;
  /* 0010 */ tm m_LocalTime;
  /* 0038 */ time_t m_Time;
  /* 0040 */ unsigned long m_ProcessThreadID;

public:
  CFullDumpAnalysisHelper();
  virtual ~CFullDumpAnalysisHelper();

  void fn_00304();
};

static_assert(sizeof(CFullDumpAnalysisHelper) == 0x48, "");
