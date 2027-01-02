#include "RagnarokServer/InterServer/Statistics/ZSvrStatisticLog.h"
#include <windows.h>
#include <sql.h>
#include <sqlext.h>
#include <string>

#include "RagnarokServer/shared/N2System/ODBC/N2ODBCHandler.h"
#include "RagnarokServer/shared/TimeValue.h"

// OFFSET: 0x0043549E
// FUNCTION: fn_01795
CZSVRStatisticLog::CZSVRStatisticLog(long time, int zsid, int playerCount, int npcCount, int usedMemoryKBytes, int mapCount, int instantMapCount)
    : m_time(time),
      m_zsid(zsid),
      m_playerCount(playerCount),
      m_npcCount(npcCount),
      m_usedMemoryKBytes(usedMemoryKBytes),
      m_mapCount(mapCount),
      m_instantMapCount(instantMapCount) {
}

// OFFSET: 0x004354F6
// FUNCTION: fn_01796
CZSVRStatisticLog::~CZSVRStatisticLog() {
}

// OFFSET: 0x0043555A
// FUNCTION: fn_01798
bool CZSVRStatisticLog::Process(N2ODBCCtrl& in_ODBCCtrl) {
  N2ODBCHandler handler(in_ODBCCtrl);
  SQLLEN indicator = 0;
  SQL_TIMESTAMP_STRUCT timestamp = TimeValue(m_time);
  SQLLEN timeIndicator = sizeof(timestamp);
  handler.BindParameter(1, SQL_PARAM_INPUT, SQL_C_TYPE_TIMESTAMP, SQL_TYPE_TIMESTAMP, 22, 0, &timestamp, sizeof(timestamp), &timeIndicator);
  handler.BindParameter(2, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &m_zsid, 0, &indicator);
  handler.BindParameter(3, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &m_playerCount, 0, &indicator);
  handler.BindParameter(4, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &m_npcCount, 0, &indicator);
  handler.BindParameter(5, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &m_usedMemoryKBytes, 0, &indicator);
  handler.BindParameter(6, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &m_mapCount, 0, &indicator);
  handler.BindParameter(7, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &m_instantMapCount, 0, &indicator);

  SQLRETURN result = handler.ExecDirect("{call usp_szvrstatistic_add_r2( ?, ?, ?, ?, ?, ?, ?)}");
  if (SQL_SUCCESS != result && SQL_SUCCESS_WITH_INFO != result) {
    handler.OutputErrorString("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\interserver\\statistics\\zsvrstatisticlog.cpp", 58, NULL);
    return false;
  }
  return true;
}
