#include "RagnarokServer/shared/N3ODBCCtrl.h"

#include "RagnarokServer/shared/NCriticalErrorLog.h"

// OFFSET: 0x00439F8C
// FUNCTION: fn_01999
N3ODBCCtrl::N3ODBCCtrl() : m_bConnect(false) {
  m_bOK = false;
  if (this->Init())
    m_bOK = true;
}

// OFFSET: 0x00439FAE
// FUNCTION: fn_02000
N3ODBCCtrl::~N3ODBCCtrl() {
  if (m_hDbc != SQL_NULL_HDBC) {
    SQLDisconnect(m_hDbc);
    SQLFreeHandle(SQL_HANDLE_DBC, m_hDbc);
    m_hDbc = SQL_NULL_HDBC;
  }
  if (m_hEnv != SQL_NULL_HENV) {
    SQLFreeHandle(SQL_HANDLE_ENV, m_hEnv);
    m_hEnv = SQL_NULL_HENV;
  }
}

// OFFSET: 0x0043A039
// FUNCTION: fn_02002
bool N3ODBCCtrl::Connect(std::string in_ConnectStr) {
  if (m_bConnect == true)
    return false;

  SQLRETURN ret = SQLAllocHandle(SQL_HANDLE_DBC, m_hEnv, &m_hDbc);
  if (SQL_SUCCESS != ret && SQL_SUCCESS_WITH_INFO != ret)
    return false;

  SQLCHAR outConnectStr[1024] = {0};
  ret = SQLDriverConnectA(m_hDbc, NULL, (SQLCHAR*)in_ConnectStr.c_str(), SQL_NTS, outConnectStr, sizeof(outConnectStr), NULL, SQL_DRIVER_NOPROMPT);
  if (ret != SQL_SUCCESS && ret != SQL_SUCCESS_WITH_INFO) {
    SQLCHAR sqlState[64] = {0};
    SQLCHAR message[1024] = {0};
    SQLINTEGER nativeError = 0;
    for (int i = 1; i < 10; ++i) {
      SQLRETURN diag = SQLGetDiagRecA(SQL_HANDLE_DBC, m_hDbc, i, sqlState, &nativeError, message, sizeof(message), NULL);
      if (SQL_SUCCESS != diag && SQL_SUCCESS_WITH_INFO != diag)
        break;
      Sleep(0);
    }
    SQLFreeHandle(SQL_HANDLE_DBC, m_hDbc);
    m_hDbc = SQL_NULL_HDBC;
    return false;
  }

  m_bConnect = true;
  return true;
}

// OFFSET: 0x0043A161
// FUNCTION: fn_02003
void N3ODBCCtrl::Disconnect() {
  if (m_hDbc != SQL_NULL_HDBC) {
    SQLDisconnect(m_hDbc);
    SQLFreeHandle(SQL_HANDLE_DBC, m_hDbc);
    m_hDbc = SQL_NULL_HDBC;
  }
  m_bConnect = false;
}

// OFFSET: 0x0043A186
// FUNCTION: fn_02004
bool N3ODBCCtrl::Init() {
  m_hEnv = SQL_NULL_HENV;
  m_hDbc = SQL_NULL_HDBC;

  SQLRETURN ret = SQLAllocHandle(SQL_HANDLE_ENV, SQL_NULL_HANDLE, &m_hEnv);
  if (SQL_SUCCESS != ret && SQL_SUCCESS_WITH_INFO != ret)
    return false;

  ret = SQLSetEnvAttr(m_hEnv, SQL_ATTR_ODBC_VERSION, (SQLPOINTER)SQL_OV_ODBC3, SQL_IS_INTEGER);
  if (SQL_SUCCESS != ret && SQL_SUCCESS_WITH_INFO != ret)
    return false;

  m_bConnect = false;
  return true;
}

// OFFSET: 0x0043A1DB
// FUNCTION: fn_02005
void N3ODBCCtrl::OutputErrorString(
  const SQLSMALLINT in_HandleType, const SQLHANDLE in_Handle, const char* in_pSourceFileName, const int in_SourceLineNum, const char* in_pMessage
) {
  if (in_Handle == NULL)
    return;

  SQLCHAR sqlState[64] = {0};
  SQLCHAR message[1024] = {0};
  SQLINTEGER nativeError = 0;
  const SQLSMALLINT messageLen = sizeof(message);
  for (int i = 1; i < 10; ++i) {
    SQLRETURN ret = SQLGetDiagRecA(in_HandleType, in_Handle, i, sqlState, &nativeError, message, messageLen, NULL);
    if (SQL_SUCCESS != ret && SQL_SUCCESS_WITH_INFO != ret)
      break;
    NCriticalErrorLog::GetObj()->WriteFmt(in_pSourceFileName, in_SourceLineNum, "%s, %d, %s, %d", sqlState, nativeError, message, messageLen);
  }
}
