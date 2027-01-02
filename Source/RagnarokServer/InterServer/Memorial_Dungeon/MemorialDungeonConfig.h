#pragma once

#include <cstddef>
#include <hash_map>
#include <list>
#include <string>
#include <utility>

struct lua_State;

class CMemorialDungeonConfig {
public:
  class CMap {
  public:
    /* 0000 */ std::string m_MapName;
    /* 0018 */ int m_Count;

    CMap(std::string in_MapName, int in_Count);
    CMap(const CMap& _Right);
  };

  class CEnterMap {
  public:
    /* 0000 */ std::string m_MapName;
    /* 0018 */ int m_X;
    /* 001C */ int m_Y;

    CEnterMap();
    CEnterMap(const CEnterMap& _Right);
  };

  class CInfo {
  public:
    /* 0000 */ std::string m_Name;
    /* 0018 */ std::list<CMap> m_MapList;
    /* 0020 */ CEnterMap m_EnterMap;
    /* 0040 */ int m_LiveTimeMinute;
    /* 0044 */ std::string m_PlaceMapName;
    /* 005C */ int m_LimitNumber;

    CInfo();
    CInfo(const CInfo& _Right);
    CInfo(std::string in_Name);
    ~CInfo();
  };

private:
  typedef stdext::hash_map<std::string, CInfo> INFOMAP;

  static CMemorialDungeonConfig* m_cpSelf;

  /* 0000 */ bool m_bOK;
  /* 0004 */ INFOMAP m_InfoMap;

public:
  /* 0028 */ int m_MaxZoneResourceMemory;
  /* 002C */ int m_EnterLimitMinute;
  /* 0030 */ int m_Timeout;
  /* 0034 */ int m_DatabaseLogOutput;
  /* 0038 */ bool m_bOpen;

  static bool CreateInstance();
  static void DestroyInstance();
  // INLINED
  static CMemorialDungeonConfig* GetObj() {
    return m_cpSelf;
  }

  // INLINED
  bool isOK() const {
    return m_bOK;
  }
  // INLINED
  int GetNoPlayerMinute() const {
    return m_EnterLimitMinute;
  }
  // INLINED
  int GetTimeout() const {
    return m_Timeout;
  }
  std::pair<bool, CInfo> GetInfo(const std::string in_Name);
  bool Init();

private:
  static std::string FormatString(const char* in_pFmt, ...);
  static int LuaInsertMDEnterMap(lua_State* L);
  static int LuaInsertMDLimitNumber(lua_State* L);
  static int LuaInsertMDLiveTimeMinute(lua_State* L);
  static int LuaInsertMDMap(lua_State* L);
  static int LuaInsertMDPlaceWithMap(lua_State* L);
  static int LuaRegisterMemorialDungeon(lua_State* L);
  static int LuaSetBaseConfig(lua_State* L);

  CMemorialDungeonConfig();
  ~CMemorialDungeonConfig();
  bool InsertEnterMap(std::string in_Name, std::string in_MapName, int in_X, int in_Y);
  bool InsertLimitNumber(std::string in_Name, int in_LimitNumber);
  bool InsertLiveTimeMinute(std::string in_Name, int in_LiveTimeMinute);
  bool InsertMap(std::string in_Name, std::string in_MapName, int in_Count);
  bool InsertPlaceWithMap(std::string in_Name, std::string in_MapName);
  bool LoadScript();
  bool Register(std::string in_Name);
  bool SetBaseConfig(int in_MaxZoneResourceMemory, int in_EnterLimitMinute, int in_Timeout, int in_DatabaseLogOutput, int in_Open);
};

static_assert(sizeof(CMemorialDungeonConfig::CMap) == 0x1C, "");
static_assert(sizeof(CMemorialDungeonConfig::CEnterMap) == 0x20, "");
static_assert(sizeof(CMemorialDungeonConfig::CInfo) == 0x60, "");
static_assert(sizeof(CMemorialDungeonConfig) == 0x3C, "");
