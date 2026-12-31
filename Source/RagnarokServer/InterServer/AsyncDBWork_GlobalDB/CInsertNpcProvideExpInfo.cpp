#include <windows.h>
#include <sql.h>
#include <sqlext.h>
#include <string>
#include "RagnarokServer/InterServer/AsyncDBWork_GlobalDB/CInsertNpcProvideExpInfo.h"
#include "RagnarokServer/InterServer/CNpcProvideExpInfoMgr.h"
#include "RagnarokServer/shared/CServerInfoMgr.h"
#include "RagnarokServer/shared/N3ODBCHandler.h"

// OFFSET: 0x004371E9
// FUNCTION: fn_01874
CInsertNpcProvideExpInfo::CInsertNpcProvideExpInfo() {
  this->SetName("CInsertNpcProvideExpInfo");
  this->Reset();
}

// OFFSET: 0x00437248
// FUNCTION: fn_01875
CInsertNpcProvideExpInfo::~CInsertNpcProvideExpInfo() {
}

// OFFSET: 0x004372AC
// FUNCTION: fn_01877
void CInsertNpcProvideExpInfo::OnComplete() {
  CNpcProvideExpInfoMgr::GetObj()->Insert(m_index, m_field0024, m_field0028, m_field002C, m_expireTime);
}

// OFFSET: 0x004372C7
// FUNCTION: fn_01878
void CInsertNpcProvideExpInfo::Set(int index, int value1, int value2, int value3, int expireTime) {
  m_index = index;
  m_field0024 = value1;
  m_field0028 = value2;
  m_field002C = value3;
  m_expireTime = expireTime;
  m_nUnknown001C = 1;
}

// OFFSET: 0x004372F3
// FUNCTION: fn_01879
void CInsertNpcProvideExpInfo::Reset() {
  m_index = 0;
  m_field0024 = 0;
  m_field0028 = 0;
  m_field002C = 0;
  m_expireTime = 0;
}

// OFFSET: 0x00437305
// FUNCTION: fn_01880
int CInsertNpcProvideExpInfo::ExecQuery(N3ODBCCtrl& ctrl) {
  N3ODBCHandler handler(ctrl);
  int serverId = CServerInfoMgr::GetObj()->m_LocalServerInfo.m_SID;
  SQLLEN indicator = 0;
  std::string query = "{call Usp_InsertNpcProvideExp(?,?,?,?,?,?)}";
  int result = 1;
  handler.BindParameter(1, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &serverId, 0, &indicator);
  handler.BindParameter(2, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &m_index, 0, &indicator);
  handler.BindParameter(3, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &m_field0024, 0, &indicator);
  handler.BindParameter(4, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &m_field0028, 0, &indicator);
  handler.BindParameter(5, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &m_field002C, 0, &indicator);
  handler.BindParameter(6, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &m_expireTime, 0, &indicator);
  SQLRETURN sqlResult = handler.ExecDirect(query);
  if (SQL_SUCCESS == sqlResult || SQL_SUCCESS_WITH_INFO == sqlResult) {
    result = 0;
  } else {
    handler.OutputErrorString("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\interserver\\asyncdbwork(globaldb)\\cinsertnpcprovideexpinfo.cpp", 74, nullptr);
  }
  return result;
}
