#include "RagnarokServer/shared/NODBCSessionHandler.h"
#include <cstring>
#include "RagnarokServer/shared/NCriticalErrorLog.h"
#include "RagnarokServer/shared/NSF_nexus_server_framework/ODBC_open_database_connectivity/NODBCSessionMgr.h"
#include "RagnarokServer/shared/NSF_nexus_server_framework/ODBC_open_database_connectivity/NODBCSessionObject.h"

// OFFSET: 0x0043ECD9
// FUNCTION: fn_02257
NODBCSessionHandler::NODBCSessionHandler(std::string in_Name) : m_session(NULL), m_statement(SQL_NULL_HSTMT) {
  this->m_isReady = false;
  this->m_session = NODBCSessionMgr::GetObj()->GetSession(in_Name);
  if (this->m_session != NULL) {
    SQLRETURN result = SQLAllocHandle(SQL_HANDLE_STMT, this->m_session->GetDBC(), &this->m_statement);
    if (SQL_SUCCESS != result && SQL_SUCCESS_WITH_INFO != result) {
      return;
    }
  }
  this->m_isReady = true;
}

// OFFSET: 0x0043ED68
// FUNCTION: fn_02258
NODBCSessionHandler::~NODBCSessionHandler() {
  if (this->m_statement != SQL_NULL_HSTMT) {
    SQLCloseCursor(this->m_statement);
    SQLFreeHandle(SQL_HANDLE_STMT, this->m_statement);
    this->m_statement = SQL_NULL_HSTMT;
  }
  if (this->m_session != NULL) {
    NODBCSessionMgr::GetObj()->ReturnSession(this->m_session);
    this->m_session = NULL;
  }
}

// FOLDED: fn_01920
SQLRETURN NODBCSessionHandler::BindCol(SQLUSMALLINT in_ColumnNumber, SQLSMALLINT in_TargetType, SQLPOINTER in_TargetValue, SQLLEN in_BufferLength,
                                       SQLLEN* out_StrLen_or_Ind) {
  return SQLBindCol(this->m_statement, in_ColumnNumber, in_TargetType, in_TargetValue, in_BufferLength, out_StrLen_or_Ind);
}

// FOLDED: fn_01921
SQLRETURN NODBCSessionHandler::BindParameter(SQLUSMALLINT in_ParameterNumber, SQLSMALLINT in_InputOutputType, SQLSMALLINT in_ValueType,
                                             SQLSMALLINT in_ParameterType, SQLULEN in_ColumnSize, SQLSMALLINT in_DecimalDigits, SQLPOINTER in_ParameterValue,
                                             SQLLEN in_BufferLength, SQLLEN* in_StrLen_or_Ind) {
  return SQLBindParameter(this->m_statement, in_ParameterNumber, in_InputOutputType, in_ValueType, in_ParameterType, in_ColumnSize, in_DecimalDigits,
                          in_ParameterValue, in_BufferLength, in_StrLen_or_Ind);
}

// FOLDED: fn_01922
SQLRETURN NODBCSessionHandler::ExecDirect(std::string in_Query) {
  return SQLExecDirect(this->m_statement, (SQLCHAR*)in_Query.c_str(), SQL_NTS);
}

// FOLDED: fn_01923
SQLRETURN NODBCSessionHandler::Fetch() {
  return SQLFetch(this->m_statement);
}

// OFFSET: 0x0043EDF7
// FUNCTION: fn_02260
void NODBCSessionHandler::Disconnect() {
  if (this->m_statement != SQL_NULL_HSTMT) {
    SQLCloseCursor(this->m_statement);
    SQLFreeHandle(SQL_HANDLE_STMT, this->m_statement);
    this->m_statement = SQL_NULL_HSTMT;
  }
  if (this->m_session != NULL) {
    this->m_session->Disconnect();
  }
}

// OFFSET: 0x0043EE23
// FUNCTION: fn_02261
std::string NODBCSessionHandler::GetErrorString() {
  if (this->m_statement == NULL) {
    return "odbc statement handler null";
  }

  char state[64];
  char message[1024];
  memset(state, 0, sizeof(state));
  memset(message, 0, sizeof(message));
  SQLINTEGER nativeError = 0;
  std::string errorString;

  for (int i = 1; i < 10; ++i) {
    SQLRETURN result = SQLGetDiagRecA(SQL_HANDLE_STMT, this->m_statement, i, reinterpret_cast<SQLCHAR*>(state), &nativeError,
                                      reinterpret_cast<SQLCHAR*>(message), sizeof(message), NULL);
    if (SQL_SUCCESS != result && SQL_SUCCESS_WITH_INFO != result) {
      break;
    }

    errorString += std::string(message);
  }

  return errorString.empty() ? "unknown" : errorString;
}

// OFFSET: 0x0043F009
// FUNCTION: fn_02262
SQLRETURN NODBCSessionHandler::MoreResults() {
  return SQLMoreResults(this->m_statement);
}

// OFFSET: 0x0043F012
// FUNCTION: fn_02263
void NODBCSessionHandler::OutputErrorString(const char* in_pSourceFileName, int in_SourceLineNum, const char* in_pText) {
  if (strrchr(in_pSourceFileName, '\\') != NULL) {
    in_pSourceFileName = strrchr(in_pSourceFileName, '\\');
  }

  if (in_pText != NULL) {
    NCriticalErrorLog::GetObj()->WriteFmt(in_pSourceFileName, in_SourceLineNum, "%s", in_pText);
  }

  if (this->m_statement == SQL_NULL_HSTMT) {
    NCriticalErrorLog::GetObj()->WriteFmt(in_pSourceFileName, in_SourceLineNum, "Statement Handle Not Ready");
    return;
  }

  char state[64];
  char message[1024];
  memset(state, 0, sizeof(state));
  memset(message, 0, sizeof(message));
  SQLINTEGER nativeError = 0;

  for (int i = 1; i < 10; ++i) {
    SQLRETURN result = SQLGetDiagRecA(SQL_HANDLE_STMT, this->m_statement, i, reinterpret_cast<SQLCHAR*>(state), &nativeError,
                                      reinterpret_cast<SQLCHAR*>(message), sizeof(message), NULL);
    if (SQL_SUCCESS != result && SQL_SUCCESS_WITH_INFO != result) {
      break;
    }

    NCriticalErrorLog::GetObj()->WriteFmt(in_pSourceFileName, in_SourceLineNum, "%s, %d, %s, %d", state, nativeError, message, sizeof(message));
  }
}
