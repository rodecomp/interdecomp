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

class CAsyncWorkDeleteGroup : public NAsyncWork {
public:
  /* 0028 */ unsigned long m_groupId;
  /* 002C */ char m_targetName[24];

  virtual void Reset();
  virtual ~CAsyncWorkDeleteGroup();
  virtual bool Process();

  void Set(unsigned long groupId, const char* targetName);
};

static_assert(sizeof(CAsyncWorkDeleteGroup) == 0x48, "");

// OFFSET: 0x00429849
// FUNCTION: fn_01370
void CAsyncWorkDeleteGroup::Set(unsigned long groupId, const char* targetName) {
  this->unknown_0020 = groupId;
  this->m_groupId = groupId;
  if (targetName != NULL) {
    lstrcpynA(this->m_targetName, targetName, sizeof(this->m_targetName));
  }
}

// OFFSET: 0x00429872
// FUNCTION: fn_01371
void CAsyncWorkDeleteGroup::Reset() {
  this->m_groupId = 0;
  SecureZeroMemory(this->m_targetName, sizeof(this->m_targetName));
}

// OFFSET: 0x00429886
// FUNCTION: fn_01372
bool CAsyncWorkDeleteGroup::Process() {
  NODBCSessionHandler session(g_characterDSN);
  if (lstrlenA(this->m_targetName) != 0) {
    SQLLEN indicator = SQL_NTS;
    session.fn_01921(1, SQL_PARAM_INPUT, SQL_C_CHAR, SQL_VARCHAR, sizeof(this->m_targetName), 0, this->m_targetName, 0, &indicator);
    SQLRETURN result = session.fn_01922("{call DeleteGroupByName(?)}");
    if (SQL_SUCCESS != result && SQL_SUCCESS_WITH_INFO != result && SQL_NO_DATA != result) {
      session.fn_02263("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\interserver\\partyasyncwork\\casyncworkdeletegroup.cpp", 53, NULL);
      session.fn_02260();
    }
  } else {
    SQLLEN indicator = 0;
    session.fn_01921(1, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &this->m_groupId, 0, &indicator);
    SQLRETURN result = session.fn_01922("{call usp_DeleteGroup(?)}");
    if (SQL_SUCCESS != result && SQL_SUCCESS_WITH_INFO != result && SQL_NO_DATA != result) {
      session.fn_02263("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\interserver\\partyasyncwork\\casyncworkdeletegroup.cpp", 71, NULL);
      session.fn_02260();
    }
  }

  return false;
}
