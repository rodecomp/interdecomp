#pragma once

#include <map>
#include <string>

#include "RagnarokServer/shared/N2System/DBLog/N2DBLogThread.h"

class CMAPStatisticLog : public N2DBLog {
public:
  /* 0008 */ long m_time;
  /* 000C */ int unknown_000C;
  /* 0010 */ std::map<std::string, int> unknown_0010;

  CMAPStatisticLog(long time, int value000C, const std::map<std::string, int>& value0010);
  virtual bool Process(N2ODBCCtrl& in_ODBCCtrl);
  virtual ~CMAPStatisticLog();
};

static_assert(sizeof(CMAPStatisticLog) == 0x18, "");
