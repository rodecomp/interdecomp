#pragma once

#include <windows.h>
#include <sqlext.h>
#include <string>

#include "RagnarokServer/shared/N3ODBCCtrl.h"

class N3ODBCHandler {
public:
  /* 0004 */ bool m_bOK;
  /* 0008 */ N3ODBCCtrl* m_vcODBCCtrl;
  /* 000C */ SQLHSTMT m_hStmt;

  N3ODBCHandler(N3ODBCCtrl& in_ODBCCtrl);
  virtual ~N3ODBCHandler();

  SQLRETURN BindCol(SQLUSMALLINT in_ColumnNumber, SQLSMALLINT in_TargetType, SQLPOINTER in_TargetValue, SQLLEN in_BufferLength, SQLLEN* out_StrLen_or_Ind);
  SQLRETURN BindParameter(SQLUSMALLINT in_ParameterNumber, SQLSMALLINT in_InputOutputType, SQLSMALLINT in_ValueType, SQLSMALLINT in_ParameterType,
                          SQLULEN in_ColumnSize, SQLSMALLINT in_DecimalDigits, SQLPOINTER in_ParameterValue, SQLLEN in_BufferLength,
                          SQLLEN* in_StrLen_or_Ind);
  SQLRETURN ExecDirect(std::string in_Query);
  SQLRETURN Fetch();
  void fn_01925(const char* file, int line, const char* message);
  void OutputErrorString(const char* in_pSourceFileName, const int in_SourceLineNum, const char* in_pMessage);

private:
  bool Init();
};

static_assert(sizeof(N3ODBCHandler) == 0x10, "");
