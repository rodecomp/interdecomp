#pragma once

#include <windows.h>
#include <sql.h>
#include <sqlext.h>

#pragma pack(push, 1)
class CODBC {
protected:
  /* 0004 */ SQLHENV m_hEnv;
  /* 0008 */ SQLHDBC m_hDbc;
  /* 000C */ SQLHSTMT m_hStmt;
  /* 0010 */ SQLRETURN unknown_0010;

public:
  CODBC();
  virtual ~CODBC();

  void fn_02631();
};
#pragma pack(pop)

static_assert(sizeof(CODBC) == 0x12, "");
