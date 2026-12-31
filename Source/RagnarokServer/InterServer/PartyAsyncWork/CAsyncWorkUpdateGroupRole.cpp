#include "RagnarokServer/InterServer/PartyAsyncWork/CAsyncWorkUpdateGroupRole.h"

#include <string>
#include <windows.h>
#include <sql.h>
#include <sqlext.h>
#include "RagnarokServer/InterServer/PartyDB.h"

struct PartyOption {
  /* 0000 */ unsigned int itemPickupRule : 1;
  /* 0000 */ unsigned int itemDivideRule : 1;
  /* 0000 */ unsigned int expOption : 2;
};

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

// GLOBAL: gl_00233
const char* CAsyncWorkUpdateGroupRole::m_cpWorkName = "UpdateGroupRole";

// OFFSET: 0x00429E88
// FUNCTION: fn_01385
CAsyncWorkUpdateGroupRole::CAsyncWorkUpdateGroupRole() : NAsyncWork(m_cpWorkName) {
  m_groupId = 0;
  m_expOption = 0;
  m_itemPickupRule = 0;
  m_itemDivideRule = 0;
}

// OFFSET: 0x00429EDF
// FUNCTION: fn_01386
CAsyncWorkUpdateGroupRole::~CAsyncWorkUpdateGroupRole() {
}

// OFFSET: 0x00429F43
// FUNCTION: fn_01388
void CAsyncWorkUpdateGroupRole::Set(unsigned long groupId, unsigned char itemPickupRule, unsigned char itemDivideRule, unsigned int expOption) {
  this->m_Key = groupId;
  this->m_groupId = groupId;
  this->m_expOption = expOption;
  this->m_itemPickupRule = itemPickupRule;
  this->m_itemDivideRule = itemDivideRule;
}

// OFFSET: 0x00429F69
// FUNCTION: fn_01389
void CAsyncWorkUpdateGroupRole::Reset() {
  this->m_groupId = 0;
  this->m_expOption = 0;
  this->m_itemPickupRule = 0;
  this->m_itemDivideRule = 0;
}

// OFFSET: 0x00429F76
// FUNCTION: fn_01390
bool CAsyncWorkUpdateGroupRole::Process() {
  NODBCSessionHandler session(g_characterDSN);
  SQLLEN indicator = 0;
  PartyOption option = {0};
  option.itemPickupRule = this->m_itemPickupRule;
  option.itemDivideRule = this->m_itemDivideRule;
  option.expOption = this->m_expOption;
  session.fn_01921(1, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &this->m_groupId, 0, &indicator);
  session.fn_01921(2, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &option, 0, &indicator);

  SQLRETURN result = session.fn_01922("{ call usp_update_party_option( ?, ? ) }");
  if (SQL_SUCCESS != result && SQL_SUCCESS_WITH_INFO != result && SQL_NO_DATA != result) {
    session.fn_02263("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\interserver\\partyasyncwork\\casyncworkupdategrouprole.cpp", 68, NULL);
    session.fn_02260();
  }

  return false;
}
