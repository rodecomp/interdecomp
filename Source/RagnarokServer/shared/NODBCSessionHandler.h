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

  SQLRETURN BindCol(SQLUSMALLINT in_ColumnNumber, SQLSMALLINT in_TargetType, SQLPOINTER in_TargetValue, SQLLEN in_BufferLength, SQLLEN* out_StrLen_or_Ind);
  SQLRETURN BindParameter(SQLUSMALLINT in_ParameterNumber, SQLSMALLINT in_InputOutputType, SQLSMALLINT in_ValueType, SQLSMALLINT in_ParameterType,
                          SQLULEN in_ColumnSize, SQLSMALLINT in_DecimalDigits, SQLPOINTER in_ParameterValue, SQLLEN in_BufferLength,
                          SQLLEN* in_StrLen_or_Ind);
  SQLRETURN ExecDirect(std::string in_Query);
  SQLRETURN Fetch();
  void Disconnect();
  std::string GetErrorString();
  SQLRETURN MoreResults();
  void OutputErrorString(const char* in_pSourceFileName, int in_SourceLineNum, const char* in_pText);
};
