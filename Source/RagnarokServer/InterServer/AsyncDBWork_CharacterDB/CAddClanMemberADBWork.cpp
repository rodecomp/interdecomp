#include <windows.h>
#include <sql.h>
#include <sqlext.h>
#include "RagnarokServer/InterServer/AsyncDBWork_CharacterDB/CAddClanMemberADBWork.h"
#include "RagnarokServer/shared/N3ODBCHandler.h"

// OFFSET: 0x00405F4D
// FUNCTION: fn_00293
int CAddClanMemberADBWork::ExecQuery(N3ODBCCtrl& ctrl) {
  N3ODBCHandler handler(ctrl);
  handler.BindParameter(1, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &m_clanId, 0, nullptr);
  handler.BindParameter(2, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &m_characterId, 0, nullptr);
  handler.BindParameter(3, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &m_clanType, 0, nullptr);
  int result = 1;
  SQLRETURN sqlResult = handler.ExecDirect("{call usp_addClanMemeber(?,?,?)}");
  if (SQL_SUCCESS == sqlResult || SQL_SUCCESS_WITH_INFO == sqlResult) {
    result = 0;
  } else {
    handler.fn_01925("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\interserver\\asyncdbwork(characterdb)\\caddclanmemberadbwork.cpp", 52, nullptr);
  }
  return result;
}
