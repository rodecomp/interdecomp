#include <string>
#include <windows.h>
#include <sql.h>
#include <sqlext.h>

class N2ODBCCtrl;

class N2ODBCHandler {
public:
  /* 0004 */ bool m_bOK;
  /* 0008 */ N2ODBCCtrl* m_vcODBCCtrl;
  /* 000C */ SQLHSTMT m_hStmt;

  N2ODBCHandler(N2ODBCCtrl& in_ODBCCtrl);
  virtual ~N2ODBCHandler();

  SQLRETURN fn_01921(SQLUSMALLINT in_ParameterNumber, SQLSMALLINT in_InputOutputType, SQLSMALLINT in_ValueType, SQLSMALLINT in_ParameterType,
                     SQLULEN in_ColumnSize, SQLSMALLINT in_DecimalDigits, SQLPOINTER in_ParameterValue, SQLLEN in_BufferLength, SQLLEN* in_StrLen_or_Ind);
  SQLRETURN fn_01922(std::string in_Query);
  void fn_01925(const char* in_pSourceFileName, int in_SourceLineNum, const char* in_pMessage);
};

static_assert(sizeof(N2ODBCHandler) == 0x10, "");

class TimeValue {
public:
  /* 0000 */ long m_time;

  TimeValue(long time);
  ~TimeValue();
  SQL_TIMESTAMP_STRUCT fn_02625();
};

class N2DBLog {
public:
  /* 0004 */ bool m_bOK;

  N2DBLog();
  virtual bool Process(N2ODBCCtrl& in_ODBCCtrl) = 0;
  virtual ~N2DBLog();
};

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
