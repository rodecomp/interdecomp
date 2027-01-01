#include "RagnarokServer/shared/NSF_nexus_server_framework/ODBC_open_database_connectivity/NODBCSessionObject.h"

#include <stdio.h>

#include "RagnarokServer/shared/NCriticalErrorLog.h"

// OFFSET: 0x0046305B
// FUNCTION: fn_03257
NODBCSessionObject::NODBCSessionObject(std::string in_Name, std::string in_ConnectStr) : m_Name(in_Name), m_ConnectStr(in_ConnectStr) {
  m_bOK = false;
  if (this->Init())
    m_bOK = true;
}

// OFFSET: 0x004630DD
// FUNCTION: fn_03258
NODBCSessionObject::~NODBCSessionObject() {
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

// OFFSET: 0x0046318B
// FUNCTION: fn_03260
bool NODBCSessionObject::Connect() {
  SQLRETURN ret = SQLAllocHandle(SQL_HANDLE_DBC, m_hEnv, &m_hDbc);
  if (SQL_SUCCESS != ret && SQL_SUCCESS_WITH_INFO != ret)
    return false;

  char connectStr[1024] = {0};
  _snprintf_s(connectStr, sizeof(connectStr), _TRUNCATE, "%s", m_ConnectStr.c_str());

  SQLCHAR outConnectStr[1024] = {0};
  ret = SQLDriverConnectA(m_hDbc, NULL, (SQLCHAR*)connectStr, SQL_NTS, outConnectStr, sizeof(outConnectStr), NULL, SQL_DRIVER_NOPROMPT);
  if (ret != SQL_SUCCESS && ret != SQL_SUCCESS_WITH_INFO) {
    NCriticalErrorLog::GetObj()->WriteFmt(
      "d:\\taiwan\\20200323(episode171)\\ragnarokserver\\shared\\nsf(nexus server framework)\\odbc(open database connectivity)\\nodbcsessionobject.cpp", 85,
      "%s", MaskODBCConnectionPassword(connectStr).c_str()
    );

    SQLCHAR sqlState[64] = {0};
    SQLCHAR message[1024] = {0};
    SQLINTEGER nativeError = 0;
    for (int i = 1; i < 10; ++i) {
      SQLRETURN diag = SQLGetDiagRecA(SQL_HANDLE_DBC, m_hDbc, i, sqlState, &nativeError, message, sizeof(message), NULL);
      if (SQL_SUCCESS != diag && SQL_SUCCESS_WITH_INFO != diag)
        break;
      NCriticalErrorLog::GetObj()->WriteFmtAlways(
        "d:\\taiwan\\20200323(episode171)\\ragnarokserver\\shared\\nsf(nexus server framework)\\odbc(open database connectivity)\\nodbcsessionobject.cpp", 94,
        "%s, %d, %s, %d", sqlState, nativeError, message, sizeof(message)
      );
    }
    SQLFreeHandle(SQL_HANDLE_DBC, m_hDbc);
    m_hDbc = SQL_NULL_HDBC;
    return false;
  }

  return true;
}

// OFFSET: 0x0046334D
// FUNCTION: fn_03261
void NODBCSessionObject::Disconnect() {
  if (m_hDbc != SQL_NULL_HDBC) {
    SQLDisconnect(m_hDbc);
    SQLFreeHandle(SQL_HANDLE_DBC, m_hDbc);
    m_hDbc = SQL_NULL_HDBC;
  }
}

// OFFSET: 0x0046336E
// FUNCTION: fn_03262
bool NODBCSessionObject::Init() {
  m_hEnv = SQL_NULL_HENV;
  m_hDbc = SQL_NULL_HDBC;

  SQLRETURN ret = SQLAllocHandle(SQL_HANDLE_ENV, SQL_NULL_HANDLE, &m_hEnv);
  if (SQL_SUCCESS != ret && SQL_SUCCESS_WITH_INFO != ret)
    return false;

  ret = SQLSetEnvAttr(m_hEnv, SQL_ATTR_ODBC_VERSION, (SQLPOINTER)SQL_OV_ODBC3, SQL_IS_INTEGER);
  if (SQL_SUCCESS != ret && SQL_SUCCESS_WITH_INFO != ret)
    return false;

  return true;
}

// OFFSET: 0x004633BC
// FUNCTION: fn_03263
bool NODBCSessionObject::isConnect() const {
  return m_hDbc != SQL_NULL_HDBC;
}

// OFFSET: 0x004633C4
// FUNCTION: fn_03264
bool NODBCSessionObject::isOK() const {
  return m_bOK;
}
