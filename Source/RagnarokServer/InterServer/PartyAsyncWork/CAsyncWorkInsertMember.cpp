#include <string>
#include <windows.h>
#include <sql.h>
#include <sqlext.h>
#include "RagnarokServer/InterServer/PartyDB.h"
#include "RagnarokServer/shared/NCriticalErrorLog.h"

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

class CAsyncWorkInsertMember : public NAsyncWork {
public:
  /* 0028 */ unsigned long m_characterId;
  /* 002C */ unsigned long m_accountId;
  /* 0030 */ unsigned long m_groupId;
  /* 0034 */ short unknown_0034;
  /* 0036 */ short unknown_0036;
  /* 0038 */ char m_characterName[24];
  /* 0050 */ int unknown_0050;

  virtual void Reset();
  virtual ~CAsyncWorkInsertMember();
  virtual bool Process();

  void Set(unsigned long characterId, unsigned long accountId, unsigned long groupId, short value0034, short value0036,
           const char* characterName, int value0050);
};

static_assert(sizeof(CAsyncWorkInsertMember) == 0x58, "");

// OFFSET: 0x00429C80
// FUNCTION: fn_01382
void CAsyncWorkInsertMember::Set(unsigned long characterId, unsigned long accountId, unsigned long groupId, short value0034, short value0036,
                                 const char* characterName, int value0050) {
  this->unknown_0020 = groupId;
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
  session.fn_01921(1, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &this->m_characterId, 0, &indicator);
  session.fn_01921(2, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &this->m_accountId, 0, &indicator);
  session.fn_01921(3, SQL_PARAM_INPUT, SQL_C_CHAR, SQL_VARCHAR, sizeof(this->m_characterName), 0, this->m_characterName, 0, &nameIndicator);
  session.fn_01921(4, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &this->m_groupId, 0, &indicator);
  session.fn_01921(5, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &this->unknown_0050, 0, &indicator);
  session.fn_01921(6, SQL_PARAM_INPUT, SQL_C_SSHORT, SQL_SMALLINT, 0, 0, &this->unknown_0034, 0, &indicator);
  session.fn_01921(7, SQL_PARAM_INPUT, SQL_C_SSHORT, SQL_SMALLINT, 0, 0, &this->unknown_0036, 0, &indicator);

  SQLRETURN result = session.fn_01922("{call InsertMember2(?,?,?,?,?,?,?)}");
  if (SQL_SUCCESS != result && SQL_SUCCESS_WITH_INFO != result && SQL_NO_DATA != result) {
    session.fn_02263("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\interserver\\partyasyncwork\\casyncworkinsertmember.cpp", 74, NULL);
    session.fn_02260();
    NCriticalErrorLog::GetObj()->WriteFmt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\interserver\\partyasyncwork\\casyncworkinsertmember.cpp", 76,
                                          " InsertMember aid:%d gid:%d grid:%d", this->m_accountId, this->m_characterId, this->m_groupId);
  }

  return false;
}
