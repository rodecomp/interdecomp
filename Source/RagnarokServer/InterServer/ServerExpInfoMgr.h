#pragma once

#include <string>

struct ErrorLogger;
struct lua_State;

void fn_00856(ErrorLogger* logger, const char* format, ...);

extern ErrorLogger* g_errorLogger;

class CServerExpInfoMgr {
  static CServerExpInfoMgr* m_cpSelf;

public:
  // INLINED
  static CServerExpInfoMgr* GetObj() {
    return m_cpSelf;
  }

  /* 0000 */ int m_unknown0000;
  /* 0004 */ int m_maxExpRate;
  /* 0008 */ int m_minExpRate;
  /* 000C */ int m_expRate;
  /* 0010 */ int m_unknown0010;
  /* 0014 */ int m_maxDeathRate;
  /* 0018 */ int m_minDeathRate;
  /* 001C */ int m_deathRate;
  /* 0020 */ int m_unknown0020;
  /* 0024 */ int m_maxDropRate;
  /* 0028 */ int m_minDropRate;
  /* 002C */ int m_dropRate;
  /* 0030 */ bool m_bOK;
  /* 0034 */ std::string m_id;
  /* 004C */ std::string m_password;

  bool SetExpInfo(int expRate, int deathRate, int dropRate);
  void fn_00897(int expRate, int deathRate, int dropRate);
  bool fn_00900(std::string id, std::string password);
  bool Init();
  bool LoadScript();
  bool SetAuthenticate(std::string id, std::string password);
  bool SetRestrictInfo(int minExpRate, int maxExpRate, int minDeathRate, int maxDeathRate, int minDropRate, int maxDropRate);
};

static_assert(sizeof(CServerExpInfoMgr) == 0x64, "");

std::string FormatString(const char* format, ...);
int LuaSetExpIAuthenticate(lua_State* L);
int LuaSetRestrictEXPInfo(lua_State* L);
int LuaSetServerEXPInfo(lua_State* L);
