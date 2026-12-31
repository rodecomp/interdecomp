#include "RagnarokServer/InterServer/ServerExpInfoMgr.h"
#include <windows.h>
#include <cstdarg>
#include <cstddef>
#include <cstdio>
#include <cstring>
#include <new>

#include "RagnarokServer/InterServer/MServerLog.h"

extern "C" {
typedef int (*lua_CFunction)(lua_State* L);

int luaL_loadfile(lua_State* L, const char* filename);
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

class NLuaState {
public:
  /* 0004 */ lua_State* m_pLuaState;
  /* 0008 */ bool m_bOK;

  NLuaState();
  virtual ~NLuaState();
};

void fn_02077(lua_State* L);

// GLOBAL: gl_00088
const char* g_serverExpInfoFile = "ServerExpInfo.lua";

// OFFSET: 0x00417F09
// FUNCTION: fn_00892
CServerExpInfoMgr::CServerExpInfoMgr() : m_id(""), m_password("") {
  SetRestrictInfo(0, 200, -100, 0, 0, 200);
  m_bOK = true;
}

// OFFSET: 0x00417F91
// FUNCTION: fn_00893
CServerExpInfoMgr::~CServerExpInfoMgr() {
}

// OFFSET: 0x00418026
// FUNCTION: fn_00896
bool CServerExpInfoMgr::CreateInstance() {
  if (m_cpSelf != NULL)
    return false;

  m_cpSelf = new (std::nothrow) CServerExpInfoMgr();
  if (m_cpSelf == NULL)
    return false;

  if (!m_cpSelf->m_bOK) {
    delete m_cpSelf;
    m_cpSelf = NULL;
    return false;
  }
  return true;
}

// OFFSET: 0x0041809B
// FUNCTION: fn_00897
void CServerExpInfoMgr::fn_00897(int expRate, int deathRate, int dropRate) {
  FILE* file;
  fopen_s(&file, g_serverExpInfoFile, "w");
  if (file != NULL) {
    fprintf(file, "SERVER_EXP_INFO = \n");
    fprintf(file, "{\n");
    fprintf(file, "\tEXP = %d, \n", expRate);
    fprintf(file, "\tDEATH = %d, \n", deathRate);
    fprintf(file, "\tDROP = %d, \n", dropRate);
    fprintf(file, "}\n");
    fclose(file);
  }
}

// OFFSET: 0x00418122
// FUNCTION: fn_00898
void CServerExpInfoMgr::DestroyInstance() {
  if (m_cpSelf != NULL) {
    delete m_cpSelf;
    m_cpSelf = NULL;
  }
}

// OFFSET: 0x00418147
// FUNCTION: fn_00899
bool CServerExpInfoMgr::Init() {
  if (!this->LoadScript()) {
    return false;
  }
  return true;
}

// OFFSET: 0x00418152
// FUNCTION: fn_00900
bool CServerExpInfoMgr::fn_00900(std::string id, std::string password) {
  if (strcmp(this->m_id.c_str(), id.c_str()) == 0 && strcmp(this->m_password.c_str(), password.c_str()) == 0) {
    return true;
  }
  return false;
}

// OFFSET: 0x004181D0
// FUNCTION: fn_00901
bool CServerExpInfoMgr::LoadScript() {
  NLuaState lua;
  if (!lua.m_bOK) {
    return false;
  }

  fn_02077(lua.m_pLuaState);
  lua_pushcclosure(lua.m_pLuaState, LuaSetExpIAuthenticate, 0);
  lua_setfield(lua.m_pLuaState, LUA_GLOBALSINDEX, "SetExpIAuthenticate");
  lua_pushcclosure(lua.m_pLuaState, LuaSetServerEXPInfo, 0);
  lua_setfield(lua.m_pLuaState, LUA_GLOBALSINDEX, "SetServerEXPInfo");
  lua_pushcclosure(lua.m_pLuaState, LuaSetRestrictEXPInfo, 0);
  lua_setfield(lua.m_pLuaState, LUA_GLOBALSINDEX, "SetRestrictEXPInfo");

  if (luaL_loadfile(lua.m_pLuaState, "ServerExpInfoMgr.lua")) {
    MessageBoxA(NULL, lua_tolstring(lua.m_pLuaState, -1, NULL), "CServerExpInfoMgr", MB_OK);
    return false;
  }

  if (lua_pcall(lua.m_pLuaState, 0, 0, 0)) {
    MessageBoxA(NULL, lua_tolstring(lua.m_pLuaState, -1, NULL), "CServerExpInfoMgr", MB_OK);
    return false;
  }

  lua_getfield(lua.m_pLuaState, LUA_GLOBALSINDEX, "main");
  if (lua_pcall(lua.m_pLuaState, 0, 2, 0)) {
    MessageBoxA(NULL, lua_tolstring(lua.m_pLuaState, -1, NULL), "CServerExpInfoMgr", MB_OK);
    return false;
  }

  if (!lua_isstring(lua.m_pLuaState, -1)) {
    MessageBoxA(NULL, "second return value is not string...", "CServerExpInfoMgr", MB_OK);
    return false;
  }

  if (!lua_toboolean(lua.m_pLuaState, -2)) {
    std::string message = std::string("error found :") + std::string(lua_tolstring(lua.m_pLuaState, -1, NULL));
    MessageBoxA(NULL, message.c_str(), "CServerExpInfoMgr", MB_OK);
    return false;
  }

  return true;
}

// OFFSET: 0x0041837A
// FUNCTION: fn_00902
std::string FormatString(const char* format, ...) {
  char buffer[2048 + 1];
  memset(buffer, 0, sizeof(buffer));
  va_list ap;
  va_start(ap, format);
  _vsnprintf(buffer, 2048, format, ap);
  va_end(ap);
  return std::string(buffer);
}

// OFFSET: 0x004183EB
// FUNCTION: fn_00903
bool CServerExpInfoMgr::SetAuthenticate(std::string id, std::string password) {
  if (id.empty() || password.empty()) {
    MessageBoxA(NULL,
                "\xb0\xe6\xc7\xe8\xc4\xa1 \xbc\xf6\xc1\xa4 \xb1\xc7\xc7\xd1 \xc0\xce\xc1\xf5 \xc1\xa4\xba\xb8\xb0\xa1 \xc0\xdf\xb8\xf8\xb5\xc7\xbe\xfa\xbd\xc0\xb4\xcf\xb4\xd9.",
                "\xc3\xca\xb1\xe2\xbc\xb3\xc1\xa4\xbf\xc0\xb7\xf9", MB_OK);
    return false;
  }

  this->m_id = id;
  this->m_password = password;
  return true;
}

// OFFSET: 0x0041845D
// FUNCTION: fn_00904
bool CServerExpInfoMgr::SetRestrictInfo(int minExpRate, int maxExpRate, int minDeathRate, int maxDeathRate, int minDropRate, int maxDropRate) {
  this->m_deathFactor.m_min = -100;
  this->m_deathFactor.m_max = 0;
  this->m_dropFactor.m_min = 0;
  this->m_expFactor.m_min = 0;
  this->m_dropFactor.m_max = 10000;
  this->m_expFactor.m_max = 10000;
  return true;
}

// OFFSET: 0x00418482
// FUNCTION: fn_00905
bool CServerExpInfoMgr::SetExpInfo(int expRate, int deathRate, int dropRate) {
  if (expRate < this->m_expFactor.m_min || expRate > this->m_expFactor.m_max) {
    CMServerLog::GetObj()->fn_00856("[EDD] exp restrict : min(%d), max(%d), cur(%d)", this->m_expFactor.m_min, this->m_expFactor.m_max, expRate);
    return false;
  }
  if (deathRate < this->m_deathFactor.m_min || deathRate > this->m_deathFactor.m_max) {
    CMServerLog::GetObj()->fn_00856("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\interserver\\serverexpinfomgr.cpp", 294,
             "[EDD] death restrict : min(%d), max(%d), cur(%d)", this->m_deathFactor.m_min, this->m_deathFactor.m_max, deathRate);
    return false;
  }
  if (dropRate < this->m_dropFactor.m_min || dropRate > this->m_dropFactor.m_max) {
    CMServerLog::GetObj()->fn_00856("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\interserver\\serverexpinfomgr.cpp", 300,
             "[EDD] drop restrict : min(%d), max(%d), cur(%d)", this->m_dropFactor.m_min, this->m_dropFactor.m_max, dropRate);
    return false;
  }
  this->m_expFactor.m_rate = expRate;
  this->m_deathFactor.m_rate = deathRate;
  this->m_dropFactor.m_rate = dropRate;
  return true;
}

// OFFSET: 0x00418514
// FUNCTION: fn_00906
int LuaSetExpIAuthenticate(lua_State* L) {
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

  std::string id = lua_tolstring(L, -2, NULL);
  std::string password = lua_tolstring(L, -1, NULL);
  if (CServerExpInfoMgr::GetObj()->SetAuthenticate(id, password) == true) {
    lua_pushboolean(L, true);
    lua_pushstring(L, FormatString("good").c_str());
  } else {
    lua_pushboolean(L, false);
    lua_pushstring(L, FormatString("insert failed").c_str());
  }
  return 2;
}

// OFFSET: 0x00418693
// FUNCTION: fn_00907
int LuaSetRestrictEXPInfo(lua_State* L) {
  if (!lua_isnumber(L, -6)) {
    lua_pushboolean(L, false);
    lua_pushstring(L, FormatString("argument 1st is must number").c_str());
    return 2;
  }
  if (!lua_isnumber(L, -5)) {
    lua_pushboolean(L, false);
    lua_pushstring(L, FormatString("argument 2nd is must number").c_str());
    return 2;
  }
  if (!lua_isnumber(L, -4)) {
    lua_pushboolean(L, false);
    lua_pushstring(L, FormatString("argument 3rd is must number").c_str());
    return 2;
  }
  if (!lua_isnumber(L, -3)) {
    lua_pushboolean(L, false);
    lua_pushstring(L, FormatString("argument 4th is must number").c_str());
    return 2;
  }
  if (!lua_isnumber(L, -2)) {
    lua_pushboolean(L, false);
    lua_pushstring(L, FormatString("argument 5th is must number").c_str());
    return 2;
  }
  if (!lua_isnumber(L, -1)) {
    lua_pushboolean(L, false);
    lua_pushstring(L, FormatString("argument 6th is must number").c_str());
    return 2;
  }

  int minExpRate = static_cast<int>(lua_tonumber(L, -6) * 1000.0);
  int maxExpRate = static_cast<int>(lua_tonumber(L, -5) * 1000.0);
  int minDeathRate = static_cast<int>(lua_tonumber(L, -4) * 1000.0);
  int maxDeathRate = static_cast<int>(lua_tonumber(L, -3) * 1000.0);
  int minDropRate = static_cast<int>(lua_tonumber(L, -2) * 1000.0);
  int maxDropRate = static_cast<int>(lua_tonumber(L, -1) * 1000.0);
  if (CServerExpInfoMgr::GetObj()->SetRestrictInfo(minExpRate, maxExpRate, minDeathRate, maxDeathRate, minDropRate, maxDropRate) == true) {
    lua_pushboolean(L, true);
    lua_pushstring(L, FormatString("good").c_str());
  } else {
    lua_pushboolean(L, false);
    lua_pushstring(L, FormatString("insert failed").c_str());
  }
  return 2;
}

// OFFSET: 0x004188FC
// FUNCTION: fn_00908
int LuaSetServerEXPInfo(lua_State* L) {
  if (!lua_isnumber(L, -3)) {
    lua_pushboolean(L, false);
    lua_pushstring(L, FormatString("argument 1st is must number").c_str());
    return 2;
  }
  if (!lua_isnumber(L, -2)) {
    lua_pushboolean(L, false);
    lua_pushstring(L, FormatString("argument 2nd is must number").c_str());
    return 2;
  }
  if (!lua_isnumber(L, -1)) {
    lua_pushboolean(L, false);
    lua_pushstring(L, FormatString("argument 3st is must number").c_str());
    return 2;
  }

  int expRate = static_cast<int>(lua_tonumber(L, -3));
  int deathRate = static_cast<int>(lua_tonumber(L, -2));
  int dropRate = static_cast<int>(lua_tonumber(L, -1));
  if (CServerExpInfoMgr::GetObj()->SetExpInfo(expRate, deathRate, dropRate) == true) {
    lua_pushboolean(L, true);
    lua_pushstring(L, FormatString("good").c_str());
  } else {
    lua_pushboolean(L, false);
    lua_pushstring(L, FormatString("\nCheck ServerExpInfo.lua files\nSetServerEXPInfo()\ninsert failed").c_str());
  }
  return 2;
}
