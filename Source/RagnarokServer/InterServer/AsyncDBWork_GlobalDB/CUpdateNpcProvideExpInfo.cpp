#include <windows.h>
#include <sql.h>
#include <sqlext.h>
#include <string>
#include "RagnarokServer/InterServer/AsyncDBWork_GlobalDB/CUpdateNpcProvideExpInfo.h"
#include "RagnarokServer/shared/CServerInfoMgr.h"
#include "RagnarokServer/shared/N3ODBCHandler.h"

// OFFSET: 0x00437456
// FUNCTION: fn_01881
CUpdateNpcProvideExpInfo::CUpdateNpcProvideExpInfo() {
  this->SetName("CUpdateNpcProvideExpInfo");
  this->Reset();
}

// OFFSET: 0x004374B5
// FUNCTION: fn_01882
CUpdateNpcProvideExpInfo::~CUpdateNpcProvideExpInfo() {
}

// OFFSET: 0x00437519
// FUNCTION: fn_01884
void CUpdateNpcProvideExpInfo::Set(int index, int expireTime) {
  m_index = index;
  m_expireTime = expireTime;
  m_nUnknown001C = 1;
}

// OFFSET: 0x00437533
// FUNCTION: fn_01885
void CUpdateNpcProvideExpInfo::Reset() {
  m_index = 0;
  m_expireTime = 0;
}

// OFFSET: 0x0043753C
// FUNCTION: fn_01886
int CUpdateNpcProvideExpInfo::ExecQuery(N3ODBCCtrl& ctrl) {
  N3ODBCHandler handler(ctrl);
  SQLLEN indicator = 0;
  int serverId = CServerInfoMgr::GetObj()->m_LocalServerInfo.m_SID;
  std::string query = "{call [Usp_UpdateNpcProvideExp](?,?,?)}";
  int result = 1;
  handler.BindParameter(1, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &serverId, 0, &indicator);
  handler.BindParameter(2, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &m_index, 0, &indicator);
  handler.BindParameter(3, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &m_expireTime, 0, &indicator);
  SQLRETURN sqlResult = handler.ExecDirect(query);
  if (SQL_SUCCESS == sqlResult || SQL_SUCCESS_WITH_INFO == sqlResult) {
    result = 0;
  } else {
    handler.OutputErrorString("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\interserver\\asyncdbwork(globaldb)\\cupdatenpcprovideexpinfo.cpp", 52, nullptr);
  }
  return result;
}
