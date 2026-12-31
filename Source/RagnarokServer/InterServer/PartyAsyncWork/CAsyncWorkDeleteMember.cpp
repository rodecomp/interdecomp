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

class CAsyncWorkDeleteMember : public NAsyncWork {
public:
  /* 0028 */ unsigned long m_characterId;
  /* 002C */ char m_targetName[24];

  virtual void Reset();
  virtual ~CAsyncWorkDeleteMember();
  virtual bool Process();

  void Set(unsigned long groupId, unsigned long characterId, const char* targetName);
};

static_assert(sizeof(CAsyncWorkDeleteMember) == 0x48, "");

// OFFSET: 0x00429A68
// FUNCTION: fn_01377
void CAsyncWorkDeleteMember::Set(unsigned long groupId, unsigned long characterId, const char* targetName) {
  this->unknown_0020 = groupId;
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
    session.fn_01921(1, SQL_PARAM_INPUT, SQL_C_CHAR, SQL_VARCHAR, sizeof(this->m_targetName), 0, this->m_targetName, 0, &indicator);
    SQLRETURN result = session.fn_01922("{call DeleteMemberByName(?)}");
    if (SQL_SUCCESS != result && SQL_SUCCESS_WITH_INFO != result && SQL_NO_DATA != result) {
      session.fn_02263("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\interserver\\partyasyncwork\\casyncworkdeletemember.cpp", 54, NULL);
      session.fn_02260();
    }
  } else {
    SQLLEN indicator = 0;
    session.fn_01921(1, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &this->m_characterId, 0, &indicator);
    SQLRETURN result = session.fn_01922("{call DeleteMember(?)}");
    if (SQL_SUCCESS != result && SQL_SUCCESS_WITH_INFO != result && SQL_NO_DATA != result) {
      session.fn_02263("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\interserver\\partyasyncwork\\casyncworkdeletemember.cpp", 68, NULL);
      session.fn_02260();
    }
  }

  return false;
}
