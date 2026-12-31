#pragma once

#include <string>
#include <windows.h>
#include <sql.h>
#include <sqlext.h>

class NODBCSessionHandler {
public:
  /* 0004 */ bool m_isReady;
  /* 0008 */ void* m_session;
  /* 000C */ SQLHSTMT m_statement;

  virtual ~NODBCSessionHandler();

  std::string GetErrorString();
  SQLRETURN MoreResults();
};
