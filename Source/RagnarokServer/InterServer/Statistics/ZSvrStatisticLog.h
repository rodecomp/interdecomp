#pragma once

#include "RagnarokServer/shared/N2System/DBLog/N2DBLogThread.h"

class CZSVRStatisticLog : public N2DBLog {
public:
  /* 0008 */ long m_time;
  /* 000C */ int m_zsid;
  /* 0010 */ int m_playerCount;
  /* 0014 */ int m_npcCount;
  /* 0018 */ int m_usedMemoryKBytes;
  /* 001C */ int m_mapCount;
  /* 0020 */ int m_instantMapCount;

  CZSVRStatisticLog(long time, int zsid, int playerCount, int npcCount, int usedMemoryKBytes, int mapCount, int instantMapCount);
  virtual bool Process(N2ODBCCtrl& in_ODBCCtrl);
  virtual ~CZSVRStatisticLog();
};

static_assert(sizeof(CZSVRStatisticLog) == 0x24, "");
