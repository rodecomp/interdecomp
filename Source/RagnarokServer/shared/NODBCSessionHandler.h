#pragma once

#include <string>
#include <windows.h>
#include <sql.h>
#include <sqlext.h>

class NODBCSessionObject;

class NODBCSessionHandler {
public:
  /* 0004 */ bool m_isReady;
  /* 0008 */ NODBCSessionObject* m_session;
  /* 000C */ SQLHSTMT m_statement;

  NODBCSessionHandler(std::string in_Name);
  virtual ~NODBCSessionHandler();

  void Disconnect();
  std::string GetErrorString();
  SQLRETURN MoreResults();
  void OutputErrorString(const char* in_pSourceFileName, int in_SourceLineNum, const char* in_pText);
};
