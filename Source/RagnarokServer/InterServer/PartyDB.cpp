#define _NO_CRT_STDIO_INLINE
#include <cstdio>
#include <cstring>
#include <string>
#include <windows.h>
#include <sql.h>
#include <sqlext.h>

#include <cstdarg>

// OFFSET: 0x0040646D
// FUNCTION: fn_00310
inline int _vsnprintf_s_l(char* buffer, size_t bufferCount, size_t maxCount, const char* format, _locale_t locale, va_list argList) {
  int result = __stdio_common_vsnprintf_s(_CRT_INTERNAL_LOCAL_PRINTF_OPTIONS, buffer, bufferCount, maxCount, format, locale, argList);
  return result < 0 ? -1 : result;
}

// OFFSET: 0x0040644E
// FUNCTION: fn_00309
inline int _snprintf_s(char* buffer, size_t bufferCount, size_t maxCount, const char* format, ...) {
  va_list argList;
  va_start(argList, format);
  int result = _vsnprintf_s_l(buffer, bufferCount, maxCount, format, NULL, argList);
  va_end(argList);
  return result;
}

class NODBCSessionHandler {
public:
  /* 0004 */ bool m_isReady;
  /* 0008 */ void* m_session;
  /* 000C */ SQLHSTMT m_statement;

  virtual ~NODBCSessionHandler();

  NODBCSessionHandler(std::string dsn);
  void fn_02260();
  void fn_02263(const char* file, int line, const char* message);
  SQLRETURN fn_01920(SQLUSMALLINT column, SQLSMALLINT targetType, SQLPOINTER value, SQLLEN bufferLength, SQLLEN* indicator);
  SQLRETURN fn_01921(SQLUSMALLINT parameter, SQLSMALLINT inputOutputType, SQLSMALLINT valueType, SQLSMALLINT parameterType, SQLULEN columnSize,
                     SQLSMALLINT decimalDigits, SQLPOINTER value, SQLLEN bufferLength, SQLLEN* indicator);
  SQLRETURN fn_01922(std::string query);
  SQLRETURN fn_01923();
};

struct PartyOption {
  /* 0000 */ unsigned int itemPickupRule : 1;
  /* 0000 */ unsigned int itemDivideRule : 1;
  /* 0000 */ unsigned int expOption : 2;
};

struct PartyMemberRecord {
  /* 0000 */ int field_0000;
  /* 0004 */ int field_0004;
  /* 0008 */ int field_0008;
  /* 000C */ char name[24];
  /* 0024 */ int field_0024;
  /* 0028 */ int field_0028;
  /* 002C */ int field_002C;
};

class CPartyDB {
public:
  CPartyDB();
  virtual ~CPartyDB();

  int GetGroupID(const char* groupName);
  void GetGroupInfo(unsigned long groupId, char* groupName, unsigned char* itemPickupRule, unsigned char* itemDivideRule, unsigned int* expOption);
  int GetGroupMembers(unsigned long groupId, PartyMemberRecord* members, int maxCount);
  void GetGroupName(unsigned long groupId, char* groupName);
  int InsertGroup(unsigned long accountId, unsigned long characterId, const char* groupName, unsigned char itemPickupRule, unsigned char itemDivideRule);
  int GetMember(unsigned long characterId);
};

// GLOBAL: gl_00010
const char* g_characterDSN = "character";

// OFFSET: 0x00409F54
// FUNCTION: fn_00464
CPartyDB::CPartyDB() {
}

// OFFSET: 0x00409F5D
// FUNCTION: fn_00465
CPartyDB::~CPartyDB() {
}

// OFFSET: 0x00409FEC
// FUNCTION: fn_00469
int CPartyDB::GetGroupID(const char* groupName) {
  NODBCSessionHandler handler(g_characterDSN);
  SQLLEN nameIndicator = SQL_NTS;
  char name[24];
  memcpy(name, groupName, sizeof(name));
  handler.fn_01921(1, SQL_PARAM_INPUT, SQL_C_CHAR, SQL_VARCHAR, sizeof(name), 0, name, 0, &nameIndicator);

  SQLRETURN result = handler.fn_01922("{call GetGroupID(?)}");
  if (SQL_SUCCESS != result && SQL_SUCCESS_WITH_INFO != result) {
    if (SQL_NO_DATA != result) {
      handler.fn_02263("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\interserver\\partydb.cpp", 357, nullptr);
      handler.fn_02260();
    }
    return 0;
  }

  int groupId = 0;
  SQLLEN indicator = 0;
  handler.fn_01920(1, SQL_C_SLONG, &groupId, 0, &indicator);

  result = handler.fn_01923();
  if (SQL_SUCCESS != result && SQL_SUCCESS_WITH_INFO != result) {
    if (SQL_NO_DATA != result) {
      handler.fn_02263("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\interserver\\partydb.cpp", 371, nullptr);
      handler.fn_02260();
    }
    return 0;
  }

  return groupId;
}

// OFFSET: 0x0040A103
// FUNCTION: fn_00470
void CPartyDB::GetGroupInfo(unsigned long groupId, char* groupName, unsigned char* itemPickupRule, unsigned char* itemDivideRule, unsigned int* expOption) {
  groupName[0] = '\0';

  NODBCSessionHandler handler(g_characterDSN);
  SQLLEN indicator = 0;
  handler.fn_01921(1, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &groupId, 0, &indicator);

  SQLRETURN result = handler.fn_01922("{call GetGroupInfo(?)}");
  if (SQL_SUCCESS != result && SQL_SUCCESS_WITH_INFO != result) {
    if (SQL_NO_DATA != result) {
      handler.fn_02263("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\interserver\\partydb.cpp", 587, nullptr);
      handler.fn_02260();
    }
    return;
  }

  PartyOption option = {0};
  SQLLEN nameIndicator = SQL_NTS;
  handler.fn_01920(1, SQL_C_CHAR, groupName, 24, &nameIndicator);
  handler.fn_01920(2, SQL_C_SLONG, &option, 0, &indicator);

  result = handler.fn_01923();
  if (SQL_SUCCESS != result && SQL_SUCCESS_WITH_INFO != result) {
    if (SQL_NO_DATA != result) {
      handler.fn_02263("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\interserver\\partydb.cpp", 604, nullptr);
      handler.fn_02260();
    }
    return;
  }

  *itemPickupRule = option.itemPickupRule;
  *itemDivideRule = option.itemDivideRule;
  *expOption = option.expOption;
}

// OFFSET: 0x0040A24A
// FUNCTION: fn_00471
int CPartyDB::GetGroupMembers(unsigned long groupId, PartyMemberRecord* members, int maxCount) {
  NODBCSessionHandler handler(g_characterDSN);
  SQLLEN indicator = 0;
  handler.fn_01921(1, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &groupId, 0, &indicator);

  SQLRETURN result = handler.fn_01922("{call GetGroupMembers2(?)}");
  if (SQL_SUCCESS != result && SQL_SUCCESS_WITH_INFO != result) {
    if (SQL_NO_DATA != result) {
      handler.fn_02263("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\interserver\\partydb.cpp", 801, nullptr);
      handler.fn_02260();
    }
    return 0;
  }

  PartyMemberRecord record;
  SQLLEN nameIndicator = SQL_NTS;
  handler.fn_01920(1, SQL_C_SLONG, &record.field_0004, 0, &indicator);
  handler.fn_01920(2, SQL_C_SLONG, &record.field_0000, 0, &indicator);
  handler.fn_01920(3, SQL_C_CHAR, record.name, sizeof(record.name), &nameIndicator);
  handler.fn_01920(4, SQL_C_SLONG, &record.field_0008, 0, &indicator);
  handler.fn_01920(5, SQL_C_SLONG, &record.field_0024, 0, &indicator);
  handler.fn_01920(6, SQL_C_SSHORT, &record.field_0028, 0, &indicator);
  handler.fn_01920(7, SQL_C_SSHORT, &record.field_002C, 0, &indicator);

  int count = 0;
  while (true) {
    SQLRETURN fetchResult = handler.fn_01923();
    if (SQL_NO_DATA == fetchResult) {
      break;
    }

    if (SQL_SUCCESS != result && SQL_SUCCESS_WITH_INFO != result) {
      handler.fn_02263("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\interserver\\partydb.cpp", 827, nullptr);
      handler.fn_02260();
      return 0;
    }

    if (count >= maxCount) {
      break;
    }

    ++count;
    members[count - 1] = record;
  }

  return count;
}

// OFFSET: 0x0040A421
// FUNCTION: fn_00472
void CPartyDB::GetGroupName(unsigned long groupId, char* groupName) {
  groupName[0] = '\0';

  NODBCSessionHandler handler(g_characterDSN);
  SQLLEN indicator = 0;
  handler.fn_01921(1, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &groupId, 0, &indicator);

  SQLRETURN result = handler.fn_01922("{call GetGroupName(?)}");
  if (SQL_SUCCESS != result && SQL_SUCCESS_WITH_INFO != result) {
    if (SQL_NO_DATA != result) {
      handler.fn_02263("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\interserver\\partydb.cpp", 511, nullptr);
      handler.fn_02260();
    }
    return;
  }

  SQLLEN nameIndicator = SQL_NTS;
  handler.fn_01920(1, SQL_C_CHAR, groupName, 24, &nameIndicator);

  result = handler.fn_01923();
  if (SQL_SUCCESS != result && SQL_SUCCESS_WITH_INFO != result) {
    if (SQL_NO_DATA != result) {
      handler.fn_02263("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\interserver\\partydb.cpp", 524, nullptr);
      handler.fn_02260();
    }
    return;
  }
}

// OFFSET: 0x0040A522
// FUNCTION: fn_00473
int CPartyDB::InsertGroup(unsigned long accountId, unsigned long characterId, const char* groupName, unsigned char itemPickupRule,
                          unsigned char itemDivideRule) {
  if (GetMember(characterId) != 0) {
    return 2;
  }

  NODBCSessionHandler handler(g_characterDSN);
  SQLLEN indicator = 0;
  SQLLEN returnIndicator = 0;
  SQLLEN nameIndicator = SQL_NTS;
  int option = (itemPickupRule & 1) | ((itemDivideRule & 1) << 1);
  char name[25] = {0};
  _snprintf_s(name, sizeof(name), _TRUNCATE, "%s", groupName);
  int returnValue = 0;
  handler.fn_01921(1, SQL_PARAM_OUTPUT, SQL_C_LONG, SQL_INTEGER, 0, 0, &returnValue, 0, &returnIndicator);
  handler.fn_01921(2, SQL_PARAM_INPUT, SQL_C_CHAR, SQL_VARCHAR, sizeof(name), 0, name, 0, &nameIndicator);
  handler.fn_01921(3, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &option, 0, &indicator);

  SQLRETURN result = handler.fn_01922("{ ? = call usp_party_insert2( ?, ? ) }");
  if (SQL_SUCCESS != result && SQL_SUCCESS_WITH_INFO != result) {
    if (SQL_NO_DATA != result) {
      handler.fn_02263("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\interserver\\partydb.cpp", 161, nullptr);
      handler.fn_02260();
    }
    return 1;
  }

  return returnValue != 1;
}

// OFFSET: 0x0040A677
// FUNCTION: fn_00474
int CPartyDB::GetMember(unsigned long characterId) {
  NODBCSessionHandler handler(g_characterDSN);
  SQLLEN indicator = 0;
  handler.fn_01921(1, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &characterId, 0, &indicator);

  SQLRETURN result = handler.fn_01922("{call GetMember(?)}");
  if (SQL_SUCCESS != result && SQL_SUCCESS_WITH_INFO != result) {
    if (SQL_NO_DATA != result) {
      handler.fn_02263("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\interserver\\partydb.cpp", 433, nullptr);
      handler.fn_02260();
    }
    return 0;
  }

  int groupId = 0;
  handler.fn_01920(1, SQL_C_SLONG, &groupId, 0, &indicator);

  result = handler.fn_01923();
  if (SQL_SUCCESS != result && SQL_SUCCESS_WITH_INFO != result) {
    if (SQL_NO_DATA != result) {
      handler.fn_02263("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\interserver\\partydb.cpp", 446, nullptr);
      handler.fn_02260();
    }
    return 0;
  }

  return groupId;
}
