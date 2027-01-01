#pragma once

#include <string>

struct lua_State;

class CServerExpInfoMgr {
  static CServerExpInfoMgr* m_cpSelf;

public:
  static bool CreateInstance();
  static void DestroyInstance();

  // INLINED
  static CServerExpInfoMgr* GetObj() {
    return m_cpSelf;
  }

  struct lcFactor {
    // INLINED
    lcFactor() : m_max(0), m_min(0), m_rate(0) {}
    // OFFSET: 0x00417FFC
    // FUNCTION: fn_00894
    virtual ~lcFactor() {}

    /* 0004 */ int m_max;
    /* 0008 */ int m_min;
    /* 000C */ int m_rate;
  };

  /* 0000 */ lcFactor m_expFactor;
  /* 0010 */ lcFactor m_deathFactor;
  /* 0020 */ lcFactor m_dropFactor;
  /* 0030 */ bool m_bOK;
  /* 0034 */ std::string m_id;
  /* 004C */ std::string m_password;

  CServerExpInfoMgr();
  ~CServerExpInfoMgr();

  bool SetExpInfo(int expRate, int deathRate, int dropRate);
  void CreateExpInfoFile(int expRate, int deathRate, int dropRate);
  bool IsAuthenticate(std::string id, std::string password);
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
