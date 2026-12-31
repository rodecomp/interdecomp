#include <windows.h>
#include <sql.h>
#include <sqlext.h>
#include <string>
#include "RagnarokServer/InterServer/AsyncDBWork_GlobalDB/CGlobalDBWork.h"
#include "RagnarokServer/shared/CServerInfoMgr.h"
#include "RagnarokServer/shared/N3ODBCHandler.h"

// OFFSET: 0x00437105
// FUNCTION: fn_01873
int CDeleteNpcProvideExpInfo::ExecQuery(N3ODBCCtrl& ctrl) {
  N3ODBCHandler handler(ctrl);
  int serverId = CServerInfoMgr::GetObj()->m_LocalServerInfo.m_SID;
  SQLLEN indicator = 0;
  std::string query = "{call Usp_DeleteNpcProvideExp(?,?)}";
  int result = 1;
  handler.BindParameter(1, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &serverId, 0, &indicator);
  handler.BindParameter(2, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &m_index, 0, &indicator);
  SQLRETURN sqlResult = handler.ExecDirect(query);
  if (SQL_SUCCESS == sqlResult || SQL_SUCCESS_WITH_INFO == sqlResult) {
    result = 0;
  } else {
    handler.OutputErrorString("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\interserver\\asyncdbwork(globaldb)\\cdeletenpcprovideexpinfo.cpp", 50, nullptr);
  }
  return result;
}
