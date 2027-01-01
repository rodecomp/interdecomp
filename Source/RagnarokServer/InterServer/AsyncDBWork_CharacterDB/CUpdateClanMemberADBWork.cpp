#include <xstring>

#include <windows.h>
#include <sql.h>
#include <sqlext.h>
#include "RagnarokServer/InterServer/AsyncDBWork_CharacterDB/CUpdateClanMemberADBWork.h"
#include "RagnarokServer/InterServer/CClanMgr.h"
#include "RagnarokServer/shared/N3ODBCHandler.h"
#include "RagnarokServer/shared/TimeValue.h"

// OFFSET: 0x0040137B
// FUNCTION: fn_00030
CUpdateClanMemberADBWork::CUpdateClanMemberADBWork() : m_AID(0), m_GID(0), m_clanID(0), m_type(0) {
  this->SetName("CUpdateClanMemberADBWork");
  this->Reset();
}

// OFFSET: 0x004015AA
// FUNCTION: fn_00038
TimeValue::~TimeValue() {
}

// OFFSET: 0x004015AB
// FUNCTION: fn_00039
void CUpdateClanMemberADBWork::OnComplete() {
  CClanMgr::GetObj()->UpdateClanMember(m_clanID, m_AID, m_GID, m_type);
}

// OFFSET: 0x004015C3
// FUNCTION: fn_00040
void CUpdateClanMemberADBWork::Set(int AID, int GID, int clanID, int type) {
  m_nUnknown001C = AID;
  m_GID = GID;
  m_clanID = clanID;
  m_type = type;
}

// OFFSET: 0x004015E2
// FUNCTION: fn_00041
void CUpdateClanMemberADBWork::Reset() {
  m_AID = 0;
  m_GID = 0;
  m_clanID = 0;
  m_type = 0;
}

// OFFSET: 0x004015F6
// FUNCTION: fn_00043
int CUpdateClanMemberADBWork::ExecQuery(N3ODBCCtrl& ctrl) {
  N3ODBCHandler handler(ctrl);
  handler.BindParameter(1, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &m_GID, 0, nullptr);
  int result = 1;
  SQLRETURN sqlResult = handler.ExecDirect("{call usp_updateClanMember(?)}");
  if (SQL_SUCCESS == sqlResult || SQL_SUCCESS_WITH_INFO == sqlResult) {
    result = 0;
  } else {
    handler.OutputErrorString("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\interserver\\asyncdbwork(characterdb)\\cupdateclanmemberadbwork.cpp", 43, nullptr);
  }
  return result;
}
