#include <windows.h>
#include <sql.h>
#include <sqlext.h>
#include "RagnarokServer/InterServer/AsyncDBWork_CharacterDB/CAddClanMemberADBWork.h"
#include "RagnarokServer/InterServer/CClanMgr.h"
#include "RagnarokServer/shared/N3ODBCHandler.h"

// OFFSET: 0x00405E54
// FUNCTION: fn_00288
CAddClanMemberADBWork::CAddClanMemberADBWork() : m_clanID(0), m_GID(0) {
  this->SetName("CAddClanMemberADBWork");
  this->Reset();
}

// OFFSET: 0x00405F10
// FUNCTION: fn_00290
void CAddClanMemberADBWork::OnComplete() {
  CClanMgr::GetObj()->AddClanMember(m_clanID, m_AID, m_GID);
}

// OFFSET: 0x00405F25
// FUNCTION: fn_00291
void CAddClanMemberADBWork::Set(int AID, int GID, int clanID) {
  m_nUnknown001C = AID;
  m_AID = AID;
  m_GID = GID;
  m_clanID = clanID;
}

// OFFSET: 0x00405F41
// FUNCTION: fn_00292
void CAddClanMemberADBWork::Reset() {
  m_AID = 0;
  m_GID = 0;
  m_clanID = 0;
}

// OFFSET: 0x00405F4D
// FUNCTION: fn_00293
int CAddClanMemberADBWork::ExecQuery(N3ODBCCtrl& ctrl) {
  N3ODBCHandler handler(ctrl);
  handler.BindParameter(1, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &m_clanID, 0, nullptr);
  handler.BindParameter(2, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &m_AID, 0, nullptr);
  handler.BindParameter(3, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &m_GID, 0, nullptr);
  int result = 1;
  SQLRETURN sqlResult = handler.ExecDirect("{call usp_addClanMemeber(?,?,?)}");
  if (SQL_SUCCESS == sqlResult || SQL_SUCCESS_WITH_INFO == sqlResult) {
    result = 0;
  } else {
    handler.OutputErrorString("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\interserver\\asyncdbwork(characterdb)\\caddclanmemberadbwork.cpp", 52, nullptr);
  }
  return result;
}
