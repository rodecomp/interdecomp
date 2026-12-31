#include "RagnarokServer/shared/N2System/DBLog/N2DBLogThread.h"

// OFFSET: 0x00456084
// FUNCTION: fn_02793
N2ODBCCtrl::N2ODBCCtrl() : m_bConnect(false) {
  m_bOK = false;
  if (this->fn_02004())
    m_bOK = true;
}

// OFFSET: 0x004560A6
// FUNCTION: fn_02794
N2ODBCCtrl::~N2ODBCCtrl() {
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

// OFFSET: 0x00456131
// FUNCTION: fn_02796
bool N2ODBCCtrl::fn_02796(std::string in_ConnectStr) {
  if (m_bConnect == true)
    return false;

  SQLRETURN ret = SQLAllocHandle(SQL_HANDLE_DBC, m_hEnv, &m_hDbc);
  if (SQL_SUCCESS != ret && SQL_SUCCESS_WITH_INFO != ret)
    return false;

  SQLCHAR outConnectStr[1024] = {0};
  ret = SQLDriverConnectA(m_hDbc, NULL, (SQLCHAR*)in_ConnectStr.c_str(), SQL_NTS, outConnectStr, sizeof(outConnectStr), NULL, SQL_DRIVER_NOPROMPT);
  if (ret != SQL_SUCCESS && ret != SQL_SUCCESS_WITH_INFO) {
    SQLFreeHandle(SQL_HANDLE_DBC, m_hDbc);
    m_hDbc = SQL_NULL_HDBC;
    return false;
  }

  m_bConnect = true;
  return true;
}
