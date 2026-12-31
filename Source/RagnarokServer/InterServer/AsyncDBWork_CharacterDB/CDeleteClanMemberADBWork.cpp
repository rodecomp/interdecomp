#include <windows.h>
#include <sql.h>
#include <sqlext.h>

#include "RagnarokServer/InterServer/AsyncDBWork_CharacterDB/CDeleteClanMemberADBWork.h"
#include "RagnarokServer/shared/N3ODBCHandler.h"

// OFFSET: 0x0040610C
// FUNCTION: fn_00299
int CDeleteClanMemberADBWork::Process(N3ODBCCtrl& in_ODBCCtrl) {
  N3ODBCHandler handler(in_ODBCCtrl);
  int result;
  handler.BindParameter(1, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &m_GID, 0, NULL);
  result = 1;
  SQLRETURN sqlResult = handler.ExecDirect("{call delete_addClanMemeber(?)}");
  if (SQL_SUCCESS == sqlResult || SQL_SUCCESS_WITH_INFO == sqlResult) {
    result = 0;
  } else {
    handler.OutputErrorString("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\interserver\\asyncdbwork(characterdb)\\cdeleteclanmemberadbwork.cpp", 41, NULL);
  }
  return result;
}
