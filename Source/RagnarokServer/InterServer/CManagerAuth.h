#pragma once

#include <hash_map>
#include <string>

struct lua_State;

class CManagerAuth {
private:
  typedef stdext::hash_map<std::string, std::string> ACCOUNTMAP;
  typedef stdext::hash_map<std::string, unsigned int> RIGHTMAP;

  enum {
    RIGHT_1 = 1,
    RIGHT_2 = 2,
    RIGHT_4 = 4,
    RIGHT_8 = 8,
  };

  static CManagerAuth* m_cpSelf;
  /* 0000 */ bool m_bOK;
  /* 0004 */ ACCOUNTMAP m_AccountMap;
  /* 0028 */ RIGHTMAP m_RightMap;

public:
  static bool CreateInstance();
  static void DestroyInstance();
  // INLINED
  static CManagerAuth* GetObj() {
    return m_cpSelf;
  }

  // INLINED
  bool isOK() const {
    return m_bOK;
  }
  int GetRight(std::string id);
  bool InsertAdministratorInfo(std::string id, std::string password);
  bool IsAdministrator(std::string id, std::string password);
  bool SetFunctionalAccount(unsigned int right, std::string id);

private:
  static int LuaInsertAdministratorInfo(lua_State* L);
  static int LuaSetFunctionalAccount(lua_State* L);

  CManagerAuth();
  ~CManagerAuth();
  bool LoadScript();
};

static_assert(sizeof(CManagerAuth) == 0x4C, "");
