#include "RagnarokServer/InterServer/PartyAsyncWork/CAsyncWorkInsertMember.h"

#include <string>
#include <windows.h>
#include <sql.h>
#include <sqlext.h>
#include "RagnarokServer/InterServer/PartyDB.h"
#include "RagnarokServer/shared/NCriticalErrorLog.h"
#include "RagnarokServer/shared/NODBCSessionHandler.h"

// GLOBAL: gl_00232
const char* CAsyncWorkInsertMember::m_cpWorkName = "InsertMember";

// OFFSET: 0x00429BB0
// FUNCTION: fn_01379
CAsyncWorkInsertMember::CAsyncWorkInsertMember() : NAsyncWork(m_cpWorkName) {
  m_characterId = 0;
  m_accountId = 0;
  m_groupId = 0;
  unknown_0034 = 0;
  unknown_0036 = 0;
  unknown_0050 = 0;
  SecureZeroMemory(m_characterName, sizeof(m_characterName));
}

// OFFSET: 0x00429C1C
// FUNCTION: fn_01380
CAsyncWorkInsertMember::~CAsyncWorkInsertMember() {
}

// OFFSET: 0x00429C80
// FUNCTION: fn_01382
void CAsyncWorkInsertMember::Set(unsigned long characterId, unsigned long accountId, unsigned long groupId, short value0034, short value0036,
                                 const char* characterName, int value0050) {
  this->m_Key = groupId;
  this->m_characterId = characterId;
  this->m_accountId = accountId;
  this->m_groupId = groupId;
  this->unknown_0034 = value0034;
  this->unknown_0036 = value0036;
  lstrcpynA(this->m_characterName, characterName, sizeof(this->m_characterName));
  this->unknown_0050 = value0050;
}

// OFFSET: 0x00429CC9
// FUNCTION: fn_01383
void CAsyncWorkInsertMember::Reset() {
  this->m_characterId = 0;
  this->m_accountId = 0;
  this->m_groupId = 0;
  this->unknown_0034 = 0;
  this->unknown_0036 = 0;
  this->unknown_0050 = 0;
  SecureZeroMemory(this->m_characterName, sizeof(this->m_characterName));
}

// OFFSET: 0x00429CEB
// FUNCTION: fn_01384
bool CAsyncWorkInsertMember::Process() {
  NODBCSessionHandler session(g_characterDSN);
  SQLLEN indicator = 0;
  SQLLEN nameIndicator = SQL_NTS;
  session.BindParameter(1, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &this->m_characterId, 0, &indicator);
  session.BindParameter(2, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &this->m_accountId, 0, &indicator);
  session.BindParameter(3, SQL_PARAM_INPUT, SQL_C_CHAR, SQL_VARCHAR, sizeof(this->m_characterName), 0, this->m_characterName, 0, &nameIndicator);
  session.BindParameter(4, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &this->m_groupId, 0, &indicator);
  session.BindParameter(5, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &this->unknown_0050, 0, &indicator);
  session.BindParameter(6, SQL_PARAM_INPUT, SQL_C_SSHORT, SQL_SMALLINT, 0, 0, &this->unknown_0034, 0, &indicator);
  session.BindParameter(7, SQL_PARAM_INPUT, SQL_C_SSHORT, SQL_SMALLINT, 0, 0, &this->unknown_0036, 0, &indicator);

  SQLRETURN result = session.ExecDirect("{call InsertMember2(?,?,?,?,?,?,?)}");
  if (SQL_SUCCESS != result && SQL_SUCCESS_WITH_INFO != result && SQL_NO_DATA != result) {
    session.OutputErrorString("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\interserver\\partyasyncwork\\casyncworkinsertmember.cpp", 74, NULL);
    session.Disconnect();
    NCriticalErrorLog::GetObj()->WriteFmt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\interserver\\partyasyncwork\\casyncworkinsertmember.cpp", 76,
                                          " InsertMember aid:%d gid:%d grid:%d", this->m_accountId, this->m_characterId, this->m_groupId);
  }

  return false;
}
