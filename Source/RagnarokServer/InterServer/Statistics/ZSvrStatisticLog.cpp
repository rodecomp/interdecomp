#include "RagnarokServer/InterServer/Statistics/ZSvrStatisticLog.h"
#include <windows.h>
#include <sql.h>
#include <sqlext.h>
#include <string>

#include "RagnarokServer/shared/N2System/ODBC/N2ODBCHandler.h"
#include "RagnarokServer/shared/TimeValue.h"

// OFFSET: 0x0043549E
// FUNCTION: fn_01795
CZSVRStatisticLog::CZSVRStatisticLog(long time, int value000C, int value0010, int value0014, int value0018, int value001C, int value0020)
    : m_time(time),
      unknown_000C(value000C),
      unknown_0010(value0010),
      unknown_0014(value0014),
      unknown_0018(value0018),
      unknown_001C(value001C),
      unknown_0020(value0020) {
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
  SQL_TIMESTAMP_STRUCT timestamp = TimeValue(m_time).fn_02625();
  SQLLEN timeIndicator = sizeof(timestamp);
  handler.fn_01921(1, SQL_PARAM_INPUT, SQL_C_TYPE_TIMESTAMP, SQL_TYPE_TIMESTAMP, 22, 0, &timestamp, sizeof(timestamp), &timeIndicator);
  handler.fn_01921(2, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &unknown_000C, 0, &indicator);
  handler.fn_01921(3, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &unknown_0010, 0, &indicator);
  handler.fn_01921(4, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &unknown_0014, 0, &indicator);
  handler.fn_01921(5, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &unknown_0018, 0, &indicator);
  handler.fn_01921(6, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &unknown_001C, 0, &indicator);
  handler.fn_01921(7, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &unknown_0020, 0, &indicator);

  SQLRETURN result = handler.fn_01922("{call usp_szvrstatistic_add_r2( ?, ?, ?, ?, ?, ?, ?)}");
  if (SQL_SUCCESS != result && SQL_SUCCESS_WITH_INFO != result) {
    handler.fn_01925("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\interserver\\statistics\\zsvrstatisticlog.cpp", 58, NULL);
    return false;
  }
  return true;
}
