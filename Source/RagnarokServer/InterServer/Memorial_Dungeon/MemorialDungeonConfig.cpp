#include "RagnarokServer/InterServer/Memorial_Dungeon/MemorialDungeonConfig.h"
#include <windows.h>
#include <cstdarg>
#include <cstdio>
#include <cstring>
#include <new>

#include "RagnarokServer/shared/NLuaState.h"

// OFFSET: 0x00406AA7
// FUNCTION: fn_00325
CMemorialDungeonConfig::CMap::CMap(const CMap& _Right) : m_MapName(_Right.m_MapName), m_Count(_Right.m_Count) {
}

// OFFSET: 0x00420711
// FUNCTION: fn_01104
CMemorialDungeonConfig::CEnterMap::CEnterMap(const CEnterMap& _Right)
    : m_MapName(_Right.m_MapName), m_X(_Right.m_X), m_Y(_Right.m_Y) {
}

// OFFSET: 0x004207CB
// FUNCTION: fn_01107
CMemorialDungeonConfig::CInfo::CInfo(const CInfo& _Right)
    : m_Name(_Right.m_Name),
      m_MapList(_Right.m_MapList),
      m_EnterMap(_Right.m_EnterMap),
      m_LiveTimeMinute(_Right.m_LiveTimeMinute),
      m_PlaceMapName(_Right.m_PlaceMapName),
      m_LimitNumber(_Right.m_LimitNumber) {
}

extern "C" {
typedef int (*lua_CFunction)(lua_State* L);

int luaL_loadfile(lua_State* L, const char* filename);
void luaL_openlibs(lua_State* L);
void lua_getfield(lua_State* L, int index, const char* name);
int lua_isnumber(lua_State* L, int index);
int lua_isstring(lua_State* L, int index);
int lua_pcall(lua_State* L, int argumentCount, int resultCount, int errorFunction);
void lua_pushboolean(lua_State* L, int value);
void lua_pushcclosure(lua_State* L, lua_CFunction function, int upvalueCount);
void lua_pushstring(lua_State* L, const char* string);
void lua_setfield(lua_State* L, int index, const char* name);
int lua_toboolean(lua_State* L, int index);
const char* lua_tolstring(lua_State* L, int index, size_t* length);
double lua_tonumber(lua_State* L, int index);
}

enum { LUA_GLOBALSINDEX = -10002 };

// GLOBAL: gl_00064
CMemorialDungeonConfig* CMemorialDungeonConfig::m_cpSelf = NULL;

// GLOBAL: gl_00227
const char* g_memorialDungeonConfigFile = "MemorialDungeonConfig.lua";

// OFFSET: 0x004206E5
// FUNCTION: fn_01103
CMemorialDungeonConfig::CMemorialDungeonConfig() {
  m_bOK = true;
}

// OFFSET: 0x00420751
// FUNCTION: fn_01105
CMemorialDungeonConfig::CEnterMap::CEnterMap() : m_MapName(""), m_X(0), m_Y(0) {
}

// OFFSET: 0x00420783
// FUNCTION: fn_01106
CMemorialDungeonConfig::CMap::CMap(std::string in_MapName, int in_Count) : m_MapName(in_MapName), m_Count(in_Count) {
}

// OFFSET: 0x00420840
// FUNCTION: fn_01108
CMemorialDungeonConfig::CInfo::CInfo(std::string in_Name) : m_Name(in_Name), m_LiveTimeMinute(0), m_LimitNumber(1000) {
}

// OFFSET: 0x004208B8
// FUNCTION: fn_01109
CMemorialDungeonConfig::CInfo::CInfo() {
}

// OFFSET: 0x00420AF5
// FUNCTION: fn_01117
CMemorialDungeonConfig::~CMemorialDungeonConfig() {
}

// OFFSET: 0x00420B3B
// FUNCTION: fn_01118
CMemorialDungeonConfig::CInfo::~CInfo() {
}

// OFFSET: 0x00420BAC
// FUNCTION: fn_01119
bool CMemorialDungeonConfig::CreateInstance() {
  if (m_cpSelf != NULL)
    return false;

  m_cpSelf = new (std::nothrow) CMemorialDungeonConfig();
  if (m_cpSelf == NULL)
    return false;

  if (!m_cpSelf->isOK()) {
    delete m_cpSelf;
    m_cpSelf = NULL;
    return false;
  }
  return true;
}

// OFFSET: 0x00420C20
// FUNCTION: fn_01120
void CMemorialDungeonConfig::DestroyInstance() {
  if (m_cpSelf != NULL) {
    delete m_cpSelf;
    m_cpSelf = NULL;
  }
}

// OFFSET: 0x00420C45
// FUNCTION: fn_01121
std::pair<bool, CMemorialDungeonConfig::CInfo> CMemorialDungeonConfig::GetInfo(const std::string in_Name) {
  if (in_Name == "")
    return std::make_pair(false, CInfo());

  INFOMAP::iterator itor = m_InfoMap.find(in_Name);
  if (itor == m_InfoMap.end())
    return std::make_pair(false, CInfo());
  return std::make_pair(true, itor->second);
}

// OFFSET: 0x00420D07
// FUNCTION: fn_01122
bool CMemorialDungeonConfig::Init() {
  if (!this->LoadScript())
    return false;
  return true;
}

// OFFSET: 0x00420D12
// FUNCTION: fn_01123
bool CMemorialDungeonConfig::InsertEnterMap(std::string in_Name, std::string in_MapName, int in_X, int in_Y) {
  if (in_Name == "")
    return false;
  if (in_MapName == "")
    return false;
  if (in_X <= 0 || in_Y <= 0)
    return false;

  INFOMAP::iterator itor = m_InfoMap.find(in_Name);
  if (itor == m_InfoMap.end())
    return false;

  itor->second.m_EnterMap.m_MapName = in_MapName;
  itor->second.m_EnterMap.m_X = in_X;
  itor->second.m_EnterMap.m_Y = in_Y;
  return true;
}

// OFFSET: 0x00420DAB
// FUNCTION: fn_01124
bool CMemorialDungeonConfig::InsertLimitNumber(std::string in_Name, int in_LimitNumber) {
  if (in_LimitNumber <= 0)
    return false;
  if (in_Name == "")
    return false;

  INFOMAP::iterator itor = m_InfoMap.find(in_Name);
  if (itor == m_InfoMap.end())
    return false;

  itor->second.m_LimitNumber = in_LimitNumber;
  return true;
}

// OFFSET: 0x00420E09
// FUNCTION: fn_01125
bool CMemorialDungeonConfig::InsertLiveTimeMinute(std::string in_Name, int in_LiveTimeMinute) {
  if (in_Name == "")
    return false;
  if (in_LiveTimeMinute <= 0)
    return false;

  INFOMAP::iterator itor = m_InfoMap.find(in_Name);
  if (itor == m_InfoMap.end())
    return false;

  itor->second.m_LiveTimeMinute = in_LiveTimeMinute;
  return true;
}

// OFFSET: 0x00420E67
// FUNCTION: fn_01126
bool CMemorialDungeonConfig::InsertMap(std::string in_Name, std::string in_MapName, int in_Count) {
  if (in_Name == "")
    return false;
  if (in_MapName == "")
    return false;
  if (in_Count <= 0)
    return false;

  INFOMAP::iterator itor = m_InfoMap.find(in_Name);
  if (itor == m_InfoMap.end())
    return false;

  itor->second.m_MapList.push_back(CMap(in_MapName, in_Count));
  return true;
}

// OFFSET: 0x00420F2A
// FUNCTION: fn_01127
bool CMemorialDungeonConfig::InsertPlaceWithMap(std::string in_Name, std::string in_MapName) {
  if (in_Name == "")
    return false;
  if (in_MapName == "")
    return false;

  INFOMAP::iterator itor = m_InfoMap.find(in_Name);
  if (itor == m_InfoMap.end())
    return false;

  itor->second.m_PlaceMapName = in_MapName;
  return true;
}

// OFFSET: 0x00420FA7
// FUNCTION: fn_01128
bool CMemorialDungeonConfig::LoadScript() {
  NLuaState lua;
  if (!lua.m_bOK)
    return false;

  luaL_openlibs(lua.m_pLuaState);
  lua_pushcclosure(lua.m_pLuaState, LuaSetBaseConfig, 0);
  lua_setfield(lua.m_pLuaState, LUA_GLOBALSINDEX, "SetBaseConfig");
  lua_pushcclosure(lua.m_pLuaState, LuaRegisterMemorialDungeon, 0);
  lua_setfield(lua.m_pLuaState, LUA_GLOBALSINDEX, "RegisterMemorialDungeon");
  lua_pushcclosure(lua.m_pLuaState, LuaInsertMDMap, 0);
  lua_setfield(lua.m_pLuaState, LUA_GLOBALSINDEX, "InsertMDMap");
  lua_pushcclosure(lua.m_pLuaState, LuaInsertMDLiveTimeMinute, 0);
  lua_setfield(lua.m_pLuaState, LUA_GLOBALSINDEX, "InsertMDLiveTimeMinute");
  lua_pushcclosure(lua.m_pLuaState, LuaInsertMDEnterMap, 0);
  lua_setfield(lua.m_pLuaState, LUA_GLOBALSINDEX, "InsertMDEnterMap");
  lua_pushcclosure(lua.m_pLuaState, LuaInsertMDPlaceWithMap, 0);
  lua_setfield(lua.m_pLuaState, LUA_GLOBALSINDEX, "InsertMDPlaceWithMap");
  lua_pushcclosure(lua.m_pLuaState, LuaInsertMDLimitNumber, 0);
  lua_setfield(lua.m_pLuaState, LUA_GLOBALSINDEX, "InsertMDLimitNumber");

  if (luaL_loadfile(lua.m_pLuaState, g_memorialDungeonConfigFile)) {
    MessageBoxA(NULL, lua_tolstring(lua.m_pLuaState, -1, NULL), "CMemorialDungeonConfig", MB_OK);
    return false;
  }

  if (lua_pcall(lua.m_pLuaState, 0, 0, 0)) {
    MessageBoxA(NULL, lua_tolstring(lua.m_pLuaState, -1, NULL), "CMemorialDungeonConfig", MB_OK);
    return false;
  }

  lua_getfield(lua.m_pLuaState, LUA_GLOBALSINDEX, "main");
  if (lua_pcall(lua.m_pLuaState, 0, 2, 0)) {
    MessageBoxA(NULL, lua_tolstring(lua.m_pLuaState, -1, NULL), "CMemorialDungeonConfig", MB_OK);
    return false;
  }

  if (!lua_isstring(lua.m_pLuaState, -1)) {
    MessageBoxA(NULL, "second return value is not string...", "CMemorialDungeonConfig", MB_OK);
    return false;
  }

  if (!lua_toboolean(lua.m_pLuaState, -2)) {
    std::string message = std::string("error found :") + std::string(lua_tolstring(lua.m_pLuaState, -1, NULL));
    MessageBoxA(NULL, message.c_str(), "CMemorialDungeonConfig", MB_OK);
    return false;
  }

  return true;
}

// OFFSET: 0x004211C5
// FUNCTION: fn_01129
std::string CMemorialDungeonConfig::FormatString(const char* in_pFmt, ...) {
  char buffer[2048 + 1];
  memset(buffer, 0, sizeof(buffer));
  va_list ap;
  va_start(ap, in_pFmt);
  _vsnprintf_s(buffer, sizeof(buffer), _TRUNCATE, in_pFmt, ap);
  va_end(ap);
  return std::string(buffer);
}

// OFFSET: 0x00421235
// FUNCTION: fn_01130
bool CMemorialDungeonConfig::Register(std::string in_Name) {
  if (in_Name == "")
    return false;

  INFOMAP::iterator itor = m_InfoMap.find(in_Name);
  if (itor != m_InfoMap.end())
    return false;

  m_InfoMap.insert(INFOMAP::value_type(in_Name, CInfo(in_Name)));
  return true;
}

// OFFSET: 0x00421307
// FUNCTION: fn_01131
bool CMemorialDungeonConfig::SetBaseConfig(int in_MaxZoneResourceMemory, int in_EnterLimitMinute, int in_Timeout, int in_DatabaseLogOutput, int in_Open) {
  if (in_MaxZoneResourceMemory <= 0 || in_EnterLimitMinute <= 0 || in_Timeout <= 0 || in_DatabaseLogOutput <= 0 || in_Open <= 0)
    return false;

  m_MaxZoneResourceMemory = in_MaxZoneResourceMemory;
  m_EnterLimitMinute = in_EnterLimitMinute;
  m_Timeout = in_Timeout;
  m_DatabaseLogOutput = in_DatabaseLogOutput;
  m_bOpen = 0 < in_Open;
  return true;
}

// OFFSET: 0x00421588
// FUNCTION: fn_01143
int CMemorialDungeonConfig::LuaInsertMDEnterMap(lua_State* L) {
  if (!lua_isstring(L, -4)) {
    lua_pushboolean(L, false);
    lua_pushstring(L, FormatString("argument 1st is must string").c_str());
    return 2;
  }
  if (!lua_isstring(L, -3)) {
    lua_pushboolean(L, false);
    lua_pushstring(L, FormatString("argument 2nd is must string").c_str());
    return 2;
  }
  if (!lua_isnumber(L, -2)) {
    lua_pushboolean(L, false);
    lua_pushstring(L, FormatString("argument 3rd is must number").c_str());
    return 2;
  }
  if (!lua_isnumber(L, -1)) {
    lua_pushboolean(L, false);
    lua_pushstring(L, FormatString("argument 4th is must number").c_str());
    return 2;
  }

  std::string name = lua_tolstring(L, -4, NULL);
  std::string mapName = lua_tolstring(L, -3, NULL);
  int x = static_cast<int>(lua_tonumber(L, -2));
  int y = static_cast<int>(lua_tonumber(L, -1));
  if (GetObj()->InsertEnterMap(name, mapName, x, y) == true) {
    lua_pushboolean(L, true);
    lua_pushstring(L, FormatString("good").c_str());
  } else {
    lua_pushboolean(L, false);
    lua_pushstring(L, FormatString("insert failed").c_str());
  }
  return 2;
}

// OFFSET: 0x004217AE
// FUNCTION: fn_01144
int CMemorialDungeonConfig::LuaInsertMDLimitNumber(lua_State* L) {
  if (!lua_isstring(L, -2)) {
    lua_pushboolean(L, false);
    lua_pushstring(L, FormatString("argument 1st is must string").c_str());
    return 2;
  }
  if (!lua_isnumber(L, -1)) {
    lua_pushboolean(L, false);
    lua_pushstring(L, FormatString("argument 2nd is must number").c_str());
    return 2;
  }

  std::string name = lua_tolstring(L, -2, NULL);
  int limitNumber = static_cast<int>(lua_tonumber(L, -1));
  if (GetObj()->InsertLimitNumber(name, limitNumber) == true) {
    lua_pushboolean(L, true);
    lua_pushstring(L, FormatString("good").c_str());
  } else {
    lua_pushboolean(L, false);
    lua_pushstring(L, FormatString("InsertMDLimitNumber failed").c_str());
  }
  return 2;
}

// OFFSET: 0x00421900
// FUNCTION: fn_01145
int CMemorialDungeonConfig::LuaInsertMDLiveTimeMinute(lua_State* L) {
  if (!lua_isstring(L, -2)) {
    lua_pushboolean(L, false);
    lua_pushstring(L, FormatString("argument 1st is must string").c_str());
    return 2;
  }
  if (!lua_isnumber(L, -1)) {
    lua_pushboolean(L, false);
    lua_pushstring(L, FormatString("argument 2nd is must number").c_str());
    return 2;
  }

  std::string name = lua_tolstring(L, -2, NULL);
  int liveTimeMinute = static_cast<int>(lua_tonumber(L, -1));
  if (GetObj()->InsertLiveTimeMinute(name, liveTimeMinute) == true) {
    lua_pushboolean(L, true);
    lua_pushstring(L, FormatString("good").c_str());
  } else {
    lua_pushboolean(L, false);
    lua_pushstring(L, FormatString("insert failed").c_str());
  }
  return 2;
}

// OFFSET: 0x00421A52
// FUNCTION: fn_01146
int CMemorialDungeonConfig::LuaInsertMDMap(lua_State* L) {
  if (!lua_isstring(L, -3)) {
    lua_pushboolean(L, false);
    lua_pushstring(L, FormatString("argument 1st is must string").c_str());
    return 2;
  }
  if (!lua_isstring(L, -2)) {
    lua_pushboolean(L, false);
    lua_pushstring(L, FormatString("argument 2nd is must string").c_str());
    return 2;
  }
  if (!lua_isnumber(L, -1)) {
    lua_pushboolean(L, false);
    lua_pushstring(L, FormatString("argument 3rd is must number").c_str());
    return 2;
  }

  std::string name = lua_tolstring(L, -3, NULL);
  std::string mapName = lua_tolstring(L, -2, NULL);
  int count = static_cast<int>(lua_tonumber(L, -1));
  if (GetObj()->InsertMap(name, mapName, count) == true) {
    lua_pushboolean(L, true);
    lua_pushstring(L, FormatString("good").c_str());
  } else {
    lua_pushboolean(L, false);
    lua_pushstring(L, FormatString("insert failed").c_str());
  }
  return 2;
}

// OFFSET: 0x00421C34
// FUNCTION: fn_01147
int CMemorialDungeonConfig::LuaInsertMDPlaceWithMap(lua_State* L) {
  if (!lua_isstring(L, -2)) {
    lua_pushboolean(L, false);
    lua_pushstring(L, FormatString("argument 1st is must string").c_str());
    return 2;
  }
  if (!lua_isstring(L, -1)) {
    lua_pushboolean(L, false);
    lua_pushstring(L, FormatString("argument 2nd is must string").c_str());
    return 2;
  }

  std::string name = lua_tolstring(L, -2, NULL);
  std::string mapName = lua_tolstring(L, -1, NULL);
  if (GetObj()->InsertPlaceWithMap(name, mapName) == true) {
    lua_pushboolean(L, true);
    lua_pushstring(L, FormatString("good").c_str());
  } else {
    lua_pushboolean(L, false);
    lua_pushstring(L, FormatString("insert failed").c_str());
  }
  return 2;
}

// OFFSET: 0x00421DB3
// FUNCTION: fn_01148
int CMemorialDungeonConfig::LuaRegisterMemorialDungeon(lua_State* L) {
  if (!lua_isstring(L, -1)) {
    lua_pushboolean(L, false);
    lua_pushstring(L, FormatString("argument 1st is must string").c_str());
    return 2;
  }

  std::string name = lua_tolstring(L, -1, NULL);
  if (GetObj()->Register(name) == true) {
    lua_pushboolean(L, true);
    lua_pushstring(L, FormatString("good").c_str());
  } else {
    lua_pushboolean(L, false);
    lua_pushstring(L, FormatString("insert failed").c_str());
  }
  return 2;
}

// OFFSET: 0x00421EC0
// FUNCTION: fn_01149
int CMemorialDungeonConfig::LuaSetBaseConfig(lua_State* L) {
  if (!lua_isnumber(L, -5)) {
    lua_pushboolean(L, false);
    lua_pushstring(L, FormatString("argument 1st is must number").c_str());
    return 2;
  }
  if (!lua_isnumber(L, -4)) {
    lua_pushboolean(L, false);
    lua_pushstring(L, FormatString("argument 2nd is must number").c_str());
    return 2;
  }
  if (!lua_isnumber(L, -3)) {
    lua_pushboolean(L, false);
    lua_pushstring(L, FormatString("argument 3rd is must number").c_str());
    return 2;
  }
  if (!lua_isnumber(L, -2)) {
    lua_pushboolean(L, false);
    lua_pushstring(L, FormatString("argument 4th is must number").c_str());
    return 2;
  }
  if (!lua_isnumber(L, -1)) {
    lua_pushboolean(L, false);
    lua_pushstring(L, FormatString("argument 5th is must number").c_str());
    return 2;
  }

  int maxZoneResourceMemory = static_cast<int>(lua_tonumber(L, -5));
  int enterLimitMinute = static_cast<int>(lua_tonumber(L, -4));
  int timeout = static_cast<int>(lua_tonumber(L, -3));
  int databaseLogOutput = static_cast<int>(lua_tonumber(L, -2));
  int open = static_cast<int>(lua_tonumber(L, -1));
  if (GetObj()->SetBaseConfig(maxZoneResourceMemory, enterLimitMinute, timeout, databaseLogOutput, open) == true) {
    lua_pushboolean(L, true);
    lua_pushstring(L, FormatString("good").c_str());
  } else {
    lua_pushboolean(L, false);
    lua_pushstring(L, FormatString("insert failed").c_str());
  }
  return 2;
}
