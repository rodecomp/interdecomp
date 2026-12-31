#include "RagnarokServer/InterServer/InterServer.h"
#include "RagnarokServer/InterServer/IGuildInfoDB.h"
#include "RagnarokServer/InterServer/PartyMgr.h"
#include "RagnarokServer/InterServer/UserMgr.h"
#include "RagnarokServer/shared/NCriticalErrorLog.h"

void fn_02644(void (*in_pOutput)(const char*));

void WriteServerIdentity(const char* in_pText);

// GLOBAL: gl_00052
int g_guildWarEnabled = 1;

// GLOBAL: gl_00029
const char* g_interServerConfigFile = ".\\Inter.inf";

// GLOBAL: gl_00126
int g_maxUserCount;

// GLOBAL: gl_00125
CIGuildInfoDB g_guildInfoDB;

// GLOBAL: gl_00123
CPartyMgr g_partyMgr;

// GLOBAL: gl_00124
CUserMgr g_userMgr;

// OFFSET: 0x004259CC
// FUNCTION: fn_01282
void CheckServerIdentity() {
  bool bOutput = NCriticalErrorLog::GetObj()->GetOutput();
  NCriticalErrorLog::GetObj()->SetOutput(true);

  NCriticalErrorLog::GetObj()->WriteFmt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\interserver\\interserver.cpp", 1090,
                                        "========== server identity check start ...");
  NCriticalErrorLog::GetObj()->WriteFmt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\interserver\\interserver.cpp", 1091,
                                        "build version : %s", "Mar 23 2020 16:25:42");
  fn_02644(WriteServerIdentity);
  NCriticalErrorLog::GetObj()->WriteFmt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\interserver\\interserver.cpp", 1095,
                                        "========== server identity check end ...");

  NCriticalErrorLog::GetObj()->SetOutput(bOutput);
}

// OFFSET: 0x00425A56
// FUNCTION: fn_01283
int GetGuildWarEnabled(int in_Type) {
  return in_Type != 0 ? 0 : g_guildWarEnabled;
}

// OFFSET: 0x00425CF3
// FUNCTION: fn_01285
void WriteServerIdentity(const char* in_pText) {
  NCriticalErrorLog::GetObj()->WriteFmt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\interserver\\interserver.cpp", 1082, "%s", in_pText);
}
