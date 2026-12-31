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

class NRecycleObject {
public:
  /* 0004 */ std::string m_name;

  virtual void Reset() = 0;
  virtual ~NRecycleObject();
};

class NAsyncWork : public NRecycleObject {
public:
  /* 0020 */ unsigned long long unknown_0020;

  virtual bool Process();
};

class CAsyncWorkUpdateMemberRole : public NAsyncWork {
public:
  /* 0028 */ unsigned long m_groupId;
  /* 002C */ unsigned long unknown_002C;
  /* 0030 */ int unknown_0030;
  /* 0034 */ unsigned long unknown_0034;
  /* 0038 */ int unknown_0038;

  virtual void Reset();
  virtual ~CAsyncWorkUpdateMemberRole();
  virtual bool Process();

  void Set(unsigned long groupId, unsigned long value002C, unsigned long value0034, int value0030, int value0038);
};

static_assert(sizeof(CAsyncWorkUpdateMemberRole) == 0x40, "");

// OFFSET: 0x0042A125
// FUNCTION: fn_01394
void CAsyncWorkUpdateMemberRole::Set(unsigned long groupId, unsigned long value002C, unsigned long value0034, int value0030, int value0038) {
  this->unknown_0020 = groupId;
  this->m_groupId = groupId;
  this->unknown_002C = value002C;
  this->unknown_0030 = value0030;
  this->unknown_0034 = value0034;
  this->unknown_0038 = value0038;
}

// OFFSET: 0x0042A151
// FUNCTION: fn_01395
void CAsyncWorkUpdateMemberRole::Reset() {
  this->m_groupId = 0;
  this->unknown_002C = 0;
  this->unknown_0030 = 0;
  this->unknown_0034 = 0;
  this->unknown_0038 = 0;
}

// OFFSET: 0x0042A163
// FUNCTION: fn_01396
bool CAsyncWorkUpdateMemberRole::Process() {
  NODBCSessionHandler session(g_characterDSN);
  SQLLEN indicator = 0;
  session.fn_01921(1, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &this->m_groupId, 0, &indicator);
  session.fn_01921(2, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &this->unknown_002C, 0, &indicator);
  session.fn_01921(3, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &this->unknown_0034, 0, &indicator);
  session.fn_01921(4, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &this->unknown_0030, 0, &indicator);
  session.fn_01921(5, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &this->unknown_0038, 0, &indicator);

  SQLRETURN result = session.fn_01922("{call usp_party_role_change(?,?,?,?,?)}");
  if (SQL_SUCCESS != result && SQL_SUCCESS_WITH_INFO != result && SQL_NO_DATA != result) {
    session.fn_02263("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\interserver\\partyasyncwork\\casyncworkupdatememberrole.cpp", 65, NULL);
    session.fn_02260();
  }

  return false;
}
