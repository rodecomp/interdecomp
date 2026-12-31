#pragma once

struct lua_State;

class NLuaState {
public:
  /* 0004 */ lua_State* m_pLuaState;
  /* 0008 */ bool m_bOK;

  NLuaState();
  virtual ~NLuaState();

private:
  bool Create();
  void Destroy();
};

static_assert(sizeof(NLuaState) == 0xC, "");
