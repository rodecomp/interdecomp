#pragma once

#include <map>
#include <string>

#include "RagnarokServer/shared/N2System/DBLog/N2DBLogThread.h"

class CMAPStatisticLog : public N2DBLog {
public:
  /* 0008 */ long m_time;
  /* 000C */ int m_zsid;
  /* 0010 */ std::map<std::string, int> m_mapPlayerCounts;

  CMAPStatisticLog(long time, int zsid, const std::map<std::string, int>& mapPlayerCounts);
  virtual bool Process(N2ODBCCtrl& in_ODBCCtrl);
  virtual ~CMAPStatisticLog();
};

static_assert(sizeof(CMAPStatisticLog) == 0x18, "");
