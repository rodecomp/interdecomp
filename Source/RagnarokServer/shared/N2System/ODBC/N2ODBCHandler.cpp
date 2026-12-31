#include "RagnarokServer/shared/N2System/ODBC/N2ODBCHandler.h"

#include "RagnarokServer/shared/N2System/DBLog/N2DBLogThread.h"

// OFFSET: 0x00455FDF
// FUNCTION: fn_02790
N2ODBCHandler::N2ODBCHandler(N2ODBCCtrl& in_ODBCCtrl) : m_vcODBCCtrl(&in_ODBCCtrl), m_hStmt(SQL_NULL_HSTMT) {
  m_bOK = false;
  if (this->Init())
    m_bOK = true;
}

// OFFSET: 0x0045600D
// FUNCTION: fn_02791
N2ODBCHandler::~N2ODBCHandler() {
  if (m_hStmt != SQL_NULL_HSTMT) {
    SQLCloseCursor(m_hStmt);
    SQLFreeHandle(SQL_HANDLE_STMT, m_hStmt);
    m_hStmt = SQL_NULL_HSTMT;
  }
}

// FOLDED: fn_01921
SQLRETURN N2ODBCHandler::BindParameter(SQLUSMALLINT in_ParameterNumber, SQLSMALLINT in_InputOutputType, SQLSMALLINT in_ValueType,
                                       SQLSMALLINT in_ParameterType, SQLULEN in_ColumnSize, SQLSMALLINT in_DecimalDigits, SQLPOINTER in_ParameterValue,
                                       SQLLEN in_BufferLength, SQLLEN* in_StrLen_or_Ind) {
  return SQLBindParameter(m_hStmt, in_ParameterNumber, in_InputOutputType, in_ValueType, in_ParameterType, in_ColumnSize, in_DecimalDigits,
                          in_ParameterValue, in_BufferLength, in_StrLen_or_Ind);
}

// FOLDED: fn_01922
SQLRETURN N2ODBCHandler::ExecDirect(std::string in_Query) {
  return SQLExecDirect(m_hStmt, (SQLCHAR*)in_Query.c_str(), SQL_NTS);
}

// FOLDED: fn_01924
bool N2ODBCHandler::Init() {
  SQLRETURN result = SQLAllocHandle(SQL_HANDLE_STMT, (SQLHDBC)*m_vcODBCCtrl, &m_hStmt);
  if (SQL_SUCCESS != result && SQL_SUCCESS_WITH_INFO != result) {
    return false;
  }
  return true;
}

// FOLDED: fn_01925
void N2ODBCHandler::OutputErrorString(const char* in_pSourceFileName, int in_SourceLineNum, const char* in_pMessage) {
  m_vcODBCCtrl->OutputErrorString(SQL_HANDLE_STMT, m_hStmt, in_pSourceFileName, in_SourceLineNum, in_pMessage);
}
