#include <windows.h>
#include <sql.h>
#include <sqlext.h>
#include <cstring>
#include <string>

#include "RagnarokServer/InterServer/PartyDB.h"
#include "RagnarokServer/shared/Guild/GuildDB.h"

class NODBCSessionHandler {
public:
  /* 0004 */ bool m_ready;
  /* 0008 */ void* m_session;
  /* 000C */ SQLHSTMT m_statement;

  NODBCSessionHandler(std::string databaseName);
  virtual ~NODBCSessionHandler();

  SQLRETURN BindCol(SQLUSMALLINT column, SQLSMALLINT targetType, SQLPOINTER value, SQLLEN bufferLength, SQLLEN* indicator);
  SQLRETURN BindParameter(SQLUSMALLINT parameter, SQLSMALLINT inputOutputType, SQLSMALLINT valueType, SQLSMALLINT parameterType, SQLULEN columnSize,
                     SQLSMALLINT decimalDigits, SQLPOINTER value, SQLLEN bufferLength, SQLLEN* indicator);
  SQLRETURN ExecDirect(std::string query);
  SQLRETURN Fetch();
  void OutputErrorString(const char* file, int line, const char* message);
  void Disconnect();
};

// OFFSET: 0x00450D69
// FUNCTION: fn_02620
CGuildDB::CGuildDB() {
}

// OFFSET: 0x00450D72
// FUNCTION: fn_02621
CGuildDB::~CGuildDB() {
}

// OFFSET: 0x00450D9B
// FUNCTION: fn_02623
std::string CGuildDB::GetGuildName(unsigned long guildId) {
  NODBCSessionHandler session(g_characterDSN);
  char guildName[24] = {};
  SQLLEN length = 0;
  session.BindParameter(1, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &guildId, 0, &length);
  SQLRETURN result = session.ExecDirect("{ call GetGuildName( ? ) }");
  if (SQL_SUCCESS != result && SQL_SUCCESS_WITH_INFO != result) {
    if (SQL_NO_DATA != result) {
      session.OutputErrorString("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\shared\\guild\\guilddb.cpp", 132, NULL);
      session.Disconnect();
    }
    return std::string(guildName);
  }

  SQLLEN nameLength = SQL_NTS;
  session.BindCol(1, SQL_C_CHAR, guildName, sizeof(guildName), &nameLength);
  result = session.Fetch();
  if (SQL_NO_DATA != result && SQL_SUCCESS != result && SQL_SUCCESS_WITH_INFO != result) {
    session.OutputErrorString("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\shared\\guild\\guilddb.cpp", 147, NULL);
    session.Disconnect();
  }
  return std::string(guildName);
}
