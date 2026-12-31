#include <windows.h>
#include <sql.h>
#include <sqlext.h>

#include "RagnarokServer/InterServer/AsyncDBWork_CharacterDB/CDeleteClanMemberADBWork.h"
#include "RagnarokServer/InterServer/CClanMgr.h"
#include "RagnarokServer/shared/N3ODBCHandler.h"

// OFFSET: 0x00406010
// FUNCTION: fn_00294
CDeleteClanMemberADBWork::CDeleteClanMemberADBWork() : m_AID(0), m_GID(0), m_clanID(0) {
  this->SetName("CDeleteClanMemberADBWork");
  this->Reset();
}

// OFFSET: 0x004060CF
// FUNCTION: fn_00296
void CDeleteClanMemberADBWork::OnComplete() {
  CClanMgr::GetObj()->DeleteClanMember(m_AID, m_clanID, m_GID);
}

// OFFSET: 0x004060E4
// FUNCTION: fn_00297
void CDeleteClanMemberADBWork::Set(int AID, int GID, int clanID) {
  m_nUnknown001C = AID;
  m_AID = AID;
  m_GID = GID;
  m_clanID = clanID;
}

// OFFSET: 0x00406100
// FUNCTION: fn_00298
void CDeleteClanMemberADBWork::Reset() {
  m_AID = 0;
  m_GID = 0;
  m_clanID = 0;
}

// OFFSET: 0x0040610C
// FUNCTION: fn_00299
int CDeleteClanMemberADBWork::ExecQuery(N3ODBCCtrl& ctrl) {
  N3ODBCHandler handler(ctrl);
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
