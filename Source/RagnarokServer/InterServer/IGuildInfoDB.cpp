#include <cstdio>
#include <cstring>
#include <ctime>
#include <set>
#include <string>
#include <utility>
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
  SQLRETURN fn_01920(SQLUSMALLINT column, SQLSMALLINT targetType, SQLPOINTER value, SQLLEN bufferLength, SQLLEN* indicator);
  SQLRETURN fn_01921(SQLUSMALLINT parameter, SQLSMALLINT inputOutputType, SQLSMALLINT valueType, SQLSMALLINT parameterType, SQLULEN columnSize,
                     SQLSMALLINT decimalDigits, SQLPOINTER value, SQLLEN bufferLength, SQLLEN* indicator);
  SQLRETURN fn_01922(std::string query);
  SQLRETURN fn_01923();
  SQLRETURN MoreResults();
};

class TimeValue {
public:
  /* 0000 */ long m_time;

  TimeValue(long time);
  ~TimeValue();
  SQL_TIMESTAMP_STRUCT fn_02625();
};

#pragma pack(push, 1)
struct GUILDALLYINFO {
  /* 0000 */ int field_0000;
  /* 0004 */ int field_0004;
  /* 0008 */ char name[24];
  /* 0020 */ int field_0020;
};

struct GUILDBANISHINFO {
  /* 0000 */ int field_0000;
  /* 0004 */ char reason[50];
  /* 0036 */ int field_0036;
  /* 003A */ int field_003A;
};

struct GUILDMPOSITION {
  /* 0000 */ int field_0000;
  /* 0004 */ int field_0004;
  /* 0008 */ char name[24];
  /* 0020 */ int field_0020;
  /* 0024 */ int field_0024;
  /* 0028 */ int field_0028;
  /* 002C */ int field_002C;
  /* 0030 */ int field_0030;
};

struct GUILDMINFO {
  /* 0000 */ int field_0000;
  /* 0004 */ char field_0004[24];
  /* 001C */ int field_001C;
  /* 0020 */ char memo[50];
  /* 0052 */ int field_0052;
  /* 0056 */ int field_0056;
  /* 005A */ int field_005A;
  /* 005E */ int field_005E;
  /* 0062 */ int field_0062;
  /* 0066 */ short field_0066;
  /* 0068 */ short field_0068;
  /* 006A */ short field_006A;
  /* 006C */ int field_006C;
  /* 0070 */ int field_0070;
};
#pragma pack(pop)

struct GuildInfoRecord {
  /* 0000 */ int field_0000;
  /* 0004 */ int field_0004;
  /* 0008 */ char name[24];
  /* 0020 */ int field_0020;
  /* 0024 */ int field_0024;
  /* 0028 */ int field_0028;
  /* 002C */ int field_002C;
  /* 0030 */ int field_0030;
  /* 0034 */ int field_0034;
  /* 0038 */ int field_0038;
  /* 003C */ int field_003C;
  /* 0040 */ int field_0040;
  /* 0044 */ int field_0044;
  /* 0048 */ int field_0048;
  /* 004C */ char masterName[24];
  /* 0064 */ int field_0064;
  /* 0068 */ int field_0068;
  /* 006C */ int field_006C;
  /* 0070 */ char field_0070[80];
  /* 00C0 */ long field_00C0;
};

struct GuildNoticeRecord {
  /* 0000 */ int guildId;
  /* 0004 */ char subject[60];
  /* 0040 */ char notice[120];
};

struct GuildPositionUpdate {
  /* 0000 */ int field_0000;
  /* 0004 */ int field_0004;
  /* 0008 */ int field_0008;
  /* 000C */ int field_000C;
  /* 0010 */ char name[24];
};

class CIGuildInfo {
public:
  /* 0004 */ int field_0004;
  /* 0008 */ int field_0008;
  /* 000C */ char name[24];
  /* 0024 */ int field_0024;
  /* 0028 */ int field_0028;
  /* 002C */ int field_002C;
  /* 0030 */ int field_0030;
  /* 0034 */ int field_0034;
  /* 0038 */ int field_0038;
  /* 003C */ int field_003C;
  /* 0040 */ int field_0040;
  /* 0044 */ int field_0044;
  /* 0048 */ int field_0048;
  /* 004C */ int field_004C;
  /* 0050 */ char masterName[24];
  /* 0068 */ int field_0068;
  /* 006C */ int field_006C;
  /* 0070 */ char field_0070[80];
  /* 00C0 */ char unknown_00C0[184];
  /* 0178 */ int field_0178;
  /* 017C */ char unknown_017C[500];
  /* 0370 */ long field_0370;

  virtual ~CIGuildInfo();
};

static_assert(sizeof(GUILDALLYINFO) == 0x24, "");
static_assert(sizeof(GUILDBANISHINFO) == 0x3E, "");
static_assert(sizeof(GUILDMPOSITION) == 0x34, "");
static_assert(sizeof(GUILDMINFO) == 0x74, "");

class CIGuildInfoDB {
public:
  int ChangeGuildMaster(unsigned long guildId, unsigned long masterId, unsigned long newMasterId, unsigned long newMasterPosition);
  int DeleteGuildAllyInfo(unsigned long guildId);
  int DeleteGuildBanishInfo(unsigned long guildId);
  int DeleteGuildMPosition(unsigned long guildId);
  int DeleteGuildAllyInfo(unsigned long guildId, unsigned long opponentGuildId, int relation);
  int DeleteGuildBanishInfo(unsigned long guildId, unsigned long characterId);
  int DeleteGuild(unsigned long guildId);
  int DeleteGuildMInfo(unsigned long characterId);
  int DeleteGuildNotice(unsigned long guildId);
  int DeleteGuildSkill(unsigned long guildId);
  bool DeleteGuildStorage(unsigned long guildId);
  unsigned long GetGuildId(unsigned long characterId);
  bool GetGuildAgit(std::set<unsigned long>& guildIds);
  int GetGuildAllyInfo(unsigned long guildId, int* size, GUILDALLYINFO* allies);
  int GetGuildBanishInfo(unsigned long guildId, int* size, GUILDBANISHINFO* banishes);
  int GetGuildInfo(unsigned long guildId, GuildInfoRecord* info);
  int GetGuildMInfo(unsigned long guildId, int* size, GUILDMINFO* members);
  int GetGuildMPosition(unsigned long guildId, int* size, GUILDMPOSITION* positions);
  int GetGuildNotice(unsigned long guildId, GuildNoticeRecord* notice);
  std::pair<bool, unsigned long> GetGuildStorePermission(unsigned long guildId);
  int GetGuildSkill(unsigned long guildId, unsigned char* skillInfo, int* skillPoint);
  int InsertGuildAllyInfo(GUILDALLYINFO* ally);
  int InsertGuildBanishInfo(GUILDBANISHINFO* banish);
  int InsertGuildMPosition(GUILDMPOSITION* position);
  int InsertGuildMInfo(GUILDMINFO* member);
  int InsertGuildNotice(unsigned long guildId);
  void InsertGuildSkill(unsigned long guildId, int skillPoint);
  int InsertGuild(unsigned long masterId, const char* guildName);
  int UpdateGuildInfo(CIGuildInfo* guild);
  int UpdateGuildMember(unsigned long guildId, unsigned long characterId, int service, int memberExp, int memberExpLevel, int memberExpPoint);
  int UpdateGuildNotice(unsigned long guildId, const char* subject, const char* notice);
  bool UpdateGuildStorePermission(unsigned long guildId, unsigned long characterId, int permission);
  int UpdateGuildMInfoPosition(unsigned long guildId, unsigned long characterId, int positionId);
  bool UpdateGuildMPosition(unsigned long guildId, GuildPositionUpdate* position, int value1, int value2, int value3);
  int UpdateGuildSkill(unsigned long guildId, const unsigned char* skillInfo, int size, int skillPoint);
};

// OFFSET: 0x0041BD9C
// FUNCTION: fn_01005
int CIGuildInfoDB::ChangeGuildMaster(unsigned long guildId, unsigned long masterId, unsigned long newMasterId, unsigned long newMasterPosition) {
  int returnValue = 0;
  NODBCSessionHandler handler(g_characterDSN);
  SQLLEN indicator = 0;
  handler.fn_01921(1, SQL_PARAM_OUTPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &returnValue, 0, &indicator);
  handler.fn_01921(2, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &guildId, 0, &indicator);
  handler.fn_01921(3, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &masterId, 0, &indicator);
  handler.fn_01921(4, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &newMasterId, 0, &indicator);
  handler.fn_01921(5, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &newMasterPosition, 0, &indicator);

  SQLRETURN result = handler.fn_01922("{ ? = call usp_change_guild_master( ?, ?, ?, ? ) }");
  if (SQL_SUCCESS != result && SQL_SUCCESS_WITH_INFO != result) {
    if (SQL_NO_DATA != result) {
      handler.fn_02263("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\interserver\\iguildinfodb.cpp", 4335, nullptr);
      handler.fn_02260();
    }
    return 0;
  }

  result = handler.MoreResults();
  while (SQL_NO_DATA != result) {
    if (SQL_SUCCESS != result && SQL_SUCCESS_WITH_INFO != result) {
      handler.fn_02263("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\interserver\\iguildinfodb.cpp", 4347, nullptr);
      handler.fn_02260();
      return 0;
    }

    result = handler.MoreResults();
  }

  return returnValue;
}

// OFFSET: 0x0041BEF9
// FUNCTION: fn_01006
int CIGuildInfoDB::DeleteGuildAllyInfo(unsigned long guildId) {
  NODBCSessionHandler handler(g_characterDSN);
  SQLLEN indicator = 0;
  handler.fn_01921(1, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &guildId, 0, &indicator);

  SQLRETURN result = handler.fn_01922("{call DeleteGuildAllyInfo(?)}");
  if (SQL_SUCCESS != result && SQL_SUCCESS_WITH_INFO != result && SQL_NO_DATA != result) {
    handler.fn_02263("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\interserver\\iguildinfodb.cpp", 2484, nullptr);
    handler.fn_02260();
    return 0;
  }

  return 1;
}

// OFFSET: 0x0041BFB8
// FUNCTION: fn_01007
int CIGuildInfoDB::DeleteGuildBanishInfo(unsigned long guildId) {
  NODBCSessionHandler handler(g_characterDSN);
  SQLLEN indicator = 0;
  handler.fn_01921(1, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &guildId, 0, &indicator);

  SQLRETURN result = handler.fn_01922("{call DeleteGuildBanishInfo(?)}");
  if (SQL_SUCCESS != result && SQL_SUCCESS_WITH_INFO != result && SQL_NO_DATA != result) {
    handler.fn_02263("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\interserver\\iguildinfodb.cpp", 2550, nullptr);
    handler.fn_02260();
    return 0;
  }

  return 1;
}

// OFFSET: 0x0041C077
// FUNCTION: fn_01008
int CIGuildInfoDB::DeleteGuildMPosition(unsigned long guildId) {
  NODBCSessionHandler handler(g_characterDSN);
  SQLLEN indicator = 0;
  handler.fn_01921(1, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &guildId, 0, &indicator);

  SQLRETURN result = handler.fn_01922("{call DeleteGuildMPosition(?)}");
  if (SQL_SUCCESS != result && SQL_SUCCESS_WITH_INFO != result && SQL_NO_DATA != result) {
    handler.fn_02263("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\interserver\\iguildinfodb.cpp", 2617, nullptr);
    handler.fn_02260();
    return 0;
  }

  return 1;
}

// OFFSET: 0x0041C136
// FUNCTION: fn_01009
int CIGuildInfoDB::DeleteGuildAllyInfo(unsigned long guildId, unsigned long opponentGuildId, int relation) {
  NODBCSessionHandler handler(g_characterDSN);
  SQLLEN indicator = 0;
  handler.fn_01921(1, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &guildId, 0, &indicator);
  handler.fn_01921(2, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &opponentGuildId, 0, &indicator);
  handler.fn_01921(3, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &relation, 0, &indicator);

  SQLRETURN result = handler.fn_01922("{call DeleteGuildAllyInfo2(?, ?, ?)}");
  if (SQL_SUCCESS != result && SQL_SUCCESS_WITH_INFO != result && SQL_NO_DATA != result) {
    handler.fn_02263("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\interserver\\iguildinfodb.cpp", 3126, nullptr);
    handler.fn_02260();
    return 0;
  }

  return 1;
}

// OFFSET: 0x0041C229
// FUNCTION: fn_01010
int CIGuildInfoDB::DeleteGuildBanishInfo(unsigned long guildId, unsigned long characterId) {
  NODBCSessionHandler handler(g_characterDSN);
  SQLLEN indicator = 0;
  handler.fn_01921(1, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &guildId, 0, &indicator);
  handler.fn_01921(2, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &characterId, 0, &indicator);

  SQLRETURN result = handler.fn_01922("{call DeleteGuildBanishInfoByGID(?, ?)}");
  if (SQL_SUCCESS != result && SQL_SUCCESS_WITH_INFO != result && SQL_NO_DATA != result) {
    handler.fn_02263("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\interserver\\iguildinfodb.cpp", 3189, nullptr);
    handler.fn_02260();
    return 0;
  }

  return 1;
}

// OFFSET: 0x0041C302
// FUNCTION: fn_01011
int CIGuildInfoDB::DeleteGuild(unsigned long guildId) {
  NODBCSessionHandler handler(g_characterDSN);
  SQLLEN indicator = 0;
  handler.fn_01921(1, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &guildId, 0, &indicator);

  SQLRETURN result = handler.fn_01922("{call DeleteGuild(?)}");
  if (SQL_SUCCESS != result && SQL_SUCCESS_WITH_INFO != result && SQL_NO_DATA != result) {
    handler.fn_02263("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\interserver\\iguildinfodb.cpp", 2421, nullptr);
    handler.fn_02260();
    return 0;
  }

  return 1;
}

// OFFSET: 0x0041C3C1
// FUNCTION: fn_01012
int CIGuildInfoDB::DeleteGuildMInfo(unsigned long characterId) {
  NODBCSessionHandler handler(g_characterDSN);
  SQLLEN indicator = 0;
  handler.fn_01921(1, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &characterId, 0, &indicator);

  SQLRETURN result = handler.fn_01922("{call DeleteGuildMInfo(?)}");
  if (SQL_SUCCESS != result && SQL_SUCCESS_WITH_INFO != result && SQL_NO_DATA != result) {
    handler.fn_02263("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\interserver\\iguildinfodb.cpp", 2017, nullptr);
    handler.fn_02260();
    return 0;
  }

  return 1;
}

// OFFSET: 0x0041C480
// FUNCTION: fn_01013
int CIGuildInfoDB::DeleteGuildNotice(unsigned long guildId) {
  NODBCSessionHandler handler(g_characterDSN);
  SQLLEN indicator = 0;
  handler.fn_01921(1, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &guildId, 0, &indicator);

  SQLRETURN result = handler.fn_01922("{call DeleteGuildNotice(?)}");
  if (SQL_SUCCESS != result && SQL_SUCCESS_WITH_INFO != result && SQL_NO_DATA != result) {
    handler.fn_02263("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\interserver\\iguildinfodb.cpp", 3060, nullptr);
    handler.fn_02260();
    return 0;
  }

  return 1;
}

// OFFSET: 0x0041C53F
// FUNCTION: fn_01014
int CIGuildInfoDB::DeleteGuildSkill(unsigned long guildId) {
  NODBCSessionHandler handler(g_characterDSN);
  SQLLEN indicator = 0;
  handler.fn_01921(1, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &guildId, 0, &indicator);

  SQLRETURN result = handler.fn_01922("{call DeleteGuildSkill(?)}");
  if (SQL_SUCCESS != result && SQL_SUCCESS_WITH_INFO != result && SQL_NO_DATA != result) {
    handler.fn_02263("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\interserver\\iguildinfodb.cpp", 3740, nullptr);
    handler.fn_02260();
    return 0;
  }

  return 1;
}

// OFFSET: 0x0041C5FE
// FUNCTION: fn_01015
bool CIGuildInfoDB::DeleteGuildStorage(unsigned long guildId) {
  NODBCSessionHandler handler(g_characterDSN);
  SQLLEN indicator = 0;
  handler.fn_01921(1, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &guildId, 0, &indicator);

  SQLRETURN result = handler.fn_01922("{ call usp_DeleteGuildStorage( ? ) }");
  if (SQL_SUCCESS != result && SQL_SUCCESS_WITH_INFO != result) {
    if (SQL_NO_DATA != result) {
      handler.fn_02263("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\interserver\\iguildinfodb.cpp", 4281, nullptr);
      handler.fn_02260();
    }
    return false;
  }

  return true;
}

// OFFSET: 0x0041C6C4
// FUNCTION: fn_01016
unsigned long CIGuildInfoDB::GetGuildId(unsigned long characterId) {
  NODBCSessionHandler handler(g_characterDSN);
  SQLLEN indicator = 0;
  handler.fn_01921(1, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &characterId, 0, &indicator);

  SQLRETURN result = handler.fn_01922("{call GetGDIDByGID(?)}");
  if (SQL_SUCCESS != result && SQL_SUCCESS_WITH_INFO != result) {
    if (SQL_NO_DATA != result) {
      handler.fn_02263("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\interserver\\iguildinfodb.cpp", 1431, nullptr);
      handler.fn_02260();
    }
    return 0;
  }

  unsigned long guildId = 0;
  handler.fn_01920(1, SQL_C_SLONG, &guildId, 0, &indicator);

  result = handler.fn_01923();
  if (SQL_NO_DATA == result) {
    guildId = 0;
    return 0;
  }

  if (SQL_SUCCESS != result && SQL_SUCCESS_WITH_INFO != result) {
    handler.fn_02263("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\interserver\\iguildinfodb.cpp", 1446, nullptr);
    handler.fn_02260();
    return 0;
  }

  return guildId;
}

// OFFSET: 0x0041C7C7
// FUNCTION: fn_01017
bool CIGuildInfoDB::GetGuildAgit(std::set<unsigned long>& guildIds) {
  NODBCSessionHandler handler(g_characterDSN);
  SQLRETURN result = handler.fn_01922("{call GetGuildAgitDB}");
  if (SQL_SUCCESS != result && SQL_SUCCESS_WITH_INFO != result) {
    if (SQL_NO_DATA != result) {
      handler.fn_02263("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\interserver\\iguildinfodb.cpp", 3851, nullptr);
      handler.fn_02260();
    }
    return false;
  }

  unsigned long guildId = 0;
  SQLLEN indicator = 0;
  handler.fn_01920(1, SQL_C_SLONG, &guildId, 0, &indicator);

  while (true) {
    switch (handler.fn_01923()) {
    case SQL_SUCCESS:
    case SQL_SUCCESS_WITH_INFO:
      guildIds.insert(guildId);
      break;
    case SQL_NO_DATA:
      return true;
    default:
      handler.fn_02263("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\interserver\\iguildinfodb.cpp", 3876, nullptr);
      handler.fn_02260();
      return false;
    }
  }
}

// OFFSET: 0x0041C8C2
// FUNCTION: fn_01018
int CIGuildInfoDB::GetGuildAllyInfo(unsigned long guildId, int* size, GUILDALLYINFO* allies) {
  NODBCSessionHandler handler(g_characterDSN);
  SQLLEN indicator = 0;
  handler.fn_01921(1, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &guildId, 0, &indicator);

  SQLRETURN result = handler.fn_01922("{call GetGuildAllyInfo(?)}");
  if (SQL_SUCCESS != result && SQL_SUCCESS_WITH_INFO != result) {
    if (SQL_NO_DATA != result) {
      handler.fn_02263("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\interserver\\iguildinfodb.cpp", 919, nullptr);
      handler.fn_02260();
    }
    return 0;
  }

  SQLLEN textIndicator = SQL_NTS;
  int count = 0;
  GUILDALLYINFO record = {0};
  handler.fn_01920(1, SQL_C_SLONG, &record.field_0000, 0, &indicator);
  handler.fn_01920(2, SQL_C_SLONG, &record.field_0004, 0, &indicator);
  handler.fn_01920(3, SQL_C_CHAR, record.name, sizeof(record.name), &textIndicator);
  handler.fn_01920(4, SQL_C_SLONG, &record.field_0020, 0, &indicator);

  result = handler.fn_01923();
  while (SQL_NO_DATA != result) {
    if (SQL_SUCCESS != result && SQL_SUCCESS_WITH_INFO != result) {
      handler.fn_02263("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\interserver\\iguildinfodb.cpp", 940, nullptr);
      handler.fn_02260();
      return 0;
    }

    if (count > 6) {
      break;
    }

    memcpy(&allies[count], &record, sizeof(record));
    ++count;
    *size = count * sizeof(record);

    result = handler.fn_01923();
  }

  return count;
}

// OFFSET: 0x0041CA5F
// FUNCTION: fn_01019
int CIGuildInfoDB::GetGuildBanishInfo(unsigned long guildId, int* size, GUILDBANISHINFO* banishes) {
  NODBCSessionHandler handler(g_characterDSN);
  SQLLEN indicator = 0;
  SQLLEN textIndicator = SQL_NTS;
  int count = 0;
  handler.fn_01921(1, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &guildId, 0, &indicator);

  SQLRETURN result = handler.fn_01922("{call usp_get_guild_banish_info2(?)}");
  if (SQL_SUCCESS != result && SQL_SUCCESS_WITH_INFO != result) {
    if (SQL_NO_DATA != result) {
      handler.fn_02263("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\interserver\\iguildinfodb.cpp", 1136, nullptr);
      handler.fn_02260();
    }
    return 0;
  }

  GUILDBANISHINFO record;
  handler.fn_01920(1, SQL_C_SLONG, &record.field_0000, 0, &indicator);
  handler.fn_01920(2, SQL_C_CHAR, record.reason, 40, &textIndicator);
  handler.fn_01920(3, SQL_C_SLONG, &record.field_0036, 0, &indicator);
  handler.fn_01920(4, SQL_C_SLONG, &record.field_003A, 0, &indicator);

  result = handler.fn_01923();
  while (SQL_NO_DATA != result) {
    if (SQL_SUCCESS != result && SQL_SUCCESS_WITH_INFO != result) {
      handler.fn_02263("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\interserver\\iguildinfodb.cpp", 1194, nullptr);
      handler.fn_02260();
      return 0;
    }

    if (count > 20) {
      break;
    }

    memcpy(&banishes[count], &record, sizeof(record));
    ++count;
    *size = count * sizeof(record);

    result = handler.fn_01923();
  }

  return count;
}

// OFFSET: 0x0041CBF8
// FUNCTION: fn_01020
int CIGuildInfoDB::GetGuildInfo(unsigned long guildId, GuildInfoRecord* info) {
  NODBCSessionHandler handler(g_characterDSN);
  SQLLEN indicator = 0;
  handler.fn_01921(1, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &guildId, 0, &indicator);

  SQLRETURN result = handler.fn_01922("{call usp_get_guild_info( ? ) }");
  if (SQL_SUCCESS != result && SQL_SUCCESS_WITH_INFO != result) {
    if (SQL_NO_DATA != result) {
      handler.fn_02263("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\interserver\\iguildinfodb.cpp", 403, nullptr);
      handler.fn_02260();
    }
    return 0;
  }

  SQLLEN textIndicator = SQL_NTS;
  SQLLEN timeIndicator = SQL_NTS;
  SQL_TIMESTAMP_STRUCT timestamp;
  handler.fn_01920(1, SQL_C_SLONG, &info->field_0000, 0, &indicator);
  handler.fn_01920(2, SQL_C_SLONG, &info->field_0004, 0, &indicator);
  handler.fn_01920(3, SQL_C_CHAR, info->name, sizeof(info->name), &textIndicator);
  handler.fn_01920(4, SQL_C_SLONG, &info->field_0024, 0, &indicator);
  handler.fn_01920(5, SQL_C_SLONG, &info->field_002C, 0, &indicator);
  handler.fn_01920(6, SQL_C_SLONG, &info->field_0030, 0, &indicator);
  handler.fn_01920(7, SQL_C_SLONG, &info->field_0034, 0, &indicator);
  handler.fn_01920(8, SQL_C_SLONG, &info->field_0038, 0, &indicator);
  handler.fn_01920(9, SQL_C_SLONG, &info->field_003C, 0, &indicator);
  handler.fn_01920(10, SQL_C_SLONG, &info->field_0040, 0, &indicator);
  handler.fn_01920(11, SQL_C_SLONG, &info->field_0044, 0, &indicator);
  handler.fn_01920(12, SQL_C_SLONG, &info->field_0048, 0, &indicator);
  handler.fn_01920(13, SQL_C_CHAR, info->masterName, sizeof(info->masterName), &textIndicator);
  handler.fn_01920(14, SQL_C_SLONG, &info->field_0064, 0, &indicator);
  handler.fn_01920(15, SQL_C_SLONG, &info->field_0068, 0, &indicator);
  handler.fn_01920(16, SQL_C_SLONG, &info->field_006C, 0, &indicator);
  handler.fn_01920(17, SQL_C_CHAR, info->field_0070, sizeof(info->field_0070), &textIndicator);
  handler.fn_01920(18, SQL_C_SLONG, &info->field_0020, 0, &indicator);
  handler.fn_01920(19, SQL_C_TYPE_TIMESTAMP, &timestamp, 8, &timeIndicator);

  result = handler.fn_01923();
  if (SQL_NO_DATA == result) {
    return 0;
  }

  if (SQL_SUCCESS != result && SQL_SUCCESS_WITH_INFO != result) {
    handler.fn_02263("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\interserver\\iguildinfodb.cpp", 446, nullptr);
    handler.fn_02260();
    return 0;
  }

  info->field_00C0 = 0;
  if (SQL_NULL_DATA != timeIndicator) {
    tm time = {0};
    time.tm_year = timestamp.year - 1900;
    time.tm_mon = timestamp.month - 1;
    time.tm_mday = timestamp.day;
    time.tm_hour = timestamp.hour;
    time.tm_min = timestamp.minute;
    time.tm_sec = timestamp.second;
    info->field_00C0 = _mktime32(&time);
  }

  return 1;
}

// OFFSET: 0x0041CEDB
// FUNCTION: fn_01021
int CIGuildInfoDB::GetGuildMInfo(unsigned long guildId, int* size, GUILDMINFO* members) {
  NODBCSessionHandler handler(g_characterDSN);
  SQLLEN indicator = 0;
  SQLLEN textIndicator = SQL_NTS;
  int count = 0;
  handler.fn_01921(1, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &guildId, 0, &indicator);

  SQLRETURN result = handler.fn_01922("{call usp_get_guild_member_Inof2(?)}");
  if (SQL_SUCCESS != result && SQL_SUCCESS_WITH_INFO != result) {
    if (SQL_NO_DATA != result) {
      handler.fn_02263("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\interserver\\iguildinfodb.cpp", 729, nullptr);
      handler.fn_02260();
    }
    return 0;
  }

  GUILDMINFO record;
  handler.fn_01920(1, SQL_C_SLONG, &record.field_0000, 0, &indicator);
  handler.fn_01920(2, SQL_C_SLONG, &record.field_001C, 0, &indicator);
  handler.fn_01920(3, SQL_C_SLONG, &record.field_006C, 0, &indicator);
  handler.fn_01920(4, SQL_C_CHAR, record.memo, sizeof(record.memo), &textIndicator);
  handler.fn_01920(5, SQL_C_SLONG, &record.field_0052, 0, &indicator);
  handler.fn_01920(6, SQL_C_SLONG, &record.field_0056, 0, &indicator);
  handler.fn_01920(7, SQL_C_SLONG, &record.field_005A, 0, &indicator);
  handler.fn_01920(8, SQL_C_SLONG, &record.field_005E, 0, &indicator);
  handler.fn_01920(9, SQL_C_SLONG, &record.field_0062, 0, &indicator);
  record.field_006A = 0;
  record.field_0068 = 0;
  record.field_0066 = 0;

  result = handler.fn_01923();
  while (SQL_NO_DATA != result) {
    if (SQL_SUCCESS != result && SQL_SUCCESS_WITH_INFO != result) {
      handler.fn_02263("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\interserver\\iguildinfodb.cpp", 802, nullptr);
      handler.fn_02260();
      return 0;
    }

    if (record.field_001C != 0) {
      if (count >= 76) {
        break;
      }

      memcpy(&members[count], &record, sizeof(record));
      ++count;
      *size = count * sizeof(record);
    }

    result = handler.fn_01923();
  }

  return count;
}

// OFFSET: 0x0041D159
// FUNCTION: fn_01022
int CIGuildInfoDB::GetGuildMPosition(unsigned long guildId, int* size, GUILDMPOSITION* positions) {
  NODBCSessionHandler handler(g_characterDSN);
  SQLLEN indicator = 0;
  handler.fn_01921(1, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &guildId, 0, &indicator);

  SQLRETURN result = handler.fn_01922("{call usp_GetGuildMPositionDB(?)}");
  if (SQL_SUCCESS != result && SQL_SUCCESS_WITH_INFO != result) {
    if (SQL_NO_DATA != result) {
      handler.fn_02263("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\interserver\\iguildinfodb.cpp", 1296, nullptr);
      handler.fn_02260();
    }
    return 0;
  }

  SQLLEN textIndicator = SQL_NTS;
  int count = 0;
  GUILDMPOSITION record;
  handler.fn_01920(1, SQL_C_SLONG, &record.field_0000, 0, &indicator);
  handler.fn_01920(2, SQL_C_SLONG, &record.field_0004, 0, &indicator);
  handler.fn_01920(3, SQL_C_CHAR, record.name, sizeof(record.name), &textIndicator);
  handler.fn_01920(4, SQL_C_SLONG, &record.field_0028, 0, &indicator);
  handler.fn_01920(5, SQL_C_SLONG, &record.field_0020, 0, &indicator);
  handler.fn_01920(6, SQL_C_SLONG, &record.field_0024, 0, &indicator);
  handler.fn_01920(7, SQL_C_SLONG, &record.field_002C, 0, &indicator);
  handler.fn_01920(8, SQL_C_SLONG, &record.field_0030, 0, &indicator);

  result = handler.fn_01923();
  while (SQL_NO_DATA != result) {
    if (SQL_SUCCESS != result && SQL_SUCCESS_WITH_INFO != result) {
      handler.fn_02263("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\interserver\\iguildinfodb.cpp", 1333, nullptr);
      handler.fn_02260();
      return 0;
    }

    if (count > 20) {
      break;
    }

    memcpy(&positions[count], &record, sizeof(record));
    ++count;
    *size = count * sizeof(record);

    result = handler.fn_01923();
  }

  return count;
}

// OFFSET: 0x0041D33E
// FUNCTION: fn_01023
int CIGuildInfoDB::GetGuildNotice(unsigned long guildId, GuildNoticeRecord* notice) {
  NODBCSessionHandler handler(g_characterDSN);
  SQLLEN indicator = 0;
  handler.fn_01921(1, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &guildId, 0, &indicator);

  SQLRETURN result = handler.fn_01922("{call GetGuildNoticeDB(?)}");
  if (SQL_SUCCESS != result && SQL_SUCCESS_WITH_INFO != result) {
    if (SQL_NO_DATA != result) {
      handler.fn_02263("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\interserver\\iguildinfodb.cpp", 1041, nullptr);
      handler.fn_02260();
    }
    return 0;
  }

  SQLLEN textIndicator = SQL_NTS;
  handler.fn_01920(1, SQL_C_SLONG, &notice->guildId, 0, &indicator);
  handler.fn_01920(2, SQL_C_CHAR, notice->subject, sizeof(notice->subject), &textIndicator);
  handler.fn_01920(3, SQL_C_CHAR, notice->notice, sizeof(notice->notice), &textIndicator);

  result = handler.fn_01923();
  if (SQL_NO_DATA == result) {
    return 0;
  }

  if (SQL_SUCCESS != result && SQL_SUCCESS_WITH_INFO != result) {
    handler.fn_02263("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\interserver\\iguildinfodb.cpp", 1059, nullptr);
    handler.fn_02260();
    return 0;
  }

  return 1;
}

// OFFSET: 0x0041D46B
// FUNCTION: fn_01024
std::pair<bool, unsigned long> CIGuildInfoDB::GetGuildStorePermission(unsigned long guildId) {
  NODBCSessionHandler handler(g_characterDSN);
  SQLLEN indicator = 0;
  handler.fn_01921(1, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &guildId, 0, &indicator);

  SQLRETURN result = handler.fn_01922("{ call usp_GetGuildStorePermGID( ? ) }");
  if (SQL_SUCCESS != result && SQL_SUCCESS_WITH_INFO != result) {
    if (SQL_NO_DATA != result) {
      handler.fn_02263("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\interserver\\iguildinfodb.cpp", 4111, nullptr);
      handler.fn_02260();
    }
    return std::pair<bool, unsigned long>(false, 0);
  }

  unsigned long characterId = 0;
  handler.fn_01920(1, SQL_C_SLONG, &characterId, 0, &indicator);

  result = handler.fn_01923();
  if (SQL_SUCCESS != result && SQL_SUCCESS_WITH_INFO != result && SQL_NO_DATA != result) {
    handler.fn_02263("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\interserver\\iguildinfodb.cpp", 4124, nullptr);
    handler.fn_02260();
    return std::pair<bool, unsigned long>(false, 0);
  }

  return std::pair<bool, unsigned long>(true, characterId);
}

// OFFSET: 0x0041D584
// FUNCTION: fn_01025
int CIGuildInfoDB::GetGuildSkill(unsigned long guildId, unsigned char* skillInfo, int* skillPoint) {
  NODBCSessionHandler handler(g_characterDSN);
  unsigned long id = guildId;
  SQLLEN indicator = 0;
  handler.fn_01921(1, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &id, 0, &indicator);

  SQLRETURN result = handler.fn_01922("{call GetGuildSkill(?)}");
  if (SQL_SUCCESS != result && SQL_SUCCESS_WITH_INFO != result) {
    if (SQL_NO_DATA != result) {
      handler.fn_02263("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\interserver\\iguildinfodb.cpp", 3344, nullptr);
      handler.fn_02260();
    }
    return -1;
  }

  SQLLEN pointIndicator = 0;
  SQLLEN skillIndicator = SQL_NTS;
  handler.fn_01920(1, SQL_C_BINARY, skillInfo, 300, &skillIndicator);
  handler.fn_01920(2, SQL_C_SLONG, skillPoint, 0, &pointIndicator);

  result = handler.fn_01923();
  if (SQL_NO_DATA == result) {
    return 0;
  }

  if (SQL_SUCCESS != result && SQL_SUCCESS_WITH_INFO != result) {
    handler.fn_02263("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\interserver\\iguildinfodb.cpp", 3358, nullptr);
    handler.fn_02260();
    return -1;
  }

  return skillIndicator;
}

// OFFSET: 0x0041D6A9
// FUNCTION: fn_01026
int CIGuildInfoDB::InsertGuildAllyInfo(GUILDALLYINFO* ally) {
  NODBCSessionHandler handler(g_characterDSN);
  SQLLEN indicator = 0;
  SQLLEN textIndicator = SQL_NTS;
  handler.fn_01921(1, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &ally->field_0000, 0, &indicator);
  handler.fn_01921(2, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &ally->field_0004, 0, &indicator);
  handler.fn_01921(3, SQL_PARAM_INPUT, SQL_C_CHAR, SQL_VARCHAR, sizeof(ally->name), 0, ally->name, 0, &textIndicator);
  handler.fn_01921(4, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &ally->field_0020, 0, &indicator);

  SQLRETURN result = handler.fn_01922("{call InsertGuildAllyInfo(?,?,?,?)}");
  if (SQL_SUCCESS != result && SQL_SUCCESS_WITH_INFO != result) {
    if (SQL_NO_DATA != result) {
      handler.fn_02263("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\interserver\\iguildinfodb.cpp", 2196, nullptr);
      handler.fn_02260();
    }
    return -1;
  }

  return 1;
}

// OFFSET: 0x0041D7C2
// FUNCTION: fn_01027
int CIGuildInfoDB::InsertGuildBanishInfo(GUILDBANISHINFO* banish) {
  NODBCSessionHandler handler(g_characterDSN);
  SQLLEN indicator = 0;
  SQLLEN textIndicator = SQL_NTS;
  handler.fn_01921(1, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &banish->field_0000, 0, &indicator);
  handler.fn_01921(2, SQL_PARAM_INPUT, SQL_C_CHAR, SQL_VARCHAR, 40, 0, banish->reason, 0, &textIndicator);
  handler.fn_01921(3, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &banish->field_0036, 0, &indicator);
  handler.fn_01921(4, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &banish->field_003A, 0, &indicator);

  SQLRETURN result = handler.fn_01922("{call usp_insert_guild_banish_info2(?,?,?,?)}");
  if (SQL_SUCCESS != result && SQL_SUCCESS_WITH_INFO != result) {
    if (SQL_NO_DATA != result) {
      handler.fn_02263("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\interserver\\iguildinfodb.cpp", 2108, nullptr);
      handler.fn_02260();
    }
    return -1;
  }

  return 1;
}

// OFFSET: 0x0041D8DB
// FUNCTION: fn_01028
int CIGuildInfoDB::InsertGuildMPosition(GUILDMPOSITION* position) {
  NODBCSessionHandler handler(g_characterDSN);
  SQLLEN indicator = 0;
  SQLLEN textIndicator = SQL_NTS;
  handler.fn_01921(1, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &position->field_0000, 0, &indicator);
  handler.fn_01921(2, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &position->field_0004, 0, &indicator);
  handler.fn_01921(3, SQL_PARAM_INPUT, SQL_C_CHAR, SQL_VARCHAR, sizeof(position->name), 0, position->name, 0, &textIndicator);
  handler.fn_01921(4, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &position->field_0028, 0, &indicator);
  handler.fn_01921(5, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &position->field_0020, 0, &indicator);
  handler.fn_01921(6, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &position->field_0024, 0, &indicator);
  handler.fn_01921(7, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &position->field_002C, 0, &indicator);
  handler.fn_01921(8, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &position->field_0030, 0, &indicator);

  SQLRETURN result = handler.fn_01922("{call usp_InsertGuildMPosition(?,?,?,?,?,?,?,?)}");
  if (SQL_SUCCESS != result && SQL_SUCCESS_WITH_INFO != result) {
    if (SQL_NO_DATA != result) {
      handler.fn_02263("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\interserver\\iguildinfodb.cpp", 2289, nullptr);
      handler.fn_02260();
    }
    return -1;
  }

  return 1;
}

// OFFSET: 0x0041DA61
// FUNCTION: fn_01029
int CIGuildInfoDB::InsertGuildMInfo(GUILDMINFO* member) {
  NODBCSessionHandler handler(g_characterDSN);
  SQLLEN indicator = 0;
  SQLLEN textIndicator = SQL_NTS;
  handler.fn_01921(1, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &member->field_0000, 0, &indicator);
  handler.fn_01921(2, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &member->field_001C, 0, &indicator);
  handler.fn_01921(3, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &member->field_006C, 0, &indicator);
  handler.fn_01921(4, SQL_PARAM_INPUT, SQL_C_CHAR, SQL_VARCHAR, sizeof(member->memo), 0, member->memo, 0, &textIndicator);
  handler.fn_01921(5, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &member->field_0052, 0, &indicator);
  handler.fn_01921(6, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &member->field_0056, 0, &indicator);
  handler.fn_01921(7, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &member->field_005A, 0, &indicator);
  handler.fn_01921(8, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &member->field_005E, 0, &indicator);
  handler.fn_01921(9, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &member->field_0062, 0, &indicator);

  SQLRETURN result = handler.fn_01922("{call usp_insert_guild_member_info2(?,?,?,?,?,?,?,?,?)}");
  if (SQL_SUCCESS != result && SQL_SUCCESS_WITH_INFO != result) {
    if (SQL_NO_DATA != result) {
      handler.fn_02263("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\interserver\\iguildinfodb.cpp", 1923, nullptr);
      handler.fn_02260();
    }
    return -1;
  }

  return 1;
}

// OFFSET: 0x0041DC03
// FUNCTION: fn_01030
int CIGuildInfoDB::InsertGuildNotice(unsigned long guildId) {
  NODBCSessionHandler handler(g_characterDSN);
  SQLLEN indicator = 0;
  handler.fn_01921(1, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &guildId, 0, &indicator);

  SQLRETURN result = handler.fn_01922("{call InsertGuildNotice(?)}");
  if (SQL_SUCCESS != result && SQL_SUCCESS_WITH_INFO != result) {
    if (SQL_NO_DATA != result) {
      handler.fn_02263("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\interserver\\iguildinfodb.cpp", 2929, nullptr);
      handler.fn_02260();
    }
    return -1;
  }

  return 1;
}

// OFFSET: 0x0041DCC1
// FUNCTION: fn_01031
void CIGuildInfoDB::InsertGuildSkill(unsigned long guildId, int skillPoint) {
  NODBCSessionHandler handler(g_characterDSN);
  SQLLEN indicator = 0;
  handler.fn_01921(1, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &guildId, 0, &indicator);
  handler.fn_01921(2, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &skillPoint, 0, &indicator);

  SQLRETURN result = handler.fn_01922("{call InsertGuildSkill(?, ?)}");
  if (SQL_SUCCESS != result && SQL_SUCCESS_WITH_INFO != result && SQL_NO_DATA != result) {
    handler.fn_02263("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\interserver\\iguildinfodb.cpp", 3680, nullptr);
    handler.fn_02260();
  }
}

// OFFSET: 0x0041DD94
// FUNCTION: fn_01032
int CIGuildInfoDB::InsertGuild(unsigned long masterId, const char* guildName) {
  NODBCSessionHandler handler(g_characterDSN);
  SQLLEN textIndicator = SQL_NTS;
  char name[24] = {0};
  SQLLEN indicator = 0;
  memcpy(name, guildName, sizeof(name));
  handler.fn_01921(1, SQL_PARAM_INPUT, SQL_C_CHAR, SQL_VARCHAR, sizeof(name), 0, name, 0, &textIndicator);
  handler.fn_01921(2, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &masterId, 0, &indicator);

  SQLRETURN result = handler.fn_01922("{call usp_InsertGuild2( ?, ? )}");
  if (SQL_SUCCESS != result && SQL_SUCCESS_WITH_INFO != result) {
    if (SQL_NO_DATA != result) {
      handler.fn_02263("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\interserver\\iguildinfodb.cpp", 39, nullptr);
      handler.fn_02260();
    }
    return -1;
  }

  int guildId = 0;
  handler.fn_01920(1, SQL_C_SLONG, &guildId, 0, nullptr);

  result = handler.fn_01923();
  if (SQL_SUCCESS != result && SQL_SUCCESS_WITH_INFO != result) {
    if (SQL_NO_DATA != result) {
      handler.fn_02263("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\interserver\\iguildinfodb.cpp", 52, nullptr);
      handler.fn_02260();
    }
    return -1;
  }

  return guildId;
}

// OFFSET: 0x0041DED7
// FUNCTION: fn_01033
int CIGuildInfoDB::UpdateGuildInfo(CIGuildInfo* guild) {
  NODBCSessionHandler handler(g_characterDSN);
  SQLLEN indicator = 0;
  SQLLEN textIndicator = SQL_NTS;
  SQLLEN timeIndicator = SQL_NTS;
  int value0004 = guild->field_0004;
  int value0008 = guild->field_0008;
  int value0028 = guild->field_0028;
  int value0030 = guild->field_0030;
  int value0034 = guild->field_0034;
  int value0038 = guild->field_0038;
  int value003C = guild->field_003C;
  int value0040 = guild->field_0040;
  int value0044 = guild->field_0044;
  int value0048 = guild->field_0048;
  int value004C = guild->field_004C;
  int value0068 = guild->field_0068;
  int value006C = guild->field_006C;
  int value0178 = guild->field_0178;
  int value0024 = guild->field_0024;
  TimeValue time(guild->field_0370);
  SQL_TIMESTAMP_STRUCT timestamp = time.fn_02625();
  handler.fn_01921(1, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &value0004, 0, &indicator);
  handler.fn_01921(2, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &value0008, 0, &indicator);
  handler.fn_01921(3, SQL_PARAM_INPUT, SQL_C_CHAR, SQL_VARCHAR, sizeof(guild->name), 0, guild->name, 0, &textIndicator);
  handler.fn_01921(4, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &value0028, 0, &indicator);
  handler.fn_01921(5, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &value0030, 0, &indicator);
  handler.fn_01921(6, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &value0034, 0, &indicator);
  handler.fn_01921(7, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &value0038, 0, &indicator);
  handler.fn_01921(8, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &value003C, 0, &indicator);
  handler.fn_01921(9, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &value0040, 0, &indicator);
  handler.fn_01921(10, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &value0044, 0, &indicator);
  handler.fn_01921(11, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &value0048, 0, &indicator);
  handler.fn_01921(12, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &value004C, 0, &indicator);
  handler.fn_01921(13, SQL_PARAM_INPUT, SQL_C_CHAR, SQL_VARCHAR, sizeof(guild->masterName), 0, guild->masterName, 0, &textIndicator);
  handler.fn_01921(14, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &value0068, 0, &indicator);
  handler.fn_01921(15, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &value0178, 0, &indicator);
  handler.fn_01921(16, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &value006C, 0, &indicator);
  handler.fn_01921(17, SQL_PARAM_INPUT, SQL_C_CHAR, SQL_VARCHAR, sizeof(guild->field_0070), 0, guild->field_0070, 0, &textIndicator);
  handler.fn_01921(18, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &value0024, 0, &indicator);
  handler.fn_01921(19, SQL_PARAM_INPUT, SQL_C_TYPE_TIMESTAMP, SQL_TYPE_TIMESTAMP, 22, 0, &timestamp, sizeof(timestamp), &timeIndicator);

  SQLRETURN result = handler.fn_01922("{call UpdateGuildInfo2( ?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?)}");
  if (SQL_SUCCESS != result && SQL_SUCCESS_WITH_INFO != result) {
    if (SQL_NO_DATA != result) {
      handler.fn_02263("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\interserver\\iguildinfodb.cpp", 1578, nullptr);
      handler.fn_02260();
    }
    return -1;
  }

  return 1;
}

// OFFSET: 0x0041E22B
// FUNCTION: fn_01034
int CIGuildInfoDB::UpdateGuildMember(unsigned long guildId, unsigned long characterId, int service, int memberExp, int memberExpLevel, int memberExpPoint) {
  NODBCSessionHandler handler(g_characterDSN);
  SQLLEN indicator = 0;
  handler.fn_01921(1, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &guildId, 0, &indicator);
  handler.fn_01921(2, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &characterId, 0, &indicator);
  handler.fn_01921(3, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &service, 0, &indicator);
  handler.fn_01921(4, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &memberExp, 0, &indicator);
  handler.fn_01921(5, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &memberExpLevel, 0, &indicator);
  handler.fn_01921(6, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &memberExpPoint, 0, &indicator);

  SQLRETURN result = handler.fn_01922("{call UpdateGuildMember(?,?,?,?,?,?)}");
  if (SQL_SUCCESS != result && SQL_SUCCESS_WITH_INFO != result) {
    if (SQL_NO_DATA != result) {
      handler.fn_02263("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\interserver\\iguildinfodb.cpp", 3273, nullptr);
      handler.fn_02260();
    }
    return 0;
  }

  return 1;
}

// OFFSET: 0x0041E36C
// FUNCTION: fn_01035
int CIGuildInfoDB::UpdateGuildNotice(unsigned long guildId, const char* subject, const char* notice) {
  NODBCSessionHandler handler(g_characterDSN);
  SQLLEN indicator = 0;
  SQLLEN textIndicator = SQL_NTS;
  handler.fn_01921(1, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &guildId, 0, &indicator);
  handler.fn_01921(2, SQL_PARAM_INPUT, SQL_C_CHAR, SQL_VARCHAR, 60, 0, const_cast<char*>(subject), 0, &textIndicator);
  handler.fn_01921(3, SQL_PARAM_INPUT, SQL_C_CHAR, SQL_VARCHAR, 120, 0, const_cast<char*>(notice), 0, &textIndicator);

  SQLRETURN result = handler.fn_01922("{call UpdateGuildNotice(?,?,?)}");
  if (SQL_SUCCESS != result && SQL_SUCCESS_WITH_INFO != result) {
    if (SQL_NO_DATA != result) {
      handler.fn_02263("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\interserver\\iguildinfodb.cpp", 2995, nullptr);
      handler.fn_02260();
    }
    return 0;
  }

  return 1;
}

// OFFSET: 0x0041E464
// FUNCTION: fn_01036
bool CIGuildInfoDB::UpdateGuildStorePermission(unsigned long guildId, unsigned long characterId, int permission) {
  NODBCSessionHandler handler(g_characterDSN);
  SQLLEN indicator = 0;
  handler.fn_01921(1, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &guildId, 0, &indicator);
  handler.fn_01921(2, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &characterId, 0, &indicator);
  handler.fn_01921(3, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &permission, 0, &indicator);

  SQLRETURN result = handler.fn_01922("{ call usp_UpdateGuildStorePermGID2( ?, ?, ? ) }");
  if (SQL_SUCCESS != result && SQL_SUCCESS_WITH_INFO != result) {
    if (SQL_NO_DATA != result) {
      handler.fn_02263("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\interserver\\iguildinfodb.cpp", 4187, nullptr);
      handler.fn_02260();
    }
    return false;
  }

  return true;
}

// OFFSET: 0x0041E560
// FUNCTION: fn_01037
int CIGuildInfoDB::UpdateGuildMInfoPosition(unsigned long guildId, unsigned long characterId, int positionId) {
  NODBCSessionHandler handler(g_characterDSN);
  SQLLEN indicator = 0;
  handler.fn_01921(1, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &guildId, 0, &indicator);
  handler.fn_01921(2, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &characterId, 0, &indicator);
  handler.fn_01921(3, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &positionId, 0, &indicator);

  SQLRETURN result = handler.fn_01922("{call UpdateGuildMInfoPos(?,?,?)}");
  if (SQL_SUCCESS != result && SQL_SUCCESS_WITH_INFO != result) {
    if (SQL_NO_DATA != result) {
      handler.fn_02263("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\interserver\\iguildinfodb.cpp", 2792, nullptr);
      handler.fn_02260();
    }
    return 0;
  }

  return 1;
}

// OFFSET: 0x0041E653
// FUNCTION: fn_01038
bool CIGuildInfoDB::UpdateGuildMPosition(unsigned long guildId, GuildPositionUpdate* position, int value1, int value2, int value3) {
  NODBCSessionHandler handler(g_characterDSN);
  SQLLEN indicator = 0;
  SQLLEN textIndicator = SQL_NTS;
  handler.fn_01921(1, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &guildId, 0, &indicator);
  handler.fn_01921(2, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &position->field_0000, 0, &indicator);
  handler.fn_01921(3, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &position->field_000C, 0, &indicator);
  handler.fn_01921(4, SQL_PARAM_INPUT, SQL_C_CHAR, SQL_VARCHAR, sizeof(position->name), 0, position->name, 0, &textIndicator);
  handler.fn_01921(5, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &value1, 0, &indicator);
  handler.fn_01921(6, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &value2, 0, &indicator);
  handler.fn_01921(7, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &value3, 0, &indicator);

  SQLRETURN result = handler.fn_01922("{call usp_UpdateGuildMPos(?,?,?,?,?,?,?)}");
  if (SQL_SUCCESS != result && SQL_SUCCESS_WITH_INFO != result) {
    if (SQL_NO_DATA != result) {
      handler.fn_02263("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\interserver\\iguildinfodb.cpp", 2691, nullptr);
      handler.fn_02260();
    }
    return false;
  }

  return true;
}

// OFFSET: 0x0041E7CA
// FUNCTION: fn_01039
int CIGuildInfoDB::UpdateGuildSkill(unsigned long guildId, const unsigned char* skillInfo, int size, int skillPoint) {
  NODBCSessionHandler handler(g_characterDSN);

  if (size > 0) {
    unsigned char buffer[300];
    memset(buffer, 0, sizeof(buffer));
    SQLLEN indicator = 0;
    SQLLEN skillIndicator = size;
    SQLLEN pointIndicator = 0;
    handler.fn_01921(1, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &guildId, 0, &indicator);
    handler.fn_01921(2, SQL_PARAM_INPUT, SQL_C_BINARY, SQL_VARBINARY, size, 0, buffer, 0, &skillIndicator);
    handler.fn_01921(3, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &skillPoint, 0, &pointIndicator);
    memcpy(buffer, skillInfo, size);

    SQLRETURN result = handler.fn_01922("{call UpdateGuildSkill(?, ?, ?)}");
    if (SQL_SUCCESS != result && SQL_SUCCESS_WITH_INFO != result) {
      if (SQL_NO_DATA != result) {
        handler.fn_02263("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\interserver\\iguildinfodb.cpp", 3542, nullptr);
        handler.fn_02260();
      }
      return 0;
    }
  } else {
    SQLLEN indicator = 0;
    handler.fn_01921(1, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &guildId, 0, &indicator);

    SQLRETURN result = handler.fn_01922("update skill set skillInfo=NULL where GDID = ?");
    if (SQL_SUCCESS != result && SQL_SUCCESS_WITH_INFO != result) {
      if (SQL_NO_DATA != result) {
        handler.fn_02263("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\interserver\\iguildinfodb.cpp", 3557, nullptr);
        handler.fn_02260();
      }
      return 0;
    }
  }

  return 1;
}
