#include "RagnarokServer/shared/N3ODBCHandler.h"

// OFFSET: 0x00437ECF
// FUNCTION: fn_01917
N3ODBCHandler::N3ODBCHandler(N3ODBCCtrl& in_ODBCCtrl) : m_vcODBCCtrl(&in_ODBCCtrl), m_hStmt(SQL_NULL_HSTMT) {
  this->m_bOK = false;
  if (this->Init()) {
    this->m_bOK = true;
  }
}

// OFFSET: 0x00437EFD
// FUNCTION: fn_01918
N3ODBCHandler::~N3ODBCHandler() {
  if (this->m_hStmt != SQL_NULL_HSTMT) {
    SQLCloseCursor(this->m_hStmt);
    SQLFreeHandle(SQL_HANDLE_STMT, this->m_hStmt);
    this->m_hStmt = SQL_NULL_HSTMT;
  }
}

// OFFSET: 0x00437F74
// FUNCTION: fn_01920
SQLRETURN N3ODBCHandler::BindCol(SQLUSMALLINT in_ColumnNumber, SQLSMALLINT in_TargetType, SQLPOINTER in_TargetValue, SQLLEN in_BufferLength,
                                 SQLLEN* out_StrLen_or_Ind) {
  return SQLBindCol(this->m_hStmt, in_ColumnNumber, in_TargetType, in_TargetValue, in_BufferLength, out_StrLen_or_Ind);
}

// OFFSET: 0x00437F92
// FUNCTION: fn_01921
SQLRETURN N3ODBCHandler::BindParameter(SQLUSMALLINT in_ParameterNumber, SQLSMALLINT in_InputOutputType, SQLSMALLINT in_ValueType,
                                       SQLSMALLINT in_ParameterType, SQLULEN in_ColumnSize, SQLSMALLINT in_DecimalDigits, SQLPOINTER in_ParameterValue,
                                       SQLLEN in_BufferLength, SQLLEN* in_StrLen_or_Ind) {
  return SQLBindParameter(this->m_hStmt, in_ParameterNumber, in_InputOutputType, in_ValueType, in_ParameterType, in_ColumnSize, in_DecimalDigits,
                          in_ParameterValue, in_BufferLength, in_StrLen_or_Ind);
}

// OFFSET: 0x00437FBC
// FUNCTION: fn_01922
SQLRETURN N3ODBCHandler::ExecDirect(std::string in_Query) {
  return SQLExecDirect(this->m_hStmt, (SQLCHAR*)in_Query.c_str(), SQL_NTS);
}

// OFFSET: 0x00437FFC
// FUNCTION: fn_01923
SQLRETURN N3ODBCHandler::Fetch() {
  return SQLFetch(this->m_hStmt);
}

// OFFSET: 0x00438005
// FUNCTION: fn_01924
bool N3ODBCHandler::Init() {
  SQLRETURN result = SQLAllocHandle(SQL_HANDLE_STMT, (SQLHDBC)*this->m_vcODBCCtrl, &this->m_hStmt);
  if (SQL_SUCCESS != result && SQL_SUCCESS_WITH_INFO != result) {
    return false;
  }
  return true;
}

// OFFSET: 0x0043802F
// FUNCTION: fn_01925
void N3ODBCHandler::OutputErrorString(const char* in_pSourceFileName, const int in_SourceLineNum, const char* in_pMessage) {
  m_vcODBCCtrl->OutputErrorString(SQL_HANDLE_STMT, m_hStmt, in_pSourceFileName, in_SourceLineNum, in_pMessage);
}
