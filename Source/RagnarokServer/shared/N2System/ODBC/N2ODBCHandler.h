#pragma once

#include <windows.h>
#include <sql.h>
#include <sqlext.h>
#include <string>

class N2ODBCCtrl;

class N2ODBCHandler {
public:
  /* 0004 */ bool m_bOK;
  /* 0008 */ N2ODBCCtrl* m_vcODBCCtrl;
  /* 000C */ SQLHSTMT m_hStmt;

  N2ODBCHandler(N2ODBCCtrl& in_ODBCCtrl);
  virtual ~N2ODBCHandler();

  SQLRETURN fn_01921(SQLUSMALLINT in_ParameterNumber, SQLSMALLINT in_InputOutputType, SQLSMALLINT in_ValueType, SQLSMALLINT in_ParameterType,
                     SQLULEN in_ColumnSize, SQLSMALLINT in_DecimalDigits, SQLPOINTER in_ParameterValue, SQLLEN in_BufferLength, SQLLEN* in_StrLen_or_Ind);
  SQLRETURN fn_01922(std::string in_Query);
  void fn_01925(const char* in_pSourceFileName, int in_SourceLineNum, const char* in_pMessage);

private:
  bool fn_01924();
};

static_assert(sizeof(N2ODBCHandler) == 0x10, "");
