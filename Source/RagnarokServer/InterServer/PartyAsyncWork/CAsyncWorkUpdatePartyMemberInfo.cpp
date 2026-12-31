#include "RagnarokServer/InterServer/PartyAsyncWork/CAsyncWorkUpdatePartyMemberInfo.h"

#include <string>
#include <windows.h>
#include <sql.h>
#include <sqlext.h>
#include "RagnarokServer/InterServer/PartyDB.h"
#include "RagnarokServer/shared/NODBCSessionHandler.h"

// GLOBAL: gl_00235
const char* CAsyncWorkUpdatePartyMemberInfo::m_cpWorkName = "UpdatePartyMemberInfo";

// OFFSET: 0x0042A28E
// FUNCTION: fn_01397
CAsyncWorkUpdatePartyMemberInfo::CAsyncWorkUpdatePartyMemberInfo() : NAsyncWork(m_cpWorkName) {
  m_characterId = 0;
  unknown_002C = 0;
  unknown_002E = 0;
}

// OFFSET: 0x0042A2E3
// FUNCTION: fn_01398
CAsyncWorkUpdatePartyMemberInfo::~CAsyncWorkUpdatePartyMemberInfo() {
}

// OFFSET: 0x0042A347
// FUNCTION: fn_01400
void CAsyncWorkUpdatePartyMemberInfo::Set(unsigned long groupId, unsigned long characterId, int value002C, int value002E) {
  this->m_Key = groupId;
  this->m_characterId = characterId;
  this->unknown_002C = value002C;
  this->unknown_002E = value002E;
}

// OFFSET: 0x0042A36E
// FUNCTION: fn_01401
void CAsyncWorkUpdatePartyMemberInfo::Reset() {
  this->m_characterId = 0;
  this->unknown_002C = 0;
  this->unknown_002E = 0;
}

// OFFSET: 0x0042A378
// FUNCTION: fn_01402
bool CAsyncWorkUpdatePartyMemberInfo::Process() {
  NODBCSessionHandler session(g_characterDSN);
  SQLLEN indicator = 0;
  session.BindParameter(1, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &this->m_characterId, 0, &indicator);
  session.BindParameter(2, SQL_PARAM_INPUT, SQL_C_SSHORT, SQL_SMALLINT, 0, 0, &this->unknown_002E, 0, &indicator);
  session.BindParameter(3, SQL_PARAM_INPUT, SQL_C_SSHORT, SQL_SMALLINT, 0, 0, &this->unknown_002C, 0, &indicator);

  SQLRETURN result = session.ExecDirect("{call usp_UpdatePartyMemberInfo(?,?,?)}");
  if (SQL_SUCCESS != result && SQL_SUCCESS_WITH_INFO != result && SQL_NO_DATA != result) {
    session.OutputErrorString("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\interserver\\partyasyncwork\\casyncworkupdatepartymemberinfo.cpp", 57, NULL);
    session.Disconnect();
  }

  return false;
}
