#include "RagnarokServer/InterServer/PartyAsyncWork/CAsyncWorkDeleteMember.h"

#include <string>
#include <windows.h>
#include <sql.h>
#include <sqlext.h>
#include "RagnarokServer/InterServer/PartyDB.h"
#include "RagnarokServer/shared/NODBCSessionHandler.h"

// GLOBAL: gl_00231
const char* CAsyncWorkDeleteMember::m_cpWorkName = "DeleteMember";

// OFFSET: 0x004299A5
// FUNCTION: fn_01374
CAsyncWorkDeleteMember::CAsyncWorkDeleteMember() : NAsyncWork(m_cpWorkName) {
  m_characterId = 0;
  SecureZeroMemory(m_targetName, sizeof(m_targetName));
}

// OFFSET: 0x00429A04
// FUNCTION: fn_01375
CAsyncWorkDeleteMember::~CAsyncWorkDeleteMember() {
}

// OFFSET: 0x00429A68
// FUNCTION: fn_01377
void CAsyncWorkDeleteMember::Set(unsigned long groupId, unsigned long characterId, const char* targetName) {
  this->m_Key = groupId;
  this->m_characterId = characterId;
  if (targetName != NULL) {
    lstrcpynA(this->m_targetName, targetName, sizeof(this->m_targetName));
  }
}

// FOLDED: fn_01371
void CAsyncWorkDeleteMember::Reset() {
  this->m_characterId = 0;
  SecureZeroMemory(this->m_targetName, sizeof(this->m_targetName));
}

// OFFSET: 0x00429A94
// FUNCTION: fn_01378
bool CAsyncWorkDeleteMember::Process() {
  NODBCSessionHandler session(g_characterDSN);
  if (lstrlenA(this->m_targetName) != 0) {
    SQLLEN indicator = SQL_NTS;
    session.BindParameter(1, SQL_PARAM_INPUT, SQL_C_CHAR, SQL_VARCHAR, sizeof(this->m_targetName), 0, this->m_targetName, 0, &indicator);
    SQLRETURN result = session.ExecDirect("{call DeleteMemberByName(?)}");
    if (SQL_SUCCESS != result && SQL_SUCCESS_WITH_INFO != result && SQL_NO_DATA != result) {
      session.OutputErrorString("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\interserver\\partyasyncwork\\casyncworkdeletemember.cpp", 54, NULL);
      session.Disconnect();
    }
  } else {
    SQLLEN indicator = 0;
    session.BindParameter(1, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &this->m_characterId, 0, &indicator);
    SQLRETURN result = session.ExecDirect("{call DeleteMember(?)}");
    if (SQL_SUCCESS != result && SQL_SUCCESS_WITH_INFO != result && SQL_NO_DATA != result) {
      session.OutputErrorString("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\interserver\\partyasyncwork\\casyncworkdeletemember.cpp", 68, NULL);
      session.Disconnect();
    }
  }

  return false;
}
