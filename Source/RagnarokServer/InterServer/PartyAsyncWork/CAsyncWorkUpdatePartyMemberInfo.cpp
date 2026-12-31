#include "RagnarokServer/InterServer/PartyAsyncWork/CAsyncWorkUpdatePartyMemberInfo.h"

#include <string>
#include <windows.h>
#include <sql.h>
#include <sqlext.h>
#include "RagnarokServer/InterServer/PartyDB.h"

class NODBCSessionHandler {
public:
  /* 0004 */ bool m_isReady;
  /* 0008 */ void* m_session;
  /* 000C */ SQLHSTMT m_statement;

  virtual ~NODBCSessionHandler();

  NODBCSessionHandler(std::string dsn);
  void fn_02260();
  void fn_02263(const char* file, int line, const char* message);
  SQLRETURN fn_01921(SQLUSMALLINT parameter, SQLSMALLINT inputOutputType, SQLSMALLINT valueType, SQLSMALLINT parameterType, SQLULEN columnSize,
                     SQLSMALLINT decimalDigits, SQLPOINTER value, SQLLEN bufferLength, SQLLEN* indicator);
  SQLRETURN fn_01922(std::string query);
};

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
void CAsyncWorkUpdatePartyMemberInfo::Set(unsigned long groupId, unsigned long characterId, short value002C, short value002E) {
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
  session.fn_01921(1, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &this->m_characterId, 0, &indicator);
  session.fn_01921(2, SQL_PARAM_INPUT, SQL_C_SSHORT, SQL_SMALLINT, 0, 0, &this->unknown_002E, 0, &indicator);
  session.fn_01921(3, SQL_PARAM_INPUT, SQL_C_SSHORT, SQL_SMALLINT, 0, 0, &this->unknown_002C, 0, &indicator);

  SQLRETURN result = session.fn_01922("{call usp_UpdatePartyMemberInfo(?,?,?)}");
  if (SQL_SUCCESS != result && SQL_SUCCESS_WITH_INFO != result && SQL_NO_DATA != result) {
    session.fn_02263("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\interserver\\partyasyncwork\\casyncworkupdatepartymemberinfo.cpp", 57, NULL);
    session.fn_02260();
  }

  return false;
}
