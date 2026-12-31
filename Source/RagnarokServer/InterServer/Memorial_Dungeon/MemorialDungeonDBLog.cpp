#include "RagnarokServer/InterServer/Memorial_Dungeon/MemorialDungeonDBLog.h"

#include "RagnarokServer/shared/N2System/ODBC/N2ODBCHandler.h"

// OFFSET: 0x0042DF15
// FUNCTION: fn_01536
CMemorialDungeonDBLog::CMemorialDungeonDBLog(const int in_Type, const std::string in_MemorialDungeonName, const std::string in_Name,
                                             const unsigned long in_hPartyID, const int in_Value)
    : m_Type(in_Type), m_MemorialDungeonName(in_MemorialDungeonName), m_Name(in_Name), m_hPartyID(in_hPartyID), m_Value(in_Value) {
  m_bOK = true;
}

// OFFSET: 0x0042DFA4
// FUNCTION: fn_01537
CMemorialDungeonDBLog::~CMemorialDungeonDBLog() {
}

// OFFSET: 0x0042E029
// FUNCTION: fn_01539
bool CMemorialDungeonDBLog::Process(N2ODBCCtrl& in_ODBCCtrl) {
  N2ODBCHandler handler(in_ODBCCtrl);
  bool result = false;
  SQLLEN length = 0;
  SQLLEN stringLength = SQL_NTS;
  handler.BindParameter(1, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &m_Type, 0, &length);
  handler.BindParameter(2, SQL_PARAM_INPUT, SQL_C_CHAR, SQL_VARCHAR, 61, 0, (SQLPOINTER)m_MemorialDungeonName.c_str(), 0, &stringLength);
  handler.BindParameter(3, SQL_PARAM_INPUT, SQL_C_CHAR, SQL_VARCHAR, 24, 0, (SQLPOINTER)m_Name.c_str(), 0, &stringLength);
  handler.BindParameter(4, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &m_hPartyID, 0, &length);
  handler.BindParameter(5, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &m_Value, 0, &length);

  SQLRETURN sqlResult = handler.ExecDirect("{call usp_mdungeonlog_add(?, ?, ?, ?, ?)}");
  if (SQL_SUCCESS == sqlResult || SQL_SUCCESS_WITH_INFO == sqlResult) {
    result = true;
  } else {
    handler.OutputErrorString("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\interserver\\memorial dungeon\\memorialdungeondblog.cpp", 51, NULL);
  }
  return result;
}
