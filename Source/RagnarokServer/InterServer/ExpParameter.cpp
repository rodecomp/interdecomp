#include <windows.h>
#include <sql.h>
#include <sqlext.h>
#include <string>

#include "RagnarokServer/InterServer/ExpParameter.h"
#include "RagnarokServer/shared/NODBCSessionHandler.h"

// GLOBAL: gl_00054
const char* g_scriptDSN = "script";

// OFFSET: 0x00418D96
// FUNCTION: fn_00916
CExpParameter::CExpParameter() {
}

// OFFSET: 0x00418DC1
// FUNCTION: fn_00917
CExpParameter::~CExpParameter() {
}

// OFFSET: 0x00418E2F
// FUNCTION: fn_00919
void CExpParameter::LoadGuildExp() {
  NODBCSessionHandler session(g_scriptDSN);

  SQLRETURN result = session.ExecDirect("{call GetGuildexp}");
  if (SQL_SUCCESS != result && SQL_SUCCESS_WITH_INFO != result) {
    if (SQL_NO_DATA != result) {
      session.OutputErrorString("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\interserver\\expparameter.cpp", 51, NULL);
      session.Disconnect();
    }
    return;
  }

  short level;
  int exp;
  SQLLEN indicator = 0;
  session.BindCol(1, SQL_C_SSHORT, &level, 0, &indicator);
  session.BindCol(2, SQL_C_SLONG, &exp, 0, &indicator);

  int count = 0;
  SQLRETURN ret;
  while (SQL_NO_DATA != (ret = session.Fetch())) {
    if (SQL_SUCCESS != result && SQL_SUCCESS_WITH_INFO != result) {
      session.OutputErrorString("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\interserver\\expparameter.cpp", 70, NULL);
      session.Disconnect();
      return;
    }
    m_guildExpTable[level] = exp;
    if (++count > 100) {
      break;
    }
  }
}

// OFFSET: 0x00418F51
// FUNCTION: fn_00920
int CExpParameter::GetGuildNextExp(short level) {
  if (level >= 99) {
    return 99999999;
  }

  std::map<short, int>::const_iterator iter = this->m_guildExpTable.find(level + 1);
  if (iter != this->m_guildExpTable.end()) {
    return iter->second;
  }
  return 0;
}

// OFFSET: 0x00418F91
// FUNCTION: fn_04779
void CExpParameter::Init() {
  LoadGuildExp();
}
