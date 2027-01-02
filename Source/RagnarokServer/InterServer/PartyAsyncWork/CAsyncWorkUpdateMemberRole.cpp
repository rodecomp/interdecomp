#include "RagnarokServer/InterServer/PartyAsyncWork/CAsyncWorkUpdateMemberRole.h"

#include <string>
#include <windows.h>
#include <sql.h>
#include <sqlext.h>
#include "RagnarokServer/InterServer/PartyDB.h"
#include "RagnarokServer/shared/NODBCSessionHandler.h"

// GLOBAL: gl_00234
const char* CAsyncWorkUpdateMemberRole::m_cpWorkName = "UpdateMemberRole";

// OFFSET: 0x0042A065
// FUNCTION: fn_01391
CAsyncWorkUpdateMemberRole::CAsyncWorkUpdateMemberRole() : NAsyncWork(m_cpWorkName) {
  m_groupId = 0;
  m_firstCharacterId = 0;
  m_secondCharacterId = 0;
  m_firstRole = 0;
  m_secondRole = 0;
}

// OFFSET: 0x0042A0C1
// FUNCTION: fn_01392
CAsyncWorkUpdateMemberRole::~CAsyncWorkUpdateMemberRole() {
}

// OFFSET: 0x0042A125
// FUNCTION: fn_01394
void CAsyncWorkUpdateMemberRole::Set(unsigned long groupId, unsigned long firstCharacterId, unsigned long firstRole, int secondCharacterId, int secondRole) {
  this->m_Key = groupId;
  this->m_groupId = groupId;
  this->m_firstCharacterId = firstCharacterId;
  this->m_secondCharacterId = secondCharacterId;
  this->m_firstRole = firstRole;
  this->m_secondRole = secondRole;
}

// OFFSET: 0x0042A151
// FUNCTION: fn_01395
void CAsyncWorkUpdateMemberRole::Reset() {
  this->m_groupId = 0;
  this->m_firstCharacterId = 0;
  this->m_secondCharacterId = 0;
  this->m_firstRole = 0;
  this->m_secondRole = 0;
}

// OFFSET: 0x0042A163
// FUNCTION: fn_01396
bool CAsyncWorkUpdateMemberRole::Process() {
  NODBCSessionHandler session(g_characterDSN);
  SQLLEN indicator = 0;
  session.BindParameter(1, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &this->m_groupId, 0, &indicator);
  session.BindParameter(2, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &this->m_firstCharacterId, 0, &indicator);
  session.BindParameter(3, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &this->m_firstRole, 0, &indicator);
  session.BindParameter(4, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &this->m_secondCharacterId, 0, &indicator);
  session.BindParameter(5, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &this->m_secondRole, 0, &indicator);

  SQLRETURN result = session.ExecDirect("{call usp_party_role_change(?,?,?,?,?)}");
  if (SQL_SUCCESS != result && SQL_SUCCESS_WITH_INFO != result && SQL_NO_DATA != result) {
    session.OutputErrorString("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\interserver\\partyasyncwork\\casyncworkupdatememberrole.cpp", 65, NULL);
    session.Disconnect();
  }

  return false;
}
