#pragma once

#include "RagnarokServer/shared/N2System/DBLog/N2DBLogThread.h"

class CZSVRStatisticLog : public N2DBLog {
public:
  /* 0008 */ long m_time;
  /* 000C */ int unknown_000C;
  /* 0010 */ int unknown_0010;
  /* 0014 */ int unknown_0014;
  /* 0018 */ int unknown_0018;
  /* 001C */ int unknown_001C;
  /* 0020 */ int unknown_0020;

  CZSVRStatisticLog(long time, int value000C, int value0010, int value0014, int value0018, int value001C, int value0020);
  virtual bool Process(N2ODBCCtrl& in_ODBCCtrl);
  virtual ~CZSVRStatisticLog();
};

static_assert(sizeof(CZSVRStatisticLog) == 0x24, "");
